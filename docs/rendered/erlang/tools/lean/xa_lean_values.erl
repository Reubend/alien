% [Alien pure view (erlang) | 193 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xal_valid_case_clauses_p/2, xal_case_bare_vec_key_loop/1, xal_case_bare_vec_key_p/1, xal_case_key_list/2, xal_case_key_alts/2, xal_emit_case_clauses/5, xal_desugar_list_pat_rev/2, xal_desugar_list_pat/1, xal_aval_pat_vec_conds/6, xal_aval_join_pat_conds/1, xal_aval_or_conds/5, xal_aval_pat_conds/5, xal_aval_pat_vec_binds/7, xal_aval_pat_binds/6, xal_aval_wrap_binds_rev/2, xal_pat_list_has_adt_p/2, xal_pat_has_adt_p/2, xal_match_has_adt_p/2, xal_pat_or_lit_t_p/1, xal_tag_match_clauses/3, xal_match_expand_or_tagged_rev/3, xal_match_expand_or_clauses_rev/3, xal_or_pat_flat_alts/2, xal_digest_step/3, xal_digest_bytes/7, xal_arm_digest/3, xal_match_pat_test_as/4, xal_match_pat_test/3, xal_emit_or_guard_alts/7, xal_dist_pat_or/2, xal_dist_pat_or_alts/3, xal_dist_pat_args/2, xal_cart_cons_pats/4, xal_cons_each_tail/4, xal_wrap_ctor_arg_lists/3, xal_emit_match_clauses/6, xal_emit_match/6, xal_remove_sym/3, xal_remove_syms/2, xal_emit_let_star/6, xal_let_param_names/2, xal_let_val_exprs/6, xal_emit_let/6, xal_emit_mv_tmp_binds/3, xal_emit_mv_vars/4, xal_aval_data_tag_preds/3, xal_aval_union_member_pred/2, xal_aval_union_preds/3, xal_aval_type_pred_fn/2, xal_aval_wrap_val_guard/5, xal_aval_wrap_params_guards/5, xal_aval_wrap_ret_guard_def/3, xal_emit_mv_let/7, xal_emit_map_lit/2, xal_builtin_unary/1, xal_builtin_binary/1, xal_builtin_ternary/1, xal_builtin_quaternary/1, xal_builtin_quinary/1, xal_emit_lambda_capture_vals/4, xal_emit_lambda_guarded/5, xal_emit_expr/5, xal_fx_bin_int_fn/1, xal_fx_cmp_op_p/1, xal_int_op_str/1, xal_emit_int_args/2, xal_fold_infix/3, xal_emit_int_let_star/2, xal_int_let_val_exprs/2, xal_emit_int_let/2, xal_emit_int_expr/1, xal_fmt_params_loop/3, xal_lean_pascal_loop/5, xal_lean_pascal_ident/1, xal_lean_type_ident/1, xal_lean_variant_ident/1, xal_scalar_kind/1, xal_list_kind_p/1, xal_opt_kind_p/1, xal_kind_targs/1, xal_type_kind_list/6, xal_type_kind_in/5, xal_type_kind/3, xal_field_type_kind_in/4, xal_aval_field_guarded_p/5, xal_any_aval_field_guarded_p/5, xal_field_type_kind/3, xal_kind_lean_args/2, xal_kind_lean_type_inner/2, xal_kind_lean_type/1, xal_type_to_lean_args/5, xal_type_to_lean_inner/5, xal_type_to_lean/3, xal_type_to_lean_top/3, xal_type_decidable_eq_memo/6, xal_decl_decidable_eq_memo/6, xal_all_decidable_eq_memo/6, xal_all_decidable_eq_p_with/5, xal_kind_list_decidable_eq_p/3, xal_tyexpr_has_bool_p/4, xal_tyexpr_list_has_bool_p/4, xal_variants_have_bool_p/4, xal_kind_decidable_eq_p/3, xal_fmt_doc_params_loop/6, xal_emit_defun_doc/3, xal_fmt_tparam_binders_loop/2, xal_fmt_tparam_app_loop/2, xal_struct_field_lines/6, xal_struct_mk_elems/2, xal_struct_acc_fns/8, xal_struct_wilds/2, xal_emit_struct/3, xal_data_ctor_params/6, xal_tparam_ident_clash_p/2, xal_data_variant_lines/6, xal_data_decidable_eq_memo/6, xal_data_decidable_eq_p_with/5, xal_emit_data/3, xal_emit_type_decls_loop/4, xal_vt_get_nz_map/2, xal_vt_is_nz_p/3, xal_vt_mark_nz/3, xal_vt_get_fix_map/1, xal_vt_is_fix_p/2, xal_vt_mark_fix/2, xal_vt_mark_exact_int/2, xal_vt_is_exact_int_p/2, xal_i64vec_max_len/0, xal_i32vec_max_len/0, xal_f32vec_max_len/0, xal_u8vec_max_len/0, xal_i64_min_val/0, xal_i64_max_val/0, xal_i32_min_val/0, xal_i32_max_val/0, xal_vt_get_map_k/2, xal_vt_get_list_k/2, xal_vt_is_nonneg_p/2, xal_vt_mark_nonneg/2, xal_vt_is_cap_ok_p/2, xal_vt_mark_cap_ok/2, xal_alist_has_pair_p/3, xal_alist_drop_sym/3, xal_alist_get_sym/2, xal_vt_mark_lt_vlen/3, xal_vt_is_lt_vlen_p/3, xal_vt_mark_le_vlen/3, xal_vt_is_le_vlen_p/3, xal_vt_get_vlen_min/2, xal_vt_mark_vlen_min/3, xal_vt_get_vlen_exact/2, xal_vt_mark_vlen_exact/3, xal_vt_mark_vlen_alias/3, xal_vt_mark_eq_vlen/3, xal_vt_get_vlen_sym/2, xal_vt_link_vlen_sym_loop/5, xal_vt_mark_vlen_sym/3, xal_vt_get_ibound/2, xal_vt_refine_ibound/4, xal_map_drop_vlen_sym_val/4, xal_vt_clear_nz/2, xal_vt_clear_syms/2, xal_vt_put_var/3, xal_vec_len_op_max/1, xal_vec_base_sym/2, xal_i64vec_base_sym/2, xal_vec_len_expr_sym/2, xal_i64vec_len_expr_sym/2, xal_const_int_val/1, xal_safe_const_for_cmp/2, xal_safe_bound_for_cmp/2, xal_expr_ibound/2, xal_vec_make_max/1, xal_literal_list_elems/1, xal_vec_from_list_max/1, xal_vec_known_len_range/2, xal_i64vec_known_min_len/2, xal_vec_expr_len_sym/2, xal_eq_vlen_reach_loop/4, xal_eq_vlen_neighbors/3, xal_vec_same_len_p/3, xal_vt_bind_i64vec_info_in/5, xal_vt_bind_i64vec_info/4]).

%% Validates `case` clauses, rejecting improper key lists and multiple `else`/`t` defaults.
xal_valid_case_clauses_p(Cls, SeenDef) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> true;
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso
                al_truthy(xal_proper_list_p(Cl)) andalso
                (xal_proper_list_len(Cl) >= 2))) of
                true -> nil;
                false ->
                    K = al_car(Cl),
                    case ((K =:= 'else') orelse (K =:= true)) of
                        true -> case al_truthy(SeenDef) of
                            true -> nil;
                            false -> xal_valid_case_clauses_p(al_cdr(Cls), true)
                        end;
                        false -> case ((is_list(K) andalso K =/= []) andalso (not al_truthy(xal_proper_list_p(K)))) of
                            true -> nil;
                            false -> xal_valid_case_clauses_p(al_cdr(Cls), SeenDef)
                        end
                    end
            end
    end.

%% Scans `case` clauses for one keyed by a bare vector literal `#(a ...)`, stopping at the first non-clause.
xal_case_bare_vec_key_loop(Cls) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Cls)) andalso al_vecp(al_car(al_car(Cls)))) of
            true -> true;
            false -> xal_case_bare_vec_key_loop(al_cdr(Cls))
        end
    end.

%% Detects a `case` form (given its arguments, scrutinee first) with a bare vector clause key: the compiler reads it as
%% the key list `(__xa_vec_lit a ...)`, which the vector-alternative model would misstate, so extraction fails closed.
xal_case_bare_vec_key_p(Args) ->
    case (is_list(Args) andalso Args =/= []) of
        true ->
            xal_case_bare_vec_key_loop(al_cdr(Args));
        false -> nil
    end.

%% Runtime `case` key semantics (observed): an atom key is one alternative, a list key is a set of
%% alternatives (each compared with `equal`), nil / () is the empty set (never matches).
%% Collects the alternative datums from a parenthesized `case` key list.
xal_case_key_list(Xs, Acc) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xal_case_key_list(al_cdr(Xs), al_cons(al_car(Xs), Acc));
        false -> lists:reverse(Acc)
    end.

%% Normalizes a `case` clause key into its list of `equal`-matched alternatives (empty for `nil`).
xal_case_key_alts(Key, Acc) ->
    case (Key =:= nil orelse Key =:= []) of
        true -> nil;
        false -> case (is_list(Key) andalso Key =/= []) of
            true -> xal_case_key_list(Key, Acc);
            false -> [Key]
        end
    end.

%% Emits nested `aCaseHit __xal_sc [...]` checks for `case` arms, short-circuiting on `else`/`t`.
xal_emit_case_clauses(Clauses, Nf, IntVars, Tenv, Bvars) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> "AVal.nil";
        false ->
            Cl = al_car(Clauses),
            Key = al_car(Cl),
            Body = xal_emit_progn(al_cdr(Cl), Nf, IntVars, Tenv, Bvars),
            case ((Key =:= 'else') orelse (Key =:= true)) of
                true -> Body;
                false -> ("(if aTruth (aCaseHit __xal_sc [" ++ xal_join(xal_emit_datum_list(xal_case_key_alts(Key, nil), nil), ", ") ++ "])" ++ " then " ++ Body ++ " else " ++ xal_emit_case_clauses(al_cdr(Clauses), Nf, IntVars, Tenv, Bvars) ++ ")")
            end
    end.

%% Rebuilds a reversed `(list p1 p2 ...)` pattern into nested `(cons p1 (cons p2 nil))` patterns.
xal_desugar_list_pat_rev(Rpats, Acc) ->
    case (Rpats =:= nil orelse Rpats =:= []) of
        true -> Acc;
        false -> xal_desugar_list_pat_rev(al_cdr(Rpats), [cons, al_car(Rpats), Acc])
    end.

%% Desugars a `match` `(list ...)` pattern into nested `cons` patterns ending in `nil`.
xal_desugar_list_pat(Pats) ->
    xal_desugar_list_pat_rev(lists:reverse(Pats), nil).

%% Accumulates element-wise `aVecRef` pattern-match conditions across vector/struct/variant fields.
xal_aval_pat_vec_conds(Pats, Sv, Idx, Vmap, Smap, Acc) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> Acc;
        false ->
            Acc1 = xal_aval_pat_conds(
                al_car(Pats),
                ("(aVecRef " ++ Sv ++ " (AVal.int " ++ al_str(Idx) ++ "))"),
                Vmap,
                Smap,
                Acc
            ),
            xal_aval_pat_vec_conds(al_cdr(Pats), Sv, al_wrap((Idx + 1)), Vmap, Smap, Acc1)
    end.

%% Combines a non-empty list of Lean `Option Bool` pattern-condition expressions using `aPatAnd`.
xal_aval_join_pat_conds(Conds) ->
    xal_fold_left("aPatAnd", al_cdr(Conds), al_car(Conds)).

%% Disjunctively combines per-alternative Lean `Option Bool` predicates for an `(or ...)` match pattern.
xal_aval_or_conds(Alts, Sv, Vmap, Smap, Acc) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Cs = lists:reverse(xal_aval_pat_conds(al_car(Alts), Sv, Vmap, Smap, nil)),
            Cstr = case (Cs =:= nil orelse Cs =:= []) of
                true -> "(some true)";
                false -> xal_aval_join_pat_conds(Cs)
            end,
            xal_aval_or_conds(al_cdr(Alts), Sv, Vmap, Smap, al_cons(Cstr, Acc))
    end.

%% Compiles an Alien `match` pattern into Lean `Option Bool` predicates over the scrutinee (`none` means opaque/unmodelled).
xal_aval_pat_conds(Pat, Sv, Vmap, Smap, Acc) ->
    case al_truthy(xal_t18a_pat_p(Pat)) of
        true -> xal_t18a_pat_conds(Pat, Sv, Vmap, Smap, Acc);
        false -> case (Pat =:= nil orelse Pat =:= []) of
            true -> al_cons(("(some (decide (" ++ Sv ++ " = AVal.nil)))"), Acc);
            false -> case (Pat =:= true) of
                true -> al_cons(("(some (decide (" ++ Sv ++ " = aTrue)))"), Acc);
                false -> case (is_number(Pat) orelse is_list(Pat)) of
                    true -> al_cons(("(some (decide (" ++ Sv ++ " = " ++ xal_emit_datum(Pat) ++ ")))"), Acc);
                    false -> case (is_tuple(Pat) andalso element(1, Pat) =:= al_vec) of
                        true -> al_cons(("(aPatEq " ++ Sv ++ " " ++ xal_emit_datum(Pat) ++ ")"), Acc);
                        false -> case is_atom(Pat) of
                            true -> case (Pat =:= '_') of
                                true -> Acc;
                                false -> case ((not (Vmap =:= nil orelse Vmap =:= [])) andalso
                                    maps:is_key(Pat, Vmap) andalso
                                    al_null(al_at(maps:get(Pat, Vmap, nil), 2))) of
                                    true -> Vi = maps:get(Pat, Vmap, nil),
                                    Tag = xal_data_tag(al_at(Vi, 0), al_at(Vi, 1)),
                                    C0 = ("(some (aTruth (aVecP " ++ Sv ++ ")))"),
                                    C1 = ("(some (decide (aVecLen " ++ Sv ++ " = AVal.int 1)))"),
                                    C2 = ("(aPatDataTag " ++ Sv ++ " " ++ xal_lean_str(Tag) ++ ")"),
                                    [C2 | [C1 | al_cons(C0, Acc)]];
                                    false -> Acc
                                end
                            end;
                            false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                                al_truthy(xal_proper_list_p(Pat)) andalso
                                is_atom(al_car(Pat))) of
                                true -> Hd = al_car(Pat),
                                Args = al_cdr(Pat),
                                case ((Hd =:= quote) andalso (xal_proper_list_len(Args) =:= 1)) of
                                    true -> al_cons(("(aPatEq " ++ Sv ++ " " ++ xal_emit_datum(al_car(Args)) ++ ")"), Acc);
                                    false -> case (Hd =:= '__xa_vec_lit') of
                                        true -> al_cons(("(aPatEq " ++ Sv ++ " " ++ xal_emit_datum(Pat) ++ ")"), Acc);
                                        false -> case (Hd =:= 'or') of
                                            true -> case (Args =:= nil orelse Args =:= []) of
                                                true -> al_cons("(some false)", Acc);
                                                false ->
                                                    Aconds = xal_aval_or_conds(Args, Sv, Vmap, Smap, nil),
                                                    al_cons(xal_fold_left("aPatOr", al_cdr(Aconds), al_car(Aconds)), Acc)
                                            end;
                                            false -> case (Hd =:= list) of
                                                true -> xal_aval_pat_conds(xal_desugar_list_pat(Args), Sv, Vmap, Smap, Acc);
                                                false -> case ((Hd =:= cons) andalso (xal_proper_list_len(Args) =:= 2)) of
                                                    true -> _Th1 = Acc,
                                                    _Th2 = al_cons(("(some (aTruth (aPairp " ++ Sv ++ ")))"), _Th1),
                                                    _Th3 = xal_aval_pat_conds(al_nth(0, Args), ("(aCar " ++ Sv ++ ")"), Vmap, Smap, _Th2),
                                                    xal_aval_pat_conds(al_nth(1, Args), ("(aCdr " ++ Sv ++ ")"), Vmap, Smap, _Th3);
                                                    false -> case (Hd =:= vec) of
                                                        true -> K = xal_proper_list_len(Args),
                                                        Acc1 = [("(some (decide (aVecLen " ++ Sv ++ " = AVal.int " ++ al_str(K) ++ ")))") | al_cons(("(some (aTruth (aVecP " ++ Sv ++ ")))"), Acc)],
                                                        xal_aval_pat_vec_conds(Args, Sv, 0, Vmap, Smap, Acc1);
                                                        false -> case ((not (Vmap =:= nil orelse Vmap =:= [])) andalso maps:is_key(Hd, Vmap)) of
                                                            true -> Vi_1 = maps:get(Hd, Vmap, nil),
                                                            K_1 = xal_proper_list_len(al_at(Vi_1, 2)),
                                                            case (not (xal_proper_list_len(Args) =:= K_1)) of
                                                                true -> al_cons("(some false)", Acc);
                                                                false ->
                                                                    Tag_1 = xal_data_tag(al_at(Vi_1, 0), al_at(Vi_1, 1)),
                                                                    C0_1 = ("(some (aTruth (aVecP " ++ Sv ++ ")))"),
                                                                    C1_1 = ("(some (decide (aVecLen " ++ Sv ++ " = AVal.int " ++ al_str(al_wrap((K_1 + 1))) ++ ")))"),
                                                                    C2_1 = ("(aPatDataTag " ++ Sv ++ " " ++ xal_lean_str(Tag_1) ++ ")"),
                                                                    xal_aval_pat_vec_conds(Args, Sv, 1, Vmap, Smap, [C2_1 | [C1_1 | al_cons(C0_1, Acc)]])
                                                            end;
                                                            false -> case ((not (Smap =:= nil orelse Smap =:= [])) andalso maps:is_key(Hd, Smap)) of
                                                                true -> Sr = maps:get(Hd, Smap, nil),
                                                                K_2 = xal_proper_list_len(al_at(Sr, 1)),
                                                                case (not (xal_proper_list_len(Args) =:= K_2)) of
                                                                    true -> al_cons("(some false)", Acc);
                                                                    false ->
                                                                        Gpred = xal_struct_guard_pred(Hd, Sr),
                                                                        C0_2 = ("(some (" ++ Gpred ++ " " ++ Sv ++ "))"),
                                                                        xal_aval_pat_vec_conds(Args, Sv, 1, Vmap, Smap, al_cons(C0_2, Acc))
                                                                end;
                                                                false -> al_cons("(some false)", Acc)
                                                            end
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end;
                                false -> al_cons("(some false)", Acc)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Accumulates `aVecRef` field bindings for sub-patterns of a vector, struct, or data-variant pattern.
xal_aval_pat_vec_binds(Pats, Sv, Idx, Vmap, Smap, Bnds, Bvs) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> al_cons(Bnds, Bvs);
        false ->
            Res = xal_aval_pat_binds(
                al_car(Pats),
                ("(aVecRef " ++ Sv ++ " (AVal.int " ++ al_str(Idx) ++ "))"),
                Vmap,
                Smap,
                Bnds,
                Bvs
            ),
            xal_aval_pat_vec_binds(al_cdr(Pats), Sv, al_wrap((Idx + 1)), Vmap, Smap, al_car(Res), al_cdr(Res))
    end.

%% Extracts Lean `(var . scrutinee-projection)` bindings introduced by a `match` pattern (an `else` left after
%% `xal-mnorm-pat` binds like any variable).
xal_aval_pat_binds(Pat, Sv, Vmap, Smap, Bnds, Bvs) ->
    case al_truthy(xal_t18a_pat_p(Pat)) of
        true -> xal_t18a_pat_binds(Pat, Sv, Vmap, Smap, Bnds, Bvs);
        false -> case ((Pat =:= nil orelse Pat =:= []) orelse
            (Pat =:= true) orelse
            is_number(Pat) orelse
            is_list(Pat)) of
            true -> al_cons(Bnds, Bvs);
            false -> case is_atom(Pat) of
                true -> case ((Pat =:= '_') orelse
                    ((not (Vmap =:= nil orelse Vmap =:= [])) andalso
                        maps:is_key(Pat, Vmap) andalso
                        al_null(al_at(maps:get(Pat, Vmap, nil), 2)))) of
                    true -> al_cons(Bnds, Bvs);
                    false -> [al_cons(al_cons(xal_lean_var(Pat), Sv), Bnds) | al_cons(Pat, Bvs)]
                end;
                false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                    al_truthy(xal_proper_list_p(Pat)) andalso
                    is_atom(al_car(Pat))) of
                    true -> Hd = al_car(Pat),
                    Args = al_cdr(Pat),
                    case (Hd =:= quote) of
                        true -> al_cons(Bnds, Bvs);
                        false -> case (Hd =:= list) of
                            true -> xal_aval_pat_binds(xal_desugar_list_pat(Args), Sv, Vmap, Smap, Bnds, Bvs);
                            false -> case ((Hd =:= cons) andalso (xal_proper_list_len(Args) =:= 2)) of
                                true -> R1 = xal_aval_pat_binds(al_nth(0, Args), ("(aCar " ++ Sv ++ ")"), Vmap, Smap, Bnds, Bvs),
                                xal_aval_pat_binds(al_nth(1, Args), ("(aCdr " ++ Sv ++ ")"), Vmap, Smap, al_car(R1), al_cdr(R1));
                                false -> case (Hd =:= vec) of
                                    true -> xal_aval_pat_vec_binds(Args, Sv, 0, Vmap, Smap, Bnds, Bvs);
                                    false -> case (((not (Vmap =:= nil orelse Vmap =:= [])) andalso maps:is_key(Hd, Vmap)) orelse
                                        ((not (Smap =:= nil orelse Smap =:= [])) andalso maps:is_key(Hd, Smap))) of
                                        true -> xal_aval_pat_vec_binds(Args, Sv, 1, Vmap, Smap, Bnds, Bvs);
                                        false -> al_cons(Bnds, Bvs)
                                    end
                                end
                            end
                        end
                    end;
                    false -> al_cons(Bnds, Bvs)
                end
            end
        end
    end.

%% Wraps an emitted match arm body in nested Lean `let` bindings for all pattern variables.
xal_aval_wrap_binds_rev(Rbnds, Bstr) ->
    case (Rbnds =:= nil orelse Rbnds =:= []) of
        true -> Bstr;
        false ->
            B = al_car(Rbnds),
            xal_aval_wrap_binds_rev(
                al_cdr(Rbnds),
                ("(let " ++ al_car(B) ++ " := " ++ al_cdr(B) ++ "; " ++ Bstr ++ ")")
            )
    end.

%% Reports whether any sub-pattern in an `(or ...)` list matches a declared `data` ADT constructor.
xal_pat_list_has_adt_p(Pats, Vmap) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> nil;
        false -> case al_truthy(xal_pat_has_adt_p(al_car(Pats), Vmap)) of
            true -> true;
            false -> xal_pat_list_has_adt_p(al_cdr(Pats), Vmap)
        end
    end.

%% Checks whether a single pattern references a `data` variant constructor (including inside `or`).
xal_pat_has_adt_p(Pat, Vmap) ->
    case (is_atom(Pat) andalso
        (not (Pat =:= true)) andalso
        (not (Pat =:= 'else')) andalso
        (not (Pat =:= '_')) andalso
        maps:is_key(Pat, Vmap)) of
        true -> true;
        false -> case ((is_list(Pat) andalso Pat =/= []) andalso
            is_atom(al_car(Pat)) andalso
            al_truthy(xaln_tag_p(Pat, 'or')) andalso
            al_truthy(xal_proper_list_p(Pat))) of
            true -> xal_pat_list_has_adt_p(al_cdr(Pat), Vmap);
            false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                is_atom(al_car(Pat)) andalso
                maps:is_key(al_car(Pat), Vmap)) of
                true -> true;
                false -> nil
            end
        end
    end.

%% Detects ADT matches so a bare `t` arm acts as a wildcard fallback matching compiler semantics.
xal_match_has_adt_p(Clauses, Vmap) ->
    case ((Clauses =:= nil orelse Clauses =:= []) orelse (Vmap =:= nil orelse Vmap =:= [])) of
        true -> nil;
        false ->
            Cl = al_car(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xal_match_has_adt_p(al_cdr(Clauses), Vmap);
                false -> case al_truthy(xal_pat_has_adt_p(al_car(Cl), Vmap)) of
                    true -> true;
                    false -> xal_match_has_adt_p(al_cdr(Clauses), Vmap)
                end
            end
    end.

%% Recognizes a bare `t` alternative of an `(or ...)` pattern: a literal `t`, never an ADT wildcard (an `else`
%% alternative is an ordinary binder).
xal_pat_or_lit_t_p(Pat) ->
    (Pat =:= true).

%% Tags each match clause with whether it originated from an expanded `(or ...)` pattern.
xal_tag_match_clauses(Clauses, FromOr, Acc) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_tag_match_clauses(al_cdr(Clauses), FromOr, al_cons(al_vec([al_car(Clauses), FromOr]), Acc))
    end.

%% Expands an `(or p1 p2 ...)` arm into individual tagged clauses so `t`/`else` inside `or` stays literal.
xal_match_expand_or_tagged_rev(Ralts, RestCl, Rest) ->
    case (Ralts =:= nil orelse Ralts =:= []) of
        true -> Rest;
        false ->
            xal_match_expand_or_tagged_rev(
                al_cdr(Ralts),
                RestCl,
                al_cons(al_vec([al_cons(al_car(Ralts), RestCl), true]), Rest)
            )
    end.

%% Expands reversed `(or ...)` pattern alternatives into separate clauses sharing the same guard and body.
xal_match_expand_or_clauses_rev(Ralts, RestCl, Rest) ->
    case (Ralts =:= nil orelse Ralts =:= []) of
        true -> Rest;
        false ->
            xal_match_expand_or_clauses_rev(
                al_cdr(Ralts),
                RestCl,
                al_cons(al_cons(al_car(Ralts), RestCl), Rest)
            )
    end.

%% Flattens nested top-level `(or ...)` alternatives in order, as the runtime does: `(or (or a b) c)` = `(or a b c)`.
xal_or_pat_flat_alts(Pats, Acc) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Pats)) andalso
            al_truthy(xal_proper_list_p(al_car(Pats))) andalso
            al_truthy(xaln_tag_p(al_car(Pats), 'or'))) of
            true -> xal_or_pat_flat_alts(al_cdr(Pats), xal_rev_append(xal_or_pat_flat_alts(cdar(Pats), nil), Acc));
            false -> xal_or_pat_flat_alts(al_cdr(Pats), al_cons(al_car(Pats), Acc))
        end
    end.

%% One masked 32-bit FNV-1a mixing step; the mask keeps every intermediate inside the 61-bit fixnum range.
xal_digest_step(H, B, P) ->
    (al_wrap(((H bxor B) * P)) band 4294967295).

%% Folds every byte of `s` into four independent 32-bit lanes (distinct primes) so unrelated emitted text
%% practically never shares a digest.
xal_digest_bytes(S, I, N, H0, H1, H2, H3) ->
    case (I >= N) of
        true -> al_vec([H0, H1, H2, H3]);
        false ->
            B = al_at(S, I),
            xal_digest_bytes(
                S,
                al_wrap((I + 1)),
                N,
                xal_digest_step(H0, B, 16777619),
                xal_digest_step(H1, B, 16777639),
                xal_digest_step(H2, B, 16777213),
                xal_digest_step(H3, B, 16777259)
            )
    end.

%% Digests one match arm's condition, body and fallthrough text into a short decimal tag; the three byte lengths
%% are carried in the tag so no other fragment triple can re-associate into the same digest input.
xal_arm_digest(Cstr, Bstr, Rstr) ->
    H0 = xal_digest_bytes(Cstr, 0, al_len(Cstr), 2166136261, 2166136287, 2166136243, 2166136301),
    H1 = xal_digest_bytes(Bstr, 0, al_len(Bstr), al_at(H0, 0), al_at(H0, 1), al_at(H0, 2), al_at(H0, 3)),
    H2 = xal_digest_bytes(Rstr, 0, al_len(Rstr), al_at(H1, 0), al_at(H1, 1), al_at(H1, 2), al_at(H1, 3)),
    (al_str(al_len(Cstr)) ++ "-" ++ al_str(al_len(Bstr)) ++ "-" ++ al_str(al_len(Rstr)) ++ "-" ++ al_str(al_at(H2, 0)) ++ "-" ++ al_str(al_at(H2, 1)) ++ "-" ++ al_str(al_at(H2, 2)) ++ "-" ++ al_str(al_at(H2, 3))).

%% Builds one Lean `match` arm test: a decided pattern result picks the arm body or the fallthrough outright, while an
%% undecidable (`none`) result keeps BOTH branches live behind the model-dependent `aUnmodelled` marker. Collapsing the
%% `none` case to the marker alone would discard every free variable of the arm body, guard and fallthrough, letting
%% the kernel prove unrelated calls equal. `dstr` is the fallthrough text folded into the digest (the emitted `rstr`
%% may be a thunk call), so arms differing only in body or fallthrough never share one opaque condition.
xal_match_pat_test_as(Cstr, Bstr, Dstr, Rstr) ->
    ("(if aTruth (aPatTake " ++ Cstr ++ " (aUnmodelled \"match:" ++ xal_arm_digest(Cstr, Bstr, Dstr) ++ "\" __xal_m)) then " ++ Bstr ++ " else " ++ Rstr ++ ")").

%% Emits an arm test whose fallthrough text is also the digested fallthrough.
xal_match_pat_test(Cstr, Bstr, Rstr) ->
    xal_match_pat_test_as(Cstr, Bstr, Rstr, Rstr).

%% Lowers the alternatives of a guarded `(or ...)` clause (F2): a failed pattern tries the next alternative, but the
%% guard runs once, for the first matching alternative, and on failure calls `__xal_ofall` (the clauses after the
%% whole `or` clause) exactly like the runtime, instead of retrying the guard on later alternatives.
xal_emit_or_guard_alts(Alts, Guard, Body, Nf, IntVars, Tenv, Bvars) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> "__xal_ofall ()";
        false ->
            Pat = al_car(Alts),
            Vmap = xal_tenv_vmap(Tenv),
            Smap = xal_tenv_smap(Tenv),
            IsWild = (Pat =:= '_'),
            Conds = case al_truthy(IsWild) of
                true -> nil;
                false -> lists:reverse(xal_aval_pat_conds(Pat, "__xal_m", Vmap, Smap, nil))
            end,
            Bres = case al_truthy(IsWild) of
                true -> [nil];
                false -> xal_aval_pat_binds(Pat, "__xal_m", Vmap, Smap, nil, nil)
            end,
            NewBvs = xal_append_fast(al_cdr(Bres), Bvars),
            Iv2 = xal_remove_syms(al_cdr(Bres), IntVars),
            Arm = xal_aval_wrap_binds_rev(
                al_car(Bres),
                ("(if aTruth " ++ xal_emit_expr(Guard, Nf, Iv2, Tenv, NewBvs) ++ " then " ++ xal_emit_progn(Body, Nf, Iv2, Tenv, NewBvs) ++ " else __xal_ofall ())")
            ),
            case (Conds =:= nil orelse Conds =:= []) of
                true -> Arm;
                false ->
                    Cstr = xal_aval_join_pat_conds(Conds),
                    Rstr = xal_emit_or_guard_alts(al_cdr(Alts), Guard, Body, Nf, IntVars, Tenv, Bvars),
                    xal_match_pat_test(Cstr, Arm, Rstr)
            end
    end.

%% Distributes nested `(or ...)` patterns inside constructor arguments into flat alternatives (bounded by `cap`).
xal_dist_pat_or(Pat, Cap) ->
    case (Cap =< 0) of
        true -> [Pat];
        false -> case ((is_list(Pat) andalso Pat =/= []) andalso
            al_truthy(xal_proper_list_p(Pat)) andalso
            (al_car(Pat) =:= 'or')) of
            true -> xal_dist_pat_or_alts(al_cdr(Pat), Cap, nil);
            false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                al_truthy(xal_proper_list_p(Pat)) andalso
                is_atom(al_car(Pat)) andalso
                (not (al_car(Pat) =:= quote)) andalso
                (not (al_car(Pat) =:= '__xa_vec_lit'))) of
                true -> ArgLists = xal_dist_pat_args(al_cdr(Pat), Cap),
                xal_wrap_ctor_arg_lists(al_car(Pat), ArgLists, nil);
                false -> [Pat]
            end
        end
    end.

%% Flattens alternatives of an `(or ...)` pattern during nested-`or` distribution.
xal_dist_pat_or_alts(Alts, Cap, Acc) ->
    case ((Alts =:= nil orelse Alts =:= []) orelse (Cap =< 0)) of
        true -> lists:reverse(Acc);
        false ->
            Xs = xal_dist_pat_or(al_car(Alts), Cap),
            N = xal_proper_list_len(Xs),
            xal_dist_pat_or_alts(al_cdr(Alts), al_wrap((Cap - N)), xal_rev_append(Xs, Acc))
    end.

%% Cartesian-expands constructor argument lists containing nested `(or ...)` patterns up to `cap`.
xal_dist_pat_args(Args, Cap) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> [nil];
        false ->
            Heads = xal_dist_pat_or(al_car(Args), Cap),
            Tails = xal_dist_pat_args(al_cdr(Args), Cap),
            xal_cart_cons_pats(Heads, Tails, Cap, nil)
    end.

%% Prepends each head pattern onto every tail pattern list up to `cap` total rows.
xal_cart_cons_pats(Heads, Tails, Cap, Acc) ->
    case ((Heads =:= nil orelse Heads =:= []) orelse (Cap =< 0)) of
        true -> lists:reverse(Acc);
        false ->
            Row = xal_cons_each_tail(al_car(Heads), Tails, Cap, nil),
            N = xal_proper_list_len(Row),
            xal_cart_cons_pats(al_cdr(Heads), Tails, al_wrap((Cap - N)), xal_rev_append(Row, Acc))
    end.

%% Prepends one head pattern onto each tail list up to `cap` entries.
xal_cons_each_tail(H, Tails, Cap, Acc) ->
    case ((Tails =:= nil orelse Tails =:= []) orelse (Cap =< 0)) of
        true -> lists:reverse(Acc);
        false -> xal_cons_each_tail(H, al_cdr(Tails), al_wrap((Cap - 1)), al_cons(al_cons(H, al_car(Tails)), Acc))
    end.

%% Wraps each distributed constructor argument list back with its constructor head symbol.
xal_wrap_ctor_arg_lists(Hd, ArgLists, Acc) ->
    case (ArgLists =:= nil orelse ArgLists =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_wrap_ctor_arg_lists(Hd, al_cdr(ArgLists), al_cons(al_cons(Hd, al_car(ArgLists)), Acc))
    end.

%% Computes an O(arm)-time Merkle-chained arm digest committing to `cstr`, `bstr`, `rem-len`, and the
%% 128-bit running digest `rh` of the entire remaining fallthrough chain.
% local
% -spec xal_arm_digest_merkle(string(), string(), integer(), any()) -> string().
xal_arm_digest_merkle(Cstr, Bstr, RemLen, Rh) ->
    Rsig = (al_str(RemLen) ++ "-" ++ al_str(al_at(Rh, 0)) ++ "-" ++ al_str(al_at(Rh, 1)) ++ "-" ++ al_str(al_at(Rh, 2)) ++ "-" ++ al_str(al_at(Rh, 3))),
    H0 = xal_digest_bytes(Cstr, 0, al_len(Cstr), 2166136261, 2166136287, 2166136243, 2166136301),
    H1 = xal_digest_bytes(Bstr, 0, al_len(Bstr), al_at(H0, 0), al_at(H0, 1), al_at(H0, 2), al_at(H0, 3)),
    H2 = xal_digest_bytes(Rsig, 0, al_len(Rsig), al_at(H1, 0), al_at(H1, 1), al_at(H1, 2), al_at(H1, 3)),
    (al_str(al_len(Cstr)) ++ "-" ++ al_str(al_len(Bstr)) ++ "-" ++ al_str(RemLen) ++ "-" ++ al_str(al_at(H2, 0)) ++ "-" ++ al_str(al_at(H2, 1)) ++ "-" ++ al_str(al_at(H2, 2)) ++ "-" ++ al_str(al_at(H2, 3))).

%% Tail-recursively folds <= 64 collected match frames with exact full-fallthrough FNV-1a arm digests.
% local
% -spec xal_emit_match_fold_exact(any(), string()) -> string().
xal_emit_match_fold_exact(Frames, Acc) ->
    case (Frames =:= nil orelse Frames =:= []) of
        true -> Acc;
        false ->
            Fr = al_car(Frames),
            Kind = al_at(Fr, 0),
            A = al_at(Fr, 1),
            B = al_at(Fr, 2),
            Nxt = case (Kind =:= plain) of
                true -> xal_match_pat_test(A, B, Acc);
                false -> case (Kind =:= 'or-guard') of
                    true -> ("(let __xal_ofall := fun (_ : Unit) => " ++ Acc ++ "; " ++ A ++ ")");
                    false -> case (A =:= nil orelse A =:= []) of
                        true -> ("(let __xal_fall := fun (_ : Unit) => " ++ Acc ++ "; " ++ B ++ ")");
                        false -> ("(let __xal_fall := fun (_ : Unit) => " ++ Acc ++ "; " ++ xal_match_pat_test_as(A, B, Acc, "__xal_fall ()") ++ ")")
                    end
                end
            end,
            xal_emit_match_fold_exact(al_cdr(Frames), Nxt)
    end.

%% Tail-recursively folds > 64 collected match frames in O(N) time using Merkle-chained digests and one `bytes-concat`.
% local
% -spec xal_emit_match_fold_fast(any(), string(), integer(), any(), any(), any()) -> string().
xal_emit_match_fold_fast(Frames, Base, RemLen, Rh, Pfxs, RevSfxs) ->
    case (Frames =:= nil orelse Frames =:= []) of
        true -> bytes_concat(xal_rev_append(lists:reverse(Pfxs), al_cons(Base, lists:reverse(RevSfxs))));
        false ->
            Fr = al_car(Frames),
            Kind = al_at(Fr, 0),
            A = al_at(Fr, 1),
            B = al_at(Fr, 2),
            Ps = case (Kind =:= plain) of
                true -> Tag = xal_arm_digest_merkle(A, B, RemLen, Rh),
                al_cons(("(if aTruth (aPatTake " ++ A ++ " (aUnmodelled \"match:" ++ Tag ++ "\" __xal_m)) then " ++ B ++ " else "), ")");
                false -> case (Kind =:= 'or-guard') of
                    true -> al_cons("(let __xal_ofall := fun (_ : Unit) => ", ("; " ++ A ++ ")"));
                    false -> case (A =:= nil orelse A =:= []) of
                        true -> al_cons("(let __xal_fall := fun (_ : Unit) => ", ("; " ++ B ++ ")"));
                        false -> Tag_1 = xal_arm_digest_merkle(A, B, RemLen, Rh),
                        al_cons("(let __xal_fall := fun (_ : Unit) => ", ("; (if aTruth (aPatTake " ++ A ++ " (aUnmodelled \"match:" ++ Tag_1 ++ "\" __xal_m)) then " ++ B ++ " else __xal_fall ()))"))
                    end
                end
            end,
            Pfx = al_car(Ps),
            Sfx = al_cdr(Ps),
            Nlen = al_wrap((RemLen + al_wrap((al_len(Pfx) + al_len(Sfx))))),
            H1 = xal_digest_bytes(Pfx, 0, al_len(Pfx), al_at(Rh, 0), al_at(Rh, 1), al_at(Rh, 2), al_at(Rh, 3)),
            H2 = xal_digest_bytes(Sfx, 0, al_len(Sfx), al_at(H1, 0), al_at(H1, 1), al_at(H1, 2), al_at(H1, 3)),
            xal_emit_match_fold_fast(al_cdr(Frames), Base, Nlen, H2, al_cons(Pfx, Pfxs), al_cons(Sfx, RevSfxs))
    end.

%% Selects exact FNV-1a folding for <= 64 arms and O(N) Merkle-chained folding for wide matches.
% local
% -spec xal_emit_match_finish(any(), integer(), string()) -> string().
xal_emit_match_finish(Frames, NFr, Base) ->
    case (NFr =< 64) of
        true -> xal_emit_match_fold_exact(Frames, Base);
        false ->
            Bh = xal_digest_bytes(Base, 0, al_len(Base), 2166136261, 2166136287, 2166136243, 2166136301),
            xal_emit_match_fold_fast(Frames, Base, al_len(Base), Bh, nil, nil)
    end.

%% Tail-recursively collects compiled match arm frames in O(1) stack before folding onto the fallthrough base.
% local
% -spec xal_emit_match_collect(any(), any(), any(), any(), any(), any(), integer(), any()) -> string().
xal_emit_match_collect(Clauses, Nf, IntVars, Tenv, Bvars, IsAdt, NFr, Frames) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> xal_emit_match_finish(Frames, NFr, "AVal.nil");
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
            case al_null(al_at(Sr, 0)) of
                true -> xal_emit_match_collect(al_cdr(Clauses), Nf, IntVars, Tenv, Bvars, IsAdt, NFr, Frames);
                false -> case al_truthy(xal_t18a_clause_p(Sr)) of
                    true -> case (al_at(Sr, 1) =:= '__xt18a_end') of
                        true -> xal_emit_match_finish(Frames, NFr, "(AVal.err \"Match failure\")");
                        false ->
                            Pr = xal_t18a_prep_clause(Sr, Nf, IntVars, Tenv, Bvars),
                            xal_emit_match_collect(
                                al_cdr(Clauses),
                                Nf,
                                IntVars,
                                Tenv,
                                Bvars,
                                IsAdt,
                                al_wrap((NFr + 1)),
                                al_cons(al_vec([guard, al_car(Pr), al_cdr(Pr)]), Frames)
                            )
                    end;
                    false -> Pat = al_at(Sr, 1),
                    Hasg = al_at(Sr, 2),
                    Guard = al_at(Sr, 3),
                    Body0 = al_at(Sr, 4),
                    Body = case (Body0 =:= nil orelse Body0 =:= []) of
                        true -> [nil];
                        false -> Body0
                    end,
                    TopOr = case (is_list(Pat) andalso Pat =/= []) of
                        true ->
                            case al_truthy(xal_proper_list_p(Pat)) of true -> xaln_tag_p(Pat, 'or'); false -> nil end;
                        false -> nil
                    end,
                    NestedOr = case (not al_truthy(TopOr)) of true -> xal_pat_has_or_p(Pat); false -> nil end,
                    case (al_truthy(TopOr) orelse al_truthy(NestedOr)) of
                        true ->
                            Alts = case al_truthy(TopOr) of
                                true -> al_cdr(Pat);
                                false -> xal_dist_pat_or(Pat, 64)
                            end,
                            case (Alts =:= nil orelse Alts =:= []) of
                                true -> xal_emit_match_collect(al_cdr(Clauses), Nf, IntVars, Tenv, Bvars, IsAdt, NFr, Frames);
                                false -> case al_truthy(Hasg) of
                                    true -> Ob = xal_emit_or_guard_alts(xal_or_pat_flat_alts(Alts, nil), Guard, Body, Nf, IntVars, Tenv, Bvars),
                                    xal_emit_match_collect(
                                        al_cdr(Clauses),
                                        Nf,
                                        IntVars,
                                        Tenv,
                                        Bvars,
                                        IsAdt,
                                        al_wrap((NFr + 1)),
                                        al_cons(al_vec(['or-guard', Ob, ""]), Frames)
                                    );
                                    false -> xal_emit_match_collect(
                                        xal_match_expand_or_tagged_rev(lists:reverse(Alts), al_cdr(Cl), al_cdr(Clauses)),
                                        Nf,
                                        IntVars,
                                        Tenv,
                                        Bvars,
                                        IsAdt,
                                        NFr,
                                        Frames
                                    )
                                end
                            end;
                        false ->
                            Vmap = xal_tenv_vmap(Tenv),
                            Smap = xal_tenv_smap(Tenv),
                            IsWild = case (Pat =:= '_') of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case (not al_truthy(FromOr)) of
                                        true ->
                                            case (Pat =:= true) of true -> IsAdt; false -> nil end;
                                        false -> nil
                                    end
                            end,
                            Conds = case al_truthy(IsWild) of
                                true -> nil;
                                false -> lists:reverse(xal_aval_pat_conds(Pat, "__xal_m", Vmap, Smap, nil))
                            end,
                            Bres = case al_truthy(IsWild) of
                                true -> [nil];
                                false -> xal_aval_pat_binds(Pat, "__xal_m", Vmap, Smap, nil, nil)
                            end,
                            Rbnds = al_car(Bres),
                            NewBvs = xal_append_fast(al_cdr(Bres), Bvars),
                            Iv2 = xal_remove_syms(al_cdr(Bres), IntVars),
                            RawBstr = xal_emit_progn(Body, Nf, Iv2, Tenv, NewBvs),
                            case al_truthy(Hasg) of
                                true ->
                                    Gstr = xal_emit_expr(Guard, Nf, Iv2, Tenv, NewBvs),
                                    Gbody = xal_aval_wrap_binds_rev(
                                        Rbnds,
                                        ("(if aTruth " ++ Gstr ++ " then " ++ RawBstr ++ " else __xal_fall ())")
                                    ),
                                    Cstr = case (Conds =:= nil orelse Conds =:= []) of
                                        true -> nil;
                                        false -> xal_aval_join_pat_conds(Conds)
                                    end,
                                    xal_emit_match_collect(
                                        al_cdr(Clauses),
                                        Nf,
                                        IntVars,
                                        Tenv,
                                        Bvars,
                                        IsAdt,
                                        al_wrap((NFr + 1)),
                                        al_cons(al_vec([guard, Cstr, Gbody]), Frames)
                                    );
                                false ->
                                    Bstr = xal_aval_wrap_binds_rev(Rbnds, RawBstr),
                                    case (Conds =:= nil orelse Conds =:= []) of
                                        true -> xal_emit_match_finish(Frames, NFr, Bstr);
                                        false ->
                                            xal_emit_match_collect(
                                                al_cdr(Clauses),
                                                Nf,
                                                IntVars,
                                                Tenv,
                                                Bvars,
                                                IsAdt,
                                                al_wrap((NFr + 1)),
                                                al_cons(al_vec([plain, xal_aval_join_pat_conds(Conds), Bstr]), Frames)
                                            )
                                    end
                            end
                    end
                end
            end
    end.

%% Compiles `match` clauses (including `:when` guards and `or` patterns) into Lean conditionals with fallthrough thunks.
xal_emit_match_clauses(Clauses, Nf, IntVars, Tenv, Bvars, IsAdt) ->
    xal_emit_match_collect(Clauses, Nf, IntVars, Tenv, Bvars, IsAdt, 0, nil).

%% Translates a `match` form into Lean, propagating `AVal.err` scrutinees before testing pattern arms.
xal_emit_match(Scrut, Clauses, Nf, IntVars, Tenv, Bvars) ->
    IsAdt = xal_match_has_adt_p(Clauses, xal_tenv_vmap(Tenv)),
    ("(let __xal_m := " ++ xal_emit_expr(Scrut, Nf, IntVars, Tenv, Bvars) ++ "; if aIsErr __xal_m then __xal_m else " ++ xal_emit_match_clauses(xal_tag_match_clauses(Clauses, nil, nil), Nf, IntVars, Tenv, Bvars, IsAdt) ++ ")").

%% Removes every occurrence of a shadowed symbol from a variable list (such as `int-vars`).
xal_remove_sym(Sym, Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xal_remove_sym(
                Sym,
                al_cdr(Xs),
                case al_truthy(xaln_tag_p(Xs, Sym)) of
                    true -> Acc;
                    false -> al_cons(al_car(Xs), Acc)
                end
            )
    end.

%% Removes a list of newly bound symbols from an outer variable list to preserve lexical shadowing.
xal_remove_syms(Syms, Xs) ->
    case ((Syms =:= nil orelse Syms =:= []) orelse (Xs =:= nil orelse Xs =:= [])) of
        true -> Xs;
        false -> xal_remove_syms(al_cdr(Syms), xal_remove_sym(al_car(Syms), Xs, nil))
    end.

%% Emits sequential `let*` bindings as nested Lean `let` expressions while tracking shadowed vars.
xal_emit_let_star(Binds, Body, Nf, IntVars, Tenv, Bvars) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> xal_emit_progn(Body, Nf, IntVars, Tenv, Bvars);
        false ->
            B = al_car(Binds),
            Vsym = xal_let_lhs_sym(al_car(B)),
            Vname = xal_lean_var(Vsym),
            Vexpr = xal_emit_expr(al_car(al_cdr(B)), Nf, IntVars, Tenv, Bvars),
            Iv2 = xal_remove_sym(Vsym, IntVars, nil),
            ("(let " ++ Vname ++ " := " ++ Vexpr ++ "; " ++ xal_emit_let_star(al_cdr(Binds), Body, Nf, Iv2, Tenv, al_cons(Vsym, Bvars)) ++ ")")
    end.

%% Collects encoded Lean local parameter names for a parallel `let` binding header.
xal_let_param_names(Binds, Acc) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xal_let_param_names(
                al_cdr(Binds),
                al_cons(xal_lean_var(xal_let_lhs_sym(al_car(al_car(Binds)))), Acc)
            )
    end.

%% Emits all parallel `let` initializer expressions under the outer lexical environment.
xal_let_val_exprs(Binds, Nf, IntVars, Tenv, Bvars, Acc) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xal_let_val_exprs(
                al_cdr(Binds),
                Nf,
                IntVars,
                Tenv,
                Bvars,
                al_cons(xal_emit_expr(al_car(al_cdr(al_car(Binds))), Nf, IntVars, Tenv, Bvars), Acc)
            )
    end.

%% Translates parallel `let`/`par-let` as an immediately applied Lean lambda so bindings do not see each other.
xal_emit_let(Binds, Body, Nf, IntVars, Tenv, Bvars) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> xal_emit_progn(Body, Nf, IntVars, Tenv, Bvars);
        false -> case al_null(al_cdr(Binds)) of
            true -> xal_emit_let_star(Binds, Body, Nf, IntVars, Tenv, Bvars);
            false -> Pnames = xal_let_param_names(Binds, nil),
            Vexprs = xal_let_val_exprs(Binds, Nf, IntVars, Tenv, Bvars, nil),
            Bns = xal_bind_names(Binds, nil),
            Bvars2 = xal_append_fast(Bns, Bvars),
            Iv2 = xal_remove_syms(Bns, IntVars),
            Bstr = xal_emit_progn(Body, Nf, Iv2, Tenv, Bvars2),
            ("((fun " ++ xal_join(Pnames, " ") ++ " => " ++ Bstr ++ ") " ++ xal_join(Vexprs, " ") ++ ")")
        end
    end.

%% Emits `__xal_mvN` temporary `let` bindings for each produced value of a `mv-let`/`bind` form.
xal_emit_mv_tmp_binds(Es, Idx, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xal_emit_mv_tmp_binds(
                al_cdr(Es),
                al_wrap((Idx + 1)),
                al_cons(("let __xal_mv" ++ al_str(Idx) ++ " := " ++ al_car(Es) ++ "; "), Acc)
            )
    end.

%% Runtime semantics (observed): the first variable gets the producer's first value, the remaining
%% variables get the remaining values of a literal (values ...) producer or nil; a producer that is not a
%% (values ...) form yields exactly one value.  Extra values are ignored, missing ones are nil.
xal_emit_mv_vars(Vars, Idx, Nvals, Bstr) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> Bstr;
        false ->
            V = xal_lean_var(al_car(Vars)),
            ("(let " ++ V ++ " := " ++ case (Idx < Nvals) of
    true -> ("__xal_mv" ++ al_str(Idx));
    false -> "AVal.nil"
end ++ "; " ++ xal_emit_mv_vars(al_cdr(Vars), al_wrap((Idx + 1)), Nvals, Bstr) ++ ")")
    end.

%% Collects Lean `aIsDataTag` disjunct strings for every variant of an ADT declaration.
xal_aval_data_tag_preds(Tname, Vs, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            V = al_car(Vs),
            Tag = xal_data_tag(Tname, al_at(V, 0)),
            xal_aval_data_tag_preds(
                Tname,
                al_cdr(Vs),
                al_cons(("aIsDataTag " ++ xal_lean_str(Tag) ++ " __xal_v"), Acc)
            )
    end.

%% Maps one union member type to a total `AVal -> Bool` Lean guard predicate, using model-dependent predicates for unmodeled tags.
xal_aval_union_member_pred(M, Tenv) ->
    Smap = xal_tenv_smap(Tenv),
    Dmap = xal_tenv_dmap(Tenv),
    Tps = case ((not (Tenv =:= nil orelse Tenv =:= [])) andalso (al_len(Tenv) >= 5)) of
        true -> al_at(Tenv, 4);
        false -> nil
    end,
    case (M =:= nil orelse M =:= []) of
        true -> "(fun __xal_v => match __xal_v with | AVal.nil => true | _ => false)";
        false -> case is_atom(M) of
            true -> case ((not (Tps =:= nil orelse Tps =:= [])) andalso (not al_null(member(M, Tps)))) of
                true -> "(fun _ => true)";
                false ->
                    S = xal_unbang_type_str(M),
                    case ((S =:= "any") orelse (S =:= "val")) of
                        true -> "(fun _ => true)";
                        false -> case ((S =:= "bool") orelse (S =:= "boolean")) of
                            true -> "aIsBoolMember";
                            false -> case (S =:= "pid") of
                                true -> "aIsPid";
                                false -> case ((S =:= "fn") orelse (S =:= "function") orelse (S =:= "slice") orelse (S =:= "future")) of
                                    true -> ("(aIsUnmodelledTag " ++ xal_lean_str(S) ++ ")");
                                    false -> P = xal_aval_type_pred_fn(M, Tenv),
                                    case (P =:= nil orelse P =:= []) of
                                        true -> "(aIsUnmodelledTag \"unknown\")";
                                        false -> P
                                    end
                                end
                            end
                        end
                    end
            end;
            false -> case ((is_list(M) andalso M =/= []) andalso
                al_truthy(xal_proper_list_p(M)) andalso
                is_atom(al_car(M))) of
                true -> Args = al_cdr(M),
                S_1 = xal_unbang_type_str(al_car(M)),
                case (S_1 =:= "pid") of
                    true -> "aIsPid";
                    false -> case (S_1 =:= "?") of
                        true -> ("(aIsOpt " ++ xal_aval_union_member_pred(al_car(Args), Tenv) ++ ")");
                        false -> case (S_1 =:= "or") of
                            true -> ("(aIsUnion [" ++ xal_join(xal_aval_union_preds(Args, Tenv, nil), ", ") ++ "])");
                            false -> case ((S_1 =:= "fn") orelse (S_1 =:= "function") orelse (S_1 =:= "future") orelse (S_1 =:= "values")) of
                                true -> ("(aIsUnmodelledTag " ++ xal_lean_str(S_1) ++ ")");
                                false -> case (S_1 =:= "struct") of
                                    true -> Nm = case (is_list(Args) andalso Args =/= []) of
                                        true -> al_car(Args);
                                        false -> nil
                                    end,
                                    case (is_atom(Nm) andalso
                                        (((not (Smap =:= nil orelse Smap =:= [])) andalso maps:is_key(Nm, Smap)) orelse
                                            ((not (Dmap =:= nil orelse Dmap =:= [])) andalso maps:is_key(Nm, Dmap)))) of
                                        true -> xal_aval_union_member_pred(Nm, Tenv);
                                        false -> "(aIsUnmodelledTag \"unknown\")"
                                    end;
                                    false -> P_1 = xal_aval_type_pred_fn(M, Tenv),
                                    case (P_1 =:= nil orelse P_1 =:= []) of
                                        true -> "(aIsUnmodelledTag \"unknown\")";
                                        false -> P_1
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> "(aIsUnmodelledTag \"unknown\")"
            end
        end
    end.

%% Maps a list of union member types to Lean `AVal -> Bool` predicate expressions for `aIsUnion`.
xal_aval_union_preds(Ms, Tenv, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_aval_union_preds(al_cdr(Ms), Tenv, al_cons(xal_aval_union_member_pred(al_car(Ms), Tenv), Acc))
    end.

%% Maps an Alien type expression to its Lean `AVal -> Bool` runtime guard predicate (nil when no runtime check exists).
xal_aval_type_pred_fn(Ty, Tenv) ->
    Smap = xal_tenv_smap(Tenv),
    Dmap = xal_tenv_dmap(Tenv),
    Tps = case ((not (Tenv =:= nil orelse Tenv =:= [])) andalso (al_len(Tenv) >= 5)) of
        true -> al_at(Tenv, 4);
        false -> nil
    end,
    case (Ty =:= nil orelse Ty =:= []) of
        true -> nil;
        false -> case (not al_null(xal_t12_symlit_name(Ty))) of
            true -> ("(fun __xal_v => decide (__xal_v = AVal.sym " ++ xal_lean_str(xal_t12_symlit_name(Ty)) ++ "))");
            false -> case is_atom(Ty) of
                true -> case ((not (Tps =:= nil orelse Tps =:= [])) andalso (not al_null(member(Ty, Tps)))) of
                    true -> nil;
                    false ->
                        S = xal_unbang_type_str(Ty),
                        case (((S =:= "num") orelse (S =:= "number")) andalso
                            (not (Smap =:= nil orelse Smap =:= [])) andalso
                            maps:is_key(Ty, Smap)) of
                            true -> xal_struct_guard_pred(Ty, maps:get(Ty, Smap, nil));
                            false -> case (((S =:= "num") orelse (S =:= "number")) andalso
                                (not (Dmap =:= nil orelse Dmap =:= [])) andalso
                                maps:is_key(Ty, Dmap)) of
                                true -> Disjs = xal_aval_data_tag_preds(Ty, al_at(maps:get(Ty, Dmap, nil), 1), nil),
                                case (Disjs =:= nil orelse Disjs =:= []) of
                                    true -> "(fun _ => false)";
                                    false -> ("(fun __xal_v => " ++ xal_join(Disjs, " || ") ++ ")")
                                end;
                                false -> case ((S =:= "i64") orelse (S =:= "fixnum")) of
                                    true -> "aIn61";
                                    false -> case al_truthy(xal_t15_rec_sym_ok_p(S)) of
                                        true -> ("aIsRec_" ++ al_sub(S, 10, al_len(S)));
                                        false -> case ((S =:= "int") orelse (S =:= "integer")) of
                                            true -> "aIsInt";
                                            false -> case ((S =:= "num") orelse (S =:= "number")) of
                                                true -> "aIsNum";
                                                false -> case ((S =:= "f64") orelse (S =:= "float")) of
                                                    true -> "aIsFloat";
                                                    false -> case ((S =:= "str") orelse (S =:= "string")) of
                                                        true -> "aIsStr";
                                                        false -> case ((S =:= "sym") orelse (S =:= "symbol")) of
                                                            true -> "aIsSym";
                                                            false -> case ((S =:= "bool") orelse (S =:= "boolean") orelse (S =:= "any") orelse (S =:= "val")) of
                                                                true -> nil;
                                                                false -> case (S =:= "pid") of
                                                                    true -> "aIsPid";
                                                                    false -> case (S =:= "pair") of
                                                                        true -> "aIsPair";
                                                                        false -> case (S =:= "list") of
                                                                            true -> "aIsList";
                                                                            false -> case ((S =:= "vec") orelse (S =:= "vector")) of
                                                                                true -> "aIsVec";
                                                                                false -> case (S =:= "pvec") of
                                                                                    true -> "aIsPvec";
                                                                                    false -> case (S =:= "map") of
                                                                                        true -> "aIsMap";
                                                                                        false -> case (S =:= "i64-vec") of
                                                                                            true -> "aIsI64Vec";
                                                                                            false -> case (S =:= "f64-vec") of
                                                                                                true -> "aIsF64Vec";
                                                                                                false -> case (S =:= "f32-vec") of
                                                                                                    true -> "aIsF32Vec";
                                                                                                    false -> case (S =:= "i32-vec") of
                                                                                                        true -> "aIsI32Vec";
                                                                                                        false -> case (S =:= "u8-vec") of
                                                                                                            true -> "aIsU8Vec";
                                                                                                            false -> case (S =:= "strbuf") of
                                                                                                                true -> "aIsStrbuf";
                                                                                                                false -> case ((not (Smap =:= nil orelse Smap =:= [])) andalso maps:is_key(Ty, Smap)) of
                                                                                                                    true -> xal_struct_guard_pred(Ty, maps:get(Ty, Smap, nil));
                                                                                                                    false -> case ((not (Dmap =:= nil orelse Dmap =:= [])) andalso maps:is_key(Ty, Dmap)) of
                                                                                                                        true -> Disjs_1 = xal_aval_data_tag_preds(Ty, al_at(maps:get(Ty, Dmap, nil), 1), nil),
                                                                                                                        case (Disjs_1 =:= nil orelse Disjs_1 =:= []) of
                                                                                                                            true -> "(fun _ => false)";
                                                                                                                            false -> ("(fun __xal_v => " ++ xal_join(Disjs_1, " || ") ++ ")")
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
                end;
                false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                    al_truthy(xal_proper_list_p(Ty)) andalso
                    is_atom(al_car(Ty))) of
                    true -> Hd = al_car(Ty),
                    Args = al_cdr(Ty),
                    S_1 = xal_unbang_type_str(al_car(Ty)),
                    case al_truthy(xal_t18_ctr_type_p(Ty)) of
                        true -> xal_t18_ctr_aval_pred(Ty);
                        false -> case (S_1 =:= "?") of
                            true -> Ip = xal_aval_type_pred_fn(al_car(Args), Tenv),
                            case (Ip =:= nil orelse Ip =:= []) of
                                true -> nil;
                                false -> ("(aIsOpt " ++ Ip ++ ")")
                            end;
                            false -> case (S_1 =:= "pid") of
                                true -> "aIsPid";
                                false -> case (S_1 =:= "or") of
                                    true -> ("(aIsUnion [" ++ xal_join(xal_aval_union_preds(Args, Tenv, nil), ", ") ++ "])");
                                    false -> case (S_1 =:= "tuple") of
                                        true -> ("(aIsTuple " ++ al_str(xal_proper_list_len(Args)) ++ ")");
                                        false -> case (S_1 =:= "list") of
                                            true -> "aIsList";
                                            false -> case (S_1 =:= "pair") of
                                                true -> "aIsPair";
                                                false -> case (S_1 =:= "vec") of
                                                    true -> case ((xal_proper_list_len(Args) =:= 2) andalso al_truthy(xal_vec_len_lit_p(al_car(al_cdr(Args))))) of
                                                        true -> ("(aIsVecLen " ++ al_str(al_car(al_cdr(Args))) ++ ")");
                                                        false -> "aIsVec"
                                                    end;
                                                    false -> case (S_1 =:= "vector") of
                                                        true -> "aIsVec";
                                                        false -> case (S_1 =:= "i64-vec") of
                                                            true -> case ((xal_proper_list_len(Args) =:= 1) andalso al_truthy(xal_vec_len_lit_p(al_car(Args)))) of
                                                                true -> ("(aIsI64VecLen " ++ al_str(al_car(Args)) ++ ")");
                                                                false -> "aIsI64Vec"
                                                            end;
                                                            false -> case (S_1 =:= "i32-vec") of
                                                                true -> case ((xal_proper_list_len(Args) =:= 1) andalso al_truthy(xal_vec_len_lit_p(al_car(Args)))) of
                                                                    true -> ("(aIsI32VecLen " ++ al_str(al_car(Args)) ++ ")");
                                                                    false -> "aIsI32Vec"
                                                                end;
                                                                false -> case (S_1 =:= "u8-vec") of
                                                                    true -> case ((xal_proper_list_len(Args) =:= 1) andalso al_truthy(xal_vec_len_lit_p(al_car(Args)))) of
                                                                        true -> ("(aIsU8VecLen " ++ al_str(al_car(Args)) ++ ")");
                                                                        false -> "aIsU8Vec"
                                                                    end;
                                                                    false -> case (S_1 =:= "f64-vec") of
                                                                        true -> case ((xal_proper_list_len(Args) =:= 1) andalso al_truthy(xal_vec_len_lit_p(al_car(Args)))) of
                                                                            true -> ("(aIsF64VecLen " ++ al_str(al_car(Args)) ++ ")");
                                                                            false -> "aIsF64Vec"
                                                                        end;
                                                                        false -> case (S_1 =:= "f32-vec") of
                                                                            true -> case ((xal_proper_list_len(Args) =:= 1) andalso al_truthy(xal_vec_len_lit_p(al_car(Args)))) of
                                                                                true -> ("(aIsF32VecLen " ++ al_str(al_car(Args)) ++ ")");
                                                                                false -> "aIsF32Vec"
                                                                            end;
                                                                            false -> case (S_1 =:= "pvec") of
                                                                                true -> "aIsPvec";
                                                                                false -> case (S_1 =:= "map") of
                                                                                    true -> "aIsMap";
                                                                                    false -> case (S_1 =:= "struct") of
                                                                                        true -> Nm = case (is_list(Args) andalso Args =/= []) of
                                                                                            true -> al_car(Args);
                                                                                            false -> nil
                                                                                        end,
                                                                                        case (is_atom(Nm) andalso
                                                                                            (((not (Smap =:= nil orelse Smap =:= [])) andalso maps:is_key(Nm, Smap)) orelse
                                                                                                ((not (Dmap =:= nil orelse Dmap =:= [])) andalso maps:is_key(Nm, Dmap)))) of
                                                                                            true -> xal_aval_type_pred_fn(Nm, Tenv);
                                                                                            false -> nil
                                                                                        end;
                                                                                        false -> case ((not (Smap =:= nil orelse Smap =:= [])) andalso maps:is_key(Hd, Smap)) of
                                                                                            true -> xal_struct_guard_pred(Hd, maps:get(Hd, Smap, nil));
                                                                                            false -> case ((not (Dmap =:= nil orelse Dmap =:= [])) andalso maps:is_key(Hd, Dmap)) of
                                                                                                true -> Disjs_2 = xal_aval_data_tag_preds(Hd, al_at(maps:get(Hd, Dmap, nil), 1), nil),
                                                                                                case (Disjs_2 =:= nil orelse Disjs_2 =:= []) of
                                                                                                    true -> "(fun _ => false)";
                                                                                                    false -> ("(fun __xal_v => " ++ xal_join(Disjs_2, " || ") ++ ")")
                                                                                                end;
                                                                                                false -> "(fun _ => false)"
                                                                                            end
                                                                                        end
                                                                                    end
                                                                                end
                                                                            end
                                                                        end
                                                                    end
                                                                end
                                                            end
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
                    false -> "(fun _ => false)"
                end
            end
        end
    end.

%% Wraps `body-expr` with an AOT-faithful runtime type guard on `val-expr` for type `ty`, using `aGuard` for
%% bare `i64` (preserving `"i64-range"`), `aGuardUnion` for unions, `aGuardTy` for boolean/pid/struct/ADT/tuple checks,
%% and model-dependent `aGuardUnmodelled` for unmodeled runtime tags.
xal_aval_wrap_val_guard(Ty, ValExpr, BodyExpr, Tenv, AllowBig) ->
    Smap = xal_tenv_smap(Tenv),
    Dmap = xal_tenv_dmap(Tenv),
    Tps = case ((not (Tenv =:= nil orelse Tenv =:= [])) andalso (al_len(Tenv) >= 5)) of
        true -> al_at(Tenv, 4);
        false -> nil
    end,
    U = xal_unwrap_opt_type(Ty, nil),
    IsOpt = al_car(U),
    Raw = al_cdr(U),
    Inner = xal_unwrap_struct_type(
        case al_truthy(xal_t14_ref_type_p(Raw)) of
            true -> al_car(al_cdr(Raw));
            false -> Raw
        end,
        Tenv
    ),
    UnmFn = case al_truthy(IsOpt) of
        true -> "aGuardOptUnmodelled";
        false -> "aGuardUnmodelled"
    end,
    case (Inner =:= nil orelse Inner =:= []) of
        true -> BodyExpr;
        false -> case is_atom(Inner) of
            true -> case ((not (Tps =:= nil orelse Tps =:= [])) andalso (not al_null(member(Inner, Tps)))) of
                true -> BodyExpr;
                false ->
                    S = xal_unbang_type_str(Inner),
                    case ((S =:= "i64") orelse (S =:= "fixnum")) of
                        true -> case al_truthy(IsOpt) of
                            true -> ("(aGuardTy (aIsOpt aIn61 " ++ ValExpr ++ ") " ++ ValExpr ++ " " ++ BodyExpr ++ ")");
                            false ->
                                ("(aGuard (" ++ case al_truthy(AllowBig) of
    true -> "aIn64";
    false -> "aIn61"
end ++ " " ++ ValExpr ++ ") " ++ BodyExpr ++ ")")
                        end;
                        false -> case ((S =:= "bool") orelse (S =:= "boolean") orelse (S =:= "any") orelse (S =:= "val")) of
                            true -> BodyExpr;
                            false -> case ((S =:= "fn") orelse (S =:= "function") orelse (S =:= "slice") orelse (S =:= "future")) of
                                true -> ("(" ++ UnmFn ++ " " ++ xal_lean_str(("guard-" ++ S)) ++ " " ++ ValExpr ++ " " ++ BodyExpr ++ ")");
                                false -> P = xal_aval_type_pred_fn(Inner, Tenv),
                                case (P =:= nil orelse P =:= []) of
                                    true -> ("(" ++ UnmFn ++ " \"guard-unknown\" " ++ ValExpr ++ " " ++ BodyExpr ++ ")");
                                    false -> case al_truthy(IsOpt) of
                                        true -> ("(aGuardTy (aIsOpt " ++ P ++ " " ++ ValExpr ++ ") " ++ ValExpr ++ " " ++ BodyExpr ++ ")");
                                        false -> ("(aGuardTy (" ++ P ++ " " ++ ValExpr ++ ") " ++ ValExpr ++ " " ++ BodyExpr ++ ")")
                                    end
                                end
                            end
                        end
                    end
            end;
            false -> case ((is_list(Inner) andalso Inner =/= []) andalso
                al_truthy(xal_proper_list_p(Inner)) andalso
                is_atom(al_car(Inner))) of
                true -> Hd = al_car(Inner),
                Args = al_cdr(Inner),
                S_1 = xal_unbang_type_str(al_car(Inner)),
                case al_truthy(xal_t18_ctr_type_p(Inner)) of
                    true -> P_1 = xal_t18_ctr_aval_pred(Inner),
                    case al_truthy(IsOpt) of
                        true -> ("(aGuardTy (aIsOpt " ++ P_1 ++ " " ++ ValExpr ++ ") " ++ ValExpr ++ " " ++ BodyExpr ++ ")");
                        false -> ("(aGuardTy (" ++ P_1 ++ " " ++ ValExpr ++ ") " ++ ValExpr ++ " " ++ BodyExpr ++ ")")
                    end;
                    false -> case (not al_null(xal_t12_symlit_name(Inner))) of
                        true -> P_2 = xal_aval_type_pred_fn(Inner, Tenv),
                        case al_truthy(IsOpt) of
                            true -> ("(aGuardTy (aIsOpt " ++ P_2 ++ " " ++ ValExpr ++ ") " ++ ValExpr ++ " " ++ BodyExpr ++ ")");
                            false -> ("(aGuardTy (" ++ P_2 ++ " " ++ ValExpr ++ ") " ++ ValExpr ++ " " ++ BodyExpr ++ ")")
                        end;
                        false -> case ((S_1 =:= "values") orelse (S_1 =:= "struct")) of
                            true -> BodyExpr;
                            false -> case (S_1 =:= "pid") of
                                true -> case al_truthy(IsOpt) of
                                    true -> ("(aGuardTy (aIsOpt aIsPid " ++ ValExpr ++ ") " ++ ValExpr ++ " " ++ BodyExpr ++ ")");
                                    false -> ("(aGuardTy (aIsPid " ++ ValExpr ++ ") " ++ ValExpr ++ " " ++ BodyExpr ++ ")")
                                end;
                                false -> case (S_1 =:= "or") of
                                    true -> P_3 = xal_aval_type_pred_fn(Inner, Tenv),
                                    case al_truthy(IsOpt) of
                                        true -> ("(aGuardUnion (aIsOpt " ++ P_3 ++ " " ++ ValExpr ++ ") " ++ ValExpr ++ " " ++ BodyExpr ++ ")");
                                        false -> ("(aGuardUnion (" ++ P_3 ++ " " ++ ValExpr ++ ") " ++ ValExpr ++ " " ++ BodyExpr ++ ")")
                                    end;
                                    false -> case (S_1 =:= "tuple") of
                                        true -> N = xal_proper_list_len(Args),
                                        case al_truthy(IsOpt) of
                                            true -> ("(aGuardTy (aIsOpt (aIsTuple " ++ al_str(N) ++ ") " ++ ValExpr ++ ") " ++ ValExpr ++ " " ++ BodyExpr ++ ")");
                                            false -> ("(aGuardTy (aIsTuple " ++ al_str(N) ++ " " ++ ValExpr ++ ") " ++ ValExpr ++ " " ++ BodyExpr ++ ")")
                                        end;
                                        false -> case ((S_1 =:= "fn") orelse (S_1 =:= "function") orelse (S_1 =:= "future")) of
                                            true -> ("(" ++ UnmFn ++ " " ++ xal_lean_str(("guard-" ++ S_1)) ++ " " ++ ValExpr ++ " " ++ BodyExpr ++ ")");
                                            false -> case ((S_1 =:= "list") orelse
                                                (S_1 =:= "pair") orelse
                                                (S_1 =:= "vec") orelse
                                                (S_1 =:= "vector") orelse
                                                (S_1 =:= "pvec") orelse
                                                (S_1 =:= "map") orelse
                                                al_truthy(xal_packed_vec_base_p(S_1)) orelse
                                                ((not (Smap =:= nil orelse Smap =:= [])) andalso maps:is_key(Hd, Smap)) orelse
                                                ((not (Dmap =:= nil orelse Dmap =:= [])) andalso maps:is_key(Hd, Dmap))) of
                                                true -> P_4 = xal_aval_type_pred_fn(Inner, Tenv),
                                                case (P_4 =:= nil orelse P_4 =:= []) of
                                                    true -> ("(" ++ UnmFn ++ " \"guard-unknown\" " ++ ValExpr ++ " " ++ BodyExpr ++ ")");
                                                    false -> case al_truthy(IsOpt) of
                                                        true -> ("(aGuardTy (aIsOpt " ++ P_4 ++ " " ++ ValExpr ++ ") " ++ ValExpr ++ " " ++ BodyExpr ++ ")");
                                                        false -> ("(aGuardTy (" ++ P_4 ++ " " ++ ValExpr ++ ") " ++ ValExpr ++ " " ++ BodyExpr ++ ")")
                                                    end
                                                end;
                                                false -> ("(" ++ UnmFn ++ " \"guard-unknown\" " ++ ValExpr ++ " " ++ BodyExpr ++ ")")
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> ("(" ++ UnmFn ++ " \"guard-unknown\" " ++ ValExpr ++ " " ++ BodyExpr ++ ")")
            end
        end
    end.

%% Wraps `body-expr` with parameter or field runtime guards in order for parallel `(names, types)` lists.
xal_aval_wrap_params_guards(Names, Types, BodyExpr, Tenv, AllowBig) ->
    case ((Names =:= nil orelse Names =:= []) orelse (not (is_list(Types) andalso Types =/= []))) of
        true -> BodyExpr;
        false ->
            Inner = xal_aval_wrap_params_guards(al_cdr(Names), al_cdr(Types), BodyExpr, Tenv, AllowBig),
            xal_aval_wrap_val_guard(al_car(Types), al_car(Names), Inner, Tenv, AllowBig)
    end.

%% Wraps a `def`, `lambda`, or struct getter return expression with an AOT-faithful single-evaluation runtime type guard (using `aRet61` for bare `i64`).
xal_aval_wrap_ret_guard_def(RetTy, Bstr, Tenv) ->
    case (RetTy =:= nil orelse RetTy =:= []) of
        true -> Bstr;
        false -> case al_truthy(xal_i64_type_p(RetTy)) of
            true -> ("(aRet61 " ++ Bstr ++ ")");
            false -> G = xal_aval_wrap_val_guard(RetTy, "__xal_ret", "__xal_ret", Tenv, nil),
            case (G =:= "__xal_ret") of
                true -> Bstr;
                false -> ("(let __xal_ret := " ++ Bstr ++ "; " ++ G ++ ")")
            end
        end
    end.

%% Translates `mv-let`/`bind`, binding multiple values from a direct `(values ...)` producer with zero runtime guards (matching AOT).
xal_emit_mv_let(Vars, Prod, Body, Nf, IntVars, Tenv, Bvars) ->
    Vs = xal_mv_binder_syms(Vars, nil),
    LitVals = case (is_list(Prod) andalso Prod =/= []) of
        true ->
            case al_truthy(xaln_tag_p(Prod, values)) of true -> xal_proper_list_p(Prod); false -> nil end;
        false -> nil
    end,
    Pes = case al_truthy(LitVals) of
        true -> xal_emit_expr_list(al_cdr(Prod), Nf, IntVars, Tenv, Bvars, nil);
        false -> [xal_emit_expr(Prod, Nf, IntVars, Tenv, Bvars)]
    end,
    Bvars2 = xal_append_fast(Vs, Bvars),
    Iv2 = xal_remove_syms(Vs, IntVars),
    Bstr = xal_emit_progn(Body, Nf, Iv2, Tenv, Bvars2),
    Nvals = xal_proper_list_len(Pes),
    ("(" ++ xal_join(xal_emit_mv_tmp_binds(Pes, 0, nil), "") ++ xal_emit_mv_vars(Vs, 0, Nvals, Bstr) ++ ")").

%% Folds key-value pairs from a `(map k1 v1 ...)` literal into nested `aMapPut` calls over `aMapEmpty`.
xal_emit_map_lit(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Acc;
        false -> case al_null(al_cdr(Es)) of
            true -> Acc;
            false -> xal_emit_map_lit(
                al_cdr(al_cdr(Es)),
                ("(aMapPut " ++ Acc ++ " " ++ al_car(Es) ++ " " ++ al_car(al_cdr(Es)) ++ ")")
            )
        end
    end.

%% Maps 1-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names.
xal_builtin_unary(Op) ->
    case Op of
        car -> "aCar";
        cdr -> "aCdr";
        cadr -> "aCadr";
        cddr -> "aCddr";
        caar -> "aCaar";
        cdar -> "aCdar";
        null -> "aNull";
        'not' -> "aNot";
        pairp -> "aPairp";
        numberp -> "aNumP";
        fixnump -> "aIsFix61";
        symbolp -> "aSymP";
        stringp -> "aStrP";
        vecp -> "aVecP";
        mapp -> "aMapP";
        reverse -> "aReverse";
        length -> "aLength";
        'vec-len' -> "aVecLen";
        'vec-tail' -> "aVecTail";
        'map-len' -> "aMapLen";
        len -> "aLen";
        'string-length' -> "aStrLen";
        'symbol-to-string' -> "aSymToStr";
        'string-to-symbol' -> "aStrToSym";
        sym -> "aSym";
        'number-to-string' -> "aNumToStr";
        str -> "aStr";
        'string-to-number' -> "aInt";
        int -> "aInt";
        'i64-vec-from-list' -> "aI64VecFromList";
        'i64-vec-len' -> "aI64VecLen";
        'i64-vec-sum' -> "aI64VecSum";
        'i64-vecp' -> "aI64VecP";
        'f64-vecp' -> "aF64VecP";
        'f32-vec-from-list' -> "aF32VecFromList";
        'f32-vec-len' -> "aF32VecLen";
        'f32-vec-sum' -> "aF32VecSum";
        'f32-vecp' -> "aF32VecP";
        'i32-vec-from-list' -> "aI32VecFromList";
        'i32-vec-len' -> "aI32VecLen";
        'i32-vec-sum' -> "aI32VecSum";
        'i32-vecp' -> "aI32VecP";
        'u8-vec-from-list' -> "aU8VecFromList";
        'u8-vec-len' -> "aU8VecLen";
        'u8-vec-sum' -> "aU8VecSum";
        'u8-vecp' -> "aU8VecP";
        _ -> xal_bytes_builtin_unary(Op)
    end.

%% Maps 2-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names.
xal_builtin_binary(Op) ->
    case Op of
        cons -> "aCons";
        '/' -> "aDiv";
        mod -> "aMod";
        'fx/' -> "aFxDiv";
        fxmod -> "aFxMod";
        fxand -> "aFxAnd";
        fxor -> "aFxOr";
        fxxor -> "aFxXor";
        fxshl -> "aFxShl";
        fxshr -> "aFxShr";
        fxmulhi -> "aFxMulHi";
        '<' -> "aLt";
        '>' -> "aGt";
        '<=' -> "aLe";
        '>=' -> "aGe";
        '=' -> "aNumEq";
        'fx<' -> "aFxLt";
        'fx>' -> "aFxGt";
        'fx<=' -> "aFxLe";
        'fx>=' -> "aFxGe";
        'fx=' -> "aFxEq";
        eq -> "aEq";
        equal -> "aEqual";
        'map-get' -> "aMapGet";
        get -> "aMapGet";
        'map-has' -> "aMapHas";
        has -> "aMapHas";
        'map-del' -> "aMapDel";
        del -> "aMapDel";
        'char-code-at' -> "aCharCodeAt";
        byte -> "aCharCodeAt";
        'vec-ref' -> "aVecRef";
        'vec-append' -> "aVecAppend";
        'vec-push' -> "aVecPush";
        'vec-take' -> "aVecTake";
        'vec-drop' -> "aVecDrop";
        at -> "aAt";
        nth -> "aNth";
        assoc -> "aAssoc";
        member -> "aMember";
        'list-head-or' -> "aListHeadOr";
        'i64-vec-make' -> "aI64VecMake";
        'i64-vec-ref' -> "aI64VecRef";
        'f32-vec-make' -> "aF32VecMake";
        'f32-vec-ref' -> "aF32VecRef";
        'f32-vec-dot' -> "aF32VecDot";
        'f32-vec-add' -> "aF32VecAdd";
        'f32-vec-scale' -> "aF32VecScale";
        'i32-vec-make' -> "aI32VecMake";
        'i32-vec-ref' -> "aI32VecRef";
        'i32-vec-add' -> "aI32VecAdd";
        'i32-vec-dot' -> "aI32VecDot";
        'u8-vec-make' -> "aU8VecMake";
        'u8-vec-ref' -> "aU8VecRef";
        _ -> xal_bytes_builtin_binary(Op)
    end.

%% Maps 3-argument typed-vector Alien builtins to their Lean `AVal` prelude function names.
xal_builtin_ternary(Op) ->
    case Op of
        'map-get-or' -> "aMapGetOr";
        'get-or' -> "aMapGetOr";
        'vec-get-or' -> "aVecGetOr";
        'vec-sub' -> "aVecSub";
        'f32-vec-set' -> "aF32VecSet";
        'i32-vec-set' -> "aI32VecSet";
        'u8-vec-set' -> "aU8VecSet";
        'u8-vec-find' -> "aU8VecFind";
        _ -> xal_bytes_builtin_ternary(Op)
    end.

%% Maps 4-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names.
xal_builtin_quaternary(Op) ->
    xal_bytes_builtin_quaternary(Op).

%% Maps 5-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names.
xal_builtin_quinary(Op) ->
    xal_bytes_builtin_quinary(Op).

%% Emits deduplicated in-scope bound variable values so distinct closures carry distinct captured environments.
xal_emit_lambda_capture_vals(Bvars, Seen, IntVars, Acc) ->
    case (Bvars =:= nil orelse Bvars =:= []) of
        true -> lists:reverse(Acc);
        false ->
            V = al_car(Bvars),
            case maps:is_key(V, Seen) of
                true -> xal_emit_lambda_capture_vals(al_cdr(Bvars), Seen, IntVars, Acc);
                false ->
                    Vstr = case ((not (IntVars =:= nil orelse IntVars =:= [])) andalso al_truthy(member(V, IntVars))) of
                        true -> ("(AVal.int " ++ xal_lean_var(V) ++ ")");
                        false -> xal_lean_var(V)
                    end,
                    xal_emit_lambda_capture_vals(al_cdr(Bvars), al_put(Seen, V, true), IntVars, al_cons(Vstr, Acc))
            end
    end.

%% Translates a parsed lambda body into an `AVal` term wrapped with runtime type guards for all typed params and return.
xal_emit_lambda_guarded(Li, Nf, IntVars, Tenv, Bvars) ->
    Params = al_at(Li, 0),
    Ptypes = al_at(Li, 1),
    HasRet = al_at(Li, 2),
    RetTy = al_at(Li, 3),
    Body = al_at(Li, 4),
    Pnames = xal_list_map(fun(P) -> xal_lean_var(P) end, Params),
    Bvars2 = xal_append_fast(Params, Bvars),
    Iv2 = xal_remove_syms(Params, IntVars),
    Raw = xal_emit_progn(Body, Nf, Iv2, Tenv, Bvars2),
    Rbody = case al_truthy(HasRet) of
        true -> xal_aval_wrap_ret_guard_def(RetTy, Raw, Tenv);
        false -> Raw
    end,
    xal_aval_wrap_params_guards(Pnames, Ptypes, Rbody, Tenv, nil).

%% Lower the scoped and control-flow forms before considering ordinary value calls.
% local
xal_emit_expr_special(Hd, Expr, Args, Nf, IntVars, Tenv, Bvars) ->
    case ((is_list(Hd) andalso Hd =/= []) andalso (al_car(Hd) =:= lambda)) of
        true -> Li = xal_parse_lambda_form(Hd),
        case (Li =:= nil orelse Li =:= []) of
            true -> "(aUnmodelled \"lambda\" AVal.nil)";
            false ->
                Params = al_at(Li, 0),
                Gbody = xal_emit_lambda_guarded(Li, Nf, IntVars, Tenv, Bvars),
                case (Params =:= nil orelse Params =:= []) of
                    true -> Gbody;
                    false ->
                        Es = xal_emit_expr_list(Args, Nf, IntVars, Tenv, Bvars, nil),
                        ("((fun " ++ xal_fmt_params_loop(Params, "AVal", nil) ++ " => " ++ Gbody ++ ") " ++ xal_join(Es, " ") ++ ")")
                end
        end;
        false -> case (Hd =:= quote) of
            true -> xal_emit_datum(al_car(Args));
            false -> case ((Hd =:= '__xa_vec_lit') andalso al_truthy(xal_proper_list_p(Args))) of
                true -> ("(AVal.vec [" ++ xal_join(xal_emit_datum_list(Args, nil), ", ") ++ "])");
                false -> case (Hd =:= lambda) of
                    true -> Li_1 = xal_parse_lambda_form(Expr),
                    case (Li_1 =:= nil orelse Li_1 =:= []) of
                        true -> ("(aUnmodelled " ++ xal_lean_str(("lambda:" ++ format_sexp(Expr))) ++ " AVal.nil)");
                        false ->
                            Params_1 = al_at(Li_1, 0),
                            Gbody_1 = xal_emit_lambda_guarded(Li_1, Nf, IntVars, Tenv, Bvars),
                            Tag = xal_lean_str(("lambda:" ++ format_sexp(Expr))),
                            Caps = xal_emit_lambda_capture_vals(Bvars, #{}, IntVars, nil),
                            Cval = case (Caps =:= nil orelse Caps =:= []) of
                                true -> "AVal.nil";
                                false -> ("(AVal.vec [" ++ xal_join(Caps, ", ") ++ "])")
                            end,
                            case (Params_1 =:= nil orelse Params_1 =:= []) of
                                true -> ("(let _ : Unit -> AVal := fun () => " ++ Gbody_1 ++ "; aUnmodelled " ++ Tag ++ " " ++ Cval ++ ")");
                                false -> ("(let _ := fun " ++ xal_fmt_params_loop(Params_1, "AVal", nil) ++ " => " ++ Gbody_1 ++ "; aUnmodelled " ++ Tag ++ " " ++ Cval ++ ")")
                            end
                    end;
                    false -> case (Hd =:= 'if') of
                        true -> C = xal_emit_expr(al_nth(0, Args), Nf, IntVars, Tenv, Bvars),
                        Tbr = xal_emit_expr(al_nth(1, Args), Nf, IntVars, Tenv, Bvars),
                        Fbr = case (xal_proper_list_len(Args) >= 3) of
                            true -> xal_emit_expr(al_nth(2, Args), Nf, IntVars, Tenv, Bvars);
                            false -> "AVal.nil"
                        end,
                        ("(if aTruth " ++ C ++ " then " ++ Tbr ++ " else " ++ Fbr ++ ")");
                        false -> case ((Hd =:= 'let') orelse (Hd =:= 'par-let')) of
                            true -> xal_emit_let(al_car(Args), al_cdr(Args), Nf, IntVars, Tenv, Bvars);
                            false -> case (Hd =:= 'let*') of
                                true -> xal_emit_let_star(al_car(Args), al_cdr(Args), Nf, IntVars, Tenv, Bvars);
                                false -> case ((Hd =:= 'mv-let') orelse (Hd =:= bind)) of
                                    true -> xal_emit_mv_let(al_car(Args), al_car(al_cdr(Args)), al_cdr(al_cdr(Args)), Nf, IntVars, Tenv, Bvars);
                                    false -> case (Hd =:= values) of
                                        true -> Es_1 = xal_emit_expr_list(Args, Nf, IntVars, Tenv, Bvars, nil),
                                        case (Es_1 =:= nil orelse Es_1 =:= []) of
                                            true -> "AVal.nil";
                                            false -> case al_null(al_cdr(Es_1)) of
                                                true -> al_car(Es_1);
                                                false -> ("(aList [" ++ xal_join(Es_1, ", ") ++ "])")
                                            end
                                        end;
                                        false -> case ((Hd =:= progn) orelse (Hd =:= 'with-arena')) of
                                            true -> xal_emit_progn(Args, Nf, IntVars, Tenv, Bvars);
                                            false -> case (Hd =:= 'and') of
                                                true -> xal_emit_and(Args, Nf, IntVars, Tenv, Bvars);
                                                false -> case (Hd =:= 'or') of
                                                    true -> xal_emit_or(Args, Nf, IntVars, Tenv, Bvars);
                                                    false -> case (Hd =:= 'cond') of
                                                        true -> xal_emit_cond(Args, Nf, IntVars, Tenv, Bvars);
                                                        false -> case (Hd =:= 'case') of
                                                            true -> ("(let __xal_sc := " ++ xal_emit_expr(al_car(Args), Nf, IntVars, Tenv, Bvars) ++ "; " ++ xal_emit_case_clauses(al_cdr(Args), Nf, IntVars, Tenv, Bvars) ++ ")");
                                                            false -> case (Hd =:= match) of
                                                                true -> xal_emit_match(al_car(Args), al_cdr(Args), Nf, IntVars, Tenv, Bvars);
                                                                false -> xal_emit_expr_primitives(Hd, Args, Nf, IntVars, Tenv, Bvars)
                                                            end
                                                        end
                                                    end
                                                end
                                            end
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

%% Emit variadic arithmetic, list and map forms, and specialized updates.
% local
xal_emit_expr_primitives(Hd, Args, Nf, IntVars, Tenv, Bvars) ->
    case (Hd =:= '+') of
        true -> Es = xal_emit_expr_list(Args, Nf, IntVars, Tenv, Bvars, nil),
        case (Es =:= nil orelse Es =:= []) of
            true -> "(AVal.int 0)";
            false -> case al_null(al_cdr(Es)) of
                true -> al_car(Es);
                false -> xal_fold_left("aAdd", al_cdr(Es), al_car(Es))
            end
        end;
        false -> case (Hd =:= 'fx+') of
            true -> Es_1 = xal_emit_expr_list(Args, Nf, IntVars, Tenv, Bvars, nil),
            case (Es_1 =:= nil orelse Es_1 =:= []) of
                true -> "(AVal.int 0)";
                false -> case al_null(al_cdr(Es_1)) of
                    true -> ("(aFxAdd (AVal.int 0) " ++ al_car(Es_1) ++ ")");
                    false -> xal_fold_left("aFxAdd", al_cdr(Es_1), al_car(Es_1))
                end
            end;
            false -> case (Hd =:= '*') of
                true -> Es_2 = xal_emit_expr_list(Args, Nf, IntVars, Tenv, Bvars, nil),
                case (Es_2 =:= nil orelse Es_2 =:= []) of
                    true -> "(AVal.int 1)";
                    false -> case al_null(al_cdr(Es_2)) of
                        true -> al_car(Es_2);
                        false -> xal_fold_left("aMul", al_cdr(Es_2), al_car(Es_2))
                    end
                end;
                false -> case (Hd =:= 'fx*') of
                    true -> Es_3 = xal_emit_expr_list(Args, Nf, IntVars, Tenv, Bvars, nil),
                    case (Es_3 =:= nil orelse Es_3 =:= []) of
                        true -> "(AVal.int 1)";
                        false -> case al_null(al_cdr(Es_3)) of
                            true -> ("(aFxMul (AVal.int 1) " ++ al_car(Es_3) ++ ")");
                            false -> xal_fold_left("aFxMul", al_cdr(Es_3), al_car(Es_3))
                        end
                    end;
                    false -> case (Hd =:= '-') of
                        true -> Es_4 = xal_emit_expr_list(Args, Nf, IntVars, Tenv, Bvars, nil),
                        case (Es_4 =:= nil orelse Es_4 =:= []) of
                            true -> "(AVal.int 0)";
                            false -> case al_null(al_cdr(Es_4)) of
                                true -> ("(aSub (AVal.int 0) " ++ al_car(Es_4) ++ ")");
                                false -> xal_fold_left("aSub", al_cdr(Es_4), al_car(Es_4))
                            end
                        end;
                        false -> case (Hd =:= 'fx-') of
                            true -> Es_5 = xal_emit_expr_list(Args, Nf, IntVars, Tenv, Bvars, nil),
                            case (Es_5 =:= nil orelse Es_5 =:= []) of
                                true -> "(AVal.int 0)";
                                false -> case al_null(al_cdr(Es_5)) of
                                    true -> ("(aFxSub (AVal.int 0) " ++ al_car(Es_5) ++ ")");
                                    false -> xal_fold_left("aFxSub", al_cdr(Es_5), al_car(Es_5))
                                end
                            end;
                            false -> case (Hd =:= list) of
                                true -> ("(aList [" ++ xal_join(xal_emit_expr_list(Args, Nf, IntVars, Tenv, Bvars, nil), ", ") ++ "])");
                                false -> case (Hd =:= vec) of
                                    true -> ("(AVal.vec [" ++ xal_join(xal_emit_expr_list(Args, Nf, IntVars, Tenv, Bvars, nil), ", ") ++ "])");
                                    false -> case (Hd =:= append) of
                                        true -> Es_6 = xal_emit_expr_list(Args, Nf, IntVars, Tenv, Bvars, nil),
                                        case (Es_6 =:= nil orelse Es_6 =:= []) of
                                            true -> "AVal.nil";
                                            false -> case al_null(al_cdr(Es_6)) of
                                                true -> al_car(Es_6);
                                                false -> Rev = lists:reverse(Es_6),
                                                xal_fold_right_rev("aAppend", al_cdr(Rev), al_car(Rev))
                                            end
                                        end;
                                        false -> case ((Hd =:= 'string-append') orelse (Hd =:= cat)) of
                                            true -> Es_7 = xal_emit_expr_list(Args, Nf, IntVars, Tenv, Bvars, nil),
                                            case (Es_7 =:= nil orelse Es_7 =:= []) of
                                                true -> "(AVal.str [])";
                                                false -> case al_null(al_cdr(Es_7)) of
                                                    true -> al_car(Es_7);
                                                    false -> xal_fold_left("aStrAppend", al_cdr(Es_7), al_car(Es_7))
                                                end
                                            end;
                                            false -> case ((Hd =:= substring) orelse (Hd =:= sub)) of
                                                true -> Es_8 = xal_emit_expr_list(Args, Nf, IntVars, Tenv, Bvars, nil),
                                                ("(aSubstring " ++ xal_join(Es_8, " ") ++ ")");
                                                false -> case (Hd =:= 'make-map') of
                                                    true -> "aMapEmpty";
                                                    false -> case (Hd =:= map) of
                                                        true -> Es_9 = xal_emit_expr_list(Args, Nf, IntVars, Tenv, Bvars, nil),
                                                        xal_emit_map_lit(Es_9, "aMapEmpty");
                                                        false -> case (Hd =:= 'map-put') of
                                                            true -> Es_10 = xal_emit_expr_list(Args, Nf, IntVars, Tenv, Bvars, nil),
                                                            ("(aMapPut " ++ xal_join(Es_10, " ") ++ ")");
                                                            false -> case (Hd =:= put) of
                                                                true -> Es_11 = xal_emit_expr_list(Args, Nf, IntVars, Tenv, Bvars, nil),
                                                                ("(aPut " ++ xal_join(Es_11, " ") ++ ")");
                                                                false -> case (Hd =:= 'vec-set') of
                                                                    true -> Es_12 = xal_emit_expr_list(Args, Nf, IntVars, Tenv, Bvars, nil),
                                                                    ("(aVecSet " ++ xal_join(Es_12, " ") ++ ")");
                                                                    false -> case (Hd =:= 'i64-vec-set') of
                                                                        true -> Es_13 = xal_emit_expr_list(Args, Nf, IntVars, Tenv, Bvars, nil),
                                                                        ("(aI64VecSet " ++ xal_join(Es_13, " ") ++ ")");
                                                                        false -> xal_emit_expr_call(Hd, Args, Nf, IntVars, Tenv, Bvars)
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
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

%% Resolve builtin arities, data constructors, and user function calls with optional fuel.
% local
xal_emit_expr_call(Hd, Args, Nf, IntVars, Tenv, Bvars) ->
    case ((Hd =:= pidp) andalso (xal_proper_list_len(Args) =:= 1)) of
        true -> ("(if aIsPid " ++ xal_emit_expr(al_car(Args), Nf, IntVars, Tenv, Bvars) ++ " then aTrue else AVal.nil)");
        false -> case ((not al_null(xal_builtin_unary(Hd))) andalso (xal_proper_list_len(Args) =:= 1)) of
            true -> ("(" ++ xal_builtin_unary(Hd) ++ " " ++ xal_emit_expr(al_car(Args), Nf, IntVars, Tenv, Bvars) ++ ")");
            false -> case (((Hd =:= fxshl) orelse (Hd =:= fxshr)) andalso
                (xal_proper_list_len(Args) =:= 2) andalso
                is_number(al_nth(1, Args)) andalso
                (not al_truthy(xal_safe_const_for_cmp(al_nth(1, Args), true)))) of
                true -> ("(" ++ case (Hd =:= fxshl) of
    true -> "aFxShlLit";
    false -> "aFxShrLit"
end ++ " " ++ xal_emit_expr(al_nth(0, Args), Nf, IntVars, Tenv, Bvars) ++ " " ++ xal_lean_int(al_nth(1, Args)) ++ ")");
                false -> case ((not al_null(xal_builtin_binary(Hd))) andalso (xal_proper_list_len(Args) =:= 2)) of
                    true -> ("(" ++ xal_builtin_binary(Hd) ++ " " ++ xal_emit_expr(al_nth(0, Args), Nf, IntVars, Tenv, Bvars) ++ " " ++ xal_emit_expr(al_nth(1, Args), Nf, IntVars, Tenv, Bvars) ++ ")");
                    false -> case ((not al_null(xal_builtin_ternary(Hd))) andalso (xal_proper_list_len(Args) =:= 3)) of
                        true -> ("(" ++ xal_builtin_ternary(Hd) ++ " " ++ xal_emit_expr(al_nth(0, Args), Nf, IntVars, Tenv, Bvars) ++ " " ++ xal_emit_expr(al_nth(1, Args), Nf, IntVars, Tenv, Bvars) ++ " " ++ xal_emit_expr(al_nth(2, Args), Nf, IntVars, Tenv, Bvars) ++ ")");
                        false -> case ((not al_null(xal_builtin_quaternary(Hd))) andalso (xal_proper_list_len(Args) =:= 4)) of
                            true -> ("(" ++ xal_builtin_quaternary(Hd) ++ " " ++ xal_emit_expr(al_nth(0, Args), Nf, IntVars, Tenv, Bvars) ++ " " ++ xal_emit_expr(al_nth(1, Args), Nf, IntVars, Tenv, Bvars) ++ " " ++ xal_emit_expr(al_nth(2, Args), Nf, IntVars, Tenv, Bvars) ++ " " ++ xal_emit_expr(al_nth(3, Args), Nf, IntVars, Tenv, Bvars) ++ ")");
                            false -> case ((not al_null(xal_builtin_quinary(Hd))) andalso (xal_proper_list_len(Args) =:= 5)) of
                                true -> ("(" ++ xal_builtin_quinary(Hd) ++ " " ++ xal_emit_expr(al_nth(0, Args), Nf, IntVars, Tenv, Bvars) ++ " " ++ xal_emit_expr(al_nth(1, Args), Nf, IntVars, Tenv, Bvars) ++ " " ++ xal_emit_expr(al_nth(2, Args), Nf, IntVars, Tenv, Bvars) ++ " " ++ xal_emit_expr(al_nth(3, Args), Nf, IntVars, Tenv, Bvars) ++ " " ++ xal_emit_expr(al_nth(4, Args), Nf, IntVars, Tenv, Bvars) ++ ")");
                                false -> case al_truthy(begin
                                    Vmap = xal_tenv_vmap(Tenv),
                                    ((not (Vmap =:= nil orelse Vmap =:= [])) andalso
                                        maps:is_key(Hd, Vmap) andalso
                                        (xal_proper_list_len(Args) =:= xal_proper_list_len(al_at(maps:get(Hd, Vmap, nil), 2))))
                                end) of
                                    true -> Vi = maps:get(Hd, xal_tenv_vmap(Tenv), nil),
                                    Tag = xal_data_tag(al_at(Vi, 0), al_at(Vi, 1)),
                                    Es = xal_emit_expr_list(Args, Nf, IntVars, Tenv, Bvars, nil),
                                    TenvV = xal_tenv_with_tparams(Tenv, al_at(Vi, 4)),
                                    xal_data_ctor_wrap(Tag, al_at(Vi, 3), Es, TenvV);
                                    false -> Lname = xal_lean_ident(Hd),
                                    Es_1 = xal_emit_expr_list(Args, Nf, IntVars, Tenv, Bvars, nil),
                                    NeedF = maps:is_key(Hd, Nf),
                                    AllArgs = case al_truthy(NeedF) of
                                        true -> al_cons("fuel", Es_1);
                                        false -> Es_1
                                    end,
                                    case (AllArgs =:= nil orelse AllArgs =:= []) of
                                        true -> Lname;
                                        false -> ("(" ++ Lname ++ " " ++ xal_join(AllArgs, " ") ++ ")")
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Core AST-to-Lean `AVal` expression translator handling special forms, builtins, ADT ctors, and fuel-passing calls.
xal_emit_expr(Expr, Nf, IntVars, Tenv, Bvars) ->
    case (Expr =:= nil orelse Expr =:= []) of
        true -> "AVal.nil";
        false -> case (Expr =:= true) of
            true -> "aTrue";
            false -> case is_number(Expr) of
                true -> ("(AVal.int " ++ xal_lean_int(Expr) ++ ")");
                false -> case is_list(Expr) of
                    true -> ("(AVal.str " ++ xal_lean_bytes(Expr) ++ ")");
                    false -> case is_atom(Expr) of
                        true -> case ((not (IntVars =:= nil orelse IntVars =:= [])) andalso al_truthy(member(Expr, IntVars))) of
                            true -> ("(AVal.int " ++ xal_lean_var(Expr) ++ ")");
                            false -> case al_truthy(member(Expr, Bvars)) of
                                true -> xal_lean_var(Expr);
                                false -> Vmap = xal_tenv_vmap(Tenv),
                                case ((not (Vmap =:= nil orelse Vmap =:= [])) andalso
                                    maps:is_key(Expr, Vmap) andalso
                                    al_null(al_at(maps:get(Expr, Vmap, nil), 2))) of
                                    true -> "(aUnmodelled \"nullary-ctor-fn\" AVal.nil)";
                                    false -> xal_lean_ident(Expr)
                                end
                            end
                        end;
                        false -> case (is_tuple(Expr) andalso element(1, Expr) =:= al_vec) of
                            true -> xal_emit_datum(Expr);
                            false -> case (not (is_list(Expr) andalso Expr =/= [])) of
                                true -> "AVal.nil";
                                false -> Hd = al_car(Expr),
                                Args = al_cdr(Expr),
                                xal_emit_expr_special(Hd, Expr, Args, Nf, IntVars, Tenv, Bvars)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Direct unboxed Int expression emitter (for auto-detected pure integer functions)
%% Maps fixnum binary operators to their unboxed Lean `Int -> Int -> Int` wrapping helpers.
xal_fx_bin_int_fn(Op) ->
    case Op of
        'fx+' -> "aFxAddInt";
        'fx-' -> "aFxSubInt";
        'fx*' -> "aFxMulInt";
        'fx/' -> "aFxDivInt";
        fxmod -> "aFxModInt";
        fxand -> "aFxAndInt";
        fxor -> "aFxOrInt";
        fxxor -> "aFxXorInt";
        fxshl -> "aFxShlInt";
        fxshr -> "aFxShrInt";
        fxmulhi -> "aFxMulHiInt";
        _ -> nil
    end.

%% Identifies fixnum comparison operators whose unboxed `Int` operands must be wrapped with `aFxWrap`.
xal_fx_cmp_op_p(Op) ->
    case Op of
        'fx<' -> true;
        'fx>' -> true;
        'fx<=' -> true;
        'fx>=' -> true;
        'fx=' -> true;
        _ -> nil
    end.

%% Maps unbounded arithmetic and comparison operators to Lean infix operator tokens.
xal_int_op_str(Op) ->
    case Op of
        '+' -> "+";
        '-' -> "-";
        '*' -> "*";
        '<' -> "<";
        'fx<' -> "<";
        '>' -> ">";
        'fx>' -> ">";
        '<=' -> "<=";
        'fx<=' -> "<=";
        '>=' -> ">=";
        'fx>=' -> ">=";
        '=' -> "=";
        'fx=' -> "=";
        _ -> "+"
    end.

%% Translates a list of pure-Int argument expressions into unboxed Lean `Int` terms.
xal_emit_int_args(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_emit_int_args(al_cdr(Xs), al_cons(xal_emit_int_expr(al_car(Xs)), Acc))
    end.

%% Left-folds an infix Lean operator string across emitted `Int` operand strings.
xal_fold_infix(Op, Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false -> xal_fold_infix(Op, al_cdr(Items), ("(" ++ Acc ++ " " ++ Op ++ " " ++ al_car(Items) ++ ")"))
    end.

%% Emits sequential `let*` bindings inside unboxed `Int` companion functions.
xal_emit_int_let_star(Binds, Body) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> xal_emit_int_expr(Body);
        false ->
            B = al_car(Binds),
            ("(let " ++ xal_lean_var(xal_let_lhs_sym(al_car(B))) ++ " := " ++ xal_emit_int_expr(al_car(al_cdr(B))) ++ "; " ++ xal_emit_int_let_star(al_cdr(Binds), Body) ++ ")")
    end.

%% Emits all initializer expressions of a parallel `let` inside an unboxed `Int` companion.
xal_int_let_val_exprs(Binds, Acc) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_int_let_val_exprs(al_cdr(Binds), al_cons(xal_emit_int_expr(al_car(al_cdr(al_car(Binds)))), Acc))
    end.

%% Emits parallel `let`/`par-let` as an immediately applied lambda in unboxed `Int` companions.
xal_emit_int_let(Binds, Body) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> xal_emit_int_expr(Body);
        false -> case al_null(al_cdr(Binds)) of
            true -> xal_emit_int_let_star(Binds, Body);
            false -> Pnames = xal_let_param_names(Binds, nil),
            Vexprs = xal_int_let_val_exprs(Binds, nil),
            Bstr = xal_emit_int_expr(Body),
            ("((fun " ++ xal_join(Pnames, " ") ++ " => " ++ Bstr ++ ") " ++ xal_join(Vexprs, " ") ++ ")")
        end
    end.

%% Translates a verified pure-Int expression directly into unboxed Lean `Int` arithmetic.
xal_emit_int_expr(Expr) ->
    case is_number(Expr) of
        true -> xal_lean_int(Expr);
        false -> case is_atom(Expr) of
            true -> xal_lean_var(Expr);
            false -> case (is_list(Expr) andalso Expr =/= []) of
                true -> Hd = al_car(Expr),
                Args = al_cdr(Expr),
                case (Hd =:= 'if') of
                    true -> C = al_nth(0, Args),
                    Cop = xal_int_op_str(al_car(C)),
                    Cl0 = xal_emit_int_expr(al_nth(1, C)),
                    Cr0 = xal_emit_int_expr(al_nth(2, C)),
                    IsFx = xal_fx_cmp_op_p(al_car(C)),
                    Cl = case al_truthy(IsFx) of
                        true -> ("(aFxWrap " ++ Cl0 ++ ")");
                        false -> Cl0
                    end,
                    Cr = case al_truthy(IsFx) of
                        true -> ("(aFxWrap " ++ Cr0 ++ ")");
                        false -> Cr0
                    end,
                    ("(if " ++ Cl ++ " " ++ Cop ++ " " ++ Cr ++ " then " ++ xal_emit_int_expr(al_nth(1, Args)) ++ " else " ++ xal_emit_int_expr(al_nth(2, Args)) ++ ")");
                    false -> case ((Hd =:= 'let') orelse (Hd =:= 'par-let')) of
                        true -> xal_emit_int_let(al_car(Args), al_car(al_cdr(Args)));
                        false -> case (Hd =:= 'let*') of
                            true -> xal_emit_int_let_star(al_car(Args), al_car(al_cdr(Args)));
                            false -> case ((Hd =:= '-') andalso (xal_proper_list_len(Args) =:= 1)) of
                                true -> ("(0 - " ++ xal_emit_int_expr(al_car(Args)) ++ ")");
                                false -> case ((Hd =:= 'fx-') andalso (xal_proper_list_len(Args) =:= 1)) of
                                    true -> ("(aFxSubInt 0 " ++ xal_emit_int_expr(al_car(Args)) ++ ")");
                                    false -> case (Hd =:= '/') of
                                        true -> Es = xal_emit_int_args(Args, nil),
                                        ("(Int.fdiv " ++ al_nth(0, Es) ++ " " ++ al_nth(1, Es) ++ ")");
                                        false -> case (Hd =:= mod) of
                                            true -> Es_1 = xal_emit_int_args(Args, nil),
                                            ("(Int.fmod " ++ al_nth(0, Es_1) ++ " " ++ al_nth(1, Es_1) ++ ")");
                                            false -> case (not al_null(xal_fx_bin_int_fn(Hd))) of
                                                true -> Es_2 = xal_emit_int_args(Args, nil),
                                                Fxop = xal_fx_bin_int_fn(Hd),
                                                case al_null(al_cdr(Es_2)) of
                                                    true -> ("(aFxWrap " ++ al_car(Es_2) ++ ")");
                                                    false -> xal_fold_left(Fxop, al_cdr(Es_2), al_car(Es_2))
                                                end;
                                                false -> Es_3 = xal_emit_int_args(Args, nil),
                                                case al_null(al_cdr(Es_3)) of
                                                    true -> al_car(Es_3);
                                                    false -> xal_fold_infix(xal_int_op_str(Hd), al_cdr(Es_3), al_car(Es_3))
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> "0"
            end
        end
    end.

%% Formats a parameter list as Lean typed binders `(__xal_var_x : Ty)` separated by spaces.
xal_fmt_params_loop(Params, Ty, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> xal_join(lists:reverse(Acc), " ");
        false ->
            xal_fmt_params_loop(
                al_cdr(Params),
                Ty,
                al_cons(("(" ++ xal_lean_var(al_car(Params)) ++ " : " ++ Ty ++ ")"), Acc)
            )
    end.

%% Converts hyphen/underscore/slash-separated symbol bytes into a PascalCase Lean type identifier.
xal_lean_pascal_loop(S, I, N, Cap, Acc) ->
    case (I >= N) of
        true ->
            Res = bytes_concat(lists:reverse(Acc)),
            case (al_len(Res) =:= 0) of
                true -> "StructVal";
                false -> Res
            end;
        false ->
            C = al_at(S, I),
            case ((C =:= 45) orelse (C =:= 95) orelse (C =:= 46) orelse (C =:= 47)) of
                true -> xal_lean_pascal_loop(S, al_wrap((I + 1)), N, true, Acc);
                false -> case (al_truthy(Cap) andalso (C >= 97) andalso (C =< 122)) of
                    true -> xal_lean_pascal_loop(S, al_wrap((I + 1)), N, nil, al_cons(bytes_byte(al_wrap((C - 32))), Acc));
                    false -> case al_truthy(xal_is_ident_char(C)) of
                        true -> xal_lean_pascal_loop(S, al_wrap((I + 1)), N, nil, al_cons(string_ref(S, I), Acc));
                        false -> xal_lean_pascal_loop(S, al_wrap((I + 1)), N, nil, al_cons(xal_san_char(C), Acc))
                    end
                end
            end
    end.

%% Builds a PascalCase Lean identifier for structs/ADTs, prefixing `S` if it would start with a digit.
xal_lean_pascal_ident(Sym) ->
    Raw = case is_atom(Sym) of
        true -> al_str(Sym);
        false -> Sym
    end,
    P = xal_lean_pascal_loop(Raw, 0, al_len(Raw), true, nil),
    C0 = al_at(P, 0),
    case ((C0 >= 48) andalso (C0 =< 57)) of
        true -> ("S" ++ P);
        false -> P
    end.

%% Maps an Alien struct or data type name to a PascalCase Lean type name, avoiding Lean builtin type collisions.
xal_lean_type_ident(Sym) ->
    P = xal_lean_pascal_ident(Sym),
    case ((P =:= "Type") orelse
        (P =:= "Prop") orelse
        (P =:= "Sort") orelse
        (P =:= "Int") orelse
        (P =:= "Bool") orelse
        (P =:= "String") orelse
        (P =:= "Float") orelse
        (P =:= "Nat") orelse
        (P =:= "List") orelse
        (P =:= "Option") orelse
        (P =:= "AVal") orelse
        (P =:= "Unit") orelse
        (P =:= "Char")) of
        true -> (P ++ "Val");
        false -> P
    end.

%% Sanitizes an ADT variant constructor name into a valid Lean inductive constructor identifier.
xal_lean_variant_ident(Sym) ->
    xal_lean_ident(Sym).

%% Maps scalar Alien type symbols (`i64`/`int`/`fixnum`, `f64`/`float`, `bool`, `str`/`string`) to internal kind tags.
xal_scalar_kind(Ty) ->
    case (not is_atom(Ty)) of
        true -> nil;
        false ->
            S = string:lowercase(al_str(Ty)),
            case ((S =:= "i64") orelse (S =:= "int") orelse (S =:= "integer") orelse (S =:= "fixnum")) of
                true -> int;
                false -> case ((S =:= "f64") orelse (S =:= "float")) of
                    true -> float;
                    false -> case (S =:= "bool") of
                        true -> bool;
                        false -> case ((S =:= "str") orelse (S =:= "string")) of
                            true -> str;
                            false -> case ((S =:= "sym") orelse (S =:= "symbol")) of
                                true -> sym;
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Tests whether an internal type-kind descriptor represents a homogeneous typed `(list T)`.
xal_list_kind_p(K) ->
    case (is_list(K) andalso K =/= []) of true -> xaln_tag_p(K, list); false -> nil end.

%% Tests whether an internal type-kind descriptor represents a typed nullable `(? T)` (`Option <LeanType>`).
xal_opt_kind_p(K) ->
    case (is_list(K) andalso K =/= []) of
        true ->
            case al_truthy(xaln_tag_p(K, opt)) of
                true ->
                    (al_pairp(al_cdr(K)) andalso al_null(al_cdr(al_cdr(K))));
                false -> nil
            end;
        false -> nil
    end.

%% Extracts instantiated type-argument kinds from a parameterized `(data ...)` or `(struct ...)` kind.
xal_kind_targs(K) ->
    case ((is_list(K) andalso K =/= []) andalso
        (al_truthy(xaln_tag_p(K, data)) orelse al_truthy(xaln_tag_p(K, struct))) andalso
        al_pairp(al_cdr(K)) andalso
        al_pairp(al_cdr(al_cdr(K)))) of
        true -> al_nth(2, K);
        false -> nil
    end.

%% Resolves a list of Alien type arguments into internal type-kind descriptors, failing on any unsupported arg.
xal_type_kind_list(Tys, TpEnv, Smap, Dmap, AllowAval, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            K = xal_type_kind_in(al_car(Tys), TpEnv, Smap, Dmap, AllowAval),
            case (K =:= nil orelse K =:= []) of
                true -> [nil];
                false -> xal_type_kind_list(al_cdr(Tys), TpEnv, Smap, Dmap, AllowAval, al_cons(K, Acc))
            end
    end.

%% Returns the ordered header parameter list (type + effect params) of a parsed struct record.
% local
xal_srec_all_params(Srec) ->
    case (al_len(Srec) >= 7) of
        true -> al_at(Srec, 6);
        false -> al_at(Srec, 4)
    end.

%% Returns the ordered header parameter list (type + effect params) of a parsed data record.
% local
xal_darec_all_params(Darec) ->
    case (al_len(Darec) >= 5) of
        true -> al_at(Darec, 4);
        false -> al_at(Darec, 2)
    end.

%% Resolves an Alien type expression under generic type-parameter bindings into an internal kind descriptor.
xal_type_kind_in(Ty, TpEnv, Smap, Dmap, AllowAval) ->
    case al_truthy(xal_t18_ctr_type_p(Ty)) of
        true -> xal_t18_ctr_kind(Ty);
        false -> case al_truthy(xal_t14_ref_type_p(Ty)) of
            true -> case xal_t14_ref_kind(Ty, TpEnv, Smap, Dmap) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xal_type_kind_in(al_car(al_cdr(Ty)), TpEnv, Smap, Dmap, AllowAval)
            end;
            false -> case (Ty =:= nil orelse Ty =:= []) of
                true -> case al_truthy(AllowAval) of
                    true -> aval;
                    false -> nil
                end;
                false -> case is_atom(Ty) of
                    true -> case ((not (TpEnv =:= nil orelse TpEnv =:= [])) andalso maps:is_key(Ty, TpEnv)) of
                        true -> maps:get(Ty, TpEnv, nil);
                        false ->
                            Sk = xal_scalar_kind(Ty),
                            case (not (Sk =:= nil orelse Sk =:= [])) of
                                true -> Sk;
                                false ->
                                    S = xal_unbang_type_str(Ty),
                                    case al_truthy(xal_t15_rec_sym_ok_p(S)) of
                                        true -> [rec, S];
                                        false -> case (S =:= "i64-vec") of
                                            true -> i64vec;
                                            false -> case (S =:= "f64-vec") of
                                                true -> f64vec;
                                                false -> case (S =:= "f32-vec") of
                                                    true -> f32vec;
                                                    false -> case (S =:= "i32-vec") of
                                                        true -> i32vec;
                                                        false -> case (S =:= "u8-vec") of
                                                            true -> u8vec;
                                                            false -> case (S =:= "list") of
                                                                true -> [list, aval];
                                                                false -> case ((not (Dmap =:= nil orelse Dmap =:= [])) andalso
                                                                    maps:is_key(Ty, Dmap) andalso
                                                                    al_null(xal_darec_all_params(maps:get(Ty, Dmap, nil)))) of
                                                                    true -> [data, Ty, nil];
                                                                    false -> case ((not (Smap =:= nil orelse Smap =:= [])) andalso
                                                                        maps:is_key(Ty, Smap) andalso
                                                                        al_truthy(al_at(maps:get(Ty, Smap, nil), 3)) andalso
                                                                        al_null(xal_srec_all_params(maps:get(Ty, Smap, nil)))) of
                                                                        true -> [struct, Ty, nil];
                                                                        false -> case al_truthy(AllowAval) of
                                                                            true -> aval;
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
                    end;
                    false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                        al_truthy(xal_proper_list_p(Ty)) andalso
                        is_atom(al_car(Ty))) of
                        true -> Hd = al_car(Ty),
                        Targs = al_cdr(Ty),
                        Tlen = xal_proper_list_len(al_cdr(Ty)),
                        Hs = xal_unbang_type_str(al_car(Ty)),
                        case (not al_null(xal_t12_symset_kind(Ty))) of
                            true -> xal_t12_symset_kind(Ty);
                            false -> case ((string:lowercase(al_str(Hd)) =:= "list") andalso (Tlen =:= 1)) of
                                true -> Ik = xal_type_kind_in(al_car(Targs), TpEnv, Smap, Dmap, true),
                                [
                                    list,
                                    case (Ik =:= nil orelse Ik =:= []) of
                                        true -> aval;
                                        false -> Ik
                                    end
                                ];
                                false -> case ((Hs =:= "i64-vec") andalso
                                    (Tlen =:= 1) andalso
                                    al_truthy(xal_t21c_len_slot_k_p(al_car(Targs)))) of
                                    true -> i64vec;
                                    false -> case ((Hs =:= "f64-vec") andalso
                                        (Tlen =:= 1) andalso
                                        al_truthy(xal_t21c_len_slot_k_p(al_car(Targs)))) of
                                        true -> f64vec;
                                        false -> case ((Hs =:= "f32-vec") andalso
                                            (Tlen =:= 1) andalso
                                            al_truthy(xal_t21c_len_slot_k_p(al_car(Targs)))) of
                                            true -> f32vec;
                                            false -> case ((Hs =:= "i32-vec") andalso
                                                (Tlen =:= 1) andalso
                                                al_truthy(xal_t21c_len_slot_k_p(al_car(Targs)))) of
                                                true -> i32vec;
                                                false -> case ((Hs =:= "u8-vec") andalso (Tlen =:= 1) andalso al_truthy(xal_t21c_len_slot_k_p(al_car(Targs)))) of
                                                    true -> u8vec;
                                                    false -> case ((AllowAval =:= nil orelse AllowAval =:= []) andalso
                                                        (Hs =:= "vec") andalso
                                                        (Tlen =:= 2) andalso
                                                        (al_truthy(xal_t12_len_sym_p(al_car(al_cdr(Targs)))) orelse
                                                            al_truthy(xal_t21c_lin_shape_p(al_car(al_cdr(Targs)))))) of
                                                        true -> bvec;
                                                        false -> case ((AllowAval =:= nil orelse AllowAval =:= []) andalso (Hs =:= "?") andalso (Tlen =:= 1)) of
                                                            true -> Ik_1 = xal_type_kind_in(al_car(Targs), TpEnv, Smap, Dmap, nil),
                                                            case ((not (Ik_1 =:= nil orelse Ik_1 =:= [])) andalso
                                                                ((Ik_1 =:= int) orelse
                                                                    (Ik_1 =:= str) orelse
                                                                    (Ik_1 =:= float) orelse
                                                                    (Ik_1 =:= sym) orelse
                                                                    al_truthy(xal_t12_symset_kind_p(Ik_1)) orelse
                                                                    al_truthy(xal_t21a_nt_opt_inner_p(Ik_1, Smap)))) of
                                                                true -> [opt, Ik_1];
                                                                false -> nil
                                                            end;
                                                            false -> case (((Hs =:= "vec") andalso ((Tlen =:= 1) orelse (Tlen =:= 2))) orelse
                                                                (((Hs =:= "pvec") orelse (Hs =:= "?") orelse (Hs =:= "pid")) andalso (Tlen =:= 1)) orelse
                                                                (((Hs =:= "map") orelse (Hs =:= "pair")) andalso (Tlen =:= 2)) orelse
                                                                (((Hs =:= "tuple") orelse (Hs =:= "values")) andalso (Tlen >= 1)) orelse
                                                                ((Hs =:= "or") andalso (Tlen >= 2))) of
                                                                true -> case al_truthy(AllowAval) of
                                                                    true -> aval;
                                                                    false -> nil
                                                                end;
                                                                false -> case ((not (Dmap =:= nil orelse Dmap =:= [])) andalso maps:is_key(Hd, Dmap)) of
                                                                    true -> AllPs = xal_darec_all_params(maps:get(Hd, Dmap, nil)),
                                                                    case ((not (AllPs =:= nil orelse AllPs =:= [])) andalso
                                                                        (Tlen =:= xal_proper_list_len(AllPs)) andalso
                                                                        al_truthy(xal_eff_args_pure_p(Targs, AllPs))) of
                                                                        true ->
                                                                            Vtargs = xal_filter_type_args(Targs, AllPs, nil),
                                                                            xal_let_ok_nil(
                                                                                (ksr(xal_type_kind_list(Vtargs, TpEnv, Smap, Dmap, AllowAval, nil)))(),
                                                                                [data, Hd, ksr]
                                                                            );
                                                                        false -> nil
                                                                    end;
                                                                    false -> case ((not (Smap =:= nil orelse Smap =:= [])) andalso
                                                                        maps:is_key(Hd, Smap) andalso
                                                                        al_truthy(al_at(maps:get(Hd, Smap, nil), 3))) of
                                                                        true -> AllPs_1 = xal_srec_all_params(maps:get(Hd, Smap, nil)),
                                                                        case ((not (AllPs_1 =:= nil orelse AllPs_1 =:= [])) andalso
                                                                            (Tlen =:= xal_proper_list_len(AllPs_1)) andalso
                                                                            al_truthy(xal_eff_args_pure_p(Targs, AllPs_1))) of
                                                                            true ->
                                                                                Vtargs_1 = xal_filter_type_args(Targs, AllPs_1, nil),
                                                                                xal_let_ok_nil(
                                                                                    (ksr(xal_type_kind_list(Vtargs_1, TpEnv, Smap, Dmap, AllowAval, nil)))(),
                                                                                    [struct, Hd, ksr]
                                                                                );
                                                                            false -> nil
                                                                        end;
                                                                        false -> case al_truthy(AllowAval) of
                                                                            true -> aval;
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
                        end;
                        false -> case al_truthy(AllowAval) of
                            true -> aval;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Resolves a monomorphic Alien type expression into an internal kind descriptor (failing on unmodeled types).
xal_type_kind(Ty, Smap, Dmap) ->
    xal_type_kind_in(Ty, nil, Smap, Dmap, nil).

%% Resolves a struct or ADT field type into an internal kind, defaulting untyped or opaque fields to `'aval`.
xal_field_type_kind_in(Ty, TpEnv, Smap, Dmap) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> aval;
        false ->
            K = xal_type_kind_in(Ty, TpEnv, Smap, Dmap, true),
            case (K =:= nil orelse K =:= []) of
                true -> aval;
                false -> K
            end
    end.

%% Detects whether a struct/variant field type is erased to `AVal` or drops a length guard in `_typed` despite enforcing a runtime field guard.
xal_aval_field_guarded_p(Ty, Tps, TpEnv, Smap, Dmap) ->
    case al_truthy(xal_t14_ref_type_p(Ty)) of
        true -> case al_null(xal_t14_ref_kind(Ty, TpEnv, Smap, Dmap)) of
            true ->
                xal_aval_field_guarded_p(al_car(al_cdr(Ty)), Tps, TpEnv, Smap, Dmap);
            false -> nil
        end;
        false -> case (Ty =:= nil orelse Ty =:= []) of
            true -> nil;
            false -> case (not al_null(xal_vec_type_len(Ty))) of
                true -> true;
                false -> case is_atom(Ty) of
                    true -> case ((not (Tps =:= nil orelse Tps =:= [])) andalso (not al_null(member(Ty, Tps)))) of
                        true -> nil;
                        false ->
                            S = xal_unbang_type_str(Ty),
                            case ((S =:= "any") orelse (S =:= "val") orelse (S =:= "bool") orelse (S =:= "boolean")) of
                                true -> nil;
                                false -> al_null(xal_type_kind_in(Ty, TpEnv, Smap, Dmap, nil))
                            end
                    end;
                    false -> al_null(xal_type_kind_in(Ty, TpEnv, Smap, Dmap, nil))
                end
            end
        end
    end.

%% Checks whether any field in a struct or data variant has an `AVal`-erased runtime-guarded type.
xal_any_aval_field_guarded_p(Ftypes, Tps, TpEnv, Smap, Dmap) ->
    case (Ftypes =:= nil orelse Ftypes =:= []) of
        true -> nil;
        false -> case al_truthy(xal_aval_field_guarded_p(al_car(Ftypes), Tps, TpEnv, Smap, Dmap)) of
            true -> true;
            false -> xal_any_aval_field_guarded_p(al_cdr(Ftypes), Tps, TpEnv, Smap, Dmap)
        end
    end.

%% Resolves a monomorphic struct/variant field type into an internal kind with `'aval` fallback.
xal_field_type_kind(Ty, Smap, Dmap) ->
    xal_field_type_kind_in(Ty, nil, Smap, Dmap).

%% Renders a list of type-argument kinds as parenthesized Lean type argument strings.
xal_kind_lean_args(Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_kind_lean_args(al_cdr(Ks), al_cons(xal_kind_lean_type_inner(al_car(Ks), nil), Acc))
    end.

%% Renders an internal type-kind descriptor to Lean 4 type syntax, parenthesizing compound types in arg position.
xal_kind_lean_type_inner(K, TopP) ->
    case ((is_list(K) andalso K =/= []) andalso al_truthy(xaln_tag_p(K, utd))) of
        true -> xal_kind_lean_type_inner(al_cdr(K), TopP);
        false -> case al_truthy(xal_t14_ref_kind_p(K)) of
            true -> ("(Subtype (α := " ++ xal_kind_lean_type(al_car(al_cdr(K))) ++ ") " ++ al_car(al_cdr(al_cdr(K))) ++ ")");
            false -> case (K =:= int) of
                true -> "Int";
                false -> case (K =:= float) of
                    true -> "Float";
                    false -> case ((K =:= bool) orelse (K =:= tbool)) of
                        true -> "Bool";
                        false -> case (K =:= str) of
                            true -> case al_truthy(TopP) of
                                true -> "List UInt8";
                                false -> "(List UInt8)"
                            end;
                            false -> case (K =:= aval) of
                                true -> "AVal";
                                false -> case ((K =:= i64vec) orelse (K =:= i32vec) orelse (K =:= u8vec)) of
                                    true -> case al_truthy(TopP) of
                                        true -> "List Int";
                                        false -> "(List Int)"
                                    end;
                                    false -> case (K =:= bvec) of
                                        true -> case al_truthy(TopP) of
                                            true -> "List AVal";
                                            false -> "(List AVal)"
                                        end;
                                        false -> case ((K =:= f32vec) orelse (K =:= f64vec)) of
                                            true -> case al_truthy(TopP) of
                                                true -> "List Float";
                                                false -> "(List Float)"
                                            end;
                                            false -> case al_truthy(xal_opt_kind_p(K)) of
                                                true -> Inner = ("Option " ++ xal_kind_lean_type_inner(al_car(al_cdr(K)), nil)),
                                                case al_truthy(TopP) of
                                                    true -> Inner;
                                                    false -> ("(" ++ Inner ++ ")")
                                                end;
                                                false -> case al_truthy(xal_list_kind_p(K)) of
                                                    true -> Inner_1 = ("List " ++ xal_kind_lean_type_inner(al_car(al_cdr(K)), nil)),
                                                    case al_truthy(TopP) of
                                                        true -> Inner_1;
                                                        false -> ("(" ++ Inner_1 ++ ")")
                                                    end;
                                                    false -> case ((is_list(K) andalso K =/= []) andalso
                                                        (al_truthy(xaln_tag_p(K, data)) orelse al_truthy(xaln_tag_p(K, struct)))) of
                                                        true -> Base = xal_lean_type_ident(al_car(al_cdr(K))),
                                                        Targs = xal_kind_targs(K),
                                                        case (Targs =:= nil orelse Targs =:= []) of
                                                            true -> Base;
                                                            false ->
                                                                Inner_2 = (Base ++ " " ++ xal_join(xal_kind_lean_args(Targs, nil), " ")),
                                                                case al_truthy(TopP) of
                                                                    true -> Inner_2;
                                                                    false -> ("(" ++ Inner_2 ++ ")")
                                                                end
                                                        end;
                                                        false -> "AVal"
                                                    end
                                                end
                                            end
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

%% Renders a top-level internal type-kind descriptor as a Lean 4 type string.
xal_kind_lean_type(K) ->
    xal_kind_lean_type_inner(K, true).

%% Translates a list of Alien type expressions into non-top-level Lean type argument strings.
xal_type_to_lean_args(Tys, Tpset, Smap, Dmap, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xal_type_to_lean_args(
                al_cdr(Tys),
                Tpset,
                Smap,
                Dmap,
                al_cons(xal_type_to_lean_inner(al_car(Tys), Tpset, Smap, Dmap, nil), Acc)
            )
    end.

%% Translates an Alien type expression (with generic type variables in scope) into Lean 4 type syntax.
xal_type_to_lean_inner(Ty, Tpset, Smap, Dmap, TopP) ->
    case al_truthy(xal_t14_ref_type_p(Ty)) of
        true -> K = xal_t14_ref_kind(Ty, nil, Smap, Dmap),
        case (K =:= nil orelse K =:= []) of
            true -> xal_type_to_lean_inner(al_car(al_cdr(Ty)), Tpset, Smap, Dmap, TopP);
            false -> xal_kind_lean_type(K)
        end;
        false -> case (Ty =:= nil orelse Ty =:= []) of
            true -> "AVal";
            false -> case is_atom(Ty) of
                true -> case ((not (Tpset =:= nil orelse Tpset =:= [])) andalso (not al_null(member(Ty, Tpset)))) of
                    true -> xal_lean_ident(Ty);
                    false ->
                        S = xal_unbang_type_str(Ty),
                        case ((S =:= "i64") orelse (S =:= "int") orelse (S =:= "integer") orelse (S =:= "fixnum")) of
                            true -> "Int";
                            false -> case (S =:= "bool") of
                                true -> "Bool";
                                false -> case ((S =:= "str") orelse (S =:= "string")) of
                                    true -> case al_truthy(TopP) of
                                        true -> "List UInt8";
                                        false -> "(List UInt8)"
                                    end;
                                    false -> case ((S =:= "f64") orelse (S =:= "float")) of
                                        true -> "Float";
                                        false -> case ((S =:= "i64-vec") orelse (S =:= "i32-vec") orelse (S =:= "u8-vec")) of
                                            true -> case al_truthy(TopP) of
                                                true -> "List Int";
                                                false -> "(List Int)"
                                            end;
                                            false -> case ((S =:= "f32-vec") orelse (S =:= "f64-vec")) of
                                                true -> case al_truthy(TopP) of
                                                    true -> "List Float";
                                                    false -> "(List Float)"
                                                end;
                                                false -> case (S =:= "list") of
                                                    true -> case al_truthy(TopP) of
                                                        true -> "List AVal";
                                                        false -> "(List AVal)"
                                                    end;
                                                    false -> case ((not (Smap =:= nil orelse Smap =:= [])) andalso
                                                        maps:is_key(Ty, Smap) andalso
                                                        al_null(xal_srec_all_params(maps:get(Ty, Smap, nil)))) of
                                                        true -> xal_lean_type_ident(Ty);
                                                        false -> case ((not (Dmap =:= nil orelse Dmap =:= [])) andalso
                                                            maps:is_key(Ty, Dmap) andalso
                                                            al_null(xal_darec_all_params(maps:get(Ty, Dmap, nil)))) of
                                                            true -> xal_lean_type_ident(Ty);
                                                            false -> "AVal"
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
                false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                    al_truthy(xal_proper_list_p(Ty)) andalso
                    is_atom(al_car(Ty))) of
                    true -> Hd = al_car(Ty),
                    Targs = al_cdr(Ty),
                    Tlen = xal_proper_list_len(al_cdr(Ty)),
                    Hs = xal_unbang_type_str(al_car(Ty)),
                    case ((string:lowercase(al_str(Hd)) =:= "list") andalso (Tlen =:= 1)) of
                        true -> Inner = ("List " ++ xal_type_to_lean_inner(al_car(Targs), Tpset, Smap, Dmap, nil)),
                        case al_truthy(TopP) of
                            true -> Inner;
                            false -> ("(" ++ Inner ++ ")")
                        end;
                        false -> case (((Hs =:= "i64-vec") orelse (Hs =:= "i32-vec") orelse (Hs =:= "u8-vec")) andalso
                            (Tlen =:= 1) andalso
                            al_truthy(xal_t21c_len_slot_k_p(al_car(Targs)))) of
                            true -> case al_truthy(TopP) of
                                true -> "List Int";
                                false -> "(List Int)"
                            end;
                            false -> case (((Hs =:= "f32-vec") orelse (Hs =:= "f64-vec")) andalso
                                (Tlen =:= 1) andalso
                                al_truthy(xal_t21c_len_slot_k_p(al_car(Targs)))) of
                                true -> case al_truthy(TopP) of
                                    true -> "List Float";
                                    false -> "(List Float)"
                                end;
                                false -> case (((Hs =:= "vec") andalso ((Tlen =:= 1) orelse (Tlen =:= 2))) orelse
                                    (((Hs =:= "pvec") orelse (Hs =:= "?") orelse (Hs =:= "pid")) andalso (Tlen =:= 1)) orelse
                                    (((Hs =:= "map") orelse (Hs =:= "pair")) andalso (Tlen =:= 2)) orelse
                                    (((Hs =:= "tuple") orelse (Hs =:= "values")) andalso (Tlen >= 1)) orelse
                                    ((Hs =:= "or") andalso (Tlen >= 2))) of
                                    true -> "AVal";
                                    false -> case ((not (Dmap =:= nil orelse Dmap =:= [])) andalso
                                        maps:is_key(Hd, Dmap) andalso
                                        (Tlen =:= xal_proper_list_len(xal_darec_all_params(maps:get(Hd, Dmap, nil))))) of
                                        true -> Base = xal_lean_type_ident(Hd),
                                        Vtargs = xal_filter_type_args(Targs, xal_darec_all_params(maps:get(Hd, Dmap, nil)), nil),
                                        Astrs = xal_type_to_lean_args(Vtargs, Tpset, Smap, Dmap, nil),
                                        case (Astrs =:= nil orelse Astrs =:= []) of
                                            true -> Base;
                                            false ->
                                                Inner_1 = (Base ++ " " ++ xal_join(Astrs, " ")),
                                                case al_truthy(TopP) of
                                                    true -> Inner_1;
                                                    false -> ("(" ++ Inner_1 ++ ")")
                                                end
                                        end;
                                        false -> case ((not (Smap =:= nil orelse Smap =:= [])) andalso
                                            maps:is_key(Hd, Smap) andalso
                                            al_truthy(al_at(maps:get(Hd, Smap, nil), 3)) andalso
                                            (Tlen =:= xal_proper_list_len(xal_srec_all_params(maps:get(Hd, Smap, nil))))) of
                                            true -> Base_1 = xal_lean_type_ident(Hd),
                                            Vtargs_1 = xal_filter_type_args(Targs, xal_srec_all_params(maps:get(Hd, Smap, nil)), nil),
                                            Astrs_1 = xal_type_to_lean_args(Vtargs_1, Tpset, Smap, Dmap, nil),
                                            case (Astrs_1 =:= nil orelse Astrs_1 =:= []) of
                                                true -> Base_1;
                                                false ->
                                                    Inner_2 = (Base_1 ++ " " ++ xal_join(Astrs_1, " ")),
                                                    case al_truthy(TopP) of
                                                        true -> Inner_2;
                                                        false -> ("(" ++ Inner_2 ++ ")")
                                                    end
                                            end;
                                            false -> "AVal"
                                        end
                                    end
                                end
                            end
                        end
                    end;
                    false -> "AVal"
                end
            end
        end
    end.

%% Translates a monomorphic Alien type expression into a parenthesized Lean 4 argument-position type.
xal_type_to_lean(Ty, Smap, Dmap) ->
    xal_type_to_lean_inner(Ty, nil, Smap, Dmap, nil).

%% Translates a monomorphic Alien type expression into an unparenthesized top-level Lean 4 type.
xal_type_to_lean_top(Ty, Smap, Dmap) ->
    xal_type_to_lean_inner(Ty, nil, Smap, Dmap, true).

%% Check Lean `DecidableEq` eligibility, threading the memo through recursive declarations.
xal_type_decidable_eq_memo(Ty, Tpset, Smap, Dmap, Depth, Memo) ->
    case (Depth =< 0) of
        true -> {values, true, Memo};
        false -> case (Ty =:= nil orelse Ty =:= []) of
            true -> {values, true, Memo};
            false -> case is_atom(Ty) of
                true -> case ((not (Tpset =:= nil orelse Tpset =:= [])) andalso (not al_null(member(Ty, Tpset)))) of
                    true -> {values, true, Memo};
                    false ->
                        S = xal_unbang_type_str(Ty),
                        case ((S =:= "f64") orelse (S =:= "float") orelse (S =:= "f32-vec") orelse (S =:= "f64-vec")) of
                            true -> {values, nil, Memo};
                            false -> case ((not (Smap =:= nil orelse Smap =:= [])) andalso
                                maps:is_key(Ty, Smap) andalso
                                al_truthy(al_at(maps:get(Ty, Smap, nil), 3)) andalso
                                al_null(xal_srec_all_params(maps:get(Ty, Smap, nil)))) of
                                true -> xal_decl_decidable_eq_memo(struct, maps:get(Ty, Smap, nil), Smap, Dmap, al_wrap((Depth - 1)), Memo);
                                false -> case ((not (Dmap =:= nil orelse Dmap =:= [])) andalso
                                    maps:is_key(Ty, Dmap) andalso
                                    al_null(xal_darec_all_params(maps:get(Ty, Dmap, nil)))) of
                                    true -> xal_decl_decidable_eq_memo(data, maps:get(Ty, Dmap, nil), Smap, Dmap, al_wrap((Depth - 1)), Memo);
                                    false -> {values, true, Memo}
                                end
                            end
                        end
                end;
                false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                    al_truthy(xal_proper_list_p(Ty)) andalso
                    is_atom(al_car(Ty))) of
                    true -> Hd = al_car(Ty),
                    Targs = al_cdr(Ty),
                    Tlen = xal_proper_list_len(al_cdr(Ty)),
                    Hs = xal_unbang_type_str(al_car(Ty)),
                    case ((string:lowercase(al_str(Hd)) =:= "list") andalso (Tlen =:= 1)) of
                        true -> xal_type_decidable_eq_memo(al_car(Targs), Tpset, Smap, Dmap, al_wrap((Depth - 1)), Memo);
                        false -> case (((Hs =:= "f32-vec") orelse (Hs =:= "f64-vec")) andalso
                            (Tlen =:= 1) andalso
                            al_truthy(xal_t21c_len_slot_k_p(al_car(Targs)))) of
                            true -> {values, nil, Memo};
                            false -> case (((Hs =:= "i64-vec") orelse (Hs =:= "i32-vec") orelse (Hs =:= "u8-vec")) andalso
                                (Tlen =:= 1) andalso
                                al_truthy(xal_t21c_len_slot_k_p(al_car(Targs)))) of
                                true -> {values, true, Memo};
                                false -> case (((Hs =:= "vec") andalso ((Tlen =:= 1) orelse (Tlen =:= 2))) orelse
                                    (((Hs =:= "pvec") orelse (Hs =:= "?") orelse (Hs =:= "pid")) andalso (Tlen =:= 1)) orelse
                                    (((Hs =:= "map") orelse (Hs =:= "pair")) andalso (Tlen =:= 2)) orelse
                                    (((Hs =:= "tuple") orelse (Hs =:= "values")) andalso (Tlen >= 1)) orelse
                                    ((Hs =:= "or") andalso (Tlen >= 2))) of
                                    true -> {values, true, Memo};
                                    false -> case ((not (Smap =:= nil orelse Smap =:= [])) andalso
                                        maps:is_key(Hd, Smap) andalso
                                        al_truthy(al_at(maps:get(Hd, Smap, nil), 3)) andalso
                                        (Tlen =:= xal_proper_list_len(xal_srec_all_params(maps:get(Hd, Smap, nil))))) of
                                        true -> Vtargs = xal_filter_type_args(Targs, xal_srec_all_params(maps:get(Hd, Smap, nil)), nil),
                                        {values, Ok, Next} = xal_decl_decidable_eq_memo(struct, maps:get(Hd, Smap, nil), Smap, Dmap, al_wrap((Depth - 1)), Memo),
                                        case al_truthy(Ok) of
                                            true -> xal_all_decidable_eq_memo(Vtargs, Tpset, Smap, Dmap, al_wrap((Depth - 1)), Next);
                                            false -> {values, nil, Next}
                                        end;
                                        false -> case ((not (Dmap =:= nil orelse Dmap =:= [])) andalso
                                            maps:is_key(Hd, Dmap) andalso
                                            (Tlen =:= xal_proper_list_len(xal_darec_all_params(maps:get(Hd, Dmap, nil))))) of
                                            true -> Vtargs_1 = xal_filter_type_args(Targs, xal_darec_all_params(maps:get(Hd, Dmap, nil)), nil),
                                            {values, Ok_1, Next_1} = xal_decl_decidable_eq_memo(data, maps:get(Hd, Dmap, nil), Smap, Dmap, al_wrap((Depth - 1)), Memo),
                                            case al_truthy(Ok_1) of
                                                true -> xal_all_decidable_eq_memo(Vtargs_1, Tpset, Smap, Dmap, al_wrap((Depth - 1)), Next_1);
                                                false -> {values, nil, Next_1}
                                            end;
                                            false -> {values, true, Memo}
                                        end
                                    end
                                end
                            end
                        end
                    end;
                    false -> {values, true, Memo}
                end
            end
        end
    end.

%% Cache completed declaration checks only. Remaining depth preserves the original cycle cutoff.
%% Fields use the declaration's own type parameters; caller type arguments are checked separately.
xal_decl_decidable_eq_memo(Tag, Rec, Smap, Dmap, Depth, Memo) ->
    Key = [Tag, al_at(Rec, 0), Depth],
    Hit = maps:get(Key, Memo, nil),
    case (Hit =:= nil orelse Hit =:= []) of
        true ->
            {values, Ok, Next} = case (Tag =:= struct) of
                true -> xal_all_decidable_eq_memo(al_at(Rec, 2), al_at(Rec, 4), Smap, Dmap, Depth, Memo);
                false -> xal_data_decidable_eq_memo(al_at(Rec, 1), al_at(Rec, 2), Smap, Dmap, Depth, Memo)
            end,
            {values, Ok, al_put(Next, Key, case al_truthy(Ok) of
    true -> yes;
    false -> no
end)};
        false -> {values, (Hit =:= yes), Memo}
    end.

%% Check every field in order, keeping memo entries from earlier siblings.
xal_all_decidable_eq_memo(Ftypes, Tpset, Smap, Dmap, Depth, Memo) ->
    case (Ftypes =:= nil orelse Ftypes =:= []) of
        true -> {values, true, Memo};
        false ->
            {values, Ok, Next} = xal_type_decidable_eq_memo(al_car(Ftypes), Tpset, Smap, Dmap, Depth, Memo),
            case al_truthy(Ok) of
                true -> xal_all_decidable_eq_memo(al_cdr(Ftypes), Tpset, Smap, Dmap, Depth, Next);
                false -> {values, nil, Next}
            end
    end.

%% Check equality eligibility for the fields of a struct using a fresh memo.
xal_all_decidable_eq_p_with(Ftypes, Tpset, Smap, Dmap, Depth) ->
    {values, Ok, _Memo} = xal_all_decidable_eq_memo(Ftypes, Tpset, Smap, Dmap, Depth, #{}),
    Ok.

%% Checks whether all instantiated type-argument kinds support faithful structural `DecidableEq` (excluding bool/float).
xal_kind_list_decidable_eq_p(Ks, Smap, Dmap) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case ((al_car(Ks) =:= bool) orelse (al_car(Ks) =:= tbool)) of
            true -> nil;
            false -> case al_truthy(xal_kind_decidable_eq_p(al_car(Ks), Smap, Dmap)) of
                true -> xal_kind_list_decidable_eq_p(al_cdr(Ks), Smap, Dmap);
                false -> nil
            end
        end
    end.

%% Does a (struct/data) type expression mention `bool` anywhere (transitively)?  Stored bools may hold
%% any truthy value at runtime, so structural equality over them is not modelled by Lean Bool equality.
xal_tyexpr_has_bool_p(Ty, Smap, Dmap, Depth) ->
    case (Depth =< 0) of
        true -> true;
        false -> case (Ty =:= nil orelse Ty =:= []) of
            true -> nil;
            false -> case is_atom(Ty) of
                true -> S = xal_unbang_type_str(Ty),
                case (S =:= "bool") of
                    true -> true;
                    false -> case ((not (Smap =:= nil orelse Smap =:= [])) andalso
                        maps:is_key(Ty, Smap) andalso
                        al_truthy(al_at(maps:get(Ty, Smap, nil), 3))) of
                        true -> xal_tyexpr_list_has_bool_p(al_at(maps:get(Ty, Smap, nil), 2), Smap, Dmap, al_wrap((Depth - 1)));
                        false -> case ((not (Dmap =:= nil orelse Dmap =:= [])) andalso maps:is_key(Ty, Dmap)) of
                            true -> xal_variants_have_bool_p(al_at(maps:get(Ty, Dmap, nil), 1), Smap, Dmap, al_wrap((Depth - 1)));
                            false -> nil
                        end
                    end
                end;
                false -> case (is_list(Ty) andalso Ty =/= []) of
                    true -> case xal_tyexpr_has_bool_p(al_car(Ty), Smap, Dmap, Depth) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xal_tyexpr_has_bool_p(al_cdr(Ty), Smap, Dmap, Depth)
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Checks whether any type expression in a list transitively contains a `bool` field.
xal_tyexpr_list_has_bool_p(Tys, Smap, Dmap, Depth) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> nil;
        false -> case al_truthy(xal_tyexpr_has_bool_p(al_car(Tys), Smap, Dmap, Depth)) of
            true -> true;
            false -> xal_tyexpr_list_has_bool_p(al_cdr(Tys), Smap, Dmap, Depth)
        end
    end.

%% Checks whether any variant of a `data` declaration transitively stores a `bool` field.
xal_variants_have_bool_p(Vs, Smap, Dmap, Depth) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> nil;
        false -> case al_truthy(xal_tyexpr_list_has_bool_p(al_at(al_car(Vs), 2), Smap, Dmap, Depth)) of
            true -> true;
            false -> xal_variants_have_bool_p(al_cdr(Vs), Smap, Dmap, Depth)
        end
    end.

%% Determines whether an internal type kind has sound Lean structural equality matching runtime `equal`.
xal_kind_decidable_eq_p(K, Smap, Dmap) ->
    case ((K =:= float) orelse (K =:= f32vec) orelse (K =:= f64vec) orelse (K =:= tbool)) of
        true -> nil;
        false -> case al_truthy(xal_list_kind_p(K)) of
            true -> case (not (al_car(al_cdr(K)) =:= bool)) of
                true ->
                    case (not (al_car(al_cdr(K)) =:= tbool)) of
                        true ->
                            xal_kind_decidable_eq_p(al_car(al_cdr(K)), Smap, Dmap);
                        false -> nil
                    end;
                false -> nil
            end;
            false -> case ((is_list(K) andalso K =/= []) andalso al_truthy(xaln_tag_p(K, struct))) of
                true -> Sn = al_car(al_cdr(K)),
                Targs = xal_kind_targs(K),
                case ((not (Smap =:= nil orelse Smap =:= [])) andalso maps:is_key(Sn, Smap)) of
                    true ->
                        case (not al_truthy(xal_tyexpr_list_has_bool_p(al_at(maps:get(Sn, Smap, nil), 2), Smap, Dmap, 16))) of
                            true ->
                                case al_truthy(xal_all_decidable_eq_p_with(
                                    al_at(maps:get(Sn, Smap, nil), 2),
                                    al_at(maps:get(Sn, Smap, nil), 4),
                                    Smap,
                                    Dmap,
                                    16
                                )) of
                                    true ->
                                        xal_kind_list_decidable_eq_p(Targs, Smap, Dmap);
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> case ((is_list(K) andalso K =/= []) andalso al_truthy(xaln_tag_p(K, data))) of
                    true -> Tn = al_car(al_cdr(K)),
                    Targs_1 = xal_kind_targs(K),
                    case ((not (Dmap =:= nil orelse Dmap =:= [])) andalso maps:is_key(Tn, Dmap)) of
                        true ->
                            case (not al_truthy(xal_variants_have_bool_p(al_at(maps:get(Tn, Dmap, nil), 1), Smap, Dmap, 16))) of
                                true ->
                                    case al_truthy(xal_data_decidable_eq_p_with(
                                        al_at(maps:get(Tn, Dmap, nil), 1),
                                        al_at(maps:get(Tn, Dmap, nil), 2),
                                        Smap,
                                        Dmap,
                                        16
                                    )) of
                                        true ->
                                            xal_kind_list_decidable_eq_p(Targs_1, Smap, Dmap);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> true
                end
            end
        end
    end.

%% Formats parameter types into arrow-separated segments for Lean `/-- Alien type: ... -/` doc comments.
% -spec xal_fmt_doc_params_loop(xal_symlist(), list(any()), any(), any(), any(), xal_strlist()) -> xal_strlist().
xal_fmt_doc_params_loop(Params, Ptypes, Tpset, Smap, Dmap, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Pn = xal_lean_ident(al_car(Params)),
            Pt = al_list_head_or(Ptypes, nil),
            PtStr = xal_type_to_lean_inner(Pt, Tpset, Smap, Dmap, true),
            Seg = ("(" ++ Pn ++ " : " ++ PtStr ++ ") -> "),
            xal_fmt_doc_params_loop(
                al_cdr(Params),
                case (is_list(Ptypes) andalso Ptypes =/= []) of
                    true -> al_cdr(Ptypes);
                    false -> nil
                end,
                Tpset,
                Smap,
                Dmap,
                al_cons(Seg, Acc)
            )
    end.

%% Emits a Lean doc comment recording the original Alien type signature above typed `AVal` definitions.
xal_emit_defun_doc(D, Smap, Dmap) ->
    case al_null(al_at(D, 5)) of
        true -> "";
        false ->
            Params = al_at(D, 1),
            Ptypes = al_at(D, 3),
            RetTy = al_at(D, 4),
            Tpset = al_at(D, 12),
            Psegs = xal_fmt_doc_params_loop(Params, Ptypes, Tpset, Smap, Dmap, nil),
            Rstr = xal_type_to_lean_inner(RetTy, Tpset, Smap, Dmap, true),
            ("/-- Alien type: " ++ bytes_concat(Psegs) ++ Rstr ++ " -/\n")
    end.

%% Typed / Untyped Defstruct & Inductive Data ADT Emission
%% Formats generic type parameters as Lean `(T : Type)` declaration binders.
xal_fmt_tparam_binders_loop(Tps, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xal_fmt_tparam_binders_loop(
                al_cdr(Tps),
                al_cons((" (" ++ xal_lean_ident(al_car(Tps)) ++ " : Type)"), Acc)
            )
    end.

%% Formats generic type parameters as space-prefixed type arguments for inductive return signatures.
xal_fmt_tparam_app_loop(Tps, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xal_fmt_tparam_app_loop(al_cdr(Tps), al_cons((" " ++ xal_lean_ident(al_car(Tps))), Acc))
    end.

%% Emits Lean `structure` field declarations (`field : LeanType`) for a typed `defstruct`.
% -spec xal_struct_field_lines(xal_symlist(), list(any()), any(), any(), any(), xal_strlist()) -> string().
xal_struct_field_lines(Fields, Ftypes, Tpset, Smap, Dmap, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Fn = xal_lean_ident(al_car(Fields)),
            Ft = al_list_head_or(Ftypes, nil),
            Lt = xal_type_to_lean_inner(Ft, Tpset, Smap, Dmap, true),
            Ln = ("  " ++ Fn ++ " : " ++ Lt ++ "\n"),
            xal_struct_field_lines(
                al_cdr(Fields),
                case (is_list(Ftypes) andalso Ftypes =/= []) of
                    true -> al_cdr(Ftypes);
                    false -> nil
                end,
                Tpset,
                Smap,
                Dmap,
                al_cons(Ln, Acc)
            )
    end.

%% Encodes struct field names as Lean parameter variables for the `AVal` vector constructor.
% -spec xal_struct_mk_elems(xal_symlist(), xal_strlist()) -> xal_strlist().
xal_struct_mk_elems(Fields, Acc) ->
    xal_rev_append(Acc, xal_list_map(fun(F) -> xal_lean_var(F) end, Fields)).

%% Emits `AVal` struct getter (`aVecRef`) and type-guarded functional updater (`aVecSet`) definitions using AOT's layout guard.
xal_struct_acc_fns(Sn, Gpred, Fields, Ftypes, AllowBig, TenvS, Idx, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Aname = xal_lean_ident(xal_struct_op_sym_get(Sn, al_car(Fields))),
            Uname = xal_lean_ident(xal_struct_op_sym_set(Sn, al_car(Fields))),
            Istr = al_str(Idx),
            Ft = al_list_head_or(Ftypes, nil),
            Rref = ("(aVecRef v (AVal.int " ++ Istr ++ "))"),
            Rbody = case al_truthy(AllowBig) of
                true -> Rref;
                false -> xal_aval_wrap_ret_guard_def(Ft, Rref, TenvS)
            end,
            Adef = ("@[simp] def " ++ Aname ++ " (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int " ++ Istr ++ ") | _ => aGuardTy (" ++ Gpred ++ " v) v " ++ Rbody ++ "\n"),
            Setv = ("(aVecSet v (AVal.int " ++ Istr ++ ") nv)"),
            Uinner = xal_aval_wrap_val_guard(Ft, "nv", Setv, TenvS, AllowBig),
            Udef = ("@[simp] def " ++ Uname ++ " (v : AVal) (nv : AVal) : AVal := aGuardTy (" ++ Gpred ++ " v) v " ++ Uinner ++ "\n"),
            xal_struct_acc_fns(
                Sn,
                Gpred,
                al_cdr(Fields),
                case (is_list(Ftypes) andalso Ftypes =/= []) of
                    true -> al_cdr(Ftypes);
                    false -> nil
                end,
                AllowBig,
                TenvS,
                al_wrap((Idx + 1)),
                [Udef | al_cons(Adef, Acc)]
            )
    end.

%% Builds a list of `_` wildcard patterns matching the field arity of a struct type predicate.
% -spec xal_struct_wilds(integer(), xal_strlist()) -> xal_strlist().
xal_struct_wilds(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xal_struct_wilds(al_wrap((N - 1)), al_cons("_", Acc))
    end.

%% Emits a Lean `structure` (when typed) plus `AVal` constructor, predicate, getters, and `-with-` updaters.
xal_emit_struct(Srec, Smap, Dmap) ->
    Sn = al_at(Srec, 0),
    Pname = xal_lean_type_ident(Sn),
    Fields = al_at(Srec, 1),
    Ftypes = al_at(Srec, 2),
    HasT = al_at(Srec, 3),
    Tparams = al_at(Srec, 4),
    TpBind = xal_fmt_tparam_binders_loop(Tparams, nil),
    Tag = ("__struct_" ++ al_str(Sn)),
    Nf = xal_proper_list_len(Fields),
    Sdef = case al_truthy(HasT) of
        true ->
            Der = case al_truthy(xal_all_decidable_eq_p_with(Ftypes, Tparams, Smap, Dmap, 16)) of
                true -> "deriving Repr, DecidableEq\n\n";
                false -> "deriving Repr\n\n"
            end,
            ("structure " ++ Pname ++ TpBind ++ " where\n" ++ xal_struct_field_lines(Fields, Ftypes, Tparams, Smap, Dmap, nil) ++ "  " ++ Der);
        false -> ""
    end,
    MkLname = xal_lean_ident(xal_struct_op_sym_make(Sn)),
    PLname = xal_lean_ident(xal_struct_op_sym_pred(Sn)),
    MkPstr = xal_fmt_params_loop(Fields, "AVal", nil),
    FieldVars = xal_struct_mk_elems(Fields, nil),
    TenvS = al_vec([Smap, Dmap, nil, nil, Tparams]),
    IsRawI64 = xal_struct_raw_i64_p(Srec),
    IsRawF64 = xal_struct_raw_f64_p(Srec),
    AllowBig = IsRawI64,
    MkVal = case al_truthy(IsRawI64) of
        true -> ("(AVal.rawStruct 0 " ++ xal_lean_str(Tag) ++ " [" ++ xal_join(FieldVars, ", ") ++ "])");
        false -> case al_truthy(IsRawF64) of
            true -> ("(AVal.rawStruct 1 " ++ xal_lean_str(Tag) ++ " [" ++ xal_join(FieldVars, ", ") ++ "])");
            false -> ("(AVal.vec [" ++ xal_join(al_cons(("AVal.sym " ++ xal_lean_str(Tag)), FieldVars), ", ") ++ "])")
        end
    end,
    MkBody = xal_field_conds(Ftypes, FieldVars, MkVal, TenvS, AllowBig),
    MkDef = case (al_len(MkPstr) =:= 0) of
        true -> ("@[simp] def " ++ MkLname ++ " : AVal := " ++ MkBody ++ "\n");
        false -> ("@[simp] def " ++ MkLname ++ " " ++ MkPstr ++ " : AVal := " ++ MkBody ++ "\n")
    end,
    Wilds = xal_struct_wilds(Nf, nil),
    PatElems = al_cons(("AVal.sym " ++ xal_lean_str(Tag)), Wilds),
    PDef = case al_truthy(IsRawI64) of
        true -> ("@[simp] def " ++ PLname ++ " : AVal -> AVal\n" ++ "  | AVal.rawStruct 0 " ++ xal_lean_str(Tag) ++ " [" ++ xal_join(Wilds, ", ") ++ "] => aTrue\n" ++ "  | _ => AVal.nil\n");
        false -> case al_truthy(IsRawF64) of
            true -> ("@[simp] def " ++ PLname ++ " : AVal -> AVal\n" ++ "  | AVal.rawStruct 1 " ++ xal_lean_str(Tag) ++ " [" ++ xal_join(Wilds, ", ") ++ "] => aTrue\n" ++ "  | _ => AVal.nil\n");
            false -> ("@[simp] def " ++ PLname ++ " : AVal -> AVal\n" ++ "  | AVal.vec [" ++ xal_join(PatElems, ", ") ++ "] => aTrue\n" ++ "  | _ => AVal.nil\n")
        end
    end,
    Gpred = xal_struct_guard_pred(Sn, Srec),
    Fdefs = xal_struct_acc_fns(Sn, Gpred, Fields, Ftypes, AllowBig, TenvS, 1, nil),
    case al_truthy(xal_t21a_nt_srec_p(Srec)) of
        true -> (Sdef ++ xal_t21a_emit_nt_aval(Srec, Smap, Dmap));
        false -> (Sdef ++ MkDef ++ PDef ++ Fdefs ++ "\n")
    end.

%% Formats an ADT variant's fields as Lean `(field : Type)` ctor params, renaming a binder that spells a type
%% parameter (it would capture it in the result type, e.g. `(Err (err err))`; fields are positional).
% -spec xal_data_ctor_params(xal_symlist(), list(any()), any(), any(), any(), xal_strlist()) -> xal_strlist().
xal_data_ctor_params(Fields, Ftypes, Tpset, Smap, Dmap, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn0 = xal_lean_ident(al_car(Fields)),
            Fn = case al_truthy(xal_tparam_ident_clash_p(Fn0, Tpset)) of
                true -> ("__xal_f_" ++ Fn0);
                false -> Fn0
            end,
            Ft = al_list_head_or(Ftypes, nil),
            Lt = xal_type_to_lean_inner(Ft, Tpset, Smap, Dmap, true),
            Seg = ("(" ++ Fn ++ " : " ++ Lt ++ ")"),
            xal_data_ctor_params(
                al_cdr(Fields),
                case (is_list(Ftypes) andalso Ftypes =/= []) of
                    true -> al_cdr(Ftypes);
                    false -> nil
                end,
                Tpset,
                Smap,
                Dmap,
                al_cons(Seg, Acc)
            )
    end.

%% Does a Lean identifier coincide with the Lean name of one of a declaration's type parameters?
xal_tparam_ident_clash_p(Ident, Tps) ->
    case (not (is_list(Tps) andalso Tps =/= [])) of
        true -> nil;
        false -> case (Ident =:= xal_lean_ident(al_car(Tps))) of
            true -> true;
            false -> xal_tparam_ident_clash_p(Ident, al_cdr(Tps))
        end
    end.

%% Emits all `| Ctor ... : TypeName` constructor lines of a Lean `inductive` ADT declaration.
xal_data_variant_lines(TretStr, Vs, Tpset, Smap, Dmap, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            V = al_car(Vs),
            Vn = xal_lean_variant_ident(al_at(V, 0)),
            Fields = al_at(V, 1),
            Ftypes = al_at(V, 2),
            Pstrs = xal_data_ctor_params(Fields, Ftypes, Tpset, Smap, Dmap, nil),
            Line = case (Pstrs =:= nil orelse Pstrs =:= []) of
                true -> ("  | " ++ Vn ++ " : " ++ TretStr ++ "\n");
                false -> ("  | " ++ Vn ++ " " ++ xal_join(Pstrs, " ") ++ " : " ++ TretStr ++ "\n")
            end,
            xal_data_variant_lines(TretStr, al_cdr(Vs), Tpset, Smap, Dmap, al_cons(Line, Acc))
    end.

%% Check all variants, sharing completed type checks across their fields.
xal_data_decidable_eq_memo(Vs, Tpset, Smap, Dmap, Depth, Memo) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> {values, true, Memo};
        false ->
            {values, Ok, Next} = xal_all_decidable_eq_memo(al_at(al_car(Vs), 2), Tpset, Smap, Dmap, Depth, Memo),
            case al_truthy(Ok) of
                true -> xal_data_decidable_eq_memo(al_cdr(Vs), Tpset, Smap, Dmap, Depth, Next);
                false -> {values, nil, Next}
            end
    end.

%% Check equality eligibility for an inductive type using a fresh memo.
xal_data_decidable_eq_p_with(Vs, Tpset, Smap, Dmap, Depth) ->
    {values, Ok, _Memo} = xal_data_decidable_eq_memo(Vs, Tpset, Smap, Dmap, Depth, #{}),
    Ok.

%% Emits a Lean `inductive` declaration (with `Repr` and optional `DecidableEq`) for an Alien `data` type.
xal_emit_data(Darec, Smap, Dmap) ->
    Tn = al_at(Darec, 0),
    TnameStr = xal_lean_type_ident(Tn),
    Vs = al_at(Darec, 1),
    Tparams = al_at(Darec, 2),
    TpBind = xal_fmt_tparam_binders_loop(Tparams, nil),
    TretStr = (TnameStr ++ xal_fmt_tparam_app_loop(Tparams, nil)),
    Der = case al_truthy(xal_data_decidable_eq_p_with(Vs, Tparams, Smap, Dmap, 16)) of
        true -> "  deriving Repr, DecidableEq\n\n";
        false -> "  deriving Repr\n\n"
    end,
    ("inductive " ++ TnameStr ++ TpBind ++ " where\n" ++ xal_data_variant_lines(TretStr, Vs, Tparams, Smap, Dmap, nil) ++ Der).

%% Emits all topologically sorted struct and data declarations in dependency order.
xal_emit_type_decls_loop(Tdecls, Smap, Dmap, Acc) ->
    case (Tdecls =:= nil orelse Tdecls =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Td = al_car(Tdecls),
            S = case al_truthy(xaln_tag_p(Td, data)) of
                true -> xal_emit_data(al_cdr(Td), Smap, Dmap);
                false -> xal_emit_struct(al_cdr(Td), Smap, Dmap)
            end,
            xal_emit_type_decls_loop(al_cdr(Tdecls), Smap, Dmap, al_cons(S, Acc))
    end.

%% Non-zero divisor tracking inside vt (integer keys 0=nz-int, 1=nz-fx, disjoint from symbol keys)
%% Retrieves the map of symbols proven nonzero (either unbounded int or mod-2^61 fixnum) from the value-typing env.
% -spec xal_vt_get_nz_map(#{any() => any()}, boolean()) -> #{any() => any()}.
xal_vt_get_nz_map(Vt, IsFx) ->
    al_map_get_or(Vt, case al_truthy(IsFx) of
    true -> 1;
    false -> 0
end, #{}).

%% Tests whether a variable symbol is statically known to be nonzero in the current branch.
% -spec xal_vt_is_nz_p(#{any() => any()}, any(), boolean()) -> boolean().
xal_vt_is_nz_p(Vt, Sym, IsFx) ->
    (is_atom(Sym) andalso maps:is_key(Sym, xal_vt_get_nz_map(Vt, IsFx))).

%% Records that a variable symbol is proven nonzero under the current branch condition.
% -spec xal_vt_mark_nz(#{any() => any()}, any(), boolean()) -> #{any() => any()}.
xal_vt_mark_nz(Vt, Sym, IsFx) ->
    K = case al_truthy(IsFx) of
        true -> 1;
        false -> 0
    end,
    al_put(Vt, K, al_put(xal_vt_get_nz_map(Vt, IsFx), Sym, true)).

%% Retrieves the map of variables proven to lie inside the 61-bit signed fixnum range from `vt`.
% -spec xal_vt_get_fix_map(#{any() => any()}) -> #{any() => any()}.
xal_vt_get_fix_map(Vt) ->
    al_map_get_or(Vt, 2, #{}).

%% Tests whether a variable is statically known to be a valid 61-bit fixnum.
% -spec xal_vt_is_fix_p(#{any() => any()}, any()) -> boolean().
xal_vt_is_fix_p(Vt, Sym) ->
    (is_atom(Sym) andalso maps:is_key(Sym, xal_vt_get_fix_map(Vt))).

%% Records that a variable is proven to be within the 61-bit signed fixnum range.
% -spec xal_vt_mark_fix(#{any() => any()}, any()) -> #{any() => any()}.
xal_vt_mark_fix(Vt, Sym) ->
    al_put(Vt, 2, al_put(xal_vt_get_fix_map(Vt), Sym, true)).

%% Records that a variable's declared type is the exact arbitrary-precision `int`, which carries NO fix61
%% range: such a variable may hold a bigint at runtime, so no wrap/trap assumption is available for it.
% -spec xal_vt_mark_exact_int(#{any() => any()}, any()) -> #{any() => any()}.
xal_vt_mark_exact_int(Vt, Sym) ->
    al_put(Vt, 16, al_put(al_map_get_or(Vt, 16, #{}), Sym, true)).

%% Tests whether a variable was declared with the exact arbitrary-precision `int` type.
% -spec xal_vt_is_exact_int_p(#{any() => any()}, any()) -> boolean().
xal_vt_is_exact_int_p(Vt, Sym) ->
    (is_atom(Sym) andalso maps:is_key(Sym, al_map_get_or(Vt, 16, #{}))).

%% Vector bounds & integer interval tracking inside vt (integer keys:
%% 3=nonneg, 4=cap-ok(i64vec), 5=lt-vlen/lt-sym alist, 6=vlen-min map,
%% 7=vlen-alias alist, 9=int-bounds map, 10=le-vlen/le-sym alist,
%% 11=vlen-exact map, 12=eq-vlen-pairs alist, 13=vlen-sym map, 14=fn ret-vlens map,
%% 15=i64-returning typed fns map)
%% Maximum safe element count (2^25) accepted for `i64-vec-make` without risking runtime allocation traps.
xal_i64vec_max_len() ->
    33554432.

%% Maximum safe element count accepted for `i32-vec-make` in typed vector bounds tracking.
xal_i32vec_max_len() ->
    134217724.

%% Maximum safe element count accepted for `f32-vec-make` in typed vector bounds tracking.
xal_f32vec_max_len() ->
    134217724.

%% Maximum safe element count (2^28) accepted for `u8-vec-make` in typed vector bounds tracking.
xal_u8vec_max_len() ->
    268435456.

%% Lowest packed i64 lane, used to bound writes and reads in the extractor.
xal_i64_min_val() ->
    -9223372036854775808.

%% Highest packed i64 lane, used to bound writes and reads in the extractor.
xal_i64_max_val() ->
    9223372036854775807.

%% Minimum signed 32-bit integer value (-2^31) used by i32 interval and wrapping checks.
xal_i32_min_val() ->
    (0 - 2147483648).

%% Maximum signed 32-bit integer value (2^31 - 1) used by i32 interval and wrapping checks.
xal_i32_max_val() ->
    2147483647.

%% Fetches a keyed sub-map from the `vt` refinement environment, defaulting to an empty map.
% -spec xal_vt_get_map_k(#{any() => any()}, integer()) -> #{any() => any()}.
xal_vt_get_map_k(Vt, K) ->
    al_map_get_or(Vt, K, #{}).

%% Fetches a keyed association list (e.g. `<`/`<=` length relations) from the `vt` refinement environment.
xal_vt_get_list_k(Vt, K) ->
    maps:get(K, Vt, nil).

%% Tests whether a variable is statically known to be non-negative in `vt`.
xal_vt_is_nonneg_p(Vt, Sym) ->
    (is_atom(Sym) andalso maps:is_key(Sym, xal_vt_get_map_k(Vt, 3))).

%% Records a non-negativity fact for a variable in `vt`.
xal_vt_mark_nonneg(Vt, Sym) ->
    al_put(Vt, 3, al_put(xal_vt_get_map_k(Vt, 3), Sym, true)).

%% Tests whether a variable is known to be within the safe `i64-vec` capacity cap.
xal_vt_is_cap_ok_p(Vt, Sym) ->
    (is_atom(Sym) andalso maps:is_key(Sym, xal_vt_get_map_k(Vt, 4))).

%% Marks a variable as bounded below the `i64-vec` allocation limit.
xal_vt_mark_cap_ok(Vt, Sym) ->
    al_put(Vt, 4, al_put(xal_vt_get_map_k(Vt, 4), Sym, true)).

%% Checks whether an `(a . b)` symbol pair appears in a relational fact list.
xal_alist_has_pair_p(Xs, A, B) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            P = al_car(Xs),
            case (al_truthy(xaln_tag_p(P, A)) andalso (al_cdr(P) =:= B)) of
                true -> true;
                false -> xal_alist_has_pair_p(al_cdr(Xs), A, B)
            end
    end.

%% Drops every relational pair mentioning a shadowed symbol from a `vt` association list.
xal_alist_drop_sym(Xs, Sym, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Xs),
            case (al_truthy(xaln_tag_p(P, Sym)) orelse (al_cdr(P) =:= Sym)) of
                true -> xal_alist_drop_sym(al_cdr(Xs), Sym, Acc);
                false -> xal_alist_drop_sym(al_cdr(Xs), Sym, al_cons(P, Acc))
            end
    end.

%% Looks up the target symbol associated with a key in a `vt` association list (e.g. vector length aliases).
xal_alist_get_sym(Xs, Sym) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(xaln_tag_p(al_car(Xs), Sym)) of
            true -> al_cdr(al_car(Xs));
            false -> xal_alist_get_sym(al_cdr(Xs), Sym)
        end
    end.

%% Records the strict inequality `isym < len(vsym)` (or `isym < sym`) in `vt` for vector bounds proofs.
xal_vt_mark_lt_vlen(Vt, Isym, Vsym) ->
    Xs = xal_vt_get_list_k(Vt, 5),
    case al_truthy(xal_alist_has_pair_p(Xs, Isym, Vsym)) of
        true -> Vt;
        false -> al_put(Vt, 5, al_cons(al_cons(Isym, Vsym), Xs))
    end.

%% Queries whether `isym` is statically known to be strictly less than `vsym`'s length.
xal_vt_is_lt_vlen_p(Vt, Isym, Vsym) ->
    case is_atom(Isym) of
        true ->
            case is_atom(Vsym) of
                true ->
                    xal_alist_has_pair_p(xal_vt_get_list_k(Vt, 5), Isym, Vsym);
                false -> nil
            end;
        false -> nil
    end.

%% Records the non-strict inequality `isym <= len(vsym)` (or `isym <= sym`) in `vt`.
xal_vt_mark_le_vlen(Vt, Isym, Vsym) ->
    Xs = xal_vt_get_list_k(Vt, 10),
    case al_truthy(xal_alist_has_pair_p(Xs, Isym, Vsym)) of
        true -> Vt;
        false -> al_put(Vt, 10, al_cons(al_cons(Isym, Vsym), Xs))
    end.

%% Queries whether `isym` is known to be `<=` (or `<`) `vsym`'s length.
xal_vt_is_le_vlen_p(Vt, Isym, Vsym) ->
    case is_atom(Isym) of
        true ->
            case is_atom(Vsym) of
                true ->
                    case xal_alist_has_pair_p(xal_vt_get_list_k(Vt, 10), Isym, Vsym) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xal_alist_has_pair_p(xal_vt_get_list_k(Vt, 5), Isym, Vsym)
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Returns the statically known minimum length of a vector symbol, defaulting to 0.
xal_vt_get_vlen_min(Vt, Vsym) ->
    case (not is_atom(Vsym)) of
        true -> 0;
        false ->
            V = maps:get(Vsym, xal_vt_get_map_k(Vt, 6), nil),
            case (V =:= nil orelse V =:= []) of
                true -> 0;
                false -> V
            end
    end.

%% Tightens the known minimum length of a vector symbol monotonically in `vt`.
xal_vt_mark_vlen_min(Vt, Vsym, K) ->
    M = xal_vt_get_map_k(Vt, 6),
    Cur = maps:get(Vsym, M, nil),
    Best = case ((not (Cur =:= nil orelse Cur =:= [])) andalso (Cur >= K)) of
        true -> Cur;
        false -> K
    end,
    al_put(Vt, 6, al_put(M, Vsym, Best)).

%% Returns the statically known exact length of a vector symbol, or nil if unknown.
xal_vt_get_vlen_exact(Vt, Vsym) ->
    case (not is_atom(Vsym)) of
        true -> nil;
        false -> maps:get(Vsym, xal_vt_get_map_k(Vt, 11), nil)
    end.

%% Records an exact known length for a vector symbol and updates its minimum-length bound.
xal_vt_mark_vlen_exact(Vt, Vsym, K) ->
    Vt1 = xal_vt_mark_vlen_min(Vt, Vsym, K),
    al_put(Vt1, 11, al_put(xal_vt_get_map_k(Vt1, 11), Vsym, K)).

%% Records that a bound vector symbol shares the same length as an existing base vector symbol.
xal_vt_mark_vlen_alias(Vt, Asym, Tsym) ->
    Xs = xal_vt_get_list_k(Vt, 7),
    al_put(Vt, 7, al_cons(al_cons(Asym, Tsym), Xs)).

%% Records that two vector symbols have equal length and propagates any known exact length between them.
xal_vt_mark_eq_vlen(Vt, A, B) ->
    case ((not is_atom(A)) orelse (not is_atom(B)) orelse (A =:= B)) of
        true -> Vt;
        false ->
            Xs = xal_vt_get_list_k(Vt, 12),
            Vt1 = case (al_truthy(xal_alist_has_pair_p(Xs, A, B)) orelse al_truthy(xal_alist_has_pair_p(Xs, B, A))) of
                true -> Vt;
                false -> al_put(Vt, 12, al_cons(al_cons(A, B), Xs))
            end,
            Ea = xal_vt_get_vlen_exact(Vt1, A),
            Eb = xal_vt_get_vlen_exact(Vt1, B),
            case (not (Ea =:= nil orelse Ea =:= [])) of
                true -> xal_vt_mark_vlen_exact(Vt1, B, Ea);
                false -> case (not (Eb =:= nil orelse Eb =:= [])) of
                    true -> xal_vt_mark_vlen_exact(Vt1, A, Eb);
                    false -> Vt1
                end
            end
    end.

%% Returns the integer variable symbol known to equal a vector's length, if any.
xal_vt_get_vlen_sym(Vt, Vsym) ->
    case (not is_atom(Vsym)) of
        true -> nil;
        false -> maps:get(Vsym, xal_vt_get_map_k(Vt, 13), nil)
    end.

%% Links a vector with every other vector bound to the same symbolic length variable via `eq-vlen`.
xal_vt_link_vlen_sym_loop(Keys, M, Vsym, Lsym, Vt) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Vt;
        false ->
            K = al_car(Keys),
            Vt1 = case ((not (K =:= Vsym)) andalso (maps:get(K, M, nil) =:= Lsym)) of
                true -> xal_vt_mark_eq_vlen(Vt, Vsym, K);
                false -> Vt
            end,
            xal_vt_link_vlen_sym_loop(al_cdr(Keys), M, Vsym, Lsym, Vt1)
    end.

%% Associates a vector with its symbolic length variable and equates it with peer vectors sharing that variable.
xal_vt_mark_vlen_sym(Vt, Vsym, Lsym) ->
    case ((not is_atom(Vsym)) orelse (not is_atom(Lsym))) of
        true -> Vt;
        false ->
            M = xal_vt_get_map_k(Vt, 13),
            M1 = al_put(M, Vsym, Lsym),
            Vt1 = al_put(Vt, 13, M1),
            xal_vt_link_vlen_sym_loop(maps:keys(M1), M1, Vsym, Lsym, Vt1)
    end.

%% Returns the `(lo . hi)` integer interval for a symbol, incorporating nonneg and capacity flags.
xal_vt_get_ibound(Vt, Sym) ->
    case (not is_atom(Sym)) of
        true -> [nil];
        false ->
            B = maps:get(Sym, xal_vt_get_map_k(Vt, 9), nil),
            Lo0 = case (B =:= nil orelse B =:= []) of
                true -> nil;
                false -> al_car(B)
            end,
            Hi0 = case (B =:= nil orelse B =:= []) of
                true -> nil;
                false -> al_cdr(B)
            end,
            Lo1 = case ((Lo0 =:= nil orelse Lo0 =:= []) andalso al_truthy(xal_vt_is_nonneg_p(Vt, Sym))) of
                true -> 0;
                false -> Lo0
            end,
            Hi1 = case ((Hi0 =:= nil orelse Hi0 =:= []) andalso al_truthy(xal_vt_is_cap_ok_p(Vt, Sym))) of
                true -> xal_i64vec_max_len();
                false -> Hi0
            end,
            al_cons(Lo1, Hi1)
    end.

%% Intersects a symbol's integer interval with `[nlo, nhi]` and updates derived nonneg and capacity flags.
xal_vt_refine_ibound(Vt, Sym, Nlo, Nhi) ->
    case (not is_atom(Sym)) of
        true -> Vt;
        false ->
            Cur = xal_vt_get_ibound(Vt, Sym),
            Clo = al_car(Cur),
            Chi = al_cdr(Cur),
            Lo = case (Nlo =:= nil orelse Nlo =:= []) of
                true -> Clo;
                false -> case (Clo =:= nil orelse Clo =:= []) of
                    true -> Nlo;
                    false -> case (Clo >= Nlo) of
                        true -> Clo;
                        false -> Nlo
                    end
                end
            end,
            Hi = case (Nhi =:= nil orelse Nhi =:= []) of
                true -> Chi;
                false -> case (Chi =:= nil orelse Chi =:= []) of
                    true -> Nhi;
                    false -> case (Chi =< Nhi) of
                        true -> Chi;
                        false -> Nhi
                    end
                end
            end,
            Vt1 = al_put(Vt, 9, al_put(xal_vt_get_map_k(Vt, 9), Sym, al_cons(Lo, Hi))),
            Vt2 = case ((not (Lo =:= nil orelse Lo =:= [])) andalso (Lo >= 0)) of
                true -> xal_vt_mark_nonneg(Vt1, Sym);
                false -> Vt1
            end,
            case ((not (Hi =:= nil orelse Hi =:= [])) andalso (Hi =< xal_i64vec_max_len())) of
                true -> xal_vt_mark_cap_ok(Vt2, Sym);
                false -> Vt2
            end
    end.

%% Removes any `vlen-sym` entry whose vector key or length-variable value is shadowed by a new binding.
xal_map_drop_vlen_sym_val(Keys, M, Sym, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            K = al_car(Keys),
            V = maps:get(K, M, nil),
            case ((K =:= Sym) orelse (V =:= Sym)) of
                true -> xal_map_drop_vlen_sym_val(al_cdr(Keys), M, Sym, Acc);
                false -> xal_map_drop_vlen_sym_val(al_cdr(Keys), M, Sym, al_put(Acc, K, V))
            end
    end.

%% Invalidates all refinement facts (nonzero, fixnum, bounds, length aliases) mentioning a newly shadowed variable.
xal_vt_clear_nz(Vt, Sym) ->
    M0 = xal_vt_get_nz_map(Vt, nil),
    M1 = xal_vt_get_nz_map(Vt, true),
    M2 = xal_vt_get_fix_map(Vt),
    M3 = xal_vt_get_map_k(Vt, 3),
    M4 = xal_vt_get_map_k(Vt, 4),
    L5 = xal_vt_get_list_k(Vt, 5),
    M6 = xal_vt_get_map_k(Vt, 6),
    L7 = xal_vt_get_list_k(Vt, 7),
    M9 = xal_vt_get_map_k(Vt, 9),
    L10 = xal_vt_get_list_k(Vt, 10),
    M11 = xal_vt_get_map_k(Vt, 11),
    L12 = xal_vt_get_list_k(Vt, 12),
    M13 = xal_vt_get_map_k(Vt, 13),
    Vt1 = case maps:is_key(Sym, M0) of
        true -> al_put(Vt, 0, maps:remove(Sym, M0));
        false -> Vt
    end,
    Vt2 = case maps:is_key(Sym, M1) of
        true -> al_put(Vt1, 1, maps:remove(Sym, M1));
        false -> Vt1
    end,
    Vt3 = case maps:is_key(Sym, M2) of
        true -> al_put(Vt2, 2, maps:remove(Sym, M2));
        false -> Vt2
    end,
    Vt4 = case maps:is_key(Sym, M3) of
        true -> al_put(Vt3, 3, maps:remove(Sym, M3));
        false -> Vt3
    end,
    Vt5 = case maps:is_key(Sym, M4) of
        true -> al_put(Vt4, 4, maps:remove(Sym, M4));
        false -> Vt4
    end,
    Vt6 = case (L5 =:= nil orelse L5 =:= []) of
        true -> Vt5;
        false -> al_put(Vt5, 5, xal_alist_drop_sym(L5, Sym, nil))
    end,
    Vt7 = case maps:is_key(Sym, M6) of
        true -> al_put(Vt6, 6, maps:remove(Sym, M6));
        false -> Vt6
    end,
    Vt8 = case (L7 =:= nil orelse L7 =:= []) of
        true -> Vt7;
        false -> al_put(Vt7, 7, xal_alist_drop_sym(L7, Sym, nil))
    end,
    Vt9 = case maps:is_key(Sym, M9) of
        true -> al_put(Vt8, 9, maps:remove(Sym, M9));
        false -> Vt8
    end,
    Vt10 = case (L10 =:= nil orelse L10 =:= []) of
        true -> Vt9;
        false -> al_put(Vt9, 10, xal_alist_drop_sym(L10, Sym, nil))
    end,
    Vt11 = case maps:is_key(Sym, M11) of
        true -> al_put(Vt10, 11, maps:remove(Sym, M11));
        false -> Vt10
    end,
    Vt12 = case (L12 =:= nil orelse L12 =:= []) of
        true -> Vt11;
        false -> al_put(Vt11, 12, xal_alist_drop_sym(L12, Sym, nil))
    end,
    Vt13 = case al_null(maps:keys(M13)) of
        true -> Vt12;
        false -> al_put(Vt12, 13, xal_map_drop_vlen_sym_val(maps:keys(M13), M13, Sym, #{}))
    end,
    Vt14 = xal_t18_vt_clear(Vt13, Sym),
    case maps:is_key(Sym, Vt14) of
        true -> maps:remove(Sym, Vt14);
        false -> Vt14
    end.

%% Clears refinement facts for a list of newly bound symbols to keep lexical shadowing sound.
xal_vt_clear_syms(Vt, Syms) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Vt;
        false -> xal_vt_clear_syms(xal_vt_clear_nz(Vt, al_car(Syms)), al_cdr(Syms))
    end.

%% Binds a variable to a type kind in `vt` after clearing stale refinement facts for that symbol.
xal_vt_put_var(Vt, Sym, Kind) ->
    al_put(xal_vt_clear_nz(Vt, Sym), Sym, Kind).

%% Returns the maximum runtime element capacity associated with a typed vector length primitive.
xal_vec_len_op_max(Hd) ->
    case (Hd =:= 'i64-vec-len') of
        true -> xal_i64vec_max_len();
        false -> case ((Hd =:= 'i32-vec-len') orelse (Hd =:= 'f32-vec-len')) of
            true -> xal_i32vec_max_len();
            false -> case (Hd =:= 'u8-vec-len') of
                true -> xal_u8vec_max_len();
                false -> nil
            end
        end
    end.

%% Traces length-preserving vector updates (`*-vec-set`, `*-vec-add`, `f32-vec-scale`) back to their base vector symbol.
xal_vec_base_sym(Vexpr, Vt) ->
    case is_atom(Vexpr) of
        true -> Al = xal_alist_get_sym(xal_vt_get_list_k(Vt, 7), Vexpr),
        case (Al =:= nil orelse Al =:= []) of
            true -> Vexpr;
            false -> Al
        end;
        false -> case ((is_list(Vexpr) andalso Vexpr =/= []) andalso al_truthy(xal_proper_list_p(Vexpr))) of
            true -> Hd = al_car(Vexpr),
            Alen = xal_proper_list_len(Vexpr),
            case ((((Hd =:= 'i64-vec-set') orelse
                        (Hd =:= 'i32-vec-set') orelse
                        (Hd =:= 'u8-vec-set') orelse
                        (Hd =:= 'f32-vec-set')) andalso
                    (Alen =:= 4)) orelse
                ((Hd =:= 'vec-set') andalso
                    (Alen =:= 4) andalso
                    al_truthy(begin
                        B = xal_vec_base_sym(al_nth(1, Vexpr), Vt),
                        ((not (B =:= nil orelse B =:= [])) andalso
                            al_pairp(al_map_get_or(Vt, B, nil)) andalso
                            (al_car(al_map_get_or(Vt, B, nil)) =:= rvec))
                    end)) orelse
                (((Hd =:= 'i32-vec-add') orelse (Hd =:= 'f32-vec-add') orelse (Hd =:= 'f32-vec-scale')) andalso
                    (Alen =:= 3))) of
                true -> xal_vec_base_sym(al_nth(1, Vexpr), Vt);
                false -> nil
            end;
            false -> nil
        end
    end.

%% Alias delegating base-vector symbol resolution to `xal-vec-base-sym`.
xal_i64vec_base_sym(Vexpr, Vt) ->
    xal_vec_base_sym(Vexpr, Vt).

%% Extracts the underlying vector symbol from a `(len v)` or `(*-vec-len v)` expression.
xal_vec_len_expr_sym(Expr, Vt) ->
    case ((is_list(Expr) andalso Expr =/= []) andalso
        al_truthy(xal_proper_list_p(Expr)) andalso
        (xal_proper_list_len(Expr) =:= 2) andalso
        (al_truthy(xaln_tag_p(Expr, 'i64-vec-len')) orelse
            al_truthy(xaln_tag_p(Expr, 'i32-vec-len')) orelse
            al_truthy(xaln_tag_p(Expr, 'u8-vec-len')) orelse
            al_truthy(xaln_tag_p(Expr, 'f32-vec-len')) orelse
            al_truthy(xaln_tag_p(Expr, 'vec-len')) orelse
            al_truthy(xaln_tag_p(Expr, len)))) of
        true -> xal_vec_base_sym(al_nth(1, Expr), Vt);
        false -> nil
    end.

%% Alias delegating length-expression vector symbol extraction to `xal-vec-len-expr-sym`.
xal_i64vec_len_expr_sym(Expr, Vt) ->
    xal_vec_len_expr_sym(Expr, Vt).

%% Extracts an integer constant value from a numeric literal or unary `(- n)` literal.
xal_const_int_val(E) ->
    case is_number(E) of
        true -> E;
        false -> case ((is_list(E) andalso E =/= []) andalso
            al_truthy(xaln_tag_p(E, '-')) andalso
            al_pairp(al_cdr(E)) andalso
            al_null(al_cdr(al_cdr(E))) andalso
            is_number(al_car(al_cdr(E)))) of
            true -> (0 - al_car(al_cdr(E)));
            false -> nil
        end
    end.

%% Ensures a constant used in fixnum comparison refinement lies within the 61-bit signed fixnum range.
xal_safe_const_for_cmp(C, IsFx) ->
    case is_number(C) of
        true ->
            case al_truthy(IsFx) of
                true ->
                    Half = xal_fx_half_const(),
                    ((C >= (0 - Half)) andalso (C < Half));
                false -> true
            end;
        false -> nil
    end.

%% Checks whether a non-nil interval endpoint can soundly refine a fixnum or unbounded integer comparison.
xal_safe_bound_for_cmp(C, IsFx) ->
    case (C =:= nil orelse C =:= []) of
        true -> nil;
        false -> case al_truthy(IsFx) of
            true -> xal_safe_const_for_cmp(C, true);
            false -> true
        end
    end.

%% Performs lightweight interval analysis over integer arithmetic, typed vector reads, lengths, and `if` branches.
xal_expr_ibound(Expr, Vt) ->
    case is_number(Expr) of
        true -> al_cons(Expr, Expr);
        false -> case is_atom(Expr) of
            true -> xal_vt_get_ibound(Vt, Expr);
            false -> case ((is_list(Expr) andalso Expr =/= []) andalso
                al_truthy(xal_proper_list_p(Expr)) andalso
                is_atom(al_car(Expr))) of
                true -> Hd = al_car(Expr),
                Alen = xal_proper_list_len(Expr),
                case ((Hd =:= '-') andalso (Alen =:= 2)) of
                    true -> B = xal_expr_ibound(al_nth(1, Expr), Vt),
                    al_cons(case al_null(al_cdr(B)) of
    true -> nil;
    false -> (0 - al_cdr(B))
end, case al_null(al_car(B)) of
    true -> nil;
    false -> (0 - al_car(B))
end);
                    false -> case ((Hd =:= '+') andalso (Alen =:= 3)) of
                        true -> Ba = xal_expr_ibound(al_nth(1, Expr), Vt),
                        Bb = xal_expr_ibound(al_nth(2, Expr), Vt),
                        al_cons(case (al_null(al_car(Ba)) orelse al_null(al_car(Bb))) of
    true -> nil;
    false -> (al_car(Ba) + al_car(Bb))
end, case (al_null(al_cdr(Ba)) orelse al_null(al_cdr(Bb))) of
    true -> nil;
    false -> (al_cdr(Ba) + al_cdr(Bb))
end);
                        false -> case ((Hd =:= '-') andalso (Alen =:= 3)) of
                            true -> Ba_1 = xal_expr_ibound(al_nth(1, Expr), Vt),
                            Bb_1 = xal_expr_ibound(al_nth(2, Expr), Vt),
                            al_cons(case (al_null(al_car(Ba_1)) orelse al_null(al_cdr(Bb_1))) of
    true -> nil;
    false -> (al_car(Ba_1) - al_cdr(Bb_1))
end, case (al_null(al_cdr(Ba_1)) orelse al_null(al_car(Bb_1))) of
    true -> nil;
    false -> (al_cdr(Ba_1) - al_car(Bb_1))
end);
                            false -> case ((Hd =:= 'u8-vec-ref') andalso (Alen =:= 3)) of
                                true -> al_cons(0, 255);
                                false -> case ((Hd =:= 'i64-vec-ref') andalso (Alen =:= 3)) of
                                    true -> al_cons(xal_i64_min_val(), xal_i64_max_val());
                                    false -> case ((Hd =:= 'i32-vec-ref') andalso (Alen =:= 3)) of
                                        true -> al_cons(xal_i32_min_val(), xal_i32_max_val());
                                        false -> Lmax = case (Alen =:= 2) of
                                            true -> xal_vec_len_op_max(Hd);
                                            false -> nil
                                        end,
                                        case (not (Lmax =:= nil orelse Lmax =:= [])) of
                                            true -> R = xal_vec_known_len_range(al_nth(1, Expr), Vt),
                                            case (not al_null(al_cdr(R))) of
                                                true -> al_cons(al_cdr(R), al_cdr(R));
                                                false -> al_cons(al_car(R), Lmax)
                                            end;
                                            false -> case (((Hd =:= len) orelse (Hd =:= length) orelse (Hd =:= 'string-length')) andalso (Alen =:= 2)) of
                                                true -> [0];
                                                false -> case ((Hd =:= 'if') andalso (Alen =:= 4)) of
                                                    true -> Bt = xal_expr_ibound(al_nth(2, Expr), xal_vt_add_nz_from_pred(al_nth(1, Expr), Vt)),
                                                    Bf = xal_expr_ibound(al_nth(3, Expr), xal_vt_add_nz_from_pred(['not', al_nth(1, Expr)], Vt)),
                                                    Lo = case (al_null(al_car(Bt)) orelse al_null(al_car(Bf))) of
                                                        true -> nil;
                                                        false -> case (al_car(Bt) =< al_car(Bf)) of
                                                            true -> al_car(Bt);
                                                            false -> al_car(Bf)
                                                        end
                                                    end,
                                                    Hi = case (al_null(al_cdr(Bt)) orelse al_null(al_cdr(Bf))) of
                                                        true -> nil;
                                                        false -> case (al_cdr(Bt) >= al_cdr(Bf)) of
                                                            true -> al_cdr(Bt);
                                                            false -> al_cdr(Bf)
                                                        end
                                                    end,
                                                    al_cons(Lo, Hi);
                                                    false -> [nil]
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> [nil]
            end
        end
    end.

%% Returns the maximum safe allocation length for a typed `*-vec-make` constructor.
xal_vec_make_max(Hd) ->
    case (Hd =:= 'i64-vec-make') of
        true -> xal_i64vec_max_len();
        false -> case ((Hd =:= 'i32-vec-make') orelse (Hd =:= 'f32-vec-make')) of
            true -> xal_i32vec_max_len();
            false -> case (Hd =:= 'u8-vec-make') of
                true -> xal_u8vec_max_len();
                false -> nil
            end
        end
    end.

%% Extracts compile-time element expressions from a quoted list or `(list ...)` literal for `*-vec-from-list` checks.
xal_literal_list_elems(Expr) ->
    case (Expr =:= nil orelse Expr =:= []) of
        true -> [true];
        false -> case ((is_list(Expr) andalso Expr =/= []) andalso al_truthy(xal_proper_list_p(Expr))) of
            true -> Hd = al_car(Expr),
            case ((Hd =:= quote) andalso al_pairp(al_cdr(Expr)) andalso al_null(al_cdr(al_cdr(Expr)))) of
                true -> Q = al_car(al_cdr(Expr)),
                case ((Q =:= nil orelse Q =:= []) orelse
                    ((is_list(Q) andalso Q =/= []) andalso al_truthy(xal_proper_list_p(Q)))) of
                    true -> al_cons(true, Q);
                    false -> [nil]
                end;
                false -> case (Hd =:= list) of
                    true -> al_cons(true, al_cdr(Expr));
                    false -> [nil]
                end
            end;
            false -> [nil]
        end
    end.

%% Returns the maximum safe length accepted for a typed `*-vec-from-list` constructor.
xal_vec_from_list_max(Hd) ->
    case (Hd =:= 'i64-vec-from-list') of
        true -> xal_i64vec_max_len();
        false -> case ((Hd =:= 'i32-vec-from-list') orelse (Hd =:= 'f32-vec-from-list')) of
            true -> xal_i32vec_max_len();
            false -> case (Hd =:= 'u8-vec-from-list') of
                true -> xal_u8vec_max_len();
                false -> nil
            end
        end
    end.

%% Computes `(min-len . exact-len)` for a typed vector expression across constructors, aliases, and length-preserving ops.
xal_vec_known_len_range(Vexpr, Vt) ->
    case is_atom(Vexpr) of
        true -> Al0 = xal_alist_get_sym(xal_vt_get_list_k(Vt, 7), Vexpr),
        Al = case (Al0 =:= nil orelse Al0 =:= []) of
            true -> Vexpr;
            false -> Al0
        end,
        D = xal_vt_get_vlen_min(Vt, Vexpr),
        A = xal_vt_get_vlen_min(Vt, Al),
        Ml = case (D >= A) of
            true -> D;
            false -> A
        end,
        Ed = xal_vt_get_vlen_exact(Vt, Vexpr),
        Ea = xal_vt_get_vlen_exact(Vt, Al),
        Ex = case (not (Ed =:= nil orelse Ed =:= [])) of
            true -> Ed;
            false -> Ea
        end,
        Ml2 = case ((not (Ex =:= nil orelse Ex =:= [])) andalso (Ex > Ml)) of
            true -> Ex;
            false -> Ml
        end,
        al_cons(Ml2, Ex);
        false -> case ((is_list(Vexpr) andalso Vexpr =/= []) andalso al_truthy(xal_proper_list_p(Vexpr))) of
            true -> Hd = al_car(Vexpr),
            Alen = xal_proper_list_len(Vexpr),
            Mmax = case (Alen =:= 3) of
                true -> xal_vec_make_max(Hd);
                false -> nil
            end,
            case (not (Mmax =:= nil orelse Mmax =:= [])) of
                true ->
                    Nb = xal_expr_ibound(al_nth(1, Vexpr), Vt),
                    Lo = al_car(Nb),
                    Hi = al_cdr(Nb),
                    case ((not (Lo =:= nil orelse Lo =:= [])) andalso
                        (Lo >= 0) andalso
                        (not (Hi =:= nil orelse Hi =:= [])) andalso
                        (Hi =< Mmax)) of
                        true ->
                            al_cons(Lo, case (Lo == Hi) of
    true -> Lo;
    false -> nil
end);
                        false -> [0]
                    end;
                false ->
                    Flmax = case (Alen =:= 2) of
                        true -> xal_vec_from_list_max(Hd);
                        false -> nil
                    end,
                    case (not (Flmax =:= nil orelse Flmax =:= [])) of
                        true -> Lr = xal_literal_list_elems(al_nth(1, Vexpr)),
                        case al_truthy(al_car(Lr)) of
                            true ->
                                K = xal_proper_list_len(al_cdr(Lr)),
                                case ((K >= 0) andalso (K =< Flmax)) of
                                    true -> al_cons(K, K);
                                    false -> [0]
                                end;
                            false -> [0]
                        end;
                        false -> case ((((Hd =:= 'i64-vec-set') orelse
                                    (Hd =:= 'i32-vec-set') orelse
                                    (Hd =:= 'u8-vec-set') orelse
                                    (Hd =:= 'f32-vec-set')) andalso
                                (Alen =:= 4)) orelse
                            ((Hd =:= 'f32-vec-scale') andalso (Alen =:= 3))) of
                            true -> xal_vec_known_len_range(al_nth(1, Vexpr), Vt);
                            false -> case (((Hd =:= 'i32-vec-add') orelse (Hd =:= 'f32-vec-add')) andalso (Alen =:= 3)) of
                                true -> Ra = xal_vec_known_len_range(al_nth(1, Vexpr), Vt),
                                Rb = xal_vec_known_len_range(al_nth(2, Vexpr), Vt),
                                Ml_1 = case (al_car(Ra) >= al_car(Rb)) of
                                    true -> al_car(Ra);
                                    false -> al_car(Rb)
                                end,
                                Ex_1 = case (not al_null(al_cdr(Ra))) of
                                    true -> al_cdr(Ra);
                                    false -> al_cdr(Rb)
                                end,
                                al_cons(Ml_1, Ex_1);
                                false -> case al_truthy(xal_t21c_vecx_op_p(Hd)) of
                                    true -> xal_t21c_vec_known_len_range(Hd, al_cdr(Vexpr), Vt);
                                    false -> case (is_atom(Hd) andalso maps:is_key(Hd, xal_vt_get_map_k(Vt, 14))) of
                                        true -> Ent = maps:get(Hd, xal_vt_get_map_k(Vt, 14), nil),
                                        FnLen = al_car(Ent),
                                        Pvlens = al_cdr(Ent),
                                        case ((not (FnLen =:= nil orelse FnLen =:= [])) andalso
                                            al_truthy(xal_call_vlens_ok_p(al_cdr(Vexpr), Pvlens, Vt, nil))) of
                                            true -> al_cons(FnLen, FnLen);
                                            false -> [0]
                                        end;
                                        false -> [0]
                                    end
                                end
                            end
                        end
                    end
            end;
            false -> [0]
        end
    end.

%% Returns the statically guaranteed minimum length of a vector expression.
xal_i64vec_known_min_len(Vexpr, Vt) ->
    al_car(xal_vec_known_len_range(Vexpr, Vt)).

%% Recovers a symbolic integer variable known to equal a vector expression's length.
xal_vec_expr_len_sym(Vexpr, Vt) ->
    Bs = xal_vec_base_sym(Vexpr, Vt),
    S1 = case is_atom(Vexpr) of
        true -> xal_vt_get_vlen_sym(Vt, Vexpr);
        false -> nil
    end,
    case (not (S1 =:= nil orelse S1 =:= [])) of
        true -> S1;
        false ->
            S2 = case (not (Bs =:= nil orelse Bs =:= [])) of
                true -> xal_vt_get_vlen_sym(Vt, Bs);
                false -> nil
            end,
            case (not (S2 =:= nil orelse S2 =:= [])) of
                true -> S2;
                false -> case ((is_list(Vexpr) andalso Vexpr =/= []) andalso al_truthy(xal_proper_list_p(Vexpr))) of
                    true -> Hd = al_car(Vexpr),
                    Alen = xal_proper_list_len(Vexpr),
                    case ((Alen =:= 3) andalso (not al_null(xal_vec_make_max(Hd))) andalso is_atom(al_nth(1, Vexpr))) of
                        true -> al_nth(1, Vexpr);
                        false -> case ((((Hd =:= 'i64-vec-set') orelse
                                    (Hd =:= 'i32-vec-set') orelse
                                    (Hd =:= 'u8-vec-set') orelse
                                    (Hd =:= 'f32-vec-set')) andalso
                                (Alen =:= 4)) orelse
                            (((Hd =:= 'i32-vec-add') orelse (Hd =:= 'f32-vec-add') orelse (Hd =:= 'f32-vec-scale')) andalso
                                (Alen =:= 3))) of
                            true -> xal_vec_expr_len_sym(al_nth(1, Vexpr), Vt);
                            false -> nil
                        end
                    end;
                    false -> nil
                end
            end
    end.

%% Runs BFS over equal-length vector pairs in `vt` to decide whether two vectors share equal length transitively.
xal_eq_vlen_reach_loop(Work, Visited, Target, Pairs) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> nil;
        false ->
            Cur = al_car(Work),
            Rem = al_cdr(Work),
            case (Cur =:= Target) of
                true -> true;
                false -> case maps:is_key(Cur, Visited) of
                    true -> xal_eq_vlen_reach_loop(Rem, Visited, Target, Pairs);
                    false -> Next = xal_eq_vlen_neighbors(Pairs, Cur, Rem),
                    xal_eq_vlen_reach_loop(Next, al_put(Visited, Cur, true), Target, Pairs)
                end
            end
    end.

%% Collects direct undirected neighbors of a vector symbol in the `eq-vlen` pair graph.
xal_eq_vlen_neighbors(Pairs, Cur, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Acc;
        false ->
            P = al_car(Pairs),
            A = al_car(P),
            B = al_cdr(P),
            Acc1 = case (A =:= Cur) of
                true -> al_cons(B, Acc);
                false -> case (B =:= Cur) of
                    true -> al_cons(A, Acc);
                    false -> Acc
                end
            end,
            xal_eq_vlen_neighbors(al_cdr(Pairs), Cur, Acc1)
    end.

%% Proves that two typed vectors have identical length (by exact size, base alias, `eq-vlen` graph, or shared len var).
xal_vec_same_len_p(Va, Vb, Vt) ->
    Ra = xal_vec_known_len_range(Va, Vt),
    Rb = xal_vec_known_len_range(Vb, Vt),
    case ((not al_null(al_cdr(Ra))) andalso (not al_null(al_cdr(Rb))) andalso (al_cdr(Ra) == al_cdr(Rb))) of
        true -> true;
        false ->
            Ba = xal_vec_base_sym(Va, Vt),
            Bb = xal_vec_base_sym(Vb, Vt),
            case ((not (Ba =:= nil orelse Ba =:= [])) andalso
                (not (Bb =:= nil orelse Bb =:= [])) andalso
                ((Ba =:= Bb) orelse al_truthy(xal_eq_vlen_reach_loop([Ba], #{}, Bb, xal_vt_get_list_k(Vt, 12))))) of
                true -> true;
                false ->
                    Sa = xal_vec_expr_len_sym(Va, Vt),
                    Sb = xal_vec_expr_len_sym(Vb, Vt),
                    ((not (Sa =:= nil orelse Sa =:= [])) andalso
                        (not (Sb =:= nil orelse Sb =:= [])) andalso
                        (Sa =:= Sb))
            end
    end.

%% Transfers vector length ranges, aliases, length symbols, and integer intervals onto a newly bound `let`/`let*` variable.
xal_vt_bind_i64vec_info_in(Vt, Sym, ValExpr, EvVt, BoundSet) ->
    Rg = xal_vec_known_len_range(ValExpr, EvVt),
    Ml = al_car(Rg),
    Ex = al_cdr(Rg),
    Bs = xal_vec_base_sym(ValExpr, EvVt),
    Lsym = xal_vec_expr_len_sym(ValExpr, EvVt),
    Vt1 = case (Ml > 0) of
        true -> xal_vt_mark_vlen_min(Vt, Sym, Ml);
        false -> Vt
    end,
    Vt2 = case (not (Ex =:= nil orelse Ex =:= [])) of
        true -> xal_vt_mark_vlen_exact(Vt1, Sym, Ex);
        false -> Vt1
    end,
    Vt3 = case ((not (Bs =:= nil orelse Bs =:= [])) andalso
        (not (Bs =:= Sym)) andalso
        ((BoundSet =:= nil orelse BoundSet =:= []) orelse (not maps:is_key(Bs, BoundSet)))) of
        true -> xal_vt_mark_vlen_alias(Vt2, Sym, Bs);
        false -> Vt2
    end,
    Vt4 = case ((not (Lsym =:= nil orelse Lsym =:= [])) andalso
        (not (Lsym =:= Sym)) andalso
        ((BoundSet =:= nil orelse BoundSet =:= []) orelse (not maps:is_key(Lsym, BoundSet)))) of
        true -> xal_vt_mark_vlen_sym(Vt3, Sym, Lsym);
        false -> Vt3
    end,
    Vt5 = case ((is_list(ValExpr) andalso ValExpr =/= []) andalso
        al_truthy(xal_proper_list_p(ValExpr)) andalso
        (xal_proper_list_len(ValExpr) =:= 2) andalso
        (not al_null(xal_vec_len_op_max(al_car(ValExpr))))) of
        true ->
            Arg1 = al_nth(1, ValExpr),
            Varg = xal_vec_base_sym(Arg1, EvVt),
            case ((not (Varg =:= nil orelse Varg =:= [])) andalso
                (not (Varg =:= Sym)) andalso
                ((BoundSet =:= nil orelse BoundSet =:= []) orelse
                    ((not maps:is_key(Varg, BoundSet)) andalso
                        (not (is_atom(Arg1) andalso maps:is_key(Arg1, BoundSet)))))) of
                true -> xal_vt_mark_vlen_sym(Vt4, Varg, Sym);
                false -> Vt4
            end;
        false -> Vt4
    end,
    Ib = xal_expr_ibound(ValExpr, EvVt),
    case ((Bs =:= nil orelse Bs =:= []) andalso
        ((not al_null(al_car(Ib))) orelse (not al_null(al_cdr(Ib))))) of
        true -> xal_vt_refine_ibound(Vt5, Sym, al_car(Ib), al_cdr(Ib));
        false -> Vt5
    end.

%% Convenience wrapper propagating vector/interval facts for a single sequential binding.
xal_vt_bind_i64vec_info(Vt, Sym, ValExpr, EvVt) ->
    xal_vt_bind_i64vec_info_in(Vt, Sym, ValExpr, EvVt, nil).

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

