% [Alien pure view (erlang) | 143 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xar_t18_unsupported/2, xar_t18_binding_p/1, xar_t18_forms/2, xar_t18_marker_p/1, xar_t18_predicate_p/1, xar_t18_render_operand/4, xar_t18_erl_symbol_spelling/1, xar_t18_go_let_type/4, xar_t18_swift_prelude/1, xar_t18_rust_fn_types/5, xar_t18_expr/4, xar_t18_static_expr/4]).

%% Report a representational gap instead of printing a call or pattern that cannot work.
% -spec xar_t18_unsupported(string(), string()) -> any().
xar_t18_unsupported(Construct, Lang) ->
    error(("render: " ++ Construct ++ " is not supported in " ++ Lang)).

%% Recognize the new binding special forms in syntax and thread-step validation.
% -spec xar_t18_binding_p(any()) -> boolean().
xar_t18_binding_p(H) ->
    ((H =:= 'if-some') orelse
        (H =:= 'when-some') orelse
        (H =:= 'if-match') orelse
        (H =:= 'when-match')).

%% Distinguish new pattern heads from ordinary calls and literals.
% local
% -spec xar_t18_head_p(any()) -> boolean().
xar_t18_head_p(P) ->
    ((is_list(P) andalso P =/= []) andalso ((al_car(P) =:= record) orelse (al_car(P) =:= ':'))).

%% Detect a new pattern even under an existing pattern constructor, excluding quoted data.
% local
% -spec xar_t18_pattern_p(any()) -> boolean().
xar_t18_pattern_p(P) ->
    case (is_list(P) andalso P =/= []) of
        true ->
            case (not (al_car(P) =:= quote)) of
                true ->
                    case xar_t18_head_p(P) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xar_t18_pattern_list_p(al_cdr(P))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Scan the children of a legacy compound pattern, never scanning quoted literals.
% local
% -spec xar_t18_pattern_list_p(any()) -> boolean().
xar_t18_pattern_list_p(Ps) ->
    case (is_list(Ps) andalso Ps =/= []) of
        true ->
            case xar_t18_pattern_p(al_car(Ps)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xar_t18_pattern_list_p(al_cdr(Ps))
            end;
        false -> nil
    end.

%% Select the new lowering only for matches that use the new syntax.
% local
% -spec xar_t18_clauses_p(any()) -> boolean().
xar_t18_clauses_p(Cs) ->
    case (is_list(Cs) andalso Cs =/= []) of
        true ->
            case case al_pairp(al_car(Cs)) of true -> xar_t18_pattern_p(caar(Cs)); false -> nil end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xar_t18_clauses_p(al_cdr(Cs))
            end;
        false -> nil
    end.

%% Check pattern heads, not arbitrary expression subtrees inside a clause.
% local
% -spec xar_t18_top_p(any()) -> boolean().
xar_t18_top_p(Cs) ->
    case (is_list(Cs) andalso Cs =/= []) of
        true ->
            case case al_pairp(al_car(Cs)) of true -> xar_t18_head_p(caar(Cs)); false -> nil end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xar_t18_top_p(al_cdr(Cs))
            end;
        false -> nil
    end.

%% Index variant owners as well as nominal members so typed matches can mix declarations.
% local
% -spec xar_t18_variants(any(), any(), map(), any()) -> map().
xar_t18_variants(Vs, Owner, Index, Acc) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> al_put(Index, ("data:" ++ al_str(Owner)), lists:reverse(Acc));
        false ->
            Name = case al_pairp(al_car(Vs)) of
                true -> caar(Vs);
                false -> al_car(Vs)
            end,
            xar_t18_variants(
                al_cdr(Vs),
                Owner,
                al_put(Index, ("variant:" ++ al_str(Name)), Owner),
                al_cons(Name, Acc)
            )
    end.

%% Drop prior declaration keys for a type name when an inner module or generic header shadows it.
% local
% -spec xar_t18_clear_type_keys(map(), atom()) -> map().
xar_t18_clear_type_keys(Acc, Name) ->
    Ns = al_str(Name),
    maps:remove(("data:" ++ Ns), maps:remove(("struct:" ++ Ns), maps:remove(("newtype:" ++ Ns), maps:remove(Name, Acc)))).

%% Keep raw aliases, newtypes, and nominal declarations available before target erasure; parameterized `data`
%% and `struct` headers index under their constructor name, while parameterized `type` and `newtype` clear keys.
% local
% -spec xar_t18_aliases(any(), map()) -> map().
xar_t18_aliases(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            H = case (is_list(F) andalso F =/= []) of
                true -> al_car(F);
                false -> nil
            end,
            Raw = case ((is_list(F) andalso F =/= []) andalso al_pairp(al_cdr(F))) of
                true -> al_car(al_cdr(F));
                false -> nil
            end,
            Name = case ((is_list(Raw) andalso Raw =/= []) andalso
                (not (H =:= type)) andalso
                (not (H =:= newtype)) andalso
                is_atom(al_car(Raw))) of
                true -> al_car(Raw);
                false -> Raw
            end,
            xar_t18_aliases(
                al_cdr(Forms),
                case ((H =:= type) andalso is_atom(Name) andalso al_pairp(al_cdr(al_cdr(F)))) of
                    true -> al_put(xar_t18_clear_type_keys(Acc, Name), Name, al_nth(2, F));
                    false -> case ((H =:= type) andalso (is_list(Raw) andalso Raw =/= []) andalso is_atom(al_car(Raw))) of
                        true -> xar_t18_clear_type_keys(Acc, al_car(Raw));
                        false -> case ((H =:= newtype) andalso is_atom(Name) andalso al_pairp(al_cdr(al_cdr(F)))) of
                            true -> al_put(xar_t18_clear_type_keys(Acc, Name), ("newtype:" ++ al_str(Name)), al_nth(2, F));
                            false -> case ((H =:= newtype) andalso (is_list(Raw) andalso Raw =/= []) andalso is_atom(al_car(Raw))) of
                                true -> xar_t18_clear_type_keys(Acc, al_car(Raw));
                                false -> case (((H =:= data) orelse (H =:= deftype)) andalso is_atom(Name)) of
                                    true -> xar_t18_variants(al_cdr(al_cdr(F)), Name, xar_t18_clear_type_keys(Acc, Name), nil);
                                    false -> case (((H =:= struct) orelse (H =:= defstruct)) andalso is_atom(Name)) of
                                        true -> al_put(xar_t18_clear_type_keys(Acc, Name), ("struct:" ++ al_str(Name)), true);
                                        false -> Acc
                                    end
                                end
                            end
                        end
                    end
                end
            )
    end.

%% Detect typed fallthrough even when there is no new explicit pattern head.
% local
% -spec xar_t18_mixed_p(any(), map(), any(), any()) -> boolean().
xar_t18_mixed_p(Cs, Index, Owner, HasNil) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> case al_truthy(Owner) of true -> HasNil; false -> nil end;
        false ->
            Pat = case al_pairp(al_car(Cs)) of
                true -> caar(Cs);
                false -> '_'
            end,
            Name = case (is_list(Pat) andalso Pat =/= []) of
                true -> al_car(Pat);
                false -> Pat
            end,
            Hit = case is_atom(Name) of
                true -> maps:get(("variant:" ++ al_str(Name)), Index, nil);
                false -> nil
            end,
            case case al_truthy(Owner) of
                true ->
                    case al_truthy(Hit) of true -> (not (Owner =:= Hit)); false -> nil end;
                false -> nil
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xar_t18_mixed_p(
                        al_cdr(Cs),
                        Index,
                        case Owner of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Hit end,
                        case HasNil of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                (Pat =:= nil orelse Pat =:= [])
                        end
                    )
            end
    end.

%% Decide the fallthrough independently of whether nested syntax needs a new emitter.
% local
% -spec xar_t18_typed_p(any(), map()) -> boolean().
xar_t18_typed_p(Cs, Index) ->
    case xar_t18_top_p(Cs) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xar_t18_mixed_p(Cs, Index, nil, nil)
    end.

%% Trigger lowering for new nested patterns and mixed ADT dispatch.
% local
% -spec xar_t18_match_p(any(), map()) -> boolean().
xar_t18_match_p(E, Index) ->
    case (al_car(E) =:= match) of
        true ->
            case xar_t18_clauses_p(al_cdr(al_cdr(E))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xar_t18_mixed_p(al_cdr(al_cdr(E)), Index, nil, nil)
            end;
        false -> nil
    end.

%% Reserve source spellings when allocating generated bindings.
% local
% -spec xar_t18_fresh(map()) -> atom().
xar_t18_fresh(Used) ->
    al_sym(xar_t15_sk_fresh_num("__xar_t18_tmp", al_len(Used), Used)).

%% Assemble an Alien conditional, eliding only compile-time-constant tests.
% local
xar_t18_if(Test, Yes, No) ->
    case (Test =:= true) of
        true -> Yes;
        false -> case (Test =:= nil orelse Test =:= []) of
            true -> No;
            false -> ['if', Test, Yes, No]
        end
    end.

%% Preserve lexical scope with the existing let emitters, without empty host blocks.
% local
xar_t18_let(Bs, Body) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Body;
        false -> ['let', Bs, Body]
    end.

%% Preserve multi-expression bodies and their final value.
% local
xar_t18_body(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Xs)) of
            true -> al_car(Xs);
            false -> al_cons(progn, Xs)
        end
    end.

%% Seal internal forms with a raw map, which the source reader never inserts as an AST argument.
% local
xar_t18_seal(Head, Operands) ->
    al_cons(Head, xar_append_fast(Operands, [#{}])).

%% Keep marker operands in the same positions as the target dispatcher expects.
% local
xar_t18_op(Head, Operands) ->
    xar_t18_seal(Head, Operands).

%% A source spelling alone is never sufficient to identify an internal renderer operation.
% local
% -spec xar_t18_sealed_p(any()) -> boolean().
xar_t18_sealed_p(Args) ->
    case (is_list(Args) andalso Args =/= []) of
        true ->
            case al_null(al_cdr(Args)) of
                true -> is_map(al_car(Args));
                false -> xar_t18_sealed_p(al_cdr(Args))
            end;
        false -> nil
    end.

%% Keep kind checks separate from ordinary user calls and host truthiness.
% local
xar_t18_kind(Ty, V) ->
    xar_t18_op('__xar_t18_kind', [Ty, V]).

%% Build an ordered nominal union from the target-visible declared variant headers.
% local
xar_t18_nominal_any(Names, V, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> nil;
                false -> case al_null(al_cdr(Acc)) of
                    true -> al_car(Acc);
                    false -> al_cons('or', lists:reverse(Acc))
                end
            end;
        false ->
            xar_t18_nominal_any(
                al_cdr(Names),
                V,
                al_cons(xar_t18_op('__xar_t18_nominal', [al_car(Names), V]), Acc)
            )
    end.

%% Drop a constant true from a structural conjunction without reordering its real tests.
% local
xar_t18_real_tests(Tests, Acc) ->
    case (Tests =:= nil orelse Tests =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Tests) =:= true) of
            true -> xar_t18_real_tests(al_cdr(Tests), Acc);
            false -> xar_t18_real_tests(al_cdr(Tests), al_cons(al_car(Tests), Acc))
        end
    end.

%% Combine short-circuit structural tests without emitting unary or redundant logical operators.
% local
xar_t18_all(Tests) ->
    Xs = xar_t18_real_tests(Tests, nil),
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_null(al_cdr(Xs)) of
            true -> al_car(Xs);
            false -> al_cons('and', Xs)
        end
    end.

%% Match a sequence of alternative type predicates, preserving their short-circuit order.
% local
% -spec xar_t18_type_any(any(), any(), any(), any(), string(), any()) -> any().
xar_t18_type_any(Ts, V, Aliases, Seen, Lang, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> nil;
                false -> case al_null(al_cdr(Acc)) of
                    true -> al_car(Acc);
                    false -> al_cons('or', lists:reverse(Acc))
                end
            end;
        false ->
            xar_t18_type_any(
                al_cdr(Ts),
                V,
                Aliases,
                Seen,
                Lang,
                al_cons(xar_t18_type_test(al_car(Ts), V, Aliases, Seen, Lang), Acc)
            )
    end.

%% Emit a closed-record size check using presence rather than the truth value of fields.
% local
xar_t18_size_test(V, Ps) ->
    xar_t18_seal('__xar_t18_exact', al_cons(V, Ps)).

%% Structural equality must not call a user definition named equal.
% local
xar_t18_equal(A, B) ->
    xar_t18_op('__xar_t18_equal', [A, B]).

%% Validate/translate a record type's fields, only testing present optional fields.
% local
% -spec xar_t18_record_type(any(), any(), any(), any(), string(), any(), any()) -> any().
xar_t18_record_type(Fs, V, Aliases, Seen, Lang, Checks, Counts) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> xar_t18_all(lists:reverse(al_cons(xar_t18_size_test(V, Counts), Checks)));
        false -> case (al_car(Fs) =:= '&open') of
            true -> xar_t18_all(lists:reverse(Checks));
            false -> case (not (al_pairp(al_car(Fs)) andalso al_pairp(al_cdr(al_car(Fs))))) of
                true -> xar_t18_record_type(al_cdr(Fs), V, Aliases, Seen, Lang, Checks, Counts);
                false -> F = al_car(Fs),
                Key = [quote, al_car(F)],
                Opt = ((al_car(al_cdr(F)) =:= ':opt') andalso al_pairp(al_cdr(al_cdr(F)))),
                Has = xar_t18_op('__xar_t18_map_has', [V, Key]),
                Ty = case al_truthy(Opt) of
                    true -> al_nth(2, F);
                    false -> al_car(al_cdr(F))
                end,
                Test = xar_t18_type_test(Ty, xar_t18_op('__xar_t18_map_get', [V, Key]), Aliases, Seen, Lang),
                xar_t18_record_type(
                    al_cdr(Fs),
                    V,
                    Aliases,
                    Seen,
                    Lang,
                    al_cons(case al_truthy(Opt) of
                        true -> ['or', ['not', Has], Test];
                        false -> ['and', Has, Test]
                    end, Checks),
                    al_cons(case al_truthy(Opt) of
                        true -> ['if', Has, 1, 0];
                        false -> 1
                    end, Counts)
                )
            end
        end
    end.

%% True when a normalized primitive type name is provably disjoint from `str`/`string`/`slice` and `bool`/`boolean`.
% local
% -spec xar_t18_str_disjoint_prim_p(string()) -> boolean().
xar_t18_str_disjoint_prim_p(Nm) ->
    ((Nm =:= "nil") orelse
        (Nm =:= "i64") orelse
        (Nm =:= "fixnum") orelse
        (Nm =:= "int") orelse
        (Nm =:= "f64") orelse
        (Nm =:= "float") orelse
        (Nm =:= "f32") orelse
        (Nm =:= "num") orelse
        (Nm =:= "number") orelse
        (Nm =:= "sym") orelse
        (Nm =:= "symbol") orelse
        (Nm =:= "i64-vec") orelse
        (Nm =:= "f64-vec") orelse
        (Nm =:= "f32-vec") orelse
        (Nm =:= "i32-vec") orelse
        (Nm =:= "u8-vec") orelse
        (Nm =:= "map") orelse
        (Nm =:= "vec") orelse
        (Nm =:= "vector") orelse
        (Nm =:= "pvec") orelse
        (Nm =:= "list") orelse
        (Nm =:= "pair") orelse
        (Nm =:= "tuple") orelse
        (Nm =:= "fn") orelse
        (Nm =:= "pid") orelse
        (Nm =:= "future")).

%% True when a compound type head always builds a non-string runtime representation.
% local
% -spec xar_t18_str_disjoint_head_p(string()) -> boolean().
xar_t18_str_disjoint_head_p(Hn) ->
    ((Hn =:= "record") orelse
        (Hn =:= "map") orelse
        (Hn =:= "vec") orelse
        (Hn =:= "vector") orelse
        (Hn =:= "pvec") orelse
        (Hn =:= "list") orelse
        (Hn =:= "pair") orelse
        (Hn =:= "tuple") orelse
        (Hn =:= "fn") orelse
        (Hn =:= "pid") orelse
        (Hn =:= "future")).

%% Verify every alternative in a union type is provably disjoint from `str`.
% local
% -spec xar_t18_str_disjoint_all_p(any(), map(), integer()) -> boolean().
xar_t18_str_disjoint_all_p(Ts, Aliases, Fuel) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> true;
        false -> case (not (is_list(Ts) andalso Ts =/= [])) of
            true -> nil;
            false -> case al_truthy(xar_t18_str_disjoint_p(al_car(Ts), Aliases, Fuel)) of
                true -> xar_t18_str_disjoint_all_p(al_cdr(Ts), Aliases, Fuel);
                false -> nil
            end
        end
    end.

%% Return `t` only when every runtime value in `raw-ty` provably cannot be a `str`/`string`/`slice`;
%% fails closed (`nil`) on `str`, `any`, unknown type variables, fuel exhaustion, or unrecognized forms.
% local
% -spec xar_t18_str_disjoint_p(any(), map(), integer()) -> boolean().
xar_t18_str_disjoint_p(RawTy, Aliases, Fuel) ->
    case (Fuel =< 0) of
        true -> nil;
        false -> case (RawTy =:= nil orelse RawTy =:= []) of
            true -> true;
            false -> case is_atom(RawTy) of
                true -> Ns = al_str(RawTy),
                case maps:is_key(RawTy, Aliases) of
                    true -> xar_t18_str_disjoint_p(maps:get(RawTy, Aliases, nil), Aliases, al_wrap((Fuel - 1)));
                    false -> case maps:is_key(("newtype:" ++ Ns), Aliases) of
                        true -> xar_t18_str_disjoint_p(maps:get(("newtype:" ++ Ns), Aliases, nil), Aliases, al_wrap((Fuel - 1)));
                        false -> case (maps:is_key(("struct:" ++ Ns), Aliases) orelse maps:is_key(("data:" ++ Ns), Aliases)) of
                            true -> true;
                            false -> xar_t18_str_disjoint_prim_p(xar_t18_st_ty_name(RawTy))
                        end
                    end
                end;
                false -> case (is_list(RawTy) andalso RawTy =/= []) of
                    true -> Hd = al_car(RawTy),
                    case (Hd =:= quote) of
                        true -> (al_pairp(al_cdr(RawTy)) andalso
                            al_null(al_cdr(al_cdr(RawTy))) andalso
                            (not is_list(al_car(al_cdr(RawTy)))));
                        false -> case (Hd =:= '?') of
                            true -> case al_pairp(al_cdr(RawTy)) of
                                true ->
                                    case al_null(al_cdr(al_cdr(RawTy))) of
                                        true ->
                                            xar_t18_str_disjoint_p(al_car(al_cdr(RawTy)), Aliases, al_wrap((Fuel - 1)));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                            false -> case (Hd =:= 'or') of
                                true -> case al_pairp(al_cdr(RawTy)) of
                                    true ->
                                        xar_t18_str_disjoint_all_p(al_cdr(RawTy), Aliases, al_wrap((Fuel - 1)));
                                    false -> nil
                                end;
                                false -> case (is_atom(Hd) andalso
                                    (maps:is_key(("struct:" ++ al_str(Hd)), Aliases) orelse
                                        maps:is_key(("data:" ++ al_str(Hd)), Aliases))) of
                                    true -> true;
                                    false -> case (is_atom(Hd) andalso al_truthy(xar_t18_str_disjoint_head_p(xar_t18_st_ty_name(Hd)))) of
                                        true -> true;
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end;
                    false -> nil
                end
            end
        end
    end.

%% True when expression `v` has a known static type in `aliases` that is provably disjoint from `str`.
% local
% -spec xar_t18_value_str_disjoint_p(any(), map()) -> boolean().
xar_t18_value_str_disjoint_p(V, Aliases) ->
    RawTy = xar_t18_value_type(V, Aliases),
    case (not (RawTy =:= nil orelse RawTy =:= [])) of
        true ->
            xar_t18_str_disjoint_p(RawTy, Aliases, 24);
        false -> nil
    end.

%% True when Swift or Kotlin tests `sym`/`symbol` on a value whose static type excludes `str`.
% local
% -spec xar_t18_sk_sym_disjoint_p(any(), any(), map(), string()) -> boolean().
xar_t18_sk_sym_disjoint_p(Ty, V, Aliases, Lang) ->
    case ((Lang =:= "swift") orelse (Lang =:= "kotlin")) of
        true ->
            case al_truthy(xar_str_eq2(xar_t18_st_ty_name(Ty), "sym", "symbol")) of
                true ->
                    xar_t18_value_str_disjoint_p(V, Aliases);
                false -> nil
            end;
        false -> nil
    end.

%% Expand aliases and composite predicates before sending runtime kinds to target emitters.
% local
% -spec xar_t18_type_test(any(), any(), map(), map(), string()) -> any().
xar_t18_type_test(Ty, V, Aliases, Seen, Lang) ->
    case (Ty =:= any) of
        true -> true;
        false -> case (is_atom(Ty) andalso maps:is_key(Ty, Aliases)) of
            true -> case maps:is_key(Ty, Seen) of
                true -> xar_t18_unsupported("recursive record type pattern", Lang);
                false -> xar_t18_type_test(maps:get(Ty, Aliases, nil), V, Aliases, al_put(Seen, Ty, true), Lang)
            end;
            false -> case (is_atom(Ty) andalso maps:is_key(("data:" ++ al_str(Ty)), Aliases)) of
                true -> xar_t18_nominal_any(maps:get(("data:" ++ al_str(Ty)), Aliases, nil), V, nil);
                false -> case (is_atom(Ty) andalso maps:is_key(("struct:" ++ al_str(Ty)), Aliases)) of
                    true -> xar_t18_op('__xar_t18_nominal', [Ty, V]);
                    false -> case (not (is_list(Ty) andalso Ty =/= [])) of
                        true -> case al_truthy(xar_t18_sk_sym_disjoint_p(Ty, V, Aliases, Lang)) of
                            true -> xar_t18_op('__xar_t18_sym_kind', [V]);
                            false -> xar_t18_kind(Ty, V)
                        end;
                        false -> case (al_car(Ty) =:= quote) of
                            true -> xar_t18_equal(V, Ty);
                            false -> case (is_atom(al_car(Ty)) andalso maps:is_key(("data:" ++ al_str(al_car(Ty))), Aliases)) of
                                true -> xar_t18_nominal_any(maps:get(("data:" ++ al_str(al_car(Ty))), Aliases, nil), V, nil);
                                false -> case (is_atom(al_car(Ty)) andalso maps:is_key(("struct:" ++ al_str(al_car(Ty))), Aliases)) of
                                    true -> xar_t18_op('__xar_t18_nominal', [al_car(Ty), V]);
                                    false -> case (al_car(Ty) =:= '?') of
                                        true -> ['or', xar_t18_kind(nil, V), xar_t18_type_test(al_car(al_cdr(Ty)), V, Aliases, Seen, Lang)];
                                        false -> case (al_car(Ty) =:= 'or') of
                                            true -> xar_t18_type_any(al_cdr(Ty), V, Aliases, Seen, Lang, nil);
                                            false -> case (al_car(Ty) =:= record) of
                                                true -> xar_t18_record_type(al_cdr(Ty), V, Aliases, Seen, Lang, [xar_t18_kind(map, V)], nil);
                                                false -> case (al_car(Ty) =:= tuple) of
                                                    true -> xar_t18_kind(vec, V);
                                                    false -> case ((al_car(Ty) =:= map) orelse
                                                        (al_car(Ty) =:= vec) orelse
                                                        (al_car(Ty) =:= list) orelse
                                                        (al_car(Ty) =:= fn) orelse
                                                        (al_car(Ty) =:= pid) orelse
                                                        (al_car(Ty) =:= future)) of
                                                        true -> xar_t18_kind(al_car(Ty), V);
                                                        false -> xar_t18_unsupported(("type pattern " ++ format_sexp(Ty)), Lang)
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

%% Narrow a plain binder to a host representation only after the successful predicate.
% local
xar_t18_narrow(Ty, V) ->
    case ((Ty =:= i64) orelse
        (Ty =:= fixnum) orelse
        (Ty =:= int) orelse
        (Ty =:= f64) orelse
        (Ty =:= str)) of
        true -> xar_t18_op('__xar_t18_as', [Ty, V]);
        false -> V
    end.

%% Narrow a typed-pattern binder, emitting the str-disjoint symbol narrow for Swift and Kotlin only on plain binders.
% local
% -spec xar_t18_narrow_for(any(), any(), any(), map(), string()) -> any().
xar_t18_narrow_for(Pat, Ty, V, Aliases, Lang) ->
    Base = xar_t18_base_type(Ty, Aliases, 24),
    case (is_atom(Pat) andalso
        (not (Pat =:= nil orelse Pat =:= [])) andalso
        (not (Pat =:= true)) andalso
        (not (Pat =:= '_')) andalso
        al_truthy(xar_t18_sk_sym_disjoint_p(Base, V, Aliases, Lang))) of
        true -> xar_t18_op('__xar_t18_sym_as', [V]);
        false -> xar_t18_narrow(Ty, V)
    end.

%% Match records and types recursively; each plan carries a pure test and ordered bindings.
% local
% -spec xar_t18_plan(any(), any(), any(), string()) -> any().
xar_t18_plan(P, V, Aliases, Lang) ->
    case (P =:= '_') of
        true -> al_vec([true, nil]);
        false -> case (P =:= nil orelse P =:= []) of
            true -> al_vec([xar_t18_kind(nil, V), nil]);
            false -> case (P =:= true) of
                true -> al_vec([xar_t18_equal(V, true), nil]);
                false -> case is_atom(P) of
                    true -> al_vec([true, [[P, V]]]);
                    false -> case (not (is_list(P) andalso P =/= [])) of
                        true -> al_vec([xar_t18_equal(V, P), nil]);
                        false -> case (al_car(P) =:= quote) of
                            true -> al_vec([xar_t18_equal(V, P), nil]);
                            false -> case (al_car(P) =:= ':') of
                                true -> case (not (xar_proper_list_len(P) =:= 3)) of
                                    true -> error(("Match error: type pattern expects (: pattern type), got " ++ format_sexp(P)));
                                    false ->
                                        Ty = al_nth(2, P),
                                        Sub = xar_t18_plan(
                                            al_car(al_cdr(P)),
                                            xar_t18_narrow_for(al_car(al_cdr(P)), Ty, V, Aliases, Lang),
                                            Aliases,
                                            Lang
                                        ),
                                        al_vec([xar_t18_all([xar_t18_type_test(Ty, V, Aliases, #{}, Lang), al_at(Sub, 0)]), al_at(Sub, 1)])
                                end;
                                false -> case (al_car(P) =:= record) of
                                    true -> xar_t18_record_plan(al_cdr(P), V, Aliases, Lang, #{}, [xar_t18_kind(map, V)], nil, nil);
                                    false -> case (al_car(P) =:= 'or') of
                                        true -> xar_t18_or_plan(al_cdr(P), V, Aliases, Lang, nil);
                                        false -> xar_t18_unsupported(("nested pattern " ++ format_sexp(P)), Lang)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% A default belongs to the whole arm and has no defined order inside an alternative.
% local
% -spec xar_t18_default_binds_p(any()) -> boolean().
xar_t18_default_binds_p(Bs) ->
    case (is_list(Bs) andalso Bs =/= []) of
        true ->
            case al_nth(2, al_car(Bs)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xar_t18_default_binds_p(al_cdr(Bs))
            end;
        false -> nil
    end.

%% Match refutable alternatives that bind nothing; binding alternatives need a selection slot.
% local
% -spec xar_t18_or_plan(any(), any(), any(), string(), any()) -> any().
xar_t18_or_plan(Ps, V, Aliases, Lang, Ts) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> case (Ts =:= nil orelse Ts =:= []) of
            true -> error("Match error: invalid or-pattern");
            false -> al_vec([al_cons('or', lists:reverse(Ts)), nil])
        end;
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> error("Match error: invalid or-pattern");
            false -> P = xar_t18_plan(al_car(Ps), V, Aliases, Lang),
            Bs = al_at(P, 1),
            case al_truthy(xar_t18_default_binds_p(Bs)) of
                true -> error("Match error: record pattern defaults are not allowed inside an or pattern");
                false -> case (not (Bs =:= nil orelse Bs =:= [])) of
                    true -> xar_t18_unsupported("binding or pattern within a typed arm", Lang);
                    false -> xar_t18_or_plan(al_cdr(Ps), V, Aliases, Lang, al_cons(al_at(P, 0), Ts))
                end
            end
        end
    end.

%% Decode a field without treating keys, type expressions, or defaults as pattern binders.
% local
xar_t18_field(F) ->
    N = xar_proper_list_len(F),
    K = case (is_list(F) andalso F =/= []) of
        true -> al_car(F);
        false -> nil
    end,
    Ks = case is_atom(K) of
        true -> al_str(K);
        false -> ""
    end,
    Opt = ((is_list(F) andalso F =/= []) andalso
        al_pairp(al_cdr(F)) andalso
        (al_car(al_cdr(F)) =:= ':opt')),
    case ((not (is_list(F) andalso F =/= [])) orelse
        (N < 1) orelse
        (N > 4) orelse
        (al_truthy(Opt) andalso (N < 3)) orelse
        ((not al_truthy(Opt)) andalso (N > 2))) of
        true -> error(("Match error: malformed record field pattern " ++ format_sexp(F) ++ ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"));
        false -> case (not ((al_len(Ks) > 1) andalso al_truthy(string_eq_at(Ks, 0, ":")))) of
            true -> error(("Match error: record pattern key must be a keyword symbol, got " ++ format_sexp(K)));
            false -> Dflt = (N =:= 4),
            Pat = case (N =:= 1) of
                true -> al_sym(al_sub(Ks, 1, al_len(Ks)));
                false -> case al_truthy(Opt) of
                    true -> al_nth(2, F);
                    false -> al_car(al_cdr(F))
                end
            end,
            case (al_truthy(Dflt) andalso (not ((Pat =:= nil orelse Pat =:= []) orelse is_atom(Pat)))) of
                true -> error(("Match error: record pattern default for " ++ Ks ++ " needs a binder or _ (a refutable pattern cannot follow a default)"));
                false -> case ((al_truthy(Dflt) orelse (N =:= 1)) andalso
                    ((Pat =:= true) orelse
                        (Pat =:= nil orelse Pat =:= []) orelse
                        (is_atom(Pat) andalso (al_str(Pat) =:= "nil")))) of
                    true -> error(("Match error: record pattern pun " ++ format_sexp(F) ++ " cannot bind " ++ case (Pat =:= nil orelse Pat =:= []) of
    true -> "nil";
    false -> al_str(Pat)
end ++ "; write (" ++ Ks ++ " name)"));
                    false -> al_vec([
                        K,
                        Pat,
                        Opt,
                        Dflt,
                        case al_truthy(Dflt) of
                            true -> al_nth(3, F);
                            false -> nil
                        end
                    ])
                end
            end
        end
    end.

%% Retain local parameter annotations for native fields that would otherwise erase to host `any`.
% local
% -spec xar_t18_parameters(any(), map()) -> map().
xar_t18_parameters(Ps, Index) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Index;
        false ->
            P = al_car(Ps),
            xar_t18_parameters(
                al_cdr(Ps),
                case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P))) of
                    true -> al_put(Index, ("value:" ++ al_str(al_car(P))), al_car(al_cdr(P)));
                    false -> case is_atom(P) of
                        true -> al_put(Index, ("value:" ++ al_str(P)), nil);
                        false -> Index
                    end
                end
            )
    end.

%% Chase raw aliases independently of the types rendered into host signatures.
% local
% -spec xar_t18_base_type(any(), map(), integer()) -> any().
xar_t18_base_type(Ty, Index, Fuel) ->
    case ((Fuel > 0) andalso is_atom(Ty) andalso maps:is_key(Ty, Index)) of
        true -> xar_t18_base_type(maps:get(Ty, Index, nil), Index, al_wrap((Fuel - 1)));
        false -> Ty
    end.

%% Find a declared field type; `any` means that the declaration cannot narrow this key.
% local
% -spec xar_t18_field_type(any(), any(), map()) -> any().
xar_t18_field_type(Raw, Key, Index) ->
    Ty = xar_t18_base_type(Raw, Index, 24),
    case ((is_list(Ty) andalso Ty =/= []) andalso (al_car(Ty) =:= record)) of
        true -> xar_t18_field_type_loop(al_cdr(Ty), Key);
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso (al_car(Ty) =:= map)) of
            true -> al_nth(2, Ty);
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso (al_car(Ty) =:= '?')) of
                true -> xar_t18_field_type(al_car(al_cdr(Ty)), Key, Index);
                false -> case ((is_list(Ty) andalso Ty =/= []) andalso (al_car(Ty) =:= 'or')) of
                    true -> xar_t18_field_type_union(al_cdr(Ty), Key, Index, nil);
                    false -> any
                end
            end
        end
    end.

%% Search record fields, distinguishing impossible keys in closed records from unknown open rows.
% local
xar_t18_field_type_loop(Fs, Key) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> nil;
        false -> case (al_car(Fs) =:= '&open') of
            true -> any;
            false -> case (not (al_pairp(al_car(Fs)) andalso al_pairp(al_cdr(al_car(Fs))))) of
                true -> any;
                false -> case (caar(Fs) =:= Key) of
                    true -> case ((al_car(al_cdr(al_car(Fs))) =:= ':opt') andalso al_pairp(al_cdr(al_cdr(al_car(Fs))))) of
                        true -> al_nth(2, al_car(Fs));
                        false -> al_car(al_cdr(al_car(Fs)))
                    end;
                    false -> xar_t18_field_type_loop(al_cdr(Fs), Key)
                end
            end
        end
    end.

%% Keep a native field type only when all possible union projections agree on it.
% local
% -spec xar_t18_field_type_union(any(), any(), map(), any()) -> any().
xar_t18_field_type_union(Ts, Key, Index, Hit) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> Hit;
        false ->
            Ty = xar_t18_field_type(al_car(Ts), Key, Index),
            case (Ty =:= nil orelse Ty =:= []) of
                true -> xar_t18_field_type_union(al_cdr(Ts), Key, Index, Hit);
                false -> case ((Hit =:= nil orelse Hit =:= []) orelse (Ty =:= Hit)) of
                    true -> xar_t18_field_type_union(al_cdr(Ts), Key, Index, Ty);
                    false -> any
                end
            end
    end.

%% Recover the raw type of the scrutinee, a narrowed/nonnil wrapper, or a nested record projection.
% local
% -spec xar_t18_value_type(any(), map()) -> any().
xar_t18_value_type(V, Index) ->
    case is_atom(V) of
        true -> maps:get(("value:" ++ al_str(V)), Index, nil);
        false -> case ((is_list(V) andalso V =/= []) andalso (al_car(V) =:= '__xar_t18_map_get')) of
            true -> xar_t18_field_type(
                xar_t18_value_type(al_car(al_cdr(V)), Index),
                al_car(al_cdr(al_nth(2, V))),
                Index
            );
            false -> case ((is_list(V) andalso V =/= []) andalso (al_car(V) =:= '__xar_t18_nonnil')) of
                true -> Inner = xar_t18_value_type(al_car(al_cdr(V)), Index),
                case (Inner =:= nil orelse Inner =:= []) of
                    true -> nil;
                    false -> xar_t18_nonnil_type(Inner, Index)
                end;
                false -> case ((is_list(V) andalso V =/= []) andalso (al_car(V) =:= '__xar_t18_as')) of
                    true -> al_car(al_cdr(V));
                    false -> case ((is_list(V) andalso V =/= []) andalso (al_car(V) =:= '__xar_t18_sym_as')) of
                        true -> sym;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Use projected scalar types only in hosts that require an explicit narrowing conversion.
% local
% -spec xar_t18_native_field(string(), any(), any(), any(), map()) -> any().
xar_t18_native_field(Lang, Key, V, Rhs, Index) ->
    case ((Lang =:= "go") orelse (Lang =:= "cpp") orelse (Lang =:= "swift") orelse (Lang =:= "kotlin")) of
        true ->
            xar_t18_narrow(
                xar_t18_base_type(xar_t18_field_type(xar_t18_value_type(V, Index), Key, Index), Index, 24),
                Rhs
            );
        false -> Rhs
    end.

%% Append a field's test and delayed binding, checking closed-map size after all field tests.
% local
% -spec xar_t18_record_plan(any(), any(), any(), string(), any(), any(), any(), any()) -> any().
xar_t18_record_plan(Fs, V, Aliases, Lang, Seen, Tests, Counts, Bs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> al_vec([
            xar_t18_all(lists:reverse(al_cons(xar_t18_size_test(V, Counts), Tests))),
            lists:reverse(Bs)
        ]);
        false -> case (not (is_list(Fs) andalso Fs =/= [])) of
            true -> error("Match error: malformed record pattern");
            false -> case (al_car(Fs) =:= '&open') of
                true -> case al_null(al_cdr(Fs)) of
                    true -> al_vec([xar_t18_all(lists:reverse(Tests)), lists:reverse(Bs)]);
                    false -> error("Match error: &open must end a record pattern")
                end;
                false -> F = xar_t18_field(al_car(Fs)),
                K = al_at(F, 0),
                Pat = al_at(F, 1),
                Opt = al_at(F, 2),
                Dflt = al_at(F, 3),
                Key = [quote, K],
                HasKey = xar_t18_op('__xar_t18_map_has', [V, Key]),
                Read = xar_t18_op(
                    case ((Lang =:= "rust") andalso (al_truthy(Dflt) orelse (not al_truthy(Opt)))) of
                        true -> '__xar_t18_map_get_req';
                        false -> '__xar_t18_map_get'
                    end,
                    [V, Key]
                ),
                CanNarrow = case Dflt of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        ((not al_truthy(Opt)) andalso
                            is_atom(Pat) andalso
                            (not (Pat =:= nil orelse Pat =:= [])) andalso
                            (not (Pat =:= true)) andalso
                            (not (Pat =:= '_')))
                end,
                Sub = case al_truthy(Dflt) of
                    true -> al_vec([
                        true,
                        [[Pat, xar_t18_native_field(Lang, K, V, ['if', HasKey, Read, al_at(F, 4)], Aliases), true]]
                    ]);
                    false -> case al_truthy(CanNarrow) of
                        true -> xar_t18_plan(Pat, xar_t18_native_field(Lang, K, V, Read, Aliases), Aliases, Lang);
                        false -> xar_t18_plan(Pat, Read, Aliases, Lang)
                    end
                end,
                case maps:is_key(K, Seen) of
                    true -> error(("Match error: duplicate record pattern key " ++ format_sexp(K)));
                    false ->
                        xar_t18_record_plan(
                            al_cdr(Fs),
                            V,
                            Aliases,
                            Lang,
                            al_put(Seen, K, true),
                            al_cons(case al_truthy(Opt) of
                                true -> al_at(Sub, 0);
                                false -> xar_t18_all([HasKey, al_at(Sub, 0)])
                            end, Tests),
                            al_cons(case al_truthy(Opt) of
                                true -> ['if', HasKey, 1, 0];
                                false -> 1
                            end, Counts),
                            xar_rev_append(al_at(Sub, 1), Bs)
                        )
                end
            end
        end
    end.

%% Allocate temporaries for defaults before introducing user binders in guard/body scope.
% local
% -spec xar_t18_binds(any(), map(), any(), any(), any(), any()) -> any().
xar_t18_binds(Bs, Used, Gate, Observe, Outer, Local) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> al_vec([lists:reverse(Outer), lists:reverse(Local), Used]);
        false ->
            B = al_car(Bs),
            Name = al_car(B),
            Rhs = al_car(al_cdr(B)),
            case al_truthy(al_nth(2, B)) of
                true ->
                    Live = case (not (Name =:= '_')) of true -> xar_t18_uses_p(Name, Observe); false -> nil end,
                    Tmp = case al_truthy(Live) of
                        true -> xar_t18_fresh(Used);
                        false -> '_'
                    end,
                    xar_t18_binds(
                        al_cdr(Bs),
                        case al_truthy(Live) of
                            true -> al_put(Used, al_str(Tmp), true);
                            false -> Used
                        end,
                        Gate,
                        Observe,
                        al_cons([Tmp, xar_t18_if(Gate, Rhs, nil)], Outer),
                        case al_truthy(Live) of
                            true -> al_cons([Name, Tmp], Local);
                            false -> Local
                        end
                    );
                false -> xar_t18_binds(al_cdr(Bs), Used, Gate, Observe, Outer, al_cons(B, Local))
            end
    end.

%% Find a generated source binder use when deciding whether its target needs a declaration.
% local
% -spec xar_t18_uses_p(any(), any()) -> boolean().
xar_t18_uses_p(X, E) ->
    case (X =:= E) of
        true -> true;
        false -> case (not (is_list(E) andalso E =/= [])) of
            true -> nil;
            false -> case (al_car(E) =:= quote) of
                true -> nil;
                false -> case xar_t18_uses_p(X, al_car(E)) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xar_t18_uses_p(X, al_cdr(E))
                end
            end
        end
    end.

%% Preserve order and omit dead pattern locals (defaults still evaluate in their own phase).
% local
xar_t18_live_binds(Bs, E) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> nil;
        false -> case al_truthy(xar_t18_uses_p(caar(Bs), E)) of
            true -> al_cons(al_car(Bs), xar_t18_live_binds(al_cdr(Bs), E));
            false -> xar_t18_live_binds(al_cdr(Bs), E)
        end
    end.

%% Emit one typed arm, with guards running after defaults and fallback outside every user binder.
% local
% -spec xar_t18_arm(any(), any(), any(), any(), any(), map()) -> any().
xar_t18_arm(P, Tst, Body, Guard, Next, Used) ->
    case (Guard =:= nil orelse Guard =:= []) of
        true ->
            Bs = xar_t18_binds(P, Used, true, Body, nil, nil),
            xar_t18_if(
                Tst,
                xar_t18_let(al_at(Bs, 0), xar_t18_let(xar_t18_live_binds(al_at(Bs, 1), Body), Body)),
                Next
            );
        false ->
            Ok = xar_t18_fresh(Used),
            Bs_1 = xar_t18_binds(P, al_put(Used, al_str(Ok), true), Ok, [al_car(Guard), Body], nil, nil),
            xar_t18_let(
                [[Ok, Tst]],
                xar_t18_let(
                    al_at(Bs_1, 0),
                    xar_t18_if(
                        ['and', Ok, xar_t18_let(xar_t18_live_binds(al_at(Bs_1, 1), al_car(Guard)), al_car(Guard))],
                        xar_t18_let(xar_t18_live_binds(al_at(Bs_1, 1), Body), Body),
                        Next
                    )
                )
            )
    end.

%% Track the structural prefix, its private temporaries, and the delayed user bindings.
% local
% -spec xar_t18_probe_state(any(), any(), any(), map()) -> list().
xar_t18_probe_state(Gate, Steps, Bs, Used) ->
    al_vec([Gate, Steps, Bs, Used]).

%% Schedule a structural test behind the previous successful prefix, keeping later probes lazy.
% local
% -spec xar_t18_probe_test(any(), list()) -> list().
xar_t18_probe_test(Test, State) ->
    Gate = al_at(State, 0),
    xar_t18_probe_state(
        case (Test =:= true) of
            true -> Gate;
            false -> case (Gate =:= true) of
                true -> Test;
                false -> ['and', Gate, Test]
            end
        end,
        al_at(State, 1),
        al_at(State, 2),
        al_at(State, 3)
    ).

%% Materialize one temporary in the phase that owns it without introducing a pattern binder.
% local
% -spec xar_t18_probe_slot(any(), list()) -> any().
xar_t18_probe_slot(Rhs, State) ->
    Used = al_at(State, 3),
    Tmp = xar_t18_fresh(Used),
    {values, Tmp, xar_t18_probe_state(
    al_at(State, 0),
    al_cons([Tmp, Rhs], al_at(State, 1)),
    al_at(State, 2),
    al_put(Used, al_str(Tmp), true)
)}.

%% Cache a gate before its expression is shared by several subsequent structural operations.
% local
% -spec xar_t18_probe_gate(list()) -> list().
xar_t18_probe_gate(State) ->
    Gate = al_at(State, 0),
    case (not (is_list(Gate) andalso Gate =/= [])) of
        true -> State;
        false ->
            {values, G, S} = xar_t18_probe_slot(Gate, State),
            xar_t18_probe_state(G, al_at(S, 1), al_at(S, 2), al_at(S, 3))
    end.

%% Save the existing non-record plan's bindings after checking its predicate.
% local
% -spec xar_t18_probe_plan(list(), list()) -> list().
xar_t18_probe_plan(Plan, State) ->
    S = xar_t18_probe_test(al_at(Plan, 0), State),
    xar_t18_probe_state(
        al_at(S, 0),
        al_at(S, 1),
        xar_rev_append(al_at(Plan, 1), al_at(S, 2)),
        al_at(S, 3)
    ).

%% Descend through a type predicate before projecting any structural children of its pattern.
% local
% -spec xar_t18_probe_pattern(any(), any(), any(), string(), list()) -> list().
xar_t18_probe_pattern(P, V, Aliases, Lang, State) ->
    case ((is_list(P) andalso P =/= []) andalso (al_car(P) =:= record)) of
        true -> xar_t18_probe_fields(
            al_cdr(P),
            V,
            Aliases,
            Lang,
            xar_t18_probe_test(xar_t18_kind(map, V), State),
            #{},
            nil
        );
        false -> case ((is_list(P) andalso P =/= []) andalso
            (al_car(P) =:= ':') andalso
            (xar_proper_list_len(P) =:= 3)) of
            true -> Ty = al_nth(2, P),
            xar_t18_probe_pattern(
                al_car(al_cdr(P)),
                xar_t18_narrow(Ty, V),
                Aliases,
                Lang,
                xar_t18_probe_test(xar_t18_type_test(Ty, V, Aliases, #{}, Lang), State)
            );
            false -> case ((is_list(P) andalso P =/= []) andalso al_truthy(xar_t18_known_nominal_p(al_car(P), Aliases))) of
                true -> xar_t18_probe_nominal(
                    al_cdr(P),
                    al_car(P),
                    V,
                    0,
                    Aliases,
                    Lang,
                    xar_t18_probe_test(xar_t18_op('__xar_t18_nominal', [al_car(P), V]), State)
                );
                false -> case (is_atom(P) andalso al_truthy(xar_t18_owner(P, Aliases))) of
                    true -> xar_t18_probe_test(xar_t18_op('__xar_t18_nominal', [P, V]), State);
                    false -> xar_t18_probe_plan(xar_t18_plan(P, V, Aliases, Lang), State)
                end
            end
        end
    end.

%% Only declared structs and variants have a stable target projection.
% local
% -spec xar_t18_known_nominal_p(any(), map()) -> boolean().
xar_t18_known_nominal_p(H, Index) ->
    case is_atom(H) of
        true ->
            case maps:is_key(("struct:" ++ al_str(H)), Index) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xar_t18_owner(H, Index)
            end;
        false -> nil
    end.

%% Descend through nominal fields in source order without executing an outer binder early.
% local
% -spec xar_t18_probe_nominal(any(), any(), any(), integer(), any(), string(), list()) -> list().
xar_t18_probe_nominal(Ps, Name, V, I, Aliases, Lang, State) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> State;
        false ->
            xar_t18_probe_nominal(
                al_cdr(Ps),
                Name,
                V,
                al_wrap((I + 1)),
                Aliases,
                Lang,
                xar_t18_probe_pattern(al_car(Ps), xar_t18_op('__xar_t18_field', [Name, V, I]), Aliases, Lang, State)
            )
    end.

%% Read each field once. Presence is looked up separately only for a nil read.
% local
% -spec xar_t18_probe_field(any(), any(), any(), string(), list()) -> any().
xar_t18_probe_field(F, V, Aliases, Lang, State) ->
    S = xar_t18_probe_gate(State),
    Gate = al_at(S, 0),
    Key = [quote, al_at(F, 0)],
    Pat = al_at(F, 1),
    {values, Read, Rs} = xar_t18_probe_slot(xar_t18_if(Gate, xar_t18_op('__xar_t18_map_get', [V, Key]), nil), S),
    {values, Present, Ps} = xar_t18_probe_slot(
        xar_t18_if(
            Gate,
            ['if', xar_t18_kind(nil, Read), xar_t18_op('__xar_t18_map_has', [V, Key]), true],
            nil
        ),
        Rs
    ),
    {values, Present, case al_truthy(al_at(F, 3)) of
    true ->
        xar_t18_probe_state(
            Gate,
            al_at(Ps, 1),
            al_cons([Pat, ['if', Present, Read, al_at(F, 4)], true], al_at(Ps, 2)),
            al_at(Ps, 3)
        );
    false ->
        xar_t18_probe_pattern(
            Pat,
            Read,
            Aliases,
            Lang,
            case al_truthy(al_at(F, 2)) of
                true -> Ps;
                false -> xar_t18_probe_test(Present, Ps)
            end
        )
end}.

%% Preserve written, depth-first structural order, with exactness checked last for closed records.
% local
% -spec xar_t18_probe_fields(any(), any(), any(), string(), list(), map(), any()) -> list().
xar_t18_probe_fields(Fs, V, Aliases, Lang, State, Seen, Counts) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> xar_t18_probe_test(xar_t18_size_test(V, Counts), State);
        false -> case (not (is_list(Fs) andalso Fs =/= [])) of
            true -> error("Match error: malformed record pattern");
            false -> case (al_car(Fs) =:= '&open') of
                true -> case al_null(al_cdr(Fs)) of
                    true -> State;
                    false -> error("Match error: &open must end a record pattern")
                end;
                false -> F = xar_t18_field(al_car(Fs)),
                K = al_at(F, 0),
                case maps:is_key(K, Seen) of
                    true -> error(("Match error: duplicate record pattern key " ++ format_sexp(K)));
                    false ->
                        {values, Present, Next} = xar_t18_probe_field(F, V, Aliases, Lang, State),
                        xar_t18_probe_fields(
                            al_cdr(Fs),
                            V,
                            Aliases,
                            Lang,
                            Next,
                            al_put(Seen, K, true),
                            al_cons(case al_truthy(al_at(F, 2)) of
                                true -> ['if', Present, 1, 0];
                                false -> 1
                            end, Counts)
                        )
                end
            end
        end
    end.

%% Scope each structural slot over the next one in its source evaluation order.
% local
xar_t18_probe_wrap(Steps, Body) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> Body;
        false -> xar_t18_probe_wrap(al_cdr(Steps), xar_t18_let([al_car(Steps)], Body))
    end.

%% The universal dynamic views can represent cached values and their nil sentinel directly.
% local
% -spec xar_t18_cached_p(string()) -> boolean().
xar_t18_cached_p(Lang) ->
    ((Lang =:= "py") orelse (Lang =:= "js") orelse (Lang =:= "ts") orelse (Lang =:= "erl")).

%% Share the arm implementation across cached and native structural projections.
% local
% -spec xar_t18_arm_plan(any(), any(), any(), any(), any(), any(), map(), string()) -> any().
xar_t18_arm_plan(Pat, V, Body, Guard, Next, Aliases, Used, Lang) ->
    case al_truthy(xar_t18_cached_p(Lang)) of
        true ->
            State = xar_t18_probe_pattern(Pat, V, Aliases, Lang, xar_t18_probe_state(true, nil, nil, Used)),
            Result = xar_t18_arm(lists:reverse(al_at(State, 2)), al_at(State, 0), Body, Guard, Next, al_at(State, 3)),
            xar_t18_probe_wrap(al_at(State, 1), Result);
        false ->
            Plan = xar_t18_plan(Pat, V, Aliases, Lang),
            xar_t18_arm(al_at(Plan, 1), al_at(Plan, 0), Body, Guard, Next, Used)
    end.

%% Look up the variant owner for either a nullary or an applied pattern.
% local
% -spec xar_t18_owner(any(), map()) -> any().
xar_t18_owner(Pat, Index) ->
    Name = case (is_list(Pat) andalso Pat =/= []) of
        true -> al_car(Pat);
        false -> Pat
    end,
    case is_atom(Name) of
        true -> maps:get(("variant:" ++ al_str(Name)), Index, nil);
        false -> nil
    end.

%% Lower the ordered arms into one decision chain on the already bound scrutinee.
% local
% -spec xar_t18_arms(any(), any(), any(), any(), map(), string()) -> any().
xar_t18_arms(Cs, V, End, Aliases, Used, Lang) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> End;
        false ->
            {values, Pat, HasGuard, Guard, Body} = xar_split_match_clause(al_car(Cs)),
            Next = xar_t18_arms(al_cdr(Cs), V, End, Aliases, Used, Lang),
            case ((not al_truthy(xar_t18_pattern_p(Pat))) andalso
                (al_truthy(xar_t18_owner(Pat, Aliases)) orelse
                    ((is_list(Pat) andalso Pat =/= []) andalso (not (al_car(Pat) =:= quote))))) of
                true ->
                    case (al_truthy(xar_t18_owner(Pat, Aliases)) andalso (Lang =:= "rust")) of
                        true -> xar_t18_unsupported("mixed nominal match", Lang);
                        false -> [match, V, al_car(Cs), ['_', Next]]
                    end;
                false ->
                    xar_t18_arm_plan(
                        case (Pat =:= 'else') of
                            true -> '_';
                            false -> Pat
                        end,
                        V,
                        xar_t18_body(Body),
                        case al_truthy(HasGuard) of
                            true -> [Guard];
                            false -> nil
                        end,
                        Next,
                        Aliases,
                        Used,
                        Lang
                    )
            end
    end.

%% Bind the scrutinee once and distinguish typed fallthrough from an ordinary anonymous match.
% local
% -spec xar_t18_match(any(), any(), map(), string()) -> any().
xar_t18_match(E, Aliases, Used, Lang) ->
    V = xar_t18_fresh(Used),
    Cs = al_cdr(al_cdr(E)),
    End = case al_truthy(xar_t18_typed_p(Cs, Aliases)) of
        true ->
            case ((Lang =:= "py") orelse (Lang =:= "erl")) of
                true -> xar_t18_op('__xar_t18_failure', []);
                false -> [error, "Match failure"]
            end;
        false -> nil
    end,
    Scrut = al_car(al_cdr(E)),
    Index = al_put(Aliases, ("value:" ++ al_str(V)), xar_t18_value_type(Scrut, Aliases)),
    xar_t18_let([[V, Scrut]], xar_t18_arms(Cs, V, End, Index, al_put(Used, al_str(V), true), Lang)).

%% Recover the symbol of an optional binder without imposing its static annotation at runtime.
% local
xar_t18_some_name(B) ->
    X = al_car(B),
    case (is_list(X) andalso X =/= []) of
        true -> al_car(X);
        false -> X
    end.

%% Check binding-list shape before constructing conditional let scopes.
% local
% -spec xar_t18_some_bindings_p(any()) -> boolean().
xar_t18_some_bindings_p(Bs) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> true;
        false ->
            case (is_list(Bs) andalso Bs =/= []) of
                true ->
                    case al_pairp(al_car(Bs)) of
                        true ->
                            case (xar_proper_list_len(al_car(Bs)) =:= 2) of
                                true ->
                                    case al_truthy(begin
                                        X = xar_t18_some_name(al_car(Bs)),
                                        (is_atom(X) andalso (not (X =:= nil orelse X =:= [])) andalso (not (X =:= true)))
                                    end) of
                                        true ->
                                            case ((not al_pairp(caar(Bs))) orelse (xar_proper_list_len(caar(Bs)) =:= 2)) of
                                                true ->
                                                    xar_t18_some_bindings_p(al_cdr(Bs));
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

%% Keep the latest optional binding when a later entry shadows the same source name.
% local
xar_t18_some_shadow(Name, Bs) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> nil;
        false -> case (caar(Bs) =:= Name) of
            true -> xar_t18_some_shadow(Name, al_cdr(Bs));
            false -> al_cons(al_car(Bs), xar_t18_some_shadow(Name, al_cdr(Bs)))
        end
    end.

%% Optional binders expose the base type after the nil check, whether or not the binder spells it.
% local
% -spec xar_t18_nonnil_type(any(), map()) -> any().
xar_t18_nonnil_type(Ty, Index) ->
    Base = xar_t18_base_type(Ty, Index, 24),
    case ((is_list(Base) andalso Base =/= []) andalso (al_car(Base) =:= '?')) of
        true -> al_car(al_cdr(Base));
        false -> Base
    end.

%% Infer only the simple numeric initializer shapes that direct native arithmetic can represent.
% local
% -spec xar_t18_init_type(any(), map()) -> any().
xar_t18_init_type(E, Index) ->
    case al_truthy(fixnump(E)) of
        true -> i64;
        false -> case is_float(E) of
            true -> f64;
            false -> case is_list(E) of
                true -> str;
                false -> case ((is_list(E) andalso E =/= []) andalso
                    ((al_car(E) =:= '+') orelse (al_car(E) =:= '-') orelse (al_car(E) =:= '*'))) of
                    true -> xar_t18_arith_type(al_cdr(E), Index, nil);
                    false -> xar_t18_value_type(E, Index)
                end
            end
        end
    end.

%% Native arithmetic needs one concrete representation; do not guess across erased operands.
% local
% -spec xar_t18_arith_type(any(), map(), any()) -> any().
xar_t18_arith_type(Es, Index, Seen) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> case Seen of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> i64 end;
        false ->
            Ty = xar_t18_nonnil_type(xar_t18_init_type(al_car(Es), Index), Index),
            case (((Ty =:= i64) orelse (Ty =:= f64)) andalso
                ((Seen =:= nil orelse Seen =:= []) orelse (Ty =:= Seen))) of
                true -> xar_t18_arith_type(al_cdr(Es), Index, Ty);
                false -> nil
            end
    end.

%% Each initializer sees exactly the previously successful names; the one else has outer scope.
% local
% -spec xar_t18_some_loop(any(), any(), any(), any(), any(), map(), map(), string()) -> any().
xar_t18_some_loop(Bs, Yes, No, Last, Names, Used, Index, Lang) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> xar_t18_if(xar_t18_kind(nil, Last), No, xar_t18_let(xar_t18_live_binds(Names, Yes), Yes));
        false ->
            B = al_car(Bs),
            G = xar_t18_fresh(Used),
            Init = al_car(al_cdr(B)),
            Raw = xar_t18_init_type(Init, Index),
            Rhs0 = xar_t18_let(xar_t18_live_binds(Names, Init), Init),
            RawBase = xar_t18_base_type(Raw, Index, 24),
            RustOpt = case al_truthy(Last) of
                true ->
                    ((Lang =:= "rust") andalso (not (RawBase =:= nil orelse RawBase =:= [])));
                false -> nil
            end,
            Rhs = case (al_truthy(RustOpt) andalso (not al_truthy(xar_ty_opt_p(xar_canon_or_nil_ty(RawBase))))) of
                true -> xar_t18_op('__xar_t18_rs_some', [Rhs0]);
                false -> Rhs0
            end,
            Val = case (Last =:= nil orelse Last =:= []) of
                true -> Rhs;
                false -> xar_t18_if(xar_t18_kind(nil, Last), nil, Rhs)
            end,
            Name = xar_t18_some_name(B),
            Ty = case al_pairp(al_car(B)) of
                true -> al_car(al_cdr(al_car(B)));
                false -> xar_t18_nonnil_type(Raw, Index)
            end,
            Nn = xar_t18_op('__xar_t18_nonnil', [G]),
            Bound = case (al_pairp(al_car(B)) orelse (al_truthy(Last) andalso (Lang =:= "go"))) of
                true -> xar_t18_narrow(Ty, Nn);
                false -> Nn
            end,
            case (((Lang =:= "go") orelse (Lang =:= "swift") orelse (Lang =:= "kotlin")) andalso
                (is_list(Init) andalso Init =/= []) andalso
                ((al_car(Init) =:= '+') orelse (al_car(Init) =:= '-') orelse (al_car(Init) =:= '*')) andalso
                (Raw =:= nil orelse Raw =:= [])) of
                true -> xar_t18_unsupported("optional binding with erased numeric operands", Lang);
                false ->
                    Lhs = case al_truthy(RustOpt) of
                        true -> [
                            G,
                            case al_truthy(xar_ty_opt_p(xar_canon_or_nil_ty(RawBase))) of
                                true -> RawBase;
                                false -> ['?', RawBase]
                            end
                        ];
                        false -> case ((Val =:= nil orelse Val =:= []) andalso (Lang =:= "go")) of
                            true -> [G, any];
                            false -> G
                        end
                    end,
                    xar_t18_let(
                        [[Lhs, Val]],
                        xar_t18_some_loop(
                            al_cdr(Bs),
                            Yes,
                            No,
                            G,
                            al_cons([Name, Bound], xar_t18_some_shadow(Name, Names)),
                            al_put(Used, al_str(G), true),
                            al_put(Index, ("value:" ++ al_str(Name)), Ty),
                            Lang
                        )
                    )
            end
    end.

%% Translate optional binding and match binding before ordinary renderer analysis.
% local
% -spec xar_t18_binding(any(), any(), map(), string()) -> any().
xar_t18_binding(E, Aliases, Used, Lang) ->
    H = al_car(E),
    N = xar_proper_list_len(E),
    IfP = ((H =:= 'if-match') orelse (H =:= 'if-some')),
    case ((H =:= 'if-match') orelse (H =:= 'when-match')) of
        true ->
            case ((N < 4) orelse (al_truthy(IfP) andalso (N > 5))) of
                true ->
                    error(case al_truthy(IfP) of
    true -> "if-match: expected (if-match pattern expr then [else])";
    false -> "when-match: expected (when-match pattern expr body ...)"
end);
                false ->
                    Yes = case al_truthy(IfP) of
                        true -> al_nth(3, E);
                        false -> xar_t18_body(al_cdr(al_cdr(al_cdr(E))))
                    end,
                    No = case (al_truthy(IfP) andalso (N =:= 5)) of
                        true -> al_nth(4, E);
                        false -> nil
                    end,
                    M = [match, al_nth(2, E), [al_car(al_cdr(E)), Yes], ['_', No]],
                    case al_truthy(xar_t18_clauses_p(al_cdr(al_cdr(M)))) of
                        true -> xar_t18_match(M, Aliases, Used, Lang);
                        false -> M
                    end
            end;
        false ->
            Arg = al_car(al_cdr(E)),
            Bs = case ((is_list(Arg) andalso Arg =/= []) andalso al_pairp(al_car(Arg))) of
                true -> Arg;
                false -> [Arg]
            end,
            case ((N < 3) orelse (not al_truthy(xar_t18_some_bindings_p(Bs)))) of
                true -> error((al_str(H) ++ ": expected (var expr) or ((var expr) ...) with valid variable symbols"));
                false -> case (al_truthy(IfP) andalso (N > 4)) of
                    true -> error("if-some: expected at most 1 else expression");
                    false -> xar_t18_some_loop(
                        Bs,
                        case al_truthy(IfP) of
                            true -> al_nth(2, E);
                            false -> xar_t18_body(al_cdr(al_cdr(E)))
                        end,
                        case (al_truthy(IfP) andalso (N =:= 4)) of
                            true -> al_nth(3, E);
                            false -> nil
                        end,
                        nil,
                        nil,
                        Used,
                        Aliases,
                        Lang
                    )
                end
            end
    end.

%% Detect a rewrite opportunity without allocating new list spines for existing programs.
% local
% -spec xar_t18_present_p(any(), map()) -> boolean().
xar_t18_present_p(E, Index) ->
    case (is_list(E) andalso E =/= []) of
        true ->
            case (not ((al_car(E) =:= quote) orelse (al_car(E) =:= quasiquote))) of
                true ->
                    case xar_t18_binding_p(al_car(E)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case xar_t18_match_p(E, Index) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case case (al_car(E) =:= 'recv-match') of true -> xar_t18_clauses_p(al_cdr(E)); false -> nil end of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            case xar_t18_present_p(al_car(E), Index) of
                                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                _ ->
                                                    xar_t18_present_p(al_cdr(E), Index)
                                            end
                                    end
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Recognize source shadowing before a native record field is assigned a host type.
% local
% -spec xar_t18_let_types(any(), map(), map(), any()) -> map().
xar_t18_let_types(Bs, Outer, Index, Sequential) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Index;
        false ->
            B = al_car(Bs),
            Lhs = case (is_list(B) andalso B =/= []) of
                true -> al_car(B);
                false -> B
            end,
            Name = case (is_list(Lhs) andalso Lhs =/= []) of
                true -> al_car(Lhs);
                false -> Lhs
            end,
            Rhs = case (is_list(B) andalso B =/= []) of
                true -> al_car(al_cdr(B));
                false -> nil
            end,
            Ty = case (is_list(Lhs) andalso Lhs =/= []) of
                true -> al_car(al_cdr(Lhs));
                false -> xar_t18_value_type(Rhs, Outer)
            end,
            Next = case is_atom(Name) of
                true -> al_put(Index, ("value:" ++ al_str(Name)), Ty);
                false -> Index
            end,
            xar_t18_let_types(
                al_cdr(Bs),
                case al_truthy(Sequential) of
                    true -> Next;
                    false -> Outer
                end,
                Next,
                Sequential
            )
    end.

%% Walk an argument or form sequence without interpreting its spine as a call.
% local
% -spec xar_t18_walk_list(any(), map(), map(), string()) -> any().
xar_t18_walk_list(Xs, Index, Used, Lang) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Xs;
        false ->
            Hd = xar_t18_walk(al_car(Xs), Index, Used, Lang),
            Tl = xar_t18_walk_list(al_cdr(Xs), Index, Used, Lang),
            case ((Hd =:= al_car(Xs)) andalso (Tl =:= al_cdr(Xs))) of
                true -> Xs;
                false -> al_cons(Hd, Tl)
            end
    end.

%% Only the expression side of a let binder may contain a Wave-T18 call; thread sequential types for let*.
% local
% -spec xar_t18_walk_bindings(any(), map(), map(), string(), any()) -> any().
xar_t18_walk_bindings(Bs, Index, Used, Lang, Sequential) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Bs;
        false ->
            B = al_car(Bs),
            Wb = case (is_list(B) andalso B =/= []) of
                true -> al_cons(al_car(B), xar_t18_walk_list(al_cdr(B), Index, Used, Lang));
                false -> B
            end,
            Next = case al_truthy(Sequential) of
                true -> xar_t18_let_types([B], Index, Index, true);
                false -> Index
            end,
            al_cons(Wb, xar_t18_walk_bindings(al_cdr(Bs), Next, Used, Lang, Sequential))
    end.

%% Clear outer type declarations shadowed by a generic function, trait, or parameterized impl's type parameters.
% local
% -spec xar_t18_clear_tparams(any(), map()) -> map().
xar_t18_clear_tparams(Tps, Index) ->
    case ((not (is_list(Tps) andalso Tps =/= [])) orelse (al_car(Tps) =:= ':where')) of
        true -> Index;
        false ->
            Tp = al_car(Tps),
            Tn = case (is_list(Tp) andalso Tp =/= []) of
                true -> al_car(Tp);
                false -> Tp
            end,
            xar_t18_clear_tparams(
                al_cdr(Tps),
                case (is_atom(Tn) andalso
                    (not (Tn =:= nil orelse Tn =:= [])) andalso
                    (not al_truthy(string_eq_at(al_str(Tn), 0, "!")))) of
                    true -> xar_t18_clear_type_keys(Index, Tn);
                    false -> Index
                end
            )
    end.

%% Clear outer value-type bindings shadowed by a list of match sub-patterns, including dotted tails.
% local
% -spec xar_t18_clear_pat_list(any(), map()) -> map().
xar_t18_clear_pat_list(Ps, Index) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Index;
        false -> case (is_list(Ps) andalso Ps =/= []) of
            true -> xar_t18_clear_pat_list(al_cdr(Ps), xar_t18_clear_pat_binders(al_car(Ps), Index));
            false -> xar_t18_clear_pat_binders(Ps, Index)
        end
    end.

%% Clear outer value-type bindings shadowed by `(record ...)` pattern fields (puns, required, and optional).
% local
% -spec xar_t18_clear_rec_binders(any(), map()) -> map().
xar_t18_clear_rec_binders(Fs, Index) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> Index;
        false ->
            F = al_car(Fs),
            xar_t18_clear_rec_binders(
                al_cdr(Fs),
                case (F =:= '&open') of
                    true -> Index;
                    false -> case (is_atom(F) andalso (al_len(al_str(F)) > 1) andalso al_truthy(string_eq_at(al_str(F), 0, ":"))) of
                        true -> xar_t18_clear_pat_binders(al_sym(al_sub(al_str(F), 1, al_len(al_str(F)))), Index);
                        false -> case (is_list(F) andalso F =/= []) of
                            true -> N = xar_proper_list_len(F),
                            K = al_car(F),
                            Ks = case is_atom(K) of
                                true -> al_str(K);
                                false -> ""
                            end,
                            Opt = (al_pairp(al_cdr(F)) andalso (al_car(al_cdr(F)) =:= ':opt')),
                            case ((N =:= 1) andalso (al_len(Ks) > 1) andalso al_truthy(string_eq_at(Ks, 0, ":"))) of
                                true -> xar_t18_clear_pat_binders(al_sym(al_sub(Ks, 1, al_len(Ks))), Index);
                                false -> case (al_truthy(Opt) andalso al_pairp(al_cdr(al_cdr(F)))) of
                                    true -> xar_t18_clear_pat_binders(al_nth(2, F), Index);
                                    false -> case ((not al_truthy(Opt)) andalso al_pairp(al_cdr(F))) of
                                        true -> xar_t18_clear_pat_binders(al_car(al_cdr(F)), Index);
                                        false -> Index
                                    end
                                end
                            end;
                            false -> Index
                        end
                    end
                end
            )
    end.

%% Clear outer value-type bindings shadowed by any variable binder introduced in match pattern `pat`.
% local
% -spec xar_t18_clear_pat_binders(any(), map()) -> map().
xar_t18_clear_pat_binders(Pat, Index) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_float(Pat) orelse
        is_list(Pat)) of
        true -> Index;
        false -> case is_atom(Pat) of
            true -> S = al_str(Pat),
            case ((S =:= "_") orelse
                (S =:= "else") orelse
                (S =:= "nil") orelse
                (S =:= "t") orelse
                (S =:= "&rest") orelse
                (S =:= "&open") orelse
                al_truthy(string_eq_at(S, 0, ":"))) of
                true -> Index;
                false -> al_put(Index, ("value:" ++ S), nil)
            end;
            false -> case (not (is_list(Pat) andalso Pat =/= [])) of
                true -> Index;
                false -> case is_atom(al_car(Pat)) of
                    true -> H = al_car(Pat),
                    case ((H =:= quote) orelse (H =:= quasiquote)) of
                        true -> Index;
                        false -> case (H =:= ':') of
                            true -> case al_pairp(al_cdr(Pat)) of
                                true -> xar_t18_clear_pat_binders(al_car(al_cdr(Pat)), Index);
                                false -> Index
                            end;
                            false -> case (H =:= record) of
                                true -> xar_t18_clear_rec_binders(al_cdr(Pat), Index);
                                false -> xar_t18_clear_pat_list(al_cdr(Pat), Index)
                            end
                        end
                    end;
                    false -> xar_t18_clear_pat_list(Pat, Index)
                end
            end
        end
    end.

%% Walk match/case/recv-match clauses; clear pattern binders before guard/body except for datum `case`.
% local
% -spec xar_t18_walk_clauses(any(), map(), map(), string(), boolean()) -> any().
xar_t18_walk_clauses(Cs, Index, Used, Lang, BindP) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> Cs;
        false ->
            C = al_car(Cs),
            al_cons(case (is_list(C) andalso C =/= []) of
    true ->
        Inner = case al_truthy(BindP) of
            true -> xar_t18_clear_pat_binders(al_car(C), Index);
            false -> Index
        end,
        al_cons(al_car(C), xar_t18_walk_list(al_cdr(C), Inner, Used, Lang));
    false -> C
end, xar_t18_walk_clauses(al_cdr(Cs), Index, Used, Lang, BindP))
    end.

%% Reattach two fixed syntax fields in front of an already-walked tail.
% local
xar_t18_list2(A, B, Tail) ->
    [A | al_cons(B, Tail)].

%% Reattach a function's head, name and parameter list without interpreting declarations as calls.
% local
xar_t18_list3(A, B, C, Tail) ->
    [A | [B | al_cons(C, Tail)]].

%% Validate original thread steps before lowering a reserved binding head to an ordinary let.
% local
xar_t18_check_thread(Steps) ->
    case (not (is_list(Steps) andalso Steps =/= [])) of
        true -> true;
        false ->
            S = al_car(Steps),
            Head = case (is_list(S) andalso S =/= []) of
                true -> al_car(S);
                false -> S
            end,
            case al_truthy(xar_t18_binding_p(Head)) of
                true -> error(("Invalid ->> step: " ++ format_sexp(S)));
                false -> xar_t18_check_thread(al_cdr(Steps))
            end
    end.

%% Rewrite actual expression positions and preserve untouched quoting, signatures and patterns.
% local
% -spec xar_t18_walk(any(), map(), map(), string()) -> any().
xar_t18_walk(E, Index, Used, Lang) ->
    case (not al_truthy(xar_t18_present_p(E, Index))) of
        true -> E;
        false ->
            H = al_car(E),
            case al_truthy(xar_t18_binding_p(H)) of
                true -> xar_t18_walk(xar_t18_binding(E, Index, Used, Lang), Index, Used, Lang);
                false -> case al_truthy(xar_t18_match_p(E, Index)) of
                    true -> xar_t18_walk(xar_t18_match(E, Index, Used, Lang), Index, Used, Lang);
                    false -> case ((H =:= 'recv-match') andalso al_truthy(xar_t18_clauses_p(al_cdr(E)))) of
                        true -> xar_t18_unsupported("Wave-T18 recv-match pattern", Lang);
                        false -> case (H =:= '->>') of
                            true -> xar_t18_check_thread(al_cdr(al_cdr(E))),
                            xar_t18_walk_list(E, Index, Used, Lang);
                            false -> case (H =:= 'recv-match') of
                                true -> al_cons(H, xar_t18_walk_clauses(al_cdr(E), Index, Used, Lang, true));
                                false -> case (H =:= match) of
                                    true -> xar_t18_list2(
                                        H,
                                        xar_t18_walk(al_car(al_cdr(E)), Index, Used, Lang),
                                        xar_t18_walk_clauses(al_cdr(al_cdr(E)), Index, Used, Lang, true)
                                    );
                                    false -> case (H =:= 'case') of
                                        true -> xar_t18_list2(
                                            H,
                                            xar_t18_walk(al_car(al_cdr(E)), Index, Used, Lang),
                                            xar_t18_walk_clauses(al_cdr(al_cdr(E)), Index, Used, Lang, nil)
                                        );
                                        false -> case (H =:= module) of
                                            true -> Inside = xar_t18_aliases(al_cdr(al_cdr(E)), Index),
                                            xar_t18_list2(H, al_car(al_cdr(E)), xar_t18_walk_list(al_cdr(al_cdr(E)), Inside, Used, Lang));
                                            false -> case (H =:= impl) of
                                                true -> case al_truthy(xar_t15_param_impl_p(E)) of
                                                    true ->
                                                        Scoped = xar_t18_clear_tparams(xar_impl_cons(E), Index),
                                                        xar_t18_list3(
                                                            H,
                                                            al_car(al_cdr(E)),
                                                            al_nth(2, E),
                                                            xar_t18_walk_list(al_cdr(al_cdr(al_cdr(E))), Scoped, Used, Lang)
                                                        );
                                                    false -> xar_t18_list2(H, al_car(al_cdr(E)), xar_t18_walk_list(al_cdr(al_cdr(E)), Index, Used, Lang))
                                                end;
                                                false -> case (H =:= trait) of
                                                    true -> Hdr = al_car(al_cdr(E)),
                                                    Scoped_1 = case (is_list(Hdr) andalso Hdr =/= []) of
                                                        true -> xar_t18_clear_tparams(al_cdr(Hdr), Index);
                                                        false -> Index
                                                    end,
                                                    xar_t18_list2(H, Hdr, xar_t18_walk_list(al_cdr(al_cdr(E)), Scoped_1, Used, Lang));
                                                    false -> case ((H =:= type) orelse
                                                        (H =:= struct) orelse
                                                        (H =:= defstruct) orelse
                                                        (H =:= data) orelse
                                                        (H =:= newtype) orelse
                                                        (H =:= import) orelse
                                                        (H =:= export)) of
                                                        true -> E;
                                                        false -> case ((H =:= def) orelse
                                                            (H =:= 'def-') orelse
                                                            (H =:= defun) orelse
                                                            (H =:= 'defun-local') orelse
                                                            (H =:= defmacro)) of
                                                            true -> Hdr_1 = al_car(al_cdr(E)),
                                                            Params = al_nth(2, E),
                                                            Scoped_2 = case (is_list(Hdr_1) andalso Hdr_1 =/= []) of
                                                                true -> xar_t18_clear_tparams(al_cdr(Hdr_1), Index);
                                                                false -> Index
                                                            end,
                                                            xar_t18_list3(
                                                                H,
                                                                Hdr_1,
                                                                Params,
                                                                xar_t18_walk_list(al_cdr(al_cdr(al_cdr(E))), xar_t18_parameters(Params, Scoped_2), Used, Lang)
                                                            );
                                                            false -> case (H =:= lambda) of
                                                                true -> xar_t18_list2(
                                                                    H,
                                                                    al_car(al_cdr(E)),
                                                                    xar_t18_walk_list(al_cdr(al_cdr(E)), xar_t18_parameters(al_car(al_cdr(E)), Index), Used, Lang)
                                                                );
                                                                false -> case ((H =:= 'let') orelse (H =:= 'let*') orelse (H =:= 'par-let')) of
                                                                    true -> Bs = al_car(al_cdr(E)),
                                                                    Star = (H =:= 'let*'),
                                                                    Inner = xar_t18_let_types(Bs, Index, Index, Star),
                                                                    xar_t18_list2(
                                                                        H,
                                                                        xar_t18_walk_bindings(Bs, Index, Used, Lang, Star),
                                                                        xar_t18_walk_list(al_cdr(al_cdr(E)), Inner, Used, Lang)
                                                                    );
                                                                    false -> case ((H =:= 'mv-let') orelse (H =:= bind)) of
                                                                        true -> xar_t18_list3(
                                                                            H,
                                                                            al_car(al_cdr(E)),
                                                                            xar_t18_walk(al_nth(2, E), Index, Used, Lang),
                                                                            xar_t18_walk_list(
                                                                                al_cdr(al_cdr(al_cdr(E))),
                                                                                xar_t18_parameters(al_car(al_cdr(E)), Index),
                                                                                Used,
                                                                                Lang
                                                                            )
                                                                        );
                                                                        false -> xar_t18_walk_list(E, Index, Used, Lang)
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

%% Lower Wave-T18 forms before the established match and target-specific analyses.
% -spec xar_t18_forms(any(), string()) -> any().
xar_t18_forms(Forms, Lang) ->
    case (Lang =:= "compact") of
        true -> Forms;
        false ->
            Index = xar_t18_aliases(Forms, #{}),
            case (not al_truthy(xar_t18_present_p(Forms, Index))) of
                true -> Forms;
                false -> xar_t18_walk_list(Forms, Index, xar_thread_used_loop([Forms], #{}), Lang)
            end
    end.

%% Identify internal-only target operations emitted by match lowering.
% -spec xar_t18_marker_p(any()) -> boolean().
xar_t18_marker_p(E) ->
    case (is_list(E) andalso E =/= []) of
        true ->
            begin
                H = al_car(E),
                case ((H =:= '__xar_t18_kind') orelse
                    (H =:= '__xar_t18_as') orelse
                    (H =:= '__xar_t18_sym_kind') orelse
                    (H =:= '__xar_t18_sym_as') orelse
                    (H =:= '__xar_t18_map_has') orelse
                    (H =:= '__xar_t18_map_get') orelse
                    (H =:= '__xar_t18_map_get_req') orelse
                    (H =:= '__xar_t18_map_size') orelse
                    (H =:= '__xar_t18_failure') orelse
                    (H =:= '__xar_t18_nominal') orelse
                    (H =:= '__xar_t18_field') orelse
                    (H =:= '__xar_t18_equal') orelse
                    (H =:= '__xar_t18_exact') orelse
                    (H =:= '__xar_t18_nonnil') orelse
                    (H =:= '__xar_t18_rs_some')) of
                    true ->
                        xar_t18_sealed_p(al_cdr(E));
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Let host condition emitters consume raw predicates without Alien truth conversion.
% -spec xar_t18_predicate_p(any()) -> boolean().
xar_t18_predicate_p(E) ->
    case al_truthy(xar_t18_marker_p(E)) of
        true ->
            ((al_car(E) =:= '__xar_t18_kind') orelse
                (al_car(E) =:= '__xar_t18_sym_kind') orelse
                (al_car(E) =:= '__xar_t18_map_has') orelse
                (al_car(E) =:= '__xar_t18_nominal') orelse
                (al_car(E) =:= '__xar_t18_equal') orelse
                (al_car(E) =:= '__xar_t18_exact'));
        false -> nil
    end.

%% Dispatch subexpressions through the target's existing lexical and type environment.
% -spec xar_t18_render_operand(any(), any(), any(), string()) -> string().
xar_t18_render_operand(Expr, Env, Stbl, Lang) ->
    case (Lang =:= "go") of
        true -> xar_go_render_expr(Expr, Env, Stbl);
        false -> case (Lang =:= "cpp") of
            true -> xar_cpp_render_expr(Expr, Env, Stbl);
            false -> case (Lang =:= "swift") of
                true -> xar_sw_render_expr(Expr, Env, Stbl);
                false -> case (Lang =:= "kotlin") of
                    true -> xar_kt_render_expr(Expr, Env, Stbl);
                    false -> case (Lang =:= "erl") of
                        true -> {values, S, _Used} = xar_erl_expr(Expr, Env, Stbl, nil, 0),
                        S;
                        false -> xar_render_expr(Expr, Env, Stbl, Lang)
                    end
                end
            end
        end
    end.

%% Emit Python kind tests, never confusing the host bool subclass with Alien integers.
% local
% -spec xar_t18_py_kind(any(), string()) -> string().
xar_t18_py_kind(Ty, V) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> ("(" ++ V ++ " is None)");
        false -> case ((Ty =:= i64) orelse (Ty =:= fixnum)) of
            true -> ("(type(" ++ V ++ ") is int and -(1 << 60) <= " ++ V ++ " < (1 << 60))");
            false -> case (Ty =:= int) of
                true -> ("(type(" ++ V ++ ") is int)");
                false -> case (Ty =:= f64) of
                    true -> ("(type(" ++ V ++ ") is float)");
                    false -> case (Ty =:= num) of
                        true -> ("(type(" ++ V ++ ") in (int, float))");
                        false -> case (Ty =:= str) of
                            true -> ("(isinstance(" ++ V ++ ", str))");
                            false -> case (Ty =:= bool) of
                                true -> ("(" ++ V ++ " is True or " ++ V ++ " is None)");
                                false -> case (Ty =:= sym) of
                                    true -> ("(" ++ V ++ " is True or type(" ++ V ++ ") is type(sym(\"t\")))");
                                    false -> case (Ty =:= map) of
                                        true -> ("(isinstance(" ++ V ++ ", dict))");
                                        false -> case (Ty =:= fn) of
                                            true -> ("callable(" ++ V ++ ")");
                                            false -> xar_t18_unsupported(("type pattern " ++ format_sexp(Ty)), "py")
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

%% Emit JS and TS kind tests using their exact BigInt representation.
% local
% -spec xar_t18_js_kind(any(), string(), string()) -> string().
xar_t18_js_kind(Ty, V, Lang) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> ("(" ++ V ++ " === null)");
        false -> case ((Ty =:= i64) orelse (Ty =:= fixnum)) of
            true -> ("(typeof " ++ V ++ " === \"bigint\" && " ++ V ++ " >= -(1n << 60n) && " ++ V ++ " < (1n << 60n))");
            false -> case (Ty =:= int) of
                true -> ("(typeof " ++ V ++ " === \"bigint\")");
                false -> case (Ty =:= f64) of
                    true -> ("(typeof " ++ V ++ " === \"number\")");
                    false -> case (Ty =:= num) of
                        true -> ("(typeof " ++ V ++ " === \"bigint\" || typeof " ++ V ++ " === \"number\")");
                        false -> case (Ty =:= str) of
                            true -> ("(typeof " ++ V ++ " === \"string\")");
                            false -> case (Ty =:= sym) of
                                true -> ("(" ++ V ++ " === true || typeof " ++ V ++ " === \"symbol\")");
                                false -> case (Ty =:= bool) of
                                    true -> ("(" ++ V ++ " === true || " ++ V ++ " === null)");
                                    false -> case (Ty =:= map) of
                                        true -> ("(" ++ V ++ " instanceof Map)");
                                        false -> case (Ty =:= fn) of
                                            true -> ("(typeof " ++ V ++ " === \"function\")");
                                            false -> xar_t18_unsupported(("type pattern " ++ format_sexp(Ty)), Lang)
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

%% Keep ordinary Alien symbols named true/false disjoint from BEAM's boolean atoms.
% -spec xar_t18_erl_symbol_spelling(string()) -> string().
xar_t18_erl_symbol_spelling(Raw) ->
    Prefix = "$alien:sym:",
    case ((Raw =:= "true") orelse (Raw =:= "false") orelse al_truthy(string_eq_at(Raw, 0, Prefix))) of
        true -> (Prefix ++ Raw);
        false -> Raw
    end.

%% Emit BEAM predicates, keeping nil separate from strict symbols and integers.
% local
% -spec xar_t18_erl_kind(any(), string()) -> string().
xar_t18_erl_kind(Ty, V) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> ("(" ++ V ++ " =:= nil orelse " ++ V ++ " =:= false)");
        false -> case ((Ty =:= i64) orelse (Ty =:= fixnum)) of
            true -> ("(is_integer(" ++ V ++ ") andalso " ++ V ++ " >= -(1 bsl 60) andalso " ++ V ++ " < (1 bsl 60))");
            false -> case (Ty =:= int) of
                true -> ("is_integer(" ++ V ++ ")");
                false -> case (Ty =:= f64) of
                    true -> ("is_float(" ++ V ++ ")");
                    false -> case (Ty =:= num) of
                        true -> ("is_number(" ++ V ++ ")");
                        false -> case (Ty =:= sym) of
                            true -> ("(is_atom(" ++ V ++ ") andalso " ++ V ++ " =/= nil andalso " ++ V ++ " =/= false)");
                            false -> case (Ty =:= bool) of
                                true -> ("(" ++ V ++ " =:= nil orelse " ++ V ++ " =:= false orelse " ++ V ++ " =:= true)");
                                false -> case (Ty =:= map) of
                                    true -> ("is_map(" ++ V ++ ")");
                                    false -> case (Ty =:= fn) of
                                        true -> ("is_function(" ++ V ++ ")");
                                        false -> case (Ty =:= pid) of
                                            true -> ("is_pid(" ++ V ++ ")");
                                            false -> xar_t18_unsupported(("type pattern " ++ format_sexp(Ty)), "erl")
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

%% Render primitive operations on a dynamic host value, using membership independently of nil.
% local
% -spec xar_t18_dynamic_expr(any(), any(), any(), string()) -> string().
xar_t18_dynamic_expr(E, Env, Stbl, Lang) ->
    H = al_car(E),
    Py = (Lang =:= "py"),
    Erl = (Lang =:= "erl"),
    Kind = ((H =:= '__xar_t18_kind') orelse (H =:= '__xar_t18_as')),
    V = xar_t18_render_operand(
        case al_truthy(Kind) of
            true -> al_nth(2, E);
            false -> al_car(al_cdr(E))
        end,
        Env,
        Stbl,
        Lang
    ),
    case (H =:= '__xar_t18_failure') of
        true -> case al_truthy(Py) of
            true -> "raise_err(\"Match failure\")";
            false -> case al_truthy(Erl) of
                true -> "erlang:error(match_failure)";
                false -> "(() => { throw new Error(\"Match failure\"); })()"
            end
        end;
        false -> case (H =:= '__xar_t18_as') of
            true -> case (Lang =:= "ts") of
                true ->
                    Ty = al_car(al_cdr(E)),
                    ("(" ++ V ++ " as " ++ case (Ty =:= str) of
    true -> "string";
    false -> case (Ty =:= f64) of
        true -> "number";
        false -> "bigint"
    end
end ++ ")");
                false -> V
            end;
            false -> case (H =:= '__xar_t18_kind') of
                true -> case al_truthy(Py) of
                    true -> xar_t18_py_kind(al_car(al_cdr(E)), V);
                    false -> case al_truthy(Erl) of
                        true -> xar_t18_erl_kind(al_car(al_cdr(E)), V);
                        false -> xar_t18_js_kind(al_car(al_cdr(E)), V, Lang)
                    end
                end;
                false -> case (H =:= '__xar_t18_map_size') of
                    true -> case al_truthy(Py) of
                        true -> ("len(" ++ V ++ ")");
                        false -> case al_truthy(Erl) of
                            true -> ("map_size(" ++ V ++ ")");
                            false -> ("BigInt((" ++ V ++ ").size)")
                        end
                    end;
                    false -> K = xar_t18_render_operand(al_nth(2, E), Env, Stbl, Lang),
                    case (H =:= '__xar_t18_map_has') of
                        true -> case al_truthy(Py) of
                            true -> ("(" ++ K ++ " in " ++ V ++ ")");
                            false -> case al_truthy(Erl) of
                                true -> ("is_map_key(" ++ K ++ ", " ++ V ++ ")");
                                false -> ("(" ++ V ++ ").has(" ++ K ++ ")")
                            end
                        end;
                        false -> case al_truthy(Py) of
                            true -> ("(" ++ V ++ ").get(" ++ K ++ ")");
                            false -> case al_truthy(Erl) of
                                true -> ("maps:get(" ++ K ++ ", " ++ V ++ ", nil)");
                                false -> ("((" ++ V ++ ").get(" ++ K ++ ") ?? null)")
                            end
                        end
                    end
                end
            end
        end
    end.

%% Check a nominal constructor using the same tag/header representation as the existing match emitter.
% local
% -spec xar_t18_nominal_expr(any(), any(), any(), string()) -> string().
xar_t18_nominal_expr(E, Env, Stbl, Lang) ->
    Name = al_str(al_car(al_cdr(E))),
    V = xar_t18_render_operand(al_nth(2, E), Env, Stbl, Lang),
    case (Lang =:= "erl") of
        true -> {values, Ak, _Bk, Member, _Mod} = xar_resolve_adt_var(Name, Env, Stbl),
        case al_truthy(Ak) of
            true -> ("(is_tuple(" ++ V ++ ") andalso tuple_size(" ++ V ++ ") > 0 andalso element(1, " ++ V ++ ") =:= " ++ xar_erl_adt_tag(Member, xar_erl_env_kw(Env)) ++ ")");
            false -> ("is_record(" ++ V ++ ", " ++ xar_erl_struct_rec_name(Name, Env, Stbl) ++ ", " ++ al_str(al_wrap((1 + xar_proper_list_len(xar_stbl_get_fields_in(Name, Env, Stbl))))) ++ ")")
        end;
        false -> case ((Lang =:= "py") orelse (Lang =:= "js") orelse (Lang =:= "ts")) of
            true -> xar_pjtr_m_pat_struct_in(Name, nil, nil, V, Env, Stbl, Lang);
            false -> xar_t18_unsupported(("nominal type pattern " ++ Name), Lang)
        end
    end.

%% Select a known nominal field only after the enclosing header predicate has succeeded.
% local
% -spec xar_t18_field_expr(any(), any(), any(), string()) -> string().
xar_t18_field_expr(E, Env, Stbl, Lang) ->
    Name = al_str(al_car(al_cdr(E))),
    V = xar_t18_render_operand(al_nth(2, E), Env, Stbl, Lang),
    I = al_nth(3, E),
    Fs = xar_stbl_get_fields_in(Name, Env, Stbl),
    case ((not al_truthy(fixnump(I))) orelse (I < 0) orelse (I >= xar_proper_list_len(Fs))) of
        true -> xar_t18_unsupported(("nominal pattern field of " ++ Name), Lang);
        false -> case (Lang =:= "erl") of
            true -> ("element(" ++ al_str(al_wrap((I + 2))) ++ ", " ++ V ++ ")");
            false -> case ((Lang =:= "py") orelse (Lang =:= "js") orelse (Lang =:= "ts")) of
                true -> F = xar_sanitize_ident(al_str(al_nth(I, Fs)), Lang, xar_stbl_kw(Stbl, Lang)),
                ("(" ++ case (Lang =:= "ts") of
    true -> ("(" ++ V ++ " as any)");
    false -> V
end ++ ")." ++ F);
                false -> xar_t18_unsupported(("nested nominal pattern " ++ Name), Lang)
            end
        end
    end.

%% Render structural equality directly, avoiding lexical shadowing by source names.
% local
% -spec xar_t18_equal_expr(any(), any(), any(), string()) -> string().
xar_t18_equal_expr(E, Env, Stbl, Lang) ->
    A = xar_t18_render_operand(al_car(al_cdr(E)), Env, Stbl, Lang),
    B = xar_t18_render_operand(al_nth(2, E), Env, Stbl, Lang),
    case (Lang =:= "py") of
        true -> ("(al_equal(" ++ A ++ ", " ++ B ++ ") is True)");
        false -> case ((Lang =:= "js") orelse (Lang =:= "ts")) of
            true -> ("(al_equal(" ++ A ++ ", " ++ B ++ ") === true)");
            false -> case (Lang =:= "erl") of
                true -> ("(" ++ A ++ " =:= " ++ B ++ ")");
                false -> case (Lang =:= "go") of
                    true -> case al_truthy(fixnump(al_nth(2, E))) of
                        true -> ("func(v any) bool { switch n := v.(type) { case int64: return n == int64(" ++ B ++ "); " ++ "case int: return int64(n) == int64(" ++ B ++ "); case *int64: return n != nil && *n == int64(" ++ B ++ "); " ++ "default: return false } }(" ++ A ++ ")");
                        false -> ("alEqual(" ++ A ++ ", " ++ B ++ ")")
                    end;
                    false -> case (Lang =:= "cpp") of
                        true -> ("al_equal(" ++ A ++ ", " ++ B ++ ")");
                        false -> case (Lang =:= "kotlin") of
                            true -> ("((" ++ A ++ " as Any?) == (" ++ B ++ " as Any?))");
                            false -> case (Lang =:= "swift") of
                                true -> ("({ (x: Any?, y: Any?) -> Bool in " ++ "guard let x = x, let y = y else { return x == nil && y == nil }; " ++ "func integer(_ v: Any) -> Int64? { if type(of: v) == Int64.self { return v as? Int64 }; " ++ "if type(of: v) == Int.self, let i = v as? Int { return Int64(i) }; return nil }; " ++ "if let a = integer(x), let b = integer(y) { return a == b }; " ++ "guard type(of: x) == type(of: y), let a = x as? AnyHashable, let b = y as? AnyHashable " ++ "else { return false }; return a == b })(" ++ A ++ ", " ++ B ++ ")");
                                false -> case (Lang =:= "rust") of
                                    true -> Cls = xar_t18_st_rs_classify(xar_t18_st_rs_infer_op(al_car(al_cdr(E)), Env, Stbl), Env, Stbl),
                                    case (al_at(Cls, 0) =:= opt) of
                                        true -> ("(" ++ A ++ ").as_ref().map_or(false, |v| *v == " ++ B ++ ")");
                                        false -> ("(" ++ A ++ " == " ++ B ++ ")")
                                    end;
                                    false -> ("(" ++ A ++ " == " ++ B ++ ")")
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Compute closedness using native size and host integer counts, not source operators.
% local
% -spec xar_t18_exact_expr(any(), any(), any(), string()) -> string().
xar_t18_exact_expr(E, Env, Stbl, Lang) ->
    Size = xar_t18_expr(xar_t18_op('__xar_t18_map_size', [al_car(al_cdr(E))]), Env, Stbl, Lang),
    Parts = xar_t18_exact_parts(al_cdr(al_cdr(E)), Env, Stbl, Lang, nil),
    Zero = case ((Lang =:= "js") orelse (Lang =:= "ts")) of
        true -> "0n";
        false -> case (Lang =:= "kotlin") of
            true -> "0L";
            false -> "0"
        end
    end,
    ("(" ++ Size ++ case (Lang =:= "erl") of
    true -> " =:= ";
    false -> case ((Lang =:= "js") orelse (Lang =:= "ts")) of
        true -> " === ";
        false -> " == "
    end
end ++ case (Parts =:= nil orelse Parts =:= []) of
    true -> Zero;
    false -> ("(" ++ string_join(Parts, " + ") ++ ")")
end ++ ")").

%% Render one count contribution in the same host integer type as the map size.
% local
% -spec xar_t18_exact_part(any(), any(), any(), string()) -> string().
xar_t18_exact_part(X, Env, Stbl, Lang) ->
    case ((Lang =:= "go") andalso (is_list(X) andalso X =/= []) andalso (al_car(X) =:= 'if')) of
        true -> ("func() int { if " ++ xar_go_render_cond(al_car(al_cdr(X)), Env, Stbl) ++ " { return 1 }; return 0 }()");
        false -> case (Lang =:= "erl") of
            true -> ("(" ++ xar_t18_render_operand(X, Env, Stbl, Lang) ++ ")");
            false -> ("(" ++ xar_t18_render_operand(X, Env, Stbl, Lang) ++ ")")
        end
    end.

%% Render the count contributions (each exactly zero or one) in the host numeral convention.
% local
% -spec xar_t18_exact_parts(any(), any(), any(), string(), any()) -> any().
xar_t18_exact_parts(Xs, Env, Stbl, Lang, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse is_map(al_car(Xs))) of
        true -> lists:reverse(Acc);
        false ->
            xar_t18_exact_parts(
                al_cdr(Xs),
                Env,
                Stbl,
                Lang,
                al_cons(xar_t18_exact_part(al_car(Xs), Env, Stbl, Lang), Acc)
            )
    end.

%% Remember source types inherited by generated Go lets so pointer-backed optionals can be unwrapped.
xar_t18_go_let_type(Name, Rhs, Env, Stbl) ->
    case (is_atom(Name) andalso
        al_truthy(string_eq_at(al_str(Name), 0, "__xar_t18_tmp")) andalso
        is_atom(Rhs) andalso
        (not (Stbl =:= nil orelse Stbl =:= []))) of
        true -> maps:get(("__go_ltype_" ++ xar_go_env_lookup(al_str(Rhs), Env, Stbl)), Stbl, nil);
        false -> nil
    end.

%% Emit Swift's typed optional projection only for generated bodies that use it.
% -spec xar_t18_swift_prelude(string()) -> string().
xar_t18_swift_prelude(Body) ->
    case al_truthy(xar_str_contains_p(Body, "__alienT18Unwrap(")) of
        true -> "private func __alienT18Unwrap<T>(_ value: T?) -> T { value! }\n\n";
        false -> ""
    end.

%% Seed Rust host types for T18 projections, leaving unchanged functions on their existing path.
% -spec xar_t18_rust_fn_types(string(), any(), any(), any(), any()) -> any().
xar_t18_rust_fn_types(Lang, Body, Bounds, Stbl, Params) ->
    case (Lang =:= "rust") of
        true ->
            case al_truthy(xar_t18_marker_tree_p(Body)) of
                true -> xar_stbl_with_param_tys(al_put(Stbl, "__xar_t18_rust_scope", true), Params);
                false -> case al_truthy(Bounds) of
                    true -> xar_stbl_with_param_tys(Stbl, Params);
                    false -> Stbl
                end
            end;
        false -> Stbl
    end.

%% Scope type tracking only to functions containing the lowered syntax.
% local
% -spec xar_t18_marker_tree_p(any()) -> boolean().
xar_t18_marker_tree_p(E) ->
    case (is_list(E) andalso E =/= []) of
        true ->
            case (not (al_car(E) =:= quote)) of
                true ->
                    case xar_t18_marker_p(E) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case xar_t18_marker_tree_p(al_car(E)) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xar_t18_marker_tree_p(al_cdr(E))
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Remove the host nullable wrapper, not the Alien value, once its nonnil test has succeeded.
% local
% -spec xar_t18_nonnil_expr(any(), any(), any(), string()) -> string().
xar_t18_nonnil_expr(E, Env, Stbl, Lang) ->
    Arg = al_car(al_cdr(E)),
    V = xar_t18_render_operand(Arg, Env, Stbl, Lang),
    case ((Lang =:= "go") andalso is_atom(Arg) andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
        true -> Tgt = maps:get(("__go_ltype_" ++ V), Stbl, nil),
        case (is_list(Tgt) andalso al_truthy(string_eq_at(Tgt, 0, "*"))) of
            true -> ("(*" ++ V ++ ")");
            false -> V
        end;
        false -> case (Lang =:= "cpp") of
            true -> ("([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(" ++ V ++ ")");
            false -> case (Lang =:= "swift") of
                true -> ("__alienT18Unwrap(" ++ V ++ ")");
                false -> case (Lang =:= "kotlin") of
                    true -> ("(" ++ V ++ "!!)");
                    false -> case (Lang =:= "rust") of
                        true -> C = xar_t18_st_rs_classify(xar_t18_st_rs_infer_op(Arg, Env, Stbl), Env, Stbl),
                        case (al_at(C, 0) =:= opt) of
                            true -> ("(" ++ V ++ ").as_ref().expect(\"non-nil binding\").clone()");
                            false -> V
                        end;
                        false -> V
                    end
                end
            end
        end
    end.

%% Central marker dispatch keeps target expression emitters limited to a single thin arm.
% -spec xar_t18_expr(any(), any(), any(), string()) -> string().
xar_t18_expr(E, Env, Stbl, Lang) ->
    case (al_car(E) =:= '__xar_t18_rs_some') of
        true -> ("Some(" ++ xar_t18_render_operand(al_car(al_cdr(E)), Env, Stbl, Lang) ++ ")");
        false -> case (al_car(E) =:= '__xar_t18_nonnil') of
            true -> xar_t18_nonnil_expr(E, Env, Stbl, Lang);
            false -> case (al_car(E) =:= '__xar_t18_equal') of
                true -> xar_t18_equal_expr(E, Env, Stbl, Lang);
                false -> case (al_car(E) =:= '__xar_t18_exact') of
                    true -> xar_t18_exact_expr(E, Env, Stbl, Lang);
                    false -> case (al_car(E) =:= '__xar_t18_nominal') of
                        true -> xar_t18_nominal_expr(E, Env, Stbl, Lang);
                        false -> case (al_car(E) =:= '__xar_t18_field') of
                            true -> xar_t18_field_expr(E, Env, Stbl, Lang);
                            false -> case ((Lang =:= "py") orelse (Lang =:= "js") orelse (Lang =:= "ts") orelse (Lang =:= "erl")) of
                                true -> xar_t18_dynamic_expr(E, Env, Stbl, Lang);
                                false -> xar_t18_static_expr(E, Env, Stbl, Lang)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Normalize a type symbol to lowercase with any leading uniqueness sigil stripped, or "nil"/"".
% local
% -spec xar_t18_st_ty_name(any()) -> string().
xar_t18_st_ty_name(Ty) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> "nil";
        false -> case is_atom(Ty) of
            true -> {values, _B, Nm} = xar_strip_bang(string:lowercase(al_str(Ty))),
            Nm;
            false -> ""
        end
    end.

%% Expand bare non-refinement type aliases before classifying a kind or narrow target.
% local
xar_t18_st_resolve_ty(Ty, Env, Stbl) ->
    case (is_atom(Ty) andalso
        (not (Ty =:= nil orelse Ty =:= [])) andalso
        (not (Stbl =:= nil orelse Stbl =:= []))) of
        true -> xar_expand_ty_alias(Ty, Env, Stbl, 8);
        false -> Ty
    end.

%% Return the canonical stbl key when `ty` names a monomorphic user struct or ADT, else nil.
% local
xar_t18_st_mono_nominal_key(Ty, Env, Stbl) ->
    case ((Stbl =:= nil orelse Stbl =:= []) orelse
        (not is_atom(Ty)) orelse
        (Ty =:= nil orelse Ty =:= [])) of
        true -> nil;
        false ->
            Raw = al_str(Ty),
            {values, Tmod, Mem} = xar_resolve_mod_sym(Raw, true, Env, Stbl),
            Key = case (not (Tmod =:= nil orelse Tmod =:= [])) of
                true -> (Tmod ++ "/" ++ string:lowercase(Mem));
                false -> string:lowercase(Raw)
            end,
            case ((maps:is_key(("__is_struct_" ++ Key), Stbl) orelse maps:is_key(("__adt_dtag_" ++ Key), Stbl)) andalso
                (not maps:is_key(("__type_tparams_" ++ Key), Stbl))) of
                true -> Key;
                false -> nil
            end
    end.

%% Map a packed vector Alien type name to its concrete target spelling, or nil if not packed.
% local
% -spec xar_t18_st_packed_vec_type(string(), string()) -> any().
xar_t18_st_packed_vec_type(Nm, Lang) ->
    case (Lang =:= "go") of
        true -> case (Nm =:= "i64-vec") of
            true -> "[]int64";
            false -> case (Nm =:= "f64-vec") of
                true -> "[]float64";
                false -> case (Nm =:= "f32-vec") of
                    true -> "[]float32";
                    false -> case (Nm =:= "i32-vec") of
                        true -> "[]int32";
                        false -> case (Nm =:= "u8-vec") of
                            true -> "[]uint8";
                            false -> nil
                        end
                    end
                end
            end
        end;
        false -> case (Lang =:= "cpp") of
            true -> case (Nm =:= "i64-vec") of
                true -> "std::vector<int64_t>";
                false -> case (Nm =:= "f64-vec") of
                    true -> "std::vector<double>";
                    false -> case (Nm =:= "f32-vec") of
                        true -> "std::vector<float>";
                        false -> case (Nm =:= "i32-vec") of
                            true -> "std::vector<int32_t>";
                            false -> case (Nm =:= "u8-vec") of
                                true -> "std::vector<uint8_t>";
                                false -> nil
                            end
                        end
                    end
                end
            end;
            false -> case (Lang =:= "swift") of
                true -> case (Nm =:= "i64-vec") of
                    true -> "[Int64]";
                    false -> case (Nm =:= "f64-vec") of
                        true -> "[Double]";
                        false -> case (Nm =:= "f32-vec") of
                            true -> "[Float]";
                            false -> case (Nm =:= "i32-vec") of
                                true -> "[Int32]";
                                false -> case (Nm =:= "u8-vec") of
                                    true -> "[UInt8]";
                                    false -> nil
                                end
                            end
                        end
                    end
                end;
                false -> case (Lang =:= "kotlin") of
                    true -> case (Nm =:= "i64-vec") of
                        true -> "LongArray";
                        false -> case (Nm =:= "f64-vec") of
                            true -> "DoubleArray";
                            false -> case (Nm =:= "f32-vec") of
                                true -> "FloatArray";
                                false -> case (Nm =:= "i32-vec") of
                                    true -> "IntArray";
                                    false -> case (Nm =:= "u8-vec") of
                                        true -> "ByteArray";
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end;
                    false -> case (Lang =:= "rust") of
                        true -> case (Nm =:= "i64-vec") of
                            true -> "Vec<i64>";
                            false -> case (Nm =:= "f64-vec") of
                                true -> "Vec<f64>";
                                false -> case (Nm =:= "f32-vec") of
                                    true -> "Vec<f32>";
                                    false -> case (Nm =:= "i32-vec") of
                                        true -> "Vec<i32>";
                                        false -> case (Nm =:= "u8-vec") of
                                            true -> "Vec<u8>";
                                            false -> nil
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
    end.

%% Look up the static Go local type recorded in `stbl` when `op-expr` is a tracked variable.
% local
xar_t18_st_go_ltype(OpExpr, Env, Stbl) ->
    case (is_atom(OpExpr) andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
        true ->
            Lt = maps:get(("__go_ltype_" ++ xar_go_env_lookup(al_str(OpExpr), Env, Stbl)), Stbl, nil),
            case is_list(Lt) of
                true -> xar_strip_blk_cmts(Lt);
                false -> nil
            end;
        false -> nil
    end.

%% Emit a Go `nil` test handling both untyped `any` values and typed pointer optionals `*T`.
% local
% -spec xar_t18_st_go_nil_kind(any(), string(), any(), any()) -> string().
xar_t18_st_go_nil_kind(OpExpr, V, Env, Stbl) ->
    Lt = xar_t18_st_go_ltype(OpExpr, Env, Stbl),
    case (is_list(Lt) andalso (al_len(Lt) > 1) andalso (al_at(Lt, 0) =:= 42)) of
        true -> case (Lt =:= "*bool") of
            true -> ("(" ++ V ++ " == nil || !*" ++ V ++ ")");
            false -> ("(" ++ V ++ " == nil)")
        end;
        false -> ("func(x any) bool { switch p := x.(type) { " ++ "case nil: return true; case bool: return !p; " ++ "case *int64: return p == nil; case *int: return p == nil; " ++ "case *float64: return p == nil; case *string: return p == nil; " ++ "case *bool: return p == nil || !*p; case *AlSym: return p == nil; " ++ "case *map[any]any: return p == nil; default: return false } }(" ++ V ++ ")")
    end.

%% Emit a Go host-bool kind guard enforcing strict bool, fix61 range, and distinct `AlSym`.
% local
% -spec xar_t18_st_go_kind(any(), any(), string(), any(), any()) -> string().
xar_t18_st_go_kind(Ty0, OpExpr, V, Env, Stbl) ->
    Ty = xar_t18_st_resolve_ty(Ty0, Env, Stbl),
    Nm = xar_t18_st_ty_name(Ty),
    Lt = xar_t18_st_go_ltype(OpExpr, Env, Stbl),
    Pv = xar_t18_st_packed_vec_type(Nm, "go"),
    Nom = xar_t18_st_mono_nominal_key(Ty, Env, Stbl),
    case (Nm =:= "nil") of
        true -> xar_t18_st_go_nil_kind(OpExpr, V, Env, Stbl);
        false -> case al_truthy(xar_str_eq2(Nm, "i64", "fixnum")) of
            true -> ("func(x any) bool { switch n := x.(type) { " ++ "case int64: return n >= -(int64(1)<<60) && n < (int64(1)<<60); " ++ "case int: m := int64(n); return m >= -(int64(1)<<60) && m < (int64(1)<<60); " ++ "case *int64: return n != nil && *n >= -(int64(1)<<60) && *n < (int64(1)<<60); " ++ "default: return false } }(" ++ V ++ ")");
            false -> case (Nm =:= "int") of
                true -> ("func(x any) bool { switch n := x.(type) { " ++ "case int64, int: return true; case *int64: return n != nil; default: return false } }(" ++ V ++ ")");
                false -> case al_truthy(xar_str_eq2(Nm, "f64", "float")) of
                    true -> ("func(x any) bool { switch n := x.(type) { " ++ "case float64: return true; case *float64: return n != nil; default: return false } }(" ++ V ++ ")");
                    false -> case al_truthy(xar_str_eq2(Nm, "num", "number")) of
                        true -> ("func(x any) bool { switch n := x.(type) { " ++ "case int64, int, float64: return true; case *int64: return n != nil; " ++ "case *float64: return n != nil; default: return false } }(" ++ V ++ ")");
                        false -> case ((Nm =:= "str") orelse (Nm =:= "string")) of
                            true -> ("func(x any) bool { switch s := x.(type) { " ++ "case string: return true; case *string: return s != nil; default: return false } }(" ++ V ++ ")");
                            false -> case al_truthy(xar_str_eq2(Nm, "sym", "symbol")) of
                                true -> ("func(x any) bool { switch s := x.(type) { " ++ "case AlSym: return true; case *AlSym: return s != nil; " ++ "case bool: return s; case *bool: return s != nil && *s; default: return false } }(" ++ V ++ ")");
                                false -> case al_truthy(xar_str_eq2(Nm, "bool", "boolean")) of
                                    true -> ("func(x any) bool { switch p := x.(type) { " ++ "case nil, bool, *bool: return true; " ++ "case *int64: return p == nil; case *int: return p == nil; " ++ "case *float64: return p == nil; case *string: return p == nil; " ++ "case *AlSym: return p == nil; case *map[any]any: return p == nil; " ++ "default: return false } }(" ++ V ++ ")");
                                    false -> case (Nm =:= "map") of
                                        true -> xar_t18_st_go_map_kind(Lt, V);
                                        false -> case (Nm =:= "pair") of
                                            true -> ("func(x any) bool { switch p := x.(type) { " ++ "case AlPair: return true; case *AlPair: return p != nil; default: return false } }(" ++ V ++ ")");
                                            false -> case (not (Pv =:= nil orelse Pv =:= [])) of
                                                true -> ("func(x any) bool { _, ok := x.(" ++ Pv ++ "); return ok }(" ++ V ++ ")");
                                                false -> case (not (Nom =:= nil orelse Nom =:= [])) of
                                                    true -> Tn = xar_go_lookup_pascal(al_str(Ty), Env, Stbl, xar_go_stbl_kw(Stbl)),
                                                    ("func(x any) bool { switch p := x.(type) { case " ++ Tn ++ ": return true; case *" ++ Tn ++ ": return p != nil; default: return false } }(" ++ V ++ ")");
                                                    false -> xar_t18_unsupported(("type pattern " ++ format_sexp(Ty0)), "go")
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

%% Emit a Go narrowing conversion after a successful type guard, unwrapping pointer optionals.
% local
% -spec xar_t18_st_go_as(any(), string(), any(), any()) -> string().
xar_t18_st_go_as(Ty0, V, Env, Stbl) ->
    Ty = xar_t18_st_resolve_ty(Ty0, Env, Stbl),
    Nm = xar_t18_st_ty_name(Ty),
    Pv = xar_t18_st_packed_vec_type(Nm, "go"),
    Nom = xar_t18_st_mono_nominal_key(Ty, Env, Stbl),
    case ((Nm =:= "i64") orelse (Nm =:= "fixnum") orelse (Nm =:= "int")) of
        true -> ("alNarrow[int64](" ++ V ++ ")");
        false -> case al_truthy(xar_str_eq2(Nm, "f64", "float")) of
            true -> ("func(x any) float64 { if p, ok := x.(*float64); ok && p != nil { return *p }; return x.(float64) }(" ++ V ++ ")");
            false -> case ((Nm =:= "str") orelse (Nm =:= "string") orelse (Nm =:= "slice")) of
                true -> ("func(x any) string { if p, ok := x.(*string); ok && p != nil { return *p }; return x.(string) }(" ++ V ++ ")");
                false -> case al_truthy(xar_str_eq2(Nm, "bool", "boolean")) of
                    true -> ("func(x any) bool { switch b := x.(type) { case bool: return b; case *bool: return b != nil && *b; default: return false } }(" ++ V ++ ")");
                    false -> case al_truthy(xar_str_eq2(Nm, "sym", "symbol")) of
                        true -> ("func(x any) AlSym { switch s := x.(type) { case AlSym: return s; case *AlSym: if s != nil { return *s }; case bool: if s { return alSym(\"t\") } }; return x.(AlSym) }(" ++ V ++ ")");
                        false -> case ((Nm =:= "map") orelse al_truthy(xar_t15_record_p(Ty))) of
                            true -> ("func(x any) map[any]any { if p, ok := x.(*map[any]any); ok && p != nil { return *p }; return x.(map[any]any) }(" ++ V ++ ")");
                            false -> case ((Nm =:= "num") orelse (Nm =:= "number") orelse (Nm =:= "any") orelse (Nm =:= "val")) of
                                true -> ("any(" ++ V ++ ")");
                                false -> case (Nm =:= "nil") of
                                    true -> "nil";
                                    false -> case (Nm =:= "pair") of
                                        true -> ("func(x any) AlPair { if p, ok := x.(*AlPair); ok && p != nil { return *p }; return x.(AlPair) }(" ++ V ++ ")");
                                        false -> case (not (Pv =:= nil orelse Pv =:= [])) of
                                            true -> ("func(x any) " ++ Pv ++ " { return x.(" ++ Pv ++ ") }(" ++ V ++ ")");
                                            false -> case (not (Nom =:= nil orelse Nom =:= [])) of
                                                true -> Tn = xar_go_lookup_pascal(al_str(Ty), Env, Stbl, xar_go_stbl_kw(Stbl)),
                                                ("func(x any) " ++ Tn ++ " { if p, ok := x.(*" ++ Tn ++ "); ok && p != nil { return *p }; return x.(" ++ Tn ++ ") }(" ++ V ++ ")");
                                                false -> xar_t18_unsupported(("type narrow " ++ format_sexp(Ty0)), "go")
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

%% Emit a Go map-kind guard handling `map[any]any`, `map[AlSym]any`, pointer optionals, and typed maps.
% local
% -spec xar_t18_st_go_map_kind(any(), string()) -> string().
xar_t18_st_go_map_kind(Lt, V) ->
    case (is_list(Lt) andalso al_truthy(string_eq_at(Lt, 0, "map["))) of
        true -> ("(" ++ V ++ " != nil)");
        false -> ("func(x any) bool { switch m := x.(type) { " ++ "case map[any]any: return m != nil; " ++ "case *map[any]any: return m != nil && *m != nil; " ++ "case map[AlSym]any: return m != nil; " ++ "case *map[AlSym]any: return m != nil && *m != nil; " ++ "default: return false } }(" ++ V ++ ")")
    end.

%% True when a Go local type string is a typed map whose key type accepts `AlSym` (`map[AlSym]...`).
% local
% -spec xar_t18_st_go_alsym_map_p(any()) -> boolean().
xar_t18_st_go_alsym_map_p(Lt) ->
    case is_list(Lt) of true -> string_eq_at(Lt, 0, "map[AlSym]"); false -> nil end.

%% True when a Go local type string is a typed map with a non-`any`, non-`AlSym` key type.
% local
% -spec xar_t18_st_go_other_map_p(any()) -> boolean().
xar_t18_st_go_other_map_p(Lt) ->
    case is_list(Lt) of
        true ->
            case al_truthy(string_eq_at(Lt, 0, "map[")) of
                true ->
                    ((not al_truthy(string_eq_at(Lt, 0, "map[any]"))) andalso
                        (not al_truthy(string_eq_at(Lt, 0, "map[AlSym]"))));
                false -> nil
            end;
        false -> nil
    end.

%% Dispatch all Wave-T18 internal markers for Go.
% local
% -spec xar_t18_st_go_expr(any(), any(), any()) -> string().
xar_t18_st_go_expr(Expr, Env, Stbl) ->
    H = al_car(Expr),
    case (H =:= '__xar_t18_failure') of
        true -> "func() any { panic(\"Match failure\") }()";
        false -> case (H =:= '__xar_t18_kind') of
            true -> xar_t18_st_go_kind(
                al_car(al_cdr(Expr)),
                al_nth(2, Expr),
                xar_t18_render_operand(al_nth(2, Expr), Env, Stbl, "go"),
                Env,
                Stbl
            );
            false -> case (H =:= '__xar_t18_as') of
                true -> xar_t18_st_go_as(
                    al_car(al_cdr(Expr)),
                    xar_t18_render_operand(al_nth(2, Expr), Env, Stbl, "go"),
                    Env,
                    Stbl
                );
                false -> case (H =:= '__xar_t18_map_has') of
                    true -> Mop = al_car(al_cdr(Expr)),
                    Lt = xar_t18_st_go_ltype(Mop, Env, Stbl),
                    M = xar_t18_render_operand(Mop, Env, Stbl, "go"),
                    K = xar_t18_render_operand(al_nth(2, Expr), Env, Stbl, "go"),
                    case al_truthy(xar_t18_st_go_alsym_map_p(Lt)) of
                        true -> ("func() bool { if " ++ M ++ " == nil { return false }; _, ok := " ++ M ++ "[" ++ K ++ "]; return ok }()");
                        false -> case al_truthy(xar_t18_st_go_other_map_p(Lt)) of
                            true -> "false";
                            false -> ("func(m any, k any) bool { switch mp := m.(type) { " ++ "case map[any]any: _, ok := mp[k]; return ok; " ++ "case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; " ++ "case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; " ++ "case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; " ++ "default: return false } }(" ++ M ++ ", " ++ K ++ ")")
                        end
                    end;
                    false -> case (H =:= '__xar_t18_map_get') of
                        true -> Mop_1 = al_car(al_cdr(Expr)),
                        Lt_1 = xar_t18_st_go_ltype(Mop_1, Env, Stbl),
                        M_1 = xar_t18_render_operand(Mop_1, Env, Stbl, "go"),
                        K_1 = xar_t18_render_operand(al_nth(2, Expr), Env, Stbl, "go"),
                        case al_truthy(xar_t18_st_go_alsym_map_p(Lt_1)) of
                            true -> ("func() any { if " ++ M_1 ++ " == nil { return nil }; v, ok := " ++ M_1 ++ "[" ++ K_1 ++ "]; if !ok { return nil }; return v }()");
                            false -> case al_truthy(xar_t18_st_go_other_map_p(Lt_1)) of
                                true -> "nil";
                                false -> ("func(m any, k any) any { switch mp := m.(type) { " ++ "case map[any]any: return mp[k]; " ++ "case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; " ++ "case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; " ++ "case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; " ++ "default: return nil } }(" ++ M_1 ++ ", " ++ K_1 ++ ")")
                            end
                        end;
                        false -> case (H =:= '__xar_t18_map_size') of
                            true -> Mop_2 = al_car(al_cdr(Expr)),
                            Lt_2 = xar_t18_st_go_ltype(Mop_2, Env, Stbl),
                            M_2 = xar_t18_render_operand(Mop_2, Env, Stbl, "go"),
                            case (is_list(Lt_2) andalso al_truthy(string_eq_at(Lt_2, 0, "map["))) of
                                true -> ("func() int { if " ++ M_2 ++ " == nil { return -1 }; return len(" ++ M_2 ++ ") }()");
                                false -> ("func(m any) int { switch mp := m.(type) { " ++ "case map[any]any: return len(mp); " ++ "case *map[any]any: if mp == nil || *mp == nil { return -1 }; return len(*mp); " ++ "case map[AlSym]any: return len(mp); " ++ "case *map[AlSym]any: if mp == nil || *mp == nil { return -1 }; return len(*mp); " ++ "default: return -1 } }(" ++ M_2 ++ ")")
                            end;
                            false -> xar_t18_unsupported(("marker " ++ format_sexp(H)), "go")
                        end
                    end
                end
            end
        end
    end.

%% Emit a C++20 host-bool kind guard handling `AlVal`, `std::optional`, and concrete types cleanly.
% local
% -spec xar_t18_st_cpp_kind(any(), string(), any(), any()) -> string().
xar_t18_st_cpp_kind(Ty0, V, Env, Stbl) ->
    Ty = xar_t18_st_resolve_ty(Ty0, Env, Stbl),
    Nm = xar_t18_st_ty_name(Ty),
    Pv = xar_t18_st_packed_vec_type(Nm, "cpp"),
    Nom = xar_t18_st_mono_nominal_key(Ty, Env, Stbl),
    case (Nm =:= "nil") of
        true -> ("al_is_null(" ++ V ++ ")");
        false -> case al_truthy(xar_str_eq2(Nm, "i64", "fixnum")) of
            true -> ("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; " ++ "if constexpr (std::is_integral_v<_D> && !std::is_same_v<_D, bool>) { " ++ "const int64_t _n = static_cast<int64_t>(_x); return _n >= -(int64_t{1} << 60) && _n < (int64_t{1} << 60); } " ++ "else if constexpr (std::is_same_v<_D, AlVal>) { " ++ "return _x.is_int() && _x.iv >= -(int64_t{1} << 60) && _x.iv < (int64_t{1} << 60); } " ++ "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; " ++ "const AlVal _v(*_x); return _v.is_int() && _v.iv >= -(int64_t{1} << 60) && _v.iv < (int64_t{1} << 60); } " ++ "else { (void)_x; return false; } }(" ++ V ++ "))");
            false -> case (Nm =:= "int") of
                true -> ("al_is_int(" ++ V ++ ")");
                false -> case al_truthy(xar_str_eq2(Nm, "f64", "float")) of
                    true -> ("al_is_f64(" ++ V ++ ")");
                    false -> case al_truthy(xar_str_eq2(Nm, "num", "number")) of
                        true -> ("([&](const auto& _x) -> bool { return al_is_int(_x) || al_is_f64(_x); }(" ++ V ++ "))");
                        false -> case ((Nm =:= "str") orelse (Nm =:= "string")) of
                            true -> ("al_is_str(" ++ V ++ ")");
                            false -> case al_truthy(xar_str_eq2(Nm, "sym", "symbol")) of
                                true -> ("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; " ++ "if constexpr (std::is_same_v<_D, bool>) return _x; " ++ "else if constexpr (std::is_same_v<_D, AlVal>) return _x.is_sym() || _x.kind == AlVal::Kind::Bool; " ++ "else if constexpr (requires { _x.name; requires std::is_same_v<std::decay_t<decltype(_x.name)>, std::string>; }) { (void)_x; return true; } " ++ "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; " ++ "const AlVal _v(*_x); return _v.is_sym() || _v.kind == AlVal::Kind::Bool; } " ++ "else { (void)_x; return false; } }(" ++ V ++ "))");
                                false -> case al_truthy(xar_str_eq2(Nm, "bool", "boolean")) of
                                    true -> ("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; " ++ "if constexpr (std::is_same_v<_D, bool> || std::is_same_v<_D, std::nullptr_t>) { (void)_x; return true; } " ++ "else if constexpr (std::is_same_v<_D, AlVal>) return _x.kind == AlVal::Kind::Nil || _x.kind == AlVal::Kind::Bool; " ++ "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return true; " ++ "const AlVal _v(*_x); return _v.kind == AlVal::Kind::Nil || _v.kind == AlVal::Kind::Bool; } " ++ "else { (void)_x; return false; } }(" ++ V ++ "))");
                                    false -> case (Nm =:= "map") of
                                        true -> ("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; " ++ "if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } " ++ "else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; " ++ "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; " ++ "using _E = std::decay_t<decltype(*_x)>; " ++ "if constexpr (requires { typename _E::mapped_type; }) return true; " ++ "else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; " ++ "else return false; } " ++ "else { (void)_x; return false; } }(" ++ V ++ "))");
                                        false -> case (Nm =:= "pair") of
                                            true -> ("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; " ++ "if constexpr (std::is_same_v<_D, AlPair> || requires { _x.first; _x.second; }) { (void)_x; return true; } " ++ "else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlPair>() != nullptr; " ++ "else if constexpr (requires { _x.has_value(); *_x; }) return _x.has_value() && al_is_pair(*_x); " ++ "else { (void)_x; return false; } }(" ++ V ++ "))");
                                            false -> case (not (Pv =:= nil orelse Pv =:= [])) of
                                                true -> ("([&](const auto& _x) -> bool { if constexpr (requires { _x.has_value(); *_x; }) return _x.has_value() && al_is<" ++ Pv ++ ">(*_x); else return al_is<" ++ Pv ++ ">(_x); }(" ++ V ++ "))");
                                                false -> case (not (Nom =:= nil orelse Nom =:= [])) of
                                                    true -> Tn = xar_cpp_lookup_pascal(al_str(Ty), Env, Stbl, xar_cpp_stbl_kw(Stbl)),
                                                    ("([&](const auto& _x) -> bool { if constexpr (requires { _x.has_value(); *_x; }) return _x.has_value() && al_is<" ++ Tn ++ ">(*_x); else return al_is<" ++ Tn ++ ">(_x); }(" ++ V ++ "))");
                                                    false -> xar_t18_unsupported(("type pattern " ++ format_sexp(Ty0)), "cpp")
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

%% Emit a C++20 narrowing conversion through `al_narrow<T>`, keeping `AlSym` handling for `true`.
% local
% -spec xar_t18_st_cpp_as(any(), string(), any(), any()) -> string().
xar_t18_st_cpp_as(Ty0, V, Env, Stbl) ->
    Ty = xar_t18_st_resolve_ty(Ty0, Env, Stbl),
    Nm = xar_t18_st_ty_name(Ty),
    Pv = xar_t18_st_packed_vec_type(Nm, "cpp"),
    Nom = xar_t18_st_mono_nominal_key(Ty, Env, Stbl),
    case ((Nm =:= "i64") orelse (Nm =:= "fixnum") orelse (Nm =:= "int")) of
        true -> ("al_narrow<int64_t>(" ++ V ++ ")");
        false -> case al_truthy(xar_str_eq2(Nm, "f64", "float")) of
            true -> ("al_narrow<double>(" ++ V ++ ")");
            false -> case ((Nm =:= "str") orelse (Nm =:= "string") orelse (Nm =:= "slice")) of
                true -> ("al_narrow<std::string>(" ++ V ++ ")");
                false -> case al_truthy(xar_str_eq2(Nm, "bool", "boolean")) of
                    true -> ("al_narrow<bool>(" ++ V ++ ")");
                    false -> case al_truthy(xar_str_eq2(Nm, "sym", "symbol")) of
                        true -> ("([&](const auto& _x) -> AlSym { using _D = std::decay_t<decltype(_x)>; " ++ "if constexpr (std::is_same_v<_D, bool>) return al_sym(_x ? \"t\" : \"nil\"); " ++ "else if constexpr (std::is_same_v<_D, AlVal>) return _x.kind == AlVal::Kind::Bool ? al_sym(\"t\") : AlSym{_x.sv}; " ++ "else return al_narrow<AlSym>(_x); }(" ++ V ++ "))");
                        false -> case ((Nm =:= "map") orelse al_truthy(xar_t15_record_p(Ty))) of
                            true -> ("al_narrow<AlMap>(" ++ V ++ ")");
                            false -> case ((Nm =:= "num") orelse (Nm =:= "number") orelse (Nm =:= "any") orelse (Nm =:= "val")) of
                                true -> ("AlVal(" ++ V ++ ")");
                                false -> case (Nm =:= "nil") of
                                    true -> "nullptr";
                                    false -> case (Nm =:= "pair") of
                                        true -> ("al_narrow<AlPair>(" ++ V ++ ")");
                                        false -> case (not (Pv =:= nil orelse Pv =:= [])) of
                                            true -> ("al_narrow<" ++ Pv ++ ">(" ++ V ++ ")");
                                            false -> case (not (Nom =:= nil orelse Nom =:= [])) of
                                                true -> ("al_narrow<" ++ xar_cpp_lookup_pascal(al_str(Ty), Env, Stbl, xar_cpp_stbl_kw(Stbl)) ++ ">(" ++ V ++ ")");
                                                false -> xar_t18_unsupported(("type narrow " ++ format_sexp(Ty0)), "cpp")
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

%% Dispatch all Wave-T18 internal markers for C++20.
% local
% -spec xar_t18_st_cpp_expr(any(), any(), any()) -> string().
xar_t18_st_cpp_expr(Expr, Env, Stbl) ->
    H = al_car(Expr),
    case (H =:= '__xar_t18_failure') of
        true -> "al_error(\"Match failure\")";
        false -> case (H =:= '__xar_t18_kind') of
            true -> xar_t18_st_cpp_kind(
                al_car(al_cdr(Expr)),
                xar_t18_render_operand(al_nth(2, Expr), Env, Stbl, "cpp"),
                Env,
                Stbl
            );
            false -> case (H =:= '__xar_t18_as') of
                true -> xar_t18_st_cpp_as(
                    al_car(al_cdr(Expr)),
                    xar_t18_render_operand(al_nth(2, Expr), Env, Stbl, "cpp"),
                    Env,
                    Stbl
                );
                false -> case (H =:= '__xar_t18_map_has') of
                    true -> M = xar_t18_render_operand(al_car(al_cdr(Expr)), Env, Stbl, "cpp"),
                    K = xar_t18_render_operand(al_nth(2, Expr), Env, Stbl, "cpp"),
                    ("([&](const auto& _m, const auto& _k) -> bool { " ++ "if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); " ++ "else return al_has(_m, _k); }(" ++ M ++ ", " ++ K ++ "))");
                    false -> case (H =:= '__xar_t18_map_get') of
                        true -> M_1 = xar_t18_render_operand(al_car(al_cdr(Expr)), Env, Stbl, "cpp"),
                        K_1 = xar_t18_render_operand(al_nth(2, Expr), Env, Stbl, "cpp"),
                        ("([&](const auto& _m, const auto& _k) -> AlVal { " ++ "if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; " ++ "else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(" ++ M_1 ++ ", " ++ K_1 ++ "))");
                        false -> case (H =:= '__xar_t18_map_size') of
                            true -> M_2 = xar_t18_render_operand(al_car(al_cdr(Expr)), Env, Stbl, "cpp"),
                            ("([&](const auto& _m) -> int64_t { using _D = std::decay_t<decltype(_m)>; " ++ "if constexpr (requires { typename _D::mapped_type; _m.size(); }) return static_cast<int64_t>(_m.size()); " ++ "else if constexpr (std::is_same_v<_D, AlVal>) { if (const auto* _mp = _m.template try_as<AlMap>()) return static_cast<int64_t>(_mp->size()); return -1; } " ++ "else if constexpr (requires { _m.has_value(); *_m; }) { if (!_m.has_value()) return -1; " ++ "using _E = std::decay_t<decltype(*_m)>; " ++ "if constexpr (requires { typename _E::mapped_type; _m->size(); }) return static_cast<int64_t>(_m->size()); " ++ "else if constexpr (std::is_same_v<_E, AlVal>) { if (const auto* _mp = _m->template try_as<AlMap>()) return static_cast<int64_t>(_mp->size()); return -1; } " ++ "else return -1; } else { (void)_m; return -1; } }(" ++ M_2 ++ "))");
                            false -> xar_t18_unsupported(("marker " ++ format_sexp(H)), "cpp")
                        end
                    end
                end
            end
        end
    end.

%% Emit a Swift host-Bool kind guard; fails closed on `sym` since Swift erases symbols to `String`.
% local
% -spec xar_t18_st_sw_kind(any(), string(), any(), any()) -> string().
xar_t18_st_sw_kind(Ty0, V, Env, Stbl) ->
    Ty = xar_t18_st_resolve_ty(Ty0, Env, Stbl),
    Nm = xar_t18_st_ty_name(Ty),
    Pv = xar_t18_st_packed_vec_type(Nm, "swift"),
    Nom = xar_t18_st_mono_nominal_key(Ty, Env, Stbl),
    case (Nm =:= "nil") of
        true -> ("({ (_ x: Any?) -> Bool in guard let v = x else { return true }; " ++ "if let b = v as? Bool { return !b }; " ++ "if case Optional<Any>.none = v { return true }; return false }(" ++ V ++ "))");
        false -> case al_truthy(xar_str_eq2(Nm, "i64", "fixnum")) of
            true -> ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; " ++ "if let n = v as? Int64 { return n >= -(Int64(1) << 60) && n < (Int64(1) << 60) }; " ++ "if let n = v as? Int { let m = Int64(n); return m >= -(Int64(1) << 60) && m < (Int64(1) << 60) }; " ++ "return false }(" ++ V ++ "))");
            false -> case (Nm =:= "int") of
                true -> ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return (v is Int64) || (v is Int) }(" ++ V ++ "))");
                false -> case al_truthy(xar_str_eq2(Nm, "f64", "float")) of
                    true -> ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is Double }(" ++ V ++ "))");
                    false -> case al_truthy(xar_str_eq2(Nm, "num", "number")) of
                        true -> ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return (v is Int64) || (v is Int) || (v is Double) }(" ++ V ++ "))");
                        false -> case ((Nm =:= "str") orelse (Nm =:= "string") orelse (Nm =:= "slice")) of
                            true -> ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is String }(" ++ V ++ "))");
                            false -> case al_truthy(xar_str_eq2(Nm, "bool", "boolean")) of
                                true -> ("({ (_ x: Any?) -> Bool in guard let v = x else { return true }; " ++ "if v is Bool { return true }; if case Optional<Any>.none = v { return true }; return false }(" ++ V ++ "))");
                                false -> case (Nm =:= "map") of
                                    true -> ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is [AnyHashable: Any] }(" ++ V ++ "))");
                                    false -> case (not (Pv =:= nil orelse Pv =:= [])) of
                                        true -> ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is " ++ Pv ++ " }(" ++ V ++ "))");
                                        false -> case (not (Nom =:= nil orelse Nom =:= [])) of
                                            true -> Tn = xar_sw_lookup_pascal(al_str(Ty), Env, Stbl, xar_sw_stbl_kw(Stbl)),
                                            ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is " ++ Tn ++ " }(" ++ V ++ "))");
                                            false -> xar_t18_unsupported(("type pattern " ++ format_sexp(Ty0)), "swift")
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

%% Emit a Swift narrowing conversion that accepts both `Any`/`T` and `Any?`/`T?` without cast warnings.
% local
% -spec xar_t18_st_sw_as(any(), string(), any(), any()) -> string().
xar_t18_st_sw_as(Ty0, V, Env, Stbl) ->
    Ty = xar_t18_st_resolve_ty(Ty0, Env, Stbl),
    Nm = xar_t18_st_ty_name(Ty),
    Pv = xar_t18_st_packed_vec_type(Nm, "swift"),
    Nom = xar_t18_st_mono_nominal_key(Ty, Env, Stbl),
    case al_truthy(xar_str_eq2(Nm, "i64", "fixnum")) of
        true -> ("({ (_ x: Any?) -> Int64 in if let n = x as? Int64 { return n }; " ++ "if let n = x as? Int { return Int64(n) }; fatalError(\"Match narrow failed\") }(" ++ V ++ "))");
        false -> case (Nm =:= "int") of
            true -> ("({ (_ x: Any?) -> Int in if let n = x as? Int { return n }; " ++ "if let n = x as? Int64 { return Int(n) }; fatalError(\"Match narrow failed\") }(" ++ V ++ "))");
            false -> case al_truthy(xar_str_eq2(Nm, "f64", "float")) of
                true -> ("({ (_ x: Any?) -> Double in x as! Double }(" ++ V ++ "))");
                false -> case ((Nm =:= "str") orelse (Nm =:= "string") orelse (Nm =:= "slice")) of
                    true -> ("({ (_ x: Any?) -> String in x as! String }(" ++ V ++ "))");
                    false -> case al_truthy(xar_str_eq2(Nm, "bool", "boolean")) of
                        true -> ("({ (_ x: Any?) -> Bool in (x as? Bool) ?? false }(" ++ V ++ "))");
                        false -> case ((Nm =:= "map") orelse al_truthy(xar_t15_record_p(Ty))) of
                            true -> ("({ (_ x: Any?) -> [AnyHashable: Any] in x as! [AnyHashable: Any] }(" ++ V ++ "))");
                            false -> case ((Nm =:= "num") orelse (Nm =:= "number") orelse (Nm =:= "any") orelse (Nm =:= "val")) of
                                true -> ("(" ++ V ++ ")");
                                false -> case (Nm =:= "nil") of
                                    true -> "nil";
                                    false -> case (not (Pv =:= nil orelse Pv =:= [])) of
                                        true -> ("({ (_ x: Any?) -> " ++ Pv ++ " in x as! " ++ Pv ++ " }(" ++ V ++ "))");
                                        false -> case (not (Nom =:= nil orelse Nom =:= [])) of
                                            true -> Tn = xar_sw_lookup_pascal(al_str(Ty), Env, Stbl, xar_sw_stbl_kw(Stbl)),
                                            ("({ (_ x: Any?) -> " ++ Tn ++ " in x as! " ++ Tn ++ " }(" ++ V ++ "))");
                                            false -> xar_t18_unsupported(("type narrow " ++ format_sexp(Ty0)), "swift")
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

%% Dispatch all Wave-T18 internal markers for Swift, unwrapping boxed `Optional<Any>.none` on reads.
% local
% -spec xar_t18_st_sw_expr(any(), any(), any()) -> string().
xar_t18_st_sw_expr(Expr, Env, Stbl) ->
    H = al_car(Expr),
    case (H =:= '__xar_t18_failure') of
        true -> "fatalError(\"Match failure\")";
        false -> case (H =:= '__xar_t18_kind') of
            true -> xar_t18_st_sw_kind(
                al_car(al_cdr(Expr)),
                xar_t18_render_operand(al_nth(2, Expr), Env, Stbl, "swift"),
                Env,
                Stbl
            );
            false -> case (H =:= '__xar_t18_as') of
                true -> xar_t18_st_sw_as(
                    al_car(al_cdr(Expr)),
                    xar_t18_render_operand(al_nth(2, Expr), Env, Stbl, "swift"),
                    Env,
                    Stbl
                );
                false -> case (H =:= '__xar_t18_sym_kind') of
                    true -> V = xar_t18_render_operand(al_car(al_cdr(Expr)), Env, Stbl, "swift"),
                    ("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; " ++ "if v is String { return true }; if let b = v as? Bool { return b }; return false }(" ++ V ++ "))");
                    false -> case (H =:= '__xar_t18_sym_as') of
                        true -> V_1 = xar_t18_render_operand(al_car(al_cdr(Expr)), Env, Stbl, "swift"),
                        ("({ (_ x: Any?) -> String in if let s = x as? String { return s }; " ++ "if let b = x as? Bool, b { return \"t\" }; fatalError(\"Match narrow failed\") }(" ++ V_1 ++ "))");
                        false -> case (H =:= '__xar_t18_map_has') of
                            true -> M = xar_t18_render_operand(al_car(al_cdr(Expr)), Env, Stbl, "swift"),
                            K = xar_t18_render_operand(al_nth(2, Expr), Env, Stbl, "swift"),
                            ("({ (_ m: Any?, _ k: AnyHashable) -> Bool in " ++ "guard let d = m as? [AnyHashable: Any] else { return false }; " ++ "return d.index(forKey: k) != nil }(" ++ M ++ ", " ++ K ++ "))");
                            false -> case (H =:= '__xar_t18_map_get') of
                                true -> M_1 = xar_t18_render_operand(al_car(al_cdr(Expr)), Env, Stbl, "swift"),
                                K_1 = xar_t18_render_operand(al_nth(2, Expr), Env, Stbl, "swift"),
                                ("({ (_ m: Any?, _ k: AnyHashable) -> Any? in " ++ "guard let d = m as? [AnyHashable: Any], let v = d[k] else { return nil }; " ++ "if case Optional<Any>.none = v { return nil }; return v }(" ++ M_1 ++ ", " ++ K_1 ++ "))");
                                false -> case (H =:= '__xar_t18_map_size') of
                                    true -> M_2 = xar_t18_render_operand(al_car(al_cdr(Expr)), Env, Stbl, "swift"),
                                    ("({ (_ m: Any?) -> Int64 in " ++ "guard let d = m as? [AnyHashable: Any] else { return -1 }; " ++ "return Int64(d.count) }(" ++ M_2 ++ "))");
                                    false -> xar_t18_unsupported(("marker " ++ format_sexp(H)), "swift")
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Emit a Kotlin host-Boolean kind guard; fails closed on `sym` since Kotlin erases symbols to `String`.
% local
% -spec xar_t18_st_kt_kind(any(), string(), any(), any()) -> string().
xar_t18_st_kt_kind(Ty0, V, Env, Stbl) ->
    Ty = xar_t18_st_resolve_ty(Ty0, Env, Stbl),
    Nm = xar_t18_st_ty_name(Ty),
    Pv = xar_t18_st_packed_vec_type(Nm, "kotlin"),
    Nom = xar_t18_st_mono_nominal_key(Ty, Env, Stbl),
    case (Nm =:= "nil") of
        true -> ("((" ++ V ++ " as Any?).let { _x -> _x == null || _x == false })");
        false -> case al_truthy(xar_str_eq2(Nm, "i64", "fixnum")) of
            true -> ("((" ++ V ++ " as Any?).let { _x -> when (_x) { " ++ "is Long -> _x >= -(1L shl 60) && _x < (1L shl 60); " ++ "is Int -> true; else -> false } })");
            false -> case (Nm =:= "int") of
                true -> ("((" ++ V ++ " as Any?).let { _x -> _x is Long || _x is Int || _x is java.math.BigInteger })");
                false -> case al_truthy(xar_str_eq2(Nm, "f64", "float")) of
                    true -> ("((" ++ V ++ " as Any?) is Double)");
                    false -> case al_truthy(xar_str_eq2(Nm, "num", "number")) of
                        true -> ("((" ++ V ++ " as Any?).let { _x -> _x is Long || _x is Int || _x is java.math.BigInteger || _x is Double })");
                        false -> case ((Nm =:= "str") orelse (Nm =:= "string") orelse (Nm =:= "slice")) of
                            true -> ("((" ++ V ++ " as Any?) is String)");
                            false -> case al_truthy(xar_str_eq2(Nm, "bool", "boolean")) of
                                true -> ("((" ++ V ++ " as Any?).let { _x -> _x == null || _x is Boolean })");
                                false -> case (Nm =:= "map") of
                                    true -> ("((" ++ V ++ " as Any?) is Map<*, *>)");
                                    false -> case (Nm =:= "pair") of
                                        true -> ("((" ++ V ++ " as Any?) is Pair<*, *>)");
                                        false -> case (Nm =:= "fn") of
                                            true -> ("((" ++ V ++ " as Any?) is Function<*>)");
                                            false -> case (not (Pv =:= nil orelse Pv =:= [])) of
                                                true -> ("((" ++ V ++ " as Any?) is " ++ Pv ++ ")");
                                                false -> case (not (Nom =:= nil orelse Nom =:= [])) of
                                                    true -> ("((" ++ V ++ " as Any?) is " ++ xar_kt_lookup_pascal(al_str(Ty), Env, Stbl, xar_kt_stbl_kw(Stbl)) ++ ")");
                                                    false -> xar_t18_unsupported(("type pattern " ++ format_sexp(Ty0)), "kotlin")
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

%% Emit a Kotlin narrowing cast after a successful type guard, widening `Int` to `Long` when needed.
% local
% -spec xar_t18_st_kt_as(any(), string(), any(), any()) -> string().
xar_t18_st_kt_as(Ty0, V, Env, Stbl) ->
    Ty = xar_t18_st_resolve_ty(Ty0, Env, Stbl),
    Nm = xar_t18_st_ty_name(Ty),
    Pv = xar_t18_st_packed_vec_type(Nm, "kotlin"),
    Nom = xar_t18_st_mono_nominal_key(Ty, Env, Stbl),
    case ((Nm =:= "i64") orelse (Nm =:= "fixnum") orelse (Nm =:= "int")) of
        true -> ("((" ++ V ++ " as Any?).let { _x -> when (_x) { is Long -> _x; is Int -> _x.toLong(); else -> _x as Long } })");
        false -> case al_truthy(xar_str_eq2(Nm, "f64", "float")) of
            true -> ("((" ++ V ++ " as Any?) as Double)");
            false -> case ((Nm =:= "str") orelse (Nm =:= "string") orelse (Nm =:= "slice")) of
                true -> ("((" ++ V ++ " as Any?) as String)");
                false -> case al_truthy(xar_str_eq2(Nm, "bool", "boolean")) of
                    true -> ("((" ++ V ++ " as Any?).let { _x -> (_x as? Boolean) ?: false })");
                    false -> case ((Nm =:= "map") orelse al_truthy(xar_t15_record_p(Ty))) of
                        true -> ("((" ++ V ++ " as Any?) as Map<Any?, Any?>)");
                        false -> case ((Nm =:= "num") orelse (Nm =:= "number") orelse (Nm =:= "any") orelse (Nm =:= "val")) of
                            true -> ("(" ++ V ++ " as Any?)");
                            false -> case (Nm =:= "nil") of
                                true -> "null";
                                false -> case (Nm =:= "pair") of
                                    true -> ("((" ++ V ++ " as Any?) as Pair<Any?, Any?>)");
                                    false -> case (not (Pv =:= nil orelse Pv =:= [])) of
                                        true -> ("((" ++ V ++ " as Any?) as " ++ Pv ++ ")");
                                        false -> case (not (Nom =:= nil orelse Nom =:= [])) of
                                            true -> ("((" ++ V ++ " as Any?) as " ++ xar_kt_lookup_pascal(al_str(Ty), Env, Stbl, xar_kt_stbl_kw(Stbl)) ++ ")");
                                            false -> xar_t18_unsupported(("type narrow " ++ format_sexp(Ty0)), "kotlin")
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

%% Dispatch all Wave-T18 internal markers for Kotlin.
% local
% -spec xar_t18_st_kt_expr(any(), any(), any()) -> string().
xar_t18_st_kt_expr(Expr, Env, Stbl) ->
    H = al_car(Expr),
    case (H =:= '__xar_t18_failure') of
        true -> "error(\"Match failure\")";
        false -> case (H =:= '__xar_t18_kind') of
            true -> xar_t18_st_kt_kind(
                al_car(al_cdr(Expr)),
                xar_t18_render_operand(al_nth(2, Expr), Env, Stbl, "kotlin"),
                Env,
                Stbl
            );
            false -> case (H =:= '__xar_t18_as') of
                true -> xar_t18_st_kt_as(
                    al_car(al_cdr(Expr)),
                    xar_t18_render_operand(al_nth(2, Expr), Env, Stbl, "kotlin"),
                    Env,
                    Stbl
                );
                false -> case (H =:= '__xar_t18_sym_kind') of
                    true -> V = xar_t18_render_operand(al_car(al_cdr(Expr)), Env, Stbl, "kotlin"),
                    ("((" ++ V ++ " as Any?).let { _x -> _x is String || _x == true })");
                    false -> case (H =:= '__xar_t18_sym_as') of
                        true -> V_1 = xar_t18_render_operand(al_car(al_cdr(Expr)), Env, Stbl, "kotlin"),
                        ("((" ++ V_1 ++ " as Any?).let { _x -> when (_x) { is String -> _x; true -> \"t\"; else -> _x as String } })");
                        false -> case (H =:= '__xar_t18_map_has') of
                            true -> M = xar_t18_render_operand(al_car(al_cdr(Expr)), Env, Stbl, "kotlin"),
                            K = xar_t18_render_operand(al_nth(2, Expr), Env, Stbl, "kotlin"),
                            ("((" ++ M ++ " as Any?).let { _m -> _m is Map<*, *> && _m.containsKey(" ++ K ++ ") })");
                            false -> case (H =:= '__xar_t18_map_get') of
                                true -> M_1 = xar_t18_render_operand(al_car(al_cdr(Expr)), Env, Stbl, "kotlin"),
                                K_1 = xar_t18_render_operand(al_nth(2, Expr), Env, Stbl, "kotlin"),
                                ("((" ++ M_1 ++ " as Any?).let { _m -> if (_m is Map<*, *>) _m[" ++ K_1 ++ "] else null })");
                                false -> case (H =:= '__xar_t18_map_size') of
                                    true -> M_2 = xar_t18_render_operand(al_car(al_cdr(Expr)), Env, Stbl, "kotlin"),
                                    ("((" ++ M_2 ++ " as Any?).let { _m -> if (_m is Map<*, *>) _m.size.toLong() else -1L })");
                                    false -> xar_t18_unsupported(("marker " ++ format_sexp(H)), "kotlin")
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when every alternative of a flattened `(or ...)` union resolves to a structural record.
% local
% -spec xar_t18_st_rs_all_records_p(any(), any(), any()) -> boolean().
xar_t18_st_rs_all_records_p(Ms, Env, Stbl) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false -> case al_truthy(xar_t15_record_p(xar_t18_st_resolve_ty(al_car(Ms), Env, Stbl))) of
            true -> xar_t18_st_rs_all_records_p(al_cdr(Ms), Env, Stbl);
            false -> nil
        end
    end.

%% Infer the raw Alien type of an operand expression in Rust, looking through T18 internal wrappers.
% local
xar_t18_st_rs_infer_op(OpExpr, Env, Stbl) ->
    case ((is_list(OpExpr) andalso OpExpr =/= []) andalso (al_car(OpExpr) =:= '__xar_t18_nonnil')) of
        true -> Raw = xar_t18_st_rs_infer_op(al_car(al_cdr(OpExpr)), Env, Stbl),
        Cls = xar_t18_st_rs_classify(Raw, Env, Stbl),
        case (al_at(Cls, 0) =:= opt) of
            true -> al_at(Cls, 1);
            false -> Raw
        end;
        false -> case ((is_list(OpExpr) andalso OpExpr =/= []) andalso (al_car(OpExpr) =:= '__xar_t18_as')) of
            true -> al_car(al_cdr(OpExpr));
            false -> case ((is_list(OpExpr) andalso OpExpr =/= []) andalso
                ((al_car(OpExpr) =:= '__xar_t18_map_get') orelse (al_car(OpExpr) =:= '__xar_t18_map_get_req'))) of
                true -> Mc0 = xar_t18_st_rs_classify(xar_t18_st_rs_infer_op(al_car(al_cdr(OpExpr)), Env, Stbl), Env, Stbl),
                Mc = case (al_at(Mc0, 0) =:= opt) of
                    true -> xar_t18_st_rs_classify(al_at(Mc0, 1), Env, Stbl);
                    false -> Mc0
                end,
                Vty = al_at(Mc, 1),
                case (not (al_at(Mc, 0) =:= hmap)) of
                    true -> any;
                    false -> case ((al_car(OpExpr) =:= '__xar_t18_map_get_req') orelse
                        al_truthy(xar_ty_opt_p(xar_canon_or_nil_ty(Vty)))) of
                        true -> Vty;
                        false -> ['?', Vty]
                    end
                end;
                false -> xar_infer_arg_ty(OpExpr, Stbl)
            end
        end
    end.

%% Classify a resolved Alien type into `(vec tag detail)` describing its concrete Rust representation.
% local
% -spec xar_t18_st_rs_classify(any(), any(), any()) -> list().
xar_t18_st_rs_classify(RawTy, Env, Stbl) ->
    Ty = xar_canon_or_nil_ty(xar_t18_st_resolve_ty(RawTy, Env, Stbl)),
    case (Ty =:= nil orelse Ty =:= []) of
        true -> al_vec([dyn, nil]);
        false -> case al_truthy(xar_t15_record_p(Ty)) of
            true -> al_vec([umap, nil]);
            false -> case is_atom(Ty) of
                true -> Nm = xar_t18_st_ty_name(Ty),
                Nom = xar_t18_st_mono_nominal_key(Ty, Env, Stbl),
                case al_truthy(xar_str_eq2(Nm, "i64", "fixnum")) of
                    true -> al_vec([i64, nil]);
                    false -> case (Nm =:= "int") of
                        true -> al_vec([int, nil]);
                        false -> case al_truthy(xar_str_eq2(Nm, "f64", "float")) of
                            true -> al_vec([f64, nil]);
                            false -> case al_truthy(xar_str_eq2(Nm, "num", "number")) of
                                true -> al_vec([num, nil]);
                                false -> case al_truthy(xar_str_eq2(Nm, "bool", "boolean")) of
                                    true -> al_vec([bool, nil]);
                                    false -> case ((Nm =:= "str") orelse (Nm =:= "string") orelse (Nm =:= "slice")) of
                                        true -> al_vec([str, nil]);
                                        false -> case al_truthy(xar_str_eq2(Nm, "sym", "symbol")) of
                                            true -> al_vec([sym, nil]);
                                            false -> case (Nm =:= "map") of
                                                true -> al_vec([umap, nil]);
                                                false -> case (not al_null(xar_t18_st_packed_vec_type(Nm, "rust"))) of
                                                    true -> al_vec([pvec, Nm]);
                                                    false -> case (not (Nom =:= nil orelse Nom =:= [])) of
                                                        true -> al_vec([nom, Nom]);
                                                        false -> al_vec([dyn, nil])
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
                false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty))) of
                    true -> {values, _B, Hn} = xar_strip_bang(string:lowercase(al_str(al_car(Ty)))),
                    case ((Hn =:= "?") andalso al_pairp(al_cdr(Ty))) of
                        true -> al_vec([opt, al_car(al_cdr(Ty))]);
                        false -> case (Hn =:= "map") of
                            true -> Vt = case (al_pairp(al_cdr(Ty)) andalso al_pairp(al_cdr(al_cdr(Ty)))) of
                                true -> al_nth(2, Ty);
                                false -> any
                            end,
                            Vc = xar_t18_st_rs_classify(Vt, Env, Stbl),
                            case (al_at(Vc, 0) =:= dyn) of
                                true -> al_vec([umap, nil]);
                                false -> al_vec([hmap, Vt])
                            end;
                            false -> case ((Hn =:= "or") andalso
                                al_pairp(al_cdr(Ty)) andalso
                                al_truthy(xar_t18_st_rs_all_records_p(xar_flatten_or_args(al_cdr(Ty)), Env, Stbl))) of
                                true -> al_vec([umap, nil]);
                                false -> al_vec([dyn, nil])
                            end
                        end
                    end;
                    false -> al_vec([dyn, nil])
                end
            end
        end
    end.

%% True when `ty` names a concrete Rust-decidable kind (used to return `false` on disjoint concrete values).
% local
% -spec xar_t18_st_rs_known_kind_p(string(), any(), any(), any()) -> boolean().
xar_t18_st_rs_known_kind_p(Nm, Ty, Env, Stbl) ->
    case (Nm =:= "nil") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xar_str_eq2(Nm, "i64", "fixnum") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Nm =:= "int") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xar_str_eq2(Nm, "f64", "float") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xar_str_eq2(Nm, "num", "number") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case xar_str_eq2(Nm, "bool", "boolean") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (Nm =:= "str") of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (Nm =:= "string") of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case (Nm =:= "slice") of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case xar_str_eq2(Nm, "sym", "symbol") of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    ((Nm =:= "map") orelse
                                                                                        (not al_null(xar_t18_st_packed_vec_type(Nm, "rust"))) orelse
                                                                                        (not al_null(xar_t18_st_mono_nominal_key(Ty, Env, Stbl))))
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

%% Emit a Rust kind test on a known non-`Option` concrete type, failing closed on unknown kinds.
% local
% -spec xar_t18_st_rs_kind_concrete(list(), any(), any(), string(), string(), any(), any()) -> string().
xar_t18_st_rs_kind_concrete(Cls, Ty0, Ty, Nm, V, Env, Stbl) ->
    Tag = al_at(Cls, 0),
    Det = al_at(Cls, 1),
    Nname = xar_t11_num_name(Stbl),
    Nom = xar_t18_st_mono_nominal_key(Ty, Env, Stbl),
    case (not al_truthy(xar_t18_st_rs_known_kind_p(Nm, Ty, Env, Stbl))) of
        true -> xar_t18_unsupported(("type pattern " ++ format_sexp(Ty0)), "rust");
        false -> case (Tag =:= i64) of
            true -> case al_truthy(xar_str_eq2(Nm, "i64", "fixnum")) of
                true -> ("((" ++ V ++ ") >= -(1_i64 << 60) && (" ++ V ++ ") < (1_i64 << 60))");
                false -> case ((Nm =:= "int") orelse al_truthy(xar_str_eq2(Nm, "num", "number"))) of
                    true -> "true";
                    false -> "false"
                end
            end;
            false -> case (Tag =:= int) of
                true -> case al_truthy(xar_str_eq2(Nm, "i64", "fixnum")) of
                    true -> ("((" ++ V ++ ") >= -(1_i128 << 60) && (" ++ V ++ ") < (1_i128 << 60))");
                    false -> case ((Nm =:= "int") orelse al_truthy(xar_str_eq2(Nm, "num", "number"))) of
                        true -> "true";
                        false -> "false"
                    end
                end;
                false -> case (Tag =:= num) of
                    true -> case al_truthy(xar_str_eq2(Nm, "i64", "fixnum")) of
                        true -> ("matches!(" ++ V ++ ", " ++ Nname ++ "::Int(__n) if __n >= -(1_i128 << 60) && __n < (1_i128 << 60))");
                        false -> case (Nm =:= "int") of
                            true -> ("matches!(" ++ V ++ ", " ++ Nname ++ "::Int(_))");
                            false -> case al_truthy(xar_str_eq2(Nm, "f64", "float")) of
                                true -> ("matches!(" ++ V ++ ", " ++ Nname ++ "::F64(_))");
                                false -> case al_truthy(xar_str_eq2(Nm, "num", "number")) of
                                    true -> "true";
                                    false -> "false"
                                end
                            end
                        end
                    end;
                    false -> case (Tag =:= f64) of
                        true -> case (al_truthy(xar_str_eq2(Nm, "f64", "float")) orelse al_truthy(xar_str_eq2(Nm, "num", "number"))) of
                            true -> "true";
                            false -> "false"
                        end;
                        false -> case (Tag =:= bool) of
                            true -> case (Nm =:= "nil") of
                                true -> ("(!(" ++ V ++ "))");
                                false -> case al_truthy(xar_str_eq2(Nm, "bool", "boolean")) of
                                    true -> "true";
                                    false -> case al_truthy(xar_str_eq2(Nm, "sym", "symbol")) of
                                        true -> ("(" ++ V ++ ")");
                                        false -> "false"
                                    end
                                end
                            end;
                            false -> case (Tag =:= str) of
                                true -> case ((Nm =:= "str") orelse (Nm =:= "string") orelse (Nm =:= "slice")) of
                                    true -> "true";
                                    false -> "false"
                                end;
                                false -> case (Tag =:= sym) of
                                    true -> case al_truthy(xar_str_eq2(Nm, "sym", "symbol")) of
                                        true -> "true";
                                        false -> "false"
                                    end;
                                    false -> case ((Tag =:= hmap) orelse (Tag =:= umap)) of
                                        true -> case (Nm =:= "map") of
                                            true -> "true";
                                            false -> "false"
                                        end;
                                        false -> case (Tag =:= pvec) of
                                            true -> case (Det =:= Nm) of
                                                true -> "true";
                                                false -> "false"
                                            end;
                                            false -> case (Tag =:= nom) of
                                                true -> case ((not (Nom =:= nil orelse Nom =:= [])) andalso (Det =:= Nom)) of
                                                    true -> "true";
                                                    false -> "false"
                                                end;
                                                false -> xar_t18_unsupported(("type pattern " ++ format_sexp(Ty0)), "rust")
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

%% Emit a Rust view-mode kind predicate on a universal value (matching `xa_render_py_js_ts_rust_expr` predicates).
% local
% -spec xar_t18_st_rs_kind_dyn(string(), string()) -> string().
xar_t18_st_rs_kind_dyn(Nm, V) ->
    case (Nm =:= "nil") of
        true -> ("(" ++ V ++ ").is_none()");
        false -> case (Nm =:= "map") of
            true -> ("mapp(" ++ V ++ ")");
            false -> case al_truthy(xar_str_eq2(Nm, "i64", "fixnum")) of
                true -> ("fixnump(" ++ V ++ ")");
                false -> case (Nm =:= "int") of
                    true -> ("intp(" ++ V ++ ")");
                    false -> case al_truthy(xar_str_eq2(Nm, "f64", "float")) of
                        true -> ("f64p(" ++ V ++ ")");
                        false -> case al_truthy(xar_str_eq2(Nm, "num", "number")) of
                            true -> ("numberp(" ++ V ++ ")");
                            false -> case al_truthy(xar_str_eq2(Nm, "bool", "boolean")) of
                                true -> ("boolp(" ++ V ++ ")");
                                false -> case ((Nm =:= "str") orelse (Nm =:= "string") orelse (Nm =:= "slice")) of
                                    true -> ("stringp(" ++ V ++ ")");
                                    false -> case al_truthy(xar_str_eq2(Nm, "sym", "symbol")) of
                                        true -> ("symbolp(" ++ V ++ ")");
                                        false -> case (Nm =:= "vec") of
                                            true -> ("vecp(" ++ V ++ ")");
                                            false -> case (Nm =:= "list") of
                                                true -> ("listp(" ++ V ++ ")");
                                                false -> ("al_is_" ++ xar_sanitize_ident(Nm, "rust", #{}) ++ "(" ++ V ++ ")")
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

%% Emit a Rust kind test on `Option<Inner>`, preserving fix61, strict bool, and `Some(false)` nil.
% local
% -spec xar_t18_st_rs_kind_opt(any(), any(), any(), string(), string(), any(), any()) -> string().
xar_t18_st_rs_kind_opt(InnerTy, Ty0, Ty, Nm, V, Env, Stbl) ->
    Ic = xar_t18_st_rs_classify(InnerTy, Env, Stbl),
    Itag = al_at(Ic, 0),
    Idet = al_at(Ic, 1),
    Nname = xar_t11_num_name(Stbl),
    Nom = xar_t18_st_mono_nominal_key(Ty, Env, Stbl),
    case (Itag =:= dyn) of
        true -> case (Nm =:= "nil") of
            true -> ("(" ++ V ++ ").is_none()");
            false -> ("(" ++ V ++ ").as_ref().map_or(false, |__v| " ++ xar_t18_st_rs_kind_dyn(Nm, "__v") ++ ")")
        end;
        false -> case (not al_truthy(xar_t18_st_rs_known_kind_p(Nm, Ty, Env, Stbl))) of
            true -> xar_t18_unsupported(("type pattern " ++ format_sexp(Ty0)), "rust");
            false -> case (Nm =:= "nil") of
                true -> case (Itag =:= bool) of
                    true -> ("(" ++ V ++ ").map_or(true, |__b| !__b)");
                    false -> ("(" ++ V ++ ").is_none()")
                end;
                false -> case al_truthy(xar_str_eq2(Nm, "bool", "boolean")) of
                    true -> case (Itag =:= bool) of
                        true -> "true";
                        false -> ("(" ++ V ++ ").is_none()")
                    end;
                    false -> case (Itag =:= i64) of
                        true -> case al_truthy(xar_str_eq2(Nm, "i64", "fixnum")) of
                            true -> ("(" ++ V ++ ").map_or(false, |__n| __n >= -(1_i64 << 60) && __n < (1_i64 << 60))");
                            false -> case ((Nm =:= "int") orelse al_truthy(xar_str_eq2(Nm, "num", "number"))) of
                                true -> ("(" ++ V ++ ").is_some()");
                                false -> "false"
                            end
                        end;
                        false -> case (Itag =:= int) of
                            true -> case al_truthy(xar_str_eq2(Nm, "i64", "fixnum")) of
                                true -> ("(" ++ V ++ ").map_or(false, |__n| __n >= -(1_i128 << 60) && __n < (1_i128 << 60))");
                                false -> case ((Nm =:= "int") orelse al_truthy(xar_str_eq2(Nm, "num", "number"))) of
                                    true -> ("(" ++ V ++ ").is_some()");
                                    false -> "false"
                                end
                            end;
                            false -> case (Itag =:= num) of
                                true -> case al_truthy(xar_str_eq2(Nm, "i64", "fixnum")) of
                                    true -> ("(" ++ V ++ ").as_ref().map_or(false, |__v| matches!(__v, " ++ Nname ++ "::Int(__n) if *__n >= -(1_i128 << 60) && *__n < (1_i128 << 60)))");
                                    false -> case (Nm =:= "int") of
                                        true -> ("(" ++ V ++ ").as_ref().map_or(false, |__v| matches!(__v, " ++ Nname ++ "::Int(_)))");
                                        false -> case al_truthy(xar_str_eq2(Nm, "f64", "float")) of
                                            true -> ("(" ++ V ++ ").as_ref().map_or(false, |__v| matches!(__v, " ++ Nname ++ "::F64(_)))");
                                            false -> case al_truthy(xar_str_eq2(Nm, "num", "number")) of
                                                true -> ("(" ++ V ++ ").is_some()");
                                                false -> "false"
                                            end
                                        end
                                    end
                                end;
                                false -> case (Itag =:= bool) of
                                    true -> case al_truthy(xar_str_eq2(Nm, "sym", "symbol")) of
                                        true -> ("(" ++ V ++ ").unwrap_or(false)");
                                        false -> "false"
                                    end;
                                    false -> case (Itag =:= f64) of
                                        true -> case (al_truthy(xar_str_eq2(Nm, "f64", "float")) orelse al_truthy(xar_str_eq2(Nm, "num", "number"))) of
                                            true -> ("(" ++ V ++ ").is_some()");
                                            false -> "false"
                                        end;
                                        false -> case (Itag =:= str) of
                                            true -> case ((Nm =:= "str") orelse (Nm =:= "string") orelse (Nm =:= "slice")) of
                                                true -> ("(" ++ V ++ ").is_some()");
                                                false -> "false"
                                            end;
                                            false -> case (Itag =:= sym) of
                                                true -> case al_truthy(xar_str_eq2(Nm, "sym", "symbol")) of
                                                    true -> ("(" ++ V ++ ").is_some()");
                                                    false -> "false"
                                                end;
                                                false -> case ((Itag =:= hmap) orelse (Itag =:= umap)) of
                                                    true -> case (Nm =:= "map") of
                                                        true -> ("(" ++ V ++ ").is_some()");
                                                        false -> "false"
                                                    end;
                                                    false -> case (Itag =:= pvec) of
                                                        true -> case (Idet =:= Nm) of
                                                            true -> ("(" ++ V ++ ").is_some()");
                                                            false -> "false"
                                                        end;
                                                        false -> case (Itag =:= nom) of
                                                            true -> case ((not (Nom =:= nil orelse Nom =:= [])) andalso (Idet =:= Nom)) of
                                                                true -> ("(" ++ V ++ ").is_some()");
                                                                false -> "false"
                                                            end;
                                                            false -> xar_t18_unsupported(("type pattern " ++ format_sexp(Ty0)), "rust")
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

%% Emit a Rust narrowing expression for `Option<Inner>` without moving out of a reused scrutinee.
% local
% -spec xar_t18_st_rs_as_opt(any(), any(), any(), string(), string(), any(), any()) -> string().
xar_t18_st_rs_as_opt(InnerTy, Ty0, Ty, Nm, V, Env, Stbl) ->
    Ic = xar_t18_st_rs_classify(InnerTy, Env, Stbl),
    Itag = al_at(Ic, 0),
    Idet = al_at(Ic, 1),
    Nname = xar_t11_num_name(Stbl),
    Nom = xar_t18_st_mono_nominal_key(Ty, Env, Stbl),
    case ((Itag =:= i64) andalso al_truthy(xar_str_eq2(Nm, "i64", "fixnum"))) of
        true -> ("((" ++ V ++ ").as_ref().unwrap().clone())");
        false -> case ((Itag =:= i64) andalso (Nm =:= "int")) of
            true -> ("(*((" ++ V ++ ").as_ref().unwrap()) as i128)");
            false -> case ((Itag =:= int) andalso al_truthy(xar_str_eq2(Nm, "i64", "fixnum"))) of
                true -> ("(*((" ++ V ++ ").as_ref().unwrap()) as i64)");
                false -> case ((Itag =:= int) andalso (Nm =:= "int")) of
                    true -> ("((" ++ V ++ ").as_ref().unwrap().clone())");
                    false -> case ((Itag =:= num) andalso al_truthy(xar_str_eq2(Nm, "i64", "fixnum"))) of
                        true -> ("(match (" ++ V ++ ").as_ref().unwrap() { " ++ Nname ++ "::Int(__n) => *__n as i64, _ => panic!(\"Match narrow failed\") })");
                        false -> case ((Itag =:= num) andalso (Nm =:= "int")) of
                            true -> ("(match (" ++ V ++ ").as_ref().unwrap() { " ++ Nname ++ "::Int(__n) => *__n, _ => panic!(\"Match narrow failed\") })");
                            false -> case ((Itag =:= num) andalso al_truthy(xar_str_eq2(Nm, "f64", "float"))) of
                                true -> ("(match (" ++ V ++ ").as_ref().unwrap() { " ++ Nname ++ "::F64(__f) => *__f, _ => panic!(\"Match narrow failed\") })");
                                false -> case ((Itag =:= bool) andalso al_truthy(xar_str_eq2(Nm, "bool", "boolean"))) of
                                    true -> ("((" ++ V ++ ").unwrap_or(false))");
                                    false -> case (((Itag =:= f64) andalso al_truthy(xar_str_eq2(Nm, "f64", "float"))) orelse
                                        ((Itag =:= str) andalso ((Nm =:= "str") orelse (Nm =:= "string") orelse (Nm =:= "slice"))) orelse
                                        ((Itag =:= sym) andalso al_truthy(xar_str_eq2(Nm, "sym", "symbol"))) orelse
                                        (((Itag =:= hmap) orelse (Itag =:= umap)) andalso
                                            ((Nm =:= "map") orelse al_truthy(xar_t15_record_p(Ty)))) orelse
                                        ((Itag =:= pvec) andalso (Idet =:= Nm)) orelse
                                        ((Itag =:= nom) andalso (not (Nom =:= nil orelse Nom =:= [])) andalso (Idet =:= Nom))) of
                                        true -> ("((" ++ V ++ ").as_ref().unwrap().clone())");
                                        false -> xar_t18_unsupported(("type narrow " ++ format_sexp(Ty0) ++ " on optional"), "rust")
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Emit a Rust narrowing expression on a statically known concrete value, failing closed on `Val`.
% local
% -spec xar_t18_st_rs_as(any(), any(), string(), any(), any()) -> string().
xar_t18_st_rs_as(Ty0, OpExpr, V, Env, Stbl) ->
    Ty = xar_t18_st_resolve_ty(Ty0, Env, Stbl),
    Nm = xar_t18_st_ty_name(Ty),
    Cls = xar_t18_st_rs_classify(xar_t18_st_rs_infer_op(OpExpr, Env, Stbl), Env, Stbl),
    Tag = al_at(Cls, 0),
    Det = al_at(Cls, 1),
    Nname = xar_t11_num_name(Stbl),
    Nom = xar_t18_st_mono_nominal_key(Ty, Env, Stbl),
    case (Tag =:= opt) of
        true -> xar_t18_st_rs_as_opt(Det, Ty0, Ty, Nm, V, Env, Stbl);
        false -> case (Tag =:= dyn) of
            true -> ("((" ++ V ++ ").clone())");
            false -> case ((Tag =:= i64) andalso al_truthy(xar_str_eq2(Nm, "i64", "fixnum"))) of
                true -> V;
                false -> case ((Tag =:= i64) andalso (Nm =:= "int")) of
                    true -> ("((" ++ V ++ ") as i128)");
                    false -> case ((Tag =:= int) andalso al_truthy(xar_str_eq2(Nm, "i64", "fixnum"))) of
                        true -> ("((" ++ V ++ ") as i64)");
                        false -> case ((Tag =:= int) andalso (Nm =:= "int")) of
                            true -> V;
                            false -> case ((Tag =:= num) andalso al_truthy(xar_str_eq2(Nm, "i64", "fixnum"))) of
                                true -> ("(match (" ++ V ++ ") { " ++ Nname ++ "::Int(__n) => __n as i64, _ => panic!(\"Match narrow failed\") })");
                                false -> case ((Tag =:= num) andalso (Nm =:= "int")) of
                                    true -> ("(match (" ++ V ++ ") { " ++ Nname ++ "::Int(__n) => __n, _ => panic!(\"Match narrow failed\") })");
                                    false -> case ((Tag =:= num) andalso al_truthy(xar_str_eq2(Nm, "f64", "float"))) of
                                        true -> ("(match (" ++ V ++ ") { " ++ Nname ++ "::F64(__f) => __f, _ => panic!(\"Match narrow failed\") })");
                                        false -> case ((Tag =:= num) andalso al_truthy(xar_str_eq2(Nm, "num", "number"))) of
                                            true -> V;
                                            false -> case (((Tag =:= f64) andalso al_truthy(xar_str_eq2(Nm, "f64", "float"))) orelse
                                                ((Tag =:= bool) andalso al_truthy(xar_str_eq2(Nm, "bool", "boolean")))) of
                                                true -> V;
                                                false -> case (((Tag =:= str) andalso ((Nm =:= "str") orelse (Nm =:= "string") orelse (Nm =:= "slice"))) orelse
                                                    ((Tag =:= sym) andalso al_truthy(xar_str_eq2(Nm, "sym", "symbol"))) orelse
                                                    (((Tag =:= hmap) orelse (Tag =:= umap)) andalso
                                                        ((Nm =:= "map") orelse al_truthy(xar_t15_record_p(Ty)))) orelse
                                                    ((Tag =:= pvec) andalso (Det =:= Nm)) orelse
                                                    ((Tag =:= nom) andalso (not (Nom =:= nil orelse Nom =:= [])) andalso (Det =:= Nom))) of
                                                    true -> ("((" ++ V ++ ").clone())");
                                                    false -> xar_t18_unsupported(("type narrow " ++ format_sexp(Ty0)), "rust")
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

%% Dispatch all Wave-T18 internal markers for Rust, failing closed on ambient `Val`/`AlienVal`.
% local
% -spec xar_t18_st_rs_expr(any(), any(), any()) -> string().
xar_t18_st_rs_expr(Expr, Env, Stbl) ->
    H = al_car(Expr),
    case (H =:= '__xar_t18_failure') of
        true -> "panic!(\"Match failure\")";
        false -> case (H =:= '__xar_t18_kind') of
            true -> Ty0 = al_car(al_cdr(Expr)),
            Ty = xar_t18_st_resolve_ty(Ty0, Env, Stbl),
            Nm = xar_t18_st_ty_name(Ty),
            Op = al_nth(2, Expr),
            V = xar_t18_render_operand(Op, Env, Stbl, "rust"),
            Cls = xar_t18_st_rs_classify(xar_t18_st_rs_infer_op(Op, Env, Stbl), Env, Stbl),
            case (al_at(Cls, 0) =:= opt) of
                true -> xar_t18_st_rs_kind_opt(al_at(Cls, 1), Ty0, Ty, Nm, V, Env, Stbl);
                false -> case (al_at(Cls, 0) =:= dyn) of
                    true -> xar_t18_st_rs_kind_dyn(Nm, V);
                    false -> xar_t18_st_rs_kind_concrete(Cls, Ty0, Ty, Nm, V, Env, Stbl)
                end
            end;
            false -> case (H =:= '__xar_t18_as') of
                true -> xar_t18_st_rs_as(
                    al_car(al_cdr(Expr)),
                    al_nth(2, Expr),
                    xar_t18_render_operand(al_nth(2, Expr), Env, Stbl, "rust"),
                    Env,
                    Stbl
                );
                false -> case ((H =:= '__xar_t18_map_has') orelse
                    (H =:= '__xar_t18_map_get') orelse
                    (H =:= '__xar_t18_map_get_req') orelse
                    (H =:= '__xar_t18_map_size')) of
                    true -> MOp = al_car(al_cdr(Expr)),
                    Ms = xar_t18_render_operand(MOp, Env, Stbl, "rust"),
                    Mc = xar_t18_st_rs_classify(xar_t18_st_rs_infer_op(MOp, Env, Stbl), Env, Stbl),
                    Tag = al_at(Mc, 0),
                    Inner = case (Tag =:= opt) of
                        true -> xar_t18_st_rs_classify(al_at(Mc, 1), Env, Stbl);
                        false -> Mc
                    end,
                    OptHmap = ((Tag =:= opt) andalso
                        ((al_at(Inner, 0) =:= hmap) orelse (al_at(Inner, 0) =:= umap) orelse (al_at(Inner, 0) =:= dyn))),
                    ValOpt = case (al_at(Inner, 0) =:= hmap) of
                        true ->
                            xar_ty_opt_p(xar_canon_or_nil_ty(al_at(Inner, 1)));
                        false -> nil
                    end,
                    case (not ((Tag =:= hmap) orelse (Tag =:= umap) orelse (Tag =:= dyn) orelse al_truthy(OptHmap))) of
                        true -> xar_t18_unsupported("record pattern on universal map", "rust");
                        false -> case (H =:= '__xar_t18_map_size') of
                            true -> case al_truthy(OptHmap) of
                                true -> ("(" ++ Ms ++ ").as_ref().map_or(-1_i64, |__m| __m.len() as i64)");
                                false -> ("(((" ++ Ms ++ ").len()) as i64)")
                            end;
                            false -> Ks = xar_t18_render_operand(al_nth(2, Expr), Env, Stbl, "rust"),
                            case (H =:= '__xar_t18_map_has') of
                                true -> case al_truthy(OptHmap) of
                                    true -> ("(" ++ Ms ++ ").as_ref().map_or(false, |__m| __m.contains_key(&(" ++ Ks ++ ")))");
                                    false -> ("((" ++ Ms ++ ").contains_key(&(" ++ Ks ++ ")))")
                                end;
                                false -> Lookup = case al_truthy(OptHmap) of
                                    true -> ("(" ++ Ms ++ ").as_ref().and_then(|__m| __m.get(&(" ++ Ks ++ ")).cloned())");
                                    false -> ("((" ++ Ms ++ ").get(&(" ++ Ks ++ ")).cloned())")
                                end,
                                case (H =:= '__xar_t18_map_get_req') of
                                    true -> (Lookup ++ ".expect(\"record key present\")");
                                    false -> case al_truthy(ValOpt) of
                                        true -> (Lookup ++ ".flatten()");
                                        false -> Lookup
                                    end
                                end
                            end
                        end
                    end;
                    false -> xar_t18_unsupported(("marker " ++ format_sexp(H)), "rust")
                end
            end
        end
    end.

%% Render a Wave-T18 internal marker expression for Rust, Go, C++20, Swift, or Kotlin.
% -spec xar_t18_static_expr(any(), any(), any(), string()) -> string().
xar_t18_static_expr(Expr, Env, Stbl, Lang) ->
    case (Lang =:= "go") of
        true -> xar_t18_st_go_expr(Expr, Env, Stbl);
        false -> case (Lang =:= "cpp") of
            true -> xar_t18_st_cpp_expr(Expr, Env, Stbl);
            false -> case (Lang =:= "swift") of
                true -> xar_t18_st_sw_expr(Expr, Env, Stbl);
                false -> case (Lang =:= "kotlin") of
                    true -> xar_t18_st_kt_expr(Expr, Env, Stbl);
                    false -> case (Lang =:= "rust") of
                        true -> xar_t18_st_rs_expr(Expr, Env, Stbl);
                        false -> xar_t18_unsupported(("marker " ++ format_sexp(al_car(Expr))), Lang)
                    end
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

al_equal(A, B) -> A =:= B.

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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

