% [Alien pure view (erlang) | 87 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xal_t18a_bform_p/1, xal_t18a_desugar/1, xal_t18a_new_pat_p/1, xal_t18a_pat_p/1, xal_t18a_ty_test/4, xal_t18a_pat_conds/5, xal_t18a_pat_binds/6, xal_t18a_dg_p/1, xal_t18a_clause_p/1, xal_t18a_typed_cls_p/1, xal_t18a_prep_clause/5, xal_t18a_emit_clause/7, xal_t18a_expr_head_p/1]).

%% A bindable name: a symbol other than nil and t.
% local
% -spec xal_t18a_name_sym_p(any()) -> boolean().
xal_t18a_name_sym_p(X) ->
    (is_atom(X) andalso (not (X =:= nil orelse X =:= [])) andalso (not (X =:= true))).

%% Lowercased name of a non-nil symbol, or "" for anything else.
% local
% -spec xal_t18a_nm(any()) -> string().
xal_t18a_nm(X) ->
    case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
        true -> string:lowercase(al_str(X));
        false -> ""
    end.

%% True for one of the four reserved optional-binding form names.
% -spec xal_t18a_bform_p(any()) -> boolean().
xal_t18a_bform_p(X) ->
    S = xal_t18a_nm(X),
    ((S =:= "if-some") orelse
        (S =:= "when-some") orelse
        (S =:= "if-match") orelse
        (S =:= "when-match")).

%% A bindable variable of a binding form: a name symbol that is not a keyword.
% local
% -spec xal_t18a_var_p(any()) -> boolean().
xal_t18a_var_p(X) ->
    case al_truthy(xal_t18a_name_sym_p(X)) of
        true ->
            (not al_truthy(xal_t15_kw_p(X)));
        false -> nil
    end.

%% Shallow scan for a symbol spelling the reserved `__xt18a_` prefix; quoted data is skipped.
% local
xal_t18a_find_res(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_pairp(al_car(Stk)) of
            true -> case (al_car(al_car(Stk)) =:= quote) of
                true -> xal_t18a_find_res(al_cdr(Stk));
                false -> xal_t18a_find_res([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))])
            end;
            false -> case al_truthy(xal_str_contains_p(xal_t18a_nm(al_car(Stk)), "__xt18a_")) of
                true -> al_car(Stk);
                false -> xal_t18a_find_res(al_cdr(Stk))
            end
        end
    end.

%% Fast path: does the program spell any Wave-T18A head (`record`, `:` or a binding form) outside quoted data?
% local
% -spec xal_t18a_present_p(any()) -> boolean().
xal_t18a_present_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_pairp(al_car(Stk)) of
            true -> case (al_car(al_car(Stk)) =:= quote) of
                true -> xal_t18a_present_p(al_cdr(Stk));
                false -> xal_t18a_present_p([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))])
            end;
            false -> case al_truthy(begin
                S = xal_t18a_nm(al_car(Stk)),
                case (S =:= "record") of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case (S =:= ":") of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                xal_t18a_bform_p(al_car(Stk))
                        end
                end
            end) of
                true -> true;
                false -> xal_t18a_present_p(al_cdr(Stk))
            end
        end
    end.

%% Wave-T18A pre-pass entry: reject reserved spellings, then validate and lower every form.
xal_t18a_desugar(Forms) ->
    Rs = xal_t18a_find_res([Forms]),
    case (not (Rs =:= nil orelse Rs =:= [])) of
        true -> al_cons(nil, ("Reserved extractor name is not allowed in source: " ++ al_str(Rs)));
        false -> case (not al_truthy(xal_t18a_present_p([Forms]))) of
            true -> al_cons(true, xal_t18a_adt_pass(Forms, xal_t18a_variants(Forms, #{})));
            false -> xal_let_ok(
                (fs(xal_t18a_dx_list(Forms, 0, nil)))(),
                xal_t18a_ty_pass(
                    xal_t18a_adt_pass(fs, xal_t18a_variants(fs, #{})),
                    xal_t18a_ty_ctx(fs, #{}, #{}),
                    nil,
                    nil
                )
            )
        end
    end.

%% Rewrite every element of a list at gensym depth `d`.
% local
% -spec xal_t18a_dx_list(any(), integer(), any()) -> any().
xal_t18a_dx_list(Xs, D, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> al_cons(true, xal_append_fast(lists:reverse(Acc), Xs));
        false -> xal_let_ok((e(xal_t18a_dx(al_car(Xs), D)))(), xal_t18a_dx_list(al_cdr(Xs), D, al_cons(e, Acc)))
    end.

%% Name a definition form binds, or nil.
% local
xal_t18a_def_name(E) ->
    case (not al_pairp(al_cdr(E))) of
        true -> nil;
        false -> case al_pairp(al_car(al_cdr(E))) of
            true -> al_car(al_car(al_cdr(E)));
            false -> al_car(al_cdr(E))
        end
    end.

%% Rewrite one expression: binding forms are lowered, `match` arms re-encoded, `case` datums and quoted data kept.
% local
% -spec xal_t18a_dx(any(), integer()) -> any().
xal_t18a_dx(E, D) ->
    case (not ((is_list(E) andalso E =/= []) andalso al_truthy(xal_proper_list_p(E)))) of
        true -> al_cons(true, E);
        false -> case (al_car(E) =:= quote) of
            true -> al_cons(true, E);
            false -> case al_truthy(xal_t18a_bform_p(al_car(E))) of
                true -> xal_let_ok((lo(xal_t18a_lower_bform(E, D)))(), xal_t18a_dx(lo, al_wrap((D + 1))));
                false -> case ((al_truthy(xal_t15c_def_head_p(al_car(E))) orelse (al_car(E) =:= defmacro)) andalso
                    al_truthy(xal_t18a_bform_p(xal_t18a_def_name(E)))) of
                    true -> al_cons(nil, ("Cannot redefine builtin/special op '" ++ xal_t18a_nm(xal_t18a_def_name(E)) ++ "'"));
                    false -> case (al_car(E) =:= match) of
                        true -> xal_t18a_dx_match(E, D);
                        false -> case ((al_car(E) =:= 'case') andalso al_pairp(al_cdr(E))) of
                            true -> xal_let_ok(
                                (k(xal_t18a_dx(al_car(al_cdr(E)), D)))(cls(xal_t18a_dx_case(al_cdr(al_cdr(E)), D, nil))),
                                [true | ['case' | al_cons(k, cls)]]
                            );
                            false -> case (al_car(E) =:= '->>') of
                                true -> Bad = xal_t18a_bad_step(al_cdr(E)),
                                case (Bad =:= nil orelse Bad =:= []) of
                                    true -> xal_t18a_dx_list(E, D, nil);
                                    false -> al_cons(nil, ("Invalid ->> step: " ++ format_sexp(Bad)))
                                end;
                                false -> xal_t18a_dx_list(E, D, nil)
                            end
                        end
                    end
                end
            end
        end
    end.

%% `case` clauses: datums verbatim, bodies rewritten.
% local
% -spec xal_t18a_dx_case(any(), integer(), any()) -> any().
xal_t18a_dx_case(Cls, D, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not (al_pairp(al_car(Cls)) andalso al_truthy(xal_proper_list_p(al_car(Cls))))) of
            true -> xal_t18a_dx_case(al_cdr(Cls), D, al_cons(al_car(Cls), Acc));
            false -> xal_let_ok(
                (b(xal_t18a_dx_list(al_cdr(al_car(Cls)), D, nil)))(),
                xal_t18a_dx_case(al_cdr(Cls), D, al_cons(al_cons(al_car(al_car(Cls)), b), Acc))
            )
        end
    end.

%% First `->>` step headed by a binding form (a bad thread head, like every other special form), or nil.
% local
xal_t18a_bad_step(Steps) ->
    case (not (is_list(Steps) andalso Steps =/= [])) of
        true -> nil;
        false -> case (al_truthy(xal_t18a_bform_p(al_car(Steps))) orelse
            (al_pairp(al_car(Steps)) andalso al_truthy(xal_t18a_bform_p(al_car(al_car(Steps)))))) of
            true -> al_car(Steps);
            false -> xal_t18a_bad_step(al_cdr(Steps))
        end
    end.

%% Gensym `__xt18a_g<d>_<i>`: depth-indexed so a nested form never captures an outer one's temporaries.
% local
% -spec xal_t18a_gs(integer(), integer()) -> any().
xal_t18a_gs(D, I) ->
    al_sym(("__xt18a_g" ++ al_str(D) ++ "_" ++ al_str(I))).

%% Validate one binding-list entry `(x e)` or `((x T) e)`.
% local
% -spec xal_t18a_bind_ok_p(any()) -> boolean().
xal_t18a_bind_ok_p(B) ->
    case (is_list(B) andalso B =/= []) of
        true ->
            case al_truthy(xal_proper_list_p(B)) of
                true ->
                    case (xal_proper_list_len(B) =:= 2) of
                        true ->
                            case xal_t18a_var_p(al_car(B)) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_pairp(al_car(B)) of
                                        true ->
                                            case al_truthy(xal_proper_list_p(al_car(B))) of
                                                true ->
                                                    case (xal_proper_list_len(al_car(B)) =:= 2) of
                                                        true ->
                                                            xal_t18a_var_p(al_car(al_car(B)));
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

%% Parse the binding part of `if-some` / `when-some` into a list of `(lhs e)` entries, or an error.
% local
% -spec xal_t18a_parse_binds(any(), string()) -> any().
xal_t18a_parse_binds(B, Who) ->
    Msg = (Who ++ ": expected (var expr) or ((var expr) ...) with valid variable symbols"),
    case (not ((is_list(B) andalso B =/= []) andalso al_truthy(xal_proper_list_p(B)))) of
        true -> al_cons(nil, Msg);
        false -> case is_atom(al_car(B)) of
            true -> case al_truthy(xal_t18a_bind_ok_p(B)) of
                true -> [true | [B]];
                false -> al_cons(nil, Msg)
            end;
            false -> case al_truthy(xal_list_all_p(fun(X) -> xal_t18a_bind_ok_p(X) end, B)) of
                true -> al_cons(true, B);
                false -> al_cons(nil, Msg)
            end
        end
    end.

%% `(if (null g1) dflt (if (null g2) dflt ... inner))` over a list of gensyms.
% local
xal_t18a_nest(Gs, Dflt, Inner) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> Inner;
        false -> ['if', [null, al_car(Gs)], Dflt, xal_t18a_nest(al_cdr(Gs), Dflt, Inner)]
    end.

%% `let` binding each user binder (exactly as written, typed or not) to its gensym.
% local
xal_t18a_user_let(Bs, Gs, Body) ->
    ['let', xal_t18a_zip_binds(Bs, Gs, nil), Body].

%% Pair binders with gensyms: `((lhs1 g1) ...)`.
% local
xal_t18a_zip_binds(Bs, Gs, Acc) ->
    case ((Bs =:= nil orelse Bs =:= []) orelse (Gs =:= nil orelse Gs =:= [])) of
        true -> lists:reverse(Acc);
        false -> xal_t18a_zip_binds(al_cdr(Bs), al_cdr(Gs), al_cons([al_car(al_car(Bs)), al_car(Gs)], Acc))
    end.

%% Lower `(if-some binds then else)`: one else, no capture, every binder re-narrowed before `then` (exact: a later
%% gensym is non-nil only when every earlier one was).
% local
% -spec xal_t18a_lower_some(any(), any(), any(), integer()) -> any().
xal_t18a_lower_some(Bs, Then, Els, D) ->
    Gs = xal_t18a_gens(xal_proper_list_len(Bs), D, 0, nil),
    Inits = xal_t18a_inits_full(Bs, Gs, nil, nil),
    LastG = al_car(lists:reverse(Gs)),
    Body = xal_t18a_nest(lists:reverse(al_cdr(lists:reverse(Gs))), Els, xal_t18a_user_let(Bs, Gs, Then)),
    ['let*', Inits, ['if', [null, LastG], Els, Body]].

%% Gensyms g0 .. g(n-1) at depth `d`.
% local
% -spec xal_t18a_gens(integer(), integer(), integer(), any()) -> any().
xal_t18a_gens(N, D, I, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> xal_t18a_gens(N, D, al_wrap((I + 1)), al_cons(xal_t18a_gs(D, I), Acc))
    end.

%% Initializers with each earlier binder in scope: `(gi (if (null g1) nil ... (let ((b1 g1) ...) ei)))`.
% local
xal_t18a_inits_full(Bs, Gs, Pbs, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Pgs = xal_t18a_taken(Gs, xal_proper_list_len(Pbs)),
            E = al_car(al_cdr(al_car(Bs))),
            Init = case (Pbs =:= nil orelse Pbs =:= []) of
                true -> E;
                false -> xal_t18a_nest(Pgs, nil, xal_t18a_user_let(lists:reverse(Pbs), Pgs, E))
            end,
            xal_t18a_inits_full(
                al_cdr(Bs),
                Gs,
                al_cons(al_car(Bs), Pbs),
                al_cons([al_nth(xal_proper_list_len(Pbs), Gs), Init], Acc)
            )
    end.

%% First `n` elements of a list.
% local
% -spec xal_t18a_taken(any(), integer()) -> any().
xal_t18a_taken(Xs, N) ->
    case ((N =< 0) orelse (not (is_list(Xs) andalso Xs =/= []))) of
        true -> nil;
        false -> al_cons(al_car(Xs), xal_t18a_taken(al_cdr(Xs), al_wrap((N - 1))))
    end.

%% `(progn body ...)` or nil for an empty body.
% local
xal_t18a_progn(Body) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> nil;
        false -> al_cons(progn, Body)
    end.

%% Lower one binding form (contract section 5), with the expander's diagnostics.
% local
% -spec xal_t18a_lower_bform(any(), integer()) -> any().
xal_t18a_lower_bform(E, D) ->
    S = xal_t18a_nm(al_car(E)),
    N = xal_proper_list_len(E),
    case (S =:= "if-some") of
        true -> case (N < 3) of
            true -> al_cons(nil, "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols");
            false -> case (N > 4) of
                true -> al_cons(nil, "if-some: expected at most 1 else expression");
                false -> xal_let_ok(
                    (bs(xal_t18a_parse_binds(al_nth(1, E), "if-some")))(),
                    al_cons(true, xal_t18a_lower_some(
                        bs,
                        al_nth(2, E),
                        case (N =:= 4) of
                            true -> al_nth(3, E);
                            false -> nil
                        end,
                        D
                    ))
                )
            end
        end;
        false -> case (S =:= "when-some") of
            true -> case (N < 2) of
                true -> al_cons(nil, "when-some: expected (var expr) or ((var expr) ...) with valid variable symbols");
                false ->
                    xal_let_ok(
                        (bs(xal_t18a_parse_binds(al_nth(1, E), "when-some")))(),
                        al_cons(true, xal_t18a_lower_some(bs, xal_t18a_progn(al_cdr(al_cdr(E))), nil, D))
                    )
            end;
            false -> case (S =:= "if-match") of
                true -> case ((N < 4) orelse (N > 5)) of
                    true -> al_cons(nil, "if-match: expected (if-match pattern expr then [else])");
                    false ->
                        [true | [
    match,
    al_nth(2, E),
    [al_nth(1, E), al_nth(3, E)],
    [
        '_',
        case (N =:= 5) of
            true -> al_nth(4, E);
            false -> nil
        end
    ]
]]
                end;
                false -> case (N < 3) of
                    true -> al_cons(nil, "when-match: expected (when-match pattern expr body ...)");
                    false -> [true | [match, al_nth(2, E), [al_nth(1, E), xal_t18a_progn(al_cdr(al_cdr(al_cdr(E))))], ['_', nil]]]
                end
            end
        end
    end.

%% Pattern rewrite result: `(vec t pattern defaults)` with defaults in written order, or `(vec nil msg nil)`.
% local
xal_t18a_pr(P, Ds) ->
    al_vec([true, P, Ds]).

%% Failure result of the pattern rewrite.
% local
% -spec xal_t18a_pbad(string()) -> any().
xal_t18a_pbad(Msg) ->
    al_vec([nil, Msg, nil]).

%% The malformed-field diagnostic.
% local
xal_t18a_bad_field(It) ->
    xal_t18a_pbad(("Match error: malformed record field pattern " ++ format_sexp(It) ++ ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)")).

%% The pun / defaulted-binder diagnostic for a `t` or `nil` binder.
% local
% -spec xal_t18a_tnil_err(any(), string(), string()) -> any().
xal_t18a_tnil_err(It, K, Nm) ->
    xal_t18a_pbad(("Match error: record pattern pun " ++ format_sexp(It) ++ " cannot bind " ++ Nm ++ "; write (" ++ K ++ " name)")).

%% `t` or `nil` (also spelled as symbols), the literals that may never bind.
% local
% -spec xal_t18a_tnil_p(any()) -> boolean().
xal_t18a_tnil_p(X) ->
    ((X =:= nil orelse X =:= []) orelse
        (X =:= true) orelse
        (xal_t18a_nm(X) =:= "t") orelse
        (xal_t18a_nm(X) =:= "nil")).

%% Split record items into `(fields . open-p)`, or nil when an `&open` is not last.
% local
xal_t18a_rec_items(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [lists:reverse(Acc)];
        false -> case (xal_t18a_nm(al_car(Xs)) =:= "&open") of
            true -> case al_null(al_cdr(Xs)) of
                true -> al_cons(lists:reverse(Acc), true);
                false -> nil
            end;
            false -> xal_t18a_rec_items(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Parse one field item into `(vec t (key mode sub dflt))` (mode `req`, `opt` or `dflt`), or a failure.
% local
xal_t18a_parse_field(It) ->
    case (not ((is_list(It) andalso It =/= []) andalso al_truthy(xal_proper_list_p(It)))) of
        true -> xal_t18a_bad_field(It);
        false ->
            K = al_car(It),
            Ks = xal_t18a_nm(K),
            N = xal_proper_list_len(It),
            Opt2 = ((N >= 2) andalso (xal_t18a_nm(al_nth(1, It)) =:= ":opt")),
            case (not al_truthy(xal_t15_kw_p(K))) of
                true -> xal_t18a_pbad(("Match error: record pattern key must be a keyword symbol, got " ++ format_sexp(K)));
                false -> case (N =:= 1) of
                    true -> Nm = al_sub(Ks, 1, al_len(Ks)),
                    case ((Nm =:= "t") orelse (Nm =:= "nil")) of
                        true -> xal_t18a_tnil_err(It, Ks, Nm);
                        false -> al_vec([true, [Ks, req, al_sym(Nm), nil], nil])
                    end;
                    false -> case ((N =:= 2) andalso (not al_truthy(Opt2))) of
                        true -> al_vec([true, [Ks, req, al_nth(1, It), nil], nil]);
                        false -> case ((N =:= 3) andalso al_truthy(Opt2)) of
                            true -> al_vec([true, [Ks, opt, al_nth(2, It), nil], nil]);
                            false -> case ((N =:= 4) andalso al_truthy(Opt2)) of
                                true -> X = al_nth(2, It),
                                case al_truthy(xal_t18a_tnil_p(X)) of
                                    true -> xal_t18a_tnil_err(
                                        It,
                                        Ks,
                                        case (X =:= nil orelse X =:= []) of
                                            true -> "nil";
                                            false -> xal_t18a_nm(X)
                                        end
                                    );
                                    false -> case is_atom(X) of
                                        true -> al_vec([true, [Ks, dflt, X, al_nth(3, It)], nil]);
                                        false -> xal_t18a_pbad(("Match error: record pattern default for " ++ Ks ++ " needs a binder or _ (a refutable pattern cannot follow a default)"))
                                    end
                                end;
                                false -> xal_t18a_bad_field(It)
                            end
                        end
                    end
                end
            end
    end.

%% A literal sub-pattern of a record field becomes a class test followed by the literal, the same runtime test,
%% so the model never compares an unvalidated map value against a literal directly.
% local
xal_t18a_lit_lower(P) ->
    case is_list(P) of
        true -> ['__xt18a_ty', [quote, str], P];
        false -> case is_number(P) of
            true -> [
                '__xt18a_ty',
                [
                    quote,
                    case ((P >= -1152921504606846976) andalso (P =< 1152921504606846975)) of
                        true -> i64;
                        false -> int
                    end
                ],
                P
            ];
            false -> case (P =:= nil orelse P =:= []) of
                true -> ['__xt18a_ty', [quote, nil], '_'];
                false -> case (P =:= true) of
                    true -> ['__xt18a_ty', [quote, [quote, true]], '_'];
                    false -> case ((is_list(P) andalso P =/= []) andalso (al_car(P) =:= quote)) of
                        true -> ['__xt18a_ty', [quote, P], '_'];
                        false -> P
                    end
                end
            end
        end
    end.

%% Rewrite the fields of one record pattern in written order, threading the arm's default list.
% local
% -spec xal_t18a_rw_fields(any(), boolean(), any(), any(), any()) -> any().
xal_t18a_rw_fields(Its, Inor, Seen, Ds, Acc) ->
    case (Its =:= nil orelse Its =:= []) of
        true -> al_vec([true, lists:reverse(Acc), Ds]);
        false ->
            Fr = xal_t18a_parse_field(al_car(Its)),
            case al_null(al_at(Fr, 0)) of
                true -> Fr;
                false ->
                    F = al_at(Fr, 1),
                    K = al_nth(0, F),
                    Mode = al_nth(1, F),
                    case maps:is_key(K, Seen) of
                        true -> xal_t18a_pbad(("Match error: duplicate record pattern key " ++ K));
                        false -> case (al_truthy(Inor) andalso (Mode =:= dflt)) of
                            true -> xal_t18a_pbad("Match error: record pattern defaults are not allowed inside an or pattern");
                            false -> case (Mode =:= dflt) of
                                true -> Enc = ['__xt18a_f', [quote, [al_sym(K), dflt, xal_proper_list_len(Ds)]], al_nth(2, F)],
                                xal_t18a_rw_fields(
                                    al_cdr(Its),
                                    Inor,
                                    al_put(Seen, K, true),
                                    xal_append_fast(Ds, [al_nth(3, F)]),
                                    al_cons(Enc, Acc)
                                );
                                false -> Sr = xal_t18a_rw_pat(al_nth(2, F), Inor, Ds),
                                case al_null(al_at(Sr, 0)) of
                                    true -> Sr;
                                    false ->
                                        xal_t18a_rw_fields(
                                            al_cdr(Its),
                                            Inor,
                                            al_put(Seen, K, true),
                                            al_at(Sr, 2),
                                            al_cons(['__xt18a_f', [quote, [al_sym(K), Mode, 0]], xal_t18a_lit_lower(al_at(Sr, 1))], Acc)
                                        )
                                end
                            end
                        end
                    end
            end
    end.

%% Rewrite a pattern: `(record ...)` and `(: p T)` get their reserved encodings, every other compound pattern
%% is rewritten argument by argument (an `or` marks its alternatives), literals and binders are kept.
% local
% -spec xal_t18a_rw_pat(any(), boolean(), any()) -> any().
xal_t18a_rw_pat(P, Inor, Ds) ->
    Hn = case ((is_list(P) andalso P =/= []) andalso al_truthy(xal_proper_list_p(P))) of
        true -> xal_t18a_nm(al_car(P));
        false -> ""
    end,
    case (Hn =:= "") of
        true -> xal_t18a_pr(P, Ds);
        false -> case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit") orelse (Hn =:= "__xan_float")) of
            true -> xal_t18a_pr(P, Ds);
            false -> case (Hn =:= "record") of
                true -> Ir = xal_t18a_rec_items(al_cdr(P), nil),
                case (Ir =:= nil orelse Ir =:= []) of
                    true -> xal_t18a_pbad("Match error: &open must end a record pattern");
                    false ->
                        Fr = xal_t18a_rw_fields(al_car(Ir), Inor, #{}, Ds, nil),
                        case al_null(al_at(Fr, 0)) of
                            true -> Fr;
                            false ->
                                xal_t18a_pr(
                                    ['__xt18a_rec' | al_cons([
                                        quote,
                                        [
                                            case al_truthy(al_cdr(Ir)) of
                                                true -> open;
                                                false -> closed
                                            end
                                        ]
                                    ], al_at(Fr, 1))],
                                    al_at(Fr, 2)
                                )
                        end
                end;
                false -> case (Hn =:= ":") of
                    true -> case (not (xal_proper_list_len(P) =:= 3)) of
                        true -> xal_t18a_pbad(("Match error: type pattern expects (: pattern type), got " ++ format_sexp(P)));
                        false ->
                            Sr = xal_t18a_rw_pat(al_nth(1, P), Inor, Ds),
                            case al_null(al_at(Sr, 0)) of
                                true -> Sr;
                                false -> xal_t18a_pr(['__xt18a_ty', [quote, al_nth(2, P)], al_at(Sr, 1)], al_at(Sr, 2))
                            end
                    end;
                    false -> Ar = xal_t18a_rw_pat_list(
                        al_cdr(P),
                        case Inor of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (Hn =:= "or") end,
                        Ds,
                        nil
                    ),
                    case al_null(al_at(Ar, 0)) of
                        true -> Ar;
                        false -> xal_t18a_pr(al_cons(al_car(P), al_at(Ar, 1)), al_at(Ar, 2))
                    end
                end
            end
        end
    end.

%% Rewrite a list of sub-patterns left to right.
% local
% -spec xal_t18a_rw_pat_list(any(), boolean(), any(), any()) -> any().
xal_t18a_rw_pat_list(Ps, Inor, Ds, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_vec([true, lists:reverse(Acc), Ds]);
        false ->
            R = xal_t18a_rw_pat(al_car(Ps), Inor, Ds),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> xal_t18a_rw_pat_list(al_cdr(Ps), Inor, al_at(R, 2), al_cons(al_at(R, 1), Acc))
            end
    end.

%% Binder-like symbols of a rewritten pattern (every non-head symbol outside quoted data).
% local
xal_t18a_pat_syms(P, Acc) ->
    case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
        true -> al_cons(P, Acc);
        false -> case (not ((is_list(P) andalso P =/= []) andalso al_truthy(xal_proper_list_p(P)))) of
            true -> Acc;
            false -> case (al_car(P) =:= quote) of
                true -> Acc;
                false -> xal_t18a_pat_syms_list(al_cdr(P), Acc)
            end
        end
    end.

%% xal-t18a-pat-syms over a list.
% local
xal_t18a_pat_syms_list(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> xal_t18a_pat_syms_list(al_cdr(Ps), xal_t18a_pat_syms(al_car(Ps), Acc))
    end.

%% First symbol of an expression (outside quoted data) that is in `names`, or nil.
% local
xal_t18a_mentions(Stk, Names) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_pairp(al_car(Stk)) of
            true -> case (al_car(al_car(Stk)) =:= quote) of
                true -> xal_t18a_mentions(al_cdr(Stk), Names);
                false -> xal_t18a_mentions([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Names)
            end;
            false -> case (is_atom(al_car(Stk)) andalso
                (not al_null(al_car(Stk))) andalso
                (not (al_car(Stk) =:= '_')) andalso
                al_truthy(member(al_car(Stk), Names))) of
                true -> al_car(Stk);
                false -> xal_t18a_mentions(al_cdr(Stk), Names)
            end
        end
    end.

%% True for a rewritten record or type pattern head.
% -spec xal_t18a_new_pat_p(any()) -> boolean().
xal_t18a_new_pat_p(P) ->
    ((is_list(P) andalso P =/= []) andalso
        ((al_car(P) =:= '__xt18a_rec') orelse (al_car(P) =:= '__xt18a_ty'))).

%% Rewrite one match clause, returning `(vec t clause typed-p)`: the pattern is re-encoded, the guard and body
%% rewritten, and the arm's defaults moved into a synthetic `:when (__xt18a_dg (__xt18a_ds d ...) guard)`.
% local
% -spec xal_t18a_dx_arm(any(), integer()) -> any().
xal_t18a_dx_arm(Cl, D) ->
    Sr = xal_split_match_clause(Cl),
    case al_null(al_at(Sr, 0)) of
        true -> al_vec([true, Cl, nil]);
        false ->
            Pr = xal_t18a_rw_pat(al_at(Sr, 1), nil, nil),
            case al_null(al_at(Pr, 0)) of
                true -> Pr;
                false ->
                    Ds = al_at(Pr, 2),
                    Hit = xal_t18a_mentions([Ds], xal_t18a_pat_syms(al_at(Pr, 1), nil)),
                    case (not (Hit =:= nil orelse Hit =:= [])) of
                        true -> xal_t18a_pbad(("Unmodelled record pattern default: a default names " ++ al_str(Hit) ++ ", a binder of its own arm (a default sees only the scope enclosing the match)"));
                        false -> xal_t18a_arm_out(al_at(Pr, 1), Ds, Sr, D)
                    end
            end
    end.

%% Rewrite the guard, body and defaults of a clause and assemble it.
% local
% -spec xal_t18a_arm_out(any(), any(), any(), integer()) -> any().
xal_t18a_arm_out(Pat, Ds, Sr, D) ->
    Gr = case al_truthy(al_at(Sr, 2)) of
        true -> xal_t18a_dx(al_at(Sr, 3), D);
        false -> al_cons(true, true)
    end,
    Br = xal_t18a_dx_list(al_at(Sr, 4), D, nil),
    Dr = xal_t18a_dx_list(Ds, D, nil),
    case al_null(al_car(Gr)) of
        true -> al_vec([nil, al_cdr(Gr), nil]);
        false -> case al_null(al_car(Br)) of
            true -> al_vec([nil, al_cdr(Br), nil]);
            false -> case al_null(al_car(Dr)) of
                true -> al_vec([nil, al_cdr(Dr), nil]);
                false -> G = case (not (Ds =:= nil orelse Ds =:= [])) of
                    true -> ['__xt18a_dg', al_cons('__xt18a_ds', al_cdr(Dr)), al_cdr(Gr)];
                    false -> case al_truthy(al_at(Sr, 2)) of
                        true -> al_cdr(Gr);
                        false -> nil
                    end
                end,
                al_vec([
                    true,
                    case (G =:= nil orelse G =:= []) of
                        true -> al_cons(Pat, al_cdr(Br));
                        false -> [Pat | [':when' | al_cons(G, al_cdr(Br))]]
                    end,
                    xal_t18a_new_pat_p(Pat)
                ])
            end
        end
    end.

%% Rewrite every arm; a typed match (a top-level record or type arm) gains the `__xt18a_end` arm that models its
%% runtime `Match failure` fallthrough.
% local
% -spec xal_t18a_dx_arms(any(), integer(), boolean(), any()) -> any().
xal_t18a_dx_arms(Cls, D, Typed, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true ->
            al_cons(true, lists:reverse(case al_truthy(Typed) of
    true -> al_cons(['__xt18a_end', nil], Acc);
    false -> Acc
end));
        false ->
            R = xal_t18a_dx_arm(al_car(Cls), D),
            case al_null(al_at(R, 0)) of
                true -> al_cons(nil, al_at(R, 1));
                false ->
                    xal_t18a_dx_arms(
                        al_cdr(Cls),
                        D,
                        case Typed of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_at(R, 2) end,
                        al_cons(al_at(R, 1), Acc)
                    )
            end
    end.

%% `match`: scrutinee and arms rewritten; the top-level literal arms of a typed match become class tests followed
%% by the literal (the same runtime test), so a `nil` or string arm also works on a union scrutinee.
% local
% -spec xal_t18a_dx_match(any(), integer()) -> any().
xal_t18a_dx_match(E, D) ->
    case (not al_pairp(al_cdr(E))) of
        true -> al_cons(true, E);
        false ->
            xal_let_ok(
                (s(xal_t18a_dx(al_car(al_cdr(E)), D)))(cls(xal_t18a_dx_arms(al_cdr(al_cdr(E)), D, nil, nil))),
                [true | [match | al_cons(s, case al_truthy(xal_t18a_typed_cls_p(cls)) of
                    true -> xal_list_map(fun(Cl) -> xal_t18a_lower_top(Cl) end, cls);
                    false -> cls
                end)]]
            )
    end.

%% Variant name -> data type name over every `data` declaration of the program (module bodies included).
% local
xal_t18a_variants(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false -> case (not (al_pairp(al_car(Forms)) andalso al_pairp(al_cdr(al_car(Forms))))) of
            true -> xal_t18a_variants(al_cdr(Forms), Acc);
            false -> case (xal_t18a_nm(al_car(al_car(Forms))) =:= "module") of
                true -> xal_t18a_variants(al_cdr(Forms), xal_t18a_variants(al_cdr(al_cdr(al_car(Forms))), Acc));
                false -> case (xal_t18a_nm(al_car(al_car(Forms))) =:= "data") of
                    true -> Dn = case al_pairp(al_car(al_cdr(al_car(Forms)))) of
                        true -> al_car(al_car(al_cdr(al_car(Forms))));
                        false -> al_car(al_cdr(al_car(Forms)))
                    end,
                    xal_t18a_variants(al_cdr(Forms), xal_t18a_put_variants(al_cdr(al_cdr(al_car(Forms))), Dn, Acc));
                    false -> xal_t18a_variants(al_cdr(Forms), Acc)
                end
            end
        end
    end.

%% Record the variants of one data declaration.
% local
xal_t18a_put_variants(Vs, Dn, Acc) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Acc;
        false -> case al_pairp(al_car(Vs)) of
            true -> xal_t18a_put_variants(al_cdr(Vs), Dn, al_put(Acc, al_car(al_car(Vs)), Dn));
            false -> case is_atom(al_car(Vs)) of
                true -> xal_t18a_put_variants(al_cdr(Vs), Dn, al_put(Acc, al_car(Vs), Dn));
                false -> xal_t18a_put_variants(al_cdr(Vs), Dn, Acc)
            end
        end
    end.

%% Data type of a top-level variant arm pattern, or nil.
% local
xal_t18a_arm_data(Pat, Vars) ->
    case (is_atom(Pat) andalso (not (Pat =:= nil orelse Pat =:= [])) andalso maps:is_key(Pat, Vars)) of
        true -> maps:get(Pat, Vars, nil);
        false -> case ((is_list(Pat) andalso Pat =/= []) andalso
            is_atom(al_car(Pat)) andalso
            (not al_null(al_car(Pat))) andalso
            maps:is_key(al_car(Pat), Vars)) of
            true -> maps:get(al_car(Pat), Vars, nil);
            false -> nil
        end
    end.

%% Typed by its variant arms (contract section 4): a `nil` arm beside variant arms, or variants of two data types.
% local
% -spec xal_t18a_adt_typed_p(any(), any()) -> boolean().
xal_t18a_adt_typed_p(Cls, Vars) ->
    Ds = xal_t18a_filter(
        fun(X) -> (not (X =:= nil orelse X =:= [])) end,
        xal_t18a_map(
            fun(Cl) -> case (is_list(Cl) andalso Cl =/= []) of
                    true -> xal_t18a_arm_data(al_car(Cl), Vars);
                    false -> nil
                end end,
            Cls
        )
    ),
    case (not (Ds =:= nil orelse Ds =:= [])) of
        true ->
            case xal_t18a_any_p(
                fun(Cl_1) -> ((is_list(Cl_1) andalso Cl_1 =/= []) andalso al_null(al_car(Cl_1))) end,
                Cls
            ) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xal_t18a_any_p(fun(D) -> (not (D =:= al_car(Ds))) end, Ds)
            end;
        false -> nil
    end.

%% Second pass over the rewritten program: matches typed by their variant arms gain the fallthrough arm, and in every
%% typed match a variant arm first tests its data type (so it reads from a value narrowed to that type).
% local
xal_t18a_adt_pass(E, Vars) ->
    case (not ((is_list(E) andalso E =/= []) andalso al_truthy(xal_proper_list_p(E)))) of
        true -> E;
        false -> case (al_car(E) =:= quote) of
            true -> E;
            false -> case ((al_car(E) =:= match) andalso al_pairp(al_cdr(E))) of
                true -> Cls = xal_t18a_map(
                    fun(Cl) -> case (is_list(Cl) andalso Cl =/= []) of
                            true -> al_cons(al_car(Cl), xal_t18a_adt_pass(al_cdr(Cl), Vars));
                            false -> Cl
                        end end,
                    al_cdr(al_cdr(E))
                ),
                Typed = case xal_t18a_typed_cls_p(Cls) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xal_t18a_adt_typed_p(Cls, Vars)
                end,
                Cls2 = case (not al_truthy(Typed)) of
                    true -> Cls;
                    false -> case al_truthy(xal_t18a_typed_cls_p(Cls)) of
                        true -> Cls;
                        false -> xal_append_fast(
                            xal_t18a_map(fun(Cl_1) -> xal_t18a_lower_top(Cl_1) end, Cls),
                            [['__xt18a_end', nil]]
                        )
                    end
                end,
                [match | al_cons(xal_t18a_adt_pass(al_car(al_cdr(E)), Vars), case al_truthy(Typed) of
    true -> xal_t18a_map(fun(Cl_2) -> xal_t18a_wrap_variant(Cl_2, Vars) end, Cls2);
    false -> Cls2
end)];
                false -> xal_t18a_map(fun(X) -> xal_t18a_adt_pass(X, Vars) end, E)
            end
        end
    end.

%% A variant arm of a typed match tests its data type first: `(__xt18a_ty (quote D) pattern)`.
% local
xal_t18a_wrap_variant(Cl, Vars) ->
    D = case (is_list(Cl) andalso Cl =/= []) of
        true -> xal_t18a_arm_data(al_car(Cl), Vars);
        false -> nil
    end,
    case (D =:= nil orelse D =:= []) of
        true -> Cl;
        false -> al_cons(['__xt18a_ty', [quote, D], al_car(Cl)], al_cdr(Cl))
    end.

%% Lower the literal pattern of one clause (the `__xt18a_end` marker and non-literals are kept).
% local
xal_t18a_lower_top(Cl) ->
    case ((is_list(Cl) andalso Cl =/= []) andalso (not (al_car(Cl) =:= '__xt18a_end'))) of
        true -> al_cons(xal_t18a_lit_lower(al_car(Cl)), al_cdr(Cl));
        false -> Cl
    end.

%% Type context of the pre-pass: `(vec aliases nominals)` over every declaration in the program (modules included):
%% plain aliases map a name to its body, nominals map a struct or data name to its type-parameter count.
% local
xal_t18a_ty_ctx(Forms, Aliases, Noms) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> al_vec([Aliases, Noms]);
        false -> case (not (al_pairp(al_car(Forms)) andalso al_pairp(al_cdr(al_car(Forms))))) of
            true -> xal_t18a_ty_ctx(al_cdr(Forms), Aliases, Noms);
            false -> F = al_car(Forms),
            Hd = xal_t18a_nm(al_car(F)),
            Nm = case al_pairp(al_car(al_cdr(F))) of
                true -> al_car(al_car(al_cdr(F)));
                false -> al_car(al_cdr(F))
            end,
            Np = case al_pairp(al_car(al_cdr(F))) of
                true -> xal_proper_list_len(al_cdr(al_car(al_cdr(F))));
                false -> 0
            end,
            case (Hd =:= "module") of
                true -> C = xal_t18a_ty_ctx(al_cdr(al_cdr(F)), Aliases, Noms),
                xal_t18a_ty_ctx(al_cdr(Forms), al_at(C, 0), al_at(C, 1));
                false -> case ((Hd =:= "type") andalso is_atom(al_car(al_cdr(F))) andalso al_pairp(al_cdr(al_cdr(F)))) of
                    true -> xal_t18a_ty_ctx(
                        al_cdr(Forms),
                        al_put(Aliases, xal_t18a_nm(al_car(al_cdr(F))), case maps:is_key(xal_t18a_nm(al_car(al_cdr(F))), Aliases) of
                            true -> '__xt18a_dup';
                            false -> al_nth(2, F)
                        end),
                        Noms
                    );
                    false -> case al_truthy(member(Hd, ["struct", "defstruct", "data"])) of
                        true -> xal_t18a_ty_ctx(al_cdr(Forms), Aliases, al_put(Noms, xal_t18a_nm(Nm), Np));
                        false -> xal_t18a_ty_ctx(al_cdr(Forms), Aliases, Noms)
                    end
                end
            end
        end
    end.

%% Builtin type names a type pattern tests directly.
% local
% -spec xal_t18a_builtin_ty_p(string()) -> boolean().
xal_t18a_builtin_ty_p(S) ->
    (not al_null(member(
    S,
    [
        "i64",
        "fixnum",
        "int",
        "integer",
        "num",
        "number",
        "f64",
        "float",
        "str",
        "string",
        "sym",
        "symbol",
        "bool",
        "boolean",
        "any",
        "val",
        "list",
        "vec",
        "vector",
        "map",
        "i64-vec",
        "i32-vec",
        "u8-vec",
        "f32-vec",
        "f64-vec"
    ]
))).

%% Expand and check a type pattern's type: `(cons t type)` over builtins, 0-arity declared nominals, quoted symbols
%% and the `?` / `or` / container forms, or the fail-closed diagnostic.
% local
% -spec xal_t18a_ty_exp(any(), any(), any(), integer()) -> any().
xal_t18a_ty_exp(Ty, Ctx, Tps, Depth) ->
    S = xal_t18a_nm(
        case (is_list(Ty) andalso Ty =/= []) of
            true -> al_car(Ty);
            false -> Ty
        end
    ),
    case (Depth > 16) of
        true -> al_cons(nil, ("Match error: type pattern cannot test " ++ format_sexp(Ty)));
        false -> case (Ty =:= nil orelse Ty =:= []) of
            true -> [true];
            false -> case is_atom(Ty) of
                true -> case al_truthy(xal_t18a_builtin_ty_p(S)) of
                    true -> al_cons(true, Ty);
                    false -> case al_truthy(member(S, ["fn", "function", "slice", "pid", "future", "strbuf", "pvec"])) of
                        true -> al_cons(nil, ("Unmodelled type pattern " ++ format_sexp(Ty)));
                        false -> case al_truthy(member(Ty, Tps)) of
                            true -> al_cons(nil, ("Match error: type pattern cannot test " ++ format_sexp(Ty)));
                            false -> case maps:is_key(S, al_at(Ctx, 1)) of
                                true -> case (maps:get(S, al_at(Ctx, 1), nil) =:= 0) of
                                    true -> al_cons(true, Ty);
                                    false -> al_cons(nil, ("Unmodelled type pattern " ++ format_sexp(Ty)))
                                end;
                                false -> case maps:is_key(S, al_at(Ctx, 0)) of
                                    true -> xal_t18a_alias_exp(Ty, maps:get(S, al_at(Ctx, 0), nil), Ctx, Tps, Depth);
                                    false -> al_cons(nil, ("Match error: type pattern cannot test " ++ format_sexp(Ty)))
                                end
                            end
                        end
                    end
                end;
                false -> case (not ((is_list(Ty) andalso Ty =/= []) andalso al_truthy(xal_proper_list_p(Ty)))) of
                    true -> al_cons(nil, ("Match error: type pattern cannot test " ++ format_sexp(Ty)));
                    false -> case ((S =:= "quote") andalso
                        (xal_proper_list_len(Ty) =:= 2) andalso
                        ((al_car(al_cdr(Ty)) =:= true) orelse al_truthy(xal_t18a_name_sym_p(al_car(al_cdr(Ty)))))) of
                        true -> al_cons(true, Ty);
                        false -> case ((S =:= "?") andalso (xal_proper_list_len(Ty) =:= 2)) of
                            true -> xal_let_ok(
                                (x(xal_t18a_ty_exp(al_car(al_cdr(Ty)), Ctx, Tps, al_wrap((Depth + 1)))))(),
                                [true | ['?', x]]
                            );
                            false -> case ((S =:= "or") andalso (xal_proper_list_len(Ty) >= 3)) of
                                true -> xal_let_ok(
                                    (xs(xal_t18a_ty_exp_list(al_cdr(Ty), Ctx, Tps, Depth, nil)))(),
                                    [true | al_cons('or', xs)]
                                );
                                false -> case al_truthy(member(S, ["list", "vec", "tuple", "map"])) of
                                    true -> al_cons(true, case (S =:= "tuple") of
    true -> vec;
    false -> al_sym(S)
end);
                                    false -> al_cons(nil, ("Unmodelled type pattern " ++ format_sexp(Ty)))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% xal-t18a-ty-exp over the members of an `or` type.
% local
% -spec xal_t18a_ty_exp_list(any(), any(), any(), integer(), any()) -> any().
xal_t18a_ty_exp_list(Tys, Ctx, Tps, Depth, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xal_let_ok(
                (x(xal_t18a_ty_exp(al_car(Tys), Ctx, Tps, al_wrap((Depth + 1)))))(),
                xal_t18a_ty_exp_list(al_cdr(Tys), Ctx, Tps, Depth, al_cons(x, Acc))
            )
    end.

%% Expand an alias body: a record or refined alias fails closed (a pattern tests only the runtime class, and
%% alien-lean models record shapes only at typed boundaries), an ambiguous alias cannot be tested.
% local
% -spec xal_t18a_alias_exp(any(), any(), any(), any(), integer()) -> any().
xal_t18a_alias_exp(Ty, Body, Ctx, Tps, Depth) ->
    Bh = case (is_list(Body) andalso Body =/= []) of
        true -> xal_t18a_nm(al_car(Body));
        false -> ""
    end,
    case (Body =:= '__xt18a_dup') of
        true -> al_cons(nil, ("Match error: type pattern cannot test " ++ format_sexp(Ty)));
        false -> case ((Bh =:= "record") orelse (Bh =:= "!record")) of
            true -> al_cons(nil, ("Unmodelled type pattern " ++ format_sexp(Ty)));
            false -> case ((is_list(Body) andalso Body =/= []) andalso
                (xal_proper_list_len(Body) >= 3) andalso
                is_atom(al_car(al_cdr(Body))) andalso
                (not al_truthy(member(
                    Bh,
                    ["or", "?", "list", "vec", "tuple", "map", "quote", "fn", "pid", "future", "pvec", "pair"]
                )))) of
                true -> al_cons(nil, ("Unmodelled type pattern " ++ format_sexp(Ty)));
                false -> R = xal_t18a_ty_exp(Body, Ctx, Tps, al_wrap((Depth + 1))),
                case al_truthy(al_car(R)) of
                    true -> R;
                    false -> case al_truthy(xal_str_contains_p(al_cdr(R), "Unmodelled")) of
                        true -> al_cons(nil, ("Unmodelled type pattern " ++ format_sexp(Ty)));
                        false -> R
                    end
                end
            end
        end
    end.

%% Type parameters a definition header declares (keywords such as `:where` and constraint lists excluded).
% local
xal_t18a_def_tps(F) ->
    case (al_pairp(al_cdr(F)) andalso al_pairp(al_car(al_cdr(F)))) of
        true -> xal_t18a_filter_syms(al_cdr(al_car(al_cdr(F))), nil);
        false -> nil
    end.

%% Plain symbols of a header tail, stopping at the first keyword.
% local
xal_t18a_filter_syms(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xal_t15_kw_p(al_car(Xs))) of
            true -> lists:reverse(Acc);
            false -> case al_truthy(xal_t18a_name_sym_p(al_car(Xs))) of
                true -> xal_t18a_filter_syms(al_cdr(Xs), al_cons(al_car(Xs), Acc));
                false -> xal_t18a_filter_syms(al_cdr(Xs), Acc)
            end
        end
    end.

%% Prepend reversed list `rxs` onto `tail`, preserving improper dotted tails without tripping list guards.
% local
xal_t18a_rev_onto(Rxs, Tail) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Tail;
        false -> xal_t18a_rev_onto(al_cdr(Rxs), al_cons(al_car(Rxs), Tail))
    end.

%% Rewrite every type pattern's type (inside its quote) through xal-t18a-ty-exp, tracking the enclosing type
%% parameters; returns `(cons t forms)` or the first diagnostic.
% local
xal_t18a_ty_pass(E, Ctx, Tps, Acc) ->
    case (not (is_list(E) andalso E =/= [])) of
        true -> al_cons(true, xal_t18a_rev_onto(Acc, E));
        false -> xal_let_ok(
            (x(xal_t18a_ty_node(al_car(E), Ctx, Tps)))(),
            xal_t18a_ty_pass(al_cdr(E), Ctx, Tps, al_cons(x, Acc))
        )
    end.

%% One node of xal-t18a-ty-pass.
% local
xal_t18a_ty_node(E, Ctx, Tps) ->
    case (not (is_list(E) andalso E =/= [])) of
        true -> al_cons(true, E);
        false -> case (al_car(E) =:= quote) of
            true -> al_cons(true, E);
            false -> case ((al_car(E) =:= '__xt18a_ty') andalso (xal_proper_list_len(E) =:= 3)) of
                true -> xal_let_ok(
                    (ty(xal_t18a_ty_exp(al_car(al_cdr(al_car(al_cdr(E)))), Ctx, Tps, 0)))(p(xal_t18a_ty_node(al_nth(2, E), Ctx, Tps))),
                    [true | ['__xt18a_ty', [quote, ty], p]]
                );
                false -> case al_truthy(xal_t15c_def_head_p(al_car(E))) of
                    true -> xal_t18a_ty_pass(E, Ctx, xal_append_fast(xal_t18a_def_tps(E), Tps), nil);
                    false -> xal_t18a_ty_pass(E, Ctx, Tps, nil)
                end
            end
        end
    end.

%% True for a pattern encoding this shard emits.
% -spec xal_t18a_pat_p(any()) -> boolean().
xal_t18a_pat_p(Pat) ->
    ((is_list(Pat) andalso Pat =/= []) andalso
        ((al_car(Pat) =:= '__xt18a_rec') orelse (al_car(Pat) =:= '__xt18a_ty'))).

%% Lean key of a record field key symbol.
% local
% -spec xal_t18a_key(any()) -> string().
xal_t18a_key(K) ->
    ("(AVal.sym " ++ xal_lean_str(string:lowercase(al_str(K))) ++ ")").

%% `(aMapGet sv key)`, a field's value (nil when the key is absent).
% local
% -spec xal_t18a_get(string(), any()) -> string().
xal_t18a_get(Sv, K) ->
    ("(aMapGet " ++ Sv ++ " " ++ xal_t18a_key(K) ++ ")").

%% `(aMapHasB sv key)`, a field's presence.
% local
% -spec xal_t18a_has(string(), any()) -> string().
xal_t18a_has(Sv, K) ->
    ("(aMapHasB " ++ Sv ++ " " ++ xal_t18a_key(K) ++ ")").

%% The field specs `(k mode idx sub)` of a record pattern encoding.
% local
xal_t18a_fields(Pat) ->
    xal_list_map(
        fun(F) -> Sp = al_car(al_cdr(al_car(al_cdr(F)))),
            [al_nth(0, Sp), al_nth(1, Sp), al_nth(2, Sp), al_nth(2, F)] end,
        al_cdr(al_cdr(Pat))
    ).

%% Lean `Option Bool` test of a type pattern's runtime class (contract section 3); `i64` is aIsFix61, never `int`.
% -spec xal_t18a_ty_test(any(), string(), any(), any()) -> any().
xal_t18a_ty_test(Ty, Sv, Vmap, Smap) ->
    S = xal_t18a_nm(Ty),
    case (Ty =:= nil orelse Ty =:= []) of
        true -> ("(some (decide (" ++ Sv ++ " = AVal.nil)))");
        false -> case ((S =:= "i64") orelse (S =:= "fixnum")) of
            true -> ("(some (aTruth (aIsFix61 " ++ Sv ++ ")))");
            false -> case ((S =:= "int") orelse (S =:= "integer")) of
                true -> ("(some (aIsInt " ++ Sv ++ "))");
                false -> case ((S =:= "num") orelse (S =:= "number")) of
                    true -> ("(some (aIsNum " ++ Sv ++ "))");
                    false -> case ((S =:= "f64") orelse (S =:= "float")) of
                        true -> ("(some (aIsFloat " ++ Sv ++ "))");
                        false -> case ((S =:= "str") orelse (S =:= "string")) of
                            true -> ("(some (aIsStr " ++ Sv ++ "))");
                            false -> case ((S =:= "sym") orelse (S =:= "symbol")) of
                                true -> ("(some (aIsSym " ++ Sv ++ "))");
                                false -> case ((S =:= "bool") orelse (S =:= "boolean")) of
                                    true -> ("(some (decide (" ++ Sv ++ " = aTrue) || decide (" ++ Sv ++ " = AVal.nil)))");
                                    false -> case ((S =:= "any") orelse (S =:= "val")) of
                                        true -> "(some true)";
                                        false -> case (S =:= "list") of
                                            true -> ("(some (aIsList " ++ Sv ++ "))");
                                            false -> case ((S =:= "vec") orelse (S =:= "vector")) of
                                                true -> ("(some (aTruth (aVecP " ++ Sv ++ ")))");
                                                false -> case (S =:= "map") of
                                                    true -> ("(some (aTruth (aMapP " ++ Sv ++ ")))");
                                                    false -> case al_truthy(member(S, ["i64-vec", "i32-vec", "u8-vec", "f32-vec", "f64-vec"])) of
                                                        true -> ("(some (aTruth (" ++ al_cdr(assoc(
    S,
    [
        ["i64-vec" | "aI64VecP"],
        ["i32-vec" | "aI32VecP"],
        ["u8-vec" | "aU8VecP"],
        ["f32-vec" | "aF32VecP"],
        ["f64-vec" | "aF64VecP"]
    ]
)) ++ " " ++ Sv ++ ")))");
                                                        false -> case (is_list(Ty) andalso Ty =/= []) of
                                                            true -> xal_t18a_ty_test_form(Ty, Sv, Vmap, Smap);
                                                            false -> case ((not (Smap =:= nil orelse Smap =:= [])) andalso maps:is_key(Ty, Smap)) of
                                                                true -> ("(some (" ++ xal_struct_guard_pred(Ty, maps:get(Ty, Smap, nil)) ++ " " ++ Sv ++ "))");
                                                                false -> case (not al_null(xal_t18a_variant_tags(Ty, Vmap))) of
                                                                    true -> ("(some (" ++ xal_join(
    xal_list_map(
        fun(Tg) -> ("aIsDataTag " ++ xal_lean_str(Tg) ++ " " ++ Sv) end,
        xal_t18a_variant_tags(Ty, Vmap)
    ),
    " || "
) ++ "))");
                                                                    false -> "none"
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

%% Compound type tests: a quoted symbol, `(? T)` and `(or T ...)`.
% local
% -spec xal_t18a_ty_test_form(any(), string(), any(), any()) -> any().
xal_t18a_ty_test_form(Ty, Sv, Vmap, Smap) ->
    S = xal_t18a_nm(al_car(Ty)),
    case (S =:= "quote") of
        true -> ("(some (decide (" ++ Sv ++ " = " ++ xal_emit_datum(al_car(al_cdr(Ty))) ++ ")))");
        false -> case (S =:= "?") of
            true -> ("(aPatOr (some (decide (" ++ Sv ++ " = AVal.nil))) " ++ xal_t18a_ty_test(al_car(al_cdr(Ty)), Sv, Vmap, Smap) ++ ")");
            false -> case (S =:= "or") of
                true -> Ts = xal_list_map(fun(X) -> xal_t18a_ty_test(X, Sv, Vmap, Smap) end, al_cdr(Ty)),
                xal_fold_left("aPatOr", al_cdr(Ts), al_car(Ts));
                false -> "none"
            end
        end
    end.

%% Data tags of every variant of data type `d` (by its declared name), or nil when `d` is not a data type.
% local
xal_t18a_variant_tags(D, Vmap) ->
    case (Vmap =:= nil orelse Vmap =:= []) of
        true -> nil;
        false -> xal_t18a_vtags_loop(maps:keys(Vmap), Vmap, xal_t18a_nm(D), nil)
    end.

%% Loop of xal-t18a-variant-tags.
% local
% -spec xal_t18a_vtags_loop(any(), any(), string(), any()) -> any().
xal_t18a_vtags_loop(Ks, Vmap, Dn, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Vi = maps:get(al_car(Ks), Vmap, nil),
            xal_t18a_vtags_loop(
                al_cdr(Ks),
                Vmap,
                Dn,
                case (xal_t18a_nm(al_at(Vi, 0)) =:= Dn) of
                    true -> al_cons(xal_data_tag(al_at(Vi, 0), al_at(Vi, 1)), Acc);
                    false -> Acc
                end
            )
    end.

%% Conditions of a record or type pattern, appended to the reversed accumulator like xal-aval-pat-conds.
% -spec xal_t18a_pat_conds(any(), string(), any(), any(), any()) -> any().
xal_t18a_pat_conds(Pat, Sv, Vmap, Smap, Acc) ->
    case (al_car(Pat) =:= '__xt18a_ty') of
        true ->
            xal_aval_pat_conds(
                al_nth(2, Pat),
                Sv,
                Vmap,
                Smap,
                al_cons(xal_t18a_ty_test(al_car(al_cdr(al_car(al_cdr(Pat)))), Sv, Vmap, Smap), Acc)
            );
        false ->
            Fs = xal_t18a_fields(Pat),
            Acc1 = xal_t18a_field_conds(Fs, Sv, Vmap, Smap, al_cons(("(some (aTruth (aMapP " ++ Sv ++ ")))"), Acc)),
            case (al_car(al_car(al_cdr(al_car(al_cdr(Pat))))) =:= closed) of
                true -> al_cons(("(some (decide (aMapLenN " ++ Sv ++ " = " ++ xal_t18a_count(Fs, Sv) ++ ")))"), Acc1);
                false -> Acc1
            end
    end.

%% Field conditions in written order: presence for a required key, the sub-pattern over the value (nil when an
%% optional key is absent), nothing for a defaulted field.
% local
% -spec xal_t18a_field_conds(any(), string(), any(), any(), any()) -> any().
xal_t18a_field_conds(Fs, Sv, Vmap, Smap, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false ->
            F = al_car(Fs),
            K = al_nth(0, F),
            Mode = al_nth(1, F),
            xal_t18a_field_conds(
                al_cdr(Fs),
                Sv,
                Vmap,
                Smap,
                case (Mode =:= dflt) of
                    true -> Acc;
                    false -> case (Mode =:= req) of
                        true -> xal_aval_pat_conds(
                            al_nth(3, F),
                            xal_t18a_get(Sv, K),
                            Vmap,
                            Smap,
                            al_cons(("(some " ++ xal_t18a_has(Sv, K) ++ ")"), Acc)
                        );
                        false -> xal_aval_pat_conds(al_nth(3, F), xal_t18a_get(Sv, K), Vmap, Smap, Acc)
                    end
                end
            )
    end.

%% Number of listed keys present, as a Lean Nat expression (a closed pattern requires it to equal the map's length).
% local
% -spec xal_t18a_count(any(), string()) -> string().
xal_t18a_count(Fs, Sv) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> "0";
        false ->
            xal_join(
                xal_list_map(fun(F) -> ("(if " ++ xal_t18a_has(Sv, al_car(F)) ++ " then 1 else 0)") end, Fs),
                " + "
            )
    end.

%% Bindings of a record or type pattern: field values (a defaulted binder reads the value when present, else the
%% arm's evaluated default `__xal_t18d<i>`).
% -spec xal_t18a_pat_binds(any(), string(), any(), any(), any(), any()) -> any().
xal_t18a_pat_binds(Pat, Sv, Vmap, Smap, Bnds, Bvs) ->
    case (al_car(Pat) =:= '__xt18a_ty') of
        true -> xal_aval_pat_binds(al_nth(2, Pat), Sv, Vmap, Smap, Bnds, Bvs);
        false -> xal_t18a_field_binds(xal_t18a_fields(Pat), Sv, Vmap, Smap, Bnds, Bvs)
    end.

%% Loop of xal-t18a-pat-binds over the fields.
% local
% -spec xal_t18a_field_binds(any(), string(), any(), any(), any(), any()) -> any().
xal_t18a_field_binds(Fs, Sv, Vmap, Smap, Bnds, Bvs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> al_cons(Bnds, Bvs);
        false ->
            F = al_car(Fs),
            K = al_nth(0, F),
            Sub = al_nth(3, F),
            case (al_nth(1, F) =:= dflt) of
                true ->
                    xal_t18a_field_binds(
                        al_cdr(Fs),
                        Sv,
                        Vmap,
                        Smap,
                        case (Sub =:= '_') of
                            true -> Bnds;
                            false -> al_cons(al_cons(xal_lean_var(Sub), ("(if " ++ xal_t18a_has(Sv, K) ++ " then " ++ xal_t18a_get(Sv, K) ++ " else __xal_t18d" ++ al_str(al_nth(2, F)) ++ ")")), Bnds)
                        end,
                        case (Sub =:= '_') of
                            true -> Bvs;
                            false -> al_cons(Sub, Bvs)
                        end
                    );
                false ->
                    R = xal_aval_pat_binds(Sub, xal_t18a_get(Sv, K), Vmap, Smap, Bnds, Bvs),
                    xal_t18a_field_binds(al_cdr(Fs), Sv, Vmap, Smap, al_car(R), al_cdr(R))
            end
    end.

%% Presence expressions `(idx . has-expr)` of every defaulted field of a pattern, in written depth-first order.
% local
% -spec xal_t18a_dflt_presence(any(), string(), any(), any(), any()) -> any().
xal_t18a_dflt_presence(Pat, Sv, Vmap, Smap, Acc) ->
    case (not ((is_list(Pat) andalso Pat =/= []) andalso
        al_truthy(xal_proper_list_p(Pat)) andalso
        is_atom(al_car(Pat)))) of
        true -> Acc;
        false -> case (al_car(Pat) =:= '__xt18a_ty') of
            true -> xal_t18a_dflt_presence(al_nth(2, Pat), Sv, Vmap, Smap, Acc);
            false -> case (al_car(Pat) =:= '__xt18a_rec') of
                true -> xal_t18a_dflt_fields(xal_t18a_fields(Pat), Sv, Vmap, Smap, Acc);
                false -> case (al_car(Pat) =:= quote) of
                    true -> Acc;
                    false -> case ((al_car(Pat) =:= cons) andalso (xal_proper_list_len(Pat) =:= 3)) of
                        true -> xal_t18a_dflt_presence(
                            al_nth(2, Pat),
                            ("(aCdr " ++ Sv ++ ")"),
                            Vmap,
                            Smap,
                            xal_t18a_dflt_presence(al_nth(1, Pat), ("(aCar " ++ Sv ++ ")"), Vmap, Smap, Acc)
                        );
                        false -> case (al_car(Pat) =:= list) of
                            true -> xal_t18a_dflt_presence(xal_desugar_list_pat(al_cdr(Pat)), Sv, Vmap, Smap, Acc);
                            false -> case (al_car(Pat) =:= vec) of
                                true -> xal_t18a_dflt_vec(al_cdr(Pat), Sv, 0, Vmap, Smap, Acc);
                                false -> case (((not (Vmap =:= nil orelse Vmap =:= [])) andalso maps:is_key(al_car(Pat), Vmap)) orelse
                                    ((not (Smap =:= nil orelse Smap =:= [])) andalso maps:is_key(al_car(Pat), Smap))) of
                                    true -> xal_t18a_dflt_vec(al_cdr(Pat), Sv, 1, Vmap, Smap, Acc);
                                    false -> Acc
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% xal-t18a-dflt-presence over vector, struct and variant slots.
% local
% -spec xal_t18a_dflt_vec(any(), string(), integer(), any(), any(), any()) -> any().
xal_t18a_dflt_vec(Ps, Sv, I, Vmap, Smap, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            xal_t18a_dflt_vec(
                al_cdr(Ps),
                Sv,
                al_wrap((I + 1)),
                Vmap,
                Smap,
                xal_t18a_dflt_presence(
                    al_car(Ps),
                    ("(aVecRef " ++ Sv ++ " (AVal.int " ++ al_str(I) ++ "))"),
                    Vmap,
                    Smap,
                    Acc
                )
            )
    end.

%% xal-t18a-dflt-presence over record fields (a nested record's defaults follow its parent field's).
% local
% -spec xal_t18a_dflt_fields(any(), string(), any(), any(), any()) -> any().
xal_t18a_dflt_fields(Fs, Sv, Vmap, Smap, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false ->
            F = al_car(Fs),
            xal_t18a_dflt_fields(
                al_cdr(Fs),
                Sv,
                Vmap,
                Smap,
                case (al_nth(1, F) =:= dflt) of
                    true -> xal_append_fast(Acc, [al_cons(al_nth(2, F), xal_t18a_has(Sv, al_nth(0, F)))]);
                    false -> xal_t18a_dflt_presence(al_nth(3, F), xal_t18a_get(Sv, al_nth(0, F)), Vmap, Smap, Acc)
                end
            )
    end.

%% Synthetic guard carrying an arm's defaults: `(__xt18a_dg (__xt18a_ds d ...) guard)`.
% -spec xal_t18a_dg_p(any()) -> boolean().
xal_t18a_dg_p(G) ->
    ((is_list(G) andalso G =/= []) andalso
        (al_car(G) =:= '__xt18a_dg') andalso
        al_pairp(al_cdr(G)) andalso
        al_pairp(al_car(al_cdr(G))) andalso
        (al_car(al_car(al_cdr(G))) =:= '__xt18a_ds')).

%% Clauses this shard emits itself: the typed-match fallthrough marker and arms carrying defaults.
% -spec xal_t18a_clause_p(any()) -> boolean().
xal_t18a_clause_p(Sr) ->
    case (al_at(Sr, 1) =:= '__xt18a_end') of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(al_at(Sr, 2)) of true -> xal_t18a_dg_p(al_at(Sr, 3)); false -> nil end
    end.

%% A typed match carries the `__xt18a_end` arm.
% -spec xal_t18a_typed_cls_p(any()) -> boolean().
xal_t18a_typed_cls_p(Cls) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Cls)) andalso (al_car(al_car(Cls)) =:= '__xt18a_end')) of
            true -> true;
            false -> xal_t18a_typed_cls_p(al_cdr(Cls))
        end
    end.

%% Prepare a T18a default-carrying match arm as `(cons cond-str-or-nil arm-body)` without recursing on REST.
xal_t18a_prep_clause(Sr, Nf, IntVars, Tenv, Bvars) ->
    Pat = al_at(Sr, 1),
    Guard = al_at(Sr, 3),
    Ds = al_cdr(al_car(al_cdr(Guard))),
    G = al_nth(2, Guard),
    Body = case al_null(al_at(Sr, 4)) of
        true -> [nil];
        false -> al_at(Sr, 4)
    end,
    Vmap = xal_tenv_vmap(Tenv),
    Smap = xal_tenv_smap(Tenv),
    Conds = lists:reverse(xal_aval_pat_conds(Pat, "__xal_m", Vmap, Smap, nil)),
    Bres = xal_aval_pat_binds(Pat, "__xal_m", Vmap, Smap, nil, nil),
    NewBvs = xal_append_fast(al_cdr(Bres), Bvars),
    Iv2 = xal_remove_syms(al_cdr(Bres), IntVars),
    Raw = xal_emit_progn(Body, Nf, Iv2, Tenv, NewBvs),
    Inner = case (G =:= true) of
        true -> Raw;
        false -> ("(if aTruth " ++ xal_emit_expr(G, Nf, Iv2, Tenv, NewBvs) ++ " then " ++ Raw ++ " else __xal_fall ())")
    end,
    Arm = xal_t18a_wrap_dflts(
        xal_t18a_dflt_presence(Pat, "__xal_m", Vmap, Smap, nil),
        Ds,
        xal_aval_wrap_binds_rev(al_car(Bres), Inner),
        Nf,
        IntVars,
        Tenv,
        Bvars
    ),
    al_cons(case (Conds =:= nil orelse Conds =:= []) of
    true -> nil;
    false -> xal_aval_join_pat_conds(Conds)
end, Arm).

%% Emit a shard clause: the fallthrough marker yields `AVal.err "Match failure"`; an arm with defaults tests its
%% pattern, then evaluates each absent default in written order in the scope enclosing the match (an `AVal.err`
%% default is the arm's result, never a fallthrough), then binds, then runs the real guard and the body.
xal_t18a_emit_clause(Sr, Rest, Nf, IntVars, Tenv, Bvars, IsAdt) ->
    case (al_at(Sr, 1) =:= '__xt18a_end') of
        true -> "(AVal.err \"Match failure\")";
        false ->
            Pr = xal_t18a_prep_clause(Sr, Nf, IntVars, Tenv, Bvars),
            Cstr = al_car(Pr),
            Arm = al_cdr(Pr),
            NextStr = xal_emit_match_clauses(Rest, Nf, IntVars, Tenv, Bvars, IsAdt),
            ("(let __xal_fall := fun (_ : Unit) => " ++ NextStr ++ "; " ++ case (Cstr =:= nil orelse Cstr =:= []) of
    true -> Arm;
    false -> xal_match_pat_test_as(Cstr, Arm, NextStr, "__xal_fall ()")
end ++ ")")
    end.

%% Wrap an arm in its defaults, first default outermost: `__xal_t18d<i>` is nil when the key is present (the default
%% is never evaluated) and the default's value otherwise; an `AVal.err` default is returned as the arm's result.
% local
% -spec xal_t18a_wrap_dflts(any(), any(), string(), any(), any(), any(), any()) -> string().
xal_t18a_wrap_dflts(Pres, Ds, Inner, Nf, IntVars, Tenv, Bvars) ->
    case (Pres =:= nil orelse Pres =:= []) of
        true -> Inner;
        false ->
            P = al_car(Pres),
            V = ("__xal_t18d" ++ al_str(al_car(P))),
            ("(let " ++ V ++ " := (if " ++ al_cdr(P) ++ " then AVal.nil else " ++ xal_emit_expr(al_nth(al_car(P), Ds), Nf, IntVars, Tenv, Bvars) ++ "); " ++ "if aIsErr " ++ V ++ " then " ++ V ++ " else " ++ xal_t18a_wrap_dflts(al_cdr(Pres), Ds, Inner, Nf, IntVars, Tenv, Bvars) ++ ")")
    end.

%% Expression heads of the synthetic default carrier (the purity audit walks their arguments as expressions).
% -spec xal_t18a_expr_head_p(any()) -> boolean().
xal_t18a_expr_head_p(Hd) ->
    ((Hd =:= '__xt18a_dg') orelse (Hd =:= '__xt18a_ds')).

%% Keep the elements satisfying `pred`.
% local
xal_t18a_filter(Pred, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(Pred(al_car(Xs))) of
            true -> al_cons(al_car(Xs), xal_t18a_filter(Pred, al_cdr(Xs)));
            false -> xal_t18a_filter(Pred, al_cdr(Xs))
        end
    end.

%% True when some element satisfies `pred`.
% local
% -spec xal_t18a_any_p(any(), any()) -> boolean().
xal_t18a_any_p(Pred, Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(Pred(al_car(Xs))) of
            true -> true;
            false -> xal_t18a_any_p(Pred, al_cdr(Xs))
        end
    end.

%% Untyped map (the pre-pass walks arbitrary source data).
% local
xal_t18a_map(F, Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> al_cons(F(al_car(Xs)), xal_t18a_map(F, al_cdr(Xs)))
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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

