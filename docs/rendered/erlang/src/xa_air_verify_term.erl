% [Alien pure view (erlang) | 4 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_v_check_ret_types/9, xa_air_v_trap_kind_norm/1, xa_air_v_check_trap_term/6, xa_air_v_check_switch_arms/6]).

%% Verifies ret operand count and types against the function's return signature (honoring var-results).
xa_air_v_check_ret_types(Targs, Rets, VarResults, Idx, FnName, BlkName, Src, Valtbl, Errs) ->
    case ((Targs =:= nil orelse Targs =:= []) andalso
        (al_truthy(VarResults) orelse (Rets =:= nil orelse Rets =:= []))) of
        true -> Errs;
        false -> case ((Targs =:= nil orelse Targs =:= []) orelse (Rets =:= nil orelse Rets =:= [])) of
            true -> xa_air_v_push_err(
                Errs,
                FnName,
                BlkName,
                Src,
                "Return operand count does not match function signature"
            );
            false -> Aty = xa_air_v_op_type(al_car(Targs), Valtbl),
            Rty = al_car(Rets),
            E1 = case ((Aty =:= nil orelse Aty =:= []) orelse
                (Rty =:= nil orelse Rty =:= []) orelse
                (not al_truthy(xa_air_type_valid_p(Rty))) orelse
                al_truthy(xa_air_type_eq_p(Aty, Rty))) of
                true ->
                    case ((Aty =:= nil orelse Aty =:= []) andalso (not (xa_air_v_op_tag(al_car(Targs)) =:= var))) of
                        true ->
                            xa_air_v_push_err(
                                Errs,
                                FnName,
                                BlkName,
                                Src,
                                xa_cat4("Invalid ret operand #", al_str(Idx), " for expected type ", format_sexp(Rty))
                            );
                        false -> Errs
                    end;
                false ->
                    xa_air_v_push_err(
                        Errs,
                        FnName,
                        BlkName,
                        Src,
                        xa_cat4(
                            "Return type mismatch at #",
                            al_str(Idx),
                            ": expected ",
                            xa_cat3(format_sexp(Rty), ", got ", format_sexp(Aty))
                        )
                    )
            end,
            xa_air_v_check_ret_types(
                al_cdr(Targs),
                al_cdr(Rets),
                VarResults,
                al_wrap((Idx + 1)),
                FnName,
                BlkName,
                Src,
                Valtbl,
                E1
            )
        end
    end.

%% Normalize a trap terminator kind operand exactly as every accepted spelling reads (`imm-kind`, `imm-sym`,
%% `imm-str`, or a bare string/symbol), returning the kind string or nil.
xa_air_v_trap_kind_norm(A0) ->
    Tag = xa_air_v_op_tag(A0),
    case ((Tag =:= 'imm-kind') orelse (Tag =:= 'imm-sym') orelse (Tag =:= 'imm-str')) of
        true -> al_str(xa_air_v_op_arg1(A0));
        false -> case (is_list(A0) orelse is_atom(A0)) of
            true -> al_str(A0);
            false -> nil
        end
    end.

%% Verifies that a trap terminator supplies a recognized AIR runtime trap kind. The internal leaf-clone bailout kind
%% `"leaf_bail"` (normalized over every accepted spelling) is accepted ONLY when `allow-leaf-bail-p` is `t` (the
%% unprivileged leaf-clone entry `xa-air-v-verify-fn-opts2`), and then only with zero extra operands.
xa_air_v_check_trap_term(Targs, FnName, BlkName, Src, AllowLeafBailP, Errs) ->
    case (Targs =:= nil orelse Targs =:= []) of
        true -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "trap terminator missing kind operand");
        false ->
            A0 = al_car(Targs),
            K = xa_air_v_trap_kind_norm(A0),
            case ((K =:= "leaf_bail") andalso (not al_truthy(AllowLeafBailP))) of
                true -> xa_air_v_push_err(
                    Errs,
                    FnName,
                    BlkName,
                    Src,
                    "Trap kind leaf_bail is reserved for verified leaf clones"
                );
                false -> case (K =:= "leaf_bail") of
                    true -> case al_null(al_cdr(Targs)) of
                        true -> Errs;
                        false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "Trap kind leaf_bail takes no extra operands")
                    end;
                    false -> case ((K =:= nil orelse K =:= []) orelse al_null(xa_air_trap_valid_p(K))) of
                        true -> xa_air_v_push_err(Errs, FnName, BlkName, Src, ("Invalid trap kind " ++ format_sexp(A0)));
                        false -> Errs
                    end
                end
            end
    end.

%% Verifies that a switch terminator has unique arm keys and ends with a default blk-ref.
xa_air_v_check_switch_arms(Rest, SeenKeys, FnName, BlkName, Src, Errs) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "switch missing default blk-ref");
        false -> case al_null(al_cdr(Rest)) of
            true -> case (xa_air_v_op_tag(al_car(Rest)) =:= 'blk-ref') of
                true -> Errs;
                false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "switch final arg must be default blk-ref")
            end;
            false -> A = al_car(Rest),
            case (not (xa_air_v_op_tag(A) =:= 'sw-arm')) of
                true -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "switch arm must be sw-arm");
                false ->
                    K = xa_air_v_op_arg1(A),
                    case al_truthy(xa_sb_has_p(K, SeenKeys)) of
                        true ->
                            xa_air_v_check_switch_arms(
                                al_cdr(Rest),
                                SeenKeys,
                                FnName,
                                BlkName,
                                Src,
                                xa_air_v_push_err(Errs, FnName, BlkName, Src, ("Duplicate switch arm key " ++ format_sexp(K)))
                            );
                        false -> xa_air_v_check_switch_arms(al_cdr(Rest), xa_sb_put(K, true, SeenKeys), FnName, BlkName, Src, Errs)
                    end
            end
        end
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_str(X) when is_integer(X) -> integer_to_list(X);
al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);
al_str(X) when is_atom(X) -> atom_to_list(X);
al_str(X) when is_list(X) -> X;
al_str(X) -> lists:flatten(io_lib:format("~p", [X])).

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

