% [Alien pure view (erlang) | 129 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xal_ta_expand_type_budget/6, xal_ta_expand_type/5, xal_ta_expand_params/5, xal_ta_expand_let_binds/5, xal_ta_expand_mv_binders/5, xal_ta_expand_cond_cls/5, xal_ta_expand_case_cls/5, xal_ta_expand_match_cls/5, xal_ta_expand_expr_list/5, xal_ta_expand_expr/4, xal_ta_expand_struct_fields/5, xal_ta_expand_data_vars/5, xal_ta_collect_loop/6, xal_ta_validate_all/4, xal_ta_rw_forms_loop/5, xal_has_sym_loop/2, xal_has_norm_type_sym_loop/1, xal_expand_type_aliases/1, xal_verify_purity_with_parsed/6, xal_modeled_name_conflict/1, xal_verify_purity_and_parse/1, xal_verify_purity_loop/1, xal_reg_variants_loop/4, xal_reg_struct_ops_fields/5, xal_reg_struct_ops/2, xal_collect_parsed_loop/10, xal_add_uniq/2, xal_collect_calls_loop/3, xal_build_callgraph_loop/3, xal_build_noself_cg_loop/3, xal_scc_trim/2, xal_scc_close/4, xal_scc_scan/7, xal_scc_nonterminal_edge_p/2, xal_find_cycles_loop/4, xal_find_cycles/2, xal_deps_ready_p/3, xal_topo_pick/5, xal_topo_sort_loop/5, xal_build_allowed_map/2, xal_topo_sort/2, xal_check_dup_variants_in_vs/3, xal_check_dup_tdecls_loop/3, xal_tdecl_name/1, xal_build_tdecl_name_map/2, xal_collect_ty_deps/4, xal_collect_tylist_deps/4, xal_collect_variants_deps/4, xal_build_tdecl_deps/3, xal_tdecl_topo_pick/5, xal_tdecl_topo_sort_loop/5, xal_topo_sort_tdecls/1, xal_fx_mod_const/0, xal_fx_half_const/0, xal_div_op_p/1, xal_fx_div_op_p/1, xal_zero_lit_p/2, xal_nonzero_lit_p/2, xal_int_bin_only_op_p/1, xal_int_arith_op_p/1, xal_int_cmp_op_p/1, xal_pure_int_cond_p/2, xal_pure_int_args_p/2, xal_pure_int_binds_p/3, xal_bind_names/2, xal_pure_int_expr_p/2, xal_defun_pure_int_p/1, xal_lean_keyword_p/1, xal_is_ident_char/1, xal_san_char/1, xal_san_loop/5, xal_lean_ident/1, xal_var_encode_loop/5, xal_lean_var/1, xal_esc_loop/5, xal_lean_str/1, xal_data_tag/2, xal_lean_int/1, xal_aval_ctor_pats/0, xal_decaval_fragments/2, xal_decaval_offdiag_inner/3, xal_decaval_offdiag_loop/3, xal_emit_decaval_offdiag/0, xal_emit_prelude_body/0, xal_emit_prelude/1, xal_emit_prelude_standalone/0, xal_emit_prelude_open/1, xal_emit_prelude_exports/0, xal_emit_prelude_import/1, xal_tenv_smap/1, xal_tenv_dmap/1, xal_tenv_vmap/1, xal_tenv_sop/1, xal_tenv_rmap/1, xal_tenv_with_rmap/2, xal_emit_datum_list/2, xal_emit_datum/1, xal_emit_expr_list/6, xal_fold_left/3, xal_fold_right_rev/3, xal_emit_progn/5, xal_emit_and/5, xal_emit_or/5, xal_emit_cond_default_p/4, xal_emit_cond/5]).

%% Expands type aliases in one type expression with a shared step/node budget, rejecting cycles, arity errors, and DoS blowups.
xal_ta_expand_type_budget(Ty, Taenv, Subst, Active, Depth, Budget) ->
    Amap = case (is_list(Taenv) andalso Taenv =/= []) of
        true -> al_car(Taenv);
        false -> Taenv
    end,
    Tmap = case (is_list(Taenv) andalso Taenv =/= []) of
        true -> al_cdr(Taenv);
        false -> nil
    end,
    case (Budget =< 0) of
        true -> al_cons(nil, "Type error: type alias expansion limit exceeded");
        false -> case (Depth =< 0) of
            true -> al_cons(nil, "Type error: type alias expansion depth exceeded");
            false -> case (Ty =:= nil orelse Ty =:= []) of
                true -> [true | al_cons(nil, al_wrap((Budget - 1)))];
                false -> case is_atom(Ty) of
                    true -> B1 = al_wrap((Budget - 1)),
                    case ((not (Subst =:= nil orelse Subst =:= [])) andalso maps:is_key(Ty, Subst)) of
                        true -> Val = maps:get(Ty, Subst, nil),
                        B2 = xal_ta_charge_size([Val], B1),
                        case (B2 < 0) of
                            true -> al_cons(nil, "Type error: type alias expansion limit exceeded");
                            false -> [true | al_cons(Val, B2)]
                        end;
                        false -> case ((not (Amap =:= nil orelse Amap =:= [])) andalso maps:is_key(Ty, Amap)) of
                            true -> Arec = maps:get(Ty, Amap, nil),
                            Atps = al_at(Arec, 1),
                            Atarget = al_at(Arec, 2),
                            case (not (Atps =:= nil orelse Atps =:= [])) of
                                true -> al_cons(nil, ("Type error: type alias " ++ al_str(Ty) ++ " expects " ++ al_str(xal_proper_list_len(Atps)) ++ " type arguments, got 0"));
                                false -> case maps:is_key(Ty, Active) of
                                    true -> al_cons(nil, ("Type error: cyclic type alias involving " ++ al_str(Ty)));
                                    false -> xal_ta_expand_type_budget(Atarget, Taenv, #{}, al_put(Active, Ty, true), al_wrap((Depth - 1)), B1)
                                end
                            end;
                            false -> [true | al_cons(Ty, B1)]
                        end
                    end;
                    false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                        al_truthy(xal_proper_list_p(Ty)) andalso
                        is_atom(al_car(Ty)) andalso
                        (not al_null(al_car(Ty))) andalso
                        (not al_truthy(xaln_tag_p(Ty, true)))) of
                        true -> Hd = al_car(Ty),
                        Args = al_cdr(Ty),
                        N = xal_proper_list_len(Args),
                        S = xal_unbang_type_str(Hd),
                        B1_1 = al_wrap((Budget - 1)),
                        case ((Hd =:= quote) orelse al_truthy(xal_t18_ctr_type_p(Ty))) of
                            true -> [true | al_cons(Ty, B1_1)];
                            false -> case al_truthy(xal_t14_ref_type_p(Ty)) of
                                true -> xal_let_ok(
                                    (er(xal_ta_expand_type_budget(al_car(al_cdr(Ty)), Taenv, Subst, Active, Depth, B1_1)))(),
                                    [true | al_cons([Hd | al_cons(al_car(er), al_cdr(al_cdr(Ty)))], al_cdr(er))]
                                );
                                false -> case (S =:= "?") of
                                    true -> case (not (N =:= 1)) of
                                        true -> al_cons(nil, ("Type error: nullable type ? expects 1 type argument, got " ++ al_str(N)));
                                        false ->
                                            xal_let_ok(
                                                (er(xal_ta_expand_type_budget(al_car(Args), Taenv, Subst, Active, Depth, B1_1)))(),
                                                [true | al_cons(xal_ta_make_opt(al_car(er)), al_cdr(er))]
                                            )
                                    end;
                                    false -> case (S =:= "pid") of
                                        true -> case (not (N =:= 1)) of
                                            true -> al_cons(nil, ("Type error: pid type expects 1 type argument, got " ++ al_str(N)));
                                            false ->
                                                xal_let_ok(
                                                    (er(xal_ta_expand_type_budget(al_car(Args), Taenv, Subst, Active, Depth, B1_1)))(),
                                                    [true | al_cons([pid, al_car(er)], al_cdr(er))]
                                                )
                                        end;
                                        false -> case (S =:= "or") of
                                            true -> case (N < 2) of
                                                true -> al_cons(nil, ("Type error: union type or expects at least 2 type arguments, got " ++ al_str(N)));
                                                false ->
                                                    xal_let_ok(
                                                        (eargs(xal_ta_expand_type_list_budget(Args, Taenv, Subst, Active, Depth, B1_1, nil)))(flat(xal_ta_flatten_or(al_car(eargs), nil, nil))),
                                                        begin
                                                            HasNil = al_car(flat),
                                                            Mems = al_cdr(flat),
                                                            case (Mems =:= nil orelse Mems =:= []) of
                                                                true -> al_cons(nil, "Type error: union type or cannot contain only nil");
                                                                false -> case al_truthy(HasNil) of
                                                                    true -> case al_null(al_cdr(Mems)) of
                                                                        true -> [true | al_cons(xal_ta_make_opt(al_car(Mems)), al_cdr(eargs))];
                                                                        false -> [true | al_cons(['?', al_cons('or', Mems)], al_cdr(eargs))]
                                                                    end;
                                                                    false -> case al_null(al_cdr(Mems)) of
                                                                        true -> [true | al_cons(al_car(Mems), al_cdr(eargs))];
                                                                        false -> [true | al_cons(al_cons('or', Mems), al_cdr(eargs))]
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    )
                                            end;
                                            false -> case (S =:= "tuple") of
                                                true -> case (N < 1) of
                                                    true -> al_cons(nil, "Type error: tuple type expects at least 1 type argument");
                                                    false ->
                                                        xal_let_ok(
                                                            (eargs(xal_ta_expand_type_list_budget(Args, Taenv, Subst, Active, Depth, B1_1, nil)))(),
                                                            [true | al_cons(al_cons(Hd, al_car(eargs)), al_cdr(eargs))]
                                                        )
                                                end;
                                                false -> case (S =:= "values") of
                                                    true -> case (N < 1) of
                                                        true -> al_cons(nil, "Type error: values type expects at least 1 type argument");
                                                        false ->
                                                            xal_let_ok(
                                                                (eargs(xal_ta_expand_type_list_budget(Args, Taenv, Subst, Active, Depth, B1_1, nil)))(),
                                                                [true | al_cons(al_cons(Hd, al_car(eargs)), al_cdr(eargs))]
                                                            )
                                                    end;
                                                    false -> case (S =:= "future") of
                                                        true -> case (not (N =:= 1)) of
                                                            true -> al_cons(nil, ("Type error: future type expects 1 type argument, got " ++ al_str(N)));
                                                            false ->
                                                                xal_let_ok(
                                                                    (er(xal_ta_expand_type_budget(al_car(Args), Taenv, Subst, Active, Depth, B1_1)))(),
                                                                    [true | al_cons([Hd, al_car(er)], al_cdr(er))]
                                                                )
                                                        end;
                                                        false -> case ((S =:= "fn") orelse (S =:= "function")) of
                                                            true -> case (((N =:= 2) orelse (N =:= 3)) andalso al_truthy(xal_proper_list_p(al_car(Args)))) of
                                                                true ->
                                                                    xal_let_ok(
                                                                        (ep(xal_ta_expand_type_list_budget(al_car(Args), Taenv, Subst, Active, Depth, B1_1, nil)))(er(xal_ta_expand_type_budget(al_car(al_cdr(Args)), Taenv, Subst, Active, Depth, al_cdr(ep)))),
                                                                        case (N =:= 2) of
                                                                            true -> [true | al_cons([Hd, al_car(ep), al_car(er)], al_cdr(er))];
                                                                            false ->
                                                                                Se = xal_ta_subst_eff(al_nth(2, Args), Subst),
                                                                                B2_1 = xal_ta_charge_size([Se], al_cdr(er)),
                                                                                case (B2_1 < 0) of
                                                                                    true -> al_cons(nil, "Type error: type alias expansion limit exceeded");
                                                                                    false -> [true | al_cons([Hd, al_car(ep), al_car(er), Se], B2_1)]
                                                                                end
                                                                        end
                                                                    );
                                                                false -> al_cons(nil, ("Type error: malformed function type " ++ format_sexp(Ty)))
                                                            end;
                                                            false -> case ((not (Subst =:= nil orelse Subst =:= [])) andalso maps:is_key(Hd, Subst)) of
                                                                true -> al_cons(nil, ("Type error: type parameter " ++ al_str(Hd) ++ " cannot take type arguments"));
                                                                false -> case ((not (Amap =:= nil orelse Amap =:= [])) andalso maps:is_key(Hd, Amap)) of
                                                                    true -> Arec_1 = maps:get(Hd, Amap, nil),
                                                                    Atps_1 = al_at(Arec_1, 1),
                                                                    Atarget_1 = al_at(Arec_1, 2),
                                                                    Expected = xal_proper_list_len(Atps_1),
                                                                    case (Expected =:= 0) of
                                                                        true -> al_cons(nil, ("Type error: type alias " ++ al_str(Hd) ++ " takes no type arguments"));
                                                                        false -> case (not (N =:= Expected)) of
                                                                            true -> al_cons(nil, ("Type error: type alias " ++ al_str(Hd) ++ " expects " ++ al_str(Expected) ++ " type arguments, got " ++ al_str(N)));
                                                                            false -> case maps:is_key(Hd, Active) of
                                                                                true -> al_cons(nil, ("Type error: cyclic type alias involving " ++ al_str(Hd)));
                                                                                false -> xal_let_ok(
                                                                                    (eargs(
                                                                                        xal_ta_expand_app_args_budget(
                                                                                            Args,
                                                                                            xal_tmap_entry_from_params(Atps_1),
                                                                                            Taenv,
                                                                                            Subst,
                                                                                            Active,
                                                                                            al_wrap((Depth - 1)),
                                                                                            B1_1,
                                                                                            nil
                                                                                        )
                                                                                    ))(),
                                                                                    begin
                                                                                        Subst2 = xal_ta_bind_subst(Atps_1, al_car(eargs), #{}),
                                                                                        xal_ta_expand_type_budget(
                                                                                            Atarget_1,
                                                                                            Taenv,
                                                                                            Subst2,
                                                                                            al_put(Active, Hd, true),
                                                                                            al_wrap((Depth - 1)),
                                                                                            al_cdr(eargs)
                                                                                        )
                                                                                    end
                                                                                )
                                                                            end
                                                                        end
                                                                    end;
                                                                    false -> Ent = case (Tmap =:= nil orelse Tmap =:= []) of
                                                                        true -> nil;
                                                                        false -> maps:get(Hd, Tmap, nil)
                                                                    end,
                                                                    case ((is_list(Ent) andalso Ent =/= []) andalso (N =:= xal_proper_list_len(Ent))) of
                                                                        true ->
                                                                            xal_let_ok(
                                                                                (eargs(xal_ta_expand_app_args_budget(Args, Ent, Taenv, Subst, Active, Depth, B1_1, nil)))(),
                                                                                [true | al_cons(al_cons(Hd, xal_t14_store_adt_args(Hd, al_car(eargs), Amap)), al_cdr(eargs))]
                                                                            );
                                                                        false ->
                                                                            xal_let_ok(
                                                                                (eargs(xal_ta_expand_type_list_budget(Args, Taenv, Subst, Active, Depth, B1_1, nil)))(),
                                                                                [true | al_cons(al_cons(Hd, al_car(eargs)), al_cdr(eargs))]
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
                        false -> [true | al_cons(Ty, al_wrap((Budget - 1)))]
                    end
                end
            end
        end
    end.

%% Expands type aliases in one type expression under a fresh 4096-node expansion budget.
xal_ta_expand_type(Ty, Amap, Subst, Active, Depth) ->
    xal_let_ok(
        (r(xal_ta_expand_type_budget(Ty, Amap, Subst, Active, Depth, 4096)))(),
        al_cons(true, al_car(r))
    ).

%% Expands type aliases across parameter annotations and refinement predicates of a function or lambda header.
xal_ta_expand_params(Ps, Amap, Subst, Depth, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> al_cons(true, xal_append_fast(lists:reverse(Acc), Ps));
            false -> P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso
                al_truthy(xal_proper_list_p(P)) andalso
                (xal_proper_list_len(P) =:= 2) andalso
                is_atom(al_car(P))) of
                true -> xal_let_ok(
                    (et(xal_ta_expand_type(al_car(al_cdr(P)), Amap, Subst, #{}, Depth)))(),
                    xal_ta_expand_params(al_cdr(Ps), Amap, Subst, Depth, al_cons([al_car(P), et], Acc))
                );
                false -> case ((is_list(P) andalso P =/= []) andalso
                    al_truthy(xal_proper_list_p(P)) andalso
                    (xal_proper_list_len(P) =:= 3) andalso
                    is_atom(al_car(P))) of
                    true -> xal_let_ok(
                        (et(xal_ta_expand_type(al_car(al_cdr(P)), Amap, Subst, #{}, Depth)))(ep(xal_ta_expand_expr(al_nth(2, P), Amap, Subst, Depth))),
                        xal_ta_expand_params(al_cdr(Ps), Amap, Subst, Depth, al_cons([al_car(P), et, ep], Acc))
                    );
                    false -> xal_ta_expand_params(al_cdr(Ps), Amap, Subst, Depth, al_cons(P, Acc))
                end
            end
        end
    end.

%% Expands type aliases inside typed `let`/`let*`/`par-let` bindings and their initializer expressions.
xal_ta_expand_let_binds(Bnds, Amap, Subst, Depth, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso
                al_truthy(xal_proper_list_p(B)) andalso
                (xal_proper_list_len(B) =:= 2)) of
                true ->
                    Lhs = al_car(B),
                    Rhs = al_car(al_cdr(B)),
                    xal_let_ok(
                        (elhs(
                            case ((is_list(Lhs) andalso Lhs =/= []) andalso
                                al_truthy(xal_proper_list_p(Lhs)) andalso
                                (xal_proper_list_len(Lhs) =:= 2) andalso
                                is_atom(al_car(Lhs))) of
                                true ->
                                    xal_let_ok(
                                        (et(xal_ta_expand_type(al_car(al_cdr(Lhs)), Amap, Subst, #{}, Depth)))(),
                                        [true | [al_car(Lhs), et]]
                                    );
                                false -> al_cons(true, Lhs)
                            end
                        ))(erhs(xal_ta_expand_expr(Rhs, Amap, Subst, Depth))),
                        xal_ta_expand_let_binds(al_cdr(Bnds), Amap, Subst, Depth, al_cons([elhs, erhs], Acc))
                    );
                false -> xal_ta_expand_let_binds(al_cdr(Bnds), Amap, Subst, Depth, al_cons(B, Acc))
            end
    end.

%% Expands type aliases inside typed `bind`/`mv-let` binder lists while leaving bare variable symbols intact.
xal_ta_expand_mv_binders(Bnds, Amap, Subst, Depth, Acc) ->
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
                        (et(xal_ta_expand_type(al_car(al_cdr(B)), Amap, Subst, #{}, Depth)))(),
                        xal_ta_expand_mv_binders(al_cdr(Bnds), Amap, Subst, Depth, al_cons([al_car(B), et], Acc))
                    );
                false -> xal_ta_expand_mv_binders(al_cdr(Bnds), Amap, Subst, Depth, al_cons(B, Acc))
            end
    end.

%% Expands type annotations nested inside `cond` clause tests and bodies.
xal_ta_expand_cond_cls(Cls, Amap, Subst, Depth, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xal_proper_list_p(Cl))) of
                true ->
                    xal_let_ok(
                        (ecl(xal_ta_expand_expr_list(Cl, Amap, Subst, Depth, nil)))(),
                        xal_ta_expand_cond_cls(al_cdr(Cls), Amap, Subst, Depth, al_cons(ecl, Acc))
                    );
                false -> xal_ta_expand_cond_cls(al_cdr(Cls), Amap, Subst, Depth, al_cons(Cl, Acc))
            end
    end.

%% Expands type annotations nested inside `case` clause bodies while leaving datum keys intact.
xal_ta_expand_case_cls(Cls, Amap, Subst, Depth, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso
                al_truthy(xal_proper_list_p(Cl)) andalso
                al_pairp(al_cdr(Cl))) of
                true ->
                    xal_let_ok(
                        (eb(xal_ta_expand_expr_list(al_cdr(Cl), Amap, Subst, Depth, nil)))(),
                        xal_ta_expand_case_cls(al_cdr(Cls), Amap, Subst, Depth, al_cons(al_cons(al_car(Cl), eb), Acc))
                    );
                false -> xal_ta_expand_case_cls(al_cdr(Cls), Amap, Subst, Depth, al_cons(Cl, Acc))
            end
    end.

%% Expands type annotations nested inside `match` `:when` guards and arm bodies while preserving patterns.
xal_ta_expand_match_cls(Cls, Amap, Subst, Depth, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Cl = al_car(Cls),
            Sr = xal_split_match_clause(Cl),
            case al_null(al_at(Sr, 0)) of
                true -> xal_ta_expand_match_cls(al_cdr(Cls), Amap, Subst, Depth, al_cons(Cl, Acc));
                false ->
                    Pat = al_at(Sr, 1),
                    Hasg = al_at(Sr, 2),
                    Guard = al_at(Sr, 3),
                    Body = al_at(Sr, 4),
                    xal_let_ok(
                        (eg(
                            case al_truthy(Hasg) of
                                true -> xal_ta_expand_expr(Guard, Amap, Subst, Depth);
                                false -> [true]
                            end
                        ))(eb(xal_ta_expand_expr_list(Body, Amap, Subst, Depth, nil))),
                        begin
                            Ncl = case al_truthy(Hasg) of
                                true -> [Pat | [':when' | al_cons(eg, eb)]];
                                false -> al_cons(Pat, eb)
                            end,
                            xal_ta_expand_match_cls(al_cdr(Cls), Amap, Subst, Depth, al_cons(Ncl, Acc))
                        end
                    )
            end
    end.

%% Expands type aliases across a list of expressions.
xal_ta_expand_expr_list(Xs, Amap, Subst, Depth, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xal_let_ok(
                (ex(xal_ta_expand_expr(al_car(Xs), Amap, Subst, Depth)))(),
                xal_ta_expand_expr_list(al_cdr(Xs), Amap, Subst, Depth, al_cons(ex, Acc))
            )
    end.

%% Recursively expands type aliases inside typed `let`/`lambda` annotations within an expression without altering quoted datums.
xal_ta_expand_expr(Expr, Amap, Subst, Depth) ->
    case ((not (is_list(Expr) andalso Expr =/= [])) orelse (not al_truthy(xal_proper_list_p(Expr)))) of
        true -> al_cons(true, Expr);
        false -> case (not is_atom(al_car(Expr))) of
            true -> xal_ta_expand_expr_list(Expr, Amap, Subst, Depth, nil);
            false -> Hd = al_car(Expr),
            Args = al_cdr(Expr),
            case ((Hd =:= quote) orelse (Hd =:= '__xa_vec_lit')) of
                true -> al_cons(true, Expr);
                false -> case (((Hd =:= 'let') orelse (Hd =:= 'let*') orelse (Hd =:= 'par-let')) andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    al_truthy(xal_proper_list_p(al_car(Args)))) of
                    true -> xal_let_ok(
                        (eb(xal_ta_expand_let_binds(al_car(Args), Amap, Subst, Depth, nil)))(ebd(xal_ta_expand_expr_list(al_cdr(Args), Amap, Subst, Depth, nil))),
                        [true | [Hd | al_cons(eb, ebd)]]
                    );
                    false -> case (((Hd =:= 'mv-let') orelse (Hd =:= bind)) andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        al_pairp(al_cdr(Args))) of
                        true -> xal_let_ok(
                            (eb(
                                case al_truthy(xal_proper_list_p(al_car(Args))) of
                                    true -> xal_ta_expand_mv_binders(al_car(Args), Amap, Subst, Depth, nil);
                                    false -> al_cons(true, al_car(Args))
                                end
                            ))(ep(xal_ta_expand_expr(al_car(al_cdr(Args)), Amap, Subst, Depth)), ebd(xal_ta_expand_expr_list(al_cdr(al_cdr(Args)), Amap, Subst, Depth, nil))),
                            [true | [Hd | [eb | al_cons(ep, ebd)]]]
                        );
                        false -> case ((Hd =:= lambda) andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            al_truthy(xal_proper_list_p(al_car(Args)))) of
                            true -> xal_let_ok(
                                (ep(xal_ta_expand_params(al_car(Args), Amap, Subst, Depth, nil)))(),
                                begin
                                    Rest = al_cdr(Args),
                                    case ((is_list(Rest) andalso Rest =/= []) andalso
                                        al_truthy(xal_arrow_sym_p(al_car(Rest))) andalso
                                        al_pairp(al_cdr(Rest)) andalso
                                        al_pairp(al_cdr(al_cdr(Rest)))) of
                                        true ->
                                            xal_let_ok(
                                                (ert(xal_ta_expand_type(al_car(al_cdr(Rest)), Amap, Subst, #{}, Depth)))(ebd(xal_ta_expand_expr_list(al_cdr(al_cdr(Rest)), Amap, Subst, Depth, nil))),
                                                [true | [Hd | [ep | [al_car(Rest) | al_cons(ert, ebd)]]]]
                                            );
                                        false ->
                                            xal_let_ok(
                                                (ebd(xal_ta_expand_expr_list(Rest, Amap, Subst, Depth, nil)))(),
                                                [true | [Hd | al_cons(ep, ebd)]]
                                            )
                                    end
                                end
                            );
                            false -> case (Hd =:= 'cond') of
                                true -> xal_let_ok((ec(xal_ta_expand_cond_cls(Args, Amap, Subst, Depth, nil)))(), [true | al_cons(Hd, ec)]);
                                false -> case ((Hd =:= 'case') andalso (is_list(Args) andalso Args =/= [])) of
                                    true -> xal_let_ok(
                                        (es(xal_ta_expand_expr(al_car(Args), Amap, Subst, Depth)))(ec(xal_ta_expand_case_cls(al_cdr(Args), Amap, Subst, Depth, nil))),
                                        [true | [Hd | al_cons(es, ec)]]
                                    );
                                    false -> case ((Hd =:= match) andalso (is_list(Args) andalso Args =/= [])) of
                                        true -> xal_let_ok(
                                            (es(xal_ta_expand_expr(al_car(Args), Amap, Subst, Depth)))(ec(xal_ta_expand_match_cls(al_cdr(Args), Amap, Subst, Depth, nil))),
                                            [true | [Hd | al_cons(es, ec)]]
                                        );
                                        false -> xal_let_ok((ea(xal_ta_expand_expr_list(Args, Amap, Subst, Depth, nil)))(), [true | al_cons(Hd, ea)])
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Expands type aliases across field type annotations of a `struct` or `data` variant.
xal_ta_expand_struct_fields(Fields, Amap, Subst, Depth, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Fld = al_car(Fields),
            case ((is_list(Fld) andalso Fld =/= []) andalso
                al_truthy(xal_proper_list_p(Fld)) andalso
                (xal_proper_list_len(Fld) =:= 2) andalso
                is_atom(al_car(Fld))) of
                true ->
                    xal_let_ok(
                        (et(xal_ta_expand_type(al_car(al_cdr(Fld)), Amap, Subst, #{}, Depth)))(),
                        xal_ta_expand_struct_fields(al_cdr(Fields), Amap, Subst, Depth, al_cons([al_car(Fld), et], Acc))
                    );
                false -> xal_ta_expand_struct_fields(al_cdr(Fields), Amap, Subst, Depth, al_cons(Fld, Acc))
            end
    end.

%% Expands type aliases across all variant field types of a `data` declaration.
xal_ta_expand_data_vars(Vs, Amap, Subst, Depth, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            V = al_car(Vs),
            case ((is_list(V) andalso V =/= []) andalso
                al_truthy(xal_proper_list_p(V)) andalso
                is_atom(al_car(V))) of
                true ->
                    xal_let_ok(
                        (ef(xal_ta_expand_struct_fields(al_cdr(V), Amap, Subst, Depth, nil)))(),
                        xal_ta_expand_data_vars(al_cdr(Vs), Amap, Subst, Depth, al_cons(al_cons(al_car(V), ef), Acc))
                    );
                false -> xal_ta_expand_data_vars(al_cdr(Vs), Amap, Subst, Depth, al_cons(V, Acc))
            end
    end.

%% Pre-scans top-level forms to validate `def`/`type` headers and index type aliases, `struct`/`data` param kinds, and Wave 1 tparams.
xal_ta_collect_loop(Forms, Amap, Aorder, BaseTmap, AllTmap, SdTparams) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(true, al_vec([Amap, lists:reverse(Aorder), BaseTmap, AllTmap, xal_tmap_with_tparams(AllTmap, SdTparams)]));
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F)))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "type") of
                        true -> case (not (al_truthy(xal_proper_list_p(F)) andalso (xal_proper_list_len(F) =:= 3))) of
                            true -> al_cons(nil, "Type error: malformed type alias (expected (type Name Target) or (type (Name tp1 ...) Target))");
                            false ->
                                xal_let_ok(
                                    (hr(xal_parse_type_alias_header_checked(al_car(al_cdr(F)))))(),
                                    begin
                                        Aname = al_at(hr, 0),
                                        AllPs = al_at(hr, 1),
                                        Vtps = al_at(hr, 2),
                                        Eps = al_at(hr, 3),
                                        Ar = xal_tmap_entry_from_params(AllPs),
                                        case maps:is_key(Aname, Amap) of
                                            true -> al_cons(nil, ("Type error: duplicate type alias " ++ al_str(Aname)));
                                            false -> case maps:is_key(Aname, BaseTmap) of
                                                true -> al_cons(nil, ("Type error: type alias " ++ al_str(Aname) ++ " conflicts with type declaration"));
                                                false -> xal_ta_collect_loop(
                                                    al_cdr(Forms),
                                                    al_put(Amap, Aname, al_vec([Aname, AllPs, al_nth(2, F), Vtps, Eps])),
                                                    al_cons(Aname, Aorder),
                                                    BaseTmap,
                                                    al_put(AllTmap, Aname, Ar),
                                                    SdTparams
                                                )
                                            end
                                        end
                                    end
                                )
                        end;
                        false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct") orelse (Hn =:= "data")) of
                            true -> case (al_truthy(xal_proper_list_p(F)) andalso (xal_proper_list_len(F) >= 2)) of
                                true ->
                                    Hdr = xal_parse_type_header(al_car(al_cdr(F))),
                                    case (Hdr =:= nil orelse Hdr =:= []) of
                                        true -> al_cons(nil, ("Type error: invalid " ++ Hn ++ " header " ++ format_sexp(al_car(al_cdr(F)))));
                                        false ->
                                            Tn = al_at(Hdr, 0),
                                            Tps = al_at(Hdr, 2),
                                            Ar_1 = xal_tmap_entry_from_params(al_at(Hdr, 1)),
                                            case maps:is_key(Tn, Amap) of
                                                true -> al_cons(nil, ("Type error: type alias " ++ al_str(Tn) ++ " conflicts with type declaration"));
                                                false ->
                                                    xal_ta_collect_loop(
                                                        al_cdr(Forms),
                                                        Amap,
                                                        Aorder,
                                                        al_put(BaseTmap, Tn, Ar_1),
                                                        al_put(AllTmap, Tn, Ar_1),
                                                        xal_rev_append(Tps, SdTparams)
                                                    )
                                            end
                                    end;
                                false -> xal_ta_collect_loop(al_cdr(Forms), Amap, Aorder, BaseTmap, AllTmap, SdTparams)
                            end;
                            false -> case ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) of
                                true -> case (al_truthy(xal_proper_list_p(F)) andalso (xal_proper_list_len(F) >= 2)) of
                                    true ->
                                        xal_let_ok(
                                            (a__hr(xal_parse_defun_header_checked(al_car(al_cdr(F)))))(),
                                            xal_ta_collect_loop(al_cdr(Forms), Amap, Aorder, BaseTmap, AllTmap, SdTparams)
                                        );
                                    false -> xal_ta_collect_loop(al_cdr(Forms), Amap, Aorder, BaseTmap, AllTmap, SdTparams)
                                end;
                                false -> xal_ta_collect_loop(al_cdr(Forms), Amap, Aorder, BaseTmap, AllTmap, SdTparams)
                            end
                        end
                    end;
                false -> xal_ta_collect_loop(al_cdr(Forms), Amap, Aorder, BaseTmap, AllTmap, SdTparams)
            end
    end.

%% Validates every declared type alias for direct/mutual cycles, arity errors, undeclared effect vars, and well-formed expanded targets.
xal_ta_validate_all(Aorder, Amap, BaseTmap, AllTmap) ->
    case (Aorder =:= nil orelse Aorder =:= []) of
        true -> [true];
        false ->
            Aname = al_car(Aorder),
            Arec = maps:get(Aname, Amap, nil),
            AllPs = al_at(Arec, 1),
            Atarget = al_at(Arec, 2),
            Vtps = al_at(Arec, 3),
            Eps = al_at(Arec, 4),
            Epset = case (Eps =:= nil orelse Eps =:= []) of
                true -> nil;
                false -> xal_mod_str_list_to_map(Eps, #{})
            end,
            IdSubst = xal_ta_id_subst(AllPs, #{}),
            Taenv = al_cons(Amap, AllTmap),
            xal_let_ok(
                (et(xal_ta_expand_type(Atarget, Taenv, IdSubst, al_put(#{}, Aname, true), 64)))(),
                case ((not (et =:= nil orelse et =:= [])) andalso
                    (not (et =:= true)) andalso
                    (not (et =:= '_')) andalso
                    al_truthy(xal_type_expr_p_with_eff(et, xal_tmap_with_tparams(BaseTmap, Vtps), Epset, true, nil))) of
                    true -> xal_ta_validate_all(al_cdr(Aorder), Amap, BaseTmap, AllTmap);
                    false -> al_cons(nil, ("Type error: invalid target type in type alias " ++ al_str(Aname)))
                end
            )
    end.

%% Rewrites all top-level declarations and expressions with type aliases expanded, dropping `(type ...)` forms.
xal_ta_rw_forms_loop(Forms, Amap, AllTmap, Wave1Tmap, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            F = al_car(Forms),
            Taenv = al_cons(Amap, AllTmap),
            case ((is_list(F) andalso F =/= []) andalso
                al_truthy(xal_proper_list_p(F)) andalso
                is_atom(al_car(F)) andalso
                (not al_null(al_car(F)))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "type") of
                        true -> xal_ta_rw_forms_loop(al_cdr(Forms), Amap, AllTmap, Wave1Tmap, Acc);
                        false -> case (Hn =:= "export") of
                            true -> xal_ta_rw_forms_loop(al_cdr(Forms), Amap, AllTmap, Wave1Tmap, al_cons(F, Acc));
                            false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
                                true -> Hdr = case al_pairp(al_cdr(F)) of
                                    true -> xal_parse_type_header(al_car(al_cdr(F)));
                                    false -> nil
                                end,
                                case (Hdr =:= nil orelse Hdr =:= []) of
                                    true -> xal_ta_rw_forms_loop(al_cdr(Forms), Amap, AllTmap, Wave1Tmap, al_cons(F, Acc));
                                    false ->
                                        AllPs = al_at(Hdr, 1),
                                        Tparams = al_at(Hdr, 2),
                                        Subst = xal_ta_id_subst(AllPs, #{}),
                                        Fields = xal_defstruct_raw_fields_with(al_cdr(al_cdr(F)), AllTmap, Tparams),
                                        xal_let_ok(
                                            (ef(xal_ta_expand_struct_fields(Fields, Taenv, Subst, 64, nil)))(),
                                            begin
                                                Nf = case ((is_list(ef) andalso ef =/= []) andalso al_null(al_cdr(ef)) andalso al_pairp(al_car(ef))) of
                                                    true -> [al_car(F), al_car(al_cdr(F)), ef];
                                                    false -> [al_car(F) | al_cons(al_car(al_cdr(F)), ef)]
                                                end,
                                                xal_ta_rw_forms_loop(al_cdr(Forms), Amap, AllTmap, Wave1Tmap, al_cons(Nf, Acc))
                                            end
                                        )
                                end;
                                false -> case (Hn =:= "data") of
                                    true -> Hdr_1 = case al_pairp(al_cdr(F)) of
                                        true -> xal_parse_type_header(al_car(al_cdr(F)));
                                        false -> nil
                                    end,
                                    case (Hdr_1 =:= nil orelse Hdr_1 =:= []) of
                                        true -> xal_ta_rw_forms_loop(al_cdr(Forms), Amap, AllTmap, Wave1Tmap, al_cons(F, Acc));
                                        false ->
                                            Subst_1 = xal_ta_id_subst(al_at(Hdr_1, 1), #{}),
                                            xal_let_ok(
                                                (ev(xal_ta_expand_data_vars(al_cdr(al_cdr(F)), Taenv, Subst_1, 64, nil)))(),
                                                xal_ta_rw_forms_loop(
                                                    al_cdr(Forms),
                                                    Amap,
                                                    AllTmap,
                                                    Wave1Tmap,
                                                    al_cons([data | al_cons(al_car(al_cdr(F)), ev)], Acc)
                                                )
                                            )
                                    end;
                                    false -> case ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) of
                                        true -> case ((xal_proper_list_len(F) < 4) orelse (not al_truthy(xal_proper_list_p(al_nth(2, F))))) of
                                            true -> xal_ta_rw_forms_loop(al_cdr(Forms), Amap, AllTmap, Wave1Tmap, al_cons(F, Acc));
                                            false ->
                                                xal_let_ok(
                                                    (hr(xal_parse_defun_header_checked(al_car(al_cdr(F)))))(),
                                                    begin
                                                        Tparams_1 = al_at(hr, 1),
                                                        Eparams = al_at(hr, 2),
                                                        Epset = case (Eparams =:= nil orelse Eparams =:= []) of
                                                            true -> nil;
                                                            false -> xal_mod_str_list_to_map(Eparams, #{})
                                                        end,
                                                        Subst_2 = xal_ta_id_subst(xal_append_fast(Tparams_1, Eparams), #{}),
                                                        TmapFn = case (Tparams_1 =:= nil orelse Tparams_1 =:= []) of
                                                            true -> Wave1Tmap;
                                                            false -> xal_tmap_with_tparams(AllTmap, Tparams_1)
                                                        end,
                                                        ResIsTp = xal_tparams_has_name_p(Tparams_1, "result"),
                                                        xal_let_ok(
                                                            (ep(xal_ta_expand_params(al_nth(2, F), Taenv, Subst_2, 64, nil)))(),
                                                            begin
                                                                Sig = xal_mod_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
                                                                Hasret = al_at(Sig, 0),
                                                                Hascap = al_at(Sig, 2),
                                                                Rawcap = al_at(Sig, 3),
                                                                xal_let_ok(
                                                                    (er(
                                                                        case al_truthy(Hasret) of
                                                                            true ->
                                                                                Rr = xal_split_ret_refinement_in(al_at(Sig, 1), TmapFn, Epset, ResIsTp),
                                                                                Rt0 = al_car(Rr),
                                                                                Rp0 = al_cdr(Rr),
                                                                                xal_let_ok(
                                                                                    (ert(xal_ta_expand_type(Rt0, Taenv, Subst_2, #{}, 64)))(),
                                                                                    case (Rp0 =:= nil orelse Rp0 =:= []) of
                                                                                        true -> al_cons(true, ert);
                                                                                        false -> xal_let_ok((erp(xal_ta_expand_expr(Rp0, Taenv, Subst_2, 64)))(), [true | [ert, erp]])
                                                                                    end
                                                                                );
                                                                            false -> [true]
                                                                        end
                                                                    ))(eb(xal_ta_expand_expr_list(al_at(Sig, 4), Taenv, Subst_2, 64, nil))),
                                                                    begin
                                                                        Withcap = case al_truthy(Hascap) of
                                                                            true -> al_cons(Rawcap, eb);
                                                                            false -> eb
                                                                        end,
                                                                        Nrest = case al_truthy(Hasret) of
                                                                            true -> ['->' | al_cons(er, Withcap)];
                                                                            false -> Withcap
                                                                        end,
                                                                        Nf_1 = [al_car(F) | [al_car(al_cdr(F)) | al_cons(ep, Nrest)]],
                                                                        xal_ta_rw_forms_loop(al_cdr(Forms), Amap, AllTmap, Wave1Tmap, al_cons(Nf_1, Acc))
                                                                    end
                                                                )
                                                            end
                                                        )
                                                    end
                                                )
                                        end;
                                        false -> case ((Hn =:= "law") orelse (Hn =:= "bidi-law") orelse (Hn =:= "verify-theorem")) of
                                            true -> case al_truthy(xal_law_form_valid_p(F)) of
                                                true ->
                                                    xal_let_ok(
                                                        (el(xal_ta_expand_expr(al_nth(3, F), Taenv, #{}, 64)))(er(xal_ta_expand_expr(al_nth(4, F), Taenv, #{}, 64))),
                                                        xal_ta_rw_forms_loop(
                                                            al_cdr(Forms),
                                                            Amap,
                                                            AllTmap,
                                                            Wave1Tmap,
                                                            al_cons([al_car(F), al_car(al_cdr(F)), al_nth(2, F), el, er], Acc)
                                                        )
                                                    );
                                                false -> xal_ta_rw_forms_loop(al_cdr(Forms), Amap, AllTmap, Wave1Tmap, al_cons(F, Acc))
                                            end;
                                            false -> xal_let_ok(
                                                (ex(xal_ta_expand_expr(F, Taenv, #{}, 64)))(),
                                                xal_ta_rw_forms_loop(al_cdr(Forms), Amap, AllTmap, Wave1Tmap, al_cons(ex, Acc))
                                            )
                                        end
                                    end
                                end
                            end
                        end
                    end;
                false -> xal_ta_rw_forms_loop(al_cdr(Forms), Amap, AllTmap, Wave1Tmap, al_cons(F, Acc))
            end
    end.

%% Fast worklist scan checking whether a target symbol appears anywhere in a parsed form list.
xal_has_sym_loop(Stk, Target) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case (E =:= Target) of
                true -> true;
                false -> case (is_list(E) andalso E =/= []) of
                    true -> xal_has_sym_loop([al_car(E) | al_cons(al_cdr(E), Rem)], Target);
                    false -> xal_has_sym_loop(Rem, Target)
                end
            end
    end.

%% Fast worklist scan checking whether `?`, `or`, or `pid` (case-insensitively) appears anywhere in a parsed form list.
xal_has_norm_type_sym_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((E =:= '?') orelse (E =:= 'or') orelse (E =:= pid)) of
                true -> true;
                false -> case (is_atom(E) andalso (not (E =:= nil orelse E =:= [])) andalso (not (E =:= true))) of
                    true -> S = al_str(E),
                    case ((al_len(S) =< 3) andalso
                        al_truthy(begin
                            Low = string:lowercase(S),
                            ((Low =:= "or") orelse (Low =:= "pid"))
                        end)) of
                        true -> true;
                        false -> xal_has_norm_type_sym_loop(Rem)
                    end;
                    false -> case (is_list(E) andalso E =/= []) of
                        true -> xal_has_norm_type_sym_loop([al_car(E) | al_cons(al_cdr(E), Rem)]);
                        false -> xal_has_norm_type_sym_loop(Rem)
                    end
                end
            end
    end.

%% Validates function type-parameter headers, expands `(type ...)` aliases, and normalizes `(? (? T))`, `(or ...)`, and `(pid M)` before purity/type checks.
xal_expand_type_aliases(Forms) ->
    xal_let_ok(
        (col(xal_ta_collect_loop(Forms, #{}, nil, #{}, #{}, nil)))(),
        begin
            Amap = al_put(al_at(col, 0), 0, xal_t14_data_names(Forms, #{})),
            Aorder = al_at(col, 1),
            BaseTmap = al_at(col, 2),
            AllTmap = al_at(col, 3),
            Wave1Tmap = al_at(col, 4),
            case ((Aorder =:= nil orelse Aorder =:= []) andalso
                (not al_truthy(xal_has_norm_type_sym_loop([Forms])))) of
                true -> al_cons(true, Forms);
                false ->
                    xal_let_ok(
                        (a__ok(xal_ta_validate_all(Aorder, Amap, BaseTmap, AllTmap)))(),
                        xal_ta_rw_forms_loop(Forms, Amap, AllTmap, Wave1Tmap, nil)
                    )
            end
        end
    ).

%% Enforce Lean-extraction purity and type-annotation validity across pre-parsed `defun`, `struct`, `data`, laws, and top-level forms.
xal_verify_purity_with_parsed(Parsed, Tmap, FnTmap, Allowed, Effects, Vmap) ->
    case (Parsed =:= nil orelse Parsed =:= []) of
        true -> [true];
        false ->
            It = al_car(Parsed),
            Tag = al_at(It, 0),
            F = al_at(It, 1),
            case (Tag =:= defun) of
                true -> Drec = al_at(It, 2),
                Ftps = al_at(Drec, 12),
                Feps = al_at(Drec, 13),
                HasRest = al_at(Drec, 14),
                RestName = al_at(Drec, 15),
                RestTy = al_at(Drec, 16),
                Epset = case (Feps =:= nil orelse Feps =:= []) of
                    true -> nil;
                    false -> xal_mod_str_list_to_map(Feps, #{})
                end,
                LocalFnTmap = case (Ftps =:= nil orelse Ftps =:= []) of
                    true -> FnTmap;
                    false -> xal_tmap_with_tparams(Tmap, Ftps)
                end,
                case (not al_null(al_at(Drec, 10))) of
                    true -> al_cons(nil, al_at(Drec, 10));
                    false -> case (not (al_truthy(xal_check_opt_types_valid_eff_p(al_at(Drec, 3), LocalFnTmap, Epset, true, nil)) andalso
                        (al_null(al_at(Drec, 4)) orelse
                            al_truthy(xal_type_expr_p_with_eff(al_at(Drec, 4), LocalFnTmap, Epset, true, nil))))) of
                        true -> al_cons(nil, ("invalid type annotation in defun " ++ al_str(al_at(Drec, 0))));
                        false -> case (al_truthy(HasRest) andalso
                            al_truthy(xal_tparams_has_name_p(al_at(Drec, 1), string:lowercase(al_str(RestName))))) of
                            true -> al_cons(nil, ("Type error: duplicate &rest parameter " ++ al_str(RestName) ++ " in defun " ++ al_str(al_at(Drec, 0))));
                            false -> case (al_truthy(HasRest) andalso
                                (not (RestTy =:= nil orelse RestTy =:= [])) andalso
                                (not al_truthy(xal_rest_list_type_p(RestTy, LocalFnTmap, Epset)))) of
                                true -> al_cons(nil, ("Type error: invalid &rest parameter type in defun " ++ al_str(al_at(Drec, 0))));
                                false -> case (al_at(Drec, 9) =:= effect) of
                                    true -> case ((not al_null(al_at(Drec, 6))) orelse
                                        (not al_null(al_at(Drec, 7))) orelse
                                        (not al_null(al_at(Drec, 8)))) of
                                        true -> al_cons(nil, ("Lean verify error: effectful function " ++ al_str(al_at(Drec, 0)) ++ " cannot have requires/ensures/decreases contracts"));
                                        false -> xal_verify_purity_with_parsed(al_cdr(Parsed), Tmap, FnTmap, Allowed, Effects, Vmap)
                                    end;
                                    false -> case al_truthy(HasRest) of
                                        true -> al_cons(nil, ("Lean verify error: variadic &rest parameter in defun " ++ al_str(al_at(Drec, 0)) ++ " is unsupported in pure Lean extraction"));
                                        false -> case (not (al_truthy(xal_opt_types_pure_ok_p(al_at(Drec, 3))) andalso
                                            (al_null(al_at(Drec, 4)) orelse al_truthy(xal_type_pure_ok_p(al_at(Drec, 4)))))) of
                                            true -> al_cons(nil, ("purity violation in defun " ++ al_str(al_at(Drec, 0)) ++ ": impure concurrency or effectful function type is unsupported in pure Lean extraction"));
                                            false -> Fname = al_str(al_at(Drec, 0)),
                                            Bnd0 = xal_t18_pure_add_typed_params(al_at(Drec, 1), al_at(Drec, 3), #{}),
                                            EnsBnd = al_put(Bnd0, result, true),
                                            Stk0 = xal_pure_push(lists:reverse(al_at(Drec, 2)), Bnd0, nil),
                                            Stk1 = xal_pure_push(lists:reverse(al_at(Drec, 8)), Bnd0, Stk0),
                                            Stk2 = xal_pure_push(lists:reverse(al_at(Drec, 7)), EnsBnd, Stk1),
                                            Stk3 = xal_pure_push(lists:reverse(al_at(Drec, 6)), Bnd0, Stk2),
                                            xal_let_ok(
                                                (res(xal_check_expr_pure_loop(Stk3, ("defun " ++ Fname), Allowed, Effects, Vmap, LocalFnTmap, Epset)))(),
                                                xal_verify_purity_with_parsed(al_cdr(Parsed), Tmap, FnTmap, Allowed, Effects, Vmap)
                                            )
                                        end
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> case (Tag =:= struct) of
                    true -> Srec = al_at(It, 2),
                    Tm2 = xal_tmap_with_tparams(Tmap, al_at(Srec, 4)),
                    Seps = case (al_len(Srec) >= 6) of
                        true -> al_at(Srec, 5);
                        false -> nil
                    end,
                    Sepset = case (Seps =:= nil orelse Seps =:= []) of
                        true -> nil;
                        false -> xal_mod_str_list_to_map(Seps, #{})
                    end,
                    case (not al_truthy(xal_check_opt_types_valid_eff_p(al_at(Srec, 2), Tm2, Sepset, nil, nil))) of
                        true -> al_cons(nil, ("invalid type annotation in struct " ++ al_str(al_at(Srec, 0))));
                        false -> case (not al_truthy(xal_opt_types_pure_ok_p(al_at(Srec, 2)))) of
                            true -> al_cons(nil, ("purity violation in struct " ++ al_str(al_at(Srec, 0)) ++ ": impure concurrency or effectful function type is unsupported in pure Lean extraction"));
                            false -> xal_verify_purity_with_parsed(al_cdr(Parsed), Tmap, FnTmap, Allowed, Effects, Vmap)
                        end
                    end;
                    false -> case (Tag =:= data) of
                        true -> Darec = al_at(It, 2),
                        Tm2_1 = xal_tmap_with_tparams(Tmap, al_at(Darec, 2)),
                        Deps = case (al_len(Darec) >= 4) of
                            true -> al_at(Darec, 3);
                            false -> nil
                        end,
                        Depset = case (Deps =:= nil orelse Deps =:= []) of
                            true -> nil;
                            false -> xal_mod_str_list_to_map(Deps, #{})
                        end,
                        case (not al_truthy(xal_check_variants_types_valid_eff_p(al_at(Darec, 1), Tm2_1, Depset))) of
                            true -> al_cons(nil, ("invalid type annotation in data " ++ al_str(al_at(Darec, 0))));
                            false -> case (not al_truthy(xal_variants_types_pure_ok_p(al_at(Darec, 1)))) of
                                true -> al_cons(nil, ("purity violation in data " ++ al_str(al_at(Darec, 0)) ++ ": impure concurrency or effectful function type is unsupported in pure Lean extraction"));
                                false -> xal_verify_purity_with_parsed(al_cdr(Parsed), Tmap, FnTmap, Allowed, Effects, Vmap)
                            end
                        end;
                        false -> case (not (is_list(F) andalso F =/= [])) of
                            true -> case ((is_tuple(F) andalso element(1, F) =:= al_vec) orelse is_atom(F)) of
                                true ->
                                    xal_let_ok(
                                        (res(xal_check_expr_pure_loop([al_cons(F, #{})], "top-level", Allowed, Effects, Vmap, Tmap, nil)))(),
                                        xal_verify_purity_with_parsed(al_cdr(Parsed), Tmap, FnTmap, Allowed, Effects, Vmap)
                                    );
                                false -> xal_verify_purity_with_parsed(al_cdr(Parsed), Tmap, FnTmap, Allowed, Effects, Vmap)
                            end;
                            false -> Hd = al_car(F),
                            case al_truthy(xal_impure_op_p(Hd)) of
                                true -> al_cons(nil, ("purity violation at top level: forbidden impure form (" ++ al_str(Hd) ++ " ...)"));
                                false -> case ((Hd =:= export) orelse (Hd =:= 'extern-c') orelse (Hd =:= 'export-c')) of
                                    true -> xal_verify_purity_with_parsed(al_cdr(Parsed), Tmap, FnTmap, Allowed, Effects, Vmap);
                                    false -> case ((Hd =:= law) orelse (Hd =:= 'bidi-law') orelse (Hd =:= 'verify-theorem')) of
                                        true -> case al_truthy(xal_law_form_valid_p(F)) of
                                            true ->
                                                Lname = al_str(al_car(al_cdr(F))),
                                                Lbnd = xal_pure_add_syms(al_nth(2, F), #{}),
                                                Stk0_1 = xal_pure_push([al_nth(4, F), al_nth(3, F)], Lbnd, nil),
                                                xal_let_ok(
                                                    (res(xal_check_expr_pure_loop(Stk0_1, ("law " ++ Lname), Allowed, Effects, Vmap, Tmap, nil)))(),
                                                    xal_verify_purity_with_parsed(al_cdr(Parsed), Tmap, FnTmap, Allowed, Effects, Vmap)
                                                );
                                            false -> xal_malformed_law(F)
                                        end;
                                        false -> xal_let_ok(
                                            (res(xal_check_expr_pure_loop([al_cons(F, #{})], "top-level", Allowed, Effects, Vmap, Tmap, nil)))(),
                                            xal_verify_purity_with_parsed(al_cdr(Parsed), Tmap, FnTmap, Allowed, Effects, Vmap)
                                        )
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Detects top-level declarations that shadow a modeled builtin or special form, which would break soundness.
xal_modeled_name_conflict(Names) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false ->
            Name = al_car(Names),
            case (al_truthy(xal_pure_builtin_p(Name)) orelse
                al_truthy(xal_pure_special_p(Name)) orelse
                al_truthy(xal_unmodeled_bytes_p(Name))) of
                true -> Name;
                false -> xal_modeled_name_conflict(al_cdr(Names))
            end
    end.

%% Single-pass purity gate and top-level parser that expands type aliases, rejects shadowed modeled operators, verifies purity in a scratch arena, and returns parsed records.
xal_verify_purity_and_parse(Forms0) ->
    xal_let_ok(
        (t12forms(xal_t12_desugar_forms(Forms0)))(forms(xal_expand_type_aliases(t12forms))),
        begin
            Tmap = xal_collect_type_names_loop(forms, #{}),
            Ae = xal_collect_allowed_ops_loop(forms, Tmap, #{}, #{}, nil),
            Allowed = al_at(Ae, 0),
            Effects = al_at(Ae, 1),
            Parsed = al_at(Ae, 2),
            Vmap = xal_collect_vmap_from_parsed(Parsed, #{}),
            FnTmap = xal_collect_all_tparams_tmap(Parsed, Tmap),
            Conflict = case xal_modeled_name_conflict(maps:keys(Allowed)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xal_modeled_name_conflict(maps:keys(Effects))
            end,
            case (Conflict =:= nil orelse Conflict =:= []) of
                true ->
                    OkR = begin
                        % with-arena
                        xal_verify_purity_with_parsed(Parsed, Tmap, FnTmap, Allowed, Effects, Vmap)
                    end,
                    case al_null(al_car(OkR)) of
                        true -> OkR;
                        false -> [true | al_cons(Tmap, Parsed)]
                    end;
                false -> al_cons(nil, ("Lean verify error: declaration shadows modeled operator " ++ al_str(Conflict)))
            end
        end
    ).

%% Top-level purity-verification pass: collects type/op tables, rejects builtin shadowing, and checks all forms.
xal_verify_purity_loop(Forms) ->
    R = xal_verify_purity_and_parse(Forms),
    case al_null(al_car(R)) of
        true -> R;
        false -> [true]
    end.

%% Inserts each variant of a `data` declaration into the extractor's variant metadata map.
% -spec xal_reg_variants_loop(atom(), list(any()), xal_symlist(), xal_symanyumap()) -> xal_symanyumap().
xal_reg_variants_loop(Tname, Vs, Tparams, Vmap) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Vmap;
        false ->
            V = al_car(Vs),
            Vname = al_at(V, 0),
            Fields = al_at(V, 1),
            Ftypes = al_at(V, 2),
            xal_reg_variants_loop(
                Tname,
                al_cdr(Vs),
                Tparams,
                al_put(Vmap, Vname, al_vec([Tname, Vname, Fields, Ftypes, Tparams]))
            )
    end.

%% Registers typed struct field getters and functional updaters in the struct-op dispatch table.
% -spec xal_reg_struct_ops_fields(atom(), xal_symlist(), list(any()), xal_symlist(), xal_symanyumap()) -> xal_symanyumap().
xal_reg_struct_ops_fields(Sn, Fields, Ftypes, Tparams, SopMap) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> SopMap;
        false ->
            Fn = al_car(Fields),
            Ft = al_list_head_or(Ftypes, nil),
            Gsym = xal_struct_op_sym_get(Sn, Fn),
            Ssym = xal_struct_op_sym_set(Sn, Fn),
            M1 = al_put(SopMap, Gsym, al_vec([get, Sn, Fn, Ft, Tparams])),
            M2 = al_put(M1, Ssym, al_vec([set, Sn, Fn, Ft, Tparams])),
            xal_reg_struct_ops_fields(
                Sn,
                al_cdr(Fields),
                case (is_list(Ftypes) andalso Ftypes =/= []) of
                    true -> al_cdr(Ftypes);
                    false -> nil
                end,
                Tparams,
                M2
            )
    end.

%% Registers constructor and field ops for typed structs so the typed Lean emitter can lower them directly.
% -spec xal_reg_struct_ops(list(any()), xal_symanyumap()) -> xal_symanyumap().
xal_reg_struct_ops(Srec, SopMap) ->
    case al_null(al_at(Srec, 3)) of
        true -> SopMap;
        false ->
            Sn = al_at(Srec, 0),
            Fields = al_at(Srec, 1),
            Ftypes = al_at(Srec, 2),
            Tparams = al_at(Srec, 4),
            Mksym = xal_struct_op_sym_make(Sn),
            M1 = al_put(SopMap, Mksym, al_vec([make, Sn, Fields, Ftypes, Tparams])),
            xal_reg_struct_ops_fields(Sn, Fields, Ftypes, Tparams, M1)
    end.

%% Partition pre-parsed top-level records into pure defuns, type declarations, laws, and other expressions while indexing def/struct/data/variant/struct-op maps.
% -spec xal_collect_parsed_loop(list(any()), list(any()), list(any()), list(any()), list(any()), xal_symanyumap(), xal_symanyumap(), xal_symanyumap(), xal_symanyumap(), xal_symanyumap()) -> any().
xal_collect_parsed_loop(Parsed, Defuns, Tdecls, Laws, TopOther, DefMap, StructMap, DataMap, VariantMap, SopMap) ->
    case (Parsed =:= nil orelse Parsed =:= []) of
        true -> {values, lists:reverse(Defuns), lists:reverse(Tdecls), lists:reverse(Laws), DefMap, al_vec([StructMap, DataMap, VariantMap, SopMap]), lists:reverse(TopOther)};
        false ->
            It = al_car(Parsed),
            Tag = al_at(It, 0),
            F = al_at(It, 1),
            case (Tag =:= defun) of
                true -> Drec = al_at(It, 2),
                case (al_at(Drec, 9) =:= effect) of
                    true ->
                        xal_collect_parsed_loop(
                            al_cdr(Parsed),
                            Defuns,
                            Tdecls,
                            Laws,
                            TopOther,
                            DefMap,
                            StructMap,
                            DataMap,
                            VariantMap,
                            SopMap
                        );
                    false ->
                        Nm = al_at(Drec, 0),
                        xal_collect_parsed_loop(
                            al_cdr(Parsed),
                            al_cons(Drec, Defuns),
                            Tdecls,
                            Laws,
                            TopOther,
                            al_put(DefMap, Nm, Drec),
                            StructMap,
                            DataMap,
                            VariantMap,
                            SopMap
                        )
                end;
                false -> case (Tag =:= struct) of
                    true -> Srec = al_at(It, 2),
                    Sn = al_at(Srec, 0),
                    xal_collect_parsed_loop(
                        al_cdr(Parsed),
                        Defuns,
                        al_cons(al_cons(struct, Srec), Tdecls),
                        Laws,
                        TopOther,
                        DefMap,
                        al_put(StructMap, Sn, Srec),
                        DataMap,
                        VariantMap,
                        xal_reg_struct_ops(Srec, SopMap)
                    );
                    false -> case (Tag =:= data) of
                        true -> Darec = al_at(It, 2),
                        Tn = al_at(Darec, 0),
                        Vs = al_at(Darec, 1),
                        Tps = al_at(Darec, 2),
                        xal_collect_parsed_loop(
                            al_cdr(Parsed),
                            Defuns,
                            al_cons(al_cons(data, Darec), Tdecls),
                            Laws,
                            TopOther,
                            DefMap,
                            StructMap,
                            al_put(DataMap, Tn, Darec),
                            xal_reg_variants_loop(Tn, Vs, Tps, VariantMap),
                            SopMap
                        );
                        false -> case ((is_list(F) andalso F =/= []) andalso
                            (al_truthy(xaln_tag_p(F, law)) orelse
                                al_truthy(xaln_tag_p(F, 'bidi-law')) orelse
                                al_truthy(xaln_tag_p(F, 'verify-theorem'))) andalso
                            (xal_proper_list_len(F) >= 5) andalso
                            is_atom(al_car(al_cdr(F)))) of
                            true -> xal_collect_parsed_loop(
                                al_cdr(Parsed),
                                Defuns,
                                Tdecls,
                                al_cons(F, Laws),
                                TopOther,
                                DefMap,
                                StructMap,
                                DataMap,
                                VariantMap,
                                SopMap
                            );
                            false -> case ((is_list(F) andalso F =/= []) andalso
                                (al_truthy(xaln_tag_p(F, export)) orelse
                                    al_truthy(xaln_tag_p(F, 'extern-c')) orelse
                                    al_truthy(xaln_tag_p(F, 'export-c')))) of
                                true -> xal_collect_parsed_loop(
                                    al_cdr(Parsed),
                                    Defuns,
                                    Tdecls,
                                    Laws,
                                    TopOther,
                                    DefMap,
                                    StructMap,
                                    DataMap,
                                    VariantMap,
                                    SopMap
                                );
                                false -> xal_collect_parsed_loop(
                                    al_cdr(Parsed),
                                    Defuns,
                                    Tdecls,
                                    Laws,
                                    al_cons(F, TopOther),
                                    DefMap,
                                    StructMap,
                                    DataMap,
                                    VariantMap,
                                    SopMap
                                )
                            end
                        end
                    end
                end
            end
    end.

%% Prepends an element to a small list only if it is not already present.
% -spec xal_add_uniq(A, list(A)) -> list(A).
xal_add_uniq(X, Xs) ->
    case al_truthy(member(X, Xs)) of
        true -> Xs;
        false -> al_cons(X, Xs)
    end.

%% Walks an expression worklist to collect all distinct user-defined functions called in a body.
xal_collect_calls_loop(Stk, DefMap, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            Expr = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(Expr) andalso Expr =/= [])) of
                true -> xal_collect_calls_loop(Rem, DefMap, Acc);
                false ->
                    Hd = al_car(Expr),
                    case (not is_atom(Hd)) of
                        true -> xal_collect_calls_loop(xal_rev_append(Expr, Rem), DefMap, Acc);
                        false -> case (Hd =:= quote) of
                            true -> xal_collect_calls_loop(Rem, DefMap, Acc);
                            false -> case (((Hd =:= 'let') orelse (Hd =:= 'par-let') orelse (Hd =:= 'let*')) andalso
                                al_pairp(al_cdr(Expr))) of
                                true -> Binds = al_car(al_cdr(Expr)),
                                Body = al_cdr(al_cdr(Expr)),
                                Stk1 = xal_rev_append(Body, Rem),
                                Stk2 = case al_truthy(xal_proper_list_p(Binds)) of
                                    true -> xal_push_bind_vals(Binds, Stk1);
                                    false -> Stk1
                                end,
                                xal_collect_calls_loop(Stk2, DefMap, Acc);
                                false -> case (((Hd =:= 'mv-let') orelse (Hd =:= bind)) andalso
                                    al_pairp(al_cdr(Expr)) andalso
                                    al_pairp(al_cdr(al_cdr(Expr)))) of
                                    true -> xal_collect_calls_loop(xal_rev_append(al_cdr(al_cdr(Expr)), Rem), DefMap, Acc);
                                    false -> case ((Hd =:= lambda) andalso al_pairp(al_cdr(Expr)) andalso al_pairp(al_cdr(al_cdr(Expr)))) of
                                        true -> Rest = al_cdr(al_cdr(Expr)),
                                        Body_1 = case ((is_list(Rest) andalso Rest =/= []) andalso
                                            al_truthy(xal_arrow_sym_p(al_car(Rest))) andalso
                                            al_pairp(al_cdr(Rest)) andalso
                                            al_pairp(al_cdr(al_cdr(Rest)))) of
                                            true -> al_cdr(al_cdr(Rest));
                                            false -> Rest
                                        end,
                                        xal_collect_calls_loop(xal_rev_append(Body_1, Rem), DefMap, Acc);
                                        false -> case (Hd =:= 'cond') of
                                            true -> xal_collect_calls_loop(xal_push_cond_clauses(al_cdr(Expr), Rem), DefMap, Acc);
                                            false -> case ((Hd =:= 'case') andalso al_pairp(al_cdr(Expr))) of
                                                true -> Scrut = al_car(al_cdr(Expr)),
                                                Stk1_1 = xal_push_case_clauses(al_cdr(al_cdr(Expr)), Rem),
                                                xal_collect_calls_loop(al_cons(Scrut, Stk1_1), DefMap, Acc);
                                                false -> case ((Hd =:= match) andalso al_pairp(al_cdr(Expr))) of
                                                    true -> Scrut_1 = al_car(al_cdr(Expr)),
                                                    Mr = xal_push_match_clauses(al_cdr(al_cdr(Expr)), Rem),
                                                    Stk1_2 = case al_truthy(al_car(Mr)) of
                                                        true -> al_cdr(Mr);
                                                        false -> xal_push_case_clauses(al_cdr(al_cdr(Expr)), Rem)
                                                    end,
                                                    xal_collect_calls_loop(al_cons(Scrut_1, Stk1_2), DefMap, Acc);
                                                    false -> Acc1 = case maps:is_key(Hd, DefMap) of
                                                        true -> xal_add_uniq(Hd, Acc);
                                                        false -> Acc
                                                    end,
                                                    case al_truthy(xal_proper_list_p(al_cdr(Expr))) of
                                                        true -> xal_collect_calls_loop(xal_rev_append(al_cdr(Expr), Rem), DefMap, Acc1);
                                                        false -> xal_collect_calls_loop(Rem, DefMap, Acc1)
                                                    end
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

%% Omit functions without callees so the SCC pass can skip terminal edges.
% -spec xal_build_callgraph_loop(list(any()), any(), xal_symlistumap()) -> xal_symlistumap().
xal_build_callgraph_loop(Defuns, DefMap, Cg) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> Cg;
        false ->
            D = al_car(Defuns),
            Nm = al_at(D, 0),
            Body = al_at(D, 2),
            Callees = xal_collect_calls_loop(Body, DefMap, nil),
            xal_build_callgraph_loop(
                al_cdr(Defuns),
                DefMap,
                case (Callees =:= nil orelse Callees =:= []) of
                    true -> Cg;
                    false -> al_put(Cg, Nm, Callees)
                end
            )
    end.

%% Strips direct self-edges from the call graph to isolate cross-function dependencies.
xal_build_noself_cg_loop(Defuns, Cg, Acc) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> Acc;
        false ->
            Nm = al_at(al_car(Defuns), 0),
            Callees = xal_remove_sym(Nm, maps:get(Nm, Cg, nil), nil),
            xal_build_noself_cg_loop(al_cdr(Defuns), Cg, al_put(Acc, Nm, Callees))
    end.

%% Gabow's SCC walk keeps pending edge lists and symbol finish markers on
%% the DFS stack. Active vertices retain their preorder until their component
%% closes. Candidates contains the possible roots in descending preorder.
%% Pops Gabow SCC root candidates with higher preorder numbers when a back-edge merges components.
xal_scc_trim(Candidates, Preorder) ->
    case (cdar(Candidates) > Preorder) of
        true -> xal_scc_trim(al_cdr(Candidates), Preorder);
        false -> Candidates
    end.

%% Pops vertices of a multi-node strongly connected component and marks every member as mutually recursive.
xal_scc_close(Active, Root, Seen, Cyclic) ->
    Fn = caar(Active),
    Rest = al_cdr(Active),
    Seen1 = al_put(Seen, Fn, done),
    Cyclic1 = al_put(Cyclic, Fn, mutual),
    case (Fn =:= Root) of
        true -> al_vec([Rest, Seen1, Cyclic1]);
        false -> xal_scc_close(Rest, Root, Seen1, Cyclic1)
    end.

%% Tail-recursive Gabow DFS pass over the call graph identifying self-recursive and mutually recursive fns.
xal_scc_scan(Stack, Cg, Seen, Active, Candidates, Preorder, Cyclic) ->
    Item = al_car(Stack),
    Rest = al_cdr(Stack),
    case (Stack =:= nil orelse Stack =:= []) of
        true -> al_cons(Seen, Cyclic);
        false -> case (Item =:= nil orelse Item =:= []) of
            true -> xal_scc_scan(Rest, Cg, Seen, Active, Candidates, Preorder, Cyclic);
            false -> case is_atom(Item) of
                true -> case (not (Item =:= caar(Candidates))) of
                    true -> xal_scc_scan(Rest, Cg, Seen, Active, Candidates, Preorder, Cyclic);
                    false -> case (Item =:= caar(Active)) of
                        true -> xal_scc_scan(
                            Rest,
                            Cg,
                            al_put(Seen, Item, done),
                            al_cdr(Active),
                            al_cdr(Candidates),
                            Preorder,
                            case al_truthy(member(Item, maps:get(Item, Cg, nil))) of
                                true -> al_put(Cyclic, Item, self);
                                false -> Cyclic
                            end
                        );
                        false -> Closed = xal_scc_close(Active, Item, Seen, Cyclic),
                        xal_scc_scan(
                            Rest,
                            Cg,
                            al_at(Closed, 1),
                            al_at(Closed, 0),
                            al_cdr(Candidates),
                            Preorder,
                            al_at(Closed, 2)
                        )
                    end
                end;
                false -> Fn = al_car(Item),
                Pending = case al_null(al_cdr(Item)) of
                    true -> Rest;
                    false -> al_cons(al_cdr(Item), Rest)
                end,
                Index = maps:get(Fn, Seen, nil),
                case is_number(Index) of
                    true -> xal_scc_scan(Pending, Cg, Seen, Active, xal_scc_trim(Candidates, Index), Preorder, Cyclic);
                    false -> case (Index =:= nil orelse Index =:= []) of
                        true -> Outgoing = maps:get(Fn, Cg, nil),
                        case (Outgoing =:= nil orelse Outgoing =:= []) of
                            true -> xal_scc_scan(Pending, Cg, Seen, Active, Candidates, Preorder, Cyclic);
                            false ->
                                Entry = al_cons(Fn, Preorder),
                                xal_scc_scan(
                                    [Outgoing | al_cons(Fn, Pending)],
                                    Cg,
                                    al_put(Seen, Fn, Preorder),
                                    al_cons(Entry, Active),
                                    al_cons(Entry, Candidates),
                                    al_wrap((Preorder + 1)),
                                    Cyclic
                                )
                        end;
                        false -> xal_scc_scan(Pending, Cg, Seen, Active, Candidates, Preorder, Cyclic)
                    end
                end
            end
        end
    end.

%% A root whose callees are all leaves cannot be in a component with a cycle.
xal_scc_nonterminal_edge_p(Edges, Cg) ->
    case (not (Edges =:= nil orelse Edges =:= [])) of
        true ->
            case maps:is_key(al_car(Edges), Cg) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xal_scc_nonterminal_edge_p(al_cdr(Edges), Cg)
            end;
        false -> nil
    end.

%% Launches Gabow SCC scans from each unvisited function that has at least one non-leaf callee.
xal_find_cycles_loop(Defuns, Cg, Seen, Cyclic) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> Cyclic;
        false ->
            Fn = al_at(al_car(Defuns), 0),
            Outgoing = maps:get(Fn, Cg, nil),
            case ((not maps:is_key(Fn, Seen)) andalso al_truthy(xal_scc_nonterminal_edge_p(Outgoing, Cg))) of
                true ->
                    Entry = al_cons(Fn, 1),
                    Scan = xal_scc_scan([Outgoing, Fn], Cg, al_put(Seen, Fn, 1), [Entry], [Entry], 2, Cyclic),
                    xal_find_cycles_loop(al_cdr(Defuns), Cg, al_car(Scan), al_cdr(Scan));
                false -> xal_find_cycles_loop(al_cdr(Defuns), Cg, Seen, Cyclic)
            end
    end.

%% Computes the map of all self-recursive and mutually recursive functions requiring termination fuel or wf.
xal_find_cycles(Defuns, Cg) ->
    xal_find_cycles_loop(Defuns, Cg, #{}, #{}).

%% Add a caller to each callee's reverse edge list, used only when a recursive component exists.
% local
% -spec xal_add_caller(xal_symlist(), atom(), xal_symlistumap()) -> xal_symlistumap().
xal_add_caller(Deps, Caller, Rev) ->
    case (Deps =:= nil orelse Deps =:= []) of
        true -> Rev;
        false ->
            Callee = al_car(Deps),
            Callers = maps:get(Callee, Rev, nil),
            xal_add_caller(al_cdr(Deps), Caller, al_put(Rev, Callee, al_cons(Caller, Callers)))
    end.

%% Reverse the call graph so needs-fuel reaches callers without rescanning unrelated definitions.
% local
% -spec xal_reverse_callgraph(xal_symlist(), any(), xal_symlistumap()) -> xal_symlistumap().
xal_reverse_callgraph(Fns, Cg, Rev) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Rev;
        false ->
            Caller = al_car(Fns),
            xal_reverse_callgraph(al_cdr(Fns), Cg, xal_add_caller(maps:get(Caller, Cg, nil), Caller, Rev))
    end.

%% Seed a reachability worklist with the neighbors of already-marked recursive definitions.
% local
% -spec xal_fuel_seed(xal_symlist(), any(), xal_symlist()) -> xal_symlist().
xal_fuel_seed(Roots, Edges, Work) ->
    case (Roots =:= nil orelse Roots =:= []) of
        true -> Work;
        false -> xal_fuel_seed(al_cdr(Roots), Edges, xal_rev_append(maps:get(al_car(Roots), Edges, nil), Work))
    end.

%% Visit each reached definition once; a non-nil domain limits the walk to fuel-taking functions.
% local
% -spec xal_fuel_reach(xal_symlist(), any(), any(), any()) -> any().
xal_fuel_reach(Work, Edges, Domain, Marked) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> Marked;
        false ->
            Name = al_car(Work),
            Rest = al_cdr(Work),
            case (maps:is_key(Name, Marked) orelse
                ((not (Domain =:= nil orelse Domain =:= [])) andalso (not maps:is_key(Name, Domain)))) of
                true -> xal_fuel_reach(Rest, Edges, Domain, Marked);
                false ->
                    xal_fuel_reach(
                        xal_rev_append(maps:get(Name, Edges, nil), Rest),
                        Edges,
                        Domain,
                        al_put(Marked, Name, true)
                    )
            end
    end.

%% Partition defuns:
%%  1) pure-nonfuel: not in nf (emitted in topological order, NO fuel arg)
%%  2) mutual-fuel: in cyc-map OR (in nf and called by some mutual-fuel fn)
%%  3) wrapper-fuel: in nf and not in mutual-fuel (emitted after mutual block)
%% Compute both fuel closures without changing function emission order or the SCC classification.
% local
xal_fuel_closures(Cg, Cyc) ->
    case (al_len(Cyc) =:= 0) of
        true -> {values, Cyc, Cyc};
        false ->
            Roots = maps:keys(Cyc),
            Rev = xal_reverse_callgraph(maps:keys(Cg), Cg, #{}),
            Nf = xal_fuel_reach(xal_fuel_seed(Roots, Rev, nil), Rev, nil, Cyc),
            Mut = xal_fuel_reach(xal_fuel_seed(Roots, Cg, nil), Cg, Nf, Cyc),
            {values, Nf, Mut}
    end.

%% Topological sort for acyclic subsets of defuns
%% Checks whether all tracked dependencies of a function or type have already been emitted.
% -spec xal_deps_ready_p(list(K), #{K => V}, #{K => V}) -> boolean().
xal_deps_ready_p(Deps, Allowed, Emitted) ->
    case (Deps =:= nil orelse Deps =:= []) of
        true -> true;
        false ->
            D = al_car(Deps),
            case (maps:is_key(D, Allowed) andalso (not maps:is_key(D, Emitted))) of
                true -> nil;
                false -> xal_deps_ready_p(al_cdr(Deps), Allowed, Emitted)
            end
    end.

%% Selects the first remaining function whose in-subset callees are already emitted, preserving source order.
xal_topo_pick(Rem, Allowed, Emitted, Cg, Skipped) ->
    case (Rem =:= nil orelse Rem =:= []) of
        true -> al_cons(nil, lists:reverse(Skipped));
        false ->
            D = al_car(Rem),
            Nm = al_at(D, 0),
            case al_truthy(xal_deps_ready_p(maps:get(Nm, Cg, nil), Allowed, Emitted)) of
                true -> al_cons(D, xal_append_fast(lists:reverse(Skipped), al_cdr(Rem)));
                false -> xal_topo_pick(al_cdr(Rem), Allowed, Emitted, Cg, al_cons(D, Skipped))
            end
    end.

%% Repeatedly picks ready definitions to topologically sort an acyclic subset of functions.
xal_topo_sort_loop(Rem, Allowed, Emitted, Cg, Acc) ->
    case (Rem =:= nil orelse Rem =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D0 = al_car(Rem),
            Nm0 = al_at(D0, 0),
            case al_truthy(xal_deps_ready_p(maps:get(Nm0, Cg, nil), Allowed, Emitted)) of
                true -> xal_topo_sort_loop(al_cdr(Rem), Allowed, al_put(Emitted, Nm0, true), Cg, al_cons(D0, Acc));
                false ->
                    Pick = xal_topo_pick(al_cdr(Rem), Allowed, Emitted, Cg, [D0]),
                    case al_null(al_car(Pick)) of
                        true -> xal_append_fast(lists:reverse(Acc), Rem);
                        false ->
                            D = al_car(Pick),
                            Nm = al_at(D, 0),
                            xal_topo_sort_loop(al_cdr(Pick), Allowed, al_put(Emitted, Nm, true), Cg, al_cons(D, Acc))
                    end
            end
    end.

%% Indexes the names of a defun subset into a fast membership map for topological sorting.
% -spec xal_build_allowed_map(list(any()), xal_symuset()) -> xal_symuset().
xal_build_allowed_map(Defuns, M) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> M;
        false -> xal_build_allowed_map(al_cdr(Defuns), al_put(M, al_at(al_car(Defuns), 0), true))
    end.

%% Emits an acyclic list of functions in callee-before-caller order required by Lean 4.
xal_topo_sort(Defuns, Cg) ->
    xal_topo_sort_loop(Defuns, xal_build_allowed_map(Defuns, #{}), #{}, Cg, nil).

%% Type Declaration Validation (duplicate variant / type names) & Dependency Topo-Sort
%% Rejects duplicate constructor names across `data` declarations to prevent ambiguous tag/pattern lowering.
xal_check_dup_variants_in_vs(Tname, Vs, Seen) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> al_cons(true, Seen);
        false ->
            Vn = al_at(al_car(Vs), 0),
            case maps:is_key(Vn, Seen) of
                true -> al_cons(nil, ("duplicate data variant '" ++ al_str(Vn) ++ "' in data " ++ al_str(Tname) ++ " (already declared in " ++ al_str(maps:get(Vn, Seen, nil)) ++ ")"));
                false -> xal_check_dup_variants_in_vs(Tname, al_cdr(Vs), al_put(Seen, Vn, Tname))
            end
    end.

%% Validates that all struct/data type names and ADT constructor names are globally unique.
xal_check_dup_tdecls_loop(Tdecls, SeenTypes, SeenVariants) ->
    case (Tdecls =:= nil orelse Tdecls =:= []) of
        true -> [true];
        false ->
            Td = al_car(Tdecls),
            Kind = al_car(Td),
            Rec = al_cdr(Td),
            Tname = al_at(Rec, 0),
            case maps:is_key(Tname, SeenTypes) of
                true -> al_cons(nil, ("duplicate type declaration: " ++ al_str(Tname)));
                false ->
                    St2 = al_put(SeenTypes, Tname, true),
                    case (Kind =:= data) of
                        true ->
                            xal_let_ok(
                                (vr(xal_check_dup_variants_in_vs(Tname, al_at(Rec, 1), SeenVariants)))(),
                                xal_check_dup_tdecls_loop(al_cdr(Tdecls), St2, vr)
                            );
                        false -> xal_check_dup_tdecls_loop(al_cdr(Tdecls), St2, SeenVariants)
                    end
            end
    end.

%% Extracts the declared type name from a tagged `(struct . rec)` or `(data . rec)` declaration.
xal_tdecl_name(Td) ->
    al_at(al_cdr(Td), 0).

%% Maps every declared struct/data type name to t for type-dependency resolution.
% -spec xal_build_tdecl_name_map(list(any()), xal_symuset()) -> xal_symuset().
xal_build_tdecl_name_map(Tdecls, M) ->
    case (Tdecls =:= nil orelse Tdecls =:= []) of
        true -> M;
        false -> xal_build_tdecl_name_map(al_cdr(Tdecls), al_put(M, xal_tdecl_name(al_car(Tdecls)), true))
    end.

%% Collects non-self references to user-declared types inside a single type expression.
xal_collect_ty_deps(Ty, SelfName, Tmap, Acc) ->
    case is_atom(Ty) of
        true -> case ((not (Ty =:= SelfName)) andalso maps:is_key(Ty, Tmap)) of
            true -> xal_add_uniq(Ty, Acc);
            false -> Acc
        end;
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso al_truthy(xal_proper_list_p(Ty))) of
            true -> xal_collect_tylist_deps(Ty, SelfName, Tmap, Acc);
            false -> Acc
        end
    end.

%% Collects user-type dependencies across a list of field or argument type expressions.
xal_collect_tylist_deps(Tys, SelfName, Tmap, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> Acc;
        false ->
            xal_collect_tylist_deps(
                al_cdr(Tys),
                SelfName,
                Tmap,
                xal_collect_ty_deps(al_car(Tys), SelfName, Tmap, Acc)
            )
    end.

%% Collects user-type dependencies referenced across all variants of a `data` declaration.
xal_collect_variants_deps(Vs, SelfName, Tmap, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Acc;
        false ->
            xal_collect_variants_deps(
                al_cdr(Vs),
                SelfName,
                Tmap,
                xal_collect_tylist_deps(al_at(al_car(Vs), 2), SelfName, Tmap, Acc)
            )
    end.

%% Constructs the dependency graph among user-declared struct and data types for emission ordering.
% -spec xal_build_tdecl_deps(list(any()), xal_symset(), xal_symlistumap()) -> xal_symlistumap().
xal_build_tdecl_deps(Tdecls, Tmap, Depmap) ->
    case (Tdecls =:= nil orelse Tdecls =:= []) of
        true -> Depmap;
        false ->
            Td = al_car(Tdecls),
            Kind = al_car(Td),
            Rec = al_cdr(Td),
            Tn = al_at(Rec, 0),
            Deps = case (Kind =:= data) of
                true -> xal_collect_variants_deps(al_at(Rec, 1), Tn, Tmap, nil);
                false -> xal_collect_tylist_deps(al_at(Rec, 2), Tn, Tmap, nil)
            end,
            xal_build_tdecl_deps(al_cdr(Tdecls), Tmap, al_put(Depmap, Tn, Deps))
    end.

%% Picks the next struct/data declaration whose referenced user types have already been emitted.
xal_tdecl_topo_pick(Rem, Allowed, Emitted, Depmap, Skipped) ->
    case (Rem =:= nil orelse Rem =:= []) of
        true -> al_cons(nil, lists:reverse(Skipped));
        false ->
            Td = al_car(Rem),
            Tn = xal_tdecl_name(Td),
            case al_truthy(xal_deps_ready_p(maps:get(Tn, Depmap, nil), Allowed, Emitted)) of
                true -> al_cons(Td, xal_append_fast(lists:reverse(Skipped), al_cdr(Rem)));
                false -> xal_tdecl_topo_pick(al_cdr(Rem), Allowed, Emitted, Depmap, al_cons(Td, Skipped))
            end
    end.

%% Topologically sorts type declarations and fails closed on cyclic mutual type dependencies.
xal_tdecl_topo_sort_loop(Rem, Allowed, Emitted, Depmap, Acc) ->
    case (Rem =:= nil orelse Rem =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Pick = xal_tdecl_topo_pick(Rem, Allowed, Emitted, Depmap, nil),
            case al_null(al_car(Pick)) of
                true -> al_cons(nil, ("cyclic type dependency involving: " ++ al_str(xal_tdecl_name(al_car(Rem)))));
                false ->
                    Td = al_car(Pick),
                    Tn = xal_tdecl_name(Td),
                    xal_tdecl_topo_sort_loop(al_cdr(Pick), Allowed, al_put(Emitted, Tn, true), Depmap, al_cons(Td, Acc))
            end
    end.

%% Orders struct and data declarations so Lean sees every referenced type before its dependents.
xal_topo_sort_tdecls(Tdecls) ->
    Tmap = xal_build_tdecl_name_map(Tdecls, #{}),
    Depmap = xal_build_tdecl_deps(Tdecls, Tmap, #{}),
    xal_tdecl_topo_sort_loop(Tdecls, Tmap, #{}, Depmap, nil).

%% Pure-Int Expression Detector (for optional unboxed Int -> Int sibling emission)
%% Returns the 61-bit fixnum wrap modulus 2^61 computed via bigints to avoid fixnum overflow.
xal_fx_mod_const() ->
    ((1048576 * 1048576) * 2097152).

%% Returns the signed 61-bit fixnum half-range 2^60.
xal_fx_half_const() ->
    ((1048576 * 1048576) * 1048576).

%% Recognizes division and modulo operators that require nonzero divisors for total Int companions.
xal_div_op_p(Op) ->
    case Op of
        '/' -> true;
        mod -> true;
        'fx/' -> true;
        fxmod -> true;
        _ -> nil
    end.

%% Distinguishes fixnum division/modulo (whose divisor wraps mod 2^61) from unbounded division.
xal_fx_div_op_p(Op) ->
    case Op of
        'fx/' -> true;
        fxmod -> true;
        _ -> nil
    end.

%% Tests whether a literal divisor evaluates to zero (including multiples of 2^61 for fixnum ops).
xal_zero_lit_p(Expr, IsFx) ->
    case is_number(Expr) of
        true ->
            case al_truthy(IsFx) of
                true -> (al_mod(Expr, xal_fx_mod_const()) == 0);
                false -> (Expr == 0)
            end;
        false -> nil
    end.

%% Confirms a divisor is a compile-time nonzero integer literal so unboxed Int lowering cannot divide by zero.
xal_nonzero_lit_p(Expr, IsFx) ->
    (is_number(Expr) andalso (not al_truthy(xal_zero_lit_p(Expr, IsFx)))).

%% Recognizes integer arithmetic/bitwise operators that strictly accept two arguments.
xal_int_bin_only_op_p(Op) ->
    case Op of
        '/' -> true;
        mod -> true;
        'fx/' -> true;
        fxmod -> true;
        fxand -> true;
        fxor -> true;
        fxxor -> true;
        fxshl -> true;
        fxshr -> true;
        fxmulhi -> true;
        _ -> nil
    end.

%% Recognizes integer arithmetic and bitwise operators eligible for unboxed Lean `Int` companion emission.
xal_int_arith_op_p(Op) ->
    case Op of
        '+' -> true;
        '-' -> true;
        '*' -> true;
        '/' -> true;
        mod -> true;
        'fx+' -> true;
        'fx-' -> true;
        'fx*' -> true;
        'fx/' -> true;
        fxmod -> true;
        fxand -> true;
        fxor -> true;
        fxxor -> true;
        fxshl -> true;
        fxshr -> true;
        fxmulhi -> true;
        _ -> nil
    end.

%% Recognizes numeric comparison operators eligible as conditions inside unboxed `Int` expressions.
xal_int_cmp_op_p(Op) ->
    case Op of
        '<' -> true;
        '>' -> true;
        '<=' -> true;
        '>=' -> true;
        '=' -> true;
        'fx<' -> true;
        'fx>' -> true;
        'fx<=' -> true;
        'fx>=' -> true;
        'fx=' -> true;
        _ -> nil
    end.

%% Checks whether an `if` test is a binary integer comparison over pure-Int subexpressions.
xal_pure_int_cond_p(Expr, Vars) ->
    case (is_list(Expr) andalso Expr =/= []) of
        true ->
            case is_atom(al_car(Expr)) of
                true ->
                    case al_truthy(xal_int_cmp_op_p(al_car(Expr))) of
                        true ->
                            case (xal_proper_list_len(Expr) =:= 3) of
                                true ->
                                    case al_truthy(xal_pure_int_expr_p(al_nth(1, Expr), Vars)) of
                                        true ->
                                            xal_pure_int_expr_p(al_nth(2, Expr), Vars);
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

%% Verifies that every argument expression in an integer operator call is pure-Int.
xal_pure_int_args_p(Args, Vars) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false -> case al_truthy(xal_pure_int_expr_p(al_car(Args), Vars)) of
            true -> xal_pure_int_args_p(al_cdr(Args), Vars);
            false -> nil
        end
    end.

%% Checks that all let/let* bindings in a pure-Int function have integer-compatible types and values.
xal_pure_int_binds_p(Binds, Vars, SeqP) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> al_cons(true, Vars);
        false ->
            B = al_car(Binds),
            Lp = case ((is_list(B) andalso B =/= []) andalso (xal_proper_list_len(B) =:= 2)) of
                true -> xal_let_lhs_parts(al_car(B));
                false -> nil
            end,
            case ((not (Lp =:= nil orelse Lp =:= [])) andalso
                (al_null(al_at(Lp, 1)) orelse (xal_scalar_kind(al_at(Lp, 2)) =:= int)) andalso
                al_truthy(xal_pure_int_expr_p(al_car(al_cdr(B)), Vars))) of
                true ->
                    xal_pure_int_binds_p(
                        al_cdr(Binds),
                        case al_truthy(SeqP) of
                            true -> al_cons(al_at(Lp, 0), Vars);
                            false -> Vars
                        end,
                        SeqP
                    );
                false -> [nil]
            end
    end.

%% Extracts bound variable names from a let binding list to extend the pure-Int variable environment.
xal_bind_names(Binds, Acc) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> Acc;
        false ->
            B = al_car(Binds),
            Vsym = case (is_list(B) andalso B =/= []) of
                true -> xal_let_lhs_sym(al_car(B));
                false -> nil
            end,
            xal_bind_names(
                al_cdr(Binds),
                case (Vsym =:= nil orelse Vsym =:= []) of
                    true -> Acc;
                    false -> al_cons(Vsym, Acc)
                end
            )
    end.

%% Decides whether an expression stays strictly within total unboxed `Int` arithmetic for companion emission.
xal_pure_int_expr_p(Expr, Vars) ->
    case is_number(Expr) of
        true -> true;
        false -> case is_atom(Expr) of
            true -> (not al_null(member(Expr, Vars)));
            false -> case (not (is_list(Expr) andalso Expr =/= [])) of
                true -> nil;
                false -> case (not is_atom(al_car(Expr))) of
                    true -> nil;
                    false -> case (not al_truthy(xal_proper_list_p(Expr))) of
                        true -> nil;
                        false -> Hd = al_car(Expr),
                        Len = xal_proper_list_len(Expr),
                        case al_truthy(xal_div_op_p(Hd)) of
                            true -> case (Len =:= 3) of
                                true ->
                                    case al_truthy(xal_nonzero_lit_p(al_nth(2, Expr), xal_fx_div_op_p(Hd))) of
                                        true ->
                                            xal_pure_int_expr_p(al_nth(1, Expr), Vars);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                            false -> case al_truthy(xal_int_bin_only_op_p(Hd)) of
                                true -> case (Len =:= 3) of true -> xal_pure_int_args_p(al_cdr(Expr), Vars); false -> nil end;
                                false -> case al_truthy(xal_int_arith_op_p(Hd)) of
                                    true -> case (Len >= 2) of true -> xal_pure_int_args_p(al_cdr(Expr), Vars); false -> nil end;
                                    false -> case ((Hd =:= 'if') andalso (Len =:= 4)) of
                                        true -> case al_truthy(xal_pure_int_cond_p(al_nth(1, Expr), Vars)) of
                                            true ->
                                                case al_truthy(xal_pure_int_expr_p(al_nth(2, Expr), Vars)) of
                                                    true ->
                                                        xal_pure_int_expr_p(al_nth(3, Expr), Vars);
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                        false -> case (((Hd =:= 'let') orelse (Hd =:= 'par-let')) andalso
                                            (Len =:= 3) andalso
                                            al_truthy(xal_proper_list_p(al_car(al_cdr(Expr))))) of
                                            true -> case al_truthy(xal_let_binds_no_dup_p(al_car(al_cdr(Expr)), #{})) of
                                                true ->
                                                    begin
                                                        Rb = xal_pure_int_binds_p(al_car(al_cdr(Expr)), Vars, nil),
                                                        case al_truthy(al_car(Rb)) of
                                                            true ->
                                                                xal_pure_int_expr_p(al_nth(2, Expr), xal_bind_names(al_car(al_cdr(Expr)), Vars));
                                                            false -> nil
                                                        end
                                                    end;
                                                false -> nil
                                            end;
                                            false -> case ((Hd =:= 'let*') andalso (Len =:= 3) andalso al_truthy(xal_proper_list_p(al_car(al_cdr(Expr))))) of
                                                true -> Rb_1 = xal_pure_int_binds_p(al_car(al_cdr(Expr)), Vars, true),
                                                case al_truthy(al_car(Rb_1)) of
                                                    true ->
                                                        xal_pure_int_expr_p(al_nth(2, Expr), al_cdr(Rb_1));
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
    end.

%% Tests whether a function has a single-expression pure-Int body eligible for an unboxed `_int` sibling.
xal_defun_pure_int_p(D) ->
    Params = al_at(D, 1),
    Body = al_at(D, 2),
    case (xal_proper_list_len(Body) =:= 1) of
        true ->
            xal_pure_int_expr_p(al_car(Body), Params);
        false -> nil
    end.

%% Identifies Lean 4 reserved words, tactics, and kernel axioms that must be suffixed when sanitizing names.
xal_lean_keyword_p(S) ->
    N = al_len(S),
    case ((N < 2) orelse (N > 13)) of
        true -> nil;
        false ->
            case al_at(S, 0) of
                97 -> ((S =:= "abbrev") orelse
                    (S =:= "axiom") orelse
                    (S =:= "at") orelse
                    (S =:= "as") orelse
                    (S =:= "admit"));
                98 -> (S =:= "by");
                99 -> ((S =:= "class") orelse (S =:= "calc") orelse (S =:= "casesOn"));
                100 -> ((S =:= "def") orelse (S =:= "do") orelse (S =:= "deriving"));
                101 -> ((S =:= "end") orelse
                    (S =:= "else") orelse
                    (S =:= "example") orelse
                    (S =:= "extends") orelse
                    (S =:= "exists") orelse
                    (S =:= "export"));
                102 -> ((S =:= "fun") orelse
                    (S =:= "for") orelse
                    (S =:= "from") orelse
                    (S =:= "fuel") orelse
                    (S =:= "false") orelse
                    (S =:= "forall"));
                104 -> ((S =:= "have") orelse (S =:= "hiding"));
                105 -> ((S =:= "if") orelse
                    (S =:= "in") orelse
                    (S =:= "import") orelse
                    (S =:= "inductive") orelse
                    (S =:= "instance") orelse
                    (S =:= "is"));
                108 -> ((S =:= "let") orelse (S =:= "lemma"));
                109 -> ((S =:= "match") orelse (S =:= "mutual") orelse (S =:= "macro"));
                110 -> ((S =:= "namespace") orelse (S =:= "noncomputable") orelse (S =:= "noConfusion"));
                111 -> ((S =:= "open") orelse (S =:= "opaque") orelse (S =:= "of"));
                112 -> ((S =:= "partial") orelse (S =:= "private") orelse (S =:= "protected") orelse (S =:= "prop"));
                114 -> ((S =:= "return") orelse (S =:= "rec") orelse (S =:= "renaming"));
                115 -> ((S =:= "structure") orelse
                    (S =:= "section") orelse
                    (S =:= "show") orelse
                    (S =:= "syntax") orelse
                    (S =:= "set_option") orelse
                    (S =:= "sorry") orelse
                    (S =:= "sorryAx"));
                116 -> ((S =:= "then") orelse
                    (S =:= "theorem") orelse
                    (S =:= "try") orelse
                    (S =:= "true") orelse
                    (S =:= "type") orelse
                    (S =:= "to"));
                117 -> ((S =:= "universe") orelse (S =:= "using"));
                118 -> (S =:= "variable");
                119 -> ((S =:= "with") orelse (S =:= "where"));
                _ -> nil
            end
    end.

%% Checks whether a byte is an ASCII alphanumeric or underscore allowed directly in Lean identifiers.
xal_is_ident_char(C) ->
    (((C >= 97) andalso (C =< 122)) orelse
        ((C >= 65) andalso (C =< 90)) orelse
        ((C >= 48) andalso (C =< 57)) orelse
        (C =:= 95)).

%% Translates Alien punctuation characters (`-`, `?`, `!`, `+`, etc.) into readable Lean identifier fragments.
xal_san_char(C) ->
    case (C =:= 45) of
        true -> "_";
        false -> case (C =:= 46) of
            true -> "_";
            false -> case (C =:= 47) of
                true -> "_";
                false -> case (C =:= 63) of
                    true -> "_p";
                    false -> case (C =:= 33) of
                        true -> "_bang";
                        false -> case (C =:= 43) of
                            true -> "_plus";
                            false -> case (C =:= 42) of
                                true -> "_star";
                                false -> case (C =:= 61) of
                                    true -> "_eq";
                                    false -> case (C =:= 60) of
                                        true -> "_lt";
                                        false -> case (C =:= 62) of
                                            true -> "_gt";
                                            false -> ("_c" ++ al_str(C) ++ "_")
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

%% Sanitizes each byte of a symbol name into a Lean-safe identifier string.
xal_san_loop(S, I, N, Start, Acc) ->
    case (I >= N) of
        true ->
            case ((Acc =:= nil orelse Acc =:= []) andalso (Start =:= 0)) of
                true -> S;
                false ->
                    Acc1 = case (Start < N) of
                        true -> al_cons(al_sub(S, Start, N), Acc);
                        false -> Acc
                    end,
                    bytes_concat(lists:reverse(Acc1))
            end;
        false ->
            C = al_at(S, I),
            case al_truthy(xal_is_ident_char(C)) of
                true -> xal_san_loop(S, al_wrap((I + 1)), N, Start, Acc);
                false ->
                    Acc1_1 = case (I > Start) of
                        true -> al_cons(al_sub(S, Start, I), Acc);
                        false -> Acc
                    end,
                    xal_san_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), al_cons(xal_san_char(C), Acc1_1))
            end
    end.

%% Maps an Alien top-level or type symbol to a Lean 4 identifier while avoiding keywords and reserved prefixes.
xal_lean_ident(Sym) ->
    Raw = case is_atom(Sym) of
        true -> al_str(Sym);
        false -> Sym
    end,
    San = xal_san_loop(Raw, 0, al_len(Raw), 0, nil),
    San1 = case (al_len(San) =:= 0) of
        true -> "v_empty";
        false -> San
    end,
    C0 = al_at(San1, 0),
    San2 = case ((C0 >= 48) andalso (C0 =< 57)) of
        true -> ("v_" ++ San1);
        false -> San1
    end,
    San3 = case (al_at(San2, 0) =:= 95) of
        true ->
            case (al_truthy(xal_str_starts_with_p(San2, "__xal_")) orelse
                al_truthy(xal_str_starts_with_p(San2, "_xa_result")) orelse
                al_truthy(xal_str_starts_with_p(San2, "_h_req")) orelse
                (San2 =:= "_h") orelse
                (San2 =:= "_")) of
                true -> ("u" ++ San2);
                false -> San2
            end;
        false -> San2
    end,
    case al_truthy(xal_lean_keyword_p(San3)) of
        true -> (San3 ++ "_v");
        false -> San3
    end.

%% Encode lexical identifiers injectively in a namespace reserved by
%% xal-lean-ident. A local cannot capture a different local or an emitted helper.
xal_var_encode_loop(Raw, I, N, Start, Acc) ->
    case (I >= N) of
        true ->
            case ((Acc =:= nil orelse Acc =:= []) andalso (Start =:= 0)) of
                true -> Raw;
                false ->
                    Acc1 = case (Start < N) of
                        true -> al_cons(al_sub(Raw, Start, N), Acc);
                        false -> Acc
                    end,
                    bytes_concat(lists:reverse(Acc1))
            end;
        false ->
            Byte = al_at(Raw, I),
            case (al_truthy(xal_is_ident_char(Byte)) andalso (not (Byte =:= 95))) of
                true -> xal_var_encode_loop(Raw, al_wrap((I + 1)), N, Start, Acc);
                false ->
                    Acc1_1 = case (I > Start) of
                        true -> al_cons(al_sub(Raw, Start, I), Acc);
                        false -> Acc
                    end,
                    xal_var_encode_loop(
                        Raw,
                        al_wrap((I + 1)),
                        N,
                        al_wrap((I + 1)),
                        al_cons(("_" ++ al_str(Byte) ++ "_"), Acc1_1)
                    )
            end
    end.

%% Encodes a local variable name injectively into the `__xal_var_` namespace so locals cannot clash or shadow helpers.
xal_lean_var(Sym) ->
    Raw = al_str(Sym),
    ("__xal_var_" ++ xal_var_encode_loop(Raw, 0, al_len(Raw), 0, nil)).

%% Escapes quotes, backslashes, and control characters for Lean 4 string literals.
xal_esc_loop(S, I, N, Start, Acc) ->
    case (I >= N) of
        true ->
            case ((Acc =:= nil orelse Acc =:= []) andalso (Start =:= 0)) of
                true -> S;
                false ->
                    Acc1 = case (Start < N) of
                        true -> al_cons(al_sub(S, Start, N), Acc);
                        false -> Acc
                    end,
                    bytes_concat(lists:reverse(Acc1))
            end;
        false ->
            C = al_at(S, I),
            Esc = case C of
                34 -> "\\\"";
                92 -> "\\\\";
                10 -> "\\n";
                13 -> "\\r";
                9 -> "\\t";
                _ -> nil
            end,
            case (Esc =:= nil orelse Esc =:= []) of
                true -> xal_esc_loop(S, al_wrap((I + 1)), N, Start, Acc);
                false ->
                    Acc1_1 = case (I > Start) of
                        true -> al_cons(al_sub(S, Start, I), Acc);
                        false -> Acc
                    end,
                    xal_esc_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), al_cons(Esc, Acc1_1))
            end
    end.

%% Wraps an Alien string in escaped double quotes for Lean 4 source emission.
xal_lean_str(S) ->
    ("\"" ++ xal_esc_loop(S, 0, al_len(S), 0, nil) ++ "\"").

%% Injective model tag of a data variant: the length-prefixed type name fixes the type/variant boundary, so
%% (data a_b (c)) and (data a (b_c)) get distinct tags (__data_3:a_b:c vs __data_1:a:b_c).  Only this prefix ever
%% starts a tag; every other AVal.err message is a short fixed word (type, div0, not-fixnum, ...).
xal_data_tag(Ty, Variant) ->
    ("__data_" ++ al_str(al_len(al_str(Ty))) ++ ":" ++ al_str(Ty) ++ ":" ++ al_str(Variant)).

%% Formats a Lean 4 integer literal, parenthesizing negative numbers to prevent application precedence bugs.
xal_lean_int(N) ->
    case (N < 0) of
        true -> ("(" ++ al_str(N) ++ ")");
        false -> al_str(N)
    end.

%% Lists wildcard patterns for every `AVal` constructor to auto-generate off-diagonal `decAVal` branches.
xal_aval_ctor_pats() ->
    [
        ".nil",
        ".int _",
        ".float _",
        ".str _",
        ".sym _",
        ".pair _ _",
        ".vec _",
        ".rawStruct _ _ _",
        ".i64vec _",
        ".f64vec _",
        ".f32vec _",
        ".i32vec _",
        ".u8vec _",
        ".map _",
        ".err _",
        ".strbuf _"
    ].

%% Prebuild the two fixed fragments of each disequality clause, sharing them across the matrix.
xal_decaval_fragments(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xal_decaval_fragments(
                al_cdr(Ps),
                al_cons(al_cons(("  | " ++ P ++ ", "), (P ++ " => isFalse (by intro h; cases h)\n")), Acc)
            )
    end.

%% Emit the off-diagonal clauses in constructor order, omitting the shared diagonal entry.
xal_decaval_offdiag_inner(P1, All, Acc) ->
    case (All =:= nil orelse All =:= []) of
        true -> Acc;
        false ->
            P2 = al_car(All),
            xal_decaval_offdiag_inner(
                P1,
                al_cdr(All),
                case (P1 =:= P2) of
                    true -> Acc;
                    false -> [al_cdr(P2) | al_cons(al_car(P1), Acc)]
                end
            )
    end.

%% Assemble the complete matrix in one final join to keep Lean branch order stable.
xal_decaval_offdiag_loop(Ps, All, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xal_decaval_offdiag_loop(al_cdr(Ps), All, xal_decaval_offdiag_inner(al_car(Ps), All, Acc))
    end.

%% Generate every distinct constructor case so `DecidableEq AVal` needs no overlapping catch-all.
xal_emit_decaval_offdiag() ->
    Ps = xal_decaval_fragments(xal_aval_ctor_pats(), nil),
    xal_decaval_offdiag_loop(Ps, Ps, nil).

%% Wave-T11 `fixnump` prelude chunk: `t` exactly for an exact integer inside Alien's 61-bit tagged-fixnum range
%% [-2^60, 2^60 - 1], so a wider BigInt, a float and every non-number are nil and a true `fixnump` test soundly
%% narrows an `int` or `num` value into the `i64` domain.
% local
% -spec xal_emit_prelude_fix61() -> string().
xal_emit_prelude_fix61() ->
    bytes_concat(
        [
            "@[simp] def aIsFix61 : AVal -> AVal\n",
            "  | AVal.int n => if decide (-1152921504606846976 ≤ n ∧ n ≤ 1152921504606846975) then aTrue else AVal.nil\n",
            "  | _ => AVal.nil\n"
        ]
    ).

%% Declare the boxed value type shared by the model and the generated definitions.
% local
% -spec xal_emit_prelude_aval() -> string().
xal_emit_prelude_aval() ->
    bytes_concat(
        [
            "set_option linter.unusedVariables false\n",
            "set_option linter.unusedSectionVars false\n\n",
            "inductive AVal where\n",
            "  | nil : AVal\n",
            "  | int : Int -> AVal\n",
            "  | float : UInt64 -> AVal\n",
            "  | str : List UInt8 -> AVal\n",
            "  | sym : String -> AVal\n",
            "  | pair : AVal -> AVal -> AVal\n",
            "  | vec : List AVal -> AVal\n",
            "  | rawStruct : Nat -> String -> List AVal -> AVal\n",
            "  | i64vec : List Int -> AVal\n",
            "  | f64vec : List UInt64 -> AVal\n",
            "  | f32vec : List UInt32 -> AVal\n",
            "  | i32vec : List Int -> AVal\n",
            "  | u8vec : List Int -> AVal\n",
            "  | map : List (AVal × AVal) -> AVal\n",
            "  | err : String -> AVal\n",
            "  | strbuf : List UInt8 -> AVal\n",
            "  deriving Repr, BEq\n\n"
        ]
    ).

%% Emit structural DecidableEq for AVal separately from runtime value equality.
% local
% -spec xal_emit_prelude_decidable_equality() -> string().
xal_emit_prelude_decidable_equality() ->
    bytes_concat(
        [
            "mutual\n",
            "def decAVal : (a b : AVal) -> Decidable (a = b)\n",
            "  | .nil, .nil => isTrue rfl\n",
            "  | .int a, .int b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .float a, .float b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .str a, .str b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .sym a, .sym b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .pair a1 a2, .pair b1 b2 =>\n",
            "    match decAVal a1 b1, decAVal a2 b2 with\n",
            "    | isTrue h1, isTrue h2 => isTrue (by subst h1; subst h2; rfl)\n",
            "    | isFalse h1, _ => isFalse (by intro he; cases he; exact h1 rfl)\n",
            "    | _, isFalse h2 => isFalse (by intro he; cases he; exact h2 rfl)\n",
            "  | .vec xs, .vec ys =>\n",
            "    match decAValList xs ys with\n",
            "    | isTrue h => isTrue (by subst h; rfl)\n",
            "    | isFalse h => isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .rawStruct k1 t1 xs, .rawStruct k2 t2 ys =>\n",
            "    if hk : k1 = k2 then\n",
            "      if ht : t1 = t2 then\n",
            "        match decAValList xs ys with\n",
            "        | isTrue h => isTrue (by subst hk; subst ht; subst h; rfl)\n",
            "        | isFalse h => isFalse (by intro he; cases he; exact h rfl)\n",
            "      else isFalse (by intro he; cases he; exact ht rfl)\n",
            "    else isFalse (by intro he; cases he; exact hk rfl)\n",
            "  | .i64vec xs, .i64vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .f64vec xs, .f64vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .f32vec xs, .f32vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .i32vec xs, .i32vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .u8vec xs, .u8vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .map xs, .map ys =>\n",
            "    match decAValPairs xs ys with\n",
            "    | isTrue h => isTrue (by subst h; rfl)\n",
            "    | isFalse h => isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .err a, .err b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .strbuf a, .strbuf b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            xal_emit_decaval_offdiag(),
            "def decAValList : (xs ys : List AVal) -> Decidable (xs = ys)\n",
            "  | [], [] => isTrue rfl\n",
            "  | x :: xs, y :: ys =>\n",
            "    match decAVal x y, decAValList xs ys with\n",
            "    | isTrue h1, isTrue h2 => isTrue (by subst h1; subst h2; rfl)\n",
            "    | isFalse h1, _ => isFalse (by intro he; cases he; exact h1 rfl)\n",
            "    | _, isFalse h2 => isFalse (by intro he; cases he; exact h2 rfl)\n",
            "  | [], _ :: _ | _ :: _, [] => isFalse (by intro h; cases h)\n",
            "def decAValPairs : (xs ys : List (AVal × AVal)) -> Decidable (xs = ys)\n",
            "  | [], [] => isTrue rfl\n",
            "  | (k1, v1) :: xs, (k2, v2) :: ys =>\n",
            "    match decAVal k1 k2, decAVal v1 v2, decAValPairs xs ys with\n",
            "    | isTrue hk, isTrue hv, isTrue hr => isTrue (by subst hk; subst hv; subst hr; rfl)\n",
            "    | isFalse hk, _, _ => isFalse (by intro he; cases he; exact hk rfl)\n",
            "    | _, isFalse hv, _ => isFalse (by intro he; cases he; exact hv rfl)\n",
            "    | _, _, isFalse hr => isFalse (by intro he; cases he; exact hr rfl)\n",
            "  | [], _ :: _ | _ :: _, [] => isFalse (by intro h; cases h)\n",
            "end\n\n",
            "instance : DecidableEq AVal := decAVal\n\n"
        ]
    ).

%% Declare the abstract interpreter for unmodelled values and the basic truth predicates.
% local
% -spec xal_emit_prelude_interpretation() -> string().
xal_emit_prelude_interpretation() ->
    bytes_concat(
        [
            "instance : Inhabited AVal := ⟨AVal.nil⟩\n",
            "-- Unspecified operations take an explicit interpretation, with no global instance or default result.\n",
            "class AValModel where\n",
            "  unmodelled : String -> AVal -> AVal\n",
            "  isPid : AVal -> Bool\n",
            "  isUnmodelledTag : String -> AVal -> Bool\n\n",
            "variable [AValModel]\n\n",
            "def aUnmodelled (tag : String) (v : AVal) : AVal := AValModel.unmodelled tag v\n\n",
            "-- Arithmetic over two UNVALIDATED ints could operate on floats at runtime; leave its result unspecified.\n",
            "def aUtdInt (op : String) (a b : Int) : Int :=\n",
            "  match aUnmodelled op (AVal.pair (AVal.int a) (AVal.int b)) with\n",
            "  | AVal.int n => n\n",
            "  | _ => 0\n\n",
            "abbrev aTrue : AVal := AVal.sym \"t\"\n",
            "@[simp] def aBool (b : Bool) : AVal := if b then aTrue else AVal.nil\n",
            "@[simp] def aTruth : AVal -> Bool | AVal.nil => false | _ => true\n",
            "@[simp] def aIsErr : AVal -> Bool | AVal.err _ => true | _ => false\n",
            "@[simp] theorem aTruth_aBool (b : Bool) : aTruth (aBool b) = b := by cases b <;> rfl\n\n"
        ]
    ).

%% Emit exact arithmetic, wrapped fixnum operations, and scalar comparisons.
% local
% -spec xal_emit_prelude_numbers() -> string().
xal_emit_prelude_numbers() ->
    bytes_concat(
        [
            "@[simp] def aAdd : AVal -> AVal -> AVal | AVal.int a, AVal.int b => AVal.int (a + b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a + Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
            "@[simp] def aSub : AVal -> AVal -> AVal | AVal.int a, AVal.int b => AVal.int (a - b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a - Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
            "@[simp] def aMul : AVal -> AVal -> AVal | AVal.int a, AVal.int b => AVal.int (a * b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a * Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
            "@[simp] def aDiv : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if b == 0 then AVal.err \"div0\" else AVal.int (Int.fdiv a b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a / Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
            "@[simp] def aMod : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if b == 0 then AVal.err \"div0\" else AVal.int (Int.fmod a b) | _, _ => AVal.err \"type\"\n",
            "abbrev aFxModVal : Int := 2305843009213693952\n",
            "abbrev aFxHalf   : Int := 1152921504606846976\n",
            "@[simp] def aIsFix (n : Int) : Bool := decide (n >= -aFxHalf ∧ n < aFxHalf)\n",
            "@[simp] def aFxWrap (n : Int) : Int :=\n",
            "  let m := Int.emod n aFxModVal\n",
            "  if m >= aFxHalf then m - aFxModVal else m\n",
            "@[simp] def aFxAddInt (a b : Int) : Int := aFxWrap (aFxWrap a + aFxWrap b)\n",
            "@[simp] def aFxSubInt (a b : Int) : Int := aFxWrap (aFxWrap a - aFxWrap b)\n",
            "@[simp] def aFxMulInt (a b : Int) : Int := aFxWrap (aFxWrap a * aFxWrap b)\n",
            "-- rt_b_fxmulhi: floor(a * b / 2^60) of the exact product, wrapped like fx* (only -2^60 * -2^60 wraps).\n",
            "@[simp] def aFxMulHiInt (a b : Int) : Int := aFxWrap (Int.fdiv (aFxWrap a * aFxWrap b) aFxHalf)\n",
            "@[simp] def aFxDivInt (a b : Int) : Int :=\n",
            "  let b' := aFxWrap b\n",
            "  if b' == 0 then 0 else aFxWrap (Int.fdiv (aFxWrap a) b')\n",
            "private theorem aFxWrap_of_bounds {n : Int} (h1 : -aFxHalf ≤ n) (h2 : n < aFxHalf) : aFxWrap n = n := by\n",
            "  simp only [aFxWrap, aFxModVal, aFxHalf] at *\n",
            "  by_cases hn : 0 ≤ n\n",
            "  · have hm : Int.emod n 2305843009213693952 = n := Int.emod_eq_of_lt hn (by omega)\n",
            "    rw [hm]; split <;> omega\n",
            "  · have hm : Int.emod n 2305843009213693952 = n + 2305843009213693952 := by\n",
            "      have h1 : Int.emod (n + 2305843009213693952) 2305843009213693952 = Int.emod n 2305843009213693952 :=\n",
            "        Int.add_emod_right n 2305843009213693952\n",
            "      rw [← h1]; exact Int.emod_eq_of_lt (by omega) (by omega)\n",
            "    rw [hm]; split <;> omega\n",
            "private theorem aFxWrap_bound_lo (n : Int) : -aFxHalf ≤ aFxWrap n := by\n",
            "  simp only [aFxWrap, aFxModVal, aFxHalf]\n",
            "  have h0 : 0 ≤ Int.emod n 2305843009213693952 := Int.emod_nonneg n (by omega)\n",
            "  have h1 : Int.emod n 2305843009213693952 < 2305843009213693952 := Int.emod_lt_of_pos n (by omega)\n",
            "  split <;> omega\n",
            "private theorem aFxWrap_bound_hi (n : Int) : aFxWrap n < aFxHalf := by\n",
            "  simp only [aFxWrap, aFxModVal, aFxHalf]\n",
            "  have h0 : 0 ≤ Int.emod n 2305843009213693952 := Int.emod_nonneg n (by omega)\n",
            "  have h1 : Int.emod n 2305843009213693952 < 2305843009213693952 := Int.emod_lt_of_pos n (by omega)\n",
            "  split <;> omega\n",
            "private theorem aFxWrap_idem (n : Int) : aFxWrap (aFxWrap n) = aFxWrap n :=\n",
            "  aFxWrap_of_bounds (aFxWrap_bound_lo n) (aFxWrap_bound_hi n)\n",
            "private theorem aFxWrap_aFxAddInt (a b : Int) : aFxWrap (aFxAddInt a b) = aFxAddInt a b := aFxWrap_idem _\n",
            "private theorem aFxWrap_aFxSubInt (a b : Int) : aFxWrap (aFxSubInt a b) = aFxSubInt a b := aFxWrap_idem _\n",
            "private theorem aFxWrap_aFxMulInt (a b : Int) : aFxWrap (aFxMulInt a b) = aFxMulInt a b := aFxWrap_idem _\n",
            "private theorem aFxWrap_aFxDivInt (a b : Int) : aFxWrap (aFxDivInt a b) = aFxDivInt a b := by\n",
            "  simp only [aFxDivInt]; split\n",
            "  · exact aFxWrap_of_bounds (by simp only [aFxHalf]; omega) (by simp only [aFxHalf]; omega)\n",
            "  · exact aFxWrap_idem _\n",
            "private theorem aFxMulInt_of_small {a b : Int} (ha0 : -1000000000 ≤ a) (ha1 : a ≤ 1000000000) (hb0 : -1000000000 ≤ b) (hb1 : b ≤ 1000000000) : aFxMulInt a b = a * b := by\n",
            "  have hwa : aFxWrap a = a := aFxWrap_of_bounds (by simp only [aFxHalf]; omega) (by simp only [aFxHalf]; omega)\n",
            "  have hwb : aFxWrap b = b := aFxWrap_of_bounds (by simp only [aFxHalf]; omega) (by simp only [aFxHalf]; omega)\n",
            "  have h1 : 0 ≤ (1000000000 + a) * (1000000000 - b) := Int.mul_nonneg (by omega) (by omega)\n",
            "  have h2 : 0 ≤ (1000000000 - a) * (1000000000 + b) := Int.mul_nonneg (by omega) (by omega)\n",
            "  have h3 : (1000000000 + a) * (1000000000 - b) + (1000000000 - a) * (1000000000 + b) = 2000000000000000000 - 2 * (a * b) := by grind\n",
            "  have h4 : 0 ≤ (1000000000 + a) * (1000000000 + b) := Int.mul_nonneg (by omega) (by omega)\n",
            "  have h5 : 0 ≤ (1000000000 - a) * (1000000000 - b) := Int.mul_nonneg (by omega) (by omega)\n",
            "  have h6 : (1000000000 + a) * (1000000000 + b) + (1000000000 - a) * (1000000000 - b) = 2000000000000000000 + 2 * (a * b) := by grind\n",
            "  have hp1 : -aFxHalf ≤ a * b := by simp only [aFxHalf]; omega\n",
            "  have hp2 : a * b < aFxHalf := by simp only [aFxHalf]; omega\n",
            "  simp only [aFxMulInt, hwa, hwb, aFxWrap_of_bounds hp1 hp2]\n",
            "@[simp] def aFxModInt (a b : Int) : Int :=\n",
            "  let b' := aFxWrap b\n",
            "  if b' == 0 then 0 else aFxWrap (Int.fmod (aFxWrap a) b')\n",
            "@[simp] def aFxAndInt (a b : Int) : Int :=\n",
            "  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat &&& (Int.emod b aFxModVal).toNat))\n",
            "@[simp] def aFxOrInt (a b : Int) : Int :=\n",
            "  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat ||| (Int.emod b aFxModVal).toNat))\n",
            "@[simp] def aFxXorInt (a b : Int) : Int :=\n",
            "  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat ^^^ (Int.emod b aFxModVal).toNat))\n",
            "@[simp] def aFxShlInt (a b : Int) : Int :=\n",
            "  let s := (Int.emod (aFxWrap b) 64).toNat\n",
            "  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat <<< s))\n",
            "@[simp] def aFxShrInt (a b : Int) : Int :=\n",
            "  let s := (Int.emod (aFxWrap b) 64).toNat\n",
            "  aFxWrap (Int.fdiv (aFxWrap a) ((2 : Int) ^ s))\n",
            "@[simp] def aFxAdd : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxAddInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxSub : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxSubInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxMul : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxMulInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxMulHi : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxMulHiInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxDiv : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if !(aIsFix a && aIsFix b) then AVal.err \"not-fixnum\" else if b == 0 then AVal.err \"div0\" else AVal.int (aFxWrap (Int.fdiv a b)) | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxMod : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if !(aIsFix a && aIsFix b) then AVal.err \"not-fixnum\" else if b == 0 then AVal.err \"div0\" else AVal.int (aFxWrap (Int.fmod a b)) | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxAnd : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxAndInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxOr  : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxOrInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxXor : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxXorInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxShl : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxShlInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxShr : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxShrInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxShlLit : AVal -> Int -> AVal | AVal.int a, k => if aIsFix a then AVal.int (aFxShlInt a k) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxShrLit : AVal -> Int -> AVal | AVal.int a, k => if aIsFix a then AVal.int (aFxShrInt a k) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aLt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a < b)) | AVal.float a, AVal.float b => aBool (Float.ofBits a < Float.ofBits b) | _, _ => AVal.err \"type\"\n",
            "@[simp] def aGt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a > b)) | AVal.float a, AVal.float b => aBool (Float.ofBits b < Float.ofBits a) | _, _ => AVal.err \"type\"\n",
            "@[simp] def aLe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a <= b)) | _, _ => AVal.err \"type\"\n",
            "@[simp] def aGe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a >= b)) | _, _ => AVal.err \"type\"\n",
            "@[simp] def aNumEq : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a = b)) | AVal.float a, AVal.float b => aBool (Float.ofBits a == Float.ofBits b) | _, _ => AVal.err \"type\"\n",
            "@[simp] def aFxLt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a < b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxGt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a > b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxLe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a <= b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxGe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a >= b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxEq : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a = b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aEq : AVal -> AVal -> AVal\n",
            "  | AVal.nil, AVal.nil => aTrue\n",
            "  | AVal.sym a, AVal.sym b => aBool (decide (a = b))\n",
            "  | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a = b)) else if aIsFix a || aIsFix b then AVal.nil else AVal.err \"eq-bigint\"\n",
            "  | AVal.nil, _ | _, AVal.nil | AVal.sym _, _ | _, AVal.sym _ => AVal.nil\n",
            "  | AVal.int a, _ => if aIsFix a then AVal.nil else AVal.err \"eq-bigint\"\n",
            "  | _, AVal.int b => if aIsFix b then AVal.nil else AVal.err \"eq-bigint\"\n",
            "  | _, _ => AVal.err \"eq-heap\"\n"
        ]
    ).

%% Emit recursive value equality and the NaN scans used by equality and map operations.
% local
% -spec xal_emit_prelude_value_equality() -> string().
xal_emit_prelude_value_equality() ->
    bytes_concat(
        [
            "@[simp] def aPairListAny (p : AVal × AVal -> Bool) : List (AVal × AVal) -> Bool\n",
            "  | [] => false\n",
            "  | hd :: tl => p hd || aPairListAny p tl\n",
            "@[simp] def aPairListAll (p : AVal × AVal -> Bool) : List (AVal × AVal) -> Bool\n",
            "  | [] => true\n",
            "  | hd :: tl => p hd && aPairListAll p tl\n",
            "@[simp] def aF64ListEq : List UInt64 -> List UInt64 -> Bool\n",
            "  | [], [] => true\n",
            "  | x :: xs, y :: ys => (Float.ofBits x == Float.ofBits y) && aF64ListEq xs ys\n",
            "  | _, _ => false\n",
            "@[simp] def aF32ListEq : List UInt32 -> List UInt32 -> Bool\n",
            "  | [], [] => true\n",
            "  | x :: xs, y :: ys => ((Float32.ofBits x).toFloat == (Float32.ofBits y).toFloat) && aF32ListEq xs ys\n",
            "  | _, _ => false\n",
            "mutual\n",
            "@[simp] def aValEq : AVal -> AVal -> Bool\n",
            "  | .nil, .nil => true\n",
            "  | .int a, .int b => decide (a = b)\n",
            "  | .float a, .float b => Float.ofBits a == Float.ofBits b\n",
            "  | .str a, .str b => decide (a = b)\n",
            "  | .sym a, .sym b => decide (a = b)\n",
            "  | .pair a1 a2, .pair b1 b2 => aValEq a1 b1 && aValEq a2 b2\n",
            "  | .vec xs, .vec ys => aValListEq xs ys\n",
            "  | .rawStruct k1 t1 xs, .rawStruct k2 t2 ys => decide (k1 = k2 ∧ t1 = t2) && aValListEq xs ys\n",
            "  | .rawStruct _ t xs, .vec (.sym t' :: ys) => decide (t = t') && aValListEq xs ys\n",
            "  | .vec (.sym t' :: xs), .rawStruct _ t ys => decide (t' = t) && aValListEq xs ys\n",
            "  | .i64vec xs, .i64vec ys => decide (xs = ys)\n",
            "  | .f64vec xs, .f64vec ys => aF64ListEq xs ys\n",
            "  | .f32vec xs, .f32vec ys => aF32ListEq xs ys\n",
            "  | .i32vec xs, .i32vec ys => decide (xs = ys)\n",
            "  | .u8vec xs, .u8vec ys => decide (xs = ys)\n",
            "  | .map xs, .map ys => aMapFwdEq xs ys && aPairListAll (fun q => aMapMemEq xs q.1 q.2) ys\n",
            "  | .err a, .err b => decide (a = b)\n",
            "  | _, _ => false\n",
            "@[simp] def aValListEq : List AVal -> List AVal -> Bool\n",
            "  | [], [] => true\n",
            "  | x :: xs, y :: ys => aValEq x y && aValListEq xs ys\n",
            "  | _, _ => false\n",
            "@[simp] def aMapFwdEq : List (AVal × AVal) -> List (AVal × AVal) -> Bool\n",
            "  | [], _ => true\n",
            "  | (k, v) :: rest, ys => aPairListAny (fun q => aValEq k q.1 && aValEq v q.2) ys && aMapFwdEq rest ys\n",
            "@[simp] def aMapMemEq : List (AVal × AVal) -> AVal -> AVal -> Bool\n",
            "  | [], _, _ => false\n",
            "  | (k, v) :: rest, k', v' => (aValEq k k' && aValEq v v') || aMapMemEq rest k' v'\n",
            "end\n",
            "@[simp] def aF64IsNaN (b : UInt64) : Bool :=\n",
            "  ((b &&& (0x7FF0000000000000 : UInt64)) == (0x7FF0000000000000 : UInt64)) &&\n",
            "  ((b &&& (0x000FFFFFFFFFFFFF : UInt64)) != (0 : UInt64))\n",
            "@[simp] def aF32IsNaN (b : UInt32) : Bool :=\n",
            "  ((b &&& (0x7F800000 : UInt32)) == (0x7F800000 : UInt32)) &&\n",
            "  ((b &&& (0x007FFFFF : UInt32)) != (0 : UInt32))\n",
            "@[simp] def aF64ListHasNaN : List UInt64 -> Bool\n",
            "  | [] => false\n",
            "  | x :: xs => aF64IsNaN x || aF64ListHasNaN xs\n",
            "@[simp] def aF32ListHasNaN : List UInt32 -> Bool\n",
            "  | [] => false\n",
            "  | x :: xs => aF32IsNaN x || aF32ListHasNaN xs\n",
            "mutual\n",
            "-- A builder is also opaque here: runtime `equal` on a strbuf is unspecified, so every comparison with one\n",
            "-- (equal, case, assoc, member, map keys) stays model-dependent.\n",
            "@[simp] def aHasNaN : AVal -> Bool\n",
            "  | .float b => aF64IsNaN b\n",
            "  | .strbuf _ => true\n",
            "  | .f64vec xs => aF64ListHasNaN xs\n",
            "  | .f32vec xs => aF32ListHasNaN xs\n",
            "  | .pair a b => aHasNaN a || aHasNaN b\n",
            "  | .vec xs => aHasNaNList xs\n",
            "  | .rawStruct _ _ xs => aHasNaNList xs\n",
            "  | .map xs => aHasNaNPairs xs\n",
            "  | _ => false\n",
            "@[simp] def aHasNaNList : List AVal -> Bool\n",
            "  | [] => false\n",
            "  | x :: xs => aHasNaN x || aHasNaNList xs\n",
            "@[simp] def aHasNaNPairs : List (AVal × AVal) -> Bool\n",
            "  | [] => false\n",
            "  | (k, v) :: xs => aHasNaN k || aHasNaN v || aHasNaNPairs xs\n",
            "end\n"
        ]
    ).

%% Recognize the length-prefixed marker used for runtime ADT tags.
% local
% -spec xal_emit_prelude_data_tag_marker() -> string().
xal_emit_prelude_data_tag_marker() ->
    bytes_concat(
        [
            "@[simp] def aIsDataTagStr (s : String) : Bool :=\n",
            "  match s.toList with\n",
            "  | '_' :: '_' :: 'd' :: 'a' :: 't' :: 'a' :: '_' :: _ => true\n",
            "  | _ => false\n"
        ]
    ).

%% Emit guarded equality, pattern matching, and basic pair and predicate operations.
% local
% -spec xal_emit_prelude_matching() -> string().
xal_emit_prelude_matching() ->
    bytes_concat(
        [
            "mutual\n",
            "@[simp] def aHasDataTagIntCmp : AVal -> AVal -> Bool\n",
            "  | .err s, .int _ => aIsDataTagStr s\n",
            "  | .int _, .err s => aIsDataTagStr s\n",
            "  | .pair a1 a2, .pair b1 b2 => aHasDataTagIntCmp a1 b1 || aHasDataTagIntCmp a2 b2\n",
            "  | .vec xs, .vec ys => decide (xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
            "  | .rawStruct _ t xs, .vec (.sym t' :: ys) => decide (t = t' ∧ xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
            "  | .vec (.sym t' :: xs), .rawStruct _ t ys => decide (t' = t ∧ xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
            "  | .rawStruct k1 t1 xs, .rawStruct k2 t2 ys => decide (k1 = k2 ∧ t1 = t2 ∧ xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
            "  | .map xs, .map ys => aHasDataTagIntCmpMap xs ys\n",
            "  | _, _ => false\n",
            "@[simp] def aHasDataTagIntCmpList : List AVal -> List AVal -> Bool\n",
            "  | [], [] => false\n",
            "  | x :: xs, y :: ys => aHasDataTagIntCmp x y || aHasDataTagIntCmpList xs ys\n",
            "  | _, _ => false\n",
            "@[simp] def aHasDataTagIntCmpMap : List (AVal × AVal) -> List (AVal × AVal) -> Bool\n",
            "  | [], _ => false\n",
            "  | (k, v) :: rest, ys => aPairListAny (fun q => aHasDataTagIntCmp k q.1 || aHasDataTagIntCmp v q.2) ys || aHasDataTagIntCmpMap rest ys\n",
            "end\n",
            "@[simp] def aEqual (a b : AVal) : AVal :=\n",
            "  if aHasNaN a || aHasNaN b then aUnmodelled \"equal-nan\" (AVal.pair a b)\n",
            "  else if aHasDataTagIntCmp a b then aUnmodelled \"equal-data-tag\" (AVal.pair a b)\n",
            "  else aBool (aValEq a b)\n",
            "-- An undecidable key comparison yields a marker over the scrutinee AND every remaining key: a 1-element list\n",
            "-- keeps the single-key \"case-opaque\" form expected by `alien-fuzz`'s `aCaseHit_int`, while multi-key lists use\n",
            "-- \"case-opaque-list\" over the remaining vector so neither later keys nor a 1-key vector can collide.\n",
            "@[simp] def aCaseHit (sc : AVal) : List AVal -> AVal\n",
            "  | [] => AVal.nil\n",
            "  | [k] =>\n",
            "    if aHasNaN sc || aHasNaN k || aHasDataTagIntCmp sc k then aUnmodelled \"case-opaque\" (AVal.pair sc k)\n",
            "    else if aValEq sc k then aTrue\n",
            "    else AVal.nil\n",
            "  | k :: k2 :: rest =>\n",
            "    if aHasNaN sc || aHasNaN k || aHasDataTagIntCmp sc k then aUnmodelled \"case-opaque-list\" (AVal.pair sc (AVal.vec (k :: k2 :: rest)))\n",
            "    else if aValEq sc k then aTrue\n",
            "    else aCaseHit sc (k2 :: rest)\n",
            "@[simp] def aPatEq (a b : AVal) : Option Bool :=\n",
            "  if aHasNaN a || aHasNaN b || aHasDataTagIntCmp a b then none else some (aValEq a b)\n",
            "@[simp] def aPatAnd : Option Bool -> Option Bool -> Option Bool\n",
            "  | some false, _ => some false\n",
            "  | some true, b => b\n",
            "  | none, some false => some false\n",
            "  | none, _ => none\n",
            "@[simp] def aPatOr : Option Bool -> Option Bool -> Option Bool\n",
            "  | some true, _ => some true\n",
            "  | some false, b => b\n",
            "  | none, _ => none\n",
            "-- Selects a `match` arm from its pattern test: a decided test picks the arm or the fallthrough outright, while\n",
            "-- an undecidable (none) test yields the model-dependent marker u, so BOTH the arm body and the fallthrough stay\n",
            "-- live under `if aTruth ...` and neither side's free variables can be discarded by the model.\n",
            "@[simp] def aPatTake : Option Bool -> AVal -> AVal\n",
            "  | some true, _ => aTrue\n",
            "  | some false, _ => AVal.nil\n",
            "  | none, u => u\n\n",
            "@[simp] def aCons (h t : AVal) : AVal := AVal.pair h t\n",
            "@[simp] def aCar : AVal -> AVal | AVal.pair h _ => h | _ => AVal.nil\n",
            "@[simp] def aListHeadOr : AVal -> AVal -> AVal | AVal.pair h _, _ => h | AVal.nil, d => d | _, _ => AVal.err \"list-head-or\"\n",
            "@[simp] def aCdr : AVal -> AVal | AVal.pair _ t => t | _ => AVal.nil\n",
            "@[simp] def aCadr (x : AVal) : AVal := aCar (aCdr x)\n",
            "@[simp] def aCddr (x : AVal) : AVal := aCdr (aCdr x)\n",
            "@[simp] def aCaar (x : AVal) : AVal := aCar (aCar x)\n",
            "@[simp] def aCdar (x : AVal) : AVal := aCdr (aCar x)\n",
            "@[simp] def aList : List AVal -> AVal | [] => AVal.nil | h :: t => AVal.pair h (aList t)\n",
            "@[simp] def aNull : AVal -> AVal | AVal.nil => aTrue | _ => AVal.nil\n",
            "@[simp] def aNot (x : AVal) : AVal := aBool (!aTruth x)\n",
            "@[simp] def aPairp : AVal -> AVal | AVal.pair _ _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aNumP : AVal -> AVal | AVal.int _ => aTrue | _ => AVal.nil\n",
            xal_emit_prelude_fix61(),
            "@[simp] def aSymP : AVal -> AVal | AVal.sym _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aStrP : AVal -> AVal | AVal.str _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aVecP : AVal -> AVal | AVal.vec _ => aTrue | AVal.rawStruct _ _ _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aI64VecP : AVal -> AVal | AVal.i64vec _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aF64VecP : AVal -> AVal | AVal.f64vec _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aF32VecP : AVal -> AVal | AVal.f32vec _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aI32VecP : AVal -> AVal | AVal.i32vec _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aU8VecP : AVal -> AVal | AVal.u8vec _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aMapP : AVal -> AVal | AVal.map _ => aTrue | _ => AVal.nil\n\n"
        ]
    ).

%% Emit map operations and the disjoint-key rewrite laws in the equality stage.
% local
% -spec xal_emit_prelude_maps() -> string().
xal_emit_prelude_maps() ->
    bytes_concat(
        [
            "-- Keep common scalar keys reducible in kernel computations. Compound keys use native structural equality.\n",
            "@[simp] def aKeyEq : AVal -> AVal -> Bool\n",
            "  | .sym x, .sym y => decide (x = y)\n",
            "  | .str x, .str y => decide (x = y)\n",
            "  | .int x, .int y => decide (x = y)\n",
            "  | .nil, .nil => true\n",
            "  | x, y => aValEq x y\n",
            "@[simp] def aMapEmpty : AVal := AVal.map []\n",
            "@[simp] def aMapAnyDataTagCmp (k : AVal) : List (AVal × AVal) -> Bool\n",
            "  | [] => false\n",
            "  | (k', _) :: rest => aHasDataTagIntCmp k k' || aMapAnyDataTagCmp k rest\n",
            "@[simp] theorem aMapAnyDataTagCmp_sym (s : String) (kvs : List (AVal × AVal)) :\n",
            "    aMapAnyDataTagCmp (AVal.sym s) kvs = false := by\n",
            "  induction kvs with | nil => rfl | cons hd tl ih => simp [aMapAnyDataTagCmp, aHasDataTagIntCmp, ih]\n",
            "@[simp] theorem aMapAnyDataTagCmp_str (s : List UInt8) (kvs : List (AVal × AVal)) :\n",
            "    aMapAnyDataTagCmp (AVal.str s) kvs = false := by\n",
            "  induction kvs with | nil => rfl | cons hd tl ih => simp [aMapAnyDataTagCmp, aHasDataTagIntCmp, ih]\n",
            "@[simp] theorem aMapAnyDataTagCmp_nil (kvs : List (AVal × AVal)) :\n",
            "    aMapAnyDataTagCmp AVal.nil kvs = false := by\n",
            "  induction kvs with | nil => rfl | cons hd tl ih => simp [aMapAnyDataTagCmp, aHasDataTagIntCmp, ih]\n",
            "@[simp] def aMapGetList (k : AVal) : List (AVal × AVal) -> AVal\n",
            "  | [] => AVal.nil\n",
            "  | (k', v') :: rest => if aKeyEq k k' then v' else aMapGetList k rest\n",
            "@[simp] def aMapGet : AVal -> AVal -> AVal\n",
            "  | AVal.map kvs, k => if aHasNaN k then aUnmodelled \"map-get-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-get-data-tag\" (AVal.pair (AVal.map kvs) k) else aMapGetList k kvs\n",
            "  | _, _ => AVal.nil\n",
            "@[simp] def aMapGetOrList (k d : AVal) : List (AVal × AVal) -> AVal\n",
            "  | [] => d\n",
            "  | (k', v') :: rest => if aKeyEq k k' then v' else aMapGetOrList k d rest\n",
            "-- Wave-T15: call-by-value `map-get-or` evaluates all three arguments, so an error in any of them propagates\n",
            "-- even when the key is present (a trapping default is never discarded).\n",
            "@[simp] def aMapGetOr : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.err e, _, _ => AVal.err e\n",
            "  | _, AVal.err e, _ => AVal.err e\n",
            "  | _, _, AVal.err e => AVal.err e\n",
            "  | AVal.map kvs, k, d => if aHasNaN k then aUnmodelled \"map-get-or-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-get-or-data-tag\" (AVal.pair (AVal.map kvs) k) else aMapGetOrList k d kvs\n",
            "  | _, _, _ => AVal.err \"map-get-or\"\n",
            "@[simp] def aMapRemoveList (k : AVal) : List (AVal × AVal) -> List (AVal × AVal)\n",
            "  | [] => []\n",
            "  | (k', v') :: rest => if aKeyEq k k' then aMapRemoveList k rest else (k', v') :: aMapRemoveList k rest\n",
            "@[simp] def aMapPut : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.map kvs, k, v => if aHasNaN k then aUnmodelled \"map-put-nan\" (AVal.pair (AVal.map kvs) (AVal.pair k v)) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-put-data-tag\" (AVal.pair (AVal.map kvs) (AVal.pair k v)) else AVal.map ((k, v) :: aMapRemoveList k kvs)\n",
            "  | m, k, v => if aHasNaN k then aUnmodelled \"map-put-nan\" (AVal.pair m (AVal.pair k v)) else AVal.map [(k, v)]\n",
            "@[simp] def aMapHasList (k : AVal) : List (AVal × AVal) -> Bool\n",
            "  | [] => false\n",
            "  | (k', _) :: rest => if aKeyEq k k' then true else aMapHasList k rest\n",
            "@[simp] def aMapHas : AVal -> AVal -> AVal\n",
            "  | AVal.map kvs, k => if aHasNaN k then aUnmodelled \"map-has-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-has-data-tag\" (AVal.pair (AVal.map kvs) k) else aBool (aMapHasList k kvs)\n",
            "  | _, _ => AVal.nil\n",
            "@[simp] def aMapDel : AVal -> AVal -> AVal\n",
            "  | AVal.map kvs, k => if aHasNaN k then aUnmodelled \"map-del-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-del-data-tag\" (AVal.pair (AVal.map kvs) k) else AVal.map (aMapRemoveList k kvs)\n",
            "  | _, _ => AVal.map []\n",
            "@[simp] def aMapLen : AVal -> AVal | AVal.map kvs => AVal.int kvs.length | _ => AVal.nil\n",
            "-- Wave-T15 record predicates: boolean presence, no duplicate keys, and the entry count as a Nat.\n",
            "@[simp] def aMapHasB : AVal -> AVal -> Bool | AVal.map kvs, k => aMapHasList k kvs | _, _ => false\n",
            "@[simp] def aMapNoDupList : List (AVal × AVal) -> Bool\n",
            "  | [] => true\n",
            "  | (k, _) :: rest => !(aMapHasList k rest) && aMapNoDupList rest\n",
            "@[simp] def aMapNoDup : AVal -> Bool | AVal.map kvs => aMapNoDupList kvs | _ => false\n",
            "@[simp] def aMapLenN : AVal -> Nat | AVal.map kvs => kvs.length | _ => 0\n",
            "-- Distinct key classes share no matching stored key.\n",
            "def aKeysDisjoint (k1 k2 : AVal) : Prop :=\n",
            "  aKeyEq k2 k1 = false ∧ ∀ key, aKeyEq k1 key = true → aKeyEq k2 key = false\n",
            "@[simp] theorem aMapGetList_remove_ne (k1 k2 : AVal) (kvs : List (AVal × AVal)) (h : aKeysDisjoint k1 k2) :\n",
            "    aMapGetList k2 (aMapRemoveList k1 kvs) = aMapGetList k2 kvs := by\n",
            "  induction kvs with\n",
            "  | nil => rfl\n",
            "  | cons hd tl ih =>\n",
            "    obtain ⟨k, v⟩ := hd\n",
            "    cases hk : aKeyEq k1 k with\n",
            "    | false => simp [-aKeyEq, aMapGetList, aMapRemoveList, hk, ih]\n",
            "    | true => simp [-aKeyEq, aMapGetList, aMapRemoveList, hk, h.2 k hk, ih]\n",
            "@[simp] theorem aMapGetOrList_remove_ne (k1 k2 d : AVal) (kvs : List (AVal × AVal)) (h : aKeysDisjoint k1 k2) :\n",
            "    aMapGetOrList k2 d (aMapRemoveList k1 kvs) = aMapGetOrList k2 d kvs := by\n",
            "  induction kvs with\n",
            "  | nil => rfl\n",
            "  | cons hd tl ih =>\n",
            "    obtain ⟨k, v⟩ := hd\n",
            "    cases hk : aKeyEq k1 k with\n",
            "    | false => simp [-aKeyEq, aMapGetOrList, aMapRemoveList, hk, ih]\n",
            "    | true => simp [-aKeyEq, aMapGetOrList, aMapRemoveList, hk, h.2 k hk, ih]\n",
            "@[simp] theorem aMapHasList_remove_ne (k1 k2 : AVal) (kvs : List (AVal × AVal)) (h : aKeysDisjoint k1 k2) :\n",
            "    aMapHasList k2 (aMapRemoveList k1 kvs) = aMapHasList k2 kvs := by\n",
            "  induction kvs with\n",
            "  | nil => rfl\n",
            "  | cons hd tl ih =>\n",
            "    obtain ⟨k, v⟩ := hd\n",
            "    cases hk : aKeyEq k1 k with\n",
            "    | false => simp [-aKeyEq, aMapHasList, aMapRemoveList, hk, ih]\n",
            "    | true => simp [-aKeyEq, aMapHasList, aMapRemoveList, hk, h.2 k hk, ih]\n"
        ]
    ).

%% Emit vector reads and runtime shape guards for typed values.
% local
% -spec xal_emit_prelude_shapes() -> string().
xal_emit_prelude_shapes() ->
    bytes_concat(
        [
            "-- aVecRaw: raw element read (used only by data-constructor tag tests). A data-constructor tag is a runtime-assigned\n",
            "-- numeric id (compilation dependent, printed as a number), modelled by the err marker `AVal.err tag`; aVecRef therefore\n",
            "-- returns the model-dependent aUnmodelled for any err element (a data tag, or the product of a trap).\n",
            "@[simp] def aVecRaw : AVal -> AVal -> AVal\n",
            "  | AVal.err e, _ => AVal.err e\n",
            "  | AVal.vec xs, AVal.int i =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.nil else (xs[ridx.toNat]?.getD AVal.nil)\n",
            "  | AVal.rawStruct _ tag fs, AVal.int i =>\n",
            "    let xs := AVal.sym tag :: fs\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.nil else (xs[ridx.toNat]?.getD AVal.nil)\n",
            "  | _, _ => AVal.nil\n",
            "@[simp] def aVecRef (v i : AVal) : AVal :=\n",
            "  match aVecRaw v i with\n",
            "  | AVal.err _ => aUnmodelled \"vec-ref-err\" (AVal.pair v i)\n",
            "  | x => x\n",
            "@[simp] def aPatDataTag (sv : AVal) (tag : String) : Option Bool :=\n",
            "  match aVecRaw sv (AVal.int 0) with\n",
            "  | AVal.err t => if aIsDataTagStr t then some (decide (t = tag)) else some false\n",
            "  | AVal.int _ => none\n",
            "  | _ => some false\n",
            "@[simp] def aVecGetOr (v i d : AVal) : AVal :=\n",
            "  match v, i with\n",
            "  | AVal.err _, _ => aUnmodelled \"vec-get-or-err\" (AVal.pair v i)\n",
            "  | AVal.vec xs, AVal.int idx =>\n",
            "    let ridx := if idx < 0 then idx + Int.ofNat xs.length else idx\n",
            "    if ridx < 0 then d\n",
            "    else match xs[ridx.toNat]? with\n",
            "      | none => d\n",
            "      | some (AVal.err _) => aUnmodelled \"vec-get-or-err\" (AVal.pair v i)\n",
            "      | some x => x\n",
            "  | AVal.vec _, _ => AVal.err \"vec-get-or-index\"\n",
            "  | AVal.rawStruct _ tag fs, AVal.int idx =>\n",
            "    let xs := AVal.sym tag :: fs\n",
            "    let ridx := if idx < 0 then idx + Int.ofNat xs.length else idx\n",
            "    if ridx < 0 then d\n",
            "    else match xs[ridx.toNat]? with\n",
            "      | none => d\n",
            "      | some (AVal.err _) => aUnmodelled \"vec-get-or-err\" (AVal.pair v i)\n",
            "      | some x => x\n",
            "  | AVal.rawStruct _ _ _, _ => AVal.err \"vec-get-or-index\"\n",
            "  | _, _ => AVal.err \"vec-get-or-vec\"\n",
            "@[simp] def aVecLen : AVal -> AVal\n",
            "  | AVal.vec xs => AVal.int xs.length\n",
            "  | AVal.rawStruct _ _ fs => AVal.int (fs.length + 1)\n",
            "  | _ => AVal.nil\n",
            "-- Typed i64 range guards (runtime: a typed i64 parameter / return / struct or data field outside the 61-bit fixnum range\n",
            "-- raises \"i64 overflow\"; all-i64 (raw) struct fields accept the full signed 64-bit range; a non-integer raises a type\n",
            "-- error).  A violated guard yields the unspecified-behaviour marker AVal.err or model-dependent aUnmodelled.\n",
            "@[simp] def aIn61 : AVal -> Bool\n",
            "  | AVal.int n => decide (-1152921504606846976 <= n ∧ n <= 1152921504606846975)\n",
            "  | _ => false\n",
            "@[simp] def aIn64 : AVal -> Bool\n",
            "  | AVal.int n => decide (-9223372036854775808 <= n ∧ n <= 9223372036854775807)\n",
            "  | _ => false\n",
            "-- Wave-T11 exact `int` and numeric `num`: an `int` is an arbitrary-precision mathematical integer with NO\n",
            "-- fix61 range (a typed `int` parameter / return / field only has to BE an integer at runtime), and a `num`\n",
            "-- is the numeric union i64 | int | f64.  Neither carries a 61-bit assumption, so no fx wrap/trap fact is\n",
            "-- ever available from them; the extractor fails closed on every fx op over `int` and on all arithmetic\n",
            "-- over `num` instead of modelling it.\n",
            "@[simp] def aIsInt : AVal -> Bool | AVal.int _ => true | _ => false\n",
            "@[simp] def aIsNum : AVal -> Bool | AVal.int _ => true | AVal.float _ => true | _ => false\n",
            "@[simp] def aGuard (ok : Bool) (v : AVal) : AVal := if ok then v else AVal.err \"i64-range\"\n",
            "@[simp] def aRet61 (v : AVal) : AVal := if aIn61 v then v else AVal.err \"i64-range\"\n",
            "@[simp] def aGuardTy (ok : Bool) (x v : AVal) : AVal := if ok then v else aUnmodelled \"type\" (AVal.pair x v)\n",
            "@[simp] def aGuardUnion (ok : Bool) (x v : AVal) : AVal := if ok then v else aUnmodelled \"union\" (AVal.pair x v)\n",
            "@[simp] def aGuardUnmodelled (tag : String) (x v : AVal) : AVal := aUnmodelled tag (AVal.pair x v)\n",
            "@[simp] def aGuardOptUnmodelled (tag : String) (x v : AVal) : AVal :=\n",
            "  match x with\n",
            "  | AVal.nil => v\n",
            "  | _ => aUnmodelled tag (AVal.pair x v)\n",
            "def aIsPid (v : AVal) : Bool := AValModel.isPid v\n"
        ]
    ).

%% Connect the truth predicate to the canonical true and nil values.
% local
% -spec xal_emit_prelude_truth_if() -> string().
xal_emit_prelude_truth_if() ->
    bytes_concat(["@[simp] theorem aTruth_if_true_nil (b : Bool) : (match (if b = true then aTrue else AVal.nil) with | AVal.nil => false | _ => true) = b := by cases b <;> rfl\n"]).

%% Emit vector writes and the remaining typed container and data guards.
% local
% -spec xal_emit_prelude_shape_predicates() -> string().
xal_emit_prelude_shape_predicates() ->
    bytes_concat(
        [
            "def aIsUnmodelledTag (tag : String) (v : AVal) : Bool := AValModel.isUnmodelledTag tag v\n",
            "@[simp] def aIsBoolMember : AVal -> Bool\n",
            "  | AVal.nil => true\n",
            "  | AVal.sym \"t\" => true\n",
            "  | v => aIsUnmodelledTag \"bool\" v\n",
            "@[simp] def aIsUnion : List (AVal -> Bool) -> AVal -> Bool\n",
            "  | [], _ => false\n",
            "  | p :: ps, v => p v || aIsUnion ps v\n",
            "@[simp] def aIsFloat : AVal -> Bool | AVal.float _ => true | _ => false\n",
            "@[simp] def aVecSet : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.vec xs, AVal.int i, v =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.vec xs else AVal.vec (xs.set ridx.toNat v)\n",
            "  | AVal.rawStruct k tag fs, AVal.int i, v =>\n",
            "    let n := fs.length + 1\n",
            "    let ridx := if i < 0 then i + Int.ofNat n else i\n",
            "    if ridx < 0 || ridx >= Int.ofNat n then AVal.err \"oob\"\n",
            "    else if ridx == 0 then AVal.vec (v :: fs)\n",
            "    else\n",
            "      let fs' := fs.set (ridx - 1).toNat v\n",
            "      if k == 0 && aIn64 v then AVal.rawStruct 0 tag fs'\n",
            "      else if k == 1 && aIsFloat v then AVal.rawStruct 1 tag fs'\n",
            "      else AVal.vec (AVal.sym tag :: fs')\n",
            "  | AVal.rawStruct _ _ _, _, _ => AVal.err \"oob\"\n",
            "  | x, _, _ => x\n",
            "@[simp] def aIsStr : AVal -> Bool | AVal.str _ => true | _ => false\n",
            "@[simp] def aIsSym : AVal -> Bool | AVal.sym _ => true | _ => false\n",
            "@[simp] def aIsPair : AVal -> Bool | AVal.pair _ _ => true | _ => false\n",
            "@[simp] def aIsList : AVal -> Bool | AVal.nil => true | AVal.pair _ _ => true | _ => false\n",
            "@[simp] def aIsVec : AVal -> Bool | AVal.vec _ => true | AVal.rawStruct _ _ _ => true | _ => false\n",
            "@[simp] def aIsPvec : AVal -> Bool\n",
            "  | AVal.vec [AVal.sym \"__pvec\", AVal.int cnt, AVal.int sh, root, AVal.vec tail] =>\n",
            "    decide (0 <= cnt ∧ cnt <= 1152921504606846975 ∧ 5 <= sh ∧ sh <= 60 ∧ sh % 5 = 0 ∧ tail.length = 32) &&\n",
            "    (match root with | AVal.nil => true | AVal.vec r => decide (r.length = 32) | _ => false)\n",
            "  | _ => false\n",
            "@[simp] def aIsMap : AVal -> Bool | AVal.map _ => true | _ => false\n",
            "@[simp] def aIsI64Vec : AVal -> Bool | AVal.i64vec _ => true | _ => false\n",
            "@[simp] def aIsF64Vec : AVal -> Bool | AVal.f64vec _ => true | _ => false\n",
            "@[simp] def aIsF32Vec : AVal -> Bool | AVal.f32vec _ => true | _ => false\n",
            "@[simp] def aIsI32Vec : AVal -> Bool | AVal.i32vec _ => true | _ => false\n",
            "@[simp] def aIsU8Vec : AVal -> Bool | AVal.u8vec _ => true | _ => false\n",
            "@[simp] def aIsOpt (p : AVal -> Bool) : AVal -> Bool\n",
            "  | AVal.nil => true\n",
            "  | v => p v\n",
            "@[simp] def aIsTuple (n : Nat) : AVal -> Bool\n",
            "  | AVal.vec xs => decide (xs.length = n)\n",
            "  | _ => false\n",
            "-- Plain-vec length guard matching AOT's subtag-104 check (rejects rawStruct subtags 120/152;\n",
            "-- boxed structs are subtag-104 vectors of nf + 1 elements incl. their slot-0 tag, matching aIsTuple and vec-len).\n",
            "@[simp] def aIsVecLen (n : Nat) : AVal -> Bool\n",
            "  | AVal.vec xs => decide (xs.length = n)\n",
            "  | _ => false\n",
            "@[simp] def aIsI64VecLen (n : Nat) : AVal -> Bool\n",
            "  | AVal.i64vec xs => decide (xs.length = n)\n",
            "  | _ => false\n",
            "@[simp] def aIsI32VecLen (n : Nat) : AVal -> Bool\n",
            "  | AVal.i32vec xs => decide (xs.length = n)\n",
            "  | _ => false\n",
            "@[simp] def aIsU8VecLen (n : Nat) : AVal -> Bool\n",
            "  | AVal.u8vec xs => decide (xs.length = n)\n",
            "  | _ => false\n",
            "@[simp] def aIsF64VecLen (n : Nat) : AVal -> Bool\n",
            "  | AVal.f64vec xs => decide (xs.length = n)\n",
            "  | _ => false\n",
            "@[simp] def aIsF32VecLen (n : Nat) : AVal -> Bool\n",
            "  | AVal.f32vec xs => decide (xs.length = n)\n",
            "  | _ => false\n",
            "@[simp] def aIsRawStruct (kind : Nat) (tag : String) (nf : Nat) : AVal -> Bool\n",
            "  | AVal.rawStruct k t fs => decide (k = kind ∧ t = tag ∧ fs.length = nf)\n",
            "  | _ => false\n",
            "@[simp] def aIsBoxedStruct (tag : String) (nf : Nat) : AVal -> Bool\n",
            "  | AVal.vec (AVal.sym t :: fs) => decide (t = tag ∧ fs.length = nf)\n",
            "  | _ => false\n",
            "@[simp] def aIsDataTag (tag : String) : AVal -> Bool\n",
            "  | AVal.vec (AVal.err t :: _) => if aIsDataTagStr t then decide (t = tag) else false\n",
            "  | AVal.vec (AVal.int k :: rest) => aIsUnmodelledTag (\"data:\" ++ tag) (AVal.vec (AVal.int k :: rest))\n",
            "  | _ => false\n"
        ]
    ).

%% Emit lane-specific vector models without changing the staged module boundary.
% local
% -spec xal_emit_prelude_vectors() -> string().
xal_emit_prelude_vectors() ->
    bytes_concat(
        [
            "@[simp] def aI64VecMake : AVal -> AVal -> AVal\n",
            "  | AVal.int n, AVal.int v => if n < 0 then AVal.nil else AVal.i64vec (List.replicate n.toNat v)\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aPairListToInts : AVal -> List Int\n",
            "  | AVal.pair (AVal.int h) t => h :: aPairListToInts t\n",
            "  | AVal.pair _ t => 0 :: aPairListToInts t\n",
            "  | _ => []\n",
            "@[simp] def aI64VecFromList (xs : AVal) : AVal := AVal.i64vec (aPairListToInts xs)\n",
            "@[simp] def aI64VecLen : AVal -> AVal | AVal.i64vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
            "@[simp] def aI64VecRef : AVal -> AVal -> AVal\n",
            "  | AVal.i64vec xs, AVal.int i =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.nil\n",
            "    else match xs[ridx.toNat]? with\n",
            "      | some v => AVal.int v\n",
            "      | none => AVal.nil\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aI64VecSet : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.i64vec xs, AVal.int i, AVal.int v =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.i64vec xs else AVal.i64vec (xs.set ridx.toNat v)\n",
            "  | x, _, _ => x\n",
            "@[simp] def aSumInts : List Int -> Int\n",
            "  | [] => 0\n",
            "  | n :: rest => n + aSumInts rest\n",
            "@[simp] def aI64VecSum : AVal -> AVal | AVal.i64vec xs => AVal.int (aSumInts xs) | _ => AVal.err \"type\"\n",
            "@[simp] def aI64VecLenTyped (xs : List Int) : Int := Int.ofNat xs.length\n",
            "@[simp] def aI64VecMakeTyped (n v : Int) : List Int := if n < 0 then [] else List.replicate n.toNat v\n",
            "@[simp] def aI64VecRefTyped (xs : List Int) (i : Int) : Int :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then 0 else (xs[ridx.toNat]?.getD 0)\n",
            "@[simp] def aI64VecSetTyped (xs : List Int) (i v : Int) : List Int :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then xs else xs.set ridx.toNat v\n",
            "@[simp] theorem aI64VecLenTyped_set (xs : List Int) (i v : Int) :\n",
            "    aI64VecLenTyped (aI64VecSetTyped xs i v) = aI64VecLenTyped xs := by\n",
            "  unfold aI64VecLenTyped aI64VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
            "@[simp] def aValToFloat : AVal -> Float\n",
            "  | AVal.float bits => Float.ofBits bits\n",
            "  | AVal.int n => Int.toFloat n\n",
            "  | _ => 0.0\n",
            "@[simp] def aValToF64Bits (v : AVal) : UInt64 := (aValToFloat v).toBits\n",
            "@[simp] def aF64VecRef : AVal -> AVal -> AVal\n",
            "  | AVal.f64vec xs, AVal.int i =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.nil\n",
            "    else match xs[ridx.toNat]? with\n",
            "      | some b => AVal.float b\n",
            "      | none => AVal.nil\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aF64VecSet : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.f64vec xs, AVal.int i, v =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.f64vec xs else AVal.f64vec (xs.set ridx.toNat (aValToF64Bits v))\n",
            "  | x, _, _ => x\n",
            "-- Round an integer's magnitude directly to f32, using the significand's low bit for ties.\n",
            "@[simp] def aIntToF32Bits (n : Int) : UInt32 :=\n",
            "  let mag := n.natAbs\n",
            "  let e := mag.log2\n",
            "  let sign : Nat := if n < 0 then 2147483648 else 0\n",
            "  if mag = 0 then 0\n",
            "  else if e > 127 then UInt32.ofNat (sign + 2139095040)\n",
            "  else\n",
            "    let step := 2 ^ (e - 23)\n",
            "    let q := mag / step\n",
            "    let r := mag % step\n",
            "    let mant := if e < 23 then q * 2 ^ (23 - e)\n",
            "                else if 2 * r > step ∨ (2 * r = step ∧ q % 2 = 1) then q + 1 else q\n",
            "    UInt32.ofNat (sign + (e + 126) * 8388608 + mant)\n",
            "@[simp] def aIntToF32Float (n : Int) : Float := (Float32.ofBits (aIntToF32Bits n)).toFloat\n",
            "@[simp] def aValToF32Bits : AVal -> UInt32\n",
            "  | AVal.int n => aIntToF32Bits n\n",
            "  | v => (aValToFloat v).toFloat32.toBits\n",
            "@[simp] def aI32Wrap (n : Int) : Int :=\n",
            "  let m := n % 4294967296\n",
            "  if m >= 2147483648 then m - 4294967296 else m\n",
            "@[simp] def aU8Wrap (n : Int) : Int := n % 256\n",
            "@[simp] def aF32VecMake : AVal -> AVal -> AVal\n",
            "  | AVal.int n, v => if n < 0 then AVal.nil else AVal.f32vec (List.replicate n.toNat (aValToF32Bits v))\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aPairListToF32Bits : AVal -> List UInt32\n",
            "  | AVal.pair h t => aValToF32Bits h :: aPairListToF32Bits t\n",
            "  | _ => []\n",
            "@[simp] def aF32VecFromList (xs : AVal) : AVal := AVal.f32vec (aPairListToF32Bits xs)\n",
            "@[simp] def aF32VecLen : AVal -> AVal | AVal.f32vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
            "@[simp] def aF32VecRef : AVal -> AVal -> AVal\n",
            "  | AVal.f32vec xs, AVal.int i =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.nil\n",
            "    else match xs[ridx.toNat]? with\n",
            "      | some b => AVal.float (Float32.ofBits b).toFloat.toBits\n",
            "      | none => AVal.nil\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aF32VecSet : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.f32vec xs, AVal.int i, v =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.f32vec xs else AVal.f32vec (xs.set ridx.toNat (aValToF32Bits v))\n",
            "  | x, _, _ => x\n",
            "@[simp] def aF32VecAdd : AVal -> AVal -> AVal\n",
            "  | AVal.f32vec xs, AVal.f32vec ys =>\n",
            "    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
            "    else AVal.f32vec (List.zipWith (fun a b => (Float32.ofBits a + Float32.ofBits b).toBits) xs ys)\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aF32VecScale : AVal -> AVal -> AVal\n",
            "  | AVal.f32vec xs, s =>\n",
            "    let sb := aValToF32Bits s\n",
            "    AVal.f32vec (xs.map (fun a => (Float32.ofBits a * Float32.ofBits sb).toBits))\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aF32VecDot : AVal -> AVal -> AVal\n",
            "  | AVal.f32vec xs, AVal.f32vec ys =>\n",
            "    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
            "    else AVal.float (List.foldl (fun acc p => acc + (Float32.ofBits p.1).toFloat * (Float32.ofBits p.2).toFloat) 0.0 (xs.zip ys)).toBits\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aF32VecSum : AVal -> AVal\n",
            "  | AVal.f32vec xs => AVal.float (xs.foldl (fun acc b => acc + (Float32.ofBits b).toFloat) 0.0).toBits\n",
            "  | _ => AVal.err \"type\"\n"
        ]
    ).

%% Emit narrow integer vectors and the typed lane helpers in their original order.
% local
% -spec xal_emit_prelude_small_vectors() -> string().
xal_emit_prelude_small_vectors() ->
    bytes_concat(
        [
            "@[simp] def aI32VecMake : AVal -> AVal -> AVal\n",
            "  | AVal.int n, AVal.int v => if n < 0 then AVal.nil else AVal.i32vec (List.replicate n.toNat (aI32Wrap v))\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aPairListToI32s : AVal -> List Int\n",
            "  | AVal.pair (AVal.int h) t => aI32Wrap h :: aPairListToI32s t\n",
            "  | AVal.pair _ t => 0 :: aPairListToI32s t\n",
            "  | _ => []\n",
            "@[simp] def aI32VecFromList (xs : AVal) : AVal := AVal.i32vec (aPairListToI32s xs)\n",
            "@[simp] def aI32VecLen : AVal -> AVal | AVal.i32vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
            "@[simp] def aI32VecRef : AVal -> AVal -> AVal\n",
            "  | AVal.i32vec xs, AVal.int i =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.nil\n",
            "    else match xs[ridx.toNat]? with\n",
            "      | some v => AVal.int (aI32Wrap v)\n",
            "      | none => AVal.nil\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aI32VecSet : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.i32vec xs, AVal.int i, AVal.int v =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.i32vec xs else AVal.i32vec (xs.set ridx.toNat (aI32Wrap v))\n",
            "  | x, _, _ => x\n",
            "@[simp] def aI32VecAdd : AVal -> AVal -> AVal\n",
            "  | AVal.i32vec xs, AVal.i32vec ys =>\n",
            "    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
            "    else AVal.i32vec (List.zipWith (fun a b => aI32Wrap (a + b)) xs ys)\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aI32VecDot : AVal -> AVal -> AVal\n",
            "  | AVal.i32vec xs, AVal.i32vec ys =>\n",
            "    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
            "    else AVal.int (List.foldl (fun acc p => acc + aI32Wrap p.1 * aI32Wrap p.2) 0 (xs.zip ys))\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aI32VecSum : AVal -> AVal | AVal.i32vec xs => AVal.int (aSumInts (xs.map aI32Wrap)) | _ => AVal.err \"type\"\n",
            "@[simp] def aU8VecMake : AVal -> AVal -> AVal\n",
            "  | AVal.int n, AVal.int v => if n < 0 then AVal.nil else AVal.u8vec (List.replicate n.toNat (aU8Wrap v))\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aPairListToU8s : AVal -> List Int\n",
            "  | AVal.pair (AVal.int h) t => aU8Wrap h :: aPairListToU8s t\n",
            "  | AVal.pair _ t => 0 :: aPairListToU8s t\n",
            "  | _ => []\n",
            "@[simp] def aU8VecFromList (xs : AVal) : AVal := AVal.u8vec (aPairListToU8s xs)\n",
            "@[simp] def aU8VecLen : AVal -> AVal | AVal.u8vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
            "@[simp] def aU8VecRef : AVal -> AVal -> AVal\n",
            "  | AVal.u8vec xs, AVal.int i =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.nil\n",
            "    else match xs[ridx.toNat]? with\n",
            "      | some v => AVal.int (aU8Wrap v)\n",
            "      | none => AVal.nil\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aU8VecSet : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.u8vec xs, AVal.int i, AVal.int v =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.u8vec xs else AVal.u8vec (xs.set ridx.toNat (aU8Wrap v))\n",
            "  | x, _, _ => x\n",
            "@[simp] def aU8FindList (target : Int) (idx : Int) : List Int -> Int\n",
            "  | [] => -1\n",
            "  | x :: xs => if x == target then idx else aU8FindList target (idx + 1) xs\n",
            "@[simp] def aU8VecFind : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.u8vec xs, AVal.int ch, AVal.int start =>\n",
            "    if start < 0 || start > Int.ofNat xs.length then AVal.err \"oob\"\n",
            "    else AVal.int (aU8FindList (aU8Wrap ch) start (xs.drop start.toNat))\n",
            "  | _, _, _ => AVal.err \"type\"\n",
            "@[simp] def aU8VecSum : AVal -> AVal | AVal.u8vec xs => AVal.int (aSumInts (xs.map aU8Wrap)) | _ => AVal.err \"type\"\n",
            "@[simp] def aI32VecLenTyped (xs : List Int) : Int := Int.ofNat xs.length\n",
            "@[simp] def aI32VecMakeTyped (n v : Int) : List Int := if n < 0 then [] else List.replicate n.toNat (aI32Wrap v)\n",
            "@[simp] def aI32VecRefTyped (xs : List Int) (i : Int) : Int :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then 0 else aI32Wrap (xs[ridx.toNat]?.getD 0)\n",
            "@[simp] def aI32VecSetTyped (xs : List Int) (i v : Int) : List Int :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then xs else xs.set ridx.toNat (aI32Wrap v)\n",
            "@[simp] def aI32VecAddTyped (xs ys : List Int) : List Int := List.zipWith (fun a b => aI32Wrap (a + b)) xs ys\n",
            "@[simp] def aI32VecDotTyped (xs ys : List Int) : Int :=\n",
            "  List.foldl (fun acc p => acc + aI32Wrap p.1 * aI32Wrap p.2) 0 (xs.zip ys)\n",
            "@[simp] def aI32VecSumTyped (xs : List Int) : Int := aSumInts (xs.map aI32Wrap)\n",
            "@[simp] theorem aI32VecLenTyped_set (xs : List Int) (i v : Int) :\n",
            "    aI32VecLenTyped (aI32VecSetTyped xs i v) = aI32VecLenTyped xs := by\n",
            "  unfold aI32VecLenTyped aI32VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
            "@[simp] def aU8VecLenTyped (xs : List Int) : Int := Int.ofNat xs.length\n",
            "@[simp] def aU8VecMakeTyped (n v : Int) : List Int := if n < 0 then [] else List.replicate n.toNat (aU8Wrap v)\n",
            "@[simp] def aU8VecRefTyped (xs : List Int) (i : Int) : Int :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then 0 else aU8Wrap (xs[ridx.toNat]?.getD 0)\n",
            "@[simp] def aU8VecSetTyped (xs : List Int) (i v : Int) : List Int :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then xs else xs.set ridx.toNat (aU8Wrap v)\n",
            "@[simp] theorem aU8VecLenTyped_set (xs : List Int) (i v : Int) :\n",
            "    aU8VecLenTyped (aU8VecSetTyped xs i v) = aU8VecLenTyped xs := by\n",
            "  unfold aU8VecLenTyped aU8VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
            "@[simp] def aU8VecFindTyped (xs : List Int) (ch start : Int) : Int :=\n",
            "  if start < 0 || start >= Int.ofNat xs.length then -1\n",
            "  else aU8FindList (aU8Wrap ch) start (xs.drop start.toNat)\n",
            "@[simp] def aF32Cast (x : Float) : Float := x.toFloat32.toFloat\n",
            "@[simp] def aF32VecLenTyped (xs : List Float) : Int := Int.ofNat xs.length\n",
            "@[simp] def aF32VecMakeTyped (n : Int) (v : Float) : List Float := if n < 0 then [] else List.replicate n.toNat (aF32Cast v)\n",
            "@[simp] def aF32VecRefTyped (xs : List Float) (i : Int) : Float :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then 0.0 else aF32Cast (xs[ridx.toNat]?.getD 0.0)\n",
            "@[simp] def aF32VecSetTyped (xs : List Float) (i : Int) (v : Float) : List Float :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then xs else xs.set ridx.toNat (aF32Cast v)\n",
            "@[simp] theorem aF32VecLenTyped_set (xs : List Float) (i : Int) (v : Float) :\n",
            "    aF32VecLenTyped (aF32VecSetTyped xs i v) = aF32VecLenTyped xs := by\n",
            "  unfold aF32VecLenTyped aF32VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
            "@[simp] def aF32VecAddTyped (xs ys : List Float) : List Float :=\n",
            "  List.zipWith (fun a b => (a.toFloat32 + b.toFloat32).toFloat) xs ys\n",
            "@[simp] def aF32VecScaleTyped (xs : List Float) (s : Float) : List Float :=\n",
            "  let s32 := s.toFloat32\n",
            "  xs.map (fun a => (a.toFloat32 * s32).toFloat)\n",
            "@[simp] theorem aF32VecLenTyped_scale (xs : List Float) (s : Float) :\n",
            "    aF32VecLenTyped (aF32VecScaleTyped xs s) = aF32VecLenTyped xs := by\n",
            "  simp [aF32VecLenTyped, aF32VecScaleTyped]\n",
            "@[simp] def aF32VecDotTyped (xs ys : List Float) : Float :=\n",
            "  List.foldl (fun acc p => acc + (p.1.toFloat32.toFloat * p.2.toFloat32.toFloat)) 0.0 (xs.zip ys)\n",
            "@[simp] def aF32VecSumTyped (xs : List Float) : Float :=\n",
            "  xs.foldl (fun acc x => acc + x.toFloat32.toFloat) 0.0\n"
        ]
    ).

%% Emit list access and the runtime equality semantics of association and membership.
% local
% -spec xal_emit_prelude_list_operations() -> string().
xal_emit_prelude_list_operations() ->
    bytes_concat(
        [
            "@[simp] def aAppend : AVal -> AVal -> AVal | AVal.pair h t, b => AVal.pair h (aAppend t b) | _, b => b\n",
            "@[simp] def aRevAcc : AVal -> AVal -> AVal | AVal.pair h t, acc => aRevAcc t (AVal.pair h acc) | _, acc => acc\n",
            "@[simp] def aReverse (xs : AVal) : AVal := aRevAcc xs AVal.nil\n",
            "@[simp] def aLenAcc : AVal -> Int -> Int | AVal.pair _ t, n => aLenAcc t (n + 1) | _, n => n\n",
            "-- runtime `length`: pair chain length; vector element count; string byte count; 0 for every other value (incl. typed vectors, maps, atoms)\n",
            "@[simp] def aLength : AVal -> AVal | AVal.vec xs => AVal.int xs.length | AVal.rawStruct _ _ fs => AVal.int (fs.length + 1) | AVal.str s => AVal.int (Int.ofNat s.length) | xs => AVal.int (aLenAcc xs 0)\n",
            "@[simp] def aNthNat : Nat -> AVal -> AVal\n",
            "  | 0, AVal.pair h _ => h\n",
            "  | n + 1, AVal.pair _ t => aNthNat n t\n",
            "  | _, _ => AVal.nil\n",
            "@[simp] def aNth : AVal -> AVal -> AVal\n",
            "  | AVal.int i, xs => if i < 0 then AVal.nil else aNthNat i.toNat xs\n",
            "  | _, _ => AVal.nil\n",
            "-- A key whose comparison with an element pairs a data-constructor tag with an integer (equal at runtime when the\n",
            "-- integer is the tag's numeric id) makes the rest of the search kernel-opaque, exactly like `equal` and `case`.\n",
            "@[simp] def aAssocList (k : AVal) : AVal -> AVal\n",
            "  | AVal.pair (AVal.pair k' v') rest =>\n",
            "    if aHasDataTagIntCmp k k' then aUnmodelled \"assoc-data-tag\" (AVal.pair k (AVal.pair (AVal.pair k' v') rest))\n",
            "    else if aKeyEq k k' then AVal.pair k' v' else aAssocList k rest\n",
            "  | AVal.pair _ rest => aAssocList k rest\n",
            "  | _ => AVal.nil\n",
            "@[simp] def aAssoc (k xs : AVal) : AVal :=\n",
            "  if aHasNaN k then aUnmodelled \"assoc-nan\" (AVal.pair k xs) else aAssocList k xs\n",
            "@[simp] def aMemberList (x : AVal) : AVal -> AVal\n",
            "  | AVal.pair h t =>\n",
            "    if aHasDataTagIntCmp x h then aUnmodelled \"member-data-tag\" (AVal.pair x (AVal.pair h t))\n",
            "    else if aKeyEq x h then AVal.pair h t else aMemberList x t\n",
            "  | _ => AVal.nil\n",
            "@[simp] def aMember (x xs : AVal) : AVal :=\n",
            "  if aHasNaN x then aUnmodelled \"member-nan\" (AVal.pair x xs) else aMemberList x xs\n"
        ]
    ).

%% Emit byte-aware string access, symbol folding, and basic text conversions.
% local
% -spec xal_emit_prelude_strings() -> string().
xal_emit_prelude_strings() ->
    bytes_concat(
        [
            "@[simp] def aStrLen : AVal -> AVal | AVal.str s => AVal.int (Int.ofNat s.length) | _ => AVal.err \"not-str\"\n",
            "@[simp] def aStrAppend : AVal -> AVal -> AVal | AVal.str a, AVal.str b => AVal.str (a ++ b) | _, _ => AVal.err \"not-str\"\n",
            "-- Runtime interns symbols from strings with ASCII-only case folding (A-Z -> a-z; bytes >= 0x80 untouched).\n",
            "@[simp] def aFoldSym (s : String) : String := String.ofList (s.toList.map Char.toLower)\n",
            "-- A symbol name is text: interning a byte string that is not UTF-8 is model-dependent.\n",
            "@[simp] def aBytesToSym (bs : List UInt8) : AVal :=\n",
            "  match aDecodeUtf8 bs with\n",
            "  | some s => AVal.sym (aFoldSym s)\n",
            "  | none => aUnmodelled \"non-utf8-sym\" (AVal.str bs)\n",
            "@[simp] def aSymToStr : AVal -> AVal | AVal.sym s => AVal.str (aUtf8 s) | AVal.nil => AVal.str (aUtf8 \"nil\") | _ => AVal.err \"not-sym\"\n",
            "@[simp] def aStrToSym : AVal -> AVal | AVal.str s => aBytesToSym s | _ => AVal.err \"not-str\"\n",
            "@[simp] def aNumToStr : AVal -> AVal\n",
            "  | AVal.int n => AVal.str (aUtf8 (toString n))\n",
            "  | AVal.float b => aUnmodelled \"number-to-string-float\" (AVal.float b)\n",
            "  | _ => AVal.err \"not-num\"\n"
        ]
    ).

%% Emit generic indexed operations after their specialized container models are available.
% local
% -spec xal_emit_prelude_indexed_containers() -> string().
xal_emit_prelude_indexed_containers() ->
    bytes_concat(
        [
            "@[simp] def aLen : AVal -> AVal\n",
            "  | AVal.str s => AVal.int (Int.ofNat s.length)\n",
            "  | AVal.vec xs => AVal.int xs.length\n",
            "  | AVal.rawStruct _ _ fs => AVal.int (fs.length + 1)\n",
            "  | AVal.i64vec xs => AVal.int xs.length\n",
            "  | AVal.f64vec xs => AVal.int xs.length\n",
            "  | AVal.f32vec xs => AVal.int xs.length\n",
            "  | AVal.i32vec xs => AVal.int xs.length\n",
            "  | AVal.u8vec xs => AVal.int xs.length\n",
            "  | AVal.map kvs => AVal.int kvs.length\n",
            "  | AVal.pair h t => AVal.int (aLenAcc (AVal.pair h t) 0)\n",
            "  | AVal.nil => AVal.int 0\n",
            "  | _ => AVal.err \"type\"\n",
            "@[simp] def aAt : AVal -> AVal -> AVal\n",
            "  | AVal.vec xs, AVal.int i => aVecRef (AVal.vec xs) (AVal.int i)\n",
            "  | AVal.rawStruct k tag fs, AVal.int i => aVecRef (AVal.rawStruct k tag fs) (AVal.int i)\n",
            "  | AVal.i64vec xs, AVal.int i => aI64VecRef (AVal.i64vec xs) (AVal.int i)\n",
            "  | AVal.f64vec xs, AVal.int i => aF64VecRef (AVal.f64vec xs) (AVal.int i)\n",
            "  | AVal.f32vec xs, AVal.int i => aF32VecRef (AVal.f32vec xs) (AVal.int i)\n",
            "  | AVal.i32vec xs, AVal.int i => aI32VecRef (AVal.i32vec xs) (AVal.int i)\n",
            "  | AVal.u8vec xs, AVal.int i => aU8VecRef (AVal.u8vec xs) (AVal.int i)\n",
            "  | AVal.str s, AVal.int i => aCharCodeAt (AVal.str s) (AVal.int i)\n",
            "  | AVal.pair h t, AVal.int i => aNth (AVal.int i) (AVal.pair h t)\n",
            "  | AVal.nil, AVal.int _ => AVal.nil\n",
            "-- Map indexing differs across runtimes. Preserve both operands in the model-dependent result.\n",
            "  | AVal.map kvs, k => aUnmodelled \"at-map\" (AVal.pair (AVal.map kvs) k)\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aPut : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.map kvs, k, v => aMapPut (AVal.map kvs) k v\n",
            "  | AVal.vec xs, AVal.int i, v => aVecSet (AVal.vec xs) (AVal.int i) v\n",
            "  | AVal.rawStruct k tag fs, i, v => aVecSet (AVal.rawStruct k tag fs) i v\n",
            "  | AVal.i64vec xs, AVal.int i, v => aI64VecSet (AVal.i64vec xs) (AVal.int i) v\n",
            "  | AVal.f64vec xs, AVal.int i, v => aF64VecSet (AVal.f64vec xs) (AVal.int i) v\n",
            "  | AVal.f32vec xs, AVal.int i, v => aF32VecSet (AVal.f32vec xs) (AVal.int i) v\n",
            "  | AVal.i32vec xs, AVal.int i, v => aI32VecSet (AVal.i32vec xs) (AVal.int i) v\n",
            "  | AVal.u8vec xs, AVal.int i, v => aU8VecSet (AVal.u8vec xs) (AVal.int i) v\n",
            "  | _, k, v => AVal.map [(k, v)]\n"
        ]
    ).

%% Emit the runtime printer, symbol escaping, and lenient integer parsing.
% local
% -spec xal_emit_prelude_printing() -> string().
xal_emit_prelude_printing() ->
    bytes_concat(
        [
            "-- Runtime printer (str of compound values). Escapes only \\t \\n \\r \" \\ inside strings; (quote x) prints as 'x;\n",
            "-- vectors print without a fixed depth cutoff (bounded by runtime stack trap); typed vectors / maps print as #<kind:N>.\n",
            "@[simp] def aEscList : List Char -> List Char\n",
            "  | [] => []\n",
            "  | c :: t => (if c = '\\n' then ['\\\\', 'n'] else if c = '\\t' then ['\\\\', 't'] else if c = '\\r' then ['\\\\', 'r'] else if c = '\"' then ['\\\\', '\"'] else if c = '\\\\' then ['\\\\', '\\\\'] else [c]) ++ aEscList t\n",
            "@[simp] def aIsQuoteSym : AVal -> Bool | AVal.sym s => decide (s = \"quote\") | _ => false\n",
            "-- Symbols print as their name unless the plain name would not read back (empty, nil, integer-like, \".\", leading #, ASCII A-Z, or any of whitespace ( ) ; ' \" ` , | \\): then |name| with | and \\ escaped.\n",
            "@[simp] def aSymBadChar (c : Char) : Bool := c = ' ' || c = '\\t' || c = '\\n' || c = '\\r' || c = '(' || c = ')' || c = ';' || c = '\\'' || c = '\"' || c = '`' || c = ',' || c = '|' || c = '\\\\' || (decide ('A' ≤ c) && decide (c ≤ 'Z'))\n",
            "@[simp] def aAllDigits : List Char -> Bool\n",
            "  | [] => true\n",
            "  | c :: t => decide ('0' ≤ c) && decide (c ≤ '9') && aAllDigits t\n",
            "@[simp] def aIntLike : List Char -> Bool\n",
            "  | [] => false\n",
            "  | c :: t => if c = '-' then (!t.isEmpty && aAllDigits t) else aAllDigits (c :: t)\n",
            "-- f64-literal-like names ([+-]? D+ (. D+)? ([eE] [+-]? D+)? with a fraction or exponent) also print as |name|: the readers turn them into floats.\n",
            "@[simp] def aSpanDig : List Char -> Nat × List Char\n",
            "  | [] => (0, [])\n",
            "  | c :: t => if decide ('0' ≤ c) && decide (c ≤ '9') then ((aSpanDig t).1 + 1, (aSpanDig t).2) else (0, c :: t)\n",
            "@[simp] def aSkipSign : List Char -> List Char\n",
            "  | [] => []\n",
            "  | c :: t => if c = '-' || c = '+' then t else c :: t\n",
            "@[simp] def aFloatTail (hasFrac : Bool) : List Char -> Bool\n",
            "  | [] => hasFrac\n",
            "  | c :: t => if c = 'e' || c = 'E' then (decide (0 < (aSpanDig (aSkipSign t)).1) && (aSpanDig (aSkipSign t)).2.isEmpty) else false\n",
            "@[simp] def aFloatFrac : List Char -> Bool\n",
            "  | '.' :: t => decide (0 < (aSpanDig t).1) && aFloatTail true (aSpanDig t).2\n",
            "  | l => aFloatTail false l\n",
            "@[simp] def aFloatLike (l : List Char) : Bool := decide (0 < (aSpanDig (aSkipSign l)).1) && aFloatFrac (aSpanDig (aSkipSign l)).2\n",
            "@[simp] def aSymNeedsBar (s : String) : Bool := s.isEmpty || decide (s = \"nil\") || decide (s = \".\") || decide (s.toList.head? = some '#') || aIntLike s.toList || aFloatLike s.toList || s.toList.any aSymBadChar\n",
            "@[simp] def aBarEsc : List Char -> List Char\n",
            "  | [] => []\n",
            "  | c :: t => (if c = '|' then ['\\\\', '|'] else if c = '\\\\' then ['\\\\', '\\\\'] else [c]) ++ aBarEsc t\n",
            "@[simp] def aSymRepr (s : String) : String := if aSymNeedsBar s then \"|\" ++ String.ofList (aBarEsc s.toList) ++ \"|\" else s\n",
            "mutual\n",
            "@[simp] def aHasUnprintable : AVal -> Bool\n",
            "  | .float _ => true\n",
            "  | .err _ => true\n",
            "  | .strbuf _ => true\n",
            "  | .str s => (aDecodeUtf8 s).isNone\n",
            "  | .pair a b => aHasUnprintable a || aHasUnprintable b\n",
            "  | .vec xs => aHasUnprintableList xs\n",
            "  | .rawStruct k _ xs => k == 1 || aHasUnprintableList xs\n",
            "  | _ => false\n",
            "@[simp] def aHasUnprintableList : List AVal -> Bool\n",
            "  | [] => false\n",
            "  | x :: xs => aHasUnprintable x || aHasUnprintableList xs\n",
            "end\n",
            "mutual\n",
            "@[simp] def aPrint : AVal -> String\n",
            "  | .nil => \"nil\"\n",
            "  | .int n => toString n\n",
            "  | .float _ => \"#<float>\"\n",
            "  | .str s => match aDecodeUtf8 s with | some t => \"\\\"\" ++ String.ofList (aEscList t.toList) ++ \"\\\"\" | none => \"#<bytes>\"\n",
            "  | .sym s => aSymRepr s\n",
            "  | .pair (.sym \"quote\") (.pair x .nil) => \"'\" ++ aPrint x\n",
            "  | .pair h t => \"(\" ++ aPrint h ++ aPrintTail t ++ \")\"\n",
            "  | .vec xs => \"#(\" ++ aPrintItems xs ++ \")\"\n",
            "  | .rawStruct _ tag xs => \"#(\" ++ aSymRepr tag ++ aPrintItemsTail xs ++ \")\"\n",
            "  | .i64vec xs => \"#<i64-vec:\" ++ toString xs.length ++ \">\"\n",
            "  | .f64vec xs => \"#<f64-vec:\" ++ toString xs.length ++ \">\"\n",
            "  | .f32vec xs => \"#<f32-vec:\" ++ toString xs.length ++ \">\"\n",
            "  | .i32vec xs => \"#<i32-vec:\" ++ toString xs.length ++ \">\"\n",
            "  | .u8vec xs => \"#<u8-vec:\" ++ toString xs.length ++ \">\"\n",
            "  | .map kvs => \"#<map:\" ++ toString kvs.length ++ \">\"\n",
            "  | .err _ => \"#<err>\"\n",
            "  | .strbuf _ => \"#<strbuf>\"\n",
            "@[simp] def aPrintTail : AVal -> String\n",
            "  | .nil => \"\"\n",
            "  | .pair h t => \" \" ++ aPrint h ++ aPrintTail t\n",
            "  | x => \" . \" ++ aPrint x\n",
            "@[simp] def aPrintItems : List AVal -> String\n",
            "  | [] => \"\"\n",
            "  | x :: xs => aPrint x ++ aPrintItemsTail xs\n",
            "@[simp] def aPrintItemsTail : List AVal -> String\n",
            "  | [] => \"\"\n",
            "  | x :: xs => \" \" ++ aPrint x ++ aPrintItemsTail xs\n",
            "end\n",
            "@[simp] def aStr : AVal -> AVal\n",
            "  | AVal.str s => AVal.str s\n",
            "  | AVal.sym s => AVal.str (aUtf8 s)\n",
            "  | AVal.int n => AVal.str (aUtf8 (toString n))\n",
            "  | AVal.nil => AVal.str (aUtf8 \"nil\")\n",
            "  | v => if aHasUnprintable v then aUnmodelled \"str\" v else AVal.str (aUtf8 (aPrint v))\n",
            "@[simp] def aSym : AVal -> AVal\n",
            "  | AVal.sym s => AVal.sym s\n",
            "  | AVal.str s => aBytesToSym s\n",
            "  | _ => AVal.err \"type\"\n",
            "-- Runtime integer parse (int / string-to-number on strings): skip leading ASCII blanks (9 10 13 32 only),\n",
            "-- optional single '+'/'-', then the maximal run of ASCII digits (value 0 if none); trailing text ignored; arbitrary precision.\n",
            "@[simp] def aSkipWs : List UInt8 -> List UInt8\n",
            "  | c :: t => if c = 32 || c = 10 || c = 13 || c = 9 then aSkipWs t else c :: t\n",
            "  | [] => []\n",
            "@[simp] def aDigitsAcc : List UInt8 -> Int -> Int\n",
            "  | c :: t, acc => if 48 <= c.toNat && c.toNat <= 57 then aDigitsAcc t (acc * 10 + Int.ofNat (c.toNat - 48)) else acc\n",
            "  | [], acc => acc\n",
            "@[simp] def aParseIntChars : List UInt8 -> Int\n",
            "  | 45 :: t => - aDigitsAcc t 0\n",
            "  | 43 :: t => aDigitsAcc t 0\n",
            "  | t => aDigitsAcc t 0\n",
            "@[simp] def aInt : AVal -> AVal\n",
            "  | AVal.int n => AVal.int n\n",
            "  | AVal.str s => AVal.int (aParseIntChars (aSkipWs s))\n",
            "  | AVal.float b => aUnmodelled \"int-float\" (AVal.float b)\n",
            "  | _ => AVal.err \"not-num\"\n",
            "\n"
        ]
    ).

%% Generate one source of truth for standalone extraction and the self-test module build.
%% Chunks carry their self-test module suffix, but standalone extraction concatenates them in source order.
% local
% -spec xal_emit_prelude_parts() -> list({string(), string()}).
xal_emit_prelude_parts() ->
    [
        al_cons("Core", (xal_emit_prelude_aval() ++ xal_emit_prelude_bytes_core())),
        al_cons("Dec", xal_emit_prelude_decidable_equality()),
        al_cons("Core", xal_emit_prelude_interpretation()),
        al_cons("Numbers", xal_emit_prelude_numbers()),
        al_cons("Equality", xal_emit_prelude_value_equality()),
        al_cons("Core", xal_emit_prelude_data_tag_marker()),
        al_cons("Equality", (xal_emit_prelude_matching() ++ xal_emit_prelude_maps())),
        al_cons("Shape", xal_emit_prelude_shapes()),
        al_cons("Core", xal_emit_prelude_truth_if()),
        al_cons("Shape", xal_emit_prelude_shape_predicates()),
        al_cons("Vectors", (xal_emit_prelude_vectors() ++ xal_emit_prelude_small_vectors())),
        al_cons("Equality", xal_emit_prelude_list_operations()),
        al_cons("Text", xal_emit_prelude_strings()),
        al_cons("", (xal_emit_prelude_bytes() ++ xal_emit_prelude_indexed_containers())),
        al_cons("Text", xal_emit_prelude_printing()),
        al_cons("", xal_emit_prelude_t18()),
        al_cons("", xal_emit_prelude_t21c())
    ].

%% Emit the full prelude in its original declaration order for ordinary extraction.
% -spec xal_emit_prelude_body() -> string().
xal_emit_prelude_body() ->
    bytes_concat(xal_list_map(fun(P) -> al_cdr(P) end, xal_emit_prelude_parts())).

%% Alien's Minimal Formal Core Prelude (pure Lean 4 Init only, ZERO Mathlib, ZERO sorry, exact DecidableEq)
xal_emit_prelude(ModName) ->
    bytes_concat(
        [
            "-- Mechanically extracted from pure Alien by alien-lean (Lean 4 Init only)\n",
            "namespace ",
            ModName,
            "\n\n",
            xal_emit_prelude_body()
        ]
    ).

%% Emits the standalone shared AlienPrelude.lean module compiled once and imported by extracted bridges.
% -spec xal_emit_prelude_standalone() -> string().
xal_emit_prelude_standalone() ->
    (xal_emit_prelude("AlienPrelude") ++ "\nend AlienPrelude\n").

%% Emits a proof-gate-compliant header importing AlienPrelude without `export` (valid under run_verify.aln).
% -spec xal_emit_prelude_open(any()) -> string().
xal_emit_prelude_open(ModName) ->
    bytes_concat(
        [
            "-- Mechanically extracted from pure Alien by alien-lean (Lean 4 Init only)\n",
            "import AlienPrelude\n\n",
            "namespace ",
            ModName,
            "\n\n",
            "set_option linter.unusedVariables false\n",
            "set_option linter.unusedSectionVars false\n\n",
            "open AlienPrelude\n",
            "variable [AValModel]\n\n"
        ]
    ).

%% Returns the space-separated export list of all AlienPrelude declarations re-exported into each self-test namespace.
xal_emit_prelude_exports() ->
    bytes_concat(
        [
            "AVal AValModel decAVal decAValList decAValPairs aUnmodelled aUtdInt aTrue aBool aTruth aIsErr aTruth_aBool ",
            "aAdd aSub aMul aDiv aMod aFxModVal aFxHalf aIsFix aFxWrap aFxAddInt ",
            "aFxSubInt aFxMulInt aFxMulHiInt aFxDivInt aFxModInt aFxAndInt aFxOrInt aFxXorInt aFxShlInt aFxShrInt aFxAdd ",
            "aFxSub aFxMul aFxMulHi aFxDiv aFxMod aFxAnd aFxOr aFxXor aFxShl aFxShr aFxShlLit ",
            "aFxShrLit aLt aGt aLe aGe aNumEq aFxLt aFxGt aFxLe aFxGe ",
            "aFxEq aEq aPairListAny aPairListAll aF64ListEq aF32ListEq aValEq aValListEq aMapFwdEq aMapMemEq ",
            "aF64IsNaN aF32IsNaN aF64ListHasNaN aF32ListHasNaN aHasNaN aHasNaNList aHasNaNPairs aIsDataTagStr aHasDataTagIntCmp aHasDataTagIntCmpList aHasDataTagIntCmpMap aEqual aCaseHit aPatEq aPatAnd aPatOr aPatTake aPatDataTag aCons ",
            "aCar aListHeadOr aCdr aCadr aCddr aCaar aCdar aList aNull aNot ",
            "aPairp aNumP aIsFix61 aSymP aStrP aVecP aI64VecP aF64VecP aF32VecP aI32VecP aU8VecP ",
            "aMapP aKeyEq aMapEmpty aMapAnyDataTagCmp aMapAnyDataTagCmp_sym aMapAnyDataTagCmp_str aMapAnyDataTagCmp_nil aMapGetList aMapGet aMapGetOrList aMapGetOr aMapRemoveList aMapPut aMapHasList ",
            "aMapHas aMapDel aMapLen aMapHasB aMapNoDupList aMapNoDup aMapLenN aKeysDisjoint aMapGetList_remove_ne aMapGetOrList_remove_ne aMapHasList_remove_ne aVecRaw aVecRef aVecGetOr ",
            "aVecSet aVecLen aIn61 aIn64 aIsInt aIsNum aGuard aRet61 aGuardTy aGuardUnion aGuardUnmodelled aGuardOptUnmodelled aIsPid aTruth_if_true_nil aIsUnmodelledTag aIsBoolMember aIsUnion aIsFloat aIsStr aIsSym aIsPair aIsList aIsVec aIsPvec aIsMap aIsI64Vec aIsF64Vec aIsF32Vec aIsI32Vec aIsU8Vec aIsOpt aIsTuple aIsVecLen aIsI64VecLen aIsI32VecLen aIsU8VecLen aIsF64VecLen aIsF32VecLen aIsRawStruct aIsBoxedStruct aIsDataTag aI64VecMake aPairListToInts aI64VecFromList aI64VecLen ",
            "aI64VecRef aI64VecSet aSumInts aI64VecSum aI64VecLenTyped aI64VecMakeTyped aI64VecRefTyped aI64VecSetTyped aI64VecLenTyped_set aValToFloat ",
            "aValToF64Bits aF64VecRef aF64VecSet aIntToF32Bits aIntToF32Float aValToF32Bits aI32Wrap aU8Wrap aF32VecMake aPairListToF32Bits ",
            "aF32VecFromList aF32VecLen aF32VecRef aF32VecSet aF32VecAdd aF32VecScale aF32VecDot aF32VecSum aI32VecMake aPairListToI32s ",
            "aI32VecFromList aI32VecLen aI32VecRef aI32VecSet aI32VecAdd aI32VecDot aI32VecSum aU8VecMake aPairListToU8s aU8VecFromList ",
            "aU8VecLen aU8VecRef aU8VecSet aU8FindList aU8VecFind aU8VecSum aI32VecLenTyped aI32VecMakeTyped aI32VecRefTyped aI32VecSetTyped ",
            "aI32VecAddTyped aI32VecDotTyped aI32VecSumTyped aI32VecLenTyped_set aU8VecLenTyped aU8VecMakeTyped aU8VecRefTyped aU8VecSetTyped aU8VecLenTyped_set aU8VecFindTyped ",
            "aF32Cast aF32VecLenTyped aF32VecMakeTyped aF32VecRefTyped aF32VecSetTyped aF32VecLenTyped_set aF32VecAddTyped aF32VecScaleTyped aF32VecLenTyped_scale aF32VecDotTyped ",
            "aF32VecSumTyped aAppend aRevAcc aReverse aLenAcc aLength aNthNat aNth aAssocList aAssoc ",
            "aMemberList aMember aStrLen aStrAppend aFoldSym aSymToStr aStrToSym aNumToStr aSubstring aCharCodeAt ",
            "aLen aAt aPut aEscList aIsQuoteSym aSymBadChar aAllDigits aIntLike aSpanDig aSkipSign ",
            "aFloatTail aFloatFrac aFloatLike aSymNeedsBar aBarEsc aSymRepr aHasUnprintable aHasUnprintableList aPrint aPrintTail ",
            "aPrintItems aPrintItemsTail aStr aSym aSkipWs aDigitsAcc aParseIntChars aInt aBytesToSym ",
            xal_emit_prelude_bytes_exports(),
            xal_emit_prelude_t18_exports(),
            xal_emit_prelude_t21c_exports()
        ]
    ).

%% Emits a self-test header importing the precompiled AlienPrelude .olean and re-exporting all prelude names into mod-name.
xal_emit_prelude_import(ModName) ->
    bytes_concat(
        [
            "-- Mechanically extracted from pure Alien by alien-lean (Lean 4 Init only)\n",
            "import AlienPrelude\n\n",
            "namespace ",
            ModName,
            "\n\n",
            "set_option linter.unusedVariables false\n\n",
            "open AlienPrelude\n",
            "export AlienPrelude (",
            xal_emit_prelude_exports(),
            ")\n",
            "namespace AVal\n",
            "export AlienPrelude.AVal (nil int float str sym pair vec rawStruct i64vec f64vec f32vec i32vec u8vec map err strbuf)\n",
            "end AVal\n\n",
            "set_option linter.unusedSectionVars false\n",
            "variable [AValModel]\n\n"
        ]
    ).

%% Extracts the struct-declaration map from the translator's 4-slot type environment vector.
xal_tenv_smap(Tenv) ->
    case (Tenv =:= nil orelse Tenv =:= []) of
        true -> nil;
        false -> al_at(Tenv, 0)
    end.

%% Extracts the `data` ADT declaration map from the translator's type environment vector.
xal_tenv_dmap(Tenv) ->
    case (Tenv =:= nil orelse Tenv =:= []) of
        true -> nil;
        false -> al_at(Tenv, 1)
    end.

%% Extracts the constructor-variant lookup map from the translator's type environment vector.
xal_tenv_vmap(Tenv) ->
    case (Tenv =:= nil orelse Tenv =:= []) of
        true -> nil;
        false -> al_at(Tenv, 2)
    end.

%% Extracts the typed struct-operation dispatch map from the translator's type environment vector.
xal_tenv_sop(Tenv) ->
    case (Tenv =:= nil orelse Tenv =:= []) of
        true -> nil;
        false -> al_at(Tenv, 3)
    end.

%% Extracts the Wave-T15 structural record shape registry from slot 5 of `tenv`, or nil when absent.
xal_tenv_rmap(Tenv) ->
    case ((not (Tenv =:= nil orelse Tenv =:= [])) andalso (al_len(Tenv) >= 6)) of
        true -> al_at(Tenv, 5);
        false -> nil
    end.

%% Returns a copy of `tenv` carrying the structural record shape registry `rmap` in slot 5.
xal_tenv_with_rmap(Tenv, Rmap) ->
    case (Tenv =:= nil orelse Tenv =:= []) of
        true -> nil;
        false ->
            al_vec([
                al_at(Tenv, 0),
                al_at(Tenv, 1),
                al_at(Tenv, 2),
                al_at(Tenv, 3),
                case (al_len(Tenv) >= 5) of
                    true -> al_at(Tenv, 4);
                    false -> nil
                end,
                Rmap
            ])
    end.

%% Emits a list of quoted S-expression elements as Lean `AVal` datum expressions.
xal_emit_datum_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_emit_datum_list(al_cdr(Xs), al_cons(xal_emit_datum(al_car(Xs)), Acc))
    end.

%% Translates a quoted Alien datum (scalar, symbol, vector literal, or pair tree) into a Lean `AVal` literal.
xal_emit_datum(D) ->
    case (D =:= nil orelse D =:= []) of
        true -> "AVal.nil";
        false -> case (D =:= true) of
            true -> "aTrue";
            false -> case is_number(D) of
                true -> ("(AVal.int " ++ xal_lean_int(D) ++ ")");
                false -> case is_list(D) of
                    true -> ("(AVal.str " ++ xal_lean_bytes(D) ++ ")");
                    false -> case is_atom(D) of
                        true -> ("(AVal.sym " ++ xal_lean_str(al_str(D)) ++ ")");
                        false -> case (is_tuple(D) andalso element(1, D) =:= al_vec) of
                            true -> ("(AVal.vec [" ++ xal_join(xal_emit_datum_list(xal_vec_to_list(D), nil), ", ") ++ "])");
                            false -> case ((is_list(D) andalso D =/= []) andalso
                                (al_car(D) =:= '__xa_vec_lit') andalso
                                al_truthy(xal_proper_list_p(al_cdr(D)))) of
                                true -> ("(AVal.vec [" ++ xal_join(xal_emit_datum_list(al_cdr(D), nil), ", ") ++ "])");
                                false -> case (is_list(D) andalso D =/= []) of
                                    true -> ("(AVal.pair " ++ xal_emit_datum(al_car(D)) ++ " " ++ xal_emit_datum(al_cdr(D)) ++ ")");
                                    false -> "AVal.nil"
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Translates a list of argument expressions into Lean `AVal` expressions in source order.
xal_emit_expr_list(Xs, Nf, IntVars, Tenv, Bvars, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xal_emit_expr_list(
                al_cdr(Xs),
                Nf,
                IntVars,
                Tenv,
                Bvars,
                al_cons(xal_emit_expr(al_car(Xs), Nf, IntVars, Tenv, Bvars), Acc)
            )
    end.

%% Left-folds a binary Lean function name over emitted argument strings for variadic operators.
xal_fold_left(Op, Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false -> xal_fold_left(Op, al_cdr(Items), ("(" ++ Op ++ " " ++ Acc ++ " " ++ al_car(Items) ++ ")"))
    end.

%% Right-folds a binary Lean function name (such as `aAppend`) over a reversed argument list.
xal_fold_right_rev(Op, Ritems, Acc) ->
    case (Ritems =:= nil orelse Ritems =:= []) of
        true -> Acc;
        false -> xal_fold_right_rev(Op, al_cdr(Ritems), ("(" ++ Op ++ " " ++ al_car(Ritems) ++ " " ++ Acc ++ ")"))
    end.

%% Emits sequential `progn`/`with-arena` expressions via chained Lean `let _ := ...;` bindings.
xal_emit_progn(Exprs, Nf, IntVars, Tenv, Bvars) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> "AVal.nil";
        false -> case al_null(al_cdr(Exprs)) of
            true -> xal_emit_expr(al_car(Exprs), Nf, IntVars, Tenv, Bvars);
            false -> ("(let _ := " ++ xal_emit_expr(al_car(Exprs), Nf, IntVars, Tenv, Bvars) ++ "; " ++ xal_emit_progn(al_cdr(Exprs), Nf, IntVars, Tenv, Bvars) ++ ")")
        end
    end.

%% Emits short-circuiting `and` using `aTruth`, returning the final value or `AVal.nil`.
xal_emit_and(Args, Nf, IntVars, Tenv, Bvars) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> "aTrue";
        false -> case al_null(al_cdr(Args)) of
            true -> xal_emit_expr(al_car(Args), Nf, IntVars, Tenv, Bvars);
            false -> ("(if aTruth " ++ xal_emit_expr(al_car(Args), Nf, IntVars, Tenv, Bvars) ++ " then " ++ xal_emit_and(al_cdr(Args), Nf, IntVars, Tenv, Bvars) ++ " else AVal.nil)")
        end
    end.

%% Emits short-circuiting `or`, binding each test to `__xal_or` so truthy operands evaluate once.
xal_emit_or(Args, Nf, IntVars, Tenv, Bvars) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> "AVal.nil";
        false -> case al_null(al_cdr(Args)) of
            true -> xal_emit_expr(al_car(Args), Nf, IntVars, Tenv, Bvars);
            false -> ("(let __xal_or := " ++ xal_emit_expr(al_car(Args), Nf, IntVars, Tenv, Bvars) ++ "; if aTruth __xal_or then __xal_or else " ++ xal_emit_or(al_cdr(Args), Nf, IntVars, Tenv, Bvars) ++ ")")
        end
    end.

%% Recognizes an unshadowed `t` cond clause as an unconditional fallback branch.
xal_emit_cond_default_p(Test, IntVars, Tenv, Bvars) ->
    ((Test =:= true) andalso
        (not al_truthy(member(Test, Bvars))) andalso
        (not al_truthy(member(Test, IntVars)))).

%% Translates `cond` clauses into nested Lean `if aTruth ... then ... else ...` expressions.
xal_emit_cond(Clauses, Nf, IntVars, Tenv, Bvars) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> "AVal.nil";
        false ->
            Cl = al_car(Clauses),
            Test = al_car(Cl),
            Body = al_cdr(Cl),
            IsDef = xal_emit_cond_default_p(Test, IntVars, Tenv, Bvars),
            Bstr = case (Body =:= nil orelse Body =:= []) of
                true -> case al_truthy(IsDef) of
                    true -> "aTrue";
                    false -> xal_emit_expr(Test, Nf, IntVars, Tenv, Bvars)
                end;
                false -> xal_emit_progn(Body, Nf, IntVars, Tenv, Bvars)
            end,
            case al_truthy(IsDef) of
                true -> Bstr;
                false -> ("(if aTruth " ++ xal_emit_expr(Test, Nf, IntVars, Tenv, Bvars) ++ " then " ++ Bstr ++ " else " ++ xal_emit_cond(al_cdr(Clauses), Nf, IntVars, Tenv, Bvars) ++ ")")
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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

