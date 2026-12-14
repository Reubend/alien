% [Alien pure view (erlang) | 204 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xan_t18b_eff_arg_p/1, xan_t18b_eff_norm/3, xan_t18b_eff_fmt/1, xan_t18b_eff_subset_p/2, xan_t18b_eff_union/2, xan_t18b_eff_compat_p/3, xan_t18b_present_p/1, xan_t18b_dyn_trait_of/1, xan_t18b_find_inst/3, xan_t18b_impl_name/3, xan_t18b_gen_inst_name/2, xan_t18b_desugar/1]).

%% True when symbol `x` is a concrete builtin capability token (`!io`, `!fs`, ..., `!ffi`).
% local
% -spec xan_t18b_cap_tok_p(any()) -> boolean().
xan_t18b_cap_tok_p(X) ->
    case is_atom(X) of
        true ->
            case (not (X =:= nil orelse X =:= [])) of
                true ->
                    begin
                        S = al_str(X),
                        case (al_len(S) > 1) of
                            true ->
                                case (al_at(S, 0) =:= 33) of
                                    true ->
                                        xan_cap_name_valid_p(string:lowercase(al_sub(S, 1, al_len(S))));
                                    false -> nil
                                end;
                            false -> nil
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when symbol `x` is the explicit empty effect token `!pure`.
% local
% -spec xan_t18b_pure_tok_p(any()) -> boolean().
xan_t18b_pure_tok_p(X) ->
    (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        (string:lowercase(al_str(X)) =:= "!pure")).

%% True when `x` is a syntactically valid effect argument: `()`, `!pure`, `!cap`, `!e`, or a list of effect args.
% -spec xan_t18b_eff_arg_p(any()) -> boolean().
xan_t18b_eff_arg_p(X) ->
    case (X =:= nil orelse X =:= []) of
        true -> true;
        false -> case is_atom(X) of
            true -> case xan_t18b_pure_tok_p(X) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xan_t18b_cap_tok_p(X) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xan_eff_var_p(X)
                    end
            end;
            false -> case ((is_list(X) andalso X =/= []) andalso al_truthy(xan_proper_list_p(X))) of
                true -> xan_t18b_eff_arg_list_p(X);
                false -> nil
            end
        end
    end.

%% True when every element of list `xs` is an effect argument.
% local
% -spec xan_t18b_eff_arg_list_p(any()) -> boolean().
xan_t18b_eff_arg_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(xan_t18b_eff_arg_p(al_car(Xs))) of
            true -> xan_t18b_eff_arg_list_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Insert string `s` into sorted deduplicated list `xs` in ascending lexicographic order.
% local
% -spec xan_t18b_ins_str(string(), any()) -> any().
xan_t18b_ins_str(S, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [S];
        false -> case (S =:= al_car(Xs)) of
            true -> Xs;
            false -> case al_truthy(xan_t15_str_lt(S, al_car(Xs), 0)) of
                true -> al_cons(S, Xs);
                false -> al_cons(al_car(Xs), xan_t18b_ins_str(S, al_cdr(Xs)))
            end
        end
    end.

%% Sort and deduplicate a list of lowercase effect strings.
% local
xan_t18b_sort_strs(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xan_t18b_sort_strs(al_cdr(Xs), xan_t18b_ins_str(al_car(Xs), Acc))
    end.

%% Flatten an effect spec under substitution map `em` (`"!e" -> list-of-strs`), allowing symbolic vars in `eps`.
% local
xan_t18b_eff_flat(E, Em, Eps, Acc) ->
    case (E =:= nil orelse E =:= []) of
        true -> al_cons(true, Acc);
        false -> case is_atom(E) of
            true -> Low = string:lowercase(al_str(E)),
            case (Low =:= "!pure") of
                true -> al_cons(true, Acc);
                false -> case al_truthy(xan_t18b_cap_tok_p(E)) of
                    true -> [true | al_cons(Low, Acc)];
                    false -> case (al_truthy(xan_eff_var_p(E)) andalso maps:is_key(Low, Em)) of
                        true -> al_cons(true, xan_append_fast(maps:get(Low, Em, nil), Acc));
                        false -> case (al_truthy(xan_eff_var_p(E)) andalso (not al_null(member(Low, Eps)))) of
                            true -> [true | al_cons(Low, Acc)];
                            false -> case al_truthy(xan_eff_var_p(E)) of
                                true -> al_cons(nil, Low);
                                false -> al_cons(nil, Low)
                            end
                        end
                    end
                end
            end;
            false -> case ((is_list(E) andalso E =/= []) andalso al_truthy(xan_proper_list_p(E))) of
                true -> xan_t18b_eff_flat_list(E, Em, Eps, Acc);
                false -> al_cons(nil, format_sexp(E))
            end
        end
    end.

%% Flatten every element of a list effect spec.
% local
xan_t18b_eff_flat_list(Xs, Em, Eps, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, Acc);
        false ->
            R = xan_t18b_eff_flat(al_car(Xs), Em, Eps, Acc),
            case al_null(al_car(R)) of
                true -> R;
                false -> xan_t18b_eff_flat_list(al_cdr(Xs), Em, Eps, al_cdr(R))
            end
    end.

%% Normalize an effect spec to a sorted deduplicated list of lowercase effect strings (`nil` means `!pure`).
xan_t18b_eff_norm(E, Em, Eps) ->
    R = xan_t18b_eff_flat(E, Em, Eps, nil),
    case al_null(al_car(R)) of
        true -> R;
        false -> al_cons(true, xan_t18b_sort_strs(al_cdr(R), nil))
    end.

%% Format a normalized effect list (`nil` -> `"!pure"`, single -> `"!fs"`, multiple -> `"(!fs !io)"`).
% -spec xan_t18b_eff_fmt(any()) -> string().
xan_t18b_eff_fmt(Eff) ->
    case (Eff =:= nil orelse Eff =:= []) of
        true -> "!pure";
        false -> case al_null(al_cdr(Eff)) of
            true -> al_car(Eff);
            false -> ("(" ++ xan_t18b_join_sp(Eff, "") ++ ")")
        end
    end.

%% Join a list of strings with single spaces.
% local
% -spec xan_t18b_join_sp(any(), string()) -> string().
xan_t18b_join_sp(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case (al_len(Acc) =:= 0) of
            true -> xan_t18b_join_sp(al_cdr(Xs), al_car(Xs));
            false -> xan_t18b_join_sp(al_cdr(Xs), (Acc ++ " " ++ al_car(Xs)))
        end
    end.

%% Convert a normalized effect list back into an AST capability clause (nil for pure, symbol, or list).
% local
xan_t18b_eff_to_ast(Eff) ->
    case (Eff =:= nil orelse Eff =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Eff)) of
            true -> al_sym(al_car(Eff));
            false -> xan_t18b_syms(Eff)
        end
    end.

%% Convert a list of strings into symbols.
% local
xan_t18b_syms(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> al_cons(al_sym(al_car(Xs)), xan_t18b_syms(al_cdr(Xs)))
    end.

%% True when single capability string `c` is covered by normalized effect list `b` (`!fs` subsumes `!fs-ro`/`!fs-rw`).
% local
% -spec xan_t18b_cap_in_p(string(), any()) -> boolean().
xan_t18b_cap_in_p(C, B) ->
    ((not al_null(member(C, B))) orelse
        (((C =:= "!fs-ro") orelse (C =:= "!fs-rw")) andalso (not al_null(member("!fs", B))))).

%% True when normalized effect list `a` is a subset of normalized effect list `b`.
% -spec xan_t18b_eff_subset_p(any(), any()) -> boolean().
xan_t18b_eff_subset_p(A, B) ->
    case (A =:= nil orelse A =:= []) of
        true -> true;
        false -> case al_truthy(xan_t18b_cap_in_p(al_car(A), B)) of
            true -> xan_t18b_eff_subset_p(al_cdr(A), B);
            false -> nil
        end
    end.

%% Union two normalized effect lists into a sorted deduplicated list.
xan_t18b_eff_union(A, B) ->
    xan_t18b_sort_strs(xan_append_fast(A, B), nil).

%% Check variance-directed effect satisfaction: covariant (`actual <= req`), contravariant (`req <= actual`), invariant (`=`).
% -spec xan_t18b_eff_compat_p(any(), any(), any()) -> boolean().
xan_t18b_eff_compat_p(Var, Actual, Req) ->
    case (Var =:= co) of
        true -> xan_t18b_eff_subset_p(Actual, Req);
        false -> case (Var =:= contra) of
            true -> xan_t18b_eff_subset_p(Req, Actual);
            false -> (Actual =:= Req)
        end
    end.

%% Human-readable variance name for Section 3.2 rule 12 diagnostics.
% local
% -spec xan_t18b_var_name(any()) -> string().
xan_t18b_var_name(V) ->
    case (V =:= co) of
        true -> "covariant";
        false -> case (V =:= contra) of
            true -> "contravariant";
            false -> "invariant"
        end
    end.

%% First effect variable occurring anywhere inside an effect arg `e`, or nil if concrete.
% local
xan_t18b_first_evar(E) ->
    case (E =:= nil orelse E =:= []) of
        true -> nil;
        false -> case al_truthy(xan_eff_var_p(E)) of
            true -> string:lowercase(al_str(E));
            false -> case (is_list(E) andalso E =/= []) of
                true -> H = xan_t18b_first_evar(al_car(E)),
                case (H =:= nil orelse H =:= []) of
                    true -> xan_t18b_first_evar(al_cdr(E));
                    false -> H
                end;
                false -> nil
            end
        end
    end.

%% True when symbol `x` spells `name` case-insensitively.
% local
% -spec xan_t18b_is(any(), string()) -> boolean().
xan_t18b_is(X, Name) ->
    (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        (string:lowercase(al_str(X)) =:= Name)).

%% True when any symbol in `xs` starts with `!` or is a `(!e ...)` list.
% local
% -spec xan_t18b_hdr_has_bang_p(any()) -> boolean().
xan_t18b_hdr_has_bang_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xan_sym_bang_p(al_car(Xs))) of
            true -> true;
            false -> case (al_pairp(al_car(Xs)) andalso al_truthy(xan_sym_bang_p(al_car(al_car(Xs))))) of
                true -> true;
                false -> xan_t18b_hdr_has_bang_p(al_cdr(Xs))
            end
        end
    end.

%% True when any list headed by `dyn` or `pack-dyn` occurs outside quoted data.
% local
% -spec xan_t18b_has_dyn_p(any()) -> boolean().
xan_t18b_has_dyn_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (not al_pairp(al_car(Stk))) of
            true -> xan_t18b_has_dyn_p(al_cdr(Stk));
            false -> case (al_car(al_car(Stk)) =:= quote) of
                true -> xan_t18b_has_dyn_p(al_cdr(Stk));
                false -> case (al_truthy(xan_t18b_is(al_car(al_car(Stk)), "dyn")) orelse
                    al_truthy(xan_t18b_is(al_car(al_car(Stk)), "pack-dyn"))) of
                    true -> true;
                    false -> xan_t18b_has_dyn_p([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))])
                end
            end
        end
    end.

%% True when any trait method (in any trait) carries an effect variable `!e` in its signature.
% local
% -spec xan_t18b_trait_has_evar_p(any()) -> boolean().
xan_t18b_trait_has_evar_p(Ms) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> nil;
        false -> case (not al_pairp(al_car(Ms))) of
            true -> xan_t18b_trait_has_evar_p(al_cdr(Ms));
            false -> case (not al_null(xan_t18b_first_evar_unquoted([al_car(Ms)]))) of
                true -> true;
                false -> xan_t18b_trait_has_evar_p(al_cdr(Ms))
            end
        end
    end.

%% First effect variable occurring anywhere in a form worklist outside `quote`.
% local
xan_t18b_first_evar_unquoted(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_truthy(xan_eff_var_p(al_car(Stk))) of
            true -> string:lowercase(al_str(al_car(Stk)));
            false -> case (not al_pairp(al_car(Stk))) of
                true -> xan_t18b_first_evar_unquoted(al_cdr(Stk));
                false -> case (al_car(al_car(Stk)) =:= quote) of
                    true -> xan_t18b_first_evar_unquoted(al_cdr(Stk));
                    false -> xan_t18b_first_evar_unquoted([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))])
                end
            end
        end
    end.

%% Fast presence check: true when a program uses Wave-T18B effect traits, `dyn`/`pack-dyn`, or pimpl `:where`.
% -spec xan_t18b_present_p(any()) -> boolean().
xan_t18b_present_p(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false -> case al_truthy(xan_t18b_has_dyn_p([al_car(Forms)])) of
            true -> true;
            false -> case (al_pairp(al_car(Forms)) andalso
                (al_car(al_car(Forms)) =:= trait) andalso
                al_pairp(al_cdr(al_car(Forms))) andalso
                al_pairp(al_car(al_cdr(al_car(Forms)))) andalso
                (al_truthy(xan_t18b_hdr_has_bang_p(al_cdr(al_car(al_cdr(al_car(Forms)))))) orelse
                    al_truthy(xan_t18b_trait_has_evar_p(al_cdr(al_cdr(al_car(Forms))))))) of
                true -> true;
                false -> case (al_truthy(xan_t15_pimpl_p(al_car(Forms))) andalso
                    al_pairp(al_car(al_cdr(al_car(Forms)))) andalso
                    (not al_null(member(':where', al_car(al_cdr(al_car(Forms))))))) of
                    true -> true;
                    false -> xan_t18b_present_p(al_cdr(Forms))
                end
            end
        end
    end.

%% First symbol in `stk` containing substring `needle`, or nil.
% local
% -spec xan_t18b_find_sym(any(), string()) -> any().
xan_t18b_find_sym(Stk, Needle) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (is_atom(al_car(Stk)) andalso
            (not al_null(al_car(Stk))) andalso
            (string_find(string:lowercase(al_str(al_car(Stk))), Needle, 0) >= 0)) of
            true -> al_car(Stk);
            false -> case al_pairp(al_car(Stk)) of
                true -> xan_t18b_find_sym([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Needle);
                false -> xan_t18b_find_sym(al_cdr(Stk), Needle)
            end
        end
    end.

%% Extract the lowercased trait name from a `(dyn spec)` or `(pack-dyn spec expr)` specification.
% -spec xan_t18b_dyn_trait_of(any()) -> string().
xan_t18b_dyn_trait_of(Spec) ->
    case (is_atom(Spec) andalso (not (Spec =:= nil orelse Spec =:= []))) of
        true -> string:lowercase(al_str(Spec));
        false -> case ((is_list(Spec) andalso Spec =/= []) andalso
            is_atom(al_car(Spec)) andalso
            (not al_null(al_car(Spec)))) of
            true -> string:lowercase(al_str(al_car(Spec)));
            false -> "unknown"
        end
    end.

%% Scan a type expression for `(dyn spec)` or a type name recorded in `dyn-types`, returning the trait name or nil.
% local
xan_t18b_dyn_in_type(Ty, DynTypes) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> nil;
        false -> case is_atom(Ty) of
            true -> al_map_get_or(DynTypes, string:lowercase(al_str(Ty)), nil);
            false -> case (not (is_list(Ty) andalso Ty =/= [])) of
                true -> nil;
                false -> case (al_car(Ty) =:= quote) of
                    true -> nil;
                    false -> case (al_truthy(xan_t18b_is(al_car(Ty), "dyn")) andalso al_pairp(al_cdr(Ty))) of
                        true -> xan_t18b_dyn_trait_of(al_car(al_cdr(Ty)));
                        false -> case (is_atom(al_car(Ty)) andalso maps:is_key(string:lowercase(al_str(al_car(Ty))), DynTypes)) of
                            true -> maps:get(string:lowercase(al_str(al_car(Ty))), DynTypes, nil);
                            false -> A = xan_t18b_dyn_in_type(al_car(Ty), DynTypes),
                            case (A =:= nil orelse A =:= []) of
                                true -> xan_t18b_dyn_in_type(al_cdr(Ty), DynTypes);
                                false -> A
                            end
                        end
                    end
                end
            end
        end
    end.

%% One pass collecting type aliases, structs, and data types that mention `(dyn ...)` or an already-marked dyn type.
% local
xan_t18b_dyn_types_pass(Forms, Dts) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Dts;
        false ->
            F = al_car(Forms),
            xan_t18b_dyn_types_pass(
                al_cdr(Forms),
                case (not ((is_list(F) andalso F =/= []) andalso
                    al_truthy(xan_proper_list_p(F)) andalso
                    al_pairp(al_cdr(F)))) of
                    true -> Dts;
                    false -> case ((al_car(F) =:= type) andalso (xan_proper_list_len(F) =:= 3)) of
                        true -> Nm = string:lowercase(al_str(case al_pairp(al_car(al_cdr(F))) of
                    true -> al_car(al_car(al_cdr(F)));
                    false -> al_car(al_cdr(F))
                end)),
                        Hit = xan_t18b_dyn_in_type(al_nth(2, F), Dts),
                        case ((not (Hit =:= nil orelse Hit =:= [])) andalso (not maps:is_key(Nm, Dts))) of
                            true -> al_put(Dts, Nm, Hit);
                            false -> Dts
                        end;
                        false -> case ((al_car(F) =:= struct) orelse (al_car(F) =:= defstruct) orelse (al_car(F) =:= data)) of
                            true -> Nm_1 = string:lowercase(al_str(case al_pairp(al_car(al_cdr(F))) of
                    true -> al_car(al_car(al_cdr(F)));
                    false -> al_car(al_cdr(F))
                end)),
                            Hit_1 = xan_t18b_dyn_in_type(al_cdr(al_cdr(F)), Dts),
                            case ((not (Hit_1 =:= nil orelse Hit_1 =:= [])) andalso (not maps:is_key(Nm_1, Dts))) of
                                true -> al_put(al_put(Dts, Nm_1, Hit_1), ("make-" ++ Nm_1), Hit_1);
                                false -> Dts
                            end;
                            false -> Dts
                        end
                    end
                end
            )
    end.

%% Fixpoint map of every type alias, struct, or data name that carries a `(dyn ...)` value (bounded).
% local
% -spec xan_t18b_collect_dyn_types(any(), any(), integer()) -> any().
xan_t18b_collect_dyn_types(Forms, Dts, Fuel) ->
    case (Fuel =< 0) of
        true -> Dts;
        false ->
            Dts2 = xan_t18b_dyn_types_pass(Forms, Dts),
            case (al_len(Dts2) =:= al_len(Dts)) of
                true -> Dts2;
                false -> xan_t18b_collect_dyn_types(Forms, Dts2, al_wrap((Fuel - 1)))
            end
    end.

%% First `(dyn <t>)` or `(pack-dyn <t> ...)` or dyn-carrying type reference in a worklist (skipping `quote`).
% local
xan_t18b_find_dyn_work(Stk, Dts) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (is_atom(al_car(Stk)) andalso
            (not al_null(al_car(Stk))) andalso
            maps:is_key(string:lowercase(al_str(al_car(Stk))), Dts)) of
            true -> maps:get(string:lowercase(al_str(al_car(Stk))), Dts, nil);
            false -> case (not al_pairp(al_car(Stk))) of
                true -> xan_t18b_find_dyn_work(al_cdr(Stk), Dts);
                false -> case (al_car(al_car(Stk)) =:= quote) of
                    true -> xan_t18b_find_dyn_work(al_cdr(Stk), Dts);
                    false -> case ((al_truthy(xan_t18b_is(al_car(al_car(Stk)), "dyn")) orelse
                            al_truthy(xan_t18b_is(al_car(al_car(Stk)), "pack-dyn"))) andalso
                        al_pairp(al_cdr(al_car(Stk)))) of
                        true -> xan_t18b_dyn_trait_of(al_car(al_cdr(al_car(Stk))));
                        false -> xan_t18b_find_dyn_work([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Dts)
                    end
                end
            end
        end
    end.

%% Partition a trait header parameter list into `(cons type-param-syms eff-param-strs)` per Section 3.2 rule 1.
% local
% -spec xan_t18b_split_trait_hdr(any(), string(), any(), any(), #{string() => boolean()}) -> any().
xan_t18b_split_trait_hdr(Ps, Tn, Tps, Eps, Seen) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [true | al_cons(lists:reverse(Tps), lists:reverse(Eps))];
        false -> case (al_pairp(al_car(Ps)) andalso al_truthy(xan_sym_bang_p(al_car(al_car(Ps))))) of
            true -> al_cons(nil, ("Trait error: effect parameter " ++ string:lowercase(al_str(al_car(al_car(Ps)))) ++ " of trait " ++ Tn ++ " cannot carry trait constraints"));
            false -> case al_truthy(xan_sym_bang_p(al_car(Ps))) of
                true -> Low = string:lowercase(al_str(al_car(Ps))),
                case (not al_truthy(xan_eff_var_p(al_car(Ps)))) of
                    true -> al_cons(nil, ("Trait error: invalid effect parameter " ++ Low ++ " in the header of trait " ++ Tn));
                    false -> case maps:is_key(Low, Seen) of
                        true -> al_cons(nil, ("Trait error: trait " ++ Tn ++ " declares effect parameter " ++ Low ++ " twice"));
                        false -> xan_t18b_split_trait_hdr(al_cdr(Ps), Tn, Tps, al_cons(Low, Eps), al_put(Seen, Low, true))
                    end
                end;
                false -> xan_t18b_split_trait_hdr(al_cdr(Ps), Tn, al_cons(al_car(Ps), Tps), Eps, Seen)
            end
        end
    end.

%% Extract the optional effect clause directly after `-> R` in a method tail, returning `(cons eff-raw rest)`.
% local
xan_t18b_method_eff_tail(Rest) ->
    After = case ((is_list(Rest) andalso Rest =/= []) andalso
        al_truthy(xan_arrow_sym_p(al_car(Rest))) andalso
        al_pairp(al_cdr(Rest))) of
        true -> al_cdr(al_cdr(Rest));
        false -> Rest
    end,
    case ((is_list(After) andalso After =/= []) andalso al_truthy(xan_t18b_method_cap_p(al_car(After)))) of
        true -> al_cons(al_car(After), al_cdr(After));
        false -> al_cons(nil, After)
    end.

%% True when `x` is a method effect clause (`!pure`, `!cap`, `!e`, or non-empty list of effect tokens, never a contract).
% local
% -spec xan_t18b_method_cap_p(any()) -> boolean().
xan_t18b_method_cap_p(X) ->
    case is_atom(X) of
        true -> case (not (X =:= nil orelse X =:= [])) of
            true ->
                case xan_t18b_pure_tok_p(X) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case xan_t18b_cap_tok_p(X) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                xan_eff_var_p(X)
                        end
                end;
            false -> nil
        end;
        false -> case ((is_list(X) andalso X =/= []) andalso
            al_truthy(xan_proper_list_p(X)) andalso
            al_truthy(xan_sym_bang_p(al_car(X)))) of
            true -> xan_t18b_eff_arg_list_p(X);
            false -> nil
        end
    end.

%% First undeclared effect variable inside a `(fn (...) R eff)` type or nested type expression, or nil.
% local
xan_t18b_undecl_in_type(Ty, Eps) ->
    case (not (is_list(Ty) andalso Ty =/= [])) of
        true -> nil;
        false -> case (al_car(Ty) =:= quote) of
            true -> nil;
            false -> case ((al_truthy(xan_t18b_is(al_car(Ty), "fn")) orelse al_truthy(xan_t18b_is(al_car(Ty), "function"))) andalso
                al_truthy(xan_proper_list_p(Ty)) andalso
                (xan_proper_list_len(Ty) =:= 4)) of
                true -> Ev = xan_t18b_first_undecl_eff(al_nth(3, Ty), Eps),
                case (not (Ev =:= nil orelse Ev =:= [])) of
                    true -> Ev;
                    false ->
                        P = xan_t18b_undecl_in_list(al_car(al_cdr(Ty)), Eps),
                        case (not (P =:= nil orelse P =:= [])) of
                            true -> P;
                            false -> xan_t18b_undecl_in_type(al_nth(2, Ty), Eps)
                        end
                end;
                false -> xan_t18b_undecl_in_list(al_cdr(Ty), Eps)
            end
        end
    end.

%% Scan a list of types for an undeclared effect variable.
% local
xan_t18b_undecl_in_list(Xs, Eps) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false ->
            R = xan_t18b_undecl_in_type(al_car(Xs), Eps),
            case (not (R =:= nil orelse R =:= [])) of
                true -> R;
                false -> xan_t18b_undecl_in_list(al_cdr(Xs), Eps)
            end
    end.

%% First effect variable in effect spec `e` that is not in `eps`, or nil.
% local
xan_t18b_first_undecl_eff(E, Eps) ->
    case (E =:= nil orelse E =:= []) of
        true -> nil;
        false -> case al_truthy(xan_eff_var_p(E)) of
            true -> Low = string:lowercase(al_str(E)),
            case al_null(member(Low, Eps)) of
                true -> Low;
                false -> nil
            end;
            false -> case (is_list(E) andalso E =/= []) of
                true -> A = xan_t18b_first_undecl_eff(al_car(E), Eps),
                case (not (A =:= nil orelse A =:= [])) of
                    true -> A;
                    false -> xan_t18b_first_undecl_eff(al_cdr(E), Eps)
                end;
                false -> nil
            end
        end
    end.

%% Parse a trait method spec or default def into `#(name params ret eff-raw rest default-form)`.
% local
xan_t18b_parse_method(M) ->
    IsDef = xan_def_head_p(al_car(M)),
    Nm = case al_truthy(IsDef) of
        true -> al_car(al_cdr(M));
        false -> al_car(M)
    end,
    Ps = case al_truthy(IsDef) of
        true -> al_nth(2, M);
        false -> al_car(al_cdr(M))
    end,
    Rest = case al_truthy(IsDef) of
        true -> al_cdr(al_cdr(al_cdr(M)));
        false -> al_cdr(al_cdr(M))
    end,
    Rt = case ((is_list(Rest) andalso Rest =/= []) andalso
        al_truthy(xan_arrow_sym_p(al_car(Rest))) andalso
        al_pairp(al_cdr(Rest))) of
        true -> al_car(al_cdr(Rest));
        false -> nil
    end,
    Et = xan_t18b_method_eff_tail(Rest),
    al_vec([
        string:lowercase(al_str(Nm)),
        Ps,
        Rt,
        al_car(Et),
        al_cdr(Et),
        case al_truthy(IsDef) of
            true -> M;
            false -> nil
        end
    ]).

%% Check every method of a trait for undeclared effect variables (Section 3.2 rule 2, all traits).
% local
% -spec xan_t18b_chk_method_effs(any(), any(), string()) -> any().
xan_t18b_chk_method_effs(Ms, Eps, Tn) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> [true];
        false ->
            M = al_car(Ms),
            Mn = al_at(M, 0),
            Ptys = xan_t18b_param_tys(al_at(M, 1), nil),
            Bad = case xan_t18b_first_undecl_eff(al_at(M, 3), Eps) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xan_t18b_undecl_in_list(Ptys, Eps) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xan_t18b_undecl_in_type(al_at(M, 2), Eps)
                    end
            end,
            case (not (Bad =:= nil orelse Bad =:= [])) of
                true -> al_cons(nil, ("Trait error: undeclared effect variable " ++ Bad ++ " in method " ++ Mn ++ " of trait " ++ Tn));
                false -> xan_t18b_chk_method_effs(al_cdr(Ms), Eps, Tn)
            end
    end.

%% Extract declared parameter types from a parameter list (nil for untyped parameters).
% local
xan_t18b_param_tys(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xan_t18b_param_tys(
                al_cdr(Ps),
                al_cons(case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                    true -> al_car(al_cdr(P));
                    false -> nil
                end, Acc)
            )
    end.

%% Record polarity occurrences (`pos` = t for positive, nil for negative) of effect vars in an effect spec.
% local
% -spec xan_t18b_pol_eff(any(), boolean(), any(), any()) -> any().
xan_t18b_pol_eff(E, Pos, Eps, Pmap) ->
    case (E =:= nil orelse E =:= []) of
        true -> Pmap;
        false -> case al_truthy(xan_eff_var_p(E)) of
            true -> Low = string:lowercase(al_str(E)),
            case al_null(member(Low, Eps)) of
                true -> Pmap;
                false ->
                    Cur = al_map_get_or(Pmap, Low, 0),
                    Bit = case al_truthy(Pos) of
                        true -> 1;
                        false -> 2
                    end,
                    al_put(Pmap, Low, case (Cur =:= 0) of
    true -> Bit;
    false -> case (Cur =:= Bit) of
        true -> Cur;
        false -> 3
    end
end)
            end;
            false -> case (is_list(E) andalso E =/= []) of
                true -> xan_t18b_pol_eff(al_cdr(E), Pos, Eps, xan_t18b_pol_eff(al_car(E), Pos, Eps, Pmap));
                false -> Pmap
            end
        end
    end.

%% Record polarity occurrences of effect vars inside a type expression (`fn` flips polarity for params).
% local
% -spec xan_t18b_pol_type(any(), boolean(), any(), any()) -> any().
xan_t18b_pol_type(Ty, Pos, Eps, Pmap) ->
    case (not (is_list(Ty) andalso Ty =/= [])) of
        true -> Pmap;
        false -> case (al_car(Ty) =:= quote) of
            true -> Pmap;
            false -> case ((al_truthy(xan_t18b_is(al_car(Ty), "fn")) orelse al_truthy(xan_t18b_is(al_car(Ty), "function"))) andalso
                al_truthy(xan_proper_list_p(Ty)) andalso
                (xan_proper_list_len(Ty) >= 3)) of
                true -> M1 = xan_t18b_pol_list(al_car(al_cdr(Ty)), (not al_truthy(Pos)), Eps, Pmap),
                M2 = xan_t18b_pol_type(al_nth(2, Ty), Pos, Eps, M1),
                case (xan_proper_list_len(Ty) >= 4) of
                    true -> xan_t18b_pol_eff(al_nth(3, Ty), Pos, Eps, M2);
                    false -> M2
                end;
                false -> xan_t18b_pol_list(al_cdr(Ty), Pos, Eps, Pmap)
            end
        end
    end.

%% Apply `xan-t18b-pol-type` across a list of types.
% local
% -spec xan_t18b_pol_list(any(), boolean(), any(), any()) -> any().
xan_t18b_pol_list(Xs, Pos, Eps, Pmap) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Pmap;
        false -> xan_t18b_pol_list(al_cdr(Xs), Pos, Eps, xan_t18b_pol_type(al_car(Xs), Pos, Eps, Pmap))
    end.

%% Accumulate polarity occurrences across all trait methods (params negative, return and method effect positive).
% local
xan_t18b_pol_methods(Ms, Eps, Pmap) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Pmap;
        false ->
            M = al_car(Ms),
            Ptys = xan_t18b_param_tys(al_at(M, 1), nil),
            _Th1 = Pmap,
            _Th2 = xan_t18b_pol_list(Ptys, nil, Eps, _Th1),
            _Th3 = xan_t18b_pol_type(al_at(M, 2), true, Eps, _Th2),
            _Th4 = xan_t18b_pol_eff(al_at(M, 3), true, Eps, _Th3),
            xan_t18b_pol_methods(al_cdr(Ms), Eps, _Th4)
    end.

%% Validate that every effect parameter is used (Rule 4) and convert polarity masks into `'co`/`'contra`/`'inv` (Rule 5).
% local
% -spec xan_t18b_build_varmap(any(), any(), string(), any()) -> any().
xan_t18b_build_varmap(Eps, Pmap, Tn, Acc) ->
    case (Eps =:= nil orelse Eps =:= []) of
        true -> al_cons(true, Acc);
        false ->
            Ep = al_car(Eps),
            Bits = al_map_get_or(Pmap, Ep, 0),
            case (Bits =:= 0) of
                true -> al_cons(nil, ("Trait error: effect parameter " ++ Ep ++ " of trait " ++ Tn ++ " is not used by any method"));
                false -> case (Bits =:= 1) of
                    true -> xan_t18b_build_varmap(al_cdr(Eps), Pmap, Tn, al_put(Acc, Ep, co));
                    false -> case (Bits =:= 2) of
                        true -> xan_t18b_build_varmap(al_cdr(Eps), Pmap, Tn, al_put(Acc, Ep, contra));
                        false -> xan_t18b_build_varmap(al_cdr(Eps), Pmap, Tn, al_put(Acc, Ep, inv))
                    end
                end
            end
    end.

%% Parse a trait body into `#(assocs methods supers)`.
% local
xan_t18b_trait_body(Ms, Assocs, Methods, Supers) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> al_cons(true, al_vec([Assocs, lists:reverse(Methods), Supers]));
        false -> case al_truthy(xan_t18b_is(al_car(Ms), ":super")) of
            true -> case (not al_pairp(al_cdr(Ms))) of
                true -> al_cons(nil, "Trait error: :super needs a supertrait");
                false ->
                    Sv = al_car(al_cdr(Ms)),
                    xan_t18b_trait_body(
                        al_cdr(al_cdr(Ms)),
                        Assocs,
                        Methods,
                        case ((is_list(Sv) andalso Sv =/= []) andalso al_pairp(al_car(Sv))) of
                            true -> Sv;
                            false -> case (is_list(Sv) andalso Sv =/= []) of
                                true -> [Sv];
                                false -> [[Sv]]
                            end
                        end
                    )
            end;
            false -> case (al_pairp(al_car(Ms)) andalso al_truthy(xan_t18b_is(al_car(al_car(Ms)), ":type"))) of
                true -> D = al_car(Ms),
                case (not (al_pairp(al_cdr(D)) andalso
                    is_atom(al_car(al_cdr(D))) andalso
                    (not al_null(al_car(al_cdr(D)))))) of
                    true -> al_cons(nil, "Trait error: malformed associated type");
                    false -> case al_truthy(xan_t15_space_sym_p(al_car(al_cdr(D)))) of
                        true -> al_cons(nil, ("Type error: type name |" ++ al_str(al_car(al_cdr(D))) ++ "| is reserved: names may not start with a space"));
                        false -> case maps:is_key(al_str(al_car(al_cdr(D))), Assocs) of
                            true -> al_cons(nil, ("Trait error: associated type " ++ al_str(al_car(al_cdr(D))) ++ " declared twice"));
                            false -> xan_t18b_trait_body(
                                al_cdr(Ms),
                                al_put(Assocs, al_str(al_car(al_cdr(D))), xan_t18b_strs(al_cdr(al_cdr(D)))),
                                Methods,
                                Supers
                            )
                        end
                    end
                end;
                false -> case (al_pairp(al_car(Ms)) andalso
                    is_atom(al_car(al_car(Ms))) andalso
                    al_truthy(xan_proper_list_p(al_car(Ms)))) of
                    true -> xan_t18b_trait_body(al_cdr(Ms), Assocs, al_cons(xan_t18b_parse_method(al_car(Ms)), Methods), Supers);
                    false -> al_cons(nil, "Trait error: malformed trait entry")
                end
            end
        end
    end.

%% Convert a list of symbols into strings.
% local
xan_t18b_strs(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> al_cons(al_str(al_car(Xs)), xan_t18b_strs(al_cdr(Xs)))
    end.

%% True when symbol string `v` occurs in type `ty` outside associated-type projections.
% local
% -spec xan_t18b_mentions_p(any(), string(), any()) -> boolean().
xan_t18b_mentions_p(Ty, V, Assocs) ->
    case (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= []))) of
        true -> (al_str(Ty) =:= V);
        false -> case (not (is_list(Ty) andalso Ty =/= [])) of
            true -> nil;
            false -> case (is_atom(al_car(Ty)) andalso maps:is_key(al_str(al_car(Ty)), Assocs)) of
                true -> nil;
                false -> xan_t18b_mentions_list_p(al_cdr(Ty), V, Assocs)
            end
        end
    end.

%% Apply `xan-t18b-mentions-p` across a list of types.
% local
% -spec xan_t18b_mentions_list_p(any(), string(), any()) -> boolean().
xan_t18b_mentions_list_p(Xs, V, Assocs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xan_t18b_mentions_p(al_car(Xs), V, Assocs)) of
            true -> true;
            false -> xan_t18b_mentions_list_p(al_cdr(Xs), V, Assocs)
        end
    end.

%% Validate that every method has a non-reserved name and mentions every trait type parameter.
% local
% -spec xan_t18b_chk_methods(any(), any(), any(), string()) -> any().
xan_t18b_chk_methods(Ms, Tps, Assocs, Tn) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> [true];
        false -> case al_truthy(xan_t9c_reserved_name_p(al_sym(al_at(al_car(Ms), 0)))) of
            true -> al_cons(nil, ("Trait error: method name " ++ al_at(al_car(Ms), 0) ++ " is reserved"));
            false -> Miss = xan_t18b_first_unmentioned(Tps, al_car(Ms), Assocs),
            case (Miss =:= nil orelse Miss =:= []) of
                true -> xan_t18b_chk_methods(al_cdr(Ms), Tps, Assocs, Tn);
                false -> al_cons(nil, ("Trait error: method " ++ al_at(al_car(Ms), 0) ++ " of trait " ++ Tn ++ " does not mention type parameter " ++ Miss))
            end
        end
    end.

%% First trait type parameter never mentioned by method `m`.
% local
xan_t18b_first_unmentioned(Tps, M, Assocs) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> nil;
        false -> case (al_truthy(xan_t18b_mentions_list_p(xan_t18b_param_tys(al_at(M, 1), nil), al_car(Tps), Assocs)) orelse
            al_truthy(xan_t18b_mentions_p(al_at(M, 2), al_car(Tps), Assocs))) of
            true -> xan_t18b_first_unmentioned(al_cdr(Tps), M, Assocs);
            false -> al_car(Tps)
        end
    end.

%% Register all method names of trait `tn` into `mmap`, rejecting cross-trait clashes.
% local
% -spec xan_t18b_reg_methods(any(), string(), any()) -> any().
xan_t18b_reg_methods(Ms, Tn, Mmap) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> al_cons(true, Mmap);
        false ->
            Mn = al_at(al_car(Ms), 0),
            case maps:is_key(Mn, Mmap) of
                true -> al_cons(nil, ("Trait error: method " ++ Mn ++ " is declared by traits " ++ maps:get(Mn, Mmap, nil) ++ " and " ++ Tn));
                false -> xan_t18b_reg_methods(al_cdr(Ms), Tn, al_put(Mmap, Mn, Tn))
            end
    end.

%% Register all associated type names of trait `tn` into `amap`, rejecting cross-trait clashes.
% local
% -spec xan_t18b_reg_assocs(any(), string(), any()) -> any().
xan_t18b_reg_assocs(Ks, Tn, Amap) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(true, Amap);
        false ->
            An = al_car(Ks),
            case maps:is_key(An, Amap) of
                true -> al_cons(nil, ("Trait error: associated type " ++ An ++ " is declared by traits " ++ maps:get(An, Amap, nil) ++ " and " ++ Tn));
                false -> xan_t18b_reg_assocs(al_cdr(Ks), Tn, al_put(Amap, An, Tn))
            end
    end.

%% Validate one `(trait ...)` form: checks Rule 2 on every trait and registers effect-parameterized traits in `st`.
%% Context `st` = `#(etraits mmap insts pimpls gens other-impls assocs sigs)`.
% local
xan_t18b_add_trait(F, St) ->
    Hdr = al_car(al_cdr(F)),
    Tn = string:lowercase(al_str(al_car(Hdr))),
    xan_let_ok(
        (sp(xan_t18b_split_trait_hdr(al_cdr(Hdr), Tn, nil, nil, #{})))(body(xan_t18b_trait_body(al_cdr(al_cdr(F)), #{}, nil, nil))),
        begin
            Tps = al_car(sp),
            Eps = al_cdr(sp),
            Assocs = al_at(body, 0),
            Methods = al_at(body, 1),
            Supers = al_at(body, 2),
            xan_let_ok(
                (a__me(xan_t18b_chk_method_effs(Methods, Eps, Tn)))(),
                case (Eps =:= nil orelse Eps =:= []) of
                    true -> al_cons(true, St);
                    false -> case (Tps =:= nil orelse Tps =:= []) of
                        true -> al_cons(nil, ("Trait error: trait " ++ Tn ++ " needs at least one type parameter"));
                        false -> TpStrs = xan_t18b_strs(Tps),
                        xan_let_ok(
                            (a__dup(
                                case maps:is_key(Tn, al_at(St, 0)) of
                                    true -> al_cons(nil, ("Trait error: duplicate trait " ++ Tn));
                                    false -> [true]
                                end
                            ))(a__ms(xan_t18b_chk_methods(Methods, TpStrs, Assocs, Tn)), vm(xan_t18b_build_varmap(Eps, xan_t18b_pol_methods(Methods, Eps, #{}), Tn, #{})), mm2(xan_t18b_reg_methods(Methods, Tn, al_at(St, 1))), am2(xan_t18b_reg_assocs(maps:keys(Assocs), Tn, al_at(St, 6)))),
                            begin
                                Trec = al_vec([Tn, TpStrs, Eps, vm, Assocs, Methods, Supers]),
                                al_cons(true, al_vec([
                                al_put(al_at(St, 0), Tn, Trec),
                                mm2,
                                al_at(St, 2),
                                al_at(St, 3),
                                al_at(St, 4),
                                al_at(St, 5),
                                am2,
                                al_at(St, 7)
                            ]))
                            end
                        )
                    end
                end
            )
        end
    ).

%% Collect all traits in `forms`, validating Rule 2 on every trait and indexing effect-parameterized traits.
% local
xan_t18b_collect_traits(Forms, St) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(true, St);
        false -> case (al_pairp(al_car(Forms)) andalso
            (al_car(al_car(Forms)) =:= trait) andalso
            al_truthy(xan_proper_list_p(al_car(Forms))) andalso
            al_pairp(al_cdr(al_car(Forms))) andalso
            al_pairp(al_car(al_cdr(al_car(Forms)))) andalso
            is_atom(al_car(al_car(al_cdr(al_car(Forms)))))) of
            true -> xan_let_ok(
                (st2(xan_t18b_add_trait(al_car(Forms), St)))(),
                xan_t18b_collect_traits(al_cdr(Forms), st2)
            );
            false -> xan_t18b_collect_traits(al_cdr(Forms), St)
        end
    end.

%% Reject shorthand `(a Trait)` constraints when `Trait` is an effect-parameterized trait (Section 3.2 rule 10).
% local
% -spec xan_t18b_chk_shorthand_list(any(), any(), string()) -> any().
xan_t18b_chk_shorthand_list(Ps, Etraits, Ctx) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> [true];
        false -> case (al_car(Ps) =:= ':where') of
            true -> [true];
            false -> case (al_pairp(al_car(Ps)) andalso
                al_truthy(xan_proper_list_p(al_car(Ps))) andalso
                (xan_proper_list_len(al_car(Ps)) >= 2) andalso
                is_atom(al_car(al_car(Ps)))) of
                true -> Bad = xan_t18b_first_etrait(al_cdr(al_car(Ps)), Etraits),
                case (not (Bad =:= nil orelse Bad =:= [])) of
                    true -> al_cons(nil, ("Type error: constraint (" ++ al_str(al_car(al_car(Ps))) ++ " " ++ Bad ++ ") in " ++ Ctx ++ " must give the effect arguments of trait " ++ Bad ++ "; write :where (" ++ Bad ++ " " ++ al_str(al_car(al_car(Ps))) ++ " !e)"));
                    false -> xan_t18b_chk_shorthand_list(al_cdr(Ps), Etraits, Ctx)
                end;
                false -> xan_t18b_chk_shorthand_list(al_cdr(Ps), Etraits, Ctx)
            end
        end
    end.

%% First symbol in `ts` naming an effect-parameterized trait in `etraits`, or nil.
% local
xan_t18b_first_etrait(Ts, Etraits) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> nil;
        false -> case (is_atom(al_car(Ts)) andalso maps:is_key(string:lowercase(al_str(al_car(Ts))), Etraits)) of
            true -> string:lowercase(al_str(al_car(Ts)));
            false -> xan_t18b_first_etrait(al_cdr(Ts), Etraits)
        end
    end.

%% Check every constrained generic and parameterized impl header in `forms` against Rule 10 shorthand.
% local
xan_t18b_chk_all_shorthand(Forms, Etraits) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> [true];
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                al_truthy(xan_def_head_p(al_car(F))) andalso
                al_pairp(al_cdr(F)) andalso
                al_pairp(al_car(al_cdr(F))) andalso
                al_truthy(xan_proper_list_p(al_car(al_cdr(F))))) of
                true -> xan_let_ok(
                    (a__r(
                        xan_t18b_chk_shorthand_list(
                            al_cdr(al_car(al_cdr(F))),
                            Etraits,
                            string:lowercase(al_str(al_car(al_car(al_cdr(F)))))
                        )
                    ))(),
                    xan_t18b_chk_all_shorthand(al_cdr(Forms), Etraits)
                );
                false -> case (al_truthy(xan_t15_pimpl_p(F)) andalso al_pairp(al_car(al_cdr(F)))) of
                    true -> xan_let_ok(
                        (a__r(
                            xan_t18b_chk_shorthand_list(
                                al_car(al_cdr(F)),
                                Etraits,
                                ("impl of " ++ string:lowercase(al_str(al_car(al_nth(2, F)))))
                            )
                        ))(),
                        xan_t18b_chk_all_shorthand(al_cdr(Forms), Etraits)
                    );
                    false -> xan_t18b_chk_all_shorthand(al_cdr(Forms), Etraits)
                end
            end
    end.

%% Split impl head args `(T1 ... Tn [E1 ... Ek])` into `(cons types effs)` given `n` type params and `m` effect params.
% local
% -spec xan_t18b_split_impl_args(any(), integer(), integer(), string()) -> any().
xan_t18b_split_impl_args(Raw, N, M, Tn) ->
    LenR = xan_proper_list_len(Raw),
    case (LenR < N) of
        true -> al_cons(nil, ("Type error: trait " ++ Tn ++ " expects " ++ al_str(N) ++ " type arguments, got " ++ al_str(LenR)));
        false -> case (LenR > al_wrap((N + M))) of
            true -> al_cons(nil, ("Impl error: too many effect arguments for trait " ++ Tn ++ " (expected at most " ++ al_str(M) ++ ")"));
            false -> Tys = xan_t15_taken(Raw, N),
            Effs = xan_t15_dropn(Raw, N),
            case (not al_truthy(xan_t18b_eff_arg_list_p(Effs))) of
                true -> al_cons(nil, ("Impl error: invalid effect argument in impl of trait " ++ Tn));
                false -> [true | al_cons(Tys, xan_t18b_pad_effs(Effs, M))]
            end
        end
    end.

%% Pad an effect argument list to length `m` with `nil` (`!pure`).
% local
% -spec xan_t18b_pad_effs(any(), integer()) -> any().
xan_t18b_pad_effs(Es, M) ->
    case (M =< 0) of
        true -> nil;
        false -> case (is_list(Es) andalso Es =/= []) of
            true -> al_cons(al_car(Es), xan_t18b_pad_effs(al_cdr(Es), al_wrap((M - 1))));
            false -> al_cons(nil, xan_t18b_pad_effs(nil, al_wrap((M - 1))))
        end
    end.

%% Normalize a list of effect args under `em` and allowed `eps`, failing if any effect var is disallowed.
% local
xan_t18b_norm_eff_list(Es, Em, Eps, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            R = xan_t18b_eff_norm(al_car(Es), Em, Eps),
            case al_null(al_car(R)) of
                true -> R;
                false -> xan_t18b_norm_eff_list(al_cdr(Es), Em, Eps, al_cons(al_cdr(R), Acc))
            end
    end.

%% Extract the declared effect clause from an impl member `def` form, returning `(cons ok norm-eff)`.
% local
xan_t18b_def_eff(D, Em, Eps) ->
    Rest0 = al_cdr(al_cdr(al_cdr(D))),
    Rest1 = case ((is_list(Rest0) andalso Rest0 =/= []) andalso
        al_truthy(xan_arrow_sym_p(al_car(Rest0))) andalso
        al_pairp(al_cdr(Rest0))) of
        true -> al_cdr(al_cdr(Rest0));
        false -> Rest0
    end,
    RawEff = case ((is_list(Rest1) andalso Rest1 =/= []) andalso
        al_truthy(xan_t18b_method_cap_p(al_car(Rest1))) andalso
        al_pairp(al_cdr(Rest1))) of
        true -> al_car(Rest1);
        false -> nil
    end,
    xan_t18b_eff_norm(RawEff, Em, Eps).

%% Check that every impl method's declared effect clause matches `norm(sigma(trait_method_eff))` (Rule 8).
% local
% -spec xan_t18b_chk_impl_effs(any(), any(), any(), any(), string(), string()) -> any().
xan_t18b_chk_impl_effs(Ms, Defs, Em, Eps, Tn, Ty) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> [true];
        false ->
            M = al_car(Ms),
            Mn = al_at(M, 0),
            D = al_map_get_or(Defs, Mn, nil),
            case (D =:= nil orelse D =:= []) of
                true -> xan_t18b_chk_impl_effs(al_cdr(Ms), Defs, Em, Eps, Tn, Ty);
                false ->
                    Exp = xan_t18b_eff_norm(al_at(M, 3), Em, Eps),
                    Got = xan_t18b_def_eff(D, Em, Eps),
                    case (al_null(al_car(Exp)) orelse al_null(al_car(Got)) orelse (not (al_cdr(Exp) =:= al_cdr(Got)))) of
                        true -> al_cons(nil, ("Impl error: method " ++ Mn ++ " of trait " ++ Tn ++ " for " ++ Ty ++ " declares effects that differ from the trait"));
                        false -> xan_t18b_chk_impl_effs(al_cdr(Ms), Defs, Em, Eps, Tn, Ty)
                    end
            end
    end.

%% Find the first impure `(ep . eff)` binding of a concrete instance (or method with concrete cap), or nil if all pure.
% local
% -spec xan_t18b_impure_info(any(), string(), any()) -> any().
xan_t18b_impure_info(Tr, Ty, NormEffs) ->
    Hit = xan_t18b_first_impure_ep(al_at(Tr, 2), NormEffs),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> al_vec([al_at(Tr, 0), Ty, al_car(Hit), xan_t18b_eff_fmt(al_cdr(Hit))]);
        false ->
            Mhit = xan_t18b_first_impure_method(al_at(Tr, 5), xan_t15_zip_map(al_at(Tr, 2), NormEffs, #{})),
            case (Mhit =:= nil orelse Mhit =:= []) of
                true -> nil;
                false -> al_vec([al_at(Tr, 0), Ty, al_car(al_at(Tr, 2)), xan_t18b_eff_fmt(Mhit)])
            end
    end.

%% First `(ep . eff)` pair where `eff` is non-empty, or nil.
% local
xan_t18b_first_impure_ep(Eps, Effs) ->
    case ((Eps =:= nil orelse Eps =:= []) orelse (Effs =:= nil orelse Effs =:= [])) of
        true -> nil;
        false -> case (not al_null(al_car(Effs))) of
            true -> al_cons(al_car(Eps), al_car(Effs));
            false -> xan_t18b_first_impure_ep(al_cdr(Eps), al_cdr(Effs))
        end
    end.

%% First method whose normalized substituted effect is non-empty, or nil.
% local
xan_t18b_first_impure_method(Ms, Em) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false ->
            R = xan_t18b_eff_norm(al_at(al_car(Ms), 3), Em, nil),
            case (al_truthy(al_car(R)) andalso (not al_null(al_cdr(R)))) of
                true -> al_cdr(R);
                false -> xan_t18b_first_impure_method(al_cdr(Ms), Em)
            end
    end.

%% Format a concrete type tuple as space-separated canonical keys.
% local
% -spec xan_t18b_tuple_text(any()) -> string().
xan_t18b_tuple_text(Tup) ->
    case (Tup =:= nil orelse Tup =:= []) of
        true -> "";
        false -> case al_null(al_cdr(Tup)) of
            true -> format_sexp(al_car(Tup));
            false -> (format_sexp(al_car(Tup)) ++ " " ++ xan_t18b_tuple_text(al_cdr(Tup)))
        end
    end.

%% Substitute effect map `em` (`"!e" -> norm-cap-list`) inside `(fn (...) R eff)` annotations of type `ty`.
% local
xan_t18b_subst_eff_ty(Ty, Em) ->
    case (not (is_list(Ty) andalso Ty =/= [])) of
        true -> Ty;
        false -> case (al_car(Ty) =:= quote) of
            true -> Ty;
            false -> case ((al_truthy(xan_t18b_is(al_car(Ty), "fn")) orelse al_truthy(xan_t18b_is(al_car(Ty), "function"))) andalso
                al_truthy(xan_proper_list_p(Ty)) andalso
                (xan_proper_list_len(Ty) =:= 4)) of
                true -> Ps = xan_t18b_subst_eff_ty_list(al_car(al_cdr(Ty)), Em),
                Rt = xan_t18b_subst_eff_ty(al_nth(2, Ty), Em),
                Nr = xan_t18b_eff_norm(al_nth(3, Ty), Em, nil),
                Ne = case al_truthy(al_car(Nr)) of
                    true ->
                        case al_null(al_cdr(Nr)) of
                            true -> '!pure';
                            false -> xan_t18b_eff_to_ast(al_cdr(Nr))
                        end;
                    false -> al_nth(3, Ty)
                end,
                [al_car(Ty), Ps, Rt, Ne];
                false -> al_cons(xan_t18b_subst_eff_ty(al_car(Ty), Em), xan_t18b_subst_eff_ty_list(al_cdr(Ty), Em))
            end
        end
    end.

%% Apply `xan-t18b-subst-eff-ty` across a list of types.
% local
xan_t18b_subst_eff_ty_list(Xs, Em) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Xs;
        false -> al_cons(xan_t18b_subst_eff_ty(al_car(Xs), Em), xan_t18b_subst_eff_ty_list(al_cdr(Xs), Em))
    end.

%% Substitute type bindings `bm` and effect bindings `em` in def `d`, updating its capability clause cleanly.
% local
xan_t18b_subst_def(D, Bm, Em) ->
    D1 = xan_t15_map_annots(D, fun(Ty) -> xan_t18b_subst_eff_ty(xan_t15_tsubst(Ty, Bm), Em) end),
    Rest0 = al_cdr(al_cdr(al_cdr(D1))),
    HasRet = case (is_list(Rest0) andalso Rest0 =/= []) of
        true ->
            case al_truthy(xan_arrow_sym_p(al_car(Rest0))) of
                true ->
                    al_pairp(al_cdr(Rest0));
                false -> nil
            end;
        false -> nil
    end,
    Rest1 = case al_truthy(HasRet) of
        true -> al_cdr(al_cdr(Rest0));
        false -> Rest0
    end,
    HasCap = case (is_list(Rest1) andalso Rest1 =/= []) of
        true ->
            case al_truthy(xan_t18b_method_cap_p(al_car(Rest1))) of
                true ->
                    al_pairp(al_cdr(Rest1));
                false -> nil
            end;
        false -> nil
    end,
    Body = case al_truthy(HasCap) of
        true -> al_cdr(Rest1);
        false -> Rest1
    end,
    Nr = case al_truthy(HasCap) of
        true -> xan_t18b_eff_norm(al_car(Rest1), Em, nil);
        false -> [true]
    end,
    Ncap = case (al_truthy(HasCap) andalso al_truthy(al_car(Nr)) andalso (not al_null(al_cdr(Nr)))) of
        true -> xan_t18b_eff_to_ast(al_cdr(Nr));
        false -> nil
    end,
    Tail1 = case (Ncap =:= nil orelse Ncap =:= []) of
        true -> Body;
        false -> al_cons(Ncap, Body)
    end,
    Tail2 = case al_truthy(HasRet) of
        true -> [al_car(Rest0) | al_cons(al_car(al_cdr(Rest0)), Tail1)];
        false -> Tail1
    end,
    [al_car(D1) | [al_car(al_cdr(D1)) | al_cons(al_nth(2, D1), Tail2)]].

%% Split impl member forms into `#(defs binds)`.
% local
% -spec xan_t18b_impl_members(any(), any(), any(), string()) -> any().
xan_t18b_impl_members(Ms, Defs, Binds, Tn) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> al_cons(true, al_vec([Defs, Binds]));
        false -> case (al_pairp(al_car(Ms)) andalso
            al_truthy(xan_def_head_p(al_car(al_car(Ms)))) andalso
            al_pairp(al_cdr(al_car(Ms))) andalso
            is_atom(al_car(al_cdr(al_car(Ms))))) of
            true -> Mn = string:lowercase(al_str(al_car(al_cdr(al_car(Ms))))),
            case maps:is_key(Mn, Defs) of
                true -> al_cons(nil, ("Impl error: method " ++ Mn ++ " defined twice in an impl of " ++ Tn));
                false -> xan_t18b_impl_members(al_cdr(Ms), al_put(Defs, Mn, al_car(Ms)), Binds, Tn)
            end;
            false -> case (al_pairp(al_car(Ms)) andalso
                al_truthy(xan_t18b_is(al_car(al_car(Ms)), ":type")) andalso
                (xan_proper_list_len(al_car(Ms)) =:= 3) andalso
                is_atom(al_car(al_cdr(al_car(Ms))))) of
                true -> An = al_str(al_car(al_cdr(al_car(Ms)))),
                case maps:is_key(An, Binds) of
                    true -> al_cons(nil, ("Impl error: associated type " ++ An ++ " bound twice in an impl of " ++ Tn));
                    false -> xan_t18b_impl_members(al_cdr(Ms), Defs, al_put(Binds, An, al_nth(2, al_car(Ms))), Tn)
                end;
                false -> al_cons(nil, ("Impl error: malformed impl member in an impl of " ++ Tn))
            end
        end
    end.

%% Check impl completeness: all methods defined or defaulted, no unknown methods, all associated types bound.
% local
% -spec xan_t18b_chk_impl_complete(any(), any(), any(), string()) -> any().
xan_t18b_chk_impl_complete(Tr, Defs, Binds, What) ->
    Miss = xan_t18b_missing_method(al_at(Tr, 5), Defs),
    Unk = xan_t18b_unknown_key(maps:keys(Defs), xan_t18b_mset(al_at(Tr, 5), #{})),
    Unb = xan_t18b_unknown_key(maps:keys(al_at(Tr, 4)), Binds),
    Stray = xan_t18b_unknown_key(maps:keys(Binds), al_at(Tr, 4)),
    case (not (Miss =:= nil orelse Miss =:= [])) of
        true -> al_cons(nil, ("Impl error: impl of trait " ++ al_at(Tr, 0) ++ " for " ++ What ++ " does not define method " ++ Miss));
        false -> case (not (Unk =:= nil orelse Unk =:= [])) of
            true -> al_cons(nil, ("Impl error: " ++ Unk ++ " is not a method of trait " ++ al_at(Tr, 0)));
            false -> case (not (Unb =:= nil orelse Unb =:= [])) of
                true -> al_cons(nil, ("Impl error: impl of trait " ++ al_at(Tr, 0) ++ " for " ++ What ++ " does not bind associated type " ++ Unb));
                false -> case (not (Stray =:= nil orelse Stray =:= [])) of
                    true -> al_cons(nil, ("Impl error: " ++ Stray ++ " is not an associated type of trait " ++ al_at(Tr, 0)));
                    false -> [true]
                end
            end
        end
    end.

%% First method with neither an impl def nor a default body.
% local
xan_t18b_missing_method(Ms, Defs) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case (maps:is_key(al_at(al_car(Ms), 0), Defs) orelse (not al_null(al_at(al_car(Ms), 5)))) of
            true -> xan_t18b_missing_method(al_cdr(Ms), Defs);
            false -> al_at(al_car(Ms), 0)
        end
    end.

%% Method names as a lookup map.
% local
xan_t18b_mset(Ms, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Acc;
        false -> xan_t18b_mset(al_cdr(Ms), al_put(Acc, al_at(al_car(Ms), 0), true))
    end.

%% First key in `ks` absent from map `m`.
% local
xan_t18b_unknown_key(Ks, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case maps:is_key(al_car(Ks), M) of
            true -> xan_t18b_unknown_key(al_cdr(Ks), M);
            false -> al_car(Ks)
        end
    end.

%% Parse and register one concrete impl of an effect-parameterized trait.
% local
xan_t18b_add_cimpl(F, St) ->
    Head = al_car(al_cdr(F)),
    Tn = string:lowercase(al_str(al_car(Head))),
    Tr = maps:get(Tn, al_at(St, 0), nil),
    xan_let_ok(
        (sp(
            xan_t18b_split_impl_args(
                al_cdr(Head),
                xan_proper_list_len(al_at(Tr, 1)),
                xan_proper_list_len(al_at(Tr, 2)),
                Tn
            )
        ))(),
        begin
            Tup = al_car(sp),
            EffRaw = al_cdr(sp),
            Ty = xan_t18b_tuple_text(Tup),
            Ev = xan_t18b_first_evar(EffRaw),
            case (not (Ev =:= nil orelse Ev =:= [])) of
                true -> al_cons(nil, ("Impl error: concrete impl of trait " ++ Tn ++ " for " ++ Ty ++ " cannot use effect variable " ++ Ev));
                false ->
                    xan_let_ok(
                        (ne(xan_t18b_norm_eff_list(EffRaw, #{}, nil, nil)))(mb(xan_t18b_impl_members(al_cdr(al_cdr(F)), #{}, #{}, Tn)), a__c(xan_t18b_chk_impl_complete(Tr, al_at(mb, 0), al_at(mb, 1), Ty)), a__e(
                            xan_t18b_chk_impl_effs(
                                al_at(Tr, 5),
                                al_at(mb, 0),
                                xan_t15_zip_map(al_at(Tr, 2), ne, #{}),
                                nil,
                                Tn,
                                Ty
                            )
                        )),
                        begin
                            Imp = xan_t18b_impure_info(Tr, Ty, ne),
                            Inst = al_vec([Tn, Tup, ne, al_at(mb, 0), al_at(mb, 1), concrete, (Imp =:= nil orelse Imp =:= []), Imp]),
                            al_cons(true, al_vec([
                            al_at(St, 0),
                            al_at(St, 1),
                            al_put(al_at(St, 2), Tn, xan_append_fast(al_map_get_or(al_at(St, 2), Tn, nil), [Inst])),
                            al_at(St, 3),
                            al_at(St, 4),
                            al_at(St, 5),
                            al_at(St, 6),
                            al_at(St, 7)
                        ]))
                        end
                    )
            end
        end
    ).

%% Split a parameterized impl parameter list `(iparam ... [:where c ...])` into `#(tdecls ieps wcs)`.
% local
xan_t18b_parse_pimpl_hdr(Ps, Tdecls, Ieps) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> al_cons(true, al_vec([lists:reverse(Tdecls), lists:reverse(Ieps), nil]));
        false -> case (al_car(Ps) =:= ':where') of
            true -> case al_null(al_cdr(Ps)) of
                true -> al_cons(nil, "Type error: :where needs at least one constraint");
                false -> al_cons(true, al_vec([lists:reverse(Tdecls), lists:reverse(Ieps), al_cdr(Ps)]))
            end;
            false -> case al_truthy(xan_sym_bang_p(al_car(Ps))) of
                true -> case al_truthy(xan_eff_var_p(al_car(Ps))) of
                    true -> xan_t18b_parse_pimpl_hdr(al_cdr(Ps), Tdecls, al_cons(string:lowercase(al_str(al_car(Ps))), Ieps));
                    false -> al_cons(nil, ("Impl error: invalid effect parameter " ++ string:lowercase(al_str(al_car(Ps)))))
                end;
                false -> case al_pairp(al_car(Ps)) of
                    true -> xan_t18b_parse_pimpl_hdr(al_cdr(Ps), al_cons(xan_t18b_strs(al_car(Ps)), Tdecls), Ieps);
                    false -> xan_t18b_parse_pimpl_hdr(al_cdr(Ps), al_cons([al_str(al_car(Ps))], Tdecls), Ieps)
                end
            end
        end
    end.

%% First impl effect parameter in `ieps` not occurring in effect position of any `:where` constraint in `wcs`.
% local
xan_t18b_undetermined_iep(Ieps, Wcs, Etraits) ->
    case (Ieps =:= nil orelse Ieps =:= []) of
        true -> nil;
        false -> case al_truthy(xan_t18b_iep_in_where_p(al_car(Ieps), Wcs, Etraits)) of
            true -> xan_t18b_undetermined_iep(al_cdr(Ieps), Wcs, Etraits);
            false -> al_car(Ieps)
        end
    end.

%% True when effect var `ep` appears in the effect argument position of at least one trait constraint in `wcs`.
% local
% -spec xan_t18b_iep_in_where_p(string(), any(), any()) -> boolean().
xan_t18b_iep_in_where_p(Ep, Wcs, Etraits) ->
    case (not (is_list(Wcs) andalso Wcs =/= [])) of
        true -> nil;
        false ->
            C = al_car(Wcs),
            case ((is_list(C) andalso C =/= []) andalso
                is_atom(al_car(C)) andalso
                maps:is_key(string:lowercase(al_str(al_car(C))), Etraits)) of
                true ->
                    Tr = maps:get(string:lowercase(al_str(al_car(C))), Etraits, nil),
                    Ea = xan_t15_dropn(al_cdr(C), xan_proper_list_len(al_at(Tr, 1))),
                    case al_truthy(xan_t18b_eff_mentions_p(Ea, Ep)) of
                        true -> true;
                        false -> xan_t18b_iep_in_where_p(Ep, al_cdr(Wcs), Etraits)
                    end;
                false -> xan_t18b_iep_in_where_p(Ep, al_cdr(Wcs), Etraits)
            end
    end.

%% True when effect var string `ep` occurs inside effect list/atom `e`.
% local
% -spec xan_t18b_eff_mentions_p(any(), string()) -> boolean().
xan_t18b_eff_mentions_p(E, Ep) ->
    case (E =:= nil orelse E =:= []) of
        true -> nil;
        false -> case is_atom(E) of
            true -> (string:lowercase(al_str(E)) =:= Ep);
            false -> case (is_list(E) andalso E =/= []) of
                true -> case xan_t18b_eff_mentions_p(al_car(E), Ep) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xan_t18b_eff_mentions_p(al_cdr(E), Ep)
                end;
                false -> nil
            end
        end
    end.

%% Parse and register one parameterized impl of an effect-parameterized trait.
% local
xan_t18b_add_pimpl(F, St) ->
    Head = al_nth(2, F),
    Tn = string:lowercase(al_str(al_car(Head))),
    Tr = maps:get(Tn, al_at(St, 0), nil),
    xan_let_ok(
        (ph(xan_t18b_parse_pimpl_hdr(al_car(al_cdr(F)), nil, nil)))(sp(
            xan_t18b_split_impl_args(
                al_cdr(Head),
                xan_proper_list_len(al_at(Tr, 1)),
                xan_proper_list_len(al_at(Tr, 2)),
                Tn
            )
        ), mb(xan_t18b_impl_members(xan_t15_dropn(F, 3), #{}, #{}, Tn))),
        begin
            Tdecls = al_at(ph, 0),
            Ieps = al_at(ph, 1),
            Wcs = al_at(ph, 2),
            Pats = al_car(sp),
            Peffs = al_cdr(sp),
            Undet = xan_t18b_undetermined_iep(Ieps, Wcs, al_at(St, 0)),
            case (not (Undet =:= nil orelse Undet =:= [])) of
                true -> al_cons(nil, ("Impl error: effect parameter " ++ Undet ++ " of impl of trait " ++ Tn ++ " is not determined by a :where constraint"));
                false ->
                    xan_let_ok(
                        (ne(xan_t18b_norm_eff_list(Peffs, #{}, Ieps, nil)))(a__c(xan_t18b_chk_impl_complete(Tr, al_at(mb, 0), al_at(mb, 1), xan_t18b_tuple_text(Pats))), a__e(
                            xan_t18b_chk_impl_effs(
                                al_at(Tr, 5),
                                al_at(mb, 0),
                                xan_t15_zip_map(al_at(Tr, 2), ne, #{}),
                                Ieps,
                                Tn,
                                xan_t18b_tuple_text(Pats)
                            )
                        )),
                        begin
                            Pi = al_vec([Tn, Tdecls, Ieps, Wcs, Pats, Peffs, al_at(mb, 0), al_at(mb, 1)]),
                            al_cons(true, al_vec([
                            al_at(St, 0),
                            al_at(St, 1),
                            al_at(St, 2),
                            al_put(al_at(St, 3), Tn, al_cons(Pi, al_map_get_or(al_at(St, 3), Tn, nil))),
                            al_at(St, 4),
                            al_at(St, 5),
                            al_at(St, 6),
                            al_at(St, 7)
                        ]))
                        end
                    )
            end
        end
    ).

%% True when `f` is an `(impl ...)` targeting a trait in `etraits`.
% local
% -spec xan_t18b_impl_of_etrait_p(any(), any()) -> boolean().
xan_t18b_impl_of_etrait_p(F, Etraits) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case (al_car(F) =:= impl) of
                true ->
                    case al_truthy(xan_proper_list_p(F)) of
                        true ->
                            case (xan_proper_list_len(F) >= 2) of
                                true ->
                                    begin
                                        H = case al_truthy(xan_t15_pimpl_p(F)) of
                                            true -> al_nth(2, F);
                                            false -> al_car(al_cdr(F))
                                        end,
                                        ((is_list(H) andalso H =/= []) andalso
                                            is_atom(al_car(H)) andalso
                                            maps:is_key(string:lowercase(al_str(al_car(H))), Etraits))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Collect all impls of effect-parameterized traits and index non-effect concrete impls for mixed constraints.
% local
xan_t18b_collect_impls(Forms, St) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(true, St);
        false -> case al_truthy(xan_t18b_impl_of_etrait_p(al_car(Forms), al_at(St, 0))) of
            true -> xan_let_ok(
                (st2(
                    case al_truthy(xan_t15_pimpl_p(al_car(Forms))) of
                        true -> xan_t18b_add_pimpl(al_car(Forms), St);
                        false -> xan_t18b_add_cimpl(al_car(Forms), St)
                    end
                ))(),
                xan_t18b_collect_impls(al_cdr(Forms), st2)
            );
            false -> case (al_pairp(al_car(Forms)) andalso
                (al_car(al_car(Forms)) =:= impl) andalso
                al_truthy(xan_proper_list_p(al_car(Forms))) andalso
                (not al_truthy(xan_t15_pimpl_p(al_car(Forms)))) andalso
                al_pairp(al_car(al_cdr(al_car(Forms)))) andalso
                is_atom(al_car(al_car(al_cdr(al_car(Forms))))) andalso
                al_pairp(al_cdr(al_car(al_cdr(al_car(Forms)))))) of
                true -> H = al_car(al_cdr(al_car(Forms))),
                Tn = string:lowercase(al_str(al_car(H))),
                K = format_sexp(al_cdr(H)),
                xan_t18b_collect_impls(
                    al_cdr(Forms),
                    al_vec([
                        al_at(St, 0),
                        al_at(St, 1),
                        al_at(St, 2),
                        al_at(St, 3),
                        al_at(St, 4),
                        al_put(al_at(St, 5), Tn, al_cons(K, al_map_get_or(al_at(St, 5), Tn, nil))),
                        al_at(St, 6),
                        al_at(St, 7)
                    ])
                );
                false -> xan_t18b_collect_impls(al_cdr(Forms), St)
            end
        end
    end.

%% First elements of a list of lists.
% local
xan_t18b_map_car(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> al_cons(al_car(al_car(Xs)), xan_t18b_map_car(al_cdr(Xs)))
    end.

%% Two impl target patterns unify (ignoring effect arguments, per Rule 11).
% local
% -spec xan_t18b_unify_pos(any(), any(), any(), any()) -> boolean().
xan_t18b_unify_pos(P, Q, Vp, Vq) ->
    case (is_atom(P) andalso
        (not (P =:= nil orelse P =:= [])) andalso
        (not al_null(member(al_str(P), Vp)))) of
        true -> true;
        false -> case (is_atom(Q) andalso
            (not (Q =:= nil orelse Q =:= [])) andalso
            (not al_null(member(al_str(Q), Vq)))) of
            true -> true;
            false -> case ((is_list(P) andalso P =/= []) andalso
                (is_list(Q) andalso Q =/= []) andalso
                (al_car(P) =:= al_car(Q)) andalso
                (xan_proper_list_len(P) =:= xan_proper_list_len(Q))) of
                true -> xan_t18b_unify_list(al_cdr(P), al_cdr(Q), Vp, Vq);
                false -> (format_sexp(P) =:= format_sexp(Q))
            end
        end
    end.

%% Apply `xan-t18b-unify-pos` across equal-length pattern lists.
% local
% -spec xan_t18b_unify_list(any(), any(), any(), any()) -> boolean().
xan_t18b_unify_list(Ps, Qs, Vp, Vq) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> true;
        false -> case al_truthy(xan_t18b_unify_pos(al_car(Ps), al_car(Qs), Vp, Vq)) of
            true -> xan_t18b_unify_list(al_cdr(Ps), al_cdr(Qs), Vp, Vq);
            false -> nil
        end
    end.

%% Coherence check (Rule 11): no two impls of one effect trait may have unifying target tuples (effects excluded).
% local
xan_t18b_chk_overlap(Tns, St) ->
    case (Tns =:= nil orelse Tns =:= []) of
        true -> [true];
        false ->
            Tn = al_car(Tns),
            CPats = xan_t18b_inst_pats(al_map_get_or(al_at(St, 2), Tn, nil), nil),
            PPats = xan_t18b_pimpl_pats(al_map_get_or(al_at(St, 3), Tn, nil), nil),
            Bad = xan_t18b_first_overlap(xan_append_fast(CPats, PPats)),
            case (Bad =:= nil orelse Bad =:= []) of
                true -> xan_t18b_chk_overlap(al_cdr(Tns), St);
                false -> al_cons(nil, ("Impl error: overlapping impls of trait " ++ Tn ++ " for " ++ Bad))
            end
    end.

%% Extract `(tuple . nil)` pairs for concrete instances.
% local
xan_t18b_inst_pats(Is, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Acc;
        false -> case (al_at(al_car(Is), 5) =:= concrete) of
            true -> xan_t18b_inst_pats(al_cdr(Is), al_cons([al_at(al_car(Is), 1)], Acc));
            false -> xan_t18b_inst_pats(al_cdr(Is), Acc)
        end
    end.

%% Extract `(pats . vars)` pairs for parameterized impls.
% local
xan_t18b_pimpl_pats(Pis, Acc) ->
    case (Pis =:= nil orelse Pis =:= []) of
        true -> Acc;
        false ->
            xan_t18b_pimpl_pats(
                al_cdr(Pis),
                al_cons(al_cons(al_at(al_car(Pis), 4), xan_t18b_map_car(al_at(al_car(Pis), 1))), Acc)
            )
    end.

%% First overlapping pair of `(pats . vars)` entries, formatted as `(<t1>) and (<t2>)`.
% local
xan_t18b_first_overlap(Pats) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> nil;
        false ->
            Hit = xan_t18b_overlap_with(al_car(Pats), al_cdr(Pats)),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xan_t18b_first_overlap(al_cdr(Pats));
                false -> Hit
            end
    end.

%% Check one pattern against all later patterns.
% local
xan_t18b_overlap_with(P, Qs) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true -> nil;
        false -> case al_truthy(xan_t18b_unify_list(al_car(P), al_car(al_car(Qs)), al_cdr(P), al_cdr(al_car(Qs)))) of
            true -> ("(" ++ xan_t18b_tuple_text(al_car(P)) ++ ") and (" ++ xan_t18b_tuple_text(al_car(al_car(Qs))) ++ ")");
            false -> xan_t18b_overlap_with(P, al_cdr(Qs))
        end
    end.

%% Look up an instance of effect trait `tn` at exact concrete type tuple `tup`, or nil.
% -spec xan_t18b_find_inst(string(), any(), any()) -> any().
xan_t18b_find_inst(Tn, Tup, St) ->
    xan_t18b_find_inst_loop(al_map_get_or(al_at(St, 2), Tn, nil), format_sexp(Tup)).

%% Loop helper of `xan-t18b-find-inst`.
% local
% -spec xan_t18b_find_inst_loop(any(), string()) -> any().
xan_t18b_find_inst_loop(Is, K) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case (format_sexp(al_at(al_car(Is), 1)) =:= K) of
            true -> al_car(Is);
            false -> xan_t18b_find_inst_loop(al_cdr(Is), K)
        end
    end.

%% Check whether a concrete tuple `tup` satisfies plain trait `tn` in `other-impls`.
% local
% -spec xan_t18b_other_impl_p(string(), any(), any()) -> boolean().
xan_t18b_other_impl_p(Tn, Tup, St) ->
    (not al_null(member(format_sexp(Tup), al_map_get_or(al_at(St, 5), Tn, nil)))).

%% True when every variable in `vars` is bound in `bm`.
% local
% -spec xan_t18b_all_bound(any(), any()) -> boolean().
xan_t18b_all_bound(Vars, Bm) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Vars), Bm) of
            true -> xan_t18b_all_bound(al_cdr(Vars), Bm);
            false -> nil
        end
    end.

%% Substitute `bm` across a list of types.
% local
xan_t18b_tsubst_list(Xs, Bm) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Xs;
        false -> al_cons(xan_t15_tsubst(al_car(Xs), Bm), xan_t18b_tsubst_list(al_cdr(Xs), Bm))
    end.

%% Bind or variance-check effect arguments `eas` against concrete instance effects `ieffs` of trait `tr`.
%% Returns `(cons ok updated-em)` or `(cons nil (vec tn ty-text ep actual-str req-str var-name))`.
% local
% -spec xan_t18b_match_eff_args(any(), any(), any(), any(), any(), any(), string(), string()) -> any().
xan_t18b_match_eff_args(Eas, Ieffs, Eps, Varmap, Em, IepSet, Tn, Ty) ->
    case ((Eas =:= nil orelse Eas =:= []) orelse
        (Ieffs =:= nil orelse Ieffs =:= []) orelse
        (Eps =:= nil orelse Eps =:= [])) of
        true -> al_cons(true, Em);
        false -> Ea = al_car(Eas),
        Actual = al_car(Ieffs),
        Ep = al_car(Eps),
        case (al_truthy(xan_eff_var_p(Ea)) andalso
            (not al_null(member(string:lowercase(al_str(Ea)), IepSet)))) of
            true ->
                Ev = string:lowercase(al_str(Ea)),
                U = xan_t18b_eff_union(al_map_get_or(Em, Ev, nil), Actual),
                xan_t18b_match_eff_args(
                    al_cdr(Eas),
                    al_cdr(Ieffs),
                    al_cdr(Eps),
                    Varmap,
                    al_put(Em, Ev, U),
                    IepSet,
                    Tn,
                    Ty
                );
            false ->
                Nr = xan_t18b_eff_norm(Ea, #{}, nil),
                case (al_truthy(al_car(Nr)) andalso
                    al_truthy(xan_t18b_eff_compat_p(maps:get(Ep, Varmap, nil), Actual, al_cdr(Nr)))) of
                    true -> xan_t18b_match_eff_args(al_cdr(Eas), al_cdr(Ieffs), al_cdr(Eps), Varmap, Em, IepSet, Tn, Ty);
                    false ->
                        al_cons(nil, al_vec([
    Tn,
    Ty,
    Ep,
    xan_t18b_eff_fmt(Actual),
    xan_t18b_eff_fmt(
        case al_truthy(al_car(Nr)) of
            true -> al_cdr(Nr);
            false -> nil
        end
    ),
    xan_t18b_var_name(maps:get(Ep, Varmap, nil))
]))
                end
        end
    end.

%% Check shorthand bounds `tdecls` and `:where` constraints `wcs` of a parameterized impl under `bm`, returning `(cons ok em)`.
% local
xan_t18b_pimpl_check_cs(Wcs, Bm, Em, Ieps, St) ->
    case (Wcs =:= nil orelse Wcs =:= []) of
        true -> al_cons(true, Em);
        false ->
            C = al_car(Wcs),
            case (not ((is_list(C) andalso C =/= []) andalso is_atom(al_car(C)))) of
                true -> [nil];
                false -> case maps:is_key(string:lowercase(al_str(al_car(C))), al_at(St, 0)) of
                    true -> Tn2 = string:lowercase(al_str(al_car(C))),
                    Tr2 = maps:get(Tn2, al_at(St, 0), nil),
                    N2 = xan_proper_list_len(al_at(Tr2, 1)),
                    M2 = xan_proper_list_len(al_at(Tr2, 2)),
                    Tup2 = xan_t18b_tsubst_list(xan_t15_taken(al_cdr(C), N2), Bm),
                    Ea2 = xan_t18b_pad_effs(xan_t15_dropn(al_cdr(C), N2), M2),
                    Inst2 = xan_t18b_find_inst(Tn2, Tup2, St),
                    case (Inst2 =:= nil orelse Inst2 =:= []) of
                        true -> [nil];
                        false ->
                            Mr = xan_t18b_match_eff_args(
                                Ea2,
                                al_at(Inst2, 2),
                                al_at(Tr2, 2),
                                al_at(Tr2, 3),
                                Em,
                                Ieps,
                                Tn2,
                                xan_t18b_tuple_text(Tup2)
                            ),
                            case al_null(al_car(Mr)) of
                                true -> [nil];
                                false -> xan_t18b_pimpl_check_cs(al_cdr(Wcs), Bm, al_cdr(Mr), Ieps, St)
                            end
                    end;
                    false -> Tn2_1 = string:lowercase(al_str(al_car(C))),
                    Tup2_1 = xan_t18b_tsubst_list(al_cdr(C), Bm),
                    case al_truthy(xan_t18b_other_impl_p(Tn2_1, Tup2_1, St)) of
                        true -> xan_t18b_pimpl_check_cs(al_cdr(Wcs), Bm, Em, Ieps, St);
                        false -> [nil]
                    end
                end
            end
    end.

%% Check legacy single-parameter shorthand bounds in `tdecls`.
% local
% -spec xan_t18b_pimpl_shorthand_ok(any(), any(), any()) -> boolean().
xan_t18b_pimpl_shorthand_ok(Tdecls, Bm, St) ->
    case (Tdecls =:= nil orelse Tdecls =:= []) of
        true -> true;
        false -> case al_truthy(xan_t18b_has_all_other(al_cdr(al_car(Tdecls)), maps:get(al_car(al_car(Tdecls)), Bm, nil), St)) of
            true -> xan_t18b_pimpl_shorthand_ok(al_cdr(Tdecls), Bm, St);
            false -> nil
        end
    end.

%% True when type `ty` implements every plain trait in `trs`.
% local
% -spec xan_t18b_has_all_other(any(), any(), any()) -> boolean().
xan_t18b_has_all_other(Trs, Ty, St) ->
    case (Trs =:= nil orelse Trs =:= []) of
        true -> true;
        false -> case al_truthy(xan_t18b_other_impl_p(string:lowercase(al_car(Trs)), [Ty], St)) of
            true -> xan_t18b_has_all_other(al_cdr(Trs), Ty, St);
            false -> nil
        end
    end.

%% Try instantiating parameterized impl `pi` at concrete tuple `tup`; returns concrete instance vec or nil.
% local
xan_t18b_pimpl_try(Pi, Tup, St) ->
    Vars = xan_t18b_map_car(al_at(Pi, 1)),
    M = xan_t15_match_list(al_at(Pi, 4), Tup, Vars, #{}, #{}),
    case (al_null(al_car(M)) orelse
        (not al_truthy(xan_t18b_all_bound(Vars, al_cdr(M)))) orelse
        (not al_truthy(xan_t18b_pimpl_shorthand_ok(al_at(Pi, 1), al_cdr(M), St)))) of
        true -> nil;
        false ->
            Cr = xan_t18b_pimpl_check_cs(al_at(Pi, 3), al_cdr(M), #{}, al_at(Pi, 2), St),
            case al_null(al_car(Cr)) of
                true -> nil;
                false ->
                    Em = al_cdr(Cr),
                    Nr = xan_t18b_norm_eff_list(al_at(Pi, 5), Em, nil, nil),
                    case al_null(al_car(Nr)) of
                        true -> nil;
                        false ->
                            Tr = maps:get(al_at(Pi, 0), al_at(St, 0), nil),
                            Ty = xan_t18b_tuple_text(Tup),
                            Sdefs = xan_t18b_subst_defs(maps:keys(al_at(Pi, 6)), al_at(Pi, 6), al_cdr(M), Em, #{}),
                            Sbinds = xan_t18b_subst_binds(maps:keys(al_at(Pi, 7)), al_at(Pi, 7), al_cdr(M), #{}),
                            Imp = xan_t18b_impure_info(Tr, Ty, al_cdr(Nr)),
                            al_vec([al_at(Pi, 0), Tup, al_cdr(Nr), Sdefs, Sbinds, param, (Imp =:= nil orelse Imp =:= []), Imp])
                    end
            end
    end.

%% Substitute type bindings `bm` and effect bindings `em` into every member def map entry.
% local
xan_t18b_subst_defs(Ks, Defs, Bm, Em, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xan_t18b_subst_defs(
                al_cdr(Ks),
                Defs,
                Bm,
                Em,
                al_put(Acc, al_car(Ks), xan_t18b_subst_def(maps:get(al_car(Ks), Defs, nil), Bm, Em))
            )
    end.

%% Substitute type bindings `bm` into associated-type binding map entries.
% local
xan_t18b_subst_binds(Ks, Binds, Bm, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xan_t18b_subst_binds(
                al_cdr(Ks),
                Binds,
                Bm,
                al_put(Acc, al_car(Ks), xan_t15_tsubst(maps:get(al_car(Ks), Binds, nil), Bm))
            )
    end.

%% Add instance `inst` to `st` if not already present.
% local
xan_t18b_add_inst(Inst, St) ->
    case ((Inst =:= nil orelse Inst =:= []) orelse
        (not al_null(xan_t18b_find_inst(al_at(Inst, 0), al_at(Inst, 1), St)))) of
        true -> St;
        false ->
            al_vec([
                al_at(St, 0),
                al_at(St, 1),
                al_put(al_at(St, 2), al_at(Inst, 0), xan_append_fast(al_map_get_or(al_at(St, 2), al_at(Inst, 0), nil), [Inst])),
                al_at(St, 3),
                al_at(St, 4),
                al_at(St, 5),
                al_at(St, 6),
                al_at(St, 7)
            ])
    end.

%% Collect closed type annotations from defs and impl targets as demand for parameterized impls.
% local
xan_t18b_demand(Forms, St, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> xan_t18b_demand_insts(maps:keys(al_at(St, 2)), St, Acc);
        false -> case (al_pairp(al_car(Forms)) andalso
            al_truthy(xan_def_head_p(al_car(al_car(Forms)))) andalso
            al_truthy(xan_proper_list_p(al_car(Forms))) andalso
            (xan_proper_list_len(al_car(Forms)) >= 4) andalso
            is_atom(al_car(al_cdr(al_car(Forms))))) of
            true -> D = al_car(Forms),
            Rest0 = al_cdr(al_cdr(al_cdr(D))),
            Rt = case ((is_list(Rest0) andalso Rest0 =/= []) andalso
                al_truthy(xan_arrow_sym_p(al_car(Rest0))) andalso
                al_pairp(al_cdr(Rest0))) of
                true -> [al_car(al_cdr(Rest0))];
                false -> nil
            end,
            xan_t18b_demand(
                al_cdr(Forms),
                St,
                xan_t18b_subterms(xan_append_fast(xan_t18b_param_tys(al_nth(2, D), nil), Rt), Acc)
            );
            false -> xan_t18b_demand(al_cdr(Forms), St, Acc)
        end
    end.

%% Add concrete instance tuple types to the demand list.
% local
xan_t18b_demand_insts(Tns, St, Acc) ->
    case (Tns =:= nil orelse Tns =:= []) of
        true -> Acc;
        false ->
            xan_t18b_demand_insts(
                al_cdr(Tns),
                St,
                xan_t18b_demand_inst_list(maps:get(al_car(Tns), al_at(St, 2), nil), Acc)
            )
    end.

%% Add each instance's tuple types to demand.
% local
xan_t18b_demand_inst_list(Is, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Acc;
        false -> xan_t18b_demand_inst_list(al_cdr(Is), xan_t18b_subterms(al_at(al_car(Is), 1), Acc))
    end.

%% Extract key-deduplicated type subterms from a type stack.
% local
xan_t18b_subterms(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> case (al_pairp(al_car(Stk)) andalso
            al_truthy(xan_proper_list_p(al_car(Stk))) andalso
            is_atom(al_car(al_car(Stk)))) of
            true -> xan_t18b_subterms(
                xan_append_fast(al_cdr(al_car(Stk)), al_cdr(Stk)),
                xan_t18b_add_ty(al_car(Stk), Acc)
            );
            false -> case (is_atom(al_car(Stk)) andalso
                (not al_null(al_car(Stk))) andalso
                (not al_truthy(xan_t15_kw_p(al_car(Stk)))) andalso
                (not al_truthy(xan_sym_bang_p(al_car(Stk))))) of
                true -> xan_t18b_subterms(al_cdr(Stk), xan_t18b_add_ty(al_car(Stk), Acc));
                false -> xan_t18b_subterms(al_cdr(Stk), Acc)
            end
        end
    end.

%% Add `ty` to `acc` if its key is absent.
% local
xan_t18b_add_ty(Ty, Acc) ->
    case al_truthy(xan_t18b_ty_mem(format_sexp(Ty), Acc)) of
        true -> Acc;
        false -> al_cons(Ty, Acc)
    end.

%% True when key `k` matches some type in `tys`.
% local
% -spec xan_t18b_ty_mem(string(), any()) -> boolean().
xan_t18b_ty_mem(K, Tys) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> nil;
        false -> case (format_sexp(al_car(Tys)) =:= K) of
            true -> true;
            false -> xan_t18b_ty_mem(K, al_cdr(Tys))
        end
    end.

%% Run bounded fixpoint instantiation of parameterized impls against demanded types.
% local
% -spec xan_t18b_inst_fix(any(), any(), integer()) -> any().
xan_t18b_inst_fix(Dem, St, Fuel) ->
    case (Fuel =< 0) of
        true -> St;
        false ->
            St2 = xan_t18b_inst_round(maps:keys(al_at(St, 3)), Dem, St),
            case (xan_t18b_inst_count(maps:keys(al_at(St2, 2)), St2, 0) =:= xan_t18b_inst_count(maps:keys(al_at(St, 2)), St, 0)) of
                true -> St2;
                false -> xan_t18b_inst_fix(Dem, St2, al_wrap((Fuel - 1)))
            end
    end.

%% Count total concrete instances in `st`.
% local
% -spec xan_t18b_inst_count(any(), any(), integer()) -> integer().
xan_t18b_inst_count(Tns, St, N) ->
    case (Tns =:= nil orelse Tns =:= []) of
        true -> N;
        false ->
            xan_t18b_inst_count(
                al_cdr(Tns),
                St,
                al_wrap((N + xan_proper_list_len(maps:get(al_car(Tns), al_at(St, 2), nil))))
            )
    end.

%% One round trying every parameterized impl over matching demanded tuples.
% local
xan_t18b_inst_round(Tns, Dem, St) ->
    case (Tns =:= nil orelse Tns =:= []) of
        true -> St;
        false ->
            xan_t18b_inst_round(
                al_cdr(Tns),
                Dem,
                xan_t18b_inst_pimpls(maps:get(al_car(Tns), al_at(St, 3), nil), Dem, St)
            )
    end.

%% Try each parameterized impl in `pis`.
% local
xan_t18b_inst_pimpls(Pis, Dem, St) ->
    case (Pis =:= nil orelse Pis =:= []) of
        true -> St;
        false ->
            xan_t18b_inst_pimpls(
                al_cdr(Pis),
                Dem,
                xan_t18b_inst_tuples(
                    al_car(Pis),
                    xan_t18b_pimpl_cands(al_at(al_car(Pis), 4), xan_t18b_map_car(al_at(al_car(Pis), 1)), Dem),
                    St
                )
            )
    end.

%% Candidate tuples for parameterized impl patterns from demanded types.
% local
xan_t18b_pimpl_cands(Pats, Vars, Dem) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> [nil];
        false ->
            xan_t18b_cross(
                xan_t18b_pos_cands(al_car(Pats), Vars, Dem, nil),
                xan_t18b_pimpl_cands(al_cdr(Pats), Vars, Dem),
                nil
            )
    end.

%% Demanded types matching one pattern position.
% local
xan_t18b_pos_cands(P, Vars, Dem, Acc) ->
    case (Dem =:= nil orelse Dem =:= []) of
        true -> Acc;
        false -> case al_truthy(al_car(xan_t15_match(P, al_car(Dem), Vars, #{}, #{}))) of
            true -> xan_t18b_pos_cands(P, Vars, al_cdr(Dem), al_cons(al_car(Dem), Acc));
            false -> xan_t18b_pos_cands(P, Vars, al_cdr(Dem), Acc)
        end
    end.

%% Bounded Cartesian product.
% local
xan_t18b_cross(Xs, Rest, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (xan_proper_list_len(Acc) > 256)) of
        true -> Acc;
        false -> xan_t18b_cross(al_cdr(Xs), Rest, xan_append_fast(xan_t18b_cons_each(al_car(Xs), Rest, nil), Acc))
    end.

%% Prefix `x` onto each tuple in `ts`.
% local
xan_t18b_cons_each(X, Ts, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Acc;
        false -> xan_t18b_cons_each(X, al_cdr(Ts), al_cons(al_cons(X, al_car(Ts)), Acc))
    end.

%% Try `pi` on every candidate tuple in `tuples`.
% local
xan_t18b_inst_tuples(Pi, Tuples, St) ->
    case (Tuples =:= nil orelse Tuples =:= []) of
        true -> St;
        false ->
            xan_t18b_inst_tuples(
                Pi,
                al_cdr(Tuples),
                xan_t18b_add_inst(xan_t18b_pimpl_try(Pi, al_car(Tuples), St), St)
            )
    end.

%% Try serving an on-demand missing instance `(tn . tup)` from parameterized impls.
% local
xan_t18b_serve_need(Need, St) ->
    xan_t18b_serve_loop(al_map_get_or(al_at(St, 3), al_car(Need), nil), al_cdr(Need), St).

%% Loop helper of `xan-t18b-serve-need`.
% local
xan_t18b_serve_loop(Pis, Tup, St) ->
    case (Pis =:= nil orelse Pis =:= []) of
        true -> nil;
        false -> I = xan_t18b_pimpl_try(al_car(Pis), Tup, St),
        case (I =:= nil orelse I =:= []) of
            true -> xan_t18b_serve_loop(al_cdr(Pis), Tup, St);
            false -> I
        end
    end.

%% Split generic header `(g ... [:where c ...])` into `#(name tvars geps cs)`.
% local
xan_t18b_parse_gen_hdr(Hdr) ->
    G = string:lowercase(al_str(al_car(Hdr))),
    Sw = xan_t15_split_where(al_cdr(Hdr), nil),
    xan_t18b_split_gen_pre(
        al_car(Sw),
        G,
        nil,
        nil,
        case (al_cdr(Sw) =:= none) of
            true -> nil;
            false -> al_cdr(Sw)
        end
    ).

%% Partition generic pre-`:where` params into type vars, shorthand constraints, and effect vars.
% local
% -spec xan_t18b_split_gen_pre(any(), string(), any(), any(), any()) -> any().
xan_t18b_split_gen_pre(Ps, G, Tvs, Eps, Cs) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> al_vec([G, lists:reverse(Tvs), lists:reverse(Eps), Cs]);
        false -> case al_truthy(xan_sym_bang_p(al_car(Ps))) of
            true -> xan_t18b_split_gen_pre(al_cdr(Ps), G, Tvs, al_cons(string:lowercase(al_str(al_car(Ps))), Eps), Cs);
            false -> case (al_pairp(al_car(Ps)) andalso is_atom(al_car(al_car(Ps)))) of
                true -> xan_t18b_split_gen_pre(
                    al_cdr(Ps),
                    G,
                    al_cons(al_str(al_car(al_car(Ps))), Tvs),
                    Eps,
                    xan_t18b_shorthand_cs(al_cdr(al_car(Ps)), al_car(al_car(Ps)), Cs)
                );
                false -> case (is_atom(al_car(Ps)) andalso (not al_null(al_car(Ps)))) of
                    true -> xan_t18b_split_gen_pre(al_cdr(Ps), G, al_cons(al_str(al_car(Ps)), Tvs), Eps, Cs);
                    false -> xan_t18b_split_gen_pre(al_cdr(Ps), G, Tvs, Eps, Cs)
                end
            end
        end
    end.

%% Expand `(a T1 T2)` into `(T1 a)` and `(T2 a)` constraints.
% local
xan_t18b_shorthand_cs(Trs, V, Cs) ->
    case (not (is_list(Trs) andalso Trs =/= [])) of
        true -> Cs;
        false -> xan_t18b_shorthand_cs(al_cdr(Trs), V, al_cons([al_car(Trs), V], Cs))
    end.

%% True when constraint list `cs` mentions at least one trait in `etraits`.
% local
% -spec xan_t18b_cs_uses_etrait_p(any(), any()) -> boolean().
xan_t18b_cs_uses_etrait_p(Cs, Etraits) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Cs)) andalso
            is_atom(al_car(al_car(Cs))) andalso
            maps:is_key(string:lowercase(al_str(al_car(al_car(Cs)))), Etraits)) of
            true -> true;
            false -> xan_t18b_cs_uses_etrait_p(al_cdr(Cs), Etraits)
        end
    end.

%% Validate every constraint of an effect-trait constrained generic `g`.
% local
% -spec xan_t18b_chk_gen_cs(any(), any(), any(), string()) -> any().
xan_t18b_chk_gen_cs(Cs, Geps, St, G) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> [true];
        false -> case (not (al_pairp(al_car(Cs)) andalso
            al_truthy(xan_proper_list_p(al_car(Cs))) andalso
            is_atom(al_car(al_car(Cs))))) of
            true -> al_cons(nil, ("Type error: malformed constraint in " ++ G));
            false -> case (al_car(al_car(Cs)) =:= '=') of
                true -> case ((xan_proper_list_len(al_car(Cs)) =:= 3) andalso
                    al_pairp(al_car(al_cdr(al_car(Cs)))) andalso
                    is_atom(al_car(al_car(al_cdr(al_car(Cs))))) andalso
                    maps:is_key(al_str(al_car(al_car(al_cdr(al_car(Cs))))), al_at(St, 6))) of
                    true -> xan_t18b_chk_gen_cs(al_cdr(Cs), Geps, St, G);
                    false -> al_cons(nil, ("Type error: malformed equality constraint in " ++ G))
                end;
                false -> case maps:is_key(string:lowercase(al_str(al_car(al_car(Cs)))), al_at(St, 0)) of
                    true -> Tn = string:lowercase(al_str(al_car(al_car(Cs)))),
                    Tr = maps:get(Tn, al_at(St, 0), nil),
                    N = xan_proper_list_len(al_at(Tr, 1)),
                    M = xan_proper_list_len(al_at(Tr, 2)),
                    Argc = xan_proper_list_len(al_cdr(al_car(Cs))),
                    case ((Argc < N) orelse (Argc > al_wrap((N + M)))) of
                        true -> al_cons(nil, ("Type error: trait " ++ Tn ++ " expects " ++ al_str(N) ++ " type arguments, got " ++ al_str(Argc)));
                        false -> Ea = xan_t15_dropn(al_cdr(al_car(Cs)), N),
                        Bad = xan_t18b_first_undecl_eff(Ea, Geps),
                        case (not (Bad =:= nil orelse Bad =:= [])) of
                            true -> al_cons(nil, ("Type error: undeclared effect variable " ++ Bad ++ " in :where of " ++ G));
                            false -> xan_t18b_chk_gen_cs(al_cdr(Cs), Geps, St, G)
                        end
                    end;
                    false -> xan_t18b_chk_gen_cs(al_cdr(Cs), Geps, St, G)
                end
            end
        end
    end.

%% Solve a constraint list over all instances (pure and impure), returning a list of `#(tm em imp)` solutions.
% local
xan_t18b_solve_cs(Cs, Tvars, Geps, Sols, St) ->
    case ((Sols =:= nil orelse Sols =:= []) orelse (Cs =:= nil orelse Cs =:= [])) of
        true -> Sols;
        false -> case (xan_proper_list_len(Sols) > 64) of
            true -> Sols;
            false -> xan_t18b_solve_cs(
                al_cdr(Cs),
                Tvars,
                Geps,
                xan_t18b_solve_one(al_car(Cs), Tvars, Geps, Sols, St, nil),
                St
            )
        end
    end.

%% Extend every partial solution by one constraint `c`.
% local
xan_t18b_solve_one(C, Tvars, Geps, Sols, St, Acc) ->
    case (Sols =:= nil orelse Sols =:= []) of
        true -> Acc;
        false ->
            xan_t18b_solve_one(
                C,
                Tvars,
                Geps,
                al_cdr(Sols),
                St,
                xan_append_fast(xan_t18b_ext_sol(C, Tvars, Geps, al_car(Sols), St), Acc)
            )
    end.

%% All extensions of one partial solution `#(tm em imp)` by constraint `c`.
% local
xan_t18b_ext_sol(C, Tvars, Geps, Sol, St) ->
    Tn = string:lowercase(al_str(al_car(C))),
    Tm = al_at(Sol, 0),
    Em = al_at(Sol, 1),
    Imp = al_at(Sol, 2),
    case (al_car(C) =:= '=') of
        true -> A = xan_t18b_norm_proj(xan_t15_tsubst(al_car(al_cdr(C)), Tm), St),
        B = xan_t18b_norm_proj(xan_t15_tsubst(al_nth(2, C), Tm), St),
        case (al_truthy(al_car(A)) andalso
            al_truthy(al_car(B)) andalso
            (format_sexp(al_cdr(A)) =:= format_sexp(al_cdr(B)))) of
            true -> [Sol];
            false -> nil
        end;
        false -> case maps:is_key(Tn, al_at(St, 0)) of
            true -> Tr = maps:get(Tn, al_at(St, 0), nil),
            N = xan_proper_list_len(al_at(Tr, 1)),
            M = xan_proper_list_len(al_at(Tr, 2)),
            Targs = xan_t15_taken(al_cdr(C), N),
            Eargs = xan_t18b_pad_effs(xan_t15_dropn(al_cdr(C), N), M),
            xan_t18b_ext_etrait(
                Tr,
                Targs,
                Eargs,
                Tvars,
                Geps,
                Tm,
                Em,
                Imp,
                al_map_get_or(al_at(St, 2), Tn, nil),
                nil
            );
            false -> Tup = xan_t18b_tsubst_list(al_cdr(C), Tm),
            case al_truthy(xan_t18b_other_impl_p(Tn, Tup, St)) of
                true -> [Sol];
                false -> nil
            end
        end
    end.

%% Extend a solution over every instance of effect trait `tr` matching `targs` and `eargs`.
% local
xan_t18b_ext_etrait(Tr, Targs, Eargs, Tvars, Geps, Tm, Em, Imp, Is, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Acc;
        false ->
            Inst = al_car(Is),
            M = xan_t15_match_list(Targs, al_at(Inst, 1), Tvars, Tm, #{}),
            case al_null(al_car(M)) of
                true -> xan_t18b_ext_etrait(Tr, Targs, Eargs, Tvars, Geps, Tm, Em, Imp, al_cdr(Is), Acc);
                false ->
                    Er = xan_t18b_match_eff_args(
                        Eargs,
                        al_at(Inst, 2),
                        al_at(Tr, 2),
                        al_at(Tr, 3),
                        Em,
                        Geps,
                        al_at(Tr, 0),
                        xan_t18b_tuple_text(al_at(Inst, 1))
                    ),
                    case al_null(al_car(Er)) of
                        true -> xan_t18b_ext_etrait(Tr, Targs, Eargs, Tvars, Geps, Tm, Em, Imp, al_cdr(Is), Acc);
                        false ->
                            Imp2 = case (not (Imp =:= nil orelse Imp =:= [])) of
                                true -> Imp;
                                false -> al_at(Inst, 7)
                            end,
                            xan_t18b_ext_etrait(
                                Tr,
                                Targs,
                                Eargs,
                                Tvars,
                                Geps,
                                Tm,
                                Em,
                                Imp,
                                al_cdr(Is),
                                al_cons(al_vec([al_cdr(M), al_cdr(Er), Imp2]), Acc)
                            )
                    end
            end
    end.

%% Normalize an associated-type projection `(Assoc T ...)` through the effect-trait instance table.
% local
xan_t18b_norm_proj(Ty, St) ->
    case (not (is_list(Ty) andalso Ty =/= [])) of
        true -> al_cons(true, Ty);
        false -> case (al_car(Ty) =:= quote) of
            true -> al_cons(true, Ty);
            false -> case (is_atom(al_car(Ty)) andalso maps:is_key(al_str(al_car(Ty)), al_at(St, 6))) of
                true -> An = al_str(al_car(Ty)),
                Tn = maps:get(An, al_at(St, 6), nil),
                Inst = xan_t18b_find_inst(Tn, al_cdr(Ty), St),
                case (Inst =:= nil orelse Inst =:= []) of
                    true -> al_cons(nil, ("Type error: projection (" ++ An ++ " " ++ xan_t18b_tuple_text(al_cdr(Ty)) ++ ") has no impl"));
                    false -> al_cons(true, al_map_get_or(al_at(Inst, 4), An, nil))
                end;
                false -> al_cons(true, Ty)
            end
        end
    end.

%% Collect constrained type variables appearing in `cs`.
% local
xan_t18b_cs_vars(Cs, Tvars, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Acc;
        false -> xan_t18b_cs_vars(al_cdr(Cs), Tvars, xan_t18b_vars_in([al_car(Cs)], Tvars, Acc))
    end.

%% Collect variables from `tvars` occurring in `stk`.
% local
xan_t18b_vars_in(Stk, Tvars, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> case al_pairp(al_car(Stk)) of
            true -> xan_t18b_vars_in([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Tvars, Acc);
            false -> case (is_atom(al_car(Stk)) andalso
                (not al_null(al_car(Stk))) andalso
                (not al_null(member(al_str(al_car(Stk)), Tvars))) andalso
                al_null(member(al_str(al_car(Stk)), Acc))) of
                true -> xan_t18b_vars_in(al_cdr(Stk), Tvars, al_cons(al_str(al_car(Stk)), Acc));
                false -> xan_t18b_vars_in(al_cdr(Stk), Tvars, Acc)
            end
        end
    end.

%% Deduplicate full solutions and mark each with `pure-p` (checking the generic's own substituted effect clause too).
% local
xan_t18b_finish_sols(Sols, Cvars, F, Geps, Acc, Seen) ->
    case (Sols =:= nil orelse Sols =:= []) of
        true -> lists:reverse(Acc);
        false ->
            S = al_car(Sols),
            Tm = al_at(S, 0),
            Em = al_at(S, 1),
            Imp = al_at(S, 2),
            case (not al_truthy(xan_t18b_all_bound(Cvars, Tm))) of
                true -> xan_t18b_finish_sols(al_cdr(Sols), Cvars, F, Geps, Acc, Seen);
                false ->
                    K = format_sexp(xan_t18b_sol_tuple(Tm, Cvars)),
                    case maps:is_key(K, Seen) of
                        true -> xan_t18b_finish_sols(al_cdr(Sols), Cvars, F, Geps, Acc, Seen);
                        false ->
                            De = xan_t18b_def_eff(F, Em, nil),
                            PureP = case (Imp =:= nil orelse Imp =:= []) of
                                true ->
                                    case al_truthy(al_car(De)) of true -> al_null(al_cdr(De)); false -> nil end;
                                false -> nil
                            end,
                            xan_t18b_finish_sols(
                                al_cdr(Sols),
                                Cvars,
                                F,
                                Geps,
                                al_cons(al_vec([Tm, Em, PureP, Imp]), Acc),
                                al_put(Seen, K, true)
                            )
                    end
            end
    end.

%% Tuple of bound types for `cvars` in order.
% local
xan_t18b_sol_tuple(Tm, Cvars) ->
    case (Cvars =:= nil orelse Cvars =:= []) of
        true -> nil;
        false -> al_cons(maps:get(al_car(Cvars), Tm, nil), xan_t18b_sol_tuple(Tm, al_cdr(Cvars)))
    end.

%% Collect and solve every constrained generic in `forms` whose constraints mention an effect trait.
% local
xan_t18b_collect_gens(Forms, St, Gens) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(true, Gens);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                al_truthy(xan_def_head_p(al_car(F))) andalso
                al_pairp(al_cdr(F)) andalso
                al_pairp(al_car(al_cdr(F))) andalso
                al_truthy(xan_proper_list_p(al_car(al_cdr(F))))) of
                true ->
                    Gh = xan_t18b_parse_gen_hdr(al_car(al_cdr(F))),
                    G = al_at(Gh, 0),
                    Tvars = al_at(Gh, 1),
                    Geps = al_at(Gh, 2),
                    Cs = al_at(Gh, 3),
                    case (not al_truthy(xan_t18b_cs_uses_etrait_p(Cs, al_at(St, 0)))) of
                        true -> xan_t18b_collect_gens(al_cdr(Forms), St, Gens);
                        false ->
                            xan_let_ok(
                                (a__c(xan_t18b_chk_gen_cs(Cs, Geps, St, G)))(),
                                begin
                                    Cvars = xan_t18b_cs_vars(Cs, Tvars, nil),
                                    Raw = xan_t18b_solve_cs(Cs, Tvars, Geps, [al_vec([#{}, #{}, nil])], St),
                                    Sols = xan_t18b_finish_sols(Raw, Cvars, F, Geps, nil, #{}),
                                    xan_t18b_collect_gens(
                                        al_cdr(Forms),
                                        St,
                                        al_put(Gens, G, al_vec([G, Tvars, Geps, Cvars, Cs, F, Sols]))
                                    )
                                end
                            )
                    end;
                false -> xan_t18b_collect_gens(al_cdr(Forms), St, Gens)
            end
    end.

%% Register struct constructor (`make-S` and module-flattened `m__make-S`) and field-accessor signatures into `sigs`.
% local
xan_t18b_struct_sigs(F, Sigs) ->
    Hdr = al_car(al_cdr(F)),
    IsP = case (is_list(Hdr) andalso Hdr =/= []) of true -> xan_proper_list_p(Hdr); false -> nil end,
    Sn = case al_truthy(IsP) of
        true -> al_car(Hdr);
        false -> Hdr
    end,
    RawTps = case al_truthy(IsP) of
        true -> al_cdr(Hdr);
        false -> nil
    end,
    Tvs = xan_t18b_struct_tvs(RawTps, nil),
    SelfTy = case al_truthy(IsP) of
        true -> Hdr;
        false -> Sn
    end,
    Fs = case (al_pairp(al_cdr(al_cdr(F))) andalso
        al_pairp(al_car(al_cdr(al_cdr(F)))) andalso
        al_pairp(al_car(al_car(al_cdr(al_cdr(F)))))) of
        true -> al_car(al_cdr(al_cdr(F)));
        false -> al_cdr(al_cdr(F))
    end,
    Ftys = xan_t18b_param_tys(Fs, nil),
    Sstr = string:lowercase(al_str(Sn)),
    Cut = xan_t9c_last_uu(Sstr, 0, 0),
    CtorSig = [Tvs, Ftys, SelfTy],
    S1 = al_put(Sigs, ("make-" ++ Sstr), CtorSig),
    S2 = case (Cut > 0) of
        true -> al_put(S1, (al_sub(Sstr, 0, Cut) ++ "make-" ++ al_sub(Sstr, Cut, al_len(Sstr))), CtorSig);
        false -> S1
    end,
    xan_t18b_struct_acc_sigs(Sstr, Tvs, SelfTy, Fs, S2).

%% Extract type-variable names (excluding effect variables) from a struct header tail.
% local
xan_t18b_struct_tvs(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (is_atom(al_car(Ps)) andalso
            (not al_null(al_car(Ps))) andalso
            (not al_truthy(xan_sym_bang_p(al_car(Ps))))) of
            true -> xan_t18b_struct_tvs(al_cdr(Ps), al_cons(al_str(al_car(Ps)), Acc));
            false -> xan_t18b_struct_tvs(al_cdr(Ps), Acc)
        end
    end.

%% Register `struct-field` accessor and `struct-with-field` updater signatures for each field.
% local
% -spec xan_t18b_struct_acc_sigs(string(), any(), any(), any(), any()) -> any().
xan_t18b_struct_acc_sigs(Sstr, Tvs, SelfTy, Fs, Sigs) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> Sigs;
        false ->
            Fl = al_car(Fs),
            case ((is_list(Fl) andalso Fl =/= []) andalso is_atom(al_car(Fl)) andalso al_pairp(al_cdr(Fl))) of
                true ->
                    Fn = string:lowercase(al_str(al_car(Fl))),
                    Ft = al_car(al_cdr(Fl)),
                    S1 = al_put(Sigs, (Sstr ++ "-" ++ Fn), [Tvs, [SelfTy], Ft]),
                    S2 = al_put(S1, (Sstr ++ "-with-" ++ Fn), [Tvs, [SelfTy, Ft], SelfTy]),
                    xan_t18b_struct_acc_sigs(Sstr, Tvs, SelfTy, al_cdr(Fs), S2);
                false -> xan_t18b_struct_acc_sigs(Sstr, Tvs, SelfTy, al_cdr(Fs), Sigs)
            end
    end.

%% Collect plain def and struct constructor/accessor signatures `(tvars ptys ret)` for local type inference.
% local
xan_t18b_collect_psigs(Forms, Gens, Sigs) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Sigs;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                ((al_car(F) =:= struct) orelse (al_car(F) =:= defstruct)) andalso
                al_truthy(xan_proper_list_p(F)) andalso
                al_pairp(al_cdr(F))) of
                true -> xan_t18b_collect_psigs(al_cdr(Forms), Gens, xan_t18b_struct_sigs(F, Sigs));
                false -> case ((is_list(F) andalso F =/= []) andalso
                    al_truthy(xan_def_head_p(al_car(F))) andalso
                    al_truthy(xan_proper_list_p(F)) andalso
                    (xan_proper_list_len(F) >= 4) andalso
                    al_truthy(xan_proper_list_p(al_nth(2, F)))) of
                    true -> Hdr = al_car(al_cdr(F)),
                    Nm = case (is_list(Hdr) andalso Hdr =/= []) of
                        true -> al_car(Hdr);
                        false -> Hdr
                    end,
                    Low = case is_atom(Nm) of
                        true -> string:lowercase(al_str(Nm));
                        false -> ""
                    end,
                    Rest0 = al_cdr(al_cdr(al_cdr(F))),
                    Rt = case ((is_list(Rest0) andalso Rest0 =/= []) andalso
                        al_truthy(xan_arrow_sym_p(al_car(Rest0))) andalso
                        al_pairp(al_cdr(Rest0))) of
                        true -> al_car(al_cdr(Rest0));
                        false -> nil
                    end,
                    xan_t18b_collect_psigs(
                        al_cdr(Forms),
                        Gens,
                        case (is_atom(Nm) andalso (not maps:is_key(Low, Gens))) of
                            true ->
                                al_put(Sigs, Low, [
                            case (is_list(Hdr) andalso Hdr =/= []) of
                                true -> al_at(xan_t18b_parse_gen_hdr(Hdr), 1);
                                false -> nil
                            end,
                            xan_t18b_param_tys(al_nth(2, F), nil),
                            Rt
                        ]);
                            false -> Sigs
                        end
                    );
                    false -> xan_t18b_collect_psigs(al_cdr(Forms), Gens, Sigs)
                end
            end
    end.

%% True when def form `f` declares a concrete capability clause (and no contracts).
% local
% -spec xan_t18b_uncontracted_eff_def_p(any()) -> boolean().
xan_t18b_uncontracted_eff_def_p(F) ->
    case (not ((is_list(F) andalso F =/= []) andalso
        al_truthy(xan_def_head_p(al_car(F))) andalso
        al_truthy(xan_proper_list_p(F)) andalso
        (xan_proper_list_len(F) >= 4))) of
        true -> nil;
        false ->
            Rest0 = al_cdr(al_cdr(al_cdr(F))),
            Rest1 = case ((is_list(Rest0) andalso Rest0 =/= []) andalso
                al_truthy(xan_arrow_sym_p(al_car(Rest0))) andalso
                al_pairp(al_cdr(Rest0))) of
                true -> al_cdr(al_cdr(Rest0));
                false -> Rest0
            end,
            case (is_list(Rest1) andalso Rest1 =/= []) of
                true ->
                    case al_truthy(xan_cap_form_p(al_car(Rest1))) of
                        true ->
                            (al_pairp(al_cdr(Rest1)) andalso (not al_truthy(xan_t18b_has_contract_p(al_cdr(Rest1)))));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True when any leading clause of a def body is `requires`, `ensures`, or `decreases`.
% local
% -spec xan_t18b_has_contract_p(any()) -> boolean().
xan_t18b_has_contract_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Xs)) andalso
            is_atom(al_car(al_car(Xs))) andalso
            al_truthy(begin
                H = string:lowercase(al_str(al_car(al_car(Xs)))),
                ((H =:= "requires") orelse (H =:= "ensures") orelse (H =:= "decreases"))
            end)) of
            true -> true;
            false -> nil
        end
    end.

%% Map lowercased top-level def names to their forms and seed requested targets (pure defs, contracted defs, laws, exprs).
% local
xan_t18b_reach_seeds(Forms, Defs, Seeds) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(Defs, Seeds);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                al_truthy(xan_def_head_p(al_car(F))) andalso
                al_pairp(al_cdr(F))) of
                true -> Hdr = al_car(al_cdr(F)),
                Nm = case (is_list(Hdr) andalso Hdr =/= []) of
                    true -> al_car(Hdr);
                    false -> Hdr
                end,
                Low = case is_atom(Nm) of
                    true -> string:lowercase(al_str(Nm));
                    false -> ""
                end,
                Defs2 = case (al_len(Low) > 0) of
                    true -> al_put(Defs, Low, F);
                    false -> Defs
                end,
                EffOnly = xan_t18b_uncontracted_eff_def_p(F),
                xan_t18b_reach_seeds(
                    al_cdr(Forms),
                    Defs2,
                    case al_truthy(EffOnly) of
                        true -> Seeds;
                        false -> al_cons(F, Seeds)
                    end
                );
                false -> case ((is_list(F) andalso F =/= []) andalso
                    al_truthy(member(al_car(F), [law, 'bidi-law', 'verify-theorem']))) of
                    true -> xan_t18b_reach_seeds(al_cdr(Forms), Defs, al_cons(F, Seeds));
                    false -> case ((is_list(F) andalso F =/= []) andalso
                        (not al_truthy(member(al_car(F), [trait, impl, struct, defstruct, data, type, export, 'export-c', 'extern-c'])))) of
                        true -> xan_t18b_reach_seeds(al_cdr(Forms), Defs, al_cons(F, Seeds));
                        false -> xan_t18b_reach_seeds(al_cdr(Forms), Defs, Seeds)
                    end
                end
            end
    end.

%% Compute conservative transitive call-graph closure of reachable top-level def names from `seeds`.
% local
xan_t18b_reach_close(Stk, Defs, Reach) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Reach;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_list(X) andalso X =/= []) of
                true -> case (al_car(X) =:= quote) of
                    true -> xan_t18b_reach_close(Rem, Defs, Reach);
                    false -> xan_t18b_reach_close([al_car(X) | al_cons(al_cdr(X), Rem)], Defs, Reach)
                end;
                false -> case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
                    true -> Low = string:lowercase(al_str(X)),
                    case (maps:is_key(Low, Defs) andalso (not maps:is_key(Low, Reach))) of
                        true -> xan_t18b_reach_close(al_cons(maps:get(Low, Defs, nil), Rem), Defs, al_put(Reach, Low, true));
                        false -> xan_t18b_reach_close(Rem, Defs, Reach)
                    end;
                    false -> xan_t18b_reach_close(Rem, Defs, Reach)
                end
            end
    end.

%% Mark initial seed def names in `reach` and close over symbol references.
% local
xan_t18b_compute_reach(Forms) ->
    Ds = xan_t18b_reach_seeds(Forms, #{}, nil),
    Defs = al_car(Ds),
    Seeds = al_cdr(Ds),
    R0 = xan_t18b_mark_seed_defs(Seeds, #{}),
    xan_t18b_reach_close(Seeds, Defs, R0).

%% Mark every seed def's lowercased name in `reach`.
% local
xan_t18b_mark_seed_defs(Seeds, Reach) ->
    case (Seeds =:= nil orelse Seeds =:= []) of
        true -> Reach;
        false ->
            F = al_car(Seeds),
            xan_t18b_mark_seed_defs(
                al_cdr(Seeds),
                case ((is_list(F) andalso F =/= []) andalso
                    al_truthy(xan_def_head_p(al_car(F))) andalso
                    al_pairp(al_cdr(F))) of
                    true ->
                        Nm = case al_pairp(al_car(al_cdr(F))) of
                            true -> al_car(al_car(al_cdr(F)));
                            false -> al_car(al_cdr(F))
                        end,
                        case is_atom(Nm) of
                            true -> al_put(Reach, string:lowercase(al_str(Nm)), true);
                            false -> Reach
                        end;
                    false -> Reach
                end
            )
    end.

%% Fail closed on any `(dyn <t>)` or `(pack-dyn <t> ...)` in any requested/reachable form (Section 10.1 verify text).
% local
xan_t18b_chk_reach_dyn(Forms, Reach, Dts) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> [true];
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                al_truthy(xan_def_head_p(al_car(F))) andalso
                al_pairp(al_cdr(F))) of
                true -> Nm = case al_pairp(al_car(al_cdr(F))) of
                    true -> al_car(al_car(al_cdr(F)));
                    false -> al_car(al_cdr(F))
                end,
                Low = case is_atom(Nm) of
                    true -> string:lowercase(al_str(Nm));
                    false -> ""
                end,
                case (not maps:is_key(Low, Reach)) of
                    true -> xan_t18b_chk_reach_dyn(al_cdr(Forms), Reach, Dts);
                    false ->
                        Hit = xan_t18b_find_dyn_work([al_cdr(al_cdr(F))], Dts),
                        case (not (Hit =:= nil orelse Hit =:= [])) of
                            true -> al_cons(nil, ("Unmodelled dyn value: (dyn " ++ Hit ++ ") in defun " ++ Low));
                            false -> xan_t18b_chk_reach_dyn(al_cdr(Forms), Reach, Dts)
                        end
                end;
                false -> case ((is_list(F) andalso F =/= []) andalso
                    al_truthy(member(al_car(F), [law, 'bidi-law', 'verify-theorem'])) andalso
                    al_pairp(al_cdr(F))) of
                    true -> Hit_1 = xan_t18b_find_dyn_work([al_cdr(al_cdr(F))], Dts),
                    case (not (Hit_1 =:= nil orelse Hit_1 =:= [])) of
                        true -> al_cons(nil, ("Unmodelled dyn value: (dyn " ++ Hit_1 ++ ") in law " ++ string:lowercase(al_str(al_car(al_cdr(F))))));
                        false -> xan_t18b_chk_reach_dyn(al_cdr(Forms), Reach, Dts)
                    end;
                    false -> case ((is_list(F) andalso F =/= []) andalso
                        (not al_truthy(member(al_car(F), [trait, impl, struct, defstruct, data, type, export, 'export-c', 'extern-c'])))) of
                        true -> Hit_2 = xan_t18b_find_dyn_work([F], Dts),
                        case (not (Hit_2 =:= nil orelse Hit_2 =:= [])) of
                            true -> al_cons(nil, ("Unmodelled dyn value: (dyn " ++ Hit_2 ++ ") in top-level"));
                            false -> xan_t18b_chk_reach_dyn(al_cdr(Forms), Reach, Dts)
                        end;
                        false -> xan_t18b_chk_reach_dyn(al_cdr(Forms), Reach, Dts)
                    end
                end
            end
    end.

%% Lowered name of an effect-trait method at concrete tuple `tup`.
% -spec xan_t18b_impl_name(string(), any(), string()) -> any().
xan_t18b_impl_name(Tn, Tup, M) ->
    al_sym(("__xt18_impl_" ++ xan_t9c_zenc(Tn) ++ "_" ++ xan_t18b_comps(Tup) ++ "_" ++ xan_t9c_zenc(M))).

%% Lowered name of an effect-trait constrained generic at solution tuple `tup`.
% -spec xan_t18b_gen_inst_name(string(), any()) -> any().
xan_t18b_gen_inst_name(G, Tup) ->
    al_sym((G ++ "__xt18_" ++ case (Tup =:= nil orelse Tup =:= []) of
    true -> "unit";
    false -> xan_t18b_comps(Tup)
end)).

%% Join z-encoded type keys of `tup` with `__`.
% local
% -spec xan_t18b_comps(any()) -> string().
xan_t18b_comps(Tup) ->
    case al_null(al_cdr(Tup)) of
        true -> xan_t9c_zenc(format_sexp(al_car(Tup)));
        false -> (xan_t9c_zenc(format_sexp(al_car(Tup))) ++ "__" ++ xan_t18b_comps(al_cdr(Tup)))
    end.

%% Format the exact Section 3.3 alien-verify diagnostic for an impure trait instance.
% local
% -spec xan_t18b_impure_err(any()) -> string().
xan_t18b_impure_err(Info) ->
    ("Impure trait instance: " ++ al_at(Info, 0) ++ " for " ++ al_at(Info, 1) ++ " binds " ++ al_at(Info, 2) ++ " to " ++ al_at(Info, 3) ++ "; only pure instances are verified").

%% Walker success/failure records: `#(ok expr ty need)`.
% local
xan_t18b_wok(E, Ty) ->
    al_vec([true, E, Ty, nil]).

% local
% -spec xan_t18b_wbad(string(), any()) -> any().
xan_t18b_wbad(Msg, Need) ->
    al_vec([nil, Msg, nil, Need]).

%% Resolve a trait method call to a pure monomorphic impl, failing closed with Section 3.3 text on impure instances.
% local
xan_t18b_res_method(Tr, Mrec, Atys, Want, St) ->
    Tps = al_at(Tr, 1),
    Ptys = xan_t18b_param_tys(al_at(Mrec, 1), nil),
    M1 = xan_t15_match_list(Ptys, Atys, Tps, #{}, al_at(St, 6)),
    M2 = case (al_truthy(al_car(M1)) andalso
        (not (Want =:= nil orelse Want =:= [])) andalso
        (not al_null(al_at(Mrec, 2)))) of
        true -> xan_t15_match(al_at(Mrec, 2), Want, Tps, al_cdr(M1), al_at(St, 6));
        false -> M1
    end,
    case al_null(al_car(M1)) of
        true -> xan_t18b_wbad(
            ("Type error: arguments of trait method " ++ al_at(Mrec, 0) ++ " do not match its declared types"),
            nil
        );
        false -> case al_null(al_car(M2)) of
            true -> xan_t18b_wbad(
                ("Type error: result of trait method " ++ al_at(Mrec, 0) ++ " does not match the expected type"),
                nil
            );
            false -> case (not al_truthy(xan_t18b_all_bound(Tps, al_cdr(M2)))) of
                true -> xan_t18b_wbad(
                    ("Type error: cannot determine type parameter of trait " ++ al_at(Tr, 0) ++ " at call to " ++ al_at(Mrec, 0)),
                    nil
                );
                false -> Tup = xan_t18b_sol_tuple(al_cdr(M2), Tps),
                Inst = xan_t18b_find_inst(al_at(Tr, 0), Tup, St),
                case (Inst =:= nil orelse Inst =:= []) of
                    true -> xan_t18b_wbad(
                        ("Type error: types (" ++ xan_t18b_tuple_text(Tup) ++ ") do not implement trait " ++ al_at(Tr, 0)),
                        al_cons(al_at(Tr, 0), Tup)
                    );
                    false -> case (not al_truthy(al_at(Inst, 6))) of
                        true -> xan_t18b_wbad(xan_t18b_impure_err(al_at(Inst, 7)), nil);
                        false -> Bm = xan_t15_zip_map(Tps, Tup, #{}),
                        Rt0 = xan_t15_tsubst(al_at(Mrec, 2), Bm),
                        Nr = xan_t18b_norm_proj(Rt0, St),
                        xan_t18b_wok(
                            xan_t18b_impl_name(al_at(Tr, 0), Tup, al_at(Mrec, 0)),
                            case al_truthy(al_car(Nr)) of
                                true -> al_cdr(Nr);
                                false -> nil
                            end
                        )
                    end
                end
            end
        end
    end.

%% Diagnose why concrete binding `bm` failed a constrained generic `gr`: check Rule 12 effect variance first.
% local
% -spec xan_t18b_gen_miss_msg(any(), any(), any()) -> string().
xan_t18b_gen_miss_msg(Gr, Bm, St) ->
    Emiss = xan_t18b_first_eff_miss(al_at(Gr, 4), al_at(Gr, 2), Bm, St, al_at(Gr, 0)),
    case (not (Emiss =:= nil orelse Emiss =:= [])) of
        true -> Emiss;
        false -> ("Type error: types (" ++ xan_t18b_tuple_text(xan_t18b_sol_tuple(Bm, al_at(Gr, 3))) ++ ") do not satisfy the constraints of " ++ al_at(Gr, 0))
    end.

%% First `:where` constraint failing due to effect variance mismatch, formatted per Section 3.2 rule 12.
% local
% -spec xan_t18b_first_eff_miss(any(), any(), any(), any(), string()) -> any().
xan_t18b_first_eff_miss(Cs, Geps, Bm, St, G) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> nil;
        false ->
            C = al_car(Cs),
            case ((is_list(C) andalso C =/= []) andalso
                is_atom(al_car(C)) andalso
                maps:is_key(string:lowercase(al_str(al_car(C))), al_at(St, 0))) of
                true ->
                    Tn = string:lowercase(al_str(al_car(C))),
                    Tr = maps:get(Tn, al_at(St, 0), nil),
                    N = xan_proper_list_len(al_at(Tr, 1)),
                    M = xan_proper_list_len(al_at(Tr, 2)),
                    Tup = xan_t18b_tsubst_list(xan_t15_taken(al_cdr(C), N), Bm),
                    Ea = xan_t18b_pad_effs(xan_t15_dropn(al_cdr(C), N), M),
                    Inst = xan_t18b_find_inst(Tn, Tup, St),
                    case (Inst =:= nil orelse Inst =:= []) of
                        true -> xan_t18b_first_eff_miss(al_cdr(Cs), Geps, Bm, St, G);
                        false ->
                            Mr = xan_t18b_match_eff_args(
                                Ea,
                                al_at(Inst, 2),
                                al_at(Tr, 2),
                                al_at(Tr, 3),
                                #{},
                                Geps,
                                Tn,
                                xan_t18b_tuple_text(Tup)
                            ),
                            case al_null(al_car(Mr)) of
                                true ->
                                    V = al_cdr(Mr),
                                    ("Type error: impl " ++ al_at(V, 0) ++ " for " ++ al_at(V, 1) ++ " has effects " ++ al_at(V, 3) ++ " incompatible with " ++ al_at(V, 4) ++ " required by " ++ G ++ " (" ++ al_at(V, 5) ++ " effect parameter " ++ al_at(V, 2) ++ ")");
                                false -> xan_t18b_first_eff_miss(al_cdr(Cs), Geps, Bm, St, G)
                            end
                    end;
                false -> xan_t18b_first_eff_miss(al_cdr(Cs), Geps, Bm, St, G)
            end
    end.

%% Find a solution matching tuple key `k` in `sols`.
% local
% -spec xan_t18b_find_sol(any(), string(), any()) -> any().
xan_t18b_find_sol(Sols, K, Cvars) ->
    case (Sols =:= nil orelse Sols =:= []) of
        true -> nil;
        false -> case (format_sexp(xan_t18b_sol_tuple(al_at(al_car(Sols), 0), Cvars)) =:= K) of
            true -> al_car(Sols);
            false -> xan_t18b_find_sol(al_cdr(Sols), K, Cvars)
        end
    end.

%% Resolve a call to an effect-trait constrained generic `gr`, failing closed on impure specializations or variance mismatch.
% local
xan_t18b_res_gen(Gr, Atys, Want, St) ->
    F = al_at(Gr, 5),
    Ptys = xan_t18b_param_tys(al_nth(2, F), nil),
    Rest0 = al_cdr(al_cdr(al_cdr(F))),
    Rt = case ((is_list(Rest0) andalso Rest0 =/= []) andalso
        al_truthy(xan_arrow_sym_p(al_car(Rest0))) andalso
        al_pairp(al_cdr(Rest0))) of
        true -> al_car(al_cdr(Rest0));
        false -> nil
    end,
    M1 = xan_t15_match_list(Ptys, Atys, al_at(Gr, 1), #{}, al_at(St, 6)),
    M2 = case (al_truthy(al_car(M1)) andalso
        (not (Want =:= nil orelse Want =:= [])) andalso
        (not (Rt =:= nil orelse Rt =:= []))) of
        true -> xan_t15_match(Rt, Want, al_at(Gr, 1), al_cdr(M1), al_at(St, 6));
        false -> M1
    end,
    case (not (al_truthy(al_car(M1)) andalso al_truthy(al_car(M2)))) of
        true -> xan_t18b_wbad(
            ("Type error: arguments of " ++ al_at(Gr, 0) ++ " do not match its declared types"),
            nil
        );
        false -> case (not al_truthy(xan_t18b_all_bound(al_at(Gr, 3), al_cdr(M2)))) of
            true -> xan_t18b_wbad(
                ("Type error: cannot determine type parameter of " ++ al_at(Gr, 0) ++ " at this call"),
                nil
            );
            false -> Tup = xan_t18b_sol_tuple(al_cdr(M2), al_at(Gr, 3)),
            Sol = xan_t18b_find_sol(al_at(Gr, 6), format_sexp(Tup), al_at(Gr, 3)),
            case (Sol =:= nil orelse Sol =:= []) of
                true -> xan_t18b_wbad(xan_t18b_gen_miss_msg(Gr, al_cdr(M2), St), nil);
                false -> case (not al_truthy(al_at(Sol, 2))) of
                    true -> xan_t18b_wbad(
                        case al_null(al_at(Sol, 3)) of
                            true -> ("Impure trait instance: " ++ al_at(Gr, 0) ++ " for " ++ xan_t18b_tuple_text(Tup) ++ " is effectful; only pure instances are verified");
                            false -> xan_t18b_impure_err(al_at(Sol, 3))
                        end,
                        nil
                    );
                    false -> Nr = xan_t18b_norm_proj(xan_t15_tsubst(Rt, al_cdr(M2)), St),
                    xan_t18b_wok(
                        xan_t18b_gen_inst_name(al_at(Gr, 0), Tup),
                        case al_truthy(al_car(Nr)) of
                            true -> al_cdr(Nr);
                            false -> nil
                        end
                    )
                end
            end
        end
    end.

%% Rewrite an expression, resolving effect-trait method and generic calls while threading local types.
% local
xan_t18b_tw(E, Env, Want, St) ->
    case is_number(E) of
        true -> xan_t18b_wok(
            E,
            case al_truthy(xan_bigint_lit_p(E)) of
                true -> int;
                false -> i64
            end
        );
        false -> case is_list(E) of
            true -> xan_t18b_wok(E, str);
            false -> case (E =:= true) of
                true -> xan_t18b_wok(E, bool);
                false -> case is_atom(E) of
                    true -> xan_t18b_wok(
                        E,
                        case ((not (E =:= nil orelse E =:= [])) andalso
                            maps:is_key(E, Env) andalso
                            (not (maps:get(E, Env, nil) =:= none))) of
                            true -> maps:get(E, Env, nil);
                            false -> nil
                        end
                    );
                    false -> case (not ((is_list(E) andalso E =/= []) andalso al_truthy(xan_proper_list_p(E)))) of
                        true -> xan_t18b_wok(E, nil);
                        false -> case (al_car(E) =:= quote) of
                            true -> xan_t18b_wok(
                                E,
                                case (al_pairp(al_cdr(E)) andalso is_atom(al_car(al_cdr(E)))) of
                                    true -> sym;
                                    false -> nil
                                end
                            );
                            false -> case (not is_atom(al_car(E))) of
                                true -> R = xan_t18b_tw_args(E, Env, St, nil, nil),
                                case al_null(al_at(R, 0)) of
                                    true -> R;
                                    false -> xan_t18b_wok(al_at(R, 1), nil)
                                end;
                                false -> case maps:is_key(al_car(E), Env) of
                                    true -> xan_t18b_tw_plain(E, Env, St);
                                    false -> case al_truthy(member(al_car(E), ['let', 'let*', 'par-let'])) of
                                        true -> xan_t18b_tw_let(E, Env, Want, St);
                                        false -> case al_truthy(member(al_car(E), [bind, 'mv-let', match, 'case'])) of
                                            true -> xan_t18b_tw_scoped(E, Env, St);
                                            false -> case (al_car(E) =:= lambda) of
                                                true -> xan_t18b_tw_lambda(E, Env, St);
                                                false -> case al_truthy(member(al_car(E), ['if', progn, 'when', unless])) of
                                                    true -> xan_t18b_tw_ctl(E, Env, Want, St);
                                                    false -> case (al_car(E) =:= 'cond') of
                                                        true -> xan_t18b_tw_cond(E, Env, Want, St);
                                                        false -> xan_t18b_tw_call(E, Env, Want, St)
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

%% Rewrite an argument list, returning `#(ok exprs types need)`.
% local
xan_t18b_tw_args(Xs, Env, St, Acc, Tacc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> al_vec([true, lists:reverse(Acc), lists:reverse(Tacc), nil]);
        false ->
            R = xan_t18b_tw(al_car(Xs), Env, nil, St),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> xan_t18b_tw_args(al_cdr(Xs), Env, St, al_cons(al_at(R, 1), Acc), al_cons(al_at(R, 2), Tacc))
            end
    end.

%% Rewrite a non-trait call and infer builtin return types where known.
% local
xan_t18b_tw_plain(E, Env, St) ->
    R = xan_t18b_tw_args(al_cdr(E), Env, St, nil, nil),
    case al_null(al_at(R, 0)) of
        true -> R;
        false ->
            xan_t18b_wok(
                al_cons(al_car(E), al_at(R, 1)),
                case maps:is_key(al_car(E), Env) of
                    true -> nil;
                    false -> xan_t18b_plain_ret(al_car(E), al_at(R, 2), St)
                end
            )
    end.

%% Return type of a builtin or known plain def / struct constructor or field accessor (instantiating type vars).
% local
xan_t18b_plain_ret(Hd, Atys, St) ->
    S = string:lowercase(al_str(Hd)),
    case al_truthy(xan_t9c_bool_op_p(S)) of
        true -> bool;
        false -> case al_truthy(xan_t9c_int_op_p(S)) of
            true -> i64;
            false -> case al_truthy(xan_t9c_str_op_p(S)) of
                true -> str;
                false -> case ((S =:= "car") andalso (is_list(Atys) andalso Atys =/= [])) of
                    true -> xan_t9c_car_ty(al_car(Atys));
                    false -> case ((S =:= "cdr") andalso (is_list(Atys) andalso Atys =/= [])) of
                        true -> xan_t9c_cdr_ty(al_car(Atys));
                        false -> case maps:is_key(S, al_at(St, 7)) of
                            true -> Sig = maps:get(S, al_at(St, 7), nil),
                            Tvs = al_car(Sig),
                            Ptys = al_car(al_cdr(Sig)),
                            Rt = al_nth(2, Sig),
                            case (Rt =:= nil orelse Rt =:= []) of
                                true -> nil;
                                false -> case (Tvs =:= nil orelse Tvs =:= []) of
                                    true -> Rt;
                                    false -> M = xan_t15_match_list(Ptys, Atys, Tvs, #{}, #{}),
                                    case al_truthy(al_car(M)) of
                                        true -> xan_t15_tsubst(Rt, al_cdr(M));
                                        false -> nil
                                    end
                                end
                            end;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Rewrite a call form: dispatch effect-trait methods, effect-trait generics, or plain calls.
% local
xan_t18b_tw_call(E, Env, Want, St) ->
    H = string:lowercase(al_str(al_car(E))),
    case maps:is_key(H, al_at(St, 1)) of
        true -> Tr = maps:get(maps:get(H, al_at(St, 1), nil), al_at(St, 0), nil),
        Mrec = xan_t18b_find_mrec(al_at(Tr, 5), H),
        R = xan_t18b_tw_args(al_cdr(E), Env, St, nil, nil),
        case al_null(al_at(R, 0)) of
            true -> R;
            false ->
                Rr = xan_t18b_res_method(Tr, Mrec, al_at(R, 2), Want, St),
                case al_null(al_at(Rr, 0)) of
                    true -> Rr;
                    false -> xan_t18b_wok(al_cons(al_at(Rr, 1), al_at(R, 1)), al_at(Rr, 2))
                end
        end;
        false -> case maps:is_key(H, al_at(St, 4)) of
            true -> Gr = maps:get(H, al_at(St, 4), nil),
            R_1 = xan_t18b_tw_args(al_cdr(E), Env, St, nil, nil),
            case al_null(al_at(R_1, 0)) of
                true -> R_1;
                false ->
                    Rr_1 = xan_t18b_res_gen(Gr, al_at(R_1, 2), Want, St),
                    case al_null(al_at(Rr_1, 0)) of
                        true -> Rr_1;
                        false -> xan_t18b_wok(al_cons(al_at(Rr_1, 1), al_at(R_1, 1)), al_at(Rr_1, 2))
                    end
            end;
            false -> xan_t18b_tw_plain(E, Env, St)
        end
    end.

%% Look up method record `h` in trait method list `ms`.
% local
% -spec xan_t18b_find_mrec(any(), string()) -> any().
xan_t18b_find_mrec(Ms, H) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case (al_at(al_car(Ms), 0) =:= H) of
            true -> al_car(Ms);
            false -> xan_t18b_find_mrec(al_cdr(Ms), H)
        end
    end.

%% Rewrite `let`/`let*`/`par-let`, extending `env` with annotated or inferred binder types.
% local
xan_t18b_tw_let(E, Env, Want, St) ->
    case (not (al_pairp(al_cdr(E)) andalso al_truthy(xan_proper_list_p(al_car(al_cdr(E)))))) of
        true -> xan_t18b_tw_plain(E, Env, St);
        false ->
            Br = xan_t18b_tw_binds(al_car(al_cdr(E)), Env, (al_car(E) =:= 'let*'), Env, St, nil),
            case al_null(al_at(Br, 0)) of
                true -> Br;
                false ->
                    R = xan_t18b_tw_tails(al_cdr(al_cdr(E)), al_at(Br, 2), Want, St, nil, nil),
                    case al_null(al_at(R, 0)) of
                        true -> R;
                        false -> xan_t18b_wok([al_car(E) | al_cons(al_at(Br, 1), al_at(R, 1))], al_at(R, 2))
                    end
            end
    end.

%% Rewrite let bindings sequentially or in parallel.
% local
% -spec xan_t18b_tw_binds(any(), any(), boolean(), any(), any(), any()) -> any().
xan_t18b_tw_binds(Bs, Env, Seq, Outer, St, Acc) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> al_vec([true, lists:reverse(Acc), Env, nil]);
        false ->
            B = al_car(Bs),
            case (not ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)) andalso al_null(al_cdr(al_cdr(B))))) of
                true -> xan_t18b_tw_binds(al_cdr(Bs), Env, Seq, Outer, St, al_cons(B, Acc));
                false ->
                    Typed = al_pairp(al_car(B)),
                    Nm = case al_truthy(Typed) of
                        true -> al_car(al_car(B));
                        false -> al_car(B)
                    end,
                    Ty = case al_truthy(Typed) of
                        true -> al_car(al_cdr(al_car(B)));
                        false -> nil
                    end,
                    R = xan_t18b_tw(
                        al_car(al_cdr(B)),
                        case al_truthy(Seq) of
                            true -> Env;
                            false -> Outer
                        end,
                        Ty,
                        St
                    ),
                    case al_null(al_at(R, 0)) of
                        true -> R;
                        false ->
                            xan_t18b_tw_binds(
                                al_cdr(Bs),
                                case is_atom(Nm) of
                                    true ->
                                        al_put(Env, Nm, case al_truthy(Typed) of
                                    true -> Ty;
                                    false -> case al_null(al_at(R, 2)) of
                                        true -> none;
                                        false -> al_at(R, 2)
                                    end
                                end);
                                    false -> Env
                                end,
                                Seq,
                                Outer,
                                St,
                                al_cons([al_car(B), al_at(R, 1)], Acc)
                            )
                    end
            end
    end.

%% Rewrite body forms, passing `want` to the tail expression.
% local
xan_t18b_tw_tails(Xs, Env, Want, St, Acc, Ty) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> al_vec([true, lists:reverse(Acc), Ty, nil]);
        false ->
            R = xan_t18b_tw(
                al_car(Xs),
                Env,
                case al_null(al_cdr(Xs)) of
                    true -> Want;
                    false -> nil
                end,
                St
            ),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> xan_t18b_tw_tails(al_cdr(Xs), Env, Want, St, al_cons(al_at(R, 1), Acc), al_at(R, 2))
            end
    end.

%% Rewrite `bind`/`mv-let`/`match`/`case`, shadowing pattern variables.
% local
xan_t18b_tw_scoped(E, Env, St) ->
    case (not (al_pairp(al_cdr(E)) andalso al_pairp(al_cdr(al_cdr(E))))) of
        true -> xan_t18b_tw_plain(E, Env, St);
        false ->
            BindP = member(al_car(E), [bind, 'mv-let']),
            Pr = xan_t18b_tw(
                case al_truthy(BindP) of
                    true -> al_nth(2, E);
                    false -> al_car(al_cdr(E))
                end,
                Env,
                nil,
                St
            ),
            case al_null(al_at(Pr, 0)) of
                true -> Pr;
                false -> case al_truthy(BindP) of
                    true -> R = xan_t18b_tw_tails(
                        al_cdr(al_cdr(al_cdr(E))),
                        xan_t15_env_none(xan_t15_pat_syms(al_car(al_cdr(E)), nil), Env),
                        nil,
                        St,
                        nil,
                        nil
                    ),
                    case al_null(al_at(R, 0)) of
                        true -> R;
                        false -> xan_t18b_wok([al_car(E) | [al_car(al_cdr(E)) | al_cons(al_at(Pr, 1), al_at(R, 1))]], nil)
                    end;
                    false -> R_1 = xan_t18b_tw_arms(al_cdr(al_cdr(E)), Env, (al_car(E) =:= match), St, nil),
                    case al_null(al_at(R_1, 0)) of
                        true -> R_1;
                        false -> xan_t18b_wok([al_car(E) | al_cons(al_at(Pr, 1), al_at(R_1, 1))], nil)
                    end
                end
            end
    end.

%% Rewrite `match`/`case` arms.
% local
% -spec xan_t18b_tw_arms(any(), any(), boolean(), any(), any()) -> any().
xan_t18b_tw_arms(Cls, Env, Pat, St, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> al_vec([true, lists:reverse(Acc), nil, nil]);
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xan_proper_list_p(Cl)))) of
                true -> xan_t18b_wbad("Trait error: malformed match or case clause", nil);
                false ->
                    R = xan_t18b_tw_tails(
                        al_cdr(Cl),
                        case al_truthy(Pat) of
                            true -> xan_t15_env_none(xan_t15_pat_syms(al_car(Cl), nil), Env);
                            false -> Env
                        end,
                        nil,
                        St,
                        nil,
                        nil
                    ),
                    case al_null(al_at(R, 0)) of
                        true -> R;
                        false -> xan_t18b_tw_arms(al_cdr(Cls), Env, Pat, St, al_cons(al_cons(al_car(Cl), al_at(R, 1)), Acc))
                    end
            end
    end.

%% Rewrite `lambda` bodies under parameter types.
% local
xan_t18b_tw_lambda(E, Env, St) ->
    case (not (al_pairp(al_cdr(E)) andalso al_truthy(xan_proper_list_p(al_car(al_cdr(E)))))) of
        true -> xan_t18b_tw_plain(E, Env, St);
        false ->
            HasRet = case al_pairp(al_cdr(al_cdr(E))) of
                true ->
                    case al_truthy(xan_arrow_sym_p(al_nth(2, E))) of
                        true ->
                            al_pairp(al_cdr(al_cdr(al_cdr(E))));
                        false -> nil
                    end;
                false -> nil
            end,
            Head = case al_truthy(HasRet) of
                true -> [lambda, al_car(al_cdr(E)), al_nth(2, E), al_nth(3, E)];
                false -> [lambda, al_car(al_cdr(E))]
            end,
            Body = case al_truthy(HasRet) of
                true -> al_cdr(al_cdr(al_cdr(al_cdr(E))));
                false -> al_cdr(al_cdr(E))
            end,
            R = xan_t18b_tw_tails(
                Body,
                xan_t15_param_env(al_car(al_cdr(E)), Env),
                case al_truthy(HasRet) of
                    true -> al_nth(3, E);
                    false -> nil
                end,
                St,
                nil,
                nil
            ),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> xan_t18b_wok(xan_append_fast(Head, al_at(R, 1)), nil)
            end
    end.

%% Rewrite `if`/`progn`/`when`/`unless`.
% local
xan_t18b_tw_ctl(E, Env, Want, St) ->
    case (al_car(E) =:= progn) of
        true -> R = xan_t18b_tw_tails(al_cdr(E), Env, Want, St, nil, nil),
        case al_null(al_at(R, 0)) of
            true -> R;
            false -> xan_t18b_wok(al_cons(progn, al_at(R, 1)), al_at(R, 2))
        end;
        false -> case (not al_pairp(al_cdr(E))) of
            true -> xan_t18b_wok(E, nil);
            false -> C = xan_t18b_tw(al_car(al_cdr(E)), Env, nil, St),
            case al_null(al_at(C, 0)) of
                true -> C;
                false ->
                    R_1 = xan_t18b_tw_branches(al_cdr(al_cdr(E)), Env, Want, St, nil, nil, (al_car(E) =:= 'if')),
                    case al_null(al_at(R_1, 0)) of
                        true -> R_1;
                        false -> xan_t18b_wok([al_car(E) | al_cons(al_at(C, 1), al_at(R_1, 1))], al_at(R_1, 2))
                    end
            end
        end
    end.

%% Rewrite `if`/`when`/`unless` branches.
% local
% -spec xan_t18b_tw_branches(any(), any(), any(), any(), any(), any(), boolean()) -> any().
xan_t18b_tw_branches(Xs, Env, Want, St, Acc, Tys, All) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true ->
            al_vec([
                true,
                lists:reverse(Acc),
                case (al_truthy(All) andalso (is_list(Tys) andalso Tys =/= []) andalso (not al_null(al_car(Tys)))) of
                    true -> al_car(Tys);
                    false -> nil
                end,
                nil
            ]);
        false ->
            R = xan_t18b_tw(
                al_car(Xs),
                Env,
                case (al_truthy(All) orelse al_null(al_cdr(Xs))) of
                    true -> Want;
                    false -> nil
                end,
                St
            ),
            case al_null(al_at(R, 0)) of
                true -> R;
                false ->
                    xan_t18b_tw_branches(
                        al_cdr(Xs),
                        Env,
                        Want,
                        St,
                        al_cons(al_at(R, 1), Acc),
                        al_cons(al_at(R, 2), Tys),
                        All
                    )
            end
    end.

%% Rewrite `cond` clauses.
% local
xan_t18b_tw_cond(E, Env, Want, St) ->
    R = xan_t18b_tw_cls(al_cdr(E), Env, Want, St, nil),
    case al_null(al_at(R, 0)) of
        true -> R;
        false -> xan_t18b_wok(al_cons('cond', al_at(R, 1)), nil)
    end.

%% Loop helper for `cond` clauses.
% local
xan_t18b_tw_cls(Cls, Env, Want, St, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> al_vec([true, lists:reverse(Acc), nil, nil]);
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xan_proper_list_p(Cl)))) of
                true -> xan_t18b_tw_cls(al_cdr(Cls), Env, Want, St, al_cons(Cl, Acc));
                false ->
                    R = xan_t18b_tw_tails(Cl, Env, Want, St, nil, nil),
                    case al_null(al_at(R, 0)) of
                        true -> R;
                        false -> xan_t18b_tw_cls(al_cdr(Cls), Env, Want, St, al_cons(al_at(R, 1), Acc))
                    end
            end
    end.

%% Expected tail type of a declared return: an inline refined scalar return `(T pred)` over a builtin scalar
%% contributes its base `T`, since the predicate is a contract and never part of the type a trait method's
%% declared result must match (a scalar name takes no type arguments, so no applied type is unwrapped here).
% local
xan_t18b_want_ret(Rt) ->
    case ((is_list(Rt) andalso Rt =/= []) andalso
        al_truthy(xan_proper_list_p(Rt)) andalso
        (xan_proper_list_len(Rt) =:= 2) andalso
        is_atom(al_car(Rt)) andalso
        (not al_null(al_car(Rt))) andalso
        al_pairp(al_car(al_cdr(Rt))) andalso
        al_truthy(xan_t18b_scalar_ty_p(string:lowercase(al_str(al_car(Rt)))))) of
        true -> al_car(Rt);
        false -> Rt
    end.

%% Builtin scalar type names, the only ones an inline refined return may wrap.
% local
% -spec xan_t18b_scalar_ty_p(string()) -> boolean().
xan_t18b_scalar_ty_p(S) ->
    ((S =:= "i64") orelse
        (S =:= "int") orelse
        (S =:= "integer") orelse
        (S =:= "fixnum") orelse
        (S =:= "num") orelse
        (S =:= "number") orelse
        (S =:= "f64") orelse
        (S =:= "float") orelse
        (S =:= "bool") orelse
        (S =:= "boolean") orelse
        (S =:= "str") orelse
        (S =:= "string") orelse
        (S =:= "sym") orelse
        (S =:= "symbol")).

%% Rewrite one `def` form under its parameter types.
% local
xan_t18b_tw_def(D, St) ->
    case (not (al_truthy(xan_proper_list_p(D)) andalso
        (xan_proper_list_len(D) >= 4) andalso
        al_truthy(xan_proper_list_p(al_nth(2, D))))) of
        true -> xan_t18b_wok(D, nil);
        false ->
            Rest0 = al_cdr(al_cdr(al_cdr(D))),
            HasRet = case (is_list(Rest0) andalso Rest0 =/= []) of
                true ->
                    case al_truthy(xan_arrow_sym_p(al_car(Rest0))) of
                        true ->
                            al_pairp(al_cdr(Rest0));
                        false -> nil
                    end;
                false -> nil
            end,
            Rt = case al_truthy(HasRet) of
                true -> al_car(al_cdr(Rest0));
                false -> nil
            end,
            Rest1 = case al_truthy(HasRet) of
                true -> al_cdr(al_cdr(Rest0));
                false -> Rest0
            end,
            HasCap = case (is_list(Rest1) andalso Rest1 =/= []) of
                true ->
                    case al_truthy(xan_cap_form_p(al_car(Rest1))) of
                        true ->
                            al_pairp(al_cdr(Rest1));
                        false -> nil
                    end;
                false -> nil
            end,
            Body = case al_truthy(HasCap) of
                true -> al_cdr(Rest1);
                false -> Rest1
            end,
            R = xan_t18b_tw_tails(Body, xan_t15_param_env(al_nth(2, D), #{}), xan_t18b_want_ret(Rt), St, nil, nil),
            case al_null(al_at(R, 0)) of
                true -> R;
                false ->
                    T1 = case al_truthy(HasCap) of
                        true -> al_cons(al_car(Rest1), al_at(R, 1));
                        false -> al_at(R, 1)
                    end,
                    T2 = case al_truthy(HasRet) of
                        true -> [al_car(Rest0) | al_cons(Rt, T1)];
                        false -> T1
                    end,
                    xan_t18b_wok([al_car(D) | [al_car(al_cdr(D)) | al_cons(al_nth(2, D), T2)]], nil)
            end
    end.

%% Scrub `(dyn ...)` annotations to `any` and `(pack-dyn ...)` / effect-trait calls in an unreached effectful def.
% local
xan_t18b_scrub_ty(Ty, Dts) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> nil;
        false -> case is_atom(Ty) of
            true -> case maps:is_key(string:lowercase(al_str(Ty)), Dts) of
                true -> any;
                false -> Ty
            end;
            false -> case (not (is_list(Ty) andalso Ty =/= [])) of
                true -> Ty;
                false -> case (al_car(Ty) =:= quote) of
                    true -> Ty;
                    false -> case al_truthy(xan_t18b_is(al_car(Ty), "dyn")) of
                        true -> any;
                        false -> case (is_atom(al_car(Ty)) andalso maps:is_key(string:lowercase(al_str(al_car(Ty))), Dts)) of
                            true -> any;
                            false -> al_cons(xan_t18b_scrub_ty(al_car(Ty), Dts), xan_t18b_scrub_ty_list(al_cdr(Ty), Dts))
                        end
                    end
                end
            end
        end
    end.

%% Scrub a list of type expressions.
% local
xan_t18b_scrub_ty_list(Xs, Dts) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Xs;
        false -> al_cons(xan_t18b_scrub_ty(al_car(Xs), Dts), xan_t18b_scrub_ty_list(al_cdr(Xs), Dts))
    end.

%% Scrub an expression inside an unreached effectful def while preserving all non-dyn/non-etrait subexpressions.
% local
xan_t18b_scrub_expr(E, St, Dts) ->
    case (not ((is_list(E) andalso E =/= []) andalso al_truthy(xan_proper_list_p(E)))) of
        true -> E;
        false -> case (al_car(E) =:= quote) of
            true -> E;
            false -> case (al_truthy(xan_t18b_is(al_car(E), "pack-dyn")) andalso (xan_proper_list_len(E) =:= 3)) of
                true -> [progn, xan_t18b_scrub_expr(al_nth(2, E), St, Dts), 0];
                false -> case (is_atom(al_car(E)) andalso
                    (maps:is_key(string:lowercase(al_str(al_car(E))), al_at(St, 1)) orelse
                        maps:is_key(string:lowercase(al_str(al_car(E))), al_at(St, 4)))) of
                    true -> al_cons(progn, xan_append_fast(xan_t18b_scrub_expr_list(al_cdr(E), St, Dts), [0]));
                    false -> al_cons(al_car(E), xan_t18b_scrub_expr_list(al_cdr(E), St, Dts))
                end
            end
        end
    end.

%% Scrub a list of expressions in an unreached effectful def.
% local
xan_t18b_scrub_expr_list(Xs, St, Dts) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Xs;
        false -> al_cons(xan_t18b_scrub_expr(al_car(Xs), St, Dts), xan_t18b_scrub_expr_list(al_cdr(Xs), St, Dts))
    end.

%% Scrub an unreached effectful def so downstream parsing skips it cleanly without dropping other subexpressions.
% local
xan_t18b_scrub_eff_def(D, St, Dts) ->
    D1 = xan_t15_map_annots(D, fun(Ty) -> xan_t18b_scrub_ty(Ty, Dts) end),
    Rest0 = al_cdr(al_cdr(al_cdr(D1))),
    HasRet = case (is_list(Rest0) andalso Rest0 =/= []) of
        true ->
            case al_truthy(xan_arrow_sym_p(al_car(Rest0))) of
                true ->
                    al_pairp(al_cdr(Rest0));
                false -> nil
            end;
        false -> nil
    end,
    Rest1 = case al_truthy(HasRet) of
        true -> al_cdr(al_cdr(Rest0));
        false -> Rest0
    end,
    HasCap = case (is_list(Rest1) andalso Rest1 =/= []) of
        true ->
            case al_truthy(xan_cap_form_p(al_car(Rest1))) of
                true ->
                    al_pairp(al_cdr(Rest1));
                false -> nil
            end;
        false -> nil
    end,
    Body = case al_truthy(HasCap) of
        true -> al_cdr(Rest1);
        false -> Rest1
    end,
    Sb = xan_t18b_scrub_expr_list(Body, St, Dts),
    T1 = case al_truthy(HasCap) of
        true -> al_cons(al_car(Rest1), Sb);
        false -> Sb
    end,
    T2 = case al_truthy(HasRet) of
        true -> [al_car(Rest0) | al_cons(al_car(al_cdr(Rest0)), T1)];
        false -> T1
    end,
    [al_car(D1) | [al_car(al_cdr(D1)) | al_cons(al_nth(2, D1), T2)]].

%% Emit monomorphic pure methods for every pure instance of every effect trait.
% local
xan_t18b_emit_pure_insts(Tns, St, Acc) ->
    case (Tns =:= nil orelse Tns =:= []) of
        true -> al_vec([true, Acc, nil, nil]);
        false ->
            R = xan_t18b_emit_inst_list(maps:get(al_car(Tns), al_at(St, 2), nil), St, Acc),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> xan_t18b_emit_pure_insts(al_cdr(Tns), St, al_at(R, 1))
            end
    end.

%% Emit pure instances of one trait (skipping impure instances: reachable calls to them already fail closed).
% local
xan_t18b_emit_inst_list(Is, St, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> al_vec([true, Acc, nil, nil]);
        false -> case (not al_truthy(al_at(al_car(Is), 6))) of
            true -> xan_t18b_emit_inst_list(al_cdr(Is), St, Acc);
            false -> Inst = al_car(Is),
            Tr = maps:get(al_at(Inst, 0), al_at(St, 0), nil),
            R = xan_t18b_emit_inst_methods(al_at(Tr, 5), Tr, Inst, St, Acc),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> xan_t18b_emit_inst_list(al_cdr(Is), St, al_at(R, 1))
            end
        end
    end.

%% Emit every method of one pure instance, substituting types, associated types, and pure effects.
% local
xan_t18b_emit_inst_methods(Ms, Tr, Inst, St, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> al_vec([true, Acc, nil, nil]);
        false ->
            M = al_car(Ms),
            Own = al_map_get_or(al_at(Inst, 3), al_at(M, 0), nil),
            Bm0 = case (Own =:= nil orelse Own =:= []) of
                true -> xan_t15_zip_map(al_at(Tr, 1), al_at(Inst, 1), #{});
                false -> #{}
            end,
            Bm = xan_t18b_bind_assocs(maps:keys(al_at(Tr, 4)), Inst, Bm0),
            Em = xan_t15_zip_map(al_at(Tr, 2), al_at(Inst, 2), #{}),
            D0 = xan_t18b_subst_def(
                case (Own =:= nil orelse Own =:= []) of
                    true -> al_at(M, 5);
                    false -> Own
                end,
                Bm,
                Em
            ),
            D1 = xan_t15_map_annots(
                D0,
                fun(Ty) -> Nr = xan_t18b_norm_proj(Ty, St),
                    case al_truthy(al_car(Nr)) of
                        true -> al_cdr(Nr);
                        false -> Ty
                    end end
            ),
            D2 = [al_car(D1) | al_cons(xan_t18b_impl_name(al_at(Tr, 0), al_at(Inst, 1), al_at(M, 0)), al_cdr(al_cdr(D1)))],
            R = xan_t18b_tw_def(D2, St),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> xan_t18b_emit_inst_methods(al_cdr(Ms), Tr, Inst, St, al_cons(al_at(R, 1), Acc))
            end
    end.

%% Bind bare associated type names to an instance's bound types.
% local
xan_t18b_bind_assocs(As, Inst, Bm) ->
    case (As =:= nil orelse As =:= []) of
        true -> Bm;
        false ->
            xan_t18b_bind_assocs(
                al_cdr(As),
                Inst,
                al_put(Bm, al_car(As), al_map_get_or(al_at(Inst, 4), al_car(As), nil))
            )
    end.

%% Emit pure specializations of every effect-trait constrained generic.
% local
xan_t18b_emit_pure_gens(Gns, St, Acc) ->
    case (Gns =:= nil orelse Gns =:= []) of
        true -> al_vec([true, Acc, nil, nil]);
        false ->
            Gr = maps:get(al_car(Gns), al_at(St, 4), nil),
            R = xan_t18b_emit_gen_sols(Gr, al_at(Gr, 6), St, Acc),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> xan_t18b_emit_pure_gens(al_cdr(Gns), St, al_at(R, 1))
            end
    end.

%% Emit pure specializations of one generic `gr`.
% local
xan_t18b_emit_gen_sols(Gr, Sols, St, Acc) ->
    case (Sols =:= nil orelse Sols =:= []) of
        true -> al_vec([true, Acc, nil, nil]);
        false -> case (not al_truthy(al_at(al_car(Sols), 2))) of
            true -> xan_t18b_emit_gen_sols(Gr, al_cdr(Sols), St, Acc);
            false -> S = al_car(Sols),
            Tup = xan_t18b_sol_tuple(al_at(S, 0), al_at(Gr, 3)),
            Nm = xan_t18b_gen_inst_name(al_at(Gr, 0), Tup),
            D0 = xan_t18b_subst_def(al_at(Gr, 5), al_at(S, 0), al_at(S, 1)),
            D1 = xan_t15_map_annots(
                D0,
                fun(Ty) -> Nr = xan_t18b_norm_proj(Ty, St),
                    case al_truthy(al_car(Nr)) of
                        true -> al_cdr(Nr);
                        false -> Ty
                    end end
            ),
            D2 = [al_car(D1) | al_cons(Nm, al_cdr(al_cdr(D1)))],
            R = xan_t18b_tw_def(D2, St),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> xan_t18b_emit_gen_sols(Gr, al_cdr(Sols), St, al_cons(al_at(R, 1), Acc))
            end
        end
    end.

%% Rewrite all top-level forms: drop consumed effect traits/impls/generics, rewrite reachable defs, scrub unreached eff defs.
% local
xan_t18b_emit_forms(Forms, St, Reach, Dts, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_vec([true, lists:reverse(Acc), nil, nil]);
        false ->
            F = al_car(Forms),
            case (not (is_list(F) andalso F =/= [])) of
                true -> xan_t18b_emit_forms(al_cdr(Forms), St, Reach, Dts, al_cons(F, Acc));
                false -> case ((al_car(F) =:= trait) andalso
                    al_pairp(al_cdr(F)) andalso
                    al_pairp(al_car(al_cdr(F))) andalso
                    is_atom(al_car(al_car(al_cdr(F)))) andalso
                    maps:is_key(string:lowercase(al_str(al_car(al_car(al_cdr(F))))), al_at(St, 0))) of
                    true -> xan_t18b_emit_forms(al_cdr(Forms), St, Reach, Dts, Acc);
                    false -> case al_truthy(xan_t18b_impl_of_etrait_p(F, al_at(St, 0))) of
                        true -> xan_t18b_emit_forms(al_cdr(Forms), St, Reach, Dts, Acc);
                        false -> case (al_truthy(xan_def_head_p(al_car(F))) andalso
                            al_pairp(al_cdr(F)) andalso
                            al_pairp(al_car(al_cdr(F))) andalso
                            is_atom(al_car(al_car(al_cdr(F)))) andalso
                            maps:is_key(string:lowercase(al_str(al_car(al_car(al_cdr(F))))), al_at(St, 4))) of
                            true -> xan_t18b_emit_forms(al_cdr(Forms), St, Reach, Dts, Acc);
                            false -> case (al_truthy(xan_def_head_p(al_car(F))) andalso al_pairp(al_cdr(F))) of
                                true -> Nm = case al_pairp(al_car(al_cdr(F))) of
                                    true -> al_car(al_car(al_cdr(F)));
                                    false -> al_car(al_cdr(F))
                                end,
                                Low = case is_atom(Nm) of
                                    true -> string:lowercase(al_str(Nm));
                                    false -> ""
                                end,
                                case (not maps:is_key(Low, Reach)) of
                                    true -> xan_t18b_emit_forms(al_cdr(Forms), St, Reach, Dts, al_cons(xan_t18b_scrub_eff_def(F, St, Dts), Acc));
                                    false ->
                                        R = xan_t18b_tw_def(F, St),
                                        case al_null(al_at(R, 0)) of
                                            true -> R;
                                            false -> xan_t18b_emit_forms(al_cdr(Forms), St, Reach, Dts, al_cons(al_at(R, 1), Acc))
                                        end
                                end;
                                false -> case (al_truthy(member(al_car(F), [law, 'bidi-law', 'verify-theorem'])) andalso
                                    (xan_proper_list_len(F) =:= 5)) of
                                    true -> Rl = xan_t18b_tw(al_nth(3, F), xan_t15_param_env(al_nth(2, F), #{}), nil, St),
                                    case al_null(al_at(Rl, 0)) of
                                        true -> Rl;
                                        false ->
                                            Rr = xan_t18b_tw(al_nth(4, F), xan_t15_param_env(al_nth(2, F), #{}), nil, St),
                                            case al_null(al_at(Rr, 0)) of
                                                true -> Rr;
                                                false ->
                                                    xan_t18b_emit_forms(
                                                        al_cdr(Forms),
                                                        St,
                                                        Reach,
                                                        Dts,
                                                        al_cons([al_car(F), al_car(al_cdr(F)), al_nth(2, F), al_at(Rl, 1), al_at(Rr, 1)], Acc)
                                                    )
                                            end
                                    end;
                                    false -> case ((al_car(F) =:= type) andalso
                                        al_pairp(al_cdr(F)) andalso
                                        (not al_null(xan_t18b_dyn_in_type(al_nth(2, F), Dts)))) of
                                        true -> xan_t18b_emit_forms(al_cdr(Forms), St, Reach, Dts, Acc);
                                        false -> case (al_truthy(member(al_car(F), [struct, defstruct, data])) andalso
                                            al_pairp(al_cdr(F)) andalso
                                            (not al_null(xan_t18b_dyn_in_type(al_cdr(al_cdr(F)), Dts)))) of
                                            true -> xan_t18b_emit_forms(al_cdr(Forms), St, Reach, Dts, Acc);
                                            false -> xan_t18b_emit_forms(al_cdr(Forms), St, Reach, Dts, al_cons(F, Acc))
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Zero-instance check (Wave-T15 rule -> ok:false): every effect-trait constrained generic must have >= 1 pure instance.
% local
xan_t18b_chk_zero_gens(Gns, Gens) ->
    case (Gns =:= nil orelse Gns =:= []) of
        true -> [true];
        false ->
            Gr = maps:get(al_car(Gns), Gens, nil),
            Ps = xan_t18b_count_pure_sols(al_at(Gr, 6), 0),
            case (Ps =:= 0) of
                true -> al_cons(nil, ("Verification target " ++ al_at(Gr, 0) ++ " has zero checked instances: no pure impl satisfies its constraints"));
                false -> xan_t18b_chk_zero_gens(al_cdr(Gns), Gens)
            end
    end.

%% Count pure solutions in `sols`.
% local
% -spec xan_t18b_count_pure_sols(any(), integer()) -> integer().
xan_t18b_count_pure_sols(Sols, N) ->
    case (Sols =:= nil orelse Sols =:= []) of
        true -> N;
        false ->
            xan_t18b_count_pure_sols(
                al_cdr(Sols),
                case al_truthy(al_at(al_car(Sols), 2)) of
                    true -> al_wrap((N + 1));
                    false -> N
                end
            )
    end.

%% Zero-instance check: every effect-trait default method must be inherited by >= 1 pure instance.
% local
xan_t18b_chk_zero_defaults(Tns, St) ->
    case (Tns =:= nil orelse Tns =:= []) of
        true -> [true];
        false ->
            Tr = maps:get(al_car(Tns), al_at(St, 0), nil),
            Is = xan_t18b_pure_insts(al_map_get_or(al_at(St, 2), al_car(Tns), nil), nil),
            Bad = xan_t18b_unused_default(al_at(Tr, 5), Is),
            case (not (Bad =:= nil orelse Bad =:= [])) of
                true -> al_cons(nil, ("Verification target default method " ++ Bad ++ " of trait " ++ al_car(Tns) ++ " has zero checked instances (no pure instance inherits it)"));
                false -> xan_t18b_chk_zero_defaults(al_cdr(Tns), St)
            end
    end.

%% Filter pure instances of a trait.
% local
xan_t18b_pure_insts(Is, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(al_at(al_car(Is), 6)) of
            true -> xan_t18b_pure_insts(al_cdr(Is), al_cons(al_car(Is), Acc));
            false -> xan_t18b_pure_insts(al_cdr(Is), Acc)
        end
    end.

%% First default method not inherited by any pure instance.
% local
xan_t18b_unused_default(Ms, Is) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case ((not al_null(al_at(al_car(Ms), 5))) andalso
            (not al_truthy(xan_t18b_inherits_p(al_at(al_car(Ms), 0), Is)))) of
            true -> al_at(al_car(Ms), 0);
            false -> xan_t18b_unused_default(al_cdr(Ms), Is)
        end
    end.

%% True when some instance in `is` does not override method `m`.
% local
% -spec xan_t18b_inherits_p(string(), any()) -> boolean().
xan_t18b_inherits_p(M, Is) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case (not maps:is_key(M, al_at(al_car(Is), 3))) of
            true -> true;
            false -> xan_t18b_inherits_p(M, al_cdr(Is))
        end
    end.

%% Check supertrait obligations on every concrete instance (including effect variance compatibility).
% local
xan_t18b_chk_all_supers(Tns, St) ->
    case (Tns =:= nil orelse Tns =:= []) of
        true -> [true];
        false ->
            xan_let_ok(
                (a__r(xan_t18b_chk_inst_list_supers(al_map_get_or(al_at(St, 2), al_car(Tns), nil), St)))(),
                xan_t18b_chk_all_supers(al_cdr(Tns), St)
            )
    end.

%% Check supertrait obligations for one trait's instance list.
% local
xan_t18b_chk_inst_list_supers(Is, St) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> [true];
        false ->
            Inst = al_car(Is),
            Tr = maps:get(al_at(Inst, 0), al_at(St, 0), nil),
            xan_let_ok(
                (a__s(xan_t18b_chk_inst_supers(al_at(Tr, 6), Tr, Inst, St)))(),
                xan_t18b_chk_inst_list_supers(al_cdr(Is), St)
            )
    end.

%% Check every supertrait of instance `inst`.
% local
xan_t18b_chk_inst_supers(Ss, Tr, Inst, St) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> [true];
        false ->
            Sup = string:lowercase(al_str(al_car(al_car(Ss)))),
            Bm = xan_t15_zip_map(al_at(Tr, 1), al_at(Inst, 1), #{}),
            Em = xan_t15_zip_map(al_at(Tr, 2), al_at(Inst, 2), #{}),
            case maps:is_key(Sup, al_at(St, 0)) of
                true ->
                    Str0 = maps:get(Sup, al_at(St, 0), nil),
                    N = xan_proper_list_len(al_at(Str0, 1)),
                    M = xan_proper_list_len(al_at(Str0, 2)),
                    Tup = xan_t18b_tsubst_list(xan_t15_taken(al_cdr(al_car(Ss)), N), Bm),
                    Ea = xan_t18b_pad_effs(xan_t15_dropn(al_cdr(al_car(Ss)), N), M),
                    Sinst = xan_t18b_find_inst(Sup, Tup, St),
                    case (Sinst =:= nil orelse Sinst =:= []) of
                        true -> al_cons(nil, ("Type error: types (" ++ xan_t18b_tuple_text(Tup) ++ ") do not implement trait " ++ Sup ++ " required by the impl of " ++ al_at(Tr, 0) ++ " for (" ++ xan_t18b_tuple_text(al_at(Inst, 1)) ++ ")"));
                        false ->
                            Req = xan_t18b_norm_eff_list(Ea, Em, nil, nil),
                            Ok = case al_truthy(al_car(Req)) of
                                true ->
                                    xan_t18b_super_effs_ok(al_at(Sinst, 2), al_cdr(Req), al_at(Str0, 2), al_at(Str0, 3));
                                false -> nil
                            end,
                            case al_truthy(Ok) of
                                true -> xan_t18b_chk_inst_supers(al_cdr(Ss), Tr, Inst, St);
                                false -> al_cons(nil, ("Type error: supertrait " ++ Sup ++ " for (" ++ xan_t18b_tuple_text(Tup) ++ ") has incompatible effects for impl of " ++ al_at(Tr, 0)))
                            end
                    end;
                false ->
                    Tup_1 = xan_t18b_tsubst_list(al_cdr(al_car(Ss)), Bm),
                    case al_truthy(xan_t18b_other_impl_p(Sup, Tup_1, St)) of
                        true -> xan_t18b_chk_inst_supers(al_cdr(Ss), Tr, Inst, St);
                        false -> al_cons(nil, ("Type error: types (" ++ xan_t18b_tuple_text(Tup_1) ++ ") do not implement trait " ++ Sup ++ " required by the impl of " ++ al_at(Tr, 0) ++ " for (" ++ xan_t18b_tuple_text(al_at(Inst, 1)) ++ ")"))
                    end
            end
    end.

%% True when every supertrait effect argument satisfies its variance against `req`.
% local
% -spec xan_t18b_super_effs_ok(any(), any(), any(), any()) -> boolean().
xan_t18b_super_effs_ok(Actuals, Reqs, Eps, Varmap) ->
    case ((Actuals =:= nil orelse Actuals =:= []) orelse
        (Reqs =:= nil orelse Reqs =:= []) orelse
        (Eps =:= nil orelse Eps =:= [])) of
        true -> true;
        false -> case al_truthy(xan_t18b_eff_compat_p(maps:get(al_car(Eps), Varmap, nil), al_car(Actuals), al_car(Reqs))) of
            true -> xan_t18b_super_effs_ok(al_cdr(Actuals), al_cdr(Reqs), al_cdr(Eps), Varmap);
            false -> nil
        end
    end.

%% Zero-instance check: every effect-trait parameterized impl must yield >= 1 pure checked instance.
% local
xan_t18b_chk_zero_pimpls(Tns, St) ->
    case (Tns =:= nil orelse Tns =:= []) of
        true -> [true];
        false ->
            Tn = al_car(Tns),
            Pis = maps:get(Tn, al_at(St, 3), nil),
            PureIs = xan_t18b_pure_insts(al_map_get_or(al_at(St, 2), Tn, nil), nil),
            Bad = xan_t18b_unused_pimpl(Pis, PureIs),
            case (not (Bad =:= nil orelse Bad =:= [])) of
                true -> al_cons(nil, ("Verification target impl of " ++ Tn ++ " for (" ++ xan_t18b_tuple_text(al_at(Bad, 4)) ++ ") has zero checked instances"));
                false -> xan_t18b_chk_zero_pimpls(al_cdr(Tns), St)
            end
    end.

%% First parameterized impl with no pure generated instance matching its patterns.
% local
xan_t18b_unused_pimpl(Pis, Is) ->
    case (Pis =:= nil orelse Pis =:= []) of
        true -> nil;
        false -> case al_truthy(xan_t18b_pimpl_has_inst_p(al_car(Pis), Is)) of
            true -> xan_t18b_unused_pimpl(al_cdr(Pis), Is);
            false -> al_car(Pis)
        end
    end.

%% True when some parameterized-origin pure instance in `is` matches `pi`'s patterns.
% local
% -spec xan_t18b_pimpl_has_inst_p(any(), any()) -> boolean().
xan_t18b_pimpl_has_inst_p(Pi, Is) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case ((al_at(al_car(Is), 5) =:= param) andalso
            al_truthy(al_car(xan_t15_match_list(al_at(Pi, 4), al_at(al_car(Is), 1), xan_t18b_map_car(al_at(Pi, 1)), #{}, #{})))) of
            true -> true;
            false -> xan_t18b_pimpl_has_inst_p(Pi, al_cdr(Is))
        end
    end.

%% Emission round with bounded on-demand parameterized impl instantiation.
% local
% -spec xan_t18b_rounds(any(), any(), any(), any(), integer()) -> any().
xan_t18b_rounds(Forms, St, Reach, Dts, N) ->
    xan_let_ok(
        (a__o(xan_t18b_chk_overlap(maps:keys(al_at(St, 0)), St)))(a__s(xan_t18b_chk_all_supers(maps:keys(al_at(St, 0)), St)), gens(xan_t18b_collect_gens(Forms, St, #{}))),
        begin
            Sigs = xan_t18b_collect_psigs(Forms, gens, #{}),
            St2 = al_vec([
                al_at(St, 0),
                al_at(St, 1),
                al_at(St, 2),
                al_at(St, 3),
                gens,
                al_at(St, 5),
                al_at(St, 6),
                Sigs
            ]),
            R = xan_t18b_emit_forms(Forms, St2, Reach, Dts, nil),
            Gi = case al_truthy(al_at(R, 0)) of
                true -> xan_t18b_emit_pure_insts(maps:keys(al_at(St2, 2)), St2, nil);
                false -> R
            end,
            Gg = case (al_truthy(al_at(R, 0)) andalso al_truthy(al_at(Gi, 0))) of
                true -> xan_t18b_emit_pure_gens(maps:keys(gens), St2, al_at(Gi, 1));
                false -> Gi
            end,
            case (al_truthy(al_at(R, 0)) andalso al_truthy(al_at(Gi, 0)) andalso al_truthy(al_at(Gg, 0))) of
                true -> xan_let_ok(
                    (a__zg(xan_t18b_chk_zero_gens(maps:keys(gens), gens)))(a__zp(xan_t18b_chk_zero_pimpls(maps:keys(al_at(St2, 3)), St2)), a__zd(xan_t18b_chk_zero_defaults(maps:keys(al_at(St2, 0)), St2))),
                    al_cons(true, xan_append_fast(al_at(R, 1), lists:reverse(al_at(Gg, 1))))
                );
                false -> case ((not al_null(al_at(Gg, 3))) andalso
                    (N < 8) andalso
                    (not al_null(xan_t18b_serve_need(al_at(Gg, 3), St)))) of
                    true -> xan_t18b_rounds(
                        Forms,
                        xan_t18b_add_inst(xan_t18b_serve_need(al_at(Gg, 3), St), St),
                        Reach,
                        Dts,
                        al_wrap((N + 1))
                    );
                    false -> al_cons(nil, al_at(Gg, 1))
                end
            end
        end
    ).

%% Entry point for Wave-T18B proof-tool parity in alien-verify (runs right before xan-t15-desugar).
xan_t18b_desugar(Forms) ->
    case (not al_truthy(xan_t18b_present_p(Forms))) of
        true -> al_cons(true, Forms);
        false ->
            Rs = xan_t18b_find_sym([Forms], "__xt18_"),
            Re = xan_t15_rec_impl_err(Forms),
            case (not (Rs =:= nil orelse Rs =:= [])) of
                true -> al_cons(nil, ("Trait error: symbol " ++ al_str(Rs) ++ " uses the reserved __xt18_ namespace"));
                false -> case (not (Re =:= nil orelse Re =:= [])) of
                    true -> al_cons(nil, Re);
                    false -> Dts = xan_t18b_collect_dyn_types(Forms, #{}, 16),
                    Reach = xan_t18b_compute_reach(Forms),
                    xan_let_ok(
                        (a__dn(xan_t18b_chk_reach_dyn(Forms, Reach, Dts)))(a__al(xan_t15_alias_targets(Forms, xan_t15_alias_names(Forms, #{}), xan_t15_trait_names(Forms, #{}))), st1(xan_t18b_collect_traits(Forms, al_vec([#{}, #{}, #{}, #{}, #{}, #{}, #{}, #{}]))), a__sh(xan_t18b_chk_all_shorthand(Forms, al_at(st1, 0))), st2(xan_t18b_collect_impls(Forms, st1))),
                        case (al_len(al_at(st2, 0)) =:= 0) of
                            true ->
                                R = xan_t18b_emit_forms(Forms, st2, Reach, Dts, nil),
                                case al_truthy(al_at(R, 0)) of
                                    true -> al_cons(true, al_at(R, 1));
                                    false -> al_cons(nil, al_at(R, 1))
                                end;
                            false ->
                                St3 = xan_t18b_inst_fix(xan_t18b_demand(Forms, st2, nil), st2, 16),
                                xan_t18b_rounds(Forms, St3, Reach, Dts, 0)
                        end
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

