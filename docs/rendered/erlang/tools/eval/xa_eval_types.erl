% [Alien pure view (erlang) | 196 fns, 0 structs | 1 effectful]
-module(alien_mod).
-export([xae_parse_type_alias_hdr/1, xae_split_mod_prefix_loop/3, xae_split_mod_prefix/1, xae_lookup_tdecl_arity/2, xae_lookup_tdecl_params/2, xae_lookup_alias/2, xae_alias_refs_list/4, xae_alias_refs_loop/4, xae_alias_check_dfs_list/4, xae_alias_check_dfs/4, xae_alias_check_all/3, xae_union_has_nonnil_p/1, xae_union_nonnil_members/2, xae_validate_union_members/4, xae_validate_union_members_shape/1, xae_validate_type_list/5, xae_validate_type_expr/6, xae_bind_tparam_sub/4, xae_expand_type_list_in/9, xae_subst_eff_list/3, xae_subst_eff/2, xae_alias_eff_item_ok_p/2, xae_alias_eff_list_ok_p/1, xae_alias_eff_syntax_p/1, xae_subst_fn_eff/2, xae_subst_eff_elems/3, xae_expand_type_in/6, xae_expand_type/5, xae_validate_and_expand_type_opts/5, xae_validate_and_expand_type/4, xae_validate_and_expand_ret_type/4, xae_chk_not_values_type/1, xae_validate_type_nobang/4, xae_validate_ret_type_nobang/4, xae_validate_qq_vec_types/7, xae_validate_qq_types/5, xae_validate_cond_types/4, xae_validate_let_bnds_types/4, xae_validate_case_types/4, xae_validate_match_types/5, xae_validate_exprs_types/4, xae_validate_expr_types/4, xae_validate_top_types/2, xae_unbang_type_str/1, xae_type_expr_list_p/3, xae_type_expr_p/3, xae_targ_list_p/3, xae_ret_mentions_result_loop/1, xae_ret_mentions_result_p/1, xae_ret_pred_head_p/1, xae_or_head_p/1, xae_or_members_type_p/3, xae_or_type_expr_p/3, xae_split_ret_refinement/3, xae_split_ret_refinement_tp/3, xae_cap_name_valid_p/1, xae_check_one_cap/2, xae_check_cap_list_loop/2, xae_check_cap_spec/2, xae_split_defun_cap/2, xae_rev_append/2, xae_split_contracts_loop/4, xae_rest_marker_p/1, xae_list_type_p/1, xae_validate_rest_type/6, xae_parse_rest_binder/6, xae_strip_param_types_loop/5, xae_strip_param_types/4, xae_parse_params_with_reqs_loop/8, xae_parse_lambda_bind_params_loop/8, xae_parse_lambda_params_rest/5, xae_parse_lambda_bind_params/5, xae_parse_params_with_reqs/5, xae_struct_pt/1, xae_norm_sym_type/1, xae_norm_sym_type_in/2, xae_str_pfx_p/2, xae_opt_inner_pt/1, xae_or_pt_p/1, xae_opt_pt_p/1, xae_union_pt_p/1, xae_pt_member_p/2, xae_pt_dedup/2, xae_pts_any_trivial_p/1, xae_union_add_member/3, xae_norm_union_members/5, xae_norm_union_type/3, xae_norm_opt_type/1, xae_norm_type/3, xae_values_type_p/1, xae_ret_marker/3, xae_norm_types_list/4, xae_lam_ret_marker/3, xae_fix64p/1, xae_parse_uint_loop/4, xae_raw_struct_kind/2, xae_raw_struct_fields_ok_p/4, xae_union_ok_p/3, xae_union_name/2, xae_type_expected_name/1, xae_type_ok_p/3, xae_t12_named_pt_p/1, xae_exact_num_pt_p/1, xae_check_ptypes/4, xae_check_lam_ptypes/4, xae_check_ret_values_arity/3, xae_mv_pt_p/1, xae_lam_pt_p/1, xae_check_mv_slots/5, xae_check_rets/4, xae_pt_trivial_p/1, xae_pt_remove/3, xae_eval_seq_rt_d/6, xae_norm_rest_ptype/3, xae_params_ptypes/3, xae_all_trivial_p/1, xae_field_texpr_p/3, xae_promotable_builtin_p/1, xae_rewrite_fields_type_promote/4, xae_promote_data_variants/4, xae_defstruct_raw_fields/3, xae_field_pts/3, xae_all_i64_pts_p/1, xae_all_f64_pts_p/1, xae_raw_i64_pts/1, xae_opt_pts/1, xae_collect_sym_strs/2, xae_filter_val_tparams/2, xae_smap_add_all_tparams/2, xae_implicit_tpset/1, xae_implicit_tpset_loop/3, xae_lr_key/1, xae_lr_tp_p/2, xae_tparam_set/2, xae_chk_reserved_name/1, xae_defstruct_fields_loop/9, xae_validate_fields/4, xae_chk_struct_redecl/2, xae_eval_defstruct/2, xae_str_index/3, xae_gslot_desc/2, xae_gslot_wrap/2, xae_gslot_descs_of/3, xae_gslot_descs/3, xae_gslot_variants/3, xae_data_hash_loop/4, xae_data_alloc_base_loop/3, xae_data_base_tag/2, xae_data_fields_loop/8, xae_data_precheck_loop/3, xae_data_validate_loop/7, xae_data_commit_loop/7, xae_eval_data/2, xae_eval_type/2, xae_t15_subst_and_proj/4, xae_t15_subst_proj_list/5, xae_t15_reg_data_form/2, xae_t15_unwrap_opt_ty/3, xae_t15_bind_some_env/3, xae_t15_bind_pat_env/4, xae_t15_infer_raw_ty/3, xae_t15_match_ty/5, xae_t15_match_ty_list/5, xae_t15_strip_bang_ty/1, xae_t15_has_open_ty_p/3, xae_t15_needs_guard_ty_p/3, xae_t15_list_needs_guard_p/3]).

%% Parses a (type Alias ...) or (type (Alias tp1 ...) ...) header into #(name arity tparams), rejecting reserved or invalid names.
xae_parse_type_alias_hdr(Hdr) ->
    case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= []))) of
        true -> Raw = al_str(Hdr),
        _Sp = xae_t15_chk_no_lead_space(Raw),
        Low = string:lowercase(Raw),
        case ((al_len(Raw) =:= 0) orelse
            al_truthy(xae_sym_bang_p(Hdr)) orelse
            al_truthy(xae_user_type_name_clash_p(Hdr)) orelse
            al_truthy(xae_t15_kw_sym_p(Low))) of
            true -> xae_raise(("Type error: invalid type alias name " ++ Raw));
            false -> al_vec([Low, 0, nil])
        end;
        false -> case (is_list(Hdr) andalso Hdr =/= []) of
            true -> case (xae_proper_list_len_loop(Hdr, 0) < 0) of
                true -> xae_raise("Type error: malformed type alias header");
                false -> case ((not is_atom(al_car(Hdr))) orelse al_null(al_car(Hdr))) of
                    true -> xae_raise("Type error: invalid type alias header");
                    false -> Raw_1 = al_str(al_car(Hdr)),
                    _Sp_1 = xae_t15_chk_no_lead_space(Raw_1),
                    Low_1 = string:lowercase(Raw_1),
                    case ((al_len(Raw_1) =:= 0) orelse
                        al_truthy(xae_sym_bang_p(al_car(Hdr))) orelse
                        al_truthy(xae_user_type_name_clash_p(al_car(Hdr))) orelse
                        al_truthy(xae_t15_kw_sym_p(Low_1))) of
                        true -> xae_raise(("Type error: invalid type alias name " ++ Raw_1));
                        false -> case (not al_pairp(al_cdr(Hdr))) of
                            true -> xae_raise(("Type error: generic " ++ Low_1 ++ " expects at least 1 type parameter"));
                            false -> Tps = xae_parse_tparams_loop(al_cdr(Hdr), Low_1, #{}, nil),
                            al_vec([Low_1, xae_proper_list_len_loop(Tps, 0), Tps])
                        end
                    end
                end
            end;
            false -> xae_raise("Type error: invalid type alias header")
        end
    end.

%% Scans for the rightmost '/' in a qualified name to separate module prefix from local type name.
% -spec xae_split_mod_prefix_loop(string(), integer(), integer()) -> xae_str_pair().
xae_split_mod_prefix_loop(S, I, Last) ->
    case (I >= al_len(S)) of
        true ->
            case (Last < 0) of
                true -> al_cons("", S);
                false -> al_cons(al_sub(S, 0, al_wrap((Last + 1))), al_sub(S, al_wrap((Last + 1)), al_len(S)))
            end;
        false ->
            xae_split_mod_prefix_loop(
                S,
                al_wrap((I + 1)),
                case (al_at(S, I) =:= 47) of
                    true -> I;
                    false -> Last
                end
            )
    end.

%% Splits a possibly module-qualified type name into (prefix-with-slash . base-name).
% -spec xae_split_mod_prefix(string()) -> xae_str_pair().
xae_split_mod_prefix(S) ->
    xae_split_mod_prefix_loop(S, 0, -1).

%% Queries the registered generic type-parameter arity for a declared struct, data type, or type alias.
% -spec xae_lookup_tdecl_arity(string(), xae_sym_map()) -> any().
xae_lookup_tdecl_arity(Nm, Smap) ->
    Hit = maps:get(al_sym(("__typ_decl:" ++ Nm)), Smap, nil),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> Hit;
        false -> nil
    end.

%% Queries the ordered formal parameter list (value type vars and `!e` effect vars) of a declared generic type.
% -spec xae_lookup_tdecl_params(string(), xae_sym_map()) -> any().
xae_lookup_tdecl_params(Nm, Smap) ->
    maps:get(al_sym(("__typ_params:" ++ Nm)), Smap, nil).

%% Looks up a registered type alias record #(tparams rhs) by lowercase name, skipping symbol interning when no aliases exist.
% -spec xae_lookup_alias(string(), xae_sym_map()) -> any().
xae_lookup_alias(Nm, Smap) ->
    case al_null(maps:get('__xae_has_alias', Smap, nil)) of
        true -> nil;
        false -> maps:get(al_sym(("__typ_alias:" ++ Nm)), Smap, nil)
    end.

%% Collects all alias names referenced across a list of type expressions for cycle detection.
% -spec xae_alias_refs_list(any(), xae_str_set(), xae_sym_map(), xae_str_list()) -> xae_str_list().
xae_alias_refs_list(Xs, Tpset, Smap, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> xae_alias_refs_list(al_cdr(Xs), Tpset, Smap, xae_alias_refs_loop(al_car(Xs), Tpset, Smap, Acc))
    end.

%% Walks a type expression collecting every referenced type alias name while ignoring bound type parameters.
%% A Wave-T12 singleton contributes nothing and a refinement contributes only its base: the binder is a local
%% binding and the predicates are ordinary value expressions, so neither names a type.
% -spec xae_alias_refs_loop(any(), xae_str_set(), xae_sym_map(), xae_str_list()) -> xae_str_list().
xae_alias_refs_loop(Texpr, Tpset, Smap, Acc) ->
    case (Texpr =:= nil orelse Texpr =:= []) of
        true -> Acc;
        false -> case is_atom(Texpr) of
            true -> case al_truthy(xae_sym_bang_p(Texpr)) of
                true -> Acc;
                false ->
                    S = string:lowercase(al_str(Texpr)),
                    case (maps:is_key(S, Tpset) orelse al_null(xae_lookup_alias(S, Smap))) of
                        true -> Acc;
                        false -> al_cons(S, Acc)
                    end
            end;
            false -> case al_truthy(xae_t12_quote_type_p(Texpr)) of
                true -> Acc;
                false -> case al_truthy(xae_t18b_dyn_form_p(Texpr)) of
                    true -> xae_t18b_alias_refs_dyn(Texpr, Tpset, Smap, Acc);
                    false -> case al_truthy(xae_t15_record_form_p(Texpr)) of
                        true -> xae_t15_alias_refs_record(Texpr, Tpset, Smap, Acc);
                        false -> case al_truthy(xae_t12_refine_p(Texpr, Smap, Tpset)) of
                            true -> xae_alias_refs_loop(al_car(Texpr), Tpset, Smap, Acc);
                            false -> case ((is_list(Texpr) andalso Texpr =/= []) andalso
                                (xae_proper_list_len_loop(Texpr, 0) >= 0) andalso
                                is_atom(al_car(Texpr)) andalso
                                (not al_null(al_car(Texpr)))) of
                                true -> Hd = al_car(Texpr),
                                Hs = string:lowercase(al_str(Hd)),
                                Args = al_cdr(Texpr),
                                Acc1 = case (al_truthy(xae_sym_bang_p(Hd)) orelse al_null(xae_lookup_alias(Hs, Smap))) of
                                    true -> Acc;
                                    false -> al_cons(Hs, Acc)
                                end,
                                case (((Hs =:= "fn") orelse (Hs =:= "function")) andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    al_pairp(al_cdr(Args)) andalso
                                    (al_null(al_cdr(al_cdr(Args))) orelse al_null(al_cdr(al_cdr(al_cdr(Args)))))) of
                                    true ->
                                        xae_alias_refs_loop(
                                            al_car(al_cdr(Args)),
                                            Tpset,
                                            Smap,
                                            xae_alias_refs_list(al_car(Args), Tpset, Smap, Acc1)
                                        );
                                    false -> xae_alias_refs_list(Args, Tpset, Smap, Acc1)
                                end;
                                false -> case (is_list(Texpr) andalso Texpr =/= []) of
                                    true -> xae_alias_refs_loop(
                                        al_cdr(Texpr),
                                        Tpset,
                                        Smap,
                                        xae_alias_refs_loop(al_car(Texpr), Tpset, Smap, Acc)
                                    );
                                    false -> Acc
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Runs DFS cycle detection over a list of alias dependency names, threading the completed-node set.
% -spec xae_alias_check_dfs_list(xae_str_list(), xae_str_set(), xae_str_set(), xae_sym_map()) -> xae_str_set().
xae_alias_check_dfs_list(Refs, Visiting, Done, Smap) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> Done;
        false ->
            xae_alias_check_dfs_list(
                al_cdr(Refs),
                Visiting,
                xae_alias_check_dfs(al_car(Refs), Visiting, Done, Smap),
                Smap
            )
    end.

%% Detects direct or mutual cycles in type alias definitions via DFS and raises a Type error on cycles.
% -spec xae_alias_check_dfs(string(), xae_str_set(), xae_str_set(), xae_sym_map()) -> xae_str_set().
xae_alias_check_dfs(Nm, Visiting, Done, Smap) ->
    case maps:is_key(Nm, Visiting) of
        true -> xae_raise(("Type error: cyclic type alias " ++ Nm));
        false -> case maps:is_key(Nm, Done) of
            true -> Done;
            false -> Arec = xae_lookup_alias(Nm, Smap),
            case (Arec =:= nil orelse Arec =:= []) of
                true -> al_put(Done, Nm, true);
                false ->
                    Tpset = xae_tparam_set(al_at(Arec, 0), #{}),
                    Rhs = al_at(Arec, 1),
                    Refs = xae_alias_refs_loop(Rhs, Tpset, Smap, nil),
                    Done1 = xae_alias_check_dfs_list(Refs, al_put(Visiting, Nm, true), Done, Smap),
                    al_put(Done1, Nm, true)
            end
        end
    end.

%% Checks all registered type alias names in a batch for direct or mutual dependency cycles.
% -spec xae_alias_check_all(xae_str_list(), xae_str_set(), xae_sym_map()) -> xae_str_set().
xae_alias_check_all(Names, Done, Smap) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Done;
        false -> xae_alias_check_all(al_cdr(Names), xae_alias_check_dfs(al_car(Names), #{}, Done, Smap), Smap)
    end.

%% True when a closed union's member list has a non-nil member: `nil` only spells nullability, so the
%% all-nil `(or nil nil)` names no type and is rejected exactly as the compiler rejects it.
% -spec xae_union_has_nonnil_p(any()) -> boolean().
xae_union_has_nonnil_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (not al_null(al_car(Xs))) of
            true -> true;
            false -> xae_union_has_nonnil_p(al_cdr(Xs))
        end
    end.

%% Non-nil members of a closed union's member list, in order: a `nil` member only marks the union nullable, so a
%% type-shape test checks the other members alone (`(or nil i64)` is a type, exactly as in the compiler).
% -spec xae_union_nonnil_members(any(), any()) -> list().
xae_union_nonnil_members(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_car(Xs)) of
            true -> xae_union_nonnil_members(al_cdr(Xs), Acc);
            false -> xae_union_nonnil_members(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Validates closed-union members: the nullable `nil` member is allowed, every other member is an ordinary
%% type argument (so a !unique member is rejected like any other nested uniqueness annotation).
xae_validate_union_members(Xs, Smap, Tpset, Effset) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> case al_null(al_car(Xs)) of
                true -> true;
                false -> xae_validate_type_expr(al_car(Xs), Smap, Tpset, Effset, true, nil)
            end,
            xae_validate_union_members(al_cdr(Xs), Smap, Tpset, Effset);
            false -> xae_raise("Type error: malformed type argument list")
        end
    end.

%% Shape-only closed-union member check for the !-annotation pass, keeping the nullable `nil` member legal.
xae_validate_union_members_shape(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> case al_null(al_car(Xs)) of
                true -> true;
                false -> xae_validate_type_expr_bangs_in(al_car(Xs), nil, nil)
            end,
            xae_validate_union_members_shape(al_cdr(Xs));
            false -> xae_raise("Type error: malformed type argument list")
        end
    end.

%% Validates every element of a type argument list against declared types, arities, and in-scope type/effect parameters (forbidding nested (values ...)).
xae_validate_type_list(Xs, Smap, Tpset, Effset, Intarg) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xae_validate_type_expr(al_car(Xs), Smap, Tpset, Effset, Intarg, nil),
            xae_validate_type_list(al_cdr(Xs), Smap, Tpset, Effset, Intarg);
            false -> xae_raise("Type error: malformed type argument list")
        end
    end.

%% Strictly validates a surface type expression: !-uniqueness, return-only (values ...), builtin/user/alias arities, fn/eff types, and scoped type params.
xae_validate_type_expr(Texpr, Smap, Tpset, Effset, Intarg, AllowVal) ->
    case (Texpr =:= nil orelse Texpr =:= []) of
        true -> case al_truthy(Intarg) of
            true -> xae_raise("Type error: invalid type argument nil");
            false -> true
        end;
        false -> case is_atom(Texpr) of
            true -> S = string:lowercase(al_str(Texpr)),
            case al_truthy(xae_sym_bang_p(Texpr)) of
                true -> case ((al_len(S) > 1) andalso maps:is_key(al_sym(("__nt_erased:" ++ al_sub(S, 1, al_len(S)))), Smap)) of
                    true -> xae_t21a_validate_qual_sym(nil, al_sub(S, 1, al_len(S)), Smap, Intarg);
                    false -> case al_truthy(Intarg) of
                        true -> xae_raise("Type error: uniqueness annotation ! is only allowed at top level");
                        false -> case (S =:= "!record") of
                            true -> xae_raise("Type error: !record must be applied as (!record (:k T) ...)");
                            false -> xae_check_bang_type(Texpr),
                            true
                        end
                    end
                end;
                false -> case (al_truthy(xae_t21a_sym_amp_p(Texpr)) andalso
                    maps:is_key(al_sym(("__nt_erased:" ++ al_sub(S, 1, al_len(S)))), Smap)) of
                    true -> xae_t21a_validate_qual_sym(true, al_sub(S, 1, al_len(S)), Smap, Intarg);
                    false -> case al_truthy(xae_atomic_type_sym_p(Texpr)) of
                        true -> case (al_truthy(Intarg) andalso ((S =:= "t") orelse (S =:= "nil") orelse (S =:= "_"))) of
                            true -> xae_raise(("Type error: invalid type argument " ++ S));
                            false -> true
                        end;
                        false -> case al_truthy(xae_known_type_sym_p(Texpr)) of
                            true -> xae_raise(("Type error: invalid type expression " ++ S));
                            false -> case maps:is_key(S, Tpset) of
                                true -> true;
                                false -> Ar = xae_lookup_tdecl_arity(S, Smap),
                                case (Ar =:= nil orelse Ar =:= []) of
                                    true -> xae_raise(("Type error: unknown type " ++ S));
                                    false -> case (Ar =:= 0) of
                                        true -> true;
                                        false -> xae_raise(
                                            ("Type error: type " ++ S ++ " expects " ++ al_str(Ar) ++ case (Ar =:= 1) of
                                                true -> " type argument, got 0";
                                                false -> " type arguments, got 0"
                                            end)
                                        )
                                    end
                                end
                            end
                        end
                    end
                end
            end;
            false -> case (is_list(Texpr) andalso Texpr =/= []) of
                true -> case (not ((xae_proper_list_len_loop(Texpr, 0) >= 0) andalso
                    is_atom(al_car(Texpr)) andalso
                    (not al_null(al_car(Texpr))))) of
                    true -> xae_raise(("Type error: invalid type expression " ++ xae_format_sexp(Texpr)));
                    false ->
                        Hd = al_car(Texpr),
                        Args = al_cdr(Texpr),
                        RawH = string:lowercase(al_str(Hd)),
                        Isb = xae_sym_bang_p(Hd),
                        Isa = xae_t21a_sym_amp_p(Hd),
                        IsQnt = case (al_truthy(Isb) orelse al_truthy(Isa)) of
                            true ->
                                ((al_len(RawH) > 1) andalso
                                    maps:is_key(al_sym(("__nt_erased:" ++ al_sub(RawH, 1, al_len(RawH)))), Smap));
                            false -> nil
                        end,
                        S_1 = case al_truthy(IsQnt) of
                            true -> al_sub(RawH, 1, al_len(RawH));
                            false -> case al_truthy(Isb) of
                                true -> xae_check_bang_type(Hd);
                                false -> RawH
                            end
                        end,
                        N = xae_proper_list_len_loop(Args, 0),
                        case al_truthy(IsQnt) of
                            true -> xae_t21a_validate_qual_app(Isa, S_1, Args, Smap, Tpset, Effset, Intarg);
                            false -> case al_truthy(xae_t12_quote_type_p(Texpr)) of
                                true -> xae_t12_chk_singleton(Texpr),
                                true;
                                false -> case al_truthy(xae_t15_record_head_p(S_1)) of
                                    true -> xae_t15_validate_record(Texpr, Smap, Tpset, Effset, Intarg, Isb, 0);
                                    false -> case al_truthy(xae_t12_refine_p(Texpr, Smap, Tpset)) of
                                        true -> xae_t12_validate_refine(Texpr, Smap, Tpset, Effset);
                                        false -> case (al_truthy(Isb) andalso al_truthy(Intarg)) of
                                            true -> xae_raise("Type error: uniqueness annotation ! is only allowed at top level");
                                            false -> case (al_truthy(Isb) andalso (S_1 =:= "vec")) of
                                                true -> case (N =:= 1) of
                                                    true -> xae_validate_type_expr(al_car(Args), Smap, Tpset, Effset, true, nil);
                                                    false -> case al_truthy(xae_vec_len_form_p(Args, N, "!vec")) of
                                                        true -> xae_t21_chk_len_scope(al_car(al_cdr(Args)), Tpset, Texpr),
                                                        xae_validate_type_expr(al_car(Args), Smap, Tpset, Effset, true, nil);
                                                        false -> xae_raise("Type error: !vec expects 1 type argument")
                                                    end
                                                end;
                                                false -> case (al_truthy(Isb) andalso (S_1 =:= "map")) of
                                                    true -> case (not (N =:= 2)) of
                                                        true -> xae_raise("Type error: !map expects 2 type arguments");
                                                        false -> xae_validate_type_list(Args, Smap, Tpset, Effset, true)
                                                    end;
                                                    false -> case (al_truthy(Isb) andalso al_truthy(xae_typed_vec_head_p(S_1))) of
                                                        true -> case al_truthy(xae_typed_vec_len_form_p(Args, N, ("!" ++ S_1))) of
                                                            true -> xae_t21_chk_len_scope(al_car(Args), Tpset, Texpr);
                                                            false -> xae_raise(("Type error: uniqueness annotation !" ++ S_1 ++ " cannot be parameterized"))
                                                        end;
                                                        false -> case al_truthy(Isb) of
                                                            true -> xae_raise(("Type error: uniqueness annotation !" ++ S_1 ++ " cannot be parameterized"));
                                                            false -> case (S_1 =:= "vec") of
                                                                true -> case (N =:= 1) of
                                                                    true -> xae_validate_type_expr(al_car(Args), Smap, Tpset, Effset, true, nil);
                                                                    false -> case al_truthy(xae_vec_len_form_p(Args, N, "vec")) of
                                                                        true -> xae_t21_chk_len_scope(al_car(al_cdr(Args)), Tpset, Texpr),
                                                                        xae_validate_type_expr(al_car(Args), Smap, Tpset, Effset, true, nil);
                                                                        false -> xae_raise("Type error: vec expects 1 type argument")
                                                                    end
                                                                end;
                                                                false -> case al_truthy(xae_typed_vec_head_p(S_1)) of
                                                                    true -> case al_truthy(xae_typed_vec_len_form_p(Args, N, S_1)) of
                                                                        true -> xae_t21_chk_len_scope(al_car(Args), Tpset, Texpr);
                                                                        false -> xae_raise(("Type error: type " ++ S_1 ++ " expects 0 type arguments, got " ++ al_str(N)))
                                                                    end;
                                                                    false -> case ((S_1 =:= "list") orelse (S_1 =:= "pvec") orelse (S_1 =:= "?") orelse (S_1 =:= "future")) of
                                                                        true -> case (not (N =:= 1)) of
                                                                            true -> xae_raise(("Type error: " ++ S_1 ++ " expects 1 type argument"));
                                                                            false -> xae_validate_type_expr(al_car(Args), Smap, Tpset, Effset, true, nil)
                                                                        end;
                                                                        false -> case ((S_1 =:= "map") orelse (S_1 =:= "pair")) of
                                                                            true -> case (not (N =:= 2)) of
                                                                                true -> xae_raise(("Type error: " ++ S_1 ++ " expects 2 type arguments"));
                                                                                false -> xae_validate_type_list(Args, Smap, Tpset, Effset, true)
                                                                            end;
                                                                            false -> case (S_1 =:= "pid") of
                                                                                true -> case (not (N =:= 1)) of
                                                                                    true -> xae_raise("Type error: pid expects 1 type argument");
                                                                                    false -> xae_validate_type_expr(al_car(Args), Smap, Tpset, Effset, true, nil)
                                                                                end;
                                                                                false -> case (S_1 =:= "or") of
                                                                                    true -> case (N < 2) of
                                                                                        true -> xae_raise("Type error: or expects at least 2 type arguments");
                                                                                        false -> case (not al_truthy(xae_union_has_nonnil_p(Args))) of
                                                                                            true -> xae_raise("Type error: union type or cannot contain only nil");
                                                                                            false -> xae_validate_union_members(Args, Smap, Tpset, Effset)
                                                                                        end
                                                                                    end;
                                                                                    false -> case (S_1 =:= "values") of
                                                                                        true -> case (not al_truthy(AllowVal)) of
                                                                                            true -> xae_raise(("Type error: (values ...) is only allowed as a return type, got " ++ xae_format_sexp(Texpr)));
                                                                                            false -> case (N < 1) of
                                                                                                true -> xae_raise("Type error: values expects at least 1 type argument");
                                                                                                false -> xae_validate_type_list(Args, Smap, Tpset, Effset, true)
                                                                                            end
                                                                                        end;
                                                                                        false -> case (S_1 =:= "tuple") of
                                                                                            true -> case (N < 1) of
                                                                                                true -> xae_raise("Type error: tuple expects at least 1 type argument");
                                                                                                false -> xae_validate_type_list(Args, Smap, Tpset, Effset, true)
                                                                                            end;
                                                                                            false -> case (S_1 =:= "struct") of
                                                                                                true -> case ((not (N =:= 1)) orelse (not is_atom(al_car(Args))) orelse al_null(al_car(Args))) of
                                                                                                    true -> xae_raise("Type error: invalid struct type specifier");
                                                                                                    false -> true
                                                                                                end;
                                                                                                false -> case (S_1 =:= "dyn") of
                                                                                                    true -> xae_t18b_validate_dyn_type(Args, Smap, Tpset, Effset);
                                                                                                    false -> case ((S_1 =:= "fn") orelse (S_1 =:= "function")) of
                                                                                                        true -> case (((not (N =:= 2)) andalso (not (N =:= 3))) orelse
                                                                                                            (xae_proper_list_len_loop(al_car(Args), 0) < 0)) of
                                                                                                            true -> xae_raise(("Type error: invalid " ++ S_1 ++ " type specifier"));
                                                                                                            false ->
                                                                                                                xae_validate_type_list(al_car(Args), Smap, Tpset, Effset, true),
                                                                                                                xae_validate_type_expr(al_car(al_cdr(Args)), Smap, Tpset, Effset, true, true),
                                                                                                                case (N =:= 3) of
                                                                                                                    true -> xae_validate_fn_eff(al_nth(2, Args), Effset);
                                                                                                                    false -> true
                                                                                                                end
                                                                                                        end;
                                                                                                        false -> Ar_1 = xae_lookup_tdecl_arity(S_1, Smap),
                                                                                                        case (not (Ar_1 =:= nil orelse Ar_1 =:= [])) of
                                                                                                            true -> case (not (N =:= Ar_1)) of
                                                                                                                true ->
                                                                                                                    xae_raise(
                                                                                                                        ("Type error: type " ++ S_1 ++ " expects " ++ al_str(Ar_1) ++ case (Ar_1 =:= 1) of
                                                                                                                            true -> " type argument, got ";
                                                                                                                            false -> " type arguments, got "
                                                                                                                        end ++ al_str(N))
                                                                                                                    );
                                                                                                                false ->
                                                                                                                    xae_validate_targ_list_pos(
                                                                                                                        Args,
                                                                                                                        xae_lookup_tdecl_params(S_1, Smap),
                                                                                                                        (not al_null(xae_lookup_alias(S_1, Smap))),
                                                                                                                        S_1,
                                                                                                                        Smap,
                                                                                                                        Tpset,
                                                                                                                        Effset
                                                                                                                    )
                                                                                                            end;
                                                                                                            false -> case al_truthy(xae_t15_assoc_proj_valid_p(S_1, Args, Smap, Tpset, Effset)) of
                                                                                                                true -> true;
                                                                                                                false -> case al_truthy(xae_known_type_sym_p(Hd)) of
                                                                                                                    true -> xae_raise(("Type error: type " ++ S_1 ++ " expects 0 type arguments, got " ++ al_str(N)));
                                                                                                                    false -> xae_raise(("Type error: unknown parameterized type " ++ S_1))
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
                end;
                false -> xae_raise(("Type error: invalid type expression " ++ xae_format_sexp(Texpr)))
            end
        end
    end.

%% Builds a simultaneous type-parameter substitution map pairing each formal tparam string with (expanded-type . node-size).
xae_bind_tparam_sub(Tps, Args, Szs, Acc) ->
    case ((Tps =:= nil orelse Tps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> Acc;
        false ->
            xae_bind_tparam_sub(
                al_cdr(Tps),
                al_cdr(Args),
                al_cdr(Szs),
                al_put(Acc, al_car(Tps), al_cons(al_car(Args), al_car(Szs)))
            )
    end.

%% Expands all type aliases across a list of type expressions while threading expanded node sizes and the shared budget.
xae_expand_type_list_in(Xs, Smap, Tpset, Submap, Visiting, Budget, Eacc, Szacc, TotSz) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> {values, lists:reverse(Eacc), lists:reverse(Szacc), TotSz, Budget};
        false ->
            {values, Et, Sz, B1} = xae_expand_type_in(al_car(Xs), Smap, Tpset, Submap, Visiting, Budget),
            xae_expand_type_list_in(
                al_cdr(Xs),
                Smap,
                Tpset,
                Submap,
                Visiting,
                B1,
                al_cons(Et, Eacc),
                al_cons(Sz, Szacc),
                al_wrap((TotSz + Sz))
            )
    end.

%% Substitutes effect parameters across a parenthesized effect list, splicing substituted lists and dropping `()` / `!pure`.
xae_subst_eff_list(Xs, Submap, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> nil;
                false -> lists:reverse(Acc)
            end;
        false ->
            Sv = xae_subst_eff(al_car(Xs), Submap),
            case ((Sv =:= nil orelse Sv =:= []) orelse
                (is_atom(Sv) andalso (string:lowercase(al_str(Sv)) =:= "!pure"))) of
                true -> xae_subst_eff_list(al_cdr(Xs), Submap, Acc);
                false -> case ((is_list(Sv) andalso Sv =/= []) andalso (xae_proper_list_len_loop(Sv, 0) >= 0)) of
                    true -> xae_subst_eff_list(al_cdr(Xs), Submap, xae_rev_append(lists:reverse(Sv), Acc));
                    false -> xae_subst_eff_list(al_cdr(Xs), Submap, al_cons(Sv, Acc))
                end
            end
    end.

%% Substitutes effect arguments for declared effect parameters inside a `(fn (A ...) R eff)` effect clause or effect list,
%% flattening nested capability lists and dropping pure identities (`()`, `!pure`).
xae_subst_eff(Eff, Submap) ->
    case (Eff =:= nil orelse Eff =:= []) of
        true -> nil;
        false -> case (is_atom(Eff) andalso al_truthy(xae_sym_bang_p(Eff))) of
            true -> S = string:lowercase(al_str(Eff)),
            case maps:is_key(S, Submap) of
                true -> al_car(maps:get(S, Submap, nil));
                false -> Eff
            end;
            false -> case ((is_list(Eff) andalso Eff =/= []) andalso (xae_proper_list_len_loop(Eff, 0) >= 0)) of
                true -> xae_subst_eff_list(Eff, Submap, nil);
                false -> Eff
            end
        end
    end.

%% True for one effect item the compiler's xa-fn-eff-syntax-p accepts: `!x` with no `/`, naming a capability, an
%% effect variable or (only when pure-ok) `!pure`, but never a `!vec`-style container sigil.
% -spec xae_alias_eff_item_ok_p(any(), boolean()) -> boolean().
xae_alias_eff_item_ok_p(X, PureOk) ->
    case is_atom(X) of
        true ->
            case (not (X =:= nil orelse X =:= [])) of
                true ->
                    begin
                        Raw = al_str(X),
                        N = al_len(Raw),
                        case (N > 1) of
                            true ->
                                case (al_at(Raw, 0) =:= 33) of
                                    true ->
                                        case (string_find(Raw, "/", 0) < 0) of
                                            true ->
                                                begin
                                                    Low = string:lowercase(al_sub(Raw, 1, N)),
                                                    case (Low =:= "pure") of
                                                        true -> PureOk;
                                                        false ->
                                                            case xae_cap_name_valid_p(Low) of
                                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                _ ->
                                                                    (not al_truthy(xae_type_fbip_base_p(Low)))
                                                            end
                                                    end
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

%% True when every element of an effect list is a non-`!pure` effect item (shape of `(!io !e)`).
% -spec xae_alias_eff_list_ok_p(any()) -> boolean().
xae_alias_eff_list_ok_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case al_truthy(xae_alias_eff_item_ok_p(al_car(Xs), nil)) of
                true ->
                    xae_alias_eff_list_ok_p(al_cdr(Xs));
                false -> nil
            end
        end
    end.

%% Mirror of the compiler's xa-fn-eff-syntax-p: `()`, `!pure`, `!cap`, `!e`, or a proper list of `!cap`/`!e`.
% -spec xae_alias_eff_syntax_p(any()) -> boolean().
xae_alias_eff_syntax_p(Eff) ->
    case (Eff =:= nil orelse Eff =:= []) of
        true -> true;
        false -> case is_atom(Eff) of
            true -> xae_alias_eff_item_ok_p(Eff, true);
            false -> case (is_list(Eff) andalso Eff =/= []) of
                true -> xae_alias_eff_list_ok_p(Eff);
                false -> nil
            end
        end
    end.

%% Substitutes a `(fn (A ...) R eff)` effect clause during alias expansion and, like the compiler's xa-ta-sub-eff,
%% rejects a substituted clause that is no longer effect syntax: `(Wrap2 !pure)` with
%% `(type (Wrap2 !e) (Handler (!io !e)))` leaves `(!io !pure)`, and `(Handler i64)` leaves `i64`.
xae_subst_fn_eff(Eff, Submap) ->
    Se = xae_subst_eff(Eff, Submap),
    case ((Se =:= Eff) orelse al_truthy(xae_alias_eff_syntax_p(Se))) of
        true -> Se;
        false -> xae_raise("Type error: a type alias effect parameter needs an effect argument")
    end.

%% Substitutes effect parameters element by element inside an effect-list type argument such as `(!io !e)`, keeping
%% each bound value verbatim (no splicing and no `!pure` dropping), exactly as the compiler expands alias arguments.
xae_subst_eff_elems(Xs, Submap, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            X = al_car(Xs),
            K = case (is_atom(X) andalso (not (X =:= nil orelse X =:= [])) andalso al_truthy(xae_sym_bang_p(X))) of
                true -> string:lowercase(al_str(X));
                false -> ""
            end,
            xae_subst_eff_elems(
                al_cdr(Xs),
                Submap,
                al_cons(case ((al_len(K) > 0) andalso maps:is_key(K, Submap)) of
                    true -> al_car(maps:get(K, Submap, nil));
                    false -> X
                end, Acc)
            )
    end.

%% Hygienically expands type aliases with simultaneous substitution, cycle detection, and a shared 4096-node budget.
%% A form whose argument list (or `fn` parameter list) is not a proper list is left unexpanded for the caller's
%% validation to report, so an unvalidated annotation such as `(fn i64 str)` never crashes the walker.
xae_expand_type_in(Texpr, Smap, Tpset, Submap, Visiting, Budget) ->
    case (Budget =< 0) of
        true -> xae_raise("Type error: type alias expansion limit exceeded");
        false ->
            B0 = al_wrap((Budget - 1)),
            case (Texpr =:= nil orelse Texpr =:= []) of
                true -> {values, nil, 1, B0};
                false -> case is_atom(Texpr) of
                    true -> case al_truthy(xae_sym_bang_p(Texpr)) of
                        true ->
                            Bs = string:lowercase(al_str(Texpr)),
                            case maps:is_key(Bs, Submap) of
                                true ->
                                    Ent = maps:get(Bs, Submap, nil),
                                    Sz = al_cdr(Ent),
                                    case (Budget < Sz) of
                                        true -> xae_raise("Type error: type alias expansion limit exceeded");
                                        false -> {values, al_car(Ent), Sz, al_wrap((Budget - Sz))}
                                    end;
                                false -> {values, Texpr, 1, B0}
                            end;
                        false ->
                            S = string:lowercase(al_str(Texpr)),
                            case maps:is_key(S, Submap) of
                                true -> Ent_1 = maps:get(S, Submap, nil),
                                Sz_1 = al_cdr(Ent_1),
                                case (Budget < Sz_1) of
                                    true -> xae_raise("Type error: type alias expansion limit exceeded");
                                    false -> {values, al_car(Ent_1), Sz_1, al_wrap((Budget - Sz_1))}
                                end;
                                false -> case maps:is_key(S, Tpset) of
                                    true -> {values, Texpr, 1, B0};
                                    false -> Arec = xae_lookup_alias(S, Smap),
                                    case (Arec =:= nil orelse Arec =:= []) of
                                        true -> {values, Texpr, 1, B0};
                                        false ->
                                            Tps = al_at(Arec, 0),
                                            Rhs = al_at(Arec, 1),
                                            case (not (Tps =:= nil orelse Tps =:= [])) of
                                                true -> Want = xae_proper_list_len_loop(Tps, 0),
                                                xae_raise(
                                                    ("Type error: type " ++ S ++ " expects " ++ al_str(Want) ++ case (Want =:= 1) of
                                                        true -> " type argument, got 0";
                                                        false -> " type arguments, got 0"
                                                    end)
                                                );
                                                false -> case maps:is_key(S, Visiting) of
                                                    true -> xae_raise(("Type error: cyclic type alias " ++ S));
                                                    false -> xae_expand_type_in(Rhs, Smap, #{}, #{}, al_put(Visiting, S, true), B0)
                                                end
                                            end
                                    end
                                end
                            end
                    end;
                    false -> case ((is_list(Texpr) andalso Texpr =/= []) andalso
                        is_atom(al_car(Texpr)) andalso
                        (not al_null(al_car(Texpr)))) of
                        true -> Hd = al_car(Texpr),
                        Args = al_cdr(Texpr),
                        Hs = string:lowercase(al_str(Hd)),
                        case (xae_proper_list_len_loop(Args, 0) < 0) of
                            true -> {values, Texpr, 1, B0};
                            false -> case al_truthy(xae_t12_quote_type_p(Texpr)) of
                                true -> {values, Texpr, 1, B0};
                                false -> case al_truthy(xae_t15_record_form_p(Texpr)) of
                                    true -> xae_t15_expand_record_in(Texpr, Smap, Tpset, Submap, Visiting, B0);
                                    false -> case al_truthy(xae_t12_refine_p(Texpr, Smap, Tpset)) of
                                        true -> {values, Eb, Bsz, B1} = xae_expand_type_in(al_car(Texpr), Smap, Tpset, Submap, Visiting, B0),
                                        {values, xae_t12_refine_merge(Eb, al_car(al_cdr(Texpr)), al_cdr(al_cdr(Texpr)), Smap, Tpset), al_wrap((Bsz + 1)), B1};
                                        false -> case ((Hs =:= "fn") orelse (Hs =:= "function")) of
                                            true -> case (not ((is_list(Args) andalso Args =/= []) andalso (xae_proper_list_len_loop(al_car(Args), 0) >= 0))) of
                                                true -> {values, Texpr, 1, B0};
                                                false -> case (al_pairp(al_cdr(Args)) andalso al_null(al_cdr(al_cdr(Args)))) of
                                                    true -> {values, Eparams, _Pszs, Psz, B1_1} = xae_expand_type_list_in(al_car(Args), Smap, Tpset, Submap, Visiting, B0, nil, nil, 0),
                                                    {values, Eret, Rsz, B2} = xae_expand_type_in(al_car(al_cdr(Args)), Smap, Tpset, Submap, Visiting, B1_1),
                                                    {values, [Hd, Eparams, Eret], al_wrap((1 + al_wrap((Psz + Rsz)))), B2};
                                                    false -> case (al_pairp(al_cdr(Args)) andalso
                                                        al_pairp(al_cdr(al_cdr(Args))) andalso
                                                        al_null(al_cdr(al_cdr(al_cdr(Args))))) of
                                                        true -> {values, Eparams_1, _Pszs_1, Psz_1, B1_2} = xae_expand_type_list_in(al_car(Args), Smap, Tpset, Submap, Visiting, B0, nil, nil, 0),
                                                        {values, Eret_1, Rsz_1, B2_1} = xae_expand_type_in(al_car(al_cdr(Args)), Smap, Tpset, Submap, Visiting, B1_2),
                                                        {values, [Hd, Eparams_1, Eret_1, xae_subst_fn_eff(al_nth(2, Args), Submap)], al_wrap((2 + al_wrap((Psz_1 + Rsz_1)))), B2_1};
                                                        false -> {values, Texpr, 1, B0}
                                                    end
                                                end
                                            end;
                                            false -> case (Hs =:= "?") of
                                                true -> case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                                                    true ->
                                                        {values, Et, Esz, B1_3} = xae_expand_type_in(al_car(Args), Smap, Tpset, Submap, Visiting, B0),
                                                        case ((is_list(Et) andalso Et =/= []) andalso
                                                            is_atom(al_car(Et)) andalso
                                                            (string:lowercase(al_str(al_car(Et))) =:= "?")) of
                                                            true -> {values, Et, Esz, B1_3};
                                                            false -> {values, [Hd, Et], al_wrap((1 + Esz)), B1_3}
                                                        end;
                                                    false -> {values, Texpr, 1, B0}
                                                end;
                                                false -> case (Hs =:= "struct") of
                                                    true -> case ((is_list(Args) andalso Args =/= []) andalso
                                                        al_null(al_cdr(Args)) andalso
                                                        is_atom(al_car(Args))) of
                                                        true ->
                                                            {values, Et_1, Esz_1, B1_4} = xae_expand_type_in(al_car(Args), Smap, Tpset, Submap, Visiting, B0),
                                                            {values, case is_atom(Et_1) of
    true -> [Hd, Et_1];
    false -> Et_1
end, al_wrap((1 + Esz_1)), B1_4};
                                                        false -> {values, Texpr, 1, B0}
                                                    end;
                                                    false -> case (Hs =:= "dyn") of
                                                        true -> xae_t18b_expand_dyn_in(Texpr, Smap, Tpset, Submap, Visiting, B0);
                                                        false -> case (al_truthy(xae_eff_arg_shape_p(Hd)) andalso (not al_truthy(xae_t21a_qual_nt_head_p(Hd, Smap)))) of
                                                            true -> Se = xae_subst_eff_elems(Texpr, Submap, nil),
                                                            Sz_2 = case (is_list(Se) andalso Se =/= []) of
                                                                true -> al_wrap((1 + xae_proper_list_len_loop(Se, 0)));
                                                                false -> 1
                                                            end,
                                                            case (Budget < Sz_2) of
                                                                true -> xae_raise("Type error: type alias expansion limit exceeded");
                                                                false -> {values, Se, Sz_2, al_wrap((Budget - Sz_2))}
                                                            end;
                                                            false -> Arec_1 = case al_truthy(xae_sym_bang_p(Hd)) of
                                                                true -> nil;
                                                                false -> xae_lookup_alias(Hs, Smap)
                                                            end,
                                                            case (Arec_1 =:= nil orelse Arec_1 =:= []) of
                                                                true ->
                                                                    {values, Eargs, _Szs, Asz, B1_5} = xae_expand_type_list_in(Args, Smap, Tpset, Submap, Visiting, B0, nil, nil, 0),
                                                                    {values, al_cons(Hd, Eargs), al_wrap((1 + Asz)), B1_5};
                                                                false ->
                                                                    Tps_1 = al_at(Arec_1, 0),
                                                                    Rhs_1 = al_at(Arec_1, 1),
                                                                    Want_1 = xae_proper_list_len_loop(Tps_1, 0),
                                                                    Got = xae_proper_list_len_loop(Args, 0),
                                                                    case (not (Want_1 =:= Got)) of
                                                                        true ->
                                                                            xae_raise(
                                                                                ("Type error: type " ++ Hs ++ " expects " ++ al_str(Want_1) ++ case (Want_1 =:= 1) of
                                                                                    true -> " type argument, got ";
                                                                                    false -> " type arguments, got "
                                                                                end ++ al_str(Got))
                                                                            );
                                                                        false ->
                                                                            {values, Eargs_1, Eszs, _Asz, B1_6} = xae_expand_type_list_in(Args, Smap, Tpset, Submap, Visiting, B0, nil, nil, 0),
                                                                            case maps:is_key(Hs, Visiting) of
                                                                                true -> xae_raise(("Type error: cyclic type alias " ++ Hs));
                                                                                false ->
                                                                                    xae_expand_type_in(
                                                                                        Rhs_1,
                                                                                        Smap,
                                                                                        #{},
                                                                                        xae_bind_tparam_sub(Tps_1, Eargs_1, Eszs, #{}),
                                                                                        al_put(Visiting, Hs, true),
                                                                                        B1_6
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
                        end;
                        false -> {values, Texpr, 1, B0}
                    end
                end
            end
    end.

%% Entry point expanding all type aliases in a type expression under a bounded 4096-node expansion budget.
xae_expand_type(Texpr, Smap, Tpset, Submap, Visiting) ->
    {values, Et, _Sz, _Rem} = xae_expand_type_in(Texpr, Smap, Tpset, Submap, Visiting, 4096),
    Et.

%% Validates a surface type expression, expands all type aliases, and re-validates the expanded target type with `allow-val`.
%% The written annotation alone is also checked for a refinement binder naming a type parameter (`xae-t12-chk-binder-tp-own`).
xae_validate_and_expand_type_opts(Texpr, Smap, Tpset, Effset, AllowVal) ->
    xae_t12_chk_binder_tp_own(Texpr, Smap, Tpset),
    xae_validate_type_expr(Texpr, Smap, Tpset, Effset, nil, AllowVal),
    Et = xae_expand_type(Texpr, Smap, Tpset, #{}, #{}),
    xae_validate_type_expr(Et, Smap, Tpset, Effset, nil, AllowVal),
    Et.

%% Validates and expands a non-return surface type expression (forbidding top-level or nested `(values ...)`).
xae_validate_and_expand_type(Texpr, Smap, Tpset, Effset) ->
    xae_validate_and_expand_type_opts(Texpr, Smap, Tpset, Effset, nil).

%% Validates and expands a return-position or type-alias RHS type expression (allowing top-level `(values ...)`).
xae_validate_and_expand_ret_type(Texpr, Smap, Tpset, Effset) ->
    xae_validate_and_expand_type_opts(Texpr, Smap, Tpset, Effset, true).

%% Rejects an alias-expanded top-level `(values ...)` type in a parameter, binding, binder, or field annotation (a slot
%% holds exactly one value) with the compiler's `xa-chk-not-values-type` message; returns `et` otherwise.
xae_chk_not_values_type(Et) ->
    case ((is_list(Et) andalso Et =/= []) andalso
        is_atom(al_car(Et)) andalso
        (string:lowercase(al_str(al_car(Et))) =:= "values")) of
        true -> xae_raise(("Type error: (values ...) is only allowed as a return type, got " ++ xae_format_sexp(Et)));
        false -> Et
    end.

%% Validates and expands a lambda/bind parameter type annotation while rejecting top-level ! uniqueness and `(values ...)`.
xae_validate_type_nobang(Texpr, Smap, Tpset, Effset) ->
    case al_truthy(xae_type_has_top_bang_p(Texpr)) of
        true -> xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind");
        false ->
            Et = xae_validate_and_expand_type(Texpr, Smap, Tpset, Effset),
            case al_truthy(xae_type_has_top_bang_p(Et)) of
                true -> xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind");
                false -> Et
            end
    end.

%% Validates and expands a lambda return type annotation (allowing `(values ...)`, rejecting top-level ! uniqueness).
xae_validate_ret_type_nobang(Texpr, Smap, Tpset, Effset) ->
    case al_truthy(xae_type_has_top_bang_p(Texpr)) of
        true -> xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind");
        false ->
            Et = xae_validate_and_expand_ret_type(Texpr, Smap, Tpset, Effset),
            case al_truthy(xae_type_has_top_bang_p(Et)) of
                true -> xae_raise("Type error: uniqueness annotation ! is not supported in lambda/bind");
                false -> Et
            end
    end.

%% Walks elements of a quasiquoted vector literal to validate typed annotations inside depth-0 unquote holes.
xae_validate_qq_vec_types(V, I, N, Depth, Smap, Tpset, Effset) ->
    case (I >= N) of
        true -> true;
        false ->
            xae_validate_qq_types(al_at(V, I), Depth, Smap, Tpset, Effset),
            xae_validate_qq_vec_types(V, al_wrap((I + 1)), N, Depth, Smap, Tpset, Effset)
    end.

%% Walks quasiquote templates (lists and vectors) to validate typed annotations inside depth-0 unquote holes.
xae_validate_qq_types(Form, Depth, Smap, Tpset, Effset) ->
    case (is_tuple(Form) andalso element(1, Form) =:= al_vec) of
        true -> xae_validate_qq_vec_types(Form, 0, al_len(Form), Depth, Smap, Tpset, Effset);
        false -> case (not (is_list(Form) andalso Form =/= [])) of
            true -> true;
            false -> Hd = al_car(Form),
            Tl = al_cdr(Form),
            case (is_atom(Hd) andalso
                al_truthy(begin
                    Hn = string:lowercase(al_str(Hd)),
                    ((Hn =:= "unquote") orelse (Hn =:= "unquote-splicing"))
                end) andalso
                (is_list(Tl) andalso Tl =/= []) andalso
                al_null(al_cdr(Tl))) of
                true -> case (Depth =:= 0) of
                    true -> xae_validate_expr_types(al_car(Tl), Smap, Tpset, Effset);
                    false -> xae_validate_qq_types(al_car(Tl), al_wrap((Depth - 1)), Smap, Tpset, Effset)
                end;
                false -> case (is_atom(Hd) andalso
                    (string:lowercase(al_str(Hd)) =:= "quasiquote") andalso
                    (is_list(Tl) andalso Tl =/= []) andalso
                    al_null(al_cdr(Tl))) of
                    true -> xae_validate_qq_types(al_car(Tl), al_wrap((Depth + 1)), Smap, Tpset, Effset);
                    false -> xae_validate_qq_types(Hd, Depth, Smap, Tpset, Effset),
                    xae_validate_qq_types(Tl, Depth, Smap, Tpset, Effset)
                end
            end
        end
    end.

%% Validates typed annotations across both test and body expressions of every cond clause.
xae_validate_cond_types(Cls, Smap, Tpset, Effset) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> true;
        false ->
            Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true -> xae_validate_exprs_types(Cl, Smap, Tpset, Effset);
                false -> xae_validate_expr_types(Cl, Smap, Tpset, Effset)
            end,
            xae_validate_cond_types(al_cdr(Cls), Smap, Tpset, Effset)
    end.

%% Validates type annotations and initializer expressions across a let/let*/par-let binding list.
xae_validate_let_bnds_types(Bnds, Smap, Tpset, Effset) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> true;
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)) andalso al_null(al_cdr(al_cdr(B)))) of
                true ->
                    Lhs = al_car(B),
                    case ((is_list(Lhs) andalso Lhs =/= []) andalso
                        is_atom(al_car(Lhs)) andalso
                        al_pairp(al_cdr(Lhs)) andalso
                        al_null(al_cdr(al_cdr(Lhs)))) of
                        true -> xae_chk_not_values_type(xae_validate_and_expand_type(al_car(al_cdr(Lhs)), Smap, Tpset, Effset));
                        false -> true
                    end,
                    xae_validate_expr_types(al_car(al_cdr(B)), Smap, Tpset, Effset);
                false -> true
            end,
            xae_validate_let_bnds_types(al_cdr(Bnds), Smap, Tpset, Effset)
    end.

%% Validates typed annotations inside case clause bodies while skipping literal datum keys.
xae_validate_case_types(Cls, Smap, Tpset, Effset) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> true;
        false ->
            Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true -> xae_validate_exprs_types(al_cdr(Cl), Smap, Tpset, Effset);
                false -> true
            end,
            xae_validate_case_types(al_cdr(Cls), Smap, Tpset, Effset)
    end.

%% Validates typed annotations inside match/recv-match guards, bodies, and :after timeouts while skipping patterns.
xae_validate_match_types(Cls, Isrecv, Smap, Tpset, Effset) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> true;
        false ->
            Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true ->
                    Pat = al_car(Cl),
                    Rem = al_cdr(Cl),
                    case (al_truthy(Isrecv) andalso
                        (is_list(Pat) andalso Pat =/= []) andalso
                        is_atom(al_car(Pat)) andalso
                        (string:lowercase(al_str(al_car(Pat))) =:= ":after") andalso
                        al_pairp(al_cdr(Pat))) of
                        true -> xae_validate_expr_types(al_car(al_cdr(Pat)), Smap, Tpset, Effset),
                        xae_validate_exprs_types(Rem, Smap, Tpset, Effset);
                        false -> case ((is_list(Rem) andalso Rem =/= []) andalso
                            is_atom(al_car(Rem)) andalso
                            (string:lowercase(al_str(al_car(Rem))) =:= ":when") andalso
                            al_pairp(al_cdr(Rem))) of
                            true -> xae_t18_walk_pat_dflts(Pat, fun(E) -> xae_validate_expr_types(E, Smap, Tpset, Effset) end),
                            xae_validate_exprs_types(al_cdr(Rem), Smap, Tpset, Effset);
                            false -> xae_t18_walk_pat_dflts(Pat, fun(E_1) -> xae_validate_expr_types(E_1, Smap, Tpset, Effset) end),
                            xae_validate_exprs_types(Rem, Smap, Tpset, Effset)
                        end
                    end;
                false -> true
            end,
            xae_validate_match_types(al_cdr(Cls), Isrecv, Smap, Tpset, Effset)
    end.

%% Recursively validates typed annotations across a list of expressions under the active function tpset and effset.
xae_validate_exprs_types(Exprs, Smap, Tpset, Effset) ->
    case (not (is_list(Exprs) andalso Exprs =/= [])) of
        true -> true;
        false ->
            xae_validate_expr_types(al_car(Exprs), Smap, Tpset, Effset),
            xae_validate_exprs_types(al_cdr(Exprs), Smap, Tpset, Effset)
    end.

%% Walks an expression tree to enforce scoped type/effect parameter and alias validation on nested let/lambda/bind forms.
xae_validate_expr_types(Expr, Smap, Tpset, Effset) ->
    case (not (is_list(Expr) andalso Expr =/= [])) of
        true -> true;
        false ->
            Hd = al_car(Expr),
            Args = al_cdr(Expr),
            case (not is_atom(Hd)) of
                true -> xae_validate_exprs_types(Expr, Smap, Tpset, Effset);
                false ->
                    Hn = string:lowercase(al_str(Hd)),
                    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                        true -> true;
                        false -> case (Hn =:= "quasiquote") of
                            true -> case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                                true -> xae_validate_qq_types(al_car(Args), 0, Smap, Tpset, Effset);
                                false -> true
                            end;
                            false -> case ((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) of
                                true -> case (is_list(Args) andalso Args =/= []) of
                                    true ->
                                        xae_validate_let_bnds_types(al_car(Args), Smap, Tpset, Effset),
                                        xae_validate_exprs_types(al_cdr(Args), Smap, Tpset, Effset);
                                    false -> true
                                end;
                                false -> case (Hn =:= "lambda") of
                                    true -> case (is_list(Args) andalso Args =/= []) of
                                        true ->
                                            _Ps = xae_parse_lambda_bind_params(al_car(Args), "lambda", Smap, Tpset, Effset),
                                            _Pp = xae_t12e_validate_lam_preds(al_car(Args), Smap, Tpset, Effset),
                                            After = al_cdr(Args),
                                            HasRet = ((is_list(After) andalso After =/= []) andalso
                                                is_atom(al_car(After)) andalso
                                                (string:lowercase(al_str(al_car(After))) =:= "->")),
                                            case al_truthy(HasRet) of
                                                true ->
                                                    case (al_pairp(al_cdr(After)) andalso al_pairp(al_cdr(al_cdr(After)))) of
                                                        true ->
                                                            Rr = xae_t12e_split_lam_ret(al_car(al_cdr(After)), Smap, Tpset),
                                                            xae_validate_ret_type_nobang(al_car(Rr), Smap, Tpset, Effset),
                                                            xae_check_ret_values_arity(al_car(Rr), Smap, Tpset),
                                                            case al_null(al_cdr(Rr)) of
                                                                true -> true;
                                                                false -> xae_validate_expr_types(al_cdr(Rr), Smap, Tpset, Effset)
                                                            end,
                                                            xae_validate_exprs_types(al_cdr(al_cdr(After)), Smap, Tpset, Effset);
                                                        false -> xae_raise("lambda -> requires return type and body")
                                                    end;
                                                false -> xae_validate_exprs_types(After, Smap, Tpset, Effset)
                                            end;
                                        false -> true
                                    end;
                                    false -> case ((Hn =:= "mv-let") orelse (Hn =:= "bind")) of
                                        true -> case (is_list(Args) andalso Args =/= []) of
                                            true ->
                                                xae_parse_lambda_bind_params(al_car(Args), Hn, Smap, Tpset, Effset),
                                                xae_validate_exprs_types(al_cdr(Args), Smap, Tpset, Effset);
                                            false -> true
                                        end;
                                        false -> case (Hn =:= "values") of
                                            true -> case (xae_proper_list_len_loop(Args, 0) > 8) of
                                                true -> xae_raise("values: more than 8 return values not supported");
                                                false -> xae_validate_exprs_types(Args, Smap, Tpset, Effset)
                                            end;
                                            false -> case (Hn =:= "case") of
                                                true -> case (is_list(Args) andalso Args =/= []) of
                                                    true ->
                                                        xae_validate_expr_types(al_car(Args), Smap, Tpset, Effset),
                                                        xae_validate_case_types(al_cdr(Args), Smap, Tpset, Effset);
                                                    false -> true
                                                end;
                                                false -> case (Hn =:= "cond") of
                                                    true -> xae_validate_cond_types(Args, Smap, Tpset, Effset);
                                                    false -> case (Hn =:= "match") of
                                                        true -> case (is_list(Args) andalso Args =/= []) of
                                                            true ->
                                                                xae_validate_expr_types(al_car(Args), Smap, Tpset, Effset),
                                                                xae_validate_match_types(al_cdr(Args), nil, Smap, Tpset, Effset);
                                                            false -> true
                                                        end;
                                                        false -> case (Hn =:= "recv-match") of
                                                            true -> xae_validate_match_types(Args, true, Smap, Tpset, Effset);
                                                            false -> case ((Hn =:= "if-some") orelse (Hn =:= "when-some")) of
                                                                true -> xae_t18_validate_some_types(Hn, Args, Smap, Tpset, Effset);
                                                                false -> case ((Hn =:= "if-match") orelse (Hn =:= "when-match")) of
                                                                    true -> xae_t18_validate_ifmatch_types(Hn, Args, Smap, Tpset, Effset);
                                                                    false -> case (Hn =:= "pack-dyn") of
                                                                        true -> xae_t18b_validate_pack_dyn_expr(Args, Smap, Tpset, Effset);
                                                                        false -> case ((Hn =:= "def") orelse
                                                                            (Hn =:= "def-") orelse
                                                                            (Hn =:= "defun") orelse
                                                                            (Hn =:= "defun-local") orelse
                                                                            (Hn =:= "struct") orelse
                                                                            (Hn =:= "defstruct") orelse
                                                                            (Hn =:= "data") orelse
                                                                            (Hn =:= "trait") orelse
                                                                            (Hn =:= "impl") orelse
                                                                            (Hn =:= "export")) of
                                                                            true -> true;
                                                                            false -> xae_validate_exprs_types(Args, Smap, Tpset, Effset)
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

%% Validates typed annotations in top-level expressions (descending into top-level progn) using empty tpset and effset.
xae_validate_top_types(Forms, Smap) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> true;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (not al_null(al_car(F))) andalso
                (string:lowercase(al_str(al_car(F))) =:= "progn") andalso
                al_truthy(xae_proper_list_p(F))) of
                true -> xae_validate_top_types(al_cdr(F), Smap);
                false -> case ((is_list(F) andalso F =/= []) andalso
                    is_atom(al_car(F)) andalso
                    (not al_null(al_car(F))) andalso
                    (string:lowercase(al_str(al_car(F))) =:= "type")) of
                    true -> true;
                    false -> xae_validate_expr_types(F, Smap, #{}, #{})
                end
            end,
            xae_validate_top_types(al_cdr(Forms), Smap)
    end.

%% Lowercases a type symbol and strips any leading '!' uniqueness sigil.
xae_unbang_type_str(Sym) ->
    S = string:lowercase(al_str(Sym)),
    case ((al_len(S) > 1) andalso (al_at(S, 0) =:= 33)) of
        true -> al_sub(S, 1, al_len(S));
        false -> S
    end.

%% Checks that every element of a list is a well-formed type expression.
xae_type_expr_list_p(Xs, Smap, Tpset) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso al_truthy(xae_type_expr_p(al_car(Xs), Smap, Tpset))) of
            true -> xae_type_expr_list_p(al_cdr(Xs), Smap, Tpset);
            false -> nil
        end
    end.

%% Recognizes valid type expressions so return-type refinements (T pred) are not confused with parameterized types.
xae_type_expr_p(Expr, Smap, Tpset) ->
    case is_atom(Expr) of
        true -> S = case al_truthy(xae_t21a_sym_amp_p(Expr)) of
            true -> al_sub(string:lowercase(al_str(Expr)), 1, al_len(al_str(Expr)));
            false -> xae_unbang_type_str(Expr)
        end,
        case xae_atomic_type_sym_p(Expr) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case case al_truthy(xae_sym_bang_p(Expr)) of true -> xae_type_fbip_base_p(S); false -> nil end of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        case maps:is_key(string:lowercase(al_str(Expr)), Tpset) of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                begin
                                    Ar = xae_lookup_tdecl_arity(S, Smap),
                                    ((not (Ar =:= nil orelse Ar =:= [])) andalso (Ar =:= 0))
                                end
                        end
                end
        end;
        false -> case ((is_list(Expr) andalso Expr =/= []) andalso
            (xae_proper_list_len_loop(Expr, 0) >= 0) andalso
            is_atom(al_car(Expr)) andalso
            (not al_null(al_car(Expr))) andalso
            (not (al_car(Expr) =:= true))) of
            true -> Hd = al_car(Expr),
            Args = al_cdr(Expr),
            RawS = string:lowercase(al_str(Hd)),
            IsBang = xae_sym_bang_p(Hd),
            S_1 = xae_unbang_type_str(Hd),
            N = xae_proper_list_len_loop(Args, 0),
            case al_truthy(xae_t12_quote_type_p(Expr)) of
                true -> (not al_null(xae_t12_singleton_name(Expr)));
                false -> case al_truthy(xae_t15_record_head_p(S_1)) of
                    true -> xae_t15_record_type_expr_p(Expr, Smap, Tpset);
                    false -> case al_truthy(xae_t12_refine_p(Expr, Smap, Tpset)) of
                        true -> xae_type_expr_p(al_car(Expr), Smap, Tpset);
                        false -> case (al_truthy(IsBang) andalso (S_1 =:= "vec")) of
                            true -> case ((N =:= 1) orelse ((N =:= 2) andalso al_truthy(xae_vec_len_ok_p(al_car(al_cdr(Args)))))) of
                                true ->
                                    xae_type_expr_p(al_car(Args), Smap, Tpset);
                                false -> nil
                            end;
                            false -> case (al_truthy(IsBang) andalso (S_1 =:= "map")) of
                                true -> case (N =:= 2) of true -> xae_type_expr_list_p(Args, Smap, Tpset); false -> nil end;
                                false -> case (al_truthy(IsBang) andalso al_truthy(xae_typed_vec_head_p(S_1))) of
                                    true -> case (N =:= 1) of true -> xae_vec_len_ok_p(al_car(Args)); false -> nil end;
                                    false -> case ((al_truthy(IsBang) orelse al_truthy(xae_t21a_sym_amp_p(Hd))) andalso
                                        al_truthy(xae_t21a_qual_nt_head_p(Hd, Smap))) of
                                        true -> Nt = al_sub(RawS, 1, al_len(RawS)),
                                        Ar_1 = xae_lookup_tdecl_arity(Nt, Smap),
                                        case (not (Ar_1 =:= nil orelse Ar_1 =:= [])) of
                                            true ->
                                                case (Ar_1 > 0) of
                                                    true ->
                                                        case (N =:= Ar_1) of true -> xae_targ_list_p(Args, Smap, Tpset); false -> nil end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                        false -> case al_truthy(IsBang) of
                                            true -> nil;
                                            false -> case (S_1 =:= "vec") of
                                                true -> case ((N =:= 1) orelse ((N =:= 2) andalso al_truthy(xae_vec_len_ok_p(al_car(al_cdr(Args)))))) of
                                                    true ->
                                                        xae_type_expr_p(al_car(Args), Smap, Tpset);
                                                    false -> nil
                                                end;
                                                false -> case al_truthy(xae_typed_vec_head_p(S_1)) of
                                                    true -> case (N =:= 1) of true -> xae_vec_len_ok_p(al_car(Args)); false -> nil end;
                                                    false -> case ((S_1 =:= "list") orelse (S_1 =:= "pvec") orelse (S_1 =:= "?") orelse (S_1 =:= "future")) of
                                                        true -> case (N =:= 1) of true -> xae_type_expr_p(al_car(Args), Smap, Tpset); false -> nil end;
                                                        false -> case ((S_1 =:= "map") orelse (S_1 =:= "pair")) of
                                                            true -> case (N =:= 2) of true -> xae_type_expr_list_p(Args, Smap, Tpset); false -> nil end;
                                                            false -> case (S_1 =:= "pid") of
                                                                true -> case (N =:= 1) of true -> xae_type_expr_p(al_car(Args), Smap, Tpset); false -> nil end;
                                                                false -> case (S_1 =:= "or") of
                                                                    true -> case (N >= 2) of
                                                                        true ->
                                                                            case al_truthy(xae_union_has_nonnil_p(Args)) of
                                                                                true ->
                                                                                    xae_type_expr_list_p(xae_union_nonnil_members(Args, nil), Smap, Tpset);
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                    false -> case ((S_1 =:= "values") orelse (S_1 =:= "tuple")) of
                                                                        true -> case (N >= 1) of true -> xae_type_expr_list_p(Args, Smap, Tpset); false -> nil end;
                                                                        false -> case (S_1 =:= "struct") of
                                                                            true -> case (N =:= 1) of true -> xae_type_expr_p(al_car(Args), Smap, Tpset); false -> nil end;
                                                                            false -> case (S_1 =:= "dyn") of
                                                                                true -> xae_t18b_dyn_type_expr_p(Args, Smap, Tpset);
                                                                                false -> case ((S_1 =:= "fn") orelse (S_1 =:= "function")) of
                                                                                    true -> case ((N =:= 2) orelse ((N =:= 3) andalso al_truthy(xae_fn_eff_shape_p(al_nth(2, Args))))) of
                                                                                        true ->
                                                                                            case (xae_proper_list_len_loop(al_car(Args), 0) >= 0) of
                                                                                                true ->
                                                                                                    case al_truthy(xae_type_expr_list_p(al_car(Args), Smap, Tpset)) of
                                                                                                        true ->
                                                                                                            xae_type_expr_p(al_car(al_cdr(Args)), Smap, Tpset);
                                                                                                        false -> nil
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                    false -> Ar_2 = xae_lookup_tdecl_arity(RawS, Smap),
                                                                                    case case (not (Ar_2 =:= nil orelse Ar_2 =:= [])) of
                                                                                        true ->
                                                                                            case (Ar_2 > 0) of
                                                                                                true ->
                                                                                                    case (N =:= Ar_2) of true -> xae_targ_list_p(Args, Smap, Tpset); false -> nil end;
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end of
                                                                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                                                        _ ->
                                                                                            xae_t15_assoc_proj_shape_p(RawS, Args, Smap, Tpset)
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
    end.

%% Shape check for the arguments of a user-declared parameterized type, allowing effect arguments
%% (`!io`, `!pure`, `!e`, and on aliases `()` / `(!io !fs)`) in effect-parameter positions.
% -spec xae_targ_list_p(any(), any(), any()) -> boolean().
xae_targ_list_p(Xs, Smap, Tpset) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            (al_null(al_car(Xs)) orelse
                al_truthy(xae_eff_arg_shape_p(al_car(Xs))) orelse
                al_truthy(xae_eff_list_shape_p(al_car(Xs))) orelse
                al_truthy(xae_type_expr_p(al_car(Xs), Smap, Tpset)))) of
            true -> xae_targ_list_p(al_cdr(Xs), Smap, Tpset);
            false -> nil
        end
    end.

%% Explicit-stack walk checking whether a return-annotation subform contains an unquoted reference to result.
xae_ret_mentions_result_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Expr = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_atom(Expr) andalso (not (Expr =:= nil orelse Expr =:= []))) of
                true -> case (string:lowercase(al_str(Expr)) =:= "result") of
                    true -> true;
                    false -> xae_ret_mentions_result_loop(Rem)
                end;
                false -> case (is_list(Expr) andalso Expr =/= []) of
                    true -> Hd = al_car(Expr),
                    case (is_atom(Hd) andalso
                        (not (Hd =:= nil orelse Hd =:= [])) andalso
                        al_truthy(begin
                            Hn = string:lowercase(al_str(Hd)),
                            ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit"))
                        end)) of
                        true -> xae_ret_mentions_result_loop(Rem);
                        false -> xae_ret_mentions_result_loop([Hd | al_cons(al_cdr(Expr), Rem)])
                    end;
                    false -> xae_ret_mentions_result_loop(Rem)
                end
            end
    end.

%% Detects whether a return-annotation subform mentions result, distinguishing refinement predicates from type args.
xae_ret_mentions_result_p(Expr) ->
    xae_ret_mentions_result_loop([Expr]).

%% Recognizes known refinement predicate head operators to distinguish (list (= x 999)) from invalid (vec (Bogus)).
xae_ret_pred_head_p(P0) ->
    case (is_list(P0) andalso P0 =/= []) of
        true ->
            case is_atom(al_car(P0)) of
                true ->
                    case (not al_null(al_car(P0))) of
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
                                    (S =:= "f64<=") orelse
                                    (S =:= "f64>=") orelse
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
            end;
        false -> nil
    end.

%% True when a form is headed by the symbol `or`, which spells both a closed union type and a predicate disjunction.
% -spec xae_or_head_p(any()) -> boolean().
xae_or_head_p(P0) ->
    ((is_list(P0) andalso P0 =/= []) andalso
        is_atom(al_car(P0)) andalso
        (not al_null(al_car(P0))) andalso
        (string:lowercase(al_str(al_car(P0))) =:= "or")).

%% True when every member of a closed union's member list reads as a union member type: `nil` (nullability), a
%% nested closed union per `xae-or-type-expr-p`, or a well-formed type expression.
% -spec xae_or_members_type_p(any(), any(), any()) -> boolean().
xae_or_members_type_p(Xs, Smap, Tpset) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case al_null(al_car(Xs)) of
                true -> xae_or_members_type_p(al_cdr(Xs), Smap, Tpset);
                false -> case al_truthy(xae_or_head_p(al_car(Xs))) of
                    true -> case al_truthy(xae_or_type_expr_p(al_car(Xs), Smap, Tpset)) of
                        true ->
                            xae_or_members_type_p(al_cdr(Xs), Smap, Tpset);
                        false -> nil
                    end;
                    false -> case al_truthy(xae_type_expr_p(al_car(Xs), Smap, Tpset)) of
                        true -> xae_or_members_type_p(al_cdr(Xs), Smap, Tpset);
                        false -> nil
                    end
                end
            end
        end
    end.

%% True for a closed-union type expression, so a `-> (list (or i64 str))` annotation is never mistaken for a
%% `(T pred)` return refinement just because `or` also heads refinement predicates. As in the compiler, `nil` members
%% count, so an all-`nil` union such as `(or nil nil)` reads as a union type and type validation rejects it.
% -spec xae_or_type_expr_p(any(), any(), any()) -> boolean().
xae_or_type_expr_p(P0, Smap, Tpset) ->
    case al_truthy(xae_or_head_p(P0)) of
        true ->
            case (xae_proper_list_len_loop(al_cdr(P0), 0) >= 2) of
                true ->
                    xae_or_members_type_p(al_cdr(P0), Smap, Tpset);
                false -> nil
            end;
        false -> nil
    end.

%% Separates a declared return type from an optional refinement predicate attached to a -> annotation: a Wave-T12
%% refinement (an alias such as `Port` or an inline `(i64 r (>= r 0))`) first, then the pre-T12 `(T pred)` shape,
%% whose refined alias base contributes its own predicates too.
xae_split_ret_refinement(Rawret, Smap, Tpset) ->
    T12 = xae_t12_ret_refine(Rawret, Smap, Tpset),
    case (T12 =:= nil orelse T12 =:= []) of
        true -> xae_t12_ret_alias2(xae_split_ret_refinement_tp(Rawret, Smap, Tpset), Smap, Tpset);
        false -> T12
    end.

%% Separates a declared return type from an optional refinement predicate (T pred) attached to -> annotations. A quoted
%% datum is a singleton type, never a predicate, as the compiler's `xa-split-ret-refinement-tp` reads it, and neither is
%% an element type reaching a refinement spec (`xae-t12-ctr-spec-p`), even one reading `result`.
xae_split_ret_refinement_tp(Rawret, Smap, Tpset) ->
    case ((is_list(Rawret) andalso Rawret =/= []) andalso (xae_proper_list_len_loop(Rawret, 0) =:= 2)) of
        true ->
            T0 = al_car(Rawret),
            P0 = al_car(al_cdr(Rawret)),
            ResTp = maps:is_key("result", Tpset),
            ResTy = begin
                Ar = xae_lookup_tdecl_arity("result", Smap),
                ((not (Ar =:= nil orelse Ar =:= [])) andalso (Ar =:= 0))
            end,
            T0NonAtomic = case is_atom(T0) of
                true ->
                    case (not (T0 =:= nil orelse T0 =:= [])) of
                        true ->
                            begin
                                Ts = string:lowercase(al_str(T0)),
                                ((Ts =:= "values") orelse
                                    (Ts =:= "fn") orelse
                                    (Ts =:= "function") orelse
                                    (Ts =:= "struct") orelse
                                    (Ts =:= "?") orelse
                                    (Ts =:= "tuple"))
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            HasRes = case (not al_truthy(ResTp)) of true -> xae_ret_mentions_result_p(P0); false -> nil end,
            case ((not al_truthy(ResTp)) andalso
                (not al_truthy(ResTy)) andalso
                (not al_truthy(T0NonAtomic)) andalso
                (P0 =:= result)) of
                true -> al_cons(T0, P0);
                false -> case ((not (is_list(P0) andalso P0 =/= [])) orelse al_truthy(xae_t12_quote_type_p(P0))) of
                    true -> [Rawret];
                    false -> case (is_atom(T0) andalso (not (T0 =:= nil orelse T0 =:= []))) of
                        true -> Ts_1 = string:lowercase(al_str(T0)),
                        case ((Ts_1 =:= "values") orelse
                            (Ts_1 =:= "fn") orelse
                            (Ts_1 =:= "function") orelse
                            (Ts_1 =:= "struct") orelse
                            (Ts_1 =:= "?") orelse
                            (Ts_1 =:= "tuple")) of
                            true -> [Rawret];
                            false -> case ((Ts_1 =:= "list") orelse
                                (Ts_1 =:= "vec") orelse
                                (Ts_1 =:= "pvec") orelse
                                (Ts_1 =:= "!vec") orelse
                                (Ts_1 =:= "map") orelse
                                (Ts_1 =:= "!map") orelse
                                (Ts_1 =:= "pair") orelse
                                (Ts_1 =:= "future")) of
                                true -> case ((al_truthy(HasRes) orelse
                                        (al_truthy(xae_ret_pred_head_p(P0)) andalso
                                            (not al_truthy(xae_or_type_expr_p(P0, Smap, Tpset))))) andalso
                                    (not al_truthy(xae_t12_ctr_spec_p(Rawret, Smap, Tpset)))) of
                                    true -> al_cons(T0, P0);
                                    false -> [Rawret]
                                end;
                                false -> Ar_1 = xae_lookup_tdecl_arity(Ts_1, Smap),
                                case ((not (Ar_1 =:= nil orelse Ar_1 =:= [])) andalso (Ar_1 > 0)) of
                                    true -> case ((Ar_1 =:= 1) andalso
                                        (not al_truthy(HasRes)) andalso
                                        al_truthy(xae_type_expr_p(P0, Smap, Tpset))) of
                                        true -> [Rawret];
                                        false -> case al_truthy(HasRes) of
                                            true -> al_cons(T0, P0);
                                            false -> [Rawret]
                                        end
                                    end;
                                    false -> case al_truthy(xae_type_expr_p(Rawret, Smap, Tpset)) of
                                        true -> [Rawret];
                                        false -> al_cons(T0, P0)
                                    end
                                end
                            end
                        end;
                        false -> al_cons(T0, P0)
                    end
                end
            end;
        false -> [Rawret]
    end.

%% Validates lowercase capability names against Alien's supported capability set.
xae_cap_name_valid_p(Low) ->
    ((Low =:= "io") orelse
        (Low =:= "fs-ro") orelse
        (Low =:= "fs-rw") orelse
        (Low =:= "fs") orelse
        (Low =:= "net") orelse
        (Low =:= "exec") orelse
        (Low =:= "actors") orelse
        (Low =:= "jit") orelse
        (Low =:= "try") orelse
        (Low =:= "dyn") orelse
        (Low =:= "ffi")).

%% Validates a single !cap or declared !e annotation on a def header, rejecting the removed !pure annotation.
xae_check_one_cap(Sym, Effset) ->
    case (not is_atom(Sym)) of
        true -> xae_raise(("Unknown capability annotation: " ++ xae_format_sexp(Sym)));
        false ->
            Raw = al_str(Sym),
            case ((al_len(Raw) < 2) orelse (not (al_at(Raw, 0) =:= 33))) of
                true -> xae_raise(("Unknown capability annotation: " ++ Raw));
                false ->
                    LowFull = string:lowercase(Raw),
                    Low = al_sub(LowFull, 1, al_len(LowFull)),
                    case (Low =:= "pure") of
                        true -> xae_raise("Capability error: functions are pure by default; !pure is removed");
                        false -> case al_truthy(xae_cap_name_valid_p(Low)) of
                            true -> Low;
                            false -> case maps:is_key(LowFull, Effset) of
                                true -> LowFull;
                                false -> xae_raise(("Unknown capability annotation: " ++ Raw))
                            end
                        end
                    end
            end
    end.

%% Validates every capability or declared effect-variable symbol inside a parenthesized (!cap1 !e ...) clause.
xae_check_cap_list_loop(Xs, Effset) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> xae_raise("Unknown capability annotation: invalid capability list");
            false -> xae_check_one_cap(al_car(Xs), Effset),
            xae_check_cap_list_loop(al_cdr(Xs), Effset)
        end
    end.

%% Validates either a single capability/effect-var symbol or a list of them on a function definition.
xae_check_cap_spec(C0, Effset) ->
    case is_atom(C0) of
        true -> xae_check_one_cap(C0, Effset),
        true;
        false -> case (is_list(C0) andalso C0 =/= []) of
            true -> xae_check_cap_list_loop(C0, Effset);
            false -> xae_raise("Unknown capability annotation: invalid capability spec")
        end
    end.

%% Consumes and validates an optional capability/effect-var specification immediately before a function's contracts/body.
xae_split_defun_cap(Rest, Effset) ->
    case ((is_list(Rest) andalso Rest =/= []) andalso al_pairp(al_cdr(Rest))) of
        true ->
            C0 = al_car(Rest),
            case (al_truthy(xae_sym_bang_p(C0)) orelse
                ((is_list(C0) andalso C0 =/= []) andalso al_truthy(xae_sym_bang_p(al_car(C0))))) of
                true ->
                    xae_check_cap_spec(C0, Effset),
                    al_cdr(Rest);
                false -> Rest
            end;
        false -> Rest
    end.

%% Tail-recursively prepends reversed list elements onto a target list.
% -spec xae_rev_append(list(A), list(A)) -> list(A).
xae_rev_append(Rxs, Tail) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Tail;
        false -> xae_rev_append(al_cdr(Rxs), al_cons(al_car(Rxs), Tail))
    end.

%% Peels leading (requires ...), (ensures ...), and (decreases ...) clauses off a function body.
xae_split_contracts_loop(Forms, ReqsRev, EnsRev, DecsRev) ->
    case ((is_list(Forms) andalso Forms =/= []) andalso
        al_pairp(al_cdr(Forms)) andalso
        al_pairp(al_car(Forms)) andalso
        is_atom(al_car(al_car(Forms)))) of
        true ->
            Hd = string:lowercase(al_str(al_car(al_car(Forms)))),
            Tail = al_cdr(al_car(Forms)),
            case ((Hd =:= "requires") orelse (Hd =:= "ensures") orelse (Hd =:= "decreases")) of
                true -> case (not al_truthy(xae_proper_list_p(Tail))) of
                    true -> xae_raise("Malformed expression: improper argument list");
                    false -> case (Hd =:= "requires") of
                        true -> xae_split_contracts_loop(al_cdr(Forms), xae_rev_append(Tail, ReqsRev), EnsRev, DecsRev);
                        false -> case (Hd =:= "ensures") of
                            true -> xae_split_contracts_loop(al_cdr(Forms), ReqsRev, xae_rev_append(Tail, EnsRev), DecsRev);
                            false -> xae_split_contracts_loop(al_cdr(Forms), ReqsRev, EnsRev, xae_rev_append(Tail, DecsRev))
                        end
                    end
                end;
                false -> al_vec([lists:reverse(ReqsRev), lists:reverse(EnsRev), lists:reverse(DecsRev), Forms])
            end;
        false -> al_vec([lists:reverse(ReqsRev), lists:reverse(EnsRev), lists:reverse(DecsRev), Forms])
    end.

%% Recognizes the &rest marker that introduces a function's rest parameter in a def/def-/lambda parameter list.
% -spec xae_rest_marker_p(any()) -> boolean().
xae_rest_marker_p(X) ->
    (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        (string:lowercase(al_str(X)) =:= "&rest")).

%% Checks whether an alias-expanded type expression is a list type, the only annotation a typed &rest binder accepts.
% -spec xae_list_type_p(any()) -> boolean().
xae_list_type_p(Texpr) ->
    case is_atom(Texpr) of
        true -> ((not (Texpr =:= nil orelse Texpr =:= [])) andalso (string:lowercase(al_str(Texpr)) =:= "list"));
        false -> case ((is_list(Texpr) andalso Texpr =/= []) andalso
            is_atom(al_car(Texpr)) andalso
            (not al_null(al_car(Texpr)))) of
            true -> ((string:lowercase(al_str(al_car(Texpr))) =:= "list") andalso
                al_pairp(al_cdr(Texpr)) andalso
                al_null(al_cdr(al_cdr(Texpr))));
            false -> nil
        end
    end.

%% Validates a typed &rest binder's annotation: !unique is rejected outright and the expanded type must stay a list type,
%% so the collected rest arguments always keep their (list T) representation.
% -spec xae_validate_rest_type(any(), any(), string(), any(), any(), any()) -> any().
xae_validate_rest_type(Texpr, Nm, Who, Smap, Tpset, Effset) ->
    case al_truthy(xae_type_has_top_bang_p(Texpr)) of
        true -> xae_raise(("Type error: &rest parameter " ++ al_str(Nm) ++ " in " ++ Who ++ " cannot be a !unique type"));
        false ->
            Et = xae_validate_and_expand_type(Texpr, Smap, Tpset, Effset),
            case al_truthy(xae_list_type_p(Et)) of
                true -> Et;
                false -> xae_raise(("Type error: &rest parameter annotation must be a list type (" ++ al_str(Nm) ++ " in " ++ Who ++ ")"))
            end
    end.

%% Extracts the single binder that must close a parameter list after &rest, validating a typed
%% (xs (list T)) annotation plus, where the caller admits inline refinements as AOT does, a trailing
%% (xs (list T) pred) predicate; returns the binder name and that predicate (nil when unrefined).
% -spec xae_parse_rest_binder(any(), string(), any(), any(), any(), any()) -> any().
xae_parse_rest_binder(Xs, Who, Smap, Tpset, Effset, AllowPred) ->
    case ((not (is_list(Xs) andalso Xs =/= [])) orelse (not al_null(al_cdr(Xs)))) of
        true -> xae_raise(("Invalid &rest parameter in " ++ Who ++ ": &rest expects exactly one trailing parameter"));
        false ->
            P = al_car(Xs),
            case (is_atom(P) andalso
                (not (P =:= nil orelse P =:= [])) andalso
                (not al_truthy(xae_rest_marker_p(P)))) of
                true -> {values, P, nil};
                false -> case ((is_list(P) andalso P =/= []) andalso
                    is_atom(al_car(P)) andalso
                    (not al_null(al_car(P))) andalso
                    al_pairp(al_cdr(P)) andalso
                    al_null(al_cdr(al_cdr(P))) andalso
                    (not al_truthy(xae_rest_marker_p(al_car(P))))) of
                    true -> xae_validate_rest_type(al_car(al_cdr(P)), al_car(P), Who, Smap, Tpset, Effset),
                    {values, al_car(P), nil};
                    false -> case (al_truthy(AllowPred) andalso
                        (is_list(P) andalso P =/= []) andalso
                        is_atom(al_car(P)) andalso
                        (not al_null(al_car(P))) andalso
                        al_pairp(al_cdr(P)) andalso
                        al_pairp(al_cdr(al_cdr(P))) andalso
                        al_null(al_cdr(al_cdr(al_cdr(P)))) andalso
                        (not al_truthy(xae_rest_marker_p(al_car(P))))) of
                        true -> xae_validate_rest_type(al_car(al_cdr(P)), al_car(P), Who, Smap, Tpset, Effset),
                        {values, al_car(P), al_nth(2, P)};
                        false -> xae_raise(
                            ("Invalid &rest parameter in " ++ Who ++ ": expects symbol or (name (list T))" ++ case al_truthy(AllowPred) of
                                true -> " or (name (list T) pred)";
                                false -> ""
                            end)
                        )
                    end
                end
            end
    end.

%% Strips type annotations from parameter or field declarations while validating and expanding types in scope.
% -spec xae_strip_param_types_loop(any(), string(), xae_sym_map(), xae_str_set(), xae_sym_list()) -> xae_sym_list().
xae_strip_param_types_loop(Xs, Who, Smap, Tpset, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> P = al_car(Xs),
            case is_atom(P) of
                true -> xae_strip_param_types_loop(al_cdr(Xs), Who, Smap, Tpset, al_cons(P, Acc));
                false -> case ((is_list(P) andalso P =/= []) andalso
                    is_atom(al_car(P)) andalso
                    al_pairp(al_cdr(P)) andalso
                    al_null(al_cdr(al_cdr(P)))) of
                    true -> xae_chk_not_values_type(xae_validate_and_expand_type(al_car(al_cdr(P)), Smap, Tpset, Tpset)),
                    xae_strip_param_types_loop(al_cdr(Xs), Who, Smap, Tpset, al_cons(al_car(P), Acc));
                    false -> xae_raise((Who ++ " expects symbol or (name type), got " ++ xae_format_sexp(P)))
                end
            end;
            false -> xae_raise((Who ++ " expects proper list"))
        end
    end.

%% Extracts bare parameter/field symbol names from an optionally typed declaration list.
% -spec xae_strip_param_types(any(), string(), xae_sym_map(), xae_str_set()) -> xae_sym_list().
xae_strip_param_types(Xs, Who, Smap, Tpset) ->
    xae_strip_param_types_loop(Xs, Who, Smap, Tpset, nil).

%% Parses def parameters of shape x, (x T), or refined (x T pred), validating types/effects and collecting inline requires;
%% returns #(params reqs rest-idx) where rest-idx is the 0-based fixed-param count or -1 when non-variadic.
% -spec xae_parse_params_with_reqs_loop(any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xae_parse_params_with_reqs_loop(Xs, Who, Smap, Tpset, Effset, Pacc, Racc, Idx) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_vec([lists:reverse(Pacc), lists:reverse(Racc), -1]);
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> P = al_car(Xs),
            case al_truthy(xae_rest_marker_p(P)) of
                true -> {values, Rnm, Rpred} = xae_parse_rest_binder(al_cdr(Xs), Who, Smap, Tpset, Effset, true),
                al_vec([
                    lists:reverse(al_cons(Rnm, Pacc)),
                    lists:reverse(case (Rpred =:= nil orelse Rpred =:= []) of
                        true -> Racc;
                        false -> al_cons(Rpred, Racc)
                    end),
                    Idx
                ]);
                false -> case is_atom(P) of
                    true -> xae_parse_params_with_reqs_loop(
                        al_cdr(Xs),
                        Who,
                        Smap,
                        Tpset,
                        Effset,
                        al_cons(P, Pacc),
                        Racc,
                        al_wrap((Idx + 1))
                    );
                    false -> case ((is_list(P) andalso P =/= []) andalso
                        is_atom(al_car(P)) andalso
                        al_pairp(al_cdr(P)) andalso
                        al_null(al_cdr(al_cdr(P)))) of
                        true -> xae_chk_not_values_type(xae_validate_and_expand_type(al_car(al_cdr(P)), Smap, Tpset, Effset)),
                        xae_parse_params_with_reqs_loop(
                            al_cdr(Xs),
                            Who,
                            Smap,
                            Tpset,
                            Effset,
                            al_cons(al_car(P), Pacc),
                            xae_rev_append(xae_t12_preds_for(al_car(al_cdr(P)), Smap, Tpset, al_car(P)), Racc),
                            al_wrap((Idx + 1))
                        );
                        false -> case ((is_list(P) andalso P =/= []) andalso
                            is_atom(al_car(P)) andalso
                            al_pairp(al_cdr(P)) andalso
                            al_pairp(al_cdr(al_cdr(P))) andalso
                            al_null(al_cdr(al_cdr(al_cdr(P))))) of
                            true -> xae_chk_not_values_type(xae_validate_and_expand_type(al_car(al_cdr(P)), Smap, Tpset, Effset)),
                            xae_parse_params_with_reqs_loop(
                                al_cdr(Xs),
                                Who,
                                Smap,
                                Tpset,
                                Effset,
                                al_cons(al_car(P), Pacc),
                                al_cons(al_nth(2, P), xae_rev_append(xae_t12_preds_for(al_car(al_cdr(P)), Smap, Tpset, al_car(P)), Racc)),
                                al_wrap((Idx + 1))
                            );
                            false -> case ((is_list(P) andalso P =/= []) andalso (not al_truthy(xae_proper_list_p(P)))) of
                                true -> xae_raise("Malformed expression: improper argument list");
                                false -> xae_raise("Invalid parameter specification")
                            end
                        end
                    end
                end
            end;
            false -> xae_raise("Malformed argument list")
        end
    end.

%% Parses lambda/bind/mv-let binders (bare non-nil symbol or (var Type)), rejecting duplicates, malformed entries, and ! unique types;
%% returns (params . rest-idx) where rest-idx is the fixed-param count before &rest or -1 when non-variadic.
% -spec xae_parse_lambda_bind_params_loop(any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xae_parse_lambda_bind_params_loop(Xs, Who, Smap, Tpset, Effset, Seen, Acc, Idx) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Acc), -1);
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> P = al_car(Xs),
            case (al_truthy(xae_rest_marker_p(P)) andalso (Who =:= "lambda")) of
                true -> {values, Rnm, _Rpred} = xae_parse_rest_binder(al_cdr(Xs), Who, Smap, Tpset, Effset, nil),
                Nm = Rnm,
                Key = string:lowercase(al_str(Nm)),
                case maps:is_key(Key, Seen) of
                    true -> xae_raise(("Duplicate parameter " ++ al_str(Nm) ++ " in " ++ Who));
                    false -> al_cons(lists:reverse(al_cons(Nm, Acc)), Idx)
                end;
                false -> case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                    true -> Key_1 = string:lowercase(al_str(P)),
                    case maps:is_key(Key_1, Seen) of
                        true ->
                            xae_raise(
                                ("Duplicate " ++ case (Who =:= "lambda") of
                                    true -> "parameter ";
                                    false -> "variable "
                                end ++ al_str(P) ++ " in " ++ Who)
                            );
                        false ->
                            xae_parse_lambda_bind_params_loop(
                                al_cdr(Xs),
                                Who,
                                Smap,
                                Tpset,
                                Effset,
                                al_put(Seen, Key_1, true),
                                al_cons(P, Acc),
                                al_wrap((Idx + 1))
                            )
                    end;
                    false -> case ((is_list(P) andalso P =/= []) andalso
                        is_atom(al_car(P)) andalso
                        (not al_null(al_car(P))) andalso
                        al_pairp(al_cdr(P)) andalso
                        (al_null(al_cdr(al_cdr(P))) orelse
                            ((Who =:= "lambda") andalso
                                al_pairp(al_cdr(al_cdr(P))) andalso
                                al_null(al_cdr(al_cdr(al_cdr(P)))) andalso
                                al_pairp(al_nth(2, P))))) of
                        true -> Nm_1 = al_car(P),
                        Key_2 = string:lowercase(al_str(Nm_1)),
                        case maps:is_key(Key_2, Seen) of
                            true ->
                                xae_raise(
                                    ("Duplicate " ++ case (Who =:= "lambda") of
                                        true -> "parameter ";
                                        false -> "variable "
                                    end ++ al_str(Nm_1) ++ " in " ++ Who)
                                );
                            false ->
                                xae_chk_not_values_type(xae_validate_type_nobang(al_car(al_cdr(P)), Smap, Tpset, Effset)),
                                xae_parse_lambda_bind_params_loop(
                                    al_cdr(Xs),
                                    Who,
                                    Smap,
                                    Tpset,
                                    Effset,
                                    al_put(Seen, Key_2, true),
                                    al_cons(Nm_1, Acc),
                                    al_wrap((Idx + 1))
                                )
                        end;
                        false -> xae_raise((Who ++ " expects symbol or (name type), got " ++ xae_format_sexp(P)))
                    end
                end
            end;
            false -> xae_raise((Who ++ " expects proper list"))
        end
    end.

%% Extracts validated bare binder symbol names plus the &rest fixed-param count (-1 when non-variadic) from a lambda param list.
xae_parse_lambda_params_rest(Xs, Who, Smap, Tpset, Effset) ->
    xae_parse_lambda_bind_params_loop(Xs, Who, Smap, Tpset, Effset, #{}, nil, 0).

%% Extracts validated bare binder symbol names from a lambda, bind, or mv-let parameter list.
xae_parse_lambda_bind_params(Xs, Who, Smap, Tpset, Effset) ->
    al_car(xae_parse_lambda_params_rest(Xs, Who, Smap, Tpset, Effset)).

%% Extracts parameter names, inline refinement predicates, and &rest fixed-param count from a function parameter list.
xae_parse_params_with_reqs(Xs, Who, Smap, Tpset, Effset) ->
    xae_parse_params_with_reqs_loop(Xs, Who, Smap, Tpset, Effset, nil, nil, 0).

%% Runtime type descriptors (mirror of the compiler's normalised types):
%%   0 any / 1 i64 (fixnum) / "i64raw" (raw all-i64 struct field: any int64)
%%   "int" exact integer (fixnum or BigInt) / "num" any number (fixnum, BigInt or f64)
%%   "f64" "bool" "str" "sym" "slice" "f64-vec" "i64-vec" "f32-vec" "i32-vec"
%%   "u8-vec" "vec" "pvec" "map" "pid" "pair" "list" "fn" "future" "strbuf"
%%   "tup:<N>" fixed-length tuple / "opt:<inner>" nullable type
%%   (name-sym . dtype-key-sym)  struct / data type reference
%% Constructs the (name-sym . __dtype:name) runtime type descriptor pair for struct/ADT checks.
% -spec xae_struct_pt(string()) -> {atom(), atom()}.
xae_struct_pt(S) ->
    al_cons(al_sym(S), al_sym(("__dtype:" ++ S))).

%% Normalizes a lowercase atomic type name into the evaluator's compact runtime type descriptor.
xae_norm_sym_type(S) ->
    case ((S =:= "any") orelse (S =:= "t") orelse (S =:= "nil") orelse (S =:= "_")) of
        true -> 0;
        false -> case ((S =:= "i64") orelse (S =:= "fixnum")) of
            true -> 1;
            false -> case (S =:= "int") of
                true -> "int";
                false -> case ((S =:= "num") orelse (S =:= "number")) of
                    true -> "num";
                    false -> case ((S =:= "f64") orelse (S =:= "float")) of
                        true -> "f64";
                        false -> case ((S =:= "bool") orelse (S =:= "boolean")) of
                            true -> "bool";
                            false -> case ((S =:= "str") orelse (S =:= "string")) of
                                true -> "str";
                                false -> case ((S =:= "sym") orelse (S =:= "symbol")) of
                                    true -> "sym";
                                    false -> case ((S =:= "slice") orelse
                                        (S =:= "strbuf") orelse
                                        (S =:= "f64-vec") orelse
                                        (S =:= "i64-vec") orelse
                                        (S =:= "f32-vec") orelse
                                        (S =:= "i32-vec") orelse
                                        (S =:= "u8-vec")) of
                                        true -> S;
                                        false -> case ((S =:= "vec") orelse (S =:= "vector")) of
                                            true -> "vec";
                                            false -> case ((S =:= "pvec") orelse
                                                (S =:= "map") orelse
                                                (S =:= "pid") orelse
                                                (S =:= "pair") orelse
                                                (S =:= "list") orelse
                                                (S =:= "future")) of
                                                true -> S;
                                                false -> case ((S =:= "fn") orelse (S =:= "function")) of
                                                    true -> "fn";
                                                    false -> xae_struct_pt(S)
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

%% Normalizes an atomic type name in a program's declaration scope. An explicit user `struct` or `data`
%% declaration named `num` or `number` shadows the Wave-T11 numeric builtin, exactly as a `(type Num i64)`
%% alias already does and as the compiler and `lib/semver.aln` expect; every other name is unaffected.
% -spec xae_norm_sym_type_in(string(), any()) -> any().
xae_norm_sym_type_in(S, Smap) ->
    case maps:is_key(al_sym(("__nt_erased:" ++ S)), Smap) of
        true -> maps:get(al_sym(("__nt_erased:" ++ S)), Smap, nil);
        false -> case (((S =:= "num") orelse (S =:= "number")) andalso
            (not al_null(maps:get(al_sym(("__typ_decl:" ++ S)), Smap, nil)))) of
            true -> xae_struct_pt(S);
            false -> xae_norm_sym_type(S)
        end
    end.

%% Checks whether a runtime descriptor value is a string starting with the given prefix (zero substring allocation).
% -spec xae_str_pfx_p(any(), string()) -> boolean().
xae_str_pfx_p(S, Pfx) ->
    case is_list(S) of true -> string_eq_at(S, 0, Pfx); false -> nil end.

%% Recovers the inner runtime descriptor of an "opt:<inner>" nullable descriptor, mirroring xae-type-ok-p's decoding.
% -spec xae_opt_inner_pt(string()) -> any().
xae_opt_inner_pt(Pt) ->
    InS = al_sub(Pt, 4, al_len(Pt)),
    case (InS =:= "i64") of
        true -> 1;
        false -> case ((al_len(InS) > 7) andalso (al_sub(InS, 0, 7) =:= "struct:")) of
            true -> xae_struct_pt(al_sub(InS, 7, al_len(InS)));
            false -> InS
        end
    end.

%% Recognizes a closed-union (or m ...) runtime descriptor, distinct from (name . __dtype:name) struct pairs.
% -spec xae_or_pt_p(any()) -> boolean().
xae_or_pt_p(Pt) ->
    ((is_list(Pt) andalso Pt =/= []) andalso (al_car(Pt) =:= 'or') andalso al_pairp(al_cdr(Pt))).

%% Recognizes a nullable closed-union (opt or m ...) runtime descriptor.
% -spec xae_opt_pt_p(any()) -> boolean().
xae_opt_pt_p(Pt) ->
    ((is_list(Pt) andalso Pt =/= []) andalso (al_car(Pt) =:= opt) andalso al_pairp(al_cdr(Pt))).

%% Recognizes either union descriptor flavour so diagnostics can print a readable expected type.
% -spec xae_union_pt_p(any()) -> boolean().
xae_union_pt_p(Pt) ->
    case xae_or_pt_p(Pt) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xae_opt_pt_p(Pt)
    end.

%% Tests membership of a normalized descriptor in a member list by value equality (union deduplication).
% -spec xae_pt_member_p(any(), any()) -> boolean().
xae_pt_member_p(Pt, Xs) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true ->
            case (Pt =:= al_car(Xs)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xae_pt_member_p(Pt, al_cdr(Xs))
            end;
        false -> nil
    end.

%% Map-backed O(N) union descriptor deduplication preserving first-occurrence declaration order.
% local
xae_pt_dedup_seen(Xs, Seen, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            X = al_car(Xs),
            case maps:is_key(X, Seen) of
                true -> xae_pt_dedup_seen(al_cdr(Xs), Seen, Acc);
                false -> xae_pt_dedup_seen(al_cdr(Xs), al_put(Seen, X, true), al_cons(X, Acc))
            end
    end.

%% Seed a deduplication map from an initial reversed accumulator list.
% local
xae_pt_seed_seen(Xs, Seen) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Seen;
        false -> xae_pt_seed_seen(al_cdr(Xs), al_put(Seen, al_car(Xs), true))
    end.

%% Deduplicates union member descriptors while preserving their declaration order.
xae_pt_dedup(Xs, Acc) ->
    xae_pt_dedup_seen(Xs, xae_pt_seed_seen(Acc, #{}), Acc).

%% Detects a union member that imposes no runtime check, which makes the whole union unchecked.
% -spec xae_pts_any_trivial_p(any()) -> boolean().
xae_pts_any_trivial_p(Pts) ->
    case (is_list(Pts) andalso Pts =/= []) of
        true ->
            case xae_pt_trivial_p(al_car(Pts)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xae_pts_any_trivial_p(al_cdr(Pts))
            end;
        false -> nil
    end.

%% Normalizes a (? T) inner descriptor into the union member list, reporting the hoisted nullability separately.
xae_union_add_member(Nt, Opt, Acc) ->
    case al_truthy(xae_or_pt_p(Nt)) of
        true -> al_cons(Opt, xae_rev_append(al_cdr(Nt), Acc));
        false -> case al_truthy(xae_opt_pt_p(Nt)) of
            true -> al_cons(true, xae_rev_append(al_cdr(al_cdr(Nt)), Acc));
            false -> case (is_list(Nt) andalso al_truthy(xae_str_pfx_p(Nt, "opt:"))) of
                true -> [true | al_cons(xae_opt_inner_pt(Nt), Acc)];
                false -> [Opt | al_cons(Nt, Acc)]
            end
        end
    end.

%% Normalizes every closed-union member, flattening nested unions and hoisting nil/(? T) members into one optional flag.
xae_norm_union_members(Ms, Tpset, Smap, Opt, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> al_cons(Opt, lists:reverse(Acc));
        false ->
            M = al_car(Ms),
            case ((M =:= nil orelse M =:= []) orelse
                (is_atom(M) andalso (string:lowercase(al_str(M)) =:= "nil"))) of
                true -> xae_norm_union_members(al_cdr(Ms), Tpset, Smap, true, Acc);
                false ->
                    Pr = xae_union_add_member(xae_norm_type(M, Tpset, Smap), Opt, Acc),
                    xae_norm_union_members(al_cdr(Ms), Tpset, Smap, al_car(Pr), al_cdr(Pr))
            end
    end.

%% Builds the runtime descriptor of a closed union: an unchecked 0 when any member is unchecked, the bare member when
%% one survives deduplication, and an (or ...) / nullable (opt or ...) descriptor otherwise.
xae_norm_union_type(Ms, Tpset, Smap) ->
    Pr = xae_norm_union_members(Ms, Tpset, Smap, nil, nil),
    Opt = al_car(Pr),
    Mems = xae_pt_dedup(al_cdr(Pr), nil),
    case (Mems =:= nil orelse Mems =:= []) of
        true -> 0;
        false -> case al_truthy(xae_pts_any_trivial_p(Mems)) of
            true -> 0;
            false -> case al_null(al_cdr(Mems)) of
                true -> case al_truthy(Opt) of
                    true -> xae_norm_opt_type(al_car(Mems));
                    false -> al_car(Mems)
                end;
                false -> case al_truthy(Opt) of
                    true -> [opt | al_cons('or', Mems)];
                    false -> al_cons('or', Mems)
                end
            end
        end
    end.

%% Normalizes the inner runtime descriptor of an optional (? T) type, collapsing nested optionals and preserving nil-compatible types.
xae_norm_opt_type(Inner) ->
    case ((Inner =:= 0) orelse (Inner =:= "bool") orelse (Inner =:= "list")) of
        true -> Inner;
        false -> case (Inner =:= 1) of
            true -> "opt:i64";
            false -> case al_truthy(xae_str_pfx_p(Inner, "opt:")) of
                true -> Inner;
                false -> case is_list(Inner) of
                    true -> ("opt:" ++ Inner);
                    false -> case al_truthy(xae_or_pt_p(Inner)) of
                        true -> al_cons(opt, Inner);
                        false -> case al_truthy(xae_opt_pt_p(Inner)) of
                            true -> Inner;
                            false -> case (is_list(Inner) andalso Inner =/= []) of
                                true -> ("opt:struct:" ++ al_str(al_car(Inner)));
                                false -> 0
                            end
                        end
                    end
                end
            end
        end
    end.

%% Normalizes a surface type expression (expanding aliases, stripping !, and erasing generic type params) into a runtime descriptor.
xae_norm_type(Typ0, Tpset, Smap) ->
    Typ = xae_expand_type(Typ0, Smap, Tpset, #{}, #{}),
    case (Typ =:= nil orelse Typ =:= []) of
        true -> 0;
        false -> case is_atom(Typ) of
            true -> S = string:lowercase(al_str(Typ)),
            case ((al_len(S) > 1) andalso
                ((al_at(S, 0) =:= 33) orelse
                    ((al_at(S, 0) =:= 38) andalso
                        maps:is_key(al_sym(("__nt_erased:" ++ al_sub(S, 1, al_len(S)))), Smap)))) of
                true -> xae_norm_sym_type_in(al_sub(S, 1, al_len(S)), Smap);
                false -> case maps:is_key(S, Tpset) of
                    true -> 0;
                    false -> xae_norm_sym_type_in(S, Smap)
                end
            end;
            false -> case ((is_list(Typ) andalso Typ =/= []) andalso is_atom(al_car(Typ))) of
                true -> Hs = xae_unbang_type_str(al_car(Typ)),
                case al_truthy(xae_t12_quote_type_p(Typ)) of
                    true -> xae_t12_singleton_pt(Typ);
                    false -> case (Hs =:= "record") of
                        true -> xae_t15_norm_record(Typ, Tpset, Smap);
                        false -> case al_truthy(xae_t12_refine_p(Typ, Smap, Tpset)) of
                            true -> xae_norm_type(al_car(Typ), Tpset, Smap);
                            false -> case (Hs =:= "vec") of
                                true -> As = al_cdr(Typ),
                                case (not (xae_proper_list_len_loop(As, 0) =:= 2)) of
                                    true -> "vec";
                                    false -> case al_pairp(al_car(al_cdr(As))) of
                                        true -> xae_t21_norm_vec_len("vec", al_car(al_cdr(As)));
                                        false -> case al_truthy(xae_t12_len_sym_p(al_car(al_cdr(As)))) of
                                            true -> xae_t12_lenvar_pt("vec", al_car(al_cdr(As)));
                                            false -> case al_truthy(xae_vec_len_ok_p(al_car(al_cdr(As)))) of
                                                true -> ("vecn:" ++ al_str(al_car(al_cdr(As))));
                                                false -> "vec"
                                            end
                                        end
                                    end
                                end;
                                false -> case al_truthy(xae_typed_vec_head_p(Hs)) of
                                    true -> As_1 = al_cdr(Typ),
                                    case (not (xae_proper_list_len_loop(As_1, 0) =:= 1)) of
                                        true -> Hs;
                                        false -> case al_pairp(al_car(As_1)) of
                                            true -> xae_t21_norm_vec_len(Hs, al_car(As_1));
                                            false -> case al_truthy(xae_t12_len_sym_p(al_car(As_1))) of
                                                true -> xae_t12_lenvar_pt(Hs, al_car(As_1));
                                                false -> case al_truthy(xae_vec_len_ok_p(al_car(As_1))) of
                                                    true -> (xae_typed_vec_pfx(Hs) ++ al_str(al_car(As_1)));
                                                    false -> Hs
                                                end
                                            end
                                        end
                                    end;
                                    false -> case ((Hs =:= "pvec") orelse
                                        (Hs =:= "list") orelse
                                        (Hs =:= "map") orelse
                                        (Hs =:= "pair") orelse
                                        (Hs =:= "future")) of
                                        true -> Hs;
                                        false -> case (Hs =:= "pid") of
                                            true -> "pid";
                                            false -> case (Hs =:= "or") of
                                                true -> xae_norm_union_type(al_cdr(Typ), Tpset, Smap);
                                                false -> case ((Hs =:= "fn") orelse (Hs =:= "function")) of
                                                    true -> "fn";
                                                    false -> case (Hs =:= "values") of
                                                        true -> 0;
                                                        false -> case (Hs =:= "tuple") of
                                                            true -> N = xae_proper_list_len_loop(al_cdr(Typ), 0),
                                                            case (N >= 1) of
                                                                true -> ("tup:" ++ al_str(N));
                                                                false -> 0
                                                            end;
                                                            false -> case (Hs =:= "?") of
                                                                true -> xae_norm_opt_type(
                                                                    case al_pairp(al_cdr(Typ)) of
                                                                        true -> xae_norm_type(al_car(al_cdr(Typ)), Tpset, Smap);
                                                                        false -> 0
                                                                    end
                                                                );
                                                                false -> case ((Hs =:= "struct") andalso al_pairp(al_cdr(Typ)) andalso is_atom(al_car(al_cdr(Typ)))) of
                                                                    true -> xae_struct_pt(string:lowercase(al_str(al_car(al_cdr(Typ)))));
                                                                    false -> case (Hs =:= "dyn") of
                                                                        true -> xae_t18b_norm_dyn(Typ, Smap);
                                                                        false -> case maps:is_key(al_sym(("__nt_erased:" ++ Hs)), Smap) of
                                                                            true -> maps:get(al_sym(("__nt_erased:" ++ Hs)), Smap, nil);
                                                                            false -> case (al_truthy(xae_t21a_sym_amp_p(al_car(Typ))) andalso
                                                                                maps:is_key(al_sym(("__nt_erased:" ++ al_sub(Hs, 1, al_len(Hs)))), Smap)) of
                                                                                true -> maps:get(al_sym(("__nt_erased:" ++ al_sub(Hs, 1, al_len(Hs)))), Smap, nil);
                                                                                false -> xae_struct_pt(Hs)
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
                false -> 0
            end
        end
    end.

%% Return-type marker of a declared `-> T`: the normalised type, or "any" for a declared type that needs no check
%% (any/t/nil/bool-like) so the function still truncates its result to ONE value like the compiled modes do;
%% `-> (values ...)` declares multiple results and keeps them (marker nil).
%% Recognizes a (values ...) return-type annotation so multiple return values are not truncated.
xae_values_type_p(Typ) ->
    ((is_list(Typ) andalso Typ =/= []) andalso
        is_atom(al_car(Typ)) andalso
        (string:lowercase(al_str(al_car(Typ))) =:= "values")).

%% Produces the return-type check marker for a def -> annotation, truncating 1-slot (values T) and preserving multi-slot values.
xae_ret_marker(Typ0, Tpset, Smap) ->
    Typ = xae_expand_type(Typ0, Smap, Tpset, #{}, #{}),
    case al_truthy(xae_values_type_p(Typ)) of
        true ->
            Slots = al_cdr(Typ),
            case ((is_list(Slots) andalso Slots =/= []) andalso al_null(al_cdr(Slots))) of
                true -> "any";
                false -> nil
            end;
        false ->
            Nt = xae_norm_type(Typ, Tpset, Smap),
            case (Nt =:= 0) of
                true -> "any";
                false -> Nt
            end
    end.

%% Normalizes a list of surface return types into runtime descriptors for multi-value lambda return slot checks.
xae_norm_types_list(Ts, Tpset, Smap, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> lists:reverse(Acc);
        false -> xae_norm_types_list(al_cdr(Ts), Tpset, Smap, al_cons(xae_norm_type(al_car(Ts), Tpset, Smap), Acc))
    end.

%% Produces the return-type check marker for a lambda -> annotation, matching 74277df AOT: plain normalized type
%% (or "any" for truncation) on single -> T and 1-slot (values T), and (mv pt0 ...) on guarded 2+-slot (values ...).
xae_lam_ret_marker(Typ0, Tpset, Smap) ->
    Typ = xae_expand_type(Typ0, Smap, Tpset, #{}, #{}),
    case al_truthy(xae_values_type_p(Typ)) of
        true ->
            Slots = al_cdr(Typ),
            case (not (is_list(Slots) andalso Slots =/= [])) of
                true -> nil;
                false -> case al_null(al_cdr(Slots)) of
                    true -> Nt = xae_norm_type(al_car(Slots), Tpset, Smap),
                    case (Nt =:= 0) of
                        true -> "any";
                        false -> Nt
                    end;
                    false -> Pts = xae_norm_types_list(Slots, Tpset, Smap, nil),
                    case al_truthy(xae_list_all_p(fun xae_pt_trivial_p/1, Pts)) of
                        true -> nil;
                        false -> al_cons(mv, Pts)
                    end
                end
            end;
        false ->
            Nt_1 = xae_norm_type(Typ, Tpset, Smap),
            case (Nt_1 =:= 0) of
                true -> "any";
                false -> Nt_1
            end
    end.

%% Checks whether an integer fits in signed 64-bit two's-complement raw i64 range.
xae_fix64p(V) ->
    (is_number(V) andalso
        (not is_float(V)) andalso
        (V >= -9223372036854775808) andalso
        (V =< 9223372036854775807)).

%% Parses an unsigned decimal integer suffix starting at index i in s, returning -1 on non-digits or fixnum overflow.
% -spec xae_parse_uint_loop(string(), integer(), integer(), integer()) -> integer().
xae_parse_uint_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            C = al_at(S, I),
            case ((C >= 48) andalso (C =< 57)) of
                true ->
                    D = al_wrap((C - 48)),
                    case ((Acc > 115292150460684697) orelse ((Acc =:= 115292150460684697) andalso (D > 5))) of
                        true -> -1;
                        false -> xae_parse_uint_loop(S, al_wrap((I + 1)), N, al_wrap((al_wrap((Acc * 10)) + D)))
                    end;
                false -> -1
            end
    end.

%% Returns the raw-struct kind ('raw-i64 or 'raw-f64) for a struct tag symbol in smap, or nil for boxed structs and other values.
xae_raw_struct_kind(Tag, Smap) ->
    case is_atom(Tag) of
        true -> maps:get(al_sym(("__raw_tag:" ++ al_str(Tag))), Smap, nil);
        false -> nil
    end.

%% Checks whether every field slot [i..nf] of a raw-i64 or raw-f64 struct vector satisfies its unboxed field representation.
% -spec xae_raw_struct_fields_ok_p(list(), integer(), integer(), atom()) -> boolean().
xae_raw_struct_fields_ok_p(V, I, Nf, Rkind) ->
    case (I > Nf) of
        true -> true;
        false -> case (Rkind =:= 'raw-i64') of
            true -> case al_truthy(xae_fix64p(al_at(V, I))) of
                true ->
                    xae_raw_struct_fields_ok_p(V, al_wrap((I + 1)), Nf, Rkind);
                false -> nil
            end;
            false -> case (Rkind =:= 'raw-f64') of
                true -> case is_float(al_at(V, I)) of
                    true ->
                        xae_raw_struct_fields_ok_p(V, al_wrap((I + 1)), Nf, Rkind);
                    false -> nil
                end;
                false -> true
            end
        end
    end.

%% Succeeds when a value satisfies at least one member of a closed union, mirroring the compiled union guard.
% -spec xae_union_ok_p(any(), any(), any()) -> boolean().
xae_union_ok_p(Ms, V, Smap) ->
    case (is_list(Ms) andalso Ms =/= []) of
        true ->
            case xae_type_ok_p(al_car(Ms), V, Smap) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xae_union_ok_p(al_cdr(Ms), V, Smap)
            end;
        false -> nil
    end.

%% Collect rendered union member names in O(N) time for `xae-union-name`.
% local
xae_union_name_parts(Ms, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false -> xae_union_name_parts(al_cdr(Ms), al_cons(xae_type_expected_name(al_car(Ms)), Acc))
    end.

%% Joins union member names with " | " so a failed union guard can name every accepted alternative.
% -spec xae_union_name(any(), string()) -> string().
xae_union_name(Ms, Acc) ->
    Joined = string_join(xae_union_name_parts(Ms, nil), " | "),
    case (Acc =:= "") of
        true -> Joined;
        false -> case (Joined =:= "") of
            true -> Acc;
            false -> (Acc ++ " | " ++ Joined)
        end
    end.

%% Renders a normalized runtime descriptor as the readable type name used in union type-error diagnostics
%% ("i64 | str", "(? (i64 | str))"), falling back to the descriptor's own spelling for atomic types.
% -spec xae_type_expected_name(any()) -> string().
xae_type_expected_name(Pt) ->
    case (Pt =:= nil orelse Pt =:= []) of
        true -> "any";
        false -> case (Pt =:= 0) of
            true -> "any";
            false -> case (Pt =:= 1) of
                true -> "i64";
                false -> case (Pt =:= "i64raw") of
                    true -> "i64";
                    false -> case al_truthy(xae_or_pt_p(Pt)) of
                        true -> xae_union_name(al_cdr(Pt), "");
                        false -> case al_truthy(xae_opt_pt_p(Pt)) of
                            true -> ("(? (" ++ xae_type_expected_name(al_cdr(Pt)) ++ "))");
                            false -> case (is_list(Pt) andalso Pt =/= []) of
                                true -> al_str(al_car(Pt));
                                false -> case al_truthy(xae_t21_vlin_pt_p(Pt)) of
                                    true -> xae_t21_vlin_pt_name(Pt);
                                    false -> case al_truthy(xae_str_pfx_p(Pt, "vecn:")) of
                                        true -> ("(vec _ " ++ al_sub(Pt, 5, al_len(Pt)) ++ ")");
                                        false -> case al_truthy(xae_str_pfx_p(Pt, "f64vn:")) of
                                            true -> ("(f64-vec " ++ al_sub(Pt, 6, al_len(Pt)) ++ ")");
                                            false -> case al_truthy(xae_str_pfx_p(Pt, "i64vn:")) of
                                                true -> ("(i64-vec " ++ al_sub(Pt, 6, al_len(Pt)) ++ ")");
                                                false -> case al_truthy(xae_str_pfx_p(Pt, "f32vn:")) of
                                                    true -> ("(f32-vec " ++ al_sub(Pt, 6, al_len(Pt)) ++ ")");
                                                    false -> case al_truthy(xae_str_pfx_p(Pt, "i32vn:")) of
                                                        true -> ("(i32-vec " ++ al_sub(Pt, 6, al_len(Pt)) ++ ")");
                                                        false -> case al_truthy(xae_str_pfx_p(Pt, "u8vn:")) of
                                                            true -> ("(u8-vec " ++ al_sub(Pt, 5, al_len(Pt)) ++ ")");
                                                            false -> case al_truthy(xae_str_pfx_p(Pt, "opt:")) of
                                                                true -> ("(? " ++ xae_type_expected_name(xae_opt_inner_pt(Pt)) ++ ")");
                                                                false -> case al_truthy(xae_str_pfx_p(Pt, "tup:")) of
                                                                    true -> ("(tuple " ++ al_sub(Pt, 4, al_len(Pt)) ++ ")");
                                                                    false -> case al_truthy(xae_str_pfx_p(Pt, "sym:")) of
                                                                        true -> ("'" ++ al_sub(Pt, 4, al_len(Pt)));
                                                                        false -> case al_truthy(xae_str_pfx_p(Pt, "rec:")) of
                                                                            true -> al_sub(Pt, 4, al_len(Pt));
                                                                            false -> case al_truthy(xae_str_pfx_p(Pt, "dyn:")) of
                                                                                true -> ("(dyn " ++ al_sub(Pt, 4, al_len(Pt)) ++ ")");
                                                                                false -> case al_truthy(xae_t12_lenvar_pt_p(Pt)) of
                                                                                    true -> xae_t12_lenvar_name(Pt);
                                                                                    false -> case is_list(Pt) of
                                                                                        true -> Pt;
                                                                                        false -> "any"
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

%% Evaluates a normalized runtime type guard against a value, matching AOT struct, ADT, tuple, future, optional, and i64 checks.
xae_type_ok_p(Pt, V, Smap) ->
    case al_truthy(xae_t21_ret_pt_p(Pt)) of
        true -> xae_t21_ret_ok_p(Pt, V);
        false -> case (Pt =:= 0) of
            true -> true;
            false -> case (Pt =:= "any") of
                true -> true;
                false -> case (Pt =:= 1) of
                    true -> case is_number(V) of true -> xae_fix61p(V); false -> nil end;
                    false -> case (Pt =:= "int") of
                        true -> (is_number(V) andalso (not is_float(V)));
                        false -> case (Pt =:= "num") of
                            true -> (is_float(V) orelse is_number(V));
                            false -> case al_truthy(xae_or_pt_p(Pt)) of
                                true -> xae_union_ok_p(al_cdr(Pt), V, Smap);
                                false -> case al_truthy(xae_opt_pt_p(Pt)) of
                                    true -> case (V =:= nil orelse V =:= []) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            xae_type_ok_p(al_cdr(Pt), V, Smap)
                                    end;
                                    false -> case (is_list(Pt) andalso Pt =/= []) of
                                        true -> St = maps:get(al_car(Pt), Smap, nil),
                                        case ((not (St =:= nil orelse St =:= [])) andalso is_atom(al_car(St))) of
                                            true ->
                                                Rk = xae_raw_struct_kind(al_car(St), Smap),
                                                case (Rk =:= nil orelse Rk =:= []) of
                                                    true ->
                                                        case al_truthy(xae_plain_vec_p(V)) of
                                                            true ->
                                                                ((al_len(V) =:= al_wrap((al_cdr(St) + 1))) andalso (al_at(V, 0) =:= al_car(St)));
                                                            false -> nil
                                                        end;
                                                    false ->
                                                        case al_truthy(xae_raw_struct_p(V)) of
                                                            true ->
                                                                case (xae_raw_struct_rkind(V) =:= Rk) of
                                                                    true ->
                                                                        begin
                                                                            Iv = xae_raw_struct_inner(V),
                                                                            case (al_len(Iv) =:= al_wrap((al_cdr(St) + 1))) of
                                                                                true ->
                                                                                    case (al_at(Iv, 0) =:= al_car(St)) of
                                                                                        true ->
                                                                                            xae_raw_struct_fields_ok_p(Iv, 1, al_cdr(St), Rk);
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end
                                                                        end;
                                                                    false -> nil
                                                                end;
                                                            false -> nil
                                                        end
                                                end;
                                            false ->
                                                Dt = maps:get(al_cdr(Pt), Smap, nil),
                                                case (Dt =:= nil orelse Dt =:= []) of
                                                    true -> true;
                                                    false ->
                                                        case al_truthy(xae_plain_vec_p(V)) of
                                                            true ->
                                                                case (al_len(V) >= 1) of
                                                                    true ->
                                                                        begin
                                                                            Tg = al_at(V, 0),
                                                                            case is_number(Tg) of
                                                                                true ->
                                                                                    case al_truthy(xae_fix61p(Tg)) of
                                                                                        true ->
                                                                                            ((Tg >= al_car(Dt)) andalso (Tg < al_wrap((al_car(Dt) + al_cdr(Dt)))));
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end
                                                                        end;
                                                                    false -> nil
                                                                end;
                                                            false -> nil
                                                        end
                                                end
                                        end;
                                        false -> case (Pt =:= "f64") of
                                            true -> is_float(V);
                                            false -> case (Pt =:= "str") of
                                                true -> is_list(V);
                                                false -> case (Pt =:= "sym") of
                                                    true -> is_atom(V);
                                                    false -> case (Pt =:= "bool") of
                                                        true -> true;
                                                        false -> case (Pt =:= "list") of
                                                            true -> ((V =:= nil orelse V =:= []) orelse (is_list(V) andalso V =/= []));
                                                            false -> case (Pt =:= "pair") of
                                                                true -> (is_list(V) andalso V =/= []);
                                                                false -> case (Pt =:= "fn") of
                                                                    true -> case al_truthy(functionp(V)) of true -> (not al_truthy(xae_futurep(V))); false -> nil end;
                                                                    false -> case (Pt =:= "future") of
                                                                        true -> xae_futurep(V);
                                                                        false -> case (Pt =:= "vec") of
                                                                            true -> xae_vecp(V);
                                                                            false -> case (Pt =:= "pvec") of
                                                                                true -> case al_truthy(xae_plain_vec_p(V)) of true -> al_vecp(V); false -> nil end;
                                                                                false -> case (Pt =:= "map") of
                                                                                    true -> xae_mapp(V);
                                                                                    false -> case (Pt =:= "slice") of
                                                                                        true -> slicep(V);
                                                                                        false -> case (Pt =:= "pid") of
                                                                                            true -> is_pid(V);
                                                                                            false -> case (Pt =:= "i64-vec") of
                                                                                                true -> (is_tuple(V) andalso element(1, V) =:= al_vec);
                                                                                                false -> case (Pt =:= "f32-vec") of
                                                                                                    true -> (is_tuple(V) andalso element(1, V) =:= al_vec);
                                                                                                    false -> case (Pt =:= "i32-vec") of
                                                                                                        true -> (is_tuple(V) andalso element(1, V) =:= al_vec);
                                                                                                        false -> case (Pt =:= "u8-vec") of
                                                                                                            true -> (is_tuple(V) andalso element(1, V) =:= al_vec);
                                                                                                            false -> case (Pt =:= "strbuf") of
                                                                                                                true -> strbufp(V);
                                                                                                                false -> case (Pt =:= "f64-vec") of
                                                                                                                    true -> (is_tuple(V) andalso element(1, V) =:= al_vec);
                                                                                                                    false -> case (Pt =:= "i64raw") of
                                                                                                                        true -> xae_fix64p(V);
                                                                                                                        false -> case al_truthy(xae_t21_vlin_pt_p(Pt)) of
                                                                                                                            true -> xae_t21_vlin_kind_ok_p(Pt, V);
                                                                                                                            false -> case al_truthy(xae_str_pfx_p(Pt, "vecn:")) of
                                                                                                                                true -> N = xae_parse_uint_loop(Pt, 5, al_len(Pt), 0),
                                                                                                                                case (N >= 0) of
                                                                                                                                    true ->
                                                                                                                                        case al_truthy(xae_plain_vec_p(V)) of true -> (al_len(V) =:= N); false -> nil end;
                                                                                                                                    false -> nil
                                                                                                                                end;
                                                                                                                                false -> case al_truthy(xae_str_pfx_p(Pt, "f64vn:")) of
                                                                                                                                    true -> N_1 = xae_parse_uint_loop(Pt, 6, al_len(Pt), 0),
                                                                                                                                    ((N_1 >= 0) andalso (is_tuple(V) andalso element(1, V) =:= al_vec) andalso (al_len(V) =:= N_1));
                                                                                                                                    false -> case al_truthy(xae_str_pfx_p(Pt, "i64vn:")) of
                                                                                                                                        true -> N_2 = xae_parse_uint_loop(Pt, 6, al_len(Pt), 0),
                                                                                                                                        ((N_2 >= 0) andalso (is_tuple(V) andalso element(1, V) =:= al_vec) andalso (al_len(V) =:= N_2));
                                                                                                                                        false -> case al_truthy(xae_str_pfx_p(Pt, "f32vn:")) of
                                                                                                                                            true -> N_3 = xae_parse_uint_loop(Pt, 6, al_len(Pt), 0),
                                                                                                                                            ((N_3 >= 0) andalso (is_tuple(V) andalso element(1, V) =:= al_vec) andalso (al_len(V) =:= N_3));
                                                                                                                                            false -> case al_truthy(xae_str_pfx_p(Pt, "i32vn:")) of
                                                                                                                                                true -> N_4 = xae_parse_uint_loop(Pt, 6, al_len(Pt), 0),
                                                                                                                                                ((N_4 >= 0) andalso (is_tuple(V) andalso element(1, V) =:= al_vec) andalso (al_len(V) =:= N_4));
                                                                                                                                                false -> case al_truthy(xae_str_pfx_p(Pt, "u8vn:")) of
                                                                                                                                                    true -> N_5 = xae_parse_uint_loop(Pt, 5, al_len(Pt), 0),
                                                                                                                                                    ((N_5 >= 0) andalso (is_tuple(V) andalso element(1, V) =:= al_vec) andalso (al_len(V) =:= N_5));
                                                                                                                                                    false -> case al_truthy(xae_str_pfx_p(Pt, "sym:")) of
                                                                                                                                                        true -> xae_t12_singleton_ok_p(Pt, V);
                                                                                                                                                        false -> case al_truthy(xae_str_pfx_p(Pt, "rec:")) of
                                                                                                                                                            true -> xae_t15_rec_ok_p(Pt, V, Smap);
                                                                                                                                                            false -> case al_truthy(xae_str_pfx_p(Pt, "dyn:")) of
                                                                                                                                                                true -> xae_t18b_dyn_ok_p(Pt, V, Smap);
                                                                                                                                                                false -> case al_truthy(xae_t12_lenvar_pt_p(Pt)) of
                                                                                                                                                                    true -> xae_type_ok_p(xae_t12_lenvar_head(Pt), V, Smap);
                                                                                                                                                                    false -> case (is_list(Pt) andalso (al_len(Pt) > 4) andalso (al_sub(Pt, 0, 4) =:= "tup:")) of
                                                                                                                                                                        true -> Tn = xae_parse_uint_loop(Pt, 4, al_len(Pt), 0),
                                                                                                                                                                        case (Tn >= 1) of
                                                                                                                                                                            true ->
                                                                                                                                                                                case al_truthy(xae_plain_vec_p(V)) of true -> (al_len(V) =:= Tn); false -> nil end;
                                                                                                                                                                            false -> nil
                                                                                                                                                                        end;
                                                                                                                                                                        false -> case (is_list(Pt) andalso (al_len(Pt) > 4) andalso (al_sub(Pt, 0, 4) =:= "opt:")) of
                                                                                                                                                                            true -> case (V =:= nil orelse V =:= []) of
                                                                                                                                                                                true -> true;
                                                                                                                                                                                false ->
                                                                                                                                                                                    InS = al_sub(Pt, 4, al_len(Pt)),
                                                                                                                                                                                    case (InS =:= "i64") of
                                                                                                                                                                                        true -> xae_type_ok_p(1, V, Smap);
                                                                                                                                                                                        false -> case ((al_len(InS) > 7) andalso (al_sub(InS, 0, 7) =:= "struct:")) of
                                                                                                                                                                                            true -> xae_type_ok_p(xae_struct_pt(al_sub(InS, 7, al_len(InS))), V, Smap);
                                                                                                                                                                                            false -> xae_type_ok_p(InS, V, Smap)
                                                                                                                                                                                        end
                                                                                                                                                                                    end
                                                                                                                                                                            end;
                                                                                                                                                                            false -> true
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
                        end
                    end
                end
            end
        end
    end.

%% Recognizes the Wave-T12 descriptors (singleton symbol literals and length-indexed vectors) whose guard failure
%% names the expected and the actual type, like a union, instead of the bare "Runtime type error".
% -spec xae_t12_named_pt_p(any()) -> boolean().
xae_t12_named_pt_p(Pt) ->
    case xae_str_pfx_p(Pt, "sym:") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xae_t12_lenvar_pt_p(Pt)
    end.

%% Recognizes the Wave-T11 exact-numeric descriptors (int, num and their nullable forms), whose guard failures report
%% "Type error: expected <name>, got <name>" like a union instead of the bare "Runtime type error".
% -spec xae_exact_num_pt_p(any()) -> boolean().
xae_exact_num_pt_p(Pt) ->
    ((Pt =:= "int") orelse (Pt =:= "num") orelse (Pt =:= "opt:int") orelse (Pt =:= "opt:num")).

%% Checks all typed call arguments against parameter descriptors, fast-pathing `any` (0) and `i64` (1) inline.
xae_check_ptypes(Pts, Vals, Smap, Cname) ->
    case ((Pts =:= nil orelse Pts =:= []) orelse (Vals =:= nil orelse Vals =:= [])) of
        true -> true;
        false ->
            Pt = al_car(Pts),
            V = al_car(Vals),
            case ((Pt =:= 0) orelse
                ((Pt =:= 1) andalso al_truthy(fixnump(V))) orelse
                al_truthy(xae_type_ok_p(Pt, V, Smap))) of
                true -> xae_check_ptypes(al_cdr(Pts), al_cdr(Vals), Smap, Cname);
                false -> case (Pt =:= 1) of
                    true -> case (is_number(V) andalso (not is_float(V))) of
                        true -> xae_raise("i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)");
                        false -> xae_raise(("Type error: expected i64, got " ++ xae_type_name(V)))
                    end;
                    false -> case (Pt =:= "i64raw") of
                        true -> case (is_number(V) andalso (not is_float(V))) of
                            true -> xae_raise("i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)");
                            false -> xae_raise(("Type error: expected i64, got " ++ xae_type_name(V)))
                        end;
                        false -> case (al_truthy(xae_union_pt_p(Pt)) orelse
                            al_truthy(xae_exact_num_pt_p(Pt)) orelse
                            al_truthy(xae_t12_named_pt_p(Pt))) of
                            true -> xae_raise(("Type error: expected " ++ xae_type_expected_name(Pt) ++ ", got " ++ xae_type_name(V)));
                            false -> xae_raise("Runtime type error")
                        end
                    end
                end
            end
    end.

%% Checks a typed lambda's arguments: any failure raises compiled code's newline-free
%% "Type error: lambda parameter <name> failed runtime type check".
xae_check_lam_ptypes(Names, Pts, Vals, Smap) ->
    case ((Pts =:= nil orelse Pts =:= []) orelse
        (Vals =:= nil orelse Vals =:= []) orelse
        (not (is_list(Names) andalso Names =/= []))) of
        true -> true;
        false -> case al_truthy(xae_type_ok_p(al_car(Pts), al_car(Vals), Smap)) of
            true -> xae_check_lam_ptypes(al_cdr(Names), al_cdr(Pts), al_cdr(Vals), Smap);
            false -> xae_raise_nonl(("Type error: lambda parameter " ++ al_str(al_car(Names)) ++ " failed runtime type check"))
        end
    end.

%% Compiled lambdas support at most 8 return values: reject a lambda's `-> (values ...)` return type (after alias expansion)
%% with more slots at load time like the compiler, also in code that never runs (a def's declared type is not limited).
xae_check_ret_values_arity(Typ, Smap, Tpset) ->
    X = xae_expand_type(Typ, Smap, Tpset, #{}, #{}),
    case (al_truthy(xae_values_type_p(X)) andalso (xae_proper_list_len_loop(al_cdr(X), 0) > 8)) of
        true -> xae_raise("values: more than 8 return values not supported");
        false -> true
    end.

%% Recognizes a multi-value lambda return descriptor (mv pt0 pt1 ...), distinct from (struct-name . __dtype:name) pairs.
% -spec xae_mv_pt_p(any()) -> boolean().
xae_mv_pt_p(Pt) ->
    ((is_list(Pt) andalso Pt =/= []) andalso (al_car(Pt) =:= mv) andalso al_pairp(al_cdr(Pt))).

%% Recognizes a lambda single `-> T` return descriptor, whose AOT failure wording omits the expected/got detail.
% -spec xae_lam_pt_p(any()) -> boolean().
xae_lam_pt_p(Pt) ->
    ((is_list(Pt) andalso Pt =/= []) andalso (al_car(Pt) =:= 'xae-lam-ret-tag')).

%% Validates each slot of a multi-value lambda return, padding missing slots with nil and truncating extras to declared arity.
% -spec xae_check_mv_slots(any(), any(), integer(), any(), any()) -> any().
xae_check_mv_slots(Pts, Mvals, Idx, Smap, Acc) ->
    case (Pts =:= nil orelse Pts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            V = case (is_list(Mvals) andalso Mvals =/= []) of
                true -> al_car(Mvals);
                false -> nil
            end,
            Rest = case (is_list(Mvals) andalso Mvals =/= []) of
                true -> al_cdr(Mvals);
                false -> nil
            end,
            case al_truthy(xae_type_ok_p(al_car(Pts), V, Smap)) of
                true -> xae_check_mv_slots(al_cdr(Pts), Rest, al_wrap((Idx + 1)), Smap, al_cons(V, Acc));
                false -> xae_raise_nonl(("Type error: lambda return slot " ++ al_str(Idx) ++ " failed runtime type check"))
            end
    end.

%% Checks a function's return value against all accumulated tail-chain return-type descriptors, preserving multi-values unless truncated by a return marker.
xae_check_rets(Pend, V, Smap, Cname) ->
    case (Pend =:= nil orelse Pend =:= []) of
        true -> V;
        false ->
            Pt = al_car(Pend),
            case al_truthy(xae_mv_pt_p(Pt)) of
                true -> Mvals = case al_truthy(xae_mvp(V)) of
                    true -> al_cdr(V);
                    false -> [V]
                end,
                Trunc = xae_check_mv_slots(al_cdr(Pt), Mvals, 0, Smap, nil),
                Nv = case al_null(al_cdr(Trunc)) of
                    true -> al_car(Trunc);
                    false -> al_cons('xae-mv-sentinel', Trunc)
                end,
                xae_check_rets(al_cdr(Pend), Nv, Smap, Cname);
                false -> case al_truthy(xae_lam_pt_p(Pt)) of
                    true -> Sv = xae_single(V),
                    case al_truthy(xae_type_ok_p(al_cdr(Pt), Sv, Smap)) of
                        true -> xae_check_rets(al_cdr(Pend), Sv, Smap, Cname);
                        false -> xae_raise_nonl("Type error: lambda return failed runtime type check")
                    end;
                    false -> Sv_1 = xae_single(V),
                    case al_truthy(xae_type_ok_p(Pt, Sv_1, Smap)) of
                        true -> xae_check_rets(al_cdr(Pend), Sv_1, Smap, Cname);
                        false -> case ((Pt =:= 1) orelse (Pt =:= "opt:i64")) of
                            true -> case (is_number(Sv_1) andalso (not is_float(Sv_1))) of
                                true -> xae_raise("i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)");
                                false -> xae_raise(("Type error: expected i64, got " ++ xae_type_name(Sv_1)))
                            end;
                            false -> case (Pt =:= "i64raw") of
                                true -> case (is_number(Sv_1) andalso (not is_float(Sv_1))) of
                                    true -> xae_raise("i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)");
                                    false -> xae_raise(("Type error: expected i64, got " ++ xae_type_name(Sv_1)))
                                end;
                                false -> case (al_truthy(xae_union_pt_p(Pt)) orelse
                                    al_truthy(xae_exact_num_pt_p(Pt)) orelse
                                    al_truthy(xae_t12_named_pt_p(Pt))) of
                                    true -> xae_raise(("Type error: expected " ++ xae_type_expected_name(Pt) ++ ", got " ++ xae_type_name(Sv_1)));
                                    false -> xae_raise("Runtime type error")
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Identifies type descriptors (nil, any/0, bool) that impose no runtime representation check.
% -spec xae_pt_trivial_p(any()) -> boolean().
xae_pt_trivial_p(Pt) ->
    ((Pt =:= nil orelse Pt =:= []) orelse (Pt =:= 0) orelse (Pt =:= "bool")).

%% Removes existing occurrences of `pt` from a tail frame's pending return-type list for move-to-front dedup.
% -spec xae_pt_remove(any(), list(), list()) -> list().
xae_pt_remove(Pt, Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (Pt =:= al_car(Xs)) of
            true -> xae_pt_remove(Pt, al_cdr(Xs), Acc);
            false -> xae_pt_remove(Pt, al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Typed return with tail-call preservation using explicit unboxed depth `d` so self-tail loops avoid genv copies,
%% moving each tail return type to the front (deduplicated) to preserve exact inner-to-outer error ordering.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_seq_rt_d(any(), any(), any(), any(), any(), integer()) -> any().
xae_eval_seq_rt_d(Body, Lenv, Cgenv, Rt, Cname, D) ->
    Cur = al_at(Cgenv, 10),
    case ((not (Cur =:= nil orelse Cur =:= [])) andalso (al_car(Cur) =:= D)) of
        true -> Ps = al_cdr(Cur),
        G1 = case ((is_list(Ps) andalso Ps =/= []) andalso ((Rt =:= al_car(Ps)) orelse (Rt =:= al_car(Ps)))) of
            true -> Cgenv;
            false -> xae_genv_with_chk(Cgenv, [D | al_cons(Rt, xae_pt_remove(Rt, Ps, nil))])
        end,
        case ((is_list(Body) andalso Body =/= []) andalso al_null(al_cdr(Body))) of
            true -> xae_eval_raw_d(al_car(Body), Lenv, G1, D);
            false -> xae_eval_seq_d(Body, Lenv, G1, D)
        end;
        false -> case al_truthy(xae_depth_limit_m(D, Cgenv)) of
            true -> xae_raise("Maximum recursion depth exceeded");
            false -> Nd = al_wrap((D + 1)),
            G1_1 = xae_genv_with_chk(Cgenv, [Nd | [Rt]]),
            {values, Res, Ng} = case ((is_list(Body) andalso Body =/= []) andalso al_null(al_cdr(Body))) of
                true -> xae_eval_raw_d(al_car(Body), Lenv, G1_1, Nd);
                false -> xae_eval_seq_d(Body, Lenv, G1_1, Nd)
            end,
            PendPair = al_at(Ng, 10),
            Pend = case ((is_list(PendPair) andalso PendPair =/= []) andalso (al_car(PendPair) =:= Nd)) of
                true -> al_cdr(PendPair);
                false -> [Rt]
            end,
            Ng1 = case (Ng =:= G1_1) of
                true -> Cgenv;
                false -> xae_genv_with_chk(Ng, Cur)
            end,
            Res1 = case ((is_list(Pend) andalso Pend =/= []) andalso
                al_null(al_cdr(Pend)) andalso
                (al_car(Pend) =:= 1) andalso
                al_truthy(fixnump(Res))) of
                true -> Res;
                false -> xae_check_rets(Pend, Res, al_at(Ng1, 5), Cname)
            end,
            {values, Res1, Ng1}
        end
    end.

%% Normalizes a `&rest` binder's annotation to the packed-list runtime descriptor: `0` when unannotated and
%% gradual, else `"list"`. Elements are not checked one by one: a non-rest `(list T)` parameter is guarded
%% the same way in both engines, so checking rest elements here would make `alien-eval` reject gradual
%% programs that compile and run. The annotation is still expanded so an invalid one is rejected.
xae_norm_rest_ptype(Rp, Tpset, Smap) ->
    case ((is_list(Rp) andalso Rp =/= []) andalso al_pairp(al_cdr(Rp))) of
        true ->
            _Et = xae_expand_type(al_car(al_cdr(Rp)), Smap, Tpset, #{}, #{}),
            "list";
        false -> 0
    end.

%% Extracts normalized runtime type descriptors for each parameter in a function signature, mapping a &rest binder's
%% annotation onto the packed-list slot so descriptors stay aligned with the parsed binder names.
xae_params_ptypes(Xs, Tpset, Smap) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xae_rest_marker_p(al_car(Xs))) of
            true -> case al_pairp(al_cdr(Xs)) of
                true -> [xae_norm_rest_ptype(al_car(al_cdr(Xs)), Tpset, Smap)];
                false -> nil
            end;
            false -> al_cons(case (al_pairp(al_car(Xs)) andalso al_pairp(al_cdr(al_car(Xs)))) of
    true -> xae_norm_type(al_car(al_cdr(al_car(Xs))), Tpset, Smap);
    false -> 0
end, xae_params_ptypes(al_cdr(Xs), Tpset, Smap))
        end
    end.

%% Checks whether every parameter type descriptor is untyped (0) so call-time type checks can be skipped.
% -spec xae_all_trivial_p(list(any())) -> boolean().
xae_all_trivial_p(Pts) ->
    xae_list_all_p(fun(Pt) -> (Pt =:= 0) end, Pts).

%% Heuristic distinguishing a single typed struct field (f T) from a list of untyped field names.
xae_field_texpr_p(Texpr, Tpset, Smap) ->
    case al_truthy(xae_known_type_sym_p(Texpr)) of
        true -> true;
        false -> case al_truthy(xae_sym_bang_p(Texpr)) of
            true -> xae_check_bang_type(Texpr),
            true;
            false -> case is_atom(Texpr) of
                true -> Low = string:lowercase(al_str(Texpr)),
                ((string_find(Low, "/", 0) >= 0) orelse
                    maps:is_key(Low, Tpset) orelse
                    (not al_null(maps:get(Texpr, Smap, nil))) orelse
                    (not al_null(maps:get(al_sym(Low), Smap, nil))) orelse
                    (not al_null(maps:get(al_sym(("__typ_decl:" ++ Low)), Smap, nil))));
                false -> case ((is_list(Texpr) andalso Texpr =/= []) andalso
                    (xae_proper_list_len_loop(Texpr, 0) >= 0) andalso
                    is_atom(al_car(Texpr))) of
                    true -> true;
                    false -> nil
                end
            end
        end
    end.

%% Recognizes nullary builtin/scalar value type names eligible for bare-field auto-promotion,
%% excluding form-head keywords and compound-only type constructors (`?`, `tuple`, `or`, `record`, `dyn`).
% -spec xae_promotable_builtin_p(any()) -> boolean().
xae_promotable_builtin_p(Sp) ->
    case al_truthy(xae_atomic_type_sym_p(Sp)) of
        true ->
            begin
                S = string:lowercase(al_str(Sp)),
                ((not (S =:= "t")) andalso (not (S =:= "nil")) andalso (not (S =:= "_")))
            end;
        false -> nil
    end.

%% Auto-promotes a bare-symbol field spec whose name is a 0-arity declared type (struct, data, newtype, or
%% type alias), an in-scope value generic type parameter, or a nullary builtin value type to `(<low> <Type>)`,
%% preserving any improper tail verbatim so malformed field lists stay rejected by `xae-validate-fields`.
xae_rewrite_fields_type_promote(Fields, Smap, Tpset, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Fields) andalso Fields =/= [])) of
            true -> xae_rev_onto(Acc, Fields);
            false -> Sp = al_car(Fields),
            Bare = (is_atom(Sp) andalso (not (Sp =:= nil orelse Sp =:= [])) andalso (not (Sp =:= true))),
            case (Bare =:= nil orelse Bare =:= []) of
                true -> xae_rewrite_fields_type_promote(al_cdr(Fields), Smap, Tpset, al_cons(Sp, Acc));
                false ->
                    Fnm = string:lowercase(al_str(Sp)),
                    Ar = xae_lookup_tdecl_arity(Fnm, Smap),
                    Prom = case (not (Ar =:= nil orelse Ar =:= [])) of
                        true -> (Ar =:= 0);
                        false -> case (maps:is_key(Fnm, Tpset) andalso (al_len(Fnm) > 0) andalso (not (al_at(Fnm, 0) =:= 33))) of
                            true -> true;
                            false -> xae_promotable_builtin_p(Sp)
                        end
                    end,
                    xae_rewrite_fields_type_promote(
                        al_cdr(Fields),
                        Smap,
                        Tpset,
                        al_cons(case al_truthy(Prom) of
                            true -> [al_sym(Fnm), Sp];
                            false -> Sp
                        end, Acc)
                    )
            end
        end
    end.

%% Auto-promotes bare-symbol field specs across every ADT variant list in `vs`, preserving improper tails.
xae_promote_data_variants(Vs, Smap, Tpset, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Vs) andalso Vs =/= [])) of
            true -> xae_rev_onto(Acc, Vs);
            false -> case al_pairp(al_car(Vs)) of
                true -> xae_promote_data_variants(
                    al_cdr(Vs),
                    Smap,
                    Tpset,
                    al_cons(al_cons(al_car(al_car(Vs)), xae_rewrite_fields_type_promote(al_cdr(al_car(Vs)), Smap, Tpset, nil)), Acc)
                );
                false -> xae_promote_data_variants(al_cdr(Vs), Smap, Tpset, al_cons(al_car(Vs), Acc))
            end
        end
    end.

%% Normalizes both (struct S (f1 f2)) and (struct S f1 f2) field-list syntaxes into a uniform field list,
%% auto-promoting bare 0-arity declared/builtin/type-param field specs to typed `(name Type)` pairs.
xae_defstruct_raw_fields(R2, Tpset, Smap) ->
    Raw = case (not (is_list(R2) andalso R2 =/= [])) of
        true -> R2;
        false -> case al_truthy(xae_t21a_carrier_r2_p(R2)) of
            true -> xae_t21a_unwrap_carrier_r2(R2);
            false -> case (al_null(al_cdr(R2)) andalso (al_null(al_car(R2)) orelse al_pairp(al_car(R2)))) of
                true -> F0 = al_car(R2),
                case (F0 =:= nil orelse F0 =:= []) of
                    true -> nil;
                    false -> case (is_atom(al_car(F0)) andalso
                        al_pairp(al_cdr(F0)) andalso
                        al_null(al_cdr(al_cdr(F0))) andalso
                        al_truthy(xae_field_texpr_p(al_car(al_cdr(F0)), Tpset, Smap))) of
                        true -> [F0];
                        false -> F0
                    end
                end;
                false -> R2
            end
        end
    end,
    xae_rewrite_fields_type_promote(Raw, Smap, Tpset, nil).

%% Extracts normalized runtime type descriptors for each declared struct or ADT variant field.
xae_field_pts(RawFields, Tpset, Smap) ->
    case (is_list(RawFields) andalso RawFields =/= []) of
        true ->
            al_cons(case (al_pairp(al_car(RawFields)) andalso al_pairp(al_cdr(al_car(RawFields)))) of
    true -> xae_norm_type(al_car(al_cdr(al_car(RawFields))), Tpset, Smap);
    false -> 0
end, xae_field_pts(al_cdr(RawFields), Tpset, Smap));
        false -> nil
    end.

%% Detects unboxed all-i64 structs (1..6 fields, non-generic) whose fields accept full 64-bit raw i64s in AOT.
% -spec xae_all_i64_pts_p(list(any())) -> boolean().
xae_all_i64_pts_p(Pts) ->
    xae_list_all_p(fun(Pt) -> (Pt =:= 1) end, Pts).

%% Detects unboxed all-f64 structs (1..6 fields, non-generic) matching AOT's xa-raw-f64-struct-p.
% -spec xae_all_f64_pts_p(list(any())) -> boolean().
xae_all_f64_pts_p(Pts) ->
    xae_list_all_p(fun(Pt) -> (Pt =:= "f64") end, Pts).

%% Replaces fixnum-i64 descriptors with "i64raw" descriptors for unboxed all-i64 struct constructors and updaters.
% -spec xae_raw_i64_pts(list(any())) -> xae_str_list().
xae_raw_i64_pts(Pts) ->
    xae_list_map_acc(fun(_P) -> "i64raw" end, Pts, nil).

%% Returns nil when all parameter descriptors are trivial so closures omit unnecessary runtime type checks.
% -spec xae_opt_pts(list(any())) -> list(any()).
xae_opt_pts(Pts) ->
    case al_truthy(xae_all_trivial_p(Pts)) of
        true -> nil;
        false -> Pts
    end.

%% Extracts lowercase symbol strings from a generic struct/data tparam list without raising on malformed items.
% -spec xae_collect_sym_strs(any(), xae_str_list()) -> xae_str_list().
xae_collect_sym_strs(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> case (is_atom(al_car(Xs)) andalso (not al_null(al_car(Xs)))) of
            true -> xae_collect_sym_strs(al_cdr(Xs), al_cons(string:lowercase(al_str(al_car(Xs))), Acc));
            false -> xae_collect_sym_strs(al_cdr(Xs), Acc)
        end
    end.

%% Keeps only value type-parameter strings (excluding `!e` effect parameters) for the implicit `__all_tparams` scope.
% -spec xae_filter_val_tparams(xae_str_list(), xae_str_list()) -> xae_str_list().
xae_filter_val_tparams(Tps, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xae_filter_val_tparams(
                al_cdr(Tps),
                case al_truthy(xae_tparam_is_eff_p(al_car(Tps))) of
                    true -> Acc;
                    false -> al_cons(al_car(Tps), Acc)
                end
            )
    end.

%% Records generic struct/data value type-parameter strings in smap under '__all_tparams (matching the compiler's implicit scope).
% -spec xae_smap_add_all_tparams(xae_sym_map(), xae_str_list()) -> xae_sym_map().
xae_smap_add_all_tparams(Smap, Tps) ->
    Vtps = xae_filter_val_tparams(Tps, nil),
    case (Vtps =:= nil orelse Vtps =:= []) of
        true -> Smap;
        false ->
            Cur = al_map_get_or(Smap, '__all_tparams', #{}),
            al_put(Smap, '__all_tparams', xae_tparam_set(Vtps, Cur))
    end.

%% The implicit type-parameter scope of a definition without a generic header: every generic struct and ADT parameter
%% (`__all_tparams`). A name the program also declares as a nullary type (struct, ADT, newtype or alias) keeps its
%% declared meaning outside its own header in type-name positions, as in the compiler (`xa-all-tparams-type-p`), so it
%% stays in scope only as a vector length or record row variable, under its `xae-lr-key`.
% -spec xae_implicit_tpset(xae_sym_map()) -> xae_str_set().
xae_implicit_tpset(Smap) ->
    All = al_map_get_or(Smap, '__all_tparams', #{}),
    xae_implicit_tpset_loop(maps:keys(All), Smap, All).

%% Moves each name of `ks` that `smap` declares as a nullary type from `acc` to its `xae-lr-key`.
% -spec xae_implicit_tpset_loop(any(), xae_sym_map(), xae_str_set()) -> xae_str_set().
xae_implicit_tpset_loop(Ks, Smap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> case (maps:get(al_sym(("__typ_decl:" ++ al_car(Ks))), Smap, nil) =:= 0) of
            true -> xae_implicit_tpset_loop(
                al_cdr(Ks),
                Smap,
                al_put(maps:remove(al_car(Ks), Acc), xae_lr_key(al_car(Ks)), true)
            );
            false -> xae_implicit_tpset_loop(al_cdr(Ks), Smap, Acc)
        end
    end.

%% `tpset` key of an implicit parameter that a declared nullary type shadows in type-name positions
%% (`xae-implicit-tpset`); no type name can spell it, and only the length and row variable checks read it.
% -spec xae_lr_key(string()) -> string().
xae_lr_key(Nm) ->
    (" lr:" ++ Nm).

%% True when `nm` is in scope under `tpset` as a vector length or record row variable: a header or implicit
%% parameter, including one a declared nullary type shadows in type-name positions.
% -spec xae_lr_tp_p(any(), string()) -> boolean().
xae_lr_tp_p(Tpset, Nm) ->
    (maps:is_key(Nm, Tpset) orelse maps:is_key(xae_lr_key(Nm), Tpset)).

%% Builds a lookup set map from a list of keys to erase generic type parameters during normalization.
% -spec xae_tparam_set(list(K), #{K => boolean()}) -> #{K => boolean()}.
xae_tparam_set(Tps, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> Acc;
        false -> xae_tparam_set(al_cdr(Tps), al_put(Acc, al_car(Tps), true))
    end.

%% Rejects top-level definitions and struct/data-generated bindings that would hijack private stdlib twins or the
%% `__xat_` namespace the monomorphizer reserves for impl helpers and specializations: like the compiler, any name
%% containing `__xat_` is refused (specialization names `<fn>__xat_<type>` included) with its diagnostic.
% -spec xae_chk_reserved_name(atom()) -> boolean().
xae_chk_reserved_name(Nm) ->
    Low = string:lowercase(al_str(Nm)),
    case (string_find(Low, "__xat_", 0) >= 0) of
        true -> xae_raise(("Trait error: forbidden internal compiler name " ++ Low ++ ": the __xat_ prefix is reserved for trait lowering"));
        false ->
            case al_sym(Low) of
                AlCase_1 when AlCase_1 =:= 'xa-pvec-ok-p'; AlCase_1 =:= 'xa-pvec-len'; AlCase_1 =:= 'xa-pvec-ref'; AlCase_1 =:= 'xa-std-parse-lisp-try' -> xae_raise(("Reserved internal name: " ++ al_str(Nm)));
                _ -> true
            end
    end.

%% Defines typed struct-field accessor (S-f) and functional updater (S-with-f) closures in global scope;
%% `fupds` carries each field's declared refinement invariants, rewritten onto the updater's `__xa_snv` parameter, and
%% `tsc` is the generic struct's type scope those invariants are checked under (`xae-t12-tscope`).
xae_defstruct_fields_loop(Nstr, Fields, Idx, Genv, Pts, Cpts, Rawi64, Fupds, Tsc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> Genv;
        false ->
            Fstr = al_str(al_car(Fields)),
            Accsym = al_sym((Nstr ++ "-" ++ Fstr)),
            Updsym = al_sym((Nstr ++ "-with-" ++ Fstr)),
            _Ra = xae_chk_reserved_name(Accsym),
            _Ru = xae_chk_reserved_name(Updsym),
            Stpt = xae_struct_pt(Nstr),
            G1 = xae_env_define_global(
                Accsym,
                xae_make_clo_t(
                    [v],
                    [['__xae_b_vec-ref', v, Idx]],
                    nil,
                    Genv,
                    al_str(Accsym),
                    nil,
                    nil,
                    nil,
                    [Stpt],
                    case al_truthy(Rawi64) of
                        true -> "i64raw";
                        false -> al_car(Pts)
                    end
                ),
                Genv
            ),
            G2 = xae_env_define_global(
                Updsym,
                xae_make_clo_t(
                    ['__xa_sv', '__xa_snv'],
                    [['__xae_b_vec-set', '__xa_sv', Idx, '__xa_snv']],
                    Tsc,
                    G1,
                    al_str(Updsym),
                    case (is_list(Fupds) andalso Fupds =/= []) of
                        true -> al_car(Fupds);
                        false -> nil
                    end,
                    nil,
                    nil,
                    [Stpt, al_car(Cpts)],
                    nil
                ),
                G1
            ),
            xae_defstruct_fields_loop(
                Nstr,
                al_cdr(Fields),
                al_wrap((Idx + 1)),
                G2,
                al_cdr(Pts),
                al_cdr(Cpts),
                Rawi64,
                case (is_list(Fupds) andalso Fupds =/= []) of
                    true -> al_cdr(Fupds);
                    false -> nil
                end,
                Tsc
            )
    end.

%% Mirrors the compiler's xa-mac-validate-fields with identical messages: every struct/variant field spec is a bare
%% symbol or a 2-element proper (field type) list with a symbol name, and field names are unique case-insensitively.
% -spec xae_validate_fields(any(), string(), string(), xae_str_set()) -> boolean().
xae_validate_fields(Fields, Pfx, Ctx, Seen) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> true;
        false -> case (not (is_list(Fields) andalso Fields =/= [])) of
            true -> xae_raise((Pfx ++ ": malformed field list in " ++ Ctx));
            false -> Sp = al_car(Fields),
            case (not (is_atom(Sp) orelse
                ((is_list(Sp) andalso Sp =/= []) andalso
                    is_atom(al_car(Sp)) andalso
                    al_pairp(al_cdr(Sp)) andalso
                    al_null(al_cdr(al_cdr(Sp)))))) of
                true -> xae_raise((Pfx ++ ": invalid field specification in " ++ Ctx));
                false ->
                    Fnm = string:lowercase(al_str(case (is_list(Sp) andalso Sp =/= []) of
    true -> al_car(Sp);
    false -> Sp
end)),
                    case maps:is_key(Fnm, Seen) of
                        true -> xae_raise((Pfx ++ ": duplicate field name " ++ Fnm ++ " in " ++ Ctx));
                        false -> xae_validate_fields(al_cdr(Fields), Pfx, Ctx, al_put(Seen, Fnm, true))
                    end
            end
        end
    end.

%% Mirrors the compiler's struct header checks: a struct may reuse neither an evaluated data type's name nor an earlier
%% struct's (the `__typ_decl:` prescan entries exist for every declaration, so evaluation-only markers are used).
% -spec xae_chk_struct_redecl(string(), any()) -> boolean().
xae_chk_struct_redecl(Nstr, Smap) ->
    case (not al_null(maps:get(al_sym(("__dtype:" ++ Nstr)), Smap, nil))) of
        true -> xae_raise(("Struct error: type " ++ Nstr ++ " conflicts with existing data type"));
        false -> case (not al_null(maps:get(al_sym(("__stype:" ++ Nstr)), Smap, nil))) of
            true -> xae_raise(("Struct error: duplicate struct type " ++ Nstr));
            false -> true
        end
    end.

%% Evaluates (struct/defstruct ...), registering metadata and binding constructor, predicate, accessors, and updaters.
xae_eval_defstruct(Args, Genv) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> xae_raise("defstruct requires struct name");
        false -> case al_truthy(xae_t21a_carrier_args_p(Args)) of
            true -> xae_t21a_eval_newtype(Args, Genv);
            false -> Hinfo = xae_parse_type_hdr(al_car(Args), "Struct error"),
            Nstr = al_at(Hinfo, 0),
            _Dchk = xae_chk_struct_redecl(Nstr, xae_genv_structs(Genv)),
            _Pchk = case al_truthy(xae_proper_list_p(Args)) of
                true -> true;
                false -> xae_raise("Struct error: malformed struct form")
            end,
            Ntparams = al_at(Hinfo, 1),
            Tparams = al_at(Hinfo, 2),
            Tpset = xae_tparam_set(Tparams, #{}),
            Sname = al_sym(Nstr),
            Smap = xae_genv_structs(Genv),
            Smap0 = xae_smap_add_all_tparams(
                al_put(al_put(Smap, al_sym(("__typ_decl:" ++ Nstr)), Ntparams), al_sym(("__typ_params:" ++ Nstr)), Tparams),
                Tparams
            ),
            R2 = al_cdr(Args),
            RawFields = xae_defstruct_raw_fields(R2, Tpset, Smap0),
            _Fchk = xae_validate_fields(RawFields, "Struct error", Nstr, #{}),
            Fields = xae_strip_param_types(RawFields, "defstruct", Smap0, Tpset),
            Nf = xae_proper_list_len_loop(Fields, 0),
            Pts = xae_field_pts(RawFields, Tpset, Smap0),
            Freqs = xae_t12_field_reqs(RawFields, Fields, Smap0, Tpset),
            Fupds = xae_t12_field_upd_reqs(RawFields, Smap0, Tpset),
            Rawi64 = case (Ntparams =:= 0) of
                true ->
                    case (Nf >= 1) of
                        true ->
                            case (Nf =< 6) of true -> xae_all_i64_pts_p(Pts); false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end,
            Rawf64 = case (Ntparams =:= 0) of
                true ->
                    case (Nf >= 1) of
                        true ->
                            case (Nf =< 6) of true -> xae_all_f64_pts_p(Pts); false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end,
            Cpts = case al_truthy(Rawi64) of
                true -> xae_raw_i64_pts(Pts);
                false -> Pts
            end,
            Tag = al_sym(("__struct_" ++ Nstr)),
            RawKind = case al_truthy(Rawi64) of
                true -> 'raw-i64';
                false -> case al_truthy(Rawf64) of
                    true -> 'raw-f64';
                    false -> nil
                end
            end,
            Mp = xae_split_mod_prefix(Nstr),
            Mksym = al_sym((al_car(Mp) ++ "make-" ++ al_cdr(Mp))),
            Predsym = al_sym((Nstr ++ "-p")),
            _Rm = xae_chk_reserved_name(Mksym),
            _Rp = xae_chk_reserved_name(Predsym),
            Smap1a = al_put(al_put(al_put(Smap0, Sname, al_cons(Tag, Nf)), al_sym(("__raw_tag:" ++ al_str(Tag))), RawKind), al_sym(("__stype:" ++ Nstr)), true),
            Smap1 = case (Ntparams =:= 0) of
                true -> Smap1a;
                false ->
                    xae_evar_register(
                        al_put(Smap1a, al_sym(("__gslots:" ++ Nstr)), al_vec([struct, xae_gslot_descs(RawFields, Tparams, nil)])),
                        Nstr,
                        Tparams,
                        xae_field_types(RawFields, nil)
                    )
            end,
            G1 = begin
                G0 = xae_genv_with_structs(Genv, Smap1),
                case (RawKind =:= nil orelse RawKind =:= []) of
                    true -> G0;
                    false -> al_put(G0, 17, nil)
                end
            end,
            G2 = xae_env_define_global(
                Mksym,
                case (RawKind =:= nil orelse RawKind =:= []) of
                    true ->
                        xae_make_clo_t(
                            Fields,
                            [['__xae_b_vec' | al_cons([quote, Tag], Fields)]],
                            xae_t12_tscope(Tpset),
                            G1,
                            al_str(Mksym),
                            Freqs,
                            nil,
                            nil,
                            xae_opt_pts(Cpts),
                            nil
                        );
                    false -> xae_make_raw_ctor(Fields, Tag, RawKind, xae_opt_pts(Cpts), G1, al_str(Mksym), Freqs)
                end,
                G1
            ),
            G3 = xae_env_define_global(
                Predsym,
                xae_make_clo(
                    [v],
                    [
                        case (RawKind =:= 'raw-f64') of
                            true -> ['__xae_b_raw-f64-struct-p', v, Nf, [quote, Tag]];
                            false -> case (RawKind =:= 'raw-i64') of
                                true -> ['__xae_b_raw-i64-struct-p', v, Nf, [quote, Tag]];
                                false -> [
                                    'and',
                                    ['__xae_b_plain-vec-p', v],
                                    [
                                        'and',
                                        ['__xae_b_fx=', ['__xae_b_vec-len', v], al_wrap((Nf + 1))],
                                        ['__xae_b_eq', ['__xae_b_vec-ref', v, 0], [quote, Tag]]
                                    ]
                                ]
                            end
                        end
                    ],
                    nil,
                    G2,
                    al_str(Predsym)
                ),
                G2
            ),
            G4 = xae_defstruct_fields_loop(Nstr, Fields, 1, G3, Pts, Cpts, Rawi64, Fupds, xae_t12_tscope(Tpset)),
            {values, Sname, G4}
        end
    end.

%% Index of a string in a list of strings, or -1.
% -spec xae_str_index(string(), any(), integer()) -> integer().
xae_str_index(S, Xs, I) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> -1;
        false -> case (al_car(Xs) =:= S) of
            true -> I;
            false -> xae_str_index(S, al_cdr(Xs), al_wrap((I + 1)))
        end
    end.

%% Slot descriptor of one generic struct/variant field for parameterized-impl element checks: the header index k of a
%% bare type parameter; (list . d) / (vec . d) / (pvec . d) / (map . d) for an element (map: value) of descriptor d;
%% (opt . d) for `(? T)`; (pair d1 . d2); (tup d ...); or -1 for a field no constraint reaches. A `(fn ...)` field
%% holds no inspectable element, so it is deliberately -1 (as are unions and nested user types).
xae_gslot_desc(Texpr, Tparams) ->
    case (is_atom(Texpr) andalso (not (Texpr =:= nil orelse Texpr =:= []))) of
        true -> xae_str_index(string:lowercase(al_str(Texpr)), Tparams, 0);
        false -> case ((is_list(Texpr) andalso Texpr =/= []) andalso
            al_truthy(xae_proper_list_p(Texpr)) andalso
            is_atom(al_car(Texpr)) andalso
            (not al_null(al_car(Texpr)))) of
            true -> H = xae_unbang_type_str(al_car(Texpr)),
            As = al_cdr(Texpr),
            case (((H =:= "list") orelse (H =:= "vec") orelse (H =:= "pvec")) andalso
                (is_list(As) andalso As =/= [])) of
                true -> xae_gslot_wrap(al_sym(H), xae_gslot_desc(al_car(As), Tparams));
                false -> case ((H =:= "map") andalso (is_list(As) andalso As =/= []) andalso al_pairp(al_cdr(As))) of
                    true -> xae_gslot_wrap(map, xae_gslot_desc(al_car(al_cdr(As)), Tparams));
                    false -> case ((H =:= "?") andalso (is_list(As) andalso As =/= [])) of
                        true -> xae_gslot_wrap(opt, xae_gslot_desc(al_car(As), Tparams));
                        false -> case ((H =:= "pair") andalso (is_list(As) andalso As =/= []) andalso al_pairp(al_cdr(As))) of
                            true -> D1 = xae_gslot_desc(al_car(As), Tparams),
                            D2 = xae_gslot_desc(al_car(al_cdr(As)), Tparams),
                            case ((D1 =:= -1) andalso (D2 =:= -1)) of
                                true -> -1;
                                false -> [pair | al_cons(D1, D2)]
                            end;
                            false -> case (H =:= "tuple") of
                                true -> Ds = xae_gslot_descs_of(As, Tparams, nil),
                                case al_truthy(xae_list_all_p(fun(D) -> (D =:= -1) end, Ds)) of
                                    true -> -1;
                                    false -> al_cons(tup, Ds)
                                end;
                                false -> -1
                            end
                        end
                    end
                end
            end;
            false -> -1
        end
    end.

%% Wraps an element descriptor in a container descriptor, or -1 when the element is unconstrained.
% -spec xae_gslot_wrap(atom(), any()) -> any().
xae_gslot_wrap(Kind, D) ->
    case (D =:= -1) of
        true -> -1;
        false -> al_cons(Kind, D)
    end.

%% Descriptors of a list of type expressions.
xae_gslot_descs_of(Ts, Tparams, Acc) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> lists:reverse(Acc);
        false -> xae_gslot_descs_of(al_cdr(Ts), Tparams, al_cons(xae_gslot_desc(al_car(Ts), Tparams), Acc))
    end.

%% Slot descriptors of every declared field in order (an untyped field gets -1).
xae_gslot_descs(Fields, Tparams, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_gslot_descs(
                al_cdr(Fields),
                Tparams,
                al_cons(case (al_pairp(al_car(Fields)) andalso al_pairp(al_cdr(al_car(Fields)))) of
                    true -> xae_gslot_desc(al_car(al_cdr(al_car(Fields))), Tparams);
                    false -> -1
                end, Acc)
            )
    end.

%% Per-variant slot descriptors of a generic data declaration, in variant (tag) order.
xae_gslot_variants(Vs, Tparams, Acc) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_gslot_variants(
                al_cdr(Vs),
                Tparams,
                al_cons(case al_pairp(al_car(Vs)) of
                    true -> xae_gslot_descs(al_cdr(al_car(Vs)), Tparams, nil);
                    false -> nil
                end, Acc)
            )
    end.

%% Computes the polynomial rolling hash over an ADT type name matching the compiler's variant tag base.
xae_data_hash_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false -> xae_data_hash_loop(S, al_wrap((I + 1)), N, al_mod(((Acc * 31) + al_at(S, I)), 100000))
    end.

%% Allocates an ADT base tag exactly like the compiler's xa-data-alloc-base-loop: the slot 1000 + 64 * hash, linearly
%% probing to the next slot when an earlier data type owns it, so colliding names evaluate with the compiled tags.
xae_data_alloc_base_loop(H, Cnt, Smap) ->
    case (Cnt >= 100000) of
        true -> xae_raise("Data error: exhausted ADT tag space");
        false ->
            Base = (1000 + (H * 64)),
            case al_null(maps:get(al_sym(("__data_base:" ++ al_str(Base))), Smap, nil)) of
                true -> Base;
                false -> xae_data_alloc_base_loop(al_mod((H + 1), 100000), al_wrap((Cnt + 1)), Smap)
            end
    end.

%% Derives an ADT's deterministic integer base tag (1000 + hash*64, reserving a 64-tag slot per type) in declaration
%% order against the data types already evaluated in `smap`.
xae_data_base_tag(Tlow, Smap) ->
    xae_data_alloc_base_loop(xae_data_hash_loop(Tlow, 0, al_len(Tlow), 7), 0, Smap).

%% Defines variant-checked field accessor closures (V-f) for one ADT variant in global scope.
xae_data_fields_loop(Vlow, Fields, Idx, Nf, Vtag, Genv, Pts, Tpt) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> Genv;
        false ->
            Fstr = string:lowercase(al_str(al_car(Fields))),
            Accsym = al_sym((Vlow ++ "-" ++ Fstr)),
            _Ra = xae_chk_reserved_name(Accsym),
            Chk = [
                'and',
                ['__xae_b_vecp', v],
                [
                    'and',
                    ['__xae_b_fx=', ['__xae_b_vec-len', v], al_wrap((Nf + 1))],
                    ['__xae_b_eq', ['__xae_b_vec-ref', v, 0], Vtag]
                ]
            ],
            Body = [
                'if',
                Chk,
                ['__xae_b_vec-ref', v, Idx],
                ['__xa_b_error', ("ADT accessor tag mismatch: " ++ Vlow ++ "-" ++ Fstr)]
            ],
            G1 = xae_env_define_global(
                Accsym,
                xae_make_clo_t([v], [Body], nil, Genv, al_str(Accsym), nil, nil, nil, [Tpt], al_car(Pts)),
                Genv
            ),
            xae_data_fields_loop(Vlow, al_cdr(Fields), al_wrap((Idx + 1)), Nf, Vtag, G1, al_cdr(Pts), Tpt)
    end.

%% Mirrors the compiler's per-variant `data` checks in declaration order (malformed variant list, 64-variant cap, variant
%% spec shape, reserved nil/t/_ names, field specs) with identical messages, before duplicate-variant checks.
% -spec xae_data_precheck_loop(string(), any(), integer()) -> boolean().
xae_data_precheck_loop(Tstr, Variants, K) ->
    case (Variants =:= nil orelse Variants =:= []) of
        true -> true;
        false -> case (not (is_list(Variants) andalso Variants =/= [])) of
            true -> xae_raise(("Data error: malformed data declaration in " ++ Tstr));
            false -> case (K >= 64) of
                true -> xae_raise(("Data error: too many variants (max 64) in " ++ Tstr));
                false -> V = al_car(Variants),
                case (not (is_atom(V) orelse
                    ((is_list(V) andalso V =/= []) andalso
                        al_truthy(xae_proper_list_p(V)) andalso
                        is_atom(al_car(V))))) of
                    true -> xae_raise(("Data error: invalid variant spec in " ++ Tstr));
                    false ->
                        Vlow = string:lowercase(al_str(case is_atom(V) of
    true -> V;
    false -> al_car(V)
end)),
                        case ((Vlow =:= "nil") orelse
                            (Vlow =:= "t") orelse
                            (Vlow =:= "_") orelse
                            (Vlow =:= "record") orelse
                            (Vlow =:= ":")) of
                            true -> xae_raise(("Data error: reserved variant name " ++ Vlow));
                            false ->
                                xae_validate_fields(
                                    case (is_list(V) andalso V =/= []) of
                                        true -> al_cdr(V);
                                        false -> nil
                                    end,
                                    "Data error",
                                    (Tstr ++ "/" ++ Vlow),
                                    #{}
                                ),
                                xae_data_precheck_loop(Tstr, al_cdr(Variants), al_wrap((K + 1)))
                        end
                end
            end
        end
    end.

%% Validates ADT variant declarations up front (max 64 variants, unique names, valid field types) before mutating genv.
xae_data_validate_loop(Tstr, Variants, K, Smap, Seen, Acc, Tpset) ->
    case (Variants =:= nil orelse Variants =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Variants) andalso Variants =/= [])) of
            true -> xae_raise("data: malformed variant list");
            false -> case (K >= 64) of
                true -> xae_raise(("Data error: too many variants (max 64) in " ++ Tstr));
                false -> V = al_car(Variants),
                case (not (is_atom(V) orelse ((is_list(V) andalso V =/= []) andalso is_atom(al_car(V))))) of
                    true -> xae_raise(("data: malformed variant " ++ xae_format_sexp(V)));
                    false ->
                        VsymRaw = case is_atom(V) of
                            true -> V;
                            false -> al_car(V)
                        end,
                        Vlow = string:lowercase(al_str(VsymRaw)),
                        Vsym = al_sym(Vlow),
                        case (maps:is_key(Vlow, Seen) orelse (not al_null(maps:get(al_sym(("__dvar:" ++ Vlow)), Smap, nil)))) of
                            true -> xae_raise(("Data error: duplicate variant name " ++ Vlow));
                            false ->
                                RawFields = case (is_list(V) andalso V =/= []) of
                                    true -> al_cdr(V);
                                    false -> nil
                                end,
                                Fields = xae_strip_param_types(RawFields, "data", Smap, Tpset),
                                xae_data_validate_loop(
                                    Tstr,
                                    al_cdr(Variants),
                                    al_wrap((K + 1)),
                                    Smap,
                                    al_put(Seen, Vlow, true),
                                    al_cons(al_vec([
                                        Vsym,
                                        Fields,
                                        xae_field_pts(RawFields, Tpset, Smap),
                                        xae_t12_field_reqs(RawFields, Fields, Smap, Tpset)
                                    ]), Acc),
                                    Tpset
                                )
                        end
                end
            end
        end
    end.

%% Registers each validated ADT variant tag and defines its constructor, variant predicate, and field accessors; `tsc`
%% is the generic ADT's type scope its constructors check field invariants under (`xae-t12-tscope`).
xae_data_commit_loop(Vspecs, BaseTag, K, Genv, AritiesRev, Tpt, Tsc) ->
    case (Vspecs =:= nil orelse Vspecs =:= []) of
        true -> {values, lists:reverse(AritiesRev), Genv};
        false ->
            Spec = al_car(Vspecs),
            VsymRaw = al_at(Spec, 0),
            Vlow = string:lowercase(al_str(VsymRaw)),
            Vsym = al_sym(Vlow),
            Fields = al_at(Spec, 1),
            Fpts = al_at(Spec, 2),
            Nf = xae_proper_list_len_loop(Fields, 0),
            Vtag = (BaseTag + K),
            Vpredsym = al_sym((Vlow ++ "-p")),
            _Rv = xae_chk_reserved_name(Vsym),
            _Rp = xae_chk_reserved_name(Vpredsym),
            G1 = xae_genv_with_structs(
                Genv,
                al_put(al_put(xae_genv_structs(Genv), al_sym(("__dvar:" ++ Vlow)), al_cons(Vtag, Nf)), al_sym(("__dvar_dt:" ++ Vlow)), al_car(Tpt))
            ),
            CtorBody = case (Nf =:= 0) of
                true -> al_vec([Vtag]);
                false -> ['__xae_b_vec' | al_cons(Vtag, Fields)]
            end,
            G2 = xae_env_define_global(
                Vsym,
                xae_make_clo_t(Fields, [CtorBody], Tsc, G1, Vlow, al_at(Spec, 3), nil, nil, xae_opt_pts(Fpts), nil),
                G1
            ),
            G3 = xae_env_define_global(
                Vpredsym,
                xae_make_clo(
                    [v],
                    [
                        [
                            'and',
                            ['__xae_b_vecp', v],
                            [
                                'and',
                                ['__xae_b_fx=', ['__xae_b_vec-len', v], al_wrap((Nf + 1))],
                                ['__xae_b_eq', ['__xae_b_vec-ref', v, 0], Vtag]
                            ]
                        ]
                    ],
                    nil,
                    G2,
                    al_str(Vpredsym)
                ),
                G2
            ),
            G4 = xae_data_fields_loop(Vlow, Fields, 1, Nf, Vtag, G3, Fpts, Tpt),
            xae_data_commit_loop(
                al_cdr(Vspecs),
                BaseTag,
                al_wrap((K + 1)),
                G4,
                al_cons(Nf, AritiesRev),
                Tpt,
                Tsc
            )
    end.

%% Evaluates (data ...), rejecting a duplicate type, allocating its tag base as the compiler does, and defining the type
%% predicate plus all variants.
xae_eval_data(Args, Genv) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> xae_raise("data requires type name");
        false ->
            Hinfo = xae_parse_type_hdr(al_car(Args), "Data error"),
            Tlow = al_at(Hinfo, 0),
            Ntparams = al_at(Hinfo, 1),
            Tname = al_sym(Tlow),
            Smap = xae_genv_structs(Genv),
            BaseTag = xae_data_base_tag(Tlow, Smap),
            Bkey = al_sym(("__data_base:" ++ al_str(BaseTag))),
            Bhit = maps:get(al_sym(("__dtype:" ++ Tlow)), Smap, nil),
            case (not (Bhit =:= nil orelse Bhit =:= [])) of
                true -> xae_raise(("Data error: duplicate data type " ++ Tlow));
                false ->
                    _Sclash = case al_null(maps:get(al_sym(("__stype:" ++ Tlow)), Smap, nil)) of
                        true -> true;
                        false -> xae_raise(("Data error: type " ++ Tlow ++ " conflicts with existing struct type"))
                    end,
                    Tpredsym = al_sym((Tlow ++ "-p")),
                    _Rtp = xae_chk_reserved_name(Tpredsym),
                    Smap0 = xae_smap_add_all_tparams(
                        al_put(al_put(Smap, al_sym(("__typ_decl:" ++ Tlow)), Ntparams), al_sym(("__typ_params:" ++ Tlow)), al_at(Hinfo, 2)),
                        al_at(Hinfo, 2)
                    ),
                    Tpset = xae_tparam_set(al_at(Hinfo, 2), #{}),
                    _Vchk = xae_data_precheck_loop(Tlow, al_cdr(Args), 0),
                    Pvars = xae_promote_data_variants(al_cdr(Args), Smap0, Tpset, nil),
                    Vspecs = xae_data_validate_loop(Tlow, Pvars, 0, Smap0, #{}, nil, Tpset),
                    Smapd = al_put(al_put(Smap0, Bkey, Tlow), al_sym(("__dtype:" ++ Tlow)), al_cons(BaseTag, xae_proper_list_len_loop(Vspecs, 0))),
                    G1 = xae_genv_with_structs(
                        Genv,
                        case (Ntparams =:= 0) of
                            true -> Smapd;
                            false ->
                                xae_evar_register(
                                    al_put(Smapd, al_sym(("__gslots:" ++ Tlow)), al_vec([data, xae_gslot_variants(Pvars, al_at(Hinfo, 2), nil)])),
                                    Tlow,
                                    al_at(Hinfo, 2),
                                    xae_variant_field_types(Pvars, nil)
                                )
                        end
                    ),
                    {values, Arities, G2} = xae_data_commit_loop(
                        Vspecs,
                        BaseTag,
                        0,
                        G1,
                        nil,
                        xae_struct_pt(Tlow),
                        xae_t12_tscope(xae_tparam_set(al_at(Hinfo, 2), #{}))
                    ),
                    Nv = xae_proper_list_len_loop(Arities, 0),
                    G3 = case (Nv =:= 0) of
                        true -> xae_env_define_global(Tpredsym, xae_make_clo([v], [nil], nil, G2, al_str(Tpredsym)), G2);
                        false ->
                            xae_env_define_global(
                                Tpredsym,
                                xae_make_clo(
                                    [v],
                                    [
                                        [
                                            'and',
                                            ['__xae_b_vecp', v],
                                            [
                                                'and',
                                                ['__xae_b_fx>=', ['__xae_b_vec-len', v], 1],
                                                [
                                                    'let',
                                                    [[tg, ['__xae_b_vec-ref', v, 0]]],
                                                    [
                                                        'and',
                                                        ['__xae_b_numberp', tg],
                                                        ['and', ['__xae_b_>=', tg, BaseTag], ['__xae_b_<', tg, al_wrap((BaseTag + Nv))]]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    nil,
                                    G2,
                                    al_str(Tpredsym)
                                ),
                                G2
                            )
                    end,
                    {values, Tname, G3}
            end
    end.

%% Evaluates a (type Alias Target) or (type (Alias T ...) Target) declaration as a no-op returning nil after validation.
xae_eval_type(Args, Genv) ->
    case (not (xae_proper_list_len_loop(Args, 0) =:= 2)) of
        true -> xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))");
        false ->
            Hinfo = xae_parse_type_alias_hdr(al_car(Args)),
            Aname = al_at(Hinfo, 0),
            Ntparams = al_at(Hinfo, 1),
            Tparams = al_at(Hinfo, 2),
            Rhs = al_car(al_cdr(Args)),
            Smap = xae_genv_structs(Genv),
            Prev = xae_lookup_alias(Aname, Smap),
            Decl = xae_lookup_tdecl_arity(Aname, Smap),
            case ((not (Prev =:= nil orelse Prev =:= [])) andalso
                (al_at(Prev, 0) =:= Tparams) andalso
                (al_at(Prev, 1) =:= Rhs)) of
                true -> {values, nil, Genv};
                false -> case (not (Prev =:= nil orelse Prev =:= [])) of
                    true -> xae_raise(("Type error: duplicate type alias " ++ Aname));
                    false -> case (not (Decl =:= nil orelse Decl =:= [])) of
                        true -> xae_raise(("Type error: duplicate type definition " ++ Aname));
                        false -> Smap1 = al_put(al_put(al_put(al_put(Smap, '__xae_has_alias', true), al_sym(("__typ_decl:" ++ Aname)), Ntparams), al_sym(("__typ_params:" ++ Aname)), Tparams), al_sym(("__typ_alias:" ++ Aname)), al_vec([Tparams, Rhs])),
                        _Cyc = xae_alias_check_dfs(Aname, #{}, #{}, Smap1),
                        _Val = xae_validate_and_expand_ret_type(
                            Rhs,
                            Smap1,
                            xae_tparam_set(Tparams, #{}),
                            xae_tparam_set(Tparams, #{})
                        ),
                        {values, nil, xae_genv_with_structs(Genv, Smap1)}
                    end
                end
            end
    end.

%% Substitutes type variables in `submap` and reduces concrete associated-type projections `(Assoc T ...)`.
% -spec xae_t15_subst_and_proj(any(), any(), any(), integer()) -> any().
xae_t15_subst_and_proj(Texpr, Submap, Ctx, Depth) ->
    case (Depth > 16) of
        true -> Texpr;
        false -> case (is_atom(Texpr) andalso (not (Texpr =:= nil orelse Texpr =:= []))) of
            true -> Low = string:lowercase(al_str(Texpr)),
            case maps:is_key(Low, Submap) of
                true -> maps:get(Low, Submap, nil);
                false -> Texpr
            end;
            false -> case ((is_list(Texpr) andalso Texpr =/= []) andalso
                al_truthy(xae_proper_list_p(Texpr)) andalso
                is_atom(al_car(Texpr)) andalso
                (not al_null(al_car(Texpr)))) of
                true -> H = string:lowercase(al_str(al_car(Texpr))),
                case (H =:= "quote") of
                    true -> Texpr;
                    false -> case al_truthy(xae_t15_record_head_p(H)) of
                        true -> al_cons(al_car(Texpr), xae_t15_subst_proj_rec_args(al_cdr(Texpr), Submap, Ctx, Depth, nil));
                        false -> case (not al_null(xae_t15_lookup_assoc(H, al_at(Ctx, 0)))) of
                            true -> Sargs = xae_t15_subst_proj_list(al_cdr(Texpr), Submap, Ctx, Depth, nil),
                            Res = xae_t15_eval_assoc_proj(H, Sargs, Ctx),
                            case (Res =:= nil orelse Res =:= []) of
                                true -> al_cons(al_car(Texpr), Sargs);
                                false -> xae_t15_subst_and_proj(Res, #{}, Ctx, al_wrap((Depth + 1)))
                            end;
                            false -> al_cons(al_car(Texpr), xae_t15_subst_proj_list(al_cdr(Texpr), Submap, Ctx, Depth, nil))
                        end
                    end
                end;
                false -> case (is_list(Texpr) andalso Texpr =/= []) of
                    true -> al_cons(xae_t15_subst_and_proj(al_car(Texpr), Submap, Ctx, Depth), xae_t15_subst_and_proj(al_cdr(Texpr), Submap, Ctx, Depth));
                    false -> Texpr
                end
            end
        end
    end.

%% Applies `xae-t15-subst-and-proj` element-wise over a list of type expressions.
% -spec xae_t15_subst_proj_list(any(), any(), any(), integer(), any()) -> any().
xae_t15_subst_proj_list(Xs, Submap, Ctx, Depth, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_t15_subst_proj_list(
                al_cdr(Xs),
                Submap,
                Ctx,
                Depth,
                al_cons(xae_t15_subst_and_proj(al_car(Xs), Submap, Ctx, Depth), Acc)
            )
    end.

%% Applies `xae-t15-subst-and-proj` to field types of `(record ...)` / `(!record ...)` while keeping keys and `&open`.
% local
% -spec xae_t15_subst_proj_rec_args(any(), any(), any(), integer(), any()) -> any().
xae_t15_subst_proj_rec_args(Args, Submap, Ctx, Depth, Acc) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Args),
            case ((is_list(A) andalso A =/= []) andalso
                al_truthy(xae_proper_list_p(A)) andalso
                is_atom(al_car(A)) andalso
                (not al_null(al_car(A))) andalso
                al_truthy(xae_t15_kw_sym_p(string:lowercase(al_str(al_car(A)))))) of
                true ->
                    N = xae_proper_list_len_loop(A, 0),
                    case (N =:= 2) of
                        true -> xae_t15_subst_proj_rec_args(
                            al_cdr(Args),
                            Submap,
                            Ctx,
                            Depth,
                            al_cons([al_car(A), xae_t15_subst_and_proj(al_car(al_cdr(A)), Submap, Ctx, Depth)], Acc)
                        );
                        false -> case ((N =:= 3) andalso
                            is_atom(al_car(al_cdr(A))) andalso
                            (string:lowercase(al_str(al_car(al_cdr(A)))) =:= ":opt")) of
                            true -> xae_t15_subst_proj_rec_args(
                                al_cdr(Args),
                                Submap,
                                Ctx,
                                Depth,
                                al_cons([al_car(A), al_car(al_cdr(A)), xae_t15_subst_and_proj(al_nth(2, A), Submap, Ctx, Depth)], Acc)
                            );
                            false -> xae_t15_subst_proj_rec_args(al_cdr(Args), Submap, Ctx, Depth, al_cons(A, Acc))
                        end
                    end;
                false -> xae_t15_subst_proj_rec_args(al_cdr(Args), Submap, Ctx, Depth, al_cons(A, Acc))
            end
    end.

%% Raw surface type of a quoted datum, matching the native monomorphizer (`xa-tr-quote-ty`).
% local
xae_t15_quote_raw_ty(Args) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> nil;
        false ->
            Q = al_car(Args),
            case (Q =:= nil orelse Q =:= []) of
                true -> nil;
                false -> case (Q =:= true) of
                    true -> bool;
                    false -> case is_list(Q) of
                        true -> str;
                        false -> case is_float(Q) of
                            true -> f64;
                            false -> case is_number(Q) of
                                true -> case al_truthy(xae_fix61p(Q)) of
                                    true -> i64;
                                    false -> nil
                                end;
                                false -> case is_atom(Q) of
                                    true -> sym;
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
    end.

%% The shared non-nil raw type of every element in `args`, or nil when empty, any element is untyped, or two disagree.
% local
xae_t15_uniform_raw_ty(Args, Env, Ctx, First) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> First;
        false ->
            Ty = xae_t15_infer_raw_ty(al_car(Args), Env, Ctx),
            case (Ty =:= nil orelse Ty =:= []) of
                true -> nil;
                false -> case (First =:= nil orelse First =:= []) of
                    true -> xae_t15_uniform_raw_ty(al_cdr(Args), Env, Ctx, Ty);
                    false -> case (xae_t15_ty_norm_str(Ty) =:= xae_t15_ty_norm_str(First)) of
                        true -> xae_t15_uniform_raw_ty(al_cdr(Args), Env, Ctx, First);
                        false -> nil
                    end
                end
            end
    end.

%% True when every argument in a non-empty list infers the scalar raw type `want`.
% local
% -spec xae_t15_all_raw_ty_p(any(), any(), any(), string()) -> boolean().
xae_t15_all_raw_ty_p(Args, Env, Ctx, Want) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> true;
        false -> Ty = xae_t15_infer_raw_ty(al_car(Args), Env, Ctx),
        case ((not (Ty =:= nil orelse Ty =:= [])) andalso (xae_t15_ty_norm_str(Ty) =:= Want)) of
            true -> xae_t15_all_raw_ty_p(al_cdr(Args), Env, Ctx, Want);
            false -> nil
        end
    end.

%% Extends raw-type `env` across `let`/`let*`/`par-let` bindings for expression type inference.
% local
% -spec xae_t15_infer_let_env(any(), any(), any(), boolean(), any()) -> any().
xae_t15_infer_let_env(Bnds, Outer, Cur, IsStar, Ctx) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> Cur;
        false ->
            B = al_car(Bnds),
            RhsEnv = case al_truthy(IsStar) of
                true -> Cur;
                false -> Outer
            end,
            case (not ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)))) of
                true -> xae_t15_infer_let_env(al_cdr(Bnds), Outer, Cur, IsStar, Ctx);
                false ->
                    Lhs = al_car(B),
                    Rhs = al_car(al_cdr(B)),
                    case ((is_list(Lhs) andalso Lhs =/= []) andalso is_atom(al_car(Lhs)) andalso al_pairp(al_cdr(Lhs))) of
                        true ->
                            xae_t15_infer_let_env(
                                al_cdr(Bnds),
                                Outer,
                                al_put(Cur, string:lowercase(al_str(al_car(Lhs))), al_car(al_cdr(Lhs))),
                                IsStar,
                                Ctx
                            );
                        false ->
                            Vn = case (is_atom(Lhs) andalso (not (Lhs =:= nil orelse Lhs =:= []))) of
                                true -> string:lowercase(al_str(Lhs));
                                false -> ""
                            end,
                            xae_t15_infer_let_env(
                                al_cdr(Bnds),
                                Outer,
                                case (Vn =:= "") of
                                    true -> Cur;
                                    false -> al_put(Cur, Vn, xae_t15_infer_raw_ty(Rhs, RhsEnv, Ctx))
                                end,
                                IsStar,
                                Ctx
                            )
                    end
            end
    end.

%% Infers the raw surface type of the last expression in a non-empty sequence.
% local
xae_t15_infer_seq_raw_ty(Es, Env, Ctx) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> nil;
        false -> case al_null(al_cdr(Es)) of
            true -> xae_t15_infer_raw_ty(al_car(Es), Env, Ctx);
            false -> xae_t15_infer_seq_raw_ty(al_cdr(Es), Env, Ctx)
        end
    end.

%% Extracts raw field types from an ADT variant's `(field Type)` specs for pattern type binding.
% local
xae_t15_data_vftys(Fs, Acc) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Fld = al_car(Fs),
            xae_t15_data_vftys(
                al_cdr(Fs),
                al_cons(case ((is_list(Fld) andalso Fld =/= []) andalso al_pairp(al_cdr(Fld))) of
                    true -> al_car(al_cdr(Fld));
                    false -> nil
                end, Acc)
            )
    end.

%% Registers ADT variant constructors and field types from plain or generic `(data ...)` forms into `smap`.
xae_t15_reg_data_form(F, Smap) ->
    case (not al_pairp(al_cdr(F))) of
        true -> Smap;
        false ->
            Hdr = al_car(al_cdr(F)),
            case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= []))) of
                true -> xae_t15_reg_data_vs(al_cdr(al_cdr(F)), string:lowercase(al_str(Hdr)), nil, Smap);
                false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
                    is_atom(al_car(Hdr)) andalso
                    (not al_null(al_car(Hdr)))) of
                    true -> Hi = xae_parse_type_hdr(Hdr, "Data error"),
                    xae_t15_reg_data_vs(al_cdr(al_cdr(F)), al_at(Hi, 0), al_at(Hi, 2), Smap);
                    false -> Smap
                end
            end
    end.

%% Registers each variant of an ADT (plain or generic with type params `tps`) into `smap`.
% local
% -spec xae_t15_reg_data_vs(any(), string(), any(), any()) -> any().
xae_t15_reg_data_vs(Vs, Dn, Tps, Smap) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Smap;
        false ->
            V = al_car(Vs),
            Vsym = case ((is_list(V) andalso V =/= []) andalso is_atom(al_car(V)) andalso (not al_null(al_car(V)))) of
                true -> al_car(V);
                false -> case (is_atom(V) andalso (not (V =:= nil orelse V =:= []))) of
                    true -> V;
                    false -> nil
                end
            end,
            Sm2 = case (Vsym =:= nil orelse Vsym =:= []) of
                true -> Smap;
                false ->
                    Vn = string:lowercase(al_str(Vsym)),
                    Ftys = case (is_list(V) andalso V =/= []) of
                        true ->
                            xae_t15_data_vftys(
                                xae_rewrite_fields_type_promote(al_cdr(V), Smap, xae_tparam_set(Tps, #{}), nil),
                                nil
                            );
                        false -> nil
                    end,
                    case (Tps =:= nil orelse Tps =:= []) of
                        true -> al_put(al_put(Smap, al_sym(("__t15_ctor:" ++ Vn)), al_sym(Dn)), al_sym(("__t15_vftys:" ++ Vn)), Ftys);
                        false -> al_put(Smap, al_sym(("__t15_gvftys:" ++ Vn)), al_vec([Dn, Tps, Ftys]))
                    end
            end,
            xae_t15_reg_data_vs(al_cdr(Vs), Dn, Tps, Sm2)
    end.

%% Unwraps an option surface type `(? T)` (expanding non-generic aliases up to 8 hops) to `T`, else nil.
% -spec xae_t15_unwrap_opt_ty(any(), any(), integer()) -> any().
xae_t15_unwrap_opt_ty(Ty, Smap, D) ->
    case ((Ty =:= nil orelse Ty =:= []) orelse (D > 8)) of
        true -> nil;
        false -> case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
            true -> A = xae_lookup_alias(string:lowercase(al_str(Ty)), Smap),
            case ((is_tuple(A) andalso element(1, A) =:= al_vec) andalso (not al_pairp(al_at(A, 0)))) of
                true -> xae_t15_unwrap_opt_ty(al_at(A, 1), Smap, al_wrap((D + 1)));
                false -> nil
            end;
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                al_truthy(xae_proper_list_p(Ty)) andalso
                is_atom(al_car(Ty)) andalso
                (string:lowercase(al_str(al_car(Ty))) =:= "?") andalso
                al_pairp(al_cdr(Ty)) andalso
                al_null(al_cdr(al_cdr(Ty)))) of
                true -> al_car(al_cdr(Ty));
                false -> nil
            end
        end
    end.

%% Sequentially binds `if-some`/`when-some` variables in `env` to their declared type or unwrapped `(? T)` element type.
xae_t15_bind_some_env(Spec, Env, Ctx) ->
    case (not (is_list(Spec) andalso Spec =/= [])) of
        true -> Env;
        false ->
            Single = ((is_atom(al_car(Spec)) andalso (not al_null(al_car(Spec)))) orelse
                (al_pairp(al_car(Spec)) andalso
                    is_atom(al_car(al_car(Spec))) andalso
                    al_pairp(al_cdr(al_car(Spec))) andalso
                    al_null(al_cdr(al_cdr(al_car(Spec)))) andalso
                    al_pairp(al_cdr(Spec)) andalso
                    al_null(al_cdr(al_cdr(Spec))))),
            Bs = case al_truthy(Single) of
                true -> [Spec];
                false -> Spec
            end,
            xae_t15_bind_some_loop(Bs, Env, Ctx)
    end.

%% Binds each `(lhs rhs)` entry of an `if-some`/`when-some` binding list into `env`.
% local
xae_t15_bind_some_loop(Bs, Env, Ctx) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Env;
        false ->
            B = al_car(Bs),
            case (not ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)))) of
                true -> xae_t15_bind_some_loop(al_cdr(Bs), Env, Ctx);
                false ->
                    Lhs = al_car(B),
                    Rhs = al_car(al_cdr(B)),
                    case ((is_list(Lhs) andalso Lhs =/= []) andalso
                        is_atom(al_car(Lhs)) andalso
                        (not al_null(al_car(Lhs))) andalso
                        al_pairp(al_cdr(Lhs))) of
                        true -> xae_t15_bind_some_loop(
                            al_cdr(Bs),
                            al_put(Env, string:lowercase(al_str(al_car(Lhs))), al_car(al_cdr(Lhs))),
                            Ctx
                        );
                        false -> case (is_atom(Lhs) andalso (not (Lhs =:= nil orelse Lhs =:= []))) of
                            true -> Rty = xae_t15_infer_raw_ty(Rhs, Env, Ctx),
                            Uty = xae_t15_unwrap_opt_ty(Rty, al_at(Ctx, 0), 0),
                            xae_t15_bind_some_loop(al_cdr(Bs), al_put(Env, string:lowercase(al_str(Lhs)), Uty), Ctx);
                            false -> xae_t15_bind_some_loop(al_cdr(Bs), Env, Ctx)
                        end
                    end
            end
    end.

%% Instantiates the field types of ADT constructor `hn` against scrutinee type `scr-ty`, or nil when unknown.
% local
% -spec xae_t15_match_variant_ftys(string(), any(), any()) -> any().
xae_t15_match_variant_ftys(Hn, ScrTy, Smap) ->
    Plain = maps:get(al_sym(("__t15_vftys:" ++ Hn)), Smap, nil),
    case (not (Plain =:= nil orelse Plain =:= [])) of
        true -> Plain;
        false ->
            Gv = maps:get(al_sym(("__t15_gvftys:" ++ Hn)), Smap, nil),
            case ((Gv =:= nil orelse Gv =:= []) orelse
                (not ((is_list(ScrTy) andalso ScrTy =/= []) andalso
                    al_truthy(xae_proper_list_p(ScrTy)) andalso
                    is_atom(al_car(ScrTy))))) of
                true -> nil;
                false ->
                    Tps = al_at(Gv, 1),
                    case ((string:lowercase(al_str(al_car(ScrTy))) =:= al_at(Gv, 0)) andalso
                        (xae_proper_list_len_loop(Tps, 0) =:= xae_proper_list_len_loop(al_cdr(ScrTy), 0))) of
                        true -> xae_t15_subst_list(al_at(Gv, 2), xae_t21n_zip(Tps, al_cdr(ScrTy), #{}), nil);
                        false -> nil
                    end
            end
    end.

%% Maps `xae-t15-subst-many` over a list of raw field type expressions.
% local
xae_t15_subst_list(Ts, Bm, Acc) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_t15_subst_list(
                al_cdr(Ts),
                Bm,
                al_cons(case al_null(al_car(Ts)) of
                    true -> nil;
                    false -> xae_t15_subst_many(al_car(Ts), Bm)
                end, Acc)
            )
    end.

%% Zips sub-patterns `pats` with field types `ftys`, extending `env` with typed pattern bindings.
% local
xae_t15_bind_pat_zip(Pats, Ftys, Env, Smap) ->
    case ((not (is_list(Pats) andalso Pats =/= [])) orelse (not (is_list(Ftys) andalso Ftys =/= []))) of
        true -> Env;
        false ->
            xae_t15_bind_pat_zip(
                al_cdr(Pats),
                al_cdr(Ftys),
                xae_t15_bind_pat_ty(al_car(Pats), al_car(Ftys), Env, Smap),
                Smap
            )
    end.

%% Binds every sub-pattern in `pats` against one uniform element type `ety`.
% local
xae_t15_bind_pat_all(Pats, Ety, Env, Smap) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> Env;
        false -> xae_t15_bind_pat_all(al_cdr(Pats), Ety, xae_t15_bind_pat_ty(al_car(Pats), Ety, Env, Smap), Smap)
    end.

%% Binds pattern variables in `pat` against raw scrutinee type `scr-ty` after shadowing outer names.
xae_t15_bind_pat_env(Pat, ScrTy, Env, Ctx) ->
    Env0 = xae_t15_shadow_pat_vars(Pat, Env),
    xae_t15_bind_pat_ty(Pat, ScrTy, Env0, al_at(Ctx, 0)).

%% Walks pattern `pat` against `scr-ty`, populating typed variable entries in `env`.
% local
xae_t15_bind_pat_ty(Pat, ScrTy, Env, Smap) ->
    case (is_atom(Pat) andalso (not (Pat =:= nil orelse Pat =:= []))) of
        true -> S = string:lowercase(al_str(Pat)),
        case ((S =:= "_") orelse
            (S =:= "t") orelse
            (S =:= "nil") orelse
            ((al_len(S) > 0) andalso (al_at(S, 0) =:= 58)) orelse
            (not al_null(maps:get(al_sym(("__t15_ctor:" ++ S)), Smap, nil))) orelse
            (not al_null(maps:get(al_sym(("__dvar:" ++ S)), Smap, nil)))) of
            true -> Env;
            false -> al_put(Env, S, ScrTy)
        end;
        false -> case (not ((is_list(Pat) andalso Pat =/= []) andalso
            al_truthy(xae_proper_list_p(Pat)) andalso
            is_atom(al_car(Pat)) andalso
            (not al_null(al_car(Pat))))) of
            true -> Env;
            false -> Hn = string:lowercase(al_str(al_car(Pat))),
            Ps = al_cdr(Pat),
            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit") orelse (Hn =:= "or")) of
                true -> Env;
                false -> case ((Hn =:= ":") andalso (is_list(Ps) andalso Ps =/= []) andalso al_pairp(al_cdr(Ps))) of
                    true -> xae_t15_bind_pat_ty(al_car(Ps), al_car(al_cdr(Ps)), Env, Smap);
                    false -> case ((Hn =:= "cons") andalso
                        (is_list(Ps) andalso Ps =/= []) andalso
                        al_pairp(al_cdr(Ps)) andalso
                        al_null(al_cdr(al_cdr(Ps))) andalso
                        (is_list(ScrTy) andalso ScrTy =/= []) andalso
                        al_truthy(xae_proper_list_p(ScrTy)) andalso
                        is_atom(al_car(ScrTy))) of
                        true -> Sh = string:lowercase(al_str(al_car(ScrTy))),
                        case ((Sh =:= "pair") andalso al_pairp(al_cdr(ScrTy)) andalso al_pairp(al_cdr(al_cdr(ScrTy)))) of
                            true -> xae_t15_bind_pat_ty(
                                al_car(al_cdr(Ps)),
                                al_nth(2, ScrTy),
                                xae_t15_bind_pat_ty(al_car(Ps), al_car(al_cdr(ScrTy)), Env, Smap),
                                Smap
                            );
                            false -> case ((Sh =:= "list") andalso al_pairp(al_cdr(ScrTy))) of
                                true -> xae_t15_bind_pat_ty(
                                    al_car(al_cdr(Ps)),
                                    ScrTy,
                                    xae_t15_bind_pat_ty(al_car(Ps), al_car(al_cdr(ScrTy)), Env, Smap),
                                    Smap
                                );
                                false -> Env
                            end
                        end;
                        false -> case (((Hn =:= "list") orelse (Hn =:= "vec")) andalso
                            (is_list(ScrTy) andalso ScrTy =/= []) andalso
                            al_truthy(xae_proper_list_p(ScrTy)) andalso
                            is_atom(al_car(ScrTy)) andalso
                            al_pairp(al_cdr(ScrTy))) of
                            true -> Sh_1 = string:lowercase(al_str(al_car(ScrTy))),
                            case ((Sh_1 =:= Hn) orelse ((Hn =:= "vec") andalso (Sh_1 =:= "pvec"))) of
                                true -> xae_t15_bind_pat_all(Ps, al_car(al_cdr(ScrTy)), Env, Smap);
                                false -> Env
                            end;
                            false -> Ftys = xae_t15_match_variant_ftys(Hn, ScrTy, Smap),
                            case (not (Ftys =:= nil orelse Ftys =:= [])) of
                                true -> xae_t15_bind_pat_zip(Ps, Ftys, Env, Smap);
                                false -> Env
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when `test` is an unshadowed `t` or `else` default `cond` clause test.
% local
% -spec xae_t15_cond_default_p(any(), any()) -> boolean().
xae_t15_cond_default_p(Test, Env) ->
    case is_atom(Test) of
        true ->
            case (not (Test =:= nil orelse Test =:= [])) of
                true ->
                    begin
                        S = string:lowercase(al_str(Test)),
                        (((S =:= "t") orelse (S =:= "else")) andalso (not maps:is_key(S, Env)))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Infers the shared raw surface type of an exhaustive `cond` whose clauses all agree on one non-nil type.
% local
xae_t15_infer_cond_raw_ty(Cls, Env, Ctx, First) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> nil;
        false ->
            Cl = al_car(Cls),
            Rem = al_cdr(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso
                al_truthy(xae_proper_list_p(Cl)) andalso
                al_pairp(al_cdr(Cl)))) of
                true -> nil;
                false ->
                    Ty = xae_t15_infer_seq_raw_ty(al_cdr(Cl), Env, Ctx),
                    case (Ty =:= nil orelse Ty =:= []) of
                        true -> nil;
                        false -> case ((not (First =:= nil orelse First =:= [])) andalso
                            (not (xae_t15_ty_norm_str(Ty) =:= xae_t15_ty_norm_str(First)))) of
                            true -> nil;
                            false -> case (Rem =:= nil orelse Rem =:= []) of
                                true -> case al_truthy(xae_t15_cond_default_p(al_car(Cl), Env)) of
                                    true -> Ty;
                                    false -> nil
                                end;
                                false -> xae_t15_infer_cond_raw_ty(
                                    Rem,
                                    Env,
                                    Ctx,
                                    case (First =:= nil orelse First =:= []) of
                                        true -> Ty;
                                        false -> First
                                    end
                                )
                            end
                        end
                    end
            end
    end.

%% Extracts the body expression list of a `match` clause `(pat [:when guard] body...)`.
% local
xae_t15_match_cl_body(Cl) ->
    Rest = al_cdr(Cl),
    case ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (not al_null(al_car(Rest))) andalso
        (string:lowercase(al_str(al_car(Rest))) =:= ":when") andalso
        al_pairp(al_cdr(Rest))) of
        true -> al_cdr(al_cdr(Rest));
        false -> Rest
    end.

%% Infers the shared raw surface type of a `match` whose clauses all agree on one non-nil type.
% local
xae_t15_infer_match_raw_ty(ScrTy, Cls, Env, Ctx, First) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> First;
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso
                al_truthy(xae_proper_list_p(Cl)) andalso
                al_pairp(al_cdr(Cl)))) of
                true -> nil;
                false ->
                    Env2 = xae_t15_bind_pat_env(al_car(Cl), ScrTy, Env, Ctx),
                    Ty = xae_t15_infer_seq_raw_ty(xae_t15_match_cl_body(Cl), Env2, Ctx),
                    case (Ty =:= nil orelse Ty =:= []) of
                        true -> nil;
                        false -> case ((not (First =:= nil orelse First =:= [])) andalso
                            (not (xae_t15_ty_norm_str(Ty) =:= xae_t15_ty_norm_str(First)))) of
                            true -> nil;
                            false -> xae_t15_infer_match_raw_ty(
                                ScrTy,
                                al_cdr(Cls),
                                Env,
                                Ctx,
                                case (First =:= nil orelse First =:= []) of
                                    true -> Ty;
                                    false -> First
                                end
                            )
                        end
                    end
            end
    end.

%% Joins two branch raw surface types when both are non-nil and canonically equal.
% local
xae_t15_join_raw_ty(T1, T2) ->
    case ((not (T1 =:= nil orelse T1 =:= [])) andalso
        (not (T2 =:= nil orelse T2 =:= [])) andalso
        (xae_t15_ty_norm_str(T1) =:= xae_t15_ty_norm_str(T2))) of
        true -> T1;
        false -> nil
    end.

%% Binds `bind`/`mv-let` variables into `env`, preferring explicit `(x T)` annotations over positional `ptys`.
% local
xae_t15_infer_bind_env(Ps, Ptys, Env) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Env;
        false -> P = al_car(Ps),
        Pty = case (is_list(Ptys) andalso Ptys =/= []) of
            true -> al_car(Ptys);
            false -> nil
        end,
        xae_t15_infer_bind_env(
            al_cdr(Ps),
            case (is_list(Ptys) andalso Ptys =/= []) of
                true -> al_cdr(Ptys);
                false -> nil
            end,
            case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
                true -> al_put(Env, string:lowercase(al_str(al_car(P))), case al_pairp(al_cdr(P)) of
                true -> al_car(al_cdr(P));
                false -> Pty
            end);
                false -> case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                    true -> al_put(Env, string:lowercase(al_str(P)), Pty);
                    false -> Env
                end
            end
        )
    end.

%% Infers a conservative raw surface type for a call form, matching the native monomorphizer (no untyped `cons`/`map`/empty `list`).
% local
% -spec xae_t15_infer_call_raw_ty(string(), any(), any(), any()) -> any().
xae_t15_infer_call_raw_ty(H, Args, Env, Ctx) ->
    case (H =:= "quote") of
        true -> xae_t15_quote_raw_ty(Args);
        false -> case ((H =:= "pack-dyn") andalso (is_list(Args) andalso Args =/= [])) of
            true -> [dyn, al_car(Args)];
            false -> case (H =:= "__xa_vec_lit") of
                true -> vec;
                false -> case ((H =:= "let") orelse (H =:= "let*") orelse (H =:= "par-let")) of
                    true -> case (is_list(Args) andalso Args =/= []) of
                        true ->
                            xae_t15_infer_seq_raw_ty(
                                al_cdr(Args),
                                xae_t15_infer_let_env(al_car(Args), Env, Env, (H =:= "let*"), Ctx),
                                Ctx
                            );
                        false -> nil
                    end;
                    false -> case ((H =:= "bind") orelse (H =:= "mv-let")) of
                        true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                            true ->
                                Pty = xae_t15_infer_raw_ty(al_car(al_cdr(Args)), Env, Ctx),
                                Ptys = case (Pty =:= nil orelse Pty =:= []) of
                                    true -> nil;
                                    false -> case ((is_list(Pty) andalso Pty =/= []) andalso
                                        al_truthy(xae_proper_list_p(Pty)) andalso
                                        is_atom(al_car(Pty)) andalso
                                        (string:lowercase(al_str(al_car(Pty))) =:= "values")) of
                                        true -> al_cdr(Pty);
                                        false -> [Pty]
                                    end
                                end,
                                Env2 = xae_t15_infer_bind_env(al_car(Args), Ptys, Env),
                                xae_t15_infer_seq_raw_ty(al_cdr(al_cdr(Args)), Env2, Ctx);
                            false -> nil
                        end;
                        false -> case ((H =:= "progn") orelse (H =:= "with-arena") orelse (H =:= "catch-return")) of
                            true -> xae_t15_infer_seq_raw_ty(Args, Env, Ctx);
                            false -> case (H =:= "if") of
                                true -> case (xae_proper_list_len_loop(Args, 0) =:= 3) of
                                    true ->
                                        xae_t15_join_raw_ty(
                                            xae_t15_infer_raw_ty(al_car(al_cdr(Args)), Env, Ctx),
                                            xae_t15_infer_raw_ty(al_nth(2, Args), Env, Ctx)
                                        );
                                    false -> nil
                                end;
                                false -> case (H =:= "cond") of
                                    true -> xae_t15_infer_cond_raw_ty(Args, Env, Ctx, nil);
                                    false -> case ((H =:= "match") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                        true -> xae_t15_infer_match_raw_ty(
                                            xae_t15_infer_raw_ty(al_car(Args), Env, Ctx),
                                            al_cdr(Args),
                                            Env,
                                            Ctx,
                                            nil
                                        );
                                        false -> case ((H =:= "if-some") andalso (xae_proper_list_len_loop(Args, 0) =:= 3)) of
                                            true -> Env2_1 = xae_t15_bind_some_env(al_car(Args), Env, Ctx),
                                            xae_t15_join_raw_ty(
                                                xae_t15_infer_raw_ty(al_car(al_cdr(Args)), Env2_1, Ctx),
                                                xae_t15_infer_raw_ty(al_nth(2, Args), Env, Ctx)
                                            );
                                            false -> case ((H =:= "when-some") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                true -> Tb = xae_t15_infer_seq_raw_ty(al_cdr(Args), xae_t15_bind_some_env(al_car(Args), Env, Ctx), Ctx),
                                                case (Tb =:= nil orelse Tb =:= []) of
                                                    true -> nil;
                                                    false -> case (not al_null(xae_t15_unwrap_opt_ty(Tb, al_at(Ctx, 0), 0))) of
                                                        true -> Tb;
                                                        false -> ['?', Tb]
                                                    end
                                                end;
                                                false -> case ((H =:= "if-match") andalso (xae_proper_list_len_loop(Args, 0) =:= 4)) of
                                                    true -> ScrTy = xae_t15_infer_raw_ty(al_car(al_cdr(Args)), Env, Ctx),
                                                    Env2_2 = xae_t15_bind_pat_env(al_car(Args), ScrTy, Env, Ctx),
                                                    xae_t15_join_raw_ty(
                                                        xae_t15_infer_raw_ty(al_nth(2, Args), Env2_2, Ctx),
                                                        xae_t15_infer_raw_ty(al_nth(3, Args), Env, Ctx)
                                                    );
                                                    false -> case ((H =:= "when-match") andalso
                                                        (is_list(Args) andalso Args =/= []) andalso
                                                        al_pairp(al_cdr(Args)) andalso
                                                        al_pairp(al_cdr(al_cdr(Args)))) of
                                                        true -> ScrTy_1 = xae_t15_infer_raw_ty(al_car(al_cdr(Args)), Env, Ctx),
                                                        Tb_1 = xae_t15_infer_seq_raw_ty(
                                                            al_cdr(al_cdr(Args)),
                                                            xae_t15_bind_pat_env(al_car(Args), ScrTy_1, Env, Ctx),
                                                            Ctx
                                                        ),
                                                        case (Tb_1 =:= nil orelse Tb_1 =:= []) of
                                                            true -> nil;
                                                            false -> case (not al_null(xae_t15_unwrap_opt_ty(Tb_1, al_at(Ctx, 0), 0))) of
                                                                true -> Tb_1;
                                                                false -> ['?', Tb_1]
                                                            end
                                                        end;
                                                        false -> case ((H =:= "funcall") andalso
                                                            (is_list(Args) andalso Args =/= []) andalso
                                                            al_pairp(al_car(Args)) andalso
                                                            is_atom(al_car(al_car(Args))) andalso
                                                            (string:lowercase(al_str(al_car(al_car(Args)))) =:= "lambda") andalso
                                                            al_pairp(al_cdr(al_car(Args))) andalso
                                                            al_truthy(xae_return_arrow_p(al_cdr(al_cdr(al_car(Args)))))) of
                                                            true -> al_car(al_cdr(al_cdr(al_cdr(al_car(Args)))));
                                                            false -> case maps:is_key(H, Env) of
                                                                true -> nil;
                                                                false -> Smap = al_at(Ctx, 0),
                                                                Sig = maps:get(H, al_at(Ctx, 4), nil),
                                                                Msig = case (Sig =:= nil orelse Sig =:= []) of
                                                                    true -> maps:get(H, al_at(Ctx, 3), nil);
                                                                    false -> nil
                                                                end,
                                                                case (not (Sig =:= nil orelse Sig =:= [])) of
                                                                    true -> case al_null(al_at(Sig, 1)) of
                                                                        true -> al_at(Sig, 3);
                                                                        false ->
                                                                            Tps = al_at(Sig, 1),
                                                                            Tpset = xae_tparam_set(Tps, #{}),
                                                                            Atys = xae_t15_infer_arg_tys(Args, Env, Ctx, nil),
                                                                            {values, Ok, B1} = xae_t15_match_ty_list(al_at(Sig, 2), Atys, Tpset, Smap, #{}),
                                                                            case (al_truthy(Ok) andalso
                                                                                (not al_null(al_at(Sig, 3))) andalso
                                                                                al_truthy(xae_t15_all_tps_bound_p(Tps, B1))) of
                                                                                true -> xae_t15_subst_and_proj(al_at(Sig, 3), B1, Ctx, 0);
                                                                                false -> nil
                                                                            end
                                                                    end;
                                                                    false -> case (not (Msig =:= nil orelse Msig =:= [])) of
                                                                        true -> Trec = maps:get(al_at(Msig, 0), al_at(Ctx, 1), nil),
                                                                        Tps_1 = case (Trec =:= nil orelse Trec =:= []) of
                                                                            true -> nil;
                                                                            false -> al_at(Trec, 1)
                                                                        end,
                                                                        Tpset_1 = xae_tparam_set(Tps_1, #{}),
                                                                        Atys_1 = xae_t15_infer_arg_tys(Args, Env, Ctx, nil),
                                                                        {values, Ok_1, B1_1} = xae_t15_match_ty_list(al_at(Msig, 2), Atys_1, Tpset_1, Smap, #{}),
                                                                        case (al_truthy(Ok_1) andalso
                                                                            (not al_null(al_at(Msig, 3))) andalso
                                                                            al_truthy(xae_t15_all_tps_bound_p(Tps_1, B1_1))) of
                                                                            true -> xae_t15_subst_and_proj(al_at(Msig, 3), B1_1, Ctx, 0);
                                                                            false -> nil
                                                                        end;
                                                                        false -> case (not al_null(maps:get(al_sym(("__t15_ctor:" ++ H)), Smap, nil))) of
                                                                            true -> maps:get(al_sym(("__t15_ctor:" ++ H)), Smap, nil);
                                                                            false -> case (not al_null(maps:get(al_sym(("__t15_gctor:" ++ H)), Smap, nil))) of
                                                                                true -> xae_t18b_infer_t15_gctor(maps:get(al_sym(("__t15_gctor:" ++ H)), Smap, nil), Args, Env, Ctx);
                                                                                false -> case (al_pairp(al_map_get_or(Smap, '__nt_names', nil)) andalso
                                                                                    (not al_null(xae_t21n_helper_ty(H, Args, Env, Ctx)))) of
                                                                                    true -> xae_t21n_helper_ty(H, Args, Env, Ctx);
                                                                                    false -> case ((al_len(H) > 5) andalso
                                                                                        (al_sub(H, 0, 5) =:= "make-") andalso
                                                                                        (not al_null(maps:get(al_sym(("__stype:" ++ al_sub(H, 5, al_len(H)))), Smap, nil))) andalso
                                                                                        (maps:get(al_sym(("__typ_decl:" ++ al_sub(H, 5, al_len(H)))), Smap, nil) =:= 0)) of
                                                                                        true -> al_sym(al_sub(H, 5, al_len(H)));
                                                                                        false -> case al_truthy(begin
                                                                                            Own = xae_xat_dvar_owner(al_sym(H), Smap),
                                                                                            ((not (Own =:= "")) andalso (maps:get(al_sym(("__typ_decl:" ++ Own)), Smap, nil) =:= 0))
                                                                                        end) of
                                                                                            true -> al_sym(xae_xat_dvar_owner(al_sym(H), Smap));
                                                                                            false -> case al_truthy(xae_t15r_raw_hook_p(H, Smap)) of
                                                                                                true -> xae_t15r_raw_hook(H, Args, Env, Ctx);
                                                                                                false -> case ((H =:= "get") orelse (H =:= "map-get") orelse (H =:= "get-or") orelse (H =:= "map-get-or")) of
                                                                                                    true -> xae_t15r_map_rec_read(H, Args, Env, Ctx);
                                                                                                    false -> case (H =:= "list") of
                                                                                                        true -> U = xae_t15_uniform_raw_ty(Args, Env, Ctx, nil),
                                                                                                        case (U =:= nil orelse U =:= []) of
                                                                                                            true -> nil;
                                                                                                            false -> [list, U]
                                                                                                        end;
                                                                                                        false -> case (H =:= "vec") of
                                                                                                            true -> U_1 = xae_t15_uniform_raw_ty(Args, Env, Ctx, nil),
                                                                                                            case (U_1 =:= nil orelse U_1 =:= []) of
                                                                                                                true -> nil;
                                                                                                                false -> [vec, U_1]
                                                                                                            end;
                                                                                                            false -> case ((H =:= "len") orelse
                                                                                                                (H =:= "fx+") orelse
                                                                                                                (H =:= "fx-") orelse
                                                                                                                (H =:= "fx*") orelse
                                                                                                                (H =:= "fx/") orelse
                                                                                                                (H =:= "string-find") orelse
                                                                                                                (H =:= "int") orelse
                                                                                                                (H =:= "byte")) of
                                                                                                                true -> i64;
                                                                                                                false -> case ((H =:= "cat") orelse
                                                                                                                    (H =:= "str") orelse
                                                                                                                    (H =:= "sub") orelse
                                                                                                                    (H =:= "string-downcase") orelse
                                                                                                                    (H =:= "string-upcase") orelse
                                                                                                                    (H =:= "format-sexp")) of
                                                                                                                    true -> str;
                                                                                                                    false -> case (H =:= "sym") of
                                                                                                                        true -> sym;
                                                                                                                        false -> case ((H =:= "f64+") orelse
                                                                                                                            (H =:= "f64-") orelse
                                                                                                                            (H =:= "f64*") orelse
                                                                                                                            (H =:= "f64/") orelse
                                                                                                                            (H =:= "float")) of
                                                                                                                            true -> f64;
                                                                                                                            false -> case ((H =:= "null") orelse
                                                                                                                                (H =:= "pairp") orelse
                                                                                                                                (H =:= "vecp") orelse
                                                                                                                                (H =:= "mapp") orelse
                                                                                                                                (H =:= "numberp") orelse
                                                                                                                                (H =:= "stringp") orelse
                                                                                                                                (H =:= "symbolp") orelse
                                                                                                                                (H =:= "f64p") orelse
                                                                                                                                (H =:= "not") orelse
                                                                                                                                (H =:= "equal") orelse
                                                                                                                                (H =:= "eq") orelse
                                                                                                                                (H =:= "<") orelse
                                                                                                                                (H =:= ">") orelse
                                                                                                                                (H =:= "<=") orelse
                                                                                                                                (H =:= ">=") orelse
                                                                                                                                (H =:= "=") orelse
                                                                                                                                (H =:= "fx<") orelse
                                                                                                                                (H =:= "fx>") orelse
                                                                                                                                (H =:= "fx<=") orelse
                                                                                                                                (H =:= "fx>=") orelse
                                                                                                                                (H =:= "fx=") orelse
                                                                                                                                (H =:= "f64<") orelse
                                                                                                                                (H =:= "f64>") orelse
                                                                                                                                (H =:= "f64=")) of
                                                                                                                                true -> bool;
                                                                                                                                false -> case (((H =:= "+") orelse (H =:= "-") orelse (H =:= "*")) andalso
                                                                                                                                    (is_list(Args) andalso Args =/= [])) of
                                                                                                                                    true -> case al_truthy(xae_t15_all_raw_ty_p(Args, Env, Ctx, "i64")) of
                                                                                                                                        true -> i64;
                                                                                                                                        false -> case al_truthy(xae_t15_all_raw_ty_p(Args, Env, Ctx, "f64")) of
                                                                                                                                            true -> f64;
                                                                                                                                            false -> nil
                                                                                                                                        end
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

%% Infers a conservative raw surface type for an expression during trait and generic resolution.
xae_t15_infer_raw_ty(E, Env, Ctx) ->
    case (E =:= nil orelse E =:= []) of
        true -> nil;
        false -> case (E =:= true) of
            true -> bool;
            false -> case is_list(E) of
                true -> str;
                false -> case is_float(E) of
                    true -> f64;
                    false -> case is_number(E) of
                        true -> case al_truthy(xae_fix61p(E)) of
                            true -> i64;
                            false -> case ((E >= -9223372036854775808) andalso (E =< 9223372036854775807)) of
                                true -> nil;
                                false -> int
                            end
                        end;
                        false -> case is_atom(E) of
                            true -> al_map_get_or(Env, string:lowercase(al_str(E)), nil);
                            false -> case ((is_list(E) andalso E =/= []) andalso
                                al_truthy(xae_proper_list_p(E)) andalso
                                is_atom(al_car(E)) andalso
                                (not al_null(al_car(E)))) of
                                true -> xae_t15_infer_call_raw_ty(string:lowercase(al_str(al_car(E))), al_cdr(E), Env, Ctx);
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Builds a lowercase key -> field-type map from parsed record fields for order-independent matching.
% local
xae_t15_rec_fmap_raw(Flds, Acc) ->
    case (not (is_list(Flds) andalso Flds =/= [])) of
        true -> Acc;
        false -> xae_t15_rec_fmap_raw(al_cdr(Flds), al_put(Acc, al_at(al_car(Flds), 0), al_at(al_car(Flds), 2)))
    end.

%% Matches each field of parsed pattern record `pfs` against actual record field map `afm`.
% local
xae_t15_match_rec_fields(Pfs, Afm, Tpset, Smap, Binds) ->
    case (not (is_list(Pfs) andalso Pfs =/= [])) of
        true -> {values, true, Binds};
        false ->
            Pf = al_car(Pfs),
            K = al_at(Pf, 0),
            Pt = al_at(Pf, 2),
            case maps:is_key(K, Afm) of
                true -> {values, Ok, B2} = xae_t15_match_ty(Pt, maps:get(K, Afm, nil), Tpset, Smap, Binds),
                case al_truthy(Ok) of
                    true -> xae_t15_match_rec_fields(al_cdr(Pfs), Afm, Tpset, Smap, B2);
                    false -> {values, nil, Binds}
                end;
                false -> case al_truthy(al_at(Pf, 1)) of
                    true -> xae_t15_match_rec_fields(al_cdr(Pfs), Afm, Tpset, Smap, Binds);
                    false -> {values, nil, Binds}
                end
            end
    end.

%% Expands non-variable, non-projection surface types for matching (stripping refinement wrappers to their base).
% local
xae_t15_match_norm(Ty, Tpset, Smap) ->
    Et = case ((Ty =:= nil orelse Ty =:= []) orelse
        (is_atom(Ty) andalso
            (not (Ty =:= nil orelse Ty =:= [])) andalso
            maps:is_key(string:lowercase(al_str(Ty)), Tpset)) orelse
        ((is_list(Ty) andalso Ty =/= []) andalso
            is_atom(al_car(Ty)) andalso
            (not al_null(al_car(Ty))) andalso
            (not al_null(xae_t15_lookup_assoc(string:lowercase(al_str(al_car(Ty))), Smap))))) of
        true -> Ty;
        false -> xae_expand_type(Ty, Smap, Tpset, #{}, #{})
    end,
    case al_truthy(xae_t12_refine_p(Et, Smap, Tpset)) of
        true -> al_car(Et);
        false -> Et
    end.

%% Checked type-pattern matcher binding variables in `tpset` (skipping projections and matching records by key).
xae_t15_match_ty(Pat, Act, Tpset, Smap, Binds) ->
    case ((Act =:= nil orelse Act =:= []) orelse
        (is_atom(Act) andalso (string:lowercase(al_str(Act)) =:= "any"))) of
        true -> {values, true, Binds};
        false -> case ((is_list(Pat) andalso Pat =/= []) andalso
            is_atom(al_car(Pat)) andalso
            (not al_null(al_car(Pat))) andalso
            (not al_null(xae_t15_lookup_assoc(string:lowercase(al_str(al_car(Pat))), Smap)))) of
            true -> {values, true, Binds};
            false -> case (is_atom(Pat) andalso
                (not (Pat =:= nil orelse Pat =:= [])) andalso
                maps:is_key(string:lowercase(al_str(Pat)), Tpset)) of
                true -> Pl = string:lowercase(al_str(Pat)),
                case maps:is_key(Pl, Binds) of
                    true ->
                        case (xae_t15_ty_norm_str(maps:get(Pl, Binds, nil)) =:= xae_t15_ty_norm_str(Act)) of
                            true -> {values, true, Binds};
                            false -> {values, nil, Binds}
                        end;
                    false -> {values, true, al_put(Binds, Pl, Act)}
                end;
                false -> P = xae_t15_match_norm(Pat, Tpset, Smap),
                A = xae_t15_match_norm(Act, #{}, Smap),
                case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                    true -> Pl_1 = string:lowercase(al_str(P)),
                    case ((Pl_1 =:= "any") orelse (is_atom(A) andalso (Pl_1 =:= string:lowercase(al_str(A))))) of
                        true -> {values, true, Binds};
                        false -> {values, nil, Binds}
                    end;
                    false -> case (al_truthy(xae_t15_record_form_p(P)) andalso al_truthy(xae_t15_record_form_p(A))) of
                        true -> Pr = xae_t15_parse_record(P),
                        Ar = xae_t15_parse_record(A),
                        xae_t15_match_rec_fields(al_at(Pr, 1), xae_t15_rec_fmap_raw(al_at(Ar, 1), #{}), Tpset, Smap, Binds);
                        false -> case ((is_list(P) andalso P =/= []) andalso
                            (is_list(A) andalso A =/= []) andalso
                            al_truthy(xae_proper_list_p(P)) andalso
                            al_truthy(xae_proper_list_p(A)) andalso
                            (xae_proper_list_len_loop(P, 0) =:= xae_proper_list_len_loop(A, 0)) andalso
                            is_atom(al_car(P)) andalso
                            is_atom(al_car(A)) andalso
                            (string:lowercase(al_str(al_car(P))) =:= string:lowercase(al_str(al_car(A))))) of
                            true -> xae_t15_match_ty_list(al_cdr(P), al_cdr(A), Tpset, Smap, Binds);
                            false -> {values, nil, Binds}
                        end
                    end
                end
            end
        end
    end.

%% Matches two lists of surface types element-wise.
xae_t15_match_ty_list(Ps, As, Tpset, Smap, Binds) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> {values, true, Binds};
        false ->
            {values, Ok, B2} = xae_t15_match_ty(al_car(Ps), al_car(As), Tpset, Smap, Binds),
            case al_truthy(Ok) of
                true -> xae_t15_match_ty_list(al_cdr(Ps), al_cdr(As), Tpset, Smap, B2);
                false -> {values, nil, Binds}
            end
    end.

%% Strips `!` uniqueness annotations from a surface type so a runtime guard lambda passes validation cleanly.
xae_t15_strip_bang_ty(Texpr) ->
    case (is_atom(Texpr) andalso
        (not (Texpr =:= nil orelse Texpr =:= [])) andalso
        al_truthy(xae_sym_bang_p(Texpr))) of
        true -> S = string:lowercase(al_str(Texpr)),
        case (al_truthy(xae_cap_name_valid_p(al_sub(S, 1, al_len(S)))) orelse (S =:= "!pure")) of
            true -> Texpr;
            false -> al_sym(al_sub(S, 1, al_len(S)))
        end;
        false -> case ((is_list(Texpr) andalso Texpr =/= []) andalso
            is_atom(al_car(Texpr)) andalso
            (not al_null(al_car(Texpr)))) of
            true -> H = string:lowercase(al_str(al_car(Texpr))),
            case (H =:= "quote") of
                true -> Texpr;
                false -> case (H =:= "!") of
                    true -> case al_pairp(al_cdr(Texpr)) of
                        true -> xae_t15_strip_bang_ty(al_car(al_cdr(Texpr)));
                        false -> Texpr
                    end;
                    false -> al_cons(xae_t15_strip_bang_ty(al_car(Texpr)), xae_t15_strip_bang_list(al_cdr(Texpr), nil))
                end
            end;
            false -> case (is_list(Texpr) andalso Texpr =/= []) of
                true -> al_cons(xae_t15_strip_bang_ty(al_car(Texpr)), xae_t15_strip_bang_ty(al_cdr(Texpr)));
                false -> Texpr
            end
        end
    end.

%% Maps `xae-t15-strip-bang-ty` over a list.
% local
xae_t15_strip_bang_list(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> xae_t15_strip_bang_list(al_cdr(Xs), al_cons(xae_t15_strip_bang_ty(al_car(Xs)), Acc))
    end.

%% True when `texpr` still mentions an unbound variable of `tpset` or an unreduced associated-type projection.
% -spec xae_t15_has_open_ty_p(any(), any(), any()) -> boolean().
xae_t15_has_open_ty_p(Texpr, Tpset, Smap) ->
    case (is_atom(Texpr) andalso (not (Texpr =:= nil orelse Texpr =:= []))) of
        true -> maps:is_key(string:lowercase(al_str(Texpr)), Tpset);
        false -> case ((is_list(Texpr) andalso Texpr =/= []) andalso
            is_atom(al_car(Texpr)) andalso
            (not al_null(al_car(Texpr)))) of
            true -> H = string:lowercase(al_str(al_car(Texpr))),
            case (H =:= "quote") of
                true -> nil;
                false -> case (not al_null(xae_t15_lookup_assoc(H, Smap))) of
                    true -> true;
                    false -> xae_t15_list_has_open_ty_p(al_cdr(Texpr), Tpset, Smap)
                end
            end;
            false -> case (is_list(Texpr) andalso Texpr =/= []) of
                true -> case xae_t15_has_open_ty_p(al_car(Texpr), Tpset, Smap) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xae_t15_has_open_ty_p(al_cdr(Texpr), Tpset, Smap)
                end;
                false -> nil
            end
        end
    end.

%% Checks `xae-t15-has-open-ty-p` across a list of type expressions.
% local
% -spec xae_t15_list_has_open_ty_p(any(), any(), any()) -> boolean().
xae_t15_list_has_open_ty_p(Xs, Tpset, Smap) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xae_t15_has_open_ty_p(al_car(Xs), Tpset, Smap)) of
            true -> true;
            false -> xae_t15_list_has_open_ty_p(al_cdr(Xs), Tpset, Smap)
        end
    end.

%% True when `texpr` contains an associated-type projection or a record referencing a type variable in `tpset`.
% -spec xae_t15_needs_guard_ty_p(any(), any(), any()) -> boolean().
xae_t15_needs_guard_ty_p(Texpr, Tpset, Smap) ->
    case ((is_list(Texpr) andalso Texpr =/= []) andalso
        is_atom(al_car(Texpr)) andalso
        (not al_null(al_car(Texpr)))) of
        true -> H = string:lowercase(al_str(al_car(Texpr))),
        case (H =:= "quote") of
            true -> nil;
            false -> case (not al_null(xae_t15_lookup_assoc(H, Smap))) of
                true -> true;
                false -> case al_truthy(xae_t15_record_head_p(H)) of
                    true -> xae_t15_has_open_ty_p(Texpr, Tpset, Smap);
                    false -> xae_t15_list_needs_guard_p(al_cdr(Texpr), Tpset, Smap)
                end
            end
        end;
        false -> case (is_list(Texpr) andalso Texpr =/= []) of
            true -> case xae_t15_needs_guard_ty_p(al_car(Texpr), Tpset, Smap) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xae_t15_needs_guard_ty_p(al_cdr(Texpr), Tpset, Smap)
            end;
            false -> nil
        end
    end.

%% Checks `xae-t15-needs-guard-ty-p` across a list of parameter types.
% -spec xae_t15_list_needs_guard_p(any(), any(), any()) -> boolean().
xae_t15_list_needs_guard_p(Xs, Tpset, Smap) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xae_t15_needs_guard_ty_p(al_car(Xs), Tpset, Smap)) of
            true -> true;
            false -> xae_t15_list_needs_guard_p(al_cdr(Xs), Tpset, Smap)
        end
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

