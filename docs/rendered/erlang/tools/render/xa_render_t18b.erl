% [Alien pure view (erlang) | 158 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xar_t18b_fbip_base_p/1, xar_t18b_eff_sym_p/1, xar_t18b_eff_arg_p/1, xar_t18b_strip_eff_args/1, xar_t18b_impl_cons_shape_p/1, xar_t18b_impl_params/1, xar_t18b_dyn_type_p/1, xar_t18b_pack_dyn_p/1, xar_t18b_dyn_form_p/1, xar_t18b_marker_ty/1, xar_t18b_walk_t15_dyn/2, xar_t18b_parse_dyn_spec/1, xar_t18b_assoc_bind_map/2, xar_t18b_trait_effs/1, xar_t18b_trait_eff_comment/2, xar_t18b_trait_is_dyn_p/1, xar_t18b_tkey_is_dyn_p/2, xar_t18b_method_is_dyn_p/3, xar_t18b_dyn_all_methods/2, xar_t18b_active_p/1, xar_t18b_prepare_pre/2, xar_t18b_subst_assocs/2, xar_t18b_prepare_dyn/2, xar_t18b_render_dyn_type/6, xar_t18b_ts_dyn_iface/3, xar_t18b_rust_dyn_trait/3, xar_t18b_rust_dyn_impl/3, xar_t18b_rust_struct_derive/3, xar_t18b_rust_bound_args/4, xar_t18b_rust_fwd_call/4, xar_t18b_pjtr_dyn_pack/4, xar_t18b_pjtr_dyn_call/4, xar_t18b_go_dyn_trait/3, xar_t18b_go_t15_dyn_iface/3, xar_t18b_go_dyn_impl_extra/3, xar_t18b_go_dyn_pack/3, xar_t18b_go_dyn_call/3, xar_t18b_go_dyn_list_elem/3, xar_t18b_go_pstruct_impl_p/3, xar_t18b_go_pstruct_methods/8, xar_t18b_go_pstruct_fwd_clause/10, xar_t18b_erl_dyn_dispatchers/4, xar_t18b_erl_dyn_pack/3, xar_t18b_erl_dyn_call/3, xar_t18b_cpp_dyn_companion/3, xar_t18b_cpp_dyn_pack/3, xar_t18b_cpp_dyn_call/3, xar_t18b_cpp_dyn_list_elem/3, xar_t18b_sw_dyn_trait/4, xar_t18b_sw_dyn_pack/3, xar_t18b_sw_dyn_call/3, xar_t18b_kt_dyn_trait/4, xar_t18b_kt_dyn_pack/3, xar_t18b_kt_dyn_call/3, xar_t18b_kt_dyn_t15_impl/4]).

%% Return true when a lowercased name (without leading `!`) is an FBIP unique container base type.
% -spec xar_t18b_fbip_base_p(string()) -> boolean().
xar_t18b_fbip_base_p(Nm) ->
    case xar_str_eq2(Nm, "vec", "map") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xar_str_eq2(Nm, "record", "strbuf") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xar_str_eq2(Nm, "i64-vec", "f64-vec") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xar_str_eq2(Nm, "f32-vec", "i32-vec") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xar_str_eq2(Nm, "u8-vec", "pvec")
                            end
                    end
            end
    end.

%% Return true when `x` is an effect symbol (`!pure`, `!cap`, or `!e`), excluding `!`-prefixed FBIP types.
% -spec xar_t18b_eff_sym_p(any()) -> boolean().
xar_t18b_eff_sym_p(X) ->
    case is_atom(X) of
        true ->
            case (not (X =:= nil orelse X =:= [])) of
                true ->
                    begin
                        S = string:lowercase(al_str(X)),
                        ((al_len(S) > 1) andalso
                            (al_at(S, 0) =:= 33) andalso
                            (not al_truthy(xar_t18b_fbip_base_p(al_sub(S, 1, al_len(S))))))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Return true when `x` is a trait/impl/constraint effect argument: `!e`, `!pure`, `!cap`, or `(!cap ...)`.
% -spec xar_t18b_eff_arg_p(any()) -> boolean().
xar_t18b_eff_arg_p(X) ->
    case xar_t18b_eff_sym_p(X) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(X) andalso X =/= []) of
                true ->
                    case al_truthy(xar_proper_list_p(X)) of
                        true ->
                            xar_all_p(X, fun xar_t18b_eff_sym_p/1);
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Remove all effect arguments from a trait target, supertrait, or constraint argument list.
xar_t18b_strip_eff_args(Xs) ->
    xar_filter(Xs, fun(X) -> (not al_truthy(xar_t18b_eff_arg_p(X))) end).

%% Recognize a parameterized impl parameter list, including T18B `!e` effect vars and `:where` tails.
% -spec xar_t18b_impl_cons_shape_p(any()) -> boolean().
xar_t18b_impl_cons_shape_p(X) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case al_truthy(xar_proper_list_p(X)) of true -> xar_t18b_impl_cons_tail_p(X); false -> nil end;
        false -> nil
    end.

%% Walk a parameterized impl header list, validating bare params, shorthand groups, and an optional `:where` tail.
% local
% -spec xar_t18b_impl_cons_tail_p(any()) -> boolean().
xar_t18b_impl_cons_tail_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case (al_car(Xs) =:= ':where') of
                true -> case al_pairp(al_cdr(Xs)) of
                    true ->
                        xar_all_p(
                            al_cdr(Xs),
                            fun(C) -> case (is_list(C) andalso C =/= []) of
                                    true ->
                                        case al_truthy(xar_proper_list_p(C)) of
                                            true ->
                                                (is_atom(al_car(C)) andalso al_pairp(al_cdr(C)));
                                            false -> nil
                                        end;
                                    false -> nil
                                end end
                        );
                    false -> nil
                end;
                false -> case (is_atom(al_car(Xs)) andalso (not al_truthy(xar_t15_keyword_p(al_car(Xs))))) of
                    true -> xar_t18b_impl_cons_tail_p(al_cdr(Xs));
                    false -> case (al_pairp(al_car(Xs)) andalso
                        al_truthy(xar_proper_list_p(al_car(Xs))) andalso
                        is_atom(al_car(al_car(Xs))) andalso
                        al_truthy(xar_all_syms_p(al_cdr(al_car(Xs))))) of
                        true -> xar_t18b_impl_cons_tail_p(al_cdr(Xs));
                        false -> nil
                    end
                end
            end
        end
    end.

%% Extract normalized non-effect type parameters from a parameterized impl header, stopping at `:where`.
xar_t18b_impl_params(F) ->
    case (not al_truthy(xar_t15_param_impl_p(F))) of
        true -> nil;
        false -> xar_t18b_impl_params_loop(al_car(al_cdr(F)), nil)
    end.

%% Collect normalized `(var Trait...)` impl type-parameter entries while skipping `!e` and stopping at `:where`.
% local
xar_t18b_impl_params_loop(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Xs) =:= ':where') of
            true -> lists:reverse(Acc);
            false -> case al_truthy(xar_t18b_eff_sym_p(al_car(Xs))) of
                true -> xar_t18b_impl_params_loop(al_cdr(Xs), Acc);
                false -> xar_t18b_impl_params_loop(
                    al_cdr(Xs),
                    al_cons(case al_pairp(al_car(Xs)) of
                        true -> al_car(Xs);
                        false -> [al_car(Xs)]
                    end, Acc)
                )
            end
        end
    end.

%% Recognize a `(dyn <spec>)` existential type expression.
% -spec xar_t18b_dyn_type_p(any()) -> boolean().
xar_t18b_dyn_type_p(Ty) ->
    case (is_list(Ty) andalso Ty =/= []) of
        true ->
            case al_truthy(xar_proper_list_p(Ty)) of
                true ->
                    (is_atom(al_car(Ty)) andalso
                        (string:lowercase(al_str(al_car(Ty))) =:= "dyn") andalso
                        al_pairp(al_cdr(Ty)) andalso
                        al_null(al_cdr(al_cdr(Ty))));
                false -> nil
            end;
        false -> nil
    end.

%% Recognize a `(pack-dyn <spec> <expr>)` existential coercion form.
% -spec xar_t18b_pack_dyn_p(any()) -> boolean().
xar_t18b_pack_dyn_p(E) ->
    case (is_list(E) andalso E =/= []) of
        true ->
            case al_truthy(xar_proper_list_p(E)) of
                true ->
                    (is_atom(al_car(E)) andalso
                        (string:lowercase(al_str(al_car(E))) =:= "pack-dyn") andalso
                        al_pairp(al_cdr(E)) andalso
                        al_pairp(al_cdr(al_cdr(E))) andalso
                        al_null(al_cdr(al_cdr(al_cdr(E)))));
                false -> nil
            end;
        false -> nil
    end.

%% Recognize renderer-internal T18B `dyn` pack and call markers.
% -spec xar_t18b_dyn_form_p(string()) -> boolean().
xar_t18b_dyn_form_p(H) ->
    xar_str_eq2(H, "__xar_t18b_dyn_pack", "__xar_t18b_dyn_call").

%% Return the inferred Alien type carried by a `__xar_t18b_dyn_pack` or `__xar_t18b_dyn_call` marker.
xar_t18b_marker_ty(E) ->
    case ((is_list(E) andalso E =/= []) andalso
        is_atom(al_car(E)) andalso
        al_pairp(al_cdr(E)) andalso
        al_pairp(al_car(al_cdr(E)))) of
        true ->
            Hn = al_str(al_car(E)),
            Meta = al_car(al_cdr(E)),
            case (Hn =:= "__xar_t18b_dyn_pack") of
                true -> al_nth(3, Meta);
                false -> case (Hn =:= "__xar_t18b_dyn_call") of
                    true -> al_nth(4, Meta);
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Walk child expressions of a `__xar_t18b_dyn_pack` or `__xar_t18b_dyn_call` inside `xar-t15-expr`.
xar_t18b_walk_t15_dyn(X, WalkFn) ->
    {values, [al_car(X) | al_cons(al_car(al_cdr(X)), xar_map_list(al_cdr(al_cdr(X)), WalkFn))], xar_t18b_marker_ty(X)}.

%% Recognize an associated-type binding `(= (Assoc) T)` inside a `dyn` spec.
% local
% -spec xar_t18b_dyn_assoc_p(any()) -> boolean().
xar_t18b_dyn_assoc_p(X) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case al_truthy(xar_proper_list_p(X)) of
                true ->
                    case (al_car(X) =:= '=') of
                        true ->
                            case (xar_proper_list_len(X) =:= 3) of
                                true ->
                                    case al_pairp(al_car(al_cdr(X))) of
                                        true ->
                                            case al_truthy(xar_proper_list_p(al_car(al_cdr(X)))) of
                                                true ->
                                                    (is_atom(caar(al_cdr(X))) andalso al_null(al_cdr(al_car(al_cdr(X)))));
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

%% Check whether an effect argument list contains the forbidden `!dyn` capability.
% local
% -spec xar_t18b_has_bang_dyn_p(any()) -> boolean().
xar_t18b_has_bang_dyn_p(E) ->
    case is_atom(E) of
        true -> (string:lowercase(al_str(E)) =:= "!dyn");
        false -> case (is_list(E) andalso E =/= []) of
            true -> case xar_t18b_has_bang_dyn_p(al_car(E)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xar_t18b_has_bang_dyn_p(al_cdr(E))
            end;
            false -> nil
        end
    end.

%% Partition trailing items of `(Trait E ... (= (Assoc) T) ...)` into effect args and assoc bindings.
% local
xar_t18b_parse_dyn_items(Xs, Effs, Assocs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> {values, true, lists:reverse(Effs), lists:reverse(Assocs), ""};
        false -> case al_truthy(xar_t18b_dyn_assoc_p(al_car(Xs))) of
            true -> A = al_car(Xs),
            xar_t18b_parse_dyn_items(al_cdr(Xs), Effs, al_cons(al_cons(caar(al_cdr(A)), al_nth(2, A)), Assocs));
            false -> case al_truthy(xar_t18b_eff_arg_p(al_car(Xs))) of
                true -> case al_truthy(xar_t18b_has_bang_dyn_p(al_car(Xs))) of
                    true -> {values, nil, nil, nil, "!dyn is not a valid effect argument"};
                    false -> xar_t18b_parse_dyn_items(al_cdr(Xs), al_cons(al_car(Xs), Effs), Assocs)
                end;
                false -> {values, nil, nil, nil, ("invalid dyn argument " ++ format_sexp(al_car(Xs)))}
            end
        end
    end.

%% Parse a `dyn-spec` (`Trait` or `(Trait E ... (= (Assoc) T) ...)`) into `(values ok trait-sym effs assocs err)`.
xar_t18b_parse_dyn_spec(Spec) ->
    case (is_atom(Spec) andalso (not (Spec =:= nil orelse Spec =:= [])) andalso (not (Spec =:= true))) of
        true -> {values, true, Spec, nil, nil, ""};
        false -> case ((is_list(Spec) andalso Spec =/= []) andalso
            al_truthy(xar_proper_list_p(Spec)) andalso
            is_atom(al_car(Spec)) andalso
            (not al_null(al_car(Spec)))) of
            true -> {values, Ok, Effs, Assocs, Err} = xar_t18b_parse_dyn_items(al_cdr(Spec), nil, nil),
            {values, Ok, al_car(Spec), Effs, Assocs, Err};
            false -> {values, nil, nil, nil, nil, ("malformed dyn spec " ++ format_sexp(Spec))}
        end
    end.

%% Build a lowercased `assoc-name -> type` lookup map from parsed `dyn` associated-type bindings.
xar_t18b_assoc_bind_map(Assocs, Acc) ->
    case (not (is_list(Assocs) andalso Assocs =/= [])) of
        true -> Acc;
        false ->
            xar_t18b_assoc_bind_map(
                al_cdr(Assocs),
                al_put(Acc, string:lowercase(al_str(al_car(al_car(Assocs)))), al_cdr(al_car(Assocs)))
            )
    end.

%% Return the list of erased effect-parameter symbols recorded on a trait form, or `nil`.
xar_t18b_trait_effs(F) ->
    case (not ((is_list(F) andalso F =/= []) andalso al_pairp(al_cdr(al_cdr(F))))) of
        true -> nil;
        false ->
            Hit = al_car(xar_filter(
    al_cdr(al_cdr(F)),
    fun(X) -> ((is_list(X) andalso X =/= []) andalso
            is_atom(al_car(X)) andalso
            (al_str(al_car(X)) =:= ":alien-eff-params")) end
)),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> nil;
                false -> al_cdr(Hit)
            end
    end.

%% Format a sanitized single-line effect-parameter comment for a trait declaration, or `""` when none were erased.
% -spec xar_t18b_trait_eff_comment(any(), string()) -> string().
xar_t18b_trait_eff_comment(F, Pfx) ->
    Es = xar_t18b_trait_effs(F),
    case (Es =:= nil orelse Es =:= []) of
        true -> "";
        false ->
            Raw = string_join(xar_map_list(Es, fun(E) -> al_str(E) end), " "),
            IsBlk = (Pfx =:= " * "),
            (Pfx ++ "Effects: " ++ xar_cpp_sanitize_comment(Raw, IsBlk) ++ "\n")
    end.

%% Return true when a trait form was marked `(:alien-t18b-dyn)` by the T18B pre-pass.
% -spec xar_t18b_trait_is_dyn_p(any()) -> boolean().
xar_t18b_trait_is_dyn_p(F) ->
    ((is_list(F) andalso F =/= []) andalso
        al_pairp(al_cdr(al_cdr(F))) andalso
        (not al_null(al_car(xar_filter(
            al_cdr(al_cdr(F)),
            fun(X) -> ((is_list(X) andalso X =/= []) andalso
                    is_atom(al_car(X)) andalso
                    (al_str(al_car(X)) =:= ":alien-t18b-dyn")) end
        ))))).

%% Return true when a trait form resolved via `tkey` in `stbl` is marked `(:alien-t18b-dyn)`.
% -spec xar_t18b_tkey_is_dyn_p(string(), any()) -> boolean().
xar_t18b_tkey_is_dyn_p(Tkey, Stbl) ->
    Tf = xar_trait_form_of(Tkey, Stbl),
    case (not (Tf =:= nil orelse Tf =:= [])) of
        true ->
            xar_t18b_trait_is_dyn_p(Tf);
        false -> nil
    end.

%% Return true when a raw method name in `env`/`stbl` belongs to a dyn-used trait.
% -spec xar_t18b_method_is_dyn_p(string(), any(), any()) -> boolean().
xar_t18b_method_is_dyn_p(Raw, Env, Stbl) ->
    case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false ->
            {values, Tl, _Mlow} = xar_method_trait_in(Raw, Env, Stbl),
            case (not (Tl =:= nil orelse Tl =:= [])) of
                true ->
                    xar_t18b_tkey_is_dyn_p(Tl, Stbl);
                false -> nil
            end
    end.

%% Collect all methods of trait `tkey` and its transitive supertraits in canonical DFS pre-order
%% (first-visit deduplication per Design Section 4.3), returning `((owner-tkey . method-decl) ...)`.
% -spec xar_t18b_dyn_all_methods(string(), any()) -> any().
xar_t18b_dyn_all_methods(Tkey, Stbl) ->
    {values, Ms, _Seen} = xar_t18b_dyn_methods_dfs(Tkey, Stbl, #{}, nil),
    lists:reverse(Ms).

%% Recursive DFS pre-order collector over a trait and its `:super` headers using `stbl`.
% local
% -spec xar_t18b_dyn_methods_dfs(string(), any(), any(), any()) -> any().
xar_t18b_dyn_methods_dfs(Tkey, Stbl, Seen, Acc) ->
    case ((Tkey =:= nil orelse Tkey =:= []) orelse maps:is_key(Tkey, Seen)) of
        true -> {values, Acc, Seen};
        false ->
            Tf = xar_trait_form_of(Tkey, Stbl),
            case (Tf =:= nil orelse Tf =:= []) of
                true -> {values, Acc, al_put(Seen, Tkey, true)};
                false ->
                    Seen1 = al_put(Seen, Tkey, true),
                    Acc1 = xar_t18b_add_owner_methods(Tkey, xar_trait_methods(Tf), Acc),
                    Skeys = xar_map_list(
                        xar_trait_super_raws(Tf),
                        fun(R) -> xar_t18b_resolve_key_in_mod(R, xar_key_mod(Tkey), Stbl) end
                    ),
                    xar_t18b_dyn_methods_supers(Skeys, Stbl, Seen1, Acc1)
            end
    end.

%% Prepend `(owner-tkey . method-decl)` pairs onto `acc` in declaration order.
% local
% -spec xar_t18b_add_owner_methods(string(), any(), any()) -> any().
xar_t18b_add_owner_methods(Tkey, Ms, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Acc;
        false -> xar_t18b_add_owner_methods(Tkey, al_cdr(Ms), al_cons(al_cons(Tkey, al_car(Ms)), Acc))
    end.

%% Visit supertrait keys left-to-right for `xar-t18b-dyn-methods-dfs`.
% local
xar_t18b_dyn_methods_supers(Skeys, Stbl, Seen, Acc) ->
    case (Skeys =:= nil orelse Skeys =:= []) of
        true -> {values, Acc, Seen};
        false ->
            {values, Acc1, Seen1} = xar_t18b_dyn_methods_dfs(al_car(Skeys), Stbl, Seen, Acc),
            xar_t18b_dyn_methods_supers(al_cdr(Skeys), Stbl, Seen1, Acc1)
    end.

%% Resolve a supertrait name relative to `tmod` in `stbl`.
% local
% -spec xar_t18b_resolve_key_in_mod(string(), any(), any()) -> string().
xar_t18b_resolve_key_in_mod(Raw, Tmod, Stbl) ->
    Low = string:lowercase(Raw),
    case (bytes_find_byte(Low, 0, 47) >= 0) of
        true -> Low;
        false -> case ((not (Tmod =:= nil orelse Tmod =:= [])) andalso
            (not al_null(xar_trait_form_of((Tmod ++ "/" ++ Low), Stbl)))) of
            true -> (Tmod ++ "/" ++ Low);
            false -> Low
        end
    end.

%% Fast AST scan returning true when `forms` contains any T18B trait effect, impl effect, `:where` effect,
%% `(dyn ...)`, or `(pack-dyn ...)` construct.
% -spec xar_t18b_active_p(any()) -> boolean().
xar_t18b_active_p(Todo) ->
    case (not (is_list(Todo) andalso Todo =/= [])) of
        true -> nil;
        false ->
            X = al_car(Todo),
            Rest = al_cdr(Todo),
            case (not (is_list(X) andalso X =/= [])) of
                true -> xar_t18b_active_p(Rest);
                false -> case (is_atom(al_car(X)) andalso al_truthy(xar_str_eq2(al_str(al_car(X)), "quote", "quasiquote"))) of
                    true -> xar_t18b_active_p(Rest);
                    false -> case (al_truthy(xar_t18b_dyn_type_p(X)) orelse al_truthy(xar_t18b_pack_dyn_p(X))) of
                        true -> true;
                        false -> case (al_truthy(xar_trait_form_p(X)) andalso al_truthy(xar_t18b_trait_has_eff_p(X))) of
                            true -> true;
                            false -> case (al_truthy(xar_impl_form_p(X)) andalso al_truthy(xar_t18b_impl_has_eff_p(X))) of
                                true -> true;
                                false -> case (is_atom(al_car(X)) andalso
                                    al_truthy(xar_t15_def_head_p(al_car(X))) andalso
                                    al_pairp(al_cdr(X)) andalso
                                    al_truthy(xar_t18b_hdr_has_where_eff_p(al_car(al_cdr(X))))) of
                                    true -> true;
                                    false -> xar_t18b_active_p(xar_push_list_rev(X, Rest))
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Check whether a trait header or `:super` spec carries any effect parameter or effect argument.
% local
% -spec xar_t18b_trait_has_eff_p(any()) -> boolean().
xar_t18b_trait_has_eff_p(F) ->
    case case al_pairp(al_car(al_cdr(F))) of
        true ->
            xar_t18b_any_p(al_cdr(al_car(al_cdr(F))), fun xar_t18b_eff_sym_p/1);
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xar_t18b_any_p(
                xar_trait_supers(F),
                fun(S) -> case (is_list(S) andalso S =/= []) of
                        true ->
                            xar_t18b_any_p(al_cdr(S), fun xar_t18b_eff_arg_p/1);
                        false -> nil
                    end end
            )
    end.

%% Check whether any list element satisfies predicate `pred`.
% local
% -spec xar_t18b_any_p(any(), any()) -> boolean().
xar_t18b_any_p(Xs, Pred) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(Pred(al_car(Xs))) of
            true -> true;
            false -> xar_t18b_any_p(al_cdr(Xs), Pred)
        end
    end.

%% Check whether an impl form carries effect parameters, `:where`, or target effect arguments.
% local
% -spec xar_t18b_impl_has_eff_p(any()) -> boolean().
xar_t18b_impl_has_eff_p(F) ->
    case xar_t18b_any_p(xar_t15_impl_types(F), fun xar_t18b_eff_arg_p/1) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(xar_t15_param_impl_p(F)) of
                true ->
                    xar_t18b_any_p(
                        al_car(al_cdr(F)),
                        fun(P) -> case (P =:= ':where') of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xar_t18b_eff_sym_p(P)
                            end end
                    );
                false -> nil
            end
    end.

%% Check whether a `def` header's `:where` tail carries any effect argument.
% local
% -spec xar_t18b_hdr_has_where_eff_p(any()) -> boolean().
xar_t18b_hdr_has_where_eff_p(Hdr) ->
    Cs = xar_t15_where(Hdr),
    case (not (Cs =:= nil orelse Cs =:= [])) of
        true ->
            xar_t18b_any_p(
                Cs,
                fun(C) -> case (is_list(C) andalso C =/= []) of
                        true ->
                            case (not (al_car(C) =:= '=')) of
                                true ->
                                    xar_t18b_any_p(al_cdr(C), fun xar_t18b_eff_arg_p/1);
                                false -> nil
                            end;
                        false -> nil
                    end end
            );
        false -> nil
    end.

%% Attach lexical module scope to a raw declaration name unless already slash-qualified.
% local
% -spec xar_t18b_scope_key(string(), string()) -> string().
xar_t18b_scope_key(Scope, Raw) ->
    Low = string:lowercase(Raw),
    case ((Scope =:= "") orelse (bytes_find_byte(Low, 0, 47) >= 0)) of
        true -> Low;
        false -> (Scope ++ "/" ++ Low)
    end.

%% Resolve a trait name within `scope` against an indexed trait map `tmap`.
% local
% -spec xar_t18b_resolve_tkey(string(), string(), any()) -> string().
xar_t18b_resolve_tkey(Raw, Scope, Tmap) ->
    Low = string:lowercase(Raw),
    Loc = case (Scope =:= "") of
        true -> Low;
        false -> (Scope ++ "/" ++ Low)
    end,
    case (bytes_find_byte(Low, 0, 47) >= 0) of
        true -> Low;
        false -> case maps:is_key(Loc, Tmap) of
            true -> Loc;
            false -> Low
        end
    end.

%% Index every `trait` form in `forms` (including inside inline modules) by canonical scope key.
% local
% -spec xar_t18b_index_traits(any(), string(), any()) -> any().
xar_t18b_index_traits(Forms, Scope, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (al_str(al_car(F)) =:= "module") andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(al_cdr(F)))) of
                true -> xar_t18b_index_traits(
                    al_cdr(Forms),
                    Scope,
                    xar_t18b_index_traits(al_cdr(al_cdr(F)), xar_t18b_scope_key(Scope, al_str(al_car(al_cdr(F)))), Acc)
                );
                false -> case al_truthy(xar_trait_form_p(F)) of
                    true -> {values, Traw, _Tv} = xar_trait_hdr(F),
                    xar_t18b_index_traits(al_cdr(Forms), Scope, al_put(Acc, xar_t18b_scope_key(Scope, Traw), F));
                    false -> xar_t18b_index_traits(al_cdr(Forms), Scope, Acc)
                end
            end
    end.

%% Value type parameters of a trait header (with effect parameters removed).
% local
xar_t18b_trait_vparams(Tf) ->
    case al_pairp(al_car(al_cdr(Tf))) of
        true -> xar_filter(al_cdr(al_car(al_cdr(Tf))), fun(P) -> (not al_truthy(xar_t18b_eff_sym_p(P))) end);
        false -> nil
    end.

%% Effect parameter symbols of a trait header.
% local
xar_t18b_trait_eparams(Tf) ->
    case al_pairp(al_car(al_cdr(Tf))) of
        true -> xar_filter(al_cdr(al_car(al_cdr(Tf))), fun xar_t18b_eff_sym_p/1);
        false -> nil
    end.

%% True when trait `tf` stays a Wave-T15 trait after effect erasure (>= 2 value params or >= 1 associated type).
% local
% -spec xar_t18b_trait_is_t15_p(any()) -> boolean().
xar_t18b_trait_is_t15_p(Tf) ->
    ((not (Tf =:= nil orelse Tf =:= [])) andalso
        (al_pairp(al_cdr(xar_t18b_trait_vparams(Tf))) orelse al_pairp(xar_t15_assocs(Tf)))).

%% Check whether raw type expression `ty` mentions lowercased symbol `tv` outside associated-type projections in `aset`.
% local
% -spec xar_t18b_ty_mentions_p(any(), string(), any()) -> boolean().
xar_t18b_ty_mentions_p(Ty, Tv, Aset) ->
    case is_atom(Ty) of
        true -> {values, _B, Nm} = xar_strip_bang(string:lowercase(al_str(Ty))),
        (Nm =:= Tv);
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso
            is_atom(al_car(Ty)) andalso
            (not (Aset =:= nil orelse Aset =:= [])) andalso
            maps:is_key(string:lowercase(al_str(al_car(Ty))), Aset)) of
            true -> nil;
            false -> case (is_list(Ty) andalso Ty =/= []) of
                true -> case xar_t18b_ty_mentions_p(al_car(Ty), Tv, Aset) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xar_t18b_ty_mentions_p(al_cdr(Ty), Tv, Aset)
                end;
                false -> nil
            end
        end
    end.

%% Check object safety rules O2 and O3 on each method of trait `tf` with Self variable `tv` and assoc set `aset`.
% local
% -spec xar_t18b_chk_methods_safe(any(), string(), any()) -> string().
xar_t18b_chk_methods_safe(Ms, Tv, Aset) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> "";
        false ->
            D = al_car(Ms),
            {values, Mraw, Params, HasRet, Ret} = xar_trait_method_parts(D),
            case (not (is_list(Params) andalso Params =/= [])) of
                true -> ("method " ++ Mraw ++ " does not take Self as its first parameter");
                false ->
                    {values, _P0, Ht0, Ty0} = xar_split_typed_item(al_car(Params)),
                    case (not (al_truthy(Ht0) andalso is_atom(Ty0) andalso (string:lowercase(al_str(Ty0)) =:= Tv))) of
                        true -> ("method " ++ Mraw ++ " does not take Self as its first parameter");
                        false -> case al_truthy(xar_t18b_any_p(
                            al_cdr(Params),
                            fun(P) -> {values, _Pn, Htp, Typ} = xar_split_typed_item(P),
                                case al_truthy(Htp) of true -> xar_t18b_ty_mentions_p(Typ, Tv, Aset); false -> nil end end
                        )) of
                            true -> ("method " ++ Mraw ++ " mentions Self outside its receiver");
                            false -> case (al_truthy(HasRet) andalso al_truthy(xar_t18b_ty_mentions_p(Ret, Tv, Aset))) of
                                true -> ("method " ++ Mraw ++ " mentions Self outside its receiver");
                                false -> xar_t18b_chk_methods_safe(al_cdr(Ms), Tv, Aset)
                            end
                        end
                    end
            end
    end.

%% Validate object safety (O1-O4) for trait `tkey` and its transitive supertraits; returns `""` on ok or error reason.
% local
% -spec xar_t18b_chk_obj_safe(string(), any(), any()) -> string().
xar_t18b_chk_obj_safe(Tkey, Tmap, Seen) ->
    case maps:is_key(Tkey, Seen) of
        true -> "";
        false ->
            Tf = maps:get(Tkey, Tmap, nil),
            case (Tf =:= nil orelse Tf =:= []) of
                true -> "";
                false ->
                    Vps = xar_t18b_trait_vparams(Tf),
                    case (not ((is_list(Vps) andalso Vps =/= []) andalso al_null(al_cdr(Vps)))) of
                        true -> ("it has " ++ al_str(xar_proper_list_len(Vps)) ++ " type parameters (dyn needs exactly one)");
                        false ->
                            Tv = string:lowercase(al_str(al_car(Vps))),
                            As = xar_t18b_trait_all_assocs(Tkey, Tmap, #{}, nil),
                            Aset = xar_tparam_strs_to_set(xar_map_list(As, fun(A) -> string:lowercase(al_str(A)) end), #{}),
                            Merr = xar_t18b_chk_methods_safe(xar_trait_methods(Tf), Tv, Aset),
                            case (al_len(Merr) > 0) of
                                true -> Merr;
                                false ->
                                    xar_t18b_chk_supers_safe(
                                        xar_trait_super_raws(Tf),
                                        case xar_key_mod(Tkey) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> "" end,
                                        Tmap,
                                        al_put(Seen, Tkey, true)
                                    )
                            end
                    end
            end
    end.

%% Validate object safety on every supertrait in `raws`.
% local
% -spec xar_t18b_chk_supers_safe(any(), string(), any(), any()) -> string().
xar_t18b_chk_supers_safe(Raws, Scope, Tmap, Seen) ->
    case (not (is_list(Raws) andalso Raws =/= [])) of
        true -> "";
        false ->
            Sk = xar_t18b_resolve_tkey(al_car(Raws), Scope, Tmap),
            Err = xar_t18b_chk_obj_safe(Sk, Tmap, Seen),
            case (al_len(Err) > 0) of
                true -> ("supertrait " ++ al_car(Raws) ++ " is not object safe (" ++ Err ++ ")");
                false -> xar_t18b_chk_supers_safe(al_cdr(Raws), Scope, Tmap, Seen)
            end
    end.

%% Collect all associated-type names declared on `tkey` and its transitive supertraits.
% local
% -spec xar_t18b_trait_all_assocs(string(), any(), any(), any()) -> any().
xar_t18b_trait_all_assocs(Tkey, Tmap, Seen, Acc) ->
    case maps:is_key(Tkey, Seen) of
        true -> Acc;
        false ->
            Tf = maps:get(Tkey, Tmap, nil),
            case (Tf =:= nil orelse Tf =:= []) of
                true -> Acc;
                false ->
                    Seen1 = al_put(Seen, Tkey, true),
                    Acc1 = xar_rev_append(xar_map_list(xar_t15_assocs(Tf), fun(A) -> al_car(al_cdr(A)) end), Acc),
                    Scope = case xar_key_mod(Tkey) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> "" end,
                    xar_t18b_trait_all_assocs_supers(xar_trait_super_raws(Tf), Scope, Tmap, Seen1, Acc1)
            end
    end.

%% Accumulate associated types across supertrait names.
% local
% -spec xar_t18b_trait_all_assocs_supers(any(), string(), any(), any(), any()) -> any().
xar_t18b_trait_all_assocs_supers(Raws, Scope, Tmap, Seen, Acc) ->
    case (not (is_list(Raws) andalso Raws =/= [])) of
        true -> Acc;
        false ->
            Sk = xar_t18b_resolve_tkey(al_car(Raws), Scope, Tmap),
            xar_t18b_trait_all_assocs_supers(
                al_cdr(Raws),
                Scope,
                Tmap,
                Seen,
                xar_t18b_trait_all_assocs(Sk, Tmap, Seen, Acc)
            )
    end.

%% Mark `tkey` and all its transitive supertraits in `dset` as dyn-used.
% local
% -spec xar_t18b_mark_dyn_closure(string(), any(), any()) -> any().
xar_t18b_mark_dyn_closure(Tkey, Tmap, Dset) ->
    case maps:is_key(Tkey, Dset) of
        true -> Dset;
        false ->
            Tf = maps:get(Tkey, Tmap, nil),
            Dset1 = al_put(Dset, Tkey, true),
            case (Tf =:= nil orelse Tf =:= []) of
                true -> Dset1;
                false ->
                    xar_t18b_mark_dyn_supers(
                        xar_trait_super_raws(Tf),
                        case xar_key_mod(Tkey) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> "" end,
                        Tmap,
                        Dset1
                    )
            end
    end.

%% Mark every supertrait in `raws` as dyn-used.
% local
% -spec xar_t18b_mark_dyn_supers(any(), string(), any(), any()) -> any().
xar_t18b_mark_dyn_supers(Raws, Scope, Tmap, Dset) ->
    case (not (is_list(Raws) andalso Raws =/= [])) of
        true -> Dset;
        false ->
            xar_t18b_mark_dyn_supers(
                al_cdr(Raws),
                Scope,
                Tmap,
                xar_t18b_mark_dyn_closure(xar_t18b_resolve_tkey(al_car(Raws), Scope, Tmap), Tmap, Dset)
            )
    end.

%% Validate one `dyn-spec` and register its trait (and supertraits) in `dset`. As in the compiler, a `(dyn X)` list
%% whose `X` names no declared trait (a binding of a variable named `dyn`) is not a dyn type and is skipped.
% local
% -spec xar_t18b_validate_dyn_spec(any(), string(), string(), any(), any()) -> any().
xar_t18b_validate_dyn_spec(Spec, Scope, Lang, Tmap, Dset) ->
    {values, Ok, Tsym, _Effs, Assocs, Err} = xar_t18b_parse_dyn_spec(Spec),
    case ((not al_truthy(Ok)) orelse
        (not maps:is_key(xar_t18b_resolve_tkey(al_str(Tsym), Scope, Tmap), Tmap))) of
        true -> Dset;
        false ->
            Tkey = xar_t18b_resolve_tkey(al_str(Tsym), Scope, Tmap),
            Oerr = xar_t18b_chk_obj_safe(Tkey, Tmap, #{}),
            case (al_len(Oerr) > 0) of
                true -> error(("render: (dyn " ++ al_str(Tsym) ++ ") is not supported in " ++ Lang ++ ": trait " ++ al_str(Tsym) ++ " is not object safe (" ++ Oerr ++ ")"));
                false ->
                    AllAs = xar_t18b_trait_all_assocs(Tkey, Tmap, #{}, nil),
                    Bmap = xar_t18b_assoc_bind_map(Assocs, #{}),
                    Miss = xar_filter(AllAs, fun(A) -> (not maps:is_key(string:lowercase(al_str(A)), Bmap)) end),
                    case (is_list(Miss) andalso Miss =/= []) of
                        true -> error(("render: (dyn " ++ al_str(Tsym) ++ ") is not supported in " ++ Lang ++ ": must bind associated type " ++ al_str(al_car(Miss))));
                        false -> xar_t18b_mark_dyn_closure(Tkey, Tmap, Dset)
                    end
            end
    end.

%% Scan `forms` for all `(dyn ...)` and `(pack-dyn ...)` sites, validating object safety and building `dset`.
% local
% -spec xar_t18b_collect_dyn_traits(any(), string(), string(), any(), any()) -> any().
xar_t18b_collect_dyn_traits(Forms, Scope, Lang, Tmap, Dset) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Dset;
        false ->
            X = al_car(Forms),
            Rest = al_cdr(Forms),
            case (not (is_list(X) andalso X =/= [])) of
                true -> xar_t18b_collect_dyn_traits(Rest, Scope, Lang, Tmap, Dset);
                false -> case (is_atom(al_car(X)) andalso al_truthy(xar_str_eq2(al_str(al_car(X)), "quote", "quasiquote"))) of
                    true -> xar_t18b_collect_dyn_traits(Rest, Scope, Lang, Tmap, Dset);
                    false -> case (is_atom(al_car(X)) andalso
                        (al_str(al_car(X)) =:= "module") andalso
                        al_pairp(al_cdr(X)) andalso
                        is_atom(al_car(al_cdr(X)))) of
                        true -> xar_t18b_collect_dyn_traits(
                            Rest,
                            Scope,
                            Lang,
                            Tmap,
                            xar_t18b_collect_dyn_traits(
                                al_cdr(al_cdr(X)),
                                xar_t18b_scope_key(Scope, al_str(al_car(al_cdr(X)))),
                                Lang,
                                Tmap,
                                Dset
                            )
                        );
                        false -> case al_truthy(xar_t18b_dyn_type_p(X)) of
                            true -> xar_t18b_collect_dyn_traits(
                                Rest,
                                Scope,
                                Lang,
                                Tmap,
                                xar_t18b_validate_dyn_spec(al_car(al_cdr(X)), Scope, Lang, Tmap, Dset)
                            );
                            false -> case al_truthy(xar_t18b_pack_dyn_p(X)) of
                                true -> D1 = xar_t18b_validate_dyn_spec(al_car(al_cdr(X)), Scope, Lang, Tmap, Dset),
                                xar_t18b_collect_dyn_traits(al_cons(al_nth(2, X), Rest), Scope, Lang, Tmap, D1);
                                false -> xar_t18b_collect_dyn_traits(xar_push_list_rev(X, Rest), Scope, Lang, Tmap, Dset)
                            end
                        end
                    end
                end
            end
    end.

%% Remove erased effect variables in `evset` from a function's capability/effect clause, keeping concrete caps.
% local
xar_t18b_strip_evset_from_cap(C0, Evset) ->
    case is_atom(C0) of
        true -> case maps:is_key(string:lowercase(al_str(C0)), Evset) of
            true -> {values, nil, nil};
            false -> {values, true, C0}
        end;
        false -> case ((is_list(C0) andalso C0 =/= []) andalso al_truthy(xar_proper_list_p(C0))) of
            true -> Kept = xar_filter(
                C0,
                fun(X) -> (not (is_atom(X) andalso maps:is_key(string:lowercase(al_str(X)), Evset))) end
            ),
            case (Kept =:= nil orelse Kept =:= []) of
                true -> {values, nil, nil};
                false -> case al_null(al_cdr(Kept)) of
                    true -> {values, true, al_car(Kept)};
                    false -> {values, true, Kept}
                end
            end;
            false -> {values, true, C0}
        end
    end.

%% Strip erased trait/impl effect variables `evset` from a `def` form's header capability clause.
% local
xar_t18b_erase_def_effvars(D, Evset) ->
    case ((Evset =:= nil orelse Evset =:= []) orelse
        (not ((is_list(D) andalso D =/= []) andalso
            al_truthy(xar_t15_def_head_p(al_car(D))) andalso
            al_pairp(al_cdr(al_cdr(D)))))) of
        true -> D;
        false ->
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
            After = case al_truthy(HasRet) of
                true -> al_cdr(al_cdr(Rest));
                false -> Rest
            end,
            case ((is_list(After) andalso After =/= []) andalso
                al_truthy(xar_cap_spec_valid_ev_p(al_car(After), Evset))) of
                true ->
                    {values, Keep, Nc} = xar_t18b_strip_evset_from_cap(al_car(After), Evset),
                    Tail = case al_truthy(Keep) of
                        true -> al_cons(Nc, al_cdr(After));
                        false -> al_cdr(After)
                    end,
                    Nrest = case al_truthy(HasRet) of
                        true -> [al_car(Rest) | al_cons(al_car(al_cdr(Rest)), Tail)];
                        false -> Tail
                    end,
                    [al_car(D) | [al_car(al_cdr(D)) | al_cons(al_nth(2, D), Nrest)]];
                false -> D
            end
    end.

%% Erase effect arguments from one `:super` specification (single header or list of headers).
% local
xar_t18b_erase_super_spec(Sp) ->
    case ((is_list(Sp) andalso Sp =/= []) andalso is_atom(al_car(Sp))) of
        true -> al_cons(al_car(Sp), xar_t18b_strip_eff_args(al_cdr(Sp)));
        false -> case ((is_list(Sp) andalso Sp =/= []) andalso al_truthy(xar_proper_list_p(Sp))) of
            true -> xar_map_list(
                Sp,
                fun(H) -> case ((is_list(H) andalso H =/= []) andalso is_atom(al_car(H))) of
                        true -> al_cons(al_car(H), xar_t18b_strip_eff_args(al_cdr(H)));
                        false -> H
                    end end
            );
            false -> Sp
        end
    end.

%% Rewrite trait body entries: strip effect args from `:super` and strip trait effect vars from method clauses.
% local
xar_t18b_erase_trait_body(Xs, Evset, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (is_atom(al_car(Xs)) andalso
            (string:lowercase(al_str(al_car(Xs))) =:= ":super") andalso
            al_pairp(al_cdr(Xs))) of
            true -> xar_t18b_erase_trait_body(
                al_cdr(al_cdr(Xs)),
                Evset,
                [xar_t18b_erase_super_spec(al_car(al_cdr(Xs))) | al_cons(al_car(Xs), Acc)]
            );
            false -> case (al_pairp(al_car(Xs)) andalso
                al_truthy(xar_t15_def_head_p(al_car(al_car(Xs)))) andalso
                al_pairp(al_cdr(al_cdr(al_car(Xs))))) of
                true -> xar_t18b_erase_trait_body(
                    al_cdr(Xs),
                    Evset,
                    al_cons(xar_t18b_erase_def_effvars(al_car(Xs), Evset), Acc)
                );
                false -> xar_t18b_erase_trait_body(al_cdr(Xs), Evset, al_cons(al_car(Xs), Acc))
            end
        end
    end.

%% Rewrite a trait declaration: erase header effect params, record `(:alien-eff-params ...)` and `(:alien-t18b-dyn)`.
% local
% -spec xar_t18b_erase_trait(any(), string(), any()) -> any().
xar_t18b_erase_trait(F, Scope, Dset) ->
    {values, Traw, _Tv} = xar_trait_hdr(F),
    Tkey = xar_t18b_scope_key(Scope, Traw),
    Vps = xar_t18b_trait_vparams(F),
    Eps = xar_t18b_trait_eparams(F),
    Evset = case (Eps =:= nil orelse Eps =:= []) of
        true -> nil;
        false -> xar_tparam_strs_to_set(xar_map_list(Eps, fun(E) -> string:lowercase(al_str(E)) end), #{})
    end,
    Nhdr = case al_pairp(al_car(al_cdr(F))) of
        true -> al_cons(al_car(al_car(al_cdr(F))), Vps);
        false -> al_car(al_cdr(F))
    end,
    Nbody0 = xar_t18b_erase_trait_body(al_cdr(al_cdr(F)), Evset, nil),
    Nbody1 = case (Eps =:= nil orelse Eps =:= []) of
        true -> Nbody0;
        false -> xar_append_fast(Nbody0, [al_cons(al_sym(":alien-eff-params"), Eps)])
    end,
    Nbody = case maps:is_key(Tkey, Dset) of
        true -> xar_append_fast(Nbody1, [[al_sym(":alien-t18b-dyn")]]);
        false -> Nbody1
    end,
    [al_car(F) | al_cons(Nhdr, Nbody)].

%% Split a list at `:where` into `(values before after-where)`.
% local
xar_t18b_split_where(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> {values, lists:reverse(Acc), nil};
        false -> case (al_car(Xs) =:= ':where') of
            true -> {values, lists:reverse(Acc), al_cdr(Xs)};
            false -> xar_t18b_split_where(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Erase effect arguments from every non-equality constraint in a `:where` list.
% local
xar_t18b_erase_where(Cs) ->
    xar_map_list(
        Cs,
        fun(C) -> case ((is_list(C) andalso C =/= []) andalso is_atom(al_car(C)) andalso (not (al_car(C) =:= '='))) of
                true -> al_cons(al_car(C), xar_t18b_strip_eff_args(al_cdr(C)));
                false -> C
            end end
    ).

%% Check whether a single erased `:where` constraint `(Trait v)` can fold into shorthand on a declared param `v`.
% local
% -spec xar_t18b_foldable_unary_c_p(any(), any(), string(), any(), any()) -> boolean().
xar_t18b_foldable_unary_c_p(C, Pset, Scope, Tmap, AllowT15) ->
    case (is_list(C) andalso C =/= []) of
        true ->
            case is_atom(al_car(C)) of
                true ->
                    case (not (al_car(C) =:= '=')) of
                        true ->
                            case al_pairp(al_cdr(C)) of
                                true ->
                                    case al_null(al_cdr(al_cdr(C))) of
                                        true ->
                                            case is_atom(al_car(al_cdr(C))) of
                                                true ->
                                                    case maps:is_key(string:lowercase(al_str(al_car(al_cdr(C)))), Pset) of
                                                        true ->
                                                            case AllowT15 of
                                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                _ ->
                                                                    begin
                                                                        Tf = maps:get(xar_t18b_resolve_tkey(al_str(al_car(C)), Scope, Tmap), Tmap, nil),
                                                                        (not al_truthy(xar_t18b_trait_is_t15_p(Tf)))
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

%% Add trait `tr` to parameter `v`'s shorthand constraint list in `ps`.
% local
% -spec xar_t18b_add_shorthand_c(any(), string(), any()) -> any().
xar_t18b_add_shorthand_c(Ps, Vlow, Tr) ->
    xar_map_list(
        Ps,
        fun(P) -> Pn = xar_tparam_elt_name(P),
            Cur = case (is_list(P) andalso P =/= []) of
                true -> P;
                false -> [P]
            end,
            case (Pn =:= Vlow) of
                true -> xar_append_fast(Cur, [Tr]);
                false -> P
            end end
    ).

%% Fold every unary `:where` constraint in `cs` onto the matching parameter in `ps`.
% local
xar_t18b_fold_where_into_params(Ps, Cs) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> Ps;
        false ->
            C = al_car(Cs),
            xar_t18b_fold_where_into_params(
                xar_t18b_add_shorthand_c(Ps, string:lowercase(al_str(al_car(al_cdr(C)))), al_car(C)),
                al_cdr(Cs)
            )
    end.

%% Rewrite a generic `def` header: erase effect arguments from `:where`, folding pure-unary non-T15 constraints into shorthand.
% local
% -spec xar_t18b_erase_def_hdr(any(), string(), any()) -> any().
xar_t18b_erase_def_hdr(Hdr, Scope, Tmap) ->
    case (not (is_list(Hdr) andalso Hdr =/= [])) of
        true -> Hdr;
        false ->
            {values, Ps0, Cs0} = xar_t18b_split_where(al_cdr(Hdr), nil),
            case (Cs0 =:= nil orelse Cs0 =:= []) of
                true -> Hdr;
                false ->
                    Cs = xar_t18b_erase_where(Cs0),
                    Vsyms = xar_filter(Ps0, fun(P) -> (not al_truthy(xar_t18b_eff_sym_p(P))) end),
                    Pset = xar_tparam_strs_to_set(xar_map_list(Vsyms, 'xar-tparam-elt-name'), #{}),
                    CanFold = xar_all_p(Cs, fun(C) -> xar_t18b_foldable_unary_c_p(C, Pset, Scope, Tmap, nil) end),
                    case al_truthy(CanFold) of
                        true -> al_cons(al_car(Hdr), xar_t18b_fold_where_into_params(Ps0, Cs));
                        false -> al_cons(al_car(Hdr), xar_append_fast(Ps0, al_cons(':where', Cs)))
                    end
            end
    end.

%% Rewrite an `impl` declaration: strip target effect args, fold parameterized impl `:where`, strip impl effect vars from members.
% local
% -spec xar_t18b_erase_impl(any(), string(), string(), any()) -> any().
xar_t18b_erase_impl(F, Scope, Lang, Tmap) ->
    IsParam = xar_t15_param_impl_p(F),
    Hdr0 = case al_truthy(IsParam) of
        true -> al_nth(2, F);
        false -> al_car(al_cdr(F))
    end,
    Nhdr = al_cons(al_car(Hdr0), xar_t18b_strip_eff_args(al_cdr(Hdr0))),
    Body0 = case al_truthy(IsParam) of
        true -> al_cdr(al_cdr(al_cdr(F)));
        false -> al_cdr(al_cdr(F))
    end,
    case (not al_truthy(IsParam)) of
        true -> [al_car(F) | al_cons(Nhdr, Body0)];
        false ->
            {values, Ps0, Cs0} = xar_t18b_split_where(al_car(al_cdr(F)), nil),
            Vps = xar_filter(Ps0, fun(P) -> (not al_truthy(xar_t18b_eff_sym_p(P))) end),
            Eps = xar_filter(Ps0, fun xar_t18b_eff_sym_p/1),
            Evset = case (Eps =:= nil orelse Eps =:= []) of
                true -> nil;
                false -> xar_tparam_strs_to_set(xar_map_list(Eps, fun(E) -> string:lowercase(al_str(E)) end), #{})
            end,
            Cs = xar_t18b_erase_where(Cs0),
            Pset = xar_tparam_strs_to_set(xar_map_list(Vps, 'xar-tparam-elt-name'), #{}),
            Bad = xar_filter(
                Cs,
                fun(C) -> (not al_truthy(xar_t18b_foldable_unary_c_p(C, Pset, Scope, Tmap, true))) end
            ),
            case (is_list(Bad) andalso Bad =/= []) of
                true -> error(("render: non-unary :where constraint " ++ format_sexp(al_car(Bad)) ++ " in parameterized impl is not supported in " ++ Lang));
                false ->
                    Folded = xar_t18b_fold_where_into_params(Vps, Cs),
                    Nbody = xar_map_list(Body0, fun(D) -> xar_t18b_erase_def_effvars(D, Evset) end),
                    case (Folded =:= nil orelse Folded =:= []) of
                        true -> [al_car(F) | al_cons(Nhdr, Nbody)];
                        false -> [al_car(F) | [Folded | al_cons(Nhdr, Nbody)]]
                    end
            end
    end.

%% Rewrite top-level and inline-module forms in `xar-t18b-prepare-pre`.
% local
% -spec xar_t18b_erase_forms(any(), string(), string(), any(), any(), any()) -> any().
xar_t18b_erase_forms(Forms, Scope, Lang, Tmap, Dset, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            Nf = case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true -> F;
                false -> case ((al_str(al_car(F)) =:= "module") andalso
                    al_pairp(al_cdr(F)) andalso
                    is_atom(al_car(al_cdr(F)))) of
                    true -> [al_car(F) | al_cons(al_car(al_cdr(F)), xar_t18b_erase_forms(
    al_cdr(al_cdr(F)),
    xar_t18b_scope_key(Scope, al_str(al_car(al_cdr(F)))),
    Lang,
    Tmap,
    Dset,
    nil
))];
                    false -> case al_truthy(xar_trait_form_p(F)) of
                        true -> xar_t18b_erase_trait(F, Scope, Dset);
                        false -> case al_truthy(xar_impl_form_p(F)) of
                            true -> xar_t18b_erase_impl(F, Scope, Lang, Tmap);
                            false -> case (al_truthy(xar_t15_def_head_p(al_car(F))) andalso
                                al_pairp(al_cdr(F)) andalso
                                al_pairp(al_cdr(al_cdr(F)))) of
                                true -> [al_car(F) | al_cons(xar_t18b_erase_def_hdr(al_car(al_cdr(F)), Scope, Tmap), al_cdr(al_cdr(F)))];
                                false -> F
                            end
                        end
                    end
                end
            end,
            xar_t18b_erase_forms(al_cdr(Forms), Scope, Lang, Tmap, Dset, al_cons(Nf, Acc))
    end.

%% Wave-T18B Phase 1 pre-pass (runs before `xar-t11-desugar`): erase effects from traits, impls, and `:where`
%% constraints, validate object safety for all `dyn` traits, and mark dyn-used traits.
% -spec xar_t18b_prepare_pre(any(), string()) -> any().
xar_t18b_prepare_pre(Forms, Lang) ->
    case ((Lang =:= "compact") orelse (not al_truthy(xar_t18b_active_p(Forms)))) of
        true -> Forms;
        false ->
            Tmap = xar_t18b_index_traits(Forms, "", #{}),
            Dset = xar_t18b_collect_dyn_traits(Forms, "", Lang, Tmap, #{}),
            xar_t18b_erase_forms(Forms, "", Lang, Tmap, Dset, nil)
    end.

%% Fast scan returning true when `forms` contains any `(dyn ...)` type or `(pack-dyn ...)` expression.
% local
% -spec xar_t18b_has_dyn_p(any()) -> boolean().
xar_t18b_has_dyn_p(Todo) ->
    case (not (is_list(Todo) andalso Todo =/= [])) of
        true -> nil;
        false ->
            X = al_car(Todo),
            Rest = al_cdr(Todo),
            case (not (is_list(X) andalso X =/= [])) of
                true -> xar_t18b_has_dyn_p(Rest);
                false -> case (is_atom(al_car(X)) andalso al_truthy(xar_str_eq2(al_str(al_car(X)), "quote", "quasiquote"))) of
                    true -> xar_t18b_has_dyn_p(Rest);
                    false -> case (al_truthy(xar_t18b_dyn_type_p(X)) orelse al_truthy(xar_t18b_pack_dyn_p(X))) of
                        true -> true;
                        false -> xar_t18b_has_dyn_p(xar_push_list_rev(X, Rest))
                    end
                end
            end
    end.

%% Index traits, struct constructors/accessors, ADT constructors, aliases, and function return types for dyn lowering.
% local
% -spec xar_t18b_dyn_index(any(), string(), any()) -> any().
xar_t18b_dyn_index(Forms, Scope, Idx) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Idx;
        false ->
            F = al_car(Forms),
            Hn = case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true -> string:lowercase(al_str(al_car(F)));
                false -> ""
            end,
            Idx1 = case ((Hn =:= "module") andalso al_pairp(al_cdr(F)) andalso is_atom(al_car(al_cdr(F)))) of
                true -> xar_t18b_dyn_index(al_cdr(al_cdr(F)), xar_t18b_scope_key(Scope, al_str(al_car(al_cdr(F)))), Idx);
                false -> case al_truthy(xar_trait_form_p(F)) of
                    true -> xar_t18b_dyn_idx_trait(F, Scope, Idx);
                    false -> case (al_truthy(xar_str_eq2(Hn, "struct", "defstruct")) andalso al_pairp(al_cdr(F))) of
                        true -> xar_t18b_dyn_idx_struct(al_car(al_cdr(F)), al_cdr(al_cdr(F)), Scope, Idx);
                        false -> case (al_truthy(xar_str_eq2(Hn, "data", "deftype")) andalso al_pairp(al_cdr(F))) of
                            true -> xar_t18b_dyn_idx_data(al_car(al_cdr(F)), al_cdr(al_cdr(F)), Scope, Idx);
                            false -> case ((Hn =:= "type") andalso
                                al_pairp(al_cdr(F)) andalso
                                is_atom(al_car(al_cdr(F))) andalso
                                al_pairp(al_cdr(al_cdr(F)))) of
                                true -> al_put(Idx, ("alias/" ++ xar_t18b_scope_key(Scope, al_str(al_car(al_cdr(F))))), al_nth(2, F));
                                false -> case ((is_list(F) andalso F =/= []) andalso
                                    al_truthy(xar_t15_def_head_p(al_car(F))) andalso
                                    al_pairp(al_cdr(al_cdr(F))) andalso
                                    al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) of
                                    true -> Hdr = al_car(al_cdr(F)),
                                    Nm = al_str(case (is_list(Hdr) andalso Hdr =/= []) of
    true -> al_car(Hdr);
    false -> Hdr
end),
                                    Rt = xar_t15_return(al_cdr(al_cdr(al_cdr(F)))),
                                    case (Rt =:= nil orelse Rt =:= []) of
                                        true -> Idx;
                                        false -> al_put(Idx, ("ret/" ++ xar_t18b_scope_key(Scope, Nm)), Rt)
                                    end;
                                    false -> Idx
                                end
                            end
                        end
                    end
                end
            end,
            xar_t18b_dyn_index(al_cdr(Forms), Scope, Idx1)
    end.

%% Index a trait form and its method declarations into `idx`.
% local
% -spec xar_t18b_dyn_idx_trait(any(), string(), any()) -> any().
xar_t18b_dyn_idx_trait(F, Scope, Idx) ->
    {values, Traw, _Tv} = xar_trait_hdr(F),
    Tkey = xar_t18b_scope_key(Scope, Traw),
    al_put(Idx, ("trait/" ++ Tkey), F).

%% Index struct constructors (`S`, `make-S`) and field accessors (`S-field`) into `idx`.
% local
% -spec xar_t18b_dyn_idx_struct(any(), any(), string(), any()) -> any().
xar_t18b_dyn_idx_struct(Hdr, Fields, Scope, Idx) ->
    Nm = al_str(case (is_list(Hdr) andalso Hdr =/= []) of
    true -> al_car(Hdr);
    false -> Hdr
end),
    K1 = xar_t18b_scope_key(Scope, Nm),
    K2 = xar_t18b_scope_key(Scope, ("make-" ++ Nm)),
    I1 = al_put(al_put(Idx, ("ret/" ++ K1), Hdr), ("ret/" ++ K2), Hdr),
    xar_t18b_dyn_idx_sfields(Nm, Fields, Scope, I1).

%% Index each field accessor `S-field -> field-type` into `idx`.
% local
% -spec xar_t18b_dyn_idx_sfields(string(), any(), string(), any()) -> any().
xar_t18b_dyn_idx_sfields(Snm, Fields, Scope, Idx) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> Idx;
        false ->
            {values, Fsym, Ht, Fty} = xar_split_typed_item(al_car(Fields)),
            Idx1 = case al_truthy(Ht) of
                true -> al_put(Idx, ("ret/" ++ xar_t18b_scope_key(Scope, (Snm ++ "-" ++ al_str(Fsym)))), Fty);
                false -> Idx
            end,
            xar_t18b_dyn_idx_sfields(Snm, al_cdr(Fields), Scope, Idx1)
    end.

%% Index ADT variant constructors into `idx`.
% local
% -spec xar_t18b_dyn_idx_data(any(), any(), string(), any()) -> any().
xar_t18b_dyn_idx_data(Hdr, Vs, Scope, Idx) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Idx;
        false ->
            V = al_car(Vs),
            Nm = al_str(case (is_list(V) andalso V =/= []) of
    true -> al_car(V);
    false -> V
end),
            K = xar_t18b_scope_key(Scope, Nm),
            xar_t18b_dyn_idx_data(Hdr, al_cdr(Vs), Scope, al_put(Idx, ("ret/" ++ K), Hdr))
    end.

%% Look up an entry under `ns` in `idx`, checking lexical `scope` first then top level.
% local
% -spec xar_t18b_idx_get(any(), string(), string(), string()) -> any().
xar_t18b_idx_get(Idx, Ns, Raw, Scope) ->
    Low = string:lowercase(Raw),
    Loc = case (Scope =:= "") of
        true -> Low;
        false -> (Scope ++ "/" ++ Low)
    end,
    case (bytes_find_byte(Low, 0, 47) >= 0) of
        true -> maps:get((Ns ++ Low), Idx, nil);
        false -> case maps:is_key((Ns ++ Loc), Idx) of
            true -> maps:get((Ns ++ Loc), Idx, nil);
            false -> maps:get((Ns ++ Low), Idx, nil)
        end
    end.

%% Expand top-level or scoped type aliases up to `lim` hops so `(type MyDyn (dyn Source))` resolves cleanly.
% local
% -spec xar_t18b_expand_alias(any(), any(), string(), integer()) -> any().
xar_t18b_expand_alias(Ty, Idx, Scope, Lim) ->
    case ((Lim =< 0) orelse (not is_atom(Ty))) of
        true -> Ty;
        false ->
            Hit = xar_t18b_idx_get(Idx, "alias/", al_str(Ty), Scope),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> Ty;
                false -> xar_t18b_expand_alias(Hit, Idx, Scope, al_wrap((Lim - 1)))
            end
    end.

%% Unwrap aliases and optional `(? T)` around a `(dyn ...)` type when resolving a method receiver.
% local
% -spec xar_t18b_as_dyn_type(any(), any(), string()) -> any().
xar_t18b_as_dyn_type(Ty, Idx, Scope) ->
    T1 = xar_t18b_expand_alias(Ty, Idx, Scope, 8),
    case al_truthy(xar_t18b_dyn_type_p(T1)) of
        true -> T1;
        false -> case ((is_list(T1) andalso T1 =/= []) andalso
            is_atom(al_car(T1)) andalso
            (al_str(al_car(T1)) =:= "?") andalso
            al_pairp(al_cdr(T1))) of
            true -> T2 = xar_t18b_expand_alias(al_car(al_cdr(T1)), Idx, Scope, 8),
            case al_truthy(xar_t18b_dyn_type_p(T2)) of
                true -> T2;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Find method `mlow` on trait `tkey` or any transitive supertrait in `idx`, returning `(values owner-tkey method-decl)`.
% local
% -spec xar_t18b_find_dyn_method(string(), string(), any(), any()) -> any().
xar_t18b_find_dyn_method(Tkey, Mlow, Idx, Seen) ->
    case maps:is_key(Tkey, Seen) of
        true -> {values, nil, nil};
        false ->
            Tf = maps:get(("trait/" ++ Tkey), Idx, nil),
            case (Tf =:= nil orelse Tf =:= []) of
                true -> {values, nil, nil};
                false ->
                    Hit = al_car(xar_filter(xar_trait_methods(Tf), fun(D) -> (string:lowercase(al_str(al_car(D))) =:= Mlow) end)),
                    case (not (Hit =:= nil orelse Hit =:= [])) of
                        true -> {values, Tkey, Hit};
                        false ->
                            xar_t18b_find_dyn_method_supers(
                                xar_trait_super_raws(Tf),
                                case xar_key_mod(Tkey) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> "" end,
                                Mlow,
                                Idx,
                                al_put(Seen, Tkey, true)
                            )
                    end
            end
    end.

%% Search supertraits for method `mlow` in `xar-t18b-find-dyn-method`.
% local
% -spec xar_t18b_find_dyn_method_supers(any(), string(), string(), any(), any()) -> any().
xar_t18b_find_dyn_method_supers(Raws, Scope, Mlow, Idx, Seen) ->
    case (not (is_list(Raws) andalso Raws =/= [])) of
        true -> {values, nil, nil};
        false ->
            Low = string:lowercase(al_car(Raws)),
            Sk = case ((Scope =:= "") orelse (bytes_find_byte(Low, 0, 47) >= 0)) of
                true -> Low;
                false -> case maps:is_key(("trait/" ++ Scope ++ "/" ++ Low), Idx) of
                    true -> (Scope ++ "/" ++ Low);
                    false -> Low
                end
            end,
            {values, Ok, D} = xar_t18b_find_dyn_method(Sk, Mlow, Idx, Seen),
            case (not (Ok =:= nil orelse Ok =:= [])) of
                true -> {values, Ok, D};
                false -> xar_t18b_find_dyn_method_supers(al_cdr(Raws), Scope, Mlow, Idx, Seen)
            end
    end.

%% Substitute associated-type projections `(Elem s)` or bare `Elem` in `ty` using `dyn` spec bindings `bmap`.
xar_t18b_subst_assocs(Ty, Bmap) ->
    case ((Ty =:= nil orelse Ty =:= []) orelse (Bmap =:= nil orelse Bmap =:= [])) of
        true -> Ty;
        false -> case is_atom(Ty) of
            true -> al_map_get_or(Bmap, string:lowercase(al_str(Ty)), Ty);
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty))) of
                true -> Hit = maps:get(string:lowercase(al_str(al_car(Ty))), Bmap, nil),
                case (not (Hit =:= nil orelse Hit =:= [])) of
                    true -> Hit;
                    false -> al_cons(al_car(Ty), xar_map_list(al_cdr(Ty), fun(X) -> xar_t18b_subst_assocs(X, Bmap) end))
                end;
                false -> case (is_list(Ty) andalso Ty =/= []) of
                    true -> al_cons(xar_t18b_subst_assocs(al_car(Ty), Bmap), xar_t18b_subst_assocs(al_cdr(Ty), Bmap));
                    false -> Ty
                end
            end
        end
    end.

%% Bind parameter types into `vmap` (`var-low -> raw-type-or-nil`) for `xar-t18b-dyn-walk-expr`.
% local
xar_t18b_bind_params(Ps, Vmap) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Vmap;
        false -> case (is_atom(al_car(Ps)) andalso (string:lowercase(al_str(al_car(Ps))) =:= "&rest")) of
            true -> xar_t18b_bind_params(al_cdr(Ps), Vmap);
            false -> {values, Psym, Ht, Ty} = xar_split_typed_item(al_car(Ps)),
            xar_t18b_bind_params(
                al_cdr(Ps),
                al_put(Vmap, string:lowercase(al_str(Psym)), case al_truthy(Ht) of
                    true -> Ty;
                    false -> nil
                end)
            )
        end
    end.

%% Infer element type of a container type expression for `car`, `at`, `vec-ref`, `get`, etc.
% local
% -spec xar_t18b_elem_type(string(), any(), any(), string()) -> any().
xar_t18b_elem_type(Hn, Cty0, Idx, Scope) ->
    Cty = xar_t18b_expand_alias(Cty0, Idx, Scope, 8),
    case ((is_list(Cty) andalso Cty =/= []) andalso is_atom(al_car(Cty)) andalso al_pairp(al_cdr(Cty))) of
        true ->
            {values, _B, Chn} = xar_strip_bang(string:lowercase(al_str(al_car(Cty)))),
            case (((Hn =:= "car") orelse (Hn =:= "list-head-or")) andalso
                ((Chn =:= "list") orelse (Chn =:= "pair"))) of
                true -> al_car(al_cdr(Cty));
                false -> case (((Hn =:= "at") orelse
                        (Hn =:= "vec-ref") orelse
                        (Hn =:= "pvec-ref") orelse
                        (Hn =:= "vec-get-or") orelse
                        (Hn =:= "pvec-get-or") orelse
                        (Hn =:= "nth") orelse
                        (Hn =:= "elt")) andalso
                    ((Chn =:= "vec") orelse (Chn =:= "pvec") orelse (Chn =:= "list"))) of
                    true -> al_car(al_cdr(Cty));
                    false -> case (((Hn =:= "get") orelse (Hn =:= "map-get") orelse (Hn =:= "get-or") orelse (Hn =:= "map-get-or")) andalso
                        (Chn =:= "map") andalso
                        al_pairp(al_cdr(al_cdr(Cty)))) of
                        true -> al_nth(2, Cty);
                        false -> nil
                    end
                end
            end;
        false -> nil
    end.

%% Walk a list of expressions under `vmap`, returning `(values new-exprs inferred-types)`.
% local
% -spec xar_t18b_walk_exprs(any(), any(), any(), string(), string(), any(), any()) -> any().
xar_t18b_walk_exprs(Xs, Vmap, Idx, Scope, Lang, AccE, AccT) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> {values, lists:reverse(AccE), lists:reverse(AccT)};
        false ->
            {values, E, Ty} = xar_t18b_dyn_walk_expr(al_car(Xs), Vmap, Idx, Scope, Lang),
            xar_t18b_walk_exprs(al_cdr(Xs), Vmap, Idx, Scope, Lang, al_cons(E, AccE), al_cons(Ty, AccT))
    end.

%% Walk `let` / `let*` / `par-let` bindings, threading inferred local types into `inner`.
% local
% -spec xar_t18b_walk_let(any(), any(), any(), boolean(), any(), string(), string(), any()) -> any().
xar_t18b_walk_let(Bs, Outer, Inner, Star, Idx, Scope, Lang, Acc) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> {values, lists:reverse(Acc), Inner};
        false ->
            B = al_car(Bs),
            case (not ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)))) of
                true -> xar_t18b_walk_let(al_cdr(Bs), Outer, Inner, Star, Idx, Scope, Lang, al_cons(B, Acc));
                false ->
                    {values, Sym, Ht, Dty} = xar_split_let_lhs(al_car(B)),
                    {values, E, Ity} = xar_t18b_dyn_walk_expr(
                        al_car(al_cdr(B)),
                        case al_truthy(Star) of
                            true -> Inner;
                            false -> Outer
                        end,
                        Idx,
                        Scope,
                        Lang
                    ),
                    Ty = case al_truthy(Ht) of
                        true -> Dty;
                        false -> Ity
                    end,
                    xar_t18b_walk_let(
                        al_cdr(Bs),
                        Outer,
                        al_put(Inner, string:lowercase(al_str(Sym)), Ty),
                        Star,
                        Idx,
                        Scope,
                        Lang,
                        al_cons([al_car(B) | al_cons(E, al_cdr(al_cdr(B)))], Acc)
                    )
            end
    end.

%% Walk `match` / `cond` / `case` clauses while clearing shadowed match binders.
% local
% -spec xar_t18b_walk_clauses(any(), string(), any(), any(), string(), string(), any()) -> any().
xar_t18b_walk_clauses(Cls, Mode, Vmap, Idx, Scope, Lang, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(Cls),
            case (not (is_list(C) andalso C =/= [])) of
                true -> xar_t18b_walk_clauses(al_cdr(Cls), Mode, Vmap, Idx, Scope, Lang, al_cons(C, Acc));
                false ->
                    {values, Hd, _Ht} = case (Mode =:= "cond") of
                        true -> xar_t18b_dyn_walk_expr(al_car(C), Vmap, Idx, Scope, Lang);
                        false -> {values, al_car(C), nil}
                    end,
                    {values, Bs, _Ts} = xar_t18b_walk_exprs(al_cdr(C), Vmap, Idx, Scope, Lang, nil, nil),
                    xar_t18b_walk_clauses(al_cdr(Cls), Mode, Vmap, Idx, Scope, Lang, al_cons(al_cons(Hd, Bs), Acc))
            end
    end.

%% Lower a `(pack-dyn spec expr)` expression into `(__xar_t18b_dyn_pack meta expr2)`.
% local
% -spec xar_t18b_lower_pack(any(), any(), any(), string(), string()) -> any().
xar_t18b_lower_pack(X, Vmap, Idx, Scope, Lang) ->
    Spec = al_car(al_cdr(X)),
    {values, _Ok, Tsym, _Effs, _Assocs, _Err} = xar_t18b_parse_dyn_spec(Spec),
    {values, E2, Cty0} = xar_t18b_dyn_walk_expr(al_nth(2, X), Vmap, Idx, Scope, Lang),
    Low = string:lowercase(al_str(Tsym)),
    Tkey = case ((Scope =:= "") orelse (bytes_find_byte(Low, 0, 47) >= 0)) of
        true -> Low;
        false -> case maps:is_key(("trait/" ++ Scope ++ "/" ++ Low), Idx) of
            true -> (Scope ++ "/" ++ Low);
            false -> Low
        end
    end,
    Cty = case (Cty0 =:= nil orelse Cty0 =:= []) of
        true -> nil;
        false -> xar_t18b_expand_alias(Cty0, Idx, Scope, 8)
    end,
    RetTy = [dyn, Spec],
    {values, ['__xar_t18b_dyn_pack', [Tkey, Cty, Spec, RetTy], E2], RetTy}.

%% Lower a call expression, emitting `__xar_t18b_dyn_call` when arg 0 has a `(dyn ...)` type and callee is its method.
% local
% -spec xar_t18b_lower_call(any(), any(), any(), string(), string()) -> any().
xar_t18b_lower_call(X, Vmap, Idx, Scope, Lang) ->
    Hd = al_car(X),
    Hn = string:lowercase(al_str(Hd)),
    {values, Es, Ts} = xar_t18b_walk_exprs(al_cdr(X), Vmap, Idx, Scope, Lang, nil, nil),
    Shadowed = maps:is_key(Hn, Vmap),
    Dty = case ((not al_truthy(Shadowed)) andalso
        (is_list(Ts) andalso Ts =/= []) andalso
        (not al_null(al_car(Ts)))) of
        true -> xar_t18b_as_dyn_type(al_car(Ts), Idx, Scope);
        false -> nil
    end,
    case (not (Dty =:= nil orelse Dty =:= [])) of
        true ->
            {values, _Ok, Tsym, _Effs, Assocs, _Err} = xar_t18b_parse_dyn_spec(al_car(al_cdr(Dty))),
            Low = string:lowercase(al_str(Tsym)),
            Tkey = case ((Scope =:= "") orelse (bytes_find_byte(Low, 0, 47) >= 0)) of
                true -> Low;
                false -> case maps:is_key(("trait/" ++ Scope ++ "/" ++ Low), Idx) of
                    true -> (Scope ++ "/" ++ Low);
                    false -> Low
                end
            end,
            Mlow = xar_key_base(Hn),
            {values, Owner, Mdecl} = xar_t18b_find_dyn_method(Tkey, Mlow, Idx, #{}),
            case (not (Owner =:= nil orelse Owner =:= [])) of
                true ->
                    {values, Mraw, _Ps, HasRet, Rty0} = xar_trait_method_parts(Mdecl),
                    Rty = case al_truthy(HasRet) of
                        true -> xar_t18b_subst_assocs(Rty0, xar_t18b_assoc_bind_map(Assocs, #{}));
                        false -> nil
                    end,
                    {values, ['__xar_t18b_dyn_call' | al_cons([Tkey, Owner, al_sym(Mraw), al_car(al_cdr(Dty)), Rty], Es)], Rty};
                false -> {values, al_cons(Hd, Es), xar_t18b_infer_call_ty(Hn, Ts, Idx, Scope)}
            end;
        false -> {values, al_cons(Hd, Es), xar_t18b_infer_call_ty(Hn, Ts, Idx, Scope)}
    end.

%% Infer the result type of a non-dyn call expression from builtins, container accessors, and indexed signatures.
% local
% -spec xar_t18b_infer_call_ty(string(), any(), any(), string()) -> any().
xar_t18b_infer_call_ty(Hn, Ts, Idx, Scope) ->
    case (((Hn =:= "car") orelse
            (Hn =:= "list-head-or") orelse
            (Hn =:= "at") orelse
            (Hn =:= "vec-ref") orelse
            (Hn =:= "pvec-ref") orelse
            (Hn =:= "vec-get-or") orelse
            (Hn =:= "pvec-get-or") orelse
            (Hn =:= "get") orelse
            (Hn =:= "map-get") orelse
            (Hn =:= "get-or") orelse
            (Hn =:= "map-get-or")) andalso
        (is_list(Ts) andalso Ts =/= []) andalso
        (not al_null(al_car(Ts)))) of
        true -> xar_t18b_elem_type(Hn, al_car(Ts), Idx, Scope);
        false -> case (((Hn =:= "nth") orelse (Hn =:= "elt")) andalso
            (is_list(Ts) andalso Ts =/= []) andalso
            al_pairp(al_cdr(Ts)) andalso
            (not al_null(al_car(al_cdr(Ts))))) of
            true -> xar_t18b_elem_type(Hn, al_car(al_cdr(Ts)), Idx, Scope);
            false -> case ((Hn =:= "cdr") andalso (is_list(Ts) andalso Ts =/= [])) of
                true -> al_car(Ts);
                false -> case (((Hn =:= "vec-append") orelse
                        (Hn =:= "vec-push") orelse
                        (Hn =:= "vec-sub") orelse
                        (Hn =:= "vec-take") orelse
                        (Hn =:= "vec-drop") orelse
                        (Hn =:= "vec-tail")) andalso
                    (is_list(Ts) andalso Ts =/= [])) of
                    true -> al_car(Ts);
                    false -> case ((Hn =:= "list") andalso (is_list(Ts) andalso Ts =/= []) andalso (not al_null(al_car(Ts)))) of
                        true -> [list, al_car(Ts)];
                        false -> case ((Hn =:= "vec") andalso (is_list(Ts) andalso Ts =/= []) andalso (not al_null(al_car(Ts)))) of
                            true -> [vec, al_car(Ts)];
                            false -> case ((Hn =:= "+") orelse
                                (Hn =:= "-") orelse
                                (Hn =:= "*") orelse
                                (Hn =:= "fx+") orelse
                                (Hn =:= "fx-") orelse
                                (Hn =:= "len")) of
                                true -> i64;
                                false -> case ((Hn =:= "cat") orelse (Hn =:= "str") orelse (Hn =:= "sub")) of
                                    true -> str;
                                    false -> case ((Hn =:= "f64+") orelse (Hn =:= "f64-")) of
                                        true -> f64;
                                        false -> case ((Hn =:= "=") orelse (Hn =:= "not") orelse (Hn =:= "null")) of
                                            true -> bool;
                                            false -> xar_t18b_idx_get(Idx, "ret/", Hn, Scope)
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

%% Walk one expression in `xar-t18b-prepare-dyn`, lowering `pack-dyn` and `dyn` method calls.
% local
% -spec xar_t18b_dyn_walk_expr(any(), any(), any(), string(), string()) -> any().
xar_t18b_dyn_walk_expr(X, Vmap, Idx, Scope, Lang) ->
    case is_float(X) of
        true -> {values, X, f64};
        false -> case is_number(X) of
            true -> {values, X, i64};
            false -> case is_list(X) of
                true -> {values, X, str};
                false -> case (X =:= true) of
                    true -> {values, X, bool};
                    false -> case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
                        true -> {values, X, case maps:get(string:lowercase(al_str(X)), Vmap, nil) of
    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
    _ ->
        xar_t18b_idx_get(Idx, "ret/", al_str(X), Scope)
end};
                        false -> case (not ((is_list(X) andalso X =/= []) andalso al_truthy(xar_proper_list_p(X)))) of
                            true -> {values, X, nil};
                            false -> case (not is_atom(al_car(X))) of
                                true -> {values, Es, _Ts} = xar_t18b_walk_exprs(X, Vmap, Idx, Scope, Lang, nil, nil),
                                {values, Es, nil};
                                false -> H = string:lowercase(al_str(al_car(X))),
                                case al_truthy(xar_str_eq2(H, "quote", "quasiquote")) of
                                    true -> {values, X, nil};
                                    false -> case al_truthy(xar_t18b_pack_dyn_p(X)) of
                                        true -> xar_t18b_lower_pack(X, Vmap, Idx, Scope, Lang);
                                        false -> case (((H =:= "let") orelse (H =:= "let*") orelse (H =:= "par-let")) andalso
                                            al_pairp(al_cdr(X)) andalso
                                            al_truthy(xar_proper_list_p(al_car(al_cdr(X))))) of
                                            true -> {values, Bs, Inner} = xar_t18b_walk_let(al_car(al_cdr(X)), Vmap, Vmap, (H =:= "let*"), Idx, Scope, Lang, nil),
                                            {values, Es_1, Ts} = xar_t18b_walk_exprs(al_cdr(al_cdr(X)), Inner, Idx, Scope, Lang, nil, nil),
                                            {values, [al_car(X) | al_cons(Bs, Es_1)], case (Ts =:= nil orelse Ts =:= []) of
    true -> nil;
    false -> xar_list_last(Ts)
end};
                                            false -> case (al_truthy(xar_str_eq2(H, "bind", "mv-let")) andalso
                                                al_pairp(al_cdr(X)) andalso
                                                al_pairp(al_cdr(al_cdr(X)))) of
                                                true -> {values, Prod, _Pt} = xar_t18b_dyn_walk_expr(al_nth(2, X), Vmap, Idx, Scope, Lang),
                                                Inner_1 = xar_t18b_bind_params(al_car(al_cdr(X)), Vmap),
                                                {values, Es_2, Ts_1} = xar_t18b_walk_exprs(al_cdr(al_cdr(al_cdr(X))), Inner_1, Idx, Scope, Lang, nil, nil),
                                                {values, [al_car(X) | [al_car(al_cdr(X)) | al_cons(Prod, Es_2)]], case (Ts_1 =:= nil orelse Ts_1 =:= []) of
    true -> nil;
    false -> xar_list_last(Ts_1)
end};
                                                false -> case ((H =:= "lambda") andalso al_pairp(al_cdr(X))) of
                                                    true -> Inner_2 = xar_t18b_bind_params(al_car(al_cdr(X)), Vmap),
                                                    {values, Es_3, _Ts_1} = xar_t18b_walk_exprs(al_cdr(al_cdr(X)), Inner_2, Idx, Scope, Lang, nil, nil),
                                                    {values, [al_car(X) | al_cons(al_car(al_cdr(X)), Es_3)], nil};
                                                    false -> case ((H =:= "if") andalso al_pairp(al_cdr(X))) of
                                                        true -> {values, Es_4, Ts_2} = xar_t18b_walk_exprs(al_cdr(X), Vmap, Idx, Scope, Lang, nil, nil),
                                                        Ty = case (al_pairp(al_cdr(Ts_2)) andalso (not al_null(al_car(al_cdr(Ts_2))))) of
                                                            true -> al_car(al_cdr(Ts_2));
                                                            false -> case al_pairp(al_cdr(al_cdr(Ts_2))) of
                                                                true -> al_car(al_cdr(al_cdr(Ts_2)));
                                                                false -> nil
                                                            end
                                                        end,
                                                        {values, al_cons(al_car(X), Es_4), Ty};
                                                        false -> case (H =:= "progn") of
                                                            true -> {values, Es_5, Ts_3} = xar_t18b_walk_exprs(al_cdr(X), Vmap, Idx, Scope, Lang, nil, nil),
                                                            {values, al_cons(al_car(X), Es_5), case (Ts_3 =:= nil orelse Ts_3 =:= []) of
    true -> nil;
    false -> xar_list_last(Ts_3)
end};
                                                            false -> case (H =:= "cond") of
                                                                true -> {values, al_cons(al_car(X), xar_t18b_walk_clauses(al_cdr(X), "cond", Vmap, Idx, Scope, Lang, nil)), nil};
                                                                false -> case (al_truthy(xar_str_eq2(H, "case", "match")) andalso al_pairp(al_cdr(X))) of
                                                                    true -> {values, Sc, _St} = xar_t18b_dyn_walk_expr(al_car(al_cdr(X)), Vmap, Idx, Scope, Lang),
                                                                    {values, [al_car(X) | al_cons(Sc, xar_t18b_walk_clauses(al_cdr(al_cdr(X)), H, Vmap, Idx, Scope, Lang, nil))], nil};
                                                                    false -> xar_t18b_lower_call(X, Vmap, Idx, Scope, Lang)
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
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

%% Walk a `def` / `def-` / `defun` / `defun-local` form in `xar-t18b-prepare-dyn`.
% local
% -spec xar_t18b_dyn_walk_def(any(), any(), string(), string()) -> any().
xar_t18b_dyn_walk_def(F, Idx, Scope, Lang) ->
    Ps = al_nth(2, F),
    Rest = al_cdr(al_cdr(al_cdr(F))),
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
    AfterRet = case al_truthy(HasRet) of
        true -> al_cdr(al_cdr(Rest));
        false -> Rest
    end,
    Vmap = xar_t18b_bind_params(Ps, #{}),
    Tps0 = case al_truthy(xar_fn_hdr_p(al_car(al_cdr(F)))) of
        true ->
            {values, _Fs, _Fr, Ts} = xar_split_fn_hdr(al_car(al_cdr(F))),
            Ts;
        false -> nil
    end,
    Evars = begin
        {values, _Vt, Evs} = xar_partition_tparams(Tps0),
        Evs
    end,
    Evset = case (Evars =:= nil orelse Evars =:= []) of
        true -> nil;
        false -> xar_tparam_strs_to_set(Evars, #{})
    end,
    {values, HasCap, CapSpec, Body0} = xar_split_defun_cap_ev(AfterRet, Evset),
    {values, Body, _Ts} = xar_t18b_walk_exprs(Body0, Vmap, Idx, Scope, Lang, nil, nil),
    T1 = case al_truthy(HasCap) of
        true -> al_cons(CapSpec, Body);
        false -> Body
    end,
    T2 = case al_truthy(HasRet) of
        true -> [al_car(Rest) | al_cons(al_car(al_cdr(Rest)), T1)];
        false -> T1
    end,
    [al_car(F) | [al_car(al_cdr(F)) | al_cons(Ps, T2)]].

%% Walk top-level and module forms in `xar-t18b-prepare-dyn`.
% local
% -spec xar_t18b_dyn_walk_forms(any(), any(), string(), string(), any()) -> any().
xar_t18b_dyn_walk_forms(Forms, Idx, Scope, Lang, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            Nf = case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true -> F;
                false -> case ((al_str(al_car(F)) =:= "module") andalso
                    al_pairp(al_cdr(F)) andalso
                    is_atom(al_car(al_cdr(F)))) of
                    true -> [al_car(F) | al_cons(al_car(al_cdr(F)), xar_t18b_dyn_walk_forms(
    al_cdr(al_cdr(F)),
    Idx,
    xar_t18b_scope_key(Scope, al_str(al_car(al_cdr(F)))),
    Lang,
    nil
))];
                    false -> case (al_truthy(xar_t15_def_head_p(al_car(F))) andalso
                        al_pairp(al_cdr(al_cdr(F))) andalso
                        al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) of
                        true -> xar_t18b_dyn_walk_def(F, Idx, Scope, Lang);
                        false -> case al_truthy(xar_impl_form_p(F)) of
                            true -> Isp = xar_t15_param_impl_p(F),
                            Body = case al_truthy(Isp) of
                                true -> al_cdr(al_cdr(al_cdr(F)));
                                false -> al_cdr(al_cdr(F))
                            end,
                            Nb = xar_map_list(
                                Body,
                                fun(D) -> case ((is_list(D) andalso D =/= []) andalso
                                        al_truthy(xar_t15_def_head_p(al_car(D))) andalso
                                        al_pairp(al_cdr(al_cdr(D)))) of
                                        true -> xar_t18b_dyn_walk_def(D, Idx, Scope, Lang);
                                        false -> D
                                    end end
                            ),
                            case al_truthy(Isp) of
                                true -> [al_car(F) | [al_car(al_cdr(F)) | al_cons(al_nth(2, F), Nb)]];
                                false -> [al_car(F) | al_cons(al_car(al_cdr(F)), Nb)]
                            end;
                            false -> case (al_truthy(xar_trait_form_p(F)) orelse
                                al_truthy(xar_str_eq2(al_str(al_car(F)), "struct", "defstruct")) orelse
                                al_truthy(xar_str_eq2(al_str(al_car(F)), "data", "type")) orelse
                                al_truthy(xar_str_eq2(al_str(al_car(F)), "export", "import")) orelse
                                (al_str(al_car(F)) =:= "defmacro")) of
                                true -> F;
                                false -> {values, E, _Ty} = xar_t18b_dyn_walk_expr(F, #{}, Idx, Scope, Lang),
                                E
                            end
                        end
                    end
                end
            end,
            xar_t18b_dyn_walk_forms(al_cdr(Forms), Idx, Scope, Lang, al_cons(Nf, Acc))
    end.

%% Wave-T18B Phase 2 pass (runs after `xar-t11-desugar` and `xar-t11-num-pass`, before `xar-t15-prepare`):
%% lower `(pack-dyn ...)` and trait method calls on `(dyn ...)` receivers into target-consumed markers.
% -spec xar_t18b_prepare_dyn(any(), string()) -> any().
xar_t18b_prepare_dyn(Forms, Lang) ->
    case ((Lang =:= "compact") orelse (not al_truthy(xar_t18b_has_dyn_p(Forms)))) of
        true -> Forms;
        false ->
            Idx = xar_t18b_dyn_index(Forms, "", #{}),
            xar_t18b_dyn_walk_forms(Forms, Idx, "", Lang, nil)
    end.

%% Render a `(dyn <spec>)` existential type in `lang` per Design Section 10.2.
% -spec xar_t18b_render_dyn_type(any(), string(), any(), any(), any(), any()) -> string().
xar_t18b_render_dyn_type(Ty, Lang, Kw, Env, Stbl, Tpset) ->
    {values, Ok, Tsym, _Effs, Assocs, Err} = xar_t18b_parse_dyn_spec(al_car(al_cdr(Ty))),
    case (not al_truthy(Ok)) of
        true -> error(("render: dyn type is not supported in " ++ Lang ++ ": " ++ Err));
        false ->
            Traw = al_str(Tsym),
            Tkey = case (Stbl =:= nil orelse Stbl =:= []) of
                true -> string:lowercase(Traw);
                false -> xar_resolve_trait_key_env(Traw, Env, Stbl)
            end,
            Tf = xar_trait_form_of(Tkey, Stbl),
            Anames = case (Tf =:= nil orelse Tf =:= []) of
                true -> xar_map_list(Assocs, car);
                false -> xar_t15_nat_trait_assoc_names(Tf)
            end,
            Bmap = xar_t18b_assoc_bind_map(Assocs, #{}),
            case (Lang =:= "py") of
                true -> xar_trait_pascal_in(Traw, Env, Stbl, Kw, "py");
                false -> case (Lang =:= "js") of
                    true -> xar_trait_pascal_in(Traw, Env, Stbl, Kw, "js");
                    false -> case (Lang =:= "ts") of
                        true -> Base = (xar_trait_pascal_in(Traw, Env, Stbl, Kw, "ts") ++ "Dyn"),
                        Aargs = xar_t18b_render_assoc_vals(Anames, Bmap, "ts", Kw, Env, Stbl, Tpset),
                        case (Aargs =:= nil orelse Aargs =:= []) of
                            true -> Base;
                            false -> (Base ++ "<" ++ string_join(Aargs, ", ") ++ ">")
                        end;
                        false -> case (Lang =:= "rust") of
                            true -> Tname = xar_trait_pascal_in(Traw, Env, Stbl, Kw, "rust"),
                            Eqs = xar_t18b_render_rust_assoc_eqs(Anames, Bmap, Kw, Env, Stbl, Tpset),
                            ("Box<dyn " ++ Tname ++ case (Eqs =:= nil orelse Eqs =:= []) of
    true -> "";
    false -> ("<" ++ string_join(Eqs, ", ") ++ ">")
end ++ ">");
                            false -> case (Lang =:= "go") of
                                true -> Tname_1 = xar_go_trait_name_in(Traw, Env, Stbl, Kw),
                                Aargs_1 = xar_t18b_render_assoc_vals(Anames, Bmap, "go", Kw, Env, Stbl, Tpset),
                                case (Anames =:= nil orelse Anames =:= []) of
                                    true -> Tname_1;
                                    false -> (Tname_1 ++ "Dyn[" ++ string_join(Aargs_1, ", ") ++ "]")
                                end;
                                false -> case (Lang =:= "erl") of
                                    true -> "{dyn, atom(), any()}";
                                    false -> case (Lang =:= "cpp") of
                                        true -> Base_1 = (xar_cpp_trait_name_in(Traw, Env, Stbl, Kw) ++ "Dyn"),
                                        Aargs_2 = xar_t18b_render_assoc_vals(Anames, Bmap, "cpp", Kw, Env, Stbl, Tpset),
                                        ("std::shared_ptr<" ++ Base_1 ++ case (Aargs_2 =:= nil orelse Aargs_2 =:= []) of
    true -> "";
    false -> ("<" ++ string_join(Aargs_2, ", ") ++ ">")
end ++ ">");
                                        false -> case (Lang =:= "swift") of
                                            true -> Tname_2 = xar_sw_lookup_pascal(Traw, Env, Stbl, Kw),
                                            Aargs_3 = xar_t18b_render_assoc_vals(Anames, Bmap, "swift", Kw, Env, Stbl, Tpset),
                                            ("any " ++ Tname_2 ++ case (Aargs_3 =:= nil orelse Aargs_3 =:= []) of
    true -> "";
    false -> ("<" ++ string_join(Aargs_3, ", ") ++ ">")
end);
                                            false -> case (Lang =:= "kotlin") of
                                                true -> Tname_3 = xar_kt_lookup_pascal(Traw, Env, Stbl, Kw),
                                                Aargs_4 = xar_t18b_render_assoc_vals(Anames, Bmap, "kotlin", Kw, Env, Stbl, Tpset),
                                                (Tname_3 ++ case (Aargs_4 =:= nil orelse Aargs_4 =:= []) of
    true -> "";
    false -> ("<" ++ string_join(Aargs_4, ", ") ++ ">")
end);
                                                false -> format_sexp(Ty)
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

%% Render bound associated-type values in declaration order for generic `dyn` interfaces.
% local
% -spec xar_t18b_render_assoc_vals(any(), any(), string(), any(), any(), any(), any()) -> any().
xar_t18b_render_assoc_vals(Anames, Bmap, Lang, Kw, Env, Stbl, Tpset) ->
    xar_map_list(
        Anames,
        fun(A) -> At = maps:get(string:lowercase(al_str(A)), Bmap, nil),
            case (At =:= nil orelse At =:= []) of
                true -> xar_t15_type_in(any, Lang, Kw, Env, Stbl, Tpset);
                false -> xar_t15_type_in(At, Lang, Kw, Env, Stbl, Tpset)
            end end
    ).

%% Render Rust `Assoc = Type` bindings inside `Box<dyn Trait<Assoc = Type>>`.
% local
xar_t18b_render_rust_assoc_eqs(Anames, Bmap, Kw, Env, Stbl, Tpset) ->
    xar_map_list(
        Anames,
        fun(A) -> At = maps:get(string:lowercase(al_str(A)), Bmap, nil),
            Rt = xar_render_type_in(
                case (At =:= nil orelse At =:= []) of
                    true -> any;
                    false -> At
                end,
                "rust",
                Kw,
                Env,
                xar_stbl_with_tpset(Stbl, Tpset)
            ),
            (xar_pascal_ident(al_str(A), Kw) ++ " = " ++ Rt) end
    ).

%% Render a TypeScript receiver-bound `export interface <Trait>Dyn` companion for a dyn-used trait.
% -spec xar_t18b_ts_dyn_iface(any(), any(), any()) -> string().
xar_t18b_ts_dyn_iface(F, Env, Stbl) ->
    case (not al_truthy(xar_t18b_trait_is_dyn_p(F))) of
        true -> "";
        false ->
            {values, Traw, Tyvar} = xar_trait_hdr(F),
            Kw = xar_env_kw(Env),
            Tkey = xar_resolve_trait_key_env(Traw, Env, Stbl),
            Tname = xar_trait_pascal_in(Traw, Env, Stbl, Kw, "ts"),
            Anames = xar_t15_nat_trait_assoc_names(F),
            Avars = xar_map_list(Anames, fun(A) -> xar_pascal_ident(al_str(A), Kw) end),
            Tpset = xar_t18b_assoc_tpset(Anames, Avars, #{}),
            StblTp = xar_stbl_with_tpset(Stbl, Tpset),
            AllMs = xar_t18b_dyn_all_methods(Tkey, Stbl),
            Lines = xar_t18b_ts_dyn_methods(AllMs, Env, StblTp, Kw, nil),
            ("export interface " ++ Tname ++ "Dyn" ++ case (Avars =:= nil orelse Avars =:= []) of
    true -> "";
    false -> ("<" ++ string_join(xar_map_list(Avars, fun(V) -> (V ++ " = unknown") end), ", ") ++ ">")
end ++ " {\n" ++ Lines ++ "}\n\n")
    end.

%% Build `assoc-low -> RenderedVar` map for dyn interface rendering.
% local
xar_t18b_assoc_tpset(Anames, Avars, Acc) ->
    case ((Anames =:= nil orelse Anames =:= []) orelse (Avars =:= nil orelse Avars =:= [])) of
        true -> Acc;
        false ->
            xar_t18b_assoc_tpset(
                al_cdr(Anames),
                al_cdr(Avars),
                al_put(Acc, string:lowercase(al_str(al_car(Anames))), al_car(Avars))
            )
    end.

%% Render receiver-less TypeScript method signatures for `<Trait>Dyn`.
% local
% -spec xar_t18b_ts_dyn_methods(any(), any(), any(), any(), any()) -> string().
xar_t18b_ts_dyn_methods(Oms, Env, StblTp, Kw, Acc) ->
    case (Oms =:= nil orelse Oms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            {values, Mraw, Params, HasRet, Ret} = xar_trait_method_parts(al_cdr(al_car(Oms))),
            {values, Pn, Pt} = xar_prep_struct_fields_in(
                case (is_list(Params) andalso Params =/= []) of
                    true -> al_cdr(Params);
                    false -> nil
                end,
                Env,
                StblTp,
                "ts",
                Kw,
                nil,
                nil
            ),
            Pstr = xar_t18b_fmt_typed_params(Pn, Pt, "unknown", ": ", ", ", nil),
            Rstr = case al_truthy(HasRet) of
                true -> xar_render_type_in(Ret, "ts", Kw, Env, StblTp);
                false -> "unknown"
            end,
            xar_t18b_ts_dyn_methods(
                al_cdr(Oms),
                Env,
                StblTp,
                Kw,
                al_cons(("  " ++ xar_sanitize_ident(Mraw, "ts", Kw) ++ "(" ++ Pstr ++ "): " ++ Rstr ++ ";\n"), Acc)
            )
    end.

%% Format `name<sep>type` parameter lists joined by `jsep`.
% local
% -spec xar_t18b_fmt_typed_params(any(), any(), string(), string(), string(), any()) -> string().
xar_t18b_fmt_typed_params(Fs, Ts, Dflt, Sep, Jsep, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> string_join(lists:reverse(Acc), Jsep);
        false ->
            Ty = case ((Ts =:= nil orelse Ts =:= []) orelse al_null(al_car(Ts))) of
                true -> Dflt;
                false -> al_car(Ts)
            end,
            xar_t18b_fmt_typed_params(
                al_cdr(Fs),
                case (is_list(Ts) andalso Ts =/= []) of
                    true -> al_cdr(Ts);
                    false -> nil
                end,
                Dflt,
                Sep,
                Jsep,
                al_cons((al_car(Fs) ++ Sep ++ Ty), Acc)
            )
    end.

%% Render a dyn-used Rust trait with `&self` receiver methods so `Box<dyn Trait>` is object safe.
% -spec xar_t18b_rust_dyn_trait(any(), any(), any()) -> string().
xar_t18b_rust_dyn_trait(F, Env, Stbl) ->
    {values, Traw, Tyvar} = xar_trait_hdr(F),
    Kw = xar_env_kw(Env),
    Cm = xar_env_curmod(Env),
    Tkey = xar_resolve_trait_key_env(Traw, Env, Stbl),
    Tname = xar_trait_pascal_in(Traw, Env, Stbl, Kw, "rust"),
    Sups = xar_map_list(xar_trait_super_raws(F), fun(R) -> xar_trait_pascal_in(R, Env, Stbl, Kw, "rust") end),
    Anames = xar_t15_nat_trait_assoc_names(F),
    Adcls = bytes_concat(xar_map_list(Anames, fun(A) -> ("    type " ++ xar_pascal_ident(al_str(A), Kw) ++ ";\n") end)),
    StblTp = xar_t18b_rust_assoc_stbl(
        al_put(case (Stbl =:= nil orelse Stbl =:= []) of
            true -> #{};
            false -> Stbl
        end, "__cur_trait_form", F),
        Tyvar,
        Anames,
        Kw
    ),
    Body = xar_t18b_rust_dyn_trait_methods(xar_trait_methods(F), F, Env, StblTp, Kw, nil),
    Recs = xar_trait_impl_recs(Tkey, Stbl),
    Fwd = case ((not al_truthy(xar_t15_trait_p(F))) andalso
        (not (Recs =:= nil orelse Recs =:= [])) andalso
        (not al_truthy(xar_trait_has_impl_in_mod_p(Cm, Recs)))) of
        true -> xar_rust_trait_forwarders(Tkey, Env, Stbl);
        false -> ""
    end,
    ("// " ++ xar_sanitize_comment(xar_trait_note(Tname), true) ++ "\n" ++ xar_t18b_trait_eff_comment(F, "// ") ++ "pub trait " ++ Tname ++ case (Sups =:= nil orelse Sups =:= []) of
    true -> "";
    false -> (": " ++ string_join(Sups, " + "))
end ++ " {\n" ++ Adcls ++ Body ++ "}\n\n" ++ Fwd).

%% Bind `Self` and `Self::Assoc` into `stbl` for Rust dyn-trait method rendering.
% local
% -spec xar_t18b_rust_assoc_stbl(any(), string(), any(), any()) -> any().
xar_t18b_rust_assoc_stbl(Stbl, Tyvar, Anames, Kw) ->
    _Th1 = case (Tyvar =:= "") of
        true -> #{};
        false -> al_put(#{}, Tyvar, "Self")
    end,
    _Th2 = xar_t18b_add_self_assocs(Anames, Kw, _Th1),
    xar_stbl_with_tpset(Stbl, _Th2).

%% Map each associated type name to `Self::<Assoc>` in a Rust trait type-parameter set.
% local
xar_t18b_add_self_assocs(Anames, Kw, M) ->
    case (Anames =:= nil orelse Anames =:= []) of
        true -> M;
        false ->
            A = al_car(Anames),
            xar_t18b_add_self_assocs(
                al_cdr(Anames),
                Kw,
                al_put(M, string:lowercase(al_str(A)), ("Self::" ++ xar_pascal_ident(al_str(A), Kw)))
            )
    end.

%% Emit `&self` method items (required and default) inside a dyn-used Rust trait.
% local
% -spec xar_t18b_rust_dyn_trait_methods(any(), any(), any(), any(), any(), any()) -> string().
xar_t18b_rust_dyn_trait_methods(Ms, Tf, Env, StblTp, Kw, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            D = al_car(Ms),
            Dd = xar_trait_dflt_of(D, StblTp),
            {values, Mraw, Params, HasRet, Ret} = xar_trait_method_parts(D),
            Nm = xar_sanitize_ident(Mraw, "rust", Kw),
            P0 = case (is_list(Params) andalso Params =/= []) of
                true ->
                    {values, Ps, _Ht, _T} = xar_split_typed_item(al_car(Params)),
                    xar_sanitize_ident(al_str(Ps), "rust", Kw);
                false -> "self"
            end,
            RestPs = case (is_list(Params) andalso Params =/= []) of
                true -> al_cdr(Params);
                false -> nil
            end,
            {values, Pn, Pt} = xar_prep_struct_fields_in(RestPs, Env, StblTp, "rust", Kw, nil, nil),
            Pstr = xar_t18b_fmt_typed_params(Pn, Pt, "Val", ": ", ", ", nil),
            SigPs = case (al_len(Pstr) =:= 0) of
                true -> "&self";
                false -> ("&self, " ++ Pstr)
            end,
            Rstr = case al_truthy(HasRet) of
                true -> xar_render_type_in(Ret, "rust", Kw, Env, StblTp);
                false -> "Val"
            end,
            Line = case (Dd =:= nil orelse Dd =:= []) of
                true -> ("    fn " ++ Nm ++ "(" ++ SigPs ++ ") -> " ++ Rstr ++ ";\n");
                false ->
                    Bstr = xar_t18b_rust_dyn_method_body(Tf, Dd, P0, nil, Env, StblTp),
                    ("    fn " ++ Nm ++ "(" ++ SigPs ++ ") -> " ++ Rstr ++ " {\n" ++ Bstr ++ "    }\n")
            end,
            xar_t18b_rust_dyn_trait_methods(al_cdr(Ms), Tf, Env, StblTp, Kw, al_cons(Line, Acc))
    end.

%% Render a Rust `&self` trait default or impl method body, binding the original receiver param `p0` to `self` or `self.clone()`.
% local
% -spec xar_t18b_rust_dyn_method_body(any(), any(), string(), boolean(), any(), any()) -> string().
xar_t18b_rust_dyn_method_body(Tf, Dd, P0, DoClone, Env, Stbl) ->
    St0 = maps:remove("__cur_tpset", maps:remove("__cur_trait_form", Stbl)),
    St1 = case (al_truthy(DoClone) orelse (Tf =:= nil orelse Tf =:= [])) of
        true -> al_put(St0, "__in_trait_impl", true);
        false ->
            {values, _Tr, Tyvar} = xar_trait_hdr(Tf),
            case (Tyvar =:= "") of
                true -> al_put(St0, "__in_trait_impl", true);
                false ->
                    Lookup = fun(Tl) -> xar_trait_form_of(Tl, Stbl) end,
                    al_put(al_put(al_put(St0, "__outer_tparams", [xar_trait_self_bound(Tf, al_car(al_cdr(al_car(al_cdr(Tf)))), Lookup)]), "__outer_tp_names", al_put(#{}, Tyvar, "Self")), "__in_trait_impl", true)
            end
    end,
    Code = xar_render_defun_env(al_cons(def, al_cdr(Dd)), nil, Env, St1, "rust"),
    Open = string_find(Code, " {\n", 0),
    Inner = case (Open < 0) of
        true -> "";
        false -> xar_trim_trailing_blank(al_sub(Code, al_wrap((Open + 3)), al_len(Code)))
    end,
    N = al_len(Inner),
    Inner2 = case ((N >= 2) andalso (al_sub(Inner, al_wrap((N - 2)), N) =:= "}\n")) of
        true -> al_sub(Inner, 0, al_wrap((N - 2)));
        false -> Inner
    end,
    BindLine = ("        let " ++ P0 ++ " = " ++ case al_truthy(DoClone) of
    true -> "self.clone()";
    false -> "self"
end ++ ";\n"),
    (BindLine ++ xar_indent_block(Inner2, "    ")).

%% Render a Rust `impl Trait for Type` block for a dyn-used trait, emitting `&self` methods and associated type bindings.
% -spec xar_t18b_rust_dyn_impl(any(), any(), any()) -> string().
xar_t18b_rust_dyn_impl(F, Env, Stbl) ->
    {values, Traw, Ty} = xar_impl_hdr(F),
    Kw = xar_env_kw(Env),
    Cm = xar_env_curmod(Env),
    Tkey = xar_resolve_trait_key_env(Traw, Env, Stbl),
    Tmod = xar_key_mod(Tkey),
    Tf = xar_trait_form_of(Tkey, Stbl),
    Tname = xar_trait_pascal_in(Traw, Env, Stbl, Kw, "rust"),
    Note = xar_sanitize_comment(("Alien impl (" ++ Tname ++ " " ++ xar_ty_expr_label(Ty) ++ ")"), true),
    Recs = xar_trait_impl_recs(Tkey, Stbl),
    RsEmitFwd = case (not al_truthy(xar_t15_trait_p(Tf))) of
        true ->
            case (Cm =:= Tmod) of true -> xar_impl_is_last_in_mod_p(F, Cm, Tmod, Recs); false -> nil end;
        false -> nil
    end,
    Fwd = case al_truthy(RsEmitFwd) of
        true -> xar_rust_trait_forwarders(Tkey, Env, Stbl);
        false -> ""
    end,
    {values, Tvars, Bounds, StblIp} = xar_impl_tparams(F, Stbl, "rust", Kw),
    Tystr = xar_render_type_in(Ty, "rust", Kw, Env, xar_stbl_rust_dyn(StblIp, "rust")),
    AsLines = bytes_concat(
        xar_map_list(
            xar_t15_assocs(F),
            fun(A) -> ("    type " ++ xar_pascal_ident(al_str(al_car(al_cdr(A))), Kw) ++ " = " ++ xar_render_type_in(al_nth(2, A), "rust", Kw, Env, StblIp) ++ ";\n") end
        )
    ),
    Ds = xar_filter(xar_impl_members(F), fun(D) -> (not al_truthy(xar_impl_member_stub_p(F, D))) end),
    StM = case al_null(xar_impl_cons(F)) of
        true -> Stbl;
        false ->
            al_put(case (Stbl =:= nil orelse Stbl =:= []) of
    true -> #{};
    false -> Stbl
end, "__outer_tparams", xar_impl_cons(F))
    end,
    Items = xar_t18b_rust_dyn_impl_items(Ds, Tf, Env, StM, Kw, nil),
    ("// " ++ Note ++ "\nimpl" ++ xar_br_tgen(Tvars, Bounds, Env, Stbl, Kw, "rust", nil) ++ " " ++ Tname ++ " for " ++ Tystr ++ " {\n" ++ AsLines ++ Items ++ "}\n\n" ++ Fwd).

%% Render each `&self` method item inside a dyn-used Rust `impl` block.
% local
% -spec xar_t18b_rust_dyn_impl_items(any(), any(), any(), any(), any(), any()) -> string().
xar_t18b_rust_dyn_impl_items(Ds, Tf, Env, Stbl, Kw, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            D = al_car(Ds),
            Mraw = xar_impl_member_name(D),
            Nm = xar_sanitize_ident(Mraw, "rust", Kw),
            {values, Params, HasRet, Ret} = xar_def_sig_parts(D),
            P0 = case (is_list(Params) andalso Params =/= []) of
                true ->
                    {values, Ps, _Ht, _T} = xar_split_typed_item(al_car(Params)),
                    xar_sanitize_ident(al_str(Ps), "rust", Kw);
                false -> "_self"
            end,
            RestPs = case (is_list(Params) andalso Params =/= []) of
                true -> al_cdr(Params);
                false -> nil
            end,
            {values, Pn, Pt} = xar_prep_struct_fields_in(RestPs, Env, Stbl, "rust", Kw, nil, nil),
            Pstr = xar_t18b_fmt_typed_params(Pn, Pt, "Val", ": ", ", ", nil),
            SigPs = case (al_len(Pstr) =:= 0) of
                true -> "&self";
                false -> ("&self, " ++ Pstr)
            end,
            Rstr = case al_truthy(HasRet) of
                true -> xar_render_type_in(Ret, "rust", Kw, Env, Stbl);
                false -> "Val"
            end,
            Bstr = xar_t18b_rust_dyn_method_body(Tf, D, P0, true, Env, Stbl),
            xar_t18b_rust_dyn_impl_items(
                al_cdr(Ds),
                Tf,
                Env,
                Stbl,
                Kw,
                al_cons(("    fn " ++ Nm ++ "(" ++ SigPs ++ ") -> " ++ Rstr ++ " {\n" ++ Bstr ++ "    }\n"), Acc)
            )
    end.

%% Emit `#[derive(Clone)]\n` on a Rust struct when it has no `dyn` fields and a dyn trait exists in the program.
% -spec xar_t18b_rust_struct_derive(any(), any(), any()) -> string().
xar_t18b_rust_struct_derive(F, Env, Stbl) ->
    case ((not (Stbl =:= nil orelse Stbl =:= [])) andalso
        al_truthy(xar_t18b_stbl_has_dyn_p(Stbl)) andalso
        (not al_truthy(xar_t18b_has_dyn_p(al_cdr(al_cdr(F)))))) of
        true -> "#[derive(Clone)]\n";
        false -> ""
    end.

%% Return true when `stbl` records at least one dyn-used trait declaration.
% local
% -spec xar_t18b_stbl_has_dyn_p(any()) -> boolean().
xar_t18b_stbl_has_dyn_p(Stbl) ->
    xar_t18b_any_p(
        maps:keys(Stbl),
        fun(K) -> case al_truthy(string_eq_at(K, 0, "__trait_")) of
                true ->
                    case (not al_truthy(string_eq_at(K, 0, "__trait_of_"))) of
                        true ->
                            case (not al_truthy(string_eq_at(K, 0, "__trait_pascal_"))) of
                                true ->
                                    case (not al_truthy(string_eq_at(K, 0, "__trait_methods_"))) of
                                        true ->
                                            xar_t18b_trait_is_dyn_p(maps:get(K, Stbl, nil));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end end
    ).

%% Adjust Rust bound-call arguments when calling a `&self` method on a dyn-used trait bound (`&recv` for arg 0).
% -spec xar_t18b_rust_bound_args(string(), any(), any(), any()) -> any().
xar_t18b_rust_bound_args(RawHd, Vals, Env, Stbl) ->
    case ((is_list(Vals) andalso Vals =/= []) andalso
        al_truthy(xar_t18b_method_is_dyn_p(RawHd, Env, Stbl))) of
        true ->
            A0 = al_car(Vals),
            N = al_len(A0),
            Base = case ((N > 8) andalso (al_sub(A0, al_wrap((N - 8)), N) =:= ".clone()")) of
                true -> al_sub(A0, 0, al_wrap((N - 8)));
                false -> A0
            end,
            al_cons(("&" ++ Base), al_cdr(Vals));
        false -> Vals
    end.

%% Adjust Rust monomorphic forwarder call expression when `tf` is a dyn-used trait (`x.m(args...)`).
% -spec xar_t18b_rust_fwd_call(any(), string(), string(), any()) -> string().
xar_t18b_rust_fwd_call(Tf, Tv, Nm, Pn) ->
    case (al_truthy(xar_t18b_trait_is_dyn_p(Tf)) andalso (is_list(Pn) andalso Pn =/= [])) of
        true -> (al_car(Pn) ++ "." ++ Nm ++ "(" ++ string_join(al_cdr(Pn), ", ") ++ ")");
        false -> (Tv ++ "::" ++ Nm ++ "(" ++ string_join(Pn, ", ") ++ ")")
    end.

%% Resolve the JS/TS impl dictionary expression for `(owner-tkey, concrete-ty)`, or `nil` when none matches.
% local
% -spec xar_t18b_jsts_impl_obj(string(), any(), any(), any(), any(), string()) -> any().
xar_t18b_jsts_impl_obj(OwnerTkey, Cty, Env, Stbl, Kw, Lang) ->
    case (Cty =:= nil orelse Cty =:= []) of
        true -> nil;
        false ->
            Tf = xar_trait_form_of(OwnerTkey, Stbl),
            Recs = xar_trait_impl_recs(OwnerTkey, Stbl),
            Want = xar_ty_expr_label(Cty),
            WantHead = xar_t15_nat_pattern_label(Cty),
            Hit = xar_t18b_find_impl_for_ty(Recs, Want, WantHead),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> nil;
                false ->
                    Imp = xar_impl_rec_form(Hit),
                    IsT15 = xar_t15_trait_p(Tf),
                    Tname = xar_trait_pascal_in(OwnerTkey, Env, Stbl, Kw, Lang),
                    case al_truthy(IsT15) of
                        true ->
                            Wn = xar_t15_pjtr_witness_name(
                                al_str(xar_t15_impl_trait(Imp)),
                                xar_t15_impl_types(Imp),
                                Env,
                                Stbl,
                                Kw,
                                Lang
                            ),
                            Cs = xar_impl_cons(Imp),
                            case ((Lang =:= "ts") andalso (not (Cs =:= nil orelse Cs =:= []))) of
                                true -> (Wn ++ "()");
                                false -> Wn
                            end;
                        false ->
                            {values, _Tr, Ity} = xar_impl_hdr(Imp),
                            Lbl = xar_impl_label_in(OwnerTkey, Tname, Ity, Env, Stbl, Kw, Lang),
                            Cs_1 = xar_impl_cons(Imp),
                            case ((Lang =:= "ts") andalso (not (Cs_1 =:= nil orelse Cs_1 =:= []))) of
                                true ->
                                    Targs = case ((is_list(Cty) andalso Cty =/= []) andalso al_pairp(al_cdr(Cty))) of
                                        true -> xar_map_list(al_cdr(Cty), fun(T0) -> xar_render_type_in(T0, "ts", Kw, Env, Stbl) end);
                                        false -> xar_map_list(Cs_1, fun(_C) -> "any" end)
                                    end,
                                    (Lbl ++ "<" ++ string_join(Targs, ", ") ++ ">()");
                                false -> Lbl
                            end
                    end
            end
    end.

%% Locate the impl record in `recs` matching exact type label `want`, or parameterized head `want-head`.
% local
% -spec xar_t18b_find_impl_for_ty(any(), string(), string()) -> any().
xar_t18b_find_impl_for_ty(Recs, Want, WantHead) ->
    Exact = al_car(xar_filter(
    Recs,
    fun(R) -> {values, _T, Ity} = xar_impl_hdr(xar_impl_rec_form(R)),
        (xar_ty_expr_label(Ity) =:= Want) end
)),
    case (not (Exact =:= nil orelse Exact =:= [])) of
        true -> Exact;
        false ->
            al_car(xar_filter(
    Recs,
    fun(R_1) -> {values, _T_1, Ity_1} = xar_impl_hdr(xar_impl_rec_form(R_1)),
        (xar_t15_nat_pattern_label(Ity_1) =:= WantHead) end
))
    end.

%% Render JS/TS method closure entries `{ m1: (a, b) => Impl.m1(__d, a, b), ... }` for `pack-dyn`.
% local
% -spec xar_t18b_jsts_pack_entries(any(), any(), any(), any(), any(), string(), string(), any()) -> string().
xar_t18b_jsts_pack_entries(Oms, Cty, Env, Stbl, Kw, Lang, Traw, Acc) ->
    case (Oms =:= nil orelse Oms =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            Owner = al_car(al_car(Oms)),
            Mdecl = al_cdr(al_car(Oms)),
            Tf = xar_trait_form_of(Owner, Stbl),
            Obj = xar_t18b_jsts_impl_obj(Owner, Cty, Env, Stbl, Kw, Lang),
            {values, Mraw, Params, _Hr, _Rt} = xar_trait_method_parts(Mdecl),
            Mnm = xar_sanitize_ident(Mraw, Lang, Kw),
            RestPs = case (is_list(Params) andalso Params =/= []) of
                true -> al_cdr(Params);
                false -> nil
            end,
            Pnames = xar_map_list(
                RestPs,
                fun(P) -> {values, Ps, _Ht, _T} = xar_split_typed_item(P),
                    xar_sanitize_ident(al_str(Ps), Lang, Kw) end
            ),
            Pstr = case (Lang =:= "ts") of
                true ->
                    {values, Pn, Pt} = xar_prep_struct_fields_in(RestPs, Env, Stbl, "ts", Kw, nil, nil),
                    xar_t18b_fmt_typed_params(Pn, Pt, "unknown", ": ", ", ", nil);
                false -> string_join(Pnames, ", ")
            end,
            CallArgs = case (Pnames =:= nil orelse Pnames =:= []) of
                true -> "__d";
                false -> ("__d, " ++ string_join(Pnames, ", "))
            end,
            case (not (Obj =:= nil orelse Obj =:= [])) of
                true -> xar_t18b_jsts_pack_entries(
                    al_cdr(Oms),
                    Cty,
                    Env,
                    Stbl,
                    Kw,
                    Lang,
                    Traw,
                    al_cons((Mnm ++ ": (" ++ Pstr ++ ") => " ++ Obj ++ "." ++ Mnm ++ "(" ++ CallArgs ++ ")"), Acc)
                );
                false -> case ((not (Tf =:= nil orelse Tf =:= [])) andalso
                    (not al_truthy(xar_t15_trait_p(Tf))) andalso
                    (not al_null(xar_trait_impl_recs(Owner, Stbl)))) of
                    true -> xar_t18b_jsts_pack_entries(
                        al_cdr(Oms),
                        Cty,
                        Env,
                        Stbl,
                        Kw,
                        Lang,
                        Traw,
                        al_cons((Mnm ++ ": (" ++ Pstr ++ ") => " ++ Mnm ++ "(" ++ CallArgs ++ ")"), Acc)
                    );
                    false -> error(("render: (pack-dyn " ++ Traw ++ ") requires a statically known receiver type in " ++ Lang))
                end
            end
    end.

%% Render `(__xar_t18b_dyn_pack meta expr)` in Python, JavaScript, TypeScript, or Rust.
% -spec xar_t18b_pjtr_dyn_pack(any(), any(), any(), string()) -> string().
xar_t18b_pjtr_dyn_pack(Args, Env, Stbl, Lang) ->
    Meta = al_car(Args),
    Tkey = al_car(Meta),
    Cty = al_car(al_cdr(Meta)),
    Spec = al_nth(2, Meta),
    RetTy = al_nth(3, Meta),
    EStr = xar_render_expr(al_car(al_cdr(Args)), Env, Stbl, Lang),
    Kw = xar_env_kw(Env),
    Tf = xar_trait_form_of(Tkey, Stbl),
    case (Lang =:= "rust") of
        true -> ("(Box::new(" ++ EStr ++ ") as " ++ xar_t18b_render_dyn_type(RetTy, "rust", Kw, Env, Stbl, nil) ++ ")");
        false -> case (Lang =:= "py") of
            true -> case ((not (Tf =:= nil orelse Tf =:= [])) andalso al_truthy(xar_t15_trait_p(Tf))) of
                true ->
                    Hit = case (Cty =:= nil orelse Cty =:= []) of
                        true -> nil;
                        false ->
                            xar_t18b_find_impl_for_ty(
                                xar_trait_impl_recs(Tkey, Stbl),
                                xar_ty_expr_label(Cty),
                                xar_t15_nat_pattern_label(Cty)
                            )
                    end,
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> error(("render: (pack-dyn " ++ format_sexp(Spec) ++ ") requires a statically known receiver type in py"));
                        false ->
                            Wn = xar_t15_pjtr_witness_name(
                                al_str(xar_t15_impl_trait(xar_impl_rec_form(Hit))),
                                xar_t15_impl_types(xar_impl_rec_form(Hit)),
                                Env,
                                Stbl,
                                Kw,
                                "py"
                            ),
                            ("(" ++ Wn ++ ", " ++ EStr ++ ")")
                    end;
                false -> EStr
            end;
            false -> case (Tf =:= nil orelse Tf =:= []) of
                true -> error(("render: (pack-dyn " ++ format_sexp(Spec) ++ ") for undeclared trait is not supported in " ++ Lang));
                false ->
                    Oms = xar_t18b_dyn_all_methods(Tkey, Stbl),
                    Ents = xar_t18b_jsts_pack_entries(Oms, Cty, Env, Stbl, Kw, Lang, format_sexp(Spec), nil),
                    Dty = case ((Lang =:= "ts") andalso (not (Cty =:= nil orelse Cty =:= []))) of
                        true -> (": " ++ xar_render_type_in(Cty, "ts", Kw, Env, Stbl));
                        false -> ""
                    end,
                    Tann = case (Lang =:= "ts") of
                        true -> (": " ++ xar_t18b_render_dyn_type(RetTy, "ts", Kw, Env, Stbl, nil));
                        false -> ""
                    end,
                    ("((__d" ++ Dty ++ ")" ++ Tann ++ " => ({ " ++ Ents ++ " }))(" ++ EStr ++ ")")
            end
        end
    end.

%% Coerce string literals to `String` on Rust `dyn` method call arguments whose trait method param is `str`.
% local
xar_t18b_rust_dyn_call_args(RawArgs, Vals, Params, Stbl, Acc) ->
    case (Vals =:= nil orelse Vals =:= []) of
        true -> lists:reverse(Acc);
        false ->
            V = al_car(Vals),
            R = case (is_list(RawArgs) andalso RawArgs =/= []) of
                true -> al_car(RawArgs);
                false -> nil
            end,
            P = case (is_list(Params) andalso Params =/= []) of
                true -> al_car(Params);
                false -> nil
            end,
            IsStr = case (not (P =:= nil orelse P =:= [])) of
                true ->
                    begin
                        {values, _Ps, Ht, Ty} = xar_split_typed_item(P),
                        case al_truthy(Ht) of
                            true ->
                                case is_atom(Ty) of
                                    true ->
                                        xar_str_eq2(string:lowercase(al_str(Ty)), "str", "string");
                                    false -> nil
                                end;
                            false -> nil
                        end
                    end;
                false -> nil
            end,
            Out = case (al_truthy(IsStr) andalso (is_list(R) orelse (xar_infer_arg_ty(R, Stbl) =:= str))) of
                true ->
                    case al_truthy(xar_str_contains_p(V, ".to_string()")) of
                        true -> V;
                        false -> (xar_wrap_recv(V) ++ ".to_string()")
                    end;
                false -> V
            end,
            xar_t18b_rust_dyn_call_args(
                case (is_list(RawArgs) andalso RawArgs =/= []) of
                    true -> al_cdr(RawArgs);
                    false -> nil
                end,
                al_cdr(Vals),
                case (is_list(Params) andalso Params =/= []) of
                    true -> al_cdr(Params);
                    false -> nil
                end,
                Stbl,
                al_cons(Out, Acc)
            )
    end.

%% Render `(__xar_t18b_dyn_call meta recv args...)` in Python, JavaScript, TypeScript, or Rust.
% -spec xar_t18b_pjtr_dyn_call(any(), any(), any(), string()) -> string().
xar_t18b_pjtr_dyn_call(Args, Env, Stbl, Lang) ->
    Meta = al_car(Args),
    Tkey = al_car(Meta),
    Owner = al_car(al_cdr(Meta)),
    Mraw = al_str(al_nth(2, Meta)),
    RecvAst = al_car(al_cdr(Args)),
    CallAsts = al_cdr(al_cdr(Args)),
    Kw = xar_env_kw(Env),
    Tf = xar_trait_form_of(Tkey, Stbl),
    Otf = xar_trait_form_of(Owner, Stbl),
    Recv = xar_render_expr(RecvAst, Env, Stbl, Lang),
    Vals0 = xar_render_expr_list(CallAsts, Env, Stbl, Lang, nil),
    Mnm = xar_sanitize_ident(Mraw, Lang, Kw),
    case (Lang =:= "py") of
        true -> case ((not (Tf =:= nil orelse Tf =:= [])) andalso al_truthy(xar_t15_trait_p(Tf))) of
            true -> A = case (Vals0 =:= nil orelse Vals0 =:= []) of
                true -> (xar_wrap_recv(Recv) ++ "[1]");
                false -> (xar_wrap_recv(Recv) ++ "[1], " ++ string_join(Vals0, ", "))
            end,
            (xar_wrap_recv(Recv) ++ "[0]." ++ Mnm ++ "(" ++ A ++ ")");
            false -> case (not al_null(xar_trait_impl_recs(Owner, Stbl))) of
                true -> Fn = xar_env_lookup_in_opt(Mraw, Env, Stbl, "py", nil),
                (Fn ++ "(" ++ string_join(al_cons(Recv, Vals0), ", ") ++ ")");
                false -> (xar_wrap_recv(Recv) ++ "." ++ Mnm ++ "(" ++ string_join(Vals0, ", ") ++ ")")
            end
        end;
        false -> case (Lang =:= "rust") of
            true -> Mdecl = case (Otf =:= nil orelse Otf =:= []) of
                true -> nil;
                false ->
                    al_car(xar_filter(
    xar_trait_methods(Otf),
    fun(D) -> (string:lowercase(al_str(al_car(D))) =:= string:lowercase(Mraw)) end
))
            end,
            Ps = case (Mdecl =:= nil orelse Mdecl =:= []) of
                true -> nil;
                false ->
                    {values, _M, P0, _H, _R} = xar_trait_method_parts(Mdecl),
                    case (is_list(P0) andalso P0 =/= []) of
                        true -> al_cdr(P0);
                        false -> nil
                    end
            end,
            Vals = xar_t18b_rust_dyn_call_args(CallAsts, Vals0, Ps, Stbl, nil),
            (xar_wrap_recv(Recv) ++ "." ++ Mnm ++ "(" ++ string_join(Vals, ", ") ++ ")");
            false -> (xar_wrap_recv(Recv) ++ "." ++ Mnm ++ "(" ++ string_join(Vals0, ", ") ++ ")")
        end
    end.

%% Return true when `ty` is a non-generic local struct defined in this Go package (can hold Go receiver methods directly).
% local
% -spec xar_t18b_go_local_struct_p(any(), any(), any()) -> boolean().
xar_t18b_go_local_struct_p(Ty, Env, Stbl) ->
    case ((Stbl =:= nil orelse Stbl =:= []) orelse (not is_atom(Ty))) of
        true -> nil;
        false ->
            Low = string:lowercase(al_str(Ty)),
            Cm = case (Env =:= nil orelse Env =:= []) of
                true -> nil;
                false -> xar_env_curmod(Env)
            end,
            Key = case ((not (Cm =:= nil orelse Cm =:= [])) andalso
                maps:is_key(("__is_struct_" ++ Cm ++ "/" ++ Low), Stbl)) of
                true -> (Cm ++ "/" ++ Low);
                false -> Low
            end,
            (maps:is_key(("__is_struct_" ++ Key), Stbl) andalso
                al_null(maps:get(("__type_tparams_" ++ Key), Stbl, nil)))
    end.

%% Go wrapper struct name for a non-local or T15 impl packed into `dyn` (`sourceDynI64`).
% local
% -spec xar_t18b_go_wrap_name(string(), any(), any(), any(), any()) -> string().
xar_t18b_go_wrap_name(Tname, Ty, Env, Stbl, Kw) ->
    xar_go_sanitize_ident((Tname ++ "-dyn-" ++ xar_go_impl_ty_label(Ty, Env, Stbl)), Kw).

%% Render a Go non-generic `type Source interface { readKey(k string) *string }` for a unary dyn-used trait.
% -spec xar_t18b_go_dyn_trait(any(), any(), any()) -> string().
xar_t18b_go_dyn_trait(F, Env, Stbl) ->
    {values, Traw, _Tyvar} = xar_trait_hdr(F),
    Kw = xar_env_kw(Env),
    Tname = xar_go_trait_name_in(Traw, Env, Stbl, Kw),
    Sups = xar_map_list(
        xar_trait_super_raws(F),
        fun(R) -> ("\t" ++ xar_go_trait_name_in(R, Env, Stbl, Kw) ++ "\n") end
    ),
    Body = xar_t18b_go_dyn_iface_methods(xar_trait_methods(F), Env, Stbl, Kw, nil, nil),
    ("// " ++ xar_sanitize_comment(xar_trait_note(Tname), nil) ++ "\n" ++ xar_t18b_trait_eff_comment(F, "// ") ++ "type " ++ Tname ++ " interface {\n" ++ bytes_concat(Sups) ++ Body ++ "}\n\n").

%% Render a companion `type SeqDyn[Elem any] interface { seqHead() Elem }` after a T15 dyn-used Go trait.
% -spec xar_t18b_go_t15_dyn_iface(any(), any(), any()) -> string().
xar_t18b_go_t15_dyn_iface(F, Env, Stbl) ->
    case (not al_truthy(xar_t18b_trait_is_dyn_p(F))) of
        true -> "";
        false ->
            {values, Traw, _Tyvar} = xar_trait_hdr(F),
            Kw = xar_env_kw(Env),
            Tkey = xar_resolve_trait_key_env(Traw, Env, Stbl),
            Tname = xar_go_trait_name_in(Traw, Env, Stbl, Kw),
            Anames = xar_t15_nat_trait_assoc_names(F),
            Avars = xar_map_list(Anames, fun(A) -> xar_go_pascal_ident(al_str(A), Kw) end),
            Tpset = xar_t18b_assoc_tpset(Anames, Avars, #{}),
            StblTp = xar_stbl_with_tpset(Stbl, Tpset),
            AllMs = xar_map_list(xar_t18b_dyn_all_methods(Tkey, Stbl), cdr),
            Body = xar_t18b_go_dyn_iface_methods(AllMs, Env, StblTp, Kw, Tpset, nil),
            ("type " ++ Tname ++ "Dyn" ++ case (Avars =:= nil orelse Avars =:= []) of
    true -> "";
    false -> ("[" ++ string_join(xar_map_list(Avars, fun(V) -> (V ++ " any") end), ", ") ++ "]")
end ++ " interface {\n" ++ Body ++ "}\n\n")
    end.

%% Emit receiver-less Go interface method signatures for a `dyn` interface.
% local
% -spec xar_t18b_go_dyn_iface_methods(any(), any(), any(), any(), any(), any()) -> string().
xar_t18b_go_dyn_iface_methods(Ms, Env, Stbl, Kw, Tpset, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            {values, Mraw, Params, HasRet, Ret} = xar_trait_method_parts(al_car(Ms)),
            RestPs = case (is_list(Params) andalso Params =/= []) of
                true -> al_cdr(Params);
                false -> nil
            end,
            xar_t18b_go_dyn_iface_methods(
                al_cdr(Ms),
                Env,
                Stbl,
                Kw,
                Tpset,
                al_cons(("\t" ++ xar_go_sanitize_ident(Mraw, Kw) ++ "(" ++ xar_go_sig_params(RestPs, Env, Stbl, Kw, Tpset, nil) ++ ") " ++ case al_truthy(HasRet) of
                    true -> xar_go_render_ret_type_tp(Ret, Kw, Env, Stbl, Tpset);
                    false -> "any"
                end ++ "\n"), Acc)
            )
    end.

%% Render Go receiver methods (on local structs) or a wrapper struct (for builtins/non-local/T15 types) for a dyn impl.
% -spec xar_t18b_go_dyn_impl_extra(any(), any(), any()) -> string().
xar_t18b_go_dyn_impl_extra(F, Env, Stbl) ->
    {values, Traw, Ty} = xar_impl_hdr(F),
    Kw = xar_env_kw(Env),
    Cm = xar_env_curmod(Env),
    Tkey = xar_resolve_trait_key_env(Traw, Env, Stbl),
    Tf = xar_trait_form_of(Tkey, Stbl),
    case ((Tf =:= nil orelse Tf =:= []) orelse
        (not al_truthy(xar_t18b_trait_is_dyn_p(Tf))) orelse
        (not al_null(xar_impl_cons(F)))) of
        true -> "";
        false ->
            Tname = xar_go_trait_name_in(Traw, Env, Stbl, Kw),
            IsT15 = xar_t15_trait_p(Tf),
            Tystr = xar_go_render_type(Ty, Kw, Env, Stbl),
            Direct = case (not al_truthy(IsT15)) of
                true ->
                    xar_t18b_go_local_struct_p(Ty, Env, Stbl);
                false -> nil
            end,
            Base = xar_impl_base_raw_in(Tkey, Cm, Ty),
            case al_truthy(Direct) of
                true -> (xar_t18b_go_direct_methods(xar_impl_members(F), Tystr, Base, Env, Stbl, Kw, nil) ++ "var _ " ++ Tname ++ " = " ++ Tystr ++ "{}\n\n");
                false ->
                    Wn = xar_t18b_go_wrap_name(Tname, Ty, Env, Stbl, Kw),
                    Oms = xar_t18b_dyn_all_methods(Tkey, Stbl),
                    Anames = xar_t15_nat_trait_assoc_names(Tf),
                    Bmap = xar_t18b_assoc_bind_map(
                        xar_map_list(xar_t15_assocs(F), fun(A) -> al_cons(al_car(al_cdr(A)), al_nth(2, A)) end),
                        #{}
                    ),
                    Aargs = xar_t18b_render_assoc_vals(Anames, Bmap, "go", Kw, Env, Stbl, nil),
                    Iface = case (not al_truthy(IsT15)) of
                        true -> Tname;
                        false -> (Tname ++ "Dyn[" ++ string_join(Aargs, ", ") ++ "]")
                    end,
                    MsCode = xar_t18b_go_wrap_methods(Oms, Wn, Ty, Bmap, Env, Stbl, Kw, nil),
                    ("type " ++ Wn ++ " struct{ recv " ++ Tystr ++ " }\n\n" ++ MsCode ++ "var _ " ++ Iface ++ " = " ++ Wn ++ "{}\n\n")
            end
    end.

%% Emit direct Go value-receiver methods on local struct `tystr` forwarding to per-impl functions.
% local
% -spec xar_t18b_go_direct_methods(any(), string(), string(), any(), any(), any(), any()) -> string().
xar_t18b_go_direct_methods(Ds, Tystr, Base, Env, Stbl, Kw, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            D = al_car(Ds),
            Mlow = string:lowercase(xar_impl_member_name(D)),
            Fn = xar_go_mod_fn_name((Base ++ "-" ++ Mlow), Env, Stbl, Kw),
            {values, Params, HasRet, Ret} = xar_def_sig_parts(D),
            RestPs = case (is_list(Params) andalso Params =/= []) of
                true -> al_cdr(Params);
                false -> nil
            end,
            Rargs = xar_go_sig_args(RestPs, Kw, nil),
            AllArgs = case (al_len(Rargs) =:= 0) of
                true -> "x";
                false -> ("x, " ++ Rargs)
            end,
            xar_t18b_go_direct_methods(
                al_cdr(Ds),
                Tystr,
                Base,
                Env,
                Stbl,
                Kw,
                al_cons(("func (x " ++ Tystr ++ ") " ++ xar_go_sanitize_ident(Mlow, Kw) ++ "(" ++ xar_go_sig_params(RestPs, Env, Stbl, Kw, nil, nil) ++ ") " ++ case al_truthy(HasRet) of
                    true -> xar_go_render_ret_type(Ret, Kw, Env, Stbl);
                    false -> "any"
                end ++ " {\n" ++ "\treturn " ++ Fn ++ "(" ++ AllArgs ++ ")\n}\n\n"), Acc)
            )
    end.

%% Emit wrapper methods on Go struct `wn` for all trait + supertrait methods.
% local
% -spec xar_t18b_go_wrap_methods(any(), string(), any(), any(), any(), any(), any(), any()) -> string().
xar_t18b_go_wrap_methods(Oms, Wn, Ty, Bmap, Env, Stbl, Kw, Acc) ->
    case (Oms =:= nil orelse Oms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Owner = al_car(al_car(Oms)),
            Mdecl = al_cdr(al_car(Oms)),
            Otf = xar_trait_form_of(Owner, Stbl),
            IsT15 = xar_t15_trait_p(Otf),
            Cm = xar_env_curmod(Env),
            {values, Mraw, Params, HasRet, Ret0} = xar_trait_method_parts(Mdecl),
            RestPs = case (is_list(Params) andalso Params =/= []) of
                true -> al_cdr(Params);
                false -> nil
            end,
            Rargs = xar_go_sig_args(RestPs, Kw, nil),
            AllArgs = case (al_len(Rargs) =:= 0) of
                true -> "w.recv";
                false -> ("w.recv, " ++ Rargs)
            end,
            Ret = xar_t18b_subst_assocs(Ret0, Bmap),
            Call = case al_truthy(IsT15) of
                true -> (xar_t15_go_witness_name(al_sym(xar_key_base(Owner)), [Ty], Kw, Stbl) ++ "{}." ++ xar_t15_go_method_name(Mraw, Kw) ++ "(" ++ AllArgs ++ ")");
                false ->
                    (xar_go_mod_fn_name(
    (xar_impl_base_raw_in(Owner, Cm, Ty) ++ "-" ++ string:lowercase(Mraw)),
    Env,
    Stbl,
    Kw
) ++ "(" ++ AllArgs ++ ")")
            end,
            xar_t18b_go_wrap_methods(
                al_cdr(Oms),
                Wn,
                Ty,
                Bmap,
                Env,
                Stbl,
                Kw,
                al_cons(("func (w " ++ Wn ++ ") " ++ xar_go_sanitize_ident(Mraw, Kw) ++ "(" ++ xar_go_sig_params(RestPs, Env, Stbl, Kw, nil, nil) ++ ") " ++ case al_truthy(HasRet) of
                    true -> xar_go_render_ret_type(Ret, Kw, Env, Stbl);
                    false -> "any"
                end ++ " {\n" ++ "\treturn " ++ Call ++ "\n}\n\n"), Acc)
            )
    end.

%% Render `(__xar_t18b_dyn_pack meta expr)` in Go as `Source(e)` (or `Source(sourceDynI64{recv: e})`).
% -spec xar_t18b_go_dyn_pack(any(), any(), any()) -> string().
xar_t18b_go_dyn_pack(Args, Env, Stbl) ->
    Meta = al_car(Args),
    Tkey = al_car(Meta),
    Cty = al_car(al_cdr(Meta)),
    Spec = al_nth(2, Meta),
    RetTy = al_nth(3, Meta),
    Kw = xar_env_kw(Env),
    Tf = xar_trait_form_of(Tkey, Stbl),
    EStr = xar_go_render_expr(al_car(al_cdr(Args)), Env, Stbl),
    Iface = xar_t18b_render_dyn_type(RetTy, "go", Kw, Env, Stbl, nil),
    case (Tf =:= nil orelse Tf =:= []) of
        true -> error(("render: (pack-dyn " ++ format_sexp(Spec) ++ ") for undeclared trait is not supported in go"));
        false -> case (Cty =:= nil orelse Cty =:= []) of
            true -> error(("render: (pack-dyn " ++ format_sexp(Spec) ++ ") requires a statically known receiver type in go"));
            false -> case ((not al_truthy(xar_t15_trait_p(Tf))) andalso
                al_truthy(xar_t18b_go_local_struct_p(Cty, Env, Stbl))) of
                true -> (Iface ++ "(" ++ EStr ++ ")");
                false -> Wn = xar_t18b_go_wrap_name(xar_go_trait_name_in(Tkey, Env, Stbl, Kw), Cty, Env, Stbl, Kw),
                (Iface ++ "(" ++ Wn ++ "{recv: " ++ EStr ++ "})")
            end
        end
    end.

%% Render `(__xar_t18b_dyn_call meta recv args...)` in Go as `d.readKey(k)` (direct slice index for `vec-ref`/`at`, narrowing `any` expressions when needed).
% -spec xar_t18b_go_dyn_call(any(), any(), any()) -> string().
xar_t18b_go_dyn_call(Args, Env, Stbl) ->
    Meta = al_car(Args),
    Mraw = al_str(al_nth(2, Meta)),
    Spec = al_nth(3, Meta),
    Kw = xar_env_kw(Env),
    RecvAst = al_car(al_cdr(Args)),
    IsIdx = case (is_list(RecvAst) andalso RecvAst =/= []) of
        true ->
            case is_atom(al_car(RecvAst)) of
                true ->
                    case al_truthy(xar_str_eq2(string:lowercase(al_str(al_car(RecvAst))), "vec-ref", "at")) of
                        true ->
                            (al_pairp(al_cdr(RecvAst)) andalso al_pairp(al_cdr(al_cdr(RecvAst))));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Iface = xar_t18b_render_dyn_type([dyn, Spec], "go", Kw, Env, Stbl, nil),
    Recv = case al_truthy(IsIdx) of
        true -> (xar_go_wrap_recv(xar_go_render_expr(al_car(al_cdr(RecvAst)), Env, Stbl)) ++ "[" ++ xar_go_render_expr(al_nth(2, RecvAst), Env, Stbl) ++ "]");
        false -> case (is_atom(RecvAst) orelse
            ((is_list(RecvAst) andalso RecvAst =/= []) andalso (al_car(RecvAst) =:= '__xar_t18b_dyn_pack'))) of
            true -> xar_go_wrap_recv(xar_go_render_expr(RecvAst, Env, Stbl));
            false -> ("alNarrow[" ++ Iface ++ "](" ++ xar_go_render_expr(RecvAst, Env, Stbl) ++ ")")
        end
    end,
    Vals = xar_go_render_expr_list(al_cdr(al_cdr(Args)), Env, Stbl, nil),
    (Recv ++ "." ++ xar_go_sanitize_ident(Mraw, Kw) ++ "(" ++ string_join(Vals, ", ") ++ ")").

%% Return the Go element type string when every element of a `list`/`vec` literal is a `__xar_t18b_dyn_pack` of the same dyn type.
xar_t18b_go_dyn_list_elem(Args, Env, Stbl) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> nil;
        false ->
            T0 = xar_t18b_pack_ret_ty(al_car(Args)),
            case ((not (T0 =:= nil orelse T0 =:= [])) andalso
                al_truthy(xar_all_p(al_cdr(Args), fun(A) -> (xar_t18b_pack_ret_ty(A) =:= T0) end))) of
                true -> xar_t18b_render_dyn_type(T0, "go", xar_env_kw(Env), Env, Stbl, nil);
                false -> nil
            end
    end.

%% Return true when `f` is a parameterized impl targeting a local generic struct `(StructName t1 ...)`.
% -spec xar_t18b_go_pstruct_impl_p(any(), any(), any()) -> boolean().
xar_t18b_go_pstruct_impl_p(F, Env, Stbl) ->
    Cs = xar_impl_cons(F),
    case ((Cs =:= nil orelse Cs =:= []) orelse (Stbl =:= nil orelse Stbl =:= [])) of
        true -> nil;
        false ->
            {values, _Tr, Ty} = xar_impl_hdr(F),
            case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty)) andalso al_pairp(al_cdr(Ty))) of
                true ->
                    Low = string:lowercase(al_str(al_car(Ty))),
                    Cm = case (Env =:= nil orelse Env =:= []) of
                        true -> nil;
                        false -> xar_env_curmod(Env)
                    end,
                    Key = case ((not (Cm =:= nil orelse Cm =:= [])) andalso
                        maps:is_key(("__is_struct_" ++ Cm ++ "/" ++ Low), Stbl)) of
                        true -> (Cm ++ "/" ++ Low);
                        false -> Low
                    end,
                    (maps:is_key(("__is_struct_" ++ Key), Stbl) andalso
                        (not al_null(maps:get(("__type_tparams_" ++ Key), Stbl, nil))));
                false -> nil
            end
    end.

%% Return true when `ty` mentions any type parameter declared in `cs`.
% local
% -spec xar_t18b_ty_mentions_any_p(any(), any()) -> boolean().
xar_t18b_ty_mentions_any_p(Ty, Cs) ->
    xar_t18b_any_p(
        Cs,
        fun(C) -> xar_t18b_ty_mentions_p(
                Ty,
                string:lowercase(al_str(case (is_list(C) andalso C =/= []) of
                    true -> al_car(C);
                    false -> C
                end)),
                nil
            ) end
    ).

%% Return true when impl method `d` can dispatch via a monomorphic Go interface method on receiver param 0.
% local
% -spec xar_t18b_go_pstruct_method_ok_p(any(), any(), any()) -> boolean().
xar_t18b_go_pstruct_method_ok_p(D, Ty, Cs) ->
    {values, Params, HasRet, Ret} = xar_def_sig_parts(D),
    case (is_list(Params) andalso Params =/= []) of
        true ->
            case al_truthy(begin
                {values, _P0, Ht0, Ty0} = xar_split_typed_item(al_car(Params)),
                case al_truthy(Ht0) of true -> (Ty0 =:= Ty); false -> nil end
            end) of
                true ->
                    ((not al_truthy(xar_t18b_any_p(
                            al_cdr(Params),
                            fun(P) -> {values, _Pn, Ht, Pt} = xar_split_typed_item(P),
                                case al_truthy(Ht) of true -> xar_t18b_ty_mentions_any_p(Pt, Cs); false -> nil end end
                        ))) andalso
                        ((not al_truthy(HasRet)) orelse (not al_truthy(xar_t18b_ty_mentions_any_p(Ret, Cs)))));
                false -> nil
            end;
        false -> nil
    end.

%% Go interface-method name for a parameterized generic struct impl (`alDispStoreStoreGet`).
% local
% -spec xar_t18b_go_pstruct_mname(string(), string(), any()) -> string().
xar_t18b_go_pstruct_mname(Tkey, Mlow, Kw) ->
    xar_go_sanitize_ident(("al-disp-" ++ xar_slash_to_dash(Tkey) ++ "-" ++ Mlow), Kw).

%% Format bare Go parameter types (`int64, string`) for an inline interface assertion signature.
% local
% -spec xar_t18b_go_param_types(any(), any(), any(), any(), any()) -> string().
xar_t18b_go_param_types(Ps, Env, Stbl, Kw, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            {values, _Ps, Ht, Ty} = xar_split_typed_item(al_car(Ps)),
            xar_t18b_go_param_types(
                al_cdr(Ps),
                Env,
                Stbl,
                Kw,
                al_cons(case al_truthy(Ht) of
                    true -> xar_go_render_type(Ty, Kw, Env, Stbl);
                    false -> "any"
                end, Acc)
            )
    end.

%% Go receiver declarations can name positional type variables, not partial or repeated type patterns.
% local
% -spec xar_t18b_go_pstruct_bare_args_p(any(), any(), any()) -> boolean().
xar_t18b_go_pstruct_bare_args_p(Args, Cs, Seen) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false ->
            Arg = al_car(Args),
            Nm = case is_atom(Arg) of
                true -> string:lowercase(al_str(Arg));
                false -> ""
            end,
            case (not (Nm =:= "")) of
                true ->
                    case (not maps:is_key(Nm, Seen)) of
                        true ->
                            case al_truthy(xar_t18b_any_p(
                                Cs,
                                fun(C) -> (Nm =:= string:lowercase(al_str(case (is_list(C) andalso C =/= []) of
                                    true -> al_car(C);
                                    false -> C
                                end))) end
                            )) of
                                true ->
                                    xar_t18b_go_pstruct_bare_args_p(al_cdr(Args), Cs, al_put(Seen, Nm, true));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Emit Go receiver methods on a local generic struct for a parameterized impl so multi-impl forwarders
%% dispatch any instantiation (`Wrap[Adder]`, `Wrap[Fixed]`) safely, or fail closed if Go cannot express the pattern.
% -spec xar_t18b_go_pstruct_methods(any(), string(), string(), any(), any(), any(), any(), any()) -> string().
xar_t18b_go_pstruct_methods(F, Tkey, Base, Tvars, StblIp, Env, Stbl, Kw) ->
    case (not al_truthy(xar_t18b_go_pstruct_impl_p(F, Env, Stbl))) of
        true -> "";
        false ->
            {values, Traw, Ty} = xar_impl_hdr(F),
            Cs = xar_impl_cons(F),
            Ds = xar_impl_members(F),
            Bad = xar_filter(Ds, fun(D) -> (not al_truthy(xar_t18b_go_pstruct_method_ok_p(D, Ty, Cs))) end),
            case ((is_list(Bad) andalso Bad =/= []) orelse
                (not al_truthy(xar_t18b_go_pstruct_bare_args_p(al_cdr(Ty), Cs, #{})))) of
                true -> error(("render: parameterized generic struct impl " ++ Traw ++ " " ++ format_sexp(Ty) ++ " is not supported in go"));
                false ->
                    RecvTy = xar_go_render_type(Ty, Kw, Env, StblIp),
                    Targs = ("[" ++ string_join(Tvars, ", ") ++ "]"),
                    xar_t18b_go_pstruct_methods_loop(Ds, Tkey, Base, RecvTy, Targs, Env, Stbl, Kw, nil)
            end
    end.

%% Emit one Go receiver method per member of a parameterized generic struct impl.
% local
% -spec xar_t18b_go_pstruct_methods_loop(any(), string(), string(), string(), string(), any(), any(), any(), any()) -> string().
xar_t18b_go_pstruct_methods_loop(Ds, Tkey, Base, RecvTy, Targs, Env, Stbl, Kw, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            D = al_car(Ds),
            Mlow = string:lowercase(xar_impl_member_name(D)),
            Dm = xar_t18b_go_pstruct_mname(Tkey, Mlow, Kw),
            Fn = (xar_go_mod_fn_name((Base ++ "-" ++ Mlow), Env, Stbl, Kw) ++ Targs),
            {values, Params, HasRet, Ret} = xar_def_sig_parts(D),
            RestPs = case (is_list(Params) andalso Params =/= []) of
                true -> al_cdr(Params);
                false -> nil
            end,
            Rargs = xar_go_sig_args(RestPs, Kw, nil),
            AllArgs = case (al_len(Rargs) =:= 0) of
                true -> "x";
                false -> ("x, " ++ Rargs)
            end,
            xar_t18b_go_pstruct_methods_loop(
                al_cdr(Ds),
                Tkey,
                Base,
                RecvTy,
                Targs,
                Env,
                Stbl,
                Kw,
                al_cons(("func (x " ++ RecvTy ++ ") " ++ Dm ++ "(" ++ xar_go_sig_params(RestPs, Env, Stbl, Kw, nil, nil) ++ ") " ++ case al_truthy(HasRet) of
                    true -> xar_go_render_ret_type(Ret, Kw, Env, Stbl);
                    false -> "any"
                end ++ " {\n" ++ "\treturn " ++ Fn ++ "(" ++ AllArgs ++ ")\n}\n\n"), Acc)
            )
    end.

%% Emit a Go forwarder clause dispatching a parameterized generic struct impl through its monomorphic interface method,
%% or `nil` when `f` is not a local generic struct impl.
% -spec xar_t18b_go_pstruct_fwd_clause(any(), any(), string(), string(), any(), string(), boolean(), any(), any(), any()) -> any().
xar_t18b_go_pstruct_fwd_clause(F, D, Tkey, Mlow, Fnames, Vn, Last, Ienv, Stbl, Kw) ->
    case (not al_truthy(xar_t18b_go_pstruct_impl_p(F, Ienv, Stbl))) of
        true -> nil;
        false ->
            {values, Traw, Ty} = xar_impl_hdr(F),
            Cs = xar_impl_cons(F),
            case ((not al_truthy(xar_t18b_go_pstruct_method_ok_p(D, Ty, Cs))) orelse
                (Fnames =:= nil orelse Fnames =:= []) orelse
                (not (Vn =:= al_car(Fnames)))) of
                true -> error(("render: parameterized generic struct impl " ++ Traw ++ " " ++ format_sexp(Ty) ++ " is not supported in go"));
                false ->
                    {values, Params, HasRet, Ret} = xar_def_sig_parts(D),
                    Dm = xar_t18b_go_pstruct_mname(Tkey, Mlow, Kw),
                    RestPs = case (is_list(Params) andalso Params =/= []) of
                        true -> al_cdr(Params);
                        false -> nil
                    end,
                    Ptys = xar_t18b_go_param_types(RestPs, Ienv, Stbl, Kw, nil),
                    Rty = case al_truthy(HasRet) of
                        true -> xar_go_render_ret_type(Ret, Kw, Ienv, Stbl);
                        false -> "any"
                    end,
                    Iface = ("interface{ " ++ Dm ++ "(" ++ Ptys ++ ") " ++ Rty ++ " }"),
                    Aargs = xar_go_assert_args(al_cdr(Fnames), RestPs, Ienv, Stbl, Kw, nil),
                    case al_truthy(Last) of
                        true -> ("\treturn " ++ Vn ++ ".(" ++ Iface ++ ")." ++ Dm ++ "(" ++ Aargs ++ ")\n");
                        false -> ("\tif __w, ok := " ++ Vn ++ ".(" ++ Iface ++ "); ok {\n\t\treturn __w." ++ Dm ++ "(" ++ Aargs ++ ")\n\t}\n")
                    end
            end
    end.

%% Return the `(dyn ...)` result type of `e` when `e` is a `__xar_t18b_dyn_pack`, else `nil`.
% local
xar_t18b_pack_ret_ty(E) ->
    case ((is_list(E) andalso E =/= []) andalso
        (al_car(E) =:= '__xar_t18b_dyn_pack') andalso
        al_pairp(al_cdr(E))) of
        true -> al_nth(3, al_car(al_cdr(E)));
        false -> nil
    end.

%% Canonical Erlang atom tag identifying `(tkey, concrete-ty)` inside `{dyn, Tag, Recv}` (e.g. `source_mem`).
% local
% -spec xar_t18b_erl_dyn_tag(string(), any(), any(), any(), any()) -> string().
xar_t18b_erl_dyn_tag(Tkey, Ty, Env, Stbl, Kw) ->
    xar_erl_flat_fn_name((xar_key_base(Tkey) ++ "-" ++ xar_ty_expr_label(Ty)), nil, Kw, Stbl).

%% Canonical Erlang dispatcher function name `al_dyn_<trait>_<method>` for a dyn-used trait method.
% local
% -spec xar_t18b_erl_dyn_fn(string(), string(), any(), any()) -> string().
xar_t18b_erl_dyn_fn(Tkey, Mraw, Kw, Stbl) ->
    xar_erl_flat_fn_name(
        ("al-dyn-" ++ xar_key_base(Tkey) ++ "-" ++ string:lowercase(Mraw)),
        nil,
        Kw,
        Stbl
    ).

%% Emit `al_dyn_<trait>_<method>({dyn, Tag, Recv}, ...)` Erlang dispatchers for a dyn-used trait at its last impl.
% -spec xar_t18b_erl_dyn_dispatchers(string(), any(), any(), any()) -> string().
xar_t18b_erl_dyn_dispatchers(Tkey, Recs, Env, Stbl) ->
    Tf = xar_trait_form_of(Tkey, Stbl),
    case ((Tf =:= nil orelse Tf =:= []) orelse (not al_truthy(xar_t18b_trait_is_dyn_p(Tf)))) of
        true -> "";
        false ->
            Oms = xar_t18b_dyn_all_methods(Tkey, Stbl),
            Kw = xar_erl_env_kw(Env),
            xar_t18b_erl_dyn_disp_loop(Oms, Tkey, Recs, Env, Stbl, Kw, nil)
    end.

%% Emit one `al_dyn_<trait>_<method>` function per method in `oms`.
% local
% -spec xar_t18b_erl_dyn_disp_loop(any(), string(), any(), any(), any(), any(), any()) -> string().
xar_t18b_erl_dyn_disp_loop(Oms, Tkey, Recs, Env, Stbl, Kw, Acc) ->
    case (Oms =:= nil orelse Oms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Owner = al_car(al_car(Oms)),
            Mdecl = al_cdr(al_car(Oms)),
            Otf = xar_trait_form_of(Owner, Stbl),
            IsT15 = xar_t15_trait_p(Otf),
            {values, Mraw, Params, _Hr, _Rt} = xar_trait_method_parts(Mdecl),
            Dname = xar_t18b_erl_dyn_fn(Tkey, Mraw, Kw, Stbl),
            Pvars = xar_erl_param_vars(
                case (is_list(Params) andalso Params =/= []) of
                    true -> al_cdr(Params);
                    false -> nil
                end,
                nil
            ),
            Clauses = xar_t18b_erl_dyn_clauses(
                Dname,
                Tkey,
                Owner,
                string:lowercase(Mraw),
                IsT15,
                Recs,
                Pvars,
                Kw,
                Stbl,
                nil
            ),
            xar_t18b_erl_dyn_disp_loop(al_cdr(Oms), Tkey, Recs, Env, Stbl, Kw, al_cons(Clauses, Acc))
    end.

%% Build the clauses of one `al_dyn_<trait>_<method>` Erlang dispatcher over every impl record in `recs`.
% local
% -spec xar_t18b_erl_dyn_clauses(string(), string(), string(), string(), boolean(), any(), any(), any(), any(), any()) -> string().
xar_t18b_erl_dyn_clauses(Dname, Tkey, Owner, Mlow, IsT15, Recs, Pvars, Kw, Stbl, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Rec = al_car(Recs),
            F = xar_impl_rec_form(Rec),
            Imod = xar_impl_rec_mod(Rec),
            Last = al_null(al_cdr(Recs)),
            {values, _Tr, Ty} = xar_impl_hdr(F),
            Tag = xar_t18b_erl_dyn_tag(Tkey, Ty, nil, Stbl, Kw),
            CallFn = case al_truthy(IsT15) of
                true -> xar_t15_erl_impl_fn_raw(Mlow, xar_t15_impl_types(F), Kw, Stbl);
                false -> xar_erl_flat_fn_name((xar_impl_base_raw_in(Owner, Imod, Ty) ++ "-" ++ Mlow), Imod, Kw, Stbl)
            end,
            AList = case (Pvars =:= nil orelse Pvars =:= []) of
                true -> "Recv";
                false -> ("Recv, " ++ string_join(Pvars, ", "))
            end,
            HArgs = case (Pvars =:= nil orelse Pvars =:= []) of
                true -> ("{dyn, " ++ Tag ++ ", Recv}");
                false -> ("{dyn, " ++ Tag ++ ", Recv}, " ++ string_join(Pvars, ", "))
            end,
            Cl = (Dname ++ "(" ++ HArgs ++ ") ->\n    " ++ CallFn ++ "(" ++ AList ++ ")" ++ case al_truthy(Last) of
    true -> ".\n\n";
    false -> ";\n"
end),
            xar_t18b_erl_dyn_clauses(
                Dname,
                Tkey,
                Owner,
                Mlow,
                IsT15,
                al_cdr(Recs),
                Pvars,
                Kw,
                Stbl,
                al_cons(Cl, Acc)
            )
    end.

%% Render `(__xar_t18b_dyn_pack meta expr)` in Erlang as `{dyn, <tag>, <E>}` per Design Section 10.2.
xar_t18b_erl_dyn_pack(Args, Env, Stbl) ->
    Meta = al_car(Args),
    Tkey = al_car(Meta),
    Cty = al_car(al_cdr(Meta)),
    Spec = al_nth(2, Meta),
    Kw = xar_erl_env_kw(Env),
    Tf = xar_trait_form_of(Tkey, Stbl),
    case ((Tf =:= nil orelse Tf =:= []) orelse (Cty =:= nil orelse Cty =:= [])) of
        true -> error(("render: (pack-dyn " ++ format_sexp(Spec) ++ ") requires a statically known receiver type in erl"));
        false ->
            Hit = xar_t18b_find_impl_for_ty(
                xar_trait_impl_recs(Tkey, Stbl),
                xar_ty_expr_label(Cty),
                xar_t15_nat_pattern_label(Cty)
            ),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> error(("render: (pack-dyn " ++ format_sexp(Spec) ++ ") has no matching impl for " ++ format_sexp(Cty) ++ " in erl"));
                false ->
                    {values, _T, Ity} = xar_impl_hdr(xar_impl_rec_form(Hit)),
                    {values, Es, U1} = xar_erl_expr(al_car(al_cdr(Args)), Env, Stbl, nil, 0),
                    {values, ("{dyn, " ++ xar_t18b_erl_dyn_tag(Tkey, Ity, Env, Stbl, Kw) ++ ", " ++ Es ++ "}"), U1}
            end
    end.

%% Render `(__xar_t18b_dyn_call meta recv args...)` in Erlang as `al_dyn_<trait>_<method>(Recv, Args...)`.
xar_t18b_erl_dyn_call(Args, Env, Stbl) ->
    Meta = al_car(Args),
    Tkey = al_car(Meta),
    Mraw = al_str(al_nth(2, Meta)),
    Kw = xar_erl_env_kw(Env),
    Dname = xar_t18b_erl_dyn_fn(Tkey, Mraw, Kw, Stbl),
    {values, Avals, U1} = xar_erl_expr_list(al_cdr(Args), Env, Stbl, nil),
    {values, (Dname ++ "(" ++ string_join(Avals, ", ") ++ ")"), U1}.

%% Build the C++20 `make_<trait>_dyn` factory function name for trait `traw` in `env`/`stbl`.
% local
% -spec xar_t18b_cpp_make_dyn_name(string(), any(), any(), any()) -> string().
xar_t18b_cpp_make_dyn_name(Traw, Env, Stbl, Kw) ->
    Tkey = xar_resolve_trait_key_env(Traw, Env, Stbl),
    Tmod = xar_key_mod(Tkey),
    Cm = case (Env =:= nil orelse Env =:= []) of
        true -> nil;
        false -> xar_env_curmod(Env)
    end,
    Fn = xar_cpp_sanitize_ident(("make-" ++ xar_key_base(Tkey) ++ "-dyn"), Kw),
    case ((Tmod =:= nil orelse Tmod =:= []) orelse (Tmod =:= Cm)) of
        true -> Fn;
        false -> (xar_cpp_fmt_mod_path(Tmod, Kw) ++ "::" ++ Fn)
    end.

%% Emit C++20 `SourceDyn` base class, `SourceDynModel<T>` wrapper, and `make_source_dyn<T>` factory for a dyn-used trait.
% -spec xar_t18b_cpp_dyn_companion(any(), any(), any()) -> string().
xar_t18b_cpp_dyn_companion(F, Env, Stbl) ->
    case (not al_truthy(xar_t18b_trait_is_dyn_p(F))) of
        true -> "";
        false ->
            {values, Traw, Tyvar} = xar_trait_hdr(F),
            Kw = xar_env_kw(Env),
            Tkey = xar_resolve_trait_key_env(Traw, Env, Stbl),
            Cname = xar_cpp_trait_name_in(Traw, Env, Stbl, Kw),
            Dname = (Cname ++ "Dyn"),
            Mname = (Cname ++ "DynModel"),
            Mk = xar_cpp_sanitize_ident(("make-" ++ xar_key_base(Tkey) ++ "-dyn"), Kw),
            IsT15 = xar_t15_trait_p(F),
            Anames = xar_t15_nat_trait_assoc_names(F),
            Avars = xar_map_list(Anames, fun(A) -> xar_pascal_ident(al_str(A), Kw) end),
            Tpset = xar_t18b_assoc_tpset(Anames, Avars, #{}),
            Abmap = xar_t18b_assoc_bind_map(xar_map_list(Anames, fun(A_1) -> al_cons(A_1, A_1) end), #{}),
            StblTp = xar_stbl_with_tpset(Stbl, Tpset),
            Oms = xar_t18b_dyn_all_methods(Tkey, Stbl),
            TplBase = case (Avars =:= nil orelse Avars =:= []) of
                true -> "";
                false -> ("template <" ++ string_join(xar_map_list(Avars, fun(V) -> ("typename " ++ V) end), ", ") ++ ">\n")
            end,
            BaseTargs = case (Anames =:= nil orelse Anames =:= []) of
                true -> "";
                false ->
                    ("<" ++ string_join(
    xar_map_list(
        Anames,
        fun(A_2) -> ("typename " ++ Cname ++ "<T>::" ++ xar_pascal_ident(al_str(A_2), Kw)) end
    ),
    ", "
) ++ ">")
            end,
            BaseInst = (Dname ++ BaseTargs),
            Vdecls = xar_t18b_cpp_dyn_vdecls(Oms, Abmap, Env, StblTp, Kw, Tpset, nil),
            Overs = xar_t18b_cpp_dyn_overrides(Oms, Cname, Tyvar, IsT15, Anames, Env, StblTp, Kw, Tpset, nil),
            (TplBase ++ "struct " ++ Dname ++ " {\n" ++ "  virtual ~" ++ Dname ++ "() = default;\n" ++ Vdecls ++ "};\n\n" ++ "template <typename T>\n" ++ "struct " ++ Mname ++ " final : " ++ BaseInst ++ " {\n" ++ "  T recv;\n" ++ "  explicit " ++ Mname ++ "(T r) : recv(std::move(r)) {}\n" ++ Overs ++ "};\n\n" ++ "template <typename T>\n" ++ "[[nodiscard]] inline std::shared_ptr<" ++ BaseInst ++ "> " ++ Mk ++ "(T x) {\n" ++ "  return std::make_shared<" ++ Mname ++ "<std::decay_t<T>>>(std::move(x));\n" ++ "}\n\n")
    end.

%% Render pure-virtual method declarations inside C++20 `struct <Trait>Dyn`.
% local
% -spec xar_t18b_cpp_dyn_vdecls(any(), any(), any(), any(), any(), any(), any()) -> string().
xar_t18b_cpp_dyn_vdecls(Oms, Abmap, Env, Stbl, Kw, Tpset, Acc) ->
    case (Oms =:= nil orelse Oms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            {values, Mraw, Params, HasRet, Ret0} = xar_trait_method_parts(al_cdr(al_car(Oms))),
            RestPs = case (is_list(Params) andalso Params =/= []) of
                true -> al_cdr(Params);
                false -> nil
            end,
            Pstr = xar_t18b_cpp_dyn_params(RestPs, Abmap, Env, Stbl, Kw, Tpset, nil),
            Ret = case al_truthy(HasRet) of
                true -> xar_t18b_subst_assocs(Ret0, Abmap);
                false -> nil
            end,
            Rstr = case al_truthy(HasRet) of
                true -> xar_cpp_render_type_tp(Ret, Kw, Env, Stbl, Tpset);
                false -> "AlVal"
            end,
            xar_t18b_cpp_dyn_vdecls(
                al_cdr(Oms),
                Abmap,
                Env,
                Stbl,
                Kw,
                Tpset,
                al_cons(("  virtual " ++ Rstr ++ " " ++ xar_cpp_sanitize_ident(Mraw, Kw) ++ "(" ++ Pstr ++ ") const = 0;\n"), Acc)
            )
    end.

%% Render override method definitions inside C++20 `struct <Trait>DynModel<T>`.
% local
% -spec xar_t18b_cpp_dyn_overrides(any(), string(), string(), boolean(), any(), any(), any(), any(), any(), any()) -> string().
xar_t18b_cpp_dyn_overrides(Oms, Cname, Tyvar, IsT15, Anames, Env, Stbl, Kw, Tpset, Acc) ->
    case (Oms =:= nil orelse Oms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Owner = al_car(al_car(Oms)),
            Mdecl = al_cdr(al_car(Oms)),
            Omod = xar_key_mod(Owner),
            QPfx = case (Omod =:= nil orelse Omod =:= []) of
                true -> "::";
                false -> (xar_cpp_fmt_mod_path(Omod, Kw) ++ "::")
            end,
            {values, Mraw, Params, HasRet, Ret} = xar_trait_method_parts(Mdecl),
            RestPs = case (is_list(Params) andalso Params =/= []) of
                true -> al_cdr(Params);
                false -> nil
            end,
            MTpset = xar_t18b_cpp_model_tpset(
                Anames,
                Cname,
                case (Tyvar =:= "") of
                    true -> #{};
                    false -> al_put(#{}, Tyvar, "T")
                end
            ),
            MStbl = xar_stbl_with_tpset(Stbl, MTpset),
            Pstr = xar_t18b_cpp_dyn_params(RestPs, nil, Env, MStbl, Kw, MTpset, nil),
            Mnm = xar_cpp_sanitize_ident(Mraw, Kw),
            Rstr = case al_truthy(HasRet) of
                true -> xar_cpp_render_type_tp(Ret, Kw, Env, MStbl, MTpset);
                false -> "AlVal"
            end,
            AExprs = xar_map_list(
                RestPs,
                fun(P) -> {values, Ps, _H, _T} = xar_split_typed_item(P),
                    ("std::move(" ++ xar_cpp_sanitize_ident(al_str(Ps), Kw) ++ ")") end
            ),
            CallArgs = case (AExprs =:= nil orelse AExprs =:= []) of
                true -> "recv";
                false -> ("recv, " ++ string_join(AExprs, ", "))
            end,
            Callee = case al_truthy(IsT15) of
                true -> (Cname ++ "<T>::" ++ Mnm);
                false -> (QPfx ++ Mnm)
            end,
            xar_t18b_cpp_dyn_overrides(
                al_cdr(Oms),
                Cname,
                Tyvar,
                IsT15,
                Anames,
                Env,
                Stbl,
                Kw,
                Tpset,
                al_cons(("  " ++ Rstr ++ " " ++ Mnm ++ "(" ++ Pstr ++ ") const override {\n" ++ "    return " ++ Callee ++ "(" ++ CallArgs ++ ");\n  }\n"), Acc)
            )
    end.

%% Build `assoc-low -> typename Trait<T>::Assoc` substitution map for C++20 `DynModel<T>` overrides.
% local
% -spec xar_t18b_cpp_model_tpset(any(), string(), any()) -> any().
xar_t18b_cpp_model_tpset(Anames, Cname, Acc) ->
    case (Anames =:= nil orelse Anames =:= []) of
        true -> Acc;
        false ->
            A = al_car(Anames),
            xar_t18b_cpp_model_tpset(
                al_cdr(Anames),
                Cname,
                al_put(Acc, string:lowercase(al_str(A)), ("typename " ++ Cname ++ "<T>::" ++ xar_pascal_ident(al_str(A), #{})))
            )
    end.

%% Format parameter declarations for a C++20 virtual method signature.
% local
% -spec xar_t18b_cpp_dyn_params(any(), any(), any(), any(), any(), any(), any()) -> string().
xar_t18b_cpp_dyn_params(Ps, Abmap, Env, Stbl, Kw, Tpset, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            {values, Psym, Ht, Ty0} = xar_split_typed_item(al_car(Ps)),
            Ty = case (al_truthy(Ht) andalso (not (Abmap =:= nil orelse Abmap =:= []))) of
                true -> xar_t18b_subst_assocs(Ty0, Abmap);
                false -> Ty0
            end,
            Tstr = case al_truthy(Ht) of
                true -> xar_cpp_render_type_tp(Ty, Kw, Env, Stbl, Tpset);
                false -> "AlVal"
            end,
            xar_t18b_cpp_dyn_params(
                al_cdr(Ps),
                Abmap,
                Env,
                Stbl,
                Kw,
                Tpset,
                al_cons((Tstr ++ " " ++ xar_cpp_sanitize_ident(al_str(Psym), Kw)), Acc)
            )
    end.

%% Render `(__xar_t18b_dyn_pack meta expr)` in C++20 as `make_<trait>_dyn(expr)` per Design Section 10.2.
% -spec xar_t18b_cpp_dyn_pack(any(), any(), any()) -> string().
xar_t18b_cpp_dyn_pack(Args, Env, Stbl) ->
    Meta = al_car(Args),
    Tkey = al_car(Meta),
    Kw = xar_env_kw(Env),
    Mk = xar_t18b_cpp_make_dyn_name(Tkey, Env, Stbl, Kw),
    (Mk ++ "(" ++ xar_cpp_render_expr(al_car(al_cdr(Args)), Env, Stbl) ++ ")").

%% Render `(__xar_t18b_dyn_call meta recv args...)` in C++20 as `d->method(args...)`.
% -spec xar_t18b_cpp_dyn_call(any(), any(), any()) -> string().
xar_t18b_cpp_dyn_call(Args, Env, Stbl) ->
    Meta = al_car(Args),
    Mraw = al_str(al_nth(2, Meta)),
    Kw = xar_env_kw(Env),
    Recv = xar_cpp_wrap_recv(xar_cpp_render_expr(al_car(al_cdr(Args)), Env, Stbl)),
    Vals = xar_cpp_render_expr_list(al_cdr(al_cdr(Args)), Env, Stbl, nil),
    (Recv ++ "->" ++ xar_cpp_sanitize_ident(Mraw, Kw) ++ "(" ++ string_join(Vals, ", ") ++ ")").

%% Return the C++20 element type when every element of a `list`/`vec` literal is a `__xar_t18b_dyn_pack` of the same dyn type.
xar_t18b_cpp_dyn_list_elem(Args, Env, Stbl) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> nil;
        false ->
            T0 = xar_t18b_pack_ret_ty(al_car(Args)),
            case ((not (T0 =:= nil orelse T0 =:= [])) andalso
                al_truthy(xar_all_p(al_cdr(Args), fun(A) -> (xar_t18b_pack_ret_ty(A) =:= T0) end))) of
                true -> xar_t18b_render_dyn_type(T0, "cpp", xar_env_kw(Env), Env, Stbl, nil);
                false -> nil
            end
    end.

%% Render a dyn-used Swift `protocol` with receiver-less methods (and primary associated types when present).
% -spec xar_t18b_sw_dyn_trait(any(), integer(), any(), any()) -> string().
xar_t18b_sw_dyn_trait(F, Lvl, Env, Stbl) ->
    {values, Traw, _Tyvar} = xar_trait_hdr(F),
    Kw = xar_env_kw(Env),
    Pad = xar_sw_indent(Lvl),
    Tname = xar_sw_lookup_pascal(Traw, Env, Stbl, Kw),
    Sups = xar_map_list(xar_trait_super_raws(F), fun(R) -> xar_sw_lookup_pascal(R, Env, Stbl, Kw) end),
    Anames = xar_t15_nat_trait_assoc_names(F),
    Avars = xar_map_list(Anames, fun(A) -> xar_pascal_ident(al_str(A), Kw) end),
    Tpset = xar_t18b_assoc_tpset(Anames, Avars, #{}),
    StblTp = xar_stbl_with_tpset(Stbl, Tpset),
    AtLines = bytes_concat(
        xar_map_list(
            Avars,
            fun(V) -> (xar_sw_indent(al_wrap((Lvl + 1))) ++ "associatedtype " ++ V ++ "\n") end
        )
    ),
    MsCode = xar_t18b_sw_dyn_methods(xar_trait_methods(F), al_wrap((Lvl + 1)), Env, StblTp, Kw, Tpset, nil),
    (xar_t18b_trait_eff_comment(F, (Pad ++ "// ")) ++ Pad ++ "protocol " ++ Tname ++ case (Avars =:= nil orelse Avars =:= []) of
    true -> "";
    false -> ("<" ++ string_join(Avars, ", ") ++ ">")
end ++ case (Sups =:= nil orelse Sups =:= []) of
    true -> "";
    false -> (": " ++ string_join(Sups, ", "))
end ++ " {\n" ++ AtLines ++ MsCode ++ Pad ++ "}\n\n").

%% Render receiver-less Swift protocol method signatures for a dyn-used trait.
% local
% -spec xar_t18b_sw_dyn_methods(any(), integer(), any(), any(), any(), any(), any()) -> string().
xar_t18b_sw_dyn_methods(Ms, Lvl, Env, Stbl, Kw, Tpset, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            {values, Mraw, Params, HasRet, Ret} = xar_trait_method_parts(al_car(Ms)),
            RestPs = case (is_list(Params) andalso Params =/= []) of
                true -> al_cdr(Params);
                false -> nil
            end,
            {values, Pn, Pt, _Hr, _Pr, _Uq, _E2} = xar_sw_bind_params(RestPs, nil, Env, Stbl),
            Rty = case al_truthy(HasRet) of
                true -> xar_sw_render_type_tp(Ret, Kw, Env, Stbl, Tpset);
                false -> "Any"
            end,
            xar_t18b_sw_dyn_methods(
                al_cdr(Ms),
                Lvl,
                Env,
                Stbl,
                Kw,
                Tpset,
                al_cons((xar_sw_indent(Lvl) ++ "func " ++ xar_sw_sanitize_ident(Mraw, Kw) ++ "(" ++ xar_sw_fmt_fn_params(Pn, Pt, nil, nil) ++ ") -> " ++ Rty ++ "\n"), Acc)
            )
    end.

%% Render `(__xar_t18b_dyn_pack meta expr)` in Swift as `(e as any Source)` per Design Section 10.2.
% -spec xar_t18b_sw_dyn_pack(any(), any(), any()) -> string().
xar_t18b_sw_dyn_pack(Args, Env, Stbl) ->
    Meta = al_car(Args),
    RetTy = al_nth(3, Meta),
    EStr = xar_sw_render_expr(al_car(al_cdr(Args)), Env, Stbl),
    Dty = xar_t18b_render_dyn_type(RetTy, "swift", xar_env_kw(Env), Env, Stbl, nil),
    ("(" ++ EStr ++ " as " ++ Dty ++ ")").

%% Render `(__xar_t18b_dyn_call meta recv args...)` in Swift as `d.method(args...)`.
% -spec xar_t18b_sw_dyn_call(any(), any(), any()) -> string().
xar_t18b_sw_dyn_call(Args, Env, Stbl) ->
    Meta = al_car(Args),
    Mraw = al_str(al_nth(2, Meta)),
    Kw = xar_env_kw(Env),
    Recv = xar_sw_render_expr(al_car(al_cdr(Args)), Env, Stbl),
    Vals = xar_sw_render_expr_list(al_cdr(al_cdr(Args)), Env, Stbl, nil),
    (Recv ++ "." ++ xar_sw_sanitize_ident(Mraw, Kw) ++ "(" ++ string_join(Vals, ", ") ++ ")").

%% Render a dyn-used Kotlin `interface` with receiver-less methods (and associated type params when present).
% -spec xar_t18b_kt_dyn_trait(any(), integer(), any(), any()) -> string().
xar_t18b_kt_dyn_trait(F, Lvl, Env, Stbl) ->
    {values, Traw, _Tyvar} = xar_trait_hdr(F),
    Kw = xar_env_kw(Env),
    Pad = xar_kt_indent(Lvl),
    Tname = xar_kt_lookup_pascal(Traw, Env, Stbl, Kw),
    Sups = xar_map_list(xar_trait_super_raws(F), fun(R) -> xar_kt_lookup_pascal(R, Env, Stbl, Kw) end),
    Anames = xar_t15_nat_trait_assoc_names(F),
    Avars = xar_map_list(Anames, fun(A) -> xar_pascal_ident(al_str(A), Kw) end),
    Tpset = xar_t18b_assoc_tpset(Anames, Avars, #{}),
    StblTp = xar_stbl_with_tpset(Stbl, Tpset),
    MsCode = xar_t18b_kt_dyn_methods(xar_trait_methods(F), al_wrap((Lvl + 1)), Env, StblTp, Kw, Tpset, nil),
    (xar_t18b_trait_eff_comment(F, (Pad ++ "// ")) ++ Pad ++ "interface " ++ Tname ++ case (Avars =:= nil orelse Avars =:= []) of
    true -> "";
    false -> ("<" ++ string_join(Avars, ", ") ++ ">")
end ++ case (Sups =:= nil orelse Sups =:= []) of
    true -> "";
    false -> (" : " ++ string_join(Sups, ", "))
end ++ " {\n" ++ MsCode ++ Pad ++ "}\n\n").

%% Render receiver-less Kotlin interface method signatures for a dyn-used trait.
% local
% -spec xar_t18b_kt_dyn_methods(any(), integer(), any(), any(), any(), any(), any()) -> string().
xar_t18b_kt_dyn_methods(Ms, Lvl, Env, Stbl, Kw, Tpset, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            {values, Mraw, Params, HasRet, Ret} = xar_trait_method_parts(al_car(Ms)),
            RestPs = case (is_list(Params) andalso Params =/= []) of
                true -> al_cdr(Params);
                false -> nil
            end,
            {values, Pn, Pt, _Hr, _Pr, _Uq, _E2} = xar_kt_bind_params(RestPs, nil, Env, Stbl),
            Rty = case al_truthy(HasRet) of
                true -> xar_kt_render_type_tp(Ret, Kw, Env, Stbl, Tpset);
                false -> "Any?"
            end,
            xar_t18b_kt_dyn_methods(
                al_cdr(Ms),
                Lvl,
                Env,
                Stbl,
                Kw,
                Tpset,
                al_cons((xar_kt_indent(Lvl) ++ "fun " ++ xar_kt_sanitize_ident(Mraw, Kw) ++ "(" ++ xar_kt_fmt_fn_params(Pn, Pt, nil, nil) ++ "): " ++ Rty ++ "\n"), Acc)
            )
    end.

%% Render `(__xar_t18b_dyn_pack meta expr)` in Kotlin as `(e as Source)` per Design Section 10.2.
% -spec xar_t18b_kt_dyn_pack(any(), any(), any()) -> string().
xar_t18b_kt_dyn_pack(Args, Env, Stbl) ->
    Meta = al_car(Args),
    RetTy = al_nth(3, Meta),
    EStr = xar_kt_render_expr(al_car(al_cdr(Args)), Env, Stbl),
    Dty = xar_t18b_render_dyn_type(RetTy, "kotlin", xar_env_kw(Env), Env, Stbl, nil),
    ("(" ++ EStr ++ " as " ++ Dty ++ ")").

%% Render `(__xar_t18b_dyn_call meta recv args...)` in Kotlin as `d.method(args...)`.
% -spec xar_t18b_kt_dyn_call(any(), any(), any()) -> string().
xar_t18b_kt_dyn_call(Args, Env, Stbl) ->
    Meta = al_car(Args),
    Mraw = al_str(al_nth(2, Meta)),
    Kw = xar_env_kw(Env),
    Recv = xar_kt_render_expr(al_car(al_cdr(Args)), Env, Stbl),
    Vals = xar_kt_render_expr_list(al_cdr(al_cdr(Args)), Env, Stbl, nil),
    (Recv ++ "." ++ xar_kt_sanitize_ident(Mraw, Kw) ++ "(" ++ string_join(Vals, ", ") ++ ")").

%% Render each method of a Kotlin dyn-used T15 witness object/class without `override`.
% local
% -spec xar_t18b_kt_dyn_impl_methods(any(), integer(), any(), any(), any()) -> string().
xar_t18b_kt_dyn_impl_methods(Ds, Lvl, Env, Stbl, Acc) ->
    case (not (is_list(Ds) andalso Ds =/= [])) of
        true -> xar_t15_sk_trim_trail_nl(bytes_concat(lists:reverse(Acc)));
        false ->
            xar_t18b_kt_dyn_impl_methods(
                al_cdr(Ds),
                Lvl,
                Env,
                Stbl,
                al_cons(xar_kt_render_defun_env(al_car(Ds), "pub", Lvl, Env, Stbl), Acc)
            )
    end.

%% Render a T15 `(impl ...)` for a dyn-used trait (such as `Seq` with `(:type Elem)`) as a plain Kotlin witness
%% `object`/`class` so it does not clash with the receiver-less `interface Seq<Elem>` dyn surface.
% -spec xar_t18b_kt_dyn_t15_impl(any(), integer(), any(), any()) -> string().
xar_t18b_kt_dyn_t15_impl(F, Lvl, Env, Stbl) ->
    Kw = xar_env_kw(Env),
    Pad = xar_kt_indent(Lvl),
    TraitSym = xar_t15_impl_trait(F),
    ImplTys = xar_t15_impl_types(F),
    ConsList = xar_impl_cons(F),
    IsParam = (is_list(ConsList) andalso ConsList =/= []),
    Wname = xar_t15_kt_witness_name(TraitSym, ImplTys, true, nil, Env, Stbl),
    RawTps = case al_truthy(IsParam) of
        true -> xar_tparam_strs(xar_map_list(ConsList, 'xar-t15-sk-cons-sym'), nil);
        false -> nil
    end,
    {values, Tvars, ImplTp} = xar_disambig_tparams(RawTps, Kw, true),
    StblIm = xar_stbl_with_tpset(Stbl, ImplTp),
    Tdecl = case (Tvars =:= nil orelse Tvars =:= []) of
        true -> "";
        false -> ("<" ++ string_join(Tvars, ", ") ++ ">")
    end,
    Rcmt = case al_truthy(IsParam) of
        true ->
            xar_t15_sk_requires_cmt(
                ConsList,
                case (ImplTp =:= nil orelse ImplTp =:= []) of
                    true -> #{};
                    false -> ImplTp
                end,
                Pad
            );
        false -> ""
    end,
    KwDecl = case al_truthy(IsParam) of
        true -> "class ";
        false -> "object "
    end,
    (Rcmt ++ Pad ++ KwDecl ++ Wname ++ Tdecl ++ " {\n" ++ xar_t18b_kt_dyn_impl_methods(xar_impl_members(F), al_wrap((Lvl + 1)), Env, StblIm, nil) ++ Pad ++ "}\n\n").

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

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

