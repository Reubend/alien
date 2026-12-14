% [Alien pure view (erlang) | 38 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xal_t15_meta_head/1, xal_t15_head_end/3, xal_t15_str_p/1, xal_t15_strs_p/1, xal_t15_idxs_p/2, xal_t15_methods_p/2, xal_t15_supers_p/2, xal_t15_assocs_p/1, xal_t15_trait2_p/1, xal_t15_name_p/1, xal_t15_distinct_p/2, xal_t15_self_super_p/2, xal_t15_ivars_used_p/2, xal_t15_mentions_p/2, xal_t15_ivar_names/2, xal_t15_ivars_p/1, xal_t15_pats_p/4, xal_t15_ctor_vars/3, xal_t15_member_p/2, xal_t15_binds_p/1, xal_t15_impl2_p/1, xal_xif_valid_meta2_p/3, xal_t15_trait2_members/2, xal_t15_assoc_names/3, xal_t15_impl_target/2, xal_t15_pats_show/2, xal_t15_pat_unify_p/2, xal_t15_nth1/1, xal_t15_overlap_p/2, xal_t15_overlap_one/3, xal_t15_overlap_unit/4, xal_t15_overlap_check/5, xal_run_self_test_t15/0, xal_t15_where_p/1, xal_t15_cons_p/1, xal_t15_tyx_p/1, xal_t15_app/2, xal_t15_app_rev/2]).

%% Exact head symbol of one metadata text `(<head> ...)`, lowercased, so `__xa_impl_meta` and `__xa_impl_meta2`
%% are never confused by a prefix test.
% -spec xal_t15_meta_head(string()) -> string().
xal_t15_meta_head(M) ->
    case ((al_len(M) < 2) orelse (not (al_at(M, 0) =:= 40))) of
        true -> "";
        false -> string:lowercase(al_sub(M, 1, xal_t15_head_end(M, 1, al_len(M))))
    end.

%% Index of the first space, newline or closing parenthesis at or after `i`.
% -spec xal_t15_head_end(string(), integer(), integer()) -> integer().
xal_t15_head_end(M, I, N) ->
    case (I >= N) of
        true -> N;
        false -> case al_truthy(begin
            C = al_at(M, I),
            ((C =:= 32) orelse (C =:= 10) orelse (C =:= 9) orelse (C =:= 41))
        end) of
            true -> I;
            false -> xal_t15_head_end(M, al_wrap((I + 1)), N)
        end
    end.

%% Tests whether a datum is a non-empty string.
% -spec xal_t15_str_p(any()) -> boolean().
xal_t15_str_p(X) ->
    (is_list(X) andalso (al_len(X) > 0)).

%% Tests whether a datum is a proper list of non-empty strings.
% -spec xal_t15_strs_p(any()) -> boolean().
xal_t15_strs_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case al_truthy(xal_t15_str_p(al_car(Xs))) of
                true -> xal_t15_strs_p(al_cdr(Xs));
                false -> nil
            end
        end
    end.

%% Tests whether every element of a list is a fixnum index below `n`.
% -spec xal_t15_idxs_p(any(), integer()) -> boolean().
xal_t15_idxs_p(Xs, N) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case (is_number(al_car(Xs)) andalso
                (not is_float(al_car(Xs))) andalso
                (al_car(Xs) >= 0) andalso
                (al_car(Xs) < N)) of
                true -> xal_t15_idxs_p(al_cdr(Xs), N);
                false -> nil
            end
        end
    end.

%% Validates the method tuples of a meta2 trait record: name, parameter pairs, return type, effects, contracts.
% -spec xal_t15_methods_p(any(), xal_strlist()) -> boolean().
xal_t15_methods_p(Ms, Eparams) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false -> case (not (is_list(Ms) andalso Ms =/= [])) of
            true -> nil;
            false -> M = al_car(Ms),
            case (is_list(M) andalso M =/= []) of
                true ->
                    case al_truthy(xal_xif_proper_list_p(M)) of
                        true ->
                            case (xal_list_len(M) =:= 5) of
                                true ->
                                    case al_truthy(xal_t15_str_p(al_nth(0, M))) of
                                        true ->
                                            case al_truthy(xal_xif_trait_params_p(al_nth(1, M))) of
                                                true ->
                                                    case (not al_null(al_nth(2, M))) of
                                                        true ->
                                                            case al_truthy(xal_t18_method_effs_p(al_nth(3, M), Eparams)) of
                                                                true ->
                                                                    case (al_null(al_nth(4, M)) orelse al_truthy(xal_xif_trait_ctrs_p(al_nth(4, M)))) of
                                                                        true ->
                                                                            xal_t15_methods_p(al_cdr(Ms), Eparams);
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
            end
        end
    end.

%% Validates the supertrait slot: `("<super>" idx ...)` entries indexing the trait's own parameters.
% -spec xal_t15_supers_p(any(), integer()) -> boolean().
xal_t15_supers_p(Ss, N) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false -> case (not (is_list(Ss) andalso Ss =/= [])) of
            true -> nil;
            false -> E = al_car(Ss),
            case (is_list(E) andalso E =/= []) of
                true ->
                    case al_truthy(xal_xif_proper_list_p(E)) of
                        true ->
                            case al_truthy(xal_t15_str_p(al_car(E))) of
                                true ->
                                    case al_pairp(al_cdr(E)) of
                                        true ->
                                            case al_truthy(xal_t15_idxs_p(al_cdr(E), N)) of
                                                true ->
                                                    xal_t15_supers_p(al_cdr(Ss), N);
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
        end
    end.

%% Validates the associated type slot `(("<assoc>" ("<bound>" ...)) ...)`.
% -spec xal_t15_assocs_p(any()) -> boolean().
xal_t15_assocs_p(As) ->
    case (As =:= nil orelse As =:= []) of
        true -> true;
        false -> case (not (is_list(As) andalso As =/= [])) of
            true -> nil;
            false -> A = al_car(As),
            case (is_list(A) andalso A =/= []) of
                true ->
                    case al_truthy(xal_xif_proper_list_p(A)) of
                        true ->
                            case (xal_list_len(A) =:= 2) of
                                true ->
                                    case al_truthy(xal_t15_str_p(al_car(A))) of
                                        true ->
                                            case al_truthy(xal_t15_strs_p(al_nth(1, A))) of
                                                true ->
                                                    xal_t15_assocs_p(al_cdr(As));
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
        end
    end.

%% Validates a parsed `__xa_trait_meta2` record (mirrors `xa-trmp-valid-trait2-p` in the compiler; length 8 or 9).
% -spec xal_t15_trait2_p(any()) -> boolean().
xal_t15_trait2_p(F) ->
    N = xal_list_len(F),
    case ((N =:= 8) orelse (N =:= 9)) of
        true ->
            case ((N =:= 8) orelse al_truthy(xal_t18_trait_eff_p(al_nth(8, F)))) of
                true ->
                    begin
                        Eps = case (N =:= 9) of
                            true -> al_nth(1, al_nth(8, F));
                            false -> nil
                        end,
                        case al_truthy(xal_t15_name_p(al_nth(1, F))) of
                            true ->
                                case al_truthy(xal_t15_str_p(al_nth(2, F))) of
                                    true ->
                                        case al_pairp(al_nth(3, F)) of
                                            true ->
                                                case al_truthy(xal_t15_strs_p(al_nth(3, F))) of
                                                    true ->
                                                        case al_truthy(xal_t15_distinct_p(al_nth(3, F), #{})) of
                                                            true ->
                                                                case al_pairp(al_nth(4, F)) of
                                                                    true ->
                                                                        case al_truthy(xal_t15_methods_p(al_nth(4, F), Eps)) of
                                                                            true ->
                                                                                case al_truthy(xal_t15_supers_p(al_nth(5, F), al_wrap((xal_list_len(al_nth(3, F)) + xal_list_len(Eps))))) of
                                                                                    true ->
                                                                                        case (not al_truthy(xal_t15_self_super_p(al_nth(5, F), al_nth(1, F)))) of
                                                                                            true ->
                                                                                                case al_truthy(xal_t15_assocs_p(al_nth(6, F))) of
                                                                                                    true ->
                                                                                                        xal_t15_strs_p(al_nth(7, F));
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
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% A published trait name: a non-empty string that is neither space-led (reserved) nor a keyword.
% -spec xal_t15_name_p(any()) -> boolean().
xal_t15_name_p(S) ->
    case al_truthy(xal_t15_str_p(S)) of
        true ->
            ((not (al_at(S, 0) =:= 32)) andalso (not (al_at(S, 0) =:= 58)));
        false -> nil
    end.

%% Tests that no string of a list repeats (case-insensitively).
% -spec xal_t15_distinct_p(any(), xal_strset()) -> boolean().
xal_t15_distinct_p(Xs, Seen) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case maps:is_key(string:lowercase(al_car(Xs)), Seen) of
            true -> nil;
            false -> xal_t15_distinct_p(al_cdr(Xs), al_put(Seen, string:lowercase(al_car(Xs)), true))
        end
    end.

%% Tests whether a supertrait slot names the trait itself.
% -spec xal_t15_self_super_p(any(), string()) -> boolean().
xal_t15_self_super_p(Sm, Tlow) ->
    case (Sm =:= nil orelse Sm =:= []) of
        true -> nil;
        false -> case (string:lowercase(al_car(al_car(Sm))) =:= string:lowercase(Tlow)) of
            true -> true;
            false -> xal_t15_self_super_p(al_cdr(Sm), Tlow)
        end
    end.

%% Tests whether every declared impl variable occurs in the published patterns.
% -spec xal_t15_ivars_used_p(xal_strlist(), any()) -> boolean().
xal_t15_ivars_used_p(Ivs, Pats) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> true;
        false -> case al_truthy(xal_t15_mentions_p([Pats], al_car(Ivs))) of
            true -> xal_t15_ivars_used_p(al_cdr(Ivs), Pats);
            false -> nil
        end
    end.

%% Explicit-stack test of whether a symbol named `nm` (lowercase) occurs in a list of patterns.
% -spec xal_t15_mentions_p(any(), string()) -> boolean().
xal_t15_mentions_p(Stk, Nm) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (is_atom(al_car(Stk)) andalso (not al_null(al_car(Stk)))) of
            true -> case (string:lowercase(al_str(al_car(Stk))) =:= Nm) of
                true -> true;
                false -> xal_t15_mentions_p(al_cdr(Stk), Nm)
            end;
            false -> case al_pairp(al_car(Stk)) of
                true -> xal_t15_mentions_p([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Nm);
                false -> xal_t15_mentions_p(al_cdr(Stk), Nm)
            end
        end
    end.

%% Lowercase variable names of a validated `(("<var>" "<trait>" ...) ...)` slot.
% -spec xal_t15_ivar_names(any(), xal_strlist()) -> xal_strlist().
xal_t15_ivar_names(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_t15_ivar_names(al_cdr(Es), al_cons(string:lowercase(al_car(al_car(Es))), Acc))
    end.

%% Validates the variable slot: each entry a non-empty proper list of non-effect, non-keyword strings.
% -spec xal_t15_ivars_p(any()) -> boolean().
xal_t15_ivars_p(Es) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> true;
        false -> case (not (is_list(Es) andalso Es =/= [])) of
            true -> nil;
            false -> case (al_pairp(al_car(Es)) andalso al_truthy(xal_t18_ivar_entry_p(al_car(Es)))) of
                true -> xal_t15_ivars_p(al_cdr(Es));
                false -> nil
            end
        end
    end.

%% Validates the patterns of an impl record: linear (each variable once), every variable declared, anchored (some
%% concrete or constructor position whenever the impl declares variables).
% -spec xal_t15_pats_p(any(), xal_strlist(), xal_strset(), any()) -> boolean().
xal_t15_pats_p(Ps, Ivs, Seen, Anchored) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> case Anchored of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                (Ivs =:= nil orelse Ivs =:= [])
        end;
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> nil;
            false -> case al_truthy(xal_t15_str_p(al_car(Ps))) of
                true -> xal_t15_pats_p(al_cdr(Ps), Ivs, Seen, true);
                false -> case (is_atom(al_car(Ps)) andalso (not al_null(al_car(Ps)))) of
                    true -> V = string:lowercase(al_str(al_car(Ps))),
                    case al_truthy(xal_t15_member_p(V, Ivs)) of
                        true ->
                            case (not maps:is_key(V, Seen)) of
                                true ->
                                    xal_t15_pats_p(al_cdr(Ps), Ivs, al_put(Seen, V, true), Anchored);
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case (al_pairp(al_car(Ps)) andalso
                        al_truthy(xal_xif_proper_list_p(al_car(Ps))) andalso
                        is_atom(al_car(al_car(Ps))) andalso
                        al_pairp(al_cdr(al_car(Ps)))) of
                        true -> R = xal_t15_ctor_vars(al_cdr(al_car(Ps)), Ivs, Seen),
                        case (not (R =:= nil orelse R =:= [])) of
                            true ->
                                xal_t15_pats_p(al_cdr(Ps), Ivs, al_cdr(R), true);
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Adds the distinct declared variables of one constructor pattern to `seen`, or nil when one is not a fresh
%% declared variable.
% -spec xal_t15_ctor_vars(any(), xal_strlist(), xal_strset()) -> any().
xal_t15_ctor_vars(Vs, Ivs, Seen) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> al_cons(true, Seen);
        false -> case (not (is_atom(al_car(Vs)) andalso (not al_null(al_car(Vs))))) of
            true -> nil;
            false -> V = string:lowercase(al_str(al_car(Vs))),
            case (maps:is_key(V, Seen) orelse (not al_truthy(xal_t15_member_p(V, Ivs)))) of
                true -> nil;
                false -> xal_t15_ctor_vars(al_cdr(Vs), Ivs, al_put(Seen, V, true))
            end
        end
    end.

%% Tests whether a string is in a list.
% -spec xal_t15_member_p(string(), xal_strlist()) -> boolean().
xal_t15_member_p(S, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (S =:= al_car(Xs)) of
            true -> true;
            false -> xal_t15_member_p(S, al_cdr(Xs))
        end
    end.

%% Validates the binding slot `(("<assoc>" <type>) ...)`.
% -spec xal_t15_binds_p(any()) -> boolean().
xal_t15_binds_p(Bs) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> true;
        false -> case (not (is_list(Bs) andalso Bs =/= [])) of
            true -> nil;
            false -> B = al_car(Bs),
            case (is_list(B) andalso B =/= []) of
                true ->
                    case al_truthy(xal_xif_proper_list_p(B)) of
                        true ->
                            case (xal_list_len(B) =:= 2) of
                                true ->
                                    case al_truthy(xal_t15_str_p(al_car(B))) of
                                        true ->
                                            case (not al_null(al_nth(1, B))) of true -> xal_t15_binds_p(al_cdr(Bs)); false -> nil end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% Validates a parsed `__xa_impl_meta2` record (mirrors `xa-trmp-valid-impl2-p` in the compiler; length 6 or 7).
% -spec xal_t15_impl2_p(any()) -> boolean().
xal_t15_impl2_p(F) ->
    N = xal_list_len(F),
    case ((N =:= 6) orelse (N =:= 7)) of
        true ->
            case al_truthy(xal_t15_name_p(al_nth(1, F))) of
                true ->
                    case al_pairp(al_nth(2, F)) of
                        true ->
                            case al_truthy(xal_xif_proper_list_p(al_nth(2, F))) of
                                true ->
                                    case al_truthy(xal_xif_proper_list_p(al_nth(4, F))) of
                                        true ->
                                            case al_truthy(xal_t15_ivars_p(al_nth(4, F))) of
                                                true ->
                                                    begin
                                                        Ivs = xal_t15_ivar_names(al_nth(4, F), nil),
                                                        case al_truthy(xal_t15_pats_p(al_nth(2, F), Ivs, #{}, nil)) of
                                                            true ->
                                                                case al_truthy(xal_t15_ivars_used_p(Ivs, al_nth(2, F))) of
                                                                    true ->
                                                                        case al_truthy(xal_xif_proper_list_p(al_nth(3, F))) of
                                                                            true ->
                                                                                case al_truthy(xal_xif_impl_methods_p(al_nth(3, F))) of
                                                                                    true ->
                                                                                        case al_truthy(xal_xif_proper_list_p(al_nth(5, F))) of
                                                                                            true ->
                                                                                                case al_truthy(xal_t15_binds_p(al_nth(5, F))) of
                                                                                                    true ->
                                                                                                        case (N =:= 6) of
                                                                                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                                                            _ ->
                                                                                                                xal_t18_impl_eff_p(al_nth(6, F), Ivs)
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
    end.

%% `xal-xif-valid-meta-p` arm for Wave-T15/T18/T21 heads: meta2 records, newtype metadata, and the feature marker.
% -spec xal_xif_valid_meta2_p(string(), string(), any()) -> boolean().
xal_xif_valid_meta2_p(H, M, F) ->
    case (H =:= "__xa_trait_meta2") of
        true -> case al_truthy(string_eq_at(M, 0, "(__xa_trait_meta2 ")) of
            true ->
                xal_t15_trait2_p(F);
            false -> nil
        end;
        false -> case (H =:= "__xa_impl_meta2") of
            true -> case al_truthy(string_eq_at(M, 0, "(__xa_impl_meta2 ")) of
                true ->
                    xal_t15_impl2_p(F);
                false -> nil
            end;
            false -> case (H =:= "__xa_newtype_meta") of
                true -> xal_t21a_meta_p(M, F);
                false -> case (H =:= "__xa_xif_feat") of
                    true -> xal_t18_feat_marker_p(M);
                    false -> nil
                end
            end
        end
    end.

%% Member names (`(name . trait)`) one meta2 trait record declares: its methods and its associated types, which
%% share one program-wide namespace, so a collision across units is caught like a method collision.
% -spec xal_t15_trait2_members(any(), list(any())) -> list(any()).
xal_t15_trait2_members(F, Acc) ->
    N = case (is_list(F) andalso F =/= []) of
        true -> xal_list_len(F);
        false -> 0
    end,
    case (((N =:= 8) orelse (N =:= 9)) andalso is_list(al_nth(1, F))) of
        true ->
            xal_t15_assoc_names(
                al_nth(6, F),
                al_nth(1, F),
                xal_t15_assoc_names(al_nth(4, F), al_nth(1, F), Acc)
            );
        false -> Acc
    end.

%% Pairs each associated type name of a record with its trait.
% -spec xal_t15_assoc_names(any(), string(), list(any())) -> list(any()).
xal_t15_assoc_names(As, Tname, Acc) ->
    case (not (is_list(As) andalso As =/= [])) of
        true -> Acc;
        false ->
            xal_t15_assoc_names(
                al_cdr(As),
                Tname,
                case (al_pairp(al_car(As)) andalso is_list(al_car(al_car(As)))) of
                    true -> al_cons(al_cons(al_car(al_car(As)), Tname), Acc);
                    false -> Acc
                end
            )
    end.

%% One impl target of a unit: `(vec trait patterns display unit-index)`, or nil for a record that names none.
%% A Wave-T11 record contributes its single type (concrete) or constructor (a constructor pattern).
% -spec xal_t15_impl_target(string(), integer()) -> any().
xal_t15_impl_target(M, Idx) ->
    H = xal_t15_meta_head(M),
    R = case ((H =:= "__xa_impl_meta") orelse (H =:= "__xa_impl_meta2")) of
        true -> al_try_parse_lisp(M);
        false -> nil
    end,
    F = case (al_truthy(R) andalso (al_at(R, 0) =:= ok) andalso al_pairp(al_at(R, 1))) of
        true -> al_car(al_at(R, 1));
        false -> nil
    end,
    case (not ((is_list(F) andalso F =/= []) andalso (xal_list_len(F) >= 3) andalso is_list(al_nth(1, F)))) of
        true -> nil;
        false -> case (H =:= "__xa_impl_meta2") of
            true -> al_vec([al_nth(1, F), al_nth(2, F), xal_t15_pats_show(al_nth(2, F), nil), Idx]);
            false -> case (not is_list(al_nth(2, F))) of
                true -> nil;
                false -> case (xal_list_len(F) =:= 5) of
                    true -> al_vec([al_nth(1, F), [[al_sym(al_nth(2, F)), '__xal_any']], ("(" ++ al_nth(2, F) ++ " ...)"), Idx]);
                    false -> al_vec([al_nth(1, F), [al_nth(2, F)], al_nth(2, F), Idx])
                end
            end
        end
    end.

%% Display of a published pattern tuple in diagnostics, `(i64 str)` / `((pair a b) str)`.
% -spec xal_t15_pats_show(any(), xal_strlist()) -> string().
xal_t15_pats_show(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> ("(" ++ string_join(lists:reverse(Acc), " ") ++ ")");
        false ->
            xal_t15_pats_show(
                al_cdr(Ps),
                al_cons(case is_list(al_car(Ps)) of
                    true -> al_car(Ps);
                    false -> format_sexp(al_car(Ps))
                end, Acc)
            )
    end.

%% Tests whether two published patterns unify: a variable symbol with anything, two key strings iff equal, two
%% constructor patterns iff their heads (and, when known, arities) agree; a key string never unifies with a
%% constructor pattern (a concrete impl target is a named type).
% -spec xal_t15_pat_unify_p(any(), any()) -> boolean().
xal_t15_pat_unify_p(P, Q) ->
    case (is_atom(P) orelse is_atom(Q)) of
        true -> true;
        false -> case (is_list(P) andalso is_list(Q)) of
            true -> (P =:= Q);
            false -> case ((is_list(P) andalso P =/= []) andalso (is_list(Q) andalso Q =/= [])) of
                true -> ((string:lowercase(al_str(al_car(P))) =:= string:lowercase(al_str(al_car(Q)))) andalso
                    ((xal_t15_nth1(P) =:= '__xal_any') orelse
                        (xal_t15_nth1(Q) =:= '__xal_any') orelse
                        (xal_list_len(P) =:= xal_list_len(Q))));
                false -> nil
            end
        end
    end.

%% Second element of a list, or nil.
xal_t15_nth1(X) ->
    case ((is_list(X) andalso X =/= []) andalso al_pairp(al_cdr(X))) of
        true -> al_car(al_cdr(X));
        false -> nil
    end.

%% Tests whether two pattern tuples overlap position-wise.
% -spec xal_t15_overlap_p(any(), any()) -> boolean().
xal_t15_overlap_p(Ps, Qs) ->
    case ((Ps =:= nil orelse Ps =:= []) andalso (Qs =:= nil orelse Qs =:= [])) of
        true -> true;
        false -> case ((not (is_list(Ps) andalso Ps =/= [])) orelse (not (is_list(Qs) andalso Qs =/= []))) of
            true -> nil;
            false -> case al_truthy(xal_t15_pat_unify_p(al_car(Ps), al_car(Qs))) of
                true -> xal_t15_overlap_p(al_cdr(Ps), al_cdr(Qs));
                false -> nil
            end
        end
    end.

%% Compares one target against every earlier target of the same trait from a different unit.
% -spec xal_t15_overlap_one(any(), list(any()), xal_strlist()) -> any().
xal_t15_overlap_one(Tg, Prev, Paths) ->
    case (Prev =:= nil orelse Prev =:= []) of
        true -> nil;
        false -> case ((al_at(Tg, 0) =:= al_at(al_car(Prev), 0)) andalso
            (not (al_at(Tg, 3) =:= al_at(al_car(Prev), 3))) andalso
            al_truthy(xal_t15_overlap_p(al_at(Tg, 1), al_at(al_car(Prev), 1)))) of
            true -> ("Link error: overlapping impls of trait " ++ al_at(Tg, 0) ++ ": " ++ al_at(al_car(Prev), 2) ++ " in " ++ al_nth(al_at(al_car(Prev), 3), Paths) ++ " and " ++ al_at(Tg, 2) ++ " in " ++ al_nth(al_at(Tg, 3), Paths));
            false -> xal_t15_overlap_one(Tg, al_cdr(Prev), Paths)
        end
    end.

%% Walks every impl record of one unit against the targets collected so far; returns `(error . targets)`.
% -spec xal_t15_overlap_unit(xal_strlist(), integer(), list(any()), xal_strlist()) -> any().
xal_t15_overlap_unit(Ms, Idx, Prev, Paths) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> al_cons(nil, Prev);
        false ->
            Tg = xal_t15_impl_target(al_car(Ms), Idx),
            case (Tg =:= nil orelse Tg =:= []) of
                true -> xal_t15_overlap_unit(al_cdr(Ms), Idx, Prev, Paths);
                false ->
                    E = xal_t15_overlap_one(Tg, Prev, Paths),
                    case al_truthy(E) of
                        true -> al_cons(E, Prev);
                        false -> xal_t15_overlap_unit(al_cdr(Ms), Idx, al_cons(Tg, Prev), Paths)
                    end
            end
    end.

%% Manifest-wide coherence: applies the overlap test to every pair of impl records of one trait published by
%% different units (concrete vs concrete, concrete vs pattern, pattern vs pattern). Returns an error string or nil.
% -spec xal_t15_overlap_check(integer(), integer(), xal_idxvecmap(), xal_strlist(), list(any())) -> any().
xal_t15_overlap_check(I, N, Imap, Paths, Prev) ->
    case (I >= N) of
        true -> nil;
        false ->
            R = xal_t15_overlap_unit(al_at(maps:get(I, Imap, nil), 1), I, Prev, Paths),
            case al_truthy(al_car(R)) of
                true -> al_car(R);
                false -> xal_t15_overlap_check(al_wrap((I + 1)), N, Imap, Paths, al_cdr(R))
            end
    end.

%% Wave-T15 linker checks: well-formed meta2 records and the feature marker accepted, malformed ones (wrong slot
%% counts, a non-linear or unanchored pattern, an out-of-range supertrait index, an undeclared variable, a bad
%% binding, a capitalized head) rejected; exact head matching; associated types counted as trait members; and the
%% manifest-wide overlap pass rejecting concrete vs pattern and pattern vs pattern overlaps across units only.
% -spec xal_run_self_test_t15() -> string() | nil.
xal_run_self_test_t15() ->
    Tr2 = "(__xa_trait_meta2 \"convert\" \"Convert\" (\"a\" \"b\") ((\"convert\" ((\"x\" a)) b nil nil)) () () ())",
    Seq2 = "(__xa_trait_meta2 \"seq\" \"Seq\" (\"c\") ((\"seq-len\" ((\"xs\" c)) i64 nil nil)) () ((\"elem\" (\"show\"))) (\"seq-len\"))",
    Im2 = "(__xa_impl_meta2 \"convert\" (\"i64\" \"str\") ((\"convert\" \"__xat_impl_convert_i64__str_convert\")) () ())",
    Pm2 = "(__xa_impl_meta2 \"convert\" ((pair a b) \"str\") ((\"convert\" \"__xat_bimpl_convert_pair__str_convert\")) ((\"a\" \"show\") (\"b\")) ())",
    Bl2 = "(__xa_impl_meta2 \"convert\" (a \"str\") () ((\"a\")) ())",
    Sb2 = "(__xa_impl_meta2 \"seq\" ((list a)) () ((\"a\")) ((\"elem\" a)))",
    Bad = [
        "(__xa_trait_meta2 \"convert\" \"Convert\" (\"a\" \"b\") ((\"convert\" ((\"x\" a)) b nil nil)) ((\"s\" 2)) () ())",
        "(__xa_trait_meta2 \"convert\" \"Convert\" () ((\"convert\" ((\"x\" a)) b nil nil)) () () ())",
        "(__xa_trait_meta2 \"convert\" \"Convert\" (\"a\") ((\"convert\" ((\"x\" a)) b nil)) () () ())",
        "(__xa_impl_meta2 \"convert\" ((pair a a) \"str\") () ((\"a\")) ())",
        "(__xa_impl_meta2 \"convert\" (a b) () ((\"a\") (\"b\")) ())",
        "(__xa_impl_meta2 \"convert\" (z \"str\") () ((\"a\")) ())",
        "(__xa_impl_meta2 \"seq\" ((list a)) () ((\"a\")) ((\"elem\")))",
        "(__XA_IMPL_META2 \"convert\" (\"i64\" \"str\") () () ())",
        "(__xa_xif_feat \"t16\")"
    ],
    Paths = ["a.xao", "b.xao", "c.xao"],
    Imap = al_put(al_put(al_put(#{}, 0, al_vec([nil, [Tr2, Pm2]])), 1, al_vec([nil, [Im2]])), 2, al_vec([nil, [Bl2]])),
    case (not (al_truthy(xal_xif_valid_meta_p(Tr2)) andalso
        al_truthy(xal_xif_valid_meta_p(Seq2)) andalso
        al_truthy(xal_xif_valid_meta_p(Im2)) andalso
        al_truthy(xal_xif_valid_meta_p(Pm2)) andalso
        al_truthy(xal_xif_valid_meta_p(Bl2)) andalso
        al_truthy(xal_xif_valid_meta_p(Sb2)) andalso
        al_truthy(xal_xif_valid_meta_p("(__xa_xif_feat \"t15\")")))) of
        true -> "Self-test failed: XIF1 rejected a well-formed Wave-T15 meta2 record or the feature marker";
        false -> case al_truthy(xal_st_any_valid_meta_p(Bad)) of
            true -> "Self-test failed: XIF1 accepted a malformed Wave-T15 meta2 record";
            false -> case (not ((xal_t15_meta_head(Im2) =:= "__xa_impl_meta2") andalso
                (xal_t15_meta_head("(__xa_impl_meta \"ord\" \"i64\" ())") =:= "__xa_impl_meta") andalso
                al_null(xal_xif_meta_dup_key(Im2)))) of
                true -> "Self-test failed: Wave-T15 exact head matching";
                false -> case (not (xal_xif_trait_methods_of([Seq2], nil) =:= [al_cons("elem", "seq"), al_cons("seq-len", "seq")])) of
                    true -> "Self-test failed: associated types are not counted as trait members";
                    false -> case (not al_truthy(xal_st_has_p(
                        xal_t15_overlap_check(0, 3, Imap, Paths, nil),
                        "overlapping impls of trait convert: (i64 str) in b.xao"
                    ))) of
                        true -> "Self-test failed: a concrete impl overlapping a parameterized impl of another unit was accepted";
                        false -> case (not al_truthy(xal_st_has_p(
                            xal_t15_overlap_check(0, 3, al_put(Imap, 1, al_vec([nil, nil])), Paths, nil),
                            "in c.xao"
                        ))) of
                            true -> "Self-test failed: two parameterized impls overlapping across units were accepted";
                            false -> case (not al_null(xal_t15_overlap_check(0, 1, Imap, Paths, nil))) of
                                true -> "Self-test failed: impls of one unit were reported by the manifest-wide overlap pass";
                                false -> case (not al_truthy(xal_t15_where_p([[seq, c], ['=', [elem, c], ['f64-vec', 4]]]))) of
                                    true -> "Self-test failed: XIF1 rejected a length-indexed vector type in a :where constraint";
                                    false -> case (al_truthy(xal_t15_where_p([['=', [elem, c], ['f64-vec', -1]]])) orelse
                                        al_truthy(xal_t15_where_p([['=', [elem, c], ['f64-vec', 1.5]]]))) of
                                        true -> "Self-test failed: XIF1 accepted a negative or floating-point literal in a :where constraint";
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% A `:where` constraint tail of a published template header (Wave-T15): at least one constraint, each a proper
%% list `(Trait T ...)` or `(= (Assoc T ...) T)` of type expressions (mirrors `xa-trmp-tgx-where-p`).
% -spec xal_t15_where_p(any()) -> boolean().
xal_t15_where_p(Cs) ->
    case (is_list(Cs) andalso Cs =/= []) of true -> xal_t15_cons_p(Cs); false -> nil end.

%% Each constraint of a `:where` tail.
% -spec xal_t15_cons_p(any()) -> boolean().
xal_t15_cons_p(Cs) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> true;
        false -> case ((is_list(Cs) andalso Cs =/= []) andalso
            al_pairp(al_car(Cs)) andalso
            al_truthy(xal_xif_proper_list_p(al_car(Cs))) andalso
            is_atom(al_car(al_car(Cs))) andalso
            (not al_null(al_car(al_car(Cs)))) andalso
            al_pairp(al_cdr(al_car(Cs))) andalso
            al_truthy(xal_t15_tyx_p([al_cdr(al_car(Cs))]))) of
            true -> xal_t15_cons_p(al_cdr(Cs));
            false -> nil
        end
    end.

%% Explicit-stack test that a list of type expressions holds only symbols, non-negative integers and proper lists
%% (accepting length-indexed vector counts such as `(f64-vec 4)` in `:where` constraints).
% -spec xal_t15_tyx_p(any()) -> boolean().
xal_t15_tyx_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false -> case al_null(al_car(Stk)) of
            true -> xal_t15_tyx_p(al_cdr(Stk));
            false -> case is_atom(al_car(Stk)) of
                true -> xal_t15_tyx_p(al_cdr(Stk));
                false -> case (is_number(al_car(Stk)) andalso (not is_float(al_car(Stk))) andalso (al_car(Stk) >= 0)) of
                    true -> xal_t15_tyx_p(al_cdr(Stk));
                    false -> case (al_pairp(al_car(Stk)) andalso al_truthy(xal_xif_proper_list_p(al_car(Stk)))) of
                        true -> xal_t15_tyx_p(xal_t15_app(al_car(Stk), al_cdr(Stk)));
                        false -> nil
                    end
                end
            end
        end
    end.

%% `xs` followed by `ys`.
xal_t15_app(Xs, Ys) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Ys;
        false -> xal_t15_app_rev(lists:reverse(Xs), Ys)
    end.

%% Prepends the reversed list `rx` onto `ys`.
xal_t15_app_rev(Rx, Ys) ->
    case (Rx =:= nil orelse Rx =:= []) of
        true -> Ys;
        false -> xal_t15_app_rev(al_cdr(Rx), al_cons(al_car(Rx), Ys))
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

al_try_parse_lisp(S) when is_list(S) -> alien_rt:try_parse_lisp(S);
al_try_parse_lisp(_) -> erlang:error(badarg).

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

