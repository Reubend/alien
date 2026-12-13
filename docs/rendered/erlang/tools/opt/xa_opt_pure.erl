% [Alien pure view (erlang) | 232 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xao_pure_op_p/1, xao_sym_bang_p/1, xao_i64_type_p/1, xao_exact_int_type_p/1, xao_num_type_p/1, xao_int_type_p/1, xao_declared_type_kind/1, xao_declared_type_kind_al/2, xao_list_type_p/1, xao_bind_var_sym/1, xao_bind_var_type/1, xao_rest_kw_p/1, xao_non_int_type_p/1, xao_param_sym/1, xao_param_type/1, xao_shadow_add_params/2, xao_shadow_add_syms/2, xao_intvars_del_syms/2, xao_intvars_del_mut_syms/2, xao_intvars_mark_non_int_syms/2, xao_intvars_del_params/2, xao_mk_non_int_iv/2, xao_mk_list_iv/2, xao_ivk_non_int_p/1, xao_ivk_list_p/1, xao_ivk_type_env/1, xao_intvars_update_binder_params_loop/4, xao_intvars_update_binder_params/2, xao_intvars_update_binder_params_al/3, xao_collect_match_pat_vars/2, xao_collect_match_subpat_vars/2, xao_collect_match_pat_vars_list/2, xao_collect_setq_vars_loop/2, xao_push_vec_or_pair/2, xao_collect_setq_vars/2, xao_collect_setq_vars_list/2, xao_builtin_type_name_p/1, xao_type_fbip_base_p/1, xao_def_length_clash_p/4, xao_inline_refine_type_p/3, xao_builtin_type_ctor_p/1, xao_tctx_epset/1, xao_tctx_aliases/1, xao_aliases_without_tpset/2, xao_tctx_caller_aliases/1, xao_tctx_ctors/1, xao_make_tctx/2, xao_or_has_non_nil_loop/1, xao_or_has_non_nil_p/1, xao_lower_syms_loop/2, xao_push_targs_tag/3, xao_push_targs_ctx/6, xao_lift_targs_stk/2, xao_bind_alias_subst/4, xao_expand_alias_for_list_loop/4, xao_expand_alias_for_list_p/2, xao_reserved_type_alias_name_p/1, xao_type_expr_loop_eff_ctx/5, xao_type_expr_sym_step/11, xao_type_expr_app_step/11, xao_type_expr_loop_eff/4, xao_type_expr_loop/3, xao_type_expr_p_with_eff/4, xao_type_expr_p_with/3, xao_collect_type_aliases_loop/2, xao_str_list_to_set/2, xao_validate_type_aliases_loop/2, xao_collect_and_validate_aliases/2, xao_ret_mentions_result_loop/1, xao_ret_mentions_result_p/1, xao_ret_pred_head_p/1, xao_or_looks_like_pred_loop/2, xao_or_looks_like_pred_with_p/2, xao_or_looks_like_pred_p/1, xao_ret_is_pred_with_p/4, xao_ret_is_pred_p/3, xao_type_hdr_params_valid_loop/2, xao_type_hdr_valid_p/1, xao_type_hdr_name/1, xao_type_hdr_params/1, xao_type_hdr_tparams/1, xao_type_hdr_eparams/1, xao_split_ret_refinement_with_ctx/4, xao_split_ret_refinement_with_eff/3, xao_split_ret_refinement_with/2, xao_split_ret_base_type_with_eff/3, xao_split_ret_base_type_with/2, xao_split_ret_base_type/1, xao_user_struct_ret_p_with_eff/3, xao_user_struct_ret_p_with/2, xao_user_struct_ret_p/1, xao_prefix_has_ensures_p/1, xao_def_root_class/3, xao_opt_root_body/10, xao_prefix_ret_type/1, xao_split_param_info_loop/6, xao_split_param_info_al/5, xao_split_param_info/4, xao_defun_head_p/1, xao_split_contracts_loop/2, xao_cap_name_valid_p/1, xao_valid_cap_sym_p/1, xao_valid_cap_sym_with_p/2, xao_valid_cap_list_with_p/2, xao_valid_cap_list_p/1, xao_valid_cap_spec_with_p/2, xao_valid_cap_spec_p/1, xao_valid_fn_eff_spec_p/2, xao_cap_slot_p/1, xao_prefix_has_cap_p/2, xao_split_def_parts/1, xao_split_def_parts_with/2, xao_hdr_like_p/1, xao_def_body_keep_header/3, xao_binder_type_ok_with_p/2, xao_binder_type_ok_p/1, xao_valid_typed_binder_with_p/2, xao_valid_typed_binder_p/1, xao_valid_typed_binders_with_p/2, xao_valid_typed_binders_p/1, xao_valid_rest_param_with_p/4, xao_valid_def_param_with_p/3, xao_param_seen_add/2, xao_parse_params_loop/7, xao_parse_params_with/5, xao_parse_params/1, xao_valid_lambda_params_with_p/2, xao_split_lambda_parts_with/2, xao_split_lambda_parts/1, xao_valid_lambda_form_with_p/2, xao_valid_lambda_form_p/1, xao_push_bind_vals_sh/3, xao_extend_bind_shadow/2, xao_push_letstar_sh/4, xao_push_exprs_sh/3, xao_push_cond_clauses_sh/3, xao_push_case_clauses_sh/3, xao_nonzero_int_lit_p/1, xao_valid_let_bind_with_p/3, xao_valid_let_binds_with_p/3, xao_valid_let_binds_p/1, xao_valid_cond_clauses_p/1, xao_valid_case_clauses_p/1, xao_split_match_clause/1, xao_valid_match_clauses_p/1, xao_push_match_clauses_sh/3, xao_pure_expr_loop_ctx/3, xao_pure_expr_loop/2, xao_pure_expr_sh_ctx_p/4, xao_pure_expr_sh_p/3, xao_pure_expr_with_p/2, xao_pure_expr_p/1, xao_build_ctors_from_aliases/1, xao_scan_defuns_impure_pass_mod_a/5, xao_scan_defuns_impure_pass_mod/4, xao_scan_defuns_impure_pass_a/4, xao_scan_defuns_impure_pass/3, xao_find_impure_defuns_loop_a/4, xao_find_impure_defuns_with/2, xao_find_impure_defuns/1]).

%% Conservative pure (non-effectful) allowlist: ops with no side effects,
%% I/O, actor, JIT, or mutation. Totality / trap-freedom is tracked separately
%% by xao-total-expr-p so partial pure ops (car, f32-vec-ref, *-get-or,
%% list-head-or, try-parse-lisp, etc.) are never dropped or reordered across traps.
xao_pure_op_p(Sym) ->
    case Sym of
        '+' -> true;
        '-' -> true;
        '*' -> true;
        'fx+' -> true;
        'fx-' -> true;
        'fx*' -> true;
        fxand -> true;
        fxor -> true;
        fxxor -> true;
        fxshl -> true;
        fxshr -> true;
        'fx<' -> true;
        'fx>' -> true;
        'fx<=' -> true;
        'fx>=' -> true;
        'fx=' -> true;
        '<' -> true;
        '>' -> true;
        '<=' -> true;
        '>=' -> true;
        '=' -> true;
        eq -> true;
        equal -> true;
        'not' -> true;
        null -> true;
        pairp -> true;
        numberp -> true;
        stringp -> true;
        symbolp -> true;
        vecp -> true;
        mapp -> true;
        pidp -> true;
        cons -> true;
        list -> true;
        vec -> true;
        'vec-make' -> true;
        car -> true;
        cdr -> true;
        len -> true;
        length -> true;
        'string-length' -> true;
        'vec-len' -> true;
        'vec-append' -> true;
        'vec-push' -> true;
        'vec-sub' -> true;
        'vec-take' -> true;
        'vec-drop' -> true;
        'vec-tail' -> true;
        'map-len' -> true;
        'map-get-or' -> true;
        'get-or' -> true;
        'vec-get-or' -> true;
        'pvec-get-or' -> true;
        'list-head-or' -> true;
        'try-parse-lisp' -> true;
        f64 -> true;
        '%f64' -> true;
        'f64+' -> true;
        'f64-' -> true;
        'f64*' -> true;
        'f64<' -> true;
        'f64>' -> true;
        'f64=' -> true;
        'f64-floor' -> true;
        'f64-ceil' -> true;
        'f64-trunc' -> true;
        'f64-vec-make' -> true;
        'f32-vec-make' -> true;
        'f32-vec-from-list' -> true;
        'f32-vecp' -> true;
        'f64-vecp' -> true;
        'f32-vec-len' -> true;
        'f32-vec-ref' -> true;
        'f32-vec-set' -> true;
        'f32-vec-dot' -> true;
        'f32-vec-add' -> true;
        'f32-vec-scale' -> true;
        'f32-vec-sum' -> true;
        'i32-vec-make' -> true;
        'i32-vec-from-list' -> true;
        'i32-vecp' -> true;
        'i32-vec-len' -> true;
        'i32-vec-ref' -> true;
        'i32-vec-set' -> true;
        'i32-vec-add' -> true;
        'i32-vec-dot' -> true;
        'i32-vec-sum' -> true;
        'u8-vec-make' -> true;
        'u8-vec-from-list' -> true;
        'u8-vecp' -> true;
        'u8-vec-len' -> true;
        'u8-vec-ref' -> true;
        'u8-vec-set' -> true;
        'u8-vec-u16-at' -> true;
        'u8-vec-u32-at' -> true;
        'u8-vec-u56-at' -> true;
        'u8-vec-set-u16' -> true;
        'u8-vec-set-u32' -> true;
        'u8-vec-set-u56' -> true;
        'u8-vec-copy' -> true;
        'u8-vec-fill' -> true;
        'u8-vec-eq-range' -> true;
        'u8-vec-find' -> true;
        'u8-vec-sum' -> true;
        'crc32-ieee-str' -> true;
        'crc32-ieee-u8-vec' -> true;
        'adler32-update' -> true;
        'adler32-combine' -> true;
        _ -> nil
    end.

%% Return true if a symbol starts with '!' (capability tag or linear type sigil).
xao_sym_bang_p(X) ->
    case is_atom(X) of
        true ->
            begin
                S = al_str(X),
                ((al_len(S) > 0) andalso (al_at(S, 0) =:= 33))
            end;
        false -> nil
    end.

%% Check whether a type annotation names the fixnum-backed machine integer (i64 or fixnum): the only integer type
%% whose values are known to carry the 61-bit fix61 range the fixnum-only rewrite families assume.
xao_i64_type_p(Ty) ->
    case is_atom(Ty) of
        true ->
            begin
                S = string:lowercase(al_str(Ty)),
                ((S =:= "i64") orelse (S =:= "fixnum"))
            end;
        false -> nil
    end.

%% Check whether a type annotation names the exact arbitrary-precision integer `int` (alias `integer`). It carries no
%% fix61 range, so wrap-or-trap fixnum reasoning is unavailable on it even though its values are exact integers.
xao_exact_int_type_p(Ty) ->
    case is_atom(Ty) of
        true ->
            begin
                S = string:lowercase(al_str(Ty)),
                ((S =:= "int") orelse (S =:= "integer"))
            end;
        false -> nil
    end.

%% Check whether a type annotation names the numeric union `num` (alias `number`), which widens from i64, int and
%% f64; a `num` value may be a float, so arithmetic over it is unmodelled here and every such rewrite fails closed.
xao_num_type_p(Ty) ->
    case is_atom(Ty) of
        true ->
            begin
                S = string:lowercase(al_str(Ty)),
                ((S =:= "num") orelse (S =:= "number"))
            end;
        false -> nil
    end.

%% Check whether a type annotation names an exact integer type: the fixnum-backed i64/fixnum or the
%% arbitrary-precision int/integer. Exactness alone never licenses a fixnum-only rewrite (see xao-i64-type-p).
xao_int_type_p(Ty) ->
    case xao_i64_type_p(Ty) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xao_exact_int_type_p(Ty)
    end.

%% Unwrap a Wave-T12 refinement type `(Base binder pred ...)` to its base, bounded so a malformed or cyclic
%% annotation cannot loop; any other annotation is returned unchanged.
% local
% -spec xao_decl_type_base(any(), integer()) -> any().
xao_decl_type_base(Ty, Depth) ->
    case ((Depth < 32) andalso al_truthy(xao_refine_type_form_p(Ty, nil, nil))) of
        true -> xao_decl_type_base(al_car(Ty), al_wrap((Depth + 1)));
        false -> Ty
    end.

%% Map a declared binder or parameter annotation to the type-environment kind it forces, or nil when the annotation
%% decides nothing: `int` binds the exact-integer kind (no fix61 facts) and `num` the fail-closed numeric kind, so
%% neither can ever be refined into a fixnum fact by the surrounding RHS or call-site inference. A Wave-T12
%% refinement is classified by its base, so `(int p (>= p 0))` keeps the exact-integer kind of `int`.
xao_declared_type_kind(Ty) ->
    Base = xao_decl_type_base(Ty, 0),
    case al_truthy(xao_exact_int_type_p(Base)) of
        true -> 'exact-int';
        false -> case al_truthy(xao_num_type_p(Base)) of
            true -> num;
            false -> xao_t15_decl_kind(Base, nil, nil)
        end
    end.

%% Resolve a declared annotation to the fail-closed kind it forces, following `(type ...)` aliases (0-parameter and
%% generic, substituting the arguments at the use site) and unwrapping Wave-T12 refinements, with the usual cycle
%% and depth guards, so `(type PosInt (int p (>= p 0)))`, a plain `(type MyInt int)` and `(type (Id a) a)` applied
%% as `(Id num)` all keep the fail-closed kind of their base instead of looking like an unknown type.
% local
% -spec xao_decl_kind_resolve(any(), any(), any(), any(), integer()) -> any().
xao_decl_kind_resolve(Ty, Subst, Aliases, Visiting, Depth) ->
    Base = xao_decl_type_base(Ty, 0),
    case al_truthy(xao_exact_int_type_p(Base)) of
        true -> 'exact-int';
        false -> case al_truthy(xao_num_type_p(Base)) of
            true -> num;
            false -> case (not al_null(xao_t15_decl_kind(Base, Subst, Aliases))) of
                true -> num;
                false -> case (Depth >= 24) of
                    true -> nil;
                    false -> case al_truthy(xao_non_nil_sym_p(Base)) of
                        true -> S = string:lowercase(al_str(Base)),
                        case ((not (Subst =:= nil orelse Subst =:= [])) andalso maps:is_key(S, Subst)) of
                            true -> xao_decl_kind_resolve(maps:get(S, Subst, nil), nil, Aliases, Visiting, al_wrap((Depth + 1)));
                            false -> case ((Aliases =:= nil orelse Aliases =:= []) orelse
                                maps:is_key(S, Visiting) orelse
                                (not maps:is_key(S, Aliases))) of
                                true -> nil;
                                false -> Entry = maps:get(S, Aliases, nil),
                                case ((al_at(Entry, 0) =:= alias) andalso al_null(al_at(Entry, 1))) of
                                    true ->
                                        Eal = case ((al_len(Entry) > 3) andalso (not al_null(al_at(Entry, 3)))) of
                                            true -> al_at(Entry, 3);
                                            false -> Aliases
                                        end,
                                        xao_decl_kind_resolve(al_at(Entry, 2), nil, Eal, al_put(Visiting, S, true), al_wrap((Depth + 1)));
                                    false -> nil
                                end
                            end
                        end;
                        false -> case ((is_list(Base) andalso Base =/= []) andalso
                            al_truthy(xao_proper_list_p(Base)) andalso
                            al_truthy(xao_non_nil_sym_p(al_car(Base))) andalso
                            (not (Aliases =:= nil orelse Aliases =:= []))) of
                            true -> S_1 = string:lowercase(al_str(al_car(Base))),
                            Args = al_cdr(Base),
                            case (maps:is_key(S_1, Visiting) orelse (not maps:is_key(S_1, Aliases))) of
                                true -> nil;
                                false ->
                                    Entry_1 = maps:get(S_1, Aliases, nil),
                                    case ((al_at(Entry_1, 0) =:= alias) andalso
                                        (not al_null(al_at(Entry_1, 1))) andalso
                                        (xao_proper_list_len(Args) =:= xao_proper_list_len(al_at(Entry_1, 1)))) of
                                        true ->
                                            Eal_1 = case ((al_len(Entry_1) > 3) andalso (not al_null(al_at(Entry_1, 3)))) of
                                                true -> al_at(Entry_1, 3);
                                                false -> Aliases
                                            end,
                                            xao_decl_kind_resolve(
                                                al_at(Entry_1, 2),
                                                xao_tyuse_bind(al_at(Entry_1, 1), Args, Subst, #{}),
                                                Eal_1,
                                                al_put(Visiting, S_1, true),
                                                al_wrap((Depth + 1))
                                            );
                                        false -> nil
                                    end
                            end;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Alias-aware declared kind: same contract as xao-declared-type-kind, but an annotation naming a declared alias is
%% followed to its target first, so an `int` or `num` reached through an alias still fails closed.
xao_declared_type_kind_al(Ty, Aliases) ->
    case (Aliases =:= nil orelse Aliases =:= []) of
        true -> xao_declared_type_kind(Ty);
        false -> xao_decl_kind_resolve(Ty, nil, Aliases, #{}, 0)
    end.

%% Check whether a type annotation names a list type (bare list or parameterized (list T)).
xao_list_type_p(Ty) ->
    ((is_atom(Ty) andalso (string:lowercase(al_str(Ty)) =:= "list")) orelse
        ((is_list(Ty) andalso Ty =/= []) andalso
            is_atom(al_car(Ty)) andalso
            (string:lowercase(al_str(al_car(Ty))) =:= "list"))).

%% Extract the bound variable symbol from an untyped or typed let/let* binding pair (rejecting `&rest` and malformed shapes).
xao_bind_var_sym(B) ->
    case (not (is_list(B) andalso B =/= [])) of
        true -> nil;
        false -> case al_null(al_car(B)) of
            true -> '__xa_nil_sym';
            false -> case (is_atom(al_car(B)) andalso (not al_truthy(xao_rest_kw_p(al_car(B))))) of
                true -> al_car(B);
                false -> case (al_pairp(al_car(B)) andalso
                    al_truthy(xao_list_len_eq(al_car(B), 2)) andalso
                    al_null(al_car(al_car(B)))) of
                    true -> '__xa_nil_sym';
                    false -> case (al_pairp(al_car(B)) andalso
                        al_truthy(xao_list_len_eq(al_car(B), 2)) andalso
                        is_atom(al_car(al_car(B))) andalso
                        (not al_truthy(xao_rest_kw_p(al_car(al_car(B)))))) of
                        true -> al_car(al_car(B));
                        false -> nil
                    end
                end
            end
        end
    end.

%% Extract the optional type annotation from a typed let/let* binding pair.
xao_bind_var_type(B) ->
    case ((is_list(B) andalso B =/= []) andalso
        al_pairp(al_car(B)) andalso
        al_pairp(al_cdr(al_car(B))) andalso
        al_null(al_cdr(al_cdr(al_car(B))))) of
        true -> al_car(al_cdr(al_car(B)));
        false -> nil
    end.

%% Return true if a form is the `&rest` variadic parameter keyword symbol.
% -spec xao_rest_kw_p(any()) -> boolean().
xao_rest_kw_p(X) ->
    case al_truthy(xao_non_nil_sym_p(X)) of
        true ->
            (string:lowercase(al_str(X)) =:= "&rest");
        false -> nil
    end.

%% Return true if a declared type annotation is non-empty and names no exact integer type (so neither i64/fixnum nor
%% int/integer); such a binder gets no integer facts at all.
% -spec xao_non_int_type_p(any()) -> boolean().
xao_non_int_type_p(Ty) ->
    ((not (Ty =:= nil orelse Ty =:= [])) andalso (not al_truthy(xao_int_type_p(Ty)))).

%% Extract the parameter symbol from a bare, typed, or refined function parameter spec, skipping `&rest`.
xao_param_sym(P) ->
    case (P =:= nil orelse P =:= []) of
        true -> '__xa_nil_sym';
        false -> case al_truthy(xao_rest_kw_p(P)) of
            true -> nil;
            false -> case is_atom(P) of
                true -> P;
                false -> case ((is_list(P) andalso P =/= []) andalso
                    (al_null(al_car(P)) orelse is_atom(al_car(P))) andalso
                    (not al_truthy(xao_rest_kw_p(al_car(P)))) andalso
                    al_pairp(al_cdr(P)) andalso
                    (al_null(al_cdr(al_cdr(P))) orelse
                        (al_pairp(al_cdr(al_cdr(P))) andalso al_null(al_cdr(al_cdr(al_cdr(P))))))) of
                    true -> case al_null(al_car(P)) of
                        true -> '__xa_nil_sym';
                        false -> al_car(P)
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Extract the optional type annotation from a typed or refined function parameter spec.
xao_param_type(P) ->
    case ((is_list(P) andalso P =/= []) andalso
        (al_null(al_car(P)) orelse is_atom(al_car(P))) andalso
        (not al_truthy(xao_rest_kw_p(al_car(P)))) andalso
        al_pairp(al_cdr(P)) andalso
        (al_null(al_cdr(al_cdr(P))) orelse
            (al_pairp(al_cdr(al_cdr(P))) andalso al_null(al_cdr(al_cdr(al_cdr(P))))))) of
        true -> al_car(al_cdr(P));
        false -> nil
    end.

%% Record all parameter names from a parameter list into the lexical shadow map.
% -spec xao_shadow_add_params(list(any()), xao_shadow_set()) -> xao_shadow_set().
xao_shadow_add_params(Params, Shadow) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Shadow;
        false ->
            Ps = xao_param_sym(al_car(Params)),
            case (Ps =:= nil orelse Ps =:= []) of
                true -> xao_shadow_add_params(al_cdr(Params), Shadow);
                false -> xao_shadow_add_params(al_cdr(Params), al_put(Shadow, Ps, true))
            end
    end.

%% Record a list of bound variable symbols (including nil sentinel) into the lexical shadow map.
% -spec xao_shadow_add_syms(list(any()), xao_shadow_set()) -> xao_shadow_set().
xao_shadow_add_syms(Syms, Shadow) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Shadow;
        false ->
            S = al_car(Syms),
            case (S =:= nil orelse S =:= []) of
                true -> xao_shadow_add_syms(al_cdr(Syms), al_put(Shadow, '__xa_nil_sym', true));
                false -> case is_atom(S) of
                    true -> xao_shadow_add_syms(al_cdr(Syms), al_put(Shadow, S, true));
                    false -> xao_shadow_add_syms(al_cdr(Syms), Shadow)
                end
            end
    end.

%% Remove shadowed symbols from the known integer/list/non-int type environment.
% -spec xao_intvars_del_syms(list(any()), xao_sym_any_map()) -> xao_sym_any_map().
xao_intvars_del_syms(Syms, Iv) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Iv;
        false ->
            S = al_car(Syms),
            case is_atom(S) of
                true -> xao_intvars_del_syms(al_cdr(Syms), maps:remove(S, Iv));
                false -> xao_intvars_del_syms(al_cdr(Syms), Iv)
            end
    end.

%% Mark setq-mutated symbols as `'non-int` so mutation invalidates integer/list facts and blocks i64 laws on reassigned variables.
%% A variable whose kind came from an `int` or `num` type keeps a fail-closed numeric kind instead: its value is no
%% longer a known exact integer, but it may still be one, so no fixnum-only or custom rewrite may observe it.
% -spec xao_intvars_del_mut_syms(list(any()), xao_sym_any_map()) -> xao_sym_any_map().
xao_intvars_del_mut_syms(Syms, Iv) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Iv;
        false ->
            S = al_car(Syms),
            case is_atom(S) of
                true ->
                    xao_intvars_del_mut_syms(
                        al_cdr(Syms),
                        al_put(Iv, S, case al_truthy(xao_var_is_nonfix_typed_p(S, Iv)) of
                            true -> num;
                            false -> 'non-int'
                        end)
                    );
                false -> xao_intvars_del_mut_syms(al_cdr(Syms), Iv)
            end
    end.

%% Mark a list of newly bound pattern or binder symbols as `'non-int` in the type environment.
% -spec xao_intvars_mark_non_int_syms(list(any()), xao_sym_any_map()) -> xao_sym_any_map().
xao_intvars_mark_non_int_syms(Syms, Iv) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Iv;
        false ->
            S = al_car(Syms),
            case is_atom(S) of
                true -> xao_intvars_mark_non_int_syms(al_cdr(Syms), al_put(Iv, S, 'non-int'));
                false -> xao_intvars_mark_non_int_syms(al_cdr(Syms), Iv)
            end
    end.

%% Remove parameter names from the known integer/list type environment on inner binder entry.
% -spec xao_intvars_del_params(list(any()), xao_sym_any_map()) -> xao_sym_any_map().
xao_intvars_del_params(Params, Iv) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Iv;
        false ->
            Ps = xao_param_sym(al_car(Params)),
            case (Ps =:= nil orelse Ps =:= []) of
                true -> xao_intvars_del_params(al_cdr(Params), Iv);
                false -> xao_intvars_del_params(al_cdr(Params), maps:remove(Ps, Iv))
            end
    end.

%% Build a typed `'non-int` type-env entry carrying the declared type and its defining alias map for match-binder resolution.
xao_mk_non_int_iv(Ty, Aliases) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> 'non-int';
        false -> ['non-int' | al_cons(Ty, Aliases)]
    end.

%% Build a typed `'list` type-env entry carrying the declared list type and its defining alias map.
xao_mk_list_iv(Ty, Aliases) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> list;
        false -> [list | al_cons(Ty, Aliases)]
    end.

%% Return true if a type-environment entry represents a non-integer value (bare `'non-int` or typed `('non-int . (ty . al))`).
% -spec xao_ivk_non_int_p(any()) -> boolean().
xao_ivk_non_int_p(K) ->
    ((K =:= 'non-int') orelse ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= 'non-int'))).

%% Return true if a type-environment entry represents a list value (bare `'list` or typed `('list . (ty . al))`).
% -spec xao_ivk_list_p(any()) -> boolean().
xao_ivk_list_p(K) ->
    ((K =:= list) orelse ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= list))).

%% Extract the `(ty . aliases)` pair from a typed `'non-int` or `'list` type-environment entry, or nil if untyped.
xao_ivk_type_env(K) ->
    case ((is_list(K) andalso K =/= []) andalso
        ((al_car(K) =:= 'non-int') orelse (al_car(K) =:= list)) andalso
        al_pairp(al_cdr(K))) of
        true -> al_cdr(K);
        false -> nil
    end.

%% Tail-recursive binder parameter environment updater tracking `&rest` so both typed and bare rest params are marked `'non-int`;
%% a declared `int` or `num` binder takes its fail-closed kind instead of inheriting any outer fixnum fact.
% -spec xao_intvars_update_binder_params_loop(list(any()), xao_sym_any_map(), boolean(), any()) -> xao_sym_any_map().
xao_intvars_update_binder_params_loop(Params, Iv, AfterRest, Aliases) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Iv;
        false ->
            P = al_car(Params),
            case al_truthy(xao_rest_kw_p(P)) of
                true -> xao_intvars_update_binder_params_loop(al_cdr(Params), Iv, true, Aliases);
                false ->
                    Ps = xao_param_sym(P),
                    Pt = xao_param_type(P),
                    Dk = xao_declared_type_kind_al(Pt, Aliases),
                    case (Ps =:= nil orelse Ps =:= []) of
                        true -> xao_intvars_update_binder_params_loop(al_cdr(Params), Iv, AfterRest, Aliases);
                        false ->
                            xao_intvars_update_binder_params_loop(
                                al_cdr(Params),
                                case al_truthy(AfterRest) of
                                    true -> al_put(Iv, Ps, 'non-int');
                                    false -> case (not (Dk =:= nil orelse Dk =:= [])) of
                                        true -> al_put(Iv, Ps, Dk);
                                        false -> case al_truthy(xao_non_int_type_p(Pt)) of
                                            true -> al_put(Iv, Ps, xao_mk_non_int_iv(Pt, Aliases));
                                            false -> maps:remove(Ps, Iv)
                                        end
                                    end
                                end,
                                AfterRest,
                                Aliases
                            )
                    end
            end
    end.

%% Update the type environment on lambda or bind/mv-let entry: drop outer facts and mark rest or non-int binders as `'non-int`.
% -spec xao_intvars_update_binder_params(list(any()), xao_sym_any_map()) -> xao_sym_any_map().
xao_intvars_update_binder_params(Params, Iv) ->
    xao_intvars_update_binder_params_loop(Params, Iv, nil, nil).

%% Alias-aware lambda binder environment update: a binder annotated with a declared alias of `int` or `num` keeps
%% that fail-closed kind instead of reading as an unknown, non-integer type.
% -spec xao_intvars_update_binder_params_al(list(any()), xao_sym_any_map(), any()) -> xao_sym_any_map().
xao_intvars_update_binder_params_al(Params, Iv, Aliases) ->
    xao_intvars_update_binder_params_loop(Params, Iv, nil, Aliases).

%% Collect variable symbols bound by a match/recv-match pattern, skipping wildcards and literals. A bare
%% top-level `else` clause head is the catch-all and binds nothing; an `else` nested in a pattern is a variable.
xao_collect_match_pat_vars(Pat, Acc) ->
    case (Pat =:= 'else') of
        true -> Acc;
        false -> xao_collect_match_subpat_vars(Pat, Acc)
    end.

%% Collect variable symbols bound by a (sub-)pattern, where every symbol except `_`, `nil` and `t` binds.
xao_collect_match_subpat_vars(Pat, Acc) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_list(Pat)) of
        true -> Acc;
        false -> case is_atom(Pat) of
            true -> case (Pat =:= '_') of
                true -> Acc;
                false -> al_cons(Pat, Acc)
            end;
            false -> case (is_list(Pat) andalso Pat =/= []) of
                true -> case (is_atom(al_car(Pat)) andalso ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit'))) of
                    true -> Acc;
                    false -> case al_truthy(xao_t18_ty_pat_p(Pat)) of
                        true -> case (al_pairp(al_cdr(Pat)) andalso al_pairp(al_cdr(al_cdr(Pat)))) of
                            true -> xao_collect_match_subpat_vars(al_car(al_cdr(Pat)), Acc);
                            false -> Acc
                        end;
                        false -> case al_truthy(xao_t18_rec_pat_p(Pat)) of
                            true -> xao_t18_collect_rec_pat_vars(al_cdr(Pat), Acc);
                            false -> xao_collect_match_pat_vars_list(al_cdr(Pat), Acc)
                        end
                    end
                end;
                false -> Acc
            end
        end
    end.

%% Collect bound pattern variables across a proper or dotted list of sub-patterns.
xao_collect_match_pat_vars_list(Pats, Acc) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> Acc;
        false -> case (is_list(Pats) andalso Pats =/= []) of
            true -> xao_collect_match_pat_vars_list(al_cdr(Pats), xao_collect_match_subpat_vars(al_car(Pats), Acc));
            false -> xao_collect_match_subpat_vars(Pats, Acc)
        end
    end.

%% Iteratively scan expressions (skipping quote) for variables mutated by setq so type facts are invalidated.
xao_collect_setq_vars_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(E) andalso E =/= [])) of
                true -> xao_collect_setq_vars_loop(Rem, Acc);
                false ->
                    Hd = al_car(E),
                    case (not is_atom(Hd)) of
                        true -> xao_collect_setq_vars_loop(xao_push_vec_or_pair(E, Rem), Acc);
                        false -> case ((Hd =:= 'pack-dyn') andalso al_pairp(al_cdr(E))) of
                            true -> xao_collect_setq_vars_loop(xao_push_vec_or_pair(al_cdr(al_cdr(E)), Rem), Acc);
                            false -> case ((Hd =:= setq) andalso al_pairp(al_cdr(E)) andalso is_atom(al_car(al_cdr(E)))) of
                                true -> xao_collect_setq_vars_loop(
                                    xao_push_vec_or_pair(al_cdr(al_cdr(E)), Rem),
                                    al_cons(al_car(al_cdr(E)), Acc)
                                );
                                false -> xao_collect_setq_vars_loop(xao_push_vec_or_pair(al_cdr(E), Rem), Acc)
                            end
                        end
                    end
            end
    end.

%% Push elements of a list or dotted pair onto an iterative traversal stack.
xao_push_vec_or_pair(Xs, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xao_push_vec_or_pair(al_cdr(Xs), al_cons(al_car(Xs), Stk));
            false -> al_cons(Xs, Stk)
        end
    end.

%% Collect all variable symbols targeted by setq anywhere within a single expression.
xao_collect_setq_vars(Expr, Acc) ->
    xao_collect_setq_vars_loop([Expr], Acc).

%% Collect all variable symbols targeted by setq across a sequence of expressions.
xao_collect_setq_vars_list(Exprs, Acc) ->
    xao_collect_setq_vars_loop(xao_push_vec_or_pair(Exprs, nil), Acc).

%% Recognize built-in Alien type names to distinguish them from user-defined structs.
xao_builtin_type_name_p(S) ->
    ((S =:= "any") orelse
        (S =:= "val") orelse
        (S =:= "t") orelse
        (S =:= "nil") orelse
        (S =:= "i64") orelse
        (S =:= "int") orelse
        (S =:= "fixnum") orelse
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
        (S =:= "pair") orelse
        (S =:= "list") orelse
        (S =:= "fn") orelse
        (S =:= "function") orelse
        (S =:= "values") orelse
        (S =:= "struct") orelse
        (S =:= "future") orelse
        (S =:= "tuple") orelse
        (S =:= "?") orelse
        (S =:= "or")).

%% Recognize container base types eligible for the ! uniqueness prefix.
xao_type_fbip_base_p(S) ->
    ((S =:= "vec") orelse
        (S =:= "map") orelse
        (S =:= "i64-vec") orelse
        (S =:= "f64-vec") orelse
        (S =:= "f32-vec") orelse
        (S =:= "i32-vec") orelse
        (S =:= "u8-vec")).

%% Recognize specialized typed-vector constructors eligible for a length literal argument N.
% local
% -spec xao_typed_vec_ctor_p(string()) -> boolean().
xao_typed_vec_ctor_p(S) ->
    ((S =:= "i64-vec") orelse
        (S =:= "f64-vec") orelse
        (S =:= "f32-vec") orelse
        (S =:= "i32-vec") orelse
        (S =:= "u8-vec")).

%% Recognize unique (!-prefixed) specialized typed-vector constructors eligible for a length literal argument N.
% local
% -spec xao_uniq_typed_vec_ctor_p(string()) -> boolean().
xao_uniq_typed_vec_ctor_p(S) ->
    ((S =:= "!i64-vec") orelse
        (S =:= "!f64-vec") orelse
        (S =:= "!f32-vec") orelse
        (S =:= "!i32-vec") orelse
        (S =:= "!u8-vec")).

%% Return true if a form is an exact non-negative integer literal within the length-indexed vector bound (0..1048576).
% local
% -spec xao_valid_vec_len_p(any()) -> boolean().
xao_valid_vec_len_p(X) ->
    (is_number(X) andalso (not is_float(X)) andalso (X >= 0) andalso (X =< 1048576)).

%% Wave-T12 #5 / Wave-T21 Pillar C: a vector length slot is a literal, header length variable, or bounded linear length expression.
% local
% -spec xao_vec_len_ctx_p(any(), any(), any(), integer()) -> boolean().
xao_vec_len_ctx_p(X, Tpset, Subst, Depth) ->
    xao_t21_vec_len_ctx_p(X, Tpset, Subst, Depth).

%% Position legality for a vector length slot (compound lengths allowed at top-level, `(? ...)`, and `fn`; atomic in record fields).
% local
% -spec xao_vec_len_pos_ok_p(any(), any()) -> boolean().
xao_vec_len_pos_ok_p(X, Intarg) ->
    xao_t21_len_pos_ok_p(X, Intarg).

%% One header binder is either the element type or a length variable of a vector type, never both.
% local
% -spec xao_vec_elem_len_clash_p(any(), any()) -> boolean().
xao_vec_elem_len_clash_p(Elem, Lenx) ->
    xao_t21_len_mentions_p(Elem, Lenx).

%% Record a header binder occurrence; only names bound by the enclosing generic header matter, since a free symbol
%% is rejected elsewhere.
% local
% -spec xao_tyuse_note(string(), any(), any()) -> any().
xao_tyuse_note(S, Tpset, Acc) ->
    case ((not (Tpset =:= nil orelse Tpset =:= [])) andalso maps:is_key(S, Tpset)) of
        true -> al_put(Acc, S, true);
        false -> Acc
    end.

%% Follow a symbol through the alias-argument substitution so a binder passed into a generic alias is scored in the
%% position the alias actually uses it in, not the position it was written in.
% local
% -spec xao_tyuse_resolve(any(), any(), integer()) -> any().
xao_tyuse_resolve(Ty, Subst, Depth) ->
    case ((Depth < 16) andalso
        al_truthy(xao_non_nil_sym_p(Ty)) andalso
        (not (Subst =:= nil orelse Subst =:= [])) andalso
        maps:is_key(string:lowercase(al_str(Ty)), Subst)) of
        true -> xao_tyuse_resolve(maps:get(string:lowercase(al_str(Ty)), Subst, nil), Subst, al_wrap((Depth + 1)));
        false -> Ty
    end.

%% Score a vector length slot (atomic or compound linear expression), resolving through alias substitutions.
% local
xao_tyuse_len_note(X, Subst, Tpset, Lset) ->
    xao_t21_tyuse_len_note(X, Subst, Tpset, Lset).

%% Queue every argument of an applied type for scanning in the enclosing substitution scope.
% local
% -spec xao_tyuse_push(any(), any(), integer(), any()) -> any().
xao_tyuse_push(Args, Subst, Depth, Stk) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> Stk;
        false -> xao_tyuse_push(al_cdr(Args), Subst, Depth, al_cons(al_vec([al_car(Args), Subst, Depth]), Stk))
    end.

%% Bind a generic alias's parameters to the concrete arguments at this use site, resolving each argument in the
%% caller's own substitution so nested alias applications stay accurate.
% local
xao_tyuse_bind(Aparams, Args, Subst, Acc) ->
    case ((not (is_list(Aparams) andalso Aparams =/= [])) orelse
        (not (is_list(Args) andalso Args =/= []))) of
        true -> Acc;
        false ->
            xao_tyuse_bind(
                al_cdr(Aparams),
                al_cdr(Args),
                Subst,
                al_put(Acc, al_car(Aparams), xao_tyuse_resolve(al_car(Args), Subst, 0))
            )
    end.

%% Explicit-stack scan of a signature's surface types collecting, per header binder, whether it is used as a vector
%% LENGTH index and whether it is used as an element or ordinary type, expanding declared generic aliases on the
%% way. Returns `(lset . eset)`, or nil when the fuel runs out so the caller can fail safe.
% local
% -spec xao_tyuse_loop(any(), any(), any(), integer(), any(), any()) -> any().
xao_tyuse_loop(Stk, Tpset, Aliases, Fuel, Lset, Eset) ->
    case (Fuel =< 0) of
        true -> nil;
        false -> case (Stk =:= nil orelse Stk =:= []) of
            true -> al_cons(Lset, Eset);
            false -> It = al_car(Stk),
            Ty = al_at(It, 0),
            Subst = al_at(It, 1),
            Depth = al_at(It, 2),
            Rem = al_cdr(Stk),
            case al_truthy(xao_non_nil_sym_p(Ty)) of
                true -> S = string:lowercase(al_str(Ty)),
                case ((not (Subst =:= nil orelse Subst =:= [])) andalso maps:is_key(S, Subst) andalso (Depth < 24)) of
                    true ->
                        xao_tyuse_loop(
                            al_cons(al_vec([maps:get(S, Subst, nil), nil, al_wrap((Depth + 1))]), Rem),
                            Tpset,
                            Aliases,
                            al_wrap((Fuel - 1)),
                            Lset,
                            Eset
                        );
                    false -> xao_tyuse_loop(Rem, Tpset, Aliases, al_wrap((Fuel - 1)), Lset, xao_tyuse_note(S, Tpset, Eset))
                end;
                false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                    al_truthy(xao_proper_list_p(Ty)) andalso
                    al_truthy(xao_non_nil_sym_p(al_car(Ty)))) of
                    true -> S_1 = string:lowercase(al_str(al_car(Ty))),
                    Args = al_cdr(Ty),
                    Argc = xao_proper_list_len(Args),
                    Entry = case ((not (Aliases =:= nil orelse Aliases =:= [])) andalso maps:is_key(S_1, Aliases)) of
                        true -> maps:get(S_1, Aliases, nil);
                        false -> nil
                    end,
                    case (S_1 =:= "quote") of
                        true -> xao_tyuse_loop(Rem, Tpset, Aliases, al_wrap((Fuel - 1)), Lset, Eset);
                        false -> case (((S_1 =:= "vec") orelse (S_1 =:= "!vec") orelse (S_1 =:= "&vec")) andalso (Argc =:= 2)) of
                            true -> xao_tyuse_loop(
                                al_cons(al_vec([al_car(Args), Subst, Depth]), Rem),
                                Tpset,
                                Aliases,
                                al_wrap((Fuel - 1)),
                                xao_tyuse_len_note(al_car(al_cdr(Args)), Subst, Tpset, Lset),
                                Eset
                            );
                            false -> case (al_truthy(xao_t21_any_packed_vec_ctor_p(S_1)) andalso (Argc =:= 1)) of
                                true -> xao_tyuse_loop(
                                    Rem,
                                    Tpset,
                                    Aliases,
                                    al_wrap((Fuel - 1)),
                                    xao_tyuse_len_note(al_car(Args), Subst, Tpset, Lset),
                                    Eset
                                );
                                false -> case ((not (Entry =:= nil orelse Entry =:= [])) andalso
                                    (al_at(Entry, 0) =:= alias) andalso
                                    (Depth < 24) andalso
                                    (Argc =:= xao_proper_list_len(al_at(Entry, 1)))) of
                                    true -> xao_tyuse_loop(
                                        al_cons(al_vec([al_at(Entry, 2), xao_tyuse_bind(al_at(Entry, 1), Args, Subst, #{}), al_wrap((Depth + 1))]), Rem),
                                        Tpset,
                                        Aliases,
                                        al_wrap((Fuel - 1)),
                                        Lset,
                                        Eset
                                    );
                                    false -> xao_tyuse_loop(
                                        xao_tyuse_push(Args, Subst, Depth, Rem),
                                        Tpset,
                                        Aliases,
                                        al_wrap((Fuel - 1)),
                                        Lset,
                                        xao_tyuse_note(S_1, Tpset, Eset)
                                    )
                                end
                            end
                        end
                    end;
                    false -> xao_tyuse_loop(Rem, Tpset, Aliases, al_wrap((Fuel - 1)), Lset, Eset)
                end
            end
        end
    end.

%% Return true when any scanned binder is used both ways.
% local
% -spec xao_tyuse_clash_loop(list(string()), any()) -> boolean().
xao_tyuse_clash_loop(Ks, Eset) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case maps:is_key(al_car(Ks), Eset) of
            true -> true;
            false -> xao_tyuse_clash_loop(al_cdr(Ks), Eset)
        end
    end.

%% Collect the declared type of every parameter spec (bare, typed or refined) for the signature scan.
% local
xao_tyuse_param_types(Params, Acc) ->
    case (not (is_list(Params) andalso Params =/= [])) of
        true -> Acc;
        false ->
            Pt = xao_param_type(al_car(Params)),
            xao_tyuse_param_types(
                al_cdr(Params),
                case (Pt =:= nil orelse Pt =:= []) of
                    true -> Acc;
                    false -> al_cons(Pt, Acc)
                end
            )
    end.

%% A header binder that is both a vector length index and an element or ordinary type makes the whole signature
%% unclassifiable (`alien-verify` rejects it), so alien-opt must keep such a def verbatim rather than optimize
%% around an annotation it cannot read. Fails safe: an exhausted scan budget also reports a clash.
% -spec xao_def_length_clash_p(any(), any(), any(), any()) -> boolean().
xao_def_length_clash_p(Params, Rawret, Tpset, Aliases) ->
    case ((Tpset =:= nil orelse Tpset =:= []) orelse al_null(maps:keys(Tpset))) of
        true -> nil;
        false ->
            Tys = xao_tyuse_param_types(
                Params,
                case (Rawret =:= nil orelse Rawret =:= []) of
                    true -> nil;
                    false -> [Rawret]
                end
            ),
            R = xao_tyuse_loop(xao_tyuse_push(Tys, nil, 0, nil), Tpset, Aliases, 4096, #{}, #{}),
            case (R =:= nil orelse R =:= []) of
                true -> true;
                false -> xao_tyuse_clash_loop(maps:keys(al_car(R)), al_cdr(R))
            end
    end.

%% Wave-T12 #4: a singleton symbol literal type `'ok` reads as `(quote ok)`; only a real symbol qualifies, so
%% `'nil`, `'t`, `'3`, `'"s"` and `'(a b)` are not singleton symbol types.
% local
% -spec xao_sym_lit_type_p(any()) -> boolean().
xao_sym_lit_type_p(X) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case al_truthy(xao_list_len_eq(X, 2)) of
                true ->
                    case (al_car(X) =:= quote) of
                        true ->
                            case al_truthy(xao_non_nil_sym_p(al_car(al_cdr(X)))) of
                                true ->
                                    ((not (al_car(al_cdr(X)) =:= true)) andalso (al_len(al_str(al_car(al_cdr(X)))) > 0));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% A singleton symbol type declares one exact symbol value, so it is legal only in parameter, return, union member
%% and struct or ADT field positions, never nested inside a container type argument.
% local
% -spec xao_sym_lit_type_pos_p(any()) -> boolean().
xao_sym_lit_type_pos_p(Intarg) ->
    ((Intarg =:= nil orelse Intarg =:= []) orelse (Intarg =:= 'or') orelse (Intarg =:= field)).

%% Membership test for one quoted symbol among the remaining members of a union type.
% local
% -spec xao_sym_lit_member_p(any(), any()) -> boolean().
xao_sym_lit_member_p(S, Rest) ->
    case (not (is_list(Rest) andalso Rest =/= [])) of
        true -> nil;
        false -> case (al_truthy(xao_sym_lit_type_p(al_car(Rest))) andalso (al_car(al_cdr(al_car(Rest))) =:= S)) of
            true -> true;
            false -> xao_sym_lit_member_p(S, al_cdr(Rest))
        end
    end.

%% Does this union member tree contain a singleton symbol literal? A nested union carrying one cannot be checked
%% for coverage or duplicates by a flat scan, so a union mixing nesting with singletons is treated as malformed.
% local
% -spec xao_union_has_sym_lit_p(any(), integer()) -> boolean().
xao_union_has_sym_lit_p(Args, Depth) ->
    case ((not (is_list(Args) andalso Args =/= [])) orelse (Depth >= 16)) of
        true -> nil;
        false -> case al_truthy(xao_sym_lit_type_p(al_car(Args))) of
            true -> true;
            false -> case (al_pairp(al_car(Args)) andalso
                al_truthy(xao_proper_list_p(al_car(Args))) andalso
                al_truthy(xao_non_nil_sym_p(al_car(al_car(Args)))) andalso
                (string:lowercase(al_str(al_car(al_car(Args)))) =:= "or") andalso
                al_truthy(xao_union_has_sym_lit_p(al_cdr(al_car(Args)), al_wrap((Depth + 1))))) of
                true -> true;
                false -> xao_union_has_sym_lit_p(al_cdr(Args), Depth)
            end
        end
    end.

%% A nested union inside a union whose members include singleton symbol literals is rejected, matching the
%% verifier, which only reads a FLAT closed union of singleton symbols.
% local
% -spec xao_union_nested_sym_p(any()) -> boolean().
xao_union_nested_sym_p(Args) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Args)) andalso
            al_truthy(xao_proper_list_p(al_car(Args))) andalso
            al_truthy(xao_non_nil_sym_p(al_car(al_car(Args)))) andalso
            (string:lowercase(al_str(al_car(al_car(Args)))) =:= "or") andalso
            al_truthy(xao_union_has_sym_lit_p(al_cdr(al_car(Args)), 0))) of
            true -> true;
            false -> xao_union_nested_sym_p(al_cdr(Args))
        end
    end.

%% A union repeating one singleton symbol literal is rejected by the Wave-T12 grammar, so alien-opt treats it as
%% malformed and keeps the declaration verbatim rather than optimizing around it.
% local
% -spec xao_or_dup_sym_lit_p(any()) -> boolean().
xao_or_dup_sym_lit_p(Args) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> nil;
        false -> case (al_truthy(xao_sym_lit_type_p(al_car(Args))) andalso
            al_truthy(xao_sym_lit_member_p(al_car(al_cdr(al_car(Args))), al_cdr(Args)))) of
            true -> true;
            false -> xao_or_dup_sym_lit_p(al_cdr(Args))
        end
    end.

%% Wave-T12 #6: every predicate of a refinement type is a contract form, so a non-pair in the predicate tail means
%% the form is an ordinary applied type rather than a refinement.
% local
% -spec xao_refine_preds_p(any()) -> boolean().
xao_refine_preds_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> nil;
            false -> case (al_pairp(al_car(Ps)) andalso (not al_truthy(xao_fl_form_p(al_car(Ps))))) of
                true -> xao_refine_preds_p(al_cdr(Ps));
                false -> nil
            end
        end
    end.

%% A refinement binder names the refined value itself, so it must be a fresh plain symbol: `t`, an effect sigil, a
%% qualified name, a builtin type name or a declared nominal `struct`/`data` name would make the form an ordinary
%% applied type instead. Type aliases are per-declaration and do not block binders in other aliases, so
%% `(type P (i64 p (>= p 1)))` and `(type Q (i64 p (<= p 10)))` coexist cleanly.
% local
% -spec xao_refine_binder_p(any(), any(), any()) -> boolean().
xao_refine_binder_p(B, CurAl, Visiting) ->
    case al_truthy(xao_non_nil_sym_p(B)) of
        true ->
            case (not (B =:= true)) of
                true ->
                    case (not al_truthy(xao_sym_bang_p(B))) of
                        true ->
                            begin
                                S = string:lowercase(al_str(B)),
                                ((al_len(S) > 0) andalso
                                    (not al_truthy(xao_str_has_slash(S))) andalso
                                    (not (S =:= "_")) andalso
                                    (not al_truthy(xao_builtin_type_name_p(S))) andalso
                                    (not al_truthy(xao_builtin_type_ctor_p(S))) andalso
                                    ((CurAl =:= nil orelse CurAl =:= []) orelse
                                        (not maps:is_key(S, CurAl)) orelse
                                        (not (al_at(maps:get(S, CurAl, nil), 0) =:= nominal)) orelse
                                        ((not (Visiting =:= nil orelse Visiting =:= [])) andalso maps:is_key(S, Visiting))))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% A refinement type expression is `(Base binder pred ...)` of length >= 3; alien-opt recognizes the shape only to
%% accept it, keeps every predicate verbatim and never reasons about any of them.
% local
% -spec xao_refine_type_form_p(any(), any(), any()) -> boolean().
xao_refine_type_form_p(Expr, CurAl, Visiting) ->
    case (is_list(Expr) andalso Expr =/= []) of
        true ->
            case al_truthy(xao_proper_list_p(Expr)) of
                true ->
                    case (xao_proper_list_len(Expr) >= 3) of
                        true ->
                            case (xao_proper_list_len(al_cdr(al_cdr(Expr))) =< 64) of
                                true ->
                                    case al_truthy(xao_non_nil_sym_p(al_car(Expr))) of
                                        true ->
                                            case al_truthy(xao_refine_binder_p(al_car(al_cdr(Expr)), CurAl, Visiting)) of
                                                true ->
                                                    xao_refine_preds_p(al_cdr(al_cdr(Expr)));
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

%% A refinement TYPE is confined to an alias target and to struct or ADT fields. Written directly as a parameter
%% or return type it is shape-identical to a parameterized type application, so alien-verify and alien-lean reject
%% it and alien-opt must treat the def carrying one as unclassifiable and keep it verbatim. No declaration target
%% is being read at a parameter or return position, so no binder is exempt from the shadowing rule here.
% -spec xao_inline_refine_type_p(any(), any(), any()) -> boolean().
xao_inline_refine_type_p(Ty, Tpset, Tctx) ->
    Al = xao_tctx_aliases(Tctx),
    case (is_list(Ty) andalso Ty =/= []) of
        true ->
            case al_truthy(xao_proper_list_p(Ty)) of
                true ->
                    case al_truthy(xao_non_nil_sym_p(al_car(Ty))) of
                        true ->
                            case al_truthy(xao_refine_type_form_p(Ty, Al, nil)) of
                                true ->
                                    begin
                                        S = string:lowercase(al_str(al_car(Ty))),
                                        case (not al_truthy(xao_decl_generic_head_p(S, Al))) of
                                            true ->
                                                case xao_refine_base_known_p(S, Tpset, Al) of
                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                    _ ->
                                                        xao_builtin_type_ctor_p(S)
                                                end;
                                            false -> nil
                                        end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% A refinement rides on a parameter, return or field declaration; a nested container position cannot discharge the
%% predicate, so refinements stay rejected there exactly as a length index is.
% local
% -spec xao_refine_type_pos_p(any()) -> boolean().
xao_refine_type_pos_p(Intarg) ->
    ((Intarg =:= nil orelse Intarg =:= []) orelse (Intarg =:= field)).

%% A head naming a declared generic alias or nominal type is an ordinary type application with arguments, never a
%% refinement over a 0-arity base.
% local
% -spec xao_decl_generic_head_p(string(), any()) -> boolean().
xao_decl_generic_head_p(S, CurAl) ->
    ((not (CurAl =:= nil orelse CurAl =:= [])) andalso
        maps:is_key(S, CurAl) andalso
        (not al_null(al_at(maps:get(S, CurAl, nil), 1)))).

%% A refinement base is 0-arity: a builtin type name, an in-scope type parameter, or a declared 0-arity alias or
%% nominal type. Anything else is only a base when the file may name user types at all.
% local
% -spec xao_refine_base_known_p(string(), any(), any()) -> boolean().
xao_refine_base_known_p(S, Tpset, CurAl) ->
    case xao_builtin_type_name_p(S) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (((not (Tpset =:= nil orelse Tpset =:= [])) andalso maps:is_key(S, Tpset)) orelse
                ((not (CurAl =:= nil orelse CurAl =:= [])) andalso
                    maps:is_key(S, CurAl) andalso
                    al_null(al_at(maps:get(S, CurAl, nil), 1))))
    end.

%% Every predicate heads with a comparison, boolean or type-test operator. Required only of a refinement over an
%% UNDECLARED user base, where the shape is otherwise indistinguishable from a malformed applied type, so a
%% previously rejected form such as `(MyType a (!vec i64))` keeps failing closed.
% local
% -spec xao_refine_preds_strict_p(any()) -> boolean().
xao_refine_preds_strict_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> nil;
            false -> case al_truthy(xao_ret_pred_head_p(al_car(Ps))) of
                true -> xao_refine_preds_strict_p(al_cdr(Ps));
                false -> nil
            end
        end
    end.

%% Guard the refinement reading of an applied form: a known 0-arity base accepts any contract predicate, while an
%% undeclared user base must neither be an expression, effect or definition head nor carry non-predicate arguments.
% local
% -spec xao_refine_head_ok_p(string(), any(), any()) -> boolean().
xao_refine_head_ok_p(S, Tpset, CurAl) ->
    xao_refine_base_known_p(S, Tpset, CurAl).

%% Recognize built-in parameterized type constructors including length-indexed typed vectors.
xao_builtin_type_ctor_p(S) ->
    case (S =:= "vec") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (S =:= "!vec") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (S =:= "&vec") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (S =:= "list") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (S =:= "pvec") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (S =:= "map") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (S =:= "!map") of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (S =:= "pair") of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case (S =:= "values") of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case (S =:= "fn") of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case (S =:= "struct") of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case (S =:= "?") of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case (S =:= "tuple") of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            case (S =:= "future") of
                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                _ ->
                                                                                                                    case (S =:= "pid") of
                                                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                        _ ->
                                                                                                                            case (S =:= "or") of
                                                                                                                                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                                                _ ->
                                                                                                                                    xao_t21_any_packed_vec_ctor_p(S)
                                                                                                                            end
                                                                                                                    end
                                                                                                            end
                                                                                                    end
                                                                                            end
                                                                                    end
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

%% Extract the effect-parameter set from a bare `epset` map, a `(epset . aliases)` pair, or a `#(tctx epset aliases tpset [ctors])` vector.
xao_tctx_epset(Tctx) ->
    case ((is_tuple(Tctx) andalso element(1, Tctx) =:= al_vec) andalso
        (al_len(Tctx) >= 4) andalso
        (al_at(Tctx, 0) =:= tctx)) of
        true -> al_at(Tctx, 1);
        false -> case (is_list(Tctx) andalso Tctx =/= []) of
            true -> al_car(Tctx);
            false -> Tctx
        end
    end.

%% Extract the type-declaration map from a type context pair or vector, or nil for a bare `epset` map.
xao_tctx_aliases(Tctx) ->
    case ((is_tuple(Tctx) andalso element(1, Tctx) =:= al_vec) andalso
        (al_len(Tctx) >= 4) andalso
        (al_at(Tctx, 0) =:= tctx)) of
        true -> al_at(Tctx, 2);
        false -> case (is_list(Tctx) andalso Tctx =/= []) of
            true -> al_cdr(Tctx);
            false -> nil
        end
    end.

%% Extract the enclosing value type-parameter set from a `#(tctx epset aliases tpset [ctors])` vector, or nil otherwise.
% local
xao_tctx_tpset(Tctx) ->
    case ((is_tuple(Tctx) andalso element(1, Tctx) =:= al_vec) andalso
        (al_len(Tctx) >= 4) andalso
        (al_at(Tctx, 0) =:= tctx)) of
        true -> al_at(Tctx, 3);
        false -> nil
    end.

%% Remove every key in `ks` from an alias map so generic function type parameters shadow same-named top-level aliases.
% local
% -spec xao_del_str_keys_loop(list(any()), any()) -> any().
xao_del_str_keys_loop(Ks, Al) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Al;
        false -> xao_del_str_keys_loop(al_cdr(Ks), maps:remove(al_car(Ks), Al))
    end.

%% Return `aliases` with any names bound by `tpset` removed (O(1) no-op when `tpset` is empty).
xao_aliases_without_tpset(Aliases, Tpset) ->
    case ((Aliases =:= nil orelse Aliases =:= []) orelse
        (Tpset =:= nil orelse Tpset =:= []) orelse
        (al_len(Tpset) =:= 0)) of
        true -> Aliases;
        false -> xao_del_str_keys_loop(maps:keys(Tpset), Aliases)
    end.

%% Extract the caller-scoped alias map from `tctx` with any enclosing generic type parameters shadowed out.
xao_tctx_caller_aliases(Tctx) ->
    xao_aliases_without_tpset(xao_tctx_aliases(Tctx), xao_tctx_tpset(Tctx)).

%% Extract the cached ADT/struct constructor index from `tctx`, building it from `aliases` on demand when absent.
xao_tctx_ctors(Tctx) ->
    case ((is_tuple(Tctx) andalso element(1, Tctx) =:= al_vec) andalso
        (al_len(Tctx) >= 5) andalso
        (al_at(Tctx, 0) =:= tctx) andalso
        (not al_null(al_at(Tctx, 4)))) of
        true -> al_at(Tctx, 4);
        false ->
            Al = xao_tctx_aliases(Tctx),
            case (Al =:= nil orelse Al =:= []) of
                true -> #{};
                false -> xao_build_ctors_from_aliases(Al)
            end
    end.

%% Build a compact `(epset . aliases)` type context pair (nil when both components are absent).
xao_make_tctx(Epset, Aliases) ->
    case ((Epset =:= nil orelse Epset =:= []) andalso (Aliases =:= nil orelse Aliases =:= [])) of
        true -> nil;
        false -> al_cons(Epset, Aliases)
    end.

%% Build a full type context carrying effect params, top-level type declarations, and enclosing value type params.
% local
xao_make_tctx_full(Epset, Aliases, Tpset) ->
    case ((Epset =:= nil orelse Epset =:= []) andalso
        (Aliases =:= nil orelse Aliases =:= []) andalso
        (Tpset =:= nil orelse Tpset =:= [])) of
        true -> nil;
        false -> case (Tpset =:= nil orelse Tpset =:= []) of
            true -> al_cons(Epset, Aliases);
            false -> al_vec([tctx, Epset, Aliases, Tpset])
        end
    end.

%% Build a full type context also carrying the precomputed ADT/struct constructor index for match-binder typing.
% local
xao_make_tctx_full_ctors(Epset, Aliases, Tpset, Ctors) ->
    case (Ctors =:= nil orelse Ctors =:= []) of
        true -> xao_make_tctx_full(Epset, Aliases, Tpset);
        false -> al_vec([tctx, Epset, Aliases, Tpset, Ctors])
    end.

%% Iterative worklist checking that an `(or ...)` union contains at least one non-nil member after flattening nested `(or ...)`.
% -spec xao_or_has_non_nil_loop(any()) -> boolean().
xao_or_has_non_nil_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case (E =:= nil orelse E =:= []) of
                true -> xao_or_has_non_nil_loop(Rem);
                false -> case ((is_list(E) andalso E =/= []) andalso
                    al_truthy(xao_proper_list_p(E)) andalso
                    is_atom(al_car(E)) andalso
                    (not al_null(al_car(E))) andalso
                    (string:lowercase(al_str(al_car(E))) =:= "or")) of
                    true -> xao_or_has_non_nil_loop(xao_append_fast(al_cdr(E), Rem));
                    false -> true
                end
            end
    end.

%% Return true if a union member list contains at least one non-nil type member (rejecting all-nil `(or nil nil)`).
% -spec xao_or_has_non_nil_p(any()) -> boolean().
xao_or_has_non_nil_p(Args) ->
    xao_or_has_non_nil_loop(Args).

%% Lowercase a list of type-parameter symbols into a string list for generic alias instantiation.
xao_lower_syms_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xao_lower_syms_loop(al_cdr(Xs), al_cons(string:lowercase(al_str(al_car(Xs))), Acc))
    end.

%% Push type arguments onto an explicit validation worklist tagged with inner-argument context.
% -spec xao_push_targs_tag(list(A), B, list({A, B})) -> list({A, B}).
xao_push_targs_tag(Xs, Tag, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> xao_push_targs_tag(al_cdr(Xs), Tag, al_cons(al_cons(al_car(Xs), Tag), Stk))
    end.

%% Push type arguments onto the alias-aware validation worklist, preserving each item's subst, visiting set, depth, and active decl table.
% -spec xao_push_targs_ctx(any(), any(), any(), any(), integer(), any()) -> any().
xao_push_targs_ctx(Xs, Tag, Subst, Visiting, Depth, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false ->
            xao_push_targs_ctx(
                al_cdr(Xs),
                Tag,
                Subst,
                Visiting,
                Depth,
                al_cons(al_vec([al_car(Xs), Tag, Subst, Visiting, Depth, nil]), Stk)
            )
    end.

%% Push type arguments onto the alias-aware worklist with an explicit active declaration table `cur-al`.
% local
% -spec xao_push_targs_ctx_al(any(), any(), any(), any(), integer(), any(), any()) -> any().
xao_push_targs_ctx_al(Xs, Tag, Subst, Visiting, Depth, CurAl, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false ->
            xao_push_targs_ctx_al(
                al_cdr(Xs),
                Tag,
                Subst,
                Visiting,
                Depth,
                CurAl,
                al_cons(al_vec([al_car(Xs), Tag, Subst, Visiting, Depth, CurAl]), Stk)
            )
    end.

%% Convert a legacy `(expr . intarg)` stack list into alias-aware worklist entries.
xao_lift_targs_stk(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Xs),
            xao_lift_targs_stk(al_cdr(Xs), al_cons(al_vec([al_car(It), al_cdr(It), nil, #{}, 0, nil]), Acc))
    end.

%% Validate a single effect symbol (concrete cap or in-scope/substituted effect variable) under `epset` and alias `subst`.
% local
% -spec xao_valid_eff_sym_ctx_p(any(), any(), any(), integer()) -> boolean().
xao_valid_eff_sym_ctx_p(Sym, Epset, Subst, Depth) ->
    case al_truthy(xao_valid_cap_sym_p(Sym)) of
        true -> true;
        false -> case (not al_truthy(xao_eparam_sym_p(Sym))) of
            true -> nil;
            false -> Low = string:lowercase(al_str(Sym)),
            case ((not (Subst =:= nil orelse Subst =:= [])) andalso maps:is_key(Low, Subst)) of
                true -> case (Depth >= 32) of
                    true -> nil;
                    false ->
                        Bnd = maps:get(Low, Subst, nil),
                        case (al_at(Bnd, 3) =:= eff) of
                            true -> xao_valid_fn_eff_spec_ctx_p(al_at(Bnd, 0), Epset, al_at(Bnd, 1), al_wrap((Depth + 1)));
                            false -> nil
                        end
                end;
                false -> case ((not (Epset =:= nil orelse Epset =:= [])) andalso maps:is_key(Low, Epset)) of
                    true -> true;
                    false -> nil
                end
            end
        end
    end.

%% Validate every entry of a parenthesized effect list `(!io !e ...)` under `epset` and alias `subst`.
% local
% -spec xao_valid_eff_list_ctx_p(any(), any(), any(), integer()) -> boolean().
xao_valid_eff_list_ctx_p(Xs, Epset, Subst, Depth) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            al_truthy(xao_valid_eff_sym_ctx_p(al_car(Xs), Epset, Subst, Depth))) of
            true -> xao_valid_eff_list_ctx_p(al_cdr(Xs), Epset, Subst, Depth);
            false -> nil
        end
    end.

%% Validate an effect spec (`()`, `!pure`, `!cap`, in-scope/substituted `!e`, or `(!c1 !e ...)`) under `epset` and alias `subst`.
% local
% -spec xao_valid_fn_eff_spec_ctx_p(any(), any(), any(), integer()) -> boolean().
xao_valid_fn_eff_spec_ctx_p(Eff, Epset, Subst, Depth) ->
    case (Eff =:= nil orelse Eff =:= []) of
        true -> true;
        false -> case (is_atom(Eff) andalso (string:lowercase(al_str(Eff)) =:= "!pure")) of
            true -> true;
            false -> case al_truthy(xao_valid_eff_sym_ctx_p(Eff, Epset, Subst, Depth)) of
                true -> true;
                false -> case ((is_list(Eff) andalso Eff =/= []) andalso
                    al_truthy(xao_valid_eff_list_ctx_p(Eff, Epset, Subst, Depth))) of
                    true -> true;
                    false -> nil
                end
            end
        end
    end.

%% Push union arguments onto the substitution-aware non-nil union checker worklist.
% local
% -spec xao_push_or_ctx_args(any(), any(), any(), integer(), any(), any()) -> any().
xao_push_or_ctx_args(Xs, Subst, Visiting, Depth, Aliases, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false ->
            xao_push_or_ctx_args(
                al_cdr(Xs),
                Subst,
                Visiting,
                Depth,
                Aliases,
                al_cons(al_vec([al_car(Xs), Subst, Visiting, Depth, Aliases]), Stk)
            )
    end.

%% Bind alias parameters for substitution-aware union non-nil checking without mutating caller state.
% local
xao_bind_or_subst(Aparams, Args, CallerSubst, CallerVis, CallerAl, Acc) ->
    case ((Aparams =:= nil orelse Aparams =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> Acc;
        false ->
            Ap = al_car(Aparams),
            Kind = case ((al_len(Ap) > 0) andalso (al_at(Ap, 0) =:= 33)) of
                true -> eff;
                false -> val
            end,
            xao_bind_or_subst(
                al_cdr(Aparams),
                al_cdr(Args),
                CallerSubst,
                CallerVis,
                CallerAl,
                al_put(Acc, Ap, al_vec([al_car(Args), CallerSubst, CallerVis, Kind, CallerAl]))
            )
    end.

%% Iterative worklist checking that an `(or ...)` union contains at least one non-nil member after alias and subst expansion.
% local
% -spec xao_or_has_non_nil_ctx_loop(any()) -> boolean().
xao_or_has_non_nil_ctx_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            It = al_car(Stk),
            E = al_at(It, 0),
            Subst = al_at(It, 1),
            Visiting = al_at(It, 2),
            Depth = al_at(It, 3),
            Aliases = al_at(It, 4),
            Rem = al_cdr(Stk),
            case (E =:= nil orelse E =:= []) of
                true -> xao_or_has_non_nil_ctx_loop(Rem);
                false -> case (is_atom(E) andalso (not (E =:= nil orelse E =:= []))) of
                    true -> S = string:lowercase(al_str(E)),
                    case ((not (Subst =:= nil orelse Subst =:= [])) andalso maps:is_key(S, Subst)) of
                        true -> case (Depth >= 32) of
                            true -> nil;
                            false ->
                                Bnd = maps:get(S, Subst, nil),
                                xao_or_has_non_nil_ctx_loop(al_cons(al_vec([al_at(Bnd, 0), al_at(Bnd, 1), al_at(Bnd, 2), al_wrap((Depth + 1)), al_at(Bnd, 4)]), Rem))
                        end;
                        false -> case ((not (Aliases =:= nil orelse Aliases =:= [])) andalso maps:is_key(S, Aliases)) of
                            true -> Entry = maps:get(S, Aliases, nil),
                            case ((al_at(Entry, 0) =:= alias) andalso al_null(al_at(Entry, 1))) of
                                true ->
                                    case ((Depth >= 32) orelse maps:is_key(S, Visiting)) of
                                        true -> nil;
                                        false ->
                                            Eal = case ((al_len(Entry) > 3) andalso (not al_null(al_at(Entry, 3)))) of
                                                true -> al_at(Entry, 3);
                                                false -> Aliases
                                            end,
                                            xao_or_has_non_nil_ctx_loop(al_cons(al_vec([al_at(Entry, 2), nil, al_put(Visiting, S, true), al_wrap((Depth + 1)), Eal]), Rem))
                                    end;
                                false -> true
                            end;
                            false -> true
                        end
                    end;
                    false -> case ((is_list(E) andalso E =/= []) andalso
                        al_truthy(xao_proper_list_p(E)) andalso
                        is_atom(al_car(E)) andalso
                        (not al_null(al_car(E)))) of
                        true -> S_1 = string:lowercase(al_str(al_car(E))),
                        Args = al_cdr(E),
                        case (S_1 =:= "or") of
                            true -> xao_or_has_non_nil_ctx_loop(xao_push_or_ctx_args(lists:reverse(Args), Subst, Visiting, Depth, Aliases, Rem));
                            false -> case ((not (Aliases =:= nil orelse Aliases =:= [])) andalso maps:is_key(S_1, Aliases)) of
                                true -> Entry_1 = maps:get(S_1, Aliases, nil),
                                case ((al_at(Entry_1, 0) =:= alias) andalso
                                    (not al_null(al_at(Entry_1, 1))) andalso
                                    (xao_proper_list_len(Args) =:= xao_proper_list_len(al_at(Entry_1, 1)))) of
                                    true ->
                                        case ((Depth >= 32) orelse maps:is_key(S_1, Visiting)) of
                                            true -> nil;
                                            false ->
                                                Bs = xao_bind_or_subst(al_at(Entry_1, 1), Args, Subst, Visiting, Aliases, #{}),
                                                Eal_1 = case ((al_len(Entry_1) > 3) andalso (not al_null(al_at(Entry_1, 3)))) of
                                                    true -> al_at(Entry_1, 3);
                                                    false -> Aliases
                                                end,
                                                xao_or_has_non_nil_ctx_loop(al_cons(al_vec([al_at(Entry_1, 2), Bs, al_put(Visiting, S_1, true), al_wrap((Depth + 1)), Eal_1]), Rem))
                                        end;
                                    false -> true
                                end;
                                false -> true
                            end
                        end;
                        false -> true
                    end
                end
            end
    end.

%% Return true if a union member list contains at least one non-nil member after expanding aliases and generic substitutions.
% local
% -spec xao_or_has_non_nil_ctx_p(any(), any(), any(), integer(), any()) -> boolean().
xao_or_has_non_nil_ctx_p(Args, Subst, Visiting, Depth, Aliases) ->
    xao_or_has_non_nil_ctx_loop(xao_push_or_ctx_args(lists:reverse(Args), Subst, Visiting, Depth, Aliases, nil)).

%% Bind generic alias parameters to concrete arguments, validating `!e` slots as effect specs and queueing value slots for eager validation in the caller's scope.
% local
% -spec xao_bind_alias_subst_eff(any(), any(), any(), any(), any(), any(), integer(), any(), any()) -> any().
xao_bind_alias_subst_eff(Aparams, Args, Epset, CallerSubst, CallerVis, CallerAl, Depth, Acc, Stk) ->
    case ((Aparams =:= nil orelse Aparams =:= []) andalso (Args =:= nil orelse Args =:= [])) of
        true -> al_vec([true, Acc, Stk]);
        false -> case ((Aparams =:= nil orelse Aparams =:= []) orelse (Args =:= nil orelse Args =:= [])) of
            true -> al_vec([nil, Acc, Stk]);
            false -> Ap = al_car(Aparams),
            Arg = al_car(Args),
            case ((al_len(Ap) > 0) andalso (al_at(Ap, 0) =:= 33)) of
                true ->
                    case al_truthy(xao_valid_fn_eff_spec_ctx_p(Arg, Epset, CallerSubst, Depth)) of
                        true ->
                            xao_bind_alias_subst_eff(
                                al_cdr(Aparams),
                                al_cdr(Args),
                                Epset,
                                CallerSubst,
                                CallerVis,
                                CallerAl,
                                Depth,
                                al_put(Acc, Ap, al_vec([Arg, CallerSubst, CallerVis, eff, CallerAl])),
                                Stk
                            );
                        false -> al_vec([nil, Acc, Stk])
                    end;
                false ->
                    xao_bind_alias_subst_eff(
                        al_cdr(Aparams),
                        al_cdr(Args),
                        Epset,
                        CallerSubst,
                        CallerVis,
                        CallerAl,
                        Depth,
                        al_put(Acc, Ap, al_vec([Arg, CallerSubst, CallerVis, val, CallerAl])),
                        al_cons(al_vec([Arg, true, CallerSubst, CallerVis, al_wrap((Depth + 1)), CallerAl]), Stk)
                    )
            end
        end
    end.

%% Validate concrete arguments against a declared struct/data parameter list, checking `!e` slots as effect specs and queueing value slots.
% local
% -spec xao_push_nominal_args(any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xao_push_nominal_args(Aparams, Args, Epset, Subst, Visiting, CurAl, Depth, Stk) ->
    case ((Aparams =:= nil orelse Aparams =:= []) andalso (Args =:= nil orelse Args =:= [])) of
        true -> al_cons(true, Stk);
        false -> case ((Aparams =:= nil orelse Aparams =:= []) orelse (Args =:= nil orelse Args =:= [])) of
            true -> al_cons(nil, Stk);
            false -> Ap = al_car(Aparams),
            Arg = al_car(Args),
            case ((al_len(Ap) > 0) andalso (al_at(Ap, 0) =:= 33)) of
                true ->
                    case al_truthy(xao_valid_fn_eff_spec_ctx_p(Arg, Epset, Subst, Depth)) of
                        true -> xao_push_nominal_args(al_cdr(Aparams), al_cdr(Args), Epset, Subst, Visiting, CurAl, Depth, Stk);
                        false -> al_cons(nil, Stk)
                    end;
                false ->
                    xao_push_nominal_args(
                        al_cdr(Aparams),
                        al_cdr(Args),
                        Epset,
                        Subst,
                        Visiting,
                        CurAl,
                        Depth,
                        al_cons(al_vec([Arg, true, Subst, Visiting, Depth, CurAl]), Stk)
                    )
            end
        end
    end.

%% Bind generic alias parameters to their concrete argument expressions, capturing the caller's substitution map per arg.
xao_bind_alias_subst(Aparams, Args, CallerSubst, Acc) ->
    R = xao_bind_alias_subst_eff(Aparams, Args, nil, CallerSubst, #{}, nil, 0, Acc, nil),
    al_cons(al_at(R, 0), al_at(R, 1)).

%% Follow top-level `(type ...)` aliases (with cycle and depth guard) to test whether a type resolves to `list` or `(list T)`.
% -spec xao_expand_alias_for_list_loop(any(), any(), any(), integer()) -> boolean().
xao_expand_alias_for_list_loop(Ty, Aliases, Visiting, Depth) ->
    case al_truthy(xao_list_type_p(Ty)) of
        true -> true;
        false -> case ((Aliases =:= nil orelse Aliases =:= []) orelse (Depth >= 32)) of
            true -> nil;
            false -> case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
                true -> S = string:lowercase(al_str(Ty)),
                case (maps:is_key(S, Visiting) orelse (not maps:is_key(S, Aliases))) of
                    true -> nil;
                    false ->
                        Entry = maps:get(S, Aliases, nil),
                        case ((al_at(Entry, 0) =:= alias) andalso al_null(al_at(Entry, 1))) of
                            true ->
                                Eal = case ((al_len(Entry) > 3) andalso (not al_null(al_at(Entry, 3)))) of
                                    true -> al_at(Entry, 3);
                                    false -> Aliases
                                end,
                                xao_expand_alias_for_list_loop(
                                    al_at(Entry, 2),
                                    Eal,
                                    al_put(Visiting, S, true),
                                    al_wrap((Depth + 1))
                                );
                            false -> nil
                        end
                end;
                false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                    al_truthy(xao_proper_list_p(Ty)) andalso
                    is_atom(al_car(Ty)) andalso
                    (not al_null(al_car(Ty)))) of
                    true -> S_1 = string:lowercase(al_str(al_car(Ty))),
                    Argc = xao_proper_list_len(al_cdr(Ty)),
                    case (maps:is_key(S_1, Visiting) orelse (not maps:is_key(S_1, Aliases))) of
                        true -> nil;
                        false ->
                            Entry_1 = maps:get(S_1, Aliases, nil),
                            case ((al_at(Entry_1, 0) =:= alias) andalso (Argc =:= xao_proper_list_len(al_at(Entry_1, 1)))) of
                                true ->
                                    Eal_1 = case ((al_len(Entry_1) > 3) andalso (not al_null(al_at(Entry_1, 3)))) of
                                        true -> al_at(Entry_1, 3);
                                        false -> Aliases
                                    end,
                                    xao_expand_alias_for_list_loop(
                                        al_at(Entry_1, 2),
                                        Eal_1,
                                        al_put(Visiting, S_1, true),
                                        al_wrap((Depth + 1))
                                    );
                                false -> nil
                            end
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Return true when `ty` is directly a list type or expands via `aliases` to `list` or `(list T)`.
% -spec xao_expand_alias_for_list_p(any(), any()) -> boolean().
xao_expand_alias_for_list_p(Ty, Aliases) ->
    xao_expand_alias_for_list_loop(Ty, Aliases, #{}, 0).

%% Return true if a lowercased name is reserved and cannot be redefined by `(type ...)`, `(struct ...)`, or `(data ...)`.
% -spec xao_reserved_type_alias_name_p(string()) -> boolean().
xao_reserved_type_alias_name_p(S) ->
    case xao_builtin_type_name_p(S) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xao_builtin_type_ctor_p(S) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (S =:= "_") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (S =:= "data") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (S =:= "module") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (S =:= "import") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (S =:= "type") of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (S =:= "record") of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case (S =:= "dyn") of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case (S =:= "pack-dyn") of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    xao_t15_space_name_p(S)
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

%% Explicit-stack validator checking well-formedness, arity, effect specs, length-indexed vectors, and declaration-aware expansion.
xao_type_expr_loop_eff_ctx(Stk, Tpset, Epset, AllowUser, Aliases) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            Item = al_car(Stk),
            Expr = al_at(Item, 0),
            Intarg = al_at(Item, 1),
            Subst = al_at(Item, 2),
            Visiting = al_at(Item, 3),
            Depth = al_at(Item, 4),
            CurAl = case ((al_len(Item) > 5) andalso (not al_null(al_at(Item, 5)))) of
                true -> al_at(Item, 5);
                false -> Aliases
            end,
            Rem = al_cdr(Stk),
            case al_truthy(xao_fl_form_p(Expr)) of
                true -> nil;
                false -> case (Expr =:= nil orelse Expr =:= []) of
                    true -> case ((Intarg =:= 'or') orelse
                        (Intarg =:= 'or-nested') orelse
                        (Intarg =:= uarg) orelse
                        (Intarg =:= field)) of
                        true -> xao_type_expr_loop_eff_ctx(Rem, Tpset, Epset, AllowUser, Aliases);
                        false -> nil
                    end;
                    false -> case (is_atom(Expr) andalso (not (Expr =:= nil orelse Expr =:= []))) of
                        true -> xao_type_expr_sym_step(
                            Expr,
                            Intarg,
                            Subst,
                            Visiting,
                            Depth,
                            CurAl,
                            Rem,
                            Tpset,
                            Epset,
                            AllowUser,
                            Aliases
                        );
                        false -> case ((is_list(Expr) andalso Expr =/= []) andalso
                            al_truthy(xao_proper_list_p(Expr)) andalso
                            is_atom(al_car(Expr)) andalso
                            (not al_null(al_car(Expr)))) of
                            true -> xao_type_expr_app_step(
                                Expr,
                                Intarg,
                                Subst,
                                Visiting,
                                Depth,
                                CurAl,
                                Rem,
                                Tpset,
                                Epset,
                                AllowUser,
                                Aliases
                            );
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Validates one symbol type atom popped by xao-type-expr-loop-eff-ctx (substitution, effect var, builtin,
%% type param, alias or user type) and continues with the remaining stack, or returns nil.
xao_type_expr_sym_step(Expr, Intarg, Subst, Visiting, Depth, CurAl, Rem, Tpset, Epset, AllowUser, Aliases) ->
    S = string:lowercase(al_str(Expr)),
    case ((not (Subst =:= nil orelse Subst =:= [])) andalso maps:is_key(S, Subst)) of
        true -> case (Depth >= 32) of
            true -> nil;
            false ->
                Bnd = maps:get(S, Subst, nil),
                Bkind = al_at(Bnd, 3),
                EffIntarg = case ((Bkind =:= val) andalso (Intarg =:= uarg)) of
                    true -> true;
                    false -> case ((Bkind =:= eff) andalso (not (Intarg =:= uarg))) of
                        true -> bad;
                        false -> Intarg
                    end
                end,
                case (EffIntarg =:= bad) of
                    true -> nil;
                    false ->
                        xao_type_expr_loop_eff_ctx(
                            al_cons(al_vec([
                                al_at(Bnd, 0),
                                EffIntarg,
                                al_at(Bnd, 1),
                                al_at(Bnd, 2),
                                al_wrap((Depth + 1)),
                                al_at(Bnd, 4)
                            ]), Rem),
                            Tpset,
                            Epset,
                            AllowUser,
                            Aliases
                        )
                end
        end;
        false -> case ((al_len(S) >= 1) andalso (al_at(S, 0) =:= 33)) of
            true -> case ((Intarg =:= nil orelse Intarg =:= []) andalso
                (((al_len(S) > 1) andalso al_truthy(xao_type_fbip_base_p(al_sub(S, 1, al_len(S))))) orelse
                    al_truthy(xao_t21a_bang_newtype_p(S, CurAl)))) of
                true -> xao_type_expr_loop_eff_ctx(Rem, Tpset, Epset, AllowUser, Aliases);
                false -> case ((Intarg =:= uarg) andalso al_truthy(xao_valid_fn_eff_spec_ctx_p(Expr, Epset, Subst, Depth))) of
                    true -> xao_type_expr_loop_eff_ctx(Rem, Tpset, Epset, AllowUser, Aliases);
                    false -> nil
                end
            end;
            false -> case ((Intarg =:= nil orelse Intarg =:= []) andalso
                ((S =:= "&vec") orelse al_truthy(xao_t21_bor_typed_vec_ctor_p(S)))) of
                true -> xao_type_expr_loop_eff_ctx(Rem, Tpset, Epset, AllowUser, Aliases);
                false -> case al_truthy(xao_builtin_type_name_p(S)) of
                    true -> case ((S =:= "values") orelse
                        (S =:= "struct") orelse
                        (S =:= "t") orelse
                        (S =:= "nil") orelse
                        (S =:= "?") orelse
                        (S =:= "tuple") orelse
                        (S =:= "or")) of
                        true -> nil;
                        false -> xao_type_expr_loop_eff_ctx(Rem, Tpset, Epset, AllowUser, Aliases)
                    end;
                    false -> case ((not (Tpset =:= nil orelse Tpset =:= [])) andalso maps:is_key(S, Tpset)) of
                        true -> xao_type_expr_loop_eff_ctx(Rem, Tpset, Epset, AllowUser, Aliases);
                        false -> case ((not (CurAl =:= nil orelse CurAl =:= [])) andalso maps:is_key(S, CurAl)) of
                            true -> Entry = maps:get(S, CurAl, nil),
                            case (not al_null(al_at(Entry, 1))) of
                                true -> nil;
                                false -> case (al_at(Entry, 0) =:= alias) of
                                    true -> case ((Depth >= 32) orelse maps:is_key(S, Visiting)) of
                                        true -> nil;
                                        false ->
                                            Eal = case ((al_len(Entry) > 3) andalso (not al_null(al_at(Entry, 3)))) of
                                                true -> al_at(Entry, 3);
                                                false -> CurAl
                                            end,
                                            xao_type_expr_loop_eff_ctx(
                                                al_cons(al_vec([al_at(Entry, 2), Intarg, nil, al_put(Visiting, S, true), al_wrap((Depth + 1)), Eal]), Rem),
                                                Tpset,
                                                Epset,
                                                AllowUser,
                                                Aliases
                                            )
                                    end;
                                    false -> xao_type_expr_loop_eff_ctx(Rem, Tpset, Epset, AllowUser, Aliases)
                                end
                            end;
                            false -> case (al_truthy(AllowUser) andalso
                                (al_len(S) > 0) andalso
                                (not al_truthy(xao_str_has_slash(S))) andalso
                                (not (S =:= "_")) andalso
                                (not (S =:= "record")) andalso
                                (not al_truthy(xao_t15_space_name_p(S))) andalso
                                (not (S =:= "data")) andalso
                                (not (S =:= "module")) andalso
                                (not (S =:= "import")) andalso
                                (not (S =:= "type"))) of
                                true -> xao_type_expr_loop_eff_ctx(Rem, Tpset, Epset, AllowUser, Aliases);
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Validates one applied type form popped by xao-type-expr-loop-eff-ctx (effect spec, container ctor, fn,
%% or alias/nominal/user application) and continues with its args pushed, or returns nil.
xao_type_expr_app_step(Expr, Intarg, Subst, Visiting, Depth, CurAl, Rem, Tpset, Epset, AllowUser, Aliases) ->
    Hd = al_car(Expr),
    S = string:lowercase(al_str(Hd)),
    Args = al_cdr(Expr),
    Argc = xao_proper_list_len(Args),
    case ((Intarg =:= uarg) andalso
        al_truthy(xao_sym_bang_p(Hd)) andalso
        (not (S =:= "!vec")) andalso
        (not (S =:= "!map")) andalso
        (not al_truthy(xao_uniq_typed_vec_ctor_p(S)))) of
        true -> case al_truthy(xao_valid_fn_eff_spec_ctx_p(Expr, Epset, Subst, Depth)) of
            true -> xao_type_expr_loop_eff_ctx(Rem, Tpset, Epset, AllowUser, Aliases);
            false -> nil
        end;
        false -> case (S =:= "quote") of
            true -> case (al_truthy(xao_sym_lit_type_pos_p(Intarg)) andalso al_truthy(xao_sym_lit_type_p(Expr))) of
                true -> xao_type_expr_loop_eff_ctx(Rem, Tpset, Epset, AllowUser, Aliases);
                false -> nil
            end;
            false -> case (S =:= "dyn") of
                true -> Payload = xao_t18b_dyn_types(Args),
                case (not (Payload =:= bad)) of
                    true ->
                        xao_type_expr_loop_eff_ctx(
                            xao_push_targs_ctx_al(Payload, field, Subst, Visiting, Depth, CurAl, Rem),
                            Tpset,
                            Epset,
                            AllowUser,
                            Aliases
                        );
                    false -> nil
                end;
                false -> case al_truthy(xao_t15_rec_head_p(Hd)) of
                    true -> Fts = xao_t15_rec_app_fields(Expr, Intarg, Tpset),
                    case (Fts =:= bad) of
                        true -> nil;
                        false ->
                            xao_type_expr_loop_eff_ctx(
                                xao_push_targs_ctx_al(lists:reverse(Fts), field, Subst, Visiting, Depth, CurAl, Rem),
                                Tpset,
                                Epset,
                                AllowUser,
                                Aliases
                            )
                    end;
                    false -> case (al_truthy(xao_refine_type_pos_p(Intarg)) andalso
                        al_truthy(xao_builtin_type_ctor_p(S)) andalso
                        al_truthy(xao_refine_type_form_p(Expr, CurAl, Visiting)) andalso
                        al_truthy(xao_refine_preds_strict_p(al_cdr(al_cdr(Expr))))) of
                        true -> xao_type_expr_loop_eff_ctx(
                            al_cons(al_vec([Hd, Intarg, Subst, Visiting, Depth, CurAl]), Rem),
                            Tpset,
                            Epset,
                            AllowUser,
                            Aliases
                        );
                        false -> case ((S =:= "!vec") orelse (S =:= "&vec")) of
                            true -> case ((Intarg =:= nil orelse Intarg =:= []) andalso (Argc =:= 1)) of
                                true -> xao_type_expr_loop_eff_ctx(
                                    xao_push_targs_ctx_al(lists:reverse(Args), true, Subst, Visiting, Depth, CurAl, Rem),
                                    Tpset,
                                    Epset,
                                    AllowUser,
                                    Aliases
                                );
                                false -> case ((Intarg =:= nil orelse Intarg =:= []) andalso
                                    (Argc =:= 2) andalso
                                    al_truthy(xao_vec_len_ctx_p(al_car(al_cdr(Args)), Tpset, Subst, 0)) andalso
                                    (not al_truthy(xao_vec_elem_len_clash_p(al_car(Args), al_car(al_cdr(Args)))))) of
                                    true -> xao_type_expr_loop_eff_ctx(
                                        al_cons(al_vec([al_car(Args), true, Subst, Visiting, Depth, CurAl]), Rem),
                                        Tpset,
                                        Epset,
                                        AllowUser,
                                        Aliases
                                    );
                                    false -> nil
                                end
                            end;
                            false -> case (S =:= "!map") of
                                true -> case ((Intarg =:= nil orelse Intarg =:= []) andalso (Argc =:= 2)) of
                                    true ->
                                        xao_type_expr_loop_eff_ctx(
                                            xao_push_targs_ctx_al(lists:reverse(Args), true, Subst, Visiting, Depth, CurAl, Rem),
                                            Tpset,
                                            Epset,
                                            AllowUser,
                                            Aliases
                                        );
                                    false -> nil
                                end;
                                false -> case (al_truthy(xao_uniq_typed_vec_ctor_p(S)) orelse al_truthy(xao_t21_bor_typed_vec_ctor_p(S))) of
                                    true -> case ((Intarg =:= nil orelse Intarg =:= []) andalso
                                        (Argc =:= 1) andalso
                                        al_truthy(xao_vec_len_ctx_p(al_car(Args), Tpset, Subst, 0))) of
                                        true -> xao_type_expr_loop_eff_ctx(Rem, Tpset, Epset, AllowUser, Aliases);
                                        false -> nil
                                    end;
                                    false -> case (S =:= "vec") of
                                        true -> case (Argc =:= 1) of
                                            true -> xao_type_expr_loop_eff_ctx(
                                                xao_push_targs_ctx_al(lists:reverse(Args), true, Subst, Visiting, Depth, CurAl, Rem),
                                                Tpset,
                                                Epset,
                                                AllowUser,
                                                Aliases
                                            );
                                            false -> case ((Argc =:= 2) andalso
                                                al_truthy(xao_vec_len_ctx_p(al_car(al_cdr(Args)), Tpset, Subst, 0)) andalso
                                                al_truthy(xao_vec_len_pos_ok_p(al_car(al_cdr(Args)), Intarg)) andalso
                                                (not al_truthy(xao_vec_elem_len_clash_p(al_car(Args), al_car(al_cdr(Args)))))) of
                                                true -> xao_type_expr_loop_eff_ctx(
                                                    al_cons(al_vec([al_car(Args), true, Subst, Visiting, Depth, CurAl]), Rem),
                                                    Tpset,
                                                    Epset,
                                                    AllowUser,
                                                    Aliases
                                                );
                                                false -> nil
                                            end
                                        end;
                                        false -> case al_truthy(xao_typed_vec_ctor_p(S)) of
                                            true -> case ((Argc =:= 1) andalso
                                                al_truthy(xao_vec_len_ctx_p(al_car(Args), Tpset, Subst, 0)) andalso
                                                al_truthy(xao_vec_len_pos_ok_p(al_car(Args), Intarg))) of
                                                true -> xao_type_expr_loop_eff_ctx(Rem, Tpset, Epset, AllowUser, Aliases);
                                                false -> nil
                                            end;
                                            false -> case ((S =:= "list") orelse
                                                (S =:= "pvec") orelse
                                                (S =:= "?") orelse
                                                (S =:= "future") orelse
                                                (S =:= "pid")) of
                                                true -> case (Argc =:= 1) of
                                                    true ->
                                                        xao_type_expr_loop_eff_ctx(
                                                            xao_push_targs_ctx_al(
                                                                lists:reverse(Args),
                                                                case ((S =:= "?") andalso (Intarg =:= nil orelse Intarg =:= [])) of
                                                                    true -> opt;
                                                                    false -> true
                                                                end,
                                                                Subst,
                                                                Visiting,
                                                                Depth,
                                                                CurAl,
                                                                Rem
                                                            ),
                                                            Tpset,
                                                            Epset,
                                                            AllowUser,
                                                            Aliases
                                                        );
                                                    false -> nil
                                                end;
                                                false -> case (S =:= "or") of
                                                    true -> case ((Argc >= 2) andalso
                                                        ((Argc =< 512) orelse (not al_truthy(xao_union_has_sym_lit_p(Args, 0)))) andalso
                                                        (not al_truthy(xao_or_dup_sym_lit_p(Args))) andalso
                                                        (not al_truthy(xao_union_nested_sym_p(Args))) andalso
                                                        al_truthy(xao_or_has_non_nil_ctx_p(Args, Subst, Visiting, Depth, CurAl))) of
                                                        true ->
                                                            xao_type_expr_loop_eff_ctx(
                                                                xao_push_targs_ctx_al(
                                                                    lists:reverse(Args),
                                                                    case al_truthy(xao_sym_lit_type_pos_p(Intarg)) of
                                                                        true -> 'or';
                                                                        false -> 'or-nested'
                                                                    end,
                                                                    Subst,
                                                                    Visiting,
                                                                    Depth,
                                                                    CurAl,
                                                                    Rem
                                                                ),
                                                                Tpset,
                                                                Epset,
                                                                AllowUser,
                                                                Aliases
                                                            );
                                                        false -> nil
                                                    end;
                                                    false -> case ((S =:= "map") orelse (S =:= "pair")) of
                                                        true -> case (Argc =:= 2) of
                                                            true ->
                                                                xao_type_expr_loop_eff_ctx(
                                                                    xao_push_targs_ctx_al(lists:reverse(Args), true, Subst, Visiting, Depth, CurAl, Rem),
                                                                    Tpset,
                                                                    Epset,
                                                                    AllowUser,
                                                                    Aliases
                                                                );
                                                            false -> nil
                                                        end;
                                                        false -> case (S =:= "values") of
                                                            true -> case ((Intarg =:= nil orelse Intarg =:= []) andalso (Argc >= 1)) of
                                                                true ->
                                                                    xao_type_expr_loop_eff_ctx(
                                                                        xao_push_targs_ctx_al(lists:reverse(Args), true, Subst, Visiting, Depth, CurAl, Rem),
                                                                        Tpset,
                                                                        Epset,
                                                                        AllowUser,
                                                                        Aliases
                                                                    );
                                                                false -> nil
                                                            end;
                                                            false -> case (S =:= "tuple") of
                                                                true -> case (Argc >= 1) of
                                                                    true ->
                                                                        xao_type_expr_loop_eff_ctx(
                                                                            xao_push_targs_ctx_al(lists:reverse(Args), true, Subst, Visiting, Depth, CurAl, Rem),
                                                                            Tpset,
                                                                            Epset,
                                                                            AllowUser,
                                                                            Aliases
                                                                        );
                                                                    false -> nil
                                                                end;
                                                                false -> case (S =:= "struct") of
                                                                    true -> case ((Argc =:= 1) andalso
                                                                        is_atom(al_car(Args)) andalso
                                                                        (not al_null(al_car(Args))) andalso
                                                                        (al_len(al_str(al_car(Args))) > 0) andalso
                                                                        (not al_truthy(xao_sym_bang_p(al_car(Args))))) of
                                                                        true -> xao_type_expr_loop_eff_ctx(Rem, Tpset, Epset, AllowUser, Aliases);
                                                                        false -> nil
                                                                    end;
                                                                    false -> case (S =:= "fn") of
                                                                        true -> case ((Argc =:= 2) andalso al_truthy(xao_proper_list_p(al_car(Args)))) of
                                                                            true -> xao_type_expr_loop_eff_ctx(
                                                                                xao_push_targs_ctx_al(
                                                                                    lists:reverse(al_car(Args)),
                                                                                    case (Intarg =:= nil orelse Intarg =:= []) of
                                                                                        true -> fn;
                                                                                        false -> true
                                                                                    end,
                                                                                    Subst,
                                                                                    Visiting,
                                                                                    Depth,
                                                                                    CurAl,
                                                                                    al_cons(al_vec([
                                                                                        al_car(al_cdr(Args)),
                                                                                        case (Intarg =:= nil orelse Intarg =:= []) of
                                                                                            true -> fn;
                                                                                            false -> true
                                                                                        end,
                                                                                        Subst,
                                                                                        Visiting,
                                                                                        Depth,
                                                                                        CurAl
                                                                                    ]), Rem)
                                                                                ),
                                                                                Tpset,
                                                                                Epset,
                                                                                AllowUser,
                                                                                Aliases
                                                                            );
                                                                            false -> case ((Argc =:= 3) andalso
                                                                                al_truthy(xao_proper_list_p(al_car(Args))) andalso
                                                                                al_truthy(xao_valid_fn_eff_spec_ctx_p(al_nth(2, Args), Epset, Subst, Depth))) of
                                                                                true -> xao_type_expr_loop_eff_ctx(
                                                                                    xao_push_targs_ctx_al(
                                                                                        lists:reverse(al_car(Args)),
                                                                                        case (Intarg =:= nil orelse Intarg =:= []) of
                                                                                            true -> fn;
                                                                                            false -> true
                                                                                        end,
                                                                                        Subst,
                                                                                        Visiting,
                                                                                        Depth,
                                                                                        CurAl,
                                                                                        al_cons(al_vec([
                                                                                            al_car(al_cdr(Args)),
                                                                                            case (Intarg =:= nil orelse Intarg =:= []) of
                                                                                                true -> fn;
                                                                                                false -> true
                                                                                            end,
                                                                                            Subst,
                                                                                            Visiting,
                                                                                            Depth,
                                                                                            CurAl
                                                                                        ]), Rem)
                                                                                    ),
                                                                                    Tpset,
                                                                                    Epset,
                                                                                    AllowUser,
                                                                                    Aliases
                                                                                );
                                                                                false -> nil
                                                                            end
                                                                        end;
                                                                        false -> case (al_truthy(xao_refine_type_pos_p(Intarg)) andalso
                                                                            al_truthy(xao_refine_type_form_p(Expr, CurAl, Visiting)) andalso
                                                                            (not al_truthy(xao_decl_generic_head_p(S, CurAl))) andalso
                                                                            al_truthy(xao_refine_head_ok_p(S, Tpset, CurAl))) of
                                                                            true -> xao_type_expr_loop_eff_ctx(
                                                                                al_cons(al_vec([Hd, Intarg, Subst, Visiting, Depth, CurAl]), Rem),
                                                                                Tpset,
                                                                                Epset,
                                                                                AllowUser,
                                                                                Aliases
                                                                            );
                                                                            false -> case ((not (CurAl =:= nil orelse CurAl =:= [])) andalso maps:is_key(S, CurAl)) of
                                                                                true -> Entry = maps:get(S, CurAl, nil),
                                                                                Aparams = al_at(Entry, 1),
                                                                                case (Aparams =:= nil orelse Aparams =:= []) of
                                                                                    true -> nil;
                                                                                    false -> case (al_at(Entry, 0) =:= alias) of
                                                                                        true -> case ((Depth >= 32) orelse maps:is_key(S, Visiting)) of
                                                                                            true -> nil;
                                                                                            false ->
                                                                                                Bs = xao_bind_alias_subst_eff(Aparams, Args, Epset, Subst, Visiting, CurAl, Depth, #{}, Rem),
                                                                                                case al_null(al_at(Bs, 0)) of
                                                                                                    true -> nil;
                                                                                                    false ->
                                                                                                        Eal = case ((al_len(Entry) > 3) andalso (not al_null(al_at(Entry, 3)))) of
                                                                                                            true -> al_at(Entry, 3);
                                                                                                            false -> CurAl
                                                                                                        end,
                                                                                                        xao_type_expr_loop_eff_ctx(
                                                                                                            al_cons(al_vec([
                                                                                                                al_at(Entry, 2),
                                                                                                                Intarg,
                                                                                                                al_at(Bs, 1),
                                                                                                                al_put(Visiting, S, true),
                                                                                                                al_wrap((Depth + 1)),
                                                                                                                Eal
                                                                                                            ]), al_at(Bs, 2)),
                                                                                                            Tpset,
                                                                                                            Epset,
                                                                                                            AllowUser,
                                                                                                            Aliases
                                                                                                        )
                                                                                                end
                                                                                        end;
                                                                                        false -> Nr = xao_push_nominal_args(Aparams, Args, Epset, Subst, Visiting, CurAl, Depth, Rem),
                                                                                        case al_null(al_car(Nr)) of
                                                                                            true -> nil;
                                                                                            false -> xao_type_expr_loop_eff_ctx(al_cdr(Nr), Tpset, Epset, AllowUser, Aliases)
                                                                                        end
                                                                                    end
                                                                                end;
                                                                                false -> case (al_truthy(AllowUser) andalso
                                                                                    (Argc >= 1) andalso
                                                                                    (al_len(S) > 0) andalso
                                                                                    (not al_truthy(xao_str_has_slash(S))) andalso
                                                                                    (not (al_at(S, 0) =:= 33)) andalso
                                                                                    (not al_truthy(xao_t15_space_name_p(S))) andalso
                                                                                    (not al_truthy(xao_builtin_type_name_p(S))) andalso
                                                                                    (not (S =:= "_")) andalso
                                                                                    (not (S =:= "data")) andalso
                                                                                    (not (S =:= "module")) andalso
                                                                                    (not (S =:= "import")) andalso
                                                                                    (not (S =:= "type")) andalso
                                                                                    (not al_truthy(xao_ret_pred_head_p(Expr))) andalso
                                                                                    (not al_truthy(xao_pure_op_p(Hd))) andalso
                                                                                    (not al_truthy(xao_special_opaque_head_p(Hd))) andalso
                                                                                    (not al_truthy(xao_defun_head_p(Hd))) andalso
                                                                                    (not (Hd =:= 'if'))) of
                                                                                    true -> xao_type_expr_loop_eff_ctx(
                                                                                        xao_push_targs_ctx_al(lists:reverse(Args), uarg, Subst, Visiting, Depth, CurAl, Rem),
                                                                                        Tpset,
                                                                                        Epset,
                                                                                        AllowUser,
                                                                                        Aliases
                                                                                    );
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

%% Explicit-stack validator checking syntactic well-formedness, arity, and effect specs of surface type expressions (accepting bare `epset`, `(epset . aliases)`, or full `tctx`).
xao_type_expr_loop_eff(Stk, Tpset, Tctx, AllowUser) ->
    EffTpset = case (Tpset =:= nil orelse Tpset =:= []) of
        true -> xao_tctx_tpset(Tctx);
        false -> Tpset
    end,
    xao_type_expr_loop_eff_ctx(
        xao_lift_targs_stk(Stk, nil),
        EffTpset,
        xao_tctx_epset(Tctx),
        AllowUser,
        xao_tctx_aliases(Tctx)
    ).

%% Explicit-stack validator checking syntactic well-formedness and arity of surface type expressions without effect vars.
xao_type_expr_loop(Stk, Tpset, AllowUser) ->
    xao_type_expr_loop_eff(Stk, Tpset, nil, AllowUser).

%% Check whether an expression is a well-formed surface type within type-parameter scope `tpset` and effect/alias context `tctx`.
xao_type_expr_p_with_eff(Expr, Tpset, Tctx, AllowUser) ->
    xao_type_expr_loop_eff([[Expr]], Tpset, Tctx, AllowUser).

%% Check whether an expression is a well-formed built-in/parameterized type within type-parameter scope `tpset`.
xao_type_expr_p_with(Expr, Tpset, AllowUser) ->
    xao_type_expr_loop_eff([[Expr]], Tpset, nil, AllowUser).

%% Split a list of lowercased header parameter strings into `(tpset . epset)` string sets.
% local
xao_split_param_sets_loop(Ps, Tpset, Epset) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(Tpset, Epset);
        false ->
            P = al_car(Ps),
            case ((al_len(P) > 0) andalso (al_at(P, 0) =:= 33)) of
                true -> xao_split_param_sets_loop(al_cdr(Ps), Tpset, al_put(Epset, P, true));
                false -> xao_split_param_sets_loop(al_cdr(Ps), al_put(Tpset, P, true), Epset)
            end
    end.

%% Extract struct field specs while recognizing declared type aliases and nominal types in single-field forms.
% local
% -spec xao_extract_struct_fields_with_aliases(any(), xao_str_set(), any()) -> any().
xao_extract_struct_fields_with_aliases(R2, Tpset, Aliases) ->
    case (R2 =:= nil orelse R2 =:= []) of
        true -> nil;
        false -> case (al_null(al_cdr(R2)) andalso al_null(al_car(R2))) of
            true -> nil;
            false -> case (al_null(al_cdr(R2)) andalso al_pairp(al_car(R2))) of
                true -> F0 = al_car(R2),
                case al_pairp(al_car(F0)) of
                    true -> F0;
                    false -> case (al_truthy(xao_list_len_eq(F0, 2)) andalso
                        (al_truthy(xao_known_field_type_p(al_car(al_cdr(F0)))) orelse
                            (is_atom(al_car(al_cdr(F0))) andalso
                                al_truthy(begin
                                    Low = string:lowercase(al_str(al_car(al_cdr(F0)))),
                                    (maps:is_key(Low, Tpset) orelse
                                        ((not (Aliases =:= nil orelse Aliases =:= [])) andalso maps:is_key(Low, Aliases)))
                                end)))) of
                        true -> R2;
                        false -> F0
                    end
                end;
                false -> R2
            end
        end
    end.

%% Validate every field spec in a struct or ADT variant under `(tpset, epset)` and `aliases`, rejecting duplicates and unique fields.
% local
% -spec xao_validate_field_specs_loop(any(), any(), any(), any(), any()) -> boolean().
xao_validate_field_specs_loop(Fields, Tpset, Epset, Aliases, Seen) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> true;
        false -> case (not (is_list(Fields) andalso Fields =/= [])) of
            true -> nil;
            false -> Sp = al_car(Fields),
            case al_truthy(xao_non_nil_sym_p(Sp)) of
                true -> Fnm = string:lowercase(al_str(Sp)),
                case ((al_len(Fnm) =:= 0) orelse maps:is_key(Fnm, Seen)) of
                    true -> nil;
                    false -> xao_validate_field_specs_loop(al_cdr(Fields), Tpset, Epset, Aliases, al_put(Seen, Fnm, true))
                end;
                false -> case ((is_list(Sp) andalso Sp =/= []) andalso
                    al_truthy(xao_list_len_eq(Sp, 2)) andalso
                    al_truthy(xao_non_nil_sym_p(al_car(Sp)))) of
                    true -> Fnm_1 = string:lowercase(al_str(al_car(Sp))),
                    case ((al_len(Fnm_1) =:= 0) orelse maps:is_key(Fnm_1, Seen)) of
                        true -> nil;
                        false -> case al_truthy(xao_type_expr_loop_eff_ctx(
                            [al_vec([al_car(al_cdr(Sp)), field, nil, #{}, 0, nil])],
                            Tpset,
                            Epset,
                            true,
                            Aliases
                        )) of
                            true -> xao_validate_field_specs_loop(al_cdr(Fields), Tpset, Epset, Aliases, al_put(Seen, Fnm_1, true));
                            false -> nil
                        end
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Validate every variant and its field type annotations in a `(data ...)` declaration, rejecting reserved, duplicate, or >64 variants.
% local
% -spec xao_validate_data_variants_loop(any(), any(), any(), any(), any(), integer()) -> any().
xao_validate_data_variants_loop(Vs, Tpset, Epset, Aliases, SeenVars, Idx) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> al_cons(true, SeenVars);
        false -> case ((not (is_list(Vs) andalso Vs =/= [])) orelse (Idx >= 64)) of
            true -> al_cons(nil, SeenVars);
            false -> V = al_car(Vs),
            case al_truthy(xao_non_nil_sym_p(V)) of
                true -> Vname = string:lowercase(al_str(V)),
                case ((al_len(Vname) =:= 0) orelse
                    (Vname =:= "nil") orelse
                    (Vname =:= "t") orelse
                    (Vname =:= "_") orelse
                    maps:is_key(Vname, SeenVars)) of
                    true -> al_cons(nil, SeenVars);
                    false ->
                        xao_validate_data_variants_loop(
                            al_cdr(Vs),
                            Tpset,
                            Epset,
                            Aliases,
                            al_put(SeenVars, Vname, true),
                            al_wrap((Idx + 1))
                        )
                end;
                false -> case ((is_list(V) andalso V =/= []) andalso
                    al_truthy(xao_proper_list_p(V)) andalso
                    al_truthy(xao_non_nil_sym_p(al_car(V)))) of
                    true -> Vname_1 = string:lowercase(al_str(al_car(V))),
                    case ((al_len(Vname_1) =:= 0) orelse
                        (Vname_1 =:= "nil") orelse
                        (Vname_1 =:= "t") orelse
                        (Vname_1 =:= "_") orelse
                        maps:is_key(Vname_1, SeenVars)) of
                        true -> al_cons(nil, SeenVars);
                        false -> case al_truthy(xao_validate_field_specs_loop(al_cdr(V), Tpset, Epset, Aliases, #{})) of
                            true -> xao_validate_data_variants_loop(
                                al_cdr(Vs),
                                Tpset,
                                Epset,
                                Aliases,
                                al_put(SeenVars, Vname_1, true),
                                al_wrap((Idx + 1))
                            );
                            false -> al_cons(nil, SeenVars)
                        end
                    end;
                    false -> al_cons(nil, SeenVars)
                end
            end
        end
    end.

%% Collect local `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` declarations in one scope, rejecting duplicate names per scope.
% local
xao_collect_type_decls_loop(Forms, Aliases, Decls, Seen) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_vec([true, Aliases, lists:reverse(Decls), Seen]);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hd = al_car(F),
                    case (Hd =:= type) of
                        true -> case (not (al_truthy(xao_proper_list_p(F)) andalso
                            al_truthy(xao_list_len_eq(F, 3)) andalso
                            al_truthy(xao_type_hdr_valid_p(al_car(al_cdr(F)))))) of
                            true -> al_vec([nil, Aliases, nil, Seen]);
                            false ->
                                Hdr = al_car(al_cdr(F)),
                                Name = string:lowercase(al_str(xao_type_hdr_name(Hdr))),
                                Aps = xao_lower_syms_loop(xao_type_hdr_params(Hdr), nil),
                                Ent = al_vec([alias, Aps, al_nth(2, F)]),
                                case (al_truthy(xao_reserved_type_alias_name_p(Name)) orelse
                                    al_truthy(xao_str_has_slash(Name)) orelse
                                    maps:is_key(Name, Seen)) of
                                    true -> al_vec([nil, Aliases, nil, Seen]);
                                    false ->
                                        xao_collect_type_decls_loop(
                                            al_cdr(Forms),
                                            al_put(Aliases, Name, Ent),
                                            al_cons(al_cons(Name, Ent), Decls),
                                            al_put(Seen, Name, true)
                                        )
                                end
                        end;
                        false -> case ((Hd =:= struct) orelse (Hd =:= defstruct)) of
                            true -> case (not (al_truthy(xao_proper_list_p(F)) andalso
                                (xao_proper_list_len(F) >= 2) andalso
                                al_truthy(xao_type_hdr_valid_p(al_car(al_cdr(F)))))) of
                                true -> al_vec([nil, Aliases, nil, Seen]);
                                false ->
                                    Hdr_1 = al_car(al_cdr(F)),
                                    Name_1 = string:lowercase(al_str(xao_type_hdr_name(Hdr_1))),
                                    Aps_1 = xao_lower_syms_loop(xao_type_hdr_params(Hdr_1), nil),
                                    Ent_1 = al_vec([nominal, Aps_1, al_cdr(al_cdr(F)), struct]),
                                    case (al_truthy(xao_reserved_type_alias_name_p(Name_1)) orelse
                                        al_truthy(xao_str_has_slash(Name_1)) orelse
                                        maps:is_key(Name_1, Seen)) of
                                        true -> al_vec([nil, Aliases, nil, Seen]);
                                        false ->
                                            xao_collect_type_decls_loop(
                                                al_cdr(Forms),
                                                al_put(Aliases, Name_1, Ent_1),
                                                al_cons(al_cons(Name_1, Ent_1), Decls),
                                                al_put(Seen, Name_1, true)
                                            )
                                    end
                            end;
                            false -> case (Hd =:= newtype) of
                                true -> Nr = xao_t21a_collect_entry(F, Seen),
                                case al_null(al_at(Nr, 0)) of
                                    true -> al_vec([nil, Aliases, nil, Seen]);
                                    false ->
                                        Nm = al_at(Nr, 1),
                                        Ent_2 = al_at(Nr, 2),
                                        xao_collect_type_decls_loop(
                                            al_cdr(Forms),
                                            al_put(Aliases, Nm, Ent_2),
                                            al_cons(al_cons(Nm, Ent_2), Decls),
                                            al_put(Seen, Nm, true)
                                        )
                                end;
                                false -> case (Hd =:= data) of
                                    true -> case (not (al_truthy(xao_proper_list_p(F)) andalso
                                        (xao_proper_list_len(F) >= 2) andalso
                                        al_truthy(xao_type_hdr_valid_p(al_car(al_cdr(F)))))) of
                                        true -> al_vec([nil, Aliases, nil, Seen]);
                                        false ->
                                            Hdr_2 = al_car(al_cdr(F)),
                                            Name_2 = string:lowercase(al_str(xao_type_hdr_name(Hdr_2))),
                                            Aps_2 = xao_lower_syms_loop(xao_type_hdr_params(Hdr_2), nil),
                                            Ent_3 = al_vec([nominal, Aps_2, al_cdr(al_cdr(F)), data]),
                                            case (al_truthy(xao_reserved_type_alias_name_p(Name_2)) orelse
                                                al_truthy(xao_str_has_slash(Name_2)) orelse
                                                maps:is_key(Name_2, Seen)) of
                                                true -> al_vec([nil, Aliases, nil, Seen]);
                                                false ->
                                                    xao_collect_type_decls_loop(
                                                        al_cdr(Forms),
                                                        al_put(Aliases, Name_2, Ent_3),
                                                        al_cons(al_cons(Name_2, Ent_3), Decls),
                                                        al_put(Seen, Name_2, true)
                                                    )
                                            end
                                    end;
                                    false -> xao_collect_type_decls_loop(al_cdr(Forms), Aliases, Decls, Seen)
                                end
                            end
                        end
                    end;
                false -> xao_collect_type_decls_loop(al_cdr(Forms), Aliases, Decls, Seen)
            end
    end.

%% Collect top-level `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` declarations into a declaration map.
xao_collect_type_aliases_loop(Forms, Aliases) ->
    R = xao_collect_type_decls_loop(Forms, Aliases, nil, #{}),
    al_cons(al_at(R, 0), al_at(R, 1)).

%% Build a lowercased string set from a list of lowercased type-parameter names.
xao_str_list_to_set(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xao_str_list_to_set(al_cdr(Xs), al_put(Acc, al_car(Xs), true))
    end.

%% Validate every collected `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` body under its own `(tpset, epset)` and per-scope variant tracking.
% local
% -spec xao_validate_type_decls_loop(any(), any(), any()) -> boolean().
xao_validate_type_decls_loop(Decls, Aliases, SeenVars) ->
    case (Decls =:= nil orelse Decls =:= []) of
        true -> true;
        false ->
            D = al_car(Decls),
            K = al_car(D),
            Entry = al_cdr(D),
            Psets = xao_split_param_sets_loop(al_at(Entry, 1), #{}, #{}),
            Tpset = al_car(Psets),
            Epset = al_cdr(Psets),
            case (al_at(Entry, 0) =:= alias) of
                true -> case al_truthy(xao_type_expr_loop_eff_ctx(
                    [al_vec([al_at(Entry, 2), nil, nil, al_put(#{}, K, true), 0, nil])],
                    Tpset,
                    Epset,
                    true,
                    Aliases
                )) of
                    true -> xao_validate_type_decls_loop(al_cdr(Decls), Aliases, SeenVars);
                    false -> nil
                end;
                false -> case (al_at(Entry, 3) =:= newtype) of
                    true -> case al_truthy(xao_t21a_validate_base(al_at(Entry, 2), Tpset, Epset, Aliases)) of
                        true -> xao_validate_type_decls_loop(al_cdr(Decls), Aliases, SeenVars);
                        false -> nil
                    end;
                    false -> case (al_at(Entry, 3) =:= struct) of
                        true -> Fields = xao_extract_struct_fields_with_aliases(al_at(Entry, 2), Tpset, Aliases),
                        case al_truthy(xao_validate_field_specs_loop(Fields, Tpset, Epset, Aliases, #{})) of
                            true -> xao_validate_type_decls_loop(al_cdr(Decls), Aliases, SeenVars);
                            false -> nil
                        end;
                        false -> Vr = xao_validate_data_variants_loop(al_at(Entry, 2), Tpset, Epset, Aliases, SeenVars, 0),
                        case al_truthy(al_car(Vr)) of
                            true -> xao_validate_type_decls_loop(al_cdr(Decls), Aliases, al_cdr(Vr));
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Validate every collected declaration entry in `aliases` by key list.
% -spec xao_validate_type_aliases_loop(any(), any()) -> boolean().
xao_validate_type_aliases_loop(Ks, Aliases) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false ->
            K = al_car(Ks),
            Entry = maps:get(K, Aliases, nil),
            case al_truthy(xao_validate_type_decls_loop([al_cons(K, Entry)], Aliases, #{})) of
                true -> xao_validate_type_aliases_loop(al_cdr(Ks), Aliases);
                false -> nil
            end
    end.

%% Project one module's validated local type declarations onto its export set, capturing local alias scope on exported aliases.
% local
xao_project_exported_tdecls_loop(Ks, Al, HasExp, ExpMap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            Ok = ((HasExp =:= nil orelse HasExp =:= []) orelse maps:is_key(al_sym(K), ExpMap)),
            case (not al_truthy(Ok)) of
                true -> xao_project_exported_tdecls_loop(al_cdr(Ks), Al, HasExp, ExpMap, Acc);
                false ->
                    Ent = maps:get(K, Al, nil),
                    E2 = case (al_at(Ent, 0) =:= alias) of
                        true -> al_vec([alias, al_at(Ent, 1), al_at(Ent, 2), Al]);
                        false -> case (al_at(Ent, 0) =:= nominal) of
                            true -> al_vec([nominal, al_at(Ent, 1), al_at(Ent, 2), al_at(Ent, 3), Al]);
                            false -> Ent
                        end
                    end,
                    xao_project_exported_tdecls_loop(al_cdr(Ks), Al, HasExp, ExpMap, al_put(Acc, K, E2))
            end
    end.

%% Insert qualified `pfx/tname` entries for every exported type declaration in `tmap` into `aliases`.
% local
% -spec xao_put_prefixed_tdecls_loop(any(), any(), string(), any()) -> any().
xao_put_prefixed_tdecls_loop(Ks, Tmap, Pfx, Aliases) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Aliases;
        false ->
            K = al_car(Ks),
            xao_put_prefixed_tdecls_loop(
                al_cdr(Ks),
                Tmap,
                Pfx,
                al_put(Aliases, (Pfx ++ "/" ++ K), maps:get(K, Tmap, nil))
            )
    end.

%% Insert unqualified entries for every exported type declaration in `tmap` into `aliases`.
% local
xao_put_unqual_tdecls_loop(Ks, Tmap, Aliases) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Aliases;
        false ->
            K = al_car(Ks),
            xao_put_unqual_tdecls_loop(al_cdr(Ks), Tmap, al_put(Aliases, K, maps:get(K, Tmap, nil)))
    end.

%% Insert unqualified entries only for names listed in an `(import M :only (...))` list.
% local
xao_put_only_tdecls_loop(Xs, Tmap, Aliases) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Aliases;
        false -> case is_atom(al_car(Xs)) of
            true -> K = string:lowercase(al_str(al_car(Xs))),
            case maps:is_key(K, Tmap) of
                true -> xao_put_only_tdecls_loop(al_cdr(Xs), Tmap, al_put(Aliases, K, maps:get(K, Tmap, nil)));
                false -> xao_put_only_tdecls_loop(al_cdr(Xs), Tmap, Aliases)
            end;
            false -> xao_put_only_tdecls_loop(al_cdr(Xs), Tmap, Aliases)
        end
    end.

%% Register qualified `mname/tname` entries for all modules present in `mod-tdecls`.
% local
xao_seed_mod_qualified_tdecls_loop(Mks, ModTdecls, Aliases) ->
    case (Mks =:= nil orelse Mks =:= []) of
        true -> Aliases;
        false ->
            Mn = al_car(Mks),
            Tm = maps:get(Mn, ModTdecls, nil),
            xao_seed_mod_qualified_tdecls_loop(
                al_cdr(Mks),
                ModTdecls,
                xao_put_prefixed_tdecls_loop(maps:keys(Tm), Tm, Mn, Aliases)
            )
    end.

%% Apply all `(import ...)` forms in `forms` against `mod-tdecls` to bring imported type declarations into `aliases`.
% local
xao_apply_imports_tdecls_loop(Forms, ModTdecls, Aliases) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Aliases;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                (al_car(F) =:= import) andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(al_cdr(F)))) of
                true ->
                    Mname = string:lowercase(al_str(al_car(al_cdr(F)))),
                    Opts = case al_truthy(xao_proper_list_p(al_cdr(al_cdr(F)))) of
                        true -> xao_parse_import_opts_strict(al_cdr(al_cdr(F)), nil, nil, nil);
                        false -> al_vec([nil, nil, nil, nil])
                    end,
                    OptsOk = al_at(Opts, 0),
                    Alias = al_at(Opts, 1),
                    HasOnly = al_at(Opts, 2),
                    OnlyList = al_at(Opts, 3),
                    case ((OptsOk =:= nil orelse OptsOk =:= []) orelse
                        (ModTdecls =:= nil orelse ModTdecls =:= []) orelse
                        (not maps:is_key(Mname, ModTdecls))) of
                        true -> xao_apply_imports_tdecls_loop(al_cdr(Forms), ModTdecls, Aliases);
                        false ->
                            Tm = maps:get(Mname, ModTdecls, nil),
                            Ks = maps:keys(Tm),
                            Al1 = case (not (Alias =:= nil orelse Alias =:= [])) of
                                true -> xao_put_prefixed_tdecls_loop(Ks, Tm, Alias, Aliases);
                                false -> case al_truthy(HasOnly) of
                                    true -> xao_put_only_tdecls_loop(OnlyList, Tm, Aliases);
                                    false -> xao_put_unqual_tdecls_loop(Ks, Tm, Aliases)
                                end
                            end,
                            xao_apply_imports_tdecls_loop(al_cdr(Forms), ModTdecls, Al1)
                    end;
                false -> xao_apply_imports_tdecls_loop(al_cdr(Forms), ModTdecls, Aliases)
            end
    end.

%% Collect and validate exported type declarations for every in-file `(module M ...)` form into `mod-tdecls`.
% local
xao_collect_in_file_mod_tdecls_loop(Forms, BaseAliases, ModTdecls) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(true, ModTdecls);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                (al_car(F) =:= module) andalso
                (xao_proper_list_len(F) >= 2) andalso
                is_atom(al_car(al_cdr(F)))) of
                true ->
                    Mname = string:lowercase(al_str(al_car(al_cdr(F)))),
                    Mbody = al_cdr(al_cdr(F)),
                    Mr = xao_collect_and_validate_aliases_with(Mbody, BaseAliases, ModTdecls),
                    case al_null(al_at(Mr, 0)) of
                        true -> al_cons(nil, ModTdecls);
                        false ->
                            Mal = al_at(Mr, 1),
                            Mseen = al_at(Mr, 3),
                            Er = xao_collect_mod_body_exps(Mbody, #{}, nil),
                            Exptm = xao_project_exported_tdecls_loop(maps:keys(Mseen), Mal, al_car(Er), al_cdr(Er), #{}),
                            xao_collect_in_file_mod_tdecls_loop(al_cdr(Forms), BaseAliases, al_put(ModTdecls, Mname, Exptm))
                    end;
                false -> xao_collect_in_file_mod_tdecls_loop(al_cdr(Forms), BaseAliases, ModTdecls)
            end
    end.

%% Collect and validate all `(type ...)`, `(struct ...)`, `(defstruct ...)`, `(data ...)`, and module-exported declarations over `base-aliases` and `mod-tdecls`,
%% with every Wave-T15 associated type name registered first so projections taint.
% local
xao_collect_and_validate_aliases_with(Forms, BaseAliases, ModTdecls) ->
    BaseAl = xao_t15_reg_assoc(
        Forms,
        "",
        case (BaseAliases =:= nil orelse BaseAliases =:= []) of
            true -> #{};
            false -> BaseAliases
        end
    ),
    Mt0 = case (ModTdecls =:= nil orelse ModTdecls =:= []) of
        true -> #{};
        false -> ModTdecls
    end,
    Mr = xao_collect_in_file_mod_tdecls_loop(Forms, BaseAl, Mt0),
    case al_null(al_car(Mr)) of
        true -> al_vec([nil, BaseAl, Mt0, #{}]);
        false ->
            Mt1 = al_cdr(Mr),
            Al0 = xao_seed_mod_qualified_tdecls_loop(maps:keys(Mt1), Mt1, BaseAl),
            Al1 = xao_apply_imports_tdecls_loop(Forms, Mt1, Al0),
            R = xao_collect_type_decls_loop(Forms, Al1, nil, #{}),
            case al_null(al_at(R, 0)) of
                true -> al_vec([nil, al_at(R, 1), Mt1, al_at(R, 3)]);
                false ->
                    Al2 = al_at(R, 1),
                    Decls = al_at(R, 2),
                    Seen = al_at(R, 3),
                    case al_truthy(xao_validate_type_decls_loop(Decls, Al2, #{})) of
                        true -> al_vec([true, Al2, Mt1, Seen]);
                        false -> al_vec([nil, Al2, Mt1, Seen])
                    end
            end
    end.

%% Collect and validate all `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` declarations in `forms` over `base-aliases`, returning `(ok-p . aliases)`.
xao_collect_and_validate_aliases(Forms, BaseAliases) ->
    R = xao_collect_and_validate_aliases_with(Forms, BaseAliases, #{}),
    al_cons(al_at(R, 0), al_at(R, 1)).

%% Explicit-stack walk checking whether an expression contains an unquoted reference to `result` (excluding `(Result T ...)` ADT type heads under `tpset`/`epset`).
% local
xao_ret_mentions_result_loop_with(Stk, Tpset, Epset) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Expr = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_atom(Expr) andalso (not (Expr =:= nil orelse Expr =:= []))) of
                true -> case (string:lowercase(al_str(Expr)) =:= "result") of
                    true -> true;
                    false -> xao_ret_mentions_result_loop_with(Rem, Tpset, Epset)
                end;
                false -> case (is_list(Expr) andalso Expr =/= []) of
                    true -> Hd = al_car(Expr),
                    case (is_atom(Hd) andalso
                        (not (Hd =:= nil orelse Hd =:= [])) andalso
                        al_truthy(begin
                            Hs = string:lowercase(al_str(Hd)),
                            ((Hs =:= "quote") orelse (Hs =:= "__xa_vec_lit") orelse (Hs =:= "%f64"))
                        end)) of
                        true -> xao_ret_mentions_result_loop_with(Rem, Tpset, Epset);
                        false -> case (is_atom(Hd) andalso
                            (not (Hd =:= nil orelse Hd =:= [])) andalso
                            (string:lowercase(al_str(Hd)) =:= "result") andalso
                            al_pairp(al_cdr(Expr)) andalso
                            al_truthy(xao_proper_list_p(al_cdr(Expr))) andalso
                            al_truthy(xao_type_expr_loop_eff(
                                xao_push_targs_tag(lists:reverse(al_cdr(Expr)), true, nil),
                                Tpset,
                                Epset,
                                true
                            ))) of
                            true -> xao_ret_mentions_result_loop_with(al_cons(al_cdr(Expr), Rem), Tpset, Epset);
                            false -> xao_ret_mentions_result_loop_with([al_car(Expr) | al_cons(al_cdr(Expr), Rem)], Tpset, Epset)
                        end
                    end;
                    false -> xao_ret_mentions_result_loop_with(Rem, Tpset, Epset)
                end
            end
    end.

%% Explicit-stack walk checking whether an expression contains an unquoted reference to `result` (excluding `(Result T ...)` ADT type heads).
xao_ret_mentions_result_loop(Stk) ->
    xao_ret_mentions_result_loop_with(Stk, nil, nil).

%% Return true when a return-annotation subform mentions `result` unquoted under `tpset`/`epset` (indicating a refinement predicate).
% local
xao_ret_mentions_result_with_p(Expr, Tpset, Epset) ->
    xao_ret_mentions_result_loop_with([Expr], Tpset, Epset).

%% Return true when a return-annotation subform mentions `result` unquoted (indicating a refinement predicate).
xao_ret_mentions_result_p(Expr) ->
    xao_ret_mentions_result_loop_with([Expr], nil, nil).

%% Recognize known refinement predicate heads to distinguish refinements from nested parameterized types.
xao_ret_pred_head_p(P0) ->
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
                                    (S =:= "pidp") orelse
                                    (S =:= "futurep") orelse
                                    (S =:= "numberp") orelse
                                    (S =:= "stringp") orelse
                                    (S =:= "symbolp") orelse
                                    (S =:= "->>"))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Tail-recursive check whether an `(or ...)` form contains an expression/predicate branch (including nested call arguments or defined functions in `val-env`) rather than type arguments.
% -spec xao_or_looks_like_pred_loop(any(), any()) -> boolean().
xao_or_looks_like_pred_loop(Stk, ValEnv) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_number(E) orelse is_list(E) orelse (E =:= true) orelse al_truthy(xao_fl_form_p(E))) of
                true -> true;
                false -> case (E =:= nil orelse E =:= []) of
                    true -> xao_or_looks_like_pred_loop(Rem, ValEnv);
                    false -> case is_atom(E) of
                        true -> case (string:lowercase(al_str(E)) =:= "result") of
                            true -> true;
                            false -> xao_or_looks_like_pred_loop(Rem, ValEnv)
                        end;
                        false -> case ((is_list(E) andalso E =/= []) andalso
                            al_truthy(xao_proper_list_p(E)) andalso
                            is_atom(al_car(E)) andalso
                            (not al_null(al_car(E)))) of
                            true -> Hd = al_car(E),
                            Hs = string:lowercase(al_str(Hd)),
                            case (Hs =:= "or") of
                                true -> xao_or_looks_like_pred_loop(xao_append_fast(al_cdr(E), Rem), ValEnv);
                                false -> case (al_truthy(xao_t21_any_packed_vec_ctor_p(Hs)) andalso
                                    (not ((not (ValEnv =:= nil orelse ValEnv =:= [])) andalso (al_map_get_or(ValEnv, Hd, nil) =:= true)))) of
                                    true -> xao_or_looks_like_pred_loop(Rem, ValEnv);
                                    false -> case (((Hs =:= "vec") orelse (Hs =:= "!vec") orelse (Hs =:= "&vec")) andalso
                                        al_truthy(xao_list_len_eq(al_cdr(E), 2)) andalso
                                        al_truthy(xao_t21_len_shape_p(al_nth(2, E)))) of
                                        true -> xao_or_looks_like_pred_loop(al_cons(al_car(al_cdr(E)), Rem), ValEnv);
                                        false -> case al_truthy(xao_sym_lit_type_p(E)) of
                                            true -> xao_or_looks_like_pred_loop(Rem, ValEnv);
                                            false -> case (al_truthy(xao_ret_pred_head_p(E)) orelse
                                                al_truthy(xao_pure_op_p(Hd)) orelse
                                                al_truthy(xao_special_opaque_head_p(Hd)) orelse
                                                al_truthy(xao_defun_head_p(Hd)) orelse
                                                (Hd =:= 'if')) of
                                                true -> true;
                                                false -> case (Hs =:= "fn") of
                                                    true -> xao_or_looks_like_pred_loop(Rem, ValEnv);
                                                    false -> case ((not (ValEnv =:= nil orelse ValEnv =:= [])) andalso
                                                        ((not al_truthy(xao_builtin_type_ctor_p(Hs))) orelse al_truthy(xao_typed_vec_ctor_p(Hs))) andalso
                                                        (al_map_get_or(ValEnv, Hd, nil) =:= true)) of
                                                        true -> true;
                                                        false -> xao_or_looks_like_pred_loop(xao_append_fast(al_cdr(E), Rem), ValEnv)
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end;
                            false -> true
                        end
                    end
                end
            end
    end.

%% Return true when an `(or ...)` return subform looks like a boolean refinement predicate rather than a union type.
% -spec xao_or_looks_like_pred_with_p(any(), any()) -> boolean().
xao_or_looks_like_pred_with_p(P0, ValEnv) ->
    xao_or_looks_like_pred_loop(al_cdr(P0), ValEnv).

%% Return true when an `(or ...)` return subform looks like a boolean refinement predicate without value-scope lookup.
% -spec xao_or_looks_like_pred_p(any()) -> boolean().
xao_or_looks_like_pred_p(P0) ->
    xao_or_looks_like_pred_loop(al_cdr(P0), nil).

%% Distinguish a refinement predicate from a nested type argument using optional `val-env` for defined predicate functions.
% -spec xao_ret_is_pred_with_p(any(), any(), any(), any()) -> boolean().
xao_ret_is_pred_with_p(P0, Tpset, Epset, ValEnv) ->
    case al_truthy(xao_ret_mentions_result_with_p(P0, Tpset, Epset)) of
        true -> true;
        false -> case ((is_list(P0) andalso P0 =/= []) andalso
            al_truthy(xao_proper_list_p(P0)) andalso
            is_atom(al_car(P0)) andalso
            (not al_null(al_car(P0))) andalso
            (string:lowercase(al_str(al_car(P0))) =:= "or")) of
            true -> xao_or_looks_like_pred_with_p(P0, ValEnv);
            false -> xao_ret_pred_head_p(P0)
        end
    end.

%% Distinguish a refinement predicate from a nested type argument, treating type-like `(or ...)` forms as union types so invalid unions stay in the base type.
% -spec xao_ret_is_pred_p(any(), any(), any()) -> boolean().
xao_ret_is_pred_p(P0, Tpset, Epset) ->
    xao_ret_is_pred_with_p(P0, Tpset, Epset, nil).

%% Validate generic type and effect parameters in a struct, data, or type header, rejecting empty, slash-containing, reserved, duplicate, and invalid `!` names.
% -spec xao_type_hdr_params_valid_loop(any(), any()) -> boolean().
xao_type_hdr_params_valid_loop(Xs, Seen) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> P = al_car(Xs),
            case (not al_truthy(xao_non_nil_sym_p(P))) of
                true -> nil;
                false ->
                    Low = string:lowercase(al_str(P)),
                    case (al_len(Low) =:= 0) of
                        true -> nil;
                        false -> case al_truthy(xao_str_has_slash(Low)) of
                            true -> nil;
                            false -> case maps:is_key(Low, Seen) of
                                true -> nil;
                                false -> case (al_at(Low, 0) =:= 33) of
                                    true -> case al_truthy(xao_eparam_sym_p(P)) of
                                        true -> xao_type_hdr_params_valid_loop(al_cdr(Xs), al_put(Seen, Low, true));
                                        false -> nil
                                    end;
                                    false -> case al_truthy(xao_reserved_type_alias_name_p(Low)) of
                                        true -> nil;
                                        false -> xao_type_hdr_params_valid_loop(al_cdr(Xs), al_put(Seen, Low, true))
                                    end
                                end
                            end
                        end
                    end
            end
        end
    end.

%% Validate a struct, data, or type declaration header (accepting type vars and valid `!e` effect binders, rejecting invalid binders and duplicates).
% -spec xao_type_hdr_valid_p(any()) -> boolean().
xao_type_hdr_valid_p(Hdr) ->
    case (al_truthy(xao_non_nil_sym_p(Hdr)) andalso
        (al_len(al_str(Hdr)) > 0) andalso
        (not al_truthy(xao_sym_bang_p(Hdr)))) of
        true -> true;
        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
            al_truthy(xao_proper_list_p(Hdr)) andalso
            al_truthy(xao_non_nil_sym_p(al_car(Hdr))) andalso
            (al_len(al_str(al_car(Hdr))) > 0) andalso
            (not al_truthy(xao_sym_bang_p(al_car(Hdr)))) andalso
            al_pairp(al_cdr(Hdr)) andalso
            al_truthy(xao_type_hdr_params_valid_loop(al_cdr(Hdr), #{}))) of
            true -> true;
            false -> nil
        end
    end.

%% Extract the type name symbol from a valid plain or generic struct/data/type header, or nil if invalid.
xao_type_hdr_name(Hdr) ->
    case al_truthy(xao_type_hdr_valid_p(Hdr)) of
        true ->
            case (is_list(Hdr) andalso Hdr =/= []) of
                true -> al_car(Hdr);
                false -> Hdr
            end;
        false -> nil
    end.

%% Extract all header parameters (value type params and `!e` effect params in positional order) from a valid parameterized struct/data/type header.
xao_type_hdr_params(Hdr) ->
    case ((is_list(Hdr) andalso Hdr =/= []) andalso al_truthy(xao_type_hdr_valid_p(Hdr))) of
        true -> al_cdr(Hdr);
        false -> nil
    end.

%% Extract value type parameters (excluding `!e` effect params) from a valid parameterized struct/data/type header, or nil.
xao_type_hdr_tparams(Hdr) ->
    case ((is_list(Hdr) andalso Hdr =/= []) andalso al_truthy(xao_type_hdr_valid_p(Hdr))) of
        true -> xao_fn_hdr_filter_params_loop(al_cdr(Hdr), nil, nil);
        false -> nil
    end.

%% Extract `!e` effect parameters from a valid parameterized struct/data/type header, or nil.
xao_type_hdr_eparams(Hdr) ->
    case ((is_list(Hdr) andalso Hdr =/= []) andalso al_truthy(xao_type_hdr_valid_p(Hdr))) of
        true -> xao_fn_hdr_filter_params_loop(al_cdr(Hdr), true, nil);
        false -> nil
    end.

%% Split a return spec into (base-type . pred-or-nil), decoding reader float atoms and respecting parameterized containers, length-indexed vectors, effect-parameterized types, unions, pids, type/effect scopes, aliases, and defined predicate functions in `val-env`.
xao_split_ret_refinement_with_ctx(Rawret, Tpset, Epset, ValEnv) ->
    case ((is_list(Rawret) andalso Rawret =/= []) andalso
        al_truthy(xao_list_len_eq(Rawret, 2)) andalso
        al_pairp(al_car(al_cdr(Rawret))) andalso
        (not al_truthy(xao_fl_form_p(al_car(al_cdr(Rawret)))))) of
        true ->
            T0 = al_car(Rawret),
            P0 = al_car(al_cdr(Rawret)),
            case al_truthy(xao_sym_lit_type_p(P0)) of
                true -> [Rawret];
                false -> case (is_atom(T0) andalso (not (T0 =:= nil orelse T0 =:= []))) of
                    true -> Ts = string:lowercase(al_str(T0)),
                    case ((Ts =:= "values") orelse
                        (Ts =:= "fn") orelse
                        (Ts =:= "struct") orelse
                        (Ts =:= "?") orelse
                        (Ts =:= "tuple") orelse
                        (Ts =:= "or") orelse
                        al_truthy(xao_t15_rec_head_p(T0))) of
                        true -> [Rawret];
                        false -> case ((Ts =:= "list") orelse
                            (Ts =:= "vec") orelse
                            (Ts =:= "pvec") orelse
                            (Ts =:= "!vec") orelse
                            (Ts =:= "&vec") orelse
                            (Ts =:= "future") orelse
                            (Ts =:= "pid")) of
                            true -> case al_truthy(xao_ret_is_pred_with_p(P0, Tpset, Epset, ValEnv)) of
                                true -> al_cons(T0, P0);
                                false -> [Rawret]
                            end;
                            false -> case (al_truthy(xao_t21_any_packed_vec_ctor_p(Ts)) andalso
                                al_truthy(xao_t21_len_head_p(P0, Tpset, Epset))) of
                                true -> [Rawret];
                                false -> case (al_truthy(xao_sym_bang_p(T0)) orelse
                                    al_truthy(xao_builtin_type_name_p(Ts)) orelse
                                    ((not (Tpset =:= nil orelse Tpset =:= [])) andalso maps:is_key(Ts, Tpset))) of
                                    true -> al_cons(T0, P0);
                                    false -> case al_truthy(xao_ret_is_pred_with_p(P0, Tpset, Epset, ValEnv)) of
                                        true -> al_cons(T0, P0);
                                        false -> case ((is_list(P0) andalso P0 =/= []) andalso
                                            is_atom(al_car(P0)) andalso
                                            (not al_null(al_car(P0))) andalso
                                            ((string:lowercase(al_str(al_car(P0))) =:= "or") orelse
                                                al_truthy(xao_valid_cap_sym_p(al_car(P0))) orelse
                                                al_truthy(xao_eparam_sym_p(al_car(P0))))) of
                                            true -> [Rawret];
                                            false -> case al_truthy(xao_type_expr_loop_eff([al_cons(P0, true)], Tpset, Epset, true)) of
                                                true -> [Rawret];
                                                false -> al_cons(T0, P0)
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end;
                    false -> al_cons(T0, P0)
                end
            end;
        false -> [Rawret]
    end.

%% Split a return spec into (base-type . pred-or-nil), respecting parameterized containers, unions, pids, type params, and effect params.
xao_split_ret_refinement_with_eff(Rawret, Tpset, Epset) ->
    xao_split_ret_refinement_with_ctx(Rawret, Tpset, Epset, nil).

%% Split a return spec into (base-type . pred-or-nil), respecting parameterized containers and in-scope type params.
xao_split_ret_refinement_with(Rawret, Tpset) ->
    xao_split_ret_refinement_with_eff(Rawret, Tpset, nil).

%% Strip a refinement predicate from a return-type spec within type- and effect-parameter scopes.
xao_split_ret_base_type_with_eff(Rawret, Tpset, Epset) ->
    al_car(xao_split_ret_refinement_with_eff(Rawret, Tpset, Epset)).

%% Strip a refinement predicate from a return-type spec within type-parameter scope `tpset`.
xao_split_ret_base_type_with(Rawret, Tpset) ->
    al_car(xao_split_ret_refinement_with_eff(Rawret, Tpset, nil)).

%% Strip a refinement predicate from a return-type spec to obtain its underlying base type.
xao_split_ret_base_type(Rawret) ->
    al_car(xao_split_ret_refinement_with_eff(Rawret, nil, nil)).

%% Detect user-defined struct (or unresolved type-param) return types within type- and effect-parameter scopes.
xao_user_struct_ret_p_with_eff(RetTy, Tpset, Epset) ->
    Base = xao_split_ret_base_type_with_eff(RetTy, Tpset, Epset),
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

%% Detect user-defined struct (or unresolved type-param) return types whose i64 params may carry BigInts.
xao_user_struct_ret_p_with(RetTy, Tpset) ->
    xao_user_struct_ret_p_with_eff(RetTy, Tpset, nil).

%% Detect user-defined struct return types without enclosing function type parameters.
xao_user_struct_ret_p(RetTy) ->
    xao_user_struct_ret_p_with_eff(RetTy, nil, nil).

%% True when a def header prefix carries an (ensures ...) contract.
% -spec xao_prefix_has_ensures_p(any()) -> boolean().
xao_prefix_has_ensures_p(Prefix) ->
    case (not (is_list(Prefix) andalso Prefix =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Prefix)) andalso
            is_atom(al_car(al_car(Prefix))) andalso
            (string:lowercase(al_str(al_car(al_car(Prefix)))) =:= "ensures")) of
            true -> true;
            false -> xao_prefix_has_ensures_p(al_cdr(Prefix))
        end
    end.

%% Declared return class enabling the root exception: a plain i64/fixnum, str/string, f64/float or sym/symbol
%% return type on a non-generic def with a single body form and no ensures clause; nil otherwise. An exact `int`
%% or a `num` return yields nil, so the i64-only root folds and narrowing rewrites fail closed there.
xao_def_root_class(Fhdr, Prefix, Body) ->
    Rt = xao_prefix_ret_type(Prefix),
    case ((Rt =:= nil orelse Rt =:= []) orelse
        (not is_atom(Rt)) orelse
        (is_list(Fhdr) andalso Fhdr =/= []) orelse
        (not al_truthy(xao_list_len_eq(Body, 1))) orelse
        al_truthy(xao_prefix_has_ensures_p(Prefix))) of
        true -> nil;
        false ->
            S = string:lowercase(al_str(Rt)),
            case ((S =:= "i64") orelse (S =:= "fixnum")) of
                true -> i64;
                false -> case ((S =:= "str") orelse (S =:= "string")) of
                    true -> str;
                    false -> case ((S =:= "f64") orelse (S =:= "float")) of
                        true -> f64;
                        false -> case ((S =:= "sym") orelse (S =:= "symbol")) of
                            true -> sym;
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Optimize a single-form def body as the return-position root with declared class root-k; same result shape as
%% xao-opt-expr-list.
xao_opt_root_body(E, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, RootK) ->
    {values, Oe, _Steps, Ok, Chg, Pcert} = xao_optimize_expr_rec_k(
        E,
        Laws,
        MaxIters,
        NodeCap,
        ImpureFns,
        Shadow,
        IntVars,
        HasSetq,
        Epset,
        RootK
    ),
    {values, [Oe], Ok, Chg, [Pcert]}.

%% Extract the declared return type after '->' from a parsed def/defun header prefix.
xao_prefix_ret_type(Prefix) ->
    case ((is_list(Prefix) andalso Prefix =/= []) andalso
        is_atom(al_car(Prefix)) andalso
        (string:lowercase(al_str(al_car(Prefix))) =:= "->") andalso
        al_pairp(al_cdr(Prefix))) of
        true -> al_car(al_cdr(Prefix));
        false -> nil
    end.

%% Tail-recursive parameter info collector tracking `&rest` so both typed and bare rest params are marked `'non-int`;
%% `int` parameters bind the exact-integer kind and `num` parameters the fail-closed numeric kind, never a fixnum fact.
% -spec xao_split_param_info_loop(any(), any(), any(), any(), boolean(), any()) -> any().
xao_split_param_info_loop(Params, Shadow, Iv, AllowBig, AfterRest, Aliases) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> {values, Shadow, Iv};
        false ->
            P = al_car(Params),
            case al_truthy(xao_rest_kw_p(P)) of
                true -> xao_split_param_info_loop(al_cdr(Params), Shadow, Iv, AllowBig, true, Aliases);
                false ->
                    Ps = xao_param_sym(P),
                    Pt = xao_param_type(P),
                    Dk = xao_declared_type_kind_al(Pt, Aliases),
                    case (Ps =:= nil orelse Ps =:= []) of
                        true -> xao_split_param_info_loop(al_cdr(Params), Shadow, Iv, AllowBig, AfterRest, Aliases);
                        false ->
                            Sh1 = al_put(Shadow, Ps, true),
                            Iv1 = case al_truthy(AfterRest) of
                                true -> al_put(Iv, Ps, 'non-int');
                                false -> case (not (Dk =:= nil orelse Dk =:= [])) of
                                    true -> al_put(Iv, Ps, Dk);
                                    false -> case al_truthy(xao_i64_type_p(Pt)) of
                                        true -> al_put(Iv, Ps, case al_truthy(AllowBig) of
    true -> int;
    false -> fix
end);
                                        false -> case al_truthy(xao_non_int_type_p(Pt)) of
                                            true -> al_put(Iv, Ps, xao_mk_non_int_iv(Pt, Aliases));
                                            false -> maps:remove(Ps, Iv)
                                        end
                                    end
                                end
                            end,
                            xao_split_param_info_loop(al_cdr(Params), Sh1, Iv1, AllowBig, AfterRest, Aliases)
                    end
            end
    end.

%% Extend lexical shadow and known integer/non-int type maps from a defun's parameter list, following declared
%% `(type ...)` aliases so an `int` or `num` parameter spelled through an alias keeps its fail-closed kind.
xao_split_param_info_al(Params, Shadow, Iv, AllowBig, Aliases) ->
    xao_split_param_info_loop(Params, Shadow, Iv, AllowBig, nil, Aliases).

%% Extend lexical shadow and known integer/non-int type maps from a defun's parameter list (skipping `&rest`).
xao_split_param_info(Params, Shadow, Iv, AllowBig) ->
    xao_split_param_info_loop(Params, Shadow, Iv, AllowBig, nil, nil).

%% Return true if a form head introduces a top-level function definition (defun, defun-local, def, def-).
xao_defun_head_p(Sym) ->
    ((Sym =:= defun) orelse (Sym =:= 'defun-local') orelse (Sym =:= def) orelse (Sym =:= 'def-')).

%% Separate leading (requires ...), (ensures ...), and (decreases ...) clauses from a function body.
xao_split_contracts_loop(Rem, Prefix) ->
    case ((is_list(Rem) andalso Rem =/= []) andalso
        al_pairp(al_cdr(Rem)) andalso
        al_pairp(al_car(Rem)) andalso
        is_atom(al_car(al_car(Rem)))) of
        true ->
            Hn = string:lowercase(al_str(al_car(al_car(Rem)))),
            case ((Hn =:= "requires") orelse (Hn =:= "ensures") orelse (Hn =:= "decreases")) of
                true -> xao_split_contracts_loop(al_cdr(Rem), al_cons(al_car(Rem), Prefix));
                false -> {values, lists:reverse(Prefix), Rem}
            end;
        false -> {values, lists:reverse(Prefix), Rem}
    end.

%% Check whether a lowercased capability name after '!' is a valid Alien effect capability.
xao_cap_name_valid_p(Low) ->
    ((Low =:= "io") orelse
        (Low =:= "fs-ro") orelse
        (Low =:= "fs-rw") orelse
        (Low =:= "fs") orelse
        (Low =:= "net") orelse
        (Low =:= "exec") orelse
        (Low =:= "actors") orelse
        (Low =:= "jit") orelse
        (Low =:= "try") orelse
        (Low =:= "dyn")).

%% Validate a single capability symbol such as !io, !fs-ro, or !dyn.
% -spec xao_valid_cap_sym_p(any()) -> boolean().
xao_valid_cap_sym_p(Sym) ->
    case al_truthy(xao_sym_bang_p(Sym)) of
        true ->
            begin
                Raw = al_str(Sym),
                Low = string:lowercase(al_sub(Raw, 1, al_len(Raw))),
                xao_cap_name_valid_p(Low)
            end;
        false -> nil
    end.

%% Validate a capability symbol or an in-scope effect variable !e declared in `epset`.
% -spec xao_valid_cap_sym_with_p(any(), any()) -> boolean().
xao_valid_cap_sym_with_p(Sym, Epset) ->
    case xao_valid_cap_sym_p(Sym) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(xao_eparam_sym_p(Sym)) of
                true ->
                    ((not (Epset =:= nil orelse Epset =:= [])) andalso
                        maps:is_key(string:lowercase(al_str(Sym)), Epset));
                false -> nil
            end
    end.

%% Validate that every element in a parenthesized capability list is a valid builtin cap or in-scope effect variable.
% -spec xao_valid_cap_list_with_p(any(), any()) -> boolean().
xao_valid_cap_list_with_p(Xs, Epset) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso al_truthy(xao_valid_cap_sym_with_p(al_car(Xs), Epset))) of
            true -> xao_valid_cap_list_with_p(al_cdr(Xs), Epset);
            false -> nil
        end
    end.

%% Validate that every element in a parenthesized capability list is a valid builtin capability symbol.
% -spec xao_valid_cap_list_p(any()) -> boolean().
xao_valid_cap_list_p(Xs) ->
    xao_proper_list_all_p(Xs, fun xao_valid_cap_sym_p/1).

%% Recognize a valid def-header capability spec (single cap/!e or non-empty list of caps/!e) under effect scope `epset`.
% -spec xao_valid_cap_spec_with_p(any(), any()) -> boolean().
xao_valid_cap_spec_with_p(C0, Epset) ->
    case xao_valid_cap_sym_with_p(C0, Epset) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(C0) andalso C0 =/= []) of
                true ->
                    xao_valid_cap_list_with_p(C0, Epset);
                false -> nil
            end
    end.

%% Recognize a valid single capability symbol or list of capability symbols in a def header.
xao_valid_cap_spec_p(C0) ->
    xao_valid_cap_spec_with_p(C0, nil).

%% Validate the 3rd-argument effect spec of (fn (A ...) R eff): (), !pure, !cap/!e, or (!c1 !e).
% -spec xao_valid_fn_eff_spec_p(any(), any()) -> boolean().
xao_valid_fn_eff_spec_p(Eff, Epset) ->
    case (Eff =:= nil orelse Eff =:= []) of
        true -> true;
        false -> case (is_atom(Eff) andalso (string:lowercase(al_str(Eff)) =:= "!pure")) of
            true -> true;
            false -> case al_truthy(xao_valid_cap_sym_with_p(Eff, Epset)) of
                true -> true;
                false -> case ((is_list(Eff) andalso Eff =/= []) andalso al_truthy(xao_valid_cap_list_with_p(Eff, Epset))) of
                    true -> true;
                    false -> nil
                end
            end
        end
    end.

%% Capability slot exactly as the compiler's xa-defun-split-cap reads it: any `!` symbol or a list headed by one
%% (invalid names are its error to report, never body expressions to optimize).
% -spec xao_cap_slot_p(any()) -> boolean().
xao_cap_slot_p(C0) ->
    case xao_sym_bang_p(C0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(C0) andalso C0 =/= []) of true -> xao_sym_bang_p(al_car(C0)); false -> nil end
    end.

%% Return true if a parsed def header prefix includes a capability or effect-variable clause.
% -spec xao_prefix_has_cap_p(any(), any()) -> boolean().
xao_prefix_has_cap_p(Prefix, Epset) ->
    Rem = case ((is_list(Prefix) andalso Prefix =/= []) andalso
        is_atom(al_car(Prefix)) andalso
        (string:lowercase(al_str(al_car(Prefix))) =:= "->") andalso
        al_pairp(al_cdr(Prefix))) of
        true -> al_cdr(al_cdr(Prefix));
        false -> Prefix
    end,
    case (is_list(Rem) andalso Rem =/= []) of
        true ->
            case xao_valid_cap_spec_with_p(al_car(Rem), Epset) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xao_cap_slot_p(al_car(Rem))
            end;
        false -> nil
    end.

%% Split optional return type, capability spec, and contract clauses from a defun's executable body, mirroring the
%% compiler's xa-split-defun-sig + xa-split-defun-contracts.
xao_split_def_parts(Rest) ->
    HasRet = ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (string:lowercase(al_str(al_car(Rest))) =:= "->") andalso
        al_pairp(al_cdr(Rest)) andalso
        al_pairp(al_cdr(al_cdr(Rest)))),
    Pre0 = case al_truthy(HasRet) of
        true -> [al_car(al_cdr(Rest)), al_car(Rest)];
        false -> nil
    end,
    Rem0 = case al_truthy(HasRet) of
        true -> al_cdr(al_cdr(Rest));
        false -> Rest
    end,
    HasCap = case (is_list(Rem0) andalso Rem0 =/= []) of
        true ->
            case al_pairp(al_cdr(Rem0)) of true -> xao_cap_slot_p(al_car(Rem0)); false -> nil end;
        false -> nil
    end,
    Pre1 = case al_truthy(HasCap) of
        true -> al_cons(al_car(Rem0), Pre0);
        false -> Pre0
    end,
    Rem1 = case al_truthy(HasCap) of
        true -> al_cdr(Rem0);
        false -> Rem0
    end,
    xao_split_contracts_loop(Rem1, Pre1).

%% Split optional return type, capability/effect spec, and contract clauses from a defun's body under `epset`.
xao_split_def_parts_with(Rest, _Epset) ->
    xao_split_def_parts(Rest).

%% Def-tail item some compiler pass may read as header syntax: `->`, a capability slot, or a contract form. The module
%% rewriter (xa-mod-rw-contracts-body) peels a leading contract even when no body form follows it.
% -spec xao_hdr_like_p(any()) -> boolean().
xao_hdr_like_p(X) ->
    case (is_atom(X) andalso (al_str(X) =:= "->")) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xao_cap_slot_p(X) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (is_list(X) andalso X =/= []) of
                        true ->
                            case is_atom(al_car(X)) of
                                true ->
                                    begin
                                        Hn = string:lowercase(al_str(al_car(X))),
                                        ((Hn =:= "requires") orelse (Hn =:= "ensures") orelse (Hn =:= "decreases"))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% Keep a rewritten def tail parsing as before: a first body form newly turned into header-like syntax gets the original
%% first form back, and if the compiler's header split still differs the whole original body is kept.
xao_def_body_keep_header(Prefix, Body, Obody) ->
    N0 = xao_proper_list_len(Prefix),
    Ob1 = case ((is_list(Obody) andalso Obody =/= []) andalso
        al_truthy(xao_hdr_like_p(al_car(Obody))) andalso
        (not al_truthy(xao_hdr_like_p(al_car(Body))))) of
        true -> al_cons(al_car(Body), al_cdr(Obody));
        false -> Obody
    end,
    {values, P1, _B1} = xao_split_def_parts(xao_append_fast(Prefix, Ob1)),
    case (xao_proper_list_len(P1) =:= N0) of
        true -> Ob1;
        false ->
            Ob2 = al_cons(al_car(Body), al_cdr(Obody)),
            {values, P2, _B2} = xao_split_def_parts(xao_append_fast(Prefix, Ob2)),
            case (xao_proper_list_len(P2) =:= N0) of
                true -> Ob2;
                false -> Body
            end
    end.

%% Validate a type annotation appearing in a lambda param or bind/mv-let binder under effect scope `epset`, rejecting ! unique types.
% -spec xao_binder_type_ok_with_p(any(), any()) -> boolean().
xao_binder_type_ok_with_p(Ty, Epset) ->
    xao_type_expr_loop_eff([al_cons(Ty, true)], nil, Epset, true).

%% Validate a type annotation appearing in a lambda param or bind/mv-let binder without effect params, rejecting ! unique types.
% -spec xao_binder_type_ok_p(any()) -> boolean().
xao_binder_type_ok_p(Ty) ->
    xao_binder_type_ok_with_p(Ty, nil).

%% Validate one bare or typed (sym T) binder for lambda or bind/mv-let under effect scope `epset` (rejecting ! unique types and `&rest`).
% -spec xao_valid_typed_binder_with_p(any(), any()) -> boolean().
xao_valid_typed_binder_with_p(B, Epset) ->
    case ((B =:= nil orelse B =:= []) orelse (is_atom(B) andalso (not al_truthy(xao_rest_kw_p(B))))) of
        true -> true;
        false -> case ((is_list(B) andalso B =/= []) andalso
            al_truthy(xao_list_len_eq(B, 2)) andalso
            (al_null(al_car(B)) orelse
                (is_atom(al_car(B)) andalso (not al_truthy(xao_rest_kw_p(al_car(B))))))) of
            true -> xao_binder_type_ok_with_p(al_car(al_cdr(B)), Epset);
            false -> nil
        end
    end.

%% Validate one bare or typed (sym T) binder for lambda or bind/mv-let without effect params (rejecting ! unique types).
% -spec xao_valid_typed_binder_p(any()) -> boolean().
xao_valid_typed_binder_p(B) ->
    xao_valid_typed_binder_with_p(B, nil).

%% Validate a proper list of mixed bare and typed (sym T) binders under effect scope `epset`.
% -spec xao_valid_typed_binders_with_p(any(), any()) -> boolean().
xao_valid_typed_binders_with_p(Bs, Epset) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> true;
        false -> case ((is_list(Bs) andalso Bs =/= []) andalso
            al_truthy(xao_valid_typed_binder_with_p(al_car(Bs), Epset))) of
            true -> xao_valid_typed_binders_with_p(al_cdr(Bs), Epset);
            false -> nil
        end
    end.

%% Validate a proper list of mixed bare and typed (sym T) binders for lambda or bind/mv-let without effect params.
% -spec xao_valid_typed_binders_p(any()) -> boolean().
xao_valid_typed_binders_p(Bs) ->
    xao_valid_typed_binders_with_p(Bs, nil).

%% Validate a trailing `&rest` parameter spec (`xs`, `(xs (list T))`, `(xs list)`, aliased list types, or refined in def), rejecting `t`, `&rest`, non-list, or `!unique` types.
% -spec xao_valid_rest_param_with_p(any(), boolean(), any(), any()) -> boolean().
xao_valid_rest_param_with_p(P, AllowRef, Tpset, Epset) ->
    case (al_truthy(xao_non_nil_sym_p(P)) andalso
        (not (P =:= true)) andalso
        (not al_truthy(xao_rest_kw_p(P)))) of
        true -> true;
        false -> case ((is_list(P) andalso P =/= []) andalso
            al_truthy(xao_proper_list_p(P)) andalso
            al_truthy(xao_non_nil_sym_p(al_car(P))) andalso
            (not (al_car(P) =:= true)) andalso
            (not al_truthy(xao_rest_kw_p(al_car(P))))) of
            true -> N = xao_proper_list_len(P),
            case ((N =:= 2) orelse (al_truthy(AllowRef) andalso (N =:= 3))) of
                true ->
                    case al_truthy(xao_expand_alias_for_list_p(al_car(al_cdr(P)), xao_tctx_aliases(Epset))) of
                        true ->
                            xao_type_expr_loop_eff([al_cons(al_car(al_cdr(P)), true)], Tpset, Epset, true);
                        false -> nil
                    end;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Validate one fixed def/defun parameter spec (bare, typed `(sym T)`, or refined `(sym T pred)`) under type/effect scopes.
% -spec xao_valid_def_param_with_p(any(), any(), any()) -> boolean().
xao_valid_def_param_with_p(P, Tpset, Epset) ->
    case ((P =:= nil orelse P =:= []) orelse (is_atom(P) andalso (not al_truthy(xao_rest_kw_p(P))))) of
        true -> true;
        false -> case ((is_list(P) andalso P =/= []) andalso
            al_truthy(xao_proper_list_p(P)) andalso
            (al_null(al_car(P)) orelse
                (is_atom(al_car(P)) andalso (not al_truthy(xao_rest_kw_p(al_car(P))))))) of
            true -> N = xao_proper_list_len(P),
            case ((N =:= 2) orelse (N =:= 3)) of
                true ->
                    case (not al_truthy(xao_inline_refine_type_p(al_car(al_cdr(P)), Tpset, Epset))) of
                        true ->
                            xao_type_expr_p_with_eff(al_car(al_cdr(P)), Tpset, Epset, true);
                        false -> nil
                    end;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Check whether a parameter name duplicates a prior non-`_` parameter (case-insensitively) and extend `seen`.
% -spec xao_param_seen_add(any(), xao_str_set()) -> {boolean(), xao_str_set()}.
xao_param_seen_add(P, Seen) ->
    Ps = xao_param_sym(P),
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(nil, Seen);
        false ->
            Low = string:lowercase(al_str(Ps)),
            case (Low =:= "_") of
                true -> al_cons(true, Seen);
                false -> case maps:is_key(Low, Seen) of
                    true -> al_cons(nil, Seen);
                    false -> al_cons(true, al_put(Seen, Low, true))
                end
            end
    end.

%% Tail-recursive parser for fixed parameters plus an optional trailing `&rest <param>` entry, rejecting duplicate parameter names.
% -spec xao_parse_params_loop(any(), boolean(), boolean(), any(), any(), xao_str_set(), any()) -> any().
xao_parse_params_loop(Rem, AllowRef, AllowUniq, Tpset, Epset, Seen, Acc) ->
    case (Rem =:= nil orelse Rem =:= []) of
        true -> {values, true, lists:reverse(Acc), nil};
        false -> case (not (is_list(Rem) andalso Rem =/= [])) of
            true -> {values, nil, nil, nil};
            false -> P = al_car(Rem),
            case al_truthy(xao_rest_kw_p(P)) of
                true ->
                    case (al_pairp(al_cdr(Rem)) andalso
                        al_null(al_cdr(al_cdr(Rem))) andalso
                        al_truthy(xao_valid_rest_param_with_p(al_car(al_cdr(Rem)), AllowRef, Tpset, Epset)) andalso
                        al_truthy(al_car(xao_param_seen_add(al_car(al_cdr(Rem)), Seen)))) of
                        true -> {values, true, lists:reverse(Acc), al_car(al_cdr(Rem))};
                        false -> {values, nil, nil, nil}
                    end;
                false ->
                    Ok = case al_truthy(AllowUniq) of
                        true -> xao_valid_def_param_with_p(P, Tpset, Epset);
                        false -> xao_valid_typed_binder_with_p(P, Epset)
                    end,
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, nil, nil};
                        false ->
                            Sr = xao_param_seen_add(P, Seen),
                            case al_null(al_car(Sr)) of
                                true -> {values, nil, nil, nil};
                                false -> xao_parse_params_loop(al_cdr(Rem), AllowRef, AllowUniq, Tpset, Epset, al_cdr(Sr), al_cons(P, Acc))
                            end
                    end
            end
        end
    end.

%% Parse and validate a function or lambda parameter list into `(values ok-p fixed-params rest-param)`, accepting trailing `&rest (xs (list T))`.
% -spec xao_parse_params_with(any(), boolean(), boolean(), any(), any()) -> any().
xao_parse_params_with(Params, AllowRef, AllowUniq, Tpset, Epset) ->
    case (not al_truthy(xao_proper_list_p(Params))) of
        true -> {values, nil, nil, nil};
        false -> xao_parse_params_loop(Params, AllowRef, AllowUniq, Tpset, Epset, #{}, nil)
    end.

%% Parse and validate a parameter list with def-style options (refinements and top-level `!unique` allowed, trailing `&rest (xs (list T))` supported).
xao_parse_params(Params) ->
    xao_parse_params_with(Params, true, true, nil, nil).

%% Validate a lambda parameter list under effect scope `epset`, accepting typed binders and optional trailing `&rest (xs (list T))`.
% -spec xao_valid_lambda_params_with_p(any(), any()) -> boolean().
xao_valid_lambda_params_with_p(Params, Epset) ->
    {values, Ok, _Fps, _Rp} = xao_parse_params_with(Params, nil, nil, nil, Epset),
    Ok.

%% Split a lambda form into (values valid-p params ret-prefix body) under effect scope `epset`, validating typed/rest params and optional -> RetType.
xao_split_lambda_parts_with(Expr, Epset) ->
    case (not ((is_list(Expr) andalso Expr =/= []) andalso
        al_truthy(xao_proper_list_p(Expr)) andalso
        (xao_proper_list_len(Expr) >= 3) andalso
        al_truthy(xao_proper_list_p(al_car(al_cdr(Expr)))) andalso
        al_truthy(xao_valid_lambda_params_with_p(al_car(al_cdr(Expr)), Epset)))) of
        true -> {values, nil, nil, nil, nil};
        false ->
            Params = al_car(al_cdr(Expr)),
            Rest = al_cdr(al_cdr(Expr)),
            case ((is_list(Rest) andalso Rest =/= []) andalso
                is_atom(al_car(Rest)) andalso
                (string:lowercase(al_str(al_car(Rest))) =:= "->")) of
                true ->
                    case (al_pairp(al_cdr(Rest)) andalso
                        al_pairp(al_cdr(al_cdr(Rest))) andalso
                        al_truthy(xao_binder_type_ok_with_p(al_car(al_cdr(Rest)), Epset))) of
                        true -> {values, true, Params, [al_car(Rest), al_car(al_cdr(Rest))], al_cdr(al_cdr(Rest))};
                        false -> {values, nil, nil, nil, nil}
                    end;
                false -> {values, true, Params, nil, Rest}
            end
    end.

%% Split a lambda form into (values valid-p params ret-prefix body) without enclosing effect params.
xao_split_lambda_parts(Expr) ->
    xao_split_lambda_parts_with(Expr, nil).

%% Return true if a lambda form has valid (non-unique) typed/bare params and optional -> RetType under `epset`.
% -spec xao_valid_lambda_form_with_p(any(), any()) -> boolean().
xao_valid_lambda_form_with_p(Expr, Epset) ->
    {values, Ok, _Ps, _Rp, _Body} = xao_split_lambda_parts_with(Expr, Epset),
    Ok.

%% Return true if a lambda form has valid (non-unique) typed/bare params and a valid optional -> RetType before a non-empty body.
% -spec xao_valid_lambda_form_p(any()) -> boolean().
xao_valid_lambda_form_p(Expr) ->
    xao_valid_lambda_form_with_p(Expr, nil).

%% Push let/par-let binding RHS expressions with their enclosing shadow map onto the purity worklist.
xao_push_bind_vals_sh(Binds, Sh, Stk) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> Stk;
        false ->
            B = al_car(Binds),
            case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> xao_push_bind_vals_sh(al_cdr(Binds), Sh, al_cons(al_cons(al_car(al_cdr(B)), Sh), Stk));
                false -> xao_push_bind_vals_sh(al_cdr(Binds), Sh, Stk)
            end
    end.

%% Add all variable names bound by a let/par-let binding list to the shadow map.
xao_extend_bind_shadow(Binds, Sh) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> Sh;
        false ->
            Vs = xao_bind_var_sym(al_car(Binds)),
            case (Vs =:= nil orelse Vs =:= []) of
                true -> xao_extend_bind_shadow(al_cdr(Binds), Sh);
                false -> xao_extend_bind_shadow(al_cdr(Binds), al_put(Sh, Vs, true))
            end
    end.

%% Push let* binding RHSes and body onto the purity worklist while incrementally updating shadowing.
xao_push_letstar_sh(Binds, Sh, Body, Stk) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> xao_push_exprs_sh(Body, Sh, Stk);
        false ->
            B = al_car(Binds),
            Vs = xao_bind_var_sym(B),
            Stk1 = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_cons(al_cons(al_car(al_cdr(B)), Sh), Stk);
                false -> Stk
            end,
            Sh1 = case (Vs =:= nil orelse Vs =:= []) of
                true -> Sh;
                false -> al_put(Sh, Vs, true)
            end,
            xao_push_letstar_sh(al_cdr(Binds), Sh1, Body, Stk1)
    end.

%% Push a list of expressions paired with a shared shadow map onto the purity worklist.
% -spec xao_push_exprs_sh(list(A), B, list({A, B})) -> list({A, B}).
xao_push_exprs_sh(Exprs, Sh, Stk) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> Stk;
        false -> xao_push_exprs_sh(al_cdr(Exprs), Sh, al_cons(al_cons(al_car(Exprs), Sh), Stk))
    end.

%% Push all subexpressions of cond clauses onto the purity worklist.
xao_push_cond_clauses_sh(Clauses, Sh, Stk) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Clauses),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xao_proper_list_p(Cl))) of
                true -> xao_push_cond_clauses_sh(al_cdr(Clauses), Sh, xao_push_exprs_sh(Cl, Sh, Stk));
                false -> xao_push_cond_clauses_sh(al_cdr(Clauses), Sh, Stk)
            end
    end.

%% Push case branch body expressions (skipping literal match keys) onto the purity worklist.
xao_push_case_clauses_sh(Clauses, Sh, Stk) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Clauses),
            case ((is_list(Cl) andalso Cl =/= []) andalso
                al_truthy(xao_proper_list_p(Cl)) andalso
                al_pairp(al_cdr(Cl))) of
                true -> xao_push_case_clauses_sh(al_cdr(Clauses), Sh, xao_push_exprs_sh(al_cdr(Cl), Sh, Stk));
                false -> xao_push_case_clauses_sh(al_cdr(Clauses), Sh, Stk)
            end
    end.

%% Return true if an expression is a non-zero integer literal (making / and mod safe from division by zero).
xao_nonzero_int_lit_p(X) ->
    (is_number(X) andalso (not is_float(X)) andalso (not (X == 0))).

%% Validate one let/let*/par-let binding pair `(var rhs)` or `((var T) rhs)` under type/effect scopes (allowing top-level `!unique`, rejecting `&rest` and invalid types).
% -spec xao_valid_let_bind_with_p(any(), any(), any()) -> boolean().
xao_valid_let_bind_with_p(B, Tpset, Epset) ->
    case (not ((is_list(B) andalso B =/= []) andalso al_truthy(xao_list_len_eq(B, 2)))) of
        true -> nil;
        false ->
            Lhs = al_car(B),
            case ((Lhs =:= nil orelse Lhs =:= []) orelse
                (is_atom(Lhs) andalso (not al_truthy(xao_rest_kw_p(Lhs))))) of
                true -> true;
                false -> case ((is_list(Lhs) andalso Lhs =/= []) andalso
                    al_truthy(xao_list_len_eq(Lhs, 2)) andalso
                    (al_null(al_car(Lhs)) orelse
                        (is_atom(al_car(Lhs)) andalso (not al_truthy(xao_rest_kw_p(al_car(Lhs))))))) of
                    true -> xao_type_expr_p_with_eff(al_car(al_cdr(Lhs)), Tpset, Epset, true);
                    false -> nil
                end
            end
    end.

%% Verify that a let/let*/par-let binding list has valid binder shapes and valid type annotations under `tpset`/`epset`.
% -spec xao_valid_let_binds_with_p(any(), any(), any()) -> boolean().
xao_valid_let_binds_with_p(Binds, Tpset, Epset) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> true;
        false -> case (not (is_list(Binds) andalso Binds =/= [])) of
            true -> nil;
            false -> case al_truthy(xao_valid_let_bind_with_p(al_car(Binds), Tpset, Epset)) of
                true -> xao_valid_let_binds_with_p(al_cdr(Binds), Tpset, Epset);
                false -> nil
            end
        end
    end.

%% Verify that a let/let* binding list consists solely of well-formed 2-element (var rhs) or ((var T) rhs) entries.
% -spec xao_valid_let_binds_p(any()) -> boolean().
xao_valid_let_binds_p(Binds) ->
    xao_valid_let_binds_with_p(Binds, nil, nil).

%% Verify that every cond clause is a non-empty proper list.
xao_valid_cond_clauses_p(Clauses) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> true;
        false -> case (not (is_list(Clauses) andalso Clauses =/= [])) of
            true -> nil;
            false -> Cl = al_car(Clauses),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xao_proper_list_p(Cl))) of
                true -> xao_valid_cond_clauses_p(al_cdr(Clauses));
                false -> nil
            end
        end
    end.

%% Verify that every case clause is a proper list with at least a key and body expression.
xao_valid_case_clauses_p(Clauses) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> true;
        false -> case (not (is_list(Clauses) andalso Clauses =/= [])) of
            true -> nil;
            false -> Cl = al_car(Clauses),
            case ((is_list(Cl) andalso Cl =/= []) andalso
                al_truthy(xao_proper_list_p(Cl)) andalso
                al_pairp(al_cdr(Cl))) of
                true -> xao_valid_case_clauses_p(al_cdr(Clauses));
                false -> nil
            end
        end
    end.

%% Split a match/recv-match clause into pattern, optional :when guard, and body expressions.
xao_split_match_clause(Cl) ->
    Pat = al_car(Cl),
    Crest = al_cdr(Cl),
    case ((is_list(Crest) andalso Crest =/= []) andalso
        is_atom(al_car(Crest)) andalso
        (string:lowercase(al_str(al_car(Crest))) =:= ":when") andalso
        al_pairp(al_cdr(Crest)) andalso
        al_pairp(al_cdr(al_cdr(Crest)))) of
        true -> {values, Pat, true, al_car(al_cdr(Crest)), al_cdr(al_cdr(Crest)), al_car(Crest)};
        false -> {values, Pat, nil, nil, Crest, nil}
    end.

%% Verify that every match clause is well-formed, including any :when guard and body.
xao_valid_match_clauses_p(Clauses) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> true;
        false -> case (not (is_list(Clauses) andalso Clauses =/= [])) of
            true -> nil;
            false -> Cl = al_car(Clauses),
            case ((is_list(Cl) andalso Cl =/= []) andalso
                al_truthy(xao_proper_list_p(Cl)) andalso
                al_pairp(al_cdr(Cl))) of
                true ->
                    Crest = al_cdr(Cl),
                    case ((is_list(Crest) andalso Crest =/= []) andalso
                        is_atom(al_car(Crest)) andalso
                        (string:lowercase(al_str(al_car(Crest))) =:= ":when")) of
                        true ->
                            case (al_pairp(al_cdr(Crest)) andalso al_pairp(al_cdr(al_cdr(Crest)))) of
                                true -> xao_valid_match_clauses_p(al_cdr(Clauses));
                                false -> nil
                            end;
                        false -> xao_valid_match_clauses_p(al_cdr(Clauses))
                    end;
                false -> nil
            end
        end
    end.

%% Push match defaults (in outer scope), guards, and bodies onto the purity worklist with pattern-bound variables shadowed.
xao_push_match_clauses_sh(Clauses, Sh, Stk) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Clauses),
            {values, Pat, HasG, Guard, Body, _Wkw} = xao_split_match_clause(Cl),
            Pvars = xao_collect_match_pat_vars(Pat, nil),
            Csh = xao_shadow_add_syms(Pvars, Sh),
            Stk0 = xao_t18_push_pat_dflts_sh(Pat, Sh, Stk),
            Stk1 = xao_push_exprs_sh(Body, Csh, Stk0),
            Stk2 = case al_truthy(HasG) of
                true -> al_cons(al_cons(Guard, Csh), Stk1);
                false -> Stk1
            end,
            xao_push_match_clauses_sh(al_cdr(Clauses), Sh, Stk2)
    end.

%% Iterative shadow-, impurity-, and type-context-aware classifier certifying expressions are non-effectful (totality is checked separately by xao-total-expr-ctx-p).
xao_pure_expr_loop_ctx(Stk, ImpureFns, Tctx) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            Item = al_car(Stk),
            Expr = al_car(Item),
            Sh = al_cdr(Item),
            Rem = al_cdr(Stk),
            case (not (is_list(Expr) andalso Expr =/= [])) of
                true -> xao_pure_expr_loop_ctx(Rem, ImpureFns, Tctx);
                false ->
                    Hd = al_car(Expr),
                    case (not is_atom(Hd)) of
                        true -> nil;
                        false -> case (Hd =:= quote) of
                            true -> xao_pure_expr_loop_ctx(Rem, ImpureFns, Tctx);
                            false -> case (Hd =:= lambda) of
                                true -> case al_truthy(xao_valid_lambda_form_with_p(Expr, Tctx)) of
                                    true -> xao_pure_expr_loop_ctx(Rem, ImpureFns, Tctx);
                                    false -> nil
                                end;
                                false -> case ((Hd =:= 'recv-match') orelse
                                    (Hd =:= module) orelse
                                    (Hd =:= import) orelse
                                    (Hd =:= future) orelse
                                    (Hd =:= '->>')) of
                                    true -> nil;
                                    false -> case (((Hd =:= 'let') orelse (Hd =:= 'par-let')) andalso al_pairp(al_cdr(Expr))) of
                                        true -> Binds = al_car(al_cdr(Expr)),
                                        Body = al_cdr(al_cdr(Expr)),
                                        case (al_truthy(xao_proper_list_p(Binds)) andalso
                                            al_truthy(xao_proper_list_p(Body)) andalso
                                            al_truthy(xao_valid_let_binds_with_p(Binds, nil, Tctx))) of
                                            true ->
                                                Bsh = xao_extend_bind_shadow(Binds, Sh),
                                                Stk1 = xao_push_exprs_sh(Body, Bsh, Rem),
                                                Stk2 = xao_push_bind_vals_sh(Binds, Sh, Stk1),
                                                xao_pure_expr_loop_ctx(Stk2, ImpureFns, Tctx);
                                            false -> nil
                                        end;
                                        false -> case ((Hd =:= 'let*') andalso al_pairp(al_cdr(Expr))) of
                                            true -> Binds_1 = al_car(al_cdr(Expr)),
                                            Body_1 = al_cdr(al_cdr(Expr)),
                                            case (al_truthy(xao_proper_list_p(Binds_1)) andalso
                                                al_truthy(xao_proper_list_p(Body_1)) andalso
                                                al_truthy(xao_valid_let_binds_with_p(Binds_1, nil, Tctx))) of
                                                true -> xao_pure_expr_loop_ctx(xao_push_letstar_sh(Binds_1, Sh, Body_1, Rem), ImpureFns, Tctx);
                                                false -> nil
                                            end;
                                            false -> case (((Hd =:= 'mv-let') orelse (Hd =:= bind)) andalso
                                                al_pairp(al_cdr(Expr)) andalso
                                                al_pairp(al_cdr(al_cdr(Expr)))) of
                                                true -> Vars = al_car(al_cdr(Expr)),
                                                Rhs = al_nth(2, Expr),
                                                Body_2 = al_cdr(al_cdr(al_cdr(Expr))),
                                                case (al_truthy(xao_proper_list_p(Vars)) andalso
                                                    al_truthy(xao_proper_list_p(Body_2)) andalso
                                                    (is_list(Body_2) andalso Body_2 =/= []) andalso
                                                    al_truthy(xao_valid_typed_binders_with_p(Vars, Tctx))) of
                                                    true ->
                                                        Bsh_1 = xao_shadow_add_params(Vars, Sh),
                                                        Stk1_1 = xao_push_exprs_sh(Body_2, Bsh_1, Rem),
                                                        xao_pure_expr_loop_ctx(al_cons(al_cons(Rhs, Sh), Stk1_1), ImpureFns, Tctx);
                                                    false -> nil
                                                end;
                                                false -> case (Hd =:= 'cond') of
                                                    true -> case (al_truthy(xao_proper_list_p(al_cdr(Expr))) andalso
                                                        al_truthy(xao_valid_cond_clauses_p(al_cdr(Expr)))) of
                                                        true -> xao_pure_expr_loop_ctx(xao_push_cond_clauses_sh(al_cdr(Expr), Sh, Rem), ImpureFns, Tctx);
                                                        false -> nil
                                                    end;
                                                    false -> case ((Hd =:= 'case') andalso al_pairp(al_cdr(Expr))) of
                                                        true -> case (al_truthy(xao_proper_list_p(al_cdr(al_cdr(Expr)))) andalso
                                                            al_truthy(xao_valid_case_clauses_p(al_cdr(al_cdr(Expr))))) of
                                                            true ->
                                                                Scrut = al_car(al_cdr(Expr)),
                                                                Stk1_2 = xao_push_case_clauses_sh(al_cdr(al_cdr(Expr)), Sh, Rem),
                                                                xao_pure_expr_loop_ctx(al_cons(al_cons(Scrut, Sh), Stk1_2), ImpureFns, Tctx);
                                                            false -> nil
                                                        end;
                                                        false -> case ((Hd =:= match) andalso al_pairp(al_cdr(Expr))) of
                                                            true -> case (al_truthy(xao_proper_list_p(al_cdr(al_cdr(Expr)))) andalso
                                                                al_truthy(xao_valid_match_clauses_p(al_cdr(al_cdr(Expr))))) of
                                                                true ->
                                                                    Scrut_1 = al_car(al_cdr(Expr)),
                                                                    Stk1_3 = xao_push_match_clauses_sh(al_cdr(al_cdr(Expr)), Sh, Rem),
                                                                    xao_pure_expr_loop_ctx(al_cons(al_cons(Scrut_1, Sh), Stk1_3), ImpureFns, Tctx);
                                                                false -> nil
                                                            end;
                                                            false -> case ((Hd =:= 'if-some') orelse (Hd =:= 'when-some')) of
                                                                true -> R = xao_t18_push_some_sh(Expr, Sh, Rem, Tctx),
                                                                case (R =:= nil orelse R =:= []) of
                                                                    true -> nil;
                                                                    false -> xao_pure_expr_loop_ctx(al_cdr(R), ImpureFns, Tctx)
                                                                end;
                                                                false -> case ((Hd =:= 'if-match') orelse (Hd =:= 'when-match')) of
                                                                    true -> R_1 = xao_t18_push_ifmatch_sh(Expr, Sh, Rem),
                                                                    case (R_1 =:= nil orelse R_1 =:= []) of
                                                                        true -> nil;
                                                                        false -> xao_pure_expr_loop_ctx(al_cdr(R_1), ImpureFns, Tctx)
                                                                    end;
                                                                    false -> case ((Hd =:= 'if') orelse
                                                                        (Hd =:= 'and') orelse
                                                                        (Hd =:= 'or') orelse
                                                                        (Hd =:= progn) orelse
                                                                        (Hd =:= 'with-arena')) of
                                                                        true -> case al_truthy(xao_proper_list_p(al_cdr(Expr))) of
                                                                            true -> xao_pure_expr_loop_ctx(xao_push_exprs_sh(al_cdr(Expr), Sh, Rem), ImpureFns, Tctx);
                                                                            false -> nil
                                                                        end;
                                                                        false -> case (maps:is_key(Hd, Sh) orelse
                                                                            ((not (ImpureFns =:= nil orelse ImpureFns =:= [])) andalso maps:is_key(Hd, ImpureFns))) of
                                                                            true -> nil;
                                                                            false -> case (((Hd =:= '/') orelse (Hd =:= mod)) andalso
                                                                                al_truthy(xao_list_len_eq(al_cdr(Expr), 2)) andalso
                                                                                al_truthy(xao_nonzero_int_lit_p(al_nth(2, Expr)))) of
                                                                                true -> xao_pure_expr_loop_ctx(xao_push_exprs_sh(al_cdr(Expr), Sh, Rem), ImpureFns, Tctx);
                                                                                false -> case al_truthy(xao_pure_op_p(Hd)) of
                                                                                    true -> case al_truthy(xao_proper_list_p(al_cdr(Expr))) of
                                                                                        true -> xao_pure_expr_loop_ctx(xao_push_exprs_sh(al_cdr(Expr), Sh, Rem), ImpureFns, Tctx);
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
                            end
                        end
                    end
            end
    end.

%% Iterative shadow- and impurity-aware classifier certifying expressions are non-effectful without extra effect/alias context.
xao_pure_expr_loop(Stk, ImpureFns) ->
    xao_pure_expr_loop_ctx(Stk, ImpureFns, nil).

%% Check expression purity under a given lexical shadow map, impure-function set, and effect/alias context `tctx`.
xao_pure_expr_sh_ctx_p(Expr, Sh, ImpureFns, Tctx) ->
    xao_pure_expr_loop_ctx([al_cons(Expr, Sh)], ImpureFns, Tctx).

%% Check expression purity under a given lexical shadow map and interprocedural impure-function set.
xao_pure_expr_sh_p(Expr, Sh, ImpureFns) ->
    xao_pure_expr_loop_ctx([al_cons(Expr, Sh)], ImpureFns, nil).

%% Check expression purity with an empty shadow map and a given interprocedural impure-function set.
xao_pure_expr_with_p(Expr, ImpureFns) ->
    xao_pure_expr_loop_ctx([al_cons(Expr, #{})], ImpureFns, nil).

%% Check expression purity using only built-in pure operators and empty shadowing.
xao_pure_expr_p(Expr) ->
    xao_pure_expr_loop_ctx([al_cons(Expr, #{})], nil, nil).

%% Return the module qualifier prefix up to and including the last `'/'` of a type key, or `""` when unqualified.
% local
% -spec xao_key_mod_prefix(string()) -> string().
xao_key_mod_prefix(K) ->
    Idx = xao_last_slash(K, al_wrap((al_len(K) - 1))),
    case (Idx < 0) of
        true -> "";
        false -> al_sub(K, 0, al_wrap((Idx + 1)))
    end.

%% Map struct or ADT variant field specs to their declared type expressions, using `'any` for untyped fields.
% local
% -spec xao_extract_field_types(list(any()), any()) -> list(any()).
xao_extract_field_types(Fields, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Sp = al_car(Fields),
            xao_extract_field_types(
                al_cdr(Fields),
                al_cons(case ((is_list(Sp) andalso Sp =/= []) andalso
                    al_truthy(xao_list_len_eq(Sp, 2)) andalso
                    is_atom(al_car(Sp))) of
                    true -> al_car(al_cdr(Sp));
                    false -> any
                end, Acc)
            )
    end.

%% Insert one constructor record into the constructor index, marking conflicting duplicate keys `'ambiguous` so callers fail closed.
% local
% -spec xao_ctors_put(any(), string(), any()) -> any().
xao_ctors_put(Ctors, Key, Info) ->
    case (not maps:is_key(Key, Ctors)) of
        true -> al_put(Ctors, Key, Info);
        false ->
            Prev = maps:get(Key, Ctors, nil),
            case ((not (Prev =:= ambiguous)) andalso (Prev =:= Info)) of
                true -> Ctors;
                false -> al_put(Ctors, Key, ambiguous)
            end
    end.

%% Index every variant of a `(data ...)` declaration under `pfx` as `#(tname tparams field-types def-al nil)`.
% local
% -spec xao_ctors_add_variants(list(any()), string(), string(), any(), any(), any()) -> any().
xao_ctors_add_variants(Vs, Pfx, Tname, Tparams, DefAl, Ctors) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Ctors;
        false ->
            V = al_car(Vs),
            case al_truthy(xao_non_nil_sym_p(V)) of
                true -> K = (Pfx ++ string:lowercase(al_str(V))),
                xao_ctors_add_variants(
                    al_cdr(Vs),
                    Pfx,
                    Tname,
                    Tparams,
                    DefAl,
                    xao_ctors_put(Ctors, K, al_vec([Tname, Tparams, nil, DefAl, nil]))
                );
                false -> case ((is_list(V) andalso V =/= []) andalso
                    al_truthy(xao_proper_list_p(V)) andalso
                    al_truthy(xao_non_nil_sym_p(al_car(V)))) of
                    true -> K_1 = (Pfx ++ string:lowercase(al_str(al_car(V)))),
                    Ftys = xao_extract_field_types(al_cdr(V), nil),
                    xao_ctors_add_variants(
                        al_cdr(Vs),
                        Pfx,
                        Tname,
                        Tparams,
                        DefAl,
                        xao_ctors_put(Ctors, K_1, al_vec([Tname, Tparams, Ftys, DefAl, nil]))
                    );
                    false -> xao_ctors_add_variants(al_cdr(Vs), Pfx, Tname, Tparams, DefAl, Ctors)
                end
            end
    end.

%% Index one `'nominal` struct or ADT entry from `aliases` into the match constructor table.
% local
% -spec xao_ctors_add_entry(string(), any(), any(), any()) -> any().
xao_ctors_add_entry(K, Ent, Aliases, Ctors) ->
    case (not ((is_tuple(Ent) andalso element(1, Ent) =:= al_vec) andalso
        (al_len(Ent) >= 4) andalso
        (al_at(Ent, 0) =:= nominal))) of
        true -> Ctors;
        false ->
            Tparams = al_at(Ent, 1),
            Raw = al_at(Ent, 2),
            Kind = al_at(Ent, 3),
            DefAl = case ((al_len(Ent) > 4) andalso (not al_null(al_at(Ent, 4)))) of
                true -> al_at(Ent, 4);
                false -> Aliases
            end,
            case (Kind =:= newtype) of
                true -> Ctors;
                false -> case (Kind =:= struct) of
                    true -> Psets = xao_split_param_sets_loop(Tparams, #{}, #{}),
                    Fields = xao_extract_struct_fields_with_aliases(Raw, al_car(Psets), DefAl),
                    Ftys = xao_extract_field_types(Fields, nil),
                    xao_ctors_put(Ctors, K, al_vec([K, Tparams, Ftys, DefAl, true]));
                    false -> xao_ctors_add_variants(Raw, xao_key_mod_prefix(K), K, Tparams, DefAl, Ctors)
                end
            end
    end.

%% Fold over `aliases` keys to populate the ADT variant and struct constructor index for match-binder typing.
% local
% -spec xao_build_ctors_loop(list(any()), any(), any()) -> any().
xao_build_ctors_loop(Ks, Aliases, Ctors) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Ctors;
        false ->
            K = al_car(Ks),
            xao_build_ctors_loop(
                al_cdr(Ks),
                Aliases,
                case is_list(K) of
                    true -> xao_ctors_add_entry(K, maps:get(K, Aliases, nil), Aliases, Ctors);
                    false -> Ctors
                end
            )
    end.

%% Build the constructor index mapping lowercased variant/struct names (plain and module-qualified) to field-type records.
xao_build_ctors_from_aliases(Aliases) ->
    case (Aliases =:= nil orelse Aliases =:= []) of
        true -> #{};
        false -> xao_build_ctors_loop(maps:keys(Aliases), Aliases, #{})
    end.

%% Recognize the `#(tdecls aliases mod-tdecls taints [ctors])` type-declaration bundle.
% local
% -spec xao_tdecls_bundle_p(any()) -> boolean().
xao_tdecls_bundle_p(Env) ->
    ((is_tuple(Env) andalso element(1, Env) =:= al_vec) andalso
        (al_len(Env) >= 4) andalso
        (al_at(Env, 0) =:= tdecls)).

%% Unwrap the active type-declaration map from either a bare map or a type-declaration bundle.
% local
xao_env_al(Env) ->
    case al_truthy(xao_tdecls_bundle_p(Env)) of
        true -> al_at(Env, 1);
        false -> Env
    end.

%% Unwrap the module type-declaration table from a type-declaration bundle, or nil.
% local
xao_env_mt(Env) ->
    case al_truthy(xao_tdecls_bundle_p(Env)) of
        true -> al_at(Env, 2);
        false -> nil
    end.

%% Unwrap the declared `int`/`num` taint map (callee return types and struct/ADT field types) from a
%% type-declaration bundle, or an empty map when the environment carries none.
% local
xao_env_taints(Env) ->
    case al_truthy(xao_tdecls_bundle_p(Env)) of
        true -> al_at(Env, 3);
        false -> #{}
    end.

%% Unwrap the precomputed ADT/struct constructor index from a type-declaration bundle, or nil if absent.
% local
xao_env_ctors(Env) ->
    case (al_truthy(xao_tdecls_bundle_p(Env)) andalso (al_len(Env) >= 5)) of
        true -> al_at(Env, 4);
        false -> nil
    end.

%% Pack a type-declaration map, module type-declaration table, declared-taint map and constructor index into one opaque bundle.
% local
xao_pack_tdecls(Al, Mt, Taints) ->
    al_vec([tdecls, Al, Mt, Taints, xao_build_ctors_from_aliases(Al)]).

%% Inter-procedural impurity fixpoint across top-level def/defun forms with `(type ...)` alias scope `aliases`.
% -spec xao_scan_defuns_impure_pass_mod_a(list(any()), any(), xao_sym_set(), boolean(), any()) -> {boolean(), xao_sym_set()}.
xao_scan_defuns_impure_pass_mod_a(Forms, ModPfx, Imp, Chg, Aliases) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(Chg, Imp);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                (al_car(F) =:= module) andalso
                (xao_proper_list_len(F) >= 2) andalso
                is_atom(al_car(al_cdr(F)))) of
                true -> Mpfx = string:lowercase(al_str(al_car(al_cdr(F)))),
                Mar = xao_collect_and_validate_aliases_with(al_cdr(al_cdr(F)), xao_env_al(Aliases), xao_env_mt(Aliases)),
                Mal = case al_truthy(al_at(Mar, 0)) of
                    true -> xao_pack_tdecls(al_at(Mar, 1), al_at(Mar, 2), xao_env_taints(Aliases));
                    false -> Aliases
                end,
                Sub = xao_scan_defuns_impure_pass_mod_a(al_cdr(al_cdr(F)), Mpfx, Imp, Chg, Mal),
                xao_scan_defuns_impure_pass_mod_a(
                    al_cdr(Forms),
                    ModPfx,
                    al_cdr(Sub),
                    case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_car(Sub) end,
                    Aliases
                );
                false -> case ((is_list(F) andalso F =/= []) andalso
                    al_truthy(xao_defun_head_p(al_car(F))) andalso
                    (xao_proper_list_len(F) >= 4) andalso
                    al_truthy(xao_fn_hdr_valid_p(al_car(al_cdr(F))))) of
                    true -> Fhdr = al_car(al_cdr(F)),
                    Fname = xao_fn_hdr_name(Fhdr),
                    Eparams = xao_fn_hdr_eparams(Fhdr),
                    Epset = xao_eparams_set(Eparams, #{}),
                    Tpset = xao_tparams_set(xao_fn_hdr_tparams(Fhdr), #{}),
                    Tctx = xao_make_tctx_full(Epset, xao_env_al(Aliases), Tpset),
                    Qsym = case (ModPfx =:= nil orelse ModPfx =:= []) of
                        true -> Fname;
                        false -> al_sym((ModPfx ++ "/" ++ string:lowercase(al_str(Fname))))
                    end,
                    Params = al_nth(2, F),
                    case (maps:is_key(Fname, Imp) andalso maps:is_key(Qsym, Imp)) of
                        true -> xao_scan_defuns_impure_pass_mod_a(al_cdr(Forms), ModPfx, Imp, Chg, Aliases);
                        false ->
                            {values, Pre, Body} = xao_split_def_parts_with(al_cdr(al_cdr(al_cdr(F))), Epset),
                            Pok = begin
                                {values, Ok, _Fps, _Rp} = xao_parse_params_with(Params, true, true, Tpset, Tctx),
                                Ok
                            end,
                            Sh = case al_truthy(Pok) of
                                true -> xao_shadow_add_params(Params, #{});
                                false -> #{}
                            end,
                            HasEff = case (not (Eparams =:= nil orelse Eparams =:= [])) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xao_prefix_has_cap_p(Pre, Epset)
                            end,
                            case (al_truthy(Pok) andalso
                                (HasEff =:= nil orelse HasEff =:= []) andalso
                                al_truthy(xao_pure_expr_loop_ctx(xao_push_exprs_sh(Body, Sh, nil), Imp, Tctx))) of
                                true -> xao_scan_defuns_impure_pass_mod_a(al_cdr(Forms), ModPfx, Imp, Chg, Aliases);
                                false ->
                                    xao_scan_defuns_impure_pass_mod_a(
                                        al_cdr(Forms),
                                        ModPfx,
                                        al_put(al_put(Imp, Fname, true), Qsym, true),
                                        true,
                                        Aliases
                                    )
                            end
                    end;
                    false -> xao_scan_defuns_impure_pass_mod_a(al_cdr(Forms), ModPfx, Imp, Chg, Aliases)
                end
            end
    end.

%% Inter-procedural impurity fixpoint across top-level def/defun forms without pre-collected aliases.
% -spec xao_scan_defuns_impure_pass_mod(list(any()), any(), xao_sym_set(), boolean()) -> {boolean(), xao_sym_set()}.
xao_scan_defuns_impure_pass_mod(Forms, ModPfx, Imp, Chg) ->
    xao_scan_defuns_impure_pass_mod_a(Forms, ModPfx, Imp, Chg, nil).

%% Run one top-level pass marking functions with impure bodies in the interprocedural impurity map.
% -spec xao_scan_defuns_impure_pass_a(list(any()), xao_sym_set(), boolean(), any()) -> {boolean(), xao_sym_set()}.
xao_scan_defuns_impure_pass_a(Forms, Imp, Chg, Aliases) ->
    xao_scan_defuns_impure_pass_mod_a(Forms, nil, Imp, Chg, Aliases).

%% Run one top-level pass marking functions with impure bodies without alias context.
% -spec xao_scan_defuns_impure_pass(list(any()), xao_sym_set(), boolean()) -> {boolean(), xao_sym_set()}.
xao_scan_defuns_impure_pass(Forms, Imp, Chg) ->
    xao_scan_defuns_impure_pass_mod_a(Forms, nil, Imp, Chg, nil).

%% Iterate the interprocedural impurity scan until fixed point or pass cap with alias context `aliases`.
% -spec xao_find_impure_defuns_loop_a(list(any()), xao_sym_set(), integer(), any()) -> xao_sym_set().
xao_find_impure_defuns_loop_a(Forms, Imp, Lim, Aliases) ->
    case (Lim =< 0) of
        true -> Imp;
        false ->
            Res = xao_scan_defuns_impure_pass_a(Forms, Imp, nil, Aliases),
            case al_null(al_car(Res)) of
                true -> al_cdr(Res);
                false -> xao_find_impure_defuns_loop_a(Forms, al_cdr(Res), al_wrap((Lim - 1)), Aliases)
            end
    end.

%% Compute the set of top-level and module-qualified functions that may have side effects under `aliases`.
% -spec xao_find_impure_defuns_with(list(any()), any()) -> xao_sym_set().
xao_find_impure_defuns_with(Forms, Aliases) ->
    xao_find_impure_defuns_loop_a(Forms, #{}, 16, Aliases).

%% Compute the set of top-level and module-qualified functions that may have side effects (auto-collecting top-level aliases).
% -spec xao_find_impure_defuns(list(any())) -> xao_sym_set().
xao_find_impure_defuns(Forms) ->
    Ar = xao_collect_and_validate_aliases(Forms, #{}),
    xao_find_impure_defuns_loop_a(
        Forms,
        #{},
        16,
        case al_truthy(al_car(Ar)) of
            true -> al_cdr(Ar);
            false -> nil
        end
    ).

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

