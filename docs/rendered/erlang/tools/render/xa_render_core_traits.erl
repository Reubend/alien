% [Alien pure view (erlang) | 162 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xar_ty_is_unique_p/1, xar_tparam_elt_name/1, xar_sym_raw_strs/2, xar_tparam_elt_constraints/1, xar_tparam_strs/2, xar_split_type_hdr/1, xar_all_syms_p/1, xar_tparam_constrained_p/1, xar_fn_hdr_p/1, xar_hdr_constraints_loop/2, xar_hdr_constraints/1, xar_tparam_bounds/3, xar_any_bounds_p/1, xar_split_fn_hdr/1, xar_stbl_with_tpset/2, xar_str_in_list_p/2, xar_bounds_add_traits/5, xar_stbl_bounds_map/6, xar_stbl_with_bounds_in/5, xar_stbl_with_bounds/4, xar_cur_bound_tvs_in/3, xar_cur_bound_tvs/2, xar_cur_bound_tv_in/3, xar_cur_bound_tv/2, xar_stbl_put_param_tys_loop/2, xar_stbl_with_param_tys/2, xar_ty_is_fn_p/1, xar_ty_sized_len/1, xar_list_last/1, xar_infer_arg_ty/2, xar_fpx_helper/3, xar_fpx_builtin_p/1, xar_stbl_let_tys_loop/3, xar_stbl_letstar_tys_loop/2, xar_stbl_let_tys/4, xar_stbl_lambda_tys/3, xar_stbl_mvlet_tys_loop/4, xar_stbl_mvlet_tys/4, xar_stbl_pat_tys_fields/5, xar_stbl_pat_tys_or/5, xar_stbl_pat_tys_loop/5, xar_stbl_clear_match_scrut/1, xar_stbl_pat_tys/4, xar_trait_dispatch_idxs_loop/4, xar_trait_dispatch_idxs/2, xar_ty_match_bound_tv/3, xar_rust_pick_tv_from_idxs/6, xar_rust_pick_tv_from_args/4, xar_rust_arg_is_concrete_p/3, xar_rust_any_idx_concrete_p/5, xar_rust_call_bound_tv_in/4, xar_rust_call_bound_tv/3, xar_rust_clone_bound_args_typed/4, xar_rust_coerce_trait_str_args/4, xar_stbl_with_evset/2, xar_stbl_with_hdr_params/3, xar_cur_evset/1, xar_eff_tpset/2, xar_stbl_rust_dyn/2, xar_tparam_fresh/3, xar_disambig_tparams_loop/6, xar_eff_var_str_p/1, xar_partition_tparams_loop/3, xar_partition_tparams/1, xar_value_tparams/1, xar_trait_form_p/1, xar_trait_hdr/1, xar_trait_default_def_p/1, xar_trait_bodyless_def_p/1, xar_t11_marker_p/1, xar_default_as_decl/1, xar_trait_methods/1, xar_trait_defaults/1, xar_trait_default_lows/1, xar_trait_supers/1, xar_trait_super_raws/1, xar_trait_super_closure/2, xar_strip_rest_marker/2, xar_trait_method_parts/1, xar_impl_form_p/1, xar_impl_cons_shape_p/1, xar_impl_param_p/1, xar_impl_cons/1, xar_impl_hdr/1, xar_impl_members/1, xar_ty_expr_label_in/3, xar_ty_expr_label/1, xar_label_ident_loop/4, xar_label_ident/1, xar_key_mod/1, xar_key_base/1, xar_slash_to_dash_loop/4, xar_slash_to_dash/1, xar_impl_base_raw_in/3, xar_impl_base_raw/2, xar_impl_member_rename/3, xar_impl_member_generic/2, xar_impl_member_name/1, xar_impl_renamed_members_in/3, xar_impl_renamed_members/1, xar_param_syms/2, xar_make_forwarder_def_in/3, xar_make_forwarder_def/2, xar_trait_fwd_defs_loop/5, xar_trait_forwarder_defs/2, xar_trait_disp_defs_loop/5, xar_trait_dispatch_defs/2, xar_impl_expansion_parts_in/4, xar_impl_expansion_defs/2, xar_expand_impl_forms_ctx/4, xar_expand_impl_forms_in/4, xar_expand_impl_forms/2, xar_subst_tyvar/3, xar_name_norm/1, xar_user_norms/1, xar_fresh_name/2, xar_trait_default_fn_sym/2, xar_trait_default_ref/2, xar_default_parts/1, xar_trait_self_bound/3, xar_trait_default_fn_def/3, xar_default_mono_p/2, xar_trait_default_stub/4, xar_impl_mono_stub_lows/1, xar_impl_default_stub_lows/1, xar_impl_member_stub_p/2, xar_synth_def_p/2, xar_trait_synth_names/1, xar_t11_desugar/2, xar_num_kind_of_type/1]).

%% Return true when a type symbol or parameterized unique container carries Alien's leading `!` linear/unique ownership sigil.
xar_ty_is_unique_p(Ty) ->
    case is_atom(Ty) of
        true -> S = al_str(Ty),
        ((al_len(S) > 1) andalso (al_at(S, 0) =:= 33));
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty))) of
            true -> {values, Isb, Hn} = xar_strip_bang(string:lowercase(al_str(al_car(Ty)))),
            case al_truthy(Isb) of
                true ->
                    case xar_str_eq2(Hn, "vec", "map") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (Hn =:= "record")
                    end;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Lowercased parameter name of one generic header element: a bare type parameter, or the head of a
%% Wave-T9C constrained group `(a Ord Show)`.
% -spec xar_tparam_elt_name(any()) -> string().
xar_tparam_elt_name(X) ->
    case ((is_list(X) andalso X =/= []) andalso is_atom(al_car(X))) of
        true -> string:lowercase(al_str(al_car(X)));
        false -> string:lowercase(al_str(X))
    end.

%% Collect the raw (case-preserving) names of a proper symbol list, used for Wave-T9C constraint
%% names so targets can render `A: Ord` with the declaration's own spelling.
% -spec xar_sym_raw_strs(any(), xar_strlist()) -> xar_strlist().
xar_sym_raw_strs(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xar_sym_raw_strs(al_cdr(Xs), al_cons(al_str(al_car(Xs)), Acc));
            false -> lists:reverse(Acc)
        end
    end.

%% Constraint names declared on one generic header element, in source order, empty for an
%% unconstrained parameter.
% -spec xar_tparam_elt_constraints(any()) -> xar_strlist().
xar_tparam_elt_constraints(X) ->
    case ((is_list(X) andalso X =/= []) andalso
        al_truthy(xar_proper_list_p(X)) andalso
        is_atom(al_car(X))) of
        true -> xar_sym_raw_strs(al_cdr(X), nil);
        false -> nil
    end.

%% Extract lowercased generic type parameter names from a parameterized type header, accepting the
%% Wave-T9C constrained form `(a Ord)` beside a bare `a`.
xar_tparam_strs(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xar_tparam_strs(al_cdr(Xs), al_cons(xar_tparam_elt_name(al_car(Xs)), Acc));
            false -> lists:reverse(Acc)
        end
    end.

%% Split a `struct`/`data`/`type` header (plain symbol or `(Name T1 T2)`) into `(values sym raw-name
%% tparams)`.
xar_split_type_hdr(Hdr) ->
    case ((is_list(Hdr) andalso Hdr =/= []) andalso is_atom(al_car(Hdr))) of
        true -> {values, al_car(Hdr), al_str(al_car(Hdr)), xar_tparam_strs(al_cdr(Hdr), nil)};
        false ->
            {values, Hdr, case is_atom(Hdr) of
    true -> al_str(Hdr);
    false -> ""
end, nil}
    end.

%% Return true when every element of a proper list is a symbol (validating generic type parameter lists).
% -spec xar_all_syms_p(any()) -> boolean().
xar_all_syms_p(Xs) ->
    case al_truthy(xar_proper_list_p(Xs)) of
        true ->
            xar_all_p(Xs, fun(X) -> is_atom(X) end);
        false -> nil
    end.

%% Recognize a Wave-T9C constrained generic header element `(a Ord Show)`: a type-parameter symbol
%% followed by at least one trait-constraint name.
% -spec xar_tparam_constrained_p(any()) -> boolean().
xar_tparam_constrained_p(X) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case al_truthy(xar_proper_list_p(X)) of
                true ->
                    case is_atom(al_car(X)) of
                        true ->
                            case (not al_null(al_car(X))) of
                                true ->
                                    case (not (al_car(X) =:= true)) of
                                        true ->
                                            case al_pairp(al_cdr(X)) of true -> xar_all_syms_p(al_cdr(X)); false -> nil end;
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

%% Check whether a `def`/`def-`/`defun`/`defun-local` header is a symbol or a proper `(name tp1 ...)`
%% list whose parameters are bare symbols or Wave-T9C constrained groups.
xar_fn_hdr_p(Hdr) ->
    case is_atom(Hdr) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(Hdr) andalso Hdr =/= []) of
                true ->
                    case al_truthy(xar_proper_list_p(Hdr)) of
                        true ->
                            case is_atom(al_car(Hdr)) of
                                true ->
                                    case (not al_null(al_car(Hdr))) of
                                        true ->
                                            case (not (al_car(Hdr) =:= true)) of
                                                true ->
                                                    xar_t15_fn_hdr_tail_p(al_cdr(Hdr));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Build the `lowercased parameter -> constraint names` map of a generic header tail, the single
%% source every target renderer reads Wave-T9C bounds from.
xar_hdr_constraints_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> Cs = xar_tparam_elt_constraints(al_car(Xs)),
            xar_hdr_constraints_loop(
                al_cdr(Xs),
                case (Cs =:= nil orelse Cs =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, xar_tparam_elt_name(al_car(Xs)), Cs)
                end
            );
            false -> Acc
        end
    end.

%% Constraint map of a `def` header (empty when the declaration constrains nothing).
xar_hdr_constraints(Hdr) ->
    case ((is_list(Hdr) andalso Hdr =/= []) andalso is_atom(al_car(Hdr))) of
        true -> xar_hdr_constraints_loop(xar_t15_header_params(Hdr), #{});
        false -> #{}
    end.

%% Constraint-name lists aligned with a declaration's value type parameters, so bound rendering
%% walks parameters and bounds in lockstep.
xar_tparam_bounds(Tps, Cmap, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> lists:reverse(Acc);
        false -> xar_tparam_bounds(al_cdr(Tps), Cmap, al_cons(al_map_get_or(Cmap, al_car(Tps), nil), Acc))
    end.

%% True when at least one of a declaration's type parameters carries a Wave-T9C constraint.
% -spec xar_any_bounds_p(any()) -> boolean().
xar_any_bounds_p(Bounds) ->
    case (Bounds =:= nil orelse Bounds =:= []) of
        true -> nil;
        false -> case (not al_null(al_car(Bounds))) of
            true -> true;
            false -> xar_any_bounds_p(al_cdr(Bounds))
        end
    end.

%% Split a function header (symbol or `(name tp1 ...)`) into `(values fn-sym raw-name tparams)`.
xar_split_fn_hdr(Hdr) ->
    case ((is_list(Hdr) andalso Hdr =/= []) andalso is_atom(al_car(Hdr))) of
        true -> {values, al_car(Hdr), al_str(al_car(Hdr)), xar_tparam_strs(xar_t15_header_params(Hdr), nil)};
        false ->
            {values, Hdr, case is_atom(Hdr) of
    true -> al_str(Hdr);
    false -> ""
end, nil}
    end.

%% Attach the active generic type-parameter set to an immutable symbol table copy for scoped type rendering.
xar_stbl_with_tpset(Stbl, Tpset) ->
    case (Tpset =:= nil orelse Tpset =:= []) of
        true -> Stbl;
        false ->
            al_put(case (Stbl =:= nil orelse Stbl =:= []) of
    true -> #{};
    false -> Stbl
end, "__cur_tpset", Tpset)
    end.

%% Check whether a string already appears in a string list.
% -spec xar_str_in_list_p(string(), xar_strlist()) -> boolean().
xar_str_in_list_p(S, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= S) of
            true -> true;
            false -> xar_str_in_list_p(S, al_cdr(Xs))
        end
    end.

%% Index one parameter's constraints by canonical trait key, preserving every parameter that carries
%% the same trait in declaration order so multi-parameter Rust call sites can pick the matching bound.
% -spec xar_bounds_add_traits(any(), string(), any(), any(), any()) -> any().
xar_bounds_add_traits(Cs, Tvname, Env, Stbl, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Acc;
        false ->
            xar_bounds_add_traits(
                al_cdr(Cs),
                Tvname,
                Env,
                Stbl,
                begin
                    K = xar_resolve_trait_key_env(al_car(Cs), Env, Stbl),
                    Prev = al_map_get_or(Acc, K, nil),
                    case al_truthy(xar_str_in_list_p(Tvname, Prev)) of
                        true -> Acc;
                        false -> al_put(Acc, K, xar_append_fast(Prev, [Tvname]))
                    end
                end
            )
    end.

%% Walk a declaration's parameters and constraint lists in lockstep, building `trait-key -> rendered
%% parameter list`.
xar_stbl_bounds_map(Tps, Bounds, Tpset, Env, Stbl, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> Acc;
        false ->
            Tv = al_map_get_or(Tpset, al_car(Tps), al_car(Tps)),
            Cs = case (Bounds =:= nil orelse Bounds =:= []) of
                true -> nil;
                false -> al_car(Bounds)
            end,
            xar_stbl_bounds_map(
                al_cdr(Tps),
                case (Bounds =:= nil orelse Bounds =:= []) of
                    true -> nil;
                    false -> al_cdr(Bounds)
                end,
                Tpset,
                Env,
                Stbl,
                case (Cs =:= nil orelse Cs =:= []) of
                    true -> Acc;
                    false -> xar_bounds_add_traits(Cs, Tv, Env, Stbl, Acc)
                end
            )
    end.

%% Attach the enclosing declaration's Wave-T9C bounds to a symbol-table copy, resolving each trait
%% name in `env` so Rust call sites qualify module-scoped trait methods as `A::m(..)` too.
xar_stbl_with_bounds_in(Stbl, Env, Tps, Bounds, Tpset) ->
    M = xar_stbl_bounds_map(Tps, Bounds, Tpset, Env, Stbl, #{}),
    case (al_len(maps:keys(M)) =:= 0) of
        true -> Stbl;
        false ->
            al_put(case (Stbl =:= nil orelse Stbl =:= []) of
    true -> #{};
    false -> Stbl
end, "__cur_bounds", M)
    end.

%% Attach top-level Wave-T9C bounds to a symbol-table copy when no module scope is active.
xar_stbl_with_bounds(Stbl, Tps, Bounds, Tpset) ->
    xar_stbl_with_bounds_in(Stbl, nil, Tps, Bounds, Tpset).

%% All rendered type parameters in scope whose bound declares a trait method resolved in `env`, in declaration order.
% -spec xar_cur_bound_tvs_in(string(), any(), any()) -> any().
xar_cur_bound_tvs_in(Raw, Env, Stbl) ->
    case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false ->
            Bm = maps:get("__cur_bounds", Stbl, nil),
            case (Bm =:= nil orelse Bm =:= []) of
                true -> nil;
                false ->
                    {values, Tl, _Mlow} = xar_method_trait_in(Raw, Env, Stbl),
                    case (Tl =:= nil orelse Tl =:= []) of
                        true -> nil;
                        false -> maps:get(Tl, Bm, nil)
                    end
            end
    end.

%% All rendered type parameters in scope whose bound declares a bare trait method, in declaration order.
% -spec xar_cur_bound_tvs(string(), any()) -> any().
xar_cur_bound_tvs(Mlow, Stbl) ->
    xar_cur_bound_tvs_in(Mlow, nil, Stbl).

%% Unambiguous rendered type parameter whose bound declares a trait method resolved in `env`, or `nil`.
% -spec xar_cur_bound_tv_in(string(), any(), any()) -> any().
xar_cur_bound_tv_in(Raw, Env, Stbl) ->
    Tvs = xar_cur_bound_tvs_in(Raw, Env, Stbl),
    case ((is_list(Tvs) andalso Tvs =/= []) andalso al_null(al_cdr(Tvs))) of
        true -> al_car(Tvs);
        false -> nil
    end.

%% Unambiguous rendered type parameter whose bound declares a bare trait method, or `nil`.
% -spec xar_cur_bound_tv(string(), any()) -> any().
xar_cur_bound_tv(Mlow, Stbl) ->
    xar_cur_bound_tv_in(Mlow, nil, Stbl).

%% Record typed parameter raw type expressions into `acc`, clearing untyped names so shadowing stays
%% accurate when Rust resolves trait dispatch arguments.
xar_stbl_put_param_tys_loop(Params, Acc) ->
    case (not (is_list(Params) andalso Params =/= [])) of
        true -> Acc;
        false -> case (is_atom(al_car(Params)) andalso (string:lowercase(al_str(al_car(Params))) =:= "&rest")) of
            true -> xar_stbl_put_param_tys_loop(al_cdr(Params), Acc);
            false -> {values, Psym, HasTy, Ty, _Hp, _Pr} = xar_split_typed_param(al_car(Params)),
            K = string:lowercase(al_str(Psym)),
            xar_stbl_put_param_tys_loop(
                al_cdr(Params),
                case al_truthy(HasTy) of
                    true -> al_put(Acc, K, Ty);
                    false -> al_put(Acc, K, nil)
                end
            )
        end
    end.

%% Attach the enclosing function's parameter type expressions to `stbl` for Rust trait-call dispatch
%% and non-Clone function-argument handling.
xar_stbl_with_param_tys(Stbl, Params) ->
    Prev = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> #{};
        false -> al_map_get_or(Stbl, "__cur_var_tys", #{})
    end,
    al_put(case (Stbl =:= nil orelse Stbl =:= []) of
    true -> #{};
    false -> Stbl
end, "__cur_var_tys", xar_stbl_put_param_tys_loop(Params, Prev)).

%% Check whether a raw Alien type expression is a `(fn ...)` / `(function ...)` type (ignoring `!`).
% -spec xar_ty_is_fn_p(any()) -> boolean().
xar_ty_is_fn_p(Ty) ->
    case (is_list(Ty) andalso Ty =/= []) of
        true ->
            case is_atom(al_car(Ty)) of
                true ->
                    begin
                        {values, _Isb, Hn} = xar_strip_bang(string:lowercase(al_str(al_car(Ty)))),
                        xar_str_eq2(Hn, "fn", "function")
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Extract the compile-time length of a sized vector type (`(f64-vec N)`, `(vec T N)`, `(pvec T N)`),
%% or `-1` when the type is not length-indexed.
% -spec xar_ty_sized_len(any()) -> integer().
xar_ty_sized_len(Ty) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty))) of
        true ->
            {values, _Isb, Hn} = xar_strip_bang(string:lowercase(al_str(al_car(Ty)))),
            case al_truthy(xar_prim_vec_head_p(Hn)) of
                true -> xar_prim_vec_len(al_cdr(Ty));
                false -> case ((Hn =:= "vec") orelse (Hn =:= "pvec")) of
                    true -> xar_vec_tail_len(al_cdr(Ty));
                    false -> -1
                end
            end;
        false -> -1
    end.

%% Last element of a non-empty proper list, used to inspect the tail value of a `progn` expression.
xar_list_last(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (not al_pairp(al_cdr(Xs))) of
            true -> al_car(Xs);
            false -> xar_list_last(al_cdr(Xs))
        end
    end.

%% Best-effort inference of a call argument's raw Alien type expression from literals, tracked
%% parameter/local types, container indexing, primitive ops, and simple conditionals.
xar_infer_arg_ty(Arg, Stbl) ->
    case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> case is_float(Arg) of
            true -> f64;
            false -> case is_number(Arg) of
                true -> i64;
                false -> case is_list(Arg) of
                    true -> str;
                    false -> case (Arg =:= true) of
                        true -> bool;
                        false -> case (is_atom(Arg) andalso (not (Arg =:= nil orelse Arg =:= []))) of
                            true -> Vt = maps:get("__cur_var_tys", Stbl, nil),
                            case (Vt =:= nil orelse Vt =:= []) of
                                true -> nil;
                                false -> maps:get(string:lowercase(al_str(Arg)), Vt, nil)
                            end;
                            false -> case ((is_list(Arg) andalso Arg =/= []) andalso is_atom(al_car(Arg))) of
                                true -> Hn = string:lowercase(al_str(al_car(Arg))),
                                Args = al_cdr(Arg),
                                case (Hn =:= "__xar_t15_call") of
                                    true -> al_nth(5, al_car(al_cdr(Arg)));
                                    false -> case al_truthy(xar_t18b_dyn_form_p(Hn)) of
                                        true -> xar_t18b_marker_ty(Arg);
                                        false -> case ((Hn =:= "cdr") andalso (is_list(Args) andalso Args =/= [])) of
                                            true -> xar_t15_pair_item_type(al_car(Args), 1, Stbl);
                                            false -> case (((Hn =:= "at") orelse
                                                    (Hn =:= "vec-ref") orelse
                                                    (Hn =:= "pvec-ref") orelse
                                                    (Hn =:= "vec-get-or") orelse
                                                    (Hn =:= "pvec-get-or") orelse
                                                    (Hn =:= "car") orelse
                                                    (Hn =:= "list-head-or")) andalso
                                                (is_list(Args) andalso Args =/= [])) of
                                                true -> Cty = xar_infer_arg_ty(al_car(Args), Stbl),
                                                case ((is_list(Cty) andalso Cty =/= []) andalso is_atom(al_car(Cty)) andalso al_pairp(al_cdr(Cty))) of
                                                    true ->
                                                        {values, _Isb, Chn} = xar_strip_bang(string:lowercase(al_str(al_car(Cty)))),
                                                        case (((Hn =:= "car") andalso (Chn =:= "pair")) orelse
                                                            (Chn =:= "vec") orelse
                                                            (Chn =:= "pvec") orelse
                                                            (Chn =:= "list")) of
                                                            true -> al_car(al_cdr(Cty));
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                                false -> case ((Hn =:= "if") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                    true -> T1 = xar_infer_arg_ty(al_car(al_cdr(Args)), Stbl),
                                                    case (not (T1 =:= nil orelse T1 =:= [])) of
                                                        true -> T1;
                                                        false -> case al_pairp(al_cdr(al_cdr(Args))) of
                                                            true -> xar_infer_arg_ty(al_car(al_cdr(al_cdr(Args))), Stbl);
                                                            false -> nil
                                                        end
                                                    end;
                                                    false -> case ((Hn =:= "progn") andalso (is_list(Args) andalso Args =/= [])) of
                                                        true -> xar_infer_arg_ty(xar_list_last(Args), Stbl);
                                                        false -> case ((Hn =:= "fx+") orelse
                                                            (Hn =:= "fx-") orelse
                                                            (Hn =:= "fx*") orelse
                                                            (Hn =:= "fx/") orelse
                                                            (Hn =:= "fxmod") orelse
                                                            (Hn =:= "fxand") orelse
                                                            (Hn =:= "fxor") orelse
                                                            (Hn =:= "fxxor") orelse
                                                            (Hn =:= "fxshl") orelse
                                                            (Hn =:= "fxshr") orelse
                                                            (Hn =:= "+") orelse
                                                            (Hn =:= "-") orelse
                                                            (Hn =:= "*") orelse
                                                            (Hn =:= "/") orelse
                                                            (Hn =:= "mod") orelse
                                                            (Hn =:= "len") orelse
                                                            (Hn =:= "str-len") orelse
                                                            (Hn =:= "vec-len") orelse
                                                            (Hn =:= "pvec-len") orelse
                                                            (Hn =:= "int")) of
                                                            true -> i64;
                                                            false -> case ((Hn =:= "f64+") orelse
                                                                (Hn =:= "f64-") orelse
                                                                (Hn =:= "f64*") orelse
                                                                (Hn =:= "f64/") orelse
                                                                (Hn =:= "f64-sqrt") orelse
                                                                (Hn =:= "f64") orelse
                                                                (Hn =:= "f64-fma") orelse
                                                                (Hn =:= "f64-floor") orelse
                                                                (Hn =:= "f64-ceil") orelse
                                                                (Hn =:= "f64-trunc") orelse
                                                                (Hn =:= "f32-fma") orelse
                                                                (Hn =:= "f16-bits->f32")) of
                                                                true -> f64;
                                                                false -> case (Hn =:= "f32->f16-bits") of
                                                                    true -> i64;
                                                                    false -> case ((Hn =:= "cat") orelse
                                                                        (Hn =:= "str") orelse
                                                                        (Hn =:= "sub") orelse
                                                                        (Hn =:= "string-append") orelse
                                                                        (Hn =:= "substring")) of
                                                                        true -> str;
                                                                        false -> case ((Hn =:= "not") orelse
                                                                            (Hn =:= "=") orelse
                                                                            (Hn =:= "<") orelse
                                                                            (Hn =:= ">") orelse
                                                                            (Hn =:= "<=") orelse
                                                                            (Hn =:= ">=") orelse
                                                                            (Hn =:= "fx=") orelse
                                                                            (Hn =:= "fx<") orelse
                                                                            (Hn =:= "fx>") orelse
                                                                            (Hn =:= "fx<=") orelse
                                                                            (Hn =:= "fx>=") orelse
                                                                            (Hn =:= "f64=") orelse
                                                                            (Hn =:= "f64<") orelse
                                                                            (Hn =:= "f64>") orelse
                                                                            (Hn =:= "equal") orelse
                                                                            (Hn =:= "eq") orelse
                                                                            (Hn =:= "null")) of
                                                                            true -> bool;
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
                    end
                end
            end
        end
    end.

%% Select the exact scalar float helper in the target's naming convention, rejecting invalid arity.
% -spec xar_fpx_helper(string(), integer(), string()) -> string().
xar_fpx_helper(Hn, N, Lang) ->
    Fma = xar_str_eq2(Hn, "f64-fma", "f32-fma"),
    case (not (N =:= case al_truthy(Fma) of
        true -> 3;
        false -> 1
    end)) of
        true -> error((Hn ++ ": expected " ++ case al_truthy(Fma) of
    true -> "three operands";
    false -> "one operand"
end));
        false -> case (Lang =:= "go") of
            true -> case Hn of
                "f64-fma" -> "alF64Fma";
                "f32-fma" -> "alF32Fma";
                "f64-floor" -> "alF64Floor";
                "f64-ceil" -> "alF64Ceil";
                "f64-trunc" -> "alF64Trunc";
                "f16-bits->f32" -> "alF16Widen";
                _ -> "alF16Narrow"
            end;
            false -> case Hn of
                "f64-fma" -> "al_f64_fma";
                "f32-fma" -> "al_f32_fma";
                "f64-floor" -> "al_f64_floor";
                "f64-ceil" -> "al_f64_ceil";
                "f64-trunc" -> "al_f64_trunc";
                "f16-bits->f32" -> "al_f16_widen";
                _ -> "al_f16_narrow"
            end
        end
    end.

%% Keep the exact builtin dispatch separate from ordinary target name mangling.
% -spec xar_fpx_builtin_p(string()) -> boolean().
xar_fpx_builtin_p(Hn) ->
    case xar_str_eq2(Hn, "f64-fma", "f32-fma") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xar_str_eq2(Hn, "f16-bits->f32", "f32->f16-bits") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xar_str_eq2(Hn, "f64-floor", "f64-ceil") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            (Hn =:= "f64-trunc")
                    end
            end
    end.

%% Update `__cur_var_tys` for parallel `let`/`par-let` bindings so local aliases propagate type
%% parameters and shadowed names never leak outer types.
xar_stbl_let_tys_loop(Bnds, OuterStbl, Acc) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> Acc;
        false ->
            B = al_car(Bnds),
            Lhs = case (is_list(B) andalso B =/= []) of
                true -> al_car(B);
                false -> B
            end,
            Rhs = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_car(al_cdr(B));
                false -> nil
            end,
            {values, Sym, HasTy, Ty} = xar_split_let_lhs(Lhs),
            Ity = case al_truthy(HasTy) of
                true -> Ty;
                false -> xar_infer_arg_ty(Rhs, OuterStbl)
            end,
            xar_stbl_let_tys_loop(al_cdr(Bnds), OuterStbl, al_put(Acc, string:lowercase(al_str(Sym)), Ity))
    end.

%% Update `__cur_var_tys` sequentially for `let*` bindings.
xar_stbl_letstar_tys_loop(Bnds, Stbl) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> Stbl;
        false ->
            B = al_car(Bnds),
            Lhs = case (is_list(B) andalso B =/= []) of
                true -> al_car(B);
                false -> B
            end,
            Rhs = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_car(al_cdr(B));
                false -> nil
            end,
            {values, Sym, HasTy, Ty} = xar_split_let_lhs(Lhs),
            Ity = case al_truthy(HasTy) of
                true -> Ty;
                false -> xar_infer_arg_ty(Rhs, Stbl)
            end,
            Vt = al_map_get_or(Stbl, "__cur_var_tys", #{}),
            St2 = al_put(Stbl, "__cur_var_tys", al_put(Vt, string:lowercase(al_str(Sym)), Ity)),
            xar_stbl_letstar_tys_loop(al_cdr(Bnds), St2)
    end.

%% Return an updated `stbl` carrying `let`/`par-let`/`let*` binding types when Rust trait bounds or
%% trait declarations are active, leaving `stbl` untouched otherwise.
% -spec xar_stbl_let_tys(any(), any(), boolean(), string()) -> any().
xar_stbl_let_tys(Stbl, Bnds, IsStar, Lang) ->
    St1 = case ((Lang =:= "rust") andalso
        (not (Stbl =:= nil orelse Stbl =:= [])) andalso
        (maps:is_key("__cur_bounds", Stbl) orelse
            maps:is_key("__has_traits", Stbl) orelse
            maps:is_key("__xar_t18_rust_scope", Stbl))) of
        true ->
            case al_truthy(IsStar) of
                true -> xar_stbl_letstar_tys_loop(Bnds, Stbl);
                false ->
                    Vt = al_map_get_or(Stbl, "__cur_var_tys", #{}),
                    al_put(Stbl, "__cur_var_tys", xar_stbl_let_tys_loop(Bnds, Stbl, Vt))
            end;
        false -> Stbl
    end,
    case (Lang =:= "rust") of
        true -> xar_t21_rust_bor_let_vars(St1, Bnds, IsStar);
        false -> St1
    end.

%% Return an updated `stbl` recording lambda parameter types when Rust trait bounds or traits are active.
% -spec xar_stbl_lambda_tys(any(), any(), string()) -> any().
xar_stbl_lambda_tys(Stbl, Params, Lang) ->
    St1 = case ((Lang =:= "rust") andalso
        (not (Stbl =:= nil orelse Stbl =:= [])) andalso
        (maps:is_key("__cur_bounds", Stbl) orelse maps:is_key("__has_traits", Stbl))) of
        true -> xar_stbl_with_param_tys(Stbl, Params);
        false -> Stbl
    end,
    case (Lang =:= "rust") of
        true -> xar_t21_rust_bor_shadow(St1, Params);
        false -> St1
    end.

%% Update `__cur_var_tys` for `mv-let`/`bind` binders: declared binder types win, then element types
%% inferred from a direct `(values ...)` (or single-value) producer, else `nil` to clear shadowed outer types.
xar_stbl_mvlet_tys_loop(Vars, Vals, OuterStbl, Acc) ->
    case (not (is_list(Vars) andalso Vars =/= [])) of
        true -> Acc;
        false ->
            {values, Sym, HasTy, Ty} = xar_split_let_lhs(al_car(Vars)),
            HasV = (is_list(Vals) andalso Vals =/= []),
            Ity = case al_truthy(HasTy) of
                true -> Ty;
                false -> case al_truthy(HasV) of
                    true -> xar_infer_arg_ty(al_car(Vals), OuterStbl);
                    false -> nil
                end
            end,
            Acc2 = case (is_atom(Sym) andalso (not (al_str(Sym) =:= "_"))) of
                true -> al_put(Acc, string:lowercase(al_str(Sym)), Ity);
                false -> Acc
            end,
            xar_stbl_mvlet_tys_loop(
                al_cdr(Vars),
                case al_truthy(HasV) of
                    true -> al_cdr(Vals);
                    false -> nil
                end,
                OuterStbl,
                Acc2
            )
    end.

%% Return an updated `stbl` recording `mv-let`/`bind` binder types when Rust trait bounds or traits are active.
% -spec xar_stbl_mvlet_tys(any(), any(), any(), string()) -> any().
xar_stbl_mvlet_tys(Stbl, Vars, Prod, Lang) ->
    St1 = case ((Lang =:= "rust") andalso
        (not (Stbl =:= nil orelse Stbl =:= [])) andalso
        (maps:is_key("__cur_bounds", Stbl) orelse maps:is_key("__has_traits", Stbl)) andalso
        al_truthy(xar_proper_list_p(Vars))) of
        true ->
            Vals = case ((is_list(Prod) andalso Prod =/= []) andalso
                is_atom(al_car(Prod)) andalso
                (string:lowercase(al_str(al_car(Prod))) =:= "values")) of
                true -> al_cdr(Prod);
                false -> case ((is_list(Vars) andalso Vars =/= []) andalso al_null(al_cdr(Vars))) of
                    true -> [Prod];
                    false -> nil
                end
            end,
            Vt = al_map_get_or(Stbl, "__cur_var_tys", #{}),
            al_put(Stbl, "__cur_var_tys", xar_stbl_mvlet_tys_loop(Vars, Vals, Stbl, Vt));
        false -> Stbl
    end,
    case ((Lang =:= "rust") andalso al_truthy(xar_proper_list_p(Vars))) of
        true -> xar_t21_rust_bor_shadow(St1, Vars);
        false -> St1
    end.

%% Propagate struct/ADT field types into constructor sub-patterns and clear/retype shadowed match binders.
xar_stbl_pat_tys_fields(Args, Ftys, Env, Stbl, Vt) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> Vt;
        false ->
            Ft = case (is_list(Ftys) andalso Ftys =/= []) of
                true -> al_car(Ftys);
                false -> nil
            end,
            Frem = case (is_list(Ftys) andalso Ftys =/= []) of
                true -> al_cdr(Ftys);
                false -> nil
            end,
            xar_stbl_pat_tys_fields(
                al_cdr(Args),
                Frem,
                Env,
                Stbl,
                xar_stbl_pat_tys_loop(al_car(Args), Ft, Env, Stbl, Vt)
            )
    end.

%% Apply `xar-stbl-pat-tys-loop` across every branch of an `(or ...)` pattern.
xar_stbl_pat_tys_or(Alts, Hint, Env, Stbl, Vt) ->
    case (not (is_list(Alts) andalso Alts =/= [])) of
        true -> Vt;
        false ->
            xar_stbl_pat_tys_or(
                al_cdr(Alts),
                Hint,
                Env,
                Stbl,
                xar_stbl_pat_tys_loop(al_car(Alts), Hint, Env, Stbl, Vt)
            )
    end.

%% Record every symbol bound by `pat` in `vt`, using `hint` or resolved struct/ADT field types so shadowed
%% names never retain an outer type-parameter binding inside match guards or bodies.
xar_stbl_pat_tys_loop(Pat, Hint, Env, Stbl, Vt) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_float(Pat) orelse
        is_list(Pat)) of
        true -> Vt;
        false -> case is_atom(Pat) of
            true -> Nm = al_str(Pat),
            case ((Nm =:= "_") orelse
                (Nm =:= "nil") orelse
                (Nm =:= "t") orelse
                al_truthy(xar_adt_zero_field_in_p(Pat, Env, Stbl))) of
                true -> Vt;
                false -> al_put(Vt, string:lowercase(Nm), Hint)
            end;
            false -> case (not (is_list(Pat) andalso Pat =/= [])) of
                true -> Vt;
                false -> case (is_atom(al_car(Pat)) andalso ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit'))) of
                    true -> Vt;
                    false -> case is_atom(al_car(Pat)) of
                        true -> Hn = al_str(al_car(Pat)),
                        Args = al_cdr(Pat),
                        case (Hn =:= "or") of
                            true -> xar_stbl_pat_tys_or(Args, Hint, Env, Stbl, Vt);
                            false ->
                                Ftys = xar_stbl_get_field_tys_in(Hn, Env, Stbl),
                                xar_stbl_pat_tys_fields(Args, Ftys, Env, Stbl, Vt)
                        end;
                        false -> Vt
                    end
                end
            end
        end
    end.

%% Clear the transient match-scrutinee type hint on `stbl` before descending into an inner arm or `recv-match`.
xar_stbl_clear_match_scrut(Stbl) ->
    case ((not (Stbl =:= nil orelse Stbl =:= [])) andalso maps:is_key("__cur_match_scrut_ty", Stbl)) of
        true -> al_put(Stbl, "__cur_match_scrut_ty", nil);
        false -> Stbl
    end.

%% Return an updated `stbl` carrying pattern binder types for a `match`/`recv-match` arm and clearing
%% shadowed Rust borrow-variable markers from `__cur_bor_vars`.
% -spec xar_stbl_pat_tys(any(), any(), any(), string()) -> any().
xar_stbl_pat_tys(Stbl, Pat, Env, Lang) ->
    St1 = case ((Lang =:= "rust") andalso
        (not (Stbl =:= nil orelse Stbl =:= [])) andalso
        (maps:is_key("__cur_bounds", Stbl) orelse maps:is_key("__has_traits", Stbl))) of
        true ->
            Hint = maps:get("__cur_match_scrut_ty", Stbl, nil),
            _Th1 = al_map_get_or(Stbl, "__cur_var_tys", #{}),
            _Th2 = xar_stbl_pat_tys_loop(Pat, Hint, Env, Stbl, _Th1),
            _Th3 = al_put(Stbl, "__cur_var_tys", _Th2),
            xar_stbl_clear_match_scrut(_Th3);
        false -> Stbl
    end,
    case (Lang =:= "rust") of
        true -> xar_t21_rust_bor_shadow(St1, xar_t21_pat_binders(Pat, nil));
        false -> St1
    end.

%% Collect all parameter indices of a trait method whose declared type is the trait's type variable.
% -spec xar_trait_dispatch_idxs_loop(any(), string(), integer(), any()) -> any().
xar_trait_dispatch_idxs_loop(Params, Tyvar, I, Acc) ->
    case (not (is_list(Params) andalso Params =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            {values, _Ps, HasTy, Ty} = xar_split_typed_item(al_car(Params)),
            xar_trait_dispatch_idxs_loop(
                al_cdr(Params),
                Tyvar,
                al_wrap((I + 1)),
                case (al_truthy(HasTy) andalso is_atom(Ty) andalso (string:lowercase(al_str(Ty)) =:= Tyvar)) of
                    true -> al_cons(I, Acc);
                    false -> Acc
                end
            )
    end.

%% All parameter indices of trait method `mlow` declared with the trait's implementing type variable.
% -spec xar_trait_dispatch_idxs(string(), any()) -> any().
xar_trait_dispatch_idxs(Mlow, Tf) ->
    case (Tf =:= nil orelse Tf =:= []) of
        true -> [0];
        false ->
            {values, _Tr, Tyvar} = xar_trait_hdr(Tf),
            Decls = xar_filter(xar_trait_methods(Tf), fun(D) -> (string:lowercase(al_str(al_car(D))) =:= Mlow) end),
            case ((Decls =:= nil orelse Decls =:= []) orelse (Tyvar =:= "")) of
                true -> nil;
                false -> xar_trait_dispatch_idxs_loop(al_car(al_cdr(al_car(Decls))), Tyvar, 0, nil)
            end
    end.

%% Resolve an inferred raw type expression to a matching rendered type parameter in `tvs`, or `nil`.
% -spec xar_ty_match_bound_tv(any(), any(), xar_strlist()) -> any().
xar_ty_match_bound_tv(Aty, Tpset, Tvs) ->
    case (is_atom(Aty) andalso (not (Tpset =:= nil orelse Tpset =:= []))) of
        true ->
            {values, _Isb, Nm} = xar_strip_bang(string:lowercase(al_str(Aty))),
            Tv = maps:get(Nm, Tpset, nil),
            case (is_list(Tv) andalso al_truthy(xar_str_in_list_p(Tv, Tvs))) of
                true -> Tv;
                false -> nil
            end;
        false -> nil
    end.

%% Pick the qualifying Rust type parameter by checking the trait method's dispatch argument indices.
% -spec xar_rust_pick_tv_from_idxs(any(), any(), integer(), any(), xar_strlist(), any()) -> any().
xar_rust_pick_tv_from_idxs(Idxs, Args, Nargs, Tpset, Tvs, Stbl) ->
    case (Idxs =:= nil orelse Idxs =:= []) of
        true -> nil;
        false ->
            Idx = al_car(Idxs),
            case ((Idx >= 0) andalso (Idx < Nargs)) of
                true ->
                    Hit = xar_ty_match_bound_tv(xar_infer_arg_ty(al_nth(Idx, Args), Stbl), Tpset, Tvs),
                    case (not (Hit =:= nil orelse Hit =:= [])) of
                        true -> Hit;
                        false -> xar_rust_pick_tv_from_idxs(al_cdr(Idxs), Args, Nargs, Tpset, Tvs, Stbl)
                    end;
                false -> xar_rust_pick_tv_from_idxs(al_cdr(Idxs), Args, Nargs, Tpset, Tvs, Stbl)
            end
    end.

%% Fallback scan across all call arguments when no trait dispatch index matched.
% -spec xar_rust_pick_tv_from_args(any(), any(), xar_strlist(), any()) -> any().
xar_rust_pick_tv_from_args(Args, Tpset, Tvs, Stbl) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> nil;
        false ->
            Hit = xar_ty_match_bound_tv(xar_infer_arg_ty(al_car(Args), Stbl), Tpset, Tvs),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> Hit;
                false -> xar_rust_pick_tv_from_args(al_cdr(Args), Tpset, Tvs, Stbl)
            end
    end.

%% True when a call argument is a concrete literal or carries a known non-type-parameter type.
% -spec xar_rust_arg_is_concrete_p(any(), any(), any()) -> boolean().
xar_rust_arg_is_concrete_p(Arg, Tpset, Stbl) ->
    case (is_number(Arg) orelse
        is_float(Arg) orelse
        is_list(Arg) orelse
        (Arg =:= nil orelse Arg =:= []) orelse
        (Arg =:= true)) of
        true -> true;
        false -> Aty = xar_infer_arg_ty(Arg, Stbl),
        case (Aty =:= nil orelse Aty =:= []) of
            true -> nil;
            false -> case is_atom(Aty) of
                true -> {values, _Isb, Nm} = xar_strip_bang(string:lowercase(al_str(Aty))),
                ((Tpset =:= nil orelse Tpset =:= []) orelse (not maps:is_key(Nm, Tpset)));
                false -> true
            end
        end
    end.

%% True when any trait-dispatch argument at indices `idxs` is concrete rather than a type parameter.
% -spec xar_rust_any_idx_concrete_p(any(), any(), integer(), any(), any()) -> boolean().
xar_rust_any_idx_concrete_p(Idxs, Args, Nargs, Tpset, Stbl) ->
    case (Idxs =:= nil orelse Idxs =:= []) of
        true -> nil;
        false ->
            Idx = al_car(Idxs),
            case ((Idx >= 0) andalso
                (Idx < Nargs) andalso
                al_truthy(xar_rust_arg_is_concrete_p(al_nth(Idx, Args), Tpset, Stbl))) of
                true -> true;
                false -> xar_rust_any_idx_concrete_p(al_cdr(Idxs), Args, Nargs, Tpset, Stbl)
            end
    end.

%% Pick the Rust type parameter (`A`, `B`, ...) that qualifies a trait-method call site resolved in `env`
%% from its actual dispatch arguments, or `nil` when the call should stay unqualified.
% -spec xar_rust_call_bound_tv_in(string(), any(), any(), any()) -> any().
xar_rust_call_bound_tv_in(Raw, Args, Env, Stbl) ->
    Tvs = xar_cur_bound_tvs_in(Raw, Env, Stbl),
    case (Tvs =:= nil orelse Tvs =:= []) of
        true -> nil;
        false ->
            {values, Tl, Mlow} = xar_method_trait_in(Raw, Env, Stbl),
            Tpset = xar_eff_tpset(nil, Stbl),
            Tf = case (Tl =:= nil orelse Tl =:= []) of
                true -> nil;
                false -> xar_trait_form_of(Tl, Stbl)
            end,
            Idxs = xar_trait_dispatch_idxs(Mlow, Tf),
            Nargs = xar_proper_list_len(Args),
            Hit = xar_rust_pick_tv_from_idxs(Idxs, Args, Nargs, Tpset, Tvs, Stbl),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> Hit;
                false -> case al_null(al_cdr(Tvs)) of
                    true -> case al_truthy(xar_rust_any_idx_concrete_p(Idxs, Args, Nargs, Tpset, Stbl)) of
                        true -> nil;
                        false -> al_car(Tvs)
                    end;
                    false -> xar_rust_pick_tv_from_args(Args, Tpset, Tvs, Stbl)
                end
            end
    end.

%% Pick the Rust type parameter qualifying a bare trait-method call site without module context.
% -spec xar_rust_call_bound_tv(string(), any(), any()) -> any().
xar_rust_call_bound_tv(Raw, Args, Stbl) ->
    xar_rust_call_bound_tv_in(Raw, Args, nil, Stbl).

%% Prepare arguments for a Rust bound-qualified trait call: borrow `(fn ...)`-typed identifiers with
%% `&` (since `impl Fn` is not `Clone` and `&F` implements `Fn`), and `.clone()` other identifiers.
% -spec xar_rust_clone_bound_args_typed(any(), any(), any(), xar_strlist()) -> xar_strlist().
xar_rust_clone_bound_args_typed(RawArgs, Vals, Stbl, Acc) ->
    case (Vals =:= nil orelse Vals =:= []) of
        true -> lists:reverse(Acc);
        false ->
            V = al_car(Vals),
            HasRaw = (is_list(RawArgs) andalso RawArgs =/= []),
            R = case al_truthy(HasRaw) of
                true -> al_car(RawArgs);
                false -> nil
            end,
            Rrem = case al_truthy(HasRaw) of
                true -> al_cdr(RawArgs);
                false -> nil
            end,
            Out = case al_truthy(xar_ident_like_p(V)) of
                true ->
                    case (al_truthy(HasRaw) andalso al_truthy(xar_ty_is_fn_p(xar_infer_arg_ty(R, Stbl)))) of
                        true -> ("&" ++ V);
                        false -> (V ++ ".clone()")
                    end;
                false -> V
            end,
            xar_rust_clone_bound_args_typed(Rrem, al_cdr(Vals), Stbl, al_cons(Out, Acc))
    end.

%% Convert concrete `str` arguments to owned `String` (`.to_string()`) on unqualified Rust trait-method
%% forwarder calls, matching `impl Trait for String` when Alien string literals or locals render as `&str`.
% -spec xar_rust_coerce_trait_str_args(any(), any(), any(), xar_strlist()) -> xar_strlist().
xar_rust_coerce_trait_str_args(RawArgs, Vals, Stbl, Acc) ->
    case (Vals =:= nil orelse Vals =:= []) of
        true -> lists:reverse(Acc);
        false ->
            V = al_car(Vals),
            HasRaw = (is_list(RawArgs) andalso RawArgs =/= []),
            R = case al_truthy(HasRaw) of
                true -> al_car(RawArgs);
                false -> nil
            end,
            Rrem = case al_truthy(HasRaw) of
                true -> al_cdr(RawArgs);
                false -> nil
            end,
            Out = case (al_truthy(HasRaw) andalso (xar_infer_arg_ty(R, Stbl) =:= str)) of
                true -> (xar_wrap_recv(V) ++ ".to_string()");
                false -> V
            end,
            xar_rust_coerce_trait_str_args(Rrem, al_cdr(Vals), Stbl, al_cons(Out, Acc))
    end.

%% Attach the enclosing function's declared `!e` effect-variable set to an immutable symbol table copy, so a type
%% application on an imported or otherwise unresolved constructor (`(ExtRouter !e)`) still erases its effect
%% argument instead of leaking an undeclared target type parameter.
xar_stbl_with_evset(Stbl, Evset) ->
    case (Evset =:= nil orelse Evset =:= []) of
        true -> Stbl;
        false ->
            al_put(case (Stbl =:= nil orelse Stbl =:= []) of
    true -> #{};
    false -> Stbl
end, "__cur_evset", Evset)
    end.

%% Attach the enclosing declaration's value type-parameter set and `!e` effect-variable set to `stbl`.
xar_stbl_with_hdr_params(Stbl, Tpset, Tparams) ->
    {values, _Vtps, Evars} = xar_partition_tparams(Tparams),
    Evset = case (Evars =:= nil orelse Evars =:= []) of
        true -> nil;
        false -> xar_tparam_strs_to_set(Evars, #{})
    end,
    xar_stbl_with_evset(xar_stbl_with_tpset(Stbl, Tpset), Evset).

%% Resolve the enclosing function's effect-variable set from the symbol table's scoped slot.
xar_cur_evset(Stbl) ->
    case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get("__cur_evset", Stbl, nil)
    end.

%% Resolve the active generic type-parameter set from an explicit argument or the symbol table's scoped slot.
xar_eff_tpset(Tpset, Stbl) ->
    case (not (Tpset =:= nil orelse Tpset =:= [])) of
        true -> Tpset;
        false -> case (Stbl =:= nil orelse Stbl =:= []) of
            true -> nil;
            false -> maps:get("__cur_tpset", Stbl, nil)
        end
    end.

%% Mark a symbol-table copy so Rust `(fn ...)` types inside aliases, structs, ADTs, containers, or nested fn types emit `Box<dyn Fn(...) -> R>`.
xar_stbl_rust_dyn(Stbl, Lang) ->
    case (Lang =:= "rust") of
        true ->
            al_put(case (Stbl =:= nil orelse Stbl =:= []) of
    true -> #{};
    false -> Stbl
end, "__rust_dyn_fn", true);
        false -> Stbl
    end.

%% Find the first unused numeric suffix (`Base2`, `Base3`, ...) for disambiguating colliding generic type parameters.
% -spec xar_tparam_fresh(string(), integer(), xar_strset()) -> string().
xar_tparam_fresh(Base, K, Taken) ->
    Cand = (Base ++ al_str(K)),
    case maps:is_key(Cand, Taken) of
        true -> xar_tparam_fresh(Base, al_wrap((K + 1)), Taken);
        false -> Cand
    end.

%% Disambiguate generic type parameters per declaration into distinct PascalCase identifiers and a `raw-low -> rendered` lookup map.
xar_disambig_tparams_loop(Tps, Kw, IsGo, Taken, AccVs, Tpmap) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> {values, lists:reverse(AccVs), Tpmap};
        false ->
            Tp = al_car(Tps),
            Base = case al_truthy(IsGo) of
                true -> xar_go_pascal_ident(Tp, Kw);
                false -> xar_pascal_ident(Tp, Kw)
            end,
            Chosen = case maps:is_key(Base, Taken) of
                true -> xar_tparam_fresh(Base, 2, Taken);
                false -> Base
            end,
            Ntaken = al_put(Taken, Chosen, true),
            Ntpmap = case maps:is_key(Tp, Tpmap) of
                true -> Tpmap;
                false -> al_put(Tpmap, Tp, Chosen)
            end,
            xar_disambig_tparams_loop(al_cdr(Tps), Kw, IsGo, Ntaken, al_cons(Chosen, AccVs), Ntpmap)
    end.

%% Return true if a lowercased generic header parameter is a `!`-prefixed effect variable (e.g. `!e`).
% -spec xar_eff_var_str_p(string()) -> boolean().
xar_eff_var_str_p(S) ->
    ((al_len(S) > 1) andalso (al_at(S, 0) =:= 33)).

%% Tail-recursively partition generic header parameters into value type parameters and `!`-prefixed effect variables.
xar_partition_tparams_loop(Tps, AccT, AccE) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> {values, lists:reverse(AccT), lists:reverse(AccE)};
        false ->
            Tp = al_car(Tps),
            case al_truthy(xar_eff_var_str_p(Tp)) of
                true -> xar_partition_tparams_loop(al_cdr(Tps), AccT, al_cons(Tp, AccE));
                false -> xar_partition_tparams_loop(al_cdr(Tps), al_cons(Tp, AccT), AccE)
            end
    end.

%% Split a generic header parameter list into `(values value-tparams effect-vars)` preserving declaration order.
xar_partition_tparams(Tps) ->
    xar_partition_tparams_loop(Tps, nil, nil).

%% Value (non-effect) parameters of a declared type header, the arity a target type application carries.
xar_value_tparams(Tps) ->
    {values, Vtps, _Evs} = xar_partition_tparams(Tps),
    Vtps.

%% Recognize a `(trait (Ord a) (m (params) -> R) ...)` declaration, the Wave-T9C trait form whose
%% header names the trait and its single implementing type variable.
% -spec xar_trait_form_p(any()) -> boolean().
xar_trait_form_p(F) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case is_atom(al_car(F)) of
                true ->
                    case (al_str(al_car(F)) =:= "trait") of
                        true ->
                            case (xar_proper_list_len(F) >= 2) of
                                true ->
                                    case is_atom(al_car(al_cdr(F))) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            case al_pairp(al_car(al_cdr(F))) of
                                                true ->
                                                    case al_truthy(xar_proper_list_p(al_car(al_cdr(F)))) of
                                                        true ->
                                                            is_atom(al_car(al_car(al_cdr(F))));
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
            end;
        false -> nil
    end.

%% Split a trait header into `(values raw-name tyvar-low)`, where the type variable is `""` for the
%% bare `(trait Name ...)` spelling.
xar_trait_hdr(F) ->
    H = al_car(al_cdr(F)),
    case is_atom(H) of
        true -> {values, al_str(H), ""};
        false ->
            {values, al_str(al_car(H)), case al_pairp(al_cdr(H)) of
    true -> string:lowercase(al_str(al_car(al_cdr(H))));
    false -> ""
end}
    end.

%% Recognize a Wave-T11 default method `(def m (params) [-> R] body...)` inside a trait body (also
%% spelled `def-`, `defun` or `defun-local`), the shape whose body every impl omitting `m` reaches;
%% a header with no body after its `-> R` marker is a declaration, not a default.
% -spec xar_trait_default_def_p(any()) -> boolean().
xar_trait_default_def_p(D) ->
    case (is_list(D) andalso D =/= []) of
        true ->
            case is_atom(al_car(D)) of
                true ->
                    case (al_truthy(xar_str_eq2(al_str(al_car(D)), "def", "def-")) orelse
                        al_truthy(xar_str_eq2(al_str(al_car(D)), "defun", "defun-local"))) of
                        true ->
                            case al_truthy(xar_proper_list_p(D)) of
                                true ->
                                    case (xar_proper_list_len(D) >= 4) of
                                        true ->
                                            case is_atom(al_car(al_cdr(D))) of
                                                true ->
                                                    case al_truthy(xar_proper_list_p(al_car(al_cdr(al_cdr(D))))) of
                                                        true ->
                                                            begin
                                                                Rest = al_cdr(al_cdr(al_cdr(D))),
                                                                case (is_atom(al_car(Rest)) andalso al_truthy(xar_str_eq2(al_str(al_car(Rest)), "->", "|->|"))) of
                                                                    true -> (xar_proper_list_len(Rest) >= 3);
                                                                    false -> true
                                                                end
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
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Recognize a bodyless `(def m (params) -> R)` inside a trait: a required method declaration spelled
%% with a definition head, never a default.
% -spec xar_trait_bodyless_def_p(any()) -> boolean().
xar_trait_bodyless_def_p(D) ->
    case (is_list(D) andalso D =/= []) of
        true ->
            case is_atom(al_car(D)) of
                true ->
                    case (al_truthy(xar_str_eq2(al_str(al_car(D)), "def", "def-")) orelse
                        al_truthy(xar_str_eq2(al_str(al_car(D)), "defun", "defun-local"))) of
                        true ->
                            case al_truthy(xar_proper_list_p(D)) of
                                true ->
                                    case (xar_proper_list_len(D) >= 3) of
                                        true ->
                                            case is_atom(al_car(al_cdr(D))) of
                                                true ->
                                                    case al_truthy(xar_proper_list_p(al_car(al_cdr(al_cdr(D))))) of
                                                        true ->
                                                            (not al_truthy(xar_trait_default_def_p(D)));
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
            end;
        false -> nil
    end.

%% Recognize the `:super` keyword that introduces a trait's supertrait header or header list.
% local
% -spec xar_super_kw_p(any()) -> boolean().
xar_super_kw_p(X) ->
    (is_atom(X) andalso (string:lowercase(al_str(X)) =:= ":super")).

%% Recognize a renderer-internal `(:alien-... ...)` marker entry, which is never a trait method.
% -spec xar_t11_marker_p(any()) -> boolean().
xar_t11_marker_p(D) ->
    case (is_list(D) andalso D =/= []) of
        true ->
            case is_atom(al_car(D)) of
                true ->
                    begin
                        S = al_str(al_car(D)),
                        ((al_len(S) > 7) andalso (al_sub(S, 0, 7) =:= ":alien-"))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Declaration-shaped view `(m (params) -> R)` of a default method, so signature consumers treat
%% defaulted and required methods alike.
xar_default_as_decl(D) ->
    Rest = al_cdr(al_cdr(al_cdr(D))),
    case ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        al_truthy(xar_str_eq2(al_str(al_car(Rest)), "->", "|->|")) andalso
        al_pairp(al_cdr(Rest))) of
        true -> [al_car(al_cdr(D)), al_car(al_cdr(al_cdr(D))), al_car(Rest), al_car(al_cdr(Rest))];
        false -> [al_car(al_cdr(D)), al_car(al_cdr(al_cdr(D)))]
    end.

%% Walk a trait body collecting method headers: skip `:super` and its operand and internal markers,
%% turn default definitions into declaration headers, and drop malformed entries.
% local
xar_trait_items_loop(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xar_super_kw_p(al_car(Xs))) of
            true -> xar_trait_items_loop(
                case al_pairp(al_cdr(Xs)) of
                    true -> al_cdr(al_cdr(Xs));
                    false -> nil
                end,
                Acc
            );
            false -> case al_truthy(xar_trait_default_def_p(al_car(Xs))) of
                true -> xar_trait_items_loop(al_cdr(Xs), al_cons(xar_default_as_decl(al_car(Xs)), Acc));
                false -> case (al_truthy(xar_t11_marker_p(al_car(Xs))) orelse al_truthy(xar_t15_assoc_p(al_car(Xs)))) of
                    true -> xar_trait_items_loop(al_cdr(Xs), Acc);
                    false -> case al_truthy(xar_trait_bodyless_def_p(al_car(Xs))) of
                        true -> xar_trait_items_loop(al_cdr(Xs), al_cons(xar_default_as_decl(al_car(Xs)), Acc));
                        false -> D = al_car(Xs),
                        xar_trait_items_loop(
                            al_cdr(Xs),
                            case ((is_list(D) andalso D =/= []) andalso
                                is_atom(al_car(D)) andalso
                                al_truthy(xar_proper_list_p(D)) andalso
                                (xar_proper_list_len(D) >= 2) andalso
                                (not al_truthy(xar_str_eq2(al_str(al_car(D)), "def", "def-"))) andalso
                                (not al_truthy(xar_str_eq2(al_str(al_car(D)), "defun", "defun-local")))) of
                                true -> al_cons(D, Acc);
                                false -> Acc
                            end
                        )
                    end
                end
            end
        end
    end.

%% Method declaration headers of a trait (required and defaulted alike), in source order.
xar_trait_methods(F) ->
    xar_trait_items_loop(al_cdr(al_cdr(F)), nil).

%% Default method definitions of a trait (`(def m ...)` entries with real bodies), in source order.
xar_trait_defaults(F) ->
    xar_filter(al_cdr(al_cdr(F)), fun(D) -> xar_trait_default_def_p(D) end).

%% Lowercased names of a trait's default methods.
xar_trait_default_lows(F) ->
    xar_map_list(xar_trait_defaults(F), fun(D) -> string:lowercase(al_str(al_car(al_cdr(D)))) end).

%% Find the operand following `:super` in a trait body, or `nil` when the trait has no supertraits.
% local
xar_trait_super_arg(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (al_truthy(xar_super_kw_p(al_car(Xs))) andalso al_pairp(al_cdr(Xs))) of
            true -> al_car(al_cdr(Xs));
            false -> xar_trait_super_arg(al_cdr(Xs))
        end
    end.

%% Supertrait headers of a trait: `:super (Eq a)` yields one header and `:super ((Eq a) (Show a))`
%% a list of them; anything else yields none.
xar_trait_supers(F) ->
    X = xar_trait_super_arg(al_cdr(al_cdr(F))),
    case ((is_list(X) andalso X =/= []) andalso is_atom(al_car(X))) of
        true -> [X];
        false -> case ((is_list(X) andalso X =/= []) andalso
            al_truthy(xar_proper_list_p(X)) andalso
            al_truthy(xar_all_p(X, fun(H) -> ((is_list(H) andalso H =/= []) andalso is_atom(al_car(H))) end))) of
            true -> X;
            false -> nil
        end
    end.

%% Raw supertrait names of a trait (`Eq`, `Show`), the spellings bounds and extends clauses use.
xar_trait_super_raws(F) ->
    xar_map_list(xar_trait_supers(F), fun(H) -> al_str(al_car(H)) end).

%% Transitive supertrait closure of a trait, breadth first and deduplicated, resolving each
%% supertrait through `lookup` (a `tlow -> trait-form` function); a cycle cannot loop.
xar_trait_super_closure(F, Lookup) ->
    xar_super_closure_loop(xar_trait_super_raws(F), Lookup, #{}, nil).

%% Worklist step of `xar-trait-super-closure`.
% local
xar_super_closure_loop(Todo, Lookup, Seen, Acc) ->
    case (Todo =:= nil orelse Todo =:= []) of
        true -> lists:reverse(Acc);
        false -> case maps:is_key(string:lowercase(al_car(Todo)), Seen) of
            true -> xar_super_closure_loop(al_cdr(Todo), Lookup, Seen, Acc);
            false -> R = al_car(Todo),
            Tf = Lookup(string:lowercase(R)),
            More = case (Tf =:= nil orelse Tf =:= []) of
                true -> nil;
                false -> xar_trait_super_raws(Tf)
            end,
            xar_super_closure_loop(
                xar_append_fast(al_cdr(Todo), More),
                Lookup,
                al_put(Seen, string:lowercase(R), true),
                al_cons(R, Acc)
            )
        end
    end.

%% Drop the `&rest` marker from a parameter list, keeping the typed tail parameter itself, so trait
%% signatures and generated forwarders never declare a phantom parameter for the marker.
xar_strip_rest_marker(Params, Acc) ->
    case (not (is_list(Params) andalso Params =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (is_atom(al_car(Params)) andalso (string:lowercase(al_str(al_car(Params))) =:= "&rest")) of
            true -> xar_strip_rest_marker(al_cdr(Params), Acc);
            false -> xar_strip_rest_marker(al_cdr(Params), al_cons(al_car(Params), Acc))
        end
    end.

%% Split a trait method header into `(values raw-name params has-ret ret-expr)`, reading the `-> R`
%% marker the declaration shares with `def`.
xar_trait_method_parts(D) ->
    Raw = al_str(al_car(D)),
    Params = xar_strip_rest_marker(al_car(al_cdr(D)), nil),
    Rest = al_cdr(al_cdr(D)),
    HasRet = case (is_list(Rest) andalso Rest =/= []) of
        true ->
            case is_atom(al_car(Rest)) of
                true ->
                    case al_truthy(xar_str_eq2(al_str(al_car(Rest)), "->", "|->|")) of
                        true ->
                            al_pairp(al_cdr(Rest));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    {values, Raw, Params, HasRet, case al_truthy(HasRet) of
    true -> al_car(al_cdr(Rest));
    false -> nil
end}.

%% Recognize an `(impl (Ord i64) (def m ...) ...)` declaration (Wave-T9C) or its parameterized
%% Wave-T11 form `(impl ((a Ord)) (Ord (list a)) ...)` binding one trait to a generic type.
% -spec xar_impl_form_p(any()) -> boolean().
xar_impl_form_p(F) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case is_atom(al_car(F)) of
                true ->
                    case (al_str(al_car(F)) =:= "impl") of
                        true ->
                            case (xar_proper_list_len(F) >= 2) of
                                true ->
                                    case al_pairp(al_car(al_cdr(F))) of
                                        true ->
                                            case al_truthy(xar_proper_list_p(al_car(al_cdr(F)))) of
                                                true ->
                                                    case al_truthy(xar_t15_param_impl_p(F)) of
                                                        true ->
                                                            case al_truthy(xar_impl_cons_shape_p(al_car(al_cdr(F)))) of
                                                                true ->
                                                                    al_pairp(al_cdr(al_nth(2, F)));
                                                                false -> nil
                                                            end;
                                                        false -> (is_atom(al_car(al_car(al_cdr(F)))) andalso al_pairp(al_cdr(al_car(al_cdr(F)))))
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
            end;
        false -> nil
    end.

%% Recognize the Wave-T11 constraint list `((a Ord) (b))` or Wave-T18B `(s !e :where ...)` that opens a parameterized impl.
% -spec xar_impl_cons_shape_p(any()) -> boolean().
xar_impl_cons_shape_p(X) ->
    xar_t18b_impl_cons_shape_p(X).

%% True for a parameterized impl `(impl ((a Ord)) (Ord (list a)) ...)`.
% -spec xar_impl_param_p(any()) -> boolean().
xar_impl_param_p(F) ->
    xar_t15_param_impl_p(F).

%% Header `(Trait Type)` of an impl, skipping the constraint list of a parameterized impl.
% local
xar_impl_hdr_form(F) ->
    case al_truthy(xar_impl_param_p(F)) of
        true -> al_car(al_cdr(al_cdr(F)));
        false -> al_car(al_cdr(F))
    end.

%% Constraint list `((a Ord) ...)` of a parameterized impl, or `nil` for a concrete one.
xar_impl_cons(F) ->
    xar_t18b_impl_params(F).

%% Split an impl header into `(values trait-raw type-expr)`.
xar_impl_hdr(F) ->
    H = xar_impl_hdr_form(F),
    {values, al_str(al_car(H)), al_car(al_cdr(H))}.

%% Member `def` forms of an impl, ignoring anything that is not a well-formed definition.
xar_impl_members(F) ->
    xar_filter(
        case al_truthy(xar_impl_param_p(F)) of
            true -> al_cdr(al_cdr(al_cdr(F)));
            false -> al_cdr(al_cdr(F))
        end,
        fun(D) -> case (is_list(D) andalso D =/= []) of
                true ->
                    case is_atom(al_car(D)) of
                        true ->
                            case (al_truthy(xar_str_eq2(al_str(al_car(D)), "def", "def-")) orelse
                                al_truthy(xar_str_eq2(al_str(al_car(D)), "defun", "defun-local"))) of
                                true ->
                                    case (xar_proper_list_len(D) >= 3) of true -> xar_fn_hdr_p(al_car(al_cdr(D))); false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end end
    ).

%% Flatten a type expression into a lowercase dashed label resolved in `env`/`stbl`, qualifying
%% any inline-module type with its owning module (`Pt` inside `module m` -> `"m-pt"`, `geo/Color`
%% -> `"geo-color"`) so impl-record labels never collide across modules defining same-named types.
% -spec xar_ty_expr_label_in(any(), any(), any()) -> string().
xar_ty_expr_label_in(Ty, Env, Stbl) ->
    case is_atom(Ty) of
        true -> Raw = al_str(Ty),
        case ((Env =:= nil orelse Env =:= []) orelse (Stbl =:= nil orelse Stbl =:= [])) of
            true -> string:lowercase(Raw);
            false ->
                {values, Tmod, Mem} = xar_resolve_mod_sym(Raw, true, Env, Stbl),
                case (Tmod =:= nil orelse Tmod =:= []) of
                    true -> string:lowercase(Raw);
                    false -> (xar_slash_to_dash(Tmod) ++ "-" ++ string:lowercase(Mem))
                end
        end;
        false -> case (Ty =:= nil orelse Ty =:= []) of
            true -> "nil";
            false -> case (is_list(Ty) andalso Ty =/= []) of
                true -> string_join(xar_map_list(Ty, fun(X) -> xar_ty_expr_label_in(X, Env, Stbl) end), "-");
                false -> string:lowercase(al_str(Ty))
            end
        end
    end.

%% Flatten a type expression into a lowercase dashed label (`i64`, `point`, `list-i64`) used to build
%% per-impl function and type names that stay injective across impls of one trait.
% -spec xar_ty_expr_label(any()) -> string().
xar_ty_expr_label(Ty) ->
    case is_atom(Ty) of
        true -> string:lowercase(al_str(Ty));
        false -> case (Ty =:= nil orelse Ty =:= []) of
            true -> "nil";
            false -> case (is_list(Ty) andalso Ty =/= []) of
                true -> string_join(xar_map_list(Ty, fun(X) -> xar_ty_expr_label(X) end), "-");
                false -> string:lowercase(al_str(Ty))
            end
        end
    end.

%% Map a label's bytes to identifier-safe characters, turning separators into `_` so impl labels are
%% legal names in every target.
% -spec xar_label_ident_loop(string(), integer(), integer(), xar_strlist()) -> string().
xar_label_ident_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            C = al_at(S, I),
            xar_label_ident_loop(
                S,
                al_wrap((I + 1)),
                N,
                al_cons(case (((C >= 48) andalso (C =< 57)) orelse
                    ((C >= 65) andalso (C =< 90)) orelse
                    ((C >= 97) andalso (C =< 122))) of
                    true -> al_sub(S, I, al_wrap((I + 1)));
                    false -> "_"
                end, Acc)
            )
    end.

%% Identifier-safe spelling of a label built from a type expression.
% -spec xar_label_ident(string()) -> string().
xar_label_ident(S) ->
    xar_label_ident_loop(S, 0, al_len(S), nil).

%% Module prefix of a canonical slash-qualified key (`"m/ord"` -> `"m"`), or `nil` for a bare key.
% -spec xar_key_mod(string()) -> any().
xar_key_mod(K) ->
    N = al_len(K),
    Sl = xar_last_slash_loop(K, 0, N, -1),
    case ((Sl > 0) andalso (al_wrap((Sl + 1)) < N)) of
        true -> al_sub(K, 0, Sl);
        false -> nil
    end.

%% Unqualified base segment of a canonical key (`"m/ord"` -> `"ord"`, `"ord"` -> `"ord"`).
% -spec xar_key_base(string()) -> string().
xar_key_base(K) ->
    N = al_len(K),
    Sl = xar_last_slash_loop(K, 0, N, -1),
    case ((Sl > 0) andalso (al_wrap((Sl + 1)) < N)) of
        true -> al_sub(K, al_wrap((Sl + 1)), N);
        false -> K
    end.

%% Replace `/` bytes with `-` in a canonical trait key so cross-module impl helper names stay bare identifiers.
% -spec xar_slash_to_dash_loop(string(), integer(), integer(), xar_strlist()) -> string().
xar_slash_to_dash_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xar_slash_to_dash_loop(
                S,
                al_wrap((I + 1)),
                N,
                al_cons(case (al_at(S, I) =:= 47) of
                    true -> "-";
                    false -> al_sub(S, I, al_wrap((I + 1)))
                end, Acc)
            )
    end.

%% Dash-separated spelling of a canonical trait key (`"m/ord"` -> `"m-ord"`).
% -spec xar_slash_to_dash(string()) -> string().
xar_slash_to_dash(S) ->
    xar_slash_to_dash_loop(S, 0, al_len(S), nil).

%% Dashed base name of one impl (`ord-i64` in its declaring module, `m-ord-box` for cross-module impls),
%% the stem every target derives its impl function names from.
% -spec xar_impl_base_raw_in(string(), any(), any()) -> string().
xar_impl_base_raw_in(Tkey, ImplMod, Ty) ->
    Tmod = xar_key_mod(Tkey),
    Tbase = xar_key_base(Tkey),
    Tstem = case ((Tmod =:= nil orelse Tmod =:= []) orelse (Tmod =:= ImplMod)) of
        true -> Tbase;
        false -> xar_slash_to_dash(Tkey)
    end,
    (Tstem ++ "-" ++ xar_ty_expr_label(Ty)).

%% Dashed base name of one impl without module context (`ord-i64`).
% -spec xar_impl_base_raw(any(), any()) -> string().
xar_impl_base_raw(TraitRaw, Ty) ->
    (string:lowercase(TraitRaw) ++ "-" ++ xar_ty_expr_label(Ty)).

%% Rewrite one impl member into a uniquely named top-level `def` (`cmp` -> `ord-i64-cmp`) so the
%% ordinary function renderers emit its body and targets without overloading keep distinct names.
%% A parameterized impl's constraints become the member's constrained generic header.
xar_impl_member_rename(Base, D, Cs) ->
    Hdr = al_car(al_cdr(D)),
    Mraw = case is_atom(Hdr) of
        true -> al_str(Hdr);
        false -> al_str(al_car(Hdr))
    end,
    Nsym = al_sym((Base ++ "-" ++ string:lowercase(Mraw))),
    Own = case is_atom(Hdr) of
        true -> nil;
        false -> al_cdr(Hdr)
    end,
    Tps = xar_append_fast(Cs, Own),
    Nhdr = case (Tps =:= nil orelse Tps =:= []) of
        true -> Nsym;
        false -> al_cons(Nsym, Tps)
    end,
    [al_car(D) | al_cons(Nhdr, al_cdr(al_cdr(D)))].

%% Give an impl member the impl's constrained generic header while keeping its source name, the shape
%% overloading targets (C++20) and Rust impl items render a parameterized impl member from.
xar_impl_member_generic(D, Cs) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> D;
        false ->
            Hdr = al_car(al_cdr(D)),
            Own = case is_atom(Hdr) of
                true -> nil;
                false -> al_cdr(Hdr)
            end,
            Nm = case is_atom(Hdr) of
                true -> Hdr;
                false -> al_car(Hdr)
            end,
            [al_car(D) | al_cons(al_cons(Nm, xar_append_fast(Cs, Own)), al_cdr(al_cdr(D)))]
    end.

%% Method name of an impl member as written in the source.
% -spec xar_impl_member_name(any()) -> string().
xar_impl_member_name(D) ->
    Hdr = al_car(al_cdr(D)),
    case is_atom(Hdr) of
        true -> al_str(Hdr);
        false -> al_str(al_car(Hdr))
    end.

%% All renamed member definitions of an impl using canonical trait key `tkey` and enclosing module `impl-mod`.
% -spec xar_impl_renamed_members_in(any(), string(), any()) -> any().
xar_impl_renamed_members_in(F, Tkey, ImplMod) ->
    {values, _Traw, Ty} = xar_impl_hdr(F),
    Base = xar_impl_base_raw_in(Tkey, ImplMod, Ty),
    Cs = xar_impl_cons(F),
    xar_map_list(xar_impl_members(F), fun(D) -> xar_impl_member_rename(Base, D, Cs) end).

%% All renamed member definitions of an impl without module context.
xar_impl_renamed_members(F) ->
    {values, Traw, Ty} = xar_impl_hdr(F),
    Base = xar_impl_base_raw(Traw, Ty),
    xar_map_list(xar_impl_members(F), fun(D) -> xar_impl_member_rename(Base, D, xar_impl_cons(F)) end).

%% Parameter symbols of a definition's parameter list, the argument names a synthesized forwarder
%% passes straight through.
xar_param_syms(Params, Acc) ->
    case (not (is_list(Params) andalso Params =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            {values, Psym, _Ht, _Ty} = xar_split_typed_item(al_car(Params)),
            xar_param_syms(al_cdr(Params), al_cons(Psym, Acc))
    end.

%% Build the synthesized `(def cmp (params) -> R (ord-i64-cmp x y))` forwarder for one trait method
%% with a single impl record, qualifying the callee with the impl's module when it differs from the trait's module.
% -spec xar_make_forwarder_def_in(string(), string(), any()) -> any().
xar_make_forwarder_def_in(Mlow, Tkey, Rec) ->
    Impl = xar_impl_rec_form(Rec),
    Imod = xar_impl_rec_mod(Rec),
    Tmod = xar_key_mod(Tkey),
    {values, _Traw, Ty} = xar_impl_hdr(Impl),
    D = al_car(xar_filter(
    xar_impl_members(Impl),
    fun(M) -> (string:lowercase(xar_impl_member_name(M)) =:= Mlow) end
)),
    FnBase = (xar_impl_base_raw_in(Tkey, Imod, Ty) ++ "-" ++ Mlow),
    Fn = al_sym(case ((not (Imod =:= nil orelse Imod =:= [])) andalso (not (Imod =:= Tmod))) of
    true -> (Imod ++ "/" ++ FnBase);
    false -> FnBase
end),
    {values, Params, HasRet, Ret} = xar_def_sig_parts(D),
    Call = al_cons(Fn, xar_param_syms(Params, nil)),
    case al_truthy(HasRet) of
        true -> [def, al_sym(Mlow), Params, al_sym("->"), Ret, Call];
        false -> [def, al_sym(Mlow), Params, Call]
    end.

%% Build a synthesized forwarder definition for a bare impl form without module context.
% -spec xar_make_forwarder_def(string(), any()) -> any().
xar_make_forwarder_def(Mlow, Impl) ->
    xar_make_forwarder_def_in(
        Mlow,
        begin
            {values, Traw, _Ty} = xar_impl_hdr(Impl),
            string:lowercase(Traw)
        end,
        al_vec([Impl, nil, #{}, #{}])
    ).

%% Collect one synthesized forwarder per trait method that exactly one impl provides and that the
%% trait owns in its module.
xar_trait_fwd_defs_loop(Mlows, Tkey, Recs, Stbl, Acc) ->
    case (Mlows =:= nil orelse Mlows =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Mlow = al_car(Mlows),
            Defs = xar_filter(Recs, fun(R) -> xar_impl_has_member_p(xar_impl_rec_form(R), Mlow) end),
            xar_trait_fwd_defs_loop(
                al_cdr(Mlows),
                Tkey,
                Recs,
                Stbl,
                case ((Defs =:= nil orelse Defs =:= []) orelse
                    (not al_null(al_cdr(Defs))) orelse
                    (not al_truthy(xar_trait_owns_method_p(Tkey, Mlow, Stbl)))) of
                    true -> Acc;
                    false -> al_cons(xar_make_forwarder_def_in(Mlow, Tkey, al_car(Defs)), Acc)
                end
            )
    end.

%% Synthesized monomorphic forwarder definitions of a trait.
% -spec xar_trait_forwarder_defs(string(), any()) -> any().
xar_trait_forwarder_defs(Tkey, Stbl) ->
    Tf = xar_trait_form_of(Tkey, Stbl),
    Recs = xar_trait_impl_recs(Tkey, Stbl),
    xar_trait_fwd_defs_loop(
        xar_trait_method_lows(Tf, xar_trait_impls(Tkey, Stbl)),
        Tkey,
        Recs,
        Stbl,
        nil
    ).

%% Collect one synthesized definition per trait method that several impls provide, so the name and
%% arity of a dispatching forwarder are registered even where its clauses are emitted by hand.
xar_trait_disp_defs_loop(Mlows, Tkey, Recs, Stbl, Acc) ->
    case (Mlows =:= nil orelse Mlows =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Mlow = al_car(Mlows),
            Defs = xar_filter(Recs, fun(R) -> xar_impl_has_member_p(xar_impl_rec_form(R), Mlow) end),
            xar_trait_disp_defs_loop(
                al_cdr(Mlows),
                Tkey,
                Recs,
                Stbl,
                case ((Defs =:= nil orelse Defs =:= []) orelse
                    al_null(al_cdr(Defs)) orelse
                    (not al_truthy(xar_trait_owns_method_p(Tkey, Mlow, Stbl)))) of
                    true -> Acc;
                    false -> al_cons(xar_make_forwarder_def_in(Mlow, Tkey, al_car(Defs)), Acc)
                end
            )
    end.

%% Synthesized definitions standing in for a trait's multi-impl dispatchers.
% -spec xar_trait_dispatch_defs(string(), any()) -> any().
xar_trait_dispatch_defs(Tkey, Stbl) ->
    Tf = xar_trait_form_of(Tkey, Stbl),
    Recs = xar_trait_impl_recs(Tkey, Stbl),
    xar_trait_disp_defs_loop(
        xar_trait_method_lows(Tf, xar_trait_impls(Tkey, Stbl)),
        Tkey,
        Recs,
        Stbl,
        nil
    ).

%% Return `(values impl-member-defs forwarder-defs)` for an impl resolved under canonical trait key `tkey`
%% and enclosing module `impl-mod`, so callers register impl helpers in `impl-mod` and forwarders in `tmod`.
% -spec xar_impl_expansion_parts_in(any(), string(), any(), any()) -> any().
xar_impl_expansion_parts_in(F, Tkey, ImplMod, Stbl) ->
    Mems = xar_impl_renamed_members_in(F, Tkey, ImplMod),
    Recs = xar_trait_impl_recs(Tkey, Stbl),
    Fwds = case ((not al_truthy(xar_t15_impl_p(F, nil, Stbl))) andalso
        al_truthy(xar_impl_is_last_rec_p(F, ImplMod, Recs))) of
        true -> xar_append_fast(xar_trait_forwarder_defs(Tkey, Stbl), xar_trait_dispatch_defs(Tkey, Stbl));
        false -> nil
    end,
    {values, Mems, Fwds}.

%% Definitions one impl contributes to a target without module context.
xar_impl_expansion_defs(F, Stbl) ->
    {values, Traw, _Ty} = xar_impl_hdr(F),
    {values, Mems, Fwds} = xar_impl_expansion_parts_in(F, string:lowercase(Traw), nil, Stbl),
    xar_append_fast(Mems, Fwds).

%% Replace every `impl` block by its canonical per-impl member definitions in `mod-ctx`/`stbl`,
%% tracking `(import ...)` forms in source order so aliased or unqualified trait impls resolve cleanly.
xar_expand_impl_forms_ctx(Forms, ModCtx, Stbl, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (al_str(al_car(F)) =:= "import") andalso
                (not (Stbl =:= nil orelse Stbl =:= []))) of
                true -> xar_expand_impl_forms_ctx(
                    al_cdr(Forms),
                    xar_mod_ctx_apply_import(ModCtx, F, Stbl),
                    Stbl,
                    al_cons(F, Acc)
                );
                false -> case al_truthy(xar_impl_form_p(F)) of
                    true -> {values, Traw, _Ty} = xar_impl_hdr(F),
                    Cm = case (ModCtx =:= nil orelse ModCtx =:= []) of
                        true -> nil;
                        false -> maps:get("__curmod", ModCtx, nil)
                    end,
                    Tkey = case (Stbl =:= nil orelse Stbl =:= []) of
                        true -> string:lowercase(Traw);
                        false -> xar_resolve_trait_key_ctx(Traw, ModCtx, Stbl)
                    end,
                    xar_expand_impl_forms_ctx(
                        al_cdr(Forms),
                        ModCtx,
                        Stbl,
                        xar_rev_append(xar_impl_renamed_members_in(F, Tkey, Cm), Acc)
                    );
                    false -> xar_expand_impl_forms_ctx(al_cdr(Forms), ModCtx, Stbl, al_cons(F, Acc))
                end
            end
    end.

%% Replace every `impl` block by its canonical per-impl member definitions in scope `env`/`stbl` for name collection.
xar_expand_impl_forms_in(Forms, Env, Stbl, Acc) ->
    Mctx = case (Env =:= nil orelse Env =:= []) of
        true -> xar_mod_ctx_empty(nil);
        false -> xar_env_to_mod_ctx(Env)
    end,
    xar_expand_impl_forms_ctx(Forms, Mctx, Stbl, Acc).

%% Replace every `impl` block by the per-impl definitions it expands to without module context.
xar_expand_impl_forms(Forms, Acc) ->
    xar_expand_impl_forms_in(Forms, nil, nil, Acc).

%% Replace the trait's type variable by `ty` throughout a type expression, so a default method's
%% signature can be restated for one impl's concrete (or parameterized) type.
% -spec xar_subst_tyvar(any(), string(), any()) -> any().
xar_subst_tyvar(X, Tv, Ty) ->
    case (is_atom(X) andalso (string:lowercase(al_str(X)) =:= Tv)) of
        true -> Ty;
        false -> case (is_list(X) andalso X =/= []) of
            true -> al_cons(xar_subst_tyvar(al_car(X), Tv, Ty), xar_subst_tyvar(al_cdr(X), Tv, Ty));
            false -> X
        end
    end.

%% Restate a parameter list with the trait's type variable replaced by `ty` in every annotation.
% local
% -spec xar_subst_params(any(), string(), any(), any()) -> any().
xar_subst_params(Params, Tv, Ty, Acc) ->
    case (not (is_list(Params) andalso Params =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Params),
            xar_subst_params(
                al_cdr(Params),
                Tv,
                Ty,
                al_cons(case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)) andalso al_pairp(al_cdr(P))) of
                    true -> al_cons(al_car(P), xar_subst_tyvar(al_cdr(P), Tv, Ty));
                    false -> P
                end, Acc)
            )
    end.

%% Normalized spelling of a name for cross-target collision checks: lowercase with `-` and `_`
%% removed, so `Ord_list_a`, `ord-list-a` and `OrdListA` all compare equal.
% -spec xar_name_norm(string()) -> string().
xar_name_norm(S) ->
    xar_name_norm_loop(string:lowercase(S), 0, nil).

%% Byte loop of `xar-name-norm`.
% local
% -spec xar_name_norm_loop(string(), integer(), xar_strlist()) -> string().
xar_name_norm_loop(S, I, Acc) ->
    case (I >= al_len(S)) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            C = al_at(S, I),
            xar_name_norm_loop(
                S,
                al_wrap((I + 1)),
                case ((C =:= 45) orelse (C =:= 95)) of
                    true -> Acc;
                    false -> al_cons(al_sub(S, I, al_wrap((I + 1))), Acc)
                end
            )
    end.

%% Add the normalized names a declaration introduces (definition, struct, type, ADT and variant,
%% trait, module members) to `acc`, the set synthesized names must never collide with.
% local
xar_user_norms_loop(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false -> F = al_car(Forms),
        xar_user_norms_loop(
            al_cdr(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F)))) of
                true -> Acc;
                false ->
                    Hn = al_str(al_car(F)),
                    H = al_car(al_cdr(F)),
                    case (Hn =:= "module") of
                        true -> xar_user_norms_loop(al_cdr(al_cdr(F)), Acc);
                        false -> case (Hn =:= "data") of
                            true -> xar_user_norms_variants(
                                al_cdr(al_cdr(F)),
                                al_put(Acc, xar_name_norm(
                                    al_str(case (is_list(H) andalso H =/= []) of
                                        true -> al_car(H);
                                        false -> H
                                    end)
                                ), true)
                            );
                            false -> case (is_atom(H) orelse ((is_list(H) andalso H =/= []) andalso is_atom(al_car(H)))) of
                                true -> al_put(Acc, xar_name_norm(
                al_str(case (is_list(H) andalso H =/= []) of
                    true -> al_car(H);
                    false -> H
                end)
            ), true);
                                false -> case (is_atom(al_car(F)) andalso al_null(al_cdr(F))) of
                                    true -> Acc;
                                    false -> Acc
                                end
                            end
                        end
                    end
            end
        )
    end.

%% Add the normalized name of every ADT variant (bare symbol or `(Variant fields...)`).
% local
xar_user_norms_variants(Vs, Acc) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Acc;
        false -> case is_atom(al_car(Vs)) of
            true -> xar_user_norms_variants(al_cdr(Vs), al_put(Acc, xar_name_norm(al_str(al_car(Vs))), true));
            false -> case (al_pairp(al_car(Vs)) andalso is_atom(al_car(al_car(Vs)))) of
                true -> xar_user_norms_variants(al_cdr(Vs), al_put(Acc, xar_name_norm(al_str(al_car(al_car(Vs)))), true));
                false -> xar_user_norms_variants(al_cdr(Vs), Acc)
            end
        end
    end.

%% Normalized names a program declares, including bare ADT variant symbols.
xar_user_norms(Forms) ->
    xar_user_norms_loop(Forms, #{}).

%% First of `base`, `base2`, `base3`, ... whose normalized spelling is not in `taken`.
% -spec xar_fresh_name(string(), any()) -> string().
xar_fresh_name(Base, Taken) ->
    case ((Taken =:= nil orelse Taken =:= []) orelse (not maps:is_key(xar_name_norm(Base), Taken))) of
        true -> Base;
        false -> xar_fresh_name_loop(Base, 2, Taken)
    end.

%% Suffix search of `xar-fresh-name`.
% local
% -spec xar_fresh_name_loop(string(), integer(), any()) -> string().
xar_fresh_name_loop(Base, K, Taken) ->
    Cand = (Base ++ al_str(K)),
    case maps:is_key(xar_name_norm(Cand), Taken) of
        true -> xar_fresh_name_loop(Base, al_wrap((K + 1)), Taken);
        false -> Cand
    end.

%% Name of the shared function holding a trait default's real body: the `(:alien-default-fn m name)`
%% marker the desugaring left in the trait, else the canonical `ord-default-le` spelling.
% -spec xar_trait_default_fn_sym(any(), string()) -> any().
xar_trait_default_fn_sym(Tf, Mlow) ->
    Hit = al_car(xar_filter(
    al_cdr(al_cdr(Tf)),
    fun(X) -> case al_truthy(xar_t11_marker_p(X)) of
            true ->
                ((al_str(al_car(X)) =:= ":alien-default-fn") andalso
                    al_pairp(al_cdr(X)) andalso
                    (string:lowercase(al_str(al_car(al_cdr(X)))) =:= Mlow));
            false -> nil
        end end
)),
    case ((is_list(Hit) andalso Hit =/= []) andalso al_pairp(al_cdr(al_cdr(Hit)))) of
        true -> al_car(al_cdr(al_cdr(Hit)));
        false ->
            {values, Traw, _Tv} = xar_trait_hdr(Tf),
            al_sym((string:lowercase(Traw) ++ "-default-" ++ Mlow))
    end.

%% Symbol the trait's own scope names a default's shared function by: the `(:alien-default-ref m sym)`
%% marker (module-qualified when the function lives beside impls in another module), else its name.
% -spec xar_trait_default_ref(any(), string()) -> any().
xar_trait_default_ref(Tf, Mlow) ->
    Hit = al_car(xar_filter(
    al_cdr(al_cdr(Tf)),
    fun(X) -> case al_truthy(xar_t11_marker_p(X)) of
            true ->
                ((al_str(al_car(X)) =:= ":alien-default-ref") andalso
                    al_pairp(al_cdr(X)) andalso
                    (string:lowercase(al_str(al_car(al_cdr(X)))) =:= Mlow));
            false -> nil
        end end
)),
    case ((is_list(Hit) andalso Hit =/= []) andalso al_pairp(al_cdr(al_cdr(Hit)))) of
        true -> al_car(al_cdr(al_cdr(Hit)));
        false -> xar_trait_default_fn_sym(Tf, Mlow)
    end.

%% Reference to a shared default function homed in scope `home` from code in scope `from`: the bare
%% name within the same scope or towards the top level, else `module/name`.
% local
% -spec xar_t11_scoped_ref(any(), string(), string()) -> any().
xar_t11_scoped_ref(Nm, Home, From) ->
    case ((Home =:= From) orelse (Home =:= "")) of
        true -> Nm;
        false -> al_sym((al_sub(Home, 1, al_len(Home)) ++ "/" ++ al_str(Nm)))
    end.

%% Pieces of a default method `(def m params [-> R] body...)` as `(values params has-ret ret body)`.
xar_default_parts(D) ->
    Params = al_car(al_cdr(al_cdr(D))),
    Rest = al_cdr(al_cdr(al_cdr(D))),
    HasRet = case (is_list(Rest) andalso Rest =/= []) of
        true ->
            case is_atom(al_car(Rest)) of
                true ->
                    case al_truthy(xar_str_eq2(al_str(al_car(Rest)), "->", "|->|")) of
                        true ->
                            al_pairp(al_cdr(Rest));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    {values, Params, HasRet, case al_truthy(HasRet) of
    true -> al_car(al_cdr(Rest));
    false -> nil
end, case al_truthy(HasRet) of
    true -> al_cdr(al_cdr(Rest));
    false -> Rest
end}.

%% Constraint entry `(a Ord Eq Base ...)` naming the trait and its transitive supertraits, the bound a
%% Rust default body needs so every inherited method resolves through `Self::`.
xar_trait_self_bound(F, Tvsym, Lookup) ->
    [Tvsym | al_cons(al_car(al_car(al_cdr(F))), xar_map_list(xar_trait_super_closure(F, Lookup), fun(R) -> al_sym(R) end))].

%% True when a default method's signature mentions the trait's type variable (a parameter or the
%% return type), the case its shared function must be generic over.
% local
% -spec xar_default_mentions_tyvar_p(any(), any(), any(), string()) -> boolean().
xar_default_mentions_tyvar_p(Params, HasRet, Ret, Tyvar) ->
    case (not (Tyvar =:= "")) of
        true ->
            case (not (xar_subst_params(Params, Tyvar, 'xar-no-tyvar', nil) =:= xar_strip_nonlist(Params))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(HasRet) of
                        true ->
                            (not (xar_subst_tyvar(Ret, Tyvar, 'xar-no-tyvar') =:= Ret));
                        false -> nil
                    end
            end;
        false -> nil
    end.

%% Normalize a parameter list to a proper list for comparisons (a dotted or atom tail is dropped).
% local
xar_strip_nonlist(Xs) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> al_cons(al_car(Xs), xar_strip_nonlist(al_cdr(Xs)));
        false -> nil
    end.

%% Shared module-private function carrying one default's real body: `(def- (ord-default-le (a Ord)) ...)`
%% (the trait bound implies its supertraits). Go leaves the parameter unconstrained because its trait
%% dictionaries live on impl structs, never on the type itself; a default whose signature never
%% mentions the type variable stays a plain function, since no call could infer it.
% -spec xar_trait_default_fn_def(any(), any(), string()) -> any().
xar_trait_default_fn_def(F, D, Lang) ->
    {values, _Traw, Tyvar} = xar_trait_hdr(F),
    {values, Params, HasRet, Ret, Body} = xar_default_parts(D),
    Nm = xar_trait_default_fn_sym(F, string:lowercase(al_str(al_car(al_cdr(D))))),
    Generic = xar_default_mentions_tyvar_p(Params, HasRet, Ret, Tyvar),
    Tp = case (Lang =:= "go") of
        true -> al_car(al_cdr(al_car(al_cdr(F))));
        false -> [al_car(al_cdr(al_car(al_cdr(F)))), al_car(al_car(al_cdr(F)))]
    end,
    Hdr = case al_truthy(Generic) of
        true -> [Nm, Tp];
        false -> Nm
    end,
    case al_truthy(HasRet) of
        true -> ['def-' | [Hdr | [Params | [al_sym("->") | al_cons(Ret, Body)]]]];
        false -> ['def-' | [Hdr | al_cons(Params, Body)]]
    end.

%% True for a default whose type variable appears in its return type but in no parameter: no call can
%% infer a shared generic function's type parameter, so each impl gets the body monomorphized instead.
% -spec xar_default_mono_p(any(), any()) -> boolean().
xar_default_mono_p(F, D) ->
    {values, _Traw, Tyvar} = xar_trait_hdr(F),
    {values, Params, HasRet, Ret, _Body} = xar_default_parts(D),
    case (not (Tyvar =:= "")) of
        true ->
            case (xar_subst_params(Params, Tyvar, 'xar-no-tyvar', nil) =:= xar_strip_nonlist(Params)) of
                true ->
                    case al_truthy(HasRet) of
                        true ->
                            (not (xar_subst_tyvar(Ret, Tyvar, 'xar-no-tyvar') =:= Ret));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Per-impl stub for an omitted default method: the default's signature restated for the impl type,
%% forwarding to the shared default function (or, for a return-only type variable, carrying the
%% monomorphized body itself), so every target's impl machinery sees a full method set.
% -spec xar_trait_default_stub(any(), any(), any(), string()) -> any().
xar_trait_default_stub(F, D, Ty, Scope) ->
    {values, _Traw, Tyvar} = xar_trait_hdr(F),
    {values, Params, HasRet, Ret, Body} = xar_default_parts(D),
    Fn = xar_t11_scoped_ref(
        xar_trait_default_fn_sym(F, string:lowercase(al_str(al_car(al_cdr(D))))),
        xar_trait_default_home(F),
        Scope
    ),
    Ps = case (Tyvar =:= "") of
        true -> Params;
        false -> xar_subst_params(Params, Tyvar, Ty, nil)
    end,
    Tail = case al_truthy(xar_default_mono_p(F, D)) of
        true -> Body;
        false -> [al_cons(Fn, xar_param_syms(xar_strip_rest_marker(Params, nil), nil))]
    end,
    case al_truthy(HasRet) of
        true ->
            [def | [al_car(al_cdr(D)) | [Ps | [al_sym("->") | al_cons(case (Tyvar =:= "") of
    true -> Ret;
    false -> xar_subst_tyvar(Ret, Tyvar, Ty)
end, Tail)]]]];
        false -> [def | [al_car(al_cdr(D)) | al_cons(Ps, Tail)]]
    end.

%% Lowercased names of the monomorphized (return-only type variable) defaults an impl inherits.
xar_impl_mono_stub_lows(F) ->
    Hit = al_car(xar_filter(
    al_cdr(al_cdr(F)),
    fun(X) -> ((is_list(X) andalso X =/= []) andalso
            is_atom(al_car(X)) andalso
            (al_str(al_car(X)) =:= ":alien-default-mono")) end
)),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> nil;
        false -> al_cdr(Hit)
    end.

%% Marker an impl carries naming the default methods it inherits, so targets with native defaults
%% (Rust trait defaults, Go embedding) skip the stub and reach the trait's own default instead.
xar_impl_default_stub_lows(F) ->
    Hit = al_car(xar_filter(
    al_cdr(al_cdr(F)),
    fun(X) -> ((is_list(X) andalso X =/= []) andalso
            is_atom(al_car(X)) andalso
            (al_str(al_car(X)) =:= ":alien-default-stubs")) end
)),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> nil;
        false -> al_cdr(Hit)
    end.

%% True when an impl member is a synthesized default stub rather than a user override.
% -spec xar_impl_member_stub_p(any(), any()) -> boolean().
xar_impl_member_stub_p(F, D) ->
    xar_str_in_list_p(string:lowercase(xar_impl_member_name(D)), xar_impl_default_stub_lows(F)).

%% True when a top-level form is a shared default function the desugaring synthesized (its name is
%% registered under `__synth_defs`), which annotations must never present as user source.
% -spec xar_synth_def_p(any(), any()) -> boolean().
xar_synth_def_p(F, Stbl) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case is_atom(al_car(F)) of
                true ->
                    case al_pairp(al_cdr(F)) of
                        true ->
                            case (not (Stbl =:= nil orelse Stbl =:= [])) of
                                true ->
                                    case maps:is_key("__synth_defs", Stbl) of
                                        true ->
                                            begin
                                                H = al_car(al_cdr(F)),
                                                maps:is_key(string:lowercase(al_str(case (is_list(H) andalso H =/= []) of
    true -> al_car(H);
    false -> H
end)), maps:get("__synth_defs", Stbl, nil))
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

%% Lowercased shared default-function names a marked trait records.
xar_trait_synth_names(Tf) ->
    xar_map_list(
        xar_filter(
            al_cdr(al_cdr(Tf)),
            fun(X) -> case al_truthy(xar_t11_marker_p(X)) of
                    true ->
                        ((al_str(al_car(X)) =:= ":alien-default-fn") andalso al_pairp(al_cdr(al_cdr(X))));
                    false -> nil
                end end
        ),
        fun(X_1) -> string:lowercase(al_str(al_car(al_cdr(al_cdr(X_1))))) end
    ).

%% Canonical Wave-T11 key of a trait declared in `scope`: the scope path and the lowercased trait
%% name (`Ord` at the top level is `"/ord"`, `Ord` inside `ma` is `"/ma/ord"`), so two modules
%% declaring same-name traits never share one table entry, home scope or default-function name.
% local
% -spec xar_t11_decl_key(string(), string()) -> string().
xar_t11_decl_key(Raw, Scope) ->
    (Scope ++ "/" ++ string:lowercase(Raw)).

%% Enclosing scope of a Wave-T11 scope path (`"/ma/mb"` -> `"/ma"`, `"/ma"` and `""` -> `""`).
% local
% -spec xar_t11_scope_up(string()) -> string().
xar_t11_scope_up(Scope) ->
    Sl = xar_last_slash_loop(Scope, 0, al_len(Scope), -1),
    case (Sl > 0) of
        true -> al_sub(Scope, 0, Sl);
        false -> ""
    end.

%% Nearest key of `keys` naming `low` as seen from `scope`: that scope first, then each enclosing
%% scope out to the top level, `nil` when no enclosing scope declares it.
% local
% -spec xar_t11_key_up(string(), string(), any()) -> any().
xar_t11_key_up(Low, Scope, Keys) ->
    K = (Scope ++ "/" ++ Low),
    case maps:is_key(K, Keys) of
        true -> K;
        false -> case (Scope =:= "") of
            true -> nil;
            false -> xar_t11_key_up(Low, xar_t11_scope_up(Scope), Keys)
        end
    end.

%% The one key of `ks` whose base segment is `base`, or `nil` when none or several match: the
%% last-resort fallback that keeps an aliased or re-exported trait spelling resolving while a
%% genuinely ambiguous same-name pair stays scope-resolved.
% local
% -spec xar_t11_key_by_base(any(), string(), any()) -> any().
xar_t11_key_by_base(Ks, Base, Hit) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Hit;
        false -> case (not (xar_key_base(al_car(Ks)) =:= Base)) of
            true -> xar_t11_key_by_base(al_cdr(Ks), Base, Hit);
            false -> case (Hit =:= nil orelse Hit =:= []) of
                true -> xar_t11_key_by_base(al_cdr(Ks), Base, al_car(Ks));
                false -> nil
            end
        end
    end.

%% Canonical key the trait reference `traw` names from `scope`: a module-qualified spelling as an
%% absolute path first, then the nearest enclosing scope, then the sole trait of that base name.
% local
% -spec xar_t11_resolve_key(string(), string(), any()) -> any().
xar_t11_resolve_key(Traw, Scope, Keys) ->
    Low = string:lowercase(Traw),
    Abs = case (bytes_find_byte(Low, 0, 47) >= 0) of
        true -> ("/" ++ Low);
        false -> ""
    end,
    Hit = case ((al_len(Abs) > 0) andalso maps:is_key(Abs, Keys)) of
        true -> Abs;
        false -> xar_t11_key_up(Low, Scope, Keys)
    end,
    case (Hit =:= nil orelse Hit =:= []) of
        true -> xar_t11_key_by_base(maps:keys(Keys), xar_key_base(Low), nil);
        false -> Hit
    end.

%% True when a shared default-function name is already claimed: by user source anywhere, or by
%% another defaulting trait whose shared functions are homed in the same scope.
% local
% -spec xar_t11_name_claimed_p(string(), string(), any(), any()) -> boolean().
xar_t11_name_claimed_p(Nm, Home, Taken, Claims) ->
    Norm = xar_name_norm(Nm),
    (maps:is_key(Norm, Taken) orelse maps:is_key((Home ++ "|" ++ Norm), Claims)).

%% Suffix search of `xar-t11-fresh-in-home`.
% local
% -spec xar_t11_fresh_in_home_loop(string(), integer(), string(), any(), any()) -> string().
xar_t11_fresh_in_home_loop(Base, K, Home, Taken, Claims) ->
    Cand = (Base ++ al_str(K)),
    case al_truthy(xar_t11_name_claimed_p(Cand, Home, Taken, Claims)) of
        true -> xar_t11_fresh_in_home_loop(Base, al_wrap((K + 1)), Home, Taken, Claims);
        false -> Cand
    end.

%% `base`, or the first numbered variant of it that no user definition and no trait homed in `home`
%% has claimed.
% local
% -spec xar_t11_fresh_in_home(string(), string(), any(), any()) -> string().
xar_t11_fresh_in_home(Base, Home, Taken, Claims) ->
    case al_truthy(xar_t11_name_claimed_p(Base, Home, Taken, Claims)) of
        true -> xar_t11_fresh_in_home_loop(Base, 2, Home, Taken, Claims);
        false -> Base
    end.

%% Fresh shared-function names for a trait's defaults, threading the per-home claim set so two
%% same-name traits whose functions land in one scope never claim the same name.
% local
% -spec xar_t11_fresh_names(string(), string(), any(), any(), any(), any()) -> any().
xar_t11_fresh_names(Base, Home, Ms, Taken, Claims, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> {values, lists:reverse(Acc), Claims};
        false ->
            Nm = xar_t11_fresh_in_home((Base ++ "-default-" ++ al_car(Ms)), Home, Taken, Claims),
            xar_t11_fresh_names(
                Base,
                Home,
                al_cdr(Ms),
                Taken,
                al_put(Claims, (Home ++ "|" ++ xar_name_norm(Nm)), true),
                al_cons(al_sym(Nm), Acc)
            )
    end.

%% Give each default of a trait a collision-free shared function name, recorded as
%% `(:alien-default-fn m name)` markers appended to the trait form; returns the marked trait and the
%% per-home claim set extended with the names it minted.
% local
% -spec xar_t11_name_defaults(any(), any(), any(), string(), string(), any()) -> any().
xar_t11_name_defaults(F, Taken, Claims, Scope, Tkey, Homes) ->
    {values, Traw, _Tv} = xar_trait_hdr(F),
    Ms = xar_trait_default_lows(F),
    Home = al_map_get_or(Homes, Tkey, Scope),
    {values, Names, Claims2} = xar_t11_fresh_names(string:lowercase(Traw), Home, Ms, Taken, Claims, nil),
    {values, xar_append_fast(
    F,
    xar_append_fast(
        xar_map_list(
            xar_zip_pairs(Ms, Names, nil),
            fun(P) -> [al_sym(":alien-default-fn"), al_sym(al_car(P)), al_cdr(P)] end
        ),
        al_cons([al_sym(":alien-default-home"), Home], xar_map_list(
            xar_zip_pairs(Ms, Names, nil),
            fun(P_1) -> [al_sym(":alien-default-ref"), al_sym(al_car(P_1)), xar_t11_scoped_ref(al_cdr(P_1), Home, Scope)] end
        ))
    )
), Claims2}.

%% Pair two lists element-wise into `(a . b)` conses.
% local
xar_zip_pairs(Xs, Ys, Acc) ->
    case ((not (is_list(Xs) andalso Xs =/= [])) orelse (not (is_list(Ys) andalso Ys =/= []))) of
        true -> lists:reverse(Acc);
        false -> xar_zip_pairs(al_cdr(Xs), al_cdr(Ys), al_cons(al_cons(al_car(Xs), al_car(Ys)), Acc))
    end.

%% Home scope a marked trait recorded for its shared default functions.
% local
% -spec xar_trait_default_home(any()) -> string().
xar_trait_default_home(Tf) ->
    Hit = al_car(xar_filter(
    al_cdr(al_cdr(Tf)),
    fun(X) -> case al_truthy(xar_t11_marker_p(X)) of
            true ->
                (al_str(al_car(X)) =:= ":alien-default-home");
            false -> nil
        end end
)),
    case ((is_list(Hit) andalso Hit =/= []) andalso al_pairp(al_cdr(Hit))) of
        true -> al_car(al_cdr(Hit));
        false -> ""
    end.

%% Rewrite every defaulting trait (top level and inside inline modules) with its default-name
%% markers, and collect the rewritten traits into a `canonical-key -> trait-form` table; the claimed
%% name set is threaded so names minted in one scope stay distinct from those minted in another.
% local
% -spec xar_t11_mark_traits(any(), any(), string(), any(), any(), any(), any()) -> any().
xar_t11_mark_traits(Forms, Taken, Scope, Homes, Tbl, Claims, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> {values, lists:reverse(Acc), Tbl, Claims};
        false ->
            F = al_car(Forms),
            case (al_truthy(xar_trait_form_p(F)) andalso
                (not al_truthy(xar_t15_trait_p(F))) andalso
                (not al_null(xar_trait_defaults(F)))) of
                true -> {values, Traw, _Tv} = xar_trait_hdr(F),
                Tkey = xar_t11_decl_key(Traw, Scope),
                {values, Nf, Claims2} = xar_t11_name_defaults(F, Taken, Claims, Scope, Tkey, Homes),
                xar_t11_mark_traits(
                    al_cdr(Forms),
                    Taken,
                    Scope,
                    Homes,
                    al_put(Tbl, Tkey, Nf),
                    Claims2,
                    al_cons(Nf, Acc)
                );
                false -> case ((is_list(F) andalso F =/= []) andalso
                    is_atom(al_car(F)) andalso
                    (al_str(al_car(F)) =:= "module") andalso
                    al_pairp(al_cdr(F))) of
                    true -> {values, Body, Tbl2, Claims2_1} = xar_t11_mark_traits(
                        al_cdr(al_cdr(F)),
                        Taken,
                        (Scope ++ "/" ++ string:lowercase(al_str(al_car(al_cdr(F))))),
                        Homes,
                        Tbl,
                        Claims,
                        nil
                    ),
                    xar_t11_mark_traits(
                        al_cdr(Forms),
                        Taken,
                        Scope,
                        Homes,
                        Tbl2,
                        Claims2_1,
                        al_cons([al_car(F) | al_cons(al_car(al_cdr(F)), Body)], Acc)
                    );
                    false -> xar_t11_mark_traits(al_cdr(Forms), Taken, Scope, Homes, Tbl, Claims, al_cons(F, Acc))
                end
            end
    end.

%% Set of the canonical keys of every defaulting trait (top level and in modules).
% local
% -spec xar_t11_dflt_keys(any(), string(), any()) -> any().
xar_t11_dflt_keys(Forms, Scope, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false -> case (al_truthy(xar_trait_form_p(al_car(Forms))) andalso
            (not al_truthy(xar_t15_trait_p(al_car(Forms)))) andalso
            (not al_null(xar_trait_defaults(al_car(Forms))))) of
            true -> xar_t11_dflt_keys(
                al_cdr(Forms),
                Scope,
                begin
                    {values, Traw, _Tv} = xar_trait_hdr(al_car(Forms)),
                    al_put(Acc, xar_t11_decl_key(Traw, Scope), true)
                end
            );
            false -> case (al_pairp(al_car(Forms)) andalso
                is_atom(al_car(al_car(Forms))) andalso
                (al_str(al_car(al_car(Forms))) =:= "module") andalso
                al_pairp(al_cdr(al_car(Forms)))) of
                true -> xar_t11_dflt_keys(
                    al_cdr(Forms),
                    Scope,
                    xar_t11_dflt_keys(
                        al_cdr(al_cdr(al_car(Forms))),
                        (Scope ++ "/" ++ string:lowercase(al_str(al_car(al_cdr(al_car(Forms)))))),
                        Acc
                    )
                );
                false -> xar_t11_dflt_keys(al_cdr(Forms), Scope, Acc)
            end
        end
    end.

%% Complete one impl with stubs for the defaults it omits plus the marker naming them.
% local
% -spec xar_t11_fill_impl(any(), any(), string()) -> any().
xar_t11_fill_impl(F, Tbl, Scope) ->
    {values, Traw, Ty} = xar_impl_hdr(F),
    Tkey = xar_t11_resolve_key(Traw, Scope, Tbl),
    Tf = case (Tkey =:= nil orelse Tkey =:= []) of
        true -> nil;
        false -> maps:get(Tkey, Tbl, nil)
    end,
    case (Tf =:= nil orelse Tf =:= []) of
        true -> F;
        false ->
            Have = xar_map_list(xar_impl_members(F), fun(D) -> string:lowercase(xar_impl_member_name(D)) end),
            Miss = xar_filter(
                xar_trait_defaults(Tf),
                fun(D_1) -> (not al_truthy(xar_str_in_list_p(string:lowercase(al_str(al_car(al_cdr(D_1)))), Have))) end
            ),
            case (Miss =:= nil orelse Miss =:= []) of
                true -> F;
                false ->
                    xar_append_fast(
                        F,
                        [al_cons(al_sym(":alien-default-stubs"), xar_map_list(Miss, fun(D_2) -> string:lowercase(al_str(al_car(al_cdr(D_2)))) end)) | al_cons(al_cons(al_sym(":alien-default-mono"), xar_map_list(
                            xar_filter(Miss, fun(D_3) -> xar_default_mono_p(Tf, D_3) end),
                            fun(D_4) -> string:lowercase(al_str(al_car(al_cdr(D_4)))) end
                        )), xar_map_list(Miss, fun(D_5) -> xar_trait_default_stub(Tf, D_5, Ty, Scope) end))]
                    )
            end
    end.

%% Shared default functions of the defaulting traits homed in one scope (a return-only type variable
%% default has no callable shared generic in C++20 or Go, whose impls carry its body instead).
% local
% -spec xar_t11_scope_default_fns(any(), any(), string(), any()) -> any().
xar_t11_scope_default_fns(Tlows, Tbl, Lang, Acc) ->
    case (Tlows =:= nil orelse Tlows =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Tf = maps:get(al_car(Tlows), Tbl, nil),
            xar_t11_scope_default_fns(
                al_cdr(Tlows),
                Tbl,
                Lang,
                xar_rev_append(
                    xar_map_list(
                        xar_filter(
                            xar_trait_defaults(Tf),
                            fun(D) -> (not (al_truthy(xar_str_eq2(Lang, "cpp", "go")) andalso al_truthy(xar_default_mono_p(Tf, D)))) end
                        ),
                        fun(D_1) -> xar_trait_default_fn_def(Tf, D_1, Lang) end
                    ),
                    Acc
                )
            )
    end.

%% Scope (`""` for the top level, else the module path) where each defaulting trait's shared functions
%% live: beside its last impl, where its forwarders are emitted, else beside the trait itself.
% local
% -spec xar_t11_home_scopes(any(), string(), any(), any()) -> any().
xar_t11_home_scopes(Forms, Scope, Tbl, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            xar_t11_home_scopes(
                al_cdr(Forms),
                Scope,
                Tbl,
                case (al_truthy(xar_trait_form_p(F)) andalso (not al_null(xar_trait_defaults(F)))) of
                    true -> {values, Traw, _Tv} = xar_trait_hdr(F),
                    K = xar_t11_decl_key(Traw, Scope),
                    case maps:is_key(("i:" ++ K), Acc) of
                        true -> Acc;
                        false -> al_put(Acc, K, Scope)
                    end;
                    false -> case al_truthy(xar_impl_form_p(F)) of
                        true -> {values, Traw_1, _Ty} = xar_impl_hdr(F),
                        K_1 = xar_t11_resolve_key(Traw_1, Scope, Tbl),
                        case (K_1 =:= nil orelse K_1 =:= []) of
                            true -> Acc;
                            false -> al_put(al_put(Acc, K_1, Scope), ("i:" ++ K_1), true)
                        end;
                        false -> case ((is_list(F) andalso F =/= []) andalso
                            is_atom(al_car(F)) andalso
                            (al_str(al_car(F)) =:= "module") andalso
                            al_pairp(al_cdr(F))) of
                            true -> xar_t11_home_scopes(
                                al_cdr(al_cdr(F)),
                                (Scope ++ "/" ++ string:lowercase(al_str(al_car(al_cdr(F))))),
                                Tbl,
                                Acc
                            );
                            false -> Acc
                        end
                    end
                end
            )
    end.

%% Traits whose shared default functions are homed in `scope`.
% local
% -spec xar_t11_scope_traits(any(), string(), any()) -> any().
xar_t11_scope_traits(Homes, Scope, Tbl) ->
    xar_filter(maps:keys(Tbl), fun(K) -> (al_map_get_or(Homes, K, "") =:= Scope) end).

%% Fill impls and append each scope's shared default functions at the end of that scope (the top
%% level or an inline module body), keeping positional docblock indices aligned. Rust renders
%% defaults inside the trait and gets stubs only.
% local
% -spec xar_t11_fill_scope(any(), any(), string(), string(), any()) -> any().
xar_t11_fill_scope(Forms, Tbl, Lang, Scope, Homes) ->
    Filled = xar_map_list(
        Forms,
        fun(F) -> case al_truthy(xar_impl_form_p(F)) of
                true -> xar_t11_fill_impl(F, Tbl, Scope);
                false -> case ((is_list(F) andalso F =/= []) andalso
                    is_atom(al_car(F)) andalso
                    (al_str(al_car(F)) =:= "module") andalso
                    al_pairp(al_cdr(F))) of
                    true -> [al_car(F) | al_cons(al_car(al_cdr(F)), xar_t11_fill_scope(
            al_cdr(al_cdr(F)),
            Tbl,
            Lang,
            (Scope ++ "/" ++ string:lowercase(al_str(al_car(al_cdr(F))))),
            Homes
        ))];
                    false -> F
                end
            end end
    ),
    case (Lang =:= "rust") of
        true -> Filled;
        false ->
            xar_append_fast(
                Filled,
                xar_t11_scope_default_fns(xar_t11_scope_traits(Homes, Scope, Tbl), Tbl, Lang, nil)
            )
    end.

%% Wave-T11 pre-pass: name each default's shared function collision-free, stub omitted default
%% methods into every impl (descending into inline modules) and home the shared functions.
% -spec xar_t11_desugar(any(), string()) -> any().
xar_t11_desugar(Forms, Lang) ->
    Taken = xar_user_norms(Forms),
    Homes = xar_t11_home_scopes(Forms, "", xar_t11_dflt_keys(Forms, "", #{}), #{}),
    {values, Marked, Tbl, _Claims} = xar_t11_mark_traits(Forms, Taken, "", Homes, #{}, #{}, nil),
    case (al_len(maps:keys(Tbl)) =:= 0) of
        true -> Forms;
        false -> xar_t11_fill_scope(Marked, Tbl, Lang, "", Homes)
    end.

%% Numeric kind of a type annotation: `int` for the exact integer, `num` for any number (`number` is
%% its alias), else `nil`.
xar_num_kind_of_type(Ty) ->
    case is_atom(Ty) of
        true ->
            S = string:lowercase(al_str(Ty)),
            case (S =:= "int") of
                true -> int;
                false -> case al_truthy(xar_str_eq2(S, "num", "number")) of
                    true -> num;
                    false -> nil
                end
            end;
        false -> nil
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

