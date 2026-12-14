% [Alien pure view (erlang) | 174 fns, 0 structs | 1 effectful]
-module(alien_mod).
-export([xal_check_i64vec_expr/4, xal_check_i64vec_reqs/4, xal_has_vec_safe_op_loop/1, xal_check_i64vec_defuns/4, xal_check_i64vec_laws/2, xal_check_i64vec_top_other/2, xal_check_i64vec_parsed/4, xal_in_tag_of_type/1, xal_in_tag_of_list/2, xal_in_elem_ty/1, xal_in_fx_op_p/1, xal_in_arith_op_p/1, xal_in_arith_head_p/1, xal_in_elem_read_p/1, xal_in_packed_op_p/1, xal_in_join_ty/2, xal_in_join_list/3, xal_in_last_ty/2, xal_in_clauses_ty/4, xal_in_bind_env/4, xal_in_env_put/3, xal_in_env_clear/2, xal_in_env_params/2, xal_in_bind_pat/3, xal_in_bind_pat_fields/3, xal_in_bind_pat_args/4, xal_in_bind_pat_list/3, xal_in_match_ty/4, xal_in_bind_mv/3, xal_in_bind_mv_loop/3, xal_in_lambda_app_ty/3, xal_in_lambda_env/3, xal_in_ty_of/2, xal_in_tag/2, xal_in_bad_arg/3, xal_in_check_op/4, xal_in_check_narrow/5, xal_in_check_args/5, xal_in_check_packed/4, xal_in_check_list/3, xal_in_check_binds/5, xal_in_check_match/4, xal_in_check_case/3, xal_in_param_syms/2, xal_in_fixnump_test_p/2, xal_in_check_expr/3, xal_in_check_no_num/4, xal_in_pats_all_var_p/1, xal_in_check_sop/5, xal_in_collect_sigs/3, xal_in_zip_params/3, xal_in_check_defuns/2, xal_in_body_expr/1, xal_in_check_laws/2, xal_check_intnum_parsed/4, xal_mod_seg_start_p/1, xal_mod_seg_char_p/1, xal_mod_valid_seg_loop/3, xal_mod_valid_seg_p/1, xal_mod_valid_name_loop/5, xal_mod_valid_name_p/1, xal_mod_has_forms_p/1, xal_mod_check_no_slash_sym/2, xal_mod_str_list_to_map/2, xal_mod_sym_list_to_str_map/2, xal_mod_merge_maps/3, xal_mod_collect_body_tnames/2, xal_mod_field_name_sym/1, xal_mod_add_struct_defs/3, xal_mod_add_data_var_defs/3, xal_mod_add_data_vars/5, xal_mod_add_exports_loop/3, xal_mod_scan_trait_methods/3, xal_mod_scan_body/8, xal_mod_trait_methods_map/2, xal_mod_trait_method_names/2, xal_mod_add_trait_exports/3, xal_mod_verify_exports/4, xal_mod_collect_loop/7, xal_mod_fmt_cycle_loop/3, xal_mod_push_cycle_deps/3, xal_mod_cycle_dfs_loop/5, xal_mod_init_cycle_stk/2, xal_mod_check_cycles/2, xal_mod_parse_only_list/4, xal_mod_parse_imp_opts/6, xal_mod_bind_unqual_keys/5, xal_mod_process_import/6, xal_mod_type_arity_in_mod/3, xal_mod_is_exported_type_p/3, xal_mod_is_nullary_adt_p/2, xal_mod_is_adt_ctor_p/3, xal_mod_rw_sym/4, xal_mod_collect_typs_unqual/4, xal_mod_all_types_env/1, xal_mod_to_sym_tmap/3, xal_mod_type_arity_sym/2, xal_mod_type_expr_list_p/3, xal_mod_or_member_list_p/3, xal_mod_type_expr_p_with/4, xal_mod_rw_type_list/4, xal_mod_rw_type_eval/4, xal_mod_rw_type_cont/4, xal_mod_rw_type/3, xal_mod_pat_eval/5, xal_mod_pat_list/4, xal_mod_pat_cont/4, xal_mod_rw_mv_binders/4, xal_mod_rw_bnd_pair/3, xal_mod_bnd_var_name/1, xal_mod_add_bnds_lex/2, xal_mod_rw_params_loop/4, xal_mod_rw_params/3, xal_mod_rw_expr_list/4, xal_mod_rw_cond_step/5, xal_mod_rw_case_step/5, xal_mod_rw_match_step/5, xal_mod_rw_expr_eval/4, xal_mod_rw_expr_cont/4, xal_mod_rw_expr/3, xal_mod_rw_exprs_loop/4, xal_mod_ret_is_refinement_p/2, xal_mod_rw_ret_sig/3, xal_mod_split_defun_sig/1, xal_mod_rw_contracts_body/4, xal_mod_rw_struct_fields/4, xal_mod_rw_data_vars/5, xal_mod_rw_top_hdr/2, xal_mod_rw_def_form/2, xal_mod_rw_law_form/2, xal_mod_qual_name/2, xal_mod_env_with_tpset/2, xal_mod_super_kw_p/1, xal_mod_rw_super_one/2, xal_mod_rw_super_many/3, xal_mod_rw_super_list/2, xal_mod_check_trait_name/4, xal_mod_rw_trait_spec/3, xal_mod_rw_trait_body/4, xal_mod_tyvar_list_p/1, xal_mod_assoc_entry_p/1, xal_mod_assoc_typmap/3, xal_mod_rw_assoc_decl/3, xal_mod_rw_assoc_bind/3, xal_mod_rw_trait_form/2, xal_mod_rw_impl_member/3, xal_mod_rw_impl_members/4, xal_mod_trait_prefix/1, xal_mod_rw_impl_head/3, xal_mod_rw_type_all/4, xal_mod_impl_cstr_tvs/2, xal_mod_rw_impl_cstrs/3, xal_mod_rw_impl_form/2, xal_mod_rw_gen_hdr/4, xal_mod_rev_onto/2, xal_mod_rw_where_cons/3, xal_mod_gen_tvs/2, xal_mod_rw_generic_def/2, xal_mod_where_def_p/1, xal_mod_constrained_def_p/1, xal_mod_rw_top_list/4, xal_expand_modules/1, xal_t18c_lean_bor_head_p/1, xal_t18c_lean_erase_type/1, xal_t18c_lean_rev_tail/2, xal_t18c_lean_erase_params/2, xal_t18c_lean_erase_form/1, xal_t18c_lean_erase_forms/2, xal_t18c_lean_st_src/1, xal_st_t18c_lean_erasure/0]).

%% Recursively verifies that every typed-vector op (`i64`/`i32`/`u8`/`f32`) has provable bounds, ranges, or matching lengths.
xal_check_i64vec_expr(Expr, Vt, FnName, Vmap) ->
    case (is_tuple(Expr) andalso element(1, Expr) =:= al_vec) of
        true -> [true];
        false -> case (not (is_list(Expr) andalso Expr =/= [])) of
            true -> [true];
            false -> Hd = al_car(Expr),
            case (not is_atom(Hd)) of
                true -> case al_truthy(xal_proper_list_p(Expr)) of
                    true -> xal_check_i64vec_list(Expr, Vt, FnName, Vmap);
                    false -> [true]
                end;
                false -> case ((Hd =:= quote) orelse (Hd =:= '__xa_vec_lit')) of
                    true -> [true];
                    false -> case (((Hd =:= 'let') orelse (Hd =:= 'par-let') orelse (Hd =:= 'let*')) andalso
                        al_pairp(al_cdr(Expr)) andalso
                        al_truthy(xal_proper_list_p(al_car(al_cdr(Expr))))) of
                        true -> xal_let_ok(
                            (rb(xal_check_i64vec_let_binds(al_car(al_cdr(Expr)), Vt, Vt, (Hd =:= 'let*'), FnName, Vmap)))(),
                            xal_check_i64vec_list(al_cdr(al_cdr(Expr)), rb, FnName, Vmap)
                        );
                        false -> case (((Hd =:= 'mv-let') orelse (Hd =:= bind)) andalso
                            al_pairp(al_cdr(Expr)) andalso
                            al_pairp(al_cdr(al_cdr(Expr)))) of
                            true -> xal_let_ok(
                                (rv(xal_check_i64vec_expr(al_nth(2, Expr), Vt, FnName, Vmap)))(),
                                begin
                                    Vt1 = case al_truthy(xal_proper_list_p(al_car(al_cdr(Expr)))) of
                                        true -> xal_vt_clear_syms(Vt, xal_extract_bind_syms(al_car(al_cdr(Expr)), nil));
                                        false -> Vt
                                    end,
                                    xal_check_i64vec_list(al_cdr(al_cdr(al_cdr(Expr))), Vt1, FnName, Vmap)
                                end
                            );
                            false -> case ((Hd =:= lambda) andalso al_pairp(al_cdr(Expr))) of
                                true -> Vt1_1 = case al_truthy(xal_proper_list_p(al_car(al_cdr(Expr)))) of
                                    true ->
                                        xal_bind_lambda_vlen_params(
                                            al_car(al_cdr(Expr)),
                                            xal_vt_clear_syms(Vt, xal_extract_bind_syms(al_car(al_cdr(Expr)), nil))
                                        );
                                    false -> Vt
                                end,
                                Rest = al_cdr(al_cdr(Expr)),
                                Body = case ((is_list(Rest) andalso Rest =/= []) andalso
                                    al_truthy(xal_arrow_sym_p(al_car(Rest))) andalso
                                    al_pairp(al_cdr(Rest)) andalso
                                    al_pairp(al_cdr(al_cdr(Rest)))) of
                                    true -> al_cdr(al_cdr(Rest));
                                    false -> Rest
                                end,
                                xal_check_i64vec_list(Body, Vt1_1, FnName, Vmap);
                                false -> case ((Hd =:= 'if') andalso
                                    al_truthy(xal_proper_list_p(Expr)) andalso
                                    ((xal_proper_list_len(Expr) =:= 3) orelse (xal_proper_list_len(Expr) =:= 4))) of
                                    true -> CondE = al_nth(1, Expr),
                                    xal_let_ok(
                                        (rc(xal_check_i64vec_expr(CondE, Vt, FnName, Vmap)))(),
                                        begin
                                            Rt = xal_check_i64vec_expr(al_nth(2, Expr), xal_vt_add_nz_from_pred(CondE, Vt), FnName, Vmap),
                                            case al_null(al_car(Rt)) of
                                                true -> Rt;
                                                false -> case (xal_proper_list_len(Expr) =:= 4) of
                                                    true -> xal_check_i64vec_expr(al_nth(3, Expr), xal_vt_add_nz_from_pred(['not', CondE], Vt), FnName, Vmap);
                                                    false -> [true]
                                                end
                                            end
                                        end
                                    );
                                    false -> case (Hd =:= 'cond') of
                                        true -> xal_check_i64vec_cond(al_cdr(Expr), Vt, FnName, Vmap);
                                        false -> case (((Hd =:= match) orelse (Hd =:= 'case')) andalso al_pairp(al_cdr(Expr))) of
                                            true -> xal_let_ok(
                                                (rs(xal_check_i64vec_expr(al_car(al_cdr(Expr)), Vt, FnName, Vmap)))(),
                                                xal_check_i64vec_match_clauses(al_cdr(al_cdr(Expr)), Vt, (Hd =:= match), FnName, Vmap)
                                            );
                                            false -> case al_truthy(xal_t21c_vecx_op_p(Hd)) of
                                                true -> Args = al_cdr(Expr),
                                                Ra = case al_truthy(xal_proper_list_p(Args)) of
                                                    true -> xal_check_i64vec_list(Args, Vt, FnName, Vmap);
                                                    false -> [true]
                                                end,
                                                case al_null(al_car(Ra)) of
                                                    true -> Ra;
                                                    false -> xal_t21c_audit_vecx_expr(Hd, Args, Vt, FnName)
                                                end;
                                                false -> case al_truthy(xal_vec_safe_op_p(Hd)) of
                                                    true -> Args_1 = al_cdr(Expr),
                                                    Ra_1 = case al_truthy(xal_proper_list_p(Args_1)) of
                                                        true -> xal_check_i64vec_list(Args_1, Vt, FnName, Vmap);
                                                        false -> [true]
                                                    end,
                                                    case al_null(al_car(Ra_1)) of
                                                        true -> Ra_1;
                                                        false -> case (al_truthy(xal_proper_list_p(Args_1)) andalso al_truthy(xal_vec_safe_p(Hd, Args_1, Vt))) of
                                                            true -> [true];
                                                            false -> al_cons(nil, ("Lean verify error: unsafe " ++ al_str(Hd) ++ " in " ++ FnName ++ " (missing provable bounds, range, or matching length guard)"))
                                                        end
                                                    end;
                                                    false -> case al_truthy(xal_proper_list_p(al_cdr(Expr))) of
                                                        true -> xal_check_i64vec_list(al_cdr(Expr), Vt, FnName, Vmap);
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
    end.

%% Audits `requires` clauses for typed-vector safety while accumulating their predicate facts into `vt`.
xal_check_i64vec_reqs(Reqs, Vt, FnName, Vmap) ->
    case (Reqs =:= nil orelse Reqs =:= []) of
        true -> al_cons(true, Vt);
        false ->
            xal_let_ok(
                (r(xal_check_i64vec_expr(al_car(Reqs), Vt, FnName, Vmap)))(),
                xal_check_i64vec_reqs(al_cdr(Reqs), xal_vt_add_nz_from_pred(al_car(Reqs), Vt), FnName, Vmap)
            )
    end.

%% Worklist scan checking whether any expression references a typed-vector safe op so top-level i64-vec checking can skip irrelevant forms.
xal_has_vec_safe_op_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Expr = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_list(Expr) andalso Expr =/= []) of
                true -> Hd = al_car(Expr),
                Tl = al_cdr(Expr),
                case is_atom(Hd) of
                    true -> case (al_truthy(xal_vec_safe_op_p(Hd)) orelse al_truthy(xal_t21c_vecx_op_p(Hd))) of
                        true -> true;
                        false ->
                            xal_has_vec_safe_op_loop(
                                case (Tl =:= nil orelse Tl =:= []) of
                                    true -> Rem;
                                    false -> al_cons(Tl, Rem)
                                end
                            )
                    end;
                    false -> case (is_list(Hd) andalso Hd =/= []) of
                        true -> xal_has_vec_safe_op_loop(
                            case (Tl =:= nil orelse Tl =:= []) of
                                true -> al_cons(Hd, Rem);
                                false -> [Hd | al_cons(Tl, Rem)]
                            end
                        );
                        false -> xal_has_vec_safe_op_loop(
                            case (Tl =:= nil orelse Tl =:= []) of
                                true -> Rem;
                                false -> al_cons(Tl, Rem)
                            end
                        )
                    end
                end;
                false -> case (is_tuple(Expr) andalso element(1, Expr) =:= al_vec) of
                    true -> xal_has_vec_safe_op_loop(Rem);
                    false -> xal_has_vec_safe_op_loop(Rem)
                end
            end
    end.

%% One pass verifying non-recursive zero-`requires` defuns whose bodies statically match their declared packed-vector return length.
% local
xal_collect_defun_ret_vlens_pass(Defuns, Smap, Dmap, Acc, Changed) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> al_cons(Changed, Acc);
        false ->
            D = al_car(Defuns),
            Nm = al_at(D, 0),
            Vl = xal_packed_vec_type_len(al_at(D, 4)),
            case ((Vl =:= nil orelse Vl =:= []) orelse
                maps:is_key(Nm, Acc) orelse
                (not al_null(al_at(D, 6))) orelse
                (not al_null(al_at(D, 12)))) of
                true -> xal_collect_defun_ret_vlens_pass(al_cdr(Defuns), Smap, Dmap, Acc, Changed);
                false ->
                    Vt0a = xal_bind_i64_params_only(al_at(D, 1), al_at(D, 3), #{}, Smap, Dmap, nil),
                    Vt0 = case al_null(maps:keys(Acc)) of
                        true -> Vt0a;
                        false -> al_put(Vt0a, 14, Acc)
                    end,
                    case (xal_progn_exact_vec_len(al_at(D, 2), Vt0, nil) =:= Vl) of
                        true ->
                            xal_collect_defun_ret_vlens_pass(
                                al_cdr(Defuns),
                                Smap,
                                Dmap,
                                al_put(Acc, Nm, al_cons(Vl, xal_param_vlens_list(al_at(D, 3), nil))),
                                true
                            );
                        false -> xal_collect_defun_ret_vlens_pass(al_cdr(Defuns), Smap, Dmap, Acc, Changed)
                    end
            end
    end.

%% Fixed-point collection of `{fn-sym -> (ret-len . param-vlens)}` only for zero-`requires` defuns with verified body length.
% local
xal_collect_defun_ret_vlens(Defuns, Smap, Dmap, Acc) ->
    Res = xal_collect_defun_ret_vlens_pass(Defuns, Smap, Dmap, Acc, nil),
    case al_truthy(al_car(Res)) of
        true -> xal_collect_defun_ret_vlens(Defuns, Smap, Dmap, al_cdr(Res));
        false -> al_cdr(Res)
    end.

%% Runs the typed-vector soundness audit across every pure function's preconditions, body, postconditions, and measures.
% local
xal_check_i64vec_defuns_loop(Defuns, Smap, Dmap, Vmap, FnVlens) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> [true];
        false ->
            D = al_car(Defuns),
            Body = al_at(D, 2),
            Reqs = al_at(D, 6),
            Ens = al_at(D, 7),
            Decs = al_at(D, 8),
            Stk = xal_rev_append(Reqs, xal_rev_append(Ens, xal_rev_append(Decs, Body))),
            case (not al_truthy(xal_has_vec_safe_op_loop(Stk))) of
                true -> xal_check_i64vec_defuns_loop(al_cdr(Defuns), Smap, Dmap, Vmap, FnVlens);
                false ->
                    Nm = al_str(al_at(D, 0)),
                    Params = al_at(D, 1),
                    Ptypes = al_at(D, 3),
                    RetTy = al_at(D, 4),
                    FnTparams = al_at(D, 12),
                    Smap1 = xal_map_del_syms(Smap, FnTparams),
                    Dmap1 = xal_map_del_syms(Dmap, FnTparams),
                    RetK = xal_type_kind(RetTy, Smap1, Dmap1),
                    AllowBig = case (is_list(RetK) andalso RetK =/= []) of true -> xaln_tag_p(RetK, struct); false -> nil end,
                    Vt0a = xal_bind_i64_params_only(Params, Ptypes, #{}, Smap1, Dmap1, AllowBig),
                    Vt0 = case al_null(maps:keys(FnVlens)) of
                        true -> Vt0a;
                        false -> al_put(Vt0a, 14, FnVlens)
                    end,
                    xal_let_ok(
                        (vt(xal_check_i64vec_reqs(Reqs, Vt0, Nm, Vmap)))(rb(xal_check_i64vec_list(Body, vt, Nm, Vmap)), re(xal_check_i64vec_list(Ens, vt, Nm, Vmap)), rd(xal_check_i64vec_list(Decs, vt, Nm, Vmap))),
                        xal_check_i64vec_defuns_loop(al_cdr(Defuns), Smap, Dmap, Vmap, FnVlens)
                    )
            end
    end.

%% Entry point running the typed-vector soundness audit across all pure functions with verified return-length propagation.
xal_check_i64vec_defuns(Defuns, Smap, Dmap, Vmap) ->
    xal_check_i64vec_defuns_loop(
        Defuns,
        Smap,
        Dmap,
        Vmap,
        xal_collect_defun_ret_vlens(Defuns, Smap, Dmap, #{})
    ).

%% Verify typed-vector safety across both sides of every parsed `law`, `bidi-law`, or `verify-theorem`.
xal_check_i64vec_laws(Laws, Vmap) ->
    case (Laws =:= nil orelse Laws =:= []) of
        true -> [true];
        false ->
            F = al_car(Laws),
            xal_let_ok(
                (r(
                    xal_check_i64vec_list(
                        [al_nth(3, F), al_nth(4, F)],
                        #{},
                        ("law " ++ al_str(al_car(al_cdr(F)))),
                        Vmap
                    )
                ))(),
                xal_check_i64vec_laws(al_cdr(Laws), Vmap)
            )
    end.

%% Verify typed-vector safety for non-declaration top-level expressions when a vector-safe op is present.
xal_check_i64vec_top_other(TopOther, Vmap) ->
    case (TopOther =:= nil orelse TopOther =:= []) of
        true -> [true];
        false ->
            xal_let_ok(
                (r(xal_check_i64vec_expr(al_car(TopOther), #{}, "top-level", Vmap)))(),
                xal_check_i64vec_top_other(al_cdr(TopOther), Vmap)
            )
    end.

%% Run typed-vector safety verification across pre-parsed defuns, laws, and (when vector-safe ops appear) other top-level expressions.
xal_check_i64vec_parsed(Defuns, Laws, TopOther, Tenv) ->
    Smap = xal_tenv_smap(Tenv),
    Dmap = xal_tenv_dmap(Tenv),
    Vmap = xal_tenv_vmap(Tenv),
    xal_let_ok(
        (rd(xal_check_i64vec_defuns(Defuns, Smap, Dmap, Vmap)))(rl(
            case (Laws =:= nil orelse Laws =:= []) of
                true -> [true];
                false -> xal_check_i64vec_laws(Laws, Vmap)
            end
        )),
        case ((TopOther =:= nil orelse TopOther =:= []) orelse
            (not al_truthy(xal_has_vec_safe_op_loop(TopOther)))) of
            true -> [true];
            false -> xal_check_i64vec_top_other(TopOther, Vmap)
        end
    ).

%% Classifies a type annotation as the exact `int` ('intx), the numeric union `num` ('num), or neither,
%% looking through `(? T)` and `(or ...)` so an optional or union-typed value keeps its tag.
xal_in_tag_of_type(Ty) ->
    case al_truthy(xal_int_exact_type_p(Ty)) of
        true -> intx;
        false -> case al_truthy(xal_num_type_p(Ty)) of
            true -> num;
            false -> case (not ((is_list(Ty) andalso Ty =/= []) andalso
                al_truthy(xal_proper_list_p(Ty)) andalso
                is_atom(al_car(Ty)) andalso
                (not al_null(al_car(Ty))))) of
                true -> nil;
                false -> H = xal_unbang_type_str(al_car(Ty)),
                case ((H =:= "?") andalso (xal_proper_list_len(al_cdr(Ty)) =:= 1)) of
                    true -> xal_in_tag_of_type(al_car(al_cdr(Ty)));
                    false -> case (H =:= "or") of
                        true -> xal_in_tag_of_list(al_cdr(Ty), nil);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Joins the tags of a union's members: `num` dominates, then `intx`.
xal_in_tag_of_list(Tys, Acc) ->
    case (not (is_list(Tys) andalso Tys =/= [])) of
        true -> Acc;
        false ->
            Tg = xal_in_tag_of_type(al_car(Tys)),
            xal_in_tag_of_list(
                al_cdr(Tys),
                case (Acc =:= num) of
                    true -> Acc;
                    false -> case (Tg =:= nil orelse Tg =:= []) of
                        true -> Acc;
                        false -> Tg
                    end
                end
            )
    end.

%% Element type of a container type, the type a `car`, `at`, `nth` or `vec-ref` read yields.
xal_in_elem_ty(Ty) ->
    case (not ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xal_proper_list_p(Ty)) andalso
        is_atom(al_car(Ty)) andalso
        (not al_null(al_car(Ty))))) of
        true -> nil;
        false ->
            H = xal_unbang_type_str(al_car(Ty)),
            N = xal_proper_list_len(al_cdr(Ty)),
            case (((H =:= "list") orelse (H =:= "pvec")) andalso (N =:= 1)) of
                true -> al_car(al_cdr(Ty));
                false -> case ((H =:= "vec") andalso (N >= 1)) of
                    true -> al_car(al_cdr(Ty));
                    false -> case ((H =:= "pair") andalso (N =:= 2)) of
                        true -> al_car(al_cdr(Ty));
                        false -> case ((H =:= "?") andalso (N =:= 1)) of
                            true -> xal_in_elem_ty(al_car(al_cdr(Ty)));
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Recognizes every fixnum-only (`fx`-prefixed) operator, whose wrap/trap semantics need a proved fix61 range.
xal_in_fx_op_p(Op) ->
    case is_atom(Op) of
        true ->
            case (not (Op =:= nil orelse Op =:= [])) of
                true ->
                    case (not (Op =:= true)) of
                        true ->
                            begin
                                S = string:lowercase(al_str(Op)),
                                ((al_len(S) >= 3) andalso (al_at(S, 0) =:= 102) andalso (al_at(S, 1) =:= 120))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Recognizes the arithmetic and comparison operators that have no faithful model over the `num` union.
xal_in_arith_op_p(Op) ->
    case Op of
        '+' -> true;
        '-' -> true;
        '*' -> true;
        '/' -> true;
        mod -> true;
        'rem' -> true;
        '<' -> true;
        '>' -> true;
        '<=' -> true;
        '>=' -> true;
        '=' -> true;
        eq -> true;
        equal -> true;
        _ -> xal_in_fx_op_p(Op)
    end.

%% Recognizes the integer arithmetic heads whose result type is the join of their operand types.
xal_in_arith_head_p(Op) ->
    case Op of
        '+' -> true;
        '-' -> true;
        '*' -> true;
        '/' -> true;
        mod -> true;
        'rem' -> true;
        _ -> nil
    end.

%% Recognizes the reads that yield a container's element type.
xal_in_elem_read_p(Op) ->
    case Op of
        car -> true;
        cadr -> true;
        at -> true;
        nth -> true;
        'vec-ref' -> true;
        'pvec-ref' -> true;
        'list-head-or' -> true;
        'vec-get-or' -> true;
        'pvec-get-or' -> true;
        _ -> nil
    end.

%% Recognizes the packed-vector operations whose element argument the runtime range-checks as `i64` or `f32`.
xal_in_packed_op_p(Op) ->
    case Op of
        'i64-vec-make' -> true;
        'i64-vec-set' -> true;
        'i32-vec-make' -> true;
        'i32-vec-set' -> true;
        'u8-vec-make' -> true;
        'u8-vec-set' -> true;
        'f32-vec-make' -> true;
        'f32-vec-set' -> true;
        'f32-vec-scale' -> true;
        'f64-vec-make' -> true;
        'f64-vec-set' -> true;
        _ -> nil
    end.

%% Joins two static types at a control-flow merge for tag purposes: the more dangerous tag wins.
xal_in_join_ty(A, B) ->
    Ta = xal_in_tag_of_type(A),
    Tb = xal_in_tag_of_type(B),
    case ((Ta =:= num) orelse (Tb =:= num)) of
        true -> num;
        false -> case (Ta =:= intx) of
            true -> A;
            false -> case (Tb =:= intx) of
                true -> B;
                false -> nil
            end
        end
    end.

%% Joins the static types of a list of alternatives.
xal_in_join_list(Es, Env, Acc) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> Acc;
        false -> xal_in_join_list(al_cdr(Es), Env, xal_in_join_ty(Acc, xal_in_ty_of(al_car(Es), Env)))
    end.

%% Static type of the last expression of a body, the value a `let`, `progn` or clause produces.
xal_in_last_ty(Es, Env) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> nil;
        false -> case (not al_pairp(al_cdr(Es))) of
            true -> xal_in_ty_of(al_car(Es), Env);
            false -> xal_in_last_ty(al_cdr(Es), Env)
        end
    end.

%% Static types of the bodies of `cond`, `case` or `match` clauses, joined.
xal_in_clauses_ty(Cls, Env, Skip, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Acc;
        false ->
            Cl = al_car(Cls),
            xal_in_clauses_ty(
                al_cdr(Cls),
                Env,
                Skip,
                case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xal_proper_list_p(Cl))) of
                    true ->
                        xal_in_join_ty(
                            Acc,
                            xal_in_last_ty(
                                case al_truthy(Skip) of
                                    true -> al_cdr(Cl);
                                    false -> Cl
                                end,
                                Env
                            )
                        );
                    false -> Acc
                end
            )
    end.

%% Extends the variable-type environment with one `let`/`let*` binding list.
xal_in_bind_env(Binds, Env, Cur, SeqP) ->
    case (not (is_list(Binds) andalso Binds =/= [])) of
        true -> Cur;
        false ->
            B = al_car(Binds),
            case (not ((is_list(B) andalso B =/= []) andalso (xal_proper_list_len(B) =:= 2))) of
                true -> xal_in_bind_env(al_cdr(Binds), Env, Cur, SeqP);
                false ->
                    Lp = xal_let_lhs_parts(al_car(B)),
                    xal_in_bind_env(
                        al_cdr(Binds),
                        Env,
                        case (Lp =:= nil orelse Lp =:= []) of
                            true -> Cur;
                            false ->
                                xal_in_env_put(
                                    Cur,
                                    al_at(Lp, 0),
                                    case al_truthy(al_at(Lp, 1)) of
                                        true -> al_at(Lp, 2);
                                        false ->
                                            xal_in_ty_of(
                                                al_car(al_cdr(B)),
                                                case al_truthy(SeqP) of
                                                    true -> Cur;
                                                    false -> Env
                                                end
                                            )
                                    end
                                )
                        end,
                        SeqP
                    )
            end
    end.

%% Records one variable's static type (nil clears a shadowed outer binding).
xal_in_env_put(Env, Nm, Ty) ->
    case (is_atom(Nm) andalso (not (Nm =:= nil orelse Nm =:= [])) andalso (not (Nm =:= true))) of
        true -> al_vec([al_put(al_at(Env, 0), Nm, Ty), al_at(Env, 1), al_at(Env, 2), al_at(Env, 3), al_at(Env, 4)]);
        false -> Env
    end.

%% Clears a list of binder names so an inner binder never inherits an outer type.
xal_in_env_clear(Env, Names) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Env;
        false -> xal_in_env_clear(xal_in_env_put(Env, al_car(Names), nil), al_cdr(Names))
    end.

%% Extends the environment with a typed parameter list (`(x int)` annotations; bare names clear).
xal_in_env_params(Ps, Env) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Env;
        false ->
            P = al_car(Ps),
            Nm = case (is_list(P) andalso P =/= []) of
                true -> al_car(P);
                false -> P
            end,
            Ty = case ((is_list(P) andalso P =/= []) andalso (xal_proper_list_len(P) >= 2)) of
                true -> al_car(al_cdr(P));
                false -> nil
            end,
            xal_in_env_params(al_cdr(Ps), xal_in_env_put(Env, Nm, Ty))
    end.

%% Binds a `match` pattern: a bare variable takes the scrutinee's type, a data-variant pattern binds each
%% field to its declared field type, and every other binder is cleared.
xal_in_bind_pat(Pat, Sty, Env) ->
    Vmap = al_at(Env, 2),
    Env0 = xal_in_env_clear(Env, xal_collect_pat_vars(Pat, Vmap, nil)),
    case (is_atom(Pat) andalso
        (not (Pat =:= nil orelse Pat =:= [])) andalso
        (not (Pat =:= true)) andalso
        (not maps:is_key(Pat, Vmap))) of
        true -> xal_in_env_put(Env0, Pat, Sty);
        false -> xal_in_bind_pat_fields(Pat, Env0, Vmap)
    end.

%% Binds the positional fields of a data-variant pattern to their declared field types, at any depth.
xal_in_bind_pat_fields(Pat, Env, Vmap) ->
    case (not ((is_list(Pat) andalso Pat =/= []) andalso al_truthy(xal_proper_list_p(Pat)))) of
        true -> Env;
        false -> case (is_atom(al_car(Pat)) andalso (not al_null(al_car(Pat))) andalso maps:is_key(al_car(Pat), Vmap)) of
            true -> xal_in_bind_pat_args(al_cdr(Pat), al_at(maps:get(al_car(Pat), Vmap, nil), 3), Env, Vmap);
            false -> xal_in_bind_pat_list(Pat, Env, Vmap)
        end
    end.

%% Binds one data-variant pattern's arguments to the variant's declared field types.
xal_in_bind_pat_args(Args, Ftypes, Env, Vmap) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> Env;
        false ->
            A = al_car(Args),
            Ft = al_list_head_or(Ftypes, nil),
            Env1 = case (is_atom(A) andalso (not (A =:= nil orelse A =:= [])) andalso (not (A =:= true))) of
                true -> xal_in_env_put(Env, A, Ft);
                false -> xal_in_bind_pat_fields(A, Env, Vmap)
            end,
            xal_in_bind_pat_args(
                al_cdr(Args),
                case (is_list(Ftypes) andalso Ftypes =/= []) of
                    true -> al_cdr(Ftypes);
                    false -> nil
                end,
                Env1,
                Vmap
            )
    end.

%% Walks a sub-pattern list rebinding every nested data-variant pattern it contains.
xal_in_bind_pat_list(Xs, Env, Vmap) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Env;
        false -> xal_in_bind_pat_list(al_cdr(Xs), xal_in_bind_pat_fields(al_car(Xs), Env, Vmap), Vmap)
    end.

%% Static types of a `match`/`recv-match` arm body list, joined, with pattern binders bound.
xal_in_match_ty(Cls, Sty, Env, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Acc;
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xal_proper_list_p(Cl)))) of
                true -> xal_in_match_ty(al_cdr(Cls), Sty, Env, Acc);
                false ->
                    Sr = xal_split_match_clause(Cl),
                    case al_null(al_at(Sr, 0)) of
                        true -> xal_in_match_ty(al_cdr(Cls), Sty, Env, Acc);
                        false ->
                            xal_in_match_ty(
                                al_cdr(Cls),
                                Sty,
                                Env,
                                xal_in_join_ty(Acc, xal_in_last_ty(al_at(Sr, 4), xal_in_bind_pat(al_at(Sr, 1), Sty, Env)))
                            )
                    end
            end
    end.

%% Binds the targets of a `bind`/`mv-let` to the component types of a direct `(values ...)` producer.
xal_in_bind_mv(Vars, Prod, Env) ->
    Vs = xal_mv_binder_syms(Vars, nil),
    case ((is_list(Prod) andalso Prod =/= []) andalso
        al_truthy(xaln_tag_p(Prod, values)) andalso
        al_truthy(xal_proper_list_p(Prod))) of
        true -> xal_in_bind_mv_loop(Vs, al_cdr(Prod), Env);
        false -> xal_in_env_clear(Env, Vs)
    end.

%% Binds each `bind` target to the static type of the matching `(values ...)` component.
xal_in_bind_mv_loop(Vs, Es, Env) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Env;
        false ->
            xal_in_bind_mv_loop(
                al_cdr(Vs),
                case (is_list(Es) andalso Es =/= []) of
                    true -> al_cdr(Es);
                    false -> nil
                end,
                xal_in_env_put(
                    Env,
                    al_car(Vs),
                    case (is_list(Es) andalso Es =/= []) of
                        true -> xal_in_ty_of(al_car(Es), Env);
                        false -> nil
                    end
                )
            )
    end.

%% Static type of an applied lambda `((lambda (p ...) body) arg ...)`, with its parameters bound to the
%% argument types so a value passed into an untyped lambda keeps its type.
xal_in_lambda_app_ty(Hd, Args, Env) ->
    case (not (al_truthy(xal_proper_list_p(Hd)) andalso
        (xal_proper_list_len(Hd) >= 3) andalso
        al_truthy(xal_proper_list_p(al_car(al_cdr(Hd)))))) of
        true -> nil;
        false -> xal_in_last_ty(al_cdr(al_cdr(Hd)), xal_in_lambda_env(al_car(al_cdr(Hd)), Args, Env))
    end.

%% Binds an applied lambda's parameters to the static types of the arguments at the call.
xal_in_lambda_env(Ps, Args, Env) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Env;
        false ->
            P = al_car(Ps),
            Nm = case (is_list(P) andalso P =/= []) of
                true -> al_car(P);
                false -> P
            end,
            Dty = case ((is_list(P) andalso P =/= []) andalso (xal_proper_list_len(P) >= 2)) of
                true -> al_car(al_cdr(P));
                false -> nil
            end,
            Aty = case (is_list(Args) andalso Args =/= []) of
                true -> xal_in_ty_of(al_car(Args), Env);
                false -> nil
            end,
            xal_in_lambda_env(
                al_cdr(Ps),
                case (is_list(Args) andalso Args =/= []) of
                    true -> al_cdr(Args);
                    false -> nil
                end,
                xal_in_env_put(
                    Env,
                    Nm,
                    case (Dty =:= nil orelse Dty =:= []) of
                        true -> Aty;
                        false -> Dty
                    end
                )
            )
    end.

%% Static type of an expression: tracked variables, callee results, struct and variant field reads, element
%% reads, arithmetic joins and every control-flow merge.  nil means "not tracked", never "safe to wrap".
xal_in_ty_of(E, Env) ->
    case is_number(E) of
        true -> nil;
        false -> case (is_atom(E) andalso (not (E =:= nil orelse E =:= [])) andalso (not (E =:= true))) of
            true -> al_map_get_or(al_at(Env, 0), E, nil);
            false -> case (not ((is_list(E) andalso E =/= []) andalso al_truthy(xal_proper_list_p(E)))) of
                true -> nil;
                false -> case (al_pairp(al_car(E)) andalso (al_car(al_car(E)) =:= lambda)) of
                    true -> xal_in_lambda_app_ty(al_car(E), al_cdr(E), Env);
                    false -> case (not (is_atom(al_car(E)) andalso (not al_null(al_car(E))))) of
                        true -> nil;
                        false -> case maps:is_key(al_car(E), al_at(Env, 0)) of
                            true -> nil;
                            false -> Hd = al_car(E),
                            Args = al_cdr(E),
                            N = xal_proper_list_len(al_cdr(E)),
                            case ((Hd =:= quote) orelse (Hd =:= quasiquote)) of
                                true -> nil;
                                false -> case ((Hd =:= 'if') andalso (N >= 3)) of
                                    true -> xal_in_join_ty(xal_in_ty_of(al_nth(2, E), Env), xal_in_ty_of(al_nth(3, E), Env));
                                    false -> case ((Hd =:= 'if') andalso (N =:= 2)) of
                                        true -> xal_in_ty_of(al_nth(2, E), Env);
                                        false -> case (Hd =:= progn) of
                                            true -> xal_in_last_ty(Args, Env);
                                            false -> case (((Hd =:= 'let') orelse (Hd =:= 'let*') orelse (Hd =:= 'par-let')) andalso
                                                (N >= 1) andalso
                                                al_truthy(xal_proper_list_p(al_car(Args)))) of
                                                true -> xal_in_last_ty(al_cdr(Args), xal_in_bind_env(al_car(Args), Env, Env, (not (Hd =:= 'let'))));
                                                false -> case (Hd =:= 'cond') of
                                                    true -> xal_in_clauses_ty(Args, Env, true, nil);
                                                    false -> case ((Hd =:= 'case') andalso (N >= 1)) of
                                                        true -> xal_in_clauses_ty(al_cdr(Args), Env, true, nil);
                                                        false -> case (((Hd =:= match) orelse (Hd =:= 'recv-match')) andalso (N >= 1)) of
                                                            true -> xal_in_match_ty(al_cdr(Args), xal_in_ty_of(al_car(Args), Env), Env, nil);
                                                            false -> case (((Hd =:= bind) orelse (Hd =:= 'mv-let')) andalso
                                                                (N >= 2) andalso
                                                                al_truthy(xal_proper_list_p(al_car(Args)))) of
                                                                true -> xal_in_last_ty(al_cdr(al_cdr(Args)), xal_in_bind_mv(al_car(Args), al_nth(1, Args), Env));
                                                                false -> case ((Hd =:= 'with-arena') andalso (N >= 1)) of
                                                                    true -> xal_in_last_ty(Args, Env);
                                                                    false -> case ((Hd =:= 'catch-return') andalso (N >= 1)) of
                                                                        true -> xal_in_last_ty(Args, Env);
                                                                        false -> case al_truthy(xal_in_arith_head_p(Hd)) of
                                                                            true -> xal_in_join_list(Args, Env, nil);
                                                                            false -> case (al_truthy(xal_in_elem_read_p(Hd)) andalso (N >= 1)) of
                                                                                true -> xal_in_elem_ty(
                                                                                    xal_in_ty_of(
                                                                                        case (Hd =:= nth) of
                                                                                            true -> al_nth(2, E);
                                                                                            false -> al_car(Args)
                                                                                        end,
                                                                                        Env
                                                                                    )
                                                                                );
                                                                                false -> case maps:is_key(Hd, al_at(Env, 3)) of
                                                                                    true -> Rec = maps:get(Hd, al_at(Env, 3), nil),
                                                                                    case (al_at(Rec, 0) =:= get) of
                                                                                        true -> al_at(Rec, 3);
                                                                                        false -> case (al_at(Rec, 0) =:= make) of
                                                                                            true -> al_at(Rec, 1);
                                                                                            false -> nil
                                                                                        end
                                                                                    end;
                                                                                    false -> case maps:is_key(Hd, al_at(Env, 1)) of
                                                                                        true -> maps:get(Hd, al_at(Env, 1), nil);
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
    end.

%% The static tag of an expression: the only two tags this pass acts on.
xal_in_tag(E, Env) ->
    xal_in_tag_of_type(xal_in_ty_of(E, Env)).

%% Reports the first argument carrying a rejected tag, or nil when every argument is acceptable.
xal_in_bad_arg(Args, Env, WantNumOnly) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> nil;
        false ->
            Tg = xal_in_tag(al_car(Args), Env),
            case ((Tg =:= num) orelse ((not al_truthy(WantNumOnly)) andalso (Tg =:= intx))) of
                true -> al_cons(Tg, al_car(Args));
                false -> xal_in_bad_arg(al_cdr(Args), Env, WantNumOnly)
            end
    end.

%% Rejects an operator application whose operand is statically `int` (fx ops) or `num` (all arithmetic).
xal_in_check_op(Hd, Args, Env, Where) ->
    IsFx = xal_in_fx_op_p(Hd),
    IsAr = xal_in_arith_op_p(Hd),
    case (not (al_truthy(IsFx) orelse al_truthy(IsAr))) of
        true -> [true];
        false ->
            Bad = xal_in_bad_arg(Args, Env, (not al_truthy(IsFx))),
            case (Bad =:= nil orelse Bad =:= []) of
                true -> [true];
                false -> case (al_car(Bad) =:= intx) of
                    true -> al_cons(nil, ("Type error: fixnum-only operator " ++ al_str(Hd) ++ " applied to the exact integer " ++ format_sexp(al_cdr(Bad)) ++ " in " ++ Where ++ ": an int carries no 61-bit fixnum range"));
                    false -> al_cons(nil, ("Type error: operator " ++ al_str(Hd) ++ " applied to the num value " ++ format_sexp(al_cdr(Bad)) ++ " in " ++ Where ++ ": arithmetic over num is unmodelled float arithmetic"))
                end
            end
    end.

%% Rejects an `int` or `num` value flowing into a position the runtime range-checks as `i64`: narrowing is
%% never free, so it fails closed instead of extracting an unchecked boundary.
xal_in_check_narrow(Ty, E, Env, Where, What) ->
    Tg = xal_in_tag(E, Env),
    case ((Tg =:= nil orelse Tg =:= []) orelse
        (not (al_truthy(xal_i64_type_p(Ty)) orelse al_truthy(xal_f64_type_p(Ty))))) of
        true -> [true];
        false ->
            al_cons(nil, ("Type error: " ++ case (Tg =:= intx) of
    true -> "exact integer ";
    false -> "num value "
end ++ format_sexp(E) ++ " flows into the " ++ xal_unbang_type_str(Ty) ++ " " ++ What ++ " in " ++ Where ++ ": narrowing needs a proved 61-bit fixnum range"))
    end.

%% Checks every argument of a call against the callee's declared parameter types.
xal_in_check_args(Args, Ptypes, Env, Where, Callee) ->
    case ((not (is_list(Args) andalso Args =/= [])) orelse (not (is_list(Ptypes) andalso Ptypes =/= []))) of
        true -> [true];
        false ->
            xal_let_ok(
                (r(xal_in_check_narrow(al_car(Ptypes), al_car(Args), Env, Where, ("parameter of " ++ Callee))))(),
                xal_in_check_args(al_cdr(Args), al_cdr(Ptypes), Env, Where, Callee)
            )
    end.

%% Checks the element arguments of a packed-vector operation, whose values the runtime range-checks.
xal_in_check_packed(Args, Env, Where, Op) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> [true];
        false ->
            Tg = xal_in_tag(al_car(Args), Env),
            case (Tg =:= nil orelse Tg =:= []) of
                true -> xal_in_check_packed(al_cdr(Args), Env, Where, Op);
                false ->
                    al_cons(nil, ("Type error: " ++ case (Tg =:= intx) of
    true -> "exact integer ";
    false -> "num value "
end ++ format_sexp(al_car(Args)) ++ " passed to " ++ al_str(Op) ++ " in " ++ Where ++ ": a packed vector element needs a proved 61-bit fixnum range"))
            end
    end.

%% Threads the audit across a list of expressions, stopping at the first rejection.
xal_in_check_list(Es, Env, Where) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> [true];
        false ->
            xal_let_ok(
                (r(xal_in_check_expr(al_car(Es), Env, Where)))(),
                xal_in_check_list(al_cdr(Es), Env, Where)
            )
    end.

%% Checks one `let`/`let*` binding list and returns the extended environment.
xal_in_check_binds(Binds, Env, Cur, SeqP, Where) ->
    case (not (is_list(Binds) andalso Binds =/= [])) of
        true -> al_cons(true, Cur);
        false ->
            B = al_car(Binds),
            case (not ((is_list(B) andalso B =/= []) andalso (xal_proper_list_len(B) =:= 2))) of
                true -> xal_in_check_binds(al_cdr(Binds), Env, Cur, SeqP, Where);
                false ->
                    Ev = case al_truthy(SeqP) of
                        true -> Cur;
                        false -> Env
                    end,
                    Lp = xal_let_lhs_parts(al_car(B)),
                    xal_let_ok(
                        (r(xal_in_check_expr(al_car(al_cdr(B)), Ev, Where)))(a__n(
                            case ((not (Lp =:= nil orelse Lp =:= [])) andalso al_truthy(al_at(Lp, 1))) of
                                true -> xal_in_check_narrow(al_at(Lp, 2), al_car(al_cdr(B)), Ev, Where, "binder");
                                false -> [true]
                            end
                        )),
                        xal_in_check_binds(
                            al_cdr(Binds),
                            Env,
                            case (Lp =:= nil orelse Lp =:= []) of
                                true -> Cur;
                                false ->
                                    xal_in_env_put(
                                        Cur,
                                        al_at(Lp, 0),
                                        case al_truthy(al_at(Lp, 1)) of
                                            true -> al_at(Lp, 2);
                                            false -> xal_in_ty_of(al_car(al_cdr(B)), Ev)
                                        end
                                    )
                            end,
                            SeqP,
                            Where
                        )
                    )
            end
    end.

%% Audits every arm of a `match`/`recv-match` with its pattern binders bound.
xal_in_check_match(Cls, Sty, Env, Where) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> [true];
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xal_proper_list_p(Cl)))) of
                true -> xal_in_check_match(al_cdr(Cls), Sty, Env, Where);
                false ->
                    Sr = xal_split_match_clause(Cl),
                    case al_null(al_at(Sr, 0)) of
                        true -> xal_in_check_match(al_cdr(Cls), Sty, Env, Where);
                        false ->
                            Env2 = xal_in_bind_pat(al_at(Sr, 1), Sty, Env),
                            xal_let_ok(
                                (rg(
                                    case al_truthy(al_at(Sr, 2)) of
                                        true -> xal_in_check_expr(al_at(Sr, 3), Env2, Where);
                                        false -> [true]
                                    end
                                ))(rb(xal_in_check_list(al_at(Sr, 4), Env2, Where))),
                                xal_in_check_match(al_cdr(Cls), Sty, Env, Where)
                            )
                    end
            end
    end.

%% Audits `case` clause bodies only: a clause head holds literal keys, never an applied operator.
xal_in_check_case(Cls, Env, Where) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> [true];
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xal_proper_list_p(Cl)))) of
                true -> xal_in_check_case(al_cdr(Cls), Env, Where);
                false ->
                    xal_let_ok(
                        (rb(xal_in_check_list(al_cdr(Cl), Env, Where)))(),
                        xal_in_check_case(al_cdr(Cls), Env, Where)
                    )
            end
    end.

%% Collects the binder names of a parameter list so they shadow any outer binding.
xal_in_param_syms(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Nm = case al_pairp(al_car(Ps)) of
                true -> al_car(al_car(Ps));
                false -> al_car(Ps)
            end,
            xal_in_param_syms(
                al_cdr(Ps),
                case (is_atom(Nm) andalso (not (Nm =:= nil orelse Nm =:= [])) andalso (not (Nm =:= true))) of
                    true -> al_cons(Nm, Acc);
                    false -> Acc
                end
            )
    end.

%% Recognizes `(fixnump x)` on a tracked variable: the Wave-T11 test whose true branch proves the value
%% is an exact integer inside the 61-bit fixnum range, so an `int` or `num` receiver narrows to `i64` there.
% -spec xal_in_fixnump_test_p(any(), any()) -> boolean().
xal_in_fixnump_test_p(E, Env) ->
    case (is_list(E) andalso E =/= []) of
        true ->
            case al_truthy(xal_proper_list_p(E)) of
                true ->
                    ((xal_proper_list_len(E) =:= 2) andalso
                        (al_car(E) =:= fixnump) andalso
                        (not maps:is_key(fixnump, al_at(Env, 0))) andalso
                        is_atom(al_car(al_cdr(E))) andalso
                        (not al_null(al_car(al_cdr(E)))) andalso
                        (not (al_car(al_cdr(E)) =:= true)));
                false -> nil
            end;
        false -> nil
    end.

%% Recursively audits one expression for every Wave-T11 fail-closed rule.
xal_in_check_expr(E, Env, Where) ->
    case (not ((is_list(E) andalso E =/= []) andalso al_truthy(xal_proper_list_p(E)))) of
        true -> [true];
        false -> case (al_pairp(al_car(E)) andalso (al_car(al_car(E)) =:= lambda)) of
            true -> xal_let_ok(
                (ra(xal_in_check_list(al_cdr(E), Env, Where)))(),
                xal_in_check_list(
                    al_cdr(al_cdr(al_car(E))),
                    xal_in_lambda_env(al_car(al_cdr(al_car(E))), al_cdr(E), Env),
                    Where
                )
            );
            false -> Hd = al_car(E),
            Args = al_cdr(E),
            N = xal_proper_list_len(al_cdr(E)),
            case ((Hd =:= quote) orelse (Hd =:= quasiquote)) of
                true -> [true];
                false -> case (((Hd =:= 'let') orelse (Hd =:= 'let*') orelse (Hd =:= 'par-let')) andalso
                    (N >= 1) andalso
                    al_truthy(xal_proper_list_p(al_car(Args)))) of
                    true -> xal_let_ok(
                        (env2(xal_in_check_binds(al_car(Args), Env, Env, (not (Hd =:= 'let')), Where)))(),
                        xal_in_check_list(al_cdr(Args), env2, Where)
                    );
                    false -> case ((Hd =:= lambda) andalso (N >= 1) andalso al_truthy(xal_proper_list_p(al_car(Args)))) of
                        true -> xal_in_check_list(
                            al_cdr(Args),
                            xal_in_env_params(al_car(Args), xal_in_env_clear(Env, xal_in_param_syms(al_car(Args), nil))),
                            Where
                        );
                        false -> case ((Hd =:= 'if') andalso (N >= 2) andalso al_truthy(xal_in_fixnump_test_p(al_car(Args), Env))) of
                            true -> xal_let_ok(
                                (rc(xal_in_check_expr(al_car(Args), Env, Where)))(rt(xal_in_check_expr(al_nth(1, Args), xal_in_env_put(Env, al_car(al_cdr(al_car(Args))), i64), Where))),
                                xal_in_check_list(al_cdr(al_cdr(Args)), Env, Where)
                            );
                            false -> case (((Hd =:= match) orelse (Hd =:= 'recv-match')) andalso (N >= 1)) of
                                true -> xal_let_ok(
                                    (rs(xal_in_check_expr(al_car(Args), Env, Where)))(rn(
                                        case al_truthy(xal_in_pats_all_var_p(al_cdr(Args))) of
                                            true -> [true];
                                            false -> xal_in_check_no_num(al_car(Args), Env, Where, "match")
                                        end
                                    )),
                                    xal_in_check_match(al_cdr(Args), xal_in_ty_of(al_car(Args), Env), Env, Where)
                                );
                                false -> case ((Hd =:= 'case') andalso (N >= 1)) of
                                    true -> xal_let_ok(
                                        (rs(xal_in_check_expr(al_car(Args), Env, Where)))(rn(xal_in_check_no_num(al_car(Args), Env, Where, "case"))),
                                        xal_in_check_case(al_cdr(Args), Env, Where)
                                    );
                                    false -> case (((Hd =:= bind) orelse (Hd =:= 'mv-let')) andalso
                                        (N >= 2) andalso
                                        al_truthy(xal_proper_list_p(al_car(Args)))) of
                                        true -> xal_let_ok(
                                            (rp(xal_in_check_expr(al_nth(1, Args), Env, Where)))(),
                                            xal_in_check_list(al_cdr(al_cdr(Args)), xal_in_bind_mv(al_car(Args), al_nth(1, Args), Env), Where)
                                        );
                                        false -> case (not (is_atom(Hd) andalso (not (Hd =:= nil orelse Hd =:= [])) andalso (not (Hd =:= true)))) of
                                            true -> xal_in_check_list(E, Env, Where);
                                            false -> case maps:is_key(Hd, al_at(Env, 0)) of
                                                true -> xal_in_check_list(Args, Env, Where);
                                                false -> xal_let_ok(
                                                    (ro(xal_in_check_op(Hd, Args, Env, Where)))(rp(
                                                        case al_truthy(xal_in_packed_op_p(Hd)) of
                                                            true -> xal_in_check_packed(al_cdr(Args), Env, Where, Hd);
                                                            false -> [true]
                                                        end
                                                    ), rc(
                                                        case maps:is_key(Hd, al_at(Env, 4)) of
                                                            true -> xal_in_check_args(Args, maps:get(Hd, al_at(Env, 4), nil), Env, Where, al_str(Hd));
                                                            false -> [true]
                                                        end
                                                    ), rs(
                                                        case maps:is_key(Hd, al_at(Env, 3)) of
                                                            true -> xal_in_check_sop(maps:get(Hd, al_at(Env, 3), nil), Args, Env, Where, Hd);
                                                            false -> [true]
                                                        end
                                                    ), rv(
                                                        case maps:is_key(Hd, al_at(Env, 2)) of
                                                            true -> xal_in_check_args(Args, al_at(maps:get(Hd, al_at(Env, 2), nil), 3), Env, Where, al_str(Hd));
                                                            false -> [true]
                                                        end
                                                    )),
                                                    xal_in_check_list(Args, Env, Where)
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
    end.

%% Rejects dispatching on a `num` scrutinee: a literal key is compared with the runtime's `equal`, which
%% parts company with the model on a float value.
xal_in_check_no_num(E, Env, Where, What) ->
    case (not (xal_in_tag(E, Env) =:= num)) of
        true -> [true];
        false -> al_cons(nil, ("Type error: " ++ What ++ " dispatches on the num value " ++ format_sexp(E) ++ " in " ++ Where ++ ": a num key comparison is unmodelled float equality"))
    end.

%% True when every pattern of a `match` is a plain binder, which never compares the scrutinee.
xal_in_pats_all_var_p(Cls) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> true;
        false -> case (not (al_pairp(al_car(Cls)) andalso al_truthy(xal_proper_list_p(al_car(Cls))))) of
            true -> true;
            false -> Sr = xal_split_match_clause(al_car(Cls)),
            case (al_null(al_at(Sr, 0)) orelse
                al_truthy(begin
                    Pat = al_at(Sr, 1),
                    (is_atom(Pat) andalso (not (Pat =:= nil orelse Pat =:= [])))
                end)) of
                true ->
                    xal_in_pats_all_var_p(al_cdr(Cls));
                false -> nil
            end
        end
    end.

%% Checks a struct constructor or `-with-` updater argument against the declared field type.
xal_in_check_sop(Rec, Args, Env, Where, Op) ->
    case (al_at(Rec, 0) =:= make) of
        true -> xal_in_check_args(Args, al_at(Rec, 3), Env, Where, al_str(Op));
        false -> case (al_at(Rec, 0) =:= set) of
            true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                true -> xal_in_check_narrow(al_at(Rec, 3), al_nth(1, Args), Env, Where, ("field of " ++ al_str(Op)));
                false -> [true]
            end;
            false -> [true]
        end
    end.

%% Indexes every pure function's declared return type and parameter types, so a callee result keeps its tag
%% and an argument is checked against the parameter the runtime range-checks.
xal_in_collect_sigs(Defuns, Rets, Ptys) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> al_cons(Rets, Ptys);
        false ->
            xal_in_collect_sigs(
                al_cdr(Defuns),
                begin
                    Rt = al_at(al_car(Defuns), 4),
                    case (Rt =:= nil orelse Rt =:= []) of
                        true -> Rets;
                        false -> al_put(Rets, al_at(al_car(Defuns), 0), Rt)
                    end
                end,
                al_put(Ptys, al_at(al_car(Defuns), 0), al_at(al_car(Defuns), 3))
            )
    end.

%% Rebuilds `(name type)` pairs from a parsed defun's parallel parameter and parameter-type lists.
xal_in_zip_params(Names, Types, Acc) ->
    case (not (is_list(Names) andalso Names =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xal_in_zip_params(
                al_cdr(Names),
                case (is_list(Types) andalso Types =/= []) of
                    true -> al_cdr(Types);
                    false -> nil
                end,
                al_cons([al_car(Names), al_list_head_or(Types, nil)], Acc)
            )
    end.

%% Audits one function: its body, its contracts (where `result` carries the declared return type), its
%% termination measures, and the narrowing its own return position performs.
xal_in_check_defuns(Defuns, Env) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> [true];
        false ->
            D = al_car(Defuns),
            Nm = ("function " ++ al_str(al_at(D, 0))),
            Ret = al_at(D, 4),
            Env1 = xal_in_env_params(xal_in_zip_params(al_at(D, 1), al_at(D, 3), nil), Env),
            Env2 = xal_in_env_put(Env1, result, Ret),
            xal_let_ok(
                (rb(xal_in_check_list(al_at(D, 2), Env1, Nm)))(rr(
                    case (Ret =:= nil orelse Ret =:= []) of
                        true -> [true];
                        false -> xal_in_check_narrow(Ret, xal_in_body_expr(al_at(D, 2)), Env1, Nm, "return")
                    end
                ), rq(xal_in_check_list(al_at(D, 6), Env2, Nm)), re(xal_in_check_list(al_at(D, 7), Env2, Nm)), rd(xal_in_check_list(al_at(D, 8), Env2, Nm))),
                xal_in_check_defuns(al_cdr(Defuns), Env)
            )
    end.

%% The expression a function's body returns, the one its declared return type range-checks.
xal_in_body_expr(Body) ->
    case (not (is_list(Body) andalso Body =/= [])) of
        true -> nil;
        false -> case (not al_pairp(al_cdr(Body))) of
            true -> al_car(Body);
            false -> xal_in_body_expr(al_cdr(Body))
        end
    end.

%% Audits both sides of every law under its quantified binders.
xal_in_check_laws(Laws, Env) ->
    case (Laws =:= nil orelse Laws =:= []) of
        true -> [true];
        false ->
            F = al_car(Laws),
            Env2 = xal_in_env_params(al_nth(2, F), xal_in_env_clear(Env, xal_in_param_syms(al_nth(2, F), nil))),
            xal_let_ok(
                (r(xal_in_check_list([al_nth(3, F), al_nth(4, F)], Env2, ("law " ++ al_str(al_car(al_cdr(F)))))))(),
                xal_in_check_laws(al_cdr(Laws), Env)
            )
    end.

%% Entry point of the Wave-T11 exact-int / num audit over all parsed defuns, laws and top-level forms.
xal_check_intnum_parsed(Defuns, Laws, TopOther, Tenv) ->
    Sigs = xal_in_collect_sigs(Defuns, #{}, #{}),
    Env = al_vec([#{}, al_car(Sigs), xal_tenv_vmap(Tenv), xal_tenv_sop(Tenv), al_cdr(Sigs)]),
    xal_let_ok(
        (rd(xal_in_check_defuns(Defuns, Env)))(rl(xal_in_check_laws(Laws, Env))),
        xal_in_check_list(TopOther, Env, "top-level")
    ).

%% Checks whether a byte is an ASCII letter or underscore allowed to start a module path segment.
xal_mod_seg_start_p(C) ->
    (((C >= 65) andalso (C =< 90)) orelse ((C >= 97) andalso (C =< 122)) orelse (C =:= 95)).

%% Checks whether a byte is allowed inside a module path segment (alphanumeric, `_`, or `-`).
xal_mod_seg_char_p(C) ->
    case xal_mod_seg_start_p(C) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (((C >= 48) andalso (C =< 57)) orelse (C =:= 45))
    end.

%% Verifies that every trailing character of a module segment satisfies `xal-mod-seg-char-p`.
xal_mod_valid_seg_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(xal_mod_seg_char_p(al_at(S, I))) of
            true -> xal_mod_valid_seg_loop(S, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% Validates a single module alias or segment name (1–64 chars, valid start and body characters).
xal_mod_valid_seg_p(S) ->
    case is_list(S) of
        true ->
            case (al_len(S) >= 1) of
                true ->
                    case (al_len(S) =< 64) of
                        true ->
                            case al_truthy(xal_mod_seg_start_p(al_at(S, 0))) of
                                true ->
                                    xal_mod_valid_seg_loop(S, 1, al_len(S));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Validates a dot-separated module path, enforcing non-empty segments and at most 8 segments.
xal_mod_valid_name_loop(S, I, N, SegLen, SegCnt) ->
    case (I >= N) of
        true -> ((SegLen > 0) andalso (SegCnt =< 8));
        false ->
            C = al_at(S, I),
            case (C =:= 46) of
                true -> case ((SegLen =:= 0) orelse (SegCnt >= 8)) of
                    true -> nil;
                    false -> xal_mod_valid_name_loop(S, al_wrap((I + 1)), N, 0, al_wrap((SegCnt + 1)))
                end;
                false -> case (SegLen =:= 0) of
                    true -> case al_truthy(xal_mod_seg_start_p(C)) of
                        true -> xal_mod_valid_name_loop(S, al_wrap((I + 1)), N, 1, SegCnt);
                        false -> nil
                    end;
                    false -> case al_truthy(xal_mod_seg_char_p(C)) of
                        true -> xal_mod_valid_name_loop(S, al_wrap((I + 1)), N, al_wrap((SegLen + 1)), SegCnt);
                        false -> nil
                    end
                end
            end
    end.

%% Validates a full dotted module name (1–64 chars, <= 8 segments) matching the compiler's module grammar.
xal_mod_valid_name_p(S) ->
    case is_list(S) of
        true ->
            case (al_len(S) >= 1) of
                true ->
                    case (al_len(S) =< 64) of
                        true ->
                            xal_mod_valid_name_loop(S, 0, al_len(S), 0, 1);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Fast pre-check detecting whether a file contains any top-level `(module ...)` or `(import ...)` forms.
xal_mod_has_forms_p(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (not al_null(al_car(F))) andalso
                (not al_truthy(xaln_tag_p(F, true)))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "module") orelse (Hn =:= "import")) of
                        true -> true;
                        false -> xal_mod_has_forms_p(al_cdr(Forms))
                    end;
                false -> xal_mod_has_forms_p(al_cdr(Forms))
            end
    end.

%% Ensures a module-local declaration/export symbol contains no `/` and returns its lowercased name.
xal_mod_check_no_slash_sym(Sym, What) ->
    case ((not is_atom(Sym)) orelse (Sym =:= nil orelse Sym =:= []) orelse (Sym =:= true)) of
        true -> al_cons(nil, ("Module error: expected identifier for " ++ What));
        false ->
            S = al_str(Sym),
            case (xal_last_slash_loop(S, 0, -1) >= 0) of
                true -> al_cons(nil, ("Module error: identifier cannot contain '/': " ++ S));
                false -> al_cons(true, string:lowercase(S))
            end
    end.

%% Converts a list of symbols/strings into a lowercased membership map (e.g. generic type params).
xal_mod_str_list_to_map(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> xal_mod_str_list_to_map(al_cdr(Xs), al_put(M, string:lowercase(al_str(al_car(Xs))), true))
    end.

%% Adds bare or `(name type)` parameter symbols (ignoring `&rest`) into a lowercased lexical-scope map.
xal_mod_sym_list_to_str_map(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Nm = case al_pairp(al_car(Xs)) of
                true -> al_car(al_car(Xs));
                false -> al_car(Xs)
            end,
            xal_mod_sym_list_to_str_map(
                al_cdr(Xs),
                case (is_atom(Nm) andalso (not al_truthy(xal_rest_sym_p(Nm)))) of
                    true -> al_put(M, string:lowercase(al_str(Nm)), true);
                    false -> M
                end
            )
    end.

%% Copies key-value entries from a source map into a destination map.
xal_mod_merge_maps(Dst, SrcKeys, Src) ->
    case (SrcKeys =:= nil orelse SrcKeys =:= []) of
        true -> Dst;
        false ->
            xal_mod_merge_maps(
                al_put(Dst, al_car(SrcKeys), maps:get(al_car(SrcKeys), Src, nil)),
                al_cdr(SrcKeys),
                Src
            )
    end.

%% Pre-scans a module body for `struct`/`defstruct`/`data`/`type` declarations to map local type names to generic arity.
xal_mod_collect_body_tnames(Body, Tmap) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> Tmap;
        false ->
            F = al_car(Body),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (not al_null(al_car(F))) andalso
                (xal_proper_list_len(F) >= 2)) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "struct") orelse (Hn =:= "defstruct") orelse (Hn =:= "data") orelse (Hn =:= "type")) of
                        true ->
                            Hdr = xal_parse_type_header(al_car(al_cdr(F))),
                            case (not (Hdr =:= nil orelse Hdr =:= [])) of
                                true ->
                                    xal_mod_collect_body_tnames(
                                        al_cdr(Body),
                                        al_put(Tmap, al_at(Hdr, 0), xal_tmap_entry_from_params(al_at(Hdr, 1)))
                                    );
                                false -> xal_mod_collect_body_tnames(al_cdr(Body), Tmap)
                            end;
                        false -> xal_mod_collect_body_tnames(al_cdr(Body), Tmap)
                    end;
                false -> xal_mod_collect_body_tnames(al_cdr(Body), Tmap)
            end
    end.

%% Extracts the field name symbol from either a bare field or typed `(field type)` specifier.
xal_mod_field_name_sym(Spec) ->
    case (is_list(Spec) andalso Spec =/= []) of
        true -> al_car(Spec);
        false -> Spec
    end.

%% Registers a module struct's generated getter (`S-f`) and updater (`S-with-f`) names in the module defmap.
xal_mod_add_struct_defs(Nstr, Fields, Defmap) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> al_cons(true, Defmap);
        false ->
            xal_let_ok(
                (fnm(xal_mod_check_no_slash_sym(xal_mod_field_name_sym(al_car(Fields)), ("field of struct " ++ Nstr))))(),
                begin
                    D1 = al_put(Defmap, (Nstr ++ "-" ++ fnm), true),
                    D2 = al_put(D1, (Nstr ++ "-with-" ++ fnm), true),
                    xal_mod_add_struct_defs(Nstr, al_cdr(Fields), D2)
                end
            )
    end.

%% Registers a module ADT variant's generated field accessor names (`V-f`) in the module defmap.
xal_mod_add_data_var_defs(Vn, Fspecs, Defmap) ->
    case (Fspecs =:= nil orelse Fspecs =:= []) of
        true -> al_cons(true, Defmap);
        false ->
            xal_let_ok(
                (fr(xal_mod_check_no_slash_sym(xal_mod_field_name_sym(al_car(Fspecs)), ("field of variant " ++ Vn))))(),
                xal_mod_add_data_var_defs(Vn, al_cdr(Fspecs), al_put(Defmap, (Vn ++ "-" ++ fr), true))
            )
    end.

%% Registers all variant constructors, predicates, field getters, and nullary/ctor tags for a module `data` form.
xal_mod_add_data_vars(Tname, Vars, Defmap, Adtset, Mname) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> [true | al_cons(Defmap, Adtset)];
        false ->
            V = al_car(Vars),
            Vsym = case is_atom(V) of
                true -> V;
                false -> case (is_list(V) andalso V =/= []) of
                    true -> al_car(V);
                    false -> nil
                end
            end,
            xal_let_ok(
                (vn(xal_mod_check_no_slash_sym(Vsym, ("variant of " ++ Tname))))(),
                begin
                    Fspecs = case is_atom(V) of
                        true -> nil;
                        false -> case al_truthy(xal_proper_list_p(al_cdr(V))) of
                            true -> al_cdr(V);
                            false -> nil
                        end
                    end,
                    D1 = al_put(al_put(Defmap, (vn ++ "-p"), true), vn, true),
                    xal_let_ok(
                        (dr(xal_mod_add_data_var_defs(vn, Fspecs, D1)))(),
                        begin
                            A1 = al_put(Adtset, vn, case (Fspecs =:= nil orelse Fspecs =:= []) of
                            true -> nullary;
                            false -> ctor
                        end),
                            xal_mod_add_data_vars(Tname, al_cdr(Vars), dr, A1, Mname)
                        end
                    )
                end
            )
    end.

%% Validates and collects exported symbol names from an `(export ...)` form inside a module.
xal_mod_add_exports_loop(Syms, Mname, Exps) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> al_cons(true, Exps);
        false ->
            xal_let_ok(
                (sr(xal_mod_check_no_slash_sym(al_car(Syms), ("export in module " ++ Mname))))(),
                xal_mod_add_exports_loop(al_cdr(Syms), Mname, al_cons(sr, Exps))
            )
    end.

%% Registers every member name of a module-scoped trait (bodyless specs, default `def` methods and Wave-T15
%% `(:type Elem)` associated types) in the module defmap, so they qualify to `m/cmp` / `m/elem` and can be exported.
xal_mod_scan_trait_methods(Xs, Mname, Defmap) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, Defmap);
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> al_cons(nil, ("Trait error: malformed trait body in module " ++ Mname));
            false -> case al_truthy(xal_mod_super_kw_p(al_car(Xs))) of
                true -> case (not al_pairp(al_cdr(Xs))) of
                    true -> al_cons(nil, ("Trait error: :super needs a supertrait list in module " ++ Mname));
                    false -> xal_mod_scan_trait_methods(al_cdr(al_cdr(Xs)), Mname, Defmap)
                end;
                false -> case (not (al_pairp(al_car(Xs)) andalso
                    al_truthy(xal_proper_list_p(al_car(Xs))) andalso
                    al_pairp(al_cdr(al_car(Xs))))) of
                    true -> al_cons(nil, ("Trait error: malformed method spec in module " ++ Mname));
                    false -> M = al_car(Xs),
                    H = case is_atom(al_car(M)) of
                        true -> string:lowercase(al_str(al_car(M)));
                        false -> ""
                    end,
                    IsDef = ((H =:= "def") orelse (H =:= "defun")),
                    Nm = case (al_truthy(IsDef) orelse (H =:= ":type")) of
                        true -> al_car(al_cdr(M));
                        false -> al_car(M)
                    end,
                    xal_let_ok(
                        (hr(
                            case al_truthy(IsDef) of
                                true -> xal_parse_defun_header_checked(Nm);
                                false -> al_cons(true, al_vec([Nm, nil]))
                            end
                        ))(nr(
                            xal_mod_check_no_slash_sym(
                                case al_truthy(IsDef) of
                                    true -> al_at(hr, 0);
                                    false -> Nm
                                end,
                                ("trait method in module " ++ Mname)
                            )
                        )),
                        xal_mod_scan_trait_methods(al_cdr(Xs), Mname, al_put(Defmap, nr, true))
                    )
                end
            end
        end
    end.

%% Returns (cons t (vec (reverse exps) defmap typmap adtset (reverse imps))) or (cons nil err)
xal_mod_scan_body(Body, Mname, BodyTmap, Exps, Defmap, Typmap, Adtset, Imps) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> al_cons(true, al_vec([lists:reverse(Exps), Defmap, Typmap, Adtset, lists:reverse(Imps)]));
        false ->
            F = al_car(Body),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F)))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "module") of
                        true -> al_cons(nil, "Module error: nested modules are not allowed");
                        false -> case (Hn =:= "import") of
                            true -> Imps1 = case (al_truthy(xal_proper_list_p(F)) andalso
                                al_pairp(al_cdr(F)) andalso
                                is_atom(al_car(al_cdr(F))) andalso
                                (not al_null(al_car(al_cdr(F)))) andalso
                                (not (al_car(al_cdr(F)) =:= true))) of
                                true -> al_cons(string:lowercase(al_str(al_car(al_cdr(F)))), Imps);
                                false -> Imps
                            end,
                            xal_mod_scan_body(al_cdr(Body), Mname, BodyTmap, Exps, Defmap, Typmap, Adtset, Imps1);
                            false -> case (Hn =:= "export") of
                                true -> case (not al_truthy(xal_proper_list_p(F))) of
                                    true -> al_cons(nil, ("Module error: invalid export form in module " ++ Mname));
                                    false ->
                                        xal_let_ok(
                                            (er(xal_mod_add_exports_loop(al_cdr(F), Mname, Exps)))(),
                                            xal_mod_scan_body(al_cdr(Body), Mname, BodyTmap, er, Defmap, Typmap, Adtset, Imps)
                                        )
                                end;
                                false -> case ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) of
                                    true -> case (not (al_truthy(xal_proper_list_p(F)) andalso (xal_proper_list_len(F) >= 2))) of
                                        true -> al_cons(nil, ("Module error: malformed " ++ Hn ++ " in module " ++ Mname));
                                        false -> case (al_truthy(xal_mod_where_def_p(F)) orelse al_truthy(xal_mod_constrained_def_p(F))) of
                                            true -> xal_let_ok(
                                                (nr(xal_mod_check_no_slash_sym(al_car(al_car(al_cdr(F))), (Hn ++ " in module " ++ Mname))))(),
                                                xal_mod_scan_body(
                                                    al_cdr(Body),
                                                    Mname,
                                                    BodyTmap,
                                                    Exps,
                                                    al_put(Defmap, nr, true),
                                                    Typmap,
                                                    Adtset,
                                                    Imps
                                                )
                                            );
                                            false -> xal_let_ok(
                                                (hr(xal_parse_defun_header_checked(al_car(al_cdr(F)))))(nr(xal_mod_check_no_slash_sym(al_at(hr, 0), (Hn ++ " in module " ++ Mname)))),
                                                xal_mod_scan_body(
                                                    al_cdr(Body),
                                                    Mname,
                                                    BodyTmap,
                                                    Exps,
                                                    al_put(Defmap, nr, true),
                                                    Typmap,
                                                    Adtset,
                                                    Imps
                                                )
                                            )
                                        end
                                    end;
                                    false -> case (Hn =:= "defvar") of
                                        true -> case (not (al_truthy(xal_proper_list_p(F)) andalso (xal_proper_list_len(F) >= 2))) of
                                            true -> al_cons(nil, ("Module error: malformed " ++ Hn ++ " in module " ++ Mname));
                                            false ->
                                                xal_let_ok(
                                                    (nr(xal_mod_check_no_slash_sym(al_car(al_cdr(F)), (Hn ++ " in module " ++ Mname))))(),
                                                    xal_mod_scan_body(
                                                        al_cdr(Body),
                                                        Mname,
                                                        BodyTmap,
                                                        Exps,
                                                        al_put(Defmap, nr, true),
                                                        Typmap,
                                                        Adtset,
                                                        Imps
                                                    )
                                                )
                                        end;
                                        false -> case (Hn =:= "type") of
                                            true -> case (not (al_truthy(xal_proper_list_p(F)) andalso (xal_proper_list_len(F) =:= 3))) of
                                                true -> al_cons(nil, ("Type error: malformed type alias in module " ++ Mname));
                                                false ->
                                                    xal_let_ok(
                                                        (hr(xal_parse_type_alias_header_checked(al_car(al_cdr(F)))))(aname(xal_mod_check_no_slash_sym(al_at(hr, 0), ("type alias in module " ++ Mname)))),
                                                        xal_mod_scan_body(
                                                            al_cdr(Body),
                                                            Mname,
                                                            BodyTmap,
                                                            Exps,
                                                            al_put(Defmap, aname, true),
                                                            al_put(Typmap, aname, xal_tmap_entry_from_params(al_at(hr, 1))),
                                                            Adtset,
                                                            Imps
                                                        )
                                                    )
                                            end;
                                            false -> case ((Hn =:= "law") orelse (Hn =:= "bidi-law") orelse (Hn =:= "verify-theorem")) of
                                                true -> case (al_truthy(xal_proper_list_p(F)) andalso (xal_proper_list_len(F) >= 5)) of
                                                    true ->
                                                        xal_let_ok(
                                                            (nr(xal_mod_check_no_slash_sym(al_car(al_cdr(F)), (Hn ++ " in module " ++ Mname))))(),
                                                            xal_mod_scan_body(al_cdr(Body), Mname, BodyTmap, Exps, Defmap, Typmap, Adtset, Imps)
                                                        );
                                                    false -> xal_mod_scan_body(al_cdr(Body), Mname, BodyTmap, Exps, Defmap, Typmap, Adtset, Imps)
                                                end;
                                                false -> case (Hn =:= "trait") of
                                                    true -> case (not (al_truthy(xal_proper_list_p(F)) andalso
                                                        (xal_proper_list_len(F) >= 3) andalso
                                                        al_pairp(al_car(al_cdr(F))) andalso
                                                        al_truthy(xal_proper_list_p(al_car(al_cdr(F)))))) of
                                                        true -> al_cons(nil, ("Trait error: malformed trait in module " ++ Mname));
                                                        false ->
                                                            xal_let_ok(
                                                                (tn(xal_mod_check_no_slash_sym(al_car(al_car(al_cdr(F))), ("trait in module " ++ Mname))))(dr(xal_mod_scan_trait_methods(al_cdr(al_cdr(F)), Mname, al_put(Defmap, tn, true)))),
                                                                xal_mod_scan_body(
                                                                    al_cdr(Body),
                                                                    Mname,
                                                                    BodyTmap,
                                                                    Exps,
                                                                    dr,
                                                                    xal_mod_assoc_typmap(al_cdr(al_cdr(F)), xal_proper_list_len(al_cdr(al_car(al_cdr(F)))), Typmap),
                                                                    Adtset,
                                                                    Imps
                                                                )
                                                            )
                                                    end;
                                                    false -> case (Hn =:= "impl") of
                                                        true -> xal_mod_scan_body(al_cdr(Body), Mname, BodyTmap, Exps, Defmap, Typmap, Adtset, Imps);
                                                        false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
                                                            true -> case (not (al_truthy(xal_proper_list_p(F)) andalso al_pairp(al_cdr(F)))) of
                                                                true -> al_cons(nil, ("Module error: invalid struct in module " ++ Mname));
                                                                false ->
                                                                    Hdr = xal_parse_type_header(al_car(al_cdr(F))),
                                                                    case (Hdr =:= nil orelse Hdr =:= []) of
                                                                        true -> al_cons(nil, ("Module error: invalid struct header in module " ++ Mname));
                                                                        false ->
                                                                            xal_let_ok(
                                                                                (sname(xal_mod_check_no_slash_sym(al_at(Hdr, 0), ("struct in module " ++ Mname))))(),
                                                                                begin
                                                                                    Tparams = al_at(Hdr, 2),
                                                                                    Fields = xal_defstruct_raw_fields_with(al_cdr(al_cdr(F)), BodyTmap, Tparams),
                                                                                    Pres = xal_parse_param_list(Fields),
                                                                                    case (al_null(al_car(Pres)) orelse (not al_null(al_at(al_cdr(Pres), 3)))) of
                                                                                        true -> al_cons(nil, ("Module error: invalid struct fields in " ++ sname));
                                                                                        false ->
                                                                                            D0 = al_put(al_put(al_put(Defmap, (sname ++ "-p"), true), ("make-" ++ sname), true), sname, true),
                                                                                            xal_let_ok(
                                                                                                (dr(xal_mod_add_struct_defs(sname, Fields, D0)))(),
                                                                                                xal_mod_scan_body(
                                                                                                    al_cdr(Body),
                                                                                                    Mname,
                                                                                                    BodyTmap,
                                                                                                    Exps,
                                                                                                    dr,
                                                                                                    al_put(Typmap, sname, xal_tmap_entry_from_params(al_at(Hdr, 1))),
                                                                                                    Adtset,
                                                                                                    Imps
                                                                                                )
                                                                                            )
                                                                                    end
                                                                                end
                                                                            )
                                                                    end
                                                            end;
                                                            false -> case (Hn =:= "data") of
                                                                true -> case (not (al_truthy(xal_proper_list_p(F)) andalso al_pairp(al_cdr(F)))) of
                                                                    true -> al_cons(nil, ("Module error: invalid data type in module " ++ Mname));
                                                                    false ->
                                                                        Hdr_1 = xal_parse_type_header(al_car(al_cdr(F))),
                                                                        case (Hdr_1 =:= nil orelse Hdr_1 =:= []) of
                                                                            true -> al_cons(nil, ("Module error: invalid data header in module " ++ Mname));
                                                                            false ->
                                                                                xal_let_ok(
                                                                                    (tname(xal_mod_check_no_slash_sym(al_at(Hdr_1, 0), ("data type in module " ++ Mname))))(),
                                                                                    begin
                                                                                        D0_1 = al_put(al_put(Defmap, (tname ++ "-p"), true), tname, true),
                                                                                        xal_let_ok(
                                                                                            (vr(xal_mod_add_data_vars(tname, al_cdr(al_cdr(F)), D0_1, Adtset, Mname)))(),
                                                                                            xal_mod_scan_body(
                                                                                                al_cdr(Body),
                                                                                                Mname,
                                                                                                BodyTmap,
                                                                                                Exps,
                                                                                                al_car(vr),
                                                                                                al_put(Typmap, tname, xal_tmap_entry_from_params(al_at(Hdr_1, 1))),
                                                                                                al_cdr(vr),
                                                                                                Imps
                                                                                            )
                                                                                        )
                                                                                    end
                                                                                )
                                                                        end
                                                                end;
                                                                false -> xal_mod_scan_body(al_cdr(Body), Mname, BodyTmap, Exps, Defmap, Typmap, Adtset, Imps)
                                                            end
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
                false -> xal_mod_scan_body(al_cdr(Body), Mname, BodyTmap, Exps, Defmap, Typmap, Adtset, Imps)
            end
    end.

%% Collects each module-scoped trait's method names, so exporting the trait exports its methods too (a trait
%% is useless to an importer without them, and the compiler exports them with it).
xal_mod_trait_methods_map(Body, Acc) ->
    case (not (is_list(Body) andalso Body =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Body),
            case ((is_list(F) andalso F =/= []) andalso
                al_truthy(xal_proper_list_p(F)) andalso
                is_atom(al_car(F)) andalso
                (not al_null(al_car(F))) andalso
                (string:lowercase(al_str(al_car(F))) =:= "trait") andalso
                al_pairp(al_cdr(F)) andalso
                al_pairp(al_car(al_cdr(F))) andalso
                is_atom(al_car(al_car(al_cdr(F))))) of
                true ->
                    xal_mod_trait_methods_map(
                        al_cdr(Body),
                        al_put(Acc, string:lowercase(al_str(al_car(al_car(al_cdr(F))))), xal_mod_trait_method_names(al_cdr(al_cdr(F)), nil))
                    );
                false -> xal_mod_trait_methods_map(al_cdr(Body), Acc)
            end
    end.

%% Member names declared by one trait body: bodyless specs, default `def` methods and, as in the compiler's
%% module pass, associated types, so exporting a trait exports its `m/Elem` with it.
xal_mod_trait_method_names(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xal_mod_super_kw_p(al_car(Xs))) of
            true -> case al_pairp(al_cdr(Xs)) of
                true -> xal_mod_trait_method_names(al_cdr(al_cdr(Xs)), Acc);
                false -> lists:reverse(Acc)
            end;
            false -> case (al_pairp(al_car(Xs)) andalso
                al_truthy(xal_proper_list_p(al_car(Xs))) andalso
                al_pairp(al_cdr(al_car(Xs))) andalso
                is_atom(al_car(al_car(Xs))) andalso
                (not al_null(al_car(al_car(Xs))))) of
                true -> M = al_car(Xs),
                H = string:lowercase(al_str(al_car(M))),
                Nm = case ((H =:= "def") orelse (H =:= "defun")) of
                    true -> case al_pairp(al_car(al_cdr(M))) of
                        true -> al_car(al_car(al_cdr(M)));
                        false -> al_car(al_cdr(M))
                    end;
                    false -> case (H =:= ":type") of
                        true -> al_car(al_cdr(M));
                        false -> al_car(M)
                    end
                end,
                xal_mod_trait_method_names(
                    al_cdr(Xs),
                    case (is_atom(Nm) andalso (not (Nm =:= nil orelse Nm =:= []))) of
                        true -> al_cons(string:lowercase(al_str(Nm)), Acc);
                        false -> Acc
                    end
                );
                false -> xal_mod_trait_method_names(al_cdr(Xs), Acc)
            end
        end
    end.

%% Adds the method names of every exported trait to a module's export map.
xal_mod_add_trait_exports(Keys, Tmeths, Exps) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Exps;
        false ->
            xal_mod_add_trait_exports(
                al_cdr(Keys),
                Tmeths,
                case maps:is_key(al_car(Keys), Tmeths) of
                    true -> xal_mod_str_list_to_map(maps:get(al_car(Keys), Tmeths, nil), Exps);
                    false -> Exps
                end
            )
    end.

%% Verifies that every symbol listed in a module's `(export ...)` clauses is actually defined in that module.
xal_mod_verify_exports(Exps, Defmap, Mname, Acc) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> al_cons(true, Acc);
        false ->
            E = al_car(Exps),
            case (not maps:is_key(E, Defmap)) of
                true -> al_cons(nil, ("Module error: exported symbol " ++ E ++ " is not defined in module " ++ Mname));
                false -> xal_mod_verify_exports(al_cdr(Exps), Defmap, Mname, al_put(Acc, E, true))
            end
    end.

%% Module record in modmap: (vec expmap defmap typmap adtset imps)
xal_mod_collect_loop(Forms, TopSymTmap, Modmap, ModOrder, Topdefs, Toptypes, Topadt) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(true, al_vec([Modmap, lists:reverse(ModOrder), Topdefs, Toptypes, Topadt]));
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F)))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "module") of
                        true -> case ((not al_truthy(xal_proper_list_p(F))) orelse
                            (not al_pairp(al_cdr(F))) orelse
                            (not is_atom(al_car(al_cdr(F)))) orelse
                            al_null(al_car(al_cdr(F))) orelse
                            (al_car(al_cdr(F)) =:= true)) of
                            true -> al_cons(nil, "Module error: expected (module name ...)");
                            false ->
                                Mname = string:lowercase(al_str(al_car(al_cdr(F)))),
                                case (not al_truthy(xal_mod_valid_name_p(Mname))) of
                                    true -> al_cons(nil, ("Module error: invalid module name " ++ al_str(al_car(al_cdr(F)))));
                                    false -> case maps:is_key(Mname, Modmap) of
                                        true -> al_cons(nil, ("Module error: duplicate module " ++ Mname));
                                        false -> Body = al_cdr(al_cdr(F)),
                                        BodyTmap = xal_mod_collect_body_tnames(Body, TopSymTmap),
                                        xal_let_ok(
                                            (sc(xal_mod_scan_body(Body, Mname, BodyTmap, nil, #{}, #{}, #{}, nil)))(),
                                            begin
                                                Exps = al_at(sc, 0),
                                                Defmap = al_at(sc, 1),
                                                Typmap = al_at(sc, 2),
                                                Adtset = al_at(sc, 3),
                                                Imps = al_at(sc, 4),
                                                xal_let_ok(
                                                    (vr0(xal_mod_verify_exports(Exps, Defmap, Mname, #{})))(),
                                                    begin
                                                        Tmeths = xal_mod_trait_methods_map(Body, #{}),
                                                        Vr = xal_mod_add_trait_exports(maps:keys(vr0), Tmeths, vr0),
                                                        Mrec = al_vec([Vr, Defmap, Typmap, Adtset, Imps]),
                                                        xal_mod_collect_loop(
                                                            al_cdr(Forms),
                                                            TopSymTmap,
                                                            al_put(Modmap, Mname, Mrec),
                                                            al_cons(Mname, ModOrder),
                                                            Topdefs,
                                                            Toptypes,
                                                            Topadt
                                                        )
                                                    end
                                                )
                                            end
                                        )
                                    end
                                end
                        end;
                        false -> case ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) of
                            true -> case (not (al_truthy(xal_proper_list_p(F)) andalso (xal_proper_list_len(F) >= 2))) of
                                true -> xal_mod_collect_loop(al_cdr(Forms), TopSymTmap, Modmap, ModOrder, Topdefs, Toptypes, Topadt);
                                false -> case (al_truthy(xal_mod_where_def_p(F)) orelse al_truthy(xal_mod_constrained_def_p(F))) of
                                    true -> xal_let_ok(
                                        (nr(xal_mod_check_no_slash_sym(al_car(al_car(al_cdr(F))), Hn)))(),
                                        xal_mod_collect_loop(
                                            al_cdr(Forms),
                                            TopSymTmap,
                                            Modmap,
                                            ModOrder,
                                            al_put(Topdefs, nr, true),
                                            Toptypes,
                                            Topadt
                                        )
                                    );
                                    false -> xal_let_ok(
                                        (hr(xal_parse_defun_header_checked(al_car(al_cdr(F)))))(nr(xal_mod_check_no_slash_sym(al_at(hr, 0), Hn))),
                                        xal_mod_collect_loop(
                                            al_cdr(Forms),
                                            TopSymTmap,
                                            Modmap,
                                            ModOrder,
                                            al_put(Topdefs, nr, true),
                                            Toptypes,
                                            Topadt
                                        )
                                    )
                                end
                            end;
                            false -> case (Hn =:= "defvar") of
                                true -> case (not (al_truthy(xal_proper_list_p(F)) andalso (xal_proper_list_len(F) >= 2))) of
                                    true -> xal_mod_collect_loop(al_cdr(Forms), TopSymTmap, Modmap, ModOrder, Topdefs, Toptypes, Topadt);
                                    false ->
                                        xal_let_ok(
                                            (nr(xal_mod_check_no_slash_sym(al_car(al_cdr(F)), Hn)))(),
                                            xal_mod_collect_loop(
                                                al_cdr(Forms),
                                                TopSymTmap,
                                                Modmap,
                                                ModOrder,
                                                al_put(Topdefs, nr, true),
                                                Toptypes,
                                                Topadt
                                            )
                                        )
                                end;
                                false -> case (Hn =:= "type") of
                                    true -> case (not (al_truthy(xal_proper_list_p(F)) andalso (xal_proper_list_len(F) =:= 3))) of
                                        true -> al_cons(nil, "Type error: malformed type alias");
                                        false ->
                                            xal_let_ok(
                                                (hr(xal_parse_type_alias_header_checked(al_car(al_cdr(F)))))(aname(xal_mod_check_no_slash_sym(al_at(hr, 0), "type alias"))),
                                                xal_mod_collect_loop(
                                                    al_cdr(Forms),
                                                    TopSymTmap,
                                                    Modmap,
                                                    ModOrder,
                                                    Topdefs,
                                                    al_put(Toptypes, aname, xal_tmap_entry_from_params(al_at(hr, 1))),
                                                    Topadt
                                                )
                                            )
                                    end;
                                    false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
                                        true -> case (not (al_truthy(xal_proper_list_p(F)) andalso al_pairp(al_cdr(F)))) of
                                            true -> xal_mod_collect_loop(al_cdr(Forms), TopSymTmap, Modmap, ModOrder, Topdefs, Toptypes, Topadt);
                                            false ->
                                                Hdr = xal_parse_type_header(al_car(al_cdr(F))),
                                                case (Hdr =:= nil orelse Hdr =:= []) of
                                                    true -> xal_mod_collect_loop(al_cdr(Forms), TopSymTmap, Modmap, ModOrder, Topdefs, Toptypes, Topadt);
                                                    false ->
                                                        xal_let_ok(
                                                            (sr(xal_mod_check_no_slash_sym(al_at(Hdr, 0), "struct")))(),
                                                            xal_mod_collect_loop(
                                                                al_cdr(Forms),
                                                                TopSymTmap,
                                                                Modmap,
                                                                ModOrder,
                                                                Topdefs,
                                                                al_put(Toptypes, sr, xal_tmap_entry_from_params(al_at(Hdr, 1))),
                                                                Topadt
                                                            )
                                                        )
                                                end
                                        end;
                                        false -> case (Hn =:= "data") of
                                            true -> case (not (al_truthy(xal_proper_list_p(F)) andalso al_pairp(al_cdr(F)))) of
                                                true -> xal_mod_collect_loop(al_cdr(Forms), TopSymTmap, Modmap, ModOrder, Topdefs, Toptypes, Topadt);
                                                false ->
                                                    Hdr_1 = xal_parse_type_header(al_car(al_cdr(F))),
                                                    case (Hdr_1 =:= nil orelse Hdr_1 =:= []) of
                                                        true -> xal_mod_collect_loop(al_cdr(Forms), TopSymTmap, Modmap, ModOrder, Topdefs, Toptypes, Topadt);
                                                        false ->
                                                            xal_let_ok(
                                                                (tr(xal_mod_check_no_slash_sym(al_at(Hdr_1, 0), "data")))(vr(xal_mod_add_data_vars(tr, al_cdr(al_cdr(F)), Topdefs, Topadt, ""))),
                                                                xal_mod_collect_loop(
                                                                    al_cdr(Forms),
                                                                    TopSymTmap,
                                                                    Modmap,
                                                                    ModOrder,
                                                                    al_car(vr),
                                                                    al_put(Toptypes, tr, xal_tmap_entry_from_params(al_at(Hdr_1, 1))),
                                                                    al_cdr(vr)
                                                                )
                                                            )
                                                    end
                                            end;
                                            false -> xal_mod_collect_loop(al_cdr(Forms), TopSymTmap, Modmap, ModOrder, Topdefs, Toptypes, Topadt)
                                        end
                                    end
                                end
                            end
                        end
                    end;
                false -> xal_mod_collect_loop(al_cdr(Forms), TopSymTmap, Modmap, ModOrder, Topdefs, Toptypes, Topadt)
            end
    end.

%% Formats a circular module import path (`a -> b -> a`) from the DFS active stack for error reporting.
xal_mod_fmt_cycle_loop(Active, Target, Acc) ->
    case (Active =:= nil orelse Active =:= []) of
        true -> xal_join(al_cons(Target, Acc), " -> ");
        false ->
            M = al_car(Active),
            case (M =:= Target) of
                true -> xal_join(al_cons(M, Acc), " -> ");
                false -> xal_mod_fmt_cycle_loop(al_cdr(Active), Target, al_cons(M, Acc))
            end
    end.

%% Pushes known imported module names onto the cycle-detection DFS stack.
xal_mod_push_cycle_deps(Imps, Modmap, Stk) ->
    case (Imps =:= nil orelse Imps =:= []) of
        true -> Stk;
        false ->
            Imp = al_car(Imps),
            case maps:is_key(Imp, Modmap) of
                true -> xal_mod_push_cycle_deps(al_cdr(Imps), Modmap, al_cons(al_cons(visit, Imp), Stk));
                false -> xal_mod_push_cycle_deps(al_cdr(Imps), Modmap, Stk)
            end
    end.

%% Tail-recursive 3-color DFS over module imports that fails closed on circular module dependencies.
xal_mod_cycle_dfs_loop(Stk, Visiting, Active, Visited, Modmap) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> [true];
        false ->
            Fr = al_car(Stk),
            Rem = al_cdr(Stk),
            Tag = al_car(Fr),
            Mname = al_cdr(Fr),
            case (Tag =:= finish) of
                true -> xal_mod_cycle_dfs_loop(
                    Rem,
                    maps:remove(Mname, Visiting),
                    al_cdr(Active),
                    al_put(Visited, Mname, true),
                    Modmap
                );
                false -> case maps:is_key(Mname, Visited) of
                    true -> xal_mod_cycle_dfs_loop(Rem, Visiting, Active, Visited, Modmap);
                    false -> case maps:is_key(Mname, Visiting) of
                        true -> al_cons(nil, ("Module error: circular import detected: " ++ xal_mod_fmt_cycle_loop(Active, Mname, [Mname])));
                        false -> Imps = al_at(maps:get(Mname, Modmap, nil), 4),
                        St1 = al_cons(al_cons(finish, Mname), Rem),
                        St2 = xal_mod_push_cycle_deps(lists:reverse(Imps), Modmap, St1),
                        xal_mod_cycle_dfs_loop(St2, al_put(Visiting, Mname, true), al_cons(Mname, Active), Visited, Modmap)
                    end
                end
            end
    end.

%% Builds the initial DFS worklist of `(visit . mod-name)` frames in module declaration order.
xal_mod_init_cycle_stk(ModOrder, Acc) ->
    case (ModOrder =:= nil orelse ModOrder =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_mod_init_cycle_stk(al_cdr(ModOrder), al_cons(al_cons(visit, al_car(ModOrder)), Acc))
    end.

%% Checks the entire module dependency graph for circular imports before flattening.
xal_mod_check_cycles(ModOrder, Modmap) ->
    xal_mod_cycle_dfs_loop(xal_mod_init_cycle_stk(ModOrder, nil), #{}, nil, #{}, Modmap).

%% Validates every symbol in an `(import mod :only (...))` list against the target module's export map.
xal_mod_parse_only_list(Syms, Tname, Expmap, Onlyset) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> al_cons(true, Onlyset);
        false ->
            xal_let_ok(
                (s(xal_mod_check_no_slash_sym(al_car(Syms), (":only import of " ++ Tname))))(),
                case (not maps:is_key(s, Expmap)) of
                    true -> al_cons(nil, ("Module error: symbol " ++ s ++ " is not exported by module " ++ Tname));
                    false -> xal_mod_parse_only_list(al_cdr(Syms), Tname, Expmap, al_put(Onlyset, s, true))
                end
            )
    end.

%% Parses `:as` alias and `:only` filter options on an `(import ...)` declaration, rejecting duplicates/unknowns.
xal_mod_parse_imp_opts(Opts, Tname, Expmap, Alias, Onlyset, Hasonly) ->
    case (Opts =:= nil orelse Opts =:= []) of
        true -> al_cons(true, al_vec([Alias, Onlyset, Hasonly]));
        false ->
            Kw = al_car(Opts),
            case (not is_atom(Kw)) of
                true -> al_cons(nil, ("Module error: invalid import option in import of " ++ Tname));
                false ->
                    Ks = string:lowercase(al_str(Kw)),
                    case (Ks =:= ":as") of
                        true -> case (not (Alias =:= nil orelse Alias =:= [])) of
                            true -> al_cons(nil, ("Module error: duplicate :as option in import of " ++ Tname));
                            false -> case ((not al_pairp(al_cdr(Opts))) orelse
                                (not is_atom(al_car(al_cdr(Opts)))) orelse
                                al_null(al_car(al_cdr(Opts))) orelse
                                (al_car(al_cdr(Opts)) =:= true)) of
                                true -> al_cons(nil, ("Module error: invalid :as option in import of " ++ Tname));
                                false -> Al = string:lowercase(al_str(al_car(al_cdr(Opts)))),
                                case (not al_truthy(xal_mod_valid_seg_p(Al))) of
                                    true -> al_cons(nil, ("Module error: invalid import alias " ++ al_str(al_car(al_cdr(Opts)))));
                                    false -> xal_mod_parse_imp_opts(al_cdr(al_cdr(Opts)), Tname, Expmap, Al, Onlyset, Hasonly)
                                end
                            end
                        end;
                        false -> case (Ks =:= ":only") of
                            true -> case (al_truthy(Hasonly) orelse
                                (not al_pairp(al_cdr(Opts))) orelse
                                (not al_truthy(xal_proper_list_p(al_car(al_cdr(Opts)))))) of
                                true -> al_cons(nil, ("Module error: invalid :only option in import of " ++ Tname));
                                false ->
                                    xal_let_ok(
                                        (xal_mod_parse_only_list(al_car(al_cdr(Opts)), Tname, Expmap, #{}))(),
                                        xal_mod_parse_imp_opts(al_cdr(al_cdr(Opts)), Tname, Expmap, Alias, 'or', true)
                                    )
                            end;
                            false -> al_cons(nil, ("Module error: unknown import option " ++ Ks))
                        end
                    end
            end
    end.

%% Binds unqualified imported names in scope while rejecting conflicts with local defs or other imports.
xal_mod_bind_unqual_keys(Keys, Tname, Curmod, Localdefs, Unqual) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> al_cons(true, Unqual);
        false ->
            K = al_car(Keys),
            case ((not (Curmod =:= nil orelse Curmod =:= [])) andalso maps:is_key(K, Localdefs)) of
                true -> al_cons(nil, ("Module error: ambiguous import of " ++ K ++ " conflicts with local definition in " ++ Curmod));
                false ->
                    Prev = maps:get(K, Unqual, nil),
                    Nq = (Tname ++ "/" ++ K),
                    case ((not (Prev =:= nil orelse Prev =:= [])) andalso (not (al_cdr(Prev) =:= Nq))) of
                        true -> al_cons(nil, ("Module error: ambiguous unqualified import of " ++ K ++ " from " ++ al_car(Prev) ++ " and " ++ Tname));
                        false ->
                            xal_mod_bind_unqual_keys(
                                al_cdr(Keys),
                                Tname,
                                Curmod,
                                Localdefs,
                                al_put(Unqual, K, al_cons(Tname, Nq))
                            )
                    end
            end
    end.

%% Validates an `(import ...)` form (self-import, unknown module, alias clash) and updates unqualified/alias maps.
xal_mod_process_import(Impform, Curmod, Localdefs, Unqual, Aliases, Modmap) ->
    case ((not al_truthy(xal_proper_list_p(Impform))) orelse
        (not al_pairp(al_cdr(Impform))) orelse
        (not is_atom(al_car(al_cdr(Impform)))) orelse
        al_null(al_car(al_cdr(Impform))) orelse
        (al_car(al_cdr(Impform)) =:= true)) of
        true -> al_cons(nil, "Module error: invalid import declaration");
        false ->
            Tname = string:lowercase(al_str(al_car(al_cdr(Impform)))),
            case (not al_truthy(xal_mod_valid_name_p(Tname))) of
                true -> al_cons(nil, ("Module error: invalid module name " ++ al_str(al_car(al_cdr(Impform)))));
                false -> case ((not (Curmod =:= nil orelse Curmod =:= [])) andalso (Tname =:= Curmod)) of
                    true -> al_cons(nil, ("Module error: module cannot import itself: " ++ Curmod));
                    false -> case (not maps:is_key(Tname, Modmap)) of
                        true -> al_cons(nil, ("Module error: unknown module " ++ Tname));
                        false -> Mrec = maps:get(Tname, Modmap, nil),
                        Expmap = al_at(Mrec, 0),
                        xal_let_ok(
                            (op(xal_mod_parse_imp_opts(al_cdr(al_cdr(Impform)), Tname, Expmap, nil, #{}, nil)))(),
                            begin
                                Alias = al_at(op, 0),
                                Onlyset = al_at(op, 1),
                                Hasonly = al_at(op, 2),
                                Allowed = case al_truthy(Hasonly) of
                                    true -> Onlyset;
                                    false -> Expmap
                                end,
                                Qallowed = case (Alias =:= nil orelse Alias =:= []) of
                                    true -> Expmap;
                                    false -> Allowed
                                end,
                                Apfx = case (Alias =:= nil orelse Alias =:= []) of
                                    true -> Tname;
                                    false -> Alias
                                end,
                                Aprev = maps:get(Apfx, Aliases, nil),
                                case ((not (Aprev =:= nil orelse Aprev =:= [])) andalso (not (al_at(Aprev, 0) =:= Tname))) of
                                    true -> al_cons(nil, ("Module error: duplicate import alias " ++ Apfx));
                                    false ->
                                        Naliases = al_put(Aliases, Apfx, al_vec([Tname, Qallowed, Expmap])),
                                        case (Alias =:= nil orelse Alias =:= []) of
                                            true ->
                                                xal_let_ok(
                                                    (ur(xal_mod_bind_unqual_keys(maps:keys(Allowed), Tname, Curmod, Localdefs, Unqual)))(),
                                                    [true | al_cons(ur, Naliases)]
                                                );
                                            false -> [true | al_cons(Unqual, Naliases)]
                                        end
                                end
                            end
                        )
                    end
                end
            end
    end.

%% env = (vec curmod defmap typmap adtset unqual aliases modmap tpset toptypes)
%% Returns the generic arity of an exported type in a target module, or nil if absent or unexported.
xal_mod_type_arity_in_mod(Tmod, Nm, Modmap) ->
    case (not maps:is_key(Tmod, Modmap)) of
        true -> nil;
        false ->
            Mrec = maps:get(Tmod, Modmap, nil),
            Expmap = al_at(Mrec, 0),
            Typmap = al_at(Mrec, 2),
            case (maps:is_key(Nm, Expmap) andalso maps:is_key(Nm, Typmap)) of
                true -> maps:get(Nm, Typmap, nil);
                false -> nil
            end
    end.

%% Tests whether a name is an exported `struct` or `data` type of a given module.
xal_mod_is_exported_type_p(Tmod, Nm, Modmap) ->
    (not al_null(xal_mod_type_arity_in_mod(Tmod, Nm, Modmap))).

%% Tests whether a symbol name is recorded as a nullary ADT constructor in an `adtset` map.
xal_mod_is_nullary_adt_p(Nm, Adtset) ->
    ((not (Adtset =:= nil orelse Adtset =:= [])) andalso
        maps:is_key(Nm, Adtset) andalso
        (maps:get(Nm, Adtset, nil) =:= nullary)).

%% Checks whether an unqualified match-pattern symbol resolves to a local or imported nullary ADT constructor.
xal_mod_is_adt_ctor_p(Nm, Unqual, Env) ->
    Curmod = al_at(Env, 0),
    Adtset = al_at(Env, 3),
    Modmap = al_at(Env, 6),
    case ((not (Curmod =:= nil orelse Curmod =:= [])) andalso
        al_truthy(xal_mod_is_nullary_adt_p(Nm, Adtset))) of
        true -> true;
        false -> case ((Unqual =:= nil orelse Unqual =:= []) orelse (not maps:is_key(Nm, Unqual))) of
            true -> nil;
            false -> Tmod = al_car(maps:get(Nm, Unqual, nil)),
            case (not maps:is_key(Tmod, Modmap)) of
                true -> nil;
                false ->
                    Mrec = maps:get(Tmod, Modmap, nil),
                    case maps:is_key(Nm, al_at(Mrec, 0)) of
                        true ->
                            xal_mod_is_nullary_adt_p(Nm, al_at(Mrec, 3));
                        false -> nil
                    end
            end
        end
    end.

%% Rewrites a value or type symbol to its canonical `mod/name` form, enforcing export/import visibility rules.
xal_mod_rw_sym(S, Lex, Istype, Env) ->
    case ((not is_atom(S)) orelse (S =:= nil orelse S =:= []) orelse (S =:= true)) of
        true -> al_cons(true, S);
        false ->
            Nm = string:lowercase(al_str(S)),
            case ((Nm =:= "/") orelse (Nm =:= "fx/") orelse (Nm =:= "f64/")) of
                true -> al_cons(true, S);
                false -> case ((not (Lex =:= nil orelse Lex =:= [])) andalso maps:is_key(Nm, Lex)) of
                    true -> al_cons(true, S);
                    false -> Curmod = al_at(Env, 0),
                    Defmap = al_at(Env, 1),
                    Typmap = al_at(Env, 2),
                    Unqual = al_at(Env, 4),
                    Aliases = al_at(Env, 5),
                    Modmap = al_at(Env, 6),
                    Sl = xal_last_slash_loop(Nm, 0, -1),
                    case (Sl >= 0) of
                        true -> Pfx = al_sub(Nm, 0, Sl),
                        Mem = al_sub(Nm, al_wrap((Sl + 1)), al_len(Nm)),
                        case ((al_len(Pfx) =:= 0) orelse (al_len(Mem) =:= 0)) of
                            true -> al_cons(nil, ("Module error: invalid qualified symbol " ++ Nm));
                            false -> case (not maps:is_key(Pfx, Aliases)) of
                                true -> case (not maps:is_key(Pfx, Modmap)) of
                                    true -> al_cons(nil, ("Module error: undefined alias " ++ Pfx ++ " in " ++ Nm));
                                    false ->
                                        Expmap = al_at(maps:get(Pfx, Modmap, nil), 0),
                                        case (not maps:is_key(Mem, Expmap)) of
                                            true -> al_cons(nil, ("Module error: symbol " ++ Mem ++ " is not exported by module " ++ Pfx));
                                            false -> al_cons(nil, ("Module error: module " ++ Pfx ++ " is not imported for " ++ Nm))
                                        end
                                end;
                                false -> Arec = maps:get(Pfx, Aliases, nil),
                                Tm = al_at(Arec, 0),
                                ImpAllowed = al_at(Arec, 1),
                                ExpAllowed = al_at(Arec, 2),
                                case (not maps:is_key(Mem, ExpAllowed)) of
                                    true -> al_cons(nil, ("Module error: symbol " ++ Mem ++ " is not exported by module " ++ Tm));
                                    false -> case (not maps:is_key(Mem, ImpAllowed)) of
                                        true -> al_cons(nil, ("Module error: symbol " ++ Mem ++ " is not imported from module " ++ Tm));
                                        false -> al_cons(true, al_sym((Tm ++ "/" ++ Mem)))
                                    end
                                end
                            end
                        end;
                        false -> case al_truthy(Istype) of
                            true -> case ((not (Curmod =:= nil orelse Curmod =:= [])) andalso
                                (not (Typmap =:= nil orelse Typmap =:= [])) andalso
                                maps:is_key(Nm, Typmap)) of
                                true -> al_cons(true, al_sym((Curmod ++ "/" ++ Nm)));
                                false -> case ((not (Unqual =:= nil orelse Unqual =:= [])) andalso maps:is_key(Nm, Unqual)) of
                                    true -> Uhit = maps:get(Nm, Unqual, nil),
                                    case al_truthy(xal_mod_is_exported_type_p(al_car(Uhit), Nm, Modmap)) of
                                        true -> al_cons(true, al_sym(al_cdr(Uhit)));
                                        false -> al_cons(true, S)
                                    end;
                                    false -> al_cons(true, S)
                                end
                            end;
                            false -> case ((not (Curmod =:= nil orelse Curmod =:= [])) andalso
                                (not (Defmap =:= nil orelse Defmap =:= [])) andalso
                                maps:is_key(Nm, Defmap)) of
                                true -> al_cons(true, al_sym((Curmod ++ "/" ++ Nm)));
                                false -> case ((not (Unqual =:= nil orelse Unqual =:= [])) andalso maps:is_key(Nm, Unqual)) of
                                    true -> al_cons(true, al_sym(al_cdr(maps:get(Nm, Unqual, nil))));
                                    false -> al_cons(true, S)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Adds unqualified imported exported types and their generic arities to the active type-arity map.
xal_mod_collect_typs_unqual(Ks, Unqual, Modmap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            Tmod = al_car(maps:get(K, Unqual, nil)),
            Ar = xal_mod_type_arity_in_mod(Tmod, K, Modmap),
            xal_mod_collect_typs_unqual(
                al_cdr(Ks),
                Unqual,
                Modmap,
                case (Ar =:= nil orelse Ar =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, K, Ar)
                end
            )
    end.

%% Combines top-level types, current-module types, and unqualified imported types into a unified type-arity map.
xal_mod_all_types_env(Env) ->
    Typmap = al_at(Env, 2),
    Unqual = al_at(Env, 4),
    Modmap = al_at(Env, 6),
    Toptypes = al_at(Env, 8),
    Base0 = case (Toptypes =:= nil orelse Toptypes =:= []) of
        true -> #{};
        false -> Toptypes
    end,
    Base1 = case (Typmap =:= nil orelse Typmap =:= []) of
        true -> Base0;
        false -> xal_mod_merge_maps(Base0, maps:keys(Typmap), Typmap)
    end,
    xal_mod_collect_typs_unqual(
        case (Unqual =:= nil orelse Unqual =:= []) of
            true -> nil;
            false -> maps:keys(Unqual)
        end,
        Unqual,
        Modmap,
        Base1
    ).

%% Converts a string-keyed type-arity map into a symbol-keyed map for `xal-defstruct-raw-fields-with`.
xal_mod_to_sym_tmap(Keys, M, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            K = al_car(Keys),
            xal_mod_to_sym_tmap(al_cdr(Keys), M, al_put(Acc, al_sym(K), maps:get(K, M, nil)))
    end.

%% Resolves the generic arity of a local, unqualified-imported, top-level, or alias-qualified type symbol.
xal_mod_type_arity_sym(T0, Env) ->
    case ((not is_atom(T0)) orelse (T0 =:= nil orelse T0 =:= []) orelse (T0 =:= true)) of
        true -> nil;
        false ->
            Nm = string:lowercase(al_str(T0)),
            Sl = xal_last_slash_loop(Nm, 0, -1),
            Modmap = al_at(Env, 6),
            case (Sl >= 0) of
                true ->
                    Pfx = al_sub(Nm, 0, Sl),
                    Mem = al_sub(Nm, al_wrap((Sl + 1)), al_len(Nm)),
                    Aliases = al_at(Env, 5),
                    case ((al_len(Pfx) > 0) andalso
                        (al_len(Mem) > 0) andalso
                        (not (Aliases =:= nil orelse Aliases =:= [])) andalso
                        maps:is_key(Pfx, Aliases)) of
                        true ->
                            Arec = maps:get(Pfx, Aliases, nil),
                            Tm = al_at(Arec, 0),
                            case maps:is_key(Mem, al_at(Arec, 1)) of
                                true -> xal_mod_type_arity_in_mod(Tm, Mem, Modmap);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false ->
                    Tpset = al_at(Env, 7),
                    Typmap = al_at(Env, 2),
                    Unqual = al_at(Env, 4),
                    Toptypes = al_at(Env, 8),
                    case ((not (Tpset =:= nil orelse Tpset =:= [])) andalso maps:is_key(Nm, Tpset)) of
                        true -> 0;
                        false -> case ((not (Typmap =:= nil orelse Typmap =:= [])) andalso maps:is_key(Nm, Typmap)) of
                            true -> maps:get(Nm, Typmap, nil);
                            false -> case ((not (Unqual =:= nil orelse Unqual =:= [])) andalso maps:is_key(Nm, Unqual)) of
                                true -> xal_mod_type_arity_in_mod(al_car(maps:get(Nm, Unqual, nil)), Nm, Modmap);
                                false -> case ((not (Toptypes =:= nil orelse Toptypes =:= [])) andalso maps:is_key(Nm, Toptypes)) of
                                    true -> maps:get(Nm, Toptypes, nil);
                                    false -> nil
                                end
                            end
                        end
                    end
            end
    end.

%% Validates a list of type arguments against the module flattener's visibility environment.
xal_mod_type_expr_list_p(Xs, Env, AllowBang) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            al_truthy(xal_mod_type_expr_p_with(al_car(Xs), Env, AllowBang, true))) of
            true -> xal_mod_type_expr_list_p(al_cdr(Xs), Env, AllowBang);
            false -> nil
        end
    end.

%% Validates union `(or T1 T2 ...)` members in module-flattening visibility: forbids `!unique` and all-nil unions.
xal_mod_or_member_list_p(Xs, Env, HasNonNil) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> HasNonNil;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case al_null(al_car(Xs)) of
                true -> xal_mod_or_member_list_p(al_cdr(Xs), Env, HasNonNil);
                false -> case al_truthy(xal_mod_type_expr_p_with(al_car(Xs), Env, nil, true)) of
                    true -> xal_mod_or_member_list_p(al_cdr(Xs), Env, true);
                    false -> nil
                end
            end
        end
    end.

%% Validates positional type and effect arguments in module-flattening visibility against a declaration's param-kind list.
% local
xal_mod_check_type_app_args_p(Args, Kinds, Env) ->
    case ((Args =:= nil orelse Args =:= []) andalso (Kinds =:= nil orelse Kinds =:= [])) of
        true -> true;
        false -> case ((Args =:= nil orelse Args =:= []) orelse
            (Kinds =:= nil orelse Kinds =:= []) orelse
            (not (is_list(Args) andalso Args =/= [])) orelse
            (not (is_list(Kinds) andalso Kinds =/= []))) of
            true -> nil;
            false -> case (al_car(Kinds) =:= eff) of
                true -> case al_truthy(xal_fn_eff_spec_shape_p(al_car(Args))) of
                    true -> xal_mod_check_type_app_args_p(al_cdr(Args), al_cdr(Kinds), Env);
                    false -> nil
                end;
                false -> case al_truthy(xal_mod_type_expr_p_with(al_car(Args), Env, nil, true)) of
                    true -> xal_mod_check_type_app_args_p(al_cdr(Args), al_cdr(Kinds), Env);
                    false -> nil
                end
            end
        end
    end.

%% Recognizes built-in and module-visible user type expressions while enforcing `!` and type-arg placement rules.
xal_mod_type_expr_p_with(Expr, Env, AllowBang, InArg) ->
    case (Expr =:= nil orelse Expr =:= []) of
        true -> (InArg =:= nil orelse InArg =:= []);
        false -> case is_atom(Expr) of
            true -> case ((Expr =:= true) orelse (Expr =:= '_')) of
                true -> (InArg =:= nil orelse InArg =:= []);
                false -> case al_truthy(xal_sym_bang_p(Expr)) of
                    true -> case al_truthy(AllowBang) of true -> xal_known_type_sym_p(Expr); false -> nil end;
                    false -> Ar = xal_mod_type_arity_sym(Expr, Env),
                    case xal_known_type_sym_p(Expr) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xal_tmap_entry_is_zero_p(Ar)
                    end
                end
            end;
            false -> case ((is_list(Expr) andalso Expr =/= []) andalso
                al_truthy(xal_proper_list_p(Expr)) andalso
                is_atom(al_car(Expr)) andalso
                (not al_null(al_car(Expr))) andalso
                (not al_truthy(xaln_tag_p(Expr, true)))) of
                true -> Hd = al_car(Expr),
                Args = al_cdr(Expr),
                HasBang = xal_sym_bang_p(Hd),
                S = xal_unbang_type_str(Hd),
                N = xal_proper_list_len(Args),
                case al_truthy(HasBang) of
                    true -> case al_truthy(AllowBang) of
                        true ->
                            case (S =:= "vec") of
                                true -> case (N =:= 1) of
                                    true -> xal_mod_type_expr_p_with(al_car(Args), Env, nil, true);
                                    false -> case (N =:= 2) of
                                        true -> case al_truthy(xal_mod_type_expr_p_with(al_car(Args), Env, nil, true)) of
                                            true ->
                                                xal_t21c_len_slot_k_p(al_car(al_cdr(Args)));
                                            false -> nil
                                        end;
                                        false -> nil
                                    end
                                end;
                                false -> case al_truthy(xal_packed_vec_base_p(S)) of
                                    true -> case (N =:= 1) of true -> xal_t21c_len_slot_k_p(al_car(Args)); false -> nil end;
                                    false -> case (S =:= "map") of
                                        true -> case (N =:= 2) of true -> xal_mod_type_expr_list_p(Args, Env, nil); false -> nil end;
                                        false -> nil
                                    end
                                end
                            end;
                        false -> nil
                    end;
                    false -> case (S =:= "vec") of
                        true -> case (N =:= 1) of
                            true -> xal_mod_type_expr_p_with(al_car(Args), Env, nil, true);
                            false -> case (N =:= 2) of
                                true -> case al_truthy(xal_mod_type_expr_p_with(al_car(Args), Env, nil, true)) of
                                    true ->
                                        xal_t21c_len_slot_k_p(al_car(al_cdr(Args)));
                                    false -> nil
                                end;
                                false -> nil
                            end
                        end;
                        false -> case al_truthy(xal_packed_vec_base_p(S)) of
                            true -> case (N =:= 1) of true -> xal_t21c_len_slot_k_p(al_car(Args)); false -> nil end;
                            false -> case ((S =:= "list") orelse
                                (S =:= "pvec") orelse
                                (S =:= "?") orelse
                                (S =:= "future") orelse
                                (S =:= "pid")) of
                                true -> case (N =:= 1) of
                                    true ->
                                        xal_mod_type_expr_p_with(al_car(Args), Env, nil, true);
                                    false -> nil
                                end;
                                false -> case (S =:= "or") of
                                    true -> case (N >= 2) of true -> xal_mod_or_member_list_p(Args, Env, nil); false -> nil end;
                                    false -> case ((S =:= "map") orelse (S =:= "pair")) of
                                        true -> case (N =:= 2) of true -> xal_mod_type_expr_list_p(Args, Env, nil); false -> nil end;
                                        false -> case (S =:= "tuple") of
                                            true -> case (N >= 1) of true -> xal_mod_type_expr_list_p(Args, Env, nil); false -> nil end;
                                            false -> case (S =:= "values") of
                                                true -> case (InArg =:= nil orelse InArg =:= []) of
                                                    true ->
                                                        case (N >= 1) of true -> xal_mod_type_expr_list_p(Args, Env, nil); false -> nil end;
                                                    false -> nil
                                                end;
                                                false -> case (S =:= "struct") of
                                                    true -> case (N =:= 1) of
                                                        true ->
                                                            case is_atom(al_car(Args)) of
                                                                true ->
                                                                    case (not al_null(al_car(Args))) of
                                                                        true ->
                                                                            case (not (al_car(Args) =:= true)) of
                                                                                true ->
                                                                                    case (not al_truthy(xal_known_type_sym_p(al_car(Args)))) of
                                                                                        true ->
                                                                                            xal_tmap_entry_is_zero_p(xal_mod_type_arity_sym(al_car(Args), Env));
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
                                                    false -> case ((S =:= "fn") orelse (S =:= "function")) of
                                                        true -> case ((N =:= 2) orelse (N =:= 3)) of
                                                            true ->
                                                                case al_truthy(xal_proper_list_p(al_car(Args))) of
                                                                    true ->
                                                                        case al_truthy(xal_mod_type_expr_list_p(al_car(Args), Env, nil)) of
                                                                            true ->
                                                                                case al_truthy(xal_mod_type_expr_p_with(al_car(al_cdr(Args)), Env, nil, true)) of
                                                                                    true ->
                                                                                        case (N =:= 2) of
                                                                                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                                            _ ->
                                                                                                xal_fn_eff_spec_shape_p(al_nth(2, Args))
                                                                                        end;
                                                                                    false -> nil
                                                                                end;
                                                                            false -> nil
                                                                        end;
                                                                    false -> nil
                                                                end;
                                                            false -> nil
                                                        end;
                                                        false -> Ar_1 = xal_mod_type_arity_sym(Hd, Env),
                                                        case (is_list(Ar_1) andalso Ar_1 =/= []) of
                                                            true ->
                                                                case (N =:= xal_proper_list_len(Ar_1)) of
                                                                    true ->
                                                                        xal_mod_check_type_app_args_p(Args, Ar_1, Env);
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
                end;
                false -> nil
            end
        end
    end.

%% Tail-recursive type rewriter: returns (cons t new-type) or (cons nil err)
%% CPS helper initiating tail-recursive rewriting over a list of type-expression components.
xal_mod_rw_type_list(Xs, Tpset, Env, Kstk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xal_mod_rw_type_cont([true], Tpset, Env, Kstk);
        false -> xal_mod_rw_type_eval(al_car(Xs), Tpset, Env, al_cons(al_vec([nil, al_cdr(Xs)]), Kstk))
    end.

%% CPS evaluator rewriting type symbols in a type expression while leaving `!`-prefixed linear types intact.
xal_mod_rw_type_eval(Texpr, Tpset, Env, Kstk) ->
    case is_atom(Texpr) of
        true -> case ((Texpr =:= nil orelse Texpr =:= []) orelse (Texpr =:= true)) of
            true -> xal_mod_rw_type_cont(al_cons(true, Texpr), Tpset, Env, Kstk);
            false ->
                S = al_str(Texpr),
                case (((al_len(S) > 0) andalso (al_at(S, 0) =:= 33)) orelse
                    (string:lowercase(S) =:= "dyn") orelse
                    (S =:= "=")) of
                    true -> xal_mod_rw_type_cont(al_cons(true, Texpr), Tpset, Env, Kstk);
                    false -> xal_mod_rw_type_cont(xal_mod_rw_sym(Texpr, Tpset, true, Env), Tpset, Env, Kstk)
                end
        end;
        false -> case al_truthy(xal_t21_dyn_type_p(Texpr)) of
            true -> xal_mod_rw_type_cont(xal_t21_rw_dyn_type(Texpr, Tpset, Env), Tpset, Env, Kstk);
            false -> case ((is_list(Texpr) andalso Texpr =/= []) andalso al_truthy(xal_proper_list_p(Texpr))) of
                true -> xal_mod_rw_type_list(Texpr, Tpset, Env, Kstk);
                false -> xal_mod_rw_type_cont(al_cons(true, Texpr), Tpset, Env, Kstk)
            end
        end
    end.

%% CPS continuation reconstructing rewritten compound type lists without recursion depth limits.
xal_mod_rw_type_cont(Res, Tpset, Env, Kstk) ->
    case al_null(al_car(Res)) of
        true -> Res;
        false -> case (Kstk =:= nil orelse Kstk =:= []) of
            true -> Res;
            false -> Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Ndone = al_cons(al_cdr(Res), al_at(Fr, 0)),
            Todo = al_at(Fr, 1),
            case (Todo =:= nil orelse Todo =:= []) of
                true -> xal_mod_rw_type_cont(al_cons(true, lists:reverse(Ndone)), Tpset, Env, Rem);
                false -> xal_mod_rw_type_eval(al_car(Todo), Tpset, Env, al_cons(al_vec([Ndone, al_cdr(Todo)]), Rem))
            end
        end
    end.

%% Rewrites all module-local and imported type names inside a type expression into qualified `mod/type` symbols.
xal_mod_rw_type(Texpr, Tpset, Env) ->
    EffTp = case (Tpset =:= nil orelse Tpset =:= []) of
        true -> al_at(Env, 7);
        false -> Tpset
    end,
    xal_mod_rw_type_eval(Texpr, EffTp, Env, nil).

%% Tail-recursive match-pattern rewriter: returns (cons t (cons new-pat pvars)) or (cons nil err)
xal_mod_pat_eval(Pat, Headp, Env, Pvars, Kstk) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_list(Pat)) of
        true -> xal_mod_pat_cont(al_cons(true, Pat), Pvars, Env, Kstk);
        false -> case is_atom(Pat) of
            true -> Sn = string:lowercase(al_str(Pat)),
            case (Sn =:= "_") of
                true -> xal_mod_pat_cont(al_cons(true, Pat), Pvars, Env, Kstk);
                false -> case al_truthy(Headp) of
                    true -> xal_mod_pat_cont(xal_mod_rw_sym(Pat, nil, nil, Env), Pvars, Env, Kstk);
                    false -> case ((xal_last_slash_loop(Sn, 0, -1) >= 0) orelse
                        al_truthy(xal_mod_is_adt_ctor_p(Sn, al_at(Env, 4), Env))) of
                        true -> xal_mod_pat_cont(xal_mod_rw_sym(Pat, nil, nil, Env), Pvars, Env, Kstk);
                        false -> xal_mod_pat_cont(al_cons(true, Pat), al_put(Pvars, Sn, true), Env, Kstk)
                    end
                end
            end;
            false -> case ((not (is_list(Pat) andalso Pat =/= [])) orelse (not al_truthy(xal_proper_list_p(Pat)))) of
                true -> xal_mod_pat_cont(al_cons(true, Pat), Pvars, Env, Kstk);
                false -> Hd = al_car(Pat),
                case ((not is_atom(Hd)) orelse (Hd =:= nil orelse Hd =:= []) orelse (Hd =:= true)) of
                    true -> xal_mod_pat_cont(al_cons(true, Pat), Pvars, Env, Kstk);
                    false ->
                        Hn = string:lowercase(al_str(Hd)),
                        case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                            true -> xal_mod_pat_cont(al_cons(true, Pat), Pvars, Env, Kstk);
                            false ->
                                xal_let_ok(
                                    (hdr(
                                        case ((Hn =:= "cons") orelse (Hn =:= "vec") orelse (Hn =:= "list") orelse (Hn =:= "or")) of
                                            true -> al_cons(true, Hd);
                                            false -> xal_mod_rw_sym(Hd, nil, nil, Env)
                                        end
                                    ))(),
                                    xal_mod_pat_list(al_cdr(Pat), Env, Pvars, al_cons(al_vec([0, hdr, nil]), Kstk))
                                )
                        end
                end
            end
        end
    end.

%% CPS helper rewriting sub-patterns of a compound `match` pattern while collecting bound pattern vars.
xal_mod_pat_list(Xs, Env, Pvars, Kstk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xal_mod_pat_cont([true], Pvars, Env, Kstk);
        false -> xal_mod_pat_eval(al_car(Xs), nil, Env, Pvars, al_cons(al_vec([1, nil, al_cdr(Xs)]), Kstk))
    end.

%% CPS continuation reassembling rewritten `match` patterns and threading collected pattern variables.
xal_mod_pat_cont(Res, Pvars, Env, Kstk) ->
    case al_null(al_car(Res)) of
        true -> Res;
        false -> case (Kstk =:= nil orelse Kstk =:= []) of
            true -> [true | al_cons(al_cdr(Res), Pvars)];
            false -> Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Tag = al_at(Fr, 0),
            case (Tag =:= 0) of
                true -> xal_mod_pat_cont([true | al_cons(al_at(Fr, 1), al_cdr(Res))], Pvars, Env, Rem);
                false ->
                    Ndone = al_cons(al_cdr(Res), al_at(Fr, 1)),
                    Todo = al_at(Fr, 2),
                    case (Todo =:= nil orelse Todo =:= []) of
                        true -> xal_mod_pat_cont(al_cons(true, lists:reverse(Ndone)), Pvars, Env, Rem);
                        false -> xal_mod_pat_eval(al_car(Todo), nil, Env, Pvars, al_cons(al_vec([1, Ndone, al_cdr(Todo)]), Rem))
                    end
            end
        end
    end.

%% Rewrites type annotations on typed `bind`/`mv-let` binders `(x T)` while preserving bare variable symbols.
xal_mod_rw_mv_binders(Bnds, Tpset, Env, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso
                al_truthy(xal_proper_list_p(B)) andalso
                (xal_proper_list_len(B) =:= 2) andalso
                is_atom(al_car(B))) of
                true ->
                    xal_let_ok(
                        (tr(xal_mod_rw_type(al_car(al_cdr(B)), Tpset, Env)))(),
                        xal_mod_rw_mv_binders(al_cdr(Bnds), Tpset, Env, al_cons([al_car(B), tr], Acc))
                    );
                false -> xal_mod_rw_mv_binders(al_cdr(Bnds), Tpset, Env, al_cons(B, Acc))
            end
    end.

%% Rewrites any type annotation on a `let`/`let*` binding LHS `(x ty)` without qualifying the bound variable name.
xal_mod_rw_bnd_pair(B, Tpset, Env) ->
    case (not (is_list(B) andalso B =/= [])) of
        true -> al_cons(true, B);
        false ->
            Lhs = al_car(B),
            case ((is_list(Lhs) andalso Lhs =/= []) andalso
                al_truthy(xal_proper_list_p(Lhs)) andalso
                al_pairp(al_cdr(Lhs)) andalso
                al_null(al_cdr(al_cdr(Lhs)))) of
                true -> xal_let_ok((tr(xal_mod_rw_type(al_car(al_cdr(Lhs)), Tpset, Env)))(), [true | [al_car(Lhs), tr]]);
                false -> al_cons(true, Lhs)
            end
    end.

%% Extracts the lowercased bound variable name from a bare or typed `let` binding LHS.
xal_mod_bnd_var_name(Lhs) ->
    S = case (is_list(Lhs) andalso Lhs =/= []) of
        true -> al_car(Lhs);
        false -> Lhs
    end,
    case (is_atom(S) andalso (not (S =:= nil orelse S =:= [])) andalso (not (S =:= true))) of
        true -> string:lowercase(al_str(S));
        false -> nil
    end.

%% Adds all variable names from a parallel `let` binding list into the lexical-shadowing map.
xal_mod_add_bnds_lex(Bnds, Lex) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> Lex;
        false ->
            B = al_car(Bnds),
            Vn = case (is_list(B) andalso B =/= []) of
                true -> xal_mod_bnd_var_name(al_car(B));
                false -> nil
            end,
            xal_mod_add_bnds_lex(
                al_cdr(Bnds),
                case (Vn =:= nil orelse Vn =:= []) of
                    true -> Lex;
                    false -> al_put(Lex, Vn, true)
                end
            )
    end.

%% Rewrites parameter type annotations and refinement predicates in a function or lambda parameter list.
xal_mod_rw_params_loop(Ps, Lex, Env, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [true | al_cons(lists:reverse(Acc), Lex)];
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> al_cons(nil, "Module error: malformed parameter list");
            false -> P = al_car(Ps),
            case is_atom(P) of
                true -> xal_mod_rw_params_loop(al_cdr(Ps), Lex, Env, al_cons(P, Acc));
                false -> case ((is_list(P) andalso P =/= []) andalso
                    al_truthy(xal_proper_list_p(P)) andalso
                    (xal_proper_list_len(P) =:= 2)) of
                    true -> xal_let_ok(
                        (tr(xal_mod_rw_type(al_car(al_cdr(P)), nil, Env)))(),
                        xal_mod_rw_params_loop(al_cdr(Ps), Lex, Env, al_cons([al_car(P), tr], Acc))
                    );
                    false -> case ((is_list(P) andalso P =/= []) andalso
                        al_truthy(xal_proper_list_p(P)) andalso
                        (xal_proper_list_len(P) =:= 3)) of
                        true -> xal_let_ok(
                            (tr(xal_mod_rw_type(al_car(al_cdr(P)), nil, Env)))(pr(xal_mod_rw_expr_eval(al_nth(2, P), Lex, Env, nil))),
                            xal_mod_rw_params_loop(al_cdr(Ps), Lex, Env, al_cons([al_car(P), tr, pr], Acc))
                        );
                        false -> xal_mod_rw_params_loop(al_cdr(Ps), Lex, Env, al_cons(P, Acc))
                    end
                end
            end
        end
    end.

%% Extends lexical scope with parameter names before rewriting their type annotations and refinement clauses.
xal_mod_rw_params(Ps, Lex, Env) ->
    Nlex = case al_truthy(xal_proper_list_p(Ps)) of
        true -> xal_mod_sym_list_to_str_map(
            Ps,
            case (Lex =:= nil orelse Lex =:= []) of
                true -> #{};
                false -> Lex
            end
        );
        false -> case (Lex =:= nil orelse Lex =:= []) of
            true -> #{};
            false -> Lex
        end
    end,
    xal_mod_rw_params_loop(Ps, Nlex, Env, nil).

%% Tail-recursive expression rewriter: returns (cons t new-expr) or (cons nil err)
%% CPS helper rewriting a list of expressions under a shared lexical environment.
xal_mod_rw_expr_list(Xs, Lex, Env, Kstk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xal_mod_rw_expr_cont([true], Lex, Env, Kstk);
        false -> xal_mod_rw_expr_eval(al_car(Xs), Lex, Env, al_cons(al_vec([0, nil, al_cdr(Xs), Lex]), Kstk))
    end.

%% CPS helper rewriting each `cond` clause's test and body expressions in sequence.
xal_mod_rw_cond_step(Cls, Ndone, Lex, Env, Kstk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xal_mod_rw_expr_cont(al_cons(true, lists:reverse(Ndone)), Lex, Env, Kstk);
        false ->
            Cl0 = al_car(Cls),
            case ((is_list(Cl0) andalso Cl0 =/= []) andalso al_truthy(xal_proper_list_p(Cl0))) of
                true -> xal_mod_rw_expr_list(Cl0, Lex, Env, al_cons(al_vec([5, Ndone, al_cdr(Cls), Lex]), Kstk));
                false -> al_cons(nil, "Module error: malformed cond clause")
            end
    end.

%% CPS helper rewriting `case` clause bodies while leaving quoted datum key lists untouched.
xal_mod_rw_case_step(Cls, Ndone, Lex, Env, Kstk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xal_mod_rw_expr_cont(al_cons(true, lists:reverse(Ndone)), Lex, Env, Kstk);
        false ->
            Cl0 = al_car(Cls),
            case ((is_list(Cl0) andalso Cl0 =/= []) andalso al_truthy(xal_proper_list_p(Cl0))) of
                true ->
                    xal_mod_rw_expr_list(
                        al_cdr(Cl0),
                        Lex,
                        Env,
                        al_cons(al_vec([7, Ndone, al_cdr(Cls), al_car(Cl0), Lex]), Kstk)
                    );
                false -> al_cons(nil, "Module error: malformed case clause")
            end
    end.

%% CPS helper rewriting `match` arm patterns, optional `:when` guards, and bodies under pattern-extended lexical scope.
xal_mod_rw_match_step(Cls, Ndone, Lex, Env, Kstk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xal_mod_rw_expr_cont(al_cons(true, lists:reverse(Ndone)), Lex, Env, Kstk);
        false ->
            Cl0 = al_car(Cls),
            Sr = xal_split_match_clause(Cl0),
            case al_null(al_at(Sr, 0)) of
                true -> al_cons(nil, "Module error: malformed match clause");
                false ->
                    Pat = al_at(Sr, 1),
                    Hasg = al_at(Sr, 2),
                    Guard = al_at(Sr, 3),
                    Body = al_at(Sr, 4),
                    xal_let_ok(
                        (pr(
                            xal_mod_pat_eval(
                                Pat,
                                nil,
                                Env,
                                case (Lex =:= nil orelse Lex =:= []) of
                                    true -> #{};
                                    false -> Lex
                                end,
                                nil
                            )
                        ))(),
                        begin
                            Npat = al_car(pr),
                            Clex = al_cdr(pr),
                            case al_truthy(Hasg) of
                                true ->
                                    xal_mod_rw_expr_eval(
                                        Guard,
                                        Clex,
                                        Env,
                                        al_cons(al_vec([9, Ndone, al_cdr(Cls), Npat, Body, Clex, Lex]), Kstk)
                                    );
                                false ->
                                    xal_mod_rw_expr_list(
                                        Body,
                                        Clex,
                                        Env,
                                        al_cons(al_vec([8, Ndone, al_cdr(Cls), Npat, nil, nil, Lex]), Kstk)
                                    )
                            end
                        end
                    )
            end
    end.

%% CPS expression rewriter qualifying module/imported references while respecting lexical shadowing and special forms.
xal_mod_rw_expr_eval(Expr, Lex, Env, Kstk) ->
    case (is_tuple(Expr) andalso element(1, Expr) =:= al_vec) of
        true -> xal_mod_rw_expr_cont(al_cons(true, Expr), Lex, Env, Kstk);
        false -> case (not (is_list(Expr) andalso Expr =/= [])) of
            true -> case is_atom(Expr) of
                true -> xal_mod_rw_expr_cont(xal_mod_rw_sym(Expr, Lex, nil, Env), Lex, Env, Kstk);
                false -> xal_mod_rw_expr_cont(al_cons(true, Expr), Lex, Env, Kstk)
            end;
            false -> case (not al_truthy(xal_proper_list_p(Expr))) of
                true -> xal_mod_rw_expr_cont(al_cons(true, Expr), Lex, Env, Kstk);
                false -> Hd = al_car(Expr),
                Args = al_cdr(Expr),
                case ((not is_atom(Hd)) orelse (Hd =:= nil orelse Hd =:= []) orelse (Hd =:= true)) of
                    true -> xal_mod_rw_expr_list(Expr, Lex, Env, Kstk);
                    false ->
                        Hn = string:lowercase(al_str(Hd)),
                        case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                            true -> xal_mod_rw_expr_cont(al_cons(true, Expr), Lex, Env, Kstk);
                            false -> case (Hn =:= "module") of
                                true -> al_cons(nil, "Module error: module must be at top level");
                                false -> case ((Hn =:= "let") orelse (Hn =:= "par-let") orelse (Hn =:= "let*")) of
                                    true -> case ((not (is_list(Args) andalso Args =/= [])) orelse
                                        (not al_truthy(xal_proper_list_p(al_car(Args))))) of
                                        true -> xal_mod_rw_expr_cont(al_cons(true, Expr), Lex, Env, Kstk);
                                        false ->
                                            Bnds = al_car(Args),
                                            Body = al_cdr(Args),
                                            case (Bnds =:= nil orelse Bnds =:= []) of
                                                true -> xal_mod_rw_expr_list(Body, Lex, Env, al_cons(al_vec([1, [Hd, nil]]), Kstk));
                                                false ->
                                                    B0 = al_car(Bnds),
                                                    case (not ((is_list(B0) andalso B0 =/= []) andalso
                                                        al_truthy(xal_proper_list_p(B0)) andalso
                                                        (xal_proper_list_len(B0) =:= 2))) of
                                                        true -> xal_mod_rw_expr_cont(al_cons(true, Expr), Lex, Env, Kstk);
                                                        false ->
                                                            xal_let_ok(
                                                                (lr(xal_mod_rw_bnd_pair(B0, nil, Env)))(),
                                                                xal_mod_rw_expr_eval(
                                                                    al_car(al_cdr(B0)),
                                                                    Lex,
                                                                    Env,
                                                                    al_cons(al_vec([2, Hd, nil, al_cdr(Bnds), Body, lr, Lex, (Hn =:= "let*"), Lex]), Kstk)
                                                                )
                                                            )
                                                    end
                                            end
                                    end;
                                    false -> case ((Hn =:= "mv-let") orelse (Hn =:= "bind")) of
                                        true -> case ((not (is_list(Args) andalso Args =/= [])) orelse
                                            (not al_pairp(al_cdr(Args))) orelse
                                            (not al_truthy(xal_proper_list_p(al_car(Args))))) of
                                            true -> xal_mod_rw_expr_cont(al_cons(true, Expr), Lex, Env, Kstk);
                                            false ->
                                                xal_let_ok(
                                                    (nbnds(xal_mod_rw_mv_binders(al_car(Args), nil, Env, nil)))(),
                                                    begin
                                                        Nlex = xal_mod_sym_list_to_str_map(
                                                            nbnds,
                                                            case (Lex =:= nil orelse Lex =:= []) of
                                                                true -> #{};
                                                                false -> Lex
                                                            end
                                                        ),
                                                        xal_mod_rw_expr_eval(
                                                            al_car(al_cdr(Args)),
                                                            Lex,
                                                            Env,
                                                            al_cons(al_vec([3, Hd, nbnds, al_cdr(al_cdr(Args)), Nlex]), Kstk)
                                                        )
                                                    end
                                                )
                                        end;
                                        false -> case (Hn =:= "lambda") of
                                            true -> case (not (is_list(Args) andalso Args =/= [])) of
                                                true -> xal_mod_rw_expr_cont(al_cons(true, Expr), Lex, Env, Kstk);
                                                false ->
                                                    xal_let_ok(
                                                        (pr(xal_mod_rw_params(al_car(Args), Lex, Env)))(),
                                                        begin
                                                            Nparams = al_car(pr),
                                                            Nlex_1 = al_cdr(pr),
                                                            Rest = al_cdr(Args),
                                                            case ((is_list(Rest) andalso Rest =/= []) andalso
                                                                al_truthy(xal_arrow_sym_p(al_car(Rest))) andalso
                                                                al_pairp(al_cdr(Rest)) andalso
                                                                al_pairp(al_cdr(al_cdr(Rest)))) of
                                                                true ->
                                                                    xal_let_ok(
                                                                        (rt(xal_mod_rw_type(al_car(al_cdr(Rest)), nil, Env)))(),
                                                                        xal_mod_rw_expr_list(
                                                                            al_cdr(al_cdr(Rest)),
                                                                            Nlex_1,
                                                                            Env,
                                                                            al_cons(al_vec([1, [Hd, Nparams, al_car(Rest), rt]]), Kstk)
                                                                        )
                                                                    );
                                                                false -> xal_mod_rw_expr_list(Rest, Nlex_1, Env, al_cons(al_vec([1, [Hd, Nparams]]), Kstk))
                                                            end
                                                        end
                                                    )
                                            end;
                                            false -> case (Hn =:= "case") of
                                                true -> case (not (is_list(Args) andalso Args =/= [])) of
                                                    true -> xal_mod_rw_expr_cont(al_cons(true, Expr), Lex, Env, Kstk);
                                                    false -> xal_mod_rw_expr_eval(al_car(Args), Lex, Env, al_cons(al_vec([4, Hd, al_cdr(Args), Lex]), Kstk))
                                                end;
                                                false -> case (Hn =:= "cond") of
                                                    true -> xal_mod_rw_cond_step(Args, nil, Lex, Env, al_cons(al_vec([1, [Hd]]), Kstk));
                                                    false -> case (Hn =:= "match") of
                                                        true -> case (not (is_list(Args) andalso Args =/= [])) of
                                                            true -> xal_mod_rw_expr_cont(al_cons(true, Expr), Lex, Env, Kstk);
                                                            false -> xal_mod_rw_expr_eval(al_car(Args), Lex, Env, al_cons(al_vec([6, Hd, al_cdr(Args), Lex]), Kstk))
                                                        end;
                                                        false -> case ((Hn =:= "pack-dyn") andalso (xal_proper_list_len(Args) =:= 2)) of
                                                            true -> xal_let_ok(
                                                                (sp(xal_t21_rw_dyn_spec(al_car(Args), nil, Env)))(),
                                                                xal_mod_rw_expr_list(al_cdr(Args), Lex, Env, al_cons(al_vec([1, [Hd, sp]]), Kstk))
                                                            );
                                                            false -> case ((Hn =:= "if") orelse
                                                                (Hn =:= "and") orelse
                                                                (Hn =:= "or") orelse
                                                                (Hn =:= "progn") orelse
                                                                (Hn =:= "while") orelse
                                                                (Hn =:= "with-arena") orelse
                                                                (Hn =:= "values") orelse
                                                                (Hn =:= "future") orelse
                                                                (Hn =:= "->>")) of
                                                                true -> xal_mod_rw_expr_list(Args, Lex, Env, al_cons(al_vec([1, [Hd]]), Kstk));
                                                                false -> case ((Hn =:= "setq") orelse (Hn =:= "defvar")) of
                                                                    true -> case (not (is_list(Args) andalso Args =/= [])) of
                                                                        true -> xal_mod_rw_expr_cont(al_cons(true, Expr), Lex, Env, Kstk);
                                                                        false ->
                                                                            xal_let_ok(
                                                                                (vr(xal_mod_rw_sym(al_car(Args), Lex, nil, Env)))(),
                                                                                xal_mod_rw_expr_list(al_cdr(Args), Lex, Env, al_cons(al_vec([1, [Hd, vr]]), Kstk))
                                                                            )
                                                                    end;
                                                                    false -> xal_let_ok(
                                                                        (hr(xal_mod_rw_sym(Hd, Lex, nil, Env)))(),
                                                                        xal_mod_rw_expr_list(Args, Lex, Env, al_cons(al_vec([1, [hr]]), Kstk))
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
    end.

%% CPS continuation machine reassembling rewritten expressions across list, `let`/`let*`, `bind`, `case`, `cond`, and `match` frames.
xal_mod_rw_expr_cont(Res, Lex, Env, Kstk) ->
    case al_null(al_car(Res)) of
        true -> Res;
        false -> case (Kstk =:= nil orelse Kstk =:= []) of
            true -> Res;
            false -> Val = al_cdr(Res),
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_at(Fr, 0),
            case Kind of
                0 -> Ndone = al_cons(Val, al_at(Fr, 1)),
                Todo = al_at(Fr, 2),
                Clex = al_at(Fr, 3),
                case (Todo =:= nil orelse Todo =:= []) of
                    true -> xal_mod_rw_expr_cont(al_cons(true, lists:reverse(Ndone)), Lex, Env, Rem);
                    false -> xal_mod_rw_expr_eval(al_car(Todo), Clex, Env, al_cons(al_vec([0, Ndone, al_cdr(Todo), Clex]), Rem))
                end;
                1 -> xal_mod_rw_expr_cont(al_cons(true, xal_append_fast(al_at(Fr, 1), Val)), Lex, Env, Rem);
                2 -> Hd = al_at(Fr, 1),
                Ndone_1 = al_cons([al_at(Fr, 5), Val], al_at(Fr, 2)),
                Btodo = al_at(Fr, 3),
                Body = al_at(Fr, 4),
                Curlex = al_at(Fr, 6),
                Isstar = al_at(Fr, 7),
                Baselex = al_at(Fr, 8),
                Vn = xal_mod_bnd_var_name(al_at(Fr, 5)),
                Nextlex = case (al_truthy(Isstar) andalso (not (Vn =:= nil orelse Vn =:= []))) of
                    true ->
                        al_put(case (Curlex =:= nil orelse Curlex =:= []) of
    true -> #{};
    false -> Curlex
end, Vn, true);
                    false -> Curlex
                end,
                case (Btodo =:= nil orelse Btodo =:= []) of
                    true ->
                        Rbnds = lists:reverse(Ndone_1),
                        Flex = case al_truthy(Isstar) of
                            true -> Nextlex;
                            false ->
                                xal_mod_add_bnds_lex(
                                    Rbnds,
                                    case (Baselex =:= nil orelse Baselex =:= []) of
                                        true -> #{};
                                        false -> Baselex
                                    end
                                )
                        end,
                        xal_mod_rw_expr_list(Body, Flex, Env, al_cons(al_vec([1, [Hd, Rbnds]]), Rem));
                    false ->
                        Bn = al_car(Btodo),
                        case (not ((is_list(Bn) andalso Bn =/= []) andalso
                            al_truthy(xal_proper_list_p(Bn)) andalso
                            (xal_proper_list_len(Bn) =:= 2))) of
                            true -> al_cons(nil, "Module error: malformed let/let* binding");
                            false ->
                                xal_let_ok(
                                    (lr(xal_mod_rw_bnd_pair(Bn, nil, Env)))(),
                                    xal_mod_rw_expr_eval(
                                        al_car(al_cdr(Bn)),
                                        Nextlex,
                                        Env,
                                        al_cons(al_vec([2, Hd, Ndone_1, al_cdr(Btodo), Body, lr, Nextlex, Isstar, Baselex]), Rem)
                                    )
                                )
                        end
                end;
                3 -> xal_mod_rw_expr_list(
                    al_at(Fr, 3),
                    al_at(Fr, 4),
                    Env,
                    al_cons(al_vec([1, [al_at(Fr, 1), al_at(Fr, 2), Val]]), Rem)
                );
                4 -> xal_mod_rw_case_step(
                    al_at(Fr, 2),
                    nil,
                    al_at(Fr, 3),
                    Env,
                    al_cons(al_vec([1, [al_at(Fr, 1), Val]]), Rem)
                );
                5 -> xal_mod_rw_cond_step(al_at(Fr, 2), al_cons(Val, al_at(Fr, 1)), al_at(Fr, 3), Env, Rem);
                6 -> xal_mod_rw_match_step(
                    al_at(Fr, 2),
                    nil,
                    al_at(Fr, 3),
                    Env,
                    al_cons(al_vec([1, [al_at(Fr, 1), Val]]), Rem)
                );
                7 -> Ncl = al_cons(al_at(Fr, 3), Val),
                xal_mod_rw_case_step(al_at(Fr, 2), al_cons(Ncl, al_at(Fr, 1)), al_at(Fr, 4), Env, Rem);
                8 -> Npat = al_at(Fr, 3),
                Hasg = al_at(Fr, 4),
                Gval = al_at(Fr, 5),
                Ncl_1 = case al_truthy(Hasg) of
                    true -> [Npat | [':when' | al_cons(Gval, Val)]];
                    false -> al_cons(Npat, Val)
                end,
                xal_mod_rw_match_step(al_at(Fr, 2), al_cons(Ncl_1, al_at(Fr, 1)), al_at(Fr, 6), Env, Rem);
                9 -> xal_mod_rw_expr_list(
                    al_at(Fr, 4),
                    al_at(Fr, 5),
                    Env,
                    al_cons(al_vec([8, al_at(Fr, 1), al_at(Fr, 2), al_at(Fr, 3), true, Val, al_at(Fr, 6)]), Rem)
                );
                _ -> xal_mod_rw_expr_cont(al_cons(true, al_apply(vec, Val)), Lex, Env, Rem)
            end
        end
    end.

%% Entry point rewriting all module-qualified and imported references inside a single expression.
xal_mod_rw_expr(Expr, Lex, Env) ->
    xal_mod_rw_expr_eval(Expr, Lex, Env, nil).

%% Rewrites a list of top-level or contract expressions sequentially under a lexical environment.
xal_mod_rw_exprs_loop(Xs, Lex, Env, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xal_let_ok(
                (er(xal_mod_rw_expr(al_car(Xs), Lex, Env)))(),
                xal_mod_rw_exprs_loop(al_cdr(Xs), Lex, Env, al_cons(er, Acc))
            )
    end.

%% Decides whether a 2-element module return spec `(t0 p0)` is a return refinement `(ty pred)` vs a compound type.
xal_mod_ret_is_refinement_p(Rawret, Env) ->
    T0 = al_car(Rawret),
    P0 = al_car(al_cdr(Rawret)),
    Tpset = al_at(Env, 7),
    ResIsTp = ((not (Tpset =:= nil orelse Tpset =:= [])) andalso maps:is_key("result", Tpset)),
    case ((P0 =:= result) andalso
        (not al_truthy(ResIsTp)) andalso
        (not al_truthy(xal_mod_type_expr_p_with(P0, Env, nil, true)))) of
        true -> true;
        false -> case (not (is_list(P0) andalso P0 =/= [])) of
            true -> nil;
            false -> case is_atom(T0) of
                true -> Ts = string:lowercase(al_str(T0)),
                Mres = case (not al_truthy(ResIsTp)) of true -> xal_ret_mentions_result_p(P0); false -> nil end,
                case ((Ts =:= "values") orelse
                    (Ts =:= "fn") orelse
                    (Ts =:= "function") orelse
                    (Ts =:= "struct") orelse
                    (Ts =:= "?") orelse
                    (Ts =:= "tuple") orelse
                    (Ts =:= "or")) of
                    true -> nil;
                    false -> case ((Ts =:= "list") orelse
                        (Ts =:= "vec") orelse
                        (Ts =:= "pvec") orelse
                        (Ts =:= "!vec") orelse
                        (Ts =:= "map") orelse
                        (Ts =:= "!map") orelse
                        (Ts =:= "pair") orelse
                        (Ts =:= "future") orelse
                        (Ts =:= "pid")) of
                        true -> case ((not al_truthy(Mres)) andalso
                            is_atom(al_car(P0)) andalso
                            (string:lowercase(al_str(al_car(P0))) =:= "or") andalso
                            al_truthy(xal_mod_type_expr_p_with(P0, Env, nil, true))) of
                            true -> nil;
                            false ->
                                case Mres of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        xal_ret_pred_head_p(P0)
                                end
                        end;
                        false -> Ent = xal_mod_type_arity_sym(T0, Env),
                        Ar = xal_tmap_entry_arity(Ent),
                        case (Ar > 0) of
                            true -> case ((Ar =:= 1) andalso
                                (not al_truthy(Mres)) andalso
                                (is_list(Ent) andalso Ent =/= []) andalso
                                al_truthy(case (al_car(Ent) =:= eff) of
                                    true -> xal_fn_eff_spec_shape_p(P0);
                                    false -> xal_mod_type_expr_p_with(P0, Env, nil, true)
                                end)) of
                                true -> nil;
                                false -> case al_truthy(Mres) of
                                    true -> true;
                                    false -> nil
                                end
                            end;
                            false -> true
                        end
                    end
                end;
                false -> true
            end
        end
    end.

%% Rewrites a function's return type and optional `(ty pred)` refinement predicate (with `result` in lexical scope).
xal_mod_rw_ret_sig(Rawret, Lex, Env) ->
    case ((is_list(Rawret) andalso Rawret =/= []) andalso
        al_truthy(xal_proper_list_p(Rawret)) andalso
        (xal_proper_list_len(Rawret) =:= 2) andalso
        al_truthy(xal_mod_ret_is_refinement_p(Rawret, Env))) of
        true ->
            T0 = al_car(Rawret),
            P0 = al_car(al_cdr(Rawret)),
            xal_let_ok(
                (tr(xal_mod_rw_type(T0, nil, Env)))(),
                begin
                    Elex = al_put(case (Lex =:= nil orelse Lex =:= []) of
                    true -> #{};
                    false -> Lex
                end, "result", true),
                    xal_let_ok((pr(xal_mod_rw_expr(P0, Elex, Env)))(), [true | [tr, pr]])
                end
            );
        false -> xal_mod_rw_type(Rawret, nil, Env)
    end.

%% Splits the tail of a `def`/`defun` after parameters into optional `-> ret`, optional `!cap`, and body forms.
xal_mod_split_defun_sig(Rest) ->
    Hasret = case (is_list(Rest) andalso Rest =/= []) of
        true ->
            case al_truthy(xal_arrow_sym_p(al_car(Rest))) of
                true ->
                    (al_pairp(al_cdr(Rest)) andalso al_pairp(al_cdr(al_cdr(Rest))));
                false -> nil
            end;
        false -> nil
    end,
    Rawret = case al_truthy(Hasret) of
        true -> al_car(al_cdr(Rest));
        false -> nil
    end,
    Afterret = case al_truthy(Hasret) of
        true -> al_cdr(al_cdr(Rest));
        false -> Rest
    end,
    Hascap = case (is_list(Afterret) andalso Afterret =/= []) of
        true ->
            case al_pairp(al_cdr(Afterret)) of true -> xal_cap_form_p(al_car(Afterret)); false -> nil end;
        false -> nil
    end,
    Rawcap = case al_truthy(Hascap) of
        true -> al_car(Afterret);
        false -> nil
    end,
    Bforms = case al_truthy(Hascap) of
        true -> al_cdr(Afterret);
        false -> Afterret
    end,
    al_vec([Hasret, Rawret, Hascap, Rawcap, Bforms]).

%% Rewrites leading `requires`/`ensures`/`decreases` clauses (adding `result` for `ensures`) followed by body expressions.
xal_mod_rw_contracts_body(Xs, Lex, Env, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            F = al_car(Xs),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F)))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "ensures") of
                        true -> Elex = al_put(case (Lex =:= nil orelse Lex =:= []) of
    true -> #{};
    false -> Lex
end, "result", true),
                        xal_let_ok(
                            (er(xal_mod_rw_exprs_loop(al_cdr(F), Elex, Env, nil)))(),
                            xal_mod_rw_contracts_body(al_cdr(Xs), Lex, Env, al_cons(al_cons(al_car(F), er), Acc))
                        );
                        false -> case ((Hn =:= "requires") orelse (Hn =:= "decreases")) of
                            true -> xal_let_ok(
                                (er(xal_mod_rw_exprs_loop(al_cdr(F), Lex, Env, nil)))(),
                                xal_mod_rw_contracts_body(al_cdr(Xs), Lex, Env, al_cons(al_cons(al_car(F), er), Acc))
                            );
                            false -> xal_let_ok(
                                (er(xal_mod_rw_exprs_loop(Xs, Lex, Env, nil)))(),
                                al_cons(true, xal_append_fast(lists:reverse(Acc), er))
                            )
                        end
                    end;
                false ->
                    xal_let_ok(
                        (er(xal_mod_rw_exprs_loop(Xs, Lex, Env, nil)))(),
                        al_cons(true, xal_append_fast(lists:reverse(Acc), er))
                    )
            end
    end.

%% Rewrites field type annotations inside a `struct` or `data` variant definition under its generic type parameters.
xal_mod_rw_struct_fields(Fields, Tpset, Env, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Sp = al_car(Fields),
            case ((is_list(Sp) andalso Sp =/= []) andalso al_pairp(al_cdr(Sp))) of
                true ->
                    xal_let_ok(
                        (tr(xal_mod_rw_type(al_car(al_cdr(Sp)), Tpset, Env)))(),
                        xal_mod_rw_struct_fields(al_cdr(Fields), Tpset, Env, al_cons([al_car(Sp), tr], Acc))
                    );
                false -> xal_mod_rw_struct_fields(al_cdr(Fields), Tpset, Env, al_cons(Sp, Acc))
            end
    end.

%% Qualifies every variant constructor name of a module `data` declaration and rewrites its field types.
xal_mod_rw_data_vars(Vars, Curmod, Tpset, Env, Acc) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            V = al_car(Vars),
            case is_atom(V) of
                true -> Nv = case (Curmod =:= nil orelse Curmod =:= []) of
                    true -> V;
                    false -> al_sym((Curmod ++ "/" ++ string:lowercase(al_str(V))))
                end,
                xal_mod_rw_data_vars(al_cdr(Vars), Curmod, Tpset, Env, al_cons(Nv, Acc));
                false -> case (is_list(V) andalso V =/= []) of
                    true -> Vn = string:lowercase(al_str(al_car(V))),
                    Nv_1 = case (Curmod =:= nil orelse Curmod =:= []) of
                        true -> al_car(V);
                        false -> al_sym((Curmod ++ "/" ++ Vn))
                    end,
                    xal_let_ok(
                        (fr(xal_mod_rw_struct_fields(al_cdr(V), Tpset, Env, nil)))(),
                        xal_mod_rw_data_vars(al_cdr(Vars), Curmod, Tpset, Env, al_cons(al_cons(Nv_1, fr), Acc))
                    );
                    false -> xal_mod_rw_data_vars(al_cdr(Vars), Curmod, Tpset, Env, al_cons(V, Acc))
                end
            end
    end.

%% Qualifies a `struct` or `data` header type name with `curmod/` while preserving generic type parameters.
xal_mod_rw_top_hdr(Hdr, Curmod) ->
    case (Curmod =:= nil orelse Curmod =:= []) of
        true -> Hdr;
        false -> case is_atom(Hdr) of
            true -> al_sym((Curmod ++ "/" ++ string:lowercase(al_str(Hdr))));
            false -> al_cons(al_sym((Curmod ++ "/" ++ string:lowercase(al_str(al_car(Hdr))))), al_cdr(Hdr))
        end
    end.

%% Qualifies a module `def`/`defun` name (preserving explicit type parameters) and rewrites its parameters, return signature, contracts, and body.
xal_mod_rw_def_form(F, Env) ->
    case ((not al_truthy(xal_proper_list_p(F))) orelse (xal_proper_list_len(F) < 4)) of
        true -> al_cons(true, F);
        false ->
            xal_let_ok(
                (hr(xal_parse_defun_header_checked(al_car(al_cdr(F)))))(),
                begin
                    Curmod = al_at(Env, 0),
                    Fnm = al_at(hr, 0),
                    Tparams = al_at(hr, 1),
                    Nfnm = case (Curmod =:= nil orelse Curmod =:= []) of
                        true -> Fnm;
                        false -> al_sym((Curmod ++ "/" ++ string:lowercase(al_str(Fnm))))
                    end,
                    Nhdr = case is_atom(al_car(al_cdr(F))) of
                        true -> Nfnm;
                        false -> al_cons(Nfnm, al_cdr(al_car(al_cdr(F))))
                    end,
                    Tpset = case (Tparams =:= nil orelse Tparams =:= []) of
                        true -> nil;
                        false -> xal_mod_str_list_to_map(Tparams, #{})
                    end,
                    Env2 = case (Tpset =:= nil orelse Tpset =:= []) of
                        true -> Env;
                        false ->
                            al_vec([
                                al_at(Env, 0),
                                al_at(Env, 1),
                                al_at(Env, 2),
                                al_at(Env, 3),
                                al_at(Env, 4),
                                al_at(Env, 5),
                                al_at(Env, 6),
                                Tpset,
                                al_at(Env, 8)
                            ])
                    end,
                    xal_let_ok(
                        (pr(xal_mod_rw_params(al_nth(2, F), nil, Env2)))(),
                        begin
                            Nparams = al_car(pr),
                            Lex0 = al_cdr(pr),
                            Sig = xal_mod_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
                            Hasret = al_at(Sig, 0),
                            xal_let_ok(
                                (rr(
                                    case al_truthy(Hasret) of
                                        true -> xal_mod_rw_ret_sig(al_at(Sig, 1), Lex0, Env2);
                                        false -> [true]
                                    end
                                ))(),
                                begin
                                    Hascap = al_at(Sig, 2),
                                    Rawcap = al_at(Sig, 3),
                                    xal_let_ok(
                                        (br(xal_mod_rw_contracts_body(al_at(Sig, 4), Lex0, Env2, nil)))(),
                                        begin
                                            Withcap = case al_truthy(Hascap) of
                                                true -> al_cons(Rawcap, br);
                                                false -> br
                                            end,
                                            Nrest = case al_truthy(Hasret) of
                                                true -> ['->' | al_cons(rr, Withcap)];
                                                false -> Withcap
                                            end,
                                            [true | [al_car(F) | [Nhdr | al_cons(Nparams, Nrest)]]]
                                        end
                                    )
                                end
                            )
                        end
                    )
                end
            )
    end.

%% Qualifies a module `law`/`bidi-law`/`verify-theorem` name and rewrites its LHS/RHS under its quantified vars.
xal_mod_rw_law_form(F, Env) ->
    case (not al_truthy(xal_law_form_valid_p(F))) of
        true -> xal_malformed_law(F);
        false ->
            Curmod = al_at(Env, 0),
            Lnm = al_car(al_cdr(F)),
            Nlnm = case (Curmod =:= nil orelse Curmod =:= []) of
                true -> Lnm;
                false -> al_sym((Curmod ++ "/" ++ string:lowercase(al_str(Lnm))))
            end,
            Vars = al_nth(2, F),
            Lex = xal_mod_sym_list_to_str_map(Vars, #{}),
            xal_let_ok(
                (lr(xal_mod_rw_expr(al_nth(3, F), Lex, Env)))(rr(xal_mod_rw_expr(al_nth(4, F), Lex, Env))),
                [true | [al_car(F), Nlnm, Vars, lr, rr]]
            )
    end.

%% Qualifies a module-scoped trait or trait-method name with `curmod/`, leaving a top-level name untouched.
xal_mod_qual_name(Nm, Curmod) ->
    case (Curmod =:= nil orelse Curmod =:= []) of
        true -> Nm;
        false -> al_sym((Curmod ++ "/" ++ string:lowercase(al_str(Nm))))
    end.

%% Builds the module rewriting env with one trait or impl type-variable set in scope.
xal_mod_env_with_tpset(Env, Tpset) ->
    al_vec([
        al_at(Env, 0),
        al_at(Env, 1),
        al_at(Env, 2),
        al_at(Env, 3),
        al_at(Env, 4),
        al_at(Env, 5),
        al_at(Env, 6),
        Tpset,
        al_at(Env, 8)
    ]).

%% Recognizes the `:super` trait-header keyword in any ASCII case.
xal_mod_super_kw_p(X) ->
    (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        (string:lowercase(al_str(X)) =:= ":super")).

%% Resolves one supertrait reference `(Eq a)` or `Eq` to its qualified trait name under import visibility.
xal_mod_rw_super_one(S, Env) ->
    case ((is_list(S) andalso S =/= []) andalso
        al_truthy(xal_proper_list_p(S)) andalso
        is_atom(al_car(S)) andalso
        (not al_null(al_car(S)))) of
        true -> xal_let_ok((tr(xal_mod_rw_sym(al_car(S), nil, nil, Env)))(), [true | al_cons(tr, al_cdr(S))]);
        false -> case (is_atom(S) andalso (not (S =:= nil orelse S =:= []))) of
            true -> xal_mod_rw_sym(S, nil, nil, Env);
            false -> al_cons(nil, "Trait error: malformed supertrait reference")
        end
    end.

%% Resolves every supertrait of a `:super ((Eq a) (Show a))` list.
xal_mod_rw_super_many(Ss, Env, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xal_let_ok(
                (sr(xal_mod_rw_super_one(al_car(Ss), Env)))(),
                xal_mod_rw_super_many(al_cdr(Ss), Env, al_cons(sr, Acc))
            )
    end.

%% Resolves a `:super` argument, accepting one supertrait application or a list of them.
xal_mod_rw_super_list(Ss, Env) ->
    case ((is_list(Ss) andalso Ss =/= []) andalso
        al_truthy(xal_proper_list_p(Ss)) andalso
        is_atom(al_car(Ss)) andalso
        (not al_null(al_car(Ss)))) of
        true -> xal_mod_rw_super_one(Ss, Env);
        false -> case ((is_list(Ss) andalso Ss =/= []) andalso al_truthy(xal_proper_list_p(Ss))) of
            true -> xal_mod_rw_super_many(Ss, Env, nil);
            false -> al_cons(nil, "Trait error: malformed :super supertrait list")
        end
    end.

%% Rejects a trait or trait-method name that another name already owns in this scope: the flattener rewrites
%% call sites by name, so a trait method shadowed by an unqualified import would be silently uncallable.
xal_mod_check_trait_name(Nm, Curmod, Env, What) ->
    Want = xal_mod_qual_name(Nm, Curmod),
    xal_let_ok(
        (got(xal_mod_rw_sym(Nm, nil, nil, Env)))(),
        case (got =:= Want) of
            true -> al_cons(true, Want);
            false -> al_cons(nil, ("Trait error: " ++ What ++ " " ++ string:lowercase(al_str(Nm)) ++ " collides with the imported name " ++ string:lowercase(al_str(got))))
        end
    ).

%% Rewrites one bodyless trait method spec, qualifying its name and rewriting its types and contracts.
xal_mod_rw_trait_spec(M, Curmod, Env2) ->
    case (not ((is_list(M) andalso M =/= []) andalso
        al_truthy(xal_proper_list_p(M)) andalso
        (xal_proper_list_len(M) >= 4) andalso
        is_atom(al_car(M)) andalso
        (not al_null(al_car(M))) andalso
        (al_nth(2, M) =:= '->'))) of
        true -> al_cons(nil, "Trait error: malformed method spec in a module trait");
        false ->
            xal_let_ok(
                (a__n(xal_mod_check_no_slash_sym(al_car(M), "trait method")))(nnm(xal_mod_check_trait_name(al_car(M), Curmod, Env2, "trait method")), pr(xal_mod_rw_params(al_car(al_cdr(M)), nil, Env2))),
                begin
                    Lex0 = al_cdr(pr),
                    Tail0 = al_cdr(al_cdr(al_cdr(al_cdr(M)))),
                    HasCap = case (is_list(Tail0) andalso Tail0 =/= []) of
                        true ->
                            case xal_sym_bang_p(al_car(Tail0)) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_pairp(al_car(Tail0)) of true -> xal_sym_bang_p(al_car(al_car(Tail0))); false -> nil end
                            end;
                        false -> nil
                    end,
                    Tail1 = case al_truthy(HasCap) of
                        true -> al_cdr(Tail0);
                        false -> Tail0
                    end,
                    xal_let_ok(
                        (rr(xal_mod_rw_ret_sig(al_nth(3, M), Lex0, Env2)))(cr(xal_mod_rw_contracts_body(Tail1, Lex0, Env2, nil))),
                        begin
                            Tail2 = case al_truthy(HasCap) of
                                true -> al_cons(al_car(Tail0), cr);
                                false -> cr
                            end,
                            [true | [nnm | [al_car(pr) | ['->' | al_cons(rr, Tail2)]]]]
                        end
                    )
                end
            )
    end.

%% Rewrites a trait body: `:super` options, associated types, bodyless method specs and default-method `def` forms.
xal_mod_rw_trait_body(Xs, Curmod, Env2, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> al_cons(nil, "Trait error: malformed trait body");
            false -> case al_truthy(xal_mod_super_kw_p(al_car(Xs))) of
                true -> case (not al_pairp(al_cdr(Xs))) of
                    true -> al_cons(nil, "Trait error: :super needs a supertrait list");
                    false ->
                        xal_let_ok(
                            (sr(xal_mod_rw_super_list(al_car(al_cdr(Xs)), Env2)))(),
                            xal_mod_rw_trait_body(al_cdr(al_cdr(Xs)), Curmod, Env2, [sr | al_cons(al_car(Xs), Acc)])
                        )
                end;
                false -> case al_truthy(xal_mod_assoc_entry_p(al_car(Xs))) of
                    true -> xal_let_ok(
                        (ar(xal_mod_rw_assoc_decl(al_car(Xs), Curmod, Env2)))(),
                        xal_mod_rw_trait_body(al_cdr(Xs), Curmod, Env2, al_cons(ar, Acc))
                    );
                    false -> case (al_pairp(al_car(Xs)) andalso
                        al_truthy(xal_proper_list_p(al_car(Xs))) andalso
                        is_atom(al_car(al_car(Xs))) andalso
                        (not al_null(al_car(al_car(Xs)))) andalso
                        al_truthy(begin
                            H = string:lowercase(al_str(al_car(al_car(Xs)))),
                            ((H =:= "def") orelse (H =:= "defun"))
                        end)) of
                        true -> xal_let_ok(
                            (hr(xal_parse_defun_header_checked(al_car(al_cdr(al_car(Xs))))))(a__c(xal_mod_check_trait_name(al_at(hr, 0), Curmod, Env2, "trait default method")), dr(xal_mod_rw_def_form(al_car(Xs), Env2))),
                            xal_mod_rw_trait_body(al_cdr(Xs), Curmod, Env2, al_cons(dr, Acc))
                        );
                        false -> xal_let_ok(
                            (mr(xal_mod_rw_trait_spec(al_car(Xs), Curmod, Env2)))(),
                            xal_mod_rw_trait_body(al_cdr(Xs), Curmod, Env2, al_cons(mr, Acc))
                        )
                    end
                end
            end
        end
    end.

%% True when every entry of a trait header's parameter list is a non-nil symbol; distinctness, keywords and
%% reserved spellings are still checked by the trait passes after flattening, as for a top-level trait.
xal_mod_tyvar_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not ((is_list(Xs) andalso Xs =/= []) andalso
            is_atom(al_car(Xs)) andalso
            (not al_null(al_car(Xs))) andalso
            (not (al_car(Xs) =:= true)))) of
            true -> nil;
            false -> xal_mod_tyvar_list_p(al_cdr(Xs))
        end
    end.

%% A Wave-T15 associated type entry `(:type Name ...)` of a trait or impl body.
xal_mod_assoc_entry_p(E) ->
    ((is_list(E) andalso E =/= []) andalso
        is_atom(al_car(E)) andalso
        (not al_null(al_car(E))) andalso
        (string:lowercase(al_str(al_car(E))) =:= ":type")).

%% Records every associated type a module trait declares in the module typmap with the trait's arity, as the
%% compiler's module scan does, so `Elem` and `(Elem c)` resolve to `m/elem` in the module's type scope.
xal_mod_assoc_typmap(Xs, N, Typmap) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Typmap;
        false -> case (al_truthy(xal_mod_assoc_entry_p(al_car(Xs))) andalso
            al_pairp(al_cdr(al_car(Xs))) andalso
            is_atom(al_car(al_cdr(al_car(Xs)))) andalso
            (not al_null(al_car(al_cdr(al_car(Xs)))))) of
            true -> xal_mod_assoc_typmap(
                al_cdr(Xs),
                N,
                al_put(Typmap, string:lowercase(al_str(al_car(al_cdr(al_car(Xs))))), N)
            );
            false -> xal_mod_assoc_typmap(al_cdr(Xs), N, Typmap)
        end
    end.

%% Rewrites a trait's `(:type Name Bound ...)` declaration: the name becomes the member `m/name` (the spelling
%% the module's type scope resolves it to) and each bound resolves as a trait name.
xal_mod_rw_assoc_decl(E, Curmod, Env) ->
    case (not (al_truthy(xal_proper_list_p(E)) andalso al_pairp(al_cdr(E)))) of
        true -> al_cons(nil, "Trait error: malformed associated type declaration, expected (:type Name Bound ...)");
        false ->
            xal_let_ok(
                (a__n(xal_mod_check_no_slash_sym(al_car(al_cdr(E)), "associated type")))(bs(xal_mod_rw_super_many(al_cdr(al_cdr(E)), Env, nil))),
                [true | [al_car(E) | al_cons(xal_mod_qual_name(al_car(al_cdr(E)), Curmod), bs)]]
            )
    end.

%% Rewrites an impl's `(:type Name T)` binding: the name resolves through the module's type scope and imports
%% to the trait's `m/name` member (an unresolvable one stays bare and the trait pass refuses it), `T` as a type.
xal_mod_rw_assoc_bind(E, Env, Tpset) ->
    case (not (al_truthy(xal_proper_list_p(E)) andalso
        (xal_proper_list_len(E) =:= 3) andalso
        is_atom(al_car(al_cdr(E))) andalso
        (not al_null(al_car(al_cdr(E)))))) of
        true -> al_cons(nil, "Trait error: malformed associated type binding, expected (:type Name T)");
        false ->
            xal_let_ok(
                (nr(xal_mod_rw_sym(al_car(al_cdr(E)), nil, true, Env)))(tr(xal_mod_rw_type(al_nth(2, E), Tpset, Env))),
                [true | [al_car(E), nr, tr]]
            )
    end.

%% Flattens one `(trait (Ord a ...) ...)` declaration, qualifying the trait and all of its method and associated
%% type names. A Wave-T15 trait may take several type parameters; all of them stay unqualified in its members.
xal_mod_rw_trait_form(F, Env) ->
    Curmod = al_at(Env, 0),
    Hdr = case (al_truthy(xal_proper_list_p(F)) andalso al_pairp(al_cdr(F))) of
        true -> al_car(al_cdr(F));
        false -> nil
    end,
    case (not ((is_list(Hdr) andalso Hdr =/= []) andalso
        al_truthy(xal_proper_list_p(Hdr)) andalso
        (xal_proper_list_len(Hdr) >= 2) andalso
        is_atom(al_car(Hdr)) andalso
        (not al_null(al_car(Hdr))) andalso
        (not (al_car(Hdr) =:= true)) andalso
        al_truthy(xal_mod_tyvar_list_p(al_cdr(Hdr))))) of
        true -> al_cons(nil, "Trait error: malformed trait header, expected (TraitName tyvar ...)");
        false ->
            xal_let_ok(
                (a__n(xal_mod_check_no_slash_sym(al_car(Hdr), "trait name")))(ntn(xal_mod_check_trait_name(al_car(Hdr), Curmod, Env, "trait"))),
                begin
                    Tvs = al_cdr(Hdr),
                    Tpset = xal_mod_str_list_to_map(Tvs, #{}),
                    Env2 = xal_mod_env_with_tpset(Env, Tpset),
                    Nhdr = al_cons(ntn, Tvs),
                    xal_let_ok(
                        (mr(xal_mod_rw_trait_body(al_cdr(al_cdr(F)), Curmod, Env2, nil)))(),
                        [true | [al_car(F) | al_cons(Nhdr, mr)]]
                    )
                end
            )
    end.

%% Rewrites one impl member `def`, renaming it to the trait method it implements (resolved through imports).
xal_mod_rw_impl_member(F, Env, Tpfx) ->
    case (not ((is_list(F) andalso F =/= []) andalso
        al_truthy(xal_proper_list_p(F)) andalso
        (xal_proper_list_len(F) >= 4) andalso
        is_atom(al_car(F)) andalso
        (not al_null(al_car(F))))) of
        true -> al_cons(nil, "Trait error: an impl member must be a (def name params -> type body) form");
        false ->
            Hn = string:lowercase(al_str(al_car(F))),
            case (not ((Hn =:= "def") orelse (Hn =:= "defun"))) of
                true -> al_cons(nil, ("Trait error: unsupported form (" ++ Hn ++ ") inside an impl block"));
                false ->
                    xal_let_ok(
                        (hr(xal_parse_defun_header_checked(al_car(al_cdr(F)))))(mn(xal_mod_check_no_slash_sym(al_at(hr, 0), "impl member")), dr(xal_mod_rw_def_form(F, Env))),
                        [true | [al_car(dr) | al_cons(xal_sym_perm((Tpfx ++ mn)), al_cdr(al_cdr(dr)))]]
                    )
            end
    end.

%% Rewrites every member of an impl block in source order under the trait's own module prefix; an associated
%% type binding resolves its name in the type scope instead.
xal_mod_rw_impl_members(Ms, Env, Tpfx, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xal_let_ok(
                (mr(
                    case al_truthy(xal_mod_assoc_entry_p(al_car(Ms))) of
                        true -> xal_mod_rw_assoc_bind(al_car(Ms), Env, al_at(Env, 7));
                        false -> xal_mod_rw_impl_member(al_car(Ms), Env, Tpfx)
                    end
                ))(),
                xal_mod_rw_impl_members(al_cdr(Ms), Env, Tpfx, al_cons(mr, Acc))
            )
    end.

%% Module prefix (`m/` or the empty string) of a resolved trait symbol, the prefix its methods carry.
xal_mod_trait_prefix(Tr) ->
    al_car(xal_mod_split_prefix(Tr)).

%% Rewrites an `(Ord T ...)` impl head: the trait name through import visibility, every type (one per
%% Wave-T15 trait parameter) as a type expression.
xal_mod_rw_impl_head(Hdr, Env, Tpset) ->
    case (not ((is_list(Hdr) andalso Hdr =/= []) andalso
        al_truthy(xal_proper_list_p(Hdr)) andalso
        (xal_proper_list_len(Hdr) >= 2) andalso
        is_atom(al_car(Hdr)) andalso
        (not al_null(al_car(Hdr))) andalso
        (not (al_car(Hdr) =:= true)))) of
        true -> al_cons(nil, "Trait error: malformed impl header, expected (TraitName ConcreteType ...)");
        false ->
            xal_let_ok(
                (tr(xal_mod_rw_sym(al_car(Hdr), nil, nil, Env)))(tys(xal_mod_rw_type_all(al_cdr(Hdr), Tpset, Env, nil))),
                [true | al_cons(tr, tys)]
            )
    end.

%% Rewrites every type of a list as a type expression.
xal_mod_rw_type_all(Ts, Tpset, Env, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xal_let_ok(
                (r(xal_mod_rw_type(al_car(Ts), Tpset, Env)))(),
                xal_mod_rw_type_all(al_cdr(Ts), Tpset, Env, al_cons(r, Acc))
            )
    end.

%% Collects the type variables of a parameterized impl's `((a Ord) b !e :where ...)` parameter list.
xal_mod_impl_cstr_tvs(Cs, Acc) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> Acc;
        false -> case (al_car(Cs) =:= ':where') of
            true -> Acc;
            false -> xal_mod_impl_cstr_tvs(
                al_cdr(Cs),
                case (al_pairp(al_car(Cs)) andalso is_atom(al_car(al_car(Cs)))) of
                    true -> al_put(Acc, string:lowercase(al_str(al_car(al_car(Cs)))), true);
                    false -> case (is_atom(al_car(Cs)) andalso
                        (not al_null(al_car(Cs))) andalso
                        (not al_truthy(xal_sym_bang_p(al_car(Cs))))) of
                        true -> al_put(Acc, string:lowercase(al_str(al_car(Cs))), true);
                        false -> Acc
                    end
                end
            )
        end
    end.

%% Resolves the trait names inside a parameterized impl's parameter list `((a Ord) b !e :where ...)`.
xal_mod_rw_impl_cstrs(Cs, Env, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not (is_list(Cs) andalso Cs =/= [])) of
            true -> al_cons(nil, "Trait error: malformed impl constraint list");
            false -> case (al_car(Cs) =:= ':where') of
                true -> xal_let_ok(
                    (wr(xal_mod_rw_where_cons(al_cdr(Cs), Env, nil)))(),
                    al_cons(true, xal_mod_rev_onto(Acc, al_cons(al_car(Cs), wr)))
                );
                false -> case (is_atom(al_car(Cs)) andalso (not al_null(al_car(Cs))) andalso (not (al_car(Cs) =:= true))) of
                    true -> xal_mod_rw_impl_cstrs(al_cdr(Cs), Env, al_cons(al_car(Cs), Acc));
                    false -> case (not (al_pairp(al_car(Cs)) andalso
                        al_truthy(xal_proper_list_p(al_car(Cs))) andalso
                        (xal_proper_list_len(al_car(Cs)) >= 2))) of
                        true -> al_cons(nil, "Trait error: malformed impl constraint, expected (tyvar Trait ...)");
                        false -> xal_let_ok(
                            (br(xal_mod_rw_super_many(al_cdr(al_car(Cs)), Env, nil)))(),
                            xal_mod_rw_impl_cstrs(al_cdr(Cs), Env, al_cons(al_cons(al_car(al_car(Cs)), br), Acc))
                        )
                    end
                end
            end
        end
    end.

%% Flattens one `(impl ...)` block, plain or parameterized, qualifying its trait, types and member names.
xal_mod_rw_impl_form(F, Env) ->
    case (not (al_truthy(xal_proper_list_p(F)) andalso (xal_proper_list_len(F) >= 2))) of
        true -> al_cons(nil, "Trait error: malformed impl block");
        false ->
            A1 = al_car(al_cdr(F)),
            case al_truthy(xal_t15_pimpl_p(F)) of
                true ->
                    case (not (al_truthy(xal_proper_list_p(F)) andalso (xal_proper_list_len(F) >= 3))) of
                        true -> al_cons(nil, "Trait error: a parameterized impl needs a trait head after its constraints");
                        false ->
                            Tpset = xal_mod_impl_cstr_tvs(A1, #{}),
                            Env2 = xal_mod_env_with_tpset(Env, Tpset),
                            xal_let_ok(
                                (cr(xal_mod_rw_impl_cstrs(A1, Env2, nil)))(hr(xal_mod_rw_impl_head(al_nth(2, F), Env2, Tpset))),
                                xal_let_ok(
                                    (mr(xal_mod_rw_impl_members(al_cdr(al_cdr(al_cdr(F))), Env2, xal_mod_trait_prefix(al_car(hr)), nil)))(),
                                    [true | [al_car(F) | [cr | al_cons(hr, mr)]]]
                                )
                            )
                    end;
                false ->
                    xal_let_ok(
                        (hr(xal_mod_rw_impl_head(A1, Env, #{})))(),
                        xal_let_ok(
                            (mr(xal_mod_rw_impl_members(al_cdr(al_cdr(F)), Env, xal_mod_trait_prefix(al_car(hr)), nil)))(),
                            [true | [al_car(F) | al_cons(hr, mr)]]
                        )
                    )
            end
    end.

%% Rewrites the type-parameter list of a module-scoped constrained generic, resolving every trait name through
%% import visibility; `!e` effect binders are carried through unchanged. In a Wave-T15 `:where` header (`wm`) a
%% bare type variable is allowed before `:where` and the constraint tail is rewritten by `xal-mod-rw-where-cons`.
xal_mod_rw_gen_hdr(Xs, Env, Wm, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> al_cons(nil, "Trait error: malformed constrained generic header");
            false -> case (al_truthy(Wm) andalso (al_car(Xs) =:= ':where')) of
                true -> xal_let_ok(
                    (wr(xal_mod_rw_where_cons(al_cdr(Xs), Env, nil)))(),
                    al_cons(true, xal_mod_rev_onto(Acc, al_cons(al_car(Xs), wr)))
                );
                false -> case al_truthy(xal_sym_bang_p(al_car(Xs))) of
                    true -> xal_mod_rw_gen_hdr(al_cdr(Xs), Env, Wm, al_cons(al_car(Xs), Acc));
                    false -> case (al_truthy(Wm) andalso is_atom(al_car(Xs)) andalso (not al_null(al_car(Xs)))) of
                        true -> xal_mod_rw_gen_hdr(al_cdr(Xs), Env, Wm, al_cons(al_car(Xs), Acc));
                        false -> case (not (al_pairp(al_car(Xs)) andalso
                            al_truthy(xal_proper_list_p(al_car(Xs))) andalso
                            (xal_proper_list_len(al_car(Xs)) >= 2) andalso
                            is_atom(al_car(al_car(Xs))))) of
                            true -> al_cons(nil, "Trait error: every type parameter of a constrained generic must be a (tyvar Trait ...) constraint");
                            false -> xal_let_ok(
                                (br(xal_mod_rw_super_many(al_cdr(al_car(Xs)), Env, nil)))(),
                                xal_mod_rw_gen_hdr(al_cdr(Xs), Env, Wm, al_cons(al_cons(al_car(al_car(Xs)), br), Acc))
                            )
                        end
                    end
                end
            end
        end
    end.

%% Prepends the reverse of `acc` onto `tail`.
xal_mod_rev_onto(Acc, Tail) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> Tail;
        false -> xal_mod_rev_onto(al_cdr(Acc), al_cons(al_car(Acc), Tail))
    end.

%% Rewrites the constraints of a Wave-T15 `:where` tail exactly as the compiler's module pass does: each trait
%% name resolves through import visibility, and every type argument and both sides of an `(= (m/Elem c) T)`
%% equality are rewritten as types with the header's type variables (in `env`'s type-parameter set) kept.
xal_mod_rw_where_cons(Cs, Env, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not (is_list(Cs) andalso Cs =/= [])) of
            true -> al_cons(nil, "Trait error: malformed :where constraint list");
            false -> C = al_car(Cs),
            case ((is_list(C) andalso C =/= []) andalso
                al_truthy(xal_proper_list_p(C)) andalso
                (al_car(C) =:= '=')) of
                true -> xal_let_ok(
                    (r(xal_mod_rw_type_all(al_cdr(C), al_at(Env, 7), Env, nil)))(),
                    xal_mod_rw_where_cons(al_cdr(Cs), Env, al_cons(al_cons(al_car(C), r), Acc))
                );
                false -> case ((is_list(C) andalso C =/= []) andalso
                    al_truthy(xal_proper_list_p(C)) andalso
                    is_atom(al_car(C)) andalso
                    (not al_null(al_car(C))) andalso
                    (not (al_car(C) =:= true))) of
                    true -> xal_let_ok(
                        (tn(xal_mod_rw_sym(al_car(C), nil, nil, Env)))(r(xal_mod_rw_type_all(al_cdr(C), al_at(Env, 7), Env, nil))),
                        xal_mod_rw_where_cons(al_cdr(Cs), Env, al_cons(al_cons(tn, r), Acc))
                    );
                    false -> xal_mod_rw_where_cons(al_cdr(Cs), Env, al_cons(C, Acc))
                end
            end
        end
    end.

%% Collects the type variables bound by a constrained generic header (bare or `(tyvar Trait ...)`, up to a
%% `:where` tail) so its parameter types and constraints resolve locally.
xal_mod_gen_tvs(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> case (al_car(Xs) =:= ':where') of
            true -> Acc;
            false -> case (al_pairp(al_car(Xs)) andalso is_atom(al_car(al_car(Xs)))) of
                true -> xal_mod_gen_tvs(al_cdr(Xs), al_put(Acc, string:lowercase(al_str(al_car(al_car(Xs)))), true));
                false -> case (is_atom(al_car(Xs)) andalso
                    (not al_null(al_car(Xs))) andalso
                    (not al_truthy(xal_sym_bang_p(al_car(Xs))))) of
                    true -> xal_mod_gen_tvs(al_cdr(Xs), al_put(Acc, string:lowercase(al_str(al_car(Xs))), true));
                    false -> xal_mod_gen_tvs(al_cdr(Xs), Acc)
                end
            end
        end
    end.

%% Flattens a module-scoped constrained generic `(def (f (a Ord)) ...)` or Wave-T15 `(def (f a b :where ...) ...)`:
%% the function name is qualified and every trait bound and constraint is resolved, so the trait passes see an
%% ordinary top-level generic over `m/ord`.
xal_mod_rw_generic_def(F, Env) ->
    Curmod = al_at(Env, 0),
    Hdr = al_car(al_cdr(F)),
    Fnm = al_car(Hdr),
    Wm = xal_mod_where_def_p(F),
    Env2 = xal_mod_env_with_tpset(Env, xal_mod_gen_tvs(al_cdr(Hdr), #{})),
    xal_let_ok(
        (a__n(xal_mod_check_no_slash_sym(Fnm, "constrained generic")))(nf(xal_mod_check_trait_name(Fnm, Curmod, Env, "constrained generic")), cr(xal_mod_rw_gen_hdr(al_cdr(Hdr), Env2, Wm, nil))),
        xal_let_ok(
            (pr(xal_mod_rw_params(al_nth(2, F), nil, Env2)))(),
            begin
                Lex0 = al_cdr(pr),
                Sig = xal_mod_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
                Hasret = al_at(Sig, 0),
                xal_let_ok(
                    (rr(
                        case al_truthy(Hasret) of
                            true -> xal_mod_rw_ret_sig(al_at(Sig, 1), Lex0, Env2);
                            false -> [true]
                        end
                    ))(br(xal_mod_rw_contracts_body(al_at(Sig, 4), Lex0, Env2, nil))),
                    begin
                        Withcap = case al_truthy(al_at(Sig, 2)) of
                            true -> al_cons(al_at(Sig, 3), br);
                            false -> br
                        end,
                        Nrest = case al_truthy(Hasret) of
                            true -> ['->' | al_cons(rr, Withcap)];
                            false -> Withcap
                        end,
                        [true | [al_car(F) | [al_cons(nf, cr) | al_cons(al_car(pr), Nrest)]]]
                    end
                )
            end
        )
    ).

%% True for a `def` whose generic header carries a Wave-T15 `:where` constraint tail.
xal_mod_where_def_p(F) ->
    case al_truthy(xal_proper_list_p(F)) of
        true ->
            case al_pairp(al_cdr(F)) of
                true ->
                    case al_pairp(al_car(al_cdr(F))) of
                        true ->
                            case al_truthy(xal_proper_list_p(al_car(al_cdr(F)))) of
                                true ->
                                    (is_atom(al_car(al_car(al_cdr(F)))) andalso
                                        (not al_null(al_car(al_car(al_cdr(F))))) andalso
                                        (not al_null(member(':where', al_cdr(al_car(al_cdr(F)))))));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True for a `def` whose header carries a `(tyvar Trait ...)` trait constraint.
xal_mod_constrained_def_p(F) ->
    case al_truthy(xal_proper_list_p(F)) of
        true ->
            case al_pairp(al_cdr(F)) of
                true ->
                    case al_pairp(al_car(al_cdr(F))) of
                        true ->
                            case al_truthy(xal_proper_list_p(al_car(al_cdr(F)))) of
                                true ->
                                    case is_atom(al_car(al_car(al_cdr(F)))) of
                                        true ->
                                            case (not al_null(al_car(al_car(al_cdr(F))))) of
                                                true ->
                                                    xal_t9c_has_constraint_p(al_cdr(al_car(al_cdr(F))));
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

%% Flattens `(module ...)` blocks and `(import ...)` forms into qualified top-level forms matching compiler semantics.
xal_mod_rw_top_list(Forms, Env, Stk, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true ->
            case (Stk =:= nil orelse Stk =:= []) of
                true -> al_cons(true, lists:reverse(Acc));
                false ->
                    Top = al_car(Stk),
                    xal_mod_rw_top_list(al_cdr(Top), al_car(Top), al_cdr(Stk), Acc)
            end;
        false ->
            F = al_car(Forms),
            Curmod = al_at(Env, 0),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F)))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "module") of
                        true -> Mname = string:lowercase(al_str(al_car(al_cdr(F)))),
                        Mrec = maps:get(Mname, al_at(Env, 6), nil),
                        Menv = al_vec([
                            Mname,
                            al_at(Mrec, 1),
                            al_at(Mrec, 2),
                            al_at(Mrec, 3),
                            #{},
                            #{},
                            al_at(Env, 6),
                            nil,
                            al_at(Env, 8)
                        ]),
                        xal_mod_rw_top_list(al_cdr(al_cdr(F)), Menv, al_cons(al_cons(Env, al_cdr(Forms)), Stk), Acc);
                        false -> case (Hn =:= "import") of
                            true -> xal_let_ok(
                                (ir(xal_mod_process_import(F, Curmod, al_at(Env, 1), al_at(Env, 4), al_at(Env, 5), al_at(Env, 6))))(),
                                begin
                                    Nenv = al_vec([
                                        Curmod,
                                        al_at(Env, 1),
                                        al_at(Env, 2),
                                        al_at(Env, 3),
                                        al_car(ir),
                                        al_cdr(ir),
                                        al_at(Env, 6),
                                        nil,
                                        al_at(Env, 8)
                                    ]),
                                    xal_mod_rw_top_list(al_cdr(Forms), Nenv, Stk, Acc)
                                end
                            );
                            false -> case (Hn =:= "export") of
                                true -> case (Curmod =:= nil orelse Curmod =:= []) of
                                    true -> xal_mod_rw_top_list(al_cdr(Forms), Env, Stk, al_cons(F, Acc));
                                    false -> xal_mod_rw_top_list(al_cdr(Forms), Env, Stk, Acc)
                                end;
                                false -> case (Hn =:= "type") of
                                    true -> case (not (al_truthy(xal_proper_list_p(F)) andalso (xal_proper_list_len(F) =:= 3))) of
                                        true -> al_cons(nil, "Type error: malformed type alias");
                                        false ->
                                            xal_let_ok(
                                                (hr(xal_parse_type_alias_header_checked(al_car(al_cdr(F)))))(),
                                                begin
                                                    Tpset = xal_mod_str_list_to_map(al_at(hr, 2), #{}),
                                                    Nhdr = xal_mod_rw_top_hdr(al_car(al_cdr(F)), Curmod),
                                                    xal_let_ok(
                                                        (tr(xal_mod_rw_type(al_nth(2, F), Tpset, Env)))(),
                                                        xal_mod_rw_top_list(al_cdr(Forms), Env, Stk, al_cons([type, Nhdr, tr], Acc))
                                                    )
                                                end
                                            )
                                    end;
                                    false -> case ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) of
                                        true -> case (al_truthy(xal_mod_where_def_p(F)) orelse al_truthy(xal_mod_constrained_def_p(F))) of
                                            true ->
                                                xal_let_ok(
                                                    (gr(xal_mod_rw_generic_def(F, Env)))(),
                                                    xal_mod_rw_top_list(al_cdr(Forms), Env, Stk, al_cons(gr, Acc))
                                                );
                                            false ->
                                                xal_let_ok(
                                                    (dr(xal_mod_rw_def_form(F, Env)))(),
                                                    xal_mod_rw_top_list(al_cdr(Forms), Env, Stk, al_cons(dr, Acc))
                                                )
                                        end;
                                        false -> case ((Hn =:= "law") orelse (Hn =:= "bidi-law") orelse (Hn =:= "verify-theorem")) of
                                            true -> xal_let_ok(
                                                (lr(xal_mod_rw_law_form(F, Env)))(),
                                                xal_mod_rw_top_list(al_cdr(Forms), Env, Stk, al_cons(lr, Acc))
                                            );
                                            false -> case (Hn =:= "trait") of
                                                true -> xal_let_ok(
                                                    (tr(xal_mod_rw_trait_form(F, Env)))(),
                                                    xal_mod_rw_top_list(al_cdr(Forms), Env, Stk, al_cons(tr, Acc))
                                                );
                                                false -> case (Hn =:= "impl") of
                                                    true -> xal_let_ok(
                                                        (ir(xal_mod_rw_impl_form(F, Env)))(),
                                                        xal_mod_rw_top_list(al_cdr(Forms), Env, Stk, al_cons(ir, Acc))
                                                    );
                                                    false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
                                                        true -> Hdr = case al_pairp(al_cdr(F)) of
                                                            true -> xal_parse_type_header(al_car(al_cdr(F)));
                                                            false -> nil
                                                        end,
                                                        case (Hdr =:= nil orelse Hdr =:= []) of
                                                            true -> al_cons(nil, "Module error: invalid struct definition");
                                                            false ->
                                                                Tparams = al_at(Hdr, 2),
                                                                Tpset_1 = xal_mod_str_list_to_map(Tparams, #{}),
                                                                AllTm = xal_mod_all_types_env(Env),
                                                                SymTm = xal_mod_to_sym_tmap(maps:keys(AllTm), AllTm, #{}),
                                                                Fields = xal_defstruct_raw_fields_with(al_cdr(al_cdr(F)), SymTm, Tparams),
                                                                Nhdr_1 = xal_mod_rw_top_hdr(al_car(al_cdr(F)), Curmod),
                                                                xal_let_ok(
                                                                    (fr(xal_mod_rw_struct_fields(Fields, Tpset_1, Env, nil)))(),
                                                                    xal_mod_rw_top_list(al_cdr(Forms), Env, Stk, al_cons([al_car(F) | al_cons(Nhdr_1, fr)], Acc))
                                                                )
                                                        end;
                                                        false -> case (Hn =:= "data") of
                                                            true -> Hdr_1 = case al_pairp(al_cdr(F)) of
                                                                true -> xal_parse_type_header(al_car(al_cdr(F)));
                                                                false -> nil
                                                            end,
                                                            case (Hdr_1 =:= nil orelse Hdr_1 =:= []) of
                                                                true -> al_cons(nil, "Module error: invalid data definition");
                                                                false ->
                                                                    Tpset_2 = xal_mod_str_list_to_map(al_at(Hdr_1, 2), #{}),
                                                                    Nhdr_2 = xal_mod_rw_top_hdr(al_car(al_cdr(F)), Curmod),
                                                                    xal_let_ok(
                                                                        (vr(xal_mod_rw_data_vars(al_cdr(al_cdr(F)), Curmod, Tpset_2, Env, nil)))(),
                                                                        xal_mod_rw_top_list(al_cdr(Forms), Env, Stk, al_cons([data | al_cons(Nhdr_2, vr)], Acc))
                                                                    )
                                                            end;
                                                            false -> case (Hn =:= "defvar") of
                                                                true -> case (not (xal_proper_list_len(F) =:= 3)) of
                                                                    true -> xal_mod_rw_top_list(al_cdr(Forms), Env, Stk, al_cons(F, Acc));
                                                                    false ->
                                                                        Nv = case (Curmod =:= nil orelse Curmod =:= []) of
                                                                            true -> al_car(al_cdr(F));
                                                                            false -> al_sym((Curmod ++ "/" ++ string:lowercase(al_str(al_car(al_cdr(F))))))
                                                                        end,
                                                                        xal_let_ok(
                                                                            (rr(xal_mod_rw_expr(al_nth(2, F), nil, Env)))(),
                                                                            xal_mod_rw_top_list(al_cdr(Forms), Env, Stk, al_cons([al_car(F), Nv, rr], Acc))
                                                                        )
                                                                end;
                                                                false -> xal_let_ok(
                                                                    (er(xal_mod_rw_expr(F, nil, Env)))(),
                                                                    xal_mod_rw_top_list(al_cdr(Forms), Env, Stk, al_cons(er, Acc))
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
                    end;
                false ->
                    xal_let_ok(
                        (er(xal_mod_rw_expr(F, nil, Env)))(),
                        xal_mod_rw_top_list(al_cdr(Forms), Env, Stk, al_cons(er, Acc))
                    )
            end
    end.

%% Top-level module flattener: collects modules, checks import cycles, validates exports, and rewrites all forms.
xal_expand_modules(Forms) ->
    case (not al_truthy(xal_mod_has_forms_p(Forms))) of
        true -> al_cons(true, Forms);
        false ->
            TopSymTmap = xal_mod_collect_body_tnames(Forms, #{}),
            xal_let_ok(
                (col(xal_mod_collect_loop(Forms, TopSymTmap, #{}, nil, #{}, #{}, #{})))(a__cyc(xal_mod_check_cycles(al_at(col, 1), al_at(col, 0)))),
                begin
                    Env0 = al_vec([
                        nil,
                        al_at(col, 2),
                        al_at(col, 3),
                        al_at(col, 4),
                        #{},
                        #{},
                        al_at(col, 0),
                        nil,
                        al_at(col, 3)
                    ]),
                    xal_mod_rw_top_list(Forms, Env0, nil, nil)
                end
            )
    end.

%% True for an exact borrow head name (lowercased), never a prefix: `&rest` and `&open` are not borrows.
% -spec xal_t18c_lean_bor_head_p(any()) -> boolean().
xal_t18c_lean_bor_head_p(S) ->
    (is_list(S) andalso
        ((S =:= "&vec") orelse
            (S =:= "&map") orelse
            (S =:= "&record") orelse
            (S =:= "&strbuf") orelse
            (S =:= "&i64-vec") orelse
            (S =:= "&f64-vec") orelse
            (S =:= "&f32-vec") orelse
            (S =:= "&i32-vec") orelse
            (S =:= "&u8-vec"))).

%% The base type of a borrow type (`(&vec T)` -> `(vec T)`, `&strbuf` -> `strbuf`); any other type unchanged.
xal_t18c_lean_erase_type(Ty) ->
    case (is_atom(Ty) andalso
        (not (Ty =:= nil orelse Ty =:= [])) andalso
        al_truthy(xal_t18c_lean_bor_head_p(string:lowercase(al_str(Ty))))) of
        true -> al_sym(al_sub(al_str(Ty), 1, al_len(al_str(Ty))));
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso
            is_atom(al_car(Ty)) andalso
            (not al_null(al_car(Ty))) andalso
            al_truthy(xal_t18c_lean_bor_head_p(string:lowercase(al_str(al_car(Ty)))))) of
            true -> al_cons(al_sym(al_sub(al_str(al_car(Ty)), 1, al_len(al_str(al_car(Ty))))), al_cdr(Ty));
            false -> Ty
        end
    end.

%% Reverses `acc` in front of an (improper) tail.
xal_t18c_lean_rev_tail(Acc, Tail) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> Tail;
        false -> xal_t18c_lean_rev_tail(al_cdr(Acc), al_cons(al_car(Acc), Tail))
    end.

%% A parameter list with the top-level type of every `(name Type ...)` parameter erased.
xal_t18c_lean_erase_params(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> xal_t18c_lean_rev_tail(Acc, Ps);
        false ->
            P = al_car(Ps),
            xal_t18c_lean_erase_params(
                al_cdr(Ps),
                al_cons(case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                    true -> [al_car(P) | al_cons(xal_t18c_lean_erase_type(al_car(al_cdr(P))), al_cdr(al_cdr(P)))];
                    false -> P
                end, Acc)
            )
    end.

%% One top-level form with borrow parameter types erased (`def` / `def-` and long forms; `module` bodies).
xal_t18c_lean_erase_form(F) ->
    case (not ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        (not al_null(al_car(F))) andalso
        al_pairp(al_cdr(F)))) of
        true -> F;
        false ->
            H = string:lowercase(al_str(al_car(F))),
            case (((H =:= "def") orelse (H =:= "def-") orelse (H =:= "defun") orelse (H =:= "defun-local")) andalso
                al_pairp(al_cdr(al_cdr(F)))) of
                true -> [al_car(F) | [al_car(al_cdr(F)) | al_cons(xal_t18c_lean_erase_params(al_car(al_cdr(al_cdr(F))), nil), al_cdr(al_cdr(al_cdr(F))))]];
                false -> case (H =:= "module") of
                    true -> [al_car(F) | al_cons(al_car(al_cdr(F)), xal_t18c_lean_erase_forms(al_cdr(al_cdr(F)), nil))];
                    false -> F
                end
            end
    end.

%% Every top-level form with borrow parameter types erased.
xal_t18c_lean_erase_forms(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> xal_t18c_lean_rev_tail(Acc, Forms);
        false -> xal_t18c_lean_erase_forms(al_cdr(Forms), al_cons(xal_t18c_lean_erase_form(al_car(Forms)), Acc))
    end.

%% Self-test source using `&` borrow parameters (`bor` t) or the same program with plain base types (`bor` nil).
% -spec xal_t18c_lean_st_src(boolean()) -> string().
xal_t18c_lean_st_src(Bor) ->
    ("(def rd ((v " ++ case al_truthy(Bor) of
    true -> "(&vec i64)";
    false -> "(vec i64)"
end ++ ") (m " ++ case al_truthy(Bor) of
    true -> "(&map str i64)";
    false -> "(map str i64)"
end ++ ")) -> i64\n" ++ "  (+ (len v) (map-get-or m \"k\" 0)))\n" ++ "(def- tot ((v " ++ case al_truthy(Bor) of
    true -> "(&vec i64)";
    false -> "(vec i64)"
end ++ ") (i i64) (acc i64)) -> i64\n" ++ "  (if (>= i (len v)) acc (tot v (+ i 1) (+ acc 1))))\n").

%% Wave-T18 self-check: extracting a program with `&` borrow parameters gives byte-identical Lean to the same program
%% with plain base types (the erasure is exact), and a borrow type outside a parameter fails closed.
% !caps: !io
% -spec xal_st_t18c_lean_erasure() -> boolean().
xal_st_t18c_lean_erasure() ->
    Pb = xal_parse_lisp_guarded(xal_t18c_lean_st_src(true)),
    Pp = xal_parse_lisp_guarded(xal_t18c_lean_st_src(nil)),
    Pf = xal_parse_lisp_guarded("(struct S (a (&vec i64)))\n(def f ((s S)) -> i64 1)\n"),
    Ok = case al_truthy(al_car(Pb)) of
        true ->
            case al_truthy(al_car(Pp)) of
                true ->
                    case al_truthy(al_car(Pf)) of
                        true ->
                            begin
                                {values, Ok1, R1, _D1, _L1} = xal_translate_program_roots(xal_t18c_lean_erase_forms(al_cdr(Pb), nil), "T18c", nil, nil),
                                {values, Ok2, R2, _D2, _L2} = xal_translate_program_roots(al_cdr(Pp), "T18c", nil, nil),
                                {values, Ok3, _R3, _D3, _L3} = xal_translate_program_roots(xal_t18c_lean_erase_forms(al_cdr(Pf), nil), "T18c", nil, nil),
                                case al_truthy(Ok1) of
                                    true ->
                                        case al_truthy(Ok2) of
                                            true ->
                                                ((R1 =:= R2) andalso (Ok3 =:= nil orelse Ok3 =:= []));
                                            false -> nil
                                        end;
                                    false -> nil
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    print(
        (case al_truthy(Ok) of
            true -> "[PASS] ";
            false -> "[FAIL] "
        end ++ "Wave-T18 & borrow erasure: borrow program extracts byte-identically to its base-type twin; a borrow field fails closed")
    ),
    Ok.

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

