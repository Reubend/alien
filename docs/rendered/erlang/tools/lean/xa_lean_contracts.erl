% [Alien pure view (erlang) | 138 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xal_type_avalfree_p_with/5, xal_all_avalfree_p_with/5, xal_data_avalfree_p_with/5, xal_kind_list_avalfree_p/3, xal_kind_avalfree_p/3, xal_comparison_kind_p/3, xal_contract_cmp_prop_op/1, xal_contract_term_list/6, xal_int_args_contract/6, xal_contract_call_args/6, xal_contract_let_binds_in/9, xal_contract_progn_term/5, xal_contract_progn_prop/4, xal_contract_let_binds/8, xal_contract_var/2, xal_contract_as_float/4, xal_contract_float_list/5, xal_contract_int_list/6, xal_contract_term/5, xal_contract_term_core/5, xal_contract_prop_list/5, xal_contract_prop_and_list/5, xal_contract_prop_and_dep/4, xal_contract_prop_or_dep/4, xal_contract_prop/4, xal_contract_req_params/6, xal_rec_req_binders/6, xal_rec_req_names/3, xal_fmt_param_names/2, xal_expr_mentions_sym_work/2, xal_collect_typed_callees_loop/6, xal_any_i64_type_p/1, xal_any_int_exact_type_p/1, xal_widens_i64_to_int_p/2, xal_fix61_spec_binders/4, xal_try_emit_spec_theorem/18, xal_dec_atom/4, xal_dec_nonneg_obligations/5, xal_dec_list/5, xal_emit_termination_by/4, xal_has_data_param_p/1, xal_map_del_syms/2, xal_try_emit_typed_defun/7, xal_tenv_with_tparams/2, xal_emit_nonfuel_defun/5, xal_emit_mutual_defun/3, xal_emit_wrapper_defun/3, xal_emit_nonfuel_defun_arena/5, xal_emit_nonfuel_defuns_loop/6, xal_emit_defuns_loop/5, xal_emit_rec_typed_arena/6, xal_emit_rec_typed_loop/7, xal_law_is_int_p/3, xal_law_callees_bfs/5, xal_emit_law/5, xal_emit_laws_loop/6, xal_split_defuns_loop/6, xal_check_dup_pvars_or/4, xal_or_alt_vars/3, xal_or_alt_vars_list/3, xal_keys_in_p/2, xal_check_or_alts_sym/2, xal_check_or_alts_sym_loop/3, xal_check_dup_pvars_list/4, xal_check_dup_pvars_pat/4, xal_expand_match_clauses_chk_work/2, xal_expand_match_clauses_chk/2, xal_pat_bool_lit_p/1, xal_pat_builtin_head_p/1, xal_check_one_adt_pat/4, xal_check_adt_pat_wf/4, xal_pat_adt_type/2, xal_match_exhaust_step/13, xal_pats_disjoint_p/3, xal_pat_seq_kind_p/2, xal_pats_disjoint_list_p/3, xal_pat_ctor_name/2, xal_pat_disjoint_all_p/3, xal_or_alts_disjoint_p/2, xal_check_guarded_or/3, xal_check_match_dups_clauses/5, xal_check_match_dups_loop/2, xal_collect_match_stk_loop/3, xal_check_match_dups_forms/3, xal_check_unique_sanitized_syms/3, xal_reg_top_name/4, xal_check_struct_op_names/3, xal_check_variants_sanitized/4, xal_check_tdecls_collisions/4, xal_reg_sibling_name/4, xal_check_defuns_collisions/3, xal_check_laws_collisions/3, xal_scope_push/3, xal_scope_let/4, xal_scope_pattern_vars/3, xal_scope_pattern_list/3, xal_scope_clauses/5, xal_scope_cond_clauses/3, xal_check_call_scope_loop/2, xal_check_defun_scopes/2, xal_check_law_scopes/2, xal_check_lean_collisions/4, xal_safe_eq_imm_p/1, xal_check_div0_loop/1, xal_check_div0_forms/2, xal_bind_i64_params_only/6, xal_collect_pat_vars_list/3, xal_collect_pat_vars/3, xal_extract_bind_syms/2, xal_check_i64vec_list/4, xal_audit_infer_val_kind/2, xal_check_i64vec_let_binds_in/7, xal_check_i64vec_let_binds/6, xal_check_i64vec_cond/4, xal_check_i64vec_match_clauses/5]).

%% Runtime `equal` compares maps order-insensitively and floats numerically, but Lean's derived structural `=` does not.
%% A typed `equal` may therefore be emitted as `=` only when the compared kind contains no AVal / float / generic
%% payload (those compare through aEqual/aValEq in the untyped path instead).
%% Checks whether a type expression contains no `AVal`, float, or generic payload so Lean `=` matches runtime `equal`.
xal_type_avalfree_p_with(Ty, Tpset, Smap, Dmap, Depth) ->
    case (Depth =< 0) of
        true -> nil;
        false -> case (Ty =:= nil orelse Ty =:= []) of
            true -> nil;
            false -> case is_atom(Ty) of
                true -> case ((not (Tpset =:= nil orelse Tpset =:= [])) andalso (not al_null(member(Ty, Tpset)))) of
                    true -> nil;
                    false ->
                        S = xal_unbang_type_str(Ty),
                        case ((S =:= "i64") orelse
                            (S =:= "int") orelse
                            (S =:= "integer") orelse
                            (S =:= "fixnum") orelse
                            (S =:= "bool") orelse
                            (S =:= "str") orelse
                            (S =:= "string") orelse
                            (S =:= "i64-vec") orelse
                            (S =:= "i32-vec") orelse
                            (S =:= "u8-vec")) of
                            true -> true;
                            false -> case ((not (Smap =:= nil orelse Smap =:= [])) andalso
                                maps:is_key(Ty, Smap) andalso
                                al_truthy(al_at(maps:get(Ty, Smap, nil), 3)) andalso
                                al_null(al_at(maps:get(Ty, Smap, nil), 4))) of
                                true -> xal_all_avalfree_p_with(al_at(maps:get(Ty, Smap, nil), 2), nil, Smap, Dmap, al_wrap((Depth - 1)));
                                false -> case ((not (Dmap =:= nil orelse Dmap =:= [])) andalso
                                    maps:is_key(Ty, Dmap) andalso
                                    al_null(al_at(maps:get(Ty, Dmap, nil), 2))) of
                                    true -> xal_data_avalfree_p_with(al_at(maps:get(Ty, Dmap, nil), 1), nil, Smap, Dmap, al_wrap((Depth - 1)));
                                    false -> nil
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
                        true -> xal_type_avalfree_p_with(al_car(Targs), Tpset, Smap, Dmap, al_wrap((Depth - 1)));
                        false -> case ((((Hs =:= "vec") orelse (Hs =:= "pvec") orelse (Hs =:= "?") orelse (Hs =:= "pid")) andalso
                                (Tlen =:= 1)) orelse
                            (((Hs =:= "map") orelse (Hs =:= "pair")) andalso (Tlen =:= 2)) orelse
                            (((Hs =:= "tuple") orelse (Hs =:= "values")) andalso (Tlen >= 1)) orelse
                            ((Hs =:= "or") andalso (Tlen >= 2))) of
                            true -> nil;
                            false -> case ((not (Smap =:= nil orelse Smap =:= [])) andalso
                                maps:is_key(Hd, Smap) andalso
                                al_truthy(al_at(maps:get(Hd, Smap, nil), 3)) andalso
                                (Tlen =:= xal_proper_list_len(al_at(maps:get(Hd, Smap, nil), 4)))) of
                                true -> case al_truthy(xal_all_avalfree_p_with(
                                    al_at(maps:get(Hd, Smap, nil), 2),
                                    al_at(maps:get(Hd, Smap, nil), 4),
                                    Smap,
                                    Dmap,
                                    al_wrap((Depth - 1))
                                )) of
                                    true ->
                                        xal_all_avalfree_p_with(Targs, Tpset, Smap, Dmap, al_wrap((Depth - 1)));
                                    false -> nil
                                end;
                                false -> case ((not (Dmap =:= nil orelse Dmap =:= [])) andalso
                                    maps:is_key(Hd, Dmap) andalso
                                    (Tlen =:= xal_proper_list_len(al_at(maps:get(Hd, Dmap, nil), 2)))) of
                                    true -> case al_truthy(xal_data_avalfree_p_with(
                                        al_at(maps:get(Hd, Dmap, nil), 1),
                                        al_at(maps:get(Hd, Dmap, nil), 2),
                                        Smap,
                                        Dmap,
                                        al_wrap((Depth - 1))
                                    )) of
                                        true ->
                                            xal_all_avalfree_p_with(Targs, Tpset, Smap, Dmap, al_wrap((Depth - 1)));
                                        false -> nil
                                    end;
                                    false -> nil
                                end
                            end
                        end
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Verifies `AVal`/float-freedom across all field types of a struct or variant.
xal_all_avalfree_p_with(Ftypes, Tpset, Smap, Dmap, Depth) ->
    case (Ftypes =:= nil orelse Ftypes =:= []) of
        true -> true;
        false -> case al_truthy(xal_type_avalfree_p_with(al_car(Ftypes), Tpset, Smap, Dmap, Depth)) of
            true -> xal_all_avalfree_p_with(al_cdr(Ftypes), Tpset, Smap, Dmap, Depth);
            false -> nil
        end
    end.

%% Verifies `AVal`/float-freedom across all variants of a `data` declaration.
xal_data_avalfree_p_with(Vs, Tpset, Smap, Dmap, Depth) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> true;
        false -> case al_truthy(xal_all_avalfree_p_with(al_at(al_car(Vs), 2), Tpset, Smap, Dmap, Depth)) of
            true -> xal_data_avalfree_p_with(al_cdr(Vs), Tpset, Smap, Dmap, Depth);
            false -> nil
        end
    end.

%% Checks that every instantiated type-argument kind in a list is free of `AVal` and floats.
xal_kind_list_avalfree_p(Ks, Smap, Dmap) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case al_truthy(xal_kind_avalfree_p(al_car(Ks), Smap, Dmap)) of
            true -> xal_kind_list_avalfree_p(al_cdr(Ks), Smap, Dmap);
            false -> nil
        end
    end.

%% Determines whether an internal type kind is free of `AVal`/float payloads for sound Lean `=` lowering.
xal_kind_avalfree_p(K, Smap, Dmap) ->
    case ((K =:= int) orelse
        (K =:= bool) orelse
        (K =:= str) orelse
        (K =:= i64vec) orelse
        (K =:= i32vec) orelse
        (K =:= u8vec)) of
        true -> true;
        false -> case al_truthy(xal_list_kind_p(K)) of
            true -> xal_kind_avalfree_p(al_car(al_cdr(K)), Smap, Dmap);
            false -> case ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= struct)) of
                true -> Sn = al_car(al_cdr(K)),
                Targs = xal_kind_targs(K),
                case ((not (Smap =:= nil orelse Smap =:= [])) andalso maps:is_key(Sn, Smap)) of
                    true ->
                        case al_truthy(xal_all_avalfree_p_with(
                            al_at(maps:get(Sn, Smap, nil), 2),
                            al_at(maps:get(Sn, Smap, nil), 4),
                            Smap,
                            Dmap,
                            16
                        )) of
                            true ->
                                xal_kind_list_avalfree_p(Targs, Smap, Dmap);
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> case ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= data)) of
                    true -> Tn = al_car(al_cdr(K)),
                    Targs_1 = xal_kind_targs(K),
                    case ((not (Dmap =:= nil orelse Dmap =:= [])) andalso maps:is_key(Tn, Dmap)) of
                        true ->
                            case al_truthy(xal_data_avalfree_p_with(
                                al_at(maps:get(Tn, Dmap, nil), 1),
                                al_at(maps:get(Tn, Dmap, nil), 2),
                                Smap,
                                Dmap,
                                16
                            )) of
                                true ->
                                    xal_kind_list_avalfree_p(Targs_1, Smap, Dmap);
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Checks whether `eq`, `equal` or a numeric comparison is faithfully modelled by Lean's relation on a kind; `equal`
%% on lists/structs/ADTs is excluded (unchecked elements and payloads can make it non-reflexive, V-01/V-05), except a
%% newtype over an `i64`, `str` or `bool` base (`xal-t21a-nt-cmp-kind-p`).
xal_comparison_kind_p(Op, Kind, Tenv) ->
    case Op of
        eq -> (Kind =:= bool);
        equal -> case case ((Kind =:= int) orelse
            (Kind =:= str) orelse
            (Kind =:= bool) orelse
            (Kind =:= i64vec) orelse
            (Kind =:= i32vec) orelse
            (Kind =:= u8vec)) of
            true ->
                case al_truthy(xal_kind_decidable_eq_p(Kind, xal_tenv_smap(Tenv), xal_tenv_dmap(Tenv))) of
                    true ->
                        xal_kind_avalfree_p(Kind, xal_tenv_smap(Tenv), xal_tenv_dmap(Tenv));
                    false -> nil
                end;
            false -> nil
        end of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                xal_t21a_nt_cmp_kind_p(equal, Kind, Tenv)
        end;
        _ -> (Kind =:= int)
    end.

%% Maps Alien comparison and equality operators to Lean `Prop` relation symbols (`≤`, `<`, `≥`, `>`, `=`).
xal_contract_cmp_prop_op(Op) ->
    case Op of
        '<=' -> "≤";
        'fx<=' -> "≤";
        '<' -> "<";
        'fx<' -> "<";
        '>=' -> "≥";
        'fx>=' -> "≥";
        '>' -> ">";
        'fx>' -> ">";
        '=' -> "=";
        'fx=' -> "=";
        eq -> "=";
        equal -> "=";
        _ -> nil
    end.

%% Translates a list of contract subterms, optionally checking each against an expected kind.
xal_contract_term_list(Args, Vt, Tsigs, Tenv, ExpectedK, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            R = xal_contract_term(al_car(Args), Vt, Tsigs, Tenv, ExpectedK),
            case ((R =:= nil orelse R =:= []) orelse
                ((not (ExpectedK =:= nil orelse ExpectedK =:= [])) andalso (not (al_car(R) =:= ExpectedK)))) of
                true -> [nil];
                false -> xal_contract_term_list(al_cdr(Args), Vt, Tsigs, Tenv, ExpectedK, al_cons(al_cdr(R), Acc))
            end
    end.

%% Translates int-operator operands inside a contract (same admissibility as xal-int-args-typed).
xal_int_args_contract(Args, Vt, Tsigs, Tenv, Ks, Ss) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> [true | al_cons(lists:reverse(Ks), lists:reverse(Ss))];
        false ->
            R = xal_contract_term(al_car(Args), Vt, Tsigs, Tenv, int),
            case ((R =:= nil orelse R =:= []) orelse
                (not ((al_car(R) =:= int) orelse al_truthy(xal_utd_int_p(al_car(R)))))) of
                true -> [nil];
                false -> xal_int_args_contract(al_cdr(Args), Vt, Tsigs, Tenv, al_cons(al_car(R), Ks), al_cons(al_cdr(R), Ss))
            end
    end.

%% Translates function call arguments inside a contract against a typed callee's parameter kinds.
xal_contract_call_args(Args, ParamKinds, Vt, Tsigs, Tenv, Acc) ->
    case ((Args =:= nil orelse Args =:= []) andalso (ParamKinds =:= nil orelse ParamKinds =:= [])) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case ((Args =:= nil orelse Args =:= []) orelse (ParamKinds =:= nil orelse ParamKinds =:= [])) of
            true -> [nil];
            false -> Storage = al_car(ParamKinds),
            Base = xal_t14_value_kind(Storage),
            R = xal_contract_term(al_car(Args), Vt, Tsigs, Tenv, Base),
            case ((R =:= nil orelse R =:= []) orelse
                (not al_truthy(xal_kind_boundary_ok_p(al_car(R), Base, true)))) of
                true -> [nil];
                false ->
                    xal_contract_call_args(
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

%% Translates `let`/`let*` bindings inside contracts, handling shadowing of the special `result` postcondition symbol.
xal_contract_let_binds_in(Binds, Vt, Tsigs, Tenv, SeqP, BoundSet, Pnames, Vstrs, VtCur) ->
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
                            R = xal_contract_term(al_car(al_cdr(B)), EvVt, Tsigs, Tenv, Ek),
                            case ((R =:= nil orelse R =:= []) orelse
                                ((not (Ek =:= nil orelse Ek =:= [])) andalso (not (al_car(R) =:= Ek)))) of
                                true -> [nil];
                                false ->
                                    Vt1 = xal_vt_put_var(VtCur, Vsym, al_car(R)),
                                    Vt1f = case (al_truthy(xaln_tag_p(R, int)) andalso al_truthy(xal_fix61_expr_p(al_car(al_cdr(B)), EvVt))) of
                                        true -> xal_vt_mark_fix(Vt1, Vsym);
                                        false -> Vt1
                                    end,
                                    Vt1v = xal_vt_bind_i64vec_info_in(Vt1f, Vsym, al_car(al_cdr(B)), EvVt, BoundSet),
                                    Vt2 = case (Vsym =:= result) of
                                        true -> al_put(Vt1v, 8, xal_lean_var(Vsym));
                                        false -> Vt1v
                                    end,
                                    xal_contract_let_binds_in(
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

%% Evaluates a non-empty sequence of pure contract body expressions, returning the final term and discarding prefixes.
xal_contract_progn_term(Exprs, Vt, Tsigs, Tenv, ExpectedK) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Exprs)) of
            true -> xal_contract_term(al_car(Exprs), Vt, Tsigs, Tenv, ExpectedK);
            false -> R0 = xal_contract_term(al_car(Exprs), Vt, Tsigs, Tenv, nil),
            case (R0 =:= nil orelse R0 =:= []) of
                true -> nil;
                false ->
                    Rr = xal_contract_progn_term(al_cdr(Exprs), Vt, Tsigs, Tenv, ExpectedK),
                    case (Rr =:= nil orelse Rr =:= []) of
                        true -> nil;
                        false -> al_cons(al_car(Rr), ("(let _ := " ++ al_cdr(R0) ++ "; " ++ al_cdr(Rr) ++ ")"))
                    end
            end
        end
    end.

%% Evaluates a non-empty sequence of pure contract body expressions, returning the final Prop and discarding prefixes.
xal_contract_progn_prop(Exprs, Vt, Tsigs, Tenv) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Exprs)) of
            true -> xal_contract_prop(al_car(Exprs), Vt, Tsigs, Tenv);
            false -> R0 = xal_contract_term(al_car(Exprs), Vt, Tsigs, Tenv, nil),
            case (R0 =:= nil orelse R0 =:= []) of
                true -> nil;
                false ->
                    Pr = xal_contract_progn_prop(al_cdr(Exprs), Vt, Tsigs, Tenv),
                    case (Pr =:= nil orelse Pr =:= []) of
                        true -> nil;
                        false -> ("(let _ := " ++ al_cdr(R0) ++ "; " ++ Pr ++ ")")
                    end
            end
        end
    end.

%% Wrapper around `xal-contract-let-binds-in` collecting the bound-variable set for parallel `let` blocks.
xal_contract_let_binds(Binds, Vt, Tsigs, Tenv, SeqP, Pnames, Vstrs, VtCur) ->
    BoundSet = case al_truthy(SeqP) of
        true -> nil;
        false -> xal_collect_let_bound_set(Binds, #{})
    end,
    xal_contract_let_binds_in(Binds, Vt, Tsigs, Tenv, SeqP, BoundSet, Pnames, Vstrs, VtCur).

%% Resolves a variable name in contract context, mapping `result` to the theorem's `_xa_result` binding unless shadowed.
xal_contract_var(Sym, Vt) ->
    ResultName = maps:get(8, Vt, nil),
    case ((Sym =:= result) andalso (not (ResultName =:= nil orelse ResultName =:= []))) of
        true -> ResultName;
        false -> xal_lean_var(Sym)
    end.

%% Translates a contract's f32 input using the same direct integer rounding as the runtime model.
xal_contract_as_float(Expr, Vt, Tsigs, Tenv) ->
    R = xal_contract_term(Expr, Vt, Tsigs, Tenv, float),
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

%% Translates literal float-vector element terms inside contracts, rounding each with `aF32Cast`.
xal_contract_float_list(Xs, Vt, Tsigs, Tenv, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            S = xal_contract_as_float(al_car(Xs), Vt, Tsigs, Tenv),
            case (S =:= nil orelse S =:= []) of
                true -> [nil];
                false -> xal_contract_float_list(al_cdr(Xs), Vt, Tsigs, Tenv, al_cons(("(aF32Cast " ++ S ++ ")"), Acc))
            end
    end.

%% Translates literal `i32`/`u8` vector element terms inside contracts with optional width wrapping.
xal_contract_int_list(Xs, Vt, Tsigs, Tenv, WrapFn, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            R = xal_contract_term(al_car(Xs), Vt, Tsigs, Tenv, int),
            case ((R =:= nil orelse R =:= []) orelse (not al_truthy(xaln_tag_p(R, int)))) of
                true -> [nil];
                false ->
                    xal_contract_int_list(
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

%% Translates an Alien expression inside a contract (`requires`/`ensures`/`decreases`) and taints untrusted bools.
xal_contract_term(Expr, Vt, Tsigs, Tenv, ExpectedK) ->
    Ek = xal_strip_utd(ExpectedK),
    xal_opt_coerce_res(
        xal_taint_result(Expr, Tsigs, xal_contract_term_core(Expr, Vt, Tsigs, Tenv, Ek)),
        Ek
    ).

%% Verify argument kinds and emit the selected ADT constructor.
% local
xal_contract_term_adt(Hd, Args, Len, Vt, Tsigs, Tenv, ExpectedK, Vmap, Smap, Dmap) ->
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
                        (astrs(xal_contract_call_args(Args, Fkinds, Vt, Tsigs, Tenv, nil)))(),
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
                                (astrs(xal_contract_call_args(Args, Fkinds_1, Vt, Tsigs, Tenv, nil)))(),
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
                    Ir = xal_contract_infer_ctor_args(Args, Ftypes, Tps, #{}, Vt, Tsigs, Tenv, nil),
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
xal_contract_term_struct(Hd, Args, Len, Vt, Tsigs, Tenv, ExpectedK, Sop, Smap, Dmap) ->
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
                            (astrs(xal_contract_call_args(Args, Fkinds, Vt, Tsigs, Tenv, nil)))(),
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
                                    (astrs(xal_contract_call_args(Args, Fkinds_1, Vt, Tsigs, Tenv, nil)))(),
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
                        Ir = xal_contract_infer_ctor_args(Args, Ftypes, Tps, #{}, Vt, Tsigs, Tenv, nil),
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
            true -> R0 = xal_contract_term(al_car(Args), Vt, Tsigs, Tenv, nil),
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
                true -> R0_1 = xal_contract_term(al_nth(0, Args), Vt, Tsigs, Tenv, nil),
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
                                R1 = xal_contract_term(al_nth(1, Args), Vt, Tsigs, Tenv, Fk_1),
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

%% Check i64-vector operations against index, length, and element facts in contracts.
% local
xal_contract_term_i64_vectors(Hd, Args, Len, Vt, Tsigs, Tenv, ExpectedK, Vmap, Sop, Smap, Dmap) ->
    case al_truthy(xal_t21c_vecx_op_p(Hd)) of
        true -> xal_t21c_typed_expr(Hd, Args, Len, Vt, Tsigs, Tenv, true);
        false -> case ((Hd =:= 'i64-vec-len') andalso (Len =:= 1)) of
            true -> R = xal_contract_term(al_car(Args), Vt, Tsigs, Tenv, i64vec),
            case ((not (R =:= nil orelse R =:= [])) andalso al_truthy(xaln_tag_p(R, i64vec))) of
                true -> al_cons(int, ("(aI64VecLenTyped " ++ al_cdr(R) ++ ")"));
                false -> nil
            end;
            false -> case ((Hd =:= 'i64-vec-make') andalso (Len =:= 2)) of
                true -> case (not al_truthy(xal_i64vec_safe_p('i64-vec-make', Args, Vt))) of
                    true -> nil;
                    false ->
                        R0 = xal_contract_term(al_nth(0, Args), Vt, Tsigs, Tenv, int),
                        R1 = xal_contract_term(al_nth(1, Args), Vt, Tsigs, Tenv, int),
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
                            R0_1 = xal_contract_term(al_nth(0, Args), Vt, Tsigs, Tenv, i64vec),
                            R1_1 = xal_contract_term(al_nth(1, Args), Vt, Tsigs, Tenv, int),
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
                                R0_2 = xal_contract_term(al_nth(0, Args), Vt, Tsigs, Tenv, i64vec),
                                R1_2 = xal_contract_term(al_nth(1, Args), Vt, Tsigs, Tenv, int),
                                R2 = xal_contract_term(al_nth(2, Args), Vt, Tsigs, Tenv, int),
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
                            true -> R_1 = xal_contract_term(al_car(Args), Vt, Tsigs, Tenv, i64vec),
                            case ((not (R_1 =:= nil orelse R_1 =:= [])) andalso al_truthy(xaln_tag_p(R_1, i64vec))) of
                                true -> al_cons(int, ("(aSumInts " ++ al_cdr(R_1) ++ ")"));
                                false -> nil
                            end;
                            false -> xal_contract_term_f32_vectors(Hd, Args, Len, Vt, Tsigs, Tenv, ExpectedK, Vmap, Sop, Smap, Dmap)
                        end
                    end
                end
            end
        end
    end.

%% Check f32-vector construction and typed lane operations in contracts.
% local
xal_contract_term_f32_vectors(Hd, Args, Len, Vt, Tsigs, Tenv, ExpectedK, Vmap, Sop, Smap, Dmap) ->
    case ((Hd =:= 'f32-vec-len') andalso (Len =:= 1)) of
        true -> R = xal_contract_term(al_car(Args), Vt, Tsigs, Tenv, f32vec),
        case ((not (R =:= nil orelse R =:= [])) andalso al_truthy(xaln_tag_p(R, f32vec))) of
            true -> al_cons(int, ("(aF32VecLenTyped " ++ al_cdr(R) ++ ")"));
            false -> nil
        end;
        false -> case ((Hd =:= 'f32-vec-make') andalso (Len =:= 2)) of
            true -> case (not al_truthy(xal_vec_safe_p('f32-vec-make', Args, Vt))) of
                true -> nil;
                false ->
                    R0 = xal_contract_term(al_nth(0, Args), Vt, Tsigs, Tenv, int),
                    S1 = xal_contract_as_float(al_nth(1, Args), Vt, Tsigs, Tenv),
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
                            (lr(xal_literal_list_elems(al_car(Args))))(fr(xal_contract_float_list(lr, Vt, Tsigs, Tenv, nil))),
                            al_cons(f32vec, ("[" ++ xal_join(fr, ", ") ++ "]"))
                        )
                end;
                false -> case ((Hd =:= 'f32-vec-ref') andalso (Len =:= 2)) of
                    true -> case (not al_truthy(xal_vec_safe_p('f32-vec-ref', Args, Vt))) of
                        true -> nil;
                        false ->
                            xaln_emit_binop(
                                xal_contract_term(al_nth(0, Args), Vt, Tsigs, Tenv, f32vec),
                                xal_contract_term(al_nth(1, Args), Vt, Tsigs, Tenv, int),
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
                                R0_1 = xal_contract_term(al_nth(0, Args), Vt, Tsigs, Tenv, f32vec),
                                R1 = xal_contract_term(al_nth(1, Args), Vt, Tsigs, Tenv, int),
                                S2 = xal_contract_as_float(al_nth(2, Args), Vt, Tsigs, Tenv),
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
                                        xal_contract_term(al_nth(0, Args), Vt, Tsigs, Tenv, f32vec),
                                        xal_contract_term(al_nth(1, Args), Vt, Tsigs, Tenv, f32vec),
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
                                        R0_2 = xal_contract_term(al_nth(0, Args), Vt, Tsigs, Tenv, f32vec),
                                        S1_1 = xal_contract_as_float(al_nth(1, Args), Vt, Tsigs, Tenv),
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
                                                xal_contract_term(al_nth(0, Args), Vt, Tsigs, Tenv, f32vec),
                                                xal_contract_term(al_nth(1, Args), Vt, Tsigs, Tenv, f32vec),
                                                f32vec,
                                                f32vec,
                                                float,
                                                "(aF32VecDotTyped "
                                            )
                                    end;
                                    false -> case ((Hd =:= 'f32-vec-sum') andalso (Len =:= 1)) of
                                        true -> R_1 = xal_contract_term(al_car(Args), Vt, Tsigs, Tenv, f32vec),
                                        case ((not (R_1 =:= nil orelse R_1 =:= [])) andalso al_truthy(xaln_tag_p(R_1, f32vec))) of
                                            true -> al_cons(float, ("(aF32VecSumTyped " ++ al_cdr(R_1) ++ ")"));
                                            false -> nil
                                        end;
                                        false -> xal_contract_term_i32_vectors(Hd, Args, Len, Vt, Tsigs, Tenv, ExpectedK, Vmap, Sop, Smap, Dmap)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Check signed narrow-vector operations in the contract model.
% local
xal_contract_term_i32_vectors(Hd, Args, Len, Vt, Tsigs, Tenv, ExpectedK, Vmap, Sop, Smap, Dmap) ->
    case ((Hd =:= 'i32-vec-len') andalso (Len =:= 1)) of
        true -> R = xal_contract_term(al_car(Args), Vt, Tsigs, Tenv, i32vec),
        case ((not (R =:= nil orelse R =:= [])) andalso al_truthy(xaln_tag_p(R, i32vec))) of
            true -> al_cons(int, ("(aI32VecLenTyped " ++ al_cdr(R) ++ ")"));
            false -> nil
        end;
        false -> case ((Hd =:= 'i32-vec-make') andalso (Len =:= 2)) of
            true -> case (not al_truthy(xal_vec_safe_p('i32-vec-make', Args, Vt))) of
                true -> nil;
                false ->
                    xaln_emit_binop(
                        xal_contract_term(al_nth(0, Args), Vt, Tsigs, Tenv, int),
                        xal_contract_term(al_nth(1, Args), Vt, Tsigs, Tenv, int),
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
                            (lr(xal_literal_list_elems(al_car(Args))))(ir(xal_contract_int_list(lr, Vt, Tsigs, Tenv, "aI32Wrap", nil))),
                            al_cons(i32vec, ("[" ++ xal_join(ir, ", ") ++ "]"))
                        )
                end;
                false -> case ((Hd =:= 'i32-vec-ref') andalso (Len =:= 2)) of
                    true -> case (not al_truthy(xal_vec_safe_p('i32-vec-ref', Args, Vt))) of
                        true -> nil;
                        false ->
                            xaln_emit_binop(
                                xal_contract_term(al_nth(0, Args), Vt, Tsigs, Tenv, i32vec),
                                xal_contract_term(al_nth(1, Args), Vt, Tsigs, Tenv, int),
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
                                R0 = xal_contract_term(al_nth(0, Args), Vt, Tsigs, Tenv, i32vec),
                                R1 = xal_contract_term(al_nth(1, Args), Vt, Tsigs, Tenv, int),
                                R2 = xal_contract_term(al_nth(2, Args), Vt, Tsigs, Tenv, int),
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
                                        xal_contract_term(al_nth(0, Args), Vt, Tsigs, Tenv, i32vec),
                                        xal_contract_term(al_nth(1, Args), Vt, Tsigs, Tenv, i32vec),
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
                                            xal_contract_term(al_nth(0, Args), Vt, Tsigs, Tenv, i32vec),
                                            xal_contract_term(al_nth(1, Args), Vt, Tsigs, Tenv, i32vec),
                                            i32vec,
                                            i32vec,
                                            int,
                                            "(aI32VecDotTyped "
                                        )
                                end;
                                false -> case ((Hd =:= 'i32-vec-sum') andalso (Len =:= 1)) of
                                    true -> R_1 = xal_contract_term(al_car(Args), Vt, Tsigs, Tenv, i32vec),
                                    case ((not (R_1 =:= nil orelse R_1 =:= [])) andalso al_truthy(xaln_tag_p(R_1, i32vec))) of
                                        true -> al_cons(int, ("(aSumInts ((" ++ al_cdr(R_1) ++ ").map aI32Wrap))"));
                                        false -> nil
                                    end;
                                    false -> xal_contract_term_u8_vectors(Hd, Args, Len, Vt, Tsigs, Tenv, ExpectedK, Vmap, Sop, Smap, Dmap)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Check byte-vector operations, including the bounded start index of a search.
% local
xal_contract_term_u8_vectors(Hd, Args, Len, Vt, Tsigs, Tenv, ExpectedK, Vmap, Sop, Smap, Dmap) ->
    case ((Hd =:= 'u8-vec-len') andalso (Len =:= 1)) of
        true -> R = xal_contract_term(al_car(Args), Vt, Tsigs, Tenv, u8vec),
        case ((not (R =:= nil orelse R =:= [])) andalso al_truthy(xaln_tag_p(R, u8vec))) of
            true -> al_cons(int, ("(aU8VecLenTyped " ++ al_cdr(R) ++ ")"));
            false -> nil
        end;
        false -> case ((Hd =:= 'u8-vec-make') andalso (Len =:= 2)) of
            true -> case (not al_truthy(xal_vec_safe_p('u8-vec-make', Args, Vt))) of
                true -> nil;
                false ->
                    xaln_emit_binop(
                        xal_contract_term(al_nth(0, Args), Vt, Tsigs, Tenv, int),
                        xal_contract_term(al_nth(1, Args), Vt, Tsigs, Tenv, int),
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
                            (lr(xal_literal_list_elems(al_car(Args))))(ir(xal_contract_int_list(lr, Vt, Tsigs, Tenv, "aU8Wrap", nil))),
                            al_cons(u8vec, ("[" ++ xal_join(ir, ", ") ++ "]"))
                        )
                end;
                false -> case ((Hd =:= 'u8-vec-ref') andalso (Len =:= 2)) of
                    true -> case (not al_truthy(xal_vec_safe_p('u8-vec-ref', Args, Vt))) of
                        true -> nil;
                        false ->
                            xaln_emit_binop(
                                xal_contract_term(al_nth(0, Args), Vt, Tsigs, Tenv, u8vec),
                                xal_contract_term(al_nth(1, Args), Vt, Tsigs, Tenv, int),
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
                                R0 = xal_contract_term(al_nth(0, Args), Vt, Tsigs, Tenv, u8vec),
                                R1 = xal_contract_term(al_nth(1, Args), Vt, Tsigs, Tenv, int),
                                R2 = xal_contract_term(al_nth(2, Args), Vt, Tsigs, Tenv, int),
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
                                    R0_1 = xal_contract_term(al_nth(0, Args), Vt, Tsigs, Tenv, u8vec),
                                    R1_1 = xal_contract_term(al_nth(1, Args), Vt, Tsigs, Tenv, int),
                                    R2_1 = xal_contract_term(al_nth(2, Args), Vt, Tsigs, Tenv, int),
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
                                true -> R_1 = xal_contract_term(al_car(Args), Vt, Tsigs, Tenv, u8vec),
                                case ((not (R_1 =:= nil orelse R_1 =:= [])) andalso al_truthy(xaln_tag_p(R_1, u8vec))) of
                                    true -> al_cons(int, ("(aSumInts ((" ++ al_cdr(R_1) ++ ").map aU8Wrap))"));
                                    false -> nil
                                end;
                                false -> xal_contract_term_control(Hd, Args, Len, Vt, Tsigs, Tenv, ExpectedK, Vmap, Sop, Smap, Dmap)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Lower null, lengths, branches and scoped contract bindings after primitive dispatch.
% local
xal_contract_term_control(Hd, Args, Len, Vt, Tsigs, Tenv, ExpectedK, Vmap, Sop, Smap, Dmap) ->
    case ((Hd =:= null) andalso (Len =:= 1)) of
        true -> R = xal_contract_term(al_car(Args), Vt, Tsigs, Tenv, nil),
        case (R =:= nil orelse R =:= []) of
            true -> nil;
            false -> case al_truthy(xal_list_kind_p(al_car(R))) of
                true -> al_cons(bool, ("(" ++ al_cdr(R) ++ ").isEmpty"));
                false -> case al_truthy(xal_opt_kind_p(al_car(R))) of
                    true -> al_cons(bool, ("(" ++ al_cdr(R) ++ ").isNone"));
                    false -> case (al_pairp(al_car(R)) andalso (al_car(al_car(R)) =:= rlist)) of
                        true -> al_cons(bool, ("(decide (" ++ al_cdr(R) ++ " = AVal.nil))"));
                        false -> nil
                    end
                end
            end
        end;
        false -> case (((Hd =:= length) orelse (Hd =:= len) orelse (Hd =:= 'string-length') orelse (Hd =:= 'vec-len')) andalso
            (Len =:= 1)) of
            true -> R_1 = xal_contract_term(al_car(Args), Vt, Tsigs, Tenv, nil),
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
                                true -> xal_t18_expr_dispatch(Hd, Args, Len, Vt, Tsigs, Tenv, nil, ExpectedK, true);
                                false -> nil
                            end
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
                        Lv = xal_contract_var(V, Vt),
                        ENone = case al_truthy(NullThen) of
                            true -> al_nth(1, Args);
                            false -> al_nth(2, Args)
                        end,
                        ESome = case al_truthy(NullThen) of
                            true -> al_nth(2, Args);
                            false -> al_nth(1, Args)
                        end,
                        VtSome = al_put(Vt, V, Ik),
                        Rn0 = xal_contract_term(ENone, Vt, Tsigs, Tenv, ExpectedK),
                        ExpS = case (not (ExpectedK =:= nil orelse ExpectedK =:= [])) of
                            true -> ExpectedK;
                            false -> case (Rn0 =:= nil orelse Rn0 =:= []) of
                                true -> nil;
                                false -> al_car(Rn0)
                            end
                        end,
                        Rs = xal_contract_term(ESome, VtSome, Tsigs, Tenv, ExpS),
                        Rn = case ((Rn0 =:= nil orelse Rn0 =:= []) andalso
                            (not (Rs =:= nil orelse Rs =:= [])) andalso
                            (ExpectedK =:= nil orelse ExpectedK =:= [])) of
                            true -> xal_contract_term(ENone, Vt, Tsigs, Tenv, al_car(Rs));
                            false -> Rn0
                        end,
                        case ((not (Rn =:= nil orelse Rn =:= [])) andalso
                            (not (Rs =:= nil orelse Rs =:= [])) andalso
                            (not al_null(xal_kind_join(al_car(Rn), al_car(Rs))))) of
                            true -> al_cons(xal_kind_join(al_car(Rn), al_car(Rs)), ("(match " ++ Lv ++ " with | none => " ++ al_cdr(Rn) ++ " | some " ++ Lv ++ " => " ++ al_cdr(Rs) ++ ")"));
                            false -> nil
                        end;
                    false ->
                        Pc = xal_contract_prop(CondE, Vt, Tsigs, Tenv),
                        VtT = xal_vt_add_nz_from_pred(CondE, Vt),
                        VtF = xal_vt_add_nz_from_pred(['not', CondE], Vt),
                        Rt0 = xal_contract_term(al_nth(1, Args), VtT, Tsigs, Tenv, ExpectedK),
                        ExpB = case (not (ExpectedK =:= nil orelse ExpectedK =:= [])) of
                            true -> ExpectedK;
                            false -> case (Rt0 =:= nil orelse Rt0 =:= []) of
                                true -> nil;
                                false -> al_car(Rt0)
                            end
                        end,
                        Rf = xal_contract_term(al_nth(2, Args), VtF, Tsigs, Tenv, ExpB),
                        Rt = case ((Rt0 =:= nil orelse Rt0 =:= []) andalso
                            (not (Rf =:= nil orelse Rf =:= [])) andalso
                            (ExpectedK =:= nil orelse ExpectedK =:= [])) of
                            true -> xal_contract_term(al_nth(1, Args), VtT, Tsigs, Tenv, al_car(Rf));
                            false -> Rt0
                        end,
                        case ((not (Pc =:= nil orelse Pc =:= [])) andalso
                            (not (Rt =:= nil orelse Rt =:= [])) andalso
                            (not (Rf =:= nil orelse Rf =:= [])) andalso
                            (not al_null(xal_kind_join(al_car(Rt), al_car(Rf))))) of
                            true -> al_cons(xal_kind_join(al_car(Rt), al_car(Rf)), ("(if _h : " ++ Pc ++ " then " ++ al_cdr(Rt) ++ " else " ++ al_cdr(Rf) ++ ")"));
                            false -> nil
                        end
                end;
                false -> case (((Hd =:= 'let') orelse (Hd =:= 'par-let') orelse (Hd =:= 'let*')) andalso
                    (Len >= 2) andalso
                    al_truthy(xal_proper_list_p(al_car(Args)))) of
                    true -> SeqP = (Hd =:= 'let*'),
                    xal_let_ok_nil(
                        (info(xal_contract_let_binds(al_car(Args), Vt, Tsigs, Tenv, SeqP, nil, nil, Vt)))(),
                        begin
                            Pnames = al_at(info, 0),
                            Vstrs = al_at(info, 1),
                            Vt2 = al_at(info, 2),
                            Rbody = xal_contract_progn_term(al_cdr(Args), Vt2, Tsigs, Tenv, ExpectedK),
                            case (Rbody =:= nil orelse Rbody =:= []) of
                                true -> nil;
                                false -> case (al_truthy(SeqP) orelse (Pnames =:= nil orelse Pnames =:= []) orelse al_null(al_cdr(Pnames))) of
                                    true -> al_cons(al_car(Rbody), xal_typed_let_star_emit(Pnames, Vstrs, al_cdr(Rbody)));
                                    false -> al_cons(al_car(Rbody), xal_emit_par_let_temps(Pnames, Vstrs, al_cdr(Rbody), 0, nil))
                                end
                            end
                        end
                    );
                    false -> xal_contract_term_call(Hd, Args, Len, Vt, Tsigs, Tenv, ExpectedK, Vmap, Sop, Smap, Dmap)
                end
            end
        end
    end.

%% Resolve a constructor, structure operation, or declared function signature in a contract.
% local
xal_contract_term_call(Hd, Args, Len, Vt, Tsigs, Tenv, ExpectedK, Vmap, Sop, Smap, Dmap) ->
    case ((not (Vmap =:= nil orelse Vmap =:= [])) andalso maps:is_key(Hd, Vmap)) of
        true -> xal_contract_term_adt(Hd, Args, Len, Vt, Tsigs, Tenv, ExpectedK, Vmap, Smap, Dmap);
        false -> case ((not (Sop =:= nil orelse Sop =:= [])) andalso maps:is_key(Hd, Sop)) of
            true -> xal_contract_term_struct(Hd, Args, Len, Vt, Tsigs, Tenv, ExpectedK, Sop, Smap, Dmap);
            false -> case maps:is_key(Hd, Tsigs) of
                true -> Sig = maps:get(Hd, Tsigs, nil),
                Rk = al_at(Sig, 0),
                Pks = al_at(Sig, 1),
                Pvlens = al_at(Sig, 2),
                case (not al_truthy(xal_call_vlens_ok_p(Args, Pvlens, Vt, Tsigs))) of
                    true -> nil;
                    false ->
                        xal_let_ok_nil(
                            (ra(xal_contract_call_args(Args, Pks, Vt, Tsigs, Tenv, nil)))(),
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
                false -> xal_t18_expr_dispatch(Hd, Args, Len, Vt, Tsigs, Tenv, nil, ExpectedK, true)
            end
        end
    end.

%% Core contract term translator lowering arithmetic, vectors, structs, ADTs, and typed calls into Lean terms.
xal_contract_term_core(Expr, Vt, Tsigs, Tenv, ExpectedK) ->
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
                                true -> al_cons(K, xal_contract_var(Expr, Vt));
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
                                        Aop = xal_contract_arith_op(Hd),
                                        Fxop = xal_fx_bin_int_fn(Hd),
                                        Cop = xal_contract_cmp_prop_op(Hd),
                                        Vmap_1 = xal_tenv_vmap(Tenv),
                                        Sop = xal_tenv_sop(Tenv),
                                        Smap = xal_tenv_smap(Tenv),
                                        Dmap = xal_tenv_dmap(Tenv),
                                        case (not (Aop =:= nil orelse Aop =:= [])) of
                                            true -> case ((Aop =:= "Int.fdiv") orelse (Aop =:= "Int.fmod")) of
                                                true -> case ((not (Len =:= 2)) orelse (not al_truthy(xal_div_divisor_safe_p(al_nth(1, Args), Vt, nil)))) of
                                                    true -> nil;
                                                    false ->
                                                        xal_let_ok_nil(
                                                            (ir(xal_int_args_contract(Args, Vt, Tsigs, Tenv, nil, nil)))(),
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
                                                        true -> R = xal_contract_term(al_car(Args), Vt, Tsigs, Tenv, int),
                                                        case ((R =:= nil orelse R =:= []) orelse
                                                            (not (al_truthy(xaln_tag_p(R, int)) orelse al_truthy(xal_utd_int_p(al_car(R)))))) of
                                                            true -> nil;
                                                            false -> case (Aop =:= "-") of
                                                                true -> al_cons(int, ("(0 - " ++ al_cdr(R) ++ ")"));
                                                                false -> R
                                                            end
                                                        end;
                                                        false -> xal_let_ok_nil(
                                                            (ir(xal_int_args_contract(Args, Vt, Tsigs, Tenv, nil, nil)))(),
                                                            al_cons(xal_int_arith_kind(al_car(ir)), xal_int_arith_term(Aop, al_car(ir), al_cdr(ir)))
                                                        )
                                                    end
                                                end
                                            end;
                                            false -> case (not (Fxop =:= nil orelse Fxop =:= [])) of
                                                true -> case (not al_truthy(xal_fix61_expr_list_p(Args, Vt))) of
                                                    true -> nil;
                                                    false -> case ((Hd =:= 'fx-') andalso (Len =:= 1)) of
                                                        true -> R_1 = xal_contract_term(al_car(Args), Vt, Tsigs, Tenv, int),
                                                        case ((R_1 =:= nil orelse R_1 =:= []) orelse (not al_truthy(xaln_tag_p(R_1, int)))) of
                                                            true -> nil;
                                                            false -> al_cons(int, ("(aFxSubInt 0 " ++ al_cdr(R_1) ++ ")"))
                                                        end;
                                                        false -> case (((Hd =:= 'fx+') orelse (Hd =:= 'fx*')) andalso (Len =:= 1)) of
                                                            true -> R_2 = xal_contract_term(al_car(Args), Vt, Tsigs, Tenv, int),
                                                            case ((R_2 =:= nil orelse R_2 =:= []) orelse (not al_truthy(xaln_tag_p(R_2, int)))) of
                                                                true -> nil;
                                                                false -> al_cons(int, ("(aFxWrap " ++ al_cdr(R_2) ++ ")"))
                                                            end;
                                                            false -> case al_truthy(xal_fx_div_op_p(Hd)) of
                                                                true -> case ((not (Len =:= 2)) orelse (not al_truthy(xal_div_divisor_safe_p(al_nth(1, Args), Vt, true)))) of
                                                                    true -> nil;
                                                                    false ->
                                                                        xal_let_ok_nil(
                                                                            (rs(xal_contract_term_list(Args, Vt, Tsigs, Tenv, int, nil)))(),
                                                                            al_cons(int, xal_fold_left(Fxop, al_cdr(rs), al_car(rs)))
                                                                        )
                                                                end;
                                                                false -> case al_truthy(case al_truthy(xal_int_bin_only_op_p(Hd)) of
                                                                    true -> (Len =:= 2);
                                                                    false -> (Len >= 2)
                                                                end) of
                                                                    true -> xal_let_ok_nil(
                                                                        (rs(xal_contract_term_list(Args, Vt, Tsigs, Tenv, int, nil)))(),
                                                                        al_cons(int, xal_fold_left(Fxop, al_cdr(rs), al_car(rs)))
                                                                    );
                                                                    false -> nil
                                                                end
                                                            end
                                                        end
                                                    end
                                                end;
                                                false -> case (not (Cop =:= nil orelse Cop =:= [])) of
                                                    true -> P = xal_contract_prop(Expr, Vt, Tsigs, Tenv),
                                                    case (P =:= nil orelse P =:= []) of
                                                        true -> nil;
                                                        false -> al_cons(bool, ("(decide (" ++ P ++ "))"))
                                                    end;
                                                    false -> case ((Hd =:= 'and') orelse (Hd =:= 'or') orelse (Hd =:= 'not')) of
                                                        true -> P_1 = xal_contract_prop(Expr, Vt, Tsigs, Tenv),
                                                        Ko = case (Hd =:= 'not') of
                                                            true -> [true | [bool]];
                                                            false -> xal_contract_bool_operands(Args, Vt, Tsigs, Tenv, nil)
                                                        end,
                                                        case ((P_1 =:= nil orelse P_1 =:= []) orelse al_null(al_car(Ko))) of
                                                            true -> nil;
                                                            false ->
                                                                al_cons(case (Hd =:= 'not') of
    true -> bool;
    false -> xal_andor_kind(Hd, al_cdr(Ko))
end, ("(decide (" ++ P_1 ++ "))"))
                                                        end;
                                                        false -> xal_contract_term_i64_vectors(Hd, Args, Len, Vt, Tsigs, Tenv, ExpectedK, Vmap_1, Sop, Smap, Dmap)
                                                    end
                                                end
                                            end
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

%% Translates a list of contract predicates into Lean `Prop` strings without threading refinements between siblings.
xal_contract_prop_list(Args, Vt, Tsigs, Tenv, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            P = xal_contract_prop(al_car(Args), Vt, Tsigs, Tenv),
            case (P =:= nil orelse P =:= []) of
                true -> [nil];
                false -> xal_contract_prop_list(al_cdr(Args), Vt, Tsigs, Tenv, al_cons(P, Acc))
            end
    end.

%% Translates a conjunction of contract predicates left-to-right, threading earlier facts into `vt` for later conjuncts.
xal_contract_prop_and_list(Args, Vt, Tsigs, Tenv, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            P = xal_contract_prop(al_car(Args), Vt, Tsigs, Tenv),
            case (P =:= nil orelse P =:= []) of
                true -> [nil];
                false ->
                    xal_contract_prop_and_list(
                        al_cdr(Args),
                        xal_vt_add_nz_from_pred(al_car(Args), Vt),
                        Tsigs,
                        Tenv,
                        al_cons(P, Acc)
                    )
            end
    end.

%% Emits contract `and` via nested dependent `if _h : ... then ... else False` when later clauses call typed functions.
xal_contract_prop_and_dep(Args, Vt, Tsigs, Tenv) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> "True";
        false -> case al_null(al_cdr(Args)) of
            true -> xal_contract_prop(al_car(Args), Vt, Tsigs, Tenv);
            false -> P1 = xal_contract_prop(al_car(Args), Vt, Tsigs, Tenv),
            case (P1 =:= nil orelse P1 =:= []) of
                true -> nil;
                false ->
                    Vt1 = xal_vt_add_nz_from_pred(al_car(Args), Vt),
                    P2 = xal_contract_prop_and_dep(al_cdr(Args), Vt1, Tsigs, Tenv),
                    case (P2 =:= nil orelse P2 =:= []) of
                        true -> nil;
                        false -> ("(if _h : " ++ P1 ++ " then " ++ P2 ++ " else False)")
                    end
            end
        end
    end.

%% Emits contract `or` via nested dependent `if _h : ... then True else ...` so negated earlier clauses refine later calls.
xal_contract_prop_or_dep(Args, Vt, Tsigs, Tenv) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> "False";
        false -> case al_null(al_cdr(Args)) of
            true -> xal_contract_prop(al_car(Args), Vt, Tsigs, Tenv);
            false -> P1 = xal_contract_prop(al_car(Args), Vt, Tsigs, Tenv),
            case (P1 =:= nil orelse P1 =:= []) of
                true -> nil;
                false ->
                    Vt1 = xal_vt_add_nz_from_pred(['not', al_car(Args)], Vt),
                    P2 = xal_contract_prop_or_dep(al_cdr(Args), Vt1, Tsigs, Tenv),
                    case (P2 =:= nil orelse P2 =:= []) of
                        true -> nil;
                        false -> ("(if _h : " ++ P1 ++ " then True else " ++ P2 ++ ")")
                    end
            end
        end
    end.

%% Translates a boolean contract formula (`requires`/`ensures`) into a Lean 4 `Prop` expression.
xal_contract_prop(Expr, Vt, Tsigs, Tenv) ->
    case (Expr =:= true) of
        true -> "True";
        false -> case (Expr =:= nil orelse Expr =:= []) of
            true -> "False";
            false -> case is_atom(Expr) of
                true -> K = maps:get(Expr, Vt, nil),
                case ((K =:= bool) orelse (K =:= tbool)) of
                    true -> (xal_contract_var(Expr, Vt) ++ " = true");
                    false -> nil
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
                            Cop = xal_contract_cmp_prop_op(Hd),
                            case (Hd =:= '__xal_t18_all') of
                                true -> xal_t18_all_prop(Args, Vt, Tsigs, Tenv);
                                false -> case (Hd =:= '__xal_t18_rec') of
                                    true -> xal_t18_rec_prop(Args, Vt, Tsigs, Tenv);
                                    false -> case ((Hd =:= null) andalso (Len =:= 1)) of
                                        true -> R = xal_contract_term(al_car(Args), Vt, Tsigs, Tenv, nil),
                                        case (R =:= nil orelse R =:= []) of
                                            true -> nil;
                                            false -> case (al_pairp(al_car(R)) andalso (al_car(al_car(R)) =:= rlist)) of
                                                true -> ("(" ++ al_cdr(R) ++ " = AVal.nil)");
                                                false -> case al_truthy(xal_list_kind_p(al_car(R))) of
                                                    true -> ("(" ++ al_cdr(R) ++ ").isEmpty = true");
                                                    false -> case al_truthy(xal_opt_kind_p(al_car(R))) of
                                                        true -> ("(" ++ al_cdr(R) ++ ").isNone = true");
                                                        false -> nil
                                                    end
                                                end
                                            end
                                        end;
                                        false -> case (not (Cop =:= nil orelse Cop =:= [])) of
                                            true -> case ((not (Len =:= 2)) orelse
                                                (al_truthy(xal_fx_cmp_op_p(Hd)) andalso (not al_truthy(xal_fix61_expr_list_p(Args, Vt))))) of
                                                true -> nil;
                                                false ->
                                                    R0a = xal_contract_term(al_nth(0, Args), Vt, Tsigs, Tenv, nil),
                                                    R1 = case (not (R0a =:= nil orelse R0a =:= [])) of
                                                        true -> xal_contract_term(al_nth(1, Args), Vt, Tsigs, Tenv, al_car(R0a));
                                                        false -> xal_contract_term(al_nth(1, Args), Vt, Tsigs, Tenv, nil)
                                                    end,
                                                    R0 = case ((R0a =:= nil orelse R0a =:= []) andalso (not (R1 =:= nil orelse R1 =:= []))) of
                                                        true -> xal_contract_term(al_nth(0, Args), Vt, Tsigs, Tenv, al_car(R1));
                                                        false -> R0a
                                                    end,
                                                    case ((not (R0 =:= nil orelse R0 =:= [])) andalso
                                                        (not (R1 =:= nil orelse R1 =:= [])) andalso
                                                        al_truthy(case ((Hd =:= eq) orelse (Hd =:= equal)) of
                                                            true ->
                                                                case xal_t12_sym_cmp_ok_p(al_car(R0), al_car(R1)) of
                                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                    _ ->
                                                                        case (al_car(R0) =:= al_car(R1)) of
                                                                            true ->
                                                                                xal_comparison_kind_p(Hd, al_car(R0), Tenv);
                                                                            false -> nil
                                                                        end
                                                                end;
                                                            false ->
                                                                case xal_int_operand_pair_ok_p(al_car(R0), al_car(R1), xal_fx_cmp_op_p(Hd)) of
                                                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                    _ ->
                                                                        case (al_car(R0) =:= al_car(R1)) of
                                                                            true ->
                                                                                xal_t21a_nt_cmp_kind_p(Hd, al_car(R0), Tenv);
                                                                            false -> nil
                                                                        end
                                                                end
                                                        end)) of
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
                                                            (S0 ++ " " ++ Cop ++ " " ++ S1);
                                                        false -> nil
                                                    end
                                            end;
                                            false -> case (((Hd =:= 'let') orelse (Hd =:= 'par-let') orelse (Hd =:= 'let*')) andalso
                                                (Len >= 2) andalso
                                                al_truthy(xal_proper_list_p(al_car(Args)))) of
                                                true -> SeqP = (Hd =:= 'let*'),
                                                xal_let_ok_nil(
                                                    (info(xal_contract_let_binds(al_car(Args), Vt, Tsigs, Tenv, SeqP, nil, nil, Vt)))(),
                                                    begin
                                                        Pnames = al_at(info, 0),
                                                        Vstrs = al_at(info, 1),
                                                        Vt2 = al_at(info, 2),
                                                        Pbody = xal_contract_progn_prop(al_cdr(Args), Vt2, Tsigs, Tenv),
                                                        case (Pbody =:= nil orelse Pbody =:= []) of
                                                            true -> nil;
                                                            false -> case (al_truthy(SeqP) orelse (Pnames =:= nil orelse Pnames =:= []) orelse al_null(al_cdr(Pnames))) of
                                                                true -> xal_typed_let_star_emit(Pnames, Vstrs, Pbody);
                                                                false -> xal_emit_par_let_temps(Pnames, Vstrs, Pbody, 0, nil)
                                                            end
                                                        end
                                                    end
                                                );
                                                false -> case (Hd =:= 'and') of
                                                    true -> case (Len =:= 0) of
                                                        true -> "True";
                                                        false -> case (Len =:= 1) of
                                                            true -> xal_contract_prop(al_car(Args), Vt, Tsigs, Tenv);
                                                            false -> case al_truthy(xal_expr_has_tsigs_call_p(al_cdr(Args), Tsigs)) of
                                                                true -> xal_contract_prop_and_dep(Args, Vt, Tsigs, Tenv);
                                                                false -> xal_let_ok_nil(
                                                                    (ps(xal_contract_prop_and_list(Args, Vt, Tsigs, Tenv, nil)))(),
                                                                    xal_fold_infix("∧", al_cdr(ps), al_car(ps))
                                                                )
                                                            end
                                                        end
                                                    end;
                                                    false -> case (Hd =:= 'or') of
                                                        true -> case (Len =:= 0) of
                                                            true -> "False";
                                                            false -> case (Len =:= 1) of
                                                                true -> xal_contract_prop(al_car(Args), Vt, Tsigs, Tenv);
                                                                false -> case al_truthy(xal_expr_has_tsigs_call_p(al_cdr(Args), Tsigs)) of
                                                                    true -> xal_contract_prop_or_dep(Args, Vt, Tsigs, Tenv);
                                                                    false -> xal_let_ok_nil(
                                                                        (ps(xal_contract_prop_list(Args, Vt, Tsigs, Tenv, nil)))(),
                                                                        xal_fold_infix("∨", al_cdr(ps), al_car(ps))
                                                                    )
                                                                end
                                                            end
                                                        end;
                                                        false -> case (Hd =:= 'not') of
                                                            true -> case (not (Len =:= 1)) of
                                                                true -> nil;
                                                                false ->
                                                                    P = xal_contract_prop(al_car(Args), Vt, Tsigs, Tenv),
                                                                    case (P =:= nil orelse P =:= []) of
                                                                        true -> nil;
                                                                        false -> ("(¬ (" ++ P ++ "))")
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
                                                                        Lv = xal_contract_var(V, Vt),
                                                                        ENone = case al_truthy(NullThen) of
                                                                            true -> al_nth(1, Args);
                                                                            false -> al_nth(2, Args)
                                                                        end,
                                                                        ESome = case al_truthy(NullThen) of
                                                                            true -> al_nth(2, Args);
                                                                            false -> al_nth(1, Args)
                                                                        end,
                                                                        Pn = xal_contract_prop(ENone, Vt, Tsigs, Tenv),
                                                                        Ps = xal_contract_prop(ESome, al_put(Vt, V, Ik), Tsigs, Tenv),
                                                                        case ((not (Pn =:= nil orelse Pn =:= [])) andalso (not (Ps =:= nil orelse Ps =:= []))) of
                                                                            true -> ("(match " ++ Lv ++ " with | none => " ++ Pn ++ " | some " ++ Lv ++ " => " ++ Ps ++ ")");
                                                                            false -> nil
                                                                        end;
                                                                    false ->
                                                                        Pc = xal_contract_prop(CondE, Vt, Tsigs, Tenv),
                                                                        VtT = xal_vt_add_nz_from_pred(CondE, Vt),
                                                                        VtF = xal_vt_add_nz_from_pred(['not', CondE], Vt),
                                                                        Pt = xal_contract_prop(al_nth(1, Args), VtT, Tsigs, Tenv),
                                                                        Pf = xal_contract_prop(al_nth(2, Args), VtF, Tsigs, Tenv),
                                                                        case ((not (Pc =:= nil orelse Pc =:= [])) andalso
                                                                            (not (Pt =:= nil orelse Pt =:= [])) andalso
                                                                            (not (Pf =:= nil orelse Pf =:= []))) of
                                                                            true -> ("(if _h : " ++ Pc ++ " then " ++ Pt ++ " else " ++ Pf ++ ")");
                                                                            false -> nil
                                                                        end
                                                                end;
                                                                false -> Rt = xal_contract_term(Expr, Vt, Tsigs, Tenv, bool),
                                                                case al_truthy(xal_boolish_p(Rt)) of
                                                                    true -> (al_cdr(Rt) ++ " = true");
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
    end.

%% Emits `(_h_reqN : Prop)` hypothesis binders for a `<name>_spec` theorem while threading preconditions into `vt`.
xal_contract_req_params(Reqs, Idx, Vt, Tsigs, Tenv, Acc) ->
    case (Reqs =:= nil orelse Reqs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            P = xal_contract_prop(al_car(Reqs), Vt, Tsigs, Tenv),
            case (P =:= nil orelse P =:= []) of
                true -> [nil];
                false ->
                    xal_contract_req_params(
                        al_cdr(Reqs),
                        al_wrap((Idx + 1)),
                        xal_vt_add_nz_from_pred(al_car(Reqs), Vt),
                        Tsigs,
                        Tenv,
                        al_cons(("(_h_req" ++ al_str(Idx) ++ " : " ++ P ++ ")"), Acc)
                    )
            end
    end.

%% Emits auto-discharged `(_h_reqN : Prop := by ...)` precondition binders on recursive/contracted `_typed` functions.
xal_rec_req_binders(Reqs, Idx, Vt, Tsigs, Tenv, Acc) ->
    case (Reqs =:= nil orelse Reqs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            P = xal_contract_prop(al_car(Reqs), Vt, Tsigs, Tenv),
            case (P =:= nil orelse P =:= []) of
                true -> [nil];
                false ->
                    xal_rec_req_binders(
                        al_cdr(Reqs),
                        al_wrap((Idx + 1)),
                        xal_vt_add_nz_from_pred(al_car(Reqs), Vt),
                        Tsigs,
                        Tenv,
                        al_cons(("(_h_req" ++ al_str(Idx) ++ " : " ++ P ++ " := " ++ xal_t18_req_tac(Tenv) ++ ")"), Acc)
                    )
            end
    end.

%% Generates the ordered list of `_h_req0`, `_h_req1`, ... hypothesis names passed to a `_typed` call in its spec theorem.
xal_rec_req_names(Reqs, Idx, Acc) ->
    case (Reqs =:= nil orelse Reqs =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_rec_req_names(al_cdr(Reqs), al_wrap((Idx + 1)), al_cons(("_h_req" ++ al_str(Idx)), Acc))
    end.

%% Formats encoded Lean parameter variable names separated by spaces for function application.
xal_fmt_param_names(Params, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> xal_join(lists:reverse(Acc), " ");
        false -> xal_fmt_param_names(al_cdr(Params), al_cons(xal_lean_var(al_car(Params)), Acc))
    end.

%% Iteratively checks whether any expression in a worklist mentions a target symbol (e.g. `result` in `ensures`).
xal_expr_mentions_sym_work(Work, Target) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> nil;
        false ->
            Cur = al_car(Work),
            Rem = al_cdr(Work),
            case is_atom(Cur) of
                true -> case (Cur =:= Target) of
                    true -> true;
                    false -> xal_expr_mentions_sym_work(Rem, Target)
                end;
                false -> case (is_list(Cur) andalso Cur =/= []) of
                    true -> xal_expr_mentions_sym_work([al_car(Cur) | al_cons(al_cdr(Cur), Rem)], Target);
                    false -> xal_expr_mentions_sym_work(Rem, Target)
                end
            end
    end.

%% Collects transitive non-recursive `_typed` callees so non-recursive spec theorems can unfold them via `dsimp only`.
xal_collect_typed_callees_loop(Work, Cg, Nf, Tsigs, Visited, Acc) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Cur = al_car(Work),
            Rem = al_cdr(Work),
            case maps:is_key(Cur, Visited) of
                true -> xal_collect_typed_callees_loop(Rem, Cg, Nf, Tsigs, Visited, Acc);
                false ->
                    Visited1 = al_put(Visited, Cur, true),
                    Callees = maps:get(Cur, Cg, nil),
                    Work1 = xal_append_fast(Callees, Rem),
                    Acc1 = case (maps:is_key(Cur, Tsigs) andalso (not maps:is_key(Cur, Nf))) of
                        true -> al_cons((xal_lean_ident(Cur) ++ "_typed"), Acc);
                        false -> Acc
                    end,
                    xal_collect_typed_callees_loop(Work1, Cg, Nf, Tsigs, Visited1, Acc1)
            end
    end.

%% Builds a chain of guarded per-callee `(try unfold <c> at *);` tactic fragments in O(N) time.
% local
% -spec xal_fmt_try_unfolds_loop(xal_strlist(), any()) -> string().
xal_fmt_try_unfolds_loop(Callees, Acc) ->
    case (Callees =:= nil orelse Callees =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xal_fmt_try_unfolds_loop(
                al_cdr(Callees),
                al_cons(("(try unfold " ++ al_car(Callees) ++ " at *); "), Acc)
            )
    end.

%% Builds a chain of guarded per-callee `(try unfold <c> at *);` tactic fragments.
%% `unfold` in Lean 4 is strict and aborts when any listed identifier is absent from
%% the goal, so we must guard each callee individually (a helper called only inside
%% `(requires ...)` lives in `_h_req*` hypotheses, not the goal; `at *` reaches them).
% local
% -spec xal_fmt_try_unfolds(xal_strlist(), string()) -> string().
xal_fmt_try_unfolds(Callees, Acc) ->
    case (Callees =:= nil orelse Callees =:= []) of
        true -> Acc;
        false -> (Acc ++ xal_fmt_try_unfolds_loop(Callees, nil))
    end.

%% Wave-T11 `i64 <: int` widening: reports whether any type in a list is the fix61-ranged `i64`/`fixnum`.
xal_any_i64_type_p(Tys) ->
    case (not (is_list(Tys) andalso Tys =/= [])) of
        true -> nil;
        false -> case al_truthy(xal_i64_type_p(al_car(Tys))) of
            true -> true;
            false -> xal_any_i64_type_p(al_cdr(Tys))
        end
    end.

%% Reports whether any type in a list is the exact arbitrary-precision `int`.
xal_any_int_exact_type_p(Tys) ->
    case (not (is_list(Tys) andalso Tys =/= [])) of
        true -> nil;
        false -> case al_truthy(xal_int_exact_type_p(al_car(Tys))) of
            true -> true;
            false -> xal_any_int_exact_type_p(al_cdr(Tys))
        end
    end.

%% True exactly where a function widens `i64` into an exact `int` position (an `i64` parameter together with
%% an exact `int` parameter or return type), the only signatures that need the widened fix61 range facts.
xal_widens_i64_to_int_p(Ptypes, RetTy) ->
    case al_truthy(xal_any_i64_type_p(Ptypes)) of
        true ->
            case xal_int_exact_type_p(RetTy) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xal_any_int_exact_type_p(Ptypes)
            end;
        false -> nil
    end.

%% Emits `(_h_fix61_N : -2^60 <= x /\ x <= 2^60-1)` hypothesis binders carrying each `i64` parameter's runtime
%% range into a `_spec` theorem, so a value widened to the exact `int` keeps its fix61 bounds.  The runtime
%% `aIn61` parameter guard rejects every out-of-range argument before the body runs, so the hypothesis holds
%% on exactly the runs the partial-correctness statement is about.
xal_fix61_spec_binders(Params, Ptypes, Idx, Acc) ->
    case ((Params =:= nil orelse Params =:= []) orelse (not (is_list(Ptypes) andalso Ptypes =/= []))) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Params),
            Ty = al_car(Ptypes),
            xal_fix61_spec_binders(
                al_cdr(Params),
                al_cdr(Ptypes),
                al_wrap((Idx + 1)),
                case al_truthy(xal_i64_type_p(Ty)) of
                    true -> al_cons(("(_h_fix61_" ++ al_str(Idx) ++ " : -1152921504606846976 ≤ " ++ xal_lean_var(P) ++ " ∧ " ++ xal_lean_var(P) ++ " ≤ 1152921504606846975)"), Acc);
                    false -> Acc
                end
            )
    end.

%% Emits a Lean `<name>_spec` theorem (plus `#print axioms`) proving a function's `ensures` contract under its length, record, and `requires` hypotheses.
xal_try_emit_spec_theorem(Lname, Nm, Params, Pkinds, Ptypes, RetTy, Vfacts, Rfacts, Reqs, Ens, RetK, Vt0, Tsigs, Tenv, Cg, Nf, IsRec, HasReqs) ->
    case (Ens =:= nil orelse Ens =:= []) of
        true -> "";
        false ->
            Rparams = xal_contract_req_params(Reqs, 0, Vt0, Tsigs, Tenv, nil),
            case al_null(al_car(Rparams)) of
                true -> "";
                false ->
                    ResBinder = "__xal_result",
                    LetBinder = case al_truthy(xal_expr_mentions_sym_work(Ens, result)) of
                        true -> ResBinder;
                        false -> "_"
                    end,
                    VtReq = xal_vt_add_nz_from_preds(Reqs, Vt0),
                    VtEns = al_put(xal_vt_put_var(VtReq, result, RetK), 8, ResBinder),
                    EpRes = xal_contract_prop_list(Ens, VtEns, Tsigs, Tenv, nil),
                    case al_null(al_car(EpRes)) of
                        true -> "";
                        false ->
                            Eprops = al_cdr(EpRes),
                            EnsProp = case al_null(al_cdr(Eprops)) of
                                true -> al_car(Eprops);
                                false -> xal_fold_infix("∧", al_cdr(Eprops), al_car(Eprops))
                            end,
                            Tpstr = xal_fmt_typed_params_loop(Params, Pkinds, nil),
                            Vlstrs = xal_vlen_spec_binders(Vfacts, 0, nil),
                            Rcstrs = xal_t18_rec_spec_binders(Rfacts, 0, nil),
                            Fixstrs = case (al_truthy(xal_widens_i64_to_int_p(Ptypes, RetTy)) orelse
                                al_truthy(xal_t18_needs_fix61_p(Ptypes, RetTy, xal_tenv_rmap(Tenv)))) of
                                true -> xal_fix61_spec_binders(Params, Ptypes, 0, nil);
                                false -> nil
                            end,
                            Rstrs = xal_append_fast(Vlstrs, xal_append_fast(Rcstrs, xal_append_fast(al_cdr(Rparams), Fixstrs))),
                            AllBinders = case (Rstrs =:= nil orelse Rstrs =:= []) of
                                true -> Tpstr;
                                false -> case (al_len(Tpstr) =:= 0) of
                                    true -> xal_join(Rstrs, " ");
                                    false -> (Tpstr ++ " " ++ xal_join(Rstrs, " "))
                                end
                            end,
                            Pnames = xal_fmt_param_names(Params, nil),
                            Vlnames = xal_vlen_arg_names(Vfacts, 0, nil),
                            Rcnames = xal_t18_rec_arg_names(Rfacts, 0, nil),
                            Reqnames = case al_truthy(HasReqs) of
                                true -> xal_rec_req_names(Reqs, 0, nil);
                                false -> nil
                            end,
                            Rnames = xal_join(xal_append_fast(Vlnames, xal_append_fast(Rcnames, Reqnames)), " "),
                            CallArgs = case ((al_len(Pnames) =:= 0) andalso (al_len(Rnames) =:= 0)) of
                                true -> "";
                                false -> case (al_len(Pnames) =:= 0) of
                                    true -> Rnames;
                                    false -> case (al_len(Rnames) =:= 0) of
                                        true -> Pnames;
                                        false -> (Pnames ++ " " ++ Rnames)
                                    end
                                end
                            end,
                            CallRhs = case (al_len(CallArgs) =:= 0) of
                                true -> (Lname ++ "_typed");
                                false -> (Lname ++ "_typed " ++ CallArgs)
                            end,
                            SigBinders = case (al_len(AllBinders) =:= 0) of
                                true -> "";
                                false -> (" " ++ AllBinders)
                            end,
                            UnfoldCallees = case (al_truthy(IsRec) orelse (Cg =:= nil orelse Cg =:= [])) of
                                true -> [(Lname ++ "_typed")];
                                false ->
                                    CExtra = xal_collect_calls_loop(xal_append_fast(Reqs, Ens), Tsigs, nil),
                                    xal_collect_typed_callees_loop(
                                        xal_append_fast(maps:get(Nm, Cg, nil), CExtra),
                                        Cg,
                                        Nf,
                                        Tsigs,
                                        al_put(#{}, Nm, true),
                                        [(Lname ++ "_typed")]
                                    )
                            end,
                            Gargs = xal_t18_grind_args(Tenv),
                            ProofTac = case al_truthy(IsRec) of
                                true -> ("  fun_induction " ++ CallRhs ++ " <;> (try simp_all +zetaDelta) <;>\n" ++ "    (repeat (first | rfl | omega | apply And.intro | (split <;> try dsimp only) | simp_all +zetaDelta | (simp only [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega) | (apply Int.mul_pos <;> omega) | (apply Int.mul_nonneg <;> omega) | decide | grind [" ++ Gargs ++ "]));\n" ++ "    all_goals (try omega); all_goals (try (simp_all +zetaDelta; omega)); all_goals (try decide); all_goals (try grind [" ++ Gargs ++ "])\n");
                                false -> ("  " ++ xal_fmt_try_unfolds(UnfoldCallees, "") ++ "\n" ++ "    first\n" ++ "    | rfl\n" ++ "    | omega\n" ++ "    | (simp only [aFxWrap, aFxModVal, aFxHalf] at *; omega)\n" ++ "    | (simp only [aFxWrap, aFxModVal, aFxHalf]; decide)\n" ++ "    | grind (splits := 32)\n" ++ "    | grind [" ++ Gargs ++ "]\n" ++ "    | (dsimp only; grind [aFxWrap_of_bounds, aFxWrap_aFxMulInt, aFxWrap_aFxAddInt, aFxWrap_aFxSubInt, aFxWrap_aFxDivInt, aFxAddInt, aFxSubInt, aFxMulInt_of_small])\n" ++ "    | ((repeat (first | rfl | omega | apply And.intro | (split <;> try dsimp only) | simp_all | (simp only [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega) | (apply Int.mul_pos <;> omega) | (apply Int.mul_nonneg <;> omega) | decide | grind [" ++ Gargs ++ "]));\n" ++ "       all_goals (try omega); all_goals (try (simp_all; omega)); all_goals (try decide); all_goals (try grind [" ++ Gargs ++ "]))\n")
                            end,
                            ("set_option linter.unusedSimpArgs false in\n" ++ "theorem " ++ Lname ++ "_spec" ++ SigBinders ++ " :\n" ++ "    let " ++ LetBinder ++ " := " ++ CallRhs ++ "\n" ++ "    " ++ EnsProp ++ " := by\n" ++ ProofTac ++ "#print axioms " ++ Lname ++ "_spec\n\n")
                    end
            end
    end.

%% Emits a `@[simp] private theorem __xal_vlen_<name>` recording the exact return length of a non-recursive length-indexed vector helper.
% local
xal_try_emit_vlen_theorem(Lname, Nm, Params, Pkinds, Vfacts, Reqs, RetVlen, Vt0, Tsigs, Tenv, Cg, Nf, HasReqs) ->
    Rparams = xal_contract_req_params(Reqs, 0, Vt0, Tsigs, Tenv, nil),
    case al_null(al_car(Rparams)) of
        true -> "";
        false ->
            Tpstr = xal_fmt_typed_params_loop(Params, Pkinds, nil),
            Vlstrs = xal_vlen_spec_binders(Vfacts, 0, nil),
            Rstrs = xal_append_fast(Vlstrs, al_cdr(Rparams)),
            AllBinders = case (Rstrs =:= nil orelse Rstrs =:= []) of
                true -> Tpstr;
                false -> case (al_len(Tpstr) =:= 0) of
                    true -> xal_join(Rstrs, " ");
                    false -> (Tpstr ++ " " ++ xal_join(Rstrs, " "))
                end
            end,
            Pnames = xal_fmt_param_names(Params, nil),
            Vlnames = xal_vlen_arg_names(Vfacts, 0, nil),
            Reqnames = case al_truthy(HasReqs) of
                true -> xal_rec_req_names(Reqs, 0, nil);
                false -> nil
            end,
            Rnames = xal_join(xal_append_fast(Vlnames, Reqnames), " "),
            CallArgs = case ((al_len(Pnames) =:= 0) andalso (al_len(Rnames) =:= 0)) of
                true -> "";
                false -> case (al_len(Pnames) =:= 0) of
                    true -> Rnames;
                    false -> case (al_len(Rnames) =:= 0) of
                        true -> Pnames;
                        false -> (Pnames ++ " " ++ Rnames)
                    end
                end
            end,
            CallRhs = case (al_len(CallArgs) =:= 0) of
                true -> (Lname ++ "_typed");
                false -> (Lname ++ "_typed " ++ CallArgs)
            end,
            SigBinders = case (al_len(AllBinders) =:= 0) of
                true -> "";
                false -> (" " ++ AllBinders)
            end,
            UnfoldCallees = case (Cg =:= nil orelse Cg =:= []) of
                true -> [(Lname ++ "_typed")];
                false ->
                    xal_collect_typed_callees_loop(
                        maps:get(Nm, Cg, nil),
                        Cg,
                        Nf,
                        Tsigs,
                        al_put(#{}, Nm, true),
                        [(Lname ++ "_typed")]
                    )
            end,
            ("set_option linter.unusedSimpArgs false in\n" ++ "@[simp] private theorem __xal_vlen_" ++ Lname ++ SigBinders ++ " :\n" ++ "    (" ++ CallRhs ++ ").length = " ++ al_str(RetVlen) ++ " := by\n" ++ "  dsimp only [" ++ xal_join(UnfoldCallees, ", ") ++ "]; repeat (first | rfl | (split <;> try dsimp only) | omega | simp_all)\n\n")
    end.

%% Translates a single `decreases` expression into a Lean well-founded termination measure (`.toNat` or `sizeOf`).
xal_dec_atom(Expr, Vt, Tsigs, Tenv) ->
    R = xal_typed_expr(Expr, Vt, Tsigs, Tenv, nil, nil),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false ->
            K = al_car(R),
            S = al_cdr(R),
            case (K =:= int) of
                true -> case is_number(Expr) of
                    true -> ("Int.toNat " ++ S);
                    false -> (S ++ ".toNat")
                end;
                false -> case ((K =:= i64vec) orelse
                    (K =:= i32vec) orelse
                    (K =:= u8vec) orelse
                    (K =:= f32vec) orelse
                    (K =:= f64vec) orelse
                    (K =:= bvec) orelse
                    al_truthy(xal_list_kind_p(K)) orelse
                    ((is_list(K) andalso K =/= []) andalso al_truthy(xaln_tag_p(K, data)))) of
                    true -> ("sizeOf " ++ S);
                    false -> nil
                end
            end
    end.

%% `(>= m 0)` obligations for every int-kinded `decreases` measure (list/vector/ADT sizes are never negative).
xal_dec_nonneg_obligations(Decs, Vt, Tsigs, Tenv, Acc) ->
    case (Decs =:= nil orelse Decs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            R = xal_typed_expr(al_car(Decs), Vt, Tsigs, Tenv, nil, nil),
            xal_dec_nonneg_obligations(
                al_cdr(Decs),
                Vt,
                Tsigs,
                Tenv,
                case ((not (R =:= nil orelse R =:= [])) andalso (al_car(R) =:= int)) of
                    true -> al_cons(['>=', al_car(Decs), 0], Acc);
                    false -> Acc
                end
            )
    end.

%% Translates all expressions in a `(decreases ...)` clause into Lean termination measure components.
xal_dec_list(Decs, Vt, Tsigs, Tenv, Acc) ->
    case (Decs =:= nil orelse Decs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            A = xal_dec_atom(al_car(Decs), Vt, Tsigs, Tenv),
            case (A =:= nil orelse A =:= []) of
                true -> [nil];
                false -> xal_dec_list(al_cdr(Decs), Vt, Tsigs, Tenv, al_cons(A, Acc))
            end
    end.

%% Emits Lean `termination_by` and `decreasing_by` clauses from a function's `decreases` measure expressions.
xal_emit_termination_by(Decs, Vt, Tsigs, Tenv) ->
    xal_let_ok_nil(
        (ms(xal_dec_list(Decs, Vt, Tsigs, Tenv, nil)))(),
        case (ms =:= nil orelse ms =:= []) of
            true -> nil;
            false ->
                Meas = case al_null(al_cdr(ms)) of
                    true -> al_car(ms);
                    false -> ("(" ++ xal_join(ms, ", ") ++ ")")
                end,
                ("\ntermination_by " ++ Meas ++ "\ndecreasing_by all_goals (try simp_wf); first | omega | simp_all | (simp_all; omega)")
        end
    ).

%% Checks whether any parameter has an inductive `data` type, enabling structural recursion without `decreases`.
xal_has_data_param_p(Pkinds) ->
    case (Pkinds =:= nil orelse Pkinds =:= []) of
        true -> nil;
        false ->
            K = al_car(Pkinds),
            case ((is_list(K) andalso K =/= []) andalso al_truthy(xaln_tag_p(K, data))) of
                true -> true;
                false -> xal_has_data_param_p(al_cdr(Pkinds))
            end
    end.

%% Removes a list of shadowed type-parameter symbols from a struct/data declaration map.
xal_map_del_syms(M, Syms) ->
    case ((Syms =:= nil orelse Syms =:= []) orelse (M =:= nil orelse M =:= [])) of
        true -> M;
        false ->
            xal_map_del_syms(
                case maps:is_key(al_car(Syms), M) of
                    true -> maps:remove(al_car(Syms), M);
                    false -> M
                end,
                al_cdr(Syms)
            )
    end.

%% Extracts a `{fn-sym -> (ret-len . param-vlens)}` map from `tsigs` for return-length propagation in `vt` key 14.
% local
xal_tsigs_ret_vlens_loop(Ks, Tsigs, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            Sig = maps:get(K, Tsigs, nil),
            Vl = al_at(Sig, 3),
            xal_tsigs_ret_vlens_loop(
                al_cdr(Ks),
                Tsigs,
                case (Vl =:= nil orelse Vl =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, K, al_cons(Vl, al_at(Sig, 2)))
                end
            )
    end.

%% Extracts the set of `tsigs` functions declared to return `i64` for `vt` key 15: their results are runtime
%% range-guarded fixnums, so an `fx*` operand may be a call to one.  A function declared `-> int` shares the
%% `'int` KIND but returns an EXACT integer with no 61-bit guard, so entry 4 of its signature marks it exact
%% and it is excluded here.
% local
xal_tsigs_fix61_fns_loop(Ks, Tsigs, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            Sig = maps:get(K, Tsigs, nil),
            xal_tsigs_fix61_fns_loop(
                al_cdr(Ks),
                Tsigs,
                case ((al_at(Sig, 0) =:= int) andalso (not al_truthy(xal_tsig_ret_exact_p(Sig)))) of
                    true -> al_put(Acc, K, true);
                    false -> Acc
                end
            )
    end.

%% True when a `tsigs` entry records an exact arbitrary-precision `int` return type.
% local
xal_tsig_ret_exact_p(Sig) ->
    ((al_len(Sig) >= 5) andalso (not al_null(al_at(Sig, 4)))).

%% Build the `(fn-vlens . fn-fix61)` incremental cache once from an existing `tsigs` map.
% local
xal_tsigs_make_cache(Tsigs) ->
    case ((Tsigs =:= nil orelse Tsigs =:= []) orelse (al_len(Tsigs) =:= 0)) of
        true -> al_cons(#{}, #{});
        false ->
            Ks = maps:keys(Tsigs),
            al_cons(xal_tsigs_ret_vlens_loop(Ks, Tsigs, #{}), xal_tsigs_fix61_fns_loop(Ks, Tsigs, #{}))
    end.

%% Update the `(fn-vlens . fn-fix61)` cache in O(1) when one new typed signature is registered.
% local
xal_tsigs_cache_add(Cache, Nm, Sig) ->
    Vl = al_at(Sig, 3),
    Vlens = case (Vl =:= nil orelse Vl =:= []) of
        true -> al_car(Cache);
        false -> al_put(al_car(Cache), Nm, al_cons(Vl, al_at(Sig, 2)))
    end,
    Fix61 = case ((al_at(Sig, 0) =:= int) andalso (not al_truthy(xal_tsig_ret_exact_p(Sig)))) of
        true -> al_put(al_cdr(Cache), Nm, true);
        false -> al_cdr(Cache)
    end,
    al_cons(Vlens, Fix61).

%% Emits a native `<name>_typed` companion using pre-indexed `tcache = (fn-vlens . fn-fix61)` in O(1) per defun.
% local
xal_try_emit_typed_defun_c(D, Tsigs, Tcache, Tenv, Cg, Nf, IsRec, InMutual) ->
    Nm = al_at(D, 0),
    Lname = xal_lean_ident(Nm),
    Params = al_at(D, 1),
    Body = al_at(D, 2),
    Ptypes = al_at(D, 3),
    RetTy = al_at(D, 4),
    Reqs = al_at(D, 6),
    Ens = al_at(D, 7),
    Decs = al_at(D, 8),
    FnTparams = al_at(D, 12),
    HasEns = (not (Ens =:= nil orelse Ens =:= [])),
    HasContract = case (not (Reqs =:= nil orelse Reqs =:= [])) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case HasEns of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    (not (Decs =:= nil orelse Decs =:= []))
            end
    end,
    FailMsg = ("Lean verify error: cannot extract contract for " ++ al_str(Nm)),
    Smap = xal_map_del_syms(xal_tenv_smap(Tenv), FnTparams),
    Dmap = xal_map_del_syms(xal_tenv_dmap(Tenv), FnTparams),
    Tenv1 = case (FnTparams =:= nil orelse FnTparams =:= []) of
        true -> Tenv;
        false -> al_vec([Smap, Dmap, xal_tenv_vmap(Tenv), xal_tenv_sop(Tenv), nil, xal_tenv_rmap(Tenv)])
    end,
    RetK = case ((not (FnTparams =:= nil orelse FnTparams =:= [])) andalso (not al_truthy(HasContract))) of
        true -> nil;
        false -> xal_type_kind(RetTy, Smap, Dmap)
    end,
    case ((RetK =:= nil orelse RetK =:= []) orelse
        (Body =:= nil orelse Body =:= []) orelse
        (al_truthy(IsRec) andalso al_truthy(InMutual))) of
        true ->
            case al_truthy(HasContract) of
                true -> al_vec([nil, FailMsg, Tsigs]);
                false -> al_vec([true, "", Tsigs])
            end;
        false ->
            PksRes = xal_typed_param_kinds(Ptypes, Smap, Dmap, nil),
            case al_null(al_car(PksRes)) of
                true ->
                    case al_truthy(HasContract) of
                        true -> al_vec([nil, FailMsg, Tsigs]);
                        false -> al_vec([true, "", Tsigs])
                    end;
                false ->
                    Pkinds = al_cdr(PksRes),
                    RecOk = case (not al_truthy(IsRec)) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (not (Decs =:= nil orelse Decs =:= [])) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xal_has_data_param_p(Pkinds)
                            end
                    end,
                    case (not al_truthy(RecOk)) of
                        true ->
                            case al_truthy(HasContract) of
                                true -> al_vec([nil, FailMsg, Tsigs]);
                                false -> al_vec([true, "", Tsigs])
                            end;
                        false ->
                            AllowBig = case (is_list(RetK) andalso RetK =/= []) of
                                true ->
                                    case al_truthy(xaln_tag_p(RetK, struct)) of
                                        true ->
                                            (not al_truthy(xal_mv_all_i64_p(Ptypes)));
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            Vfacts = xal_vlen_param_facts(Params, Ptypes, nil),
                            Rfacts = xal_t18_rec_param_facts(Params, Ptypes, xal_tenv_rmap(Tenv1), nil),
                            ParamVlens = xal_param_vlens_list(Ptypes, nil),
                            RetVlen = xal_packed_vec_type_len(RetTy),
                            FnVlens = case (Tcache =:= nil orelse Tcache =:= []) of
                                true -> #{};
                                false -> al_car(Tcache)
                            end,
                            FnFix61 = case ((Tcache =:= nil orelse Tcache =:= []) orelse (not (AllowBig =:= nil orelse AllowBig =:= []))) of
                                true -> #{};
                                false -> al_cdr(Tcache)
                            end,
                            Vt0a = xal_vt_mark_vlen_params(Vfacts, xal_typed_bind_vars(Params, Pkinds, Ptypes, #{}, AllowBig)),
                            Vt0b = case (al_len(FnVlens) =:= 0) of
                                true -> Vt0a;
                                false -> al_put(Vt0a, 14, FnVlens)
                            end,
                            Vt0 = case (al_len(FnFix61) =:= 0) of
                                true -> Vt0b;
                                false -> al_put(Vt0b, 15, FnFix61)
                            end,
                            HasReqs = (not (Reqs =:= nil orelse Reqs =:= [])),
                            RrRes = case al_truthy(HasReqs) of
                                true -> xal_rec_req_binders(Reqs, 0, Vt0, Tsigs, Tenv1, nil);
                                false -> [true]
                            end,
                            case al_null(al_car(RrRes)) of
                                true ->
                                    case al_truthy(HasContract) of
                                        true -> al_vec([nil, FailMsg, Tsigs]);
                                        false -> al_vec([true, "", Tsigs])
                                    end;
                                false ->
                                    Vt = xal_vt_add_nz_from_preds(Reqs, Vt0),
                                    TsigsBody = al_put(Tsigs, Nm, al_vec([RetK, Pkinds, ParamVlens, RetVlen, xal_int_exact_type_p(RetTy)])),
                                    Bres = xal_typed_progn(Body, Vt, TsigsBody, Tenv1, RetK),
                                    case ((Bres =:= nil orelse Bres =:= []) orelse
                                        (not al_truthy(xal_kind_boundary_ok_p(al_car(Bres), RetK, nil))) orelse
                                        ((not (RetVlen =:= nil orelse RetVlen =:= [])) andalso
                                            (not (xal_progn_exact_vec_len(Body, Vt, TsigsBody) =:= RetVlen)))) of
                                        true ->
                                            case al_truthy(HasContract) of
                                                true -> al_vec([nil, FailMsg, Tsigs]);
                                                false -> al_vec([true, "", Tsigs])
                                            end;
                                        false ->
                                            Measure = case (Decs =:= nil orelse Decs =:= []) of
                                                true -> "";
                                                false -> xal_emit_termination_by(Decs, Vt, TsigsBody, Tenv1)
                                            end,
                                            TermStr = case al_truthy(IsRec) of
                                                true -> Measure;
                                                false -> ""
                                            end,
                                            case (Measure =:= nil orelse Measure =:= []) of
                                                true ->
                                                    case al_truthy(HasContract) of
                                                        true -> al_vec([nil, FailMsg, Tsigs]);
                                                        false -> al_vec([true, "", Tsigs])
                                                    end;
                                                false ->
                                                    Tpstr = xal_fmt_typed_params_loop(Params, Pkinds, nil),
                                                    Vlstrs = xal_vlen_typed_binders(Vfacts, 0, nil),
                                                    Rcstrs = xal_t18_rec_typed_binders(Rfacts, 0, Tenv1, nil),
                                                    Rrstrs = xal_append_fast(Vlstrs, xal_append_fast(Rcstrs, al_cdr(RrRes))),
                                                    AllPstr = case (Rrstrs =:= nil orelse Rrstrs =:= []) of
                                                        true -> Tpstr;
                                                        false -> case (al_len(Tpstr) =:= 0) of
                                                            true -> xal_join(Rrstrs, " ");
                                                            false -> (Tpstr ++ " " ++ xal_join(Rrstrs, " "))
                                                        end
                                                    end,
                                                    Rstr = xal_kind_lean_type(RetK),
                                                    EmitBody = al_cdr(Bres),
                                                    Mens = xal_dec_nonneg_obligations(Decs, Vt0, TsigsBody, Tenv1, nil),
                                                    SpecEns = xal_append_fast(Ens, Mens),
                                                    SingleInv = case (Mens =:= nil orelse Mens =:= []) of
                                                        true ->
                                                            case (xal_proper_list_len(Ens) =:= 1) of
                                                                true ->
                                                                    case al_pairp(al_car(Ens)) of
                                                                        true ->
                                                                            xal_t18_contract_head_p(al_car(al_car(Ens)));
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end,
                                                    InvThm = case ((not al_truthy(IsRec)) andalso
                                                        (not al_truthy(xal_str_contains_p(EmitBody, "aVecSetChecked"))) andalso
                                                        (not al_truthy(xal_str_contains_p(EmitBody, "aMapPutChecked"))) andalso
                                                        (not al_truthy(xal_t21c_checked_body_p(EmitBody)))) of
                                                        true ->
                                                            xal_t18_emit_inv_theorem(
                                                                Lname,
                                                                Params,
                                                                Pkinds,
                                                                Ptypes,
                                                                RetTy,
                                                                RetK,
                                                                Vfacts,
                                                                Rfacts,
                                                                Reqs,
                                                                Vt0,
                                                                TsigsBody,
                                                                Tenv1,
                                                                HasReqs,
                                                                SingleInv
                                                            );
                                                        false -> ""
                                                    end,
                                                    TsimpAttr = case ((not al_truthy(IsRec)) andalso
                                                        (al_len(EmitBody) < 512) andalso
                                                        (al_len(InvThm) =:= 0) andalso
                                                        (not al_truthy(xal_str_contains_p(EmitBody, "aVecSetChecked"))) andalso
                                                        (not al_truthy(xal_str_contains_p(EmitBody, "aMapPutChecked"))) andalso
                                                        (not al_truthy(xal_t21c_checked_body_p(EmitBody)))) of
                                                        true -> "@[simp] ";
                                                        false -> ""
                                                    end,
                                                    Tdef = case (al_len(AllPstr) =:= 0) of
                                                        true -> (TsimpAttr ++ "def " ++ Lname ++ "_typed : " ++ Rstr ++ " :=\n  " ++ EmitBody ++ TermStr ++ "\n\n");
                                                        false -> (TsimpAttr ++ "def " ++ Lname ++ "_typed " ++ AllPstr ++ " : " ++ Rstr ++ " :=\n  " ++ EmitBody ++ TermStr ++ "\n\n")
                                                    end,
                                                    VlenThm = case ((not al_truthy(IsRec)) andalso
                                                        (not al_truthy(HasReqs)) andalso
                                                        (not (RetVlen =:= nil orelse RetVlen =:= []))) of
                                                        true ->
                                                            xal_try_emit_vlen_theorem(
                                                                Lname,
                                                                Nm,
                                                                Params,
                                                                Pkinds,
                                                                Vfacts,
                                                                Reqs,
                                                                RetVlen,
                                                                Vt0,
                                                                TsigsBody,
                                                                Tenv1,
                                                                Cg,
                                                                Nf,
                                                                HasReqs
                                                            );
                                                        false -> ""
                                                    end,
                                                    SpecThm = xal_try_emit_spec_theorem(
                                                        Lname,
                                                        Nm,
                                                        Params,
                                                        Pkinds,
                                                        Ptypes,
                                                        RetTy,
                                                        Vfacts,
                                                        Rfacts,
                                                        Reqs,
                                                        SpecEns,
                                                        RetK,
                                                        Vt0,
                                                        TsigsBody,
                                                        Tenv1,
                                                        Cg,
                                                        Nf,
                                                        IsRec,
                                                        HasReqs
                                                    ),
                                                    TsigsOut = case ((not (RetVlen =:= nil orelse RetVlen =:= [])) andalso (al_len(VlenThm) =:= 0)) of
                                                        true -> al_put(Tsigs, Nm, al_vec([RetK, Pkinds, ParamVlens, nil]));
                                                        false -> TsigsBody
                                                    end,
                                                    case ((not (SpecEns =:= nil orelse SpecEns =:= [])) andalso (al_len(SpecThm) =:= 0)) of
                                                        true -> al_vec([nil, FailMsg, Tsigs]);
                                                        false -> al_vec([true, (Tdef ++ VlenThm ++ SpecThm ++ InvThm), TsigsOut])
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Emits a native `<name>_typed` companion (and optional `<name>_spec` theorem); fails closed if a contracted fn cannot lower.
xal_try_emit_typed_defun(D, Tsigs, Tenv, Cg, Nf, IsRec, InMutual) ->
    xal_try_emit_typed_defun_c(D, Tsigs, xal_tsigs_make_cache(Tsigs), Tenv, Cg, Nf, IsRec, InMutual).

%% Attaches (or clears) a declaration's generic type-parameter list in `tenv` so only in-scope type params skip guards.
xal_tenv_with_tparams(Tenv, Tps) ->
    case (Tenv =:= nil orelse Tenv =:= []) of
        true -> nil;
        false -> al_vec([al_at(Tenv, 0), al_at(Tenv, 1), al_at(Tenv, 2), al_at(Tenv, 3), Tps, xal_tenv_rmap(Tenv)])
    end.

%% Emits a non-recursive `AVal` function plus optional `_int`, `_typed`, and `_spec` companions using cached `tcache`.
% local
xal_emit_nonfuel_defun_c(D, Nf, Tsigs, Tcache, Tenv, Cg) ->
    Tres = xal_try_emit_typed_defun_c(D, Tsigs, Tcache, Tenv, Cg, Nf, nil, nil),
    case al_null(al_at(Tres, 0)) of
        true -> Tres;
        false ->
            Nm = al_at(D, 0),
            Lname = xal_lean_ident(Nm),
            Params = al_at(D, 1),
            Body = al_at(D, 2),
            Smap = xal_tenv_smap(Tenv),
            Dmap = xal_tenv_dmap(Tenv),
            TenvFn = xal_tenv_with_tparams(Tenv, al_at(D, 12)),
            Doc = xal_emit_defun_doc(D, Smap, Dmap),
            Pstr = xal_fmt_params_loop(Params, "AVal", nil),
            Bstr = xal_fn_i64_guard(D, xal_emit_progn(Body, Nf, nil, TenvFn, Params), TenvFn),
            Head = (Doc ++ case (al_len(Pstr) =:= 0) of
    true -> ("def " ++ Lname ++ " : AVal :=\n  " ++ Bstr ++ "\n\n");
    false -> ("def " ++ Lname ++ " " ++ Pstr ++ " : AVal :=\n  " ++ Bstr ++ "\n\n")
end),
            Ihead = case al_truthy(xal_defun_pure_int_p(D)) of
                true ->
                    Ipstr = xal_fmt_params_loop(Params, "Int", nil),
                    Ibstr = xal_emit_int_expr(al_car(Body)),
                    case (al_len(Ipstr) =:= 0) of
                        true -> ("def " ++ Lname ++ "_int : Int :=\n  " ++ Ibstr ++ "\n\n");
                        false -> ("def " ++ Lname ++ "_int " ++ Ipstr ++ " : Int :=\n  " ++ Ibstr ++ "\n\n")
                    end;
                false -> ""
            end,
            al_vec([true, (Head ++ Ihead ++ al_at(Tres, 1)), al_at(Tres, 2)])
    end.

%% Emits a non-recursive `AVal` function (with AOT-faithful guards) plus optional `_int`, `_typed`, and `_spec` companions.
xal_emit_nonfuel_defun(D, Nf, Tsigs, Tenv, Cg) ->
    xal_emit_nonfuel_defun_c(D, Nf, Tsigs, xal_tsigs_make_cache(Tsigs), Tenv, Cg).

%% Emits a fuel-indexed recursive `AVal` function matching `fuel` (`0 => AVal.nil | fuel + 1 => ...`) for a `mutual` block.
xal_emit_mutual_defun(D, Nf, Tenv) ->
    Nm = al_at(D, 0),
    Lname = xal_lean_ident(Nm),
    Params = al_at(D, 1),
    Body = al_at(D, 2),
    Smap = xal_tenv_smap(Tenv),
    Dmap = xal_tenv_dmap(Tenv),
    TenvFn = xal_tenv_with_tparams(Tenv, al_at(D, 12)),
    Doc = xal_emit_defun_doc(D, Smap, Dmap),
    Pstr = xal_fmt_params_loop(Params, "AVal", nil),
    Bstr = xal_fn_i64_guard(D, xal_emit_progn(Body, Nf, nil, TenvFn, Params), TenvFn),
    Sig = case (al_len(Pstr) =:= 0) of
        true -> "(fuel : Nat)";
        false -> ("(fuel : Nat) " ++ Pstr)
    end,
    (Doc ++ "def " ++ Lname ++ " " ++ Sig ++ " : AVal :=\n" ++ "  match fuel with\n" ++ "  | 0 => AVal.nil\n" ++ "  | fuel + 1 =>\n" ++ "    " ++ Bstr ++ "\n\n").

%% Emits a non-cyclic `AVal` wrapper function that forwards `(fuel : Nat)` to recursive callees without decrementing it.
xal_emit_wrapper_defun(D, Nf, Tenv) ->
    Nm = al_at(D, 0),
    Lname = xal_lean_ident(Nm),
    Params = al_at(D, 1),
    Body = al_at(D, 2),
    Smap = xal_tenv_smap(Tenv),
    Dmap = xal_tenv_dmap(Tenv),
    TenvFn = xal_tenv_with_tparams(Tenv, al_at(D, 12)),
    Doc = xal_emit_defun_doc(D, Smap, Dmap),
    Pstr = xal_fmt_params_loop(Params, "AVal", nil),
    Bstr = xal_fn_i64_guard(D, xal_emit_progn(Body, Nf, nil, TenvFn, Params), TenvFn),
    Sig = case (al_len(Pstr) =:= 0) of
        true -> "(fuel : Nat)";
        false -> ("(fuel : Nat) " ++ Pstr)
    end,
    (Doc ++ "def " ++ Lname ++ " " ++ Sig ++ " : AVal :=\n  " ++ Bstr ++ "\n\n").

%% Emit one non-fuel Lean definition inside a scratch arena using cached `tcache`.
% local
xal_emit_nonfuel_defun_arena_c(D, Nf, Tsigs, Tcache, Tenv, Cg) ->
    % with-arena
    Res = xal_emit_nonfuel_defun_c(D, Nf, Tsigs, Tcache, Tenv, Cg),
    case al_null(al_at(Res, 0)) of
        true -> al_vec([nil, al_at(Res, 1), nil]);
        false ->
            Nm = al_at(D, 0),
            Ts2 = al_at(Res, 2),
            Sig = case ((not (Ts2 =:= Tsigs)) andalso maps:is_key(Nm, Ts2)) of
                true -> al_cons(Nm, maps:get(Nm, Ts2, nil));
                false -> nil
            end,
            al_vec([true, al_at(Res, 1), Sig])
    end.

%% Emit one non-fuel Lean definition inside a scratch arena and return its Lean text plus any newly registered typed signature entry.
xal_emit_nonfuel_defun_arena(D, Nf, Tsigs, Tenv, Cg) ->
    xal_emit_nonfuel_defun_arena_c(D, Nf, Tsigs, xal_tsigs_make_cache(Tsigs), Tenv, Cg).

%% Thread `tcache` across non-fuel defuns so `fn-vlens` and `fn-fix61` update in O(1) per defun.
% local
xal_emit_nonfuel_defuns_loop_c(Defuns, Nf, Tsigs, Tcache, Tenv, Cg, Acc) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> al_vec([true, bytes_concat(lists:reverse(Acc)), Tsigs]);
        false ->
            Res = xal_emit_nonfuel_defun_arena_c(al_car(Defuns), Nf, Tsigs, Tcache, Tenv, Cg),
            case al_null(al_at(Res, 0)) of
                true -> al_vec([nil, al_at(Res, 1), Tsigs]);
                false ->
                    Sig = al_at(Res, 2),
                    Tsigs2 = case (Sig =:= nil orelse Sig =:= []) of
                        true -> Tsigs;
                        false -> al_put(Tsigs, al_car(Sig), al_cdr(Sig))
                    end,
                    Tcache2 = case (Sig =:= nil orelse Sig =:= []) of
                        true -> Tcache;
                        false -> xal_tsigs_cache_add(Tcache, al_car(Sig), al_cdr(Sig))
                    end,
                    xal_emit_nonfuel_defuns_loop_c(
                        al_cdr(Defuns),
                        Nf,
                        Tsigs2,
                        Tcache2,
                        Tenv,
                        Cg,
                        al_cons(al_at(Res, 1), Acc)
                    )
            end
    end.

%% Emits all acyclic non-fuel definitions in topological order while accumulating typed signatures in `tsigs`.
xal_emit_nonfuel_defuns_loop(Defuns, Nf, Tsigs, Tenv, Cg, Acc) ->
    xal_emit_nonfuel_defuns_loop_c(Defuns, Nf, Tsigs, xal_tsigs_make_cache(Tsigs), Tenv, Cg, Acc).

%% Emits either a mutual-block (`kind=2`) or wrapper-block list of fuel-indexed `AVal` functions.
xal_emit_defuns_loop(Defuns, Kind, Nf, Tenv, Acc) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            S = begin
                % with-arena
                case Kind of
                    2 -> xal_emit_mutual_defun(al_car(Defuns), Nf, Tenv);
                    _ -> xal_emit_wrapper_defun(al_car(Defuns), Nf, Tenv)
                end
            end,
            xal_emit_defuns_loop(al_cdr(Defuns), Kind, Nf, Tenv, al_cons(S, Acc))
    end.

%% Attempt typed Lean emission for a recursive or mutual function inside a scratch arena using cached `tcache`.
% local
xal_emit_rec_typed_arena_c(D, Cyc, Cg, Nf, Tsigs, Tcache, Tenv) ->
    % with-arena
    Nm = al_at(D, 0),
    IsRec = maps:is_key(Nm, Cyc),
    InMut = (maps:get(Nm, Cyc, nil) =:= mutual),
    Res = xal_try_emit_typed_defun_c(D, Tsigs, Tcache, Tenv, Cg, Nf, IsRec, InMut),
    case al_null(al_at(Res, 0)) of
        true -> al_vec([nil, al_at(Res, 1), nil]);
        false ->
            Ts2 = al_at(Res, 2),
            Sig = case ((not (Ts2 =:= Tsigs)) andalso maps:is_key(Nm, Ts2)) of
                true -> al_cons(Nm, maps:get(Nm, Ts2, nil));
                false -> nil
            end,
            al_vec([true, al_at(Res, 1), Sig])
    end.

%% Attempt typed Lean emission for a recursive or mutual function inside a scratch arena, returning its Lean text and newly registered signature if accepted.
xal_emit_rec_typed_arena(D, Cyc, Cg, Nf, Tsigs, Tenv) ->
    xal_emit_rec_typed_arena_c(D, Cyc, Cg, Nf, Tsigs, xal_tsigs_make_cache(Tsigs), Tenv).

%% Thread `tcache` across fuel-indexed defuns so `fn-vlens` and `fn-fix61` update in O(1) per defun.
% local
xal_emit_rec_typed_loop_c(Defuns, Cyc, Cg, Nf, Tsigs, Tcache, Tenv, Acc) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> al_vec([true, bytes_concat(lists:reverse(Acc)), Tsigs]);
        false ->
            Res = xal_emit_rec_typed_arena_c(al_car(Defuns), Cyc, Cg, Nf, Tsigs, Tcache, Tenv),
            case al_null(al_at(Res, 0)) of
                true -> al_vec([nil, al_at(Res, 1), Tsigs]);
                false ->
                    Sig = al_at(Res, 2),
                    Tsigs2 = case (Sig =:= nil orelse Sig =:= []) of
                        true -> Tsigs;
                        false -> al_put(Tsigs, al_car(Sig), al_cdr(Sig))
                    end,
                    Tcache2 = case (Sig =:= nil orelse Sig =:= []) of
                        true -> Tcache;
                        false -> xal_tsigs_cache_add(Tcache, al_car(Sig), al_cdr(Sig))
                    end,
                    xal_emit_rec_typed_loop_c(
                        al_cdr(Defuns),
                        Cyc,
                        Cg,
                        Nf,
                        Tsigs2,
                        Tcache2,
                        Tenv,
                        al_cons(al_at(Res, 1), Acc)
                    )
            end
    end.

%% Attempts to emit native `_typed` companions and `_spec` theorems for fuel-indexed functions (via `decreases` or structural ADT).
xal_emit_rec_typed_loop(Defuns, Cyc, Cg, Nf, Tsigs, Tenv, Acc) ->
    xal_emit_rec_typed_loop_c(Defuns, Cyc, Cg, Nf, Tsigs, xal_tsigs_make_cache(Tsigs), Tenv, Acc).

%% Law / verify-theorem emission
%% Checks whether both sides of a `law`/`verify-theorem` stay within pure-Int arithmetic to select `Int` vs `AVal` binders.
xal_law_is_int_p(Vars, Lhs, Rhs) ->
    case al_truthy(xal_pure_int_expr_p(Lhs, Vars)) of
        true ->
            xal_pure_int_expr_p(Rhs, Vars);
        false -> nil
    end.

%% Collects transitive non-fuel user-defined function names called by a law so Lean's `simp` can unfold them safely.
xal_law_callees_bfs(Work, Cg, Nf, Seen, Acc) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Work),
            Rem = al_cdr(Work),
            case (maps:is_key(Fn, Seen) orelse maps:is_key(Fn, Nf)) of
                true -> xal_law_callees_bfs(Rem, Cg, Nf, Seen, Acc);
                false ->
                    Next = maps:get(Fn, Cg, nil),
                    xal_law_callees_bfs(
                        xal_rev_append(Next, Rem),
                        Cg,
                        Nf,
                        al_put(Seen, Fn, true),
                        al_cons(xal_lean_ident(Fn), Acc)
                    )
            end
    end.

%% Emits a `theorem law_<name>` equality proof (with `#print axioms`) over either unboxed `Int` or `AVal` parameters.
xal_emit_law(Form, Nf, DefMap, Cg, Tenv) ->
    Lname = xal_lean_ident(al_nth(1, Form)),
    Vars = al_nth(2, Form),
    Lhs = al_nth(3, Form),
    Rhs = al_nth(4, Form),
    IsInt = case al_truthy(xal_proper_list_p(Vars)) of
        true ->
            case al_truthy(xal_all_symbols_p(Vars)) of
                true ->
                    xal_law_is_int_p(Vars, Lhs, Rhs);
                false -> nil
            end;
        false -> nil
    end,
    case al_truthy(IsInt) of
        true ->
            Pstr = xal_fmt_params_loop(Vars, "Int", nil),
            Lstr = xal_emit_expr(Lhs, Nf, Vars, Tenv, Vars),
            Rstr = xal_emit_expr(Rhs, Nf, Vars, Tenv, Vars),
            ("set_option linter.unusedSimpArgs false in\n" ++ "theorem law_" ++ Lname ++ " " ++ Pstr ++ " :\n" ++ "    " ++ Lstr ++ " = " ++ Rstr ++ " := by\n" ++ "  first\n" ++ "  | simp [Int.mul_add, Int.add_mul, Int.add_assoc, Int.add_comm, Int.mul_comm, Int.mul_assoc]\n" ++ "  | (simp; omega)\n" ++ "#print axioms law_" ++ Lname ++ "\n\n");
        false ->
            Pstr_1 = xal_fmt_params_loop(Vars, "AVal", nil),
            Lstr_1 = xal_emit_expr(Lhs, Nf, nil, Tenv, Vars),
            Rstr_1 = xal_emit_expr(Rhs, Nf, nil, Tenv, Vars),
            Direct = xal_collect_calls_loop([Lhs, Rhs], DefMap, nil),
            Unfolds = case (Direct =:= nil orelse Direct =:= []) of
                true -> nil;
                false -> xal_law_callees_bfs(Direct, Cg, Nf, #{}, nil)
            end,
            case (Unfolds =:= nil orelse Unfolds =:= []) of
                true -> ("theorem law_" ++ Lname ++ " " ++ Pstr_1 ++ " :\n" ++ "    " ++ Lstr_1 ++ " = " ++ Rstr_1 ++ " := by\n" ++ "  simp\n" ++ "#print axioms law_" ++ Lname ++ "\n\n");
                false -> ("set_option linter.unusedSimpArgs false in\n" ++ "theorem law_" ++ Lname ++ " " ++ Pstr_1 ++ " :\n" ++ "    " ++ Lstr_1 ++ " = " ++ Rstr_1 ++ " := by\n" ++ "  simp [" ++ xal_join(Unfolds, ", ") ++ "]\n" ++ "#print axioms law_" ++ Lname ++ "\n\n")
            end
    end.

%% Emits Lean theorem blocks for all collected `law`, `bidi-law`, and `verify-theorem` declarations.
xal_emit_laws_loop(Laws, Nf, DefMap, Cg, Tenv, Acc) ->
    case (Laws =:= nil orelse Laws =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xal_emit_laws_loop(
                al_cdr(Laws),
                Nf,
                DefMap,
                Cg,
                Tenv,
                al_cons(xal_emit_law(al_car(Laws), Nf, DefMap, Cg, Tenv), Acc)
            )
    end.

%% Partitions functions into non-fuel, mutual-fuel, and wrapper-fuel buckets for Lean emission ordering.
xal_split_defuns_loop(Defuns, Nf, Mut, Nonf, Mutf, Wrapf) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> {values, lists:reverse(Nonf), lists:reverse(Mutf), lists:reverse(Wrapf)};
        false ->
            D = al_car(Defuns),
            Nm = al_at(D, 0),
            case (not maps:is_key(Nm, Nf)) of
                true -> xal_split_defuns_loop(al_cdr(Defuns), Nf, Mut, al_cons(D, Nonf), Mutf, Wrapf);
                false -> case maps:is_key(Nm, Mut) of
                    true -> xal_split_defuns_loop(al_cdr(Defuns), Nf, Mut, Nonf, al_cons(D, Mutf), Wrapf);
                    false -> xal_split_defuns_loop(al_cdr(Defuns), Nf, Mut, Nonf, Mutf, al_cons(D, Wrapf))
                end
            end
    end.

%% F6 Audit Validation: Duplicate Match Pattern Vars & Post-Sanitization Identifier Collisions
%% Validates each arm of an `(or ...)` pattern independently against outer pattern variables for duplicates.
xal_check_dup_pvars_or(Arms, Seen, Vmap, Smap) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true -> al_cons(true, Seen);
        false ->
            xal_let_ok(
                (r(xal_check_dup_pvars_pat(al_car(Arms), Seen, Vmap, Smap)))(),
                xal_check_dup_pvars_or(al_cdr(Arms), Seen, Vmap, Smap)
            )
    end.

%% Collects the variables one `or` alternative binds (a nested `or` contributes its first alternative), mirroring
%% the compiler's binder-consistency rule.
xal_or_alt_vars(Pat, Vmap, Acc) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_list(Pat)) of
        true -> Acc;
        false -> case is_atom(Pat) of
            true -> case ((Pat =:= '_') orelse
                ((not (Vmap =:= nil orelse Vmap =:= [])) andalso
                    maps:is_key(Pat, Vmap) andalso
                    al_null(al_at(maps:get(Pat, Vmap, nil), 2)))) of
                true -> Acc;
                false -> al_put(Acc, Pat, true)
            end;
            false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                al_truthy(xal_proper_list_p(Pat)) andalso
                is_atom(al_car(Pat))) of
                true -> case ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit')) of
                    true -> Acc;
                    false -> case (al_car(Pat) =:= 'or') of
                        true -> case al_pairp(al_cdr(Pat)) of
                            true -> xal_or_alt_vars(al_car(al_cdr(Pat)), Vmap, Acc);
                            false -> Acc
                        end;
                        false -> xal_or_alt_vars_list(al_cdr(Pat), Vmap, Acc)
                    end
                end;
                false -> Acc
            end
        end
    end.

%% Folds `xal-or-alt-vars` over the sub-patterns of a compound pattern.
xal_or_alt_vars_list(Pats, Vmap, Acc) ->
    case (is_list(Pats) andalso Pats =/= []) of
        true -> xal_or_alt_vars_list(al_cdr(Pats), Vmap, xal_or_alt_vars(al_car(Pats), Vmap, Acc));
        false -> Acc
    end.

%% Tests whether every key of a variable list is present in a variable map.
xal_keys_in_p(Ks, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Ks), M) of
            true -> xal_keys_in_p(al_cdr(Ks), M);
            false -> nil
        end
    end.

%% Rejects an empty `(or)` and `or` alternatives that bind different variables (the compiler's compile errors), so
%% an alternative's body can never silently read an outer binding.
xal_check_or_alts_sym(Arms, Vmap) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true -> al_cons(nil, "Match error: invalid or-pattern");
        false ->
            Ref = xal_or_alt_vars(al_car(Arms), Vmap, #{}),
            xal_check_or_alts_sym_loop(al_cdr(Arms), Vmap, Ref)
    end.

%% Compares each remaining `or` alternative's bound-variable set with the first alternative's.
xal_check_or_alts_sym_loop(Arms, Vmap, Ref) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true -> [true];
        false ->
            Vs = xal_or_alt_vars(al_car(Arms), Vmap, #{}),
            case ((al_len(Vs) =:= al_len(Ref)) andalso al_truthy(xal_keys_in_p(maps:keys(Vs), Ref))) of
                true -> xal_check_or_alts_sym_loop(al_cdr(Arms), Vmap, Ref);
                false -> al_cons(nil, "Match error: or-pattern alternatives must bind identical variables")
            end
    end.

%% Checks a sequence of sub-patterns for duplicate variable bindings after Lean identifier sanitization.
xal_check_dup_pvars_list(Pats, Seen, Vmap, Smap) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> al_cons(true, Seen);
        false ->
            xal_let_ok(
                (r(xal_check_dup_pvars_pat(al_car(Pats), Seen, Vmap, Smap)))(),
                xal_check_dup_pvars_list(al_cdr(Pats), r, Vmap, Smap)
            )
    end.

%% Rejects duplicate pattern variables (including post-sanitization Lean ident collisions) within a single `match` pattern.
xal_check_dup_pvars_pat(Pat, Seen, Vmap, Smap) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_list(Pat)) of
        true -> al_cons(true, Seen);
        false -> case is_atom(Pat) of
            true -> case ((Pat =:= '_') orelse
                ((not (Vmap =:= nil orelse Vmap =:= [])) andalso
                    maps:is_key(Pat, Vmap) andalso
                    al_null(al_at(maps:get(Pat, Vmap, nil), 2)))) of
                true -> al_cons(true, Seen);
                false ->
                    Lid = xal_lean_ident(Pat),
                    case maps:is_key(Lid, Seen) of
                        true -> al_cons(nil, ("Match error: duplicate pattern variable '" ++ al_str(Pat) ++ "' (Lean ident '" ++ Lid ++ "')"));
                        false -> al_cons(true, al_put(Seen, Lid, al_str(Pat)))
                    end
            end;
            false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                al_truthy(xal_proper_list_p(Pat)) andalso
                is_atom(al_car(Pat))) of
                true -> Hd = al_car(Pat),
                Args = al_cdr(Pat),
                case ((Hd =:= quote) orelse (Hd =:= '__xa_vec_lit')) of
                    true -> al_cons(true, Seen);
                    false -> case (Hd =:= 'or') of
                        true -> xal_let_ok(
                            (a__sym(xal_check_or_alts_sym(Args, Vmap)))(),
                            xal_check_dup_pvars_or(Args, Seen, Vmap, Smap)
                        );
                        false -> xal_check_dup_pvars_list(Args, Seen, Vmap, Smap)
                    end
                end;
                false -> al_cons(true, Seen)
            end
        end
    end.

%% Flattens `(or ...)` patterns in `match` clauses into `(vec pat has-guard from-or)` entries for exhaustiveness checking.
xal_expand_match_clauses_chk_work(Work, Acc) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Item = al_car(Work),
            Cl = al_at(Item, 0),
            FromOr = al_at(Item, 1),
            Sr = xal_split_match_clause(Cl),
            case al_null(al_at(Sr, 0)) of
                true -> [nil];
                false ->
                    Pat = al_at(Sr, 1),
                    Hasg = al_at(Sr, 2),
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
                                true -> [nil];
                                false ->
                                    xal_expand_match_clauses_chk_work(
                                        xal_match_expand_or_tagged_rev(lists:reverse(Alts), al_cdr(Cl), al_cdr(Work)),
                                        Acc
                                    )
                            end;
                        false -> xal_expand_match_clauses_chk_work(al_cdr(Work), al_cons(al_vec([Pat, Hasg, FromOr]), Acc))
                    end
            end
    end.

%% Tags and expands raw `match` clauses before running the static exhaustiveness check.
xal_expand_match_clauses_chk(Clauses, Acc) ->
    xal_expand_match_clauses_chk_work(xal_tag_match_clauses(Clauses, nil, nil), Acc).

%% Tests whether a pattern matches a literal boolean (`t`, `nil`, `'t`, or `'nil`).
xal_pat_bool_lit_p(Pat) ->
    case (Pat =:= nil orelse Pat =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Pat =:= true) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (is_list(Pat) andalso Pat =/= []) of
                        true ->
                            case al_truthy(xal_proper_list_p(Pat)) of
                                true ->
                                    case al_truthy(xaln_tag_p(Pat, quote)) of
                                        true ->
                                            ((xal_proper_list_len(Pat) =:= 2) andalso
                                                (al_null(al_car(al_cdr(Pat))) orelse (al_car(al_cdr(Pat)) =:= true)));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% Structural pattern heads the AVal model lowers itself; they are never ADT constructors, so an unknown-head
%% check must not flag them.
xal_pat_builtin_head_p(Hd) ->
    ((Hd =:= quote) orelse
        (Hd =:= '__xa_vec_lit') orelse
        (Hd =:= 'or') orelse
        (Hd =:= list) orelse
        (Hd =:= cons) orelse
        (Hd =:= vec)).

%% Validates one `match` pattern head against the declared `data` constructor table (existence and field arity),
%% mirroring the macro expander so a source the Alien compiler refuses cannot be extracted at all.
xal_check_one_adt_pat(Pat, HasAdt, Vmap, Smap) ->
    case (Vmap =:= nil orelse Vmap =:= []) of
        true -> [true];
        false -> case (is_atom(Pat) andalso
            (not (Pat =:= nil orelse Pat =:= [])) andalso
            (not (Pat =:= true)) andalso
            (not (Pat =:= '_')) andalso
            (not (Pat =:= 'else')) andalso
            maps:is_key(Pat, Vmap) andalso
            (not al_null(al_at(maps:get(Pat, Vmap, nil), 2)))) of
            true -> al_cons(nil, ("Lean verify error: match variant " ++ al_str(Pat) ++ " expects " ++ al_str(xal_proper_list_len(al_at(maps:get(Pat, Vmap, nil), 2))) ++ " fields, got 0"));
            false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                al_truthy(xal_proper_list_p(Pat)) andalso
                is_atom(al_car(Pat)) andalso
                maps:is_key(al_car(Pat), Vmap)) of
                true -> K = xal_proper_list_len(al_at(maps:get(al_car(Pat), Vmap, nil), 2)),
                Got = xal_proper_list_len(al_cdr(Pat)),
                case (Got =:= K) of
                    true -> [true];
                    false -> al_cons(nil, ("Lean verify error: match variant " ++ al_str(al_car(Pat)) ++ " expects " ++ al_str(K) ++ " fields, got " ++ al_str(Got)))
                end;
                false -> case (al_truthy(HasAdt) andalso
                    (is_list(Pat) andalso Pat =/= []) andalso
                    al_truthy(xal_proper_list_p(Pat)) andalso
                    is_atom(al_car(Pat)) andalso
                    (not al_truthy(xal_pat_builtin_head_p(al_car(Pat)))) andalso
                    ((Smap =:= nil orelse Smap =:= []) orelse (not maps:is_key(al_car(Pat), Smap)))) of
                    true -> al_cons(nil, ("Lean verify error: unknown match constructor " ++ al_str(al_car(Pat))));
                    false -> [true]
                end
            end
        end
    end.

%% Audits every expanded `match` arm, including arms earlier clauses already make unreachable, so a malformed or
%% wrong-arity constructor pattern fails closed instead of being silently dropped from the emitted Lean match.
xal_check_adt_pat_wf(Items, HasAdt, Vmap, Smap) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> [true];
        false ->
            R = xal_check_one_adt_pat(al_at(al_car(Items), 0), HasAdt, Vmap, Smap),
            case al_null(al_car(R)) of
                true -> R;
                false -> xal_check_adt_pat_wf(al_cdr(Items), HasAdt, Vmap, Smap)
            end
    end.

%% Identifies the parent `data` type name if a pattern matches a declared ADT constructor.
xal_pat_adt_type(Pat, Vmap) ->
    case (is_atom(Pat) andalso
        (not (Vmap =:= nil orelse Vmap =:= [])) andalso
        maps:is_key(Pat, Vmap) andalso
        al_null(al_at(maps:get(Pat, Vmap, nil), 2))) of
        true -> al_at(maps:get(Pat, Vmap, nil), 0);
        false -> case ((is_list(Pat) andalso Pat =/= []) andalso
            al_truthy(xal_proper_list_p(Pat)) andalso
            is_atom(al_car(Pat)) andalso
            (not (Vmap =:= nil orelse Vmap =:= [])) andalso
            maps:is_key(al_car(Pat), Vmap)) of
            true -> al_at(maps:get(al_car(Pat), Vmap, nil), 0);
            false -> nil
        end
    end.

%% Walks expanded `match` arms to enforce exhaustiveness for ADTs (including nested multi-field ADTs), booleans, and `:when`-guarded matches.
xal_match_exhaust_step(Cls, HasAdt, CovWild, UngBt, UngBf, SawGuard, PrevCov, AdtType, MixedAdt, UngAdts, UngPats, OnlyBool, Tenv) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true ->
            Vmap = xal_tenv_vmap(Tenv),
            Dmap = xal_tenv_dmap(Tenv),
            AdtCov = case (not (AdtType =:= nil orelse AdtType =:= [])) of
                true ->
                    case (not al_truthy(MixedAdt)) of
                        true ->
                            case (not (Dmap =:= nil orelse Dmap =:= [])) of
                                true ->
                                    case maps:is_key(AdtType, Dmap) of
                                        true ->
                                            case xal_all_variants_covered_p(al_at(maps:get(AdtType, Dmap, nil), 1), UngAdts) of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    xal_adt_pats_exhaustive_p(AdtType, lists:reverse(UngPats), Tenv)
                                            end;
                                        false -> nil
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
            case al_truthy(SawGuard) of
                true -> case (al_truthy(CovWild) orelse al_truthy(AdtCov) orelse al_truthy(BoolCov)) of
                    true -> [true];
                    false -> al_cons(nil, "Lean verify error: non-exhaustive match (guarded arm requires unguarded fallback)")
                end;
                false -> case (al_truthy(HasAdt) andalso (not al_truthy(CovWild)) andalso (not al_truthy(AdtCov))) of
                    true -> al_cons(nil, "Lean verify error: non-exhaustive ADT match");
                    false -> case (al_truthy(OnlyBool) andalso
                        (al_truthy(UngBt) orelse al_truthy(UngBf)) andalso
                        (not al_truthy(CovWild)) andalso
                        (not al_truthy(BoolCov))) of
                        true -> al_cons(nil, "Lean verify error: non-exhaustive Bool match");
                        false -> [true]
                    end
                end
            end;
        false ->
            Item = al_car(Cls),
            Pat = al_at(Item, 0),
            Hasg = al_at(Item, 1),
            FromOr = al_at(Item, 2),
            IsOrTElse = case al_truthy(FromOr) of true -> xal_pat_or_lit_t_p(Pat); false -> nil end,
            case (al_truthy(HasAdt) andalso al_truthy(IsOrTElse)) of
                true -> al_cons(nil, "Lean verify error: t inside (or ...) is not an ADT wildcard");
                false ->
                    IsLast = al_null(al_cdr(Cls)),
                    Vmap_1 = xal_tenv_vmap(Tenv),
                    Dmap_1 = xal_tenv_dmap(Tenv),
                    Irref = case al_truthy(IsOrTElse) of
                        true -> nil;
                        false -> xal_pat_irrefutable_p(Pat, Tenv)
                    end,
                    Atp = xal_pat_adt_type(Pat, Vmap_1),
                    Nadt = case (AdtType =:= nil orelse AdtType =:= []) of
                        true -> Atp;
                        false -> AdtType
                    end,
                    Nmixed = case MixedAdt of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            ((not (AdtType =:= nil orelse AdtType =:= [])) andalso
                                (not (Atp =:= nil orelse Atp =:= [])) andalso
                                (not (AdtType =:= Atp)))
                    end,
                    AdtDone = case (not (Nadt =:= nil orelse Nadt =:= [])) of
                        true ->
                            case (not al_truthy(Nmixed)) of
                                true ->
                                    case (not (Dmap_1 =:= nil orelse Dmap_1 =:= [])) of
                                        true ->
                                            case maps:is_key(Nadt, Dmap_1) of
                                                true ->
                                                    case xal_all_variants_covered_p(al_at(maps:get(Nadt, Dmap_1, nil), 1), UngAdts) of
                                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                        _ ->
                                                            xal_adt_pats_exhaustive_p(Nadt, lists:reverse(UngPats), Tenv)
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    NowPrev = case PrevCov of
                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                        _ ->
                            case CovWild of
                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                _ ->
                                    case AdtDone of
                                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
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
                                true -> al_cons(nil, "Lean verify error: non-exhaustive match (guarded arm requires unguarded fallback)");
                                false ->
                                    Nb = case al_truthy(OnlyBool) of
                                        true ->
                                            case Irref of
                                                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                _ ->
                                                    xal_pat_bool_lit_p(Pat)
                                            end;
                                        false -> nil
                                    end,
                                    xal_match_exhaust_step(
                                        al_cdr(Cls),
                                        HasAdt,
                                        CovWild,
                                        UngBt,
                                        UngBf,
                                        true,
                                        NowPrev,
                                        Nadt,
                                        Nmixed,
                                        UngAdts,
                                        UngPats,
                                        Nb,
                                        Tenv
                                    )
                            end;
                        false ->
                            IsWc = case Irref of
                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                _ ->
                                    case al_truthy(HasAdt) of
                                        true ->
                                            ((not al_truthy(FromOr)) andalso (Pat =:= true));
                                        false -> nil
                                    end
                            end,
                            Bl = xal_pat_bool_lit(Pat),
                            Nbt = case UngBt of
                                AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                _ ->
                                    (Bl =:= bool_true)
                            end,
                            Nbf = case UngBf of
                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                _ ->
                                    (Bl =:= bool_false)
                            end,
                            Cv = xal_pat_top_ctor_covered(Pat, Tenv),
                            Nuadts = case (Cv =:= nil orelse Cv =:= []) of
                                true -> UngAdts;
                                false -> al_put(UngAdts, Cv, true)
                            end,
                            Nb_1 = case al_truthy(OnlyBool) of
                                true ->
                                    case IsWc of
                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                        _ ->
                                            (not (Bl =:= nil orelse Bl =:= []))
                                    end;
                                false -> nil
                            end,
                            xal_match_exhaust_step(
                                al_cdr(Cls),
                                HasAdt,
                                case CovWild of AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12; _ -> IsWc end,
                                Nbt,
                                Nbf,
                                SawGuard,
                                NowPrev,
                                Nadt,
                                Nmixed,
                                Nuadts,
                                al_cons(Pat, UngPats),
                                Nb_1,
                                Tenv
                            )
                    end
            end
    end.

%% Proves two patterns can never match the same value (different constructors, literals or vector arities at some
%% common position); nil means they may overlap.
xal_pats_disjoint_p(P1, P2, Vmap) ->
    C1 = xal_pat_ctor_name(P1, Vmap),
    C2 = xal_pat_ctor_name(P2, Vmap),
    case ((not (C1 =:= nil orelse C1 =:= [])) andalso (not (C2 =:= nil orelse C2 =:= []))) of
        true -> case (C1 =:= C2) of
            true ->
                case (is_list(P1) andalso P1 =/= []) of
                    true ->
                        case (is_list(P2) andalso P2 =/= []) of
                            true ->
                                xal_pats_disjoint_list_p(al_cdr(P1), al_cdr(P2), Vmap);
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> true
        end;
        false -> case (is_number(P1) andalso is_number(P2)) of
            true -> (not (P1 =:= P2));
            false -> case (is_list(P1) andalso is_list(P2)) of
                true -> (not (P1 =:= P2));
                false -> case (((P1 =:= nil orelse P1 =:= []) andalso (P2 =:= true)) orelse
                    ((P1 =:= true) andalso (P2 =:= nil orelse P2 =:= []))) of
                    true -> true;
                    false -> case ((is_list(P1) andalso P1 =/= []) andalso
                        (is_list(P2) andalso P2 =/= []) andalso
                        (al_car(P1) =:= cons) andalso
                        (al_car(P2) =:= cons) andalso
                        (xal_proper_list_len(P1) =:= 3) andalso
                        (xal_proper_list_len(P2) =:= 3)) of
                        true -> xal_pats_disjoint_list_p(al_cdr(P1), al_cdr(P2), Vmap);
                        false -> case ((is_list(P1) andalso P1 =/= []) andalso
                            (is_list(P2) andalso P2 =/= []) andalso
                            (al_car(P1) =:= vec) andalso
                            (al_car(P2) =:= vec) andalso
                            al_truthy(xal_proper_list_p(P1)) andalso
                            al_truthy(xal_proper_list_p(P2))) of
                            true -> case (xal_proper_list_len(P1) =:= xal_proper_list_len(P2)) of
                                true -> xal_pats_disjoint_list_p(al_cdr(P1), al_cdr(P2), Vmap);
                                false -> true
                            end;
                            false -> case ((is_list(P1) andalso P1 =/= []) andalso
                                (is_list(P2) andalso P2 =/= []) andalso
                                (al_car(P1) =:= list) andalso
                                (al_car(P2) =:= list) andalso
                                al_truthy(xal_proper_list_p(P1)) andalso
                                al_truthy(xal_proper_list_p(P2))) of
                                true -> case (xal_proper_list_len(P1) =:= xal_proper_list_len(P2)) of
                                    true -> xal_pats_disjoint_list_p(al_cdr(P1), al_cdr(P2), Vmap);
                                    false -> true
                                end;
                                false -> case ((al_truthy(xal_pat_seq_kind_p(P1, list)) andalso al_truthy(xal_pat_seq_kind_p(P2, vec))) orelse
                                    (al_truthy(xal_pat_seq_kind_p(P1, vec)) andalso al_truthy(xal_pat_seq_kind_p(P2, list)))) of
                                    true -> true;
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Classifies a pattern as matching only lists (`cons`/`list`) or only vectors (`vec`), so the two never overlap.
xal_pat_seq_kind_p(P, Kind) ->
    case (is_list(P) andalso P =/= []) of
        true ->
            case is_atom(al_car(P)) of
                true ->
                    case (Kind =:= vec) of
                        true -> (al_car(P) =:= vec);
                        false -> ((al_car(P) =:= cons) orelse (al_car(P) =:= list))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Tests whether some pair of corresponding sub-patterns is disjoint.
xal_pats_disjoint_list_p(Ps1, Ps2, Vmap) ->
    case ((not (is_list(Ps1) andalso Ps1 =/= [])) orelse (not (is_list(Ps2) andalso Ps2 =/= []))) of
        true -> nil;
        false -> case al_truthy(xal_pats_disjoint_p(al_car(Ps1), al_car(Ps2), Vmap)) of
            true -> true;
            false -> xal_pats_disjoint_list_p(al_cdr(Ps1), al_cdr(Ps2), Vmap)
        end
    end.

%% Returns the ADT constructor a pattern requires (nullary symbol or constructor head), or nil.
xal_pat_ctor_name(Pat, Vmap) ->
    case (Vmap =:= nil orelse Vmap =:= []) of
        true -> nil;
        false -> case (is_atom(Pat) andalso
            (not (Pat =:= nil orelse Pat =:= [])) andalso
            maps:is_key(Pat, Vmap) andalso
            al_null(al_at(maps:get(Pat, Vmap, nil), 2))) of
            true -> Pat;
            false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                is_atom(al_car(Pat)) andalso
                maps:is_key(al_car(Pat), Vmap)) of
                true -> al_car(Pat);
                false -> nil
            end
        end
    end.

%% Tests whether an alternative is disjoint from every alternative in a list.
xal_pat_disjoint_all_p(P, Ps, Vmap) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_truthy(xal_pats_disjoint_p(P, al_car(Ps), Vmap)) of
            true -> xal_pat_disjoint_all_p(P, al_cdr(Ps), Vmap);
            false -> nil
        end
    end.

%% Tests whether the alternatives of an `or` pattern are pairwise disjoint.
xal_or_alts_disjoint_p(Alts, Vmap) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> true;
        false -> case al_truthy(xal_pat_disjoint_all_p(al_car(Alts), al_cdr(Alts), Vmap)) of
            true -> xal_or_alts_disjoint_p(al_cdr(Alts), Vmap);
            false -> nil
        end
    end.

%% A guarded `or` arm tests its guard only with the first matching alternative (the per-alternative expansion would
%% retry later ones), so a variable-binding guarded `or` must have pairwise disjoint alternatives or fail closed.
xal_check_guarded_or(Pat, Hasg, Vmap) ->
    case (al_truthy(Hasg) andalso
        (is_list(Pat) andalso Pat =/= []) andalso
        al_truthy(xal_proper_list_p(Pat)) andalso
        al_truthy(xaln_tag_p(Pat, 'or')) andalso
        (al_len(xal_or_alt_vars(Pat, Vmap, #{})) > 0) andalso
        (not al_truthy(xal_or_alts_disjoint_p(al_cdr(Pat), Vmap)))) of
        true -> al_cons(nil, "Lean verify error: guarded or-pattern alternatives that bind variables must be disjoint");
        false -> [true]
    end.

%% Checks every arm of a `match` for duplicate pattern variables and queues guards and bodies for nested match checks.
xal_check_match_dups_clauses(Clauses, Vmap, Smap, Stk, Tenv) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> al_cons(true, Stk);
        false ->
            Cl = al_car(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xal_check_match_dups_clauses(al_cdr(Clauses), Vmap, Smap, Stk, Tenv);
                false ->
                    Sr = xal_split_match_clause(Cl),
                    Pat = case al_truthy(al_at(Sr, 0)) of
                        true -> al_at(Sr, 1);
                        false -> al_car(Cl)
                    end,
                    Hasg = case al_truthy(al_at(Sr, 0)) of
                        true -> al_at(Sr, 2);
                        false -> nil
                    end,
                    Guard = al_at(Sr, 3),
                    Body = case al_truthy(al_at(Sr, 0)) of
                        true -> al_at(Sr, 4);
                        false -> al_cdr(Cl)
                    end,
                    xal_let_ok(
                        (pr(xal_check_dup_pvars_pat(Pat, #{}, Vmap, Smap)))(),
                        begin
                            Stk0 = case al_truthy(Hasg) of
                                true -> al_cons(Guard, Stk);
                                false -> Stk
                            end,
                            Stk1 = case al_truthy(xal_proper_list_p(Body)) of
                                true -> xal_rev_append(Body, Stk0);
                                false -> Stk0
                            end,
                            xal_check_match_dups_clauses(al_cdr(Clauses), Vmap, Smap, Stk1, Tenv)
                        end
                    )
            end
    end.

%% Iteratively audits all `match` expressions in a worklist for exhaustiveness and duplicate pattern variables.
xal_check_match_dups_loop(Stk, Tenv) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> [true];
        false ->
            Expr = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(Expr) andalso Expr =/= [])) of
                true -> xal_check_match_dups_loop(Rem, Tenv);
                false ->
                    Hd = al_car(Expr),
                    Vmap = xal_tenv_vmap(Tenv),
                    Smap = xal_tenv_smap(Tenv),
                    case (not is_atom(Hd)) of
                        true -> Stk1 = case al_truthy(xal_proper_list_p(Expr)) of
                            true -> xal_rev_append(Expr, Rem);
                            false -> Rem
                        end,
                        xal_check_match_dups_loop(Stk1, Tenv);
                        false -> case ((Hd =:= quote) orelse (Hd =:= '__xa_vec_lit')) of
                            true -> xal_check_match_dups_loop(Rem, Tenv);
                            false -> case (((Hd =:= 'let') orelse (Hd =:= 'par-let') orelse (Hd =:= 'let*')) andalso
                                al_pairp(al_cdr(Expr))) of
                                true -> Binds = al_car(al_cdr(Expr)),
                                Body = al_cdr(al_cdr(Expr)),
                                Stk1_1 = case al_truthy(xal_proper_list_p(Body)) of
                                    true -> xal_rev_append(Body, Rem);
                                    false -> Rem
                                end,
                                Stk2 = case al_truthy(xal_proper_list_p(Binds)) of
                                    true -> xal_push_bind_vals(Binds, Stk1_1);
                                    false -> Stk1_1
                                end,
                                xal_check_match_dups_loop(Stk2, Tenv);
                                false -> case (((Hd =:= 'mv-let') orelse (Hd =:= bind)) andalso
                                    al_pairp(al_cdr(Expr)) andalso
                                    al_pairp(al_cdr(al_cdr(Expr)))) of
                                    true -> Stk1_2 = case al_truthy(xal_proper_list_p(al_cdr(al_cdr(Expr)))) of
                                        true -> xal_rev_append(al_cdr(al_cdr(Expr)), Rem);
                                        false -> Rem
                                    end,
                                    xal_check_match_dups_loop(Stk1_2, Tenv);
                                    false -> case ((Hd =:= lambda) andalso al_pairp(al_cdr(Expr)) andalso al_pairp(al_cdr(al_cdr(Expr)))) of
                                        true -> Rest = al_cdr(al_cdr(Expr)),
                                        Body_1 = case ((is_list(Rest) andalso Rest =/= []) andalso
                                            al_truthy(xal_arrow_sym_p(al_car(Rest))) andalso
                                            al_pairp(al_cdr(Rest)) andalso
                                            al_pairp(al_cdr(al_cdr(Rest)))) of
                                            true -> al_cdr(al_cdr(Rest));
                                            false -> Rest
                                        end,
                                        Stk1_3 = case al_truthy(xal_proper_list_p(Body_1)) of
                                            true -> xal_rev_append(Body_1, Rem);
                                            false -> Rem
                                        end,
                                        xal_check_match_dups_loop(Stk1_3, Tenv);
                                        false -> case ((Hd =:= match) andalso al_truthy(xal_proper_list_p(Expr)) andalso al_pairp(al_cdr(Expr))) of
                                            true -> Cls = al_cdr(al_cdr(Expr)),
                                            Er = xal_expand_match_clauses_chk(Cls, nil),
                                            case al_null(al_car(Er)) of
                                                true -> al_cons(nil, "Lean verify error: malformed match clause");
                                                false ->
                                                    Hadt = xal_match_has_adt_p(Cls, Vmap),
                                                    xal_let_ok(
                                                        (wfr(
                                                            case al_truthy(xal_t18a_typed_cls_p(Cls)) of
                                                                true -> [true];
                                                                false -> xal_check_adt_pat_wf(al_cdr(Er), Hadt, Vmap, Smap)
                                                            end
                                                        ))(exr(
                                                            case al_truthy(xal_t18a_typed_cls_p(Cls)) of
                                                                true -> [true];
                                                                false -> xal_match_exhaust_step(al_cdr(Er), Hadt, nil, nil, nil, nil, nil, nil, nil, #{}, nil, true, Tenv)
                                                            end
                                                        )),
                                                        begin
                                                            Stk1_4 = al_cons(al_car(al_cdr(Expr)), Rem),
                                                            xal_let_ok(
                                                                (cr(xal_check_match_dups_clauses(Cls, Vmap, Smap, Stk1_4, Tenv)))(),
                                                                xal_check_match_dups_loop(cr, Tenv)
                                                            )
                                                        end
                                                    )
                                            end;
                                            false -> Stk1_5 = case al_truthy(xal_proper_list_p(al_cdr(Expr))) of
                                                true -> xal_rev_append(al_cdr(Expr), Rem);
                                                false -> Rem
                                            end,
                                            xal_check_match_dups_loop(Stk1_5, Tenv)
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Collects all pure function bodies, contracts, law sides, and top-level expressions into a uniform audit worklist.
xal_collect_match_stk_loop(Forms, Tmap, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            Drec = xal_parse_defun_form_with(F, Tmap),
            case (not (Drec =:= nil orelse Drec =:= [])) of
                true -> case (al_at(Drec, 9) =:= effect) of
                    true -> xal_collect_match_stk_loop(al_cdr(Forms), Tmap, Acc);
                    false ->
                        Acc1 = xal_rev_append(
                            al_at(Drec, 6),
                            xal_rev_append(al_at(Drec, 7), xal_rev_append(al_at(Drec, 8), xal_rev_append(al_at(Drec, 2), Acc)))
                        ),
                        xal_collect_match_stk_loop(al_cdr(Forms), Tmap, Acc1)
                end;
                false -> case ((not al_null(xal_parse_defstruct_form_with(F, Tmap))) orelse
                    (not al_null(xal_parse_data_form(F))) orelse
                    ((is_list(F) andalso F =/= []) andalso
                        (al_truthy(xaln_tag_p(F, export)) orelse
                            al_truthy(xaln_tag_p(F, type)) orelse
                            al_truthy(xaln_tag_p(F, 'extern-c')) orelse
                            al_truthy(xaln_tag_p(F, 'export-c'))))) of
                    true -> xal_collect_match_stk_loop(al_cdr(Forms), Tmap, Acc);
                    false -> case ((is_list(F) andalso F =/= []) andalso
                        (al_truthy(xaln_tag_p(F, law)) orelse
                            al_truthy(xaln_tag_p(F, 'bidi-law')) orelse
                            al_truthy(xaln_tag_p(F, 'verify-theorem'))) andalso
                        (xal_proper_list_len(F) >= 5) andalso
                        is_atom(al_car(al_cdr(F)))) of
                        true -> xal_collect_match_stk_loop(al_cdr(Forms), Tmap, [al_nth(3, F) | al_cons(al_nth(4, F), Acc)]);
                        false -> xal_collect_match_stk_loop(al_cdr(Forms), Tmap, al_cons(F, Acc))
                    end
                end
            end
    end.

%% Top-level entry running pattern-variable uniqueness and match-exhaustiveness audits across a whole program.
xal_check_match_dups_forms(Forms, Tmap, Tenv) ->
    xal_check_match_dups_loop(xal_collect_match_stk_loop(Forms, Tmap, nil), Tenv).

%% Ensures a list of parameter, field, or law variable symbols remains pairwise distinct after Lean identifier sanitization.
xal_check_unique_sanitized_syms(Syms, Seen, Ctx) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> [true];
        false ->
            S = al_car(Syms),
            Lid = xal_lean_ident(S),
            case maps:is_key(Lid, Seen) of
                true -> al_cons(nil, ("Lean identifier collision in " ++ Ctx ++ ": '" ++ al_str(S) ++ "' -> '" ++ Lid ++ "' (conflicts with '" ++ al_str(maps:get(Lid, Seen, nil)) ++ "')"));
                false -> xal_check_unique_sanitized_syms(al_cdr(Syms), al_put(Seen, Lid, S), Ctx)
            end
    end.

%% Registers a sanitized top-level Lean name and rejects collisions with earlier top-level or generated sibling names.
xal_reg_top_name(Lid, Desc, SeenTop, SeenSibs) ->
    case maps:is_key(Lid, SeenTop) of
        true -> al_cons(nil, ("Lean identifier collision: '" ++ Lid ++ "' (" ++ Desc ++ " conflicts with " ++ maps:get(Lid, SeenTop, nil) ++ ")"));
        false -> case ((not (SeenSibs =:= nil orelse SeenSibs =:= [])) andalso maps:is_key(Lid, SeenSibs)) of
            true -> al_cons(nil, ("Lean identifier collision: '" ++ Lid ++ "' (" ++ Desc ++ " conflicts with generated " ++ maps:get(Lid, SeenSibs, nil) ++ ")"));
            false -> al_cons(true, al_put(SeenTop, Lid, Desc))
        end
    end.

%% Verifies that every generated struct getter and `-with-` updater sanitizes to a unique top-level Lean name.
xal_check_struct_op_names(Sn, Fields, SeenTop) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> al_cons(true, SeenTop);
        false ->
            Fn = al_car(Fields),
            An = xal_lean_ident(xal_struct_op_sym_get(Sn, Fn)),
            Un = xal_lean_ident(xal_struct_op_sym_set(Sn, Fn)),
            Sl = xal_lean_ident(Sn),
            Fl = xal_lean_ident(Fn),
            xal_let_ok(
                (r1(xal_reg_top_name(An, ("struct accessor " ++ Sl ++ "." ++ Fl), SeenTop, nil)))(r2(xal_reg_top_name(Un, ("struct updater " ++ Sl ++ "." ++ Fl), r1, nil))),
                xal_check_struct_op_names(Sn, al_cdr(Fields), r2)
            )
    end.

%% Checks that all ADT constructor names and their field names stay collision-free after Lean sanitization,
%% registering each variant name in `seen-top` so collisions with `def` or struct ops fail closed.
xal_check_variants_sanitized(Tname, Vs, SeenVars, SeenTop) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> al_vec([true, SeenVars, SeenTop]);
        false ->
            V = al_car(Vs),
            Vn = al_at(V, 0),
            Lv = xal_lean_variant_ident(Vn),
            case maps:is_key(Lv, SeenVars) of
                true ->
                    Prev = maps:get(Lv, SeenVars, nil),
                    al_vec([
                        nil,
                        ("Lean identifier collision for data variant '" ++ al_str(Vn) ++ "' -> '" ++ Lv ++ "' (conflicts with '" ++ al_str(al_cdr(Prev)) ++ "' in " ++ al_str(al_car(Prev)) ++ ")"),
                        nil
                    ]);
                false ->
                    xal_let_ok_or(
                        'xal-fail-vec3',
                        (a__fr(xal_check_unique_sanitized_syms(al_at(V, 1), #{}, ("variant " ++ al_str(Vn) ++ " field"))))(top1(xal_reg_top_name(Lv, ("data variant " ++ al_str(Vn) ++ " of " ++ al_str(Tname)), SeenTop, nil))),
                        xal_check_variants_sanitized(Tname, al_cdr(Vs), al_put(SeenVars, Lv, al_cons(Tname, Vn)), top1)
                    )
            end
    end.

%% Audits all struct and data declarations for post-sanitization collisions among types, variants, fields, and struct ops.
xal_check_tdecls_collisions(Tdecls, SeenTypes, SeenVars, SeenTop) ->
    case (Tdecls =:= nil orelse Tdecls =:= []) of
        true -> al_vec([true, SeenTop]);
        false ->
            Td = al_car(Tdecls),
            Kind = al_car(Td),
            Rec = al_cdr(Td),
            Tn = al_at(Rec, 0),
            Lt = xal_lean_type_ident(Tn),
            case (maps:is_key(Lt, SeenTypes) orelse maps:is_key(Lt, SeenTop)) of
                true -> al_vec([nil, ("Lean identifier collision for type '" ++ al_str(Tn) ++ "' -> '" ++ Lt ++ "'"), nil]);
                false ->
                    St1 = al_put(SeenTypes, Lt, Tn),
                    Top1 = al_put(SeenTop, Lt, ("type " ++ al_str(Tn))),
                    case (Kind =:= data) of
                        true ->
                            Vr = xal_check_variants_sanitized(Tn, al_at(Rec, 1), SeenVars, Top1),
                            case al_null(al_at(Vr, 0)) of
                                true -> Vr;
                                false -> xal_check_tdecls_collisions(al_cdr(Tdecls), St1, al_at(Vr, 1), al_at(Vr, 2))
                            end;
                        false ->
                            Fields = al_at(Rec, 1),
                            xal_let_ok_or(
                                'xal-fail-vec3',
                                (fr(xal_check_unique_sanitized_syms(Fields, #{}, ("struct " ++ al_str(Tn) ++ " field"))))(),
                                begin
                                    MkLn = xal_lean_ident(xal_struct_op_sym_make(Tn)),
                                    PLn = xal_lean_ident(xal_struct_op_sym_pred(Tn)),
                                    xal_let_ok_or(
                                        'xal-fail-vec3',
                                        (r1(xal_reg_top_name(MkLn, ("struct " ++ MkLn), Top1, nil)))(r2(xal_reg_top_name(PLn, ("struct " ++ PLn), r1, nil)), r3(xal_check_struct_op_names(Tn, Fields, r2))),
                                        xal_check_tdecls_collisions(al_cdr(Tdecls), St1, SeenVars, r3)
                                    )
                                end
                            )
                    end
            end
    end.

%% Reserves a generated `_int`, `_typed`, or `_spec` sibling identifier and rejects clashes with any declaration.
xal_reg_sibling_name(Sib, Desc, SeenTop, SeenSibs) ->
    case maps:is_key(Sib, SeenTop) of
        true -> al_cons(nil, ("Lean identifier collision: generated " ++ Desc ++ " '" ++ Sib ++ "' conflicts with " ++ maps:get(Sib, SeenTop, nil)));
        false -> case maps:is_key(Sib, SeenSibs) of
            true -> al_cons(nil, ("Lean identifier collision: generated " ++ Desc ++ " '" ++ Sib ++ "' conflicts with " ++ maps:get(Sib, SeenSibs, nil)));
            false -> al_cons(true, al_put(SeenSibs, Sib, Desc))
        end
    end.

%% Checks all functions for parameter shadowing of `t`, duplicate sanitized params, and top-level/sibling name clashes.
xal_check_defuns_collisions(Defuns, SeenTop, SeenSibs) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> al_vec([true, SeenTop, SeenSibs]);
        false ->
            D = al_car(Defuns),
            Nm = al_at(D, 0),
            Lname = xal_lean_ident(Nm),
            Params = al_at(D, 1),
            xal_let_ok_or(
                'xal-fail-vec3',
                (pr(
                    case al_truthy(member(true, Params)) of
                        true -> al_cons(nil, ("Lean verify error: parameter shadows t in " ++ al_str(Nm)));
                        false -> xal_check_unique_sanitized_syms(Params, #{}, ("defun " ++ al_str(Nm) ++ " parameter"))
                    end
                ))(top1(xal_reg_top_name(Lname, ("defun " ++ al_str(Nm)), SeenTop, SeenSibs)), sib1(
                    case al_truthy(xal_defun_pure_int_p(D)) of
                        true -> xal_reg_sibling_name((Lname ++ "_int"), ("unboxed " ++ al_str(Nm) ++ "_int"), top1, SeenSibs);
                        false -> al_cons(true, SeenSibs)
                    end
                ), sib2(
                    case ((al_null(al_at(D, 12)) orelse
                            (not al_null(al_at(D, 6))) orelse
                            (not al_null(al_at(D, 7))) orelse
                            (not al_null(al_at(D, 8)))) andalso
                        ((not al_null(al_at(D, 4))) orelse
                            (not al_null(al_at(D, 6))) orelse
                            (not al_null(al_at(D, 7))) orelse
                            (not al_null(al_at(D, 8))))) of
                        true -> xal_reg_sibling_name((Lname ++ "_typed"), ("typed " ++ al_str(Nm) ++ "_typed"), top1, sib1);
                        false -> al_cons(true, sib1)
                    end
                ), sib3(
                    case ((al_null(al_at(D, 12)) orelse
                            (not al_null(al_at(D, 6))) orelse
                            (not al_null(al_at(D, 7))) orelse
                            (not al_null(al_at(D, 8)))) andalso
                        (not al_null(xal_packed_vec_type_len(al_at(D, 4))))) of
                        true -> xal_reg_sibling_name(("__xal_vlen_" ++ Lname), ("vlen lemma __xal_vlen_" ++ al_str(Nm)), top1, sib2);
                        false -> al_cons(true, sib2)
                    end
                ), r3(
                    case (not al_null(al_at(D, 7))) of
                        true -> xal_reg_sibling_name((Lname ++ "_spec"), ("spec theorem " ++ al_str(Nm) ++ "_spec"), top1, sib3);
                        false -> al_cons(true, sib3)
                    end
                )),
                xal_check_defuns_collisions(al_cdr(Defuns), top1, r3)
            )
    end.

%% Checks all `law`/`verify-theorem` names (`law_<id>`) and binder lists for post-sanitization Lean collisions.
xal_check_laws_collisions(Laws, SeenTop, SeenSibs) ->
    case (Laws =:= nil orelse Laws =:= []) of
        true -> [true];
        false ->
            F = al_car(Laws),
            Lnm = al_nth(1, F),
            Vars = al_nth(2, F),
            Lname = ("law_" ++ xal_lean_ident(Lnm)),
            R0 = xal_reg_top_name(Lname, ("law " ++ al_str(Lnm)), SeenTop, SeenSibs),
            case al_null(al_car(R0)) of
                true -> R0;
                false -> case (al_truthy(xal_proper_list_p(Vars)) andalso al_truthy(xal_all_symbols_p(Vars))) of
                    true -> xal_let_ok(
                        (vr(xal_check_unique_sanitized_syms(Vars, #{}, ("law " ++ al_str(Lnm) ++ " variable"))))(),
                        xal_check_laws_collisions(al_cdr(Laws), al_cdr(R0), SeenSibs)
                    );
                    false -> xal_check_laws_collisions(al_cdr(Laws), al_cdr(R0), SeenSibs)
                end
            end
    end.

%% The extractor has a first-order model. Resolve lexical call heads before
%% recognizing operators so an indirect call cannot be modeled as a builtin.
%% Pushes a list of expressions paired with the active lexical variable list onto the first-order scope worklist.
xal_scope_push(Exprs, Vars, Work) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> Work;
        false -> xal_scope_push(al_cdr(Exprs), Vars, al_cons(al_cons(al_car(Exprs), Vars), Work))
    end.

%% Queues `let`/`let*` initializer expressions for call-head scope checking, extending lexical vars sequentially for `let*`.
xal_scope_let(Binds, Vars, Sequential, Work) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> Work;
        false ->
            Binding = al_car(Binds),
            Vsym = case (is_list(Binding) andalso Binding =/= []) of
                true -> xal_let_lhs_sym(al_car(Binding));
                false -> nil
            end,
            NextVars = case (al_truthy(Sequential) andalso (not (Vsym =:= nil orelse Vsym =:= []))) of
                true -> al_cons(Vsym, Vars);
                false -> Vars
            end,
            xal_scope_let(
                al_cdr(Binds),
                NextVars,
                Sequential,
                al_cons(al_cons(al_car(al_cdr(Binding)), Vars), Work)
            )
    end.

%% Adds non-wildcard, non-nullary-ctor variables bound by a `match` pattern to the lexical variable list.
xal_scope_pattern_vars(Pat, Vars, Vmap) ->
    case (is_atom(Pat) andalso
        (not (Pat =:= nil orelse Pat =:= [])) andalso
        (not (Pat =:= true)) andalso
        (not (Pat =:= '_')) andalso
        (not (maps:is_key(Pat, Vmap) andalso al_null(al_at(maps:get(Pat, Vmap, nil), 2))))) of
        true -> al_cons(Pat, Vars);
        false -> case ((is_list(Pat) andalso Pat =/= []) andalso
            (not al_truthy(xaln_tag_p(Pat, quote))) andalso
            al_truthy(xal_proper_list_p(Pat))) of
            true -> xal_scope_pattern_list(al_cdr(Pat), Vars, Vmap);
            false -> Vars
        end
    end.

%% Extends a lexical variable list across a list of `match` sub-patterns.
xal_scope_pattern_list(Pats, Vars, Vmap) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> Vars;
        false -> xal_scope_pattern_list(al_cdr(Pats), xal_scope_pattern_vars(al_car(Pats), Vars, Vmap), Vmap)
    end.

%% Queues `case` or `match` arm guards and bodies with their lexical pattern bindings for call-head checking.
xal_scope_clauses(Clauses, Kind, Vars, Vmap, Work) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> Work;
        false ->
            Clause = al_car(Clauses),
            case (Kind =:= match) of
                true ->
                    Sr = xal_split_match_clause(Clause),
                    Pat = case al_truthy(al_at(Sr, 0)) of
                        true -> al_at(Sr, 1);
                        false -> al_car(Clause)
                    end,
                    Hasg = case al_truthy(al_at(Sr, 0)) of
                        true -> al_at(Sr, 2);
                        false -> nil
                    end,
                    Guard = al_at(Sr, 3),
                    Body = case al_truthy(al_at(Sr, 0)) of
                        true -> al_at(Sr, 4);
                        false -> al_cdr(Clause)
                    end,
                    ArmVars = xal_scope_pattern_vars(Pat, Vars, Vmap),
                    W1 = case al_truthy(Hasg) of
                        true -> al_cons(al_cons(Guard, ArmVars), Work);
                        false -> Work
                    end,
                    xal_scope_clauses(al_cdr(Clauses), Kind, Vars, Vmap, xal_scope_push(Body, ArmVars, W1));
                false -> xal_scope_clauses(al_cdr(Clauses), Kind, Vars, Vmap, xal_scope_push(al_cdr(Clause), Vars, Work))
            end
    end.

%% Queues `cond` clauses for scope checking and rejects unbound `else` (Alien `cond` uses `t` as default).
xal_scope_cond_clauses(Clauses, Vars, Work) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> al_cons(true, Work);
        false ->
            Clause = al_car(Clauses),
            Test = al_car(Clause),
            case (Test =:= true) of
                true -> al_cons(true, xal_scope_push(al_cdr(Clause), Vars, Work));
                false -> case ((Test =:= 'else') andalso (not al_truthy(member('else', Vars)))) of
                    true -> al_cons(nil, "Lean verify error: cond requires a binding for else. Use t for the default clause");
                    false -> xal_scope_cond_clauses(al_cdr(Clauses), Vars, xal_scope_push(Clause, Vars, Work))
                end
            end
    end.

%% Rejects indirect calls where a lexically bound variable appears in call-head position (unsupported in first-order model).
xal_check_call_scope_loop(Work, Vmap) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> [true];
        false ->
            Expr = al_car(al_car(Work)),
            Vars = al_cdr(al_car(Work)),
            Rest = al_cdr(Work),
            case (is_tuple(Expr) andalso element(1, Expr) =:= al_vec) of
                true -> xal_check_call_scope_loop(Rest, Vmap);
                false -> case (not (is_list(Expr) andalso Expr =/= [])) of
                    true -> xal_check_call_scope_loop(Rest, Vmap);
                    false -> Op = al_car(Expr),
                    Args = al_cdr(Expr),
                    case (Op =:= quote) of
                        true -> xal_check_call_scope_loop(Rest, Vmap);
                        false -> case ((Op =:= 'let') orelse (Op =:= 'par-let') orelse (Op =:= 'let*')) of
                            true -> Binds = al_car(Args),
                            Rhs = xal_scope_let(Binds, Vars, (Op =:= 'let*'), Rest),
                            Next = xal_scope_push(al_cdr(Args), xal_bind_names(Binds, Vars), Rhs),
                            xal_check_call_scope_loop(Next, Vmap);
                            false -> case ((Op =:= bind) orelse (Op =:= 'mv-let')) of
                                true -> xal_check_call_scope_loop(
                                    xal_scope_push(
                                        al_cdr(al_cdr(Args)),
                                        xal_append_fast(xal_mv_binder_syms(al_car(Args), nil), Vars),
                                        al_cons(al_cons(al_car(al_cdr(Args)), Vars), Rest)
                                    ),
                                    Vmap
                                );
                                false -> case (Op =:= lambda) of
                                    true -> Li = xal_parse_lambda_form(Expr),
                                    case (Li =:= nil orelse Li =:= []) of
                                        true -> xal_check_call_scope_loop(Rest, Vmap);
                                        false ->
                                            xal_check_call_scope_loop(
                                                xal_scope_push(al_at(Li, 4), xal_append_fast(al_at(Li, 0), Vars), Rest),
                                                Vmap
                                            )
                                    end;
                                    false -> case ((is_list(Op) andalso Op =/= []) andalso (al_car(Op) =:= lambda)) of
                                        true -> xal_check_call_scope_loop(al_cons(al_cons(Op, Vars), xal_scope_push(Args, Vars, Rest)), Vmap);
                                        false -> case (Op =:= 'cond') of
                                            true -> Res = xal_scope_cond_clauses(Args, Vars, Rest),
                                            case al_truthy(al_car(Res)) of
                                                true -> xal_check_call_scope_loop(al_cdr(Res), Vmap);
                                                false -> Res
                                            end;
                                            false -> case ((Op =:= 'case') orelse (Op =:= match)) of
                                                true -> xal_check_call_scope_loop(
                                                    xal_scope_clauses(al_cdr(Args), Op, Vars, Vmap, al_cons(al_cons(al_car(Args), Vars), Rest)),
                                                    Vmap
                                                );
                                                false -> case (al_truthy(member(Op, Vars)) andalso (not al_truthy(xal_pure_special_p(Op)))) of
                                                    true -> al_cons(nil, ("Lean verify error: indirect call to local binding " ++ al_str(Op)));
                                                    false -> xal_check_call_scope_loop(xal_scope_push(Args, Vars, Rest), Vmap)
                                                end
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

%% Runs first-order call-head scope auditing across every pure function's body and contracts.
xal_check_defun_scopes(Defuns, Vmap) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> [true];
        false ->
            D = al_car(Defuns),
            Params = al_at(D, 1),
            Work = xal_scope_push(
                al_at(D, 2),
                Params,
                xal_scope_push(
                    al_at(D, 6),
                    Params,
                    xal_scope_push(al_at(D, 7), al_cons(result, Params), xal_scope_push(al_at(D, 8), Params, nil))
                )
            ),
            xal_let_ok(
                (res(xal_check_call_scope_loop(Work, Vmap)))(),
                xal_check_defun_scopes(al_cdr(Defuns), Vmap)
            )
    end.

%% Validates law variable lists and runs first-order call-head scope auditing across both sides of every law.
xal_check_law_scopes(Laws, Vmap) ->
    case (Laws =:= nil orelse Laws =:= []) of
        true -> [true];
        false ->
            F = al_car(Laws),
            Vars = al_nth(2, F),
            xal_let_ok(
                (res(
                    case (al_truthy(xal_proper_list_p(Vars)) andalso (not al_truthy(member(true, Vars)))) of
                        true -> xal_check_call_scope_loop(xal_scope_push([al_nth(3, F), al_nth(4, F)], Vars, nil), Vmap);
                        false -> al_cons(nil, "Lean verify error: invalid law variables")
                    end
                ))(),
                xal_check_law_scopes(al_cdr(Laws), Vmap)
            )
    end.

%% Master hygiene audit checking prelude/type/defun/sibling/law name collisions and lexical call-head shadowing.
xal_check_lean_collisions(Tdecls, Defuns, Laws, Tenv) ->
    InitTop = al_put(al_put(#{}, "AVal", "prelude type AVal"), "aTrue", "prelude abbrev aTrue"),
    Tr = xal_check_tdecls_collisions(Tdecls, #{}, #{}, InitTop),
    case al_null(al_at(Tr, 0)) of
        true -> al_cons(nil, al_at(Tr, 1));
        false ->
            Dr = xal_check_defuns_collisions(Defuns, al_at(Tr, 1), #{}),
            case al_null(al_at(Dr, 0)) of
                true -> al_cons(nil, al_at(Dr, 1));
                false ->
                    Lr = xal_check_laws_collisions(Laws, al_at(Dr, 1), al_at(Dr, 2)),
                    Vmap = xal_tenv_vmap(Tenv),
                    xal_let_ok(
                        (dr_scope(
                            case al_null(al_car(Lr)) of
                                true -> Lr;
                                false -> xal_check_defun_scopes(Defuns, Vmap)
                            end
                        ))(),
                        xal_check_law_scopes(Laws, Vmap)
                    )
            end
    end.

%% Checks whether an `eq` operand is a runtime immediate literal (nil, t, symbol, or 61-bit fixnum) with portable pointer identity.
xal_safe_eq_imm_p(E) ->
    case (E =:= nil orelse E =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (E =:= true) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xal_safe_const_for_cmp(E, true) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (is_list(E) andalso E =/= []) of
                                true ->
                                    case al_truthy(xaln_tag_p(E, quote)) of
                                        true ->
                                            case al_pairp(al_cdr(E)) of
                                                true ->
                                                    case al_null(al_cdr(al_cdr(E))) of
                                                        true ->
                                                            begin
                                                                Q = al_car(al_cdr(E)),
                                                                case (Q =:= nil orelse Q =:= []) of
                                                                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                                    _ ->
                                                                        case is_atom(Q) of
                                                                            AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                                            _ ->
                                                                                xal_safe_const_for_cmp(Q, true)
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
                            end
                    end
            end
    end.

%% Static literal division/mod by zero & non-immediate eq check across all expressions and contracts
xal_check_div0_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> [true];
        false ->
            Expr = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_tuple(Expr) andalso element(1, Expr) =:= al_vec) of
                true -> xal_check_div0_loop(Rem);
                false -> case (not (is_list(Expr) andalso Expr =/= [])) of
                    true -> xal_check_div0_loop(Rem);
                    false -> Hd = al_car(Expr),
                    case (not is_atom(Hd)) of
                        true -> Stk1 = case al_truthy(xal_proper_list_p(Expr)) of
                            true -> xal_rev_append(Expr, Rem);
                            false -> Rem
                        end,
                        xal_check_div0_loop(Stk1);
                        false -> case ((Hd =:= quote) orelse (Hd =:= '__xa_vec_lit')) of
                            true -> xal_check_div0_loop(Rem);
                            false -> case (((Hd =:= 'let') orelse (Hd =:= 'par-let') orelse (Hd =:= 'let*')) andalso
                                al_pairp(al_cdr(Expr))) of
                                true -> Binds = al_car(al_cdr(Expr)),
                                Body = al_cdr(al_cdr(Expr)),
                                Stk1_1 = case al_truthy(xal_proper_list_p(Body)) of
                                    true -> xal_rev_append(Body, Rem);
                                    false -> Rem
                                end,
                                Stk2 = case al_truthy(xal_proper_list_p(Binds)) of
                                    true -> xal_push_bind_vals(Binds, Stk1_1);
                                    false -> Stk1_1
                                end,
                                xal_check_div0_loop(Stk2);
                                false -> case (((Hd =:= 'mv-let') orelse (Hd =:= bind)) andalso
                                    al_pairp(al_cdr(Expr)) andalso
                                    al_pairp(al_cdr(al_cdr(Expr)))) of
                                    true -> Stk1_2 = case al_truthy(xal_proper_list_p(al_cdr(al_cdr(Expr)))) of
                                        true -> xal_rev_append(al_cdr(al_cdr(Expr)), Rem);
                                        false -> Rem
                                    end,
                                    xal_check_div0_loop(Stk1_2);
                                    false -> case ((Hd =:= lambda) andalso al_pairp(al_cdr(Expr)) andalso al_pairp(al_cdr(al_cdr(Expr)))) of
                                        true -> Rest = al_cdr(al_cdr(Expr)),
                                        Body_1 = case ((is_list(Rest) andalso Rest =/= []) andalso
                                            al_truthy(xal_arrow_sym_p(al_car(Rest))) andalso
                                            al_pairp(al_cdr(Rest)) andalso
                                            al_pairp(al_cdr(al_cdr(Rest)))) of
                                            true -> al_cdr(al_cdr(Rest));
                                            false -> Rest
                                        end,
                                        Stk1_3 = case al_truthy(xal_proper_list_p(Body_1)) of
                                            true -> xal_rev_append(Body_1, Rem);
                                            false -> Rem
                                        end,
                                        xal_check_div0_loop(Stk1_3);
                                        false -> case (Hd =:= 'cond') of
                                            true -> xal_check_div0_loop(xal_push_cond_clauses(al_cdr(Expr), Rem));
                                            false -> case ((Hd =:= 'case') andalso al_pairp(al_cdr(Expr))) of
                                                true -> Scrut = al_car(al_cdr(Expr)),
                                                Stk1_4 = xal_push_case_clauses(al_cdr(al_cdr(Expr)), Rem),
                                                xal_check_div0_loop(al_cons(Scrut, Stk1_4));
                                                false -> case ((Hd =:= match) andalso al_pairp(al_cdr(Expr))) of
                                                    true -> Scrut_1 = al_car(al_cdr(Expr)),
                                                    Mr = xal_push_match_clauses(al_cdr(al_cdr(Expr)), Rem),
                                                    Stk1_5 = case al_truthy(al_car(Mr)) of
                                                        true -> al_cdr(Mr);
                                                        false -> xal_push_case_clauses(al_cdr(al_cdr(Expr)), Rem)
                                                    end,
                                                    xal_check_div0_loop(al_cons(Scrut_1, Stk1_5));
                                                    false -> case (al_truthy(xal_div_op_p(Hd)) andalso
                                                        (xal_proper_list_len(Expr) =:= 3) andalso
                                                        al_truthy(xal_zero_lit_p(al_nth(2, Expr), xal_fx_div_op_p(Hd)))) of
                                                        true -> al_cons(nil, "Lean verify error: division/mod by zero");
                                                        false -> case ((Hd =:= eq) andalso
                                                            (xal_proper_list_len(Expr) =:= 3) andalso
                                                            (not (al_truthy(xal_safe_eq_imm_p(al_nth(1, Expr))) orelse
                                                                al_truthy(xal_safe_eq_imm_p(al_nth(2, Expr)))))) of
                                                            true -> al_cons(nil, "Lean verify error: eq requires at least one immediate literal (sym/nil/t/fixnum); use = or equal");
                                                            false -> Stk1_6 = case al_truthy(xal_proper_list_p(al_cdr(Expr))) of
                                                                true -> xal_rev_append(al_cdr(Expr), Rem);
                                                                false -> Rem
                                                            end,
                                                            xal_check_div0_loop(Stk1_6)
                                                        end
                                                    end
                                                end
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

%% Top-level entry running literal div-by-zero and immediate-`eq` checks across all pure forms and contracts.
xal_check_div0_forms(Forms, Tmap) ->
    xal_check_div0_loop(xal_collect_match_stk_loop(Forms, Tmap, nil)).

%% Soundness audit for i64-vec-make / i64-vec-ref / i64-vec-set across BOTH typed & untyped defs
%% Seeds `vt` with known parameter types, 61-bit fixnum facts, and length-indexed vector lengths for the standalone typed-vector safety audit.
% -spec xal_bind_i64_params_only(xal_symlist(), list(any()), #{any() => any()}, any(), any(), boolean()) -> #{any() => any()}.
xal_bind_i64_params_only(Params, Ptypes, Vt, Smap, Dmap, AllowBig) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Vt;
        false ->
            P = al_car(Params),
            Pt = al_list_head_or(Ptypes, nil),
            K = case (Pt =:= nil orelse Pt =:= []) of
                true -> nil;
                false -> xal_type_kind(Pt, Smap, Dmap)
            end,
            Vt0 = case (K =:= nil orelse K =:= []) of
                true -> Vt;
                false -> al_put(Vt, P, K)
            end,
            Vt1 = case ((K =:= int) andalso al_truthy(xal_int_exact_type_p(Pt))) of
                true -> xal_vt_mark_exact_int(Vt0, P);
                false -> case ((K =:= int) andalso (AllowBig =:= nil orelse AllowBig =:= [])) of
                    true -> xal_vt_mark_fix(Vt0, P);
                    false -> Vt0
                end
            end,
            Vlen = case (Pt =:= nil orelse Pt =:= []) of
                true -> nil;
                false -> xal_packed_vec_type_len(Pt)
            end,
            Vt2 = case (Vlen =:= nil orelse Vlen =:= []) of
                true -> Vt1;
                false -> xal_vt_mark_vlen_exact(Vt1, P, Vlen)
            end,
            xal_bind_i64_params_only(
                al_cdr(Params),
                case (is_list(Ptypes) andalso Ptypes =/= []) of
                    true -> al_cdr(Ptypes);
                    false -> nil
                end,
                Vt2,
                Smap,
                Dmap,
                AllowBig
            )
    end.

%% Seeds length-indexed packed-vector facts for typed `lambda` parameters during the typed-vector safety audit.
% local
xal_bind_lambda_vlen_params(Raw, Vt) ->
    case (Raw =:= nil orelse Raw =:= []) of
        true -> Vt;
        false ->
            P = al_car(Raw),
            case ((is_list(P) andalso P =/= []) andalso
                al_truthy(xal_proper_list_p(P)) andalso
                (xal_proper_list_len(P) =:= 2) andalso
                is_atom(al_car(P))) of
                true ->
                    Vl = xal_packed_vec_type_len(al_car(al_cdr(P))),
                    xal_bind_lambda_vlen_params(
                        al_cdr(Raw),
                        case (Vl =:= nil orelse Vl =:= []) of
                            true -> Vt;
                            false -> xal_vt_mark_vlen_exact(Vt, al_car(P), Vl)
                        end
                    );
                false -> xal_bind_lambda_vlen_params(al_cdr(Raw), Vt)
            end
    end.

%% Collects all bound variable symbols from a list of `match` sub-patterns so stale `vt` facts can be cleared.
xal_collect_pat_vars_list(Pats, Vmap, Acc) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> Acc;
        false -> xal_collect_pat_vars_list(al_cdr(Pats), Vmap, xal_collect_pat_vars(al_car(Pats), Vmap, Acc))
    end.

%% Collects variable symbols introduced by a `match` pattern (skipping wildcards, quotes, and nullary constructors).
xal_collect_pat_vars(Pat, Vmap, Acc) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_list(Pat)) of
        true -> Acc;
        false -> case is_atom(Pat) of
            true -> case ((Pat =:= '_') orelse
                ((not (Vmap =:= nil orelse Vmap =:= [])) andalso
                    maps:is_key(Pat, Vmap) andalso
                    al_null(al_at(maps:get(Pat, Vmap, nil), 2)))) of
                true -> Acc;
                false -> al_cons(Pat, Acc)
            end;
            false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                al_truthy(xal_proper_list_p(Pat)) andalso
                is_atom(al_car(Pat))) of
                true -> case (al_truthy(xaln_tag_p(Pat, quote)) orelse (al_car(Pat) =:= '__xa_vec_lit')) of
                    true -> Acc;
                    false -> xal_collect_pat_vars_list(al_cdr(Pat), Vmap, Acc)
                end;
                false -> Acc
            end
        end
    end.

%% Extracts bare or type-annotated binder symbols from `mv-let`/`bind`/`lambda` parameter lists.
xal_extract_bind_syms(Raw, Acc) ->
    case (Raw =:= nil orelse Raw =:= []) of
        true -> Acc;
        false ->
            P = al_car(Raw),
            case is_atom(P) of
                true -> xal_extract_bind_syms(al_cdr(Raw), al_cons(P, Acc));
                false -> case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P))) of
                    true -> xal_extract_bind_syms(al_cdr(Raw), al_cons(al_car(P), Acc));
                    false -> xal_extract_bind_syms(al_cdr(Raw), Acc)
                end
            end
    end.

%% Runs the typed-vector bounds and domain safety audit over a list of expressions.
xal_check_i64vec_list(Exprs, Vt, FnName, Vmap) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> [true];
        false ->
            xal_let_ok(
                (r(xal_check_i64vec_expr(al_car(Exprs), Vt, FnName, Vmap)))(),
                xal_check_i64vec_list(al_cdr(Exprs), Vt, FnName, Vmap)
            )
    end.

%% Infers lightweight `'int`/`'float` result kinds for untyped `let` bindings during the typed-vector safety audit.
xal_audit_infer_val_kind(Rhs, Vt) ->
    case is_atom(Rhs) of
        true -> maps:get(Rhs, Vt, nil);
        false -> case ((is_list(Rhs) andalso Rhs =/= []) andalso
            al_truthy(xal_proper_list_p(Rhs)) andalso
            is_atom(al_car(Rhs))) of
            true -> Hd = al_car(Rhs),
            case ((Hd =:= 'f32-vec-ref') orelse (Hd =:= 'f32-vec-dot') orelse (Hd =:= 'f32-vec-sum')) of
                true -> float;
                false -> case ((Hd =:= 'i32-vec-ref') orelse
                    (Hd =:= 'i32-vec-dot') orelse
                    (Hd =:= 'i32-vec-sum') orelse
                    (Hd =:= 'u8-vec-ref') orelse
                    (Hd =:= 'u8-vec-find') orelse
                    (Hd =:= 'u8-vec-sum') orelse
                    (Hd =:= 'i64-vec-ref') orelse
                    (Hd =:= 'i64-vec-sum') orelse
                    (Hd =:= 'i32-vec-len') orelse
                    (Hd =:= 'u8-vec-len') orelse
                    (Hd =:= 'f32-vec-len') orelse
                    (Hd =:= 'i64-vec-len') orelse
                    (Hd =:= '+') orelse
                    (Hd =:= '-') orelse
                    (Hd =:= '*') orelse
                    (Hd =:= '/') orelse
                    (Hd =:= mod)) of
                    true -> int;
                    false -> nil
                end
            end;
            false -> nil
        end
    end.

%% Audits `let`/`let*` initializers for safe typed-vector ops while propagating fix61, length, and interval facts.
xal_check_i64vec_let_binds_in(Binds, Vt, VtCur, SeqP, BoundSet, FnName, Vmap) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> al_cons(true, VtCur);
        false ->
            B = al_car(Binds),
            case ((is_list(B) andalso B =/= []) andalso (xal_proper_list_len(B) =:= 2)) of
                true ->
                    EvVt = case al_truthy(SeqP) of
                        true -> VtCur;
                        false -> Vt
                    end,
                    Vs = case is_atom(al_car(B)) of
                        true -> al_car(B);
                        false -> case (al_pairp(al_car(B)) andalso is_atom(al_car(al_car(B)))) of
                            true -> al_car(al_car(B));
                            false -> nil
                        end
                    end,
                    Rhs = al_car(al_cdr(B)),
                    xal_let_ok(
                        (r(xal_check_i64vec_expr(Rhs, EvVt, FnName, Vmap)))(),
                        begin
                            Vt1 = case (Vs =:= nil orelse Vs =:= []) of
                                true -> VtCur;
                                false -> xal_vt_clear_nz(VtCur, Vs)
                            end,
                            Rk = case (Vs =:= nil orelse Vs =:= []) of
                                true -> nil;
                                false -> xal_audit_infer_val_kind(Rhs, EvVt)
                            end,
                            Vt1b = case (Rk =:= nil orelse Rk =:= []) of
                                true -> Vt1;
                                false -> al_put(Vt1, Vs, Rk)
                            end,
                            Vt2 = case ((not (Vs =:= nil orelse Vs =:= [])) andalso al_truthy(xal_fix61_expr_p(Rhs, EvVt))) of
                                true -> xal_vt_mark_fix(Vt1b, Vs);
                                false -> Vt1b
                            end,
                            Vt3 = case (Vs =:= nil orelse Vs =:= []) of
                                true -> Vt2;
                                false -> xal_vt_bind_i64vec_info_in(Vt2, Vs, Rhs, EvVt, BoundSet)
                            end,
                            xal_check_i64vec_let_binds_in(al_cdr(Binds), Vt, Vt3, SeqP, BoundSet, FnName, Vmap)
                        end
                    );
                false -> xal_check_i64vec_let_binds_in(al_cdr(Binds), Vt, VtCur, SeqP, BoundSet, FnName, Vmap)
            end
    end.

%% Wrapper around `xal-check-i64vec-let-binds-in` computing the parallel bound-variable set for non-sequential `let`.
xal_check_i64vec_let_binds(Binds, Vt, VtCur, SeqP, FnName, Vmap) ->
    BoundSet = case al_truthy(SeqP) of
        true -> nil;
        false -> xal_collect_let_bound_set(Binds, #{})
    end,
    xal_check_i64vec_let_binds_in(Binds, Vt, VtCur, SeqP, BoundSet, FnName, Vmap).

%% Audits `cond` clauses for typed-vector safety, refining `vt` with each branch predicate and its negation.
xal_check_i64vec_cond(Clauses, Vt, FnName, Vmap) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> [true];
        false ->
            Cl = al_car(Clauses),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xal_proper_list_p(Cl)))) of
                true -> xal_check_i64vec_cond(al_cdr(Clauses), Vt, FnName, Vmap);
                false ->
                    Test = al_car(Cl),
                    Body = al_cdr(Cl),
                    IsElse = (Test =:= true),
                    xal_let_ok(
                        (rt(
                            case al_truthy(IsElse) of
                                true -> [true];
                                false -> xal_check_i64vec_expr(Test, Vt, FnName, Vmap)
                            end
                        ))(),
                        begin
                            VtThen = case al_truthy(IsElse) of
                                true -> Vt;
                                false -> xal_vt_add_nz_from_pred(Test, Vt)
                            end,
                            Rb = xal_check_i64vec_list(Body, VtThen, FnName, Vmap),
                            case al_null(al_car(Rb)) of
                                true -> Rb;
                                false -> case al_truthy(IsElse) of
                                    true -> [true];
                                    false -> xal_check_i64vec_cond(al_cdr(Clauses), xal_vt_add_nz_from_pred(['not', Test], Vt), FnName, Vmap)
                                end
                            end
                        end
                    )
            end
    end.

%% Audits `case` and `match` arm guards and bodies for typed-vector safety while clearing shadowed pattern vars.
xal_check_i64vec_match_clauses(Clauses, Vt, IsMatch, FnName, Vmap) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> [true];
        false ->
            Cl = al_car(Clauses),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xal_proper_list_p(Cl)))) of
                true -> xal_check_i64vec_match_clauses(al_cdr(Clauses), Vt, IsMatch, FnName, Vmap);
                false -> case al_truthy(IsMatch) of
                    true -> Sr = xal_split_match_clause(Cl),
                    case al_null(al_at(Sr, 0)) of
                        true -> xal_check_i64vec_match_clauses(al_cdr(Clauses), Vt, IsMatch, FnName, Vmap);
                        false ->
                            Pat = al_at(Sr, 1),
                            Hasg = al_at(Sr, 2),
                            Guard = al_at(Sr, 3),
                            Body = al_at(Sr, 4),
                            VtArm = xal_vt_clear_syms(Vt, xal_collect_pat_vars(Pat, Vmap, nil)),
                            xal_let_ok(
                                (rg(
                                    case al_truthy(Hasg) of
                                        true -> xal_check_i64vec_expr(Guard, VtArm, FnName, Vmap);
                                        false -> [true]
                                    end
                                ))(),
                                begin
                                    VtBody = case al_truthy(Hasg) of
                                        true -> xal_vt_add_nz_from_pred(Guard, VtArm);
                                        false -> VtArm
                                    end,
                                    xal_let_ok(
                                        (rb(xal_check_i64vec_list(Body, VtBody, FnName, Vmap)))(),
                                        xal_check_i64vec_match_clauses(al_cdr(Clauses), Vt, IsMatch, FnName, Vmap)
                                    )
                                end
                            )
                    end;
                    false -> xal_let_ok(
                        (rb(xal_check_i64vec_list(al_cdr(Cl), Vt, FnName, Vmap)))(),
                        xal_check_i64vec_match_clauses(al_cdr(Clauses), Vt, IsMatch, FnName, Vmap)
                    )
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

