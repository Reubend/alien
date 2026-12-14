% [Alien pure view (erlang) | 82 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xao_t15_space_name_p/1, xao_t15_kw_sym_p/1, xao_t15_rec_head_p/1, xao_t15_pimpl_shape_p/1, xao_t15_tvar_p/1, xao_t15_impl_head_ok_p/1, xao_t15_pimpl_form_p/1, xao_t15_cimpl_form_p/1, xao_t15_assoc_decl_p/1, xao_t15_trait_form_p/1, xao_t15_hdr_pre/1, xao_t15_hdr_where/1, xao_t15_hdr_has_where_p/1, xao_t15_constraint_ok_p/1, xao_t15_hdr_where_ok_p/1, xao_t15_max_rec_depth/0, xao_t15_rec_depth/2, xao_t15_rec_key_p/1, xao_t15_rec_field_types/4, xao_t15_rec_app_fields/3, xao_t15_assoc_key/1, xao_t15_assoc_name_p/2, xao_t15_decl_kind/3, xao_t15_reg_assoc/3, xao_t15_unsafe_forms_p/1, xao_t15_litget_names/0, xao_t15_lit_key_p/1, xao_t15_lit_key_name/1, xao_t15_litmap_entries/1, xao_t15_litget_step/4, xao_t15_binder_names/1, xao_t15_form_iv/2, xao_t15_lg_expr_d/5, xao_t15_lg_expr/4, xao_t15_form_shadow/2, xao_t15_lg_opaque_head_p/1, xao_t15_litget_body/4, xao_t15_litget_flag/0, xao_t15_litget_on_p/2, xao_t15_assoc_binding_p/1, xao_t15_drop_assoc_bindings/1]).

%% Wave-T15 reserves every declared name that starts with a space: Alien `|...|` symbols can begin with one, and the
%% checker's record encoding uses space-led names, so no user declaration may ever spell one.
% -spec xao_t15_space_name_p(string()) -> boolean().
xao_t15_space_name_p(S) ->
    ((al_len(S) > 0) andalso (al_at(S, 0) =:= 32)).

%% Keyword symbols (`:where`, `:type`, `:opt`, `:host`) are never type parameters, trait names or type names.
% -spec xao_t15_kw_sym_p(any()) -> boolean().
xao_t15_kw_sym_p(X) ->
    case al_truthy(xao_non_nil_sym_p(X)) of
        true ->
            begin
                S = al_str(X),
                ((al_len(S) > 0) andalso (al_at(S, 0) =:= 58))
            end;
        false -> nil
    end.

%% Case-folded name test used for the reserved Wave-T15 heads and keywords.
% local
% -spec xao_t15_sym_is_p(any(), string()) -> boolean().
xao_t15_sym_is_p(X, Name) ->
    case al_truthy(xao_non_nil_sym_p(X)) of
        true ->
            (string:lowercase(al_str(X)) =:= Name);
        false -> nil
    end.

%% Recognize the `record` / `!record` type heads of a structural record type.
% -spec xao_t15_rec_head_p(any()) -> boolean().
xao_t15_rec_head_p(X) ->
    case xao_t15_sym_is_p(X, "record") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xao_t15_sym_is_p(X, "!record")
    end.

%% Shared Wave-T15 parameterized-impl rule (design 2.2): `(impl X Y ...)` is parameterized iff Y is a proper list whose
%% head is a symbol that is neither a def-family head nor a keyword, so `(impl (Seq str) (:type Elem i64) ...)` and
%% `(impl (T i64) (def- ...))` stay concrete while `(impl (a) (Seq (list a)) ...)` is parameterized.
% -spec xao_t15_pimpl_shape_p(any()) -> boolean().
xao_t15_pimpl_shape_p(F) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case al_truthy(xao_proper_list_p(F)) of
                true ->
                    case (xao_proper_list_len(F) >= 3) of
                        true ->
                            begin
                                Y = al_nth(2, F),
                                case (is_list(Y) andalso Y =/= []) of
                                    true ->
                                        case al_truthy(xao_proper_list_p(Y)) of
                                            true ->
                                                case al_truthy(xao_non_nil_sym_p(al_car(Y))) of
                                                    true ->
                                                        ((not al_truthy(xao_defun_head_p(al_car(Y)))) andalso
                                                            (not al_truthy(xao_t15_kw_sym_p(al_car(Y)))));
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
            end;
        false -> nil
    end.

%% A trait, impl-variable or type-parameter symbol: a trait name that is also not a keyword.
% -spec xao_t15_tvar_p(any()) -> boolean().
xao_t15_tvar_p(X) ->
    case al_truthy(xao_trait_name_p(X)) of
        true ->
            (not al_truthy(xao_t15_kw_sym_p(X)));
        false -> nil
    end.

%% Validate a list of distinct type variables, at least `min` long.
% local
% -spec xao_t15_tvars_ok_p(any(), xao_str_set(), integer(), integer()) -> boolean().
xao_t15_tvars_ok_p(Xs, Seen, N, Min) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> (N >= Min);
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case (not al_truthy(xao_t15_tvar_p(al_car(Xs)))) of
                true -> nil;
                false -> Low = string:lowercase(al_str(al_car(Xs))),
                case maps:is_key(Low, Seen) of
                    true -> nil;
                    false -> xao_t15_tvars_ok_p(al_cdr(Xs), al_put(Seen, Low, true), al_wrap((N + 1)), Min)
                end
            end
        end
    end.

%% An impl target position: a non-keyword, non-space-led type name or a symbol-headed type application.
% local
% -spec xao_t15_impl_target_ok_p(any()) -> boolean().
xao_t15_impl_target_ok_p(Ty) ->
    case al_truthy(xao_non_nil_sym_p(Ty)) of
        true -> ((not al_truthy(xao_t15_kw_sym_p(Ty))) andalso
            (not al_truthy(xao_t15_space_name_p(al_str(Ty)))));
        false -> case al_truthy(xao_impl_type_expr_ok_p(Ty)) of
            true ->
                case al_truthy(xao_t15_impl_target_ok_p(al_car(Ty))) of
                    true ->
                        (not al_truthy(xao_t15_rec_head_p(al_car(Ty))));
                    false -> nil
                end;
            false -> nil
        end
    end.

%% Validate every impl target position of an N-ary `(Trait T1 ... Tn)` head.
% local
% -spec xao_t15_impl_targets_ok_p(any(), integer()) -> boolean().
xao_t15_impl_targets_ok_p(Ts, N) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> (N >= 1);
        false -> case (not (is_list(Ts) andalso Ts =/= [])) of
            true -> nil;
            false -> case al_truthy(xao_t18b_eff_arg_p(al_car(Ts))) of
                true -> case (N >= 1) of true -> xao_t18b_eff_tail_p(Ts); false -> nil end;
                false -> case al_truthy(xao_t15_impl_target_ok_p(al_car(Ts))) of
                    true -> xao_t15_impl_targets_ok_p(al_cdr(Ts), al_wrap((N + 1)));
                    false -> nil
                end
            end
        end
    end.

%% An N-ary impl head `(Trait T1 ... Tn)` with N >= 1 well-formed target positions.
% -spec xao_t15_impl_head_ok_p(any()) -> boolean().
xao_t15_impl_head_ok_p(H) ->
    case (is_list(H) andalso H =/= []) of
        true ->
            case al_truthy(xao_proper_list_p(H)) of
                true ->
                    case al_truthy(xao_t15_tvar_p(al_car(H))) of
                        true ->
                            xao_t15_impl_targets_ok_p(al_cdr(H), 0);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Validate a parameterized impl's variable declarations: bare `a` or `(a Trait ...)`, pairwise distinct, at least one.
% local
% -spec xao_t15_pimpl_decls_ok_p(any(), xao_str_set(), integer()) -> boolean().
xao_t15_pimpl_decls_ok_p(Ds, Seen, N) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> (N > 0);
        false -> case (not (is_list(Ds) andalso Ds =/= [])) of
            true -> nil;
            false -> D = al_car(Ds),
            V = case (is_list(D) andalso D =/= []) of
                true -> al_car(D);
                false -> D
            end,
            case ((not al_truthy(xao_t15_tvar_p(V))) orelse
                ((is_list(D) andalso D =/= []) andalso (not al_truthy(xao_fn_hdr_constraint_p(D)))) orelse
                maps:is_key(string:lowercase(al_str(V)), Seen)) of
                true -> nil;
                false ->
                    xao_t15_pimpl_decls_ok_p(
                        al_cdr(Ds),
                        al_put(Seen, string:lowercase(al_str(V)), true),
                        al_wrap((N + 1))
                    )
            end
        end
    end.

%% Wave-T15 parameterized impl `(impl (tpdecl ...) (Trait P1 ... Pn) member ...)`.
% -spec xao_t15_pimpl_form_p(any()) -> boolean().
xao_t15_pimpl_form_p(F) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case (al_car(F) =:= impl) of
                true ->
                    case al_truthy(xao_t15_pimpl_shape_p(F)) of
                        true ->
                            case (al_truthy(xao_t15_pimpl_decls_ok_p(al_car(al_cdr(F)), #{}, 0)) orelse
                                al_truthy(xao_fn_hdr_valid_p(al_cons(impl, al_car(al_cdr(F)))))) of
                                true ->
                                    xao_t15_impl_head_ok_p(al_nth(2, F));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Wave-T15 concrete impl `(impl (Trait T1 ... Tn) member ...)`, N >= 1, never the parameterized shape.
% -spec xao_t15_cimpl_form_p(any()) -> boolean().
xao_t15_cimpl_form_p(F) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case (al_car(F) =:= impl) of
                true ->
                    case al_truthy(xao_proper_list_p(F)) of
                        true ->
                            case (xao_proper_list_len(F) >= 2) of
                                true ->
                                    case (not al_truthy(xao_t15_pimpl_shape_p(F))) of
                                        true ->
                                            xao_t15_impl_head_ok_p(al_car(al_cdr(F)));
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

%% One `(:type Name Bound ...)` associated type declaration of a trait body, with a non-reserved member name.
% -spec xao_t15_assoc_decl_p(any()) -> boolean().
xao_t15_assoc_decl_p(M) ->
    case (is_list(M) andalso M =/= []) of
        true ->
            case al_truthy(xao_proper_list_p(M)) of
                true ->
                    case al_truthy(xao_t15_sym_is_p(al_car(M), ":type")) of
                        true ->
                            case al_pairp(al_cdr(M)) of
                                true ->
                                    case al_truthy(xao_t15_tvar_p(al_car(al_cdr(M)))) of
                                        true ->
                                            xao_t15_tvars_ok_p(al_cdr(al_cdr(M)), #{}, 0, 0);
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

%% Every keyword-headed trait body entry must be a well-formed associated type declaration; `:super` options and
%% method specs are left to the existing member walkers.
% local
% -spec xao_t15_trait_body_ok_p(any()) -> boolean().
xao_t15_trait_body_ok_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false -> case (not (is_list(Ms) andalso Ms =/= [])) of
            true -> nil;
            false -> case al_truthy(xao_trait_super_kw_p(al_car(Ms))) of
                true -> xao_t15_trait_body_ok_p(
                    case al_pairp(al_cdr(Ms)) of
                        true -> al_cdr(al_cdr(Ms));
                        false -> nil
                    end
                );
                false -> case (al_pairp(al_car(Ms)) andalso al_truthy(xao_t15_kw_sym_p(al_car(al_car(Ms))))) of
                    true -> case al_truthy(xao_t15_assoc_decl_p(al_car(Ms))) of
                        true ->
                            xao_t15_trait_body_ok_p(al_cdr(Ms));
                        false -> nil
                    end;
                    false -> xao_t15_trait_body_ok_p(al_cdr(Ms))
                end
            end
        end
    end.

%% Wave-T15 trait declaration `(trait (Name tp1 ... tpN) entry ...)`, N >= 1 distinct type parameters.
% -spec xao_t15_trait_form_p(any()) -> boolean().
xao_t15_trait_form_p(F) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case (al_car(F) =:= trait) of
                true ->
                    case al_truthy(xao_proper_list_p(F)) of
                        true ->
                            case (xao_proper_list_len(F) >= 2) of
                                true ->
                                    case al_pairp(al_car(al_cdr(F))) of
                                        true ->
                                            case al_truthy(xao_proper_list_p(al_car(al_cdr(F)))) of
                                                true ->
                                                    case al_truthy(xao_t15_tvar_p(al_car(al_car(al_cdr(F))))) of
                                                        true ->
                                                            case al_truthy(xao_t18b_trait_params_ok_p(al_cdr(al_car(al_cdr(F))), #{}, nil)) of
                                                                true ->
                                                                    xao_t15_trait_body_ok_p(al_cdr(al_cdr(F)));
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
            end;
        false -> nil
    end.

%% Header entries before `:where` (the type, constrained and effect parameters).
% -spec xao_t15_hdr_pre(list(any())) -> list(any()).
xao_t15_hdr_pre(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xao_t15_sym_is_p(al_car(Xs), ":where")) of
            true -> nil;
            false -> al_cons(al_car(Xs), xao_t15_hdr_pre(al_cdr(Xs)))
        end
    end.

%% Header entries after `:where`, or nil when the header has no `:where` tail.
% -spec xao_t15_hdr_where(list(any())) -> list(any()).
xao_t15_hdr_where(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xao_t15_sym_is_p(al_car(Xs), ":where")) of
            true -> case al_pairp(al_cdr(Xs)) of
                true -> al_cdr(Xs);
                false -> [':where']
            end;
            false -> xao_t15_hdr_where(al_cdr(Xs))
        end
    end.

%% True when a header tail contains a `:where` marker.
% -spec xao_t15_hdr_has_where_p(list(any())) -> boolean().
xao_t15_hdr_has_where_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xao_t15_sym_is_p(al_car(Xs), ":where")) of
            true -> true;
            false -> xao_t15_hdr_has_where_p(al_cdr(Xs))
        end
    end.

%% A type argument of a `:where` constraint: a non-keyword, non-space-led symbol or a symbol-headed type form.
% local
% -spec xao_t15_ctype_ok_p(any()) -> boolean().
xao_t15_ctype_ok_p(Ty) ->
    case al_truthy(xao_non_nil_sym_p(Ty)) of
        true -> ((not al_truthy(xao_t15_kw_sym_p(Ty))) andalso
            (not al_truthy(xao_t15_space_name_p(al_str(Ty)))));
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso
            al_truthy(xao_proper_list_p(Ty)) andalso
            al_truthy(xao_non_nil_sym_p(al_car(Ty)))) of
            true -> (not al_truthy(xao_t15_kw_sym_p(al_car(Ty))));
            false -> nil
        end
    end.

%% Validate every argument of a constraint.
% local
% -spec xao_t15_ctypes_ok_p(any(), integer()) -> boolean().
xao_t15_ctypes_ok_p(Ts, N) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> (N >= 1);
        false -> case (not (is_list(Ts) andalso Ts =/= [])) of
            true -> nil;
            false -> case al_truthy(xao_t15_ctype_ok_p(al_car(Ts))) of
                true -> xao_t15_ctypes_ok_p(al_cdr(Ts), al_wrap((N + 1)));
                false -> nil
            end
        end
    end.

%% Trait or associated type name of a constraint head: a plain name or a module-qualified `M/Name` (design 2.8).
% local
% -spec xao_t15_chead_p(any()) -> boolean().
xao_t15_chead_p(X) ->
    case al_truthy(xao_non_nil_sym_p(X)) of
        true ->
            case (not (X =:= true)) of
                true ->
                    begin
                        S = al_str(X),
                        ((al_len(S) > 0) andalso
                            (not (al_at(S, 0) =:= 32)) andalso
                            (not (al_at(S, 0) =:= 58)) andalso
                            (not (al_at(S, 0) =:= 33)))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% One `:where` constraint: `(Trait T1 ... Tn)` or an equality `(= (Assoc T ...) T)`.
% -spec xao_t15_constraint_ok_p(any()) -> boolean().
xao_t15_constraint_ok_p(C) ->
    case (is_list(C) andalso C =/= []) of
        true ->
            case al_truthy(xao_proper_list_p(C)) of
                true ->
                    case al_truthy(xao_t15_sym_is_p(al_car(C), "=")) of
                        true ->
                            case al_truthy(xao_list_len_eq(C, 3)) of
                                true ->
                                    case al_pairp(al_car(al_cdr(C))) of
                                        true ->
                                            case al_truthy(xao_proper_list_p(al_car(al_cdr(C)))) of
                                                true ->
                                                    case al_truthy(xao_t15_chead_p(al_car(al_car(al_cdr(C))))) of
                                                        true ->
                                                            case al_truthy(xao_t15_ctypes_ok_p(al_cdr(al_car(al_cdr(C))), 0)) of
                                                                true ->
                                                                    xao_t15_ctype_ok_p(al_nth(2, C));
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
                        false ->
                            case al_truthy(xao_t15_chead_p(al_car(C))) of
                                true ->
                                    xao_t18b_trait_args_ok_p(al_cdr(C), fun xao_t15_ctype_ok_p/1, nil);
                                false -> nil
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Validate a non-empty `:where` tail (an empty one, or any non-constraint entry, is rejected).
% local
% -spec xao_t15_constraints_ok_p(any(), integer()) -> boolean().
xao_t15_constraints_ok_p(Cs, N) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> (N > 0);
        false -> case (not (is_list(Cs) andalso Cs =/= [])) of
            true -> nil;
            false -> case al_truthy(xao_t15_constraint_ok_p(al_car(Cs))) of
                true -> xao_t15_constraints_ok_p(al_cdr(Cs), al_wrap((N + 1)));
                false -> nil
            end
        end
    end.

%% Validate the `:where` part of a header tail: absent, or present with at least one constraint and at least one
%% header type parameter before it.
% -spec xao_t15_hdr_where_ok_p(list(any())) -> boolean().
xao_t15_hdr_where_ok_p(Xs) ->
    case (not al_truthy(xao_t15_hdr_has_where_p(Xs))) of
        true -> true;
        false ->
            case al_pairp(xao_t15_hdr_pre(Xs)) of
                true ->
                    xao_t15_constraints_ok_p(xao_t15_hdr_where(Xs), 0);
                false -> nil
            end
    end.

%% Most record types one annotation may nest before it is rejected (design 4.1).
xao_t15_max_rec_depth() ->
    16.

%% Record nesting depth of a type form, counted through every subform and capped one past the limit.
% -spec xao_t15_rec_depth(any(), integer()) -> integer().
xao_t15_rec_depth(Ty, D) ->
    case (D > xao_t15_max_rec_depth()) of
        true -> D;
        false -> case (not (is_list(Ty) andalso Ty =/= [])) of
            true -> D;
            false -> D1 = case al_truthy(xao_t15_rec_head_p(al_car(Ty))) of
                true -> al_wrap((D + 1));
                false -> D
            end,
            xao_t15_rec_depth_list(al_cdr(Ty), D1, D1)
        end
    end.

%% Maximum nesting depth over a list of subforms.
% local
% -spec xao_t15_rec_depth_list(any(), integer(), integer()) -> integer().
xao_t15_rec_depth_list(Xs, D, Best) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Best;
        false ->
            Dx = xao_t15_rec_depth(al_car(Xs), D),
            xao_t15_rec_depth_list(
                al_cdr(Xs),
                D,
                case (Dx > Best) of
                    true -> Dx;
                    false -> Best
                end
            )
    end.

%% A record key: a keyword symbol with at least one byte after the colon.
% -spec xao_t15_rec_key_p(any()) -> boolean().
xao_t15_rec_key_p(K) ->
    case al_truthy(xao_t15_kw_sym_p(K)) of
        true ->
            ((al_len(al_str(K)) > 1) andalso (not al_truthy(xao_t15_sym_is_p(K, ":opt"))));
        false -> nil
    end.

%% Split and validate the entries of `(record field ... [&open [r]])` into the list of field types, or `'bad`.
%% Keys are distinct after case folding, `&open` comes last with at most one row variable, which must be a header
%% type parameter in `tpset`.
% -spec xao_t15_rec_field_types(list(any()), xao_str_set(), any(), list(any())) -> any().
xao_t15_rec_field_types(Fs, Seen, Tpset, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Fs) andalso Fs =/= [])) of
            true -> bad;
            false -> case al_truthy(xao_t15_sym_is_p(al_car(Fs), "&open")) of
                true -> case al_null(al_cdr(Fs)) of
                    true -> lists:reverse(Acc);
                    false -> case (al_pairp(al_cdr(Fs)) andalso
                        al_null(al_cdr(al_cdr(Fs))) andalso
                        al_truthy(xao_t15_tvar_p(al_car(al_cdr(Fs)))) andalso
                        (not (Tpset =:= nil orelse Tpset =:= [])) andalso
                        maps:is_key(string:lowercase(al_str(al_car(al_cdr(Fs)))), Tpset)) of
                        true -> lists:reverse(Acc);
                        false -> bad
                    end
                end;
                false -> F = al_car(Fs),
                OkShape = case (is_list(F) andalso F =/= []) of
                    true ->
                        case al_truthy(xao_proper_list_p(F)) of
                            true ->
                                case al_truthy(xao_t15_rec_key_p(al_car(F))) of
                                    true ->
                                        case case al_truthy(xao_list_len_eq(F, 2)) of
                                            true ->
                                                (not al_truthy(xao_t15_kw_sym_p(al_car(al_cdr(F)))));
                                            false -> nil
                                        end of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                case al_truthy(xao_list_len_eq(F, 3)) of
                                                    true ->
                                                        case al_truthy(xao_t15_sym_is_p(al_car(al_cdr(F)), ":opt")) of
                                                            true ->
                                                                (not al_truthy(xao_t15_kw_sym_p(al_nth(2, F))));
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
                Low = case al_truthy(OkShape) of
                    true -> string:lowercase(al_str(al_car(F)));
                    false -> ""
                end,
                case ((not al_truthy(OkShape)) orelse maps:is_key(Low, Seen)) of
                    true -> bad;
                    false ->
                        xao_t15_rec_field_types(
                            al_cdr(Fs),
                            al_put(Seen, Low, true),
                            Tpset,
                            al_cons(case al_truthy(xao_list_len_eq(F, 2)) of
                                true -> al_car(al_cdr(F));
                                false -> al_nth(2, F)
                            end, Acc)
                        )
                end
            end
        end
    end.

%% Validate a record application for xao-type-expr-app-step: returns the field types to push (possibly nil) or
%% `'bad`. `!record` is a top-level-only uniqueness form, exactly like `!map`.
xao_t15_rec_app_fields(Expr, Intarg, Tpset) ->
    case (al_truthy(xao_t15_sym_is_p(al_car(Expr), "!record")) andalso
        (not (Intarg =:= nil orelse Intarg =:= []))) of
        true -> bad;
        false -> case (xao_t15_rec_depth(Expr, 0) > xao_t15_max_rec_depth()) of
            true -> bad;
            false -> xao_t15_rec_field_types(al_cdr(Expr), #{}, Tpset, nil)
        end
    end.

%% Most type nodes one taint scan visits before it gives up and taints (fail closed).
% local
xao_t15_taint_budget() ->
    4096.

%% The alias-map key under which a declared associated type name is registered for taint purposes. Space-led keys
%% can never collide with a declared type (those names are rejected).
% -spec xao_t15_assoc_key(string()) -> string().
xao_t15_assoc_key(S) ->
    (" assoc:" ++ S).

%% Last `/`-separated segment of a lowercased name, so `m/elem` and an import alias `q/elem` resolve like `elem`.
% local
% -spec xao_t15_name_tail(string(), integer(), integer()) -> string().
xao_t15_name_tail(S, I, Start) ->
    case (I >= al_len(S)) of
        true -> al_sub(S, Start, al_len(S));
        false -> case (al_at(S, I) =:= 47) of
            true -> xao_t15_name_tail(S, al_wrap((I + 1)), al_wrap((I + 1)));
            false -> xao_t15_name_tail(S, al_wrap((I + 1)), Start)
        end
    end.

%% True when a type head or bare type name is a declared associated type, so the type is a projection.
% -spec xao_t15_assoc_name_p(any(), any()) -> boolean().
xao_t15_assoc_name_p(X, Aliases) ->
    case al_truthy(xao_non_nil_sym_p(X)) of
        true ->
            case (not (Aliases =:= nil orelse Aliases =:= [])) of
                true ->
                    begin
                        S = string:lowercase(al_str(X)),
                        (maps:is_key(xao_t15_assoc_key(S), Aliases) orelse
                            maps:is_key(xao_t15_assoc_key(xao_t15_name_tail(S, 0, 0)), Aliases))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Explicit-stack scan over `(type . alias-scope)` pairs. Mode `'taint`: does a type mention `int`/`num` or an
%% associated type (anywhere, so `(? (Elem c))` and `(list Elem)` count)? Mode `'rec`: does it reach a structural
%% record? Mode `'assoc`: does it mention an associated type anywhere? Aliases are followed in their defining module's scope and struct/data definitions through their field
%% specs (so a generic `(Box num)` whose field is `(record (:v a))` is seen). Exhausting the budget answers t, so a
%% pathological annotation can only block rewrites.
% local
% -spec xao_t15_scan(list(any()), atom(), xao_str_set(), integer()) -> boolean().
xao_t15_scan(Stk, Mode, Visiting, Budget) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (Budget =< 0) of
            true -> true;
            false -> E = al_car(al_car(Stk)),
            Al = al_cdr(al_car(Stk)),
            Rem = al_cdr(Stk),
            case (is_list(E) andalso E =/= []) of
                true -> case ((Mode =:= rec) andalso al_truthy(xao_t15_rec_head_p(al_car(E)))) of
                    true -> true;
                    false -> case (al_truthy(member(Mode, [taint, assoc])) andalso al_truthy(xao_t15_assoc_name_p(al_car(E), Al))) of
                        true -> true;
                        false -> xao_t15_scan(
                            [al_cons(al_car(E), Al) | al_cons(al_cons(al_cdr(E), Al), Rem)],
                            Mode,
                            Visiting,
                            al_wrap((Budget - 1))
                        )
                    end
                end;
                false -> case al_truthy(xao_non_nil_sym_p(E)) of
                    true -> S = string:lowercase(al_str(E)),
                    case ((Mode =:= taint) andalso
                        ((S =:= "int") orelse (S =:= "integer") orelse (S =:= "num") orelse (S =:= "number"))) of
                        true -> true;
                        false -> case (al_truthy(member(Mode, [taint, assoc])) andalso al_truthy(xao_t15_assoc_name_p(E, Al))) of
                            true -> true;
                            false -> case ((not (Al =:= nil orelse Al =:= [])) andalso
                                maps:is_key(S, Al) andalso
                                (not maps:is_key(S, Visiting))) of
                                true -> Entry = maps:get(S, Al, nil),
                                Eal = case ((al_len(Entry) > 3) andalso
                                    (is_tuple(Entry) andalso element(1, Entry) =:= al_vec) andalso
                                    (not is_atom(al_at(Entry, 3))) andalso
                                    (not al_null(al_at(Entry, 3)))) of
                                    true -> al_at(Entry, 3);
                                    false -> Al
                                end,
                                xao_t15_scan(
                                    al_cons(al_cons(al_at(Entry, 2), Eal), Rem),
                                    Mode,
                                    al_put(Visiting, S, true),
                                    al_wrap((Budget - 1))
                                );
                                false -> xao_t15_scan(Rem, Mode, Visiting, al_wrap((Budget - 1)))
                            end
                        end
                    end;
                    false -> xao_t15_scan(Rem, Mode, Visiting, al_wrap((Budget - 1)))
                end
            end
        end
    end.

%% Taint scan of a list of types under one alias map (see xao-t15-scan).
% local
% -spec xao_t15_taint_scan(list(any()), any(), xao_str_set(), integer()) -> boolean().
xao_t15_taint_scan(Tys, Aliases, Visiting, Budget) ->
    xao_t15_scan(xao_t15_scoped(Tys, Aliases, nil), taint, Visiting, Budget).

%% Record-reachability scan of a list of types under one alias map (see xao-t15-scan).
% local
% -spec xao_t15_has_rec_scan(list(any()), any(), xao_str_set(), integer()) -> boolean().
xao_t15_has_rec_scan(Tys, Aliases, Visiting, Budget) ->
    xao_t15_scan(xao_t15_scoped(Tys, Aliases, nil), rec, Visiting, Budget).

%% Pair every type with an alias scope.
% local
xao_t15_scoped(Tys, Al, Acc) ->
    case (not (is_list(Tys) andalso Tys =/= [])) of
        true -> lists:reverse(Acc);
        false -> xao_t15_scoped(al_cdr(Tys), Al, al_cons(al_cons(al_car(Tys), Al), Acc))
    end.

%% Collect the bound types of a generic alias substitution, so a record body reached through `(Box int)` also sees
%% the `int` bound to its parameter.
% local
% -spec xao_t15_subst_vals(any()) -> list(any()).
xao_t15_subst_vals(Subst) ->
    case ((Subst =:= nil orelse Subst =:= []) orelse (not is_map(Subst))) of
        true -> nil;
        false -> xao_t15_subst_vals_loop(maps:keys(Subst), Subst, nil)
    end.

%% Loop of xao-t15-subst-vals.
% local
xao_t15_subst_vals_loop(Ks, Subst, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> xao_t15_subst_vals_loop(al_cdr(Ks), Subst, al_cons(maps:get(al_car(Ks), Subst, nil), Acc))
    end.

%% Wave-T15 kind of a declared annotation: `'num` when it is an associated type projection (or a bare associated type
%% name) or when it reaches a record whose fields may hold an `int`/`num`, else nil. Field reads (`get` of a record)
%% carry no type of their own in the optimizer, so the whole binder fails closed instead.
xao_t15_decl_kind(Ty, Subst, Aliases) ->
    case al_truthy(xao_t15_assoc_name_p(
        case (is_list(Ty) andalso Ty =/= []) of
            true -> al_car(Ty);
            false -> Ty
        end,
        Aliases
    )) of
        true -> num;
        false -> case al_truthy(xao_t15_scan([al_cons(Ty, Aliases)], assoc, #{}, xao_t15_taint_budget())) of
            true -> num;
            false -> case (not al_truthy(xao_t15_has_rec_scan([Ty], Aliases, #{}, xao_t15_taint_budget()))) of
                true -> nil;
                false -> case al_truthy(xao_t15_taint_scan(al_cons(Ty, xao_t15_subst_vals(Subst)), Aliases, #{}, xao_t15_taint_budget())) of
                    true -> num;
                    false -> nil
                end
            end
        end
    end.

%% Register the associated type names of one trait body (bare and module-qualified) in an alias map.
% local
% -spec xao_t15_reg_assoc_members(any(), string(), any()) -> any().
xao_t15_reg_assoc_members(Ms, Mpfx, Aliases) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> Aliases;
        false -> case al_truthy(xao_t15_assoc_decl_p(al_car(Ms))) of
            true -> S = string:lowercase(al_str(al_car(al_cdr(al_car(Ms))))),
            A1 = al_put(Aliases, xao_t15_assoc_key(S), al_vec([alias, nil, num])),
            A2 = case (Mpfx =:= "") of
                true -> A1;
                false -> al_put(A1, xao_t15_assoc_key((Mpfx ++ "/" ++ S)), al_vec([alias, nil, num]))
            end,
            xao_t15_reg_assoc_members(al_cdr(Ms), Mpfx, A2);
            false -> xao_t15_reg_assoc_members(al_cdr(Ms), Mpfx, Aliases)
        end
    end.

%% Register every associated type declared by any trait of a program, module bodies included, so a projection
%% anywhere (bare, qualified or imported) is recognized and tainted.
% -spec xao_t15_reg_assoc(any(), string(), any()) -> any().
xao_t15_reg_assoc(Forms, Mpfx, Aliases) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Aliases;
        false -> F = al_car(Forms),
        case ((is_list(F) andalso F =/= []) andalso
            (al_car(F) =:= trait) andalso
            al_truthy(xao_proper_list_p(F))) of
            true -> xao_t15_reg_assoc(al_cdr(Forms), Mpfx, xao_t15_reg_assoc_members(al_cdr(al_cdr(F)), Mpfx, Aliases));
            false -> case ((is_list(F) andalso F =/= []) andalso
                (al_car(F) =:= module) andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(al_cdr(F))) andalso
                al_truthy(xao_proper_list_p(F))) of
                true -> xao_t15_reg_assoc(
                    al_cdr(Forms),
                    Mpfx,
                    xao_t15_reg_assoc(al_cdr(al_cdr(F)), string:lowercase(al_str(al_car(al_cdr(F)))), Aliases)
                );
                false -> xao_t15_reg_assoc(al_cdr(Forms), Mpfx, Aliases)
            end
        end
    end.

%% A declaration head whose name is space-led (struct, data, type, defstruct).
% local
% -spec xao_t15_space_decl_p(any()) -> boolean().
xao_t15_space_decl_p(F) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case al_truthy(member(al_car(F), [struct, defstruct, data, type, newtype])) of
                true ->
                    case al_pairp(al_cdr(F)) of
                        true ->
                            begin
                                H = case al_pairp(al_car(al_cdr(F))) of
                                    true -> al_car(al_car(al_cdr(F)));
                                    false -> al_car(al_cdr(F))
                                end,
                                case al_truthy(xao_non_nil_sym_p(H)) of
                                    true ->
                                        xao_t15_space_name_p(al_str(H));
                                    false -> nil
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when a program holds a trait or impl the optimizer cannot read (its method names would then fail to shadow
%% same-named builtins) or a reserved space-led declaration: the guarded entry keeps such a program verbatim.
% -spec xao_t15_unsafe_forms_p(any()) -> boolean().
xao_t15_unsafe_forms_p(Forms) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false -> F = al_car(Forms),
        case (not (is_list(F) andalso F =/= [])) of
            true -> xao_t15_unsafe_forms_p(al_cdr(Forms));
            false -> case ((al_car(F) =:= trait) andalso (not al_truthy(xao_opt_trait_form_p(F)))) of
                true -> true;
                false -> case ((al_car(F) =:= impl) andalso
                    (not al_truthy(xao_opt_impl_form_p(F))) andalso
                    (not al_truthy(xao_opt_param_impl_form_p(F)))) of
                    true -> true;
                    false -> case al_truthy(xao_t15_space_decl_p(F)) of
                        true -> true;
                        false -> case ((al_car(F) =:= module) andalso
                            al_pairp(al_cdr(F)) andalso
                            al_truthy(xao_proper_list_p(F)) andalso
                            al_truthy(xao_t15_unsafe_forms_p(al_cdr(al_cdr(F))))) of
                            true -> true;
                            false -> xao_t15_unsafe_forms_p(al_cdr(Forms))
                        end
                    end
                end
            end
        end
    end.

%% Builtin names the law relies on; any lexical or top-level shadowing of one disables the law at that point.
xao_t15_litget_names() ->
    [get, 'map-get', map, 'make-map', 'map-put', put, quote].

%% True when any law builtin is shadowed in `shadow`.
% local
% -spec xao_t15_litget_shadowed_p(any()) -> boolean().
xao_t15_litget_shadowed_p(Shadow) ->
    xao_t15_any_shadowed_p(xao_t15_litget_names(), Shadow).

%% Loop of xao-t15-litget-shadowed-p.
% local
% -spec xao_t15_any_shadowed_p(any(), any()) -> boolean().
xao_t15_any_shadowed_p(Ns, Shadow) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> nil;
        false -> case maps:is_key(al_car(Ns), Shadow) of
            true -> true;
            false -> xao_t15_any_shadowed_p(al_cdr(Ns), Shadow)
        end
    end.

%% A literal key: `(quote s)` of a non-nil, non-t symbol; its runtime identity is the case-folded name.
% -spec xao_t15_lit_key_p(any()) -> boolean().
xao_t15_lit_key_p(K) ->
    case (is_list(K) andalso K =/= []) of
        true ->
            case (al_car(K) =:= quote) of
                true ->
                    case al_truthy(xao_list_len_eq(K, 2)) of
                        true ->
                            case al_truthy(xao_non_nil_sym_p(al_car(al_cdr(K)))) of
                                true ->
                                    (not (al_car(al_cdr(K)) =:= true));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Runtime identity of a literal key: the reader interns symbols case-folded, so `':A` and `':a` are one key.
% -spec xao_t15_lit_key_name(any()) -> string().
xao_t15_lit_key_name(K) ->
    string:lowercase(al_str(al_car(al_cdr(K)))).

%% Tail-recursively flatten nested `put`/`map-put` chains onto a literal map base in O(N) time.
% local
xao_t15_litmap_entries_loop(M, Tail) ->
    case (not ((is_list(M) andalso M =/= []) andalso al_truthy(xao_proper_list_p(M)))) of
        true -> bad;
        false -> case (al_truthy(member(al_car(M), ['make-map', map])) andalso al_null(al_cdr(M))) of
            true -> Tail;
            false -> case (al_car(M) =:= map) of
                true -> Ps = xao_t15_litmap_pairs(al_cdr(M), nil),
                case (Ps =:= bad) of
                    true -> bad;
                    false -> xao_append_fast(Ps, Tail)
                end;
                false -> case (al_truthy(member(al_car(M), ['map-put', put])) andalso
                    al_truthy(xao_list_len_eq(M, 4)) andalso
                    al_truthy(xao_t15_lit_key_p(al_nth(2, M)))) of
                    true -> xao_t15_litmap_entries_loop(al_car(al_cdr(M)), al_cons(al_cons(al_nth(2, M), al_nth(3, M)), Tail));
                    false -> bad
                end
            end
        end
    end.

%% Flatten a literal map construction into an ordered `((key . value) ...)` list, or `'bad`: `(map 'k v ...)` with
%% an even argument count, `(make-map)`, `(map)`, and `map-put` / `put` chains over one of those.
xao_t15_litmap_entries(M) ->
    xao_t15_litmap_entries_loop(M, nil).

%% Pair up the arguments of a `map` literal, every key a literal key.
% local
xao_t15_litmap_pairs(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            al_pairp(al_cdr(Xs)) andalso
            al_truthy(xao_t15_lit_key_p(al_car(Xs)))) of
            true -> xao_t15_litmap_pairs(al_cdr(al_cdr(Xs)), al_cons(al_cons(al_car(Xs), al_car(al_cdr(Xs))), Acc));
            false -> bad
        end
    end.

%% True when no two entries share a runtime key.
% local
% -spec xao_t15_keys_distinct_p(any(), xao_str_set()) -> boolean().
xao_t15_keys_distinct_p(Es, Seen) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> true;
        false -> case maps:is_key(xao_t15_lit_key_name(al_car(al_car(Es))), Seen) of
            true -> nil;
            false -> xao_t15_keys_distinct_p(al_cdr(Es), al_put(Seen, xao_t15_lit_key_name(al_car(al_car(Es))), true))
        end
    end.

%% True when every value other than the selected key's is pure and total, so dropping it is unobservable.
% local
% -spec xao_t15_others_droppable_p(any(), string(), any(), any(), any()) -> boolean().
xao_t15_others_droppable_p(Es, Kn, Shadow, IntVars, ImpureFns) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> true;
        false -> case (xao_t15_lit_key_name(al_car(al_car(Es))) =:= Kn) of
            true -> xao_t15_others_droppable_p(al_cdr(Es), Kn, Shadow, IntVars, ImpureFns);
            false -> case (al_truthy(xao_pure_expr_sh_p(al_cdr(al_car(Es)), Shadow, ImpureFns)) andalso
                al_truthy(xao_total_expr_p(al_cdr(al_car(Es)), Shadow, IntVars))) of
                true -> xao_t15_others_droppable_p(al_cdr(Es), Kn, Shadow, IntVars, ImpureFns);
                false -> nil
            end
        end
    end.

%% Value stored under a runtime key name, or `'absent`.
% local
% -spec xao_t15_entry_for(any(), string()) -> any().
xao_t15_entry_for(Es, Kn) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> absent;
        false -> case (xao_t15_lit_key_name(al_car(al_car(Es))) =:= Kn) of
            true -> al_cdr(al_car(Es));
            false -> xao_t15_entry_for(al_cdr(Es), Kn)
        end
    end.

%% Rewrite one candidate redex `(get M 'k)` / `(map-get M 'k)`: the selected value when every law condition holds,
%% else `'none`. Absent keys are never folded.
xao_t15_litget_step(E, Shadow, IntVars, ImpureFns) ->
    case (not ((is_list(E) andalso E =/= []) andalso
        al_truthy(member(al_car(E), [get, 'map-get'])) andalso
        al_truthy(xao_list_len_eq(E, 3)) andalso
        al_truthy(xao_t15_lit_key_p(al_nth(2, E))) andalso
        (not al_truthy(xao_t15_litget_shadowed_p(Shadow))))) of
        true -> none;
        false ->
            Es = xao_t15_litmap_entries(al_car(al_cdr(E))),
            Kn = xao_t15_lit_key_name(al_nth(2, E)),
            case (Es =:= bad) of
                true -> none;
                false -> case (not al_truthy(xao_t15_keys_distinct_p(Es, #{}))) of
                    true -> none;
                    false -> case (xao_t15_entry_for(Es, Kn) =:= absent) of
                        true -> none;
                        false -> case (not al_truthy(xao_t15_others_droppable_p(Es, Kn, Shadow, IntVars, ImpureFns))) of
                            true -> none;
                            false -> xao_t15_entry_for(Es, Kn)
                        end
                    end
                end
            end
    end.

%% Binder symbols of a `let`/`let*`/`par-let` binding list.
% local
xao_t15_let_binders(Bs, Shadow) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Shadow;
        false -> S = xao_bind_var_sym(al_car(Bs)),
        xao_t15_let_binders(
            al_cdr(Bs),
            case al_truthy(xao_non_nil_sym_p(S)) of
                true -> al_put(Shadow, S, true);
                false -> Shadow
            end
        )
    end.

%% Every symbol bound by a `match` pattern (including record puns and default binders), entered as `'type`:
%% it shadows a builtin of that name without trusting it as a value.
% local
xao_t15_pat_syms(P, Shadow) ->
    xao_t15_add_type_syms(xao_collect_match_pat_vars(P, nil), Shadow).

%% Marks a list of bound symbols as `'type` in `shadow` for the literal-get pass.
% local
xao_t15_add_type_syms(Vs, Shadow) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> Shadow;
        false -> xao_t15_add_type_syms(al_cdr(Vs), al_put(Shadow, al_car(Vs), type))
    end.

%% Marks bound pattern symbols across all clauses of a `match` as `'type` in `shadow`.
% local
xao_t15_cls_pat_syms(Cls, Shadow) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> Shadow;
        false ->
            Cl = al_car(Cls),
            xao_t15_cls_pat_syms(
                al_cdr(Cls),
                case (is_list(Cl) andalso Cl =/= []) of
                    true -> xao_t15_pat_syms(al_car(Cl), Shadow);
                    false -> Shadow
                end
            )
    end.

%% Names a binding form introduces for its body (let binders, lambda / bind / mv-let parameters, match pattern
%% symbols), or nil for any other form.
xao_t15_binder_names(E) ->
    case (not ((is_list(E) andalso E =/= []) andalso al_pairp(al_cdr(E)))) of
        true -> nil;
        false -> case al_truthy(member(al_car(E), ['let', 'let*', 'par-let'])) of
            true -> xao_t15_let_names(al_car(al_cdr(E)), nil);
            false -> case al_truthy(member(al_car(E), [lambda, bind, 'mv-let'])) of
                true -> xao_t15_param_names(al_car(al_cdr(E)), nil);
                false -> case (al_car(E) =:= match) of
                    true -> maps:keys(xao_t15_cls_pat_syms(al_cdr(al_cdr(E)), #{}));
                    false -> nil
                end
            end
        end
    end.

%% Binder names of a let binding list.
% local
xao_t15_let_names(Bs, Acc) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Acc;
        false ->
            S = xao_bind_var_sym(al_car(Bs)),
            xao_t15_let_names(
                al_cdr(Bs),
                case al_truthy(xao_non_nil_sym_p(S)) of
                    true -> al_cons(S, Acc);
                    false -> Acc
                end
            )
    end.

%% Parameter names of a lambda / bind parameter list (type annotations are not names).
% local
xao_t15_param_names(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false ->
            S = xao_param_sym(al_car(Ps)),
            xao_t15_param_names(
                al_cdr(Ps),
                case al_truthy(xao_non_nil_sym_p(S)) of
                    true -> al_cons(S, Acc);
                    false -> Acc
                end
            )
    end.

%% Integer facts in force inside a binding form's body: a rebound name loses its outer i64 fact.
xao_t15_form_iv(E, IntVars) ->
    xao_intvars_del_syms(xao_t15_binder_names(E), IntVars).

%% Rewrite the forms of a list iteratively (O(1) stack across wide calls) under one shadow map and depth cap.
% local
% -spec xao_t15_lg_list_loop(any(), any(), any(), any(), any(), integer(), any(), integer()) -> any().
xao_t15_lg_list_loop(Xs, Orig, Shadow, IntVars, ImpureFns, Depth, Acc, Cnt) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true ->
            al_cons(case (Cnt =:= 0) of
    true -> Orig;
    false -> lists:reverse(Acc)
end, Cnt);
        false ->
            A = xao_t15_lg_expr_d(al_car(Xs), Shadow, IntVars, ImpureFns, Depth),
            xao_t15_lg_list_loop(
                al_cdr(Xs),
                Orig,
                Shadow,
                IntVars,
                ImpureFns,
                Depth,
                al_cons(al_car(A), Acc),
                al_wrap((Cnt + al_cdr(A)))
            )
    end.

%% Rewrite the forms of a list under one shadow map, returning `(new-list . count)`.
% local
% -spec xao_t15_lg_list(any(), any(), any(), any(), integer()) -> any().
xao_t15_lg_list(Xs, Shadow, IntVars, ImpureFns, Depth) ->
    xao_t15_lg_list_loop(Xs, Xs, Shadow, IntVars, ImpureFns, Depth, nil, 0).

%% Rewrite the bodies of `match` clauses iteratively (O(1) stack across wide match forms), each under its pattern's binders.
% local
% -spec xao_t15_lg_clauses_loop(any(), any(), any(), any(), any(), integer(), any(), integer()) -> any().
xao_t15_lg_clauses_loop(Cls, Orig, Shadow, IntVars, ImpureFns, Depth, Acc, Cnt) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true ->
            al_cons(case (Cnt =:= 0) of
    true -> Orig;
    false -> lists:reverse(Acc)
end, Cnt);
        false ->
            Cl = al_car(Cls),
            A = case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xao_proper_list_p(Cl))) of
                true ->
                    R = xao_t15_lg_list(
                        al_cdr(Cl),
                        xao_t15_pat_syms(al_car(Cl), Shadow),
                        xao_intvars_del_syms(maps:keys(xao_t15_pat_syms(al_car(Cl), #{})), IntVars),
                        ImpureFns,
                        Depth
                    ),
                    al_cons(case (al_cdr(R) =:= 0) of
    true -> Cl;
    false -> al_cons(al_car(Cl), al_car(R))
end, al_cdr(R));
                false -> al_cons(Cl, 0)
            end,
            xao_t15_lg_clauses_loop(
                al_cdr(Cls),
                Orig,
                Shadow,
                IntVars,
                ImpureFns,
                Depth,
                al_cons(al_car(A), Acc),
                al_wrap((Cnt + al_cdr(A)))
            )
    end.

%% Rewrite the bodies of `match` clauses, each under its pattern's binders.
% local
% -spec xao_t15_lg_clauses(any(), any(), any(), any(), integer()) -> any().
xao_t15_lg_clauses(Cls, Shadow, IntVars, ImpureFns, Depth) ->
    xao_t15_lg_clauses_loop(Cls, Cls, Shadow, IntVars, ImpureFns, Depth, nil, 0).

%% Rewrite a binding form whose binders (in `binder-part`) shadow names for the remaining subforms.
% local
% -spec xao_t15_lg_binding(any(), integer(), any(), any(), any(), any(), integer()) -> any().
xao_t15_lg_binding(E, Nskip, Sh2, Shadow, IntVars, ImpureFns, Depth) ->
    Head = xao_t15_take(E, Nskip),
    Tailf = xao_t15_drop(E, Nskip),
    R = xao_t15_lg_list(Tailf, Sh2, IntVars, ImpureFns, Depth),
    case (al_cdr(R) =:= 0) of
        true -> al_cons(E, 0);
        false -> al_cons(xao_append_fast(Head, al_car(R)), al_cdr(R))
    end.

%% First `n` elements of a list.
% local
% -spec xao_t15_take(any(), integer()) -> any().
xao_t15_take(Xs, N) ->
    case ((N =< 0) orelse (not (is_list(Xs) andalso Xs =/= []))) of
        true -> nil;
        false -> al_cons(al_car(Xs), xao_t15_take(al_cdr(Xs), al_wrap((N - 1))))
    end.

%% The list after its first `n` elements.
% local
% -spec xao_t15_drop(any(), integer()) -> any().
xao_t15_drop(Xs, N) ->
    case ((N =< 0) orelse (not (is_list(Xs) andalso Xs =/= []))) of
        true -> Xs;
        false -> xao_t15_drop(al_cdr(Xs), al_wrap((N - 1)))
    end.

%% Depth-bounded literal-get rewriter (capped at depth 512 so hostile deep ASTs stay untouched without stack overflow).
% -spec xao_t15_lg_expr_d(any(), any(), any(), any(), integer()) -> any().
xao_t15_lg_expr_d(E, Shadow, IntVars, ImpureFns, Depth) ->
    case (Depth >= 512) of
        true -> al_cons(E, 0);
        false -> case (not ((is_list(E) andalso E =/= []) andalso al_truthy(xao_proper_list_p(E)))) of
            true -> al_cons(E, 0);
            false -> case (not is_atom(al_car(E))) of
                true -> xao_t15_lg_list(E, Shadow, IntVars, ImpureFns, al_wrap((Depth + 1)));
                false -> case (al_car(E) =:= 'pack-dyn') of
                    true -> xao_t18b_litget_pack_d(E, Shadow, IntVars, ImpureFns, al_wrap((Depth + 1)));
                    false -> case al_truthy(xao_t15_lg_opaque_head_p(al_car(E))) of
                        true -> al_cons(E, 0);
                        false -> case al_truthy(member(al_car(E), ['let', 'let*', 'par-let'])) of
                            true -> case al_pairp(al_cdr(E)) of
                                true ->
                                    xao_t15_lg_binding(
                                        E,
                                        2,
                                        xao_t15_let_binders(al_car(al_cdr(E)), Shadow),
                                        Shadow,
                                        xao_t15_form_iv(E, IntVars),
                                        ImpureFns,
                                        al_wrap((Depth + 1))
                                    );
                                false -> al_cons(E, 0)
                            end;
                            false -> case (al_car(E) =:= lambda) of
                                true -> case (al_pairp(al_cdr(E)) andalso al_truthy(xao_proper_list_p(al_car(al_cdr(E))))) of
                                    true ->
                                        xao_t15_lg_binding(
                                            E,
                                            2,
                                            xao_shadow_add_params(al_car(al_cdr(E)), Shadow),
                                            Shadow,
                                            xao_t15_form_iv(E, IntVars),
                                            ImpureFns,
                                            al_wrap((Depth + 1))
                                        );
                                    false -> al_cons(E, 0)
                                end;
                                false -> case al_truthy(member(al_car(E), [bind, 'mv-let'])) of
                                    true -> case (al_pairp(al_cdr(E)) andalso
                                        al_pairp(al_cdr(al_cdr(E))) andalso
                                        al_truthy(xao_proper_list_p(al_car(al_cdr(E))))) of
                                        true ->
                                            xao_t15_lg_binding(
                                                E,
                                                3,
                                                xao_shadow_add_params(al_car(al_cdr(E)), Shadow),
                                                Shadow,
                                                xao_t15_form_iv(E, IntVars),
                                                ImpureFns,
                                                al_wrap((Depth + 1))
                                            );
                                        false -> al_cons(E, 0)
                                    end;
                                    false -> case (al_car(E) =:= match) of
                                        true -> case al_pairp(al_cdr(E)) of
                                            true ->
                                                S = xao_t15_lg_expr_d(al_car(al_cdr(E)), Shadow, IntVars, ImpureFns, al_wrap((Depth + 1))),
                                                C = xao_t15_lg_clauses(al_cdr(al_cdr(E)), Shadow, IntVars, ImpureFns, al_wrap((Depth + 1))),
                                                case ((al_cdr(S) =:= 0) andalso (al_cdr(C) =:= 0)) of
                                                    true -> al_cons(E, 0);
                                                    false -> al_cons([match | al_cons(al_car(S), al_car(C))], al_wrap((al_cdr(S) + al_cdr(C))))
                                                end;
                                            false -> al_cons(E, 0)
                                        end;
                                        false -> case maps:is_key(al_car(E), Shadow) of
                                            true -> R = xao_t15_lg_list(al_cdr(E), Shadow, IntVars, ImpureFns, al_wrap((Depth + 1))),
                                            case (al_cdr(R) =:= 0) of
                                                true -> al_cons(E, 0);
                                                false -> al_cons(al_cons(al_car(E), al_car(R)), al_cdr(R))
                                            end;
                                            false -> V = xao_t15_litget_step(E, Shadow, IntVars, ImpureFns),
                                            case (V =:= none) of
                                                true ->
                                                    R_1 = xao_t15_lg_list(al_cdr(E), Shadow, IntVars, ImpureFns, al_wrap((Depth + 1))),
                                                    case (al_cdr(R_1) =:= 0) of
                                                        true -> al_cons(E, 0);
                                                        false -> al_cons(al_cons(al_car(E), al_car(R_1)), al_cdr(R_1))
                                                    end;
                                                false ->
                                                    R_2 = xao_t15_lg_expr_d(V, Shadow, IntVars, ImpureFns, al_wrap((Depth + 1))),
                                                    al_cons(al_car(R_2), al_wrap((al_cdr(R_2) + 1)))
                                            end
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

%% Rewrite literal-get redexes bottom-up inside one expression, tracking the binders of `let`, `let*`, `par-let`,
%% `lambda`, `bind`, `mv-let` and `match`; quoted data and the forms the optimizer never enters are left alone.
%% Returns `(new-expr . count)`.
xao_t15_lg_expr(E, Shadow, IntVars, ImpureFns) ->
    xao_t15_lg_expr_d(E, Shadow, IntVars, ImpureFns, 0).

%% Shadow map in force for the subforms of `e`: the outer map extended by every binder `e` introduces when it is a
%% binding form. The verifier uses it for all subforms; the rewriter never rewrites the subforms outside a binder's
%% scope (initializers, producers), so a verified rewrite always lies inside the scope this map describes.
xao_t15_form_shadow(E, Shadow) ->
    case (not ((is_list(E) andalso E =/= []) andalso al_pairp(al_cdr(E)))) of
        true -> Shadow;
        false -> case al_truthy(member(al_car(E), ['let', 'let*', 'par-let'])) of
            true -> xao_t15_let_binders(al_car(al_cdr(E)), Shadow);
            false -> case al_truthy(member(al_car(E), [lambda, bind, 'mv-let'])) of
                true -> case al_truthy(xao_proper_list_p(al_car(al_cdr(E)))) of
                    true -> xao_shadow_add_params(al_car(al_cdr(E)), Shadow);
                    false -> Shadow
                end;
                false -> case (al_car(E) =:= match) of
                    true -> xao_t15_cls_pat_syms(al_cdr(al_cdr(E)), Shadow);
                    false -> Shadow
                end
            end
        end
    end.

%% Heads whose subforms the literal-get rewriter never enters.
% -spec xao_t15_lg_opaque_head_p(any()) -> boolean().
xao_t15_lg_opaque_head_p(H) ->
    (is_atom(H) andalso
        (not al_null(member(
            H,
            [
                quote,
                quasiquote,
                unquote,
                'unquote-splicing',
                '->>',
                module,
                import,
                defvar,
                defmacro,
                'recv-match',
                'if-some',
                'when-some',
                'if-match',
                'when-match'
            ]
        )))).

%% Apply the literal-get law to a def body (a list of forms), returning `(new-body . count)`. The law is disabled
%% outright when any law builtin is shadowed at the def's scope (a parameter or a top-level definition).
xao_t15_litget_body(Body, Shadow, IntVars, ImpureFns) ->
    case al_truthy(xao_t15_litget_shadowed_p(Shadow)) of
        true -> al_cons(Body, 0);
        false -> xao_t15_lg_list(Body, Shadow, IntVars, ImpureFns, 0)
    end.

%% Sentinel entry in the builtin-law name map that enables the literal-get law. Its space-led name can never be a
%% law name (custom law names that start with a space are rejected), and it is added only outside both certifying
%% paths (`--emit-lean-proof` and `--equiv-orig`).
xao_t15_litget_flag() ->
    ' litget'.

%% True when the literal-get law may run for a def: never under the Lean-certificate mode and only when enabled.
% -spec xao_t15_litget_on_p(boolean(), any()) -> boolean().
xao_t15_litget_on_p(RequireLeanCert, Bmap) ->
    ((not al_truthy(RequireLeanCert)) andalso
        (not (Bmap =:= nil orelse Bmap =:= [])) andalso
        maps:is_key(xao_t15_litget_flag(), Bmap)).

%% One `(:type Name T)` associated type binding of an impl body.
% -spec xao_t15_assoc_binding_p(any()) -> boolean().
xao_t15_assoc_binding_p(M) ->
    case (is_list(M) andalso M =/= []) of
        true ->
            case al_truthy(xao_proper_list_p(M)) of
                true ->
                    case al_truthy(xao_list_len_eq(M, 3)) of
                        true ->
                            case al_truthy(xao_t15_sym_is_p(al_car(M), ":type")) of
                                true ->
                                    xao_t15_tvar_p(al_car(al_cdr(M)));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Impl members without their associated type bindings, which are declarations rather than calls (so the macro
%% guard must not read them as top-level macro invocations).
xao_t15_drop_assoc_bindings(Ms) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> nil;
        false -> case al_truthy(xao_t15_assoc_binding_p(al_car(Ms))) of
            true -> xao_t15_drop_assoc_bindings(al_cdr(Ms));
            false -> al_cons(al_car(Ms), xao_t15_drop_assoc_bindings(al_cdr(Ms)))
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

