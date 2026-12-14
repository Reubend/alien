% [Alien pure view (erlang) | 17 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xao_t18b_eff_token_p/1, xao_t18b_eff_arg_p/1, xao_t18b_eff_tail_p/1, xao_t18b_trait_args_ok_p/3, xao_t18b_trait_params_ok_p/3, xao_t18b_has_effect_p/1, xao_t18b_shadow_trait/2, xao_t18b_preserve_impl_p/2, xao_t18b_dyn_types/1, xao_t18b_litget_pack_d/5, xao_t18b_litget_pack/4, xao_t18b_opt_pack_d/10, xao_t18b_opt_pack/9]).

%% Classify effect arguments without mistaking !vec-style target types for effects.
% -spec xao_t18b_eff_token_p(any()) -> boolean().
xao_t18b_eff_token_p(X) ->
    case (is_atom(X) andalso (string:lowercase(al_str(X)) =:= "!pure")) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xao_valid_cap_sym_p(X) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xao_eparam_sym_p(X)
            end
    end.

%% Recognize a non-empty grouped effect specification without treating a type application as an effect.
% -spec xao_t18b_eff_arg_p(any()) -> boolean().
xao_t18b_eff_arg_p(X) ->
    case xao_t18b_eff_token_p(X) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(X) andalso X =/= []) of
                true ->
                    xao_proper_list_all_p(X, fun xao_t18b_eff_token_p/1);
                false -> nil
            end
    end.

%% Check a trailing effect argument list once type positions have ended.
% -spec xao_t18b_eff_tail_p(any()) -> boolean().
xao_t18b_eff_tail_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case (al_null(al_car(Xs)) orelse al_truthy(xao_t18b_eff_arg_p(al_car(Xs)))) of
                true -> xao_t18b_eff_tail_p(al_cdr(Xs));
                false -> nil
            end
        end
    end.

%% Check the type sequence and optional effect tail of a trait constraint or impl application.
% -spec xao_t18b_trait_args_ok_p(any(), any(), boolean()) -> boolean().
xao_t18b_trait_args_ok_p(Xs, ValidType, HaveType) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> HaveType;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case (al_null(al_car(Xs)) orelse al_truthy(xao_t18b_eff_arg_p(al_car(Xs)))) of
                true -> case al_truthy(HaveType) of true -> xao_t18b_eff_tail_p(Xs); false -> nil end;
                false -> case al_truthy(ValidType(al_car(Xs))) of
                    true -> xao_t18b_trait_args_ok_p(al_cdr(Xs), ValidType, true);
                    false -> nil
                end
            end
        end
    end.

%% Check trait header entries without widening associated-type bounds to accept effect parameters.
% -spec xao_t18b_trait_params_ok_p(any(), xao_str_set(), boolean()) -> boolean().
xao_t18b_trait_params_ok_p(Xs, Seen, HaveType) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> HaveType;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> X = al_car(Xs),
            IsType = xao_t15_tvar_p(X),
            Name = case is_atom(X) of
                true -> string:lowercase(al_str(X));
                false -> ""
            end,
            case (al_truthy(IsType) orelse al_truthy(xao_eparam_sym_p(X))) of
                true ->
                    case (not (Name =:= "!unique")) of
                        true ->
                            case (not maps:is_key(Name, Seen)) of
                                true ->
                                    xao_t18b_trait_params_ok_p(
                                        al_cdr(Xs),
                                        al_put(Seen, Name, true),
                                        case HaveType of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> IsType end
                                    );
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% Record whether any top-level trait header entries represent an effect parameter or binding.
% -spec xao_t18b_has_effect_p(any()) -> boolean().
xao_t18b_has_effect_p(Xs) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true ->
            case al_null(al_car(Xs)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xao_t18b_eff_arg_p(al_car(Xs)) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xao_t18b_has_effect_p(al_cdr(Xs))
                    end
            end;
        false -> nil
    end.

%% Put effect-trait metadata beside operator-shadow information, under a non-user type name.
% local
% -spec xao_t18b_trait_key(any()) -> atom().
xao_t18b_trait_key(Name) ->
    Low = string:lowercase(al_str(Name)),
    Base = xao_t15_name_tail(Low, 0, 0),
    al_sym((al_sub(Low, 0, al_wrap((al_len(Low) - al_len(Base)))) ++ " xao:effect-trait:" ++ Base)).

%% Track local effect traits so impls that omit their pure bindings also pass through untouched.
% -spec xao_t18b_shadow_trait(any(), xao_uniq_shadow_set()) -> xao_uniq_shadow_set().
xao_t18b_shadow_trait(F, Acc) ->
    Hdr = al_car(al_cdr(F)),
    case ((is_list(Hdr) andalso Hdr =/= []) andalso al_truthy(xao_t18b_has_effect_p(al_cdr(Hdr)))) of
        true -> al_put(Acc, xao_t18b_trait_key(al_car(Hdr)), type);
        false -> Acc
    end.

%% Preserve effect-aware impls as source forms without changing the existing optimizer for T15 impl members.
% -spec xao_t18b_preserve_impl_p(any(), xao_shadow_set()) -> boolean().
xao_t18b_preserve_impl_p(F, Shadow) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case (al_car(F) =:= impl) of
                true ->
                    case al_pairp(al_cdr(F)) of
                        true ->
                            begin
                                Parameterized = xao_t15_pimpl_shape_p(F),
                                Hdr = case al_truthy(Parameterized) of
                                    true -> al_nth(2, F);
                                    false -> al_car(al_cdr(F))
                                end,
                                case (is_list(Hdr) andalso Hdr =/= []) of
                                    true ->
                                        case maps:is_key(xao_t18b_trait_key(al_car(Hdr)), Shadow) of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                case xao_t18b_has_effect_p(al_cdr(Hdr)) of
                                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                    _ ->
                                                        case al_truthy(Parameterized) of
                                                            true ->
                                                                case xao_t18b_has_effect_p(xao_t15_hdr_pre(al_car(al_cdr(F)))) of
                                                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                                    _ ->
                                                                        xao_t18b_effect_constraints_p(xao_t15_hdr_where(al_car(al_cdr(F))))
                                                                end;
                                                            false -> nil
                                                        end
                                                end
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

%% Detect effect arguments supplied only in a parameterized impl's constraints.
% local
% -spec xao_t18b_effect_constraints_p(any()) -> boolean().
xao_t18b_effect_constraints_p(Cs) ->
    case (is_list(Cs) andalso Cs =/= []) of
        true ->
            case case al_pairp(al_car(Cs)) of
                true ->
                    case (not (al_car(al_car(Cs)) =:= '=')) of
                        true ->
                            xao_t18b_has_effect_p(al_cdr(al_car(Cs)));
                        false -> nil
                    end;
                false -> nil
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xao_t18b_effect_constraints_p(al_cdr(Cs))
            end;
        false -> nil
    end.

%% Validate a dyn associated binding and return its type payload for ordinary type validation.
% local
% -spec xao_t18b_dyn_assoc_p(any()) -> boolean().
xao_t18b_dyn_assoc_p(X) ->
    case al_truthy(xao_list_len_eq(X, 3)) of
        true ->
            case (al_car(X) =:= '=') of
                true ->
                    case al_truthy(xao_list_len_eq(al_car(al_cdr(X)), 1)) of
                        true ->
                            xao_t15_chead_p(al_car(al_car(al_cdr(X))));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Collect associated types from a dyn spec, rejecting misplaced effects and malformed bindings.
% local
% -spec xao_t18b_dyn_payload(any(), boolean(), list(any())) -> any().
xao_t18b_dyn_payload(Xs, AssocSeen, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> bad;
            false -> case al_truthy(xao_t18b_dyn_assoc_p(al_car(Xs))) of
                true -> xao_t18b_dyn_payload(al_cdr(Xs), true, al_cons(al_nth(2, al_car(Xs)), Acc));
                false -> case ((not al_truthy(AssocSeen)) andalso
                    (al_null(al_car(Xs)) orelse al_truthy(xao_t18b_eff_arg_p(al_car(Xs))))) of
                    true -> xao_t18b_dyn_payload(al_cdr(Xs), nil, Acc);
                    false -> bad
                end
            end
        end
    end.

%% Validate a dyn type while keeping trait names and erased effects out of ordinary type argument traversal.
xao_t18b_dyn_types(Args) ->
    case (not al_truthy(xao_list_len_eq(Args, 1))) of
        true -> bad;
        false ->
            Spec = al_car(Args),
            case al_truthy(xao_t15_chead_p(Spec)) of
                true -> nil;
                false -> case ((is_list(Spec) andalso Spec =/= []) andalso al_truthy(xao_t15_chead_p(al_car(Spec)))) of
                    true -> xao_t18b_dyn_payload(al_cdr(Spec), nil, nil);
                    false -> bad
                end
            end
    end.

%% Depth-bounded literal-get rewrite on the value operand of pack-dyn without traversing the static trait spec.
% -spec xao_t18b_litget_pack_d(any(), any(), any(), any(), integer()) -> any().
xao_t18b_litget_pack_d(E, Shadow, IntVars, ImpureFns, Depth) ->
    case al_truthy(xao_list_len_eq(E, 3)) of
        true ->
            Out = xao_t15_lg_expr_d(al_nth(2, E), Shadow, IntVars, ImpureFns, Depth),
            case (al_cdr(Out) =:= 0) of
                true -> al_cons(E, 0);
                false -> al_cons(['pack-dyn', al_car(al_cdr(E)), al_car(Out)], al_cdr(Out))
            end;
        false -> al_cons(E, 0)
    end.

%% Rewrite literal map accesses in the receiver without traversing the static trait specification.
xao_t18b_litget_pack(E, Shadow, IntVars, ImpureFns) ->
    xao_t18b_litget_pack_d(E, Shadow, IntVars, ImpureFns, 0).

%% Depth-bounded rewrite of only the value operand of pack-dyn: its trait spec is data, not an e-graph law node.
% -spec xao_t18b_opt_pack_d(any(), any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xao_t18b_opt_pack_d(Expr, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Depth) ->
    case al_truthy(xao_list_len_eq(Expr, 3)) of
        true ->
            {values, Value, _Steps, Ok, Changed, _Cert} = xao_optimize_expr_rec_d(
                al_nth(2, Expr),
                Laws,
                MaxIters,
                NodeCap,
                ImpureFns,
                Shadow,
                IntVars,
                HasSetq,
                Epset,
                Depth
            ),
            {values, case al_truthy(Changed) of
    true -> ['pack-dyn', al_car(al_cdr(Expr)), Value];
    false -> Expr
end, nil, Ok, Changed, nil};
        false -> {values, Expr, nil, true, nil, nil}
    end.

%% Rewrite only the value operand of pack-dyn: its trait spec is data, and the pack is not an e-graph law node.
xao_t18b_opt_pack(Expr, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset) ->
    xao_t18b_opt_pack_d(Expr, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, 0).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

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

