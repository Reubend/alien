% [Alien pure view (erlang) | 74 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_sym_lit_p/1, xa_sym_lit_name/1, xa_sym_mk/1, xa_sym_disp/1, xa_sym_widen_ok_p/2, xa_sym_target_accepts_sym_p/1, xa_sym_union_widen_ok_p/2, xa_sym_widen_elem/1, xa_sym_wd_lim/0, xa_sym_wd_ctor_p/1, xa_sym_wd_cont_node_p/1, xa_sym_wd_opt_node_p/1, xa_sym_wd_values_node_p/1, xa_sym_wd_has_p/2, xa_sym_wd_ev/3, xa_sym_wd_cont/3, xa_sym_widen_deep/1, xa_sym_mono_compat_p/2, xa_sym_kind/1, xa_sym_str_member_p/2, xa_sym_all_lit_p/1, xa_sym_name_member_p/2, xa_sym_drop_name/3, xa_sym_members_gen/1, xa_sym_members_mono/1, xa_sym_or_inf_p/1, xa_sym_join_lim/0, xa_sym_union_add/2, xa_sym_union2/2, xa_sym_symish_p/1, xa_sym_join_gen/2, xa_sym_join_or/3, xa_sym_type_quote_p/1, xa_sym_type_quote_name/1, xa_sym_type_quote_norm/1, xa_sym_union_lit_names/2, xa_sym_first_dup/2, xa_sym_chk_union_dups/1, xa_sym_guard_ast/2, xa_sym_guard_for/2, xa_sym_quote_expr_name/1, xa_sym_narrow_wide/3, xa_sym_narrow_in/3, xa_sym_narrow_eq/3, xa_sym_eq_test_pair/2, xa_sym_mono_eq_fact/6, xa_sym_mono_refine/2, xa_sym_narrow_eq_env/5, xa_sym_desc_disp/1, xa_sym_disp_join/2, xa_sym_case_keys/1, xa_sym_key_disp/1, xa_sym_case_def_p/1, xa_sym_quoted_key_err/1, xa_sym_case_keys_scan/3, xa_sym_case_keys_safe/3, xa_sym_case_keys_open/3, xa_sym_case_scan/5, xa_sym_case_any_def_p/1, xa_sym_case_missing/2, xa_sym_case_scrut_ok_p/1, xa_sym_case_verify/3, xa_sym_case_exh_p/2, xa_sym_case_chk_gen/4, xa_sym_case_exh_gen/4, xa_sym_case_chk_eval/5, xa_sym_case_exh_mono/4, xa_typ_vecn_compat_p/2, xa_typ_nil_ok_some_p/1, xa_typ_compat_into_some_p/2, xa_typ_compat_some_p/2, xa_gtyp_num_widen_ok_p/2, xa_gtyp_num_base_p/1, xa_gtyp_num_join_base/2]).

%% Tests whether a normalized type code is the canonical singleton symbol descriptor `"sym:<name>"`, the one
%% representation both the mono pass and the generic unifier carry for a quoted symbol literal type.
xa_sym_lit_p(Tp) ->
    (is_list(Tp) andalso (al_len(Tp) > 4) andalso (al_sub(Tp, 0, 4) =:= "sym:")).

%% Exact symbol name a singleton descriptor carries (the `(symbol->string s)` bytes of the literal).
xa_sym_lit_name(Tp) ->
    al_sub(Tp, 4, al_len(Tp)).

%% Builds the canonical singleton descriptor for the symbol named `nm`.
xa_sym_mk(Nm) ->
    ("sym:" ++ Nm).

%% Surface spelling of a singleton symbol type for diagnostics (`"sym:get"` reads back as `'get`).
xa_sym_disp(Tp) ->
    ("'" ++ xa_sym_lit_name(Tp)).

%% One-way widening of the feature: every singleton symbol type flows into plain `sym` (so no existing `sym`
%% code breaks), and `sym` never flows back into a singleton without a flow-sensitive narrowing.
xa_sym_widen_ok_p(T1, T2) ->
    case al_truthy(xa_sym_lit_p(T1)) of true -> (T2 =:= "sym"); false -> nil end.

%% Tests whether a generic-pass target type accepts every plain `sym`: `sym` itself, a nullable `(? T)` whose
%% inner type does, or a closed union listing `sym` (`(or sym str)`), so a singleton union widens into each.
xa_sym_target_accepts_sym_p(Db) ->
    case (Db =:= "sym") of
        true -> true;
        false -> case ((is_list(Db) andalso Db =/= []) andalso (al_car(Db) =:= "?") andalso al_pairp(al_cdr(Db))) of
            true -> xa_sym_target_accepts_sym_p(al_nth(1, Db));
            false -> case ((is_list(Db) andalso Db =/= []) andalso
                (al_car(Db) =:= "or") andalso
                al_pairp(al_cdr(Db)) andalso
                al_pairp(al_nth(1, Db))) of
                true -> xa_sym_str_member_p("sym", al_nth(1, Db));
                false -> nil
            end
        end
    end.

%% One-way widening of a closed singleton symbol union (`(or 'ok 'err)`) to a `sym`-accepting target (`sym`,
%% `(? sym)`, `(or sym str)`) inside immutable and covariant containers (`pair`, `tuple`, `list`, `vec`, `pvec`,
%% `future`, `map`); a nullable `(? (or 'ok 'err))` widens only into a nullable target, so it never reaches a
%% non-nullable `sym`. Strict invariant positions (`pid`, user invariant/contravariant generics) use
%% `xa-gtyp-inv-eq-loop` and never widen through this helper.
xa_sym_union_widen_ok_p(Da, Db) ->
    case ((is_list(Da) andalso Da =/= []) andalso (al_car(Da) =:= "?") andalso al_pairp(al_cdr(Da))) of
        true -> case ((is_list(Db) andalso Db =/= []) andalso (al_car(Db) =:= "?") andalso al_pairp(al_cdr(Db))) of
            true -> xa_sym_union_widen_ok_p(al_nth(1, Da), al_nth(1, Db));
            false -> nil
        end;
        false -> case al_null(xa_sym_members_gen(Da)) of
            true -> nil;
            false -> xa_sym_target_accepts_sym_p(Db)
        end
    end.

%% Container element, key and value types, and every type a fresh unification variable absorbs, infer the
%% widened `sym`: a literal's exact symbol type survives only where an annotation asks for it, so
%% `(list 'a 'b)` stays a `(list sym)` and `(map 'a 1 'b 2)` a `(map sym i64)` exactly as before Wave-T12.
xa_sym_widen_elem(Tp) ->
    case al_truthy(xa_sym_lit_p(Tp)) of
        true -> "sym";
        false -> Tp
    end.

%% Node budget of the deep widening walk, bounding the work one container element type can cost; a term past
%% the budget is handed back unchanged from that node down, which only ever keeps the shallow widening.
xa_sym_wd_lim() ->
    512.

%% Container constructors whose ARGUMENT positions a literal's inferred element type may widen through: the
%% builtin covariant product and collection shapes only. `fn`, `pid`, `or`, a rigid `("tp" ...)` parameter, a
%% `("uv" ...)` variable, a length-indexed `("vn" ...)` term and every user nominal stay opaque, because
%% widening a contravariant or invariant position would let a value reach a callee that never agreed to take
%% it (a `(fn ('get) i64)` element of a list must not become a `(fn (sym) i64)`).
xa_sym_wd_ctor_p(C) ->
    xa_str_in(C, "pair", "tuple", "list", "vec", "pvec", "map", "future").

%% Tests whether a type term is a parameterized builtin container node (`("g"|"m" ctor (args ...) ...)`) the
%% widening may descend into. Only the argument list is rewritten; the tag, the constructor name and any
%% trailing per-slot literal metadata are copied verbatim, so no name slot can be mistaken for a type.
xa_sym_wd_cont_node_p(Tp) ->
    case (is_list(Tp) andalso Tp =/= []) of
        true ->
            case ((al_car(Tp) =:= "g") orelse (al_car(Tp) =:= "m")) of
                true ->
                    case al_pairp(al_cdr(Tp)) of
                        true ->
                            case al_pairp(al_cdr(al_cdr(Tp))) of
                                true ->
                                    case al_truthy(xa_proper_list_p(Tp)) of
                                        true ->
                                            case is_list(al_nth(1, Tp)) of
                                                true ->
                                                    case al_truthy(xa_sym_wd_ctor_p(al_nth(1, Tp))) of
                                                        true ->
                                                            al_pairp(al_nth(2, Tp));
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

%% Tests whether a type term is a nullable `("?" T ...)` node, whose inner type is a covariant position.
xa_sym_wd_opt_node_p(Tp) ->
    case (is_list(Tp) andalso Tp =/= []) of
        true ->
            case (al_car(Tp) =:= "?") of
                true ->
                    case al_pairp(al_cdr(Tp)) of true -> xa_proper_list_p(Tp); false -> nil end;
                false -> nil
            end;
        false -> nil
    end.

%% Tests whether a type term is a multi-value `("values" (T ...) ...)` node, whose slots are covariant.
xa_sym_wd_values_node_p(Tp) ->
    case (is_list(Tp) andalso Tp =/= []) of
        true ->
            case (al_car(Tp) =:= "values") of
                true ->
                    case al_pairp(al_cdr(Tp)) of
                        true ->
                            case al_truthy(xa_proper_list_p(Tp)) of true -> al_pairp(al_nth(1, Tp)); false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Explicit-stack pre-scan over exactly the nodes the rewriter descends into, so a term that would not change
%% is returned as is instead of being rebuilt.
xa_sym_wd_has_p(Stk, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (N > xa_sym_wd_lim()) of
            true -> nil;
            false -> T0 = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_truthy(xa_sym_lit_p(T0)) of
                true -> true;
                false -> case al_truthy(xa_sym_wd_cont_node_p(T0)) of
                    true -> xa_sym_wd_has_p(xa_rev_prepend(al_nth(2, T0), Rem), (N + 1));
                    false -> case al_truthy(xa_sym_wd_opt_node_p(T0)) of
                        true -> xa_sym_wd_has_p(al_cons(al_nth(1, T0), Rem), (N + 1));
                        false -> case al_truthy(xa_sym_wd_values_node_p(T0)) of
                            true -> xa_sym_wd_has_p(xa_rev_prepend(al_nth(1, T0), Rem), (N + 1));
                            false -> xa_sym_wd_has_p(Rem, (N + 1))
                        end
                    end
                end
            end
        end
    end.

%% Grammar-aware explicit-stack rewriter replacing every singleton symbol descriptor in a covariant container
%% argument with plain `sym`. Frame kind 0 rebuilds a container's argument list, 1 a `("?" ...)` node and 2 a
%% `("values" ...)` node; every other term, including a closed symbol union, is handed back untouched.
xa_sym_wd_ev(Tp, Kstk, N) ->
    case (N > xa_sym_wd_lim()) of
        true -> xa_sym_wd_cont(Tp, Kstk, N);
        false -> case al_truthy(xa_sym_lit_p(Tp)) of
            true -> xa_sym_wd_cont("sym", Kstk, (N + 1));
            false -> case al_truthy(xa_sym_wd_cont_node_p(Tp)) of
                true -> As = al_nth(2, Tp),
                xa_sym_wd_ev(
                    al_car(As),
                    al_cons([0, al_car(Tp), al_nth(1, Tp), nil, al_cdr(As), al_cdr(al_cdr(al_cdr(Tp)))], Kstk),
                    (N + 1)
                );
                false -> case al_truthy(xa_sym_wd_opt_node_p(Tp)) of
                    true -> xa_sym_wd_ev(al_nth(1, Tp), al_cons([1, al_cdr(al_cdr(Tp))], Kstk), (N + 1));
                    false -> case al_truthy(xa_sym_wd_values_node_p(Tp)) of
                        true -> Ts = al_nth(1, Tp),
                        xa_sym_wd_ev(al_car(Ts), al_cons([2, nil, al_cdr(Ts), al_cdr(al_cdr(Tp))], Kstk), (N + 1));
                        false -> xa_sym_wd_cont(Tp, Kstk, (N + 1))
                    end
                end
            end
        end
    end.

%% Continuation step of the deep widening rewriter, filling one slot of the node on top of the frame stack and
%% rebuilding that node once its last slot is done.
xa_sym_wd_cont(Val, Kstk, N) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 0) of
                true -> Ndone = al_cons(Val, al_nth(3, Fr)),
                Todo = al_nth(4, Fr),
                case (is_list(Todo) andalso Todo =/= []) of
                    true ->
                        xa_sym_wd_ev(
                            al_car(Todo),
                            al_cons([0, al_nth(1, Fr), al_nth(2, Fr), Ndone, al_cdr(Todo), al_nth(5, Fr)], Rem),
                            N
                        );
                    false ->
                        xa_sym_wd_cont(
                            [al_nth(1, Fr) | [al_nth(2, Fr) | al_cons(lists:reverse(Ndone), al_nth(5, Fr))]],
                            Rem,
                            N
                        )
                end;
                false -> case (Kind =:= 1) of
                    true -> xa_sym_wd_cont(["?" | al_cons(Val, al_nth(1, Fr))], Rem, N);
                    false -> Ndone_1 = al_cons(Val, al_nth(1, Fr)),
                    Todo_1 = al_nth(2, Fr),
                    case (is_list(Todo_1) andalso Todo_1 =/= []) of
                        true -> xa_sym_wd_ev(al_car(Todo_1), al_cons([2, Ndone_1, al_cdr(Todo_1), al_nth(3, Fr)], Rem), N);
                        false -> xa_sym_wd_cont(["values" | al_cons(lists:reverse(Ndone_1), al_nth(3, Fr))], Rem, N)
                    end
                end
            end
    end.

%% Deep form of `xa-sym-widen-elem` for container element, key and value types: a literal pair, tuple or
%% nested covariant container of quoted symbols infers the same widened `sym` slots it did before Wave-T12, so
%% `(list (cons 'x 'fix) (cons 'y 'total))` stays one `(list (pair sym sym))` instead of splitting into a
%% heterogeneous list. A closed symbol union is an annotation's type, never a literal's, so it is left exact,
%% and so is every contravariant, invariant or opaque position (`xa-sym-wd-ctor-p`).
xa_sym_widen_deep(Tp) ->
    case al_truthy(xa_sym_lit_p(Tp)) of
        true -> "sym";
        false -> case al_null((is_list(Tp) andalso Tp =/= [])) of
            true -> Tp;
            false -> case al_null(xa_sym_wd_has_p([Tp], 0)) of
                true -> Tp;
                false -> xa_sym_wd_ev(Tp, nil, 0)
            end
        end
    end.

%% Coarse mono-pass symbol compatibility: plain `sym` and a singleton interoperate in BOTH directions, because
%% the legacy pass has no flow-sensitive narrowing; `xa-gtyp-check-mod-lim` applies the one-way rule precisely.
xa_sym_mono_compat_p(T1, T2) ->
    case case al_truthy(xa_sym_lit_p(T1)) of true -> (T2 =:= "sym"); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (T1 =:= "sym") of true -> xa_sym_lit_p(T2); false -> nil end
    end.

%% Runtime kind a singleton descriptor behaves as, so predicate narrowing and union partitioning keep
%% treating `'get` as a `sym` (`nil` for every other type code).
xa_sym_kind(M) ->
    case al_truthy(xa_sym_lit_p(M)) of
        true -> "sym";
        false -> nil
    end.

%% Tests whether a string already occurs in a plain list of strings.
xa_sym_str_member_p(S, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= S) of
            true -> true;
            false -> xa_sym_str_member_p(S, al_cdr(Xs))
        end
    end.

%% Tests whether every member of a union member list is a singleton symbol type, which is what makes the
%% union closed enough for exhaustive `case` checking.
xa_sym_all_lit_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case al_null(xa_sym_lit_p(al_car(Ms))) of
            true -> nil;
            false -> case al_null(al_cdr(Ms)) of
                true -> true;
                false -> xa_sym_all_lit_p(al_cdr(Ms))
            end
        end
    end.

%% Tests whether a union member list holds the singleton named `nm`.
xa_sym_name_member_p(Nm, Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case (al_truthy(xa_sym_lit_p(al_car(Ms))) andalso (xa_sym_lit_name(al_car(Ms)) =:= Nm)) of
            true -> true;
            false -> xa_sym_name_member_p(Nm, al_cdr(Ms))
        end
    end.

%% Member list with the singleton named `nm` removed, used by false-branch `(eq x 'nm)` narrowing.
xa_sym_drop_name(Ms, Nm, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_truthy(xa_sym_lit_p(al_car(Ms))) andalso (xa_sym_lit_name(al_car(Ms)) =:= Nm)) of
            true -> xa_sym_drop_name(al_cdr(Ms), Nm, Acc);
            false -> xa_sym_drop_name(al_cdr(Ms), Nm, al_cons(al_car(Ms), Acc))
        end
    end.

%% Closed singleton symbol members of a GENERIC-pass type (`"sym:x"` or `("or" (...))`), else `nil`.
xa_sym_members_gen(Tp) ->
    case al_truthy(xa_sym_lit_p(Tp)) of
        true -> [Tp];
        false -> case ((is_list(Tp) andalso Tp =/= []) andalso
            (al_car(Tp) =:= "or") andalso
            al_truthy(xa_sym_all_lit_p(al_nth(1, Tp)))) of
            true -> al_nth(1, Tp);
            false -> nil
        end
    end.

%% Closed singleton symbol members of a MONO-pass type (`"sym:x"`, `(or m ...)`, or narrowed `(or-inf m ...)`), else `nil`.
xa_sym_members_mono(Tp) ->
    case al_truthy(xa_sym_lit_p(Tp)) of
        true -> [Tp];
        false -> case ((is_list(Tp) andalso Tp =/= []) andalso
            ((al_car(Tp) =:= 'or') orelse (al_car(Tp) =:= 'or-inf')) andalso
            al_truthy(xa_sym_all_lit_p(al_cdr(Tp)))) of
            true -> al_cdr(Tp);
            false -> nil
        end
    end.

%% Tests whether a generic closed-union descriptor carries the `'inf` provenance marker added by branch joins
%% and flow-sensitive narrowing, distinguishing inferred unions from declared annotations.
xa_sym_or_inf_p(Tp) ->
    ((is_list(Tp) andalso Tp =/= []) andalso
        (al_car(Tp) =:= "or") andalso
        (not al_null(xa_nth_safe(2, Tp)))).

%% Maximum number of members a joined closed symbol union keeps before widening to plain `sym`, bounding the
%% descriptors a long chain of symbol-returning branches can build.
xa_sym_join_lim() ->
    24.

%% Folds one member list into a reversed deduplicated accumulator.
xa_sym_union_add(Ms, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Acc;
        false -> case al_truthy(xa_sym_str_member_p(al_car(Ms), Acc)) of
            true -> xa_sym_union_add(al_cdr(Ms), Acc);
            false -> xa_sym_union_add(al_cdr(Ms), al_cons(al_car(Ms), Acc))
        end
    end.

%% Deduplicated union of two singleton member lists in first-seen order.
xa_sym_union2(A, B) ->
    lists:reverse(xa_sym_union_add(B, xa_sym_union_add(A, nil))).

%% Tests whether a generic-pass type is plain `sym` or a closed singleton symbol type or union, the family a
%% symbol branch join stays inside.
xa_sym_symish_p(Tp) ->
    ((Tp =:= "sym") orelse (not al_null(xa_sym_members_gen(Tp)))).

%% Branch join of two generic-pass singleton symbol types or closed symbol unions: `(if c 'get 'post)` joins
%% to `("or" ("sym:get" "sym:post") 'inf)`, mixing with non-singleton `sym` (or overflowing the union budget)
%% widens cleanly to `sym`, and joining two identical DECLARED closed unions preserves declared provenance.
xa_sym_join_gen(D1, D2) ->
    case ((D1 =:= "sym") andalso al_truthy(xa_sym_symish_p(D2))) of
        true -> "sym";
        false -> case ((D2 =:= "sym") andalso al_truthy(xa_sym_symish_p(D1))) of
            true -> "sym";
            false -> case (al_truthy(xa_gtyp_or_p(D1)) andalso
                al_truthy(xa_gtyp_or_p(D2)) andalso
                al_null(xa_sym_or_inf_p(D1)) andalso
                al_null(xa_sym_or_inf_p(D2)) andalso
                al_truthy(xa_sym_all_lit_p(al_nth(1, D1))) andalso
                al_truthy(xa_sym_all_lit_p(al_nth(1, D2))) andalso
                al_truthy(xa_gtyp_or_set_eq_p(al_nth(1, D1), al_nth(1, D2)))) of
                true -> D1;
                false -> A = xa_sym_members_gen(D1),
                B = xa_sym_members_gen(D2),
                case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
                    true -> nil;
                    false ->
                        Ms = xa_sym_union2(A, B),
                        case (xa_list_len(Ms) > xa_sym_join_lim()) of
                            true -> "sym";
                            false -> case al_null(al_cdr(Ms)) of
                                true -> al_car(Ms);
                                false -> ["or", Ms, inf]
                            end
                        end
                end
            end
        end
    end.

%% Branch-join result for the generic join's union arm: the exact closed symbol union when both sides are
%% symbol types, else the ordinary `(or d1 d2)` descriptor (preserving `subst` for budget diagnostics).
xa_sym_join_or(D1, D2, Subst) ->
    Sj = xa_sym_join_gen(D1, D2),
    case (Sj =:= nil orelse Sj =:= []) of
        true -> xa_gtyp_mk_or_in([D1, D2], Subst);
        false -> Sj
    end.

%% Recognizes `(quote <x>)` written in a type position; the reader parses `'ok` into exactly this shape.
xa_sym_type_quote_p(Typ) ->
    ((is_list(Typ) andalso Typ =/= []) andalso
        is_atom(al_car(Typ)) andalso
        (string:lowercase(al_str(al_car(Typ))) =:= "quote") andalso
        al_pairp(al_cdr(Typ)) andalso
        al_null(al_cdr(al_cdr(Typ)))).

%% Exact symbol name of a quoted type literal, rejecting every non-symbol quote (`'123`, `'"s"`, `'(a b)`,
%% `'nil`, `'t`) and the EMPTY pipe-quoted symbol `'||` with a `Type error`, because only a non-empty symbol
%% names a singleton symbol type (`alien-verify` and `alien-lean` reject `'||` the same way).
xa_sym_type_quote_name(Typ) ->
    Qv = al_nth(1, Typ),
    case (Qv =:= nil orelse Qv =:= []) of
        true -> error("Type error: invalid quoted type 'nil, expected a symbol literal");
        false -> case (Qv =:= true) of
            true -> error("Type error: invalid quoted type 't, expected a symbol literal");
            false -> case (is_atom(Qv) andalso (al_len(al_str(Qv)) > 0)) of
                true -> al_str(Qv);
                false -> error(("Type error: invalid quoted type '" ++ (format_sexp(Qv) ++ ", expected a symbol literal")))
            end
        end
    end.

%% Normalizes a quoted symbol type annotation to its canonical `"sym:<name>"` runtime descriptor.
xa_sym_type_quote_norm(Typ) ->
    xa_sym_mk(xa_sym_type_quote_name(Typ)).

%% Singleton symbol names of a union's member list, in source order; every other member is skipped, so a
%% repeat is caught whether or not the union is closed, exactly as `alien-lean` catches it.
xa_sym_union_lit_names(Ms, Acc) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_sym_union_lit_names(
                al_cdr(Ms),
                case al_truthy(xa_sym_type_quote_p(al_car(Ms))) of
                    true -> al_cons(xa_sym_type_quote_name(al_car(Ms)), Acc);
                    false -> Acc
                end
            )
    end.

%% First name of `names` that already appeared, or nil when they are pairwise distinct.
xa_sym_first_dup(Names, Seen) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false -> case (not al_null(xa_sb_has_p(al_car(Names), Seen))) of
            true -> al_car(Names);
            false -> xa_sym_first_dup(al_cdr(Names), xa_avl_put(al_car(Names), true, Seen))
        end
    end.

%% Rejects a union that repeats a singleton symbol member. The reader folds symbol case, so `'ok` and `'OK`
%% are one and the same member and `(or 'ok 'OK)` is the same mistake as `(or 'ok 'ok)`: the second arm is
%% unreachable, and `case` exhaustiveness over the union would otherwise count one member twice. The
%% wording matches `alien-verify` and `alien-lean`, so all three tools reject the same source.
xa_sym_chk_union_dups(Ms) ->
    Dup = xa_sym_first_dup(xa_sym_union_lit_names(Ms, nil), nil),
    case (Dup =:= nil orelse Dup =:= []) of
        true -> true;
        false -> error(("Type error: duplicate member '" ++ (Dup ++ (" in singleton symbol union " ++ format_sexp(al_cons('or', Ms))))))
    end.

%% Runtime guard predicate of a singleton descriptor: the value must be a symbol AND `eq` to that exact
%% symbol, so a wrong symbol and every non-symbol both trap with `Runtime type error`.
xa_sym_guard_ast(Vsym, Nm) ->
    ['and', ['__xa_b_symbolp', Vsym], ['__xa_b_eq', Vsym, [quote, al_sym(Nm)]]].

%% Guard predicate for a normalized type code when (and only when) it is a singleton symbol descriptor.
xa_sym_guard_for(Vsym, Pt) ->
    case al_truthy(xa_sym_lit_p(Pt)) of
        true -> xa_sym_guard_ast(Vsym, xa_sym_lit_name(Pt));
        false -> nil
    end.

%% Symbol name of a `(quote <sym>)` VALUE expression, or `nil` for every other expression, so an equality
%% test against a quoted symbol literal can narrow the other operand.
xa_sym_quote_expr_name(E) ->
    case al_null(xa_sym_type_quote_p(E)) of
        true -> nil;
        false ->
            Qv = al_nth(1, E),
            case (is_atom(Qv) andalso (not (Qv =:= nil orelse Qv =:= [])) andalso (not (Qv =:= true))) of
                true -> al_str(Qv);
                false -> nil
            end
    end.

%% Positive `(eq x 'name)` narrowing of a plain `sym` (or still-unknown) local to the singleton it must hold,
%% matching the mono pass (`xa-typ-pred-refine-one`), which narrows an `any` local the same way.
xa_sym_narrow_wide(Cur, Nm, Truth) ->
    case (al_truthy(Truth) andalso
        ((Cur =:= nil orelse Cur =:= []) orelse (Cur =:= "sym") orelse (Cur =:= "__err__"))) of
        true -> al_cons(true, xa_sym_mk(Nm));
        false -> nil
    end.

%% Narrowing of a non-nullable type through `(eq x 'nm)`: the true branch keeps the single member and the
%% false branch drops it (`"__err__"` when nothing survives, which marks the branch unreachable). A multi-member
%% narrowed remainder carries the `'inf` provenance marker so a catch-all `case` in that branch stays open.
xa_sym_narrow_in(Cur, Nm, Truth) ->
    Ms = xa_sym_members_gen(Cur),
    case (Ms =:= nil orelse Ms =:= []) of
        true -> xa_sym_narrow_wide(Cur, Nm, Truth);
        false -> case al_truthy(Truth) of
            true -> case al_truthy(xa_sym_name_member_p(Nm, Ms)) of
                true -> al_cons(true, xa_sym_mk(Nm));
                false -> al_cons(true, "__err__")
            end;
            false -> Rest = xa_sym_drop_name(Ms, Nm, nil),
            case (xa_list_len(Rest) =:= xa_list_len(Ms)) of
                true -> nil;
                false -> case (Rest =:= nil orelse Rest =:= []) of
                    true -> al_cons(true, "__err__");
                    false -> case al_null(al_cdr(Rest)) of
                        true -> al_cons(true, al_car(Rest));
                        false -> [true | ["or", Rest, inf]]
                    end
                end
            end
        end
    end.

%% Flow-sensitive narrowing of a local's generic type through a symbol equality test, carrying a nullable
%% `(? T)` wrapper into the false branch (the test says nothing about `nil` there).
xa_sym_narrow_eq(Cur, Nm, Truth) ->
    Isopt = ((is_list(Cur) andalso Cur =/= []) andalso (al_car(Cur) =:= "?")),
    Inner = case al_truthy(Isopt) of
        true -> al_nth(1, Cur);
        false -> Cur
    end,
    R = xa_sym_narrow_in(Inner, Nm, Truth),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> case (al_truthy(Isopt) andalso (Truth =:= nil orelse Truth =:= [])) of
            true -> al_cons(true, xa_gtyp_mk_opt(al_cdr(R)));
            false -> R
        end
    end.

%% Splits an unshadowed 2-argument `eq`/`equal` test into `(local-name . symbol-name)` when exactly one side
%% is a quoted symbol literal and the other an unmutated local variable, else `nil`.
xa_sym_eq_test_pair(Args, Mset) ->
    A = al_car(Args),
    B = al_nth(1, Args),
    An = xa_sym_quote_expr_name(A),
    Bn = xa_sym_quote_expr_name(B),
    V = case ((An =:= nil orelse An =:= []) andalso (not (Bn =:= nil orelse Bn =:= []))) of
        true -> A;
        false -> case ((Bn =:= nil orelse Bn =:= []) andalso (not (An =:= nil orelse An =:= []))) of
            true -> B;
            false -> nil
        end
    end,
    Nm = case (An =:= nil orelse An =:= []) of
        true -> Bn;
        false -> An
    end,
    case ((Nm =:= nil orelse Nm =:= []) orelse
        (V =:= nil orelse V =:= []) orelse
        al_null(is_atom(V)) orelse
        (not al_null(xa_sb_has_p(al_str(V), Mset)))) of
        true -> nil;
        false -> al_cons(al_str(V), Nm)
    end.

%% Mono-pass fact an unshadowed 2-argument `eq`/`equal` test against a quoted symbol literal proves about an
%% unmutated local: `(local . "sym:<name>")` on its TRUE branch and `(local . (sym-not . <name>))` on its FALSE
%% branch, or `nil` when the test proves nothing.
xa_sym_mono_eq_fact(Hn, Args, Env, Funs, Mset, Truth) ->
    case al_null(xa_str_in(xa_bi_name(Hn), "eq", "equal")) of
        true -> nil;
        false -> case (al_null(xa_bi_alias_p(Hn)) andalso
            (al_truthy(xa_sb_has_p(Hn, Env)) orelse al_truthy(xa_sb_has_p(Hn, Funs)))) of
            true -> nil;
            false -> case al_null(((is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args)) andalso
                al_null(al_cdr(al_cdr(Args))))) of
                true -> nil;
                false -> Pr = xa_sym_eq_test_pair(Args, Mset),
                case ((Pr =:= nil orelse Pr =:= []) orelse al_null(xa_sb_has_p(al_car(Pr), Env))) of
                    true -> nil;
                    false ->
                        al_cons(al_car(Pr), case al_truthy(Truth) of
    true -> xa_sym_mk(al_cdr(Pr));
    false -> al_cons('sym-not', al_cdr(Pr))
end)
                end
            end
        end
    end.

%% Narrowing of a mono-pass local descriptor through a positive singleton equality (`"sym:<name>"`) or negative
%% subtraction (`(sym-not . <name>)`), preserving an outer `(opt ...)` wrapper on the false branch.
xa_sym_mono_refine(Tp, Tgt) ->
    Isopt = ((is_list(Tp) andalso Tp =/= []) andalso (al_car(Tp) =:= opt)),
    IsoptS = case is_list(Tp) of true -> xa_typ_is_opt_p(Tp); false -> nil end,
    Inner = case al_truthy(Isopt) of
        true -> al_cdr(Tp);
        false -> case al_truthy(IsoptS) of
            true -> xa_typ_opt_inner(Tp);
            false -> Tp
        end
    end,
    Ms = xa_sym_members_mono(Inner),
    case ((is_list(Tgt) andalso Tgt =/= []) andalso (al_car(Tgt) =:= 'sym-not')) of
        true ->
            case (Ms =:= nil orelse Ms =:= []) of
                true -> Tp;
                false ->
                    Rest = xa_sym_drop_name(Ms, al_cdr(Tgt), nil),
                    case (xa_list_len(Rest) =:= xa_list_len(Ms)) of
                        true -> Tp;
                        false -> case (Rest =:= nil orelse Rest =:= []) of
                            true -> case (al_truthy(Isopt) orelse al_truthy(IsoptS)) of
                                true -> "nil";
                                false -> dead
                            end;
                            false -> case al_null(al_cdr(Rest)) of
                                true -> case (al_truthy(Isopt) orelse al_truthy(IsoptS)) of
                                    true -> ("opt:" ++ al_car(Rest));
                                    false -> al_car(Rest)
                                end;
                                false -> U = al_cons('or-inf', Rest),
                                case (al_truthy(Isopt) orelse al_truthy(IsoptS)) of
                                    true -> al_cons(opt, U);
                                    false -> U
                                end
                            end
                        end
                    end
            end;
        false ->
            Nm = xa_sym_lit_name(Tgt),
            case (not (Ms =:= nil orelse Ms =:= [])) of
                true -> case al_truthy(xa_sym_name_member_p(Nm, Ms)) of
                    true -> Tgt;
                    false -> dead
                end;
                false -> case ((Inner =:= nil orelse Inner =:= []) orelse
                    (Inner =:= 0) orelse
                    (Inner =:= "sym") orelse
                    (Inner =:= "__err__")) of
                    true -> Tgt;
                    false -> Tp
                end
            end
    end.

%% Refines the flow environment of one branch of an `(eq x 'name)` / `(equal x 'name)` test, leaving it
%% untouched when the test names no unmutated local or the local's type learns nothing.
xa_sym_narrow_eq_env(Args, Env, State, Dyn, Truth) ->
    Pr = xa_sym_eq_test_pair(Args, al_at(State, 4)),
    case (Pr =:= nil orelse Pr =:= []) of
        true -> Env;
        false ->
            Hit = xa_avl_get(al_car(Pr), al_car(Env)),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> Env;
                false ->
                    R = xa_sym_narrow_eq(xa_gtyp_deref(al_cdr(Hit), al_car(Dyn)), al_cdr(Pr), Truth),
                    case (R =:= nil orelse R =:= []) of
                        true -> Env;
                        false -> xa_gtyp_env_put(al_car(Pr), al_cdr(R), Env)
                    end
            end
    end.

%% Surface spelling of a closed singleton symbol scrutinee type for the Wave-T12 `case` diagnostics.
xa_sym_desc_disp(Ms) ->
    case ((is_list(Ms) andalso Ms =/= []) andalso al_null(al_cdr(Ms))) of
        true -> xa_sym_disp(al_car(Ms));
        false -> ("(or" ++ (xa_sym_disp_join(Ms, "") ++ ")"))
    end.

%% Appends space-separated surface spellings of every singleton member onto `acc`.
xa_sym_disp_join(Ms, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Acc;
        false -> xa_sym_disp_join(al_cdr(Ms), (Acc ++ (" " ++ xa_sym_disp(al_car(Ms)))))
    end.

%% Keys a `case` clause head names: a bare atom head is one key, a list head is its key list.
xa_sym_case_keys(Hd) ->
    case (is_list(Hd) andalso Hd =/= []) of
        true -> Hd;
        false -> [Hd]
    end.

%% Displays one `case` key for the unreachable-arm diagnostic (`'geet` for a symbol, the raw datum else).
xa_sym_key_disp(K) ->
    case is_atom(K) of
        true -> ("'" ++ al_str(K));
        false -> format_sexp(K)
    end.

%% Tests whether a `case` clause is the `else`/`t` catch-all arm.
xa_sym_case_def_p(Cl) ->
    case (is_list(Cl) andalso Cl =/= []) of
        true ->
            case al_pairp(al_cdr(Cl)) of true -> xa_case_is_def_head_p(al_car(Cl)); false -> nil end;
        false -> nil
    end.

%% A `case` key is an UNEVALUATED datum, so a quoted symbol key `'get` compares against the two-element list
%% `(quote get)` and can never match a symbol scrutinee; it is rejected with the spelling the author meant.
xa_sym_quoted_key_err(K) ->
    Qn = xa_sym_quote_expr_name(K),
    error(("Type error: quoted case key '" ++ (Qn ++ (" cannot match symbol scrutinee; write bare key (" ++ (Qn ++ ")"))))).

%% Validates one clause's keys against the scrutinee's closed members, raising `quoted case key`,
%% `duplicate case arm` and `unreachable case arm` with the exact Wave-T12 wording, and returns the
%% extended covered-name list.
xa_sym_case_keys_scan(Ks, Ms, Covered) ->
    case al_null((is_list(Ks) andalso Ks =/= [])) of
        true -> Covered;
        false ->
            K = al_car(Ks),
            Nm = case (is_atom(K) andalso (not (K =:= nil orelse K =:= [])) andalso (not (K =:= true))) of
                true -> al_str(K);
                false -> nil
            end,
            case ((Nm =:= nil orelse Nm =:= []) andalso (not al_null(xa_sym_quote_expr_name(K)))) of
                true -> xa_sym_quoted_key_err(K);
                false -> case ((Nm =:= nil orelse Nm =:= []) orelse al_null(xa_sym_name_member_p(Nm, Ms))) of
                    true -> error(("Type error: unreachable case arm " ++ (xa_sym_key_disp(K) ++ (" not in " ++ xa_sym_desc_disp(Ms)))));
                    false -> case al_truthy(xa_sym_str_member_p(Nm, Covered)) of
                        true -> error(("Type error: duplicate case arm '" ++ Nm));
                        false -> xa_sym_case_keys_scan(al_cdr(Ks), Ms, al_cons(Nm, Covered))
                    end
                end
            end
    end.

%% Collects one clause's keys WITHOUT raising, used by the inference probe that only needs coverage.
xa_sym_case_keys_safe(Ks, Ms, Covered) ->
    case al_null((is_list(Ks) andalso Ks =/= [])) of
        true -> Covered;
        false ->
            K = al_car(Ks),
            Nm = case (is_atom(K) andalso (not (K =:= nil orelse K =:= [])) andalso (not (K =:= true))) of
                true -> al_str(K);
                false -> nil
            end,
            xa_sym_case_keys_safe(
                al_cdr(Ks),
                Ms,
                case ((not (Nm =:= nil orelse Nm =:= [])) andalso al_truthy(xa_sym_name_member_p(Nm, Ms))) of
                    true -> al_cons(Nm, Covered);
                    false -> Covered
                end
            )
    end.

%% Open-dispatch key scan of a `case` that HAS a catch-all over an inferred closed type: a key outside the
%% type is dead but legal (a macro-generated dispatch table, or a scrutinee narrowed by `(eq x 'get)`), so only
%% an always-wrong quoted key (`'get`, and the never-symbol `'nil`, `'t`, `'3`) and a repeated symbol key are
%% rejected. Returns the extended seen-name list.
xa_sym_case_keys_open(Ks, Ms, Covered) ->
    case al_null((is_list(Ks) andalso Ks =/= [])) of
        true -> Covered;
        false ->
            K = al_car(Ks),
            Nm = case (is_atom(K) andalso (not (K =:= nil orelse K =:= [])) andalso (not (K =:= true))) of
                true -> al_str(K);
                false -> nil
            end,
            case ((Nm =:= nil orelse Nm =:= []) andalso (not al_null(xa_sym_quote_expr_name(K)))) of
                true -> xa_sym_quoted_key_err(K);
                false -> case ((Nm =:= nil orelse Nm =:= []) andalso al_truthy(xa_sym_type_quote_p(K))) of
                    true -> error(("Type error: unreachable case arm " ++ (xa_sym_key_disp(K) ++ (" not in " ++ xa_sym_desc_disp(Ms)))));
                    false -> case (Nm =:= nil orelse Nm =:= []) of
                        true -> xa_sym_case_keys_open(al_cdr(Ks), Ms, Covered);
                        false -> case al_truthy(xa_sym_str_member_p(Nm, Covered)) of
                            true -> error(("Type error: duplicate case arm '" ++ Nm));
                            false -> xa_sym_case_keys_open(al_cdr(Ks), Ms, al_cons(Nm, Covered))
                        end
                    end
                end
            end
    end.

%% Scans every clause of a `case` over a closed singleton symbol scrutinee, returning
%% `(covered-names . has-catch-all)`. `mode` 0 raises every diagnostic, 1 is the non-raising inference probe
%% and 2 the open-dispatch scan (`xa-sym-case-keys-open`, whose seen names are not a coverage set).
xa_sym_case_scan(Cls, Ms, Covered, Hasdef, Mode) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(Covered, Hasdef);
        false -> case al_null(al_pairp(al_car(Cls))) of
            true -> al_cons(Covered, Hasdef);
            false -> case al_truthy(xa_sym_case_def_p(al_car(Cls))) of
                true -> xa_sym_case_scan(al_cdr(Cls), Ms, Covered, true, Mode);
                false -> case al_null(al_pairp(al_cdr(al_car(Cls)))) of
                    true -> al_cons(Covered, Hasdef);
                    false -> Ks = xa_sym_case_keys(al_car(al_car(Cls))),
                    xa_sym_case_scan(
                        al_cdr(Cls),
                        Ms,
                        case (Mode =:= 1) of
                            true -> xa_sym_case_keys_safe(Ks, Ms, Covered);
                            false -> case (Mode =:= 2) of
                                true -> xa_sym_case_keys_open(Ks, Ms, Covered);
                                false -> xa_sym_case_keys_scan(Ks, Ms, Covered)
                            end
                        end,
                        Hasdef,
                        Mode
                    )
                end
            end
        end
    end.

%% Tests whether a `case` reaches a `t`/`else` catch-all arm, stopping at the first malformed clause exactly as
%% `xa-sym-case-scan` (and `xa-gtyp-case-has-def-p`) do.
xa_sym_case_any_def_p(Cls) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> nil;
        false -> case al_null(al_pairp(al_car(Cls))) of
            true -> nil;
            false -> case al_truthy(xa_sym_case_def_p(al_car(Cls))) of
                true -> true;
                false -> case al_null(al_pairp(al_cdr(al_car(Cls)))) of
                    true -> nil;
                    false -> xa_sym_case_any_def_p(al_cdr(Cls))
                end
            end
        end
    end.

%% First member of the scrutinee's closed union no arm covers, or `nil` when every member is matched.
xa_sym_case_missing(Ms, Covered) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case al_truthy(xa_sym_str_member_p(xa_sym_lit_name(al_car(Ms)), Covered)) of
            true -> xa_sym_case_missing(al_cdr(Ms), Covered);
            false -> al_car(Ms)
        end
    end.

%% A literal `(quote ...)` scrutinee keeps the legacy `case` behaviour: its singleton type IS the literal, so
%% every other arm would read as unreachable, which is noise rather than a bug in the program.
xa_sym_case_scrut_ok_p(Scrut) ->
    al_null(xa_sym_type_quote_p(Scrut)).

%% Full Wave-T12 `case` check: raises `duplicate case arm`, `unreachable case arm` and `non-exhaustive case`,
%% and returns `t` when the form leaves no implicit `nil` fallthrough (statically total, or a catch-all). A
%% `case` with a catch-all is an open dispatch: unless `strictdef` says the closed type was declared, its keys
%% get only the open scan, so an inferred type never turns a legal legacy arm into a compile error.
xa_sym_case_verify(Ms, Cls, Strictdef) ->
    Isopen = case (Strictdef =:= nil orelse Strictdef =:= []) of
        true ->
            xa_sym_case_any_def_p(Cls);
        false -> nil
    end,
    Sc = xa_sym_case_scan(
        Cls,
        Ms,
        nil,
        nil,
        case al_truthy(Isopen) of
            true -> 2;
            false -> 0
        end
    ),
    Miss = case al_truthy(Isopen) of
        true -> nil;
        false -> xa_sym_case_missing(Ms, al_car(Sc))
    end,
    case (Miss =:= nil orelse Miss =:= []) of
        true -> true;
        false -> case (not al_null(al_cdr(Sc))) of
            true -> true;
            false -> error(("Type error: non-exhaustive case on " ++ (xa_sym_desc_disp(Ms) ++ (": missing " ++ xa_sym_disp(Miss)))))
        end
    end.

%% Non-raising exhaustiveness probe so type INFERENCE keeps the exact join of a statically total `case`
%% (returning `t`) without turning a speculative inference round into a compile error.
xa_sym_case_exh_p(Ms, Cls) ->
    Sc = xa_sym_case_scan(Cls, Ms, nil, nil, 1),
    ((not al_null(al_cdr(Sc))) orelse al_null(xa_sym_case_missing(Ms, al_car(Sc)))).

%% Generic-pass entry: verifies a `case` whose scrutinee has a closed singleton symbol type and reports
%% whether the form is total; every other scrutinee keeps the caller's `hasdef`. Declared closed unions of
%% two or more members (`("or" ms)` without `'inf`) keep the unreachable-arm typo check even under a catch-all,
%% while inferred branch joins and narrowed unions (`("or" ms 'inf)`) and lone singletons keep the open scan.
xa_sym_case_chk_gen(Scrut, Vt, Cls, Hasdef) ->
    case al_null(xa_sym_case_scrut_ok_p(Scrut)) of
        true -> Hasdef;
        false ->
            Ms = xa_sym_members_gen(Vt),
            case (Ms =:= nil orelse Ms =:= []) of
                true -> Hasdef;
                false ->
                    case xa_sym_case_verify(Ms, Cls, (al_pairp(al_cdr(Ms)) andalso al_null(xa_sym_or_inf_p(Vt)))) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            Hasdef
                    end
            end
    end.

%% Generic-pass inference entry: the non-raising exhaustiveness probe behind the exact `case` join.
xa_sym_case_exh_gen(Scrut, Vt, Cls, Hasdef) ->
    case ((not (Hasdef =:= nil orelse Hasdef =:= [])) orelse al_null(xa_sym_case_scrut_ok_p(Scrut))) of
        true -> Hasdef;
        false ->
            Ms = xa_sym_members_gen(Vt),
            case (Ms =:= nil orelse Ms =:= []) of
                true -> Hasdef;
                false -> xa_sym_case_exh_p(Ms, Cls)
            end
    end.

%% Expression-position entry of the generic pass. A `case` in value position is reached through
%% `xa-gtyp-eval`, which must raise the same missing / unreachable / quoted-key diagnostics the statement
%% position raises; only a SPECULATIVE inference round (`isinf`, the return-type fixpoint and the bottom
%% probe, which re-run a body and throw the result away) keeps the non-raising probe, so a round that is
%% discarded can never fail a build.
xa_sym_case_chk_eval(Scrut, Vt, Cls, Hasdef, Isinf) ->
    case (Isinf =:= nil orelse Isinf =:= []) of
        true -> xa_sym_case_chk_gen(Scrut, Vt, Cls, Hasdef);
        false -> xa_sym_case_exh_gen(Scrut, Vt, Cls, Hasdef)
    end.

%% Mono-pass entry: raises the Wave-T12 `case` diagnostics (the legacy pass runs first, so it owns the
%% message) and reports that a statically total `case` leaves no implicit `nil` fallthrough to check. Declared
%% multi-member unions `(or ...)` keep the unreachable-arm check under a catch-all, while false-branch narrowed
%% `(or-inf ...)` unions and lone singletons get the open scan.
xa_sym_case_exh_mono(Scrut, Cls, Env, State) ->
    case al_null(xa_sym_case_scrut_ok_p(Scrut)) of
        true -> nil;
        false ->
            Vt = xa_typ_infer_val(Scrut, Env, State),
            Ms = xa_sym_members_mono(Vt),
            Isinf = ((is_list(Vt) andalso Vt =/= []) andalso (al_car(Vt) =:= 'or-inf')),
            case (Ms =:= nil orelse Ms =:= []) of
                true -> nil;
                false -> xa_sym_case_verify(Ms, Cls, (al_pairp(al_cdr(Ms)) andalso (Isinf =:= nil orelse Isinf =:= [])))
            end
    end.

%% Coarse mono-pass compatibility between a length-indexed vector descriptor and another type code: a
%% length-indexed vector interoperates with its own unindexed kind (and `vec` with tuples/structs), while
%% precise length agreement is enforced by the generic checker.
xa_typ_vecn_compat_p(T1, T2) ->
    K1 = xa_typ_vecn_kind(T1),
    K2 = xa_typ_vecn_kind(T2),
    case ((not (K1 =:= nil orelse K1 =:= [])) andalso (not (K2 =:= nil orelse K2 =:= []))) of
        true -> (K1 =:= K2);
        false -> case (not (K1 =:= nil orelse K1 =:= [])) of
            true -> case (T2 =:= K1) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (K1 =:= "vec") of
                        true ->
                            case xa_typ_is_tup_p(T2) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xa_typ_is_struct_p(T2)
                            end;
                        false -> nil
                    end
            end;
            false -> case (T1 =:= K2) of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    case (K2 =:= "vec") of
                        true ->
                            case xa_typ_is_tup_p(T1) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xa_typ_is_struct_p(T1)
                            end;
                        false -> nil
                    end
            end
        end
    end.

%% Tests whether `nil` inhabits some member of a mono union descriptor (`nil`, `bool`, `list`, or a
%% nullable `opt:` member), so `nil` may flow into `(or (list i64) str)` and `(or bool i64)`.
xa_typ_nil_ok_some_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case ((al_car(Ms) =:= "nil") orelse
            (al_car(Ms) =:= "bool") orelse
            (al_car(Ms) =:= "list") orelse
            al_truthy(xa_typ_is_opt_p(al_car(Ms))) orelse
            (al_pairp(al_car(Ms)) andalso (al_car(al_car(Ms)) =:= opt))) of
            true -> true;
            false -> xa_typ_nil_ok_some_p(al_cdr(Ms))
        end
    end.

%% Tests whether actual type `ta` is mono-compatible with some member of an expected union descriptor,
%% keeping the widening direction (`i64` flows into `(or int str)`, `int` does not flow into `(or i64 str)`).
xa_typ_compat_into_some_p(Ms, Ta) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case al_truthy(xa_typ_compat_p(Ta, al_car(Ms))) of
            true -> true;
            false -> xa_typ_compat_into_some_p(al_cdr(Ms), Ta)
        end
    end.

%% Tests whether any member of a union descriptor is mono-compatible with `tk`.
xa_typ_compat_some_p(Ms, Tk) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case al_truthy(xa_typ_compat_p(al_car(Ms), Tk)) of
            true -> true;
            false -> xa_typ_compat_some_p(al_cdr(Ms), Tk)
        end
    end.

%% Exact-integer and numeric widening lattice shared by unification, container element positions and branch
%% joins: `i64 <: int <: num` and `f64 <: num` hold one way only, while signed 62..64-bit integer literals
%% (`"i64b"`) widen to `i64`, `int`, and `num` without matching non-numeric types or nominal newtypes.
xa_gtyp_num_widen_ok_p(T1, T2) ->
    case (T2 =:= "num") of
        true -> xa_str_in(T1, "i64", "i64b", "int", "f64", "num");
        false -> case (T2 =:= "int") of
            true -> xa_str_in(T1, "i64", "i64b", "int");
            false -> case (T2 =:= "i64") of
                true -> (T1 =:= "i64b");
                false -> nil
            end
        end
    end.

%% Tests whether a normalized base name is one of the numeric scalars (including signed 64-bit literals `"i64b"`).
xa_gtyp_num_base_p(S) ->
    xa_str_in(S, "i64", "i64b", "int", "f64", "num").

%% Least upper bound of two numeric scalar bases, or `nil` when the pair has no exact-integer/num join (keeping
%% the legacy `i64` vs `f64` join, while joining `"i64"` and `"i64b"` to `"i64"`).
xa_gtyp_num_join_base(S1, S2) ->
    case al_null(case al_truthy(xa_gtyp_num_base_p(S1)) of true -> xa_gtyp_num_base_p(S2); false -> nil end) of
        true -> nil;
        false -> case (al_truthy(xa_str_in(S1, "i64", "i64b")) andalso al_truthy(xa_str_in(S2, "i64", "i64b"))) of
            true -> "i64";
            false -> case (al_null(xa_str_in(S1, "int", "num")) andalso al_null(xa_str_in(S2, "int", "num"))) of
                true -> nil;
                false -> case (al_truthy(xa_str_in(S1, "i64", "i64b", "int")) andalso
                    al_truthy(xa_str_in(S2, "i64", "i64b", "int"))) of
                    true -> "int";
                    false -> "num"
                end
            end
        end
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_at(nil, _) -> nil;
al_at({al_vec, L}, I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L);
al_at(L, I) when is_list(L) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L).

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

