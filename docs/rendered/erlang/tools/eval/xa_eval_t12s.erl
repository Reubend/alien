% [Alien pure view (erlang) | 127 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xae_t12s_nm/1, xae_t12s_hd/1, xae_t12s_tag/1, xae_t12s_wrap/2, xae_t12s_uniq/2, xae_t12s_subset_p/2, xae_t12s_len_slot/2, xae_t12s_vn_sty/5, xae_t12s_ety_sty/3, xae_t12s_ety_app/4, xae_t12s_subst/2, xae_t12s_sub_map/3, xae_t12s_resolve/4, xae_t12s_resolve_all/4, xae_t12s_decl_sty/3, xae_t12s_fmt_list/2, xae_t12s_pure_eff_p/1, xae_t12s_fmt/1, xae_t12s_len_disp/1, xae_t12s_vn_disp/2, xae_t12s_syms_disp/1, xae_t12s_syms_join/2, xae_t12s_disp/1, xae_t12s_sym_bad/2, xae_t12s_join/2, xae_t12s_has_var_p/1, xae_t12s_len_msg/2, xae_t12s_vn_arg/3, xae_t12s_ret_bad/2, xae_t12s_variadic_p/1, xae_t12s_param_stys/4, xae_t12s_ret_texpr/1, xae_t12s_ret_sty/3, xae_t12s_ret_contract_p/1, xae_t12s_sig/2, xae_t12s_def_head_p/1, xae_t12s_def_name/1, xae_t12s_count_defs/2, xae_t12s_count_variants/2, xae_t12s_collect/4, xae_t12s_cx_fn/1, xae_t12s_cx_tps/1, xae_t12s_cx_sigs/1, xae_t12s_cx_smap/1, xae_t12s_cx_counts/1, xae_t12s_cx_effmap/1, xae_t12s_call_sig/4, xae_t12s_bi_p/3, xae_t12s_lit_list_len/3, xae_t12s_fromlist_kind/1, xae_t12s_make_kind/1, xae_t12s_keeplen_kind/1, xae_t12s_packed_sty/4, xae_t12s_call_binds/5, xae_t12s_call_ret/4, xae_t12s_join_all/4, xae_t12s_last/1, xae_t12s_sty_form/4, xae_t12s_uncond_p/2, xae_t12s_cond_sty/4, xae_t12s_sty/3, xae_t12s_drop_mentioned/2, xae_t12s_dead/1, xae_t12s_dead_p/1, xae_t12s_mentions_local_p/2, xae_t12s_narrow_eq/3, xae_t12s_cmp_head_p/1, xae_t12s_inert_test_p/3, xae_t12s_narrow/4, xae_t12s_bind_param/3, xae_t12s_bind_def_params/3, xae_t12s_bind_def_loop/3, xae_t12s_bind_params/3, xae_t12s_bnd_ty/3, xae_t12s_bnd_name/1, xae_t12s_let_env/4, xae_t12s_let_env_loop/5, xae_t12s_bind_all_syms/2, xae_t12s_fail/2, xae_t12s_chk_args/8, xae_t12s_chk_send/3, xae_t12s_chk_call/4, xae_t12s_chk_bnd/3, xae_t12s_chk_tail/4, xae_t12s_chk_cond_tails/4, xae_t12s_chk_ret_one/4, xae_t12s_vecn_parse/1, xae_t12s_len_arg_p/1, xae_t12s_roles_push_args/2, xae_t12s_rec_roles_push/2, xae_t12s_roles_push/2, xae_t12s_roles_loop/4, xae_t12s_sig_types/3, xae_t12s_chk_roles/4, xae_t12s_walk_list/3, xae_t12s_body/1, xae_t12s_walk_def/3, xae_t12s_walk_lambda/3, xae_t12s_walk_bnds/5, xae_t12s_walk_let/4, xae_t12s_walk_par_let/3, xae_t12s_par_env/3, xae_t12s_walk_bind/3, xae_t12s_walk_if/3, xae_t12s_walk_cond/3, xae_t12s_walk_sc/4, xae_t12s_walk_case/3, xae_t12s_walk_arms/4, xae_t12s_walk_match/4, xae_t12s_opaque_p/1, xae_t12s_walk_form/4, xae_t12s_walk/3, xae_t12s_program/2]).

%% Lowercase name of a non-nil symbol, or nil for every other value.
xae_t12s_nm(X) ->
    case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
        true -> string:lowercase(al_str(X));
        false -> nil
    end.

%% Lowercase head name of a form whose head is a non-nil symbol, else nil.
xae_t12s_hd(E) ->
    case (is_list(E) andalso E =/= []) of
        true -> xae_t12s_nm(al_car(E));
        false -> nil
    end.

%% Tag of a static type record (`sym`, `syms`, `vn`, `bare`, `pid`, `lst`), or nil for an unknown type.
xae_t12s_tag(S) ->
    case (is_tuple(S) andalso element(1, S) =:= al_vec) of
        true -> al_at(S, 0);
        false -> nil
    end.

%% Wraps a known inner type in a `pid` / `lst` record; an unknown inner type leaves the whole type unknown.
xae_t12s_wrap(Tag, Inner) ->
    case (Inner =:= nil orelse Inner =:= []) of
        true -> nil;
        false -> al_vec([Tag, Inner])
    end.

%% Seed a string membership map from a list of lowercase member names for O(N) set queries.
% local
xae_t12s_str_set(Xs, M) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> M;
        false -> xae_t12s_str_set(al_cdr(Xs), al_put(M, al_car(Xs), true))
    end.

%% Map-backed O(N) helper for `xae-t12s-uniq`.
% local
xae_t12s_uniq_seen(Ms, Seen, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> lists:reverse(Acc);
        false -> case maps:is_key(al_car(Ms), Seen) of
            true -> xae_t12s_uniq_seen(al_cdr(Ms), Seen, Acc);
            false -> xae_t12s_uniq_seen(al_cdr(Ms), al_put(Seen, al_car(Ms), true), al_cons(al_car(Ms), Acc))
        end
    end.

%% Drops repeated member names from a singleton member list, keeping first occurrences in order.
xae_t12s_uniq(Ms, Acc) ->
    xae_t12s_uniq_seen(Ms, xae_t12s_str_set(Acc, #{}), Acc).

%% Map-backed O(N) subset loop for `xae-t12s-subset-p`.
% local
% -spec xae_t12s_subset_map_p(any(), any()) -> boolean().
xae_t12s_subset_map_p(A, Bset) ->
    case (not (is_list(A) andalso A =/= [])) of
        true -> true;
        false -> case maps:is_key(al_car(A), Bset) of
            true -> xae_t12s_subset_map_p(al_cdr(A), Bset);
            false -> nil
        end
    end.

%% True when every member of `a` is also a member of `b`.
% -spec xae_t12s_subset_p(any(), any()) -> boolean().
xae_t12s_subset_p(A, B) ->
    case (not (is_list(A) andalso A =/= [])) of
        true -> true;
        false -> xae_t12s_subset_map_p(A, xae_t12s_str_set(B, #{}))
    end.

%% Length slot of a declared length-indexed type: an integer literal stays a count, a header parameter becomes its
%% lowercase name (a rigid length inside its own definition, a flexible one at a call site), anything else nil.
xae_t12s_len_slot(X, Tpset) ->
    case (is_number(X) andalso (not is_float(X)) andalso (X >= 0) andalso (X =< 1048576)) of
        true -> X;
        false -> case (al_truthy(xae_t12_len_sym_p(X)) andalso maps:is_key(string:lowercase(al_str(X)), Tpset)) of
            true -> string:lowercase(al_str(X));
            false -> nil
        end
    end.

%% Length-indexed vector record #(vn kind elem-display len elem-type) for a declared `(vec T L)` / `(f64-vec L)`,
%% or nil when the length is unusable.
% -spec xae_t12s_vn_sty(string(), any(), any(), any(), any()) -> any().
xae_t12s_vn_sty(Kind, Edisp, Lx, Tpset, Esty) ->
    L = xae_t12s_len_slot(Lx, Tpset),
    case (L =:= nil orelse L =:= []) of
        true -> nil;
        false -> al_vec([vn, Kind, Edisp, L, Esty])
    end.

%% Static type of an annotation: `sym`, a closed singleton set, a length-indexed or unindexed vector, a typed
%% actor handle or a typed list, after resolving its outer alias layers; every other annotation is unknown (nil).
xae_t12s_ety_sty(Te, Smap, Tpset) ->
    Et = xae_t12s_resolve(Te, Smap, Tpset, 32),
    Nm = xae_t12s_nm(Et),
    case (not (Nm =:= nil orelse Nm =:= [])) of
        true -> case ((Nm =:= "sym") orelse (Nm =:= "symbol")) of
            true -> al_vec([sym]);
            false -> case (Nm =:= "vec") of
                true -> al_vec([bare, "vec", "vec"]);
                false -> case al_truthy(xae_typed_vec_head_p(Nm)) of
                    true -> al_vec([bare, Nm, Nm]);
                    false -> nil
                end
            end
        end;
        false -> case al_truthy(xae_t12_quote_type_p(Et)) of
            true -> S = xae_t12_singleton_name(Et),
            case (S =:= nil orelse S =:= []) of
                true -> nil;
                false -> al_vec([syms, [S]])
            end;
            false -> case (not ((is_list(Et) andalso Et =/= []) andalso al_truthy(xae_case_proper_p(Et)))) of
                true -> nil;
                false -> xae_t12s_ety_app(Et, xae_t12s_hd(Et), Smap, Tpset)
            end
        end
    end.

%% Static type of a type constructor application (the parameterized half of `xae-t12s-ety-sty`).
xae_t12s_ety_app(Et, Hd, Smap, Tpset) ->
    Args = al_cdr(Et),
    N = xae_proper_list_len_loop(al_cdr(Et), 0),
    case (Hd =:= nil orelse Hd =:= []) of
        true -> nil;
        false -> case (Hd =:= "or") of
            true -> Ms = xae_t12_singleton_members(xae_t12s_resolve_all(Args, Smap, Tpset, nil), nil),
            case (Ms =:= nil orelse Ms =:= []) of
                true -> nil;
                false -> al_vec([syms, xae_t12s_uniq(Ms, nil)])
            end;
            false -> case ((Hd =:= "vec") andalso (N =:= 2)) of
                true -> xae_t12s_vn_sty(
                    "vec",
                    al_cons(raw, al_car(Args)),
                    al_car(al_cdr(Args)),
                    Tpset,
                    xae_t12s_ety_sty(al_car(Args), Smap, Tpset)
                );
                false -> case ((Hd =:= "vec") andalso (N =:= 1)) of
                    true -> al_vec([bare, al_cons(vec, al_car(Args)), "vec", xae_t12s_ety_sty(al_car(Args), Smap, Tpset)]);
                    false -> case (al_truthy(xae_typed_vec_head_p(Hd)) andalso (N =:= 1)) of
                        true -> xae_t12s_vn_sty(Hd, nil, al_car(Args), Tpset, nil);
                        false -> case ((Hd =:= "pid") andalso (N =:= 1)) of
                            true -> xae_t12s_wrap(pid, xae_t12s_ety_sty(al_car(Args), Smap, Tpset));
                            false -> case ((Hd =:= "list") andalso (N =:= 1)) of
                                true -> xae_t12s_wrap(lst, xae_t12s_ety_sty(al_car(Args), Smap, Tpset));
                                false -> xae_t12e_app_sty(Et, Hd, Smap, Tpset)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Substitutes alias type parameters (lowercase name -> argument) throughout an alias body, leaving quoted
%% singletons untouched.
xae_t12s_subst(E, Sub) ->
    case is_atom(E) of
        true -> K = xae_t12s_nm(E),
        case ((not (K =:= nil orelse K =:= [])) andalso maps:is_key(K, Sub)) of
            true -> maps:get(K, Sub, nil);
            false -> E
        end;
        false -> case al_truthy(xae_t12_quote_type_p(E)) of
            true -> E;
            false -> case (is_list(E) andalso E =/= []) of
                true -> al_cons(xae_t12s_subst(al_car(E), Sub), xae_t12s_subst(al_cdr(E), Sub));
                false -> E
            end
        end
    end.

%% Pairs alias type parameter names with the arguments of one alias application.
xae_t12s_sub_map(Tps, Args, Acc) ->
    case ((not (is_list(Tps) andalso Tps =/= [])) orelse (not (is_list(Args) andalso Args =/= []))) of
        true -> Acc;
        false -> xae_t12s_sub_map(al_cdr(Tps), al_cdr(Args), al_put(Acc, al_car(Tps), al_car(Args)))
    end.

%% Resolves the outer alias layers of an annotation WITHOUT ever raising: an alias applied to the wrong number of
%% arguments, or a chain deeper than `depth` (a cycle), yields nil so the annotation stays unknown and the
%% evaluator's own validation reports it in its usual order. Non-alias heads are returned unchanged.
% -spec xae_t12s_resolve(any(), any(), any(), integer()) -> any().
xae_t12s_resolve(Te, Smap, Tpset, Depth) ->
    case (Depth =< 0) of
        true -> nil;
        false -> case is_atom(Te) of
            true -> S = xae_t12s_nm(Te),
            case ((S =:= nil orelse S =:= []) orelse maps:is_key(S, Tpset) orelse al_truthy(xae_sym_bang_p(Te))) of
                true -> Te;
                false ->
                    Arec = xae_lookup_alias(S, Smap),
                    case (Arec =:= nil orelse Arec =:= []) of
                        true -> Te;
                        false -> case (not al_null(al_at(Arec, 0))) of
                            true -> nil;
                            false -> xae_t12s_resolve(al_at(Arec, 1), Smap, Tpset, al_wrap((Depth - 1)))
                        end
                    end
            end;
            false -> case ((is_list(Te) andalso Te =/= []) andalso
                al_truthy(xae_t12s_nm(al_car(Te))) andalso
                al_truthy(xae_case_proper_p(Te)) andalso
                (not al_truthy(xae_sym_bang_p(al_car(Te))))) of
                true -> S_1 = xae_t12s_nm(al_car(Te)),
                Arec_1 = case maps:is_key(S_1, Tpset) of
                    true -> nil;
                    false -> xae_lookup_alias(S_1, Smap)
                end,
                case (Arec_1 =:= nil orelse Arec_1 =:= []) of
                    true -> Te;
                    false -> case (not (xae_proper_list_len_loop(al_at(Arec_1, 0), 0) =:= xae_proper_list_len_loop(al_cdr(Te), 0))) of
                        true -> nil;
                        false -> xae_t12s_resolve(
                            xae_t12s_subst(al_at(Arec_1, 1), xae_t12s_sub_map(al_at(Arec_1, 0), al_cdr(Te), #{})),
                            Smap,
                            Tpset,
                            al_wrap((Depth - 1))
                        )
                    end
                end;
                false -> Te
            end
        end
    end.

%% Resolves every member of a type list (an unresolvable member stays nil, so the list is not all singletons).
xae_t12s_resolve_all(Xs, Smap, Tpset, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_t12s_resolve_all(
                al_cdr(Xs),
                Smap,
                Tpset,
                al_cons(xae_t12s_resolve(al_car(Xs), Smap, Tpset, 32), Acc)
            )
    end.

%% Static type of a surface annotation in a declaration scope (`tpset` holds the header's type parameters).
xae_t12s_decl_sty(Texpr, Smap, Tpset) ->
    xae_t12s_ety_sty(Texpr, Smap, Tpset).

%% Tail-recursively push reversed elements of XS onto STK with space separators for O(N) O(1)-stack formatting.
% local
xae_t12s_fmt_push_rev(Rxs, Stk) ->
    case (not (is_list(Rxs) andalso Rxs =/= [])) of
        true -> Stk;
        false ->
            S1 = al_cons(al_cons(1, al_car(Rxs)), Stk),
            S2 = case al_pairp(al_cdr(Rxs)) of
                true -> al_cons(al_cons(0, " "), S1);
                false -> S1
            end,
            xae_t12s_fmt_push_rev(al_cdr(Rxs), S2)
    end.

%% Iterative O(N) chunk builder for `xae-t12s-fmt`: work items are `(0 . literal-str)` or `(1 . type-expr)`.
% local
% -spec xae_t12s_fmt_work(any(), any()) -> string().
xae_t12s_fmt_work(Stk, Acc) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Item = al_car(Stk),
            Rem = al_cdr(Stk),
            case (al_car(Item) =:= 0) of
                true -> xae_t12s_fmt_work(Rem, al_cons(al_cdr(Item), Acc));
                false ->
                    T0 = al_cdr(Item),
                    case al_truthy(xae_t12_quote_type_p(T0)) of
                        true -> xae_t12s_fmt_work(Rem, [string:lowercase(xae_format_sexp(al_car(al_cdr(T0)))) | al_cons("'", Acc)]);
                        false -> case is_atom(T0) of
                            true -> S = case (T0 =:= nil orelse T0 =:= []) of
                                true -> "nil";
                                false ->
                                    D = string:lowercase(al_str(T0)),
                                    case (D =:= "!pure") of
                                        true -> "()";
                                        false -> D
                                    end
                            end,
                            xae_t12s_fmt_work(Rem, al_cons(S, Acc));
                            false -> case (not ((is_list(T0) andalso T0 =/= []) andalso al_truthy(xae_case_proper_p(T0)))) of
                                true -> xae_t12s_fmt_work(Rem, al_cons(string:lowercase(xae_format_sexp(T0)), Acc));
                                false -> case ((xae_t12s_hd(T0) =:= "fn") andalso
                                    (xae_proper_list_len_loop(T0, 0) =:= 4) andalso
                                    al_truthy(xae_t12s_pure_eff_p(al_nth(3, T0)))) of
                                    true -> xae_t12s_fmt_work(
                                        xae_t12s_fmt_push_rev(
                                            [al_nth(2, T0), al_car(al_cdr(T0)), al_car(T0)],
                                            al_cons(al_cons(0, ")"), Rem)
                                        ),
                                        al_cons("(", Acc)
                                    );
                                    false -> xae_t12s_fmt_work(
                                        xae_t12s_fmt_push_rev(lists:reverse(T0), al_cons(al_cons(0, ")"), Rem)),
                                        al_cons("(", Acc)
                                    )
                                end
                            end
                        end
                    end
            end
    end.

%% Space-separated display of a list of type expressions.
% -spec xae_t12s_fmt_list(any(), string()) -> string().
xae_t12s_fmt_list(Xs, Acc) ->
    Joined = xae_t12s_fmt_work(xae_t12s_fmt_push_rev(lists:reverse(Xs), nil), nil),
    case (Acc =:= "") of
        true -> Joined;
        false -> case (Joined =:= "") of
            true -> Acc;
            false -> (Acc ++ " " ++ Joined)
        end
    end.

%% True for an effect clause that constrains nothing (`!pure` or `()`), which the compiler's display omits.
% -spec xae_t12s_pure_eff_p(any()) -> boolean().
xae_t12s_pure_eff_p(X) ->
    ((X =:= nil orelse X =:= []) orelse (xae_t12s_nm(X) =:= "!pure")).

%% Compiler-style display of a type expression: lowercase names, `'s` singletons, `()` for a `!pure` effect
%% argument and no effect clause on a pure `fn` type, so diagnostics read like the compiler's.
% -spec xae_t12s_fmt(any()) -> string().
xae_t12s_fmt(T0) ->
    xae_t12s_fmt_work([al_cons(1, T0)], nil).

%% Lazily format a `'bare` display slot (string or deferred `(vec . elem-ast)`).
% local
% -spec xae_t12s_bare_disp(any()) -> string().
xae_t12s_bare_disp(D) ->
    case is_list(D) of
        true -> D;
        false -> ("(vec " ++ xae_t12s_fmt(al_cdr(D)) ++ ")")
    end.

%% Lazily format a `'vn` element display slot (nil, string, or deferred `(raw . elem-ast)`).
% local
xae_t12s_vn_edisp(D) ->
    case (D =:= nil orelse D =:= []) of
        true -> nil;
        false -> case is_list(D) of
            true -> D;
            false -> xae_t12s_fmt(al_cdr(D))
        end
    end.

%% Display of one length slot: a count, a rigid parameter name, or `_` for an unbound flexible one.
% -spec xae_t12s_len_disp(any()) -> string().
xae_t12s_len_disp(L) ->
    case (L =:= nil orelse L =:= []) of
        true -> "_";
        false -> case is_list(L) of
            true -> L;
            false -> al_str(L)
        end
    end.

%% Display of a length-indexed vector type with an explicit length slot.
% -spec xae_t12s_vn_disp(any(), any()) -> string().
xae_t12s_vn_disp(S, L) ->
    Ed = xae_t12s_vn_edisp(al_at(S, 2)),
    case (Ed =:= nil orelse Ed =:= []) of
        true -> ("(" ++ al_at(S, 1) ++ " " ++ xae_t12s_len_disp(L) ++ ")");
        false -> ("(" ++ al_at(S, 1) ++ " " ++ Ed ++ " " ++ xae_t12s_len_disp(L) ++ ")")
    end.

%% Display of a closed singleton member list: `'get` for one member, `(or 'get 'post)` for several.
% -spec xae_t12s_syms_disp(any()) -> string().
xae_t12s_syms_disp(Ms) ->
    case al_null(al_cdr(Ms)) of
        true -> ("'" ++ al_car(Ms));
        false -> ("(or" ++ xae_t12s_syms_join(Ms, "") ++ ")")
    end.

%% Collect ` 'member` chunks in O(N) time for `xae-t12s-syms-join`.
% local
xae_t12s_syms_parts(Ms, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> lists:reverse(Acc);
        false -> xae_t12s_syms_parts(al_cdr(Ms), [al_car(Ms) | al_cons(" '", Acc)])
    end.

%% Appends ` 'member` for every singleton member.
% -spec xae_t12s_syms_join(any(), string()) -> string().
xae_t12s_syms_join(Ms, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> Acc;
        false -> (Acc ++ bytes_concat(xae_t12s_syms_parts(Ms, nil)))
    end.

%% Compiler-style display of a static type record.
% -spec xae_t12s_disp(any()) -> string().
xae_t12s_disp(S) ->
    Tg = xae_t12s_tag(S),
    case (Tg =:= sym) of
        true -> "sym";
        false -> case (Tg =:= syms) of
            true -> xae_t12s_syms_disp(al_at(S, 1));
            false -> case (Tg =:= vn) of
                true -> xae_t12s_vn_disp(S, al_at(S, 3));
                false -> case (Tg =:= bare) of
                    true -> xae_t12s_bare_disp(al_at(S, 1));
                    false -> case (Tg =:= pid) of
                        true -> ("(pid " ++ xae_t12s_disp(al_at(S, 1)) ++ ")");
                        false -> case (Tg =:= lst) of
                            true -> ("(list " ++ xae_t12s_disp(al_at(S, 1)) ++ ")");
                            false -> "any"
                        end
                    end
                end
            end
        end
    end.

%% Display of the source type when it cannot flow into closed singleton members `tms`, or nil when it flows (or
%% is unknown): a plain `sym` never narrows to a singleton, and a set with an extra member is refused whole.
xae_t12s_sym_bad(Tms, S) ->
    Tg = xae_t12s_tag(S),
    case (Tg =:= sym) of
        true -> "sym";
        false -> case ((Tg =:= syms) andalso (not al_truthy(xae_t12s_subset_p(al_at(S, 1), Tms)))) of
            true -> xae_t12s_disp(S);
            false -> nil
        end
    end.

%% Join of two branch types: equal types stay, two singleton sets form their union, a singleton set and `sym`
%% widen to `sym`, and two nominal effect types of one struct (or two function references) union their effect lower
%% bounds, as the compiler's covariant effect join does; every other pairing is unknown.
xae_t12s_join(A, B) ->
    Ta = xae_t12s_tag(A),
    Tb = xae_t12s_tag(B),
    case ((Ta =:= nil orelse Ta =:= []) orelse (Tb =:= nil orelse Tb =:= [])) of
        true -> nil;
        false -> case (A =:= B) of
            true -> A;
            false -> case ((Ta =:= bare) andalso
                (Tb =:= bare) andalso
                (al_at(A, 2) =:= al_at(B, 2)) andalso
                (xae_t12s_bare_disp(al_at(A, 1)) =:= xae_t12s_bare_disp(al_at(B, 1)))) of
                true -> A;
                false -> case ((Ta =:= syms) andalso (Tb =:= syms)) of
                    true -> al_vec([syms, xae_t12s_uniq((al_at(A, 1) ++ al_at(B, 1)), nil)]);
                    false -> case ((Ta =:= syms) andalso (Tb =:= sym)) of
                        true -> B;
                        false -> case ((Ta =:= sym) andalso (Tb =:= syms)) of
                            true -> A;
                            false -> case ((Ta =:= nom) andalso (Tb =:= nom) andalso (al_at(A, 1) =:= al_at(B, 1))) of
                                true -> al_vec([nom, al_at(A, 1), xae_t12e_union(al_at(A, 2), al_at(B, 2))]);
                                false -> case ((Ta =:= fnref) andalso (Tb =:= fnref)) of
                                    true -> al_vec([fnref, xae_t12e_union(al_at(A, 1), al_at(B, 1))]);
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when a type mentions a header length parameter by name (as opposed to a literal count) anywhere.
% -spec xae_t12s_has_var_p(any()) -> boolean().
xae_t12s_has_var_p(S) ->
    Tg = xae_t12s_tag(S),
    case (Tg =:= vn) of
        true -> is_list(al_at(S, 3));
        false -> case ((Tg =:= pid) orelse (Tg =:= lst)) of
            true -> xae_t12s_has_var_p(al_at(S, 1));
            false -> nil
        end
    end.

%% Length-mismatch clause the compiler appends to an argument error (`length mismatch: n vs 2` when a rigid
%% parameter is involved, `vector length mismatch: expected 2, got 3` for two counts).
% -spec xae_t12s_len_msg(any(), any()) -> string().
xae_t12s_len_msg(Want, Got) ->
    case (is_list(Want) orelse is_list(Got)) of
        true -> ("length mismatch: " ++ xae_t12s_len_disp(Want) ++ " vs " ++ xae_t12s_len_disp(Got));
        false -> ("vector length mismatch: expected " ++ xae_t12s_len_disp(Want) ++ ", got " ++ xae_t12s_len_disp(Got))
    end.

%% Flow of one argument type `s` into length-indexed parameter `p` under the call's flexible length bindings.
%% Returns (values error-text-or-nil bindings): an unindexed vector of the same kind is refused, and a length
%% that disagrees with the parameter's literal or already-bound flexible length is a mismatch.
xae_t12s_vn_arg(P, S, Binds) ->
    Tg = xae_t12s_tag(S),
    Pl = al_at(P, 3),
    case ((Tg =:= bare) andalso (al_at(S, 2) =:= al_at(P, 1))) of
        true -> {values, ("expected " ++ xae_t12s_vn_disp(
    P,
    case is_list(Pl) of
        true -> maps:get(Pl, Binds, nil);
        false -> Pl
    end
) ++ ", got " ++ xae_t12s_bare_disp(al_at(S, 1))), Binds};
        false -> case ((Tg =:= vn) andalso (al_at(S, 1) =:= al_at(P, 1))) of
            true -> Cur = case is_list(Pl) of
                true -> maps:get(Pl, Binds, nil);
                false -> Pl
            end,
            Sl = al_at(S, 3),
            case (Cur =:= nil orelse Cur =:= []) of
                true -> {values, nil, al_put(Binds, Pl, Sl)};
                false -> case (Cur =:= Sl) of
                    true -> {values, nil, Binds};
                    false -> {values, ("expected " ++ xae_t12s_vn_disp(P, Cur) ++ ", got " ++ xae_t12s_disp(S) ++ "; " ++ xae_t12s_len_msg(Cur, Sl)), Binds}
                end
            end;
            false -> {values, nil, Binds}
        end
    end.

%% Error text when a returned type `s` cannot flow into declared return type `r`, else nil. Inside its own
%% definition a length parameter is rigid, so only the identical length (or count) is accepted.
xae_t12s_ret_bad(R, S) ->
    Tr = xae_t12s_tag(R),
    Ts = xae_t12s_tag(S),
    case (Tr =:= syms) of
        true -> Bad = xae_t12s_sym_bad(al_at(R, 1), S),
        case (Bad =:= nil orelse Bad =:= []) of
            true -> nil;
            false -> ("expected " ++ xae_t12s_disp(R) ++ ", got " ++ Bad)
        end;
        false -> case (not (Tr =:= vn)) of
            true -> nil;
            false -> case ((Ts =:= bare) andalso (al_at(S, 2) =:= al_at(R, 1))) of
                true -> ("expected " ++ xae_t12s_disp(R) ++ ", got " ++ xae_t12s_bare_disp(al_at(S, 1)));
                false -> case ((Ts =:= vn) andalso (al_at(S, 1) =:= al_at(R, 1)) andalso (not (al_at(S, 3) =:= al_at(R, 3)))) of
                    true -> ("expected " ++ xae_t12s_disp(R) ++ ", got " ++ xae_t12s_disp(S));
                    false -> nil
                end
            end
        end
    end.

%% True when a parameter list is not a fixed positional list (an `&rest`-style marker or a dotted tail), so
%% positional argument checks are skipped for it.
% -spec xae_t12s_variadic_p(any()) -> boolean().
xae_t12s_variadic_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> true;
            false -> case (is_atom(al_car(Ps)) andalso
                (not al_null(al_car(Ps))) andalso
                (al_len(al_str(al_car(Ps))) > 0) andalso
                (al_at(al_str(al_car(Ps)), 0) =:= 38)) of
                true -> true;
                false -> xae_t12s_variadic_p(al_cdr(Ps))
            end
        end
    end.

%% Static types of a parameter list's annotations in positional order (nil for an untyped parameter).
xae_t12s_param_stys(Ps, Smap, Tpset, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xae_t12s_param_stys(
                al_cdr(Ps),
                Smap,
                Tpset,
                al_cons(case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                    true -> xae_t12s_decl_sty(al_car(al_cdr(P)), Smap, Tpset);
                    false -> nil
                end, Acc)
            )
    end.

%% Declared return annotation following `->` at the head of a definition tail, or nil.
xae_t12s_ret_texpr(Rest) ->
    case ((is_list(Rest) andalso Rest =/= []) andalso
        (xae_t12s_nm(al_car(Rest)) =:= "->") andalso
        al_pairp(al_cdr(Rest))) of
        true -> al_car(al_cdr(Rest));
        false -> nil
    end.

%% Static type of a declared return annotation. The evaluator reads a 2-element `(T pred)` whose second element
%% is a predicate (it mentions `result` or has a predicate head) as a return contract, not a type application,
%% so such an annotation is left unknown here; nil when absent.
xae_t12s_ret_sty(Rt, Smap, Tpset) ->
    case ((Rt =:= nil orelse Rt =:= []) orelse al_truthy(xae_t12s_ret_contract_p(Rt))) of
        true -> nil;
        false -> xae_t12s_decl_sty(Rt, Smap, Tpset)
    end.

%% True for a 2-element return annotation the evaluator reads as a `(T pred)` return contract.
% -spec xae_t12s_ret_contract_p(any()) -> boolean().
xae_t12s_ret_contract_p(Rt) ->
    case (is_list(Rt) andalso Rt =/= []) of
        true ->
            case (xae_proper_list_len_loop(Rt, 0) =:= 2) of
                true ->
                    case (xae_t12s_nm(al_car(al_cdr(Rt))) =:= "result") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_pairp(al_car(al_cdr(Rt))) of
                                true ->
                                    case xae_ret_mentions_result_p(al_car(al_cdr(Rt))) of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            xae_ret_pred_head_p(al_car(al_cdr(Rt)))
                                    end;
                                false -> nil
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Signature record #(tpset param-types return-type arity raw-param-annotations) of one top-level definition, or
%% `dup` for a definition whose parameter list is not positional.
xae_t12s_sig(F, Smap) ->
    Hinfo = xae_parse_fn_hdr(al_car(al_cdr(F))),
    Tpset = al_at(Hinfo, 2),
    Ps = al_nth(2, F),
    Rt = xae_t12s_ret_texpr(al_cdr(al_cdr(al_cdr(F)))),
    case al_truthy(xae_t12s_variadic_p(Ps)) of
        true -> dup;
        false ->
            al_vec([
                Tpset,
                xae_t12s_param_stys(Ps, Smap, Tpset, nil),
                xae_t12s_ret_sty(Rt, Smap, Tpset),
                xae_proper_list_len_loop(Ps, 0),
                xae_t12_raw_param_tys(Ps, nil)
            ])
    end.

%% True for the four function definition heads.
% -spec xae_t12s_def_head_p(any()) -> boolean().
xae_t12s_def_head_p(Hn) ->
    ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")).

%% Name a definition form binds, or nil when its header is malformed.
xae_t12s_def_name(F) ->
    case (al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F)))) of
        true ->
            H = al_car(al_cdr(F)),
            case al_truthy(xae_t12s_nm(H)) of
                true -> xae_t12s_nm(H);
                false -> case (is_list(H) andalso H =/= []) of
                    true -> xae_t12s_nm(al_car(H));
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Counts every definition name anywhere in the program (nested bodies, `impl` blocks and data included), so a
%% name bound more than once is never checked against one of its signatures.
xae_t12s_count_defs(Stk, Acc) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(X) andalso X =/= [])) of
                true -> xae_t12s_count_defs(Rem, Acc);
                false -> case (al_truthy(xae_t12s_def_head_p(xae_t12s_hd(X))) andalso (not al_null(xae_t12s_def_name(X)))) of
                    true -> Nm = xae_t12s_def_name(X),
                    xae_t12s_count_defs(
                        al_cons(al_cdr(X), Rem),
                        al_put(Acc, Nm, al_wrap((1 + al_map_get_or(Acc, Nm, 0))))
                    );
                    false -> case ((xae_t12s_hd(X) =:= "data") andalso al_pairp(al_cdr(X))) of
                        true -> xae_t12s_count_defs(Rem, xae_t12s_count_variants(al_cdr(al_cdr(X)), Acc));
                        false -> xae_t12s_count_defs([al_car(X) | al_cons(al_cdr(X), Rem)], Acc)
                    end
                end
            end
    end.

%% Counts the constructor name of every variant of a `data` form like a definition, so a struct constructor
%% signature never stands in for a same-named ADT constructor.
xae_t12s_count_variants(Vs, Acc) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Acc;
        false ->
            Nm = case al_pairp(al_car(Vs)) of
                true -> xae_t12s_nm(al_car(al_car(Vs)));
                false -> xae_t12s_nm(al_car(Vs))
            end,
            xae_t12s_count_variants(
                al_cdr(Vs),
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, Nm, al_wrap((1 + al_map_get_or(Acc, Nm, 0))))
                end
            )
    end.

%% Collects the signature of every top-level definition (inside `progn`, `module` and `__xa_mod_top` wrappers).
xae_t12s_collect(Forms, Smap, Counts, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            Hn = xae_t12s_hd(F),
            case (((Hn =:= "progn") orelse (Hn =:= "module")) andalso al_truthy(xae_case_proper_p(F))) of
                true -> xae_t12s_collect(al_cdr(Forms), Smap, Counts, xae_t12s_collect(al_cdr(F), Smap, Counts, Acc));
                false -> case ((Hn =:= "__xa_mod_top") andalso (xae_proper_list_len_loop(F, 0) >= 3)) of
                    true -> xae_t12s_collect(al_cdr(Forms), Smap, Counts, xae_t12s_collect([al_nth(2, F)], Smap, Counts, Acc));
                    false -> case (al_truthy(xae_t12s_def_head_p(Hn)) andalso (not al_null(xae_t12s_def_name(F)))) of
                        true -> Nm = xae_t12s_def_name(F),
                        xae_t12s_collect(
                            al_cdr(Forms),
                            Smap,
                            Counts,
                            al_put(Acc, Nm, case (al_map_get_or(Counts, Nm, 0) > 1) of
                                true -> dup;
                                false -> xae_t12s_sig(F, Smap)
                            end)
                        );
                        false -> xae_t12s_collect(al_cdr(Forms), Smap, Counts, Acc)
                    end
                end
            end
    end.

%% Context record: #(enclosing-function-name-or-nil tpset fsigs smap def-counts effmap). A nil name (top-level code) disables checks.
xae_t12s_cx_fn(Cx) ->
    al_at(Cx, 0).

%% Header type parameters in scope.
xae_t12s_cx_tps(Cx) ->
    al_at(Cx, 1).

%% Collected top-level signatures.
xae_t12s_cx_sigs(Cx) ->
    al_at(Cx, 2).

%% Declaration map for alias expansion.
xae_t12s_cx_smap(Cx) ->
    al_at(Cx, 3).

%% Definition name -> number of definitions of that name anywhere in the program.
xae_t12s_cx_counts(Cx) ->
    al_at(Cx, 4).

%% Top-level function name -> lower bound on the effects its body performs (`xa_eval_t12e.aln`).
xae_t12s_cx_effmap(Cx) ->
    al_at(Cx, 5).

%% Usable signature of an unshadowed call head with `argc` arguments, or nil.
xae_t12s_call_sig(Hn, Args, Env, Cx) ->
    case maps:is_key(Hn, Env) of
        true -> nil;
        false ->
            Sig = maps:get(Hn, xae_t12s_cx_sigs(Cx), nil),
            case ((is_tuple(Sig) andalso element(1, Sig) =:= al_vec) andalso
                (al_at(Sig, 3) =:= xae_proper_list_len_loop(Args, 0))) of
                true -> Sig;
                false -> nil
            end
    end.

%% True when an unshadowed builtin head is in effect: no local binding and no user definition of that name.
% -spec xae_t12s_bi_p(any(), any(), any()) -> boolean().
xae_t12s_bi_p(Hn, Env, Cx) ->
    ((not maps:is_key(Hn, Env)) andalso (not maps:is_key(Hn, xae_t12s_cx_sigs(Cx)))).

%% Element count of a literal list argument (`nil`, `'(...)`, an unshadowed `(list ...)`), mirroring the
%% compiler's `xa-gtyp-lit-list-len`, or nil.
xae_t12s_lit_list_len(X, Env, Cx) ->
    case (X =:= nil orelse X =:= []) of
        true -> 0;
        false -> case (not (is_list(X) andalso X =/= [])) of
            true -> nil;
            false -> case al_truthy(xae_t12_quote_type_p(X)) of
                true -> Q = al_car(al_cdr(X)),
                case (Q =:= nil orelse Q =:= []) of
                    true -> 0;
                    false -> case ((is_list(Q) andalso Q =/= []) andalso al_truthy(xae_case_proper_p(Q))) of
                        true -> xae_proper_list_len_loop(Q, 0);
                        false -> nil
                    end
                end;
                false -> case ((xae_t12s_hd(X) =:= "list") andalso
                    al_truthy(xae_case_proper_p(X)) andalso
                    al_truthy(xae_t12s_bi_p("list", Env, Cx))) of
                    true -> xae_proper_list_len_loop(al_cdr(X), 0);
                    false -> nil
                end
            end
        end
    end.

%% Packed kind constructed by a 1-argument `<kind>-from-list`, or nil.
% -spec xae_t12s_fromlist_kind(string()) -> any().
xae_t12s_fromlist_kind(Hn) ->
    N = al_len(Hn),
    case ((N > 10) andalso
        (al_sub(Hn, al_wrap((N - 10)), N) =:= "-from-list") andalso
        al_truthy(xae_typed_vec_head_p(al_sub(Hn, 0, al_wrap((N - 10)))))) of
        true -> al_sub(Hn, 0, al_wrap((N - 10)));
        false -> nil
    end.

%% Packed kind constructed by a 2-argument `<kind>-make`, or nil.
% -spec xae_t12s_make_kind(string()) -> any().
xae_t12s_make_kind(Hn) ->
    N = al_len(Hn),
    case ((N > 5) andalso
        (al_sub(Hn, al_wrap((N - 5)), N) =:= "-make") andalso
        al_truthy(xae_typed_vec_head_p(al_sub(Hn, 0, al_wrap((N - 5)))))) of
        true -> al_sub(Hn, 0, al_wrap((N - 5)));
        false -> nil
    end.

%% Packed kind of a length-preserving elementwise builtin, whose result has its first argument's length.
% -spec xae_t12s_keeplen_kind(string()) -> any().
xae_t12s_keeplen_kind(Hn) ->
    case ((Hn =:= "f64-vec-add") orelse (Hn =:= "f64-vec-mul") orelse (Hn =:= "f64-vec-scale")) of
        true -> "f64-vec";
        false -> case ((Hn =:= "f32-vec-add") orelse (Hn =:= "f32-vec-scale")) of
            true -> "f32-vec";
            false -> case (Hn =:= "i32-vec-add") of
                true -> "i32-vec";
                false -> nil
            end
        end
    end.

%% Type of a packed-vector builtin result: a literal length infers `(kind N)`, a non-literal one the unindexed
%% kind, and an elementwise op keeps its first argument's length; nil for every other call.
xae_t12s_packed_sty(Hn, Args, Env, Cx) ->
    N = xae_proper_list_len_loop(Args, 0),
    Fk = xae_t12s_fromlist_kind(Hn),
    Mk = xae_t12s_make_kind(Hn),
    Kk = xae_t12s_keeplen_kind(Hn),
    case ((not (Fk =:= nil orelse Fk =:= [])) andalso (N =:= 1)) of
        true -> L = xae_t12s_lit_list_len(al_car(Args), Env, Cx),
        case ((not (L =:= nil orelse L =:= [])) andalso (L =< 1048576)) of
            true -> al_vec([vn, Fk, nil, L]);
            false -> al_vec([bare, Fk, Fk])
        end;
        false -> case ((not (Mk =:= nil orelse Mk =:= [])) andalso (N =:= 2)) of
            true -> L_1 = al_car(Args),
            case (is_number(L_1) andalso (not is_float(L_1)) andalso (L_1 >= 0) andalso (L_1 =< 1048576)) of
                true -> al_vec([vn, Mk, nil, L_1]);
                false -> case al_truthy(xae_t21_maybe_len_expr_p(L_1)) of
                    true -> nil;
                    false -> al_vec([bare, Mk, Mk])
                end
            end;
            false -> case ((not (Kk =:= nil orelse Kk =:= [])) andalso (N =:= 2)) of
                true -> S0 = xae_t12s_sty(al_car(Args), Env, Cx),
                case ((xae_t12s_tag(S0) =:= vn) andalso (al_at(S0, 1) =:= Kk)) of
                    true -> al_vec([vn, Kk, nil, al_at(S0, 3)]);
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Flexible length bindings a call establishes, ignoring mismatches (the walker reports those).
xae_t12s_call_binds(Pstys, Args, Env, Cx, Binds) ->
    case ((not (is_list(Pstys) andalso Pstys =/= [])) orelse (not (is_list(Args) andalso Args =/= []))) of
        true -> Binds;
        false ->
            P = al_car(Pstys),
            case (xae_t12s_tag(P) =:= vn) of
                true ->
                    {values, _Err, B2} = xae_t12s_vn_arg(P, xae_t12s_sty(al_car(Args), Env, Cx), Binds),
                    xae_t12s_call_binds(al_cdr(Pstys), al_cdr(Args), Env, Cx, B2);
                false -> xae_t12s_call_binds(al_cdr(Pstys), al_cdr(Args), Env, Cx, Binds)
            end
    end.

%% Result type of a call to a user definition: its declared return type, with a returned length parameter
%% resolved through the call's bindings; a type that still mentions a parameter is unknown, and so is a declared
%% `any` result (the compiler types such a call from the definition's body, not as gradual `any`).
xae_t12s_call_ret(Sig, Args, Env, Cx) ->
    R = al_at(Sig, 2),
    case (xae_t12s_tag(R) =:= any) of
        true -> nil;
        false -> case (not al_truthy(xae_t12s_has_var_p(R))) of
            true -> R;
            false -> case ((xae_t12s_tag(R) =:= vn) andalso is_list(al_at(R, 3))) of
                true -> L = maps:get(al_at(R, 3), xae_t12s_call_binds(al_at(Sig, 1), Args, Env, Cx, #{}), nil),
                case (L =:= nil orelse L =:= []) of
                    true -> nil;
                    false -> al_vec([vn, al_at(R, 1), al_at(R, 2), L])
                end;
                false -> nil
            end
        end
    end.

%% Common element type of a homogeneous `(list ...)` literal, or nil when any element differs or is unknown: the
%% compiler keeps a heterogeneous literal's element types positionally, so `car` of one is its FIRST element's
%% type, never a join of all of them.
xae_t12s_join_all(Xs, Env, Cx, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> case (Acc =:= xae_t12s_sty(al_car(Xs), Env, Cx)) of
            true -> xae_t12s_join_all(al_cdr(Xs), Env, Cx, Acc);
            false -> nil
        end
    end.

%% Last element of a non-empty proper list.
xae_t12s_last(Xs) ->
    case al_pairp(al_cdr(Xs)) of
        true -> xae_t12s_last(al_cdr(Xs));
        false -> al_car(Xs)
    end.

%% Static type of a compound expression with an unshadowed symbol head.
% -spec xae_t12s_sty_form(string(), any(), any(), any()) -> any().
xae_t12s_sty_form(Hn, Args, Env, Cx) ->
    Sig = xae_t12s_call_sig(Hn, Args, Env, Cx),
    case (not (Sig =:= nil orelse Sig =:= [])) of
        true -> xae_t12s_call_ret(Sig, Args, Env, Cx);
        false -> case maps:is_key(Hn, xae_t12s_cx_sigs(Cx)) of
            true -> nil;
            false -> case (Hn =:= "if") of
                true -> case ((is_list(Args) andalso Args =/= []) andalso
                    al_pairp(al_cdr(Args)) andalso
                    al_pairp(al_cdr(al_cdr(Args)))) of
                    true ->
                        xae_t12s_join(
                            xae_t12s_sty(al_car(al_cdr(Args)), xae_t12s_narrow(al_car(Args), true, Env, Cx), Cx),
                            xae_t12s_sty(al_nth(2, Args), xae_t12s_narrow(al_car(Args), nil, Env, Cx), Cx)
                        );
                    false -> nil
                end;
                false -> case (Hn =:= "progn") of
                    true -> case (is_list(Args) andalso Args =/= []) of
                        true -> xae_t12s_sty(xae_t12s_last(Args), Env, Cx);
                        false -> nil
                    end;
                    false -> case (Hn =:= "cond") of
                        true -> xae_t12s_cond_sty(Args, Env, Cx, nil);
                        false -> case ((Hn =:= "let") orelse (Hn =:= "let*")) of
                            true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                true -> xae_t12s_sty(xae_t12s_last(al_cdr(Args)), xae_t12s_let_env(Hn, al_car(Args), Env, Cx), Cx);
                                false -> nil
                            end;
                            false -> case ((Hn =:= "list") andalso (is_list(Args) andalso Args =/= [])) of
                                true -> L = xae_t12s_wrap(lst, xae_t12s_join_all(al_cdr(Args), Env, Cx, xae_t12s_sty(al_car(Args), Env, Cx))),
                                case (L =:= nil orelse L =:= []) of
                                    true -> xae_t12e_lit_sty(Hn, Args, Env, Cx);
                                    false -> L
                                end;
                                false -> case ((Hn =:= "car") andalso (is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                                    true -> S = xae_t12s_sty(al_car(Args), Env, Cx),
                                    case (xae_t12s_tag(S) =:= lst) of
                                        true -> al_at(S, 1);
                                        false -> nil
                                    end;
                                    false -> case (Hn =:= "lambda") of
                                        true -> xae_t12e_lambda_sty(Args, Env, Cx);
                                        false -> case (Hn =:= "vec") of
                                            true -> xae_t12e_lit_sty(Hn, Args, Env, Cx);
                                            false -> C = xae_t12e_ctor_sty(Hn, Args, Env, Cx),
                                            case (C =:= nil orelse C =:= []) of
                                                true -> xae_t12s_packed_sty(Hn, Args, Env, Cx);
                                                false -> C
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

%% True for a `cond` test that always holds: an unshadowed `t` or `else`, or a number or string literal.
% -spec xae_t12s_uncond_p(any(), any()) -> boolean().
xae_t12s_uncond_p(C, Env) ->
    (is_number(C) orelse
        is_list(C) orelse
        (((C =:= true) orelse (xae_t12s_nm(C) =:= "t") orelse (xae_t12s_nm(C) =:= "else")) andalso
            (not maps:is_key(xae_t12s_nm(C), Env)))).

%% Join of the returned arms of a `cond` up to its first unconditional clause, narrowing each arm by its test and
%% later arms by the negation of earlier ones; unknown when no unconditional clause ends it (the value may be nil).
xae_t12s_cond_sty(Cls, Env, Cx, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> nil;
        false -> case (not (al_pairp(al_car(Cls)) andalso al_pairp(al_cdr(al_car(Cls))))) of
            true -> nil;
            false -> Cl = al_car(Cls),
            S = xae_t12s_sty(xae_t12s_last(al_cdr(Cl)), xae_t12s_narrow(al_car(Cl), true, Env, Cx), Cx),
            J = case (Acc =:= nil orelse Acc =:= []) of
                true -> S;
                false -> xae_t12s_join(Acc, S)
            end,
            case (J =:= nil orelse J =:= []) of
                true -> nil;
                false -> case al_truthy(xae_t12s_uncond_p(al_car(Cl), Env)) of
                    true -> J;
                    false -> xae_t12s_cond_sty(al_cdr(Cls), xae_t12s_narrow(al_car(Cl), nil, Env, Cx), Cx, J)
                end
            end
        end
    end.

%% Static type of an expression under scope `env` (lowercase name -> type or nil), or nil when unknown.
xae_t12s_sty(E, Env, Cx) ->
    case is_atom(E) of
        true -> case (E =:= nil orelse E =:= []) of
            true -> nil;
            false -> case maps:is_key(string:lowercase(al_str(E)), Env) of
                true -> maps:get(string:lowercase(al_str(E)), Env, nil);
                false -> xae_t12e_sym_sty(string:lowercase(al_str(E)), Cx)
            end
        end;
        false -> case (not (is_list(E) andalso E =/= [])) of
            true -> nil;
            false -> case (al_truthy(xae_t12_quote_type_p(E)) andalso (not maps:is_key("quote", Env))) of
                true -> S = xae_t12_singleton_name(E),
                case (S =:= nil orelse S =:= []) of
                    true -> nil;
                    false -> al_vec([syms, [S]])
                end;
                false -> Hn = xae_t12s_hd(E),
                case ((Hn =:= nil orelse Hn =:= []) orelse maps:is_key(Hn, Env)) of
                    true -> nil;
                    false -> xae_t12s_sty_form(Hn, al_cdr(E), Env, Cx)
                end
            end
        end
    end.

%% Forgets the static type of every scoped name an expression mentions (names it never binds are left alone),
%% the conservative fallback for a test this audit does not model: the compiler may narrow those names there.
xae_t12s_drop_mentioned(Stk, Env) ->
    case ((not (is_list(Stk) andalso Stk =/= [])) orelse (al_len(Env) =:= 0)) of
        true -> Env;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> K = xae_t12s_nm(X),
                xae_t12s_drop_mentioned(
                    Rem,
                    case ((not (K =:= nil orelse K =:= [])) andalso (not al_null(maps:get(K, Env, nil)))) of
                        true -> al_put(Env, K, nil);
                        false -> Env
                    end
                );
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xae_t12s_drop_mentioned([al_car(X) | al_cons(al_cdr(X), Rem)], Env);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xae_t12s_drop_mentioned((xae_vec_to_list(X, 0, al_len(X), nil) ++ Rem), Env);
                        false -> xae_t12s_drop_mentioned(Rem, Env)
                    end
                end
            end
    end.

%% Marks a scope as possibly unreachable: the compiler may prove a branch dead (its narrowed local becomes the
%% bottom type) and then accepts anything there, so every check under a marked scope is skipped. The key is a
%% string no source symbol can spell.
xae_t12s_dead(Env) ->
    al_put(Env, " dead", true).

%% True when a scope is marked possibly unreachable.
% -spec xae_t12s_dead_p(any()) -> boolean().
xae_t12s_dead_p(Env) ->
    maps:is_key(" dead", Env).

%% True when an expression mentions any name bound in the local scope (a parameter or binder of any type).
% -spec xae_t12s_mentions_local_p(any(), any()) -> boolean().
xae_t12s_mentions_local_p(Stk, Env) ->
    case ((not (is_list(Stk) andalso Stk =/= [])) orelse (al_len(Env) =:= 0)) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> case ((not (X =:= nil orelse X =:= [])) andalso maps:is_key(string:lowercase(al_str(X)), Env)) of
                    true -> true;
                    false -> xae_t12s_mentions_local_p(Rem, Env)
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xae_t12s_mentions_local_p([al_car(X) | al_cons(al_cdr(X), Rem)], Env);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xae_t12s_mentions_local_p((xae_vec_to_list(X, 0, al_len(X), nil) ++ Rem), Env);
                        false -> xae_t12s_mentions_local_p(Rem, Env)
                    end
                end
            end
    end.

%% Narrowing of a local through `(eq x 's)` / `(equal x 's)`, mirroring the compiler's `xa-sym-narrow-eq`: the
%% true branch keeps only `'s`, the false branch drops it from a closed set, and a plain `sym` becomes `'s` on the
%% true branch only. A branch the test proves unreachable is marked dead, as is either branch of a test on a local
%% whose type this audit does not track (a nullable or otherwise unmodeled closed set may make it dead).
% -spec xae_t12s_narrow_eq(any(), boolean(), any()) -> any().
xae_t12s_narrow_eq(C, Pol, Env) ->
    Pr = xae_t12_eq_pair(al_cdr(C)),
    case (Pr =:= nil orelse Pr =:= []) of
        true -> case al_truthy(xae_t12s_mentions_local_p([C], Env)) of
            true -> xae_t12s_dead(Env);
            false -> Env
        end;
        false -> case (not maps:is_key(al_car(Pr), Env)) of
            true -> Env;
            false -> K = al_car(Pr),
            Nm = al_cdr(Pr),
            Ty = maps:get(K, Env, nil),
            Tg = xae_t12s_tag(Ty),
            case (Ty =:= nil orelse Ty =:= []) of
                true -> xae_t12s_dead(Env);
                false -> case (Tg =:= sym) of
                    true -> case al_truthy(Pol) of
                        true -> al_put(Env, K, al_vec([syms, [Nm]]));
                        false -> Env
                    end;
                    false -> case ((Tg =:= syms) andalso al_truthy(Pol)) of
                        true -> case al_truthy(xae_t12_mem_p(Nm, al_at(Ty, 1))) of
                            true -> al_put(Env, K, al_vec([syms, [Nm]]));
                            false -> xae_t12s_dead(Env)
                        end;
                        false -> case (Tg =:= syms) of
                            true -> Rest = xae_t12_drop_mem(Nm, al_at(Ty, 1), nil),
                            case (Rest =:= nil orelse Rest =:= []) of
                                true -> xae_t12s_dead(Env);
                                false -> al_put(Env, K, al_vec([syms, Rest]))
                            end;
                            false -> al_put(Env, K, nil)
                        end
                    end
                end
            end
        end
    end.

%% Comparison builtins: their result says nothing about any argument's type, so the compiler never narrows on them.
% -spec xae_t12s_cmp_head_p(string()) -> boolean().
xae_t12s_cmp_head_p(Hn) ->
    ((Hn =:= "<") orelse
        (Hn =:= ">") orelse
        (Hn =:= "<=") orelse
        (Hn =:= ">=") orelse
        (Hn =:= "=") orelse
        (Hn =:= "fx<") orelse
        (Hn =:= "fx>") orelse
        (Hn =:= "fx<=") orelse
        (Hn =:= "fx>=") orelse
        (Hn =:= "fx=") orelse
        (Hn =:= "f64<") orelse
        (Hn =:= "f64>") orelse
        (Hn =:= "f64<=") orelse
        (Hn =:= "f64>=") orelse
        (Hn =:= "f64=")).

%% True for a test the compiler cannot narrow on: a comparison, or a call to a local or user-defined function
%% (only builtin type predicates, `null`, equality and generated struct/ADT predicates narrow).
% -spec xae_t12s_inert_test_p(string(), any(), any()) -> boolean().
xae_t12s_inert_test_p(Hn, Env, Cx) ->
    case maps:is_key(Hn, Env) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case maps:is_key(Hn, xae_t12s_cx_sigs(Cx)) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xae_t12s_cmp_head_p(Hn)
            end
    end.

%% Collect the proper prefix of `cs` in reverse order into `acc` without crashing on improper lists.
% local
xae_t12s_rev_prefix(Cs, Acc) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> Acc;
        false -> xae_t12s_rev_prefix(al_cdr(Cs), al_cons(al_car(Cs), Acc))
    end.

%% Push reversed operand list `rcs` onto `stk` tagged with polarity `pol`.
% local
% -spec xae_t12s_push_pol(any(), boolean(), any()) -> any().
xae_t12s_push_pol(Rcs, Pol, Stk) ->
    case (Rcs =:= nil orelse Rcs =:= []) of
        true -> Stk;
        false -> xae_t12s_push_pol(al_cdr(Rcs), Pol, al_cons(al_cons(al_car(Rcs), Pol), Stk))
    end.

%% Explicit-stack worker narrowing a branch scope across `eq`/`equal`, `not`, `and`, `or`, and inert/constant tests.
% local
xae_t12s_narrow_work(Stk, Env, Cx) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse al_truthy(xae_t12s_dead_p(Env))) of
        true -> Env;
        false ->
            C = al_car(al_car(Stk)),
            Pol = al_cdr(al_car(Stk)),
            Rest = al_cdr(Stk),
            Hn = xae_t12s_hd(C),
            case (C =:= nil orelse C =:= []) of
                true -> xae_t12s_narrow_work(
                    Rest,
                    case al_truthy(Pol) of
                        true -> xae_t12s_dead(Env);
                        false -> Env
                    end,
                    Cx
                );
                false -> case is_atom(C) of
                    true -> xae_t12s_narrow_work(
                        Rest,
                        case maps:is_key(string:lowercase(al_str(C)), Env) of
                            true -> xae_t12s_drop_mentioned([C], Env);
                            false -> case al_truthy(Pol) of
                                true -> Env;
                                false -> xae_t12s_dead(Env)
                            end
                        end,
                        Cx
                    );
                    false -> case (not (is_list(C) andalso C =/= [])) of
                        true -> xae_t12s_narrow_work(
                            Rest,
                            case al_truthy(Pol) of
                                true -> Env;
                                false -> xae_t12s_dead(Env)
                            end,
                            Cx
                        );
                        false -> case (Hn =:= nil orelse Hn =:= []) of
                            true -> xae_t12s_narrow_work(Rest, xae_t12s_dead(Env), Cx);
                            false -> case al_truthy(xae_t12s_inert_test_p(Hn, Env, Cx)) of
                                true -> xae_t12s_narrow_work(Rest, xae_t12s_drop_mentioned([C], Env), Cx);
                                false -> case ((Hn =:= "eq") orelse (Hn =:= "equal")) of
                                    true -> xae_t12s_narrow_work(Rest, xae_t12s_narrow_eq(C, Pol, Env), Cx);
                                    false -> case ((Hn =:= "not") andalso al_pairp(al_cdr(C)) andalso al_null(al_cdr(al_cdr(C)))) of
                                        true -> xae_t12s_narrow_work(al_cons(al_cons(al_car(al_cdr(C)), (not al_truthy(Pol))), Rest), Env, Cx);
                                        false -> case ((Hn =:= "and") andalso al_truthy(Pol)) of
                                            true -> xae_t12s_narrow_work(xae_t12s_push_pol(xae_t12s_rev_prefix(al_cdr(C), nil), true, Rest), Env, Cx);
                                            false -> case ((Hn =:= "or") andalso (not al_truthy(Pol))) of
                                                true -> xae_t12s_narrow_work(xae_t12s_push_pol(xae_t12s_rev_prefix(al_cdr(C), nil), nil, Rest), Env, Cx);
                                                false -> case al_truthy(xae_t12s_mentions_local_p([C], Env)) of
                                                    true -> xae_t12s_narrow_work(Rest, xae_t12s_dead(Env), Cx);
                                                    false -> xae_t12s_narrow_work(Rest, Env, Cx)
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

%% Scope of one branch of a test. `eq`/`equal` against a quoted symbol, `not`, a conjunction on its true branch
%% and a disjunction on its false branch are modeled; an inert test forgets the names it mentions; any other test
%% (a type predicate, `null`, a struct predicate, ...) that mentions a local may prove the branch dead, so the
%% branch is marked dead. A constant test marks its never-taken branch dead.
% -spec xae_t12s_narrow(any(), boolean(), any(), any()) -> any().
xae_t12s_narrow(C, Pol, Env, Cx) ->
    case al_truthy(xae_t12s_dead_p(Env)) of
        true -> Env;
        false -> xae_t12s_narrow_work([al_cons(C, Pol)], Env, Cx)
    end.

%% Binds one parameter or typed binder: a bare name is unknown, `(x T ...)` takes its declared type.
xae_t12s_bind_param(P, Env, Cx) ->
    case al_truthy(xae_t12s_nm(P)) of
        true -> al_put(Env, xae_t12s_nm(P), nil);
        false -> case ((is_list(P) andalso P =/= []) andalso
            al_truthy(xae_t12s_nm(al_car(P))) andalso
            al_pairp(al_cdr(P))) of
            true -> al_put(Env, xae_t12s_nm(al_car(P)), xae_t12s_decl_sty(al_car(al_cdr(P)), xae_t12s_cx_smap(Cx), xae_t12s_cx_tps(Cx)));
            false -> Env
        end
    end.

%% Scope of a definition's parameters: as `xae-t12s-bind-params`, except that a parameter of a positional parameter
%% list that is untyped or declared `any` is gradual `any` (the compiler types it so; a `let` binder or a return
%% annotated `any` keeps its initializer's type instead), which the effect-claim checks rely on.
xae_t12s_bind_def_params(Ps, Env, Cx) ->
    case al_truthy(xae_t12s_variadic_p(Ps)) of
        true -> xae_t12s_bind_params(Ps, Env, Cx);
        false -> xae_t12s_bind_def_loop(Ps, Env, Cx)
    end.

%% Worker of `xae-t12s-bind-def-params`.
xae_t12s_bind_def_loop(Ps, Env, Cx) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Env;
        false -> case al_truthy(xae_t12s_nm(al_car(Ps))) of
            true -> xae_t12s_bind_def_loop(al_cdr(Ps), al_put(Env, xae_t12s_nm(al_car(Ps)), al_vec([any])), Cx);
            false -> case (al_pairp(al_car(Ps)) andalso
                al_truthy(xae_t12s_nm(al_car(al_car(Ps)))) andalso
                al_pairp(al_cdr(al_car(Ps))) andalso
                (xae_t12s_nm(xae_t12s_resolve(al_car(al_cdr(al_car(Ps))), xae_t12s_cx_smap(Cx), xae_t12s_cx_tps(Cx), 32)) =:= "any")) of
                true -> xae_t12s_bind_def_loop(al_cdr(Ps), al_put(Env, xae_t12s_nm(al_car(al_car(Ps))), al_vec([any])), Cx);
                false -> xae_t12s_bind_def_loop(al_cdr(Ps), xae_t12s_bind_param(al_car(Ps), Env, Cx), Cx)
            end
        end
    end.

%% Extends a scope with every entry of a parameter or binder list.
xae_t12s_bind_params(Ps, Env, Cx) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Env;
        false -> xae_t12s_bind_params(al_cdr(Ps), xae_t12s_bind_param(al_car(Ps), Env, Cx), Cx)
    end.

%% Type one `let` / `let*` binding gives its name: the declared type when annotated, else the initializer's
%% inferred type (the compiler infers an unannotated `let` binder from its initializer).
xae_t12s_bnd_ty(B, Ienv, Cx) ->
    Lhs = al_car(B),
    case (is_list(Lhs) andalso Lhs =/= []) of
        true -> case al_pairp(al_cdr(Lhs)) of
            true -> xae_t12s_decl_sty(al_car(al_cdr(Lhs)), xae_t12s_cx_smap(Cx), xae_t12s_cx_tps(Cx));
            false -> nil
        end;
        false -> case al_pairp(al_cdr(B)) of
            true -> xae_t12s_sty(al_car(al_cdr(B)), Ienv, Cx);
            false -> nil
        end
    end.

%% Name a `let` binding introduces, or nil.
xae_t12s_bnd_name(B) ->
    case (not (is_list(B) andalso B =/= [])) of
        true -> xae_t12s_nm(B);
        false -> case al_pairp(al_car(B)) of
            true -> xae_t12s_nm(al_car(al_car(B)));
            false -> xae_t12s_nm(al_car(B))
        end
    end.

%% Scope after a `let` (parallel: initializers see `env0`) or `let*` (sequential) binding list.
xae_t12s_let_env(Hn, Bnds, Env, Cx) ->
    xae_t12s_let_env_loop((Hn =:= "let*"), Bnds, Env, Env, Cx).

%% Accumulates `let` / `let*` bindings into `env`, typing each initializer in `env0` or the growing scope.
% -spec xae_t12s_let_env_loop(boolean(), any(), any(), any(), any()) -> any().
xae_t12s_let_env_loop(Seq, Bnds, Env0, Env, Cx) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> Env;
        false ->
            B = al_car(Bnds),
            Nm = xae_t12s_bnd_name(B),
            xae_t12s_let_env_loop(
                Seq,
                al_cdr(Bnds),
                Env0,
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> Env;
                    false ->
                        al_put(Env, Nm, case (is_list(B) andalso B =/= []) of
                    true ->
                        xae_t12s_bnd_ty(
                            B,
                            case al_truthy(Seq) of
                                true -> Env;
                                false -> Env0
                            end,
                            Cx
                        );
                    false -> nil
                end)
                end,
                Cx
            )
    end.

%% Binds every symbol of a `match` pattern as an unknown local, so a pattern variable never resolves to an outer
%% binding or a top-level definition of the same name.
xae_t12s_bind_all_syms(Stk, Env) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> Env;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> xae_t12s_bind_all_syms(
                    Rem,
                    case (X =:= nil orelse X =:= []) of
                        true -> Env;
                        false -> al_put(Env, string:lowercase(al_str(X)), nil)
                    end
                );
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xae_t12s_bind_all_syms([al_car(X) | al_cons(al_cdr(X), Rem)], Env);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xae_t12s_bind_all_syms((xae_vec_to_list(X, 0, al_len(X), nil) ++ Rem), Env);
                        false -> xae_t12s_bind_all_syms(Rem, Env)
                    end
                end
            end
    end.

%% Raises the compiler's `Type error in <fn>: <what>` diagnostic.
% -spec xae_t12s_fail(any(), string()) -> any().
xae_t12s_fail(Cx, What) ->
    xae_raise(("Type error in " ++ xae_t12s_cx_fn(Cx) ++ ": " ++ What)).

%% Checks each argument of a call to a user definition against its parameter's singleton or length-indexed
%% type, threading the call's flexible length bindings left to right, and against its effect claims.
xae_t12s_chk_args(Callee, Pstys, Ptes, Tps, Args, Env, Cx, Binds) ->
    case ((not (is_list(Pstys) andalso Pstys =/= [])) orelse (not (is_list(Args) andalso Args =/= []))) of
        true -> true;
        false ->
            P = al_car(Pstys),
            Tg = xae_t12s_tag(P),
            S = xae_t12s_sty(al_car(Args), Env, Cx),
            case (Tg =:= syms) of
                true -> Bad = xae_t12s_sym_bad(al_at(P, 1), S),
                case (Bad =:= nil orelse Bad =:= []) of
                    true ->
                        xae_t12e_chk_arg(
                            Callee,
                            case (is_list(Ptes) andalso Ptes =/= []) of
                                true -> al_car(Ptes);
                                false -> nil
                            end,
                            Tps,
                            S,
                            Cx
                        ),
                        xae_t12s_chk_args(
                            Callee,
                            al_cdr(Pstys),
                            case (is_list(Ptes) andalso Ptes =/= []) of
                                true -> al_cdr(Ptes);
                                false -> nil
                            end,
                            Tps,
                            al_cdr(Args),
                            Env,
                            Cx,
                            Binds
                        );
                    false -> xae_t12s_fail(Cx, ("argument to " ++ Callee ++ " expected " ++ xae_t12s_disp(P) ++ ", got " ++ Bad))
                end;
                false -> case (Tg =:= vn) of
                    true -> {values, Err, B2} = xae_t12s_vn_arg(P, S, Binds),
                    case (Err =:= nil orelse Err =:= []) of
                        true ->
                            xae_t12e_chk_arg(
                                Callee,
                                case (is_list(Ptes) andalso Ptes =/= []) of
                                    true -> al_car(Ptes);
                                    false -> nil
                                end,
                                Tps,
                                S,
                                Cx
                            ),
                            xae_t12s_chk_args(
                                Callee,
                                al_cdr(Pstys),
                                case (is_list(Ptes) andalso Ptes =/= []) of
                                    true -> al_cdr(Ptes);
                                    false -> nil
                                end,
                                Tps,
                                al_cdr(Args),
                                Env,
                                Cx,
                                B2
                            );
                        false -> xae_t12s_fail(Cx, ("argument to " ++ Callee ++ " " ++ Err))
                    end;
                    false -> xae_t12e_chk_arg(
                        Callee,
                        case (is_list(Ptes) andalso Ptes =/= []) of
                            true -> al_car(Ptes);
                            false -> nil
                        end,
                        Tps,
                        S,
                        Cx
                    ),
                    xae_t12s_chk_args(
                        Callee,
                        al_cdr(Pstys),
                        case (is_list(Ptes) andalso Ptes =/= []) of
                            true -> al_cdr(Ptes);
                            false -> nil
                        end,
                        Tps,
                        al_cdr(Args),
                        Env,
                        Cx,
                        Binds
                    )
                end
            end
    end.

%% Checks `(send p msg)` on a typed actor handle: the protocol of `(pid T)` is invariant, so a message outside
%% a singleton protocol is refused wherever the handle came from.
xae_t12s_chk_send(Args, Env, Cx) ->
    Ps = xae_t12s_sty(al_car(Args), Env, Cx),
    case ((xae_t12s_tag(Ps) =:= pid) andalso (xae_t12s_tag(al_at(Ps, 1)) =:= syms)) of
        true ->
            Bad = xae_t12s_sym_bad(al_at(al_at(Ps, 1), 1), xae_t12s_sty(al_car(al_cdr(Args)), Env, Cx)),
            case (Bad =:= nil orelse Bad =:= []) of
                true -> true;
                false -> xae_t12s_fail(Cx, ("argument to send expected " ++ xae_t12s_disp(al_at(Ps, 1)) ++ ", got " ++ Bad))
            end;
        false -> true
    end.

%% Checks one call inside a definition body (top-level code is left to evaluation).
% -spec xae_t12s_chk_call(string(), any(), any(), any()) -> any().
xae_t12s_chk_call(Hn, Args, Env, Cx) ->
    case (al_null(xae_t12s_cx_fn(Cx)) orelse al_truthy(xae_t12s_dead_p(Env))) of
        true -> true;
        false ->
            Sig = xae_t12s_call_sig(Hn, Args, Env, Cx),
            case (not (Sig =:= nil orelse Sig =:= [])) of
                true -> xae_t12s_chk_args(Hn, al_at(Sig, 1), al_at(Sig, 4), al_at(Sig, 0), Args, Env, Cx, #{});
                false -> case ((Hn =:= "send") andalso
                    al_truthy(xae_t12s_bi_p(Hn, Env, Cx)) andalso
                    (xae_proper_list_len_loop(Args, 0) =:= 2)) of
                    true -> xae_t12s_chk_send(Args, Env, Cx);
                    false -> case ((Hn =:= "funcall") andalso
                        al_truthy(xae_t12s_bi_p(Hn, Env, Cx)) andalso
                        (is_list(Args) andalso Args =/= [])) of
                        true -> xae_t12e_chk_funcall("funcall", al_car(Args), al_cdr(Args), Env, Cx);
                        false -> case ((Hn =:= "apply") andalso
                            al_truthy(xae_t12s_bi_p(Hn, Env, Cx)) andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            al_pairp(al_cdr(Args))) of
                            true -> xae_t12e_chk_apply(al_car(Args), al_cdr(Args), Env, Cx);
                            false -> true
                        end
                    end
                end
            end
    end.

%% Checks a typed `let` / `let*` binder against its initializer: a closed singleton set, and the effect claims.
xae_t12s_chk_bnd(B, Ienv, Cx) ->
    case ((not al_null(xae_t12s_cx_fn(Cx))) andalso
        (not al_truthy(xae_t12s_dead_p(Ienv))) andalso
        (is_list(B) andalso B =/= []) andalso
        al_pairp(al_car(B)) andalso
        al_pairp(al_cdr(al_car(B))) andalso
        al_pairp(al_cdr(B))) of
        true ->
            D = xae_t12s_decl_sty(al_car(al_cdr(al_car(B))), xae_t12s_cx_smap(Cx), xae_t12s_cx_tps(Cx)),
            S = xae_t12s_sty(al_car(al_cdr(B)), Ienv, Cx),
            Bad = case (xae_t12s_tag(D) =:= syms) of
                true -> xae_t12s_sym_bad(al_at(D, 1), S);
                false -> nil
            end,
            Ebad = case (Bad =:= nil orelse Bad =:= []) of
                true -> xae_t12e_flow_bad(al_car(al_cdr(al_car(B))), xae_t12s_cx_tps(Cx), S, Cx, nil);
                false -> nil
            end,
            case (not (Bad =:= nil orelse Bad =:= [])) of
                true -> xae_t12s_fail(Cx, ("let binding expected " ++ xae_t12s_disp(D) ++ ", got " ++ Bad));
                false -> case (not (Ebad =:= nil orelse Ebad =:= [])) of
                    true -> xae_t12s_fail(Cx, ("let binding " ++ Ebad));
                    false -> true
                end
            end;
        false -> true
    end.

%% Checks every returned arm of a definition body against its declared return type, descending through `if`,
%% `cond`, `progn`, `let` and `let*` tails with the same narrowing the walker applies.
xae_t12s_chk_tail(E, Env, Cx, R) ->
    Hn = xae_t12s_hd(E),
    case ((Hn =:= nil orelse Hn =:= []) orelse maps:is_key(Hn, Env)) of
        true -> xae_t12s_chk_ret_one(E, Env, Cx, R);
        false -> case (Hn =:= "if") of
            true -> case (al_pairp(al_cdr(E)) andalso al_pairp(al_cdr(al_cdr(E)))) of
                true ->
                    xae_t12s_chk_tail(al_nth(2, E), xae_t12s_narrow(al_car(al_cdr(E)), true, Env, Cx), Cx, R),
                    case al_pairp(al_cdr(al_cdr(al_cdr(E)))) of
                        true -> xae_t12s_chk_tail(al_nth(3, E), xae_t12s_narrow(al_car(al_cdr(E)), nil, Env, Cx), Cx, R);
                        false -> true
                    end;
                false -> true
            end;
            false -> case (Hn =:= "progn") of
                true -> case al_pairp(al_cdr(E)) of
                    true -> xae_t12s_chk_tail(xae_t12s_last(al_cdr(E)), Env, Cx, R);
                    false -> true
                end;
                false -> case ((Hn =:= "let") orelse (Hn =:= "let*")) of
                    true -> case (al_pairp(al_cdr(E)) andalso al_pairp(al_cdr(al_cdr(E)))) of
                        true ->
                            xae_t12s_chk_tail(
                                xae_t12s_last(al_cdr(al_cdr(E))),
                                xae_t12s_let_env(Hn, al_car(al_cdr(E)), Env, Cx),
                                Cx,
                                R
                            );
                        false -> true
                    end;
                    false -> case (Hn =:= "cond") of
                        true -> xae_t12s_chk_cond_tails(al_cdr(E), Env, Cx, R);
                        false -> xae_t12s_chk_ret_one(E, Env, Cx, R)
                    end
                end
            end
        end
    end.

%% Checks the returned arm of each `cond` clause, narrowing later clauses by the negation of earlier tests.
xae_t12s_chk_cond_tails(Cls, Env, Cx, R) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> true;
        false ->
            Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_pairp(al_cdr(Cl))) of
                true ->
                    xae_t12s_chk_tail(xae_t12s_last(al_cdr(Cl)), xae_t12s_narrow(al_car(Cl), true, Env, Cx), Cx, R),
                    xae_t12s_chk_cond_tails(al_cdr(Cls), xae_t12s_narrow(al_car(Cl), nil, Env, Cx), Cx, R);
                false ->
                    xae_t12s_chk_cond_tails(
                        al_cdr(Cls),
                        case (is_list(Cl) andalso Cl =/= []) of
                            true -> xae_t12s_narrow(al_car(Cl), nil, Env, Cx);
                            false -> Env
                        end,
                        Cx,
                        R
                    )
            end
    end.

%% Checks one returned expression against the declared return record #(type annotation).
xae_t12s_chk_ret_one(E, Env, Cx, R) ->
    case al_truthy(xae_t12s_dead_p(Env)) of
        true -> true;
        false ->
            S = xae_t12s_sty(E, Env, Cx),
            Bad = case al_null(al_at(R, 0)) of
                true -> nil;
                false -> xae_t12s_ret_bad(al_at(R, 0), S)
            end,
            Ebad = case (Bad =:= nil orelse Bad =:= []) of
                true -> xae_t12e_flow_bad(al_at(R, 1), xae_t12s_cx_tps(Cx), S, Cx, nil);
                false -> nil
            end,
            case (not (Bad =:= nil orelse Bad =:= [])) of
                true -> xae_t12s_fail(Cx, ("return " ++ Bad));
                false -> case (not (Ebad =:= nil orelse Ebad =:= [])) of
                    true -> xae_t12s_fail(Cx, ("return " ++ Ebad));
                    false -> true
                end
            end
    end.

%% Parses a length-indexed vector type `(vec T L)` / `(!vec T L)` / `(f64-vec L)` into #(kind elem len), mirroring
%% the compiler's `xa-vecn-parse` (the length still unvalidated), or nil.
xae_t12s_vecn_parse(Typ) ->
    case (not ((is_list(Typ) andalso Typ =/= []) andalso
        al_truthy(xae_t12s_nm(al_car(Typ))) andalso
        al_truthy(xae_case_proper_p(Typ)))) of
        true -> nil;
        false ->
            Raw = xae_t12s_nm(al_car(Typ)),
            Kind = case ((al_len(Raw) > 1) andalso (al_at(Raw, 0) =:= 33)) of
                true -> al_sub(Raw, 1, al_len(Raw));
                false -> Raw
            end,
            Args = al_cdr(Typ),
            N = xae_proper_list_len_loop(Args, 0),
            case ((Kind =:= "vec") andalso (N =:= 2) andalso al_truthy(xae_t12s_len_arg_p(al_car(al_cdr(Args))))) of
                true -> al_vec([Kind, al_car(Args), al_car(al_cdr(Args))]);
                false -> case (al_truthy(xae_typed_vec_head_p(Kind)) andalso
                    (N =:= 1) andalso
                    al_truthy(xae_t12s_len_arg_p(al_car(Args)))) of
                    true -> al_vec([Kind, nil, al_car(Args)]);
                    false -> nil
                end
            end
    end.

%% True for an integer literal, a plausible length parameter name, or a compound length form.
% -spec xae_t12s_len_arg_p(any()) -> boolean().
xae_t12s_len_arg_p(X) ->
    case (is_list(X) andalso X =/= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_number(X) andalso (not is_float(X))) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xae_t12_len_sym_p(X)
            end
    end.

%% Pushes a list of type arguments onto the role-scan worklist, all in value-type position.
xae_t12s_roles_push_args(Xs, Rem) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Rem;
        false -> xae_t12s_roles_push_args(al_cdr(Xs), al_cons([al_car(Xs)], Rem))
    end.

%% Pushes the value type of each `(key T)` field of a record type (an `&open` row variable plays neither role).
xae_t12s_rec_roles_push(Items, Rem) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> Rem;
        false -> case (xae_t12s_nm(al_car(Items)) =:= "&open") of
            true -> Rem;
            false -> case (al_pairp(al_car(Items)) andalso
                al_truthy(xae_case_proper_p(al_car(Items))) andalso
                al_pairp(al_cdr(al_car(Items)))) of
                true -> xae_t12s_rec_roles_push(al_cdr(Items), al_cons([xae_t12s_last(al_car(Items))], Rem));
                false -> xae_t12s_rec_roles_push(al_cdr(Items), Rem)
            end
        end
    end.

%% Pushes the type arguments of one type expression, tagging a vector length slot, mirroring the compiler's
%% `xa-vecn-roles-push`: a `(fn ...)` parameter list is a list of types, not a constructor application.
xae_t12s_roles_push(Typ, Rem) ->
    Pr = xae_t12s_vecn_parse(Typ),
    Hn = xae_t12s_hd(Typ),
    case (not (Pr =:= nil orelse Pr =:= [])) of
        true -> L = al_at(Pr, 2),
        Rem1 = case (is_list(L) andalso L =/= []) of
            true -> xae_t21_roles_push_len(L, Rem);
            false -> al_cons(al_cons(L, true), Rem)
        end,
        case al_null(al_at(Pr, 1)) of
            true -> Rem1;
            false -> al_cons([al_at(Pr, 1)], Rem1)
        end;
        false -> case (not ((is_list(Typ) andalso Typ =/= []) andalso al_truthy(xae_case_proper_p(Typ)))) of
            true -> Rem;
            false -> case ((Hn =:= "record") orelse (Hn =:= "!record")) of
                true -> xae_t12s_rec_roles_push(al_cdr(Typ), Rem);
                false -> case ((Hn =:= "fn") andalso al_pairp(al_cdr(Typ))) of
                    true -> xae_t12s_roles_push_args(al_car(al_cdr(Typ)), xae_t12s_roles_push_args(al_cdr(al_cdr(Typ)), Rem));
                    false -> case is_atom(al_car(Typ)) of
                        true -> xae_t12s_roles_push_args(al_cdr(Typ), Rem);
                        false -> xae_t12s_roles_push_args(Typ, Rem)
                    end
                end
            end
        end
    end.

%% Worklist walk collecting the header parameters used as vector lengths (in discovery order) and as value
%% types; returns (values lens vals).
xae_t12s_roles_loop(Stk, Tpset, Lens, Vals) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> {values, lists:reverse(Lens), Vals};
        false ->
            It = al_car(Stk),
            Typ = al_car(It),
            Rem = al_cdr(Stk),
            case (al_truthy(al_cdr(It)) andalso is_atom(Typ)) of
                true -> case (al_truthy(xae_t12_len_sym_p(Typ)) andalso maps:is_key(string:lowercase(al_str(Typ)), Tpset)) of
                    true -> xae_t12s_roles_loop(Rem, Tpset, al_cons(string:lowercase(al_str(Typ)), Lens), Vals);
                    false -> xae_t12s_roles_loop(Rem, Tpset, Lens, Vals)
                end;
                false -> case is_atom(Typ) of
                    true -> S = xae_t12s_nm(Typ),
                    case ((not (S =:= nil orelse S =:= [])) andalso maps:is_key(S, Tpset)) of
                        true -> xae_t12s_roles_loop(Rem, Tpset, Lens, al_put(Vals, S, true));
                        false -> xae_t12s_roles_loop(Rem, Tpset, Lens, Vals)
                    end;
                    false -> case ((is_list(Typ) andalso Typ =/= []) andalso al_truthy(xae_case_proper_p(Typ))) of
                        true -> xae_t12s_roles_loop(xae_t12s_roles_push(Typ, Rem), Tpset, Lens, Vals);
                        false -> xae_t12s_roles_loop(Rem, Tpset, Lens, Vals)
                    end
                end
            end
    end.

%% Signature type annotations in role-scan form: every typed parameter, then every `-> T` in the definition tail.
xae_t12s_sig_types(Ps, Rest, Acc) ->
    case (is_list(Ps) andalso Ps =/= []) of
        true -> xae_t12s_sig_types(
            al_cdr(Ps),
            Rest,
            case (al_pairp(al_car(Ps)) andalso
                al_truthy(xae_case_proper_p(al_car(Ps))) andalso
                al_pairp(al_cdr(al_car(Ps)))) of
                true -> al_cons([al_car(al_cdr(al_car(Ps)))], Acc);
                false -> Acc
            end
        );
        false -> case (not (is_list(Rest) andalso Rest =/= [])) of
            true -> Acc;
            false -> case ((xae_t12s_nm(al_car(Rest)) =:= "->") andalso al_pairp(al_cdr(Rest))) of
                true -> xae_t12s_sig_types(nil, al_cdr(al_cdr(Rest)), al_cons([al_car(al_cdr(Rest))], Acc));
                false -> xae_t12s_sig_types(nil, al_cdr(Rest), Acc)
            end
        end
    end.

%% Rejects a generic header that uses one parameter as BOTH a vector length and a value type, mirroring the
%% compiler's `xa-vecn-chk-sig-roles`: no instantiation could satisfy both roles.
% -spec xae_t12s_chk_roles(string(), any(), any(), any()) -> any().
xae_t12s_chk_roles(Fname, Tpset, Ps, Rest) ->
    case (al_len(Tpset) =:= 0) of
        true -> true;
        false ->
            {values, Lens, Vals} = xae_t12s_roles_loop(xae_t12s_sig_types(Ps, Rest, nil), Tpset, nil, #{}),
            Bad = xae_t12_hy_first_hit(Lens, Vals),
            case (Bad =:= nil orelse Bad =:= []) of
                true -> true;
                false -> xae_raise(("Type error in " ++ Fname ++ ": parameter " ++ Bad ++ " is used both as a vector length and as a value type; use two separate parameters"))
            end
    end.

%% Walks a list of expressions.
xae_t12s_walk_list(Xs, Env, Cx) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> true;
        false ->
            xae_t12s_walk(al_car(Xs), Env, Cx),
            xae_t12s_walk_list(al_cdr(Xs), Env, Cx)
    end.

%% Body of a definition or `lambda` tail without its leading `-> RetType` annotation.
xae_t12s_body(Rest) ->
    case ((is_list(Rest) andalso Rest =/= []) andalso
        (xae_t12s_nm(al_car(Rest)) =:= "->") andalso
        al_pairp(al_cdr(Rest))) of
        true -> al_cdr(al_cdr(Rest));
        false -> Rest
    end.

%% Audits one definition: the header role check, every body form under the typed-parameter scope, and the
%% returned arms against the declared return type. A name defined more than once is audited under a dead scope,
%% since only one of its bodies is the program's (the compiler checks the definition that survives).
xae_t12s_walk_def(Args, Env, Cx) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args)))) of
        true -> true;
        false ->
            Hinfo = xae_parse_fn_hdr(al_car(Args)),
            Fname = al_str(al_at(Hinfo, 0)),
            Tpset = al_at(Hinfo, 2),
            _Rc = case (al_pairp(al_car(Args)) andalso al_pairp(al_cdr(al_cdr(Args)))) of
                true -> xae_t12s_chk_roles(Fname, Tpset, al_car(al_cdr(Args)), al_cdr(al_cdr(Args)));
                false -> true
            end,
            _Dc = xae_t12c_chk_def(
                Fname,
                al_car(al_cdr(Args)),
                al_cdr(al_cdr(Args)),
                al_at(Hinfo, 4),
                case (not al_null(xae_t12s_ret_texpr(al_cdr(al_cdr(Args))))) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xae_caps_typed_params_p(al_car(al_cdr(Args)))
                end,
                Cx
            ),
            Cx2 = al_vec([
                Fname,
                Tpset,
                xae_t12s_cx_sigs(Cx),
                xae_t12s_cx_smap(Cx),
                xae_t12s_cx_counts(Cx),
                xae_t12s_cx_effmap(Cx)
            ]),
            Env1 = xae_t12s_bind_def_params(al_car(al_cdr(Args)), Env, Cx2),
            Env2 = case (al_map_get_or(xae_t12s_cx_counts(Cx), string:lowercase(Fname), 0) > 1) of
                true -> xae_t12s_dead(Env1);
                false -> Env1
            end,
            Rt = xae_t12s_ret_texpr(al_cdr(al_cdr(Args))),
            Body = xae_t12s_body(al_cdr(al_cdr(Args))),
            xae_t12s_walk_list(Body, Env2, Cx2),
            case ((not (Rt =:= nil orelse Rt =:= [])) andalso
                (is_list(Body) andalso Body =/= []) andalso
                (not al_truthy(xae_t12s_ret_contract_p(Rt)))) of
                true ->
                    xae_t12s_chk_tail(
                        xae_t12s_last(Body),
                        Env2,
                        Cx2,
                        al_vec([xae_t12s_ret_sty(Rt, xae_t12s_cx_smap(Cx2), Tpset), Rt])
                    );
                false -> true
            end
    end.

%% Audits a `lambda` body under its binders (the enclosing definition's type parameters stay in scope).
xae_t12s_walk_lambda(Args, Env, Cx) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> true;
        false -> xae_t12s_walk_list(xae_t12s_body(al_cdr(Args)), xae_t12s_bind_params(al_car(Args), Env, Cx), Cx)
    end.

%% Walks each binding's initializer, checking typed singleton binders, in parallel or sequential scope.
% -spec xae_t12s_walk_bnds(any(), boolean(), any(), any(), any()) -> any().
xae_t12s_walk_bnds(Bnds, Seq, Env0, Env, Cx) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> true;
        false ->
            B = al_car(Bnds),
            Ienv = case al_truthy(Seq) of
                true -> Env;
                false -> Env0
            end,
            case (is_list(B) andalso B =/= []) of
                true -> xae_t12s_walk_list(al_cdr(B), Ienv, Cx);
                false -> true
            end,
            xae_t12s_chk_bnd(B, Ienv, Cx),
            xae_t12s_walk_bnds(
                al_cdr(Bnds),
                Seq,
                Env0,
                case al_truthy(Seq) of
                    true -> xae_t12s_let_env_loop(true, [B], Env0, Env, Cx);
                    false -> Env
                end,
                Cx
            )
    end.

%% Audits `let` / `let*`: initializers, then the body under the binders' declared or inferred types.
% -spec xae_t12s_walk_let(string(), any(), any(), any()) -> any().
xae_t12s_walk_let(Hn, Args, Env, Cx) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> true;
        false ->
            xae_t12s_walk_bnds(al_car(Args), (Hn =:= "let*"), Env, Env, Cx),
            xae_t12s_walk_list(al_cdr(Args), xae_t12s_let_env(Hn, al_car(Args), Env, Cx), Cx)
    end.

%% Audits `par-let`: initializers in the outer scope, the body with only the binders' declared types.
xae_t12s_walk_par_let(Args, Env, Cx) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> true;
        false ->
            xae_t12s_walk_bnds(al_car(Args), nil, Env, Env, Cx),
            xae_t12s_walk_list(al_cdr(Args), xae_t12s_par_env(al_car(Args), Env, Cx), Cx)
    end.

%% Scope after a `par-let` binding list: annotated binders keep their declared type, the rest are unknown.
xae_t12s_par_env(Bnds, Env, Cx) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> Env;
        false ->
            xae_t12s_par_env(
                al_cdr(Bnds),
                case al_pairp(al_car(Bnds)) of
                    true -> xae_t12s_bind_param(al_car(al_car(Bnds)), Env, Cx);
                    false -> Env
                end,
                Cx
            )
    end.

%% Audits `bind` / `mv-let`: the producer in the outer scope, the body under the binders.
xae_t12s_walk_bind(Args, Env, Cx) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args)))) of
        true -> true;
        false ->
            xae_t12s_walk(al_car(al_cdr(Args)), Env, Cx),
            xae_t12s_walk_list(al_cdr(al_cdr(Args)), xae_t12s_bind_params(al_car(Args), Env, Cx), Cx)
    end.

%% True when `e` is an unshadowed, non-inert `and` (for `pol = t`) or `or` (for `pol = nil`) short-circuit form.
% local
% -spec xae_t12s_sc_match_p(any(), boolean(), any(), any()) -> boolean().
xae_t12s_sc_match_p(E, Pol, Env, Cx) ->
    Hn = xae_t12s_hd(E),
    ((not (Hn =:= nil orelse Hn =:= [])) andalso
        (Hn =:= case al_truthy(Pol) of
            true -> "and";
            false -> "or"
        end) andalso
        (not al_truthy(xae_t12s_inert_test_p(Hn, Env, Cx)))).

%% Audits `e` and returns its `pol`-narrowed scope in one O(N) pass without re-traversing nested `and`/`or`.
% local
% -spec xae_t12s_walk_narrow(any(), boolean(), any(), any()) -> any().
xae_t12s_walk_narrow(E, Pol, Env, Cx) ->
    case al_truthy(xae_t12s_sc_match_p(E, Pol, Env, Cx)) of
        true -> xae_t12s_walk_sc_env(al_cdr(E), Pol, Env, Cx, true);
        false ->
            xae_t12s_walk(E, Env, Cx),
            xae_t12s_narrow(E, Pol, Env, Cx)
    end.

%% Walks short-circuit `and`/`or` operands once, computing the final narrowed scope only when `need-env` is true.
% local
% -spec xae_t12s_walk_sc_env(any(), boolean(), any(), any(), boolean()) -> any().
xae_t12s_walk_sc_env(Args, Pol, Env, Cx, NeedEnv) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> Env;
        false -> case (not al_pairp(al_cdr(Args))) of
            true -> case al_truthy(NeedEnv) of
                true -> xae_t12s_walk_narrow(al_car(Args), Pol, Env, Cx);
                false ->
                    xae_t12s_walk(al_car(Args), Env, Cx),
                    Env
            end;
            false -> xae_t12s_walk_sc_env(
                al_cdr(Args),
                Pol,
                xae_t12s_walk_narrow(al_car(Args), Pol, Env, Cx),
                Cx,
                NeedEnv
            )
        end
    end.

%% Audits `if` with narrowing on both branches without re-traversing nested `and`/`or` tests.
xae_t12s_walk_if(Args, Env, Cx) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> true;
        false ->
            C = al_car(Args),
            HasT = al_pairp(al_cdr(Args)),
            HasF = al_pairp(al_cdr(al_cdr(Args))),
            MT = case al_truthy(HasT) of true -> xae_t12s_sc_match_p(C, true, Env, Cx); false -> nil end,
            MF = case (not al_truthy(MT)) of
                true ->
                    case al_truthy(HasF) of true -> xae_t12s_sc_match_p(C, nil, Env, Cx); false -> nil end;
                false -> nil
            end,
            case al_truthy(MT) of
                true -> Et = xae_t12s_walk_narrow(C, true, Env, Cx),
                xae_t12s_walk(al_car(al_cdr(Args)), Et, Cx),
                case al_truthy(HasF) of
                    true -> xae_t12s_walk_list(al_cdr(al_cdr(Args)), xae_t12s_narrow(C, nil, Env, Cx), Cx);
                    false -> true
                end;
                false -> case al_truthy(MF) of
                    true -> Ef = xae_t12s_walk_narrow(C, nil, Env, Cx),
                    case al_truthy(HasT) of
                        true -> xae_t12s_walk(al_car(al_cdr(Args)), xae_t12s_narrow(C, true, Env, Cx), Cx);
                        false -> true
                    end,
                    xae_t12s_walk_list(al_cdr(al_cdr(Args)), Ef, Cx);
                    false -> xae_t12s_walk(C, Env, Cx),
                    case al_truthy(HasT) of
                        true -> xae_t12s_walk(al_car(al_cdr(Args)), xae_t12s_narrow(C, true, Env, Cx), Cx);
                        false -> true
                    end,
                    case al_truthy(HasF) of
                        true -> xae_t12s_walk_list(al_cdr(al_cdr(Args)), xae_t12s_narrow(C, nil, Env, Cx), Cx);
                        false -> true
                    end
                end
            end
    end.

%% Audits `cond` clauses, narrowing each body by its test and later clauses by earlier tests' negation in O(N).
xae_t12s_walk_cond(Cls, Env, Cx) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> true;
        false ->
            Cl = al_car(Cls),
            More = al_pairp(al_cdr(Cls)),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xae_t12s_walk_cond(al_cdr(Cls), Env, Cx);
                false ->
                    Test = al_car(Cl),
                    HasB = al_pairp(al_cdr(Cl)),
                    MT = case al_truthy(HasB) of true -> xae_t12s_sc_match_p(Test, true, Env, Cx); false -> nil end,
                    MF = case (not al_truthy(MT)) of
                        true ->
                            case al_truthy(More) of true -> xae_t12s_sc_match_p(Test, nil, Env, Cx); false -> nil end;
                        false -> nil
                    end,
                    case al_truthy(MT) of
                        true -> Et = xae_t12s_walk_narrow(Test, true, Env, Cx),
                        xae_t12s_walk_list(al_cdr(Cl), Et, Cx),
                        case al_truthy(More) of
                            true -> xae_t12s_walk_cond(al_cdr(Cls), xae_t12s_narrow(Test, nil, Env, Cx), Cx);
                            false -> true
                        end;
                        false -> case al_truthy(MF) of
                            true -> Ef = xae_t12s_walk_narrow(Test, nil, Env, Cx),
                            case al_truthy(HasB) of
                                true -> xae_t12s_walk_list(al_cdr(Cl), xae_t12s_narrow(Test, true, Env, Cx), Cx);
                                false -> true
                            end,
                            xae_t12s_walk_cond(al_cdr(Cls), Ef, Cx);
                            false -> xae_t12s_walk(Test, Env, Cx),
                            case al_truthy(HasB) of
                                true -> xae_t12s_walk_list(al_cdr(Cl), xae_t12s_narrow(Test, true, Env, Cx), Cx);
                                false -> true
                            end,
                            case al_truthy(More) of
                                true -> xae_t12s_walk_cond(al_cdr(Cls), xae_t12s_narrow(Test, nil, Env, Cx), Cx);
                                false -> true
                            end
                        end
                    end
            end
    end.

%% Audits short-circuit `and` / `or` operands, narrowing each by the operands before it.
% -spec xae_t12s_walk_sc(any(), boolean(), any(), any()) -> any().
xae_t12s_walk_sc(Args, Pol, Env, Cx) ->
    xae_t12s_walk_sc_env(Args, Pol, Env, Cx, nil),
    true.

%% Audits `case`: arm bodies forget the scrutinee's names (the compiler may narrow them per arm).
xae_t12s_walk_case(Args, Env, Cx) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> true;
        false ->
            xae_t12s_walk(al_car(Args), Env, Cx),
            xae_t12s_walk_arms(al_cdr(Args), xae_t12s_drop_mentioned([al_car(Args)], Env), Cx, nil)
    end.

%% Walks the bodies of `case` / `match` clauses; with `pats`, each clause's pattern symbols are bound unknown.
% -spec xae_t12s_walk_arms(any(), any(), any(), boolean()) -> any().
xae_t12s_walk_arms(Cls, Env, Cx, Pats) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> true;
        false ->
            case al_pairp(al_car(Cls)) of
                true ->
                    xae_t12s_walk_list(
                        al_cdr(al_car(Cls)),
                        case al_truthy(Pats) of
                            true -> xae_t12s_bind_all_syms([al_car(al_car(Cls))], Env);
                            false -> Env
                        end,
                        Cx
                    );
                false -> true
            end,
            xae_t12s_walk_arms(al_cdr(Cls), Env, Cx, Pats)
    end.

%% Audits `match` / `recv-match`: the scrutinee, then each arm under its pattern binders. Patterns, ADT tags and
%% `:when` guards narrow (and may prove an arm dead, or narrow a later arm by a failed guard) in ways this audit
%% does not model, so the arms are walked under a scope marked dead: nested definitions keep their role check.
% -spec xae_t12s_walk_match(string(), any(), any(), any()) -> any().
xae_t12s_walk_match(Hn, Args, Env, Cx) ->
    case (Hn =:= "recv-match") of
        true -> xae_t12s_walk_arms(Args, xae_t12s_dead(Env), Cx, true);
        false -> case (not (is_list(Args) andalso Args =/= [])) of
            true -> true;
            false -> xae_t12s_walk(al_car(Args), Env, Cx),
            xae_t12s_walk_arms(al_cdr(Args), xae_t12s_dead(Env), Cx, true)
        end
    end.

%% Forms whose operands are data, declarations or constructs this audit does not model; they are not walked.
% -spec xae_t12s_opaque_p(string()) -> boolean().
xae_t12s_opaque_p(Hn) ->
    ((Hn =:= "quote") orelse
        (Hn =:= "quasiquote") orelse
        (Hn =:= "__xa_vec_lit") orelse
        (Hn =:= "->>") orelse
        (Hn =:= "struct") orelse
        (Hn =:= "defstruct") orelse
        (Hn =:= "data") orelse
        (Hn =:= "type") orelse
        (Hn =:= "trait") orelse
        (Hn =:= "impl") orelse
        (Hn =:= "export") orelse
        (Hn =:= "import") orelse
        (Hn =:= "defmacro") orelse
        (Hn =:= "extern-c") orelse
        (Hn =:= "export-c")).

%% Dispatches one compound form with a symbol head.
% -spec xae_t12s_walk_form(string(), any(), any(), any()) -> any().
xae_t12s_walk_form(Hn, Args, Env, Cx) ->
    case (Hn =:= "impl") of
        true -> xae_t12c_chk_impl(Args, Cx);
        false -> case al_truthy(xae_t12s_opaque_p(Hn)) of
            true -> true;
            false -> case al_truthy(xae_t12s_def_head_p(Hn)) of
                true -> xae_t12s_walk_def(Args, Env, Cx);
                false -> case (Hn =:= "lambda") of
                    true -> xae_t12s_walk_lambda(Args, Env, Cx);
                    false -> case ((Hn =:= "let") orelse (Hn =:= "let*")) of
                        true -> xae_t12s_walk_let(Hn, Args, Env, Cx);
                        false -> case (Hn =:= "par-let") of
                            true -> xae_t12s_walk_par_let(Args, Env, Cx);
                            false -> case ((Hn =:= "bind") orelse (Hn =:= "mv-let")) of
                                true -> xae_t12s_walk_bind(Args, Env, Cx);
                                false -> case (Hn =:= "if") of
                                    true -> xae_t12s_walk_if(Args, Env, Cx);
                                    false -> case (Hn =:= "cond") of
                                        true -> xae_t12s_walk_cond(Args, Env, Cx);
                                        false -> case ((Hn =:= "and") andalso (not maps:is_key("and", Env))) of
                                            true -> xae_t12s_walk_sc(Args, true, Env, Cx);
                                            false -> case ((Hn =:= "or") andalso (not maps:is_key("or", Env))) of
                                                true -> xae_t12s_walk_sc(Args, nil, Env, Cx);
                                                false -> case (Hn =:= "case") of
                                                    true -> xae_t12s_walk_case(Args, Env, Cx);
                                                    false -> case ((Hn =:= "match") orelse (Hn =:= "recv-match")) of
                                                        true -> xae_t12s_walk_match(Hn, Args, Env, Cx);
                                                        false -> xae_t12s_walk_list(Args, Env, Cx),
                                                        xae_t12s_chk_call(Hn, Args, Env, Cx)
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

%% Walks one expression for the static singleton and length checks.
xae_t12s_walk(E, Env, Cx) ->
    case (not (is_list(E) andalso E =/= [])) of
        true -> true;
        false -> case al_null(xae_t12s_hd(E)) of
            true -> xae_t12s_walk_list(E, Env, Cx);
            false -> xae_t12s_walk_form(xae_t12s_hd(E), al_cdr(E), Env, Cx)
        end
    end.

%% Runs the static singleton-symbol and length-variable checks over a whole expanded program.
xae_t12s_program(Forms, Smap0) ->
    Counts = xae_t12s_count_defs([Forms], #{}),
    Structs = xae_t12e_collect_structs(Forms, #{}),
    Smap = al_put(Smap0, xae_t12e_skey(), Structs),
    Sigs0 = xae_t12s_collect(Forms, Smap, Counts, #{}),
    Sigs = xae_t12e_ctor_sigs(maps:keys(Structs), Smap, Counts, Sigs0),
    Cx0 = al_vec([nil, #{}, Sigs, Smap, Counts, #{}]),
    Effmap = xae_t12e_effmap(xae_t12e_top_defs(Forms, nil), Cx0, #{}, 16),
    xae_t12s_walk_list(Forms, #{}, al_vec([nil, #{}, Sigs, Smap, Counts, Effmap])).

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

