% [Alien pure view (erlang) | 146 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xan_t18a_bform_p/1, xan_t18a_desugar/1, xan_t18a_new_pat_p/1, xan_t18a_ty_class/2, xan_t18a_cm/2, xan_t18a_ty_split/5, xan_t18a_pat_p/1, xan_t18a_vc_match_pat/7, xan_t18a_dg_p/1, xan_t18a_real_guard_p/2, xan_t18a_guard_ests/5, xan_t18a_typed_cls_p/1, xan_t18a_pat_head_p/1, xan_t18a_expr_head_p/1, xan_t18a_t15_arms_p/1, xan_t18a_t15_match/4, xan_t18a_vc_srec/6]).

%% Lowercased name of a non-nil symbol, or "" for anything else.
% local
% -spec xan_t18a_nm(any()) -> string().
xan_t18a_nm(X) ->
    case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
        true -> string:lowercase(al_str(X));
        false -> ""
    end.

%% True for one of the four reserved optional-binding form names.
% -spec xan_t18a_bform_p(any()) -> boolean().
xan_t18a_bform_p(X) ->
    S = xan_t18a_nm(X),
    ((S =:= "if-some") orelse
        (S =:= "when-some") orelse
        (S =:= "if-match") orelse
        (S =:= "when-match")).

%% A bindable variable of a binding form: a name symbol that is not a keyword.
% local
% -spec xan_t18a_var_p(any()) -> boolean().
xan_t18a_var_p(X) ->
    case al_truthy(xan_name_sym_p(X)) of true -> (not al_truthy(xan_t15_kw_p(X))); false -> nil end.

%% Shallow scan for a symbol spelling the reserved `__xt18a_` prefix; quoted data is skipped.
% local
xan_t18a_find_res(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_pairp(al_car(Stk)) of
            true -> case (al_car(al_car(Stk)) =:= quote) of
                true -> xan_t18a_find_res(al_cdr(Stk));
                false -> xan_t18a_find_res([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))])
            end;
            false -> case al_truthy(xan_str_contains_p(xan_t18a_nm(al_car(Stk)), "__xt18a_")) of
                true -> al_car(Stk);
                false -> xan_t18a_find_res(al_cdr(Stk))
            end
        end
    end.

%% Fast path: does the program spell any Wave-T18A head (`record`, `:` or a binding form) outside quoted data?
% local
% -spec xan_t18a_present_p(any()) -> boolean().
xan_t18a_present_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_pairp(al_car(Stk)) of
            true -> case (al_car(al_car(Stk)) =:= quote) of
                true -> xan_t18a_present_p(al_cdr(Stk));
                false -> xan_t18a_present_p([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))])
            end;
            false -> case al_truthy(begin
                S = xan_t18a_nm(al_car(Stk)),
                case (S =:= "record") of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case (S =:= ":") of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                xan_t18a_bform_p(al_car(Stk))
                        end
                end
            end) of
                true -> true;
                false -> xan_t18a_present_p(al_cdr(Stk))
            end
        end
    end.

%% Wave-T18A pre-pass entry: reject reserved spellings, then validate and lower every form.
xan_t18a_desugar(Forms) ->
    Rs = xan_t18a_find_res([Forms]),
    case (not (Rs =:= nil orelse Rs =:= [])) of
        true -> al_cons(nil, ("Reserved verifier name is not allowed in source: " ++ al_str(Rs)));
        false -> case (not al_truthy(xan_t18a_present_p([Forms]))) of
            true -> al_cons(true, xan_t18a_adt_pass(Forms, xan_t18a_variants(Forms, #{})));
            false -> xan_let_ok(
                (fs(xan_t18a_dx_list(Forms, 0, nil)))(),
                al_cons(true, xan_t18a_adt_pass(fs, xan_t18a_variants(fs, #{})))
            )
        end
    end.

%% Rewrite every element of a list at gensym depth `d`.
% local
% -spec xan_t18a_dx_list(any(), integer(), any()) -> any().
xan_t18a_dx_list(Xs, D, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> al_cons(true, xan_append_fast(lists:reverse(Acc), Xs));
        false -> xan_let_ok((e(xan_t18a_dx(al_car(Xs), D)))(), xan_t18a_dx_list(al_cdr(Xs), D, al_cons(e, Acc)))
    end.

%% Name a definition form binds, or nil.
% local
xan_t18a_def_name(E) ->
    case (not al_pairp(al_cdr(E))) of
        true -> nil;
        false -> case al_pairp(al_car(al_cdr(E))) of
            true -> al_car(al_car(al_cdr(E)));
            false -> al_car(al_cdr(E))
        end
    end.

%% Rewrite one expression: binding forms are lowered, `match` arms re-encoded, `case` datums and quoted data kept.
% local
% -spec xan_t18a_dx(any(), integer()) -> any().
xan_t18a_dx(E, D) ->
    case (not ((is_list(E) andalso E =/= []) andalso al_truthy(xan_proper_list_p(E)))) of
        true -> al_cons(true, E);
        false -> case (al_car(E) =:= quote) of
            true -> al_cons(true, E);
            false -> case al_truthy(xan_t18a_bform_p(al_car(E))) of
                true -> xan_let_ok((lo(xan_t18a_lower_bform(E, D)))(), xan_t18a_dx(lo, al_wrap((D + 1))));
                false -> case ((al_truthy(xan_def_head_p(al_car(E))) orelse (al_car(E) =:= defmacro)) andalso
                    al_truthy(xan_t18a_bform_p(xan_t18a_def_name(E)))) of
                    true -> al_cons(nil, ("Cannot redefine builtin/special op '" ++ xan_t18a_nm(xan_t18a_def_name(E)) ++ "'"));
                    false -> case (al_car(E) =:= match) of
                        true -> xan_t18a_dx_match(E, D);
                        false -> case ((al_car(E) =:= 'case') andalso al_pairp(al_cdr(E))) of
                            true -> xan_let_ok(
                                (k(xan_t18a_dx(al_car(al_cdr(E)), D)))(cls(xan_t18a_dx_case(al_cdr(al_cdr(E)), D, nil))),
                                [true | ['case' | al_cons(k, cls)]]
                            );
                            false -> case (al_car(E) =:= '->>') of
                                true -> Bad = xan_t18a_bad_step(al_cdr(E)),
                                case (Bad =:= nil orelse Bad =:= []) of
                                    true -> xan_t18a_dx_list(E, D, nil);
                                    false -> al_cons(nil, ("Invalid ->> step: " ++ format_sexp(Bad)))
                                end;
                                false -> xan_t18a_dx_list(E, D, nil)
                            end
                        end
                    end
                end
            end
        end
    end.

%% `case` clauses: datums verbatim, bodies rewritten.
% local
% -spec xan_t18a_dx_case(any(), integer(), any()) -> any().
xan_t18a_dx_case(Cls, D, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not (al_pairp(al_car(Cls)) andalso al_truthy(xan_proper_list_p(al_car(Cls))))) of
            true -> xan_t18a_dx_case(al_cdr(Cls), D, al_cons(al_car(Cls), Acc));
            false -> xan_let_ok(
                (b(xan_t18a_dx_list(al_cdr(al_car(Cls)), D, nil)))(),
                xan_t18a_dx_case(al_cdr(Cls), D, al_cons(al_cons(al_car(al_car(Cls)), b), Acc))
            )
        end
    end.

%% First `->>` step headed by a binding form (a bad thread head, like every other special form), or nil.
% local
xan_t18a_bad_step(Steps) ->
    case (not (is_list(Steps) andalso Steps =/= [])) of
        true -> nil;
        false -> case (al_truthy(xan_t18a_bform_p(al_car(Steps))) orelse
            (al_pairp(al_car(Steps)) andalso al_truthy(xan_t18a_bform_p(al_car(al_car(Steps)))))) of
            true -> al_car(Steps);
            false -> xan_t18a_bad_step(al_cdr(Steps))
        end
    end.

%% Gensym `__xt18a_g<d>_<i>`: depth-indexed so a nested form never captures an outer one's temporaries.
% local
% -spec xan_t18a_gs(integer(), integer()) -> any().
xan_t18a_gs(D, I) ->
    al_sym(("__xt18a_g" ++ al_str(D) ++ "_" ++ al_str(I))).

%% Validate one binding-list entry `(x e)` or `((x T) e)`.
% local
% -spec xan_t18a_bind_ok_p(any()) -> boolean().
xan_t18a_bind_ok_p(B) ->
    case (is_list(B) andalso B =/= []) of
        true ->
            case al_truthy(xan_proper_list_p(B)) of
                true ->
                    case (xan_proper_list_len(B) =:= 2) of
                        true ->
                            case xan_t18a_var_p(al_car(B)) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_pairp(al_car(B)) of
                                        true ->
                                            case al_truthy(xan_proper_list_p(al_car(B))) of
                                                true ->
                                                    case (xan_proper_list_len(al_car(B)) =:= 2) of
                                                        true ->
                                                            xan_t18a_var_p(al_car(al_car(B)));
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
% -spec xan_t18a_parse_binds(any(), string()) -> any().
xan_t18a_parse_binds(B, Who) ->
    Msg = (Who ++ ": expected (var expr) or ((var expr) ...) with valid variable symbols"),
    case (not ((is_list(B) andalso B =/= []) andalso al_truthy(xan_proper_list_p(B)))) of
        true -> al_cons(nil, Msg);
        false -> case is_atom(al_car(B)) of
            true -> case al_truthy(xan_t18a_bind_ok_p(B)) of
                true -> [true | [B]];
                false -> al_cons(nil, Msg)
            end;
            false -> case al_truthy(xan_list_all_p(fun(X) -> xan_t18a_bind_ok_p(X) end, B)) of
                true -> al_cons(true, B);
                false -> al_cons(nil, Msg)
            end
        end
    end.

%% `(if (null g1) dflt (if (null g2) dflt ... inner))` over a list of gensyms.
% local
xan_t18a_nest(Gs, Dflt, Inner) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> Inner;
        false -> ['if', [null, al_car(Gs)], Dflt, xan_t18a_nest(al_cdr(Gs), Dflt, Inner)]
    end.

%% `let*` binding each user binder (exactly as written, typed or not) to its gensym, matching compiler `xa-mpat-if-some`.
% local
xan_t18a_user_let(Bs, Gs, Body) ->
    ['let*', xan_t18a_zip_binds(Bs, Gs, nil), Body].

%% Pair binders with gensyms: `((lhs1 g1) ...)`.
% local
xan_t18a_zip_binds(Bs, Gs, Acc) ->
    case ((Bs =:= nil orelse Bs =:= []) orelse (Gs =:= nil orelse Gs =:= [])) of
        true -> lists:reverse(Acc);
        false -> xan_t18a_zip_binds(al_cdr(Bs), al_cdr(Gs), al_cons([al_car(al_car(Bs)), al_car(Gs)], Acc))
    end.

%% Lower `(if-some binds then else)`: one else, no capture, every binder re-narrowed before `then` (exact: a later
%% gensym is non-nil only when every earlier one was).
% local
% -spec xan_t18a_lower_some(any(), any(), any(), integer()) -> any().
xan_t18a_lower_some(Bs, Then, Els, D) ->
    Gs = xan_t18a_gens(xan_proper_list_len(Bs), D, 0, nil),
    Inits = xan_t18a_inits_full(Bs, Gs, nil, nil),
    LastG = al_car(lists:reverse(Gs)),
    Body = xan_t18a_nest(lists:reverse(al_cdr(lists:reverse(Gs))), Els, xan_t18a_user_let(Bs, Gs, Then)),
    ['let*', Inits, ['if', [null, LastG], Els, Body]].

%% Gensyms g0 .. g(n-1) at depth `d`.
% local
% -spec xan_t18a_gens(integer(), integer(), integer(), any()) -> any().
xan_t18a_gens(N, D, I, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> xan_t18a_gens(N, D, al_wrap((I + 1)), al_cons(xan_t18a_gs(D, I), Acc))
    end.

%% Initializers with each earlier binder in scope: `(gi (if (null g1) nil ... (let ((b1 g1) ...) ei)))`.
% local
xan_t18a_inits_full(Bs, Gs, Pbs, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Pgs = xan_t18a_taken(Gs, xan_proper_list_len(Pbs)),
            E = al_car(al_cdr(al_car(Bs))),
            Init = case (Pbs =:= nil orelse Pbs =:= []) of
                true -> E;
                false -> xan_t18a_nest(Pgs, nil, xan_t18a_user_let(lists:reverse(Pbs), Pgs, E))
            end,
            xan_t18a_inits_full(
                al_cdr(Bs),
                Gs,
                al_cons(al_car(Bs), Pbs),
                al_cons([al_nth(xan_proper_list_len(Pbs), Gs), Init], Acc)
            )
    end.

%% First `n` elements of a list.
% local
% -spec xan_t18a_taken(any(), integer()) -> any().
xan_t18a_taken(Xs, N) ->
    case ((N =< 0) orelse (not (is_list(Xs) andalso Xs =/= []))) of
        true -> nil;
        false -> al_cons(al_car(Xs), xan_t18a_taken(al_cdr(Xs), al_wrap((N - 1))))
    end.

%% `(progn body ...)` or nil for an empty body.
% local
xan_t18a_progn(Body) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> nil;
        false -> al_cons(progn, Body)
    end.

%% Lower one binding form (contract section 5), with the expander's diagnostics.
% local
% -spec xan_t18a_lower_bform(any(), integer()) -> any().
xan_t18a_lower_bform(E, D) ->
    S = xan_t18a_nm(al_car(E)),
    N = xan_proper_list_len(E),
    case (S =:= "if-some") of
        true -> case (N < 3) of
            true -> al_cons(nil, "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols");
            false -> case (N > 4) of
                true -> al_cons(nil, "if-some: expected at most 1 else expression");
                false -> xan_let_ok(
                    (bs(xan_t18a_parse_binds(al_nth(1, E), "if-some")))(),
                    al_cons(true, xan_t18a_lower_some(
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
                    xan_let_ok(
                        (bs(xan_t18a_parse_binds(al_nth(1, E), "when-some")))(),
                        al_cons(true, xan_t18a_lower_some(bs, xan_t18a_progn(al_cdr(al_cdr(E))), nil, D))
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
                    false -> [true | [match, al_nth(2, E), [al_nth(1, E), xan_t18a_progn(al_cdr(al_cdr(al_cdr(E))))], ['_', nil]]]
                end
            end
        end
    end.

%% Pattern rewrite result: `(vec t pattern defaults)` with defaults in written order, or `(vec nil msg nil)`.
% local
xan_t18a_pr(P, Ds) ->
    al_vec([true, P, Ds]).

%% Failure result of the pattern rewrite.
% local
% -spec xan_t18a_pbad(string()) -> any().
xan_t18a_pbad(Msg) ->
    al_vec([nil, Msg, nil]).

%% The malformed-field diagnostic.
% local
xan_t18a_bad_field(It) ->
    xan_t18a_pbad(("Match error: malformed record field pattern " ++ format_sexp(It) ++ ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)")).

%% The pun / defaulted-binder diagnostic for a `t` or `nil` binder.
% local
% -spec xan_t18a_tnil_err(any(), string(), string()) -> any().
xan_t18a_tnil_err(It, K, Nm) ->
    xan_t18a_pbad(("Match error: record pattern pun " ++ format_sexp(It) ++ " cannot bind " ++ Nm ++ "; write (" ++ K ++ " name)")).

%% `t` or `nil` (also spelled as symbols), the literals that may never bind.
% local
% -spec xan_t18a_tnil_p(any()) -> boolean().
xan_t18a_tnil_p(X) ->
    ((X =:= nil orelse X =:= []) orelse
        (X =:= true) orelse
        (xan_t18a_nm(X) =:= "t") orelse
        (xan_t18a_nm(X) =:= "nil")).

%% Split record items into `(fields . open-p)`, or nil when an `&open` is not last.
% local
xan_t18a_rec_items(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [lists:reverse(Acc)];
        false -> case (xan_t18a_nm(al_car(Xs)) =:= "&open") of
            true -> case al_null(al_cdr(Xs)) of
                true -> al_cons(lists:reverse(Acc), true);
                false -> nil
            end;
            false -> xan_t18a_rec_items(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Parse one field item into `(vec t (key mode sub dflt))` (mode `req`, `opt` or `dflt`), or a failure.
% local
xan_t18a_parse_field(It) ->
    case (not ((is_list(It) andalso It =/= []) andalso al_truthy(xan_proper_list_p(It)))) of
        true -> xan_t18a_bad_field(It);
        false ->
            K = al_car(It),
            Ks = xan_t18a_nm(K),
            N = xan_proper_list_len(It),
            Opt2 = ((N >= 2) andalso (xan_t18a_nm(al_nth(1, It)) =:= ":opt")),
            case (not al_truthy(xan_t15_kw_p(K))) of
                true -> xan_t18a_pbad(("Match error: record pattern key must be a keyword symbol, got " ++ format_sexp(K)));
                false -> case (N =:= 1) of
                    true -> Nm = al_sub(Ks, 1, al_len(Ks)),
                    case ((Nm =:= "t") orelse (Nm =:= "nil")) of
                        true -> xan_t18a_tnil_err(It, Ks, Nm);
                        false -> al_vec([true, [Ks, req, al_sym(Nm), nil], nil])
                    end;
                    false -> case ((N =:= 2) andalso (not al_truthy(Opt2))) of
                        true -> al_vec([true, [Ks, req, al_nth(1, It), nil], nil]);
                        false -> case ((N =:= 3) andalso al_truthy(Opt2)) of
                            true -> al_vec([true, [Ks, opt, al_nth(2, It), nil], nil]);
                            false -> case ((N =:= 4) andalso al_truthy(Opt2)) of
                                true -> X = al_nth(2, It),
                                case al_truthy(xan_t18a_tnil_p(X)) of
                                    true -> xan_t18a_tnil_err(
                                        It,
                                        Ks,
                                        case (X =:= nil orelse X =:= []) of
                                            true -> "nil";
                                            false -> xan_t18a_nm(X)
                                        end
                                    );
                                    false -> case is_atom(X) of
                                        true -> al_vec([true, [Ks, dflt, X, al_nth(3, It)], nil]);
                                        false -> xan_t18a_pbad(("Match error: record pattern default for " ++ Ks ++ " needs a binder or _ (a refutable pattern cannot follow a default)"))
                                    end
                                end;
                                false -> xan_t18a_bad_field(It)
                            end
                        end
                    end
                end
            end
    end.

%% A literal sub-pattern of a record field becomes a class test followed by the literal, the same runtime test,
%% so the model never compares an unvalidated map value against a literal directly.
% local
xan_t18a_lit_lower(P) ->
    case is_list(P) of
        true -> ['__xt18a_ty', [quote, str], P];
        false -> case is_number(P) of
            true -> [
                '__xt18a_ty',
                [
                    quote,
                    case ((P >= xan_fx_min()) andalso (P =< xan_fx_max())) of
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
% -spec xan_t18a_rw_fields(any(), boolean(), any(), any(), any()) -> any().
xan_t18a_rw_fields(Its, Inor, Seen, Ds, Acc) ->
    case (Its =:= nil orelse Its =:= []) of
        true -> al_vec([true, lists:reverse(Acc), Ds]);
        false ->
            Fr = xan_t18a_parse_field(al_car(Its)),
            case al_null(al_at(Fr, 0)) of
                true -> Fr;
                false ->
                    F = al_at(Fr, 1),
                    K = al_nth(0, F),
                    Mode = al_nth(1, F),
                    case maps:is_key(K, Seen) of
                        true -> xan_t18a_pbad(("Match error: duplicate record pattern key " ++ K));
                        false -> case (al_truthy(Inor) andalso (Mode =:= dflt)) of
                            true -> xan_t18a_pbad("Match error: record pattern defaults are not allowed inside an or pattern");
                            false -> case (Mode =:= dflt) of
                                true -> Enc = ['__xt18a_f', [quote, [al_sym(K), dflt, xan_proper_list_len(Ds)]], al_nth(2, F)],
                                xan_t18a_rw_fields(
                                    al_cdr(Its),
                                    Inor,
                                    al_put(Seen, K, true),
                                    xan_append_fast(Ds, [al_nth(3, F)]),
                                    al_cons(Enc, Acc)
                                );
                                false -> Sr = xan_t18a_rw_pat(al_nth(2, F), Inor, Ds),
                                case al_null(al_at(Sr, 0)) of
                                    true -> Sr;
                                    false ->
                                        xan_t18a_rw_fields(
                                            al_cdr(Its),
                                            Inor,
                                            al_put(Seen, K, true),
                                            al_at(Sr, 2),
                                            al_cons(['__xt18a_f', [quote, [al_sym(K), Mode, 0]], xan_t18a_lit_lower(al_at(Sr, 1))], Acc)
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
% -spec xan_t18a_rw_pat(any(), boolean(), any()) -> any().
xan_t18a_rw_pat(P, Inor, Ds) ->
    Hn = case ((is_list(P) andalso P =/= []) andalso al_truthy(xan_proper_list_p(P))) of
        true -> xan_t18a_nm(al_car(P));
        false -> ""
    end,
    case (Hn =:= "") of
        true -> xan_t18a_pr(P, Ds);
        false -> case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit") orelse (Hn =:= "__xan_float")) of
            true -> xan_t18a_pr(P, Ds);
            false -> case (Hn =:= "record") of
                true -> Ir = xan_t18a_rec_items(al_cdr(P), nil),
                case (Ir =:= nil orelse Ir =:= []) of
                    true -> xan_t18a_pbad("Match error: &open must end a record pattern");
                    false ->
                        Fr = xan_t18a_rw_fields(al_car(Ir), Inor, #{}, Ds, nil),
                        case al_null(al_at(Fr, 0)) of
                            true -> Fr;
                            false ->
                                xan_t18a_pr(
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
                    true -> case (not (xan_proper_list_len(P) =:= 3)) of
                        true -> xan_t18a_pbad(("Match error: type pattern expects (: pattern type), got " ++ format_sexp(P)));
                        false ->
                            Sr = xan_t18a_rw_pat(al_nth(1, P), Inor, Ds),
                            case al_null(al_at(Sr, 0)) of
                                true -> Sr;
                                false -> xan_t18a_pr(['__xt18a_ty', [quote, al_nth(2, P)], al_at(Sr, 1)], al_at(Sr, 2))
                            end
                    end;
                    false -> Ar = xan_t18a_rw_pat_list(
                        al_cdr(P),
                        case Inor of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (Hn =:= "or") end,
                        Ds,
                        nil
                    ),
                    case al_null(al_at(Ar, 0)) of
                        true -> Ar;
                        false -> xan_t18a_pr(al_cons(al_car(P), al_at(Ar, 1)), al_at(Ar, 2))
                    end
                end
            end
        end
    end.

%% Rewrite a list of sub-patterns left to right.
% local
% -spec xan_t18a_rw_pat_list(any(), boolean(), any(), any()) -> any().
xan_t18a_rw_pat_list(Ps, Inor, Ds, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_vec([true, lists:reverse(Acc), Ds]);
        false ->
            R = xan_t18a_rw_pat(al_car(Ps), Inor, Ds),
            case al_null(al_at(R, 0)) of
                true -> R;
                false -> xan_t18a_rw_pat_list(al_cdr(Ps), Inor, al_at(R, 2), al_cons(al_at(R, 1), Acc))
            end
    end.

%% Binder-like symbols of a rewritten pattern (every non-head symbol outside quoted data).
% local
xan_t18a_pat_syms(P, Acc) ->
    case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
        true -> al_cons(P, Acc);
        false -> case (not ((is_list(P) andalso P =/= []) andalso al_truthy(xan_proper_list_p(P)))) of
            true -> Acc;
            false -> case (al_car(P) =:= quote) of
                true -> Acc;
                false -> xan_t18a_pat_syms_list(al_cdr(P), Acc)
            end
        end
    end.

%% xan-t18a-pat-syms over a list.
% local
xan_t18a_pat_syms_list(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> xan_t18a_pat_syms_list(al_cdr(Ps), xan_t18a_pat_syms(al_car(Ps), Acc))
    end.

%% First symbol of an expression (outside quoted data) that is in `names`, or nil.
% local
xan_t18a_mentions(Stk, Names) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_pairp(al_car(Stk)) of
            true -> case (al_car(al_car(Stk)) =:= quote) of
                true -> xan_t18a_mentions(al_cdr(Stk), Names);
                false -> xan_t18a_mentions([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Names)
            end;
            false -> case (is_atom(al_car(Stk)) andalso
                (not al_null(al_car(Stk))) andalso
                (not (al_car(Stk) =:= '_')) andalso
                al_truthy(member(al_car(Stk), Names))) of
                true -> al_car(Stk);
                false -> xan_t18a_mentions(al_cdr(Stk), Names)
            end
        end
    end.

%% True for a rewritten record or type pattern head.
% -spec xan_t18a_new_pat_p(any()) -> boolean().
xan_t18a_new_pat_p(P) ->
    ((is_list(P) andalso P =/= []) andalso
        ((al_car(P) =:= '__xt18a_rec') orelse (al_car(P) =:= '__xt18a_ty'))).

%% Rewrite one match clause, returning `(vec t clause typed-p)`: the pattern is re-encoded, the guard and body
%% rewritten, and the arm's defaults moved into a synthetic `:when (__xt18a_dg (__xt18a_ds d ...) guard)`.
% local
% -spec xan_t18a_dx_arm(any(), integer()) -> any().
xan_t18a_dx_arm(Cl, D) ->
    Sr = xan_split_match_clause(Cl),
    case al_null(al_at(Sr, 0)) of
        true -> al_vec([true, Cl, nil]);
        false ->
            Pr = xan_t18a_rw_pat(al_at(Sr, 1), nil, nil),
            case al_null(al_at(Pr, 0)) of
                true -> Pr;
                false ->
                    Ds = al_at(Pr, 2),
                    Hit = xan_t18a_mentions([Ds], xan_t18a_pat_syms(al_at(Pr, 1), nil)),
                    case (not (Hit =:= nil orelse Hit =:= [])) of
                        true -> xan_t18a_pbad(("Unmodelled record pattern default: a default names " ++ al_str(Hit) ++ ", a binder of its own arm (a default sees only the scope enclosing the match)"));
                        false -> xan_t18a_arm_out(al_at(Pr, 1), Ds, Sr, D)
                    end
            end
    end.

%% Rewrite the guard, body and defaults of a clause and assemble it.
% local
% -spec xan_t18a_arm_out(any(), any(), any(), integer()) -> any().
xan_t18a_arm_out(Pat, Ds, Sr, D) ->
    Gr = case al_truthy(al_at(Sr, 2)) of
        true -> xan_t18a_dx(al_at(Sr, 3), D);
        false -> al_cons(true, true)
    end,
    Br = xan_t18a_dx_list(al_at(Sr, 4), D, nil),
    Dr = xan_t18a_dx_list(Ds, D, nil),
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
                    xan_t18a_new_pat_p(Pat)
                ])
            end
        end
    end.

%% Rewrite every arm; a typed match (a top-level record or type arm) gains the `__xt18a_end` arm that models its
%% runtime `Match failure` fallthrough.
% local
% -spec xan_t18a_dx_arms(any(), integer(), boolean(), any()) -> any().
xan_t18a_dx_arms(Cls, D, Typed, Acc) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true ->
            al_cons(true, lists:reverse(case al_truthy(Typed) of
    true -> al_cons(['__xt18a_end', nil], Acc);
    false -> Acc
end));
        false ->
            R = xan_t18a_dx_arm(al_car(Cls), D),
            case al_null(al_at(R, 0)) of
                true -> al_cons(nil, al_at(R, 1));
                false ->
                    xan_t18a_dx_arms(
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
% -spec xan_t18a_dx_match(any(), integer()) -> any().
xan_t18a_dx_match(E, D) ->
    case (not al_pairp(al_cdr(E))) of
        true -> al_cons(true, E);
        false ->
            xan_let_ok(
                (s(xan_t18a_dx(al_car(al_cdr(E)), D)))(cls(xan_t18a_dx_arms(al_cdr(al_cdr(E)), D, nil, nil))),
                [true | [match | al_cons(s, case al_truthy(xan_t18a_typed_cls_p(cls)) of
                    true -> xan_list_map(fun(Cl) -> xan_t18a_lower_top(Cl) end, cls);
                    false -> cls
                end)]]
            )
    end.

%% Variant name -> data type name over every `data` declaration of the program (module bodies included).
% local
xan_t18a_variants(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false -> case (not (al_pairp(al_car(Forms)) andalso al_pairp(al_cdr(al_car(Forms))))) of
            true -> xan_t18a_variants(al_cdr(Forms), Acc);
            false -> case (xan_t18a_nm(al_car(al_car(Forms))) =:= "module") of
                true -> xan_t18a_variants(al_cdr(Forms), xan_t18a_variants(al_cdr(al_cdr(al_car(Forms))), Acc));
                false -> case (xan_t18a_nm(al_car(al_car(Forms))) =:= "data") of
                    true -> Dn = case al_pairp(al_car(al_cdr(al_car(Forms)))) of
                        true -> al_car(al_car(al_cdr(al_car(Forms))));
                        false -> al_car(al_cdr(al_car(Forms)))
                    end,
                    xan_t18a_variants(al_cdr(Forms), xan_t18a_put_variants(al_cdr(al_cdr(al_car(Forms))), Dn, Acc));
                    false -> xan_t18a_variants(al_cdr(Forms), Acc)
                end
            end
        end
    end.

%% Record the variants of one data declaration.
% local
xan_t18a_put_variants(Vs, Dn, Acc) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Acc;
        false -> case al_pairp(al_car(Vs)) of
            true -> xan_t18a_put_variants(al_cdr(Vs), Dn, al_put(Acc, al_car(al_car(Vs)), Dn));
            false -> case is_atom(al_car(Vs)) of
                true -> xan_t18a_put_variants(al_cdr(Vs), Dn, al_put(Acc, al_car(Vs), Dn));
                false -> xan_t18a_put_variants(al_cdr(Vs), Dn, Acc)
            end
        end
    end.

%% Data type of a top-level variant arm pattern, or nil.
% local
xan_t18a_arm_data(Pat, Vars) ->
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
% -spec xan_t18a_adt_typed_p(any(), any()) -> boolean().
xan_t18a_adt_typed_p(Cls, Vars) ->
    Ds = xan_t18a_filter(
        fun(X) -> (not (X =:= nil orelse X =:= [])) end,
        xan_t18a_map(
            fun(Cl) -> case (is_list(Cl) andalso Cl =/= []) of
                    true -> xan_t18a_arm_data(al_car(Cl), Vars);
                    false -> nil
                end end,
            Cls
        )
    ),
    case (not (Ds =:= nil orelse Ds =:= [])) of
        true ->
            case xan_list_any_p(
                fun(Cl_1) -> ((is_list(Cl_1) andalso Cl_1 =/= []) andalso al_null(al_car(Cl_1))) end,
                Cls
            ) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xan_list_any_p(fun(D) -> (not (D =:= al_car(Ds))) end, Ds)
            end;
        false -> nil
    end.

%% Second pass over the rewritten program: matches typed by their variant arms gain the fallthrough arm, and in every
%% typed match a variant arm first tests its data type (so it reads from a value narrowed to that type).
% local
xan_t18a_adt_pass(E, Vars) ->
    case (not ((is_list(E) andalso E =/= []) andalso al_truthy(xan_proper_list_p(E)))) of
        true -> E;
        false -> case (al_car(E) =:= quote) of
            true -> E;
            false -> case ((al_car(E) =:= match) andalso al_pairp(al_cdr(E))) of
                true -> Cls = xan_t18a_map(
                    fun(Cl) -> case (is_list(Cl) andalso Cl =/= []) of
                            true -> al_cons(al_car(Cl), xan_t18a_adt_pass(al_cdr(Cl), Vars));
                            false -> Cl
                        end end,
                    al_cdr(al_cdr(E))
                ),
                Typed = case xan_t18a_typed_cls_p(Cls) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xan_t18a_adt_typed_p(Cls, Vars)
                end,
                Cls2 = case (not al_truthy(Typed)) of
                    true -> Cls;
                    false -> case al_truthy(xan_t18a_typed_cls_p(Cls)) of
                        true -> Cls;
                        false -> xan_append_fast(
                            xan_t18a_map(fun(Cl_1) -> xan_t18a_lower_top(Cl_1) end, Cls),
                            [['__xt18a_end', nil]]
                        )
                    end
                end,
                [match | al_cons(xan_t18a_adt_pass(al_car(al_cdr(E)), Vars), case al_truthy(Typed) of
    true -> xan_t18a_map(fun(Cl_2) -> xan_t18a_wrap_variant(Cl_2, Vars) end, Cls2);
    false -> Cls2
end)];
                false -> xan_t18a_map(fun(X) -> xan_t18a_adt_pass(X, Vars) end, E)
            end
        end
    end.

%% A variant arm of a typed match tests its data type first: `(__xt18a_ty (quote D) pattern)`.
% local
xan_t18a_wrap_variant(Cl, Vars) ->
    D = case (is_list(Cl) andalso Cl =/= []) of
        true -> xan_t18a_arm_data(al_car(Cl), Vars);
        false -> nil
    end,
    case (D =:= nil orelse D =:= []) of
        true -> Cl;
        false -> al_cons(['__xt18a_ty', [quote, D], al_car(Cl)], al_cdr(Cl))
    end.

%% Untyped map (the pre-pass walks arbitrary source data).
% local
xan_t18a_map(F, Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> al_cons(F(al_car(Xs)), xan_t18a_map(F, al_cdr(Xs)))
    end.

%% Lower the literal pattern of one clause (the `__xt18a_end` marker and non-literals are kept).
% local
xan_t18a_lower_top(Cl) ->
    case ((is_list(Cl) andalso Cl =/= []) andalso (not (al_car(Cl) =:= '__xt18a_end'))) of
        true -> al_cons(xan_t18a_lit_lower(al_car(Cl)), al_cdr(Cl));
        false -> Cl
    end.

%% Class of a type pattern's type: `fix` (i64 / fixnum), `int`, `num`, `float`, `str`, `sym`, `bool`, `nilc`,
%% `any`, `list`, `vec`, `map`, `(pk pred kind)` for packed vectors, `(symlit "s")`, `(nom kind)` for a declared
%% 0-arity struct or data type, `(rec kind)` for a structural record, `(opt C)` and `(or C ...)`. Returns
%% `(cons t class)`, or the fail-closed `Unmodelled type pattern <T>` / `Match error: type pattern cannot test <T>`.
xan_t18a_ty_class(Ty, Genv) ->
    case (Ty =:= nil orelse Ty =:= []) of
        true -> al_cons(true, nilc);
        false -> case is_atom(Ty) of
            true -> xan_t18a_ty_class_sym(Ty, Genv);
            false -> case (not ((is_list(Ty) andalso Ty =/= []) andalso al_truthy(xan_proper_list_p(Ty)))) of
                true -> xan_t18a_cannot(Ty);
                false -> xan_t18a_ty_class_form(Ty, Genv)
            end
        end
    end.

%% The fail-closed diagnostic of a type with no model in alien-verify.
% local
xan_t18a_unmod(Ty) ->
    al_cons(nil, ("Unmodelled type pattern " ++ format_sexp(Ty))).

%% The expander's diagnostic for a type with no runtime test.
% local
xan_t18a_cannot(Ty) ->
    al_cons(nil, ("Match error: type pattern cannot test " ++ format_sexp(Ty))).

%% Class of a bare type name.
% local
xan_t18a_ty_class_sym(Ty, Genv) ->
    S = xan_t18a_nm(Ty),
    Tctx = xan_ge_tctx(Genv),
    Tps = case (Tctx =:= nil orelse Tctx =:= []) of
        true -> #{};
        false -> al_at(Tctx, 3)
    end,
    Pk = xan_packed_vec_kind(S),
    case ((S =:= "i64") orelse (S =:= "fixnum")) of
        true -> al_cons(true, fix);
        false -> case ((S =:= "int") orelse (S =:= "integer")) of
            true -> al_cons(true, int);
            false -> case ((S =:= "num") orelse (S =:= "number")) of
                true -> al_cons(true, num);
                false -> case ((S =:= "f64") orelse (S =:= "float")) of
                    true -> al_cons(true, float);
                    false -> case ((S =:= "str") orelse (S =:= "string")) of
                        true -> al_cons(true, str);
                        false -> case ((S =:= "sym") orelse (S =:= "symbol")) of
                            true -> al_cons(true, sym);
                            false -> case ((S =:= "bool") orelse (S =:= "boolean")) of
                                true -> al_cons(true, bool);
                                false -> case ((S =:= "any") orelse (S =:= "val")) of
                                    true -> al_cons(true, any);
                                    false -> case (S =:= "list") of
                                        true -> al_cons(true, list);
                                        false -> case ((S =:= "vec") orelse (S =:= "vector")) of
                                            true -> al_cons(true, vec);
                                            false -> case (S =:= "map") of
                                                true -> al_cons(true, map);
                                                false -> case (not (Pk =:= nil orelse Pk =:= [])) of
                                                    true -> [true | [pk, al_sym((S ++ "p")), Pk]];
                                                    false -> case al_truthy(member(S, ["fn", "function", "slice", "pid", "future", "strbuf", "ext-bytes", "mut-bytes", "pvec"])) of
                                                        true -> xan_t18a_unmod(Ty);
                                                        false -> case ((not (Tps =:= nil orelse Tps =:= [])) andalso maps:is_key(Ty, Tps)) of
                                                            true -> xan_t18a_cannot(Ty);
                                                            false -> xan_t18a_ty_class_named(Ty, Genv)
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

%% Class of a declared name (struct, data, alias): resolve it through the function's type context.
% local
xan_t18a_ty_class_named(Ty, Genv) ->
    case al_null(xan_ge_tctx(Genv)) of
        true -> xan_t18a_cannot(Ty);
        false ->
            Rr = xan_vc_resolve_local_kind(Ty, Genv, nil, "type pattern"),
            case al_null(al_car(Rr)) of
                true -> xan_t18a_cannot(Ty);
                false ->
                    Ex = al_car(al_cdr(Rr)),
                    K = al_cdr(al_cdr(Rr)),
                    case ((is_list(K) andalso K =/= []) andalso
                        (al_car(K) =:= struct) andalso
                        al_null(al_cdr(al_cdr(K)))) of
                        true -> al_cons(true, case al_truthy(xan_str_contains_p(xan_t18a_nm(al_car(al_cdr(K))), xan_t15_rec_pfx())) of
    true -> [rec, K];
    false -> [nom, K]
end);
                        false -> case ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= data) andalso al_null(al_cdr(al_cdr(K)))) of
                            true -> [true | [nom, K]];
                            false -> case ((is_list(K) andalso K =/= []) andalso ((al_car(K) =:= struct) orelse (al_car(K) =:= data))) of
                                true -> xan_t18a_unmod(Ty);
                                false -> case (Ex =:= Ty) of
                                    true -> xan_t18a_cannot(Ty);
                                    false -> xan_t18a_alias_class(Ty, Ex, Genv)
                                end
                            end
                        end
                    end
            end
    end.

%% An alias expands to a structural type: classify the expansion, failing closed on a refined alias (a pattern
%% tests only the base, so its binder may not carry the refinement).
% local
xan_t18a_alias_class(Ty, Ex, Genv) ->
    case ((is_list(Ex) andalso Ex =/= []) andalso (al_car(Ex) =:= '__xan_ref')) of
        true -> xan_t18a_unmod(Ty);
        false ->
            R = xan_t18a_ty_class(Ex, Genv),
            case al_truthy(al_car(R)) of
                true -> R;
                false -> al_cons(nil, al_cdr(R))
            end
    end.

%% Class of a compound type form.
% local
xan_t18a_ty_class_form(Ty, Genv) ->
    S = xan_t18a_nm(al_car(Ty)),
    N = xan_proper_list_len(al_cdr(Ty)),
    case ((S =:= "quote") andalso (N =:= 1) andalso al_truthy(xan_name_sym_p(al_car(al_cdr(Ty))))) of
        true -> [true | [symlit, xan_t18a_nm(al_car(al_cdr(Ty)))]];
        false -> case ((S =:= "quote") andalso (N =:= 1) andalso (al_car(al_cdr(Ty)) =:= true)) of
            true -> [true | [symlit, "t"]];
            false -> case ((S =:= "?") andalso (N =:= 1)) of
                true -> xan_let_ok((c(xan_t18a_ty_class(al_car(al_cdr(Ty)), Genv)))(), [true | [opt, c]]);
                false -> case ((S =:= "or") andalso (N >= 2)) of
                    true -> xan_let_ok((cs(xan_t18a_ty_class_list(al_cdr(Ty), Genv, nil)))(), [true | al_cons('or', cs)]);
                    false -> case ((S =:= "list") andalso (N =:= 1)) of
                        true -> al_cons(true, list);
                        false -> case (((S =:= "vec") andalso (N >= 1)) orelse (S =:= "tuple")) of
                            true -> al_cons(true, vec);
                            false -> case ((S =:= "map") andalso (N =:= 2)) of
                                true -> al_cons(true, map);
                                false -> case ((S =:= "__xan_nom") andalso (N =:= 1)) of
                                    true -> xan_t18a_ty_class_named(al_car(al_cdr(Ty)), Genv);
                                    false -> case al_truthy(member(S, ["fn", "pid", "future", "pvec", "record", "!record", "pair", "values", "__xan_ref"])) of
                                        true -> xan_t18a_unmod(Ty);
                                        false -> case al_truthy(xan_t15_rec_form_p(Ty)) of
                                            true -> xan_t18a_unmod(Ty);
                                            false -> xan_t18a_ty_class_named(Ty, Genv)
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

%% Classes of the members of an `or` type.
% local
xan_t18a_ty_class_list(Tys, Genv, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xan_let_ok(
                (c(xan_t18a_ty_class(al_car(Tys), Genv)))(),
                xan_t18a_ty_class_list(al_cdr(Tys), Genv, al_cons(c, Acc))
            )
    end.

%% Can a value of atomic member kind `m` pass class `c`'s runtime test: `yes` (always), `no` (never) or `maybe`?
xan_t18a_cm(C, M0) ->
    M = case al_truthy(xan_t12_ref_k_p(M0)) of
        true -> xan_t12_ref_k_base(M0);
        false -> M0
    end,
    case (C =:= any) of
        true -> yes;
        false -> case ((M =:= any) orelse
            ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= tparam)) orelse
            al_truthy(xan_utd_p(M))) of
            true -> 'maybe';
            false -> case (is_list(C) andalso C =/= []) of
                true -> xan_t18a_cm_form(C, M);
                false -> xan_t18a_cm_leaf(C, M)
            end
        end
    end.

%% xan-t18a-cm for the scalar and container leaf classes.
% local
xan_t18a_cm_leaf(C, M) ->
    Lst = case (M =:= null) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (M =:= 'empty-list') of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xan_list_kind_p(M) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            ((M =:= pair) orelse ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= pair)))
                    end
            end
    end,
    Nilv = ((M =:= null) orelse (M =:= 'empty-list')),
    case C of
        fix -> case (M =:= int) of
            true -> yes;
            false -> case ((M =:= exint) orelse (M =:= num)) of
                true -> 'maybe';
                false -> no
            end
        end;
        int -> case al_truthy(xan_int_k_p(M)) of
            true -> yes;
            false -> case (M =:= num) of
                true -> 'maybe';
                false -> no
            end
        end;
        num -> case (al_truthy(xan_int_k_p(M)) orelse (M =:= num) orelse (M =:= float)) of
            true -> yes;
            false -> no
        end;
        float -> case (M =:= float) of
            true -> yes;
            false -> case (M =:= num) of
                true -> 'maybe';
                false -> no
            end
        end;
        str -> case (M =:= str) of
            true -> yes;
            false -> no
        end;
        sym -> case ((M =:= sym) orelse al_truthy(xan_t12_symset_k_p(M))) of
            true -> yes;
            false -> case (M =:= bool) of
                true -> 'maybe';
                false -> no
            end
        end;
        bool -> case ((M =:= bool) orelse al_truthy(Nilv)) of
            true -> yes;
            false -> case (al_truthy(Lst) orelse (M =:= sym)) of
                true -> 'maybe';
                false -> case al_truthy(xan_t12_symset_k_p(M)) of
                    true -> case al_truthy(member("t", al_cdr(M))) of
                        true -> 'maybe';
                        false -> no
                    end;
                    false -> no
                end
            end
        end;
        nilc -> case al_truthy(Nilv) of
            true -> yes;
            false -> case ((M =:= bool) orelse al_truthy(Lst)) of
                true -> 'maybe';
                false -> no
            end
        end;
        list -> case al_truthy(Lst) of
            true -> yes;
            false -> case (M =:= bool) of
                true -> 'maybe';
                false -> no
            end
        end;
        vec -> case ((not al_truthy(xan_t18a_rec_kind_p(M))) andalso
            (al_truthy(xan_vec_kind_p(M)) orelse
                al_truthy(xan_tuple_kind_p(M)) orelse
                (M =:= pvec) orelse
                ((is_list(M) andalso M =/= []) andalso
                    ((al_car(M) =:= pvec) orelse (al_car(M) =:= struct) orelse (al_car(M) =:= data))))) of
            true -> yes;
            false -> no
        end;
        map -> case ((M =:= map) orelse
            ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= map)) orelse
            al_truthy(xan_t18a_rec_kind_p(M))) of
            true -> yes;
            false -> no
        end;
        _ -> 'maybe'
    end.

%% True for the struct kind a structural record (Wave-T15 encoding) has.
% local
% -spec xan_t18a_rec_kind_p(any()) -> boolean().
xan_t18a_rec_kind_p(M) ->
    case (is_list(M) andalso M =/= []) of
        true ->
            case (al_car(M) =:= struct) of
                true ->
                    xan_str_contains_p(xan_t18a_nm(al_car(al_cdr(M))), xan_t15_rec_pfx());
                false -> nil
            end;
        false -> nil
    end.

%% xan-t18a-cm for compound classes.
% local
xan_t18a_cm_form(C, M) ->
    Hd = al_car(C),
    case (Hd =:= pk) of
        true -> case (M =:= al_nth(2, C)) of
            true -> yes;
            false -> no
        end;
        false -> case (Hd =:= symlit) of
            true -> case al_truthy(xan_t12_symset_k_p(M)) of
                true -> case al_truthy(member(al_car(al_cdr(C)), al_cdr(M))) of
                    true ->
                        case al_null(al_cdr(al_cdr(M))) of
                            true -> yes;
                            false -> 'maybe'
                        end;
                    false -> no
                end;
                false -> case (M =:= sym) of
                    true -> 'maybe';
                    false -> case (M =:= bool) of
                        true -> case (al_car(al_cdr(C)) =:= "t") of
                            true -> 'maybe';
                            false -> no
                        end;
                        false -> no
                    end
                end
            end;
            false -> case (Hd =:= nom) of
                true -> case (M =:= al_car(al_cdr(C))) of
                    true -> yes;
                    false -> case ((is_list(M) andalso M =/= []) andalso ((al_car(M) =:= struct) orelse (al_car(M) =:= data))) of
                        true -> no;
                        false -> case (al_truthy(xan_vec_kind_p(M)) orelse
                            al_truthy(xan_tuple_kind_p(M)) orelse
                            (M =:= pvec) orelse
                            ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= pvec))) of
                            true -> 'maybe';
                            false -> no
                        end
                    end
                end;
                false -> case (Hd =:= rec) of
                    true -> case (M =:= al_car(al_cdr(C))) of
                        true -> yes;
                        false -> case (al_truthy(xan_t18a_rec_kind_p(M)) orelse
                            (M =:= map) orelse
                            ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= map))) of
                            true -> 'maybe';
                            false -> no
                        end
                    end;
                    false -> case (Hd =:= opt) of
                        true -> xan_t18a_cm_or2(xan_t18a_cm(nilc, M), xan_t18a_cm(al_car(al_cdr(C)), M));
                        false -> xan_t18a_cm_or(al_cdr(C), M, no)
                    end
                end
            end
        end
    end.

%% Join of two verdicts (a value passes `(? C)` when it passes `nilc` or `C`): yes if either is yes, no if both are.
% local
xan_t18a_cm_or2(A, B) ->
    case ((A =:= yes) orelse (B =:= yes)) of
        true -> yes;
        false -> case ((A =:= 'maybe') orelse (B =:= 'maybe')) of
            true -> 'maybe';
            false -> no
        end
    end.

%% Join of the member verdicts of an `or` class: yes if any part says yes, no if all say no.
% local
xan_t18a_cm_or(Cs, M, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Acc;
        false ->
            R = xan_t18a_cm(al_car(Cs), M),
            case (R =:= yes) of
                true -> yes;
                false -> case (R =:= 'maybe') of
                    true -> xan_t18a_cm_or(al_cdr(Cs), M, 'maybe');
                    false -> xan_t18a_cm_or(al_cdr(Cs), M, Acc)
                end
            end
    end.

%% Natural kind of a value that passed class `c`'s runtime test when its static kind says nothing, or nil.
% local
xan_t18a_nat_kind(C) ->
    case (is_list(C) andalso C =/= []) of
        true -> case al_car(C) of
            pk -> al_nth(2, C);
            symlit -> ['symset-inf' | [al_car(al_cdr(C))]];
            opt -> K = xan_t18a_nat_kind(al_car(al_cdr(C))),
            case (K =:= nil orelse K =:= []) of
                true -> nil;
                false -> xan_make_union_kind([null, K])
            end;
            'or' -> Ks = xan_list_map(fun(X) -> xan_t18a_nat_kind(X) end, al_cdr(C)),
            case al_truthy(member(nil, Ks)) of
                true -> nil;
                false -> xan_make_union_kind(Ks)
            end;
            _ -> nil
        end;
        false -> case C of
            fix -> int;
            int -> exint;
            num -> num;
            float -> float;
            str -> str;
            sym -> sym;
            bool -> bool;
            nilc -> null;
            list -> list;
            vec -> vec;
            map -> map;
            _ -> nil
        end
    end.

%% Atomic member kinds of a scrutinee kind with refinement views stripped to their runtime base.
% local
xan_t18a_members(K) ->
    xan_list_map(
        fun(M) -> case al_truthy(xan_t12_ref_k_p(M)) of
                true -> xan_t12_ref_k_base(M);
                false -> M
            end end,
        xan_kind_atomic_members(K)
    ).

%% Runtime view of a scrutinee kind: an unvalidated value may hold anything (`any`); refinements are stripped.
% local
xan_t18a_base(Sk0) ->
    case al_truthy(xan_utd_p(Sk0)) of
        true -> any;
        false -> xan_make_union_kind(xan_t18a_members(Sk0))
    end.

%% Split one state on a 1-argument runtime predicate, pruning dead states: `(cons t (vec true-sts false-sts))`.
% local
xan_t18a_pred_split(Op, Sv, K, St) ->
    Sp = xan_vc_split_type_pred_one(Op, Sv, K, St),
    xan_let_ok(
        (tp(xan_vc_prune_states(al_car(Sp), nil)))(fp(xan_vc_prune_states(al_cdr(Sp), nil))),
        al_cons(true, al_vec([tp, fp]))
    ).

%% Split one state on `fixnump`: the true side is an exact integer inside [-2^60, 2^60-1] (the range itself is
%% attached to the narrowed binder); neither side is pruned by kind, as `fixnump` refines `numberp`.
% local
xan_t18a_fix_split(Sv, St) ->
    Root = xan_vc_narrow_root_vid(Sv, al_at(St, 1)),
    Ar = xan_st_app(St, "pred:fixnump", al_cons(pred, fixnump), [Root], bool),
    TSt = xan_st_assert_val_tag_eq(xan_st_add_tne(al_cdr(Ar), al_car(Ar), xan_st_false_id()), Root, 1),
    FSt = xan_st_add_teq(al_cdr(Ar), al_car(Ar), xan_st_false_id()),
    xan_let_ok(
        (tp(xan_vc_prune_states([TSt], nil)))(fp(xan_vc_prune_states([FSt], nil))),
        al_cons(true, al_vec([tp, fp]))
    ).

%% Split one state on identity with a symbol literal (`t` is the canonical true term).
% local
% -spec xan_t18a_eq_split(any(), string(), any()) -> any().
xan_t18a_eq_split(Sv, S, St) ->
    Lr = case (S =:= "t") of
        true -> al_cons(xan_st_true_id(), St);
        false -> xan_st_lit(St, al_sym(S), sym)
    end,
    S1 = al_cdr(Lr),
    xan_let_ok(
        (tp(xan_vc_prune_states([xan_st_add_teq(S1, Sv, al_car(Lr))], nil)))(fp(xan_vc_prune_states([xan_st_add_tne(S1, Sv, al_car(Lr))], nil))),
        al_cons(true, al_vec([tp, fp]))
    ).

%% Split every state of a list by class `c`, accumulating both sides.
% local
xan_t18a_split_sts(C, Ty, Sv, K, Sts, Tacc, Facc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> al_cons(true, al_vec([Tacc, Facc]));
        false ->
            xan_let_ok(
                (r(xan_t18a_cls_split(C, Ty, Sv, K, al_car(Sts))))(),
                xan_t18a_split_sts(
                    C,
                    Ty,
                    Sv,
                    K,
                    al_cdr(Sts),
                    xan_append_fast(Tacc, al_at(r, 0)),
                    xan_append_fast(Facc, al_at(r, 1))
                )
            )
    end.

%% Two-step split: `c1` first, then `c2` on the states `c1` rejected (bool, list, num, `(? T)`).
% local
xan_t18a_split2(C1, C2, Ty, Sv, K, St) ->
    xan_let_ok(
        (r1(xan_t18a_cls_split(C1, Ty, Sv, K, St)))(r2(xan_t18a_split_sts(C2, Ty, Sv, K, al_at(r1, 1), nil, nil))),
        al_cons(true, al_vec([xan_append_fast(al_at(r1, 0), al_at(r2, 0)), al_at(r2, 1)]))
    ).

%% Sequential split over the parts of an `or` class.
% local
xan_t18a_split_or(Cs, Ty, Sv, K, Sts, Tacc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> al_cons(true, al_vec([Tacc, Sts]));
        false ->
            xan_let_ok(
                (r(xan_t18a_split_sts(al_car(Cs), Ty, Sv, K, Sts, nil, nil)))(),
                xan_t18a_split_or(al_cdr(Cs), Ty, Sv, K, al_at(r, 1), xan_append_fast(Tacc, al_at(r, 0)))
            )
    end.

%% Runtime split of one state by the exact runtime test of class `c` (contract section 3).
% local
xan_t18a_cls_split(C, Ty, Sv, K, St) ->
    case (C =:= any) of
        true -> al_cons(true, al_vec([[St], nil]));
        false -> case (C =:= fix) of
            true -> xan_t18a_fix_split(Sv, St);
            false -> case (is_list(C) andalso C =/= []) of
                true -> case al_car(C) of
                    pk -> xan_t18a_pred_split(al_nth(1, C), Sv, K, St);
                    symlit -> xan_t18a_eq_split(Sv, al_car(al_cdr(C)), St);
                    opt -> xan_t18a_split2(nilc, al_car(al_cdr(C)), Ty, Sv, K, St);
                    'or' -> xan_t18a_split_or(al_cdr(C), Ty, Sv, K, [St], nil);
                    _ -> al_cons(nil, ("Unmodelled type pattern " ++ format_sexp(Ty) ++ " against a value of kind " ++ al_str(K)))
                end;
                false -> case C of
                    int -> xan_t18a_pred_split(numberp, Sv, K, St);
                    float -> xan_t18a_pred_split(f64p, Sv, K, St);
                    str -> xan_t18a_pred_split(stringp, Sv, K, St);
                    sym -> xan_t18a_pred_split(symbolp, Sv, K, St);
                    nilc -> xan_t18a_pred_split(null, Sv, K, St);
                    vec -> xan_t18a_pred_split(vecp, Sv, K, St);
                    map -> xan_t18a_pred_split(mapp, Sv, K, St);
                    list -> xan_t18a_split2(nilc, [pk, pairp, pair], Ty, Sv, K, St);
                    bool -> xan_t18a_split2(nilc, [symlit, "t"], Ty, Sv, K, St);
                    num -> xan_t18a_split2(int, float, Ty, Sv, K, St);
                    _ -> al_cons(nil, ("Unmodelled type pattern " ++ format_sexp(Ty)))
                end
            end
        end
    end.

%% Runtime predicates whose kind-level verdicts can decide a union exactly.
% local
xan_t18a_preds() ->
    [
        numberp,
        stringp,
        f64p,
        symbolp,
        null,
        pairp,
        vecp,
        mapp,
        pvecp,
        'i64-vecp',
        'i32-vecp',
        'u8-vecp',
        'f32-vecp',
        'f64-vecp',
        pidp,
        slicep,
        strbufp,
        'ext-bytes-p',
        'mut-bytes-p',
        functionp
    ].

%% Does `(op v)` with polarity `pol` select exactly the `yes` members (no member undecided either way)?
% local
% -spec xan_t18a_exact_p(any(), boolean(), any(), any()) -> boolean().
xan_t18a_exact_p(Op, Pol, Ms, Vs) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false -> case (al_car(Vs) =:= 'maybe') of
            true -> nil;
            false -> P = xan_pred_kind_match(Op, al_car(Ms)),
            Want = case al_truthy(Pol) of
                true -> (al_car(Vs) =:= yes);
                false -> (al_car(Vs) =:= no)
            end,
            case (not (P =:= 'maybe')) of
                true ->
                    case ((P =:= yes) =:= Want) of
                        true ->
                            xan_t18a_exact_p(Op, Pol, al_cdr(Ms), al_cdr(Vs));
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% First `(op . pol)` deciding the member verdicts exactly, or nil.
% local
xan_t18a_find_pred(Ops, Ms, Vs) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false -> case al_truthy(xan_t18a_exact_p(al_car(Ops), true, Ms, Vs)) of
            true -> al_cons(al_car(Ops), true);
            false -> case al_truthy(xan_t18a_exact_p(al_car(Ops), nil, Ms, Vs)) of
                true -> [al_car(Ops)];
                false -> xan_t18a_find_pred(al_cdr(Ops), Ms, Vs)
            end
        end
    end.

%% Members whose verdict is `yes`.
% local
xan_t18a_yes_members(Ms, Vs, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Vs) =:= yes) of
            true -> xan_t18a_yes_members(al_cdr(Ms), al_cdr(Vs), al_cons(al_car(Ms), Acc));
            false -> xan_t18a_yes_members(al_cdr(Ms), al_cdr(Vs), Acc)
        end
    end.

%% The binder value of a state that passed a test, at kind `k`: a `union-narrow` view of the scrutinee's root
%% term (so later narrowing peels it), carrying the fixnum range when `k` is `int`.
% local
xan_t18a_narrow(Sv, K, St) ->
    case (K =:= null) of
        true -> al_vec([Sv, null, St]);
        false ->
            Root = xan_vc_narrow_root_vid(Sv, al_at(St, 1)),
            Ur = xan_st_app(St, ("union-narrow:" ++ al_str(K)), al_cons('union-narrow', K), [Root], K),
            S2 = case (K =:= int) of
                true -> xan_st_assume_range(al_cdr(Ur), al_car(Ur), xan_fx_min(), xan_fx_max());
                false -> al_cdr(Ur)
            end,
            al_vec([al_car(Ur), K, S2])
    end.

%% Narrowed binder values for every matched state.
% local
xan_t18a_narrow_all(Sv, K, Sts, Acc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> lists:reverse(Acc);
        false -> xan_t18a_narrow_all(Sv, K, al_cdr(Sts), al_cons(xan_t18a_narrow(Sv, K, al_car(Sts)), Acc))
    end.

%% Split one state by type pattern class `c`: `(cons t (vec matched-values fall-states))` where each matched
%% value is `(vec vid kind st)`. Static kinds decide what they can; an exact predicate narrows a union; anything
%% else runs the class's own runtime test and gives the binder the class's natural kind.
xan_t18a_ty_split(C, Ty, Sv, Sk0, St) ->
    Base = xan_t18a_base(Sk0),
    Ms = xan_t18a_members(Base),
    Vs = xan_list_map(fun(M) -> xan_t18a_cm(C, M) end, Ms),
    case al_truthy(xan_list_all_p(fun(V) -> (V =:= yes) end, Vs)) of
        true -> al_cons(true, al_vec([[al_vec([Sv, Sk0, St])], nil]));
        false -> case al_truthy(xan_list_all_p(fun(V_1) -> (V_1 =:= no) end, Vs)) of
            true -> al_cons(true, al_vec([nil, [St]]));
            false -> case al_truthy(xan_list_any_p(fun(M_1) -> xan_t18a_rec_kind_p(M_1) end, Ms)) of
                true -> al_cons(nil, ("Unmodelled type pattern " ++ format_sexp(Ty) ++ " against a value of kind " ++ al_str(Base) ++ " (structural record member)"));
                false -> Fp = xan_t18a_find_pred(xan_t18a_preds(), Ms, Vs),
                case (not (Fp =:= nil orelse Fp =:= [])) of
                    true -> xan_t18a_ty_split_pred(
                        al_car(Fp),
                        al_cdr(Fp),
                        Sv,
                        Base,
                        xan_make_union_kind(xan_t18a_yes_members(Ms, Vs, nil)),
                        St
                    );
                    false -> case al_truthy(xan_t18a_nominal_members_p(Ms, Vs)) of
                        true -> xan_t18a_member_split(Sv, Ms, Vs, St);
                        false -> xan_t18a_ty_split_cls(C, Ty, Sv, Base, St)
                    end
                end
            end
        end
    end.

%% Members that are pairwise-disjoint runtime classes decided by the verdicts: distinct struct / data types and nil.
% local
% -spec xan_t18a_nominal_members_p(any(), any()) -> boolean().
xan_t18a_nominal_members_p(Ms, Vs) ->
    case al_truthy(xan_list_all_p(fun(V) -> (not (V =:= 'maybe')) end, Vs)) of
        true ->
            xan_list_all_p(
                fun(M) -> ((M =:= null) orelse
                        ((is_list(M) andalso M =/= []) andalso
                            ((al_car(M) =:= struct) orelse (al_car(M) =:= data)) andalso
                            al_null(al_cdr(al_cdr(M))) andalso
                            (not al_truthy(xan_t18a_rec_kind_p(M))))) end,
                Ms
            );
        false -> nil
    end.

%% Case split on which member a value of a union of disjoint nominal types holds: a member-index term keyed by the
%% exact member list (a value holds exactly one of them), so a later test of the same scrutinee closes the split.
% local
xan_t18a_member_split(Sv, Ms, Vs, St) ->
    Root = xan_vc_narrow_root_vid(Sv, al_at(St, 1)),
    Ir = xan_st_app(St, ("t18a-member:" ++ format_sexp(Ms)), 't18a-member', [Root], int),
    xan_t18a_member_states(Sv, al_car(Ir), Ms, Vs, 0, al_cdr(Ir), nil, nil).

%% One state per member: matched members bind the value narrowed to that member, the others fall through.
% local
% -spec xan_t18a_member_states(any(), integer(), any(), any(), integer(), any(), any(), any()) -> any().
xan_t18a_member_states(Sv, Mid, Ms, Vs, I, St, Macc, Facc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true ->
            xan_let_ok(
                (fp(xan_vc_prune_states(lists:reverse(Facc), nil)))(),
                al_cons(true, al_vec([lists:reverse(Macc), fp]))
            );
        false ->
            Si = xan_st_add_eq_int(St, xan_lin_add(xan_lin_var(Mid), xan_lin_const((0 - I)))),
            xan_let_ok(
                (pr(xan_vc_prune_states([Si], nil)))(),
                case (pr =:= nil orelse pr =:= []) of
                    true -> xan_t18a_member_states(Sv, Mid, al_cdr(Ms), al_cdr(Vs), al_wrap((I + 1)), St, Macc, Facc);
                    false -> case (al_car(Vs) =:= yes) of
                        true -> xan_t18a_member_states(
                            Sv,
                            Mid,
                            al_cdr(Ms),
                            al_cdr(Vs),
                            al_wrap((I + 1)),
                            St,
                            al_cons(xan_t18a_narrow(Sv, al_car(Ms), al_car(pr)), Macc),
                            Facc
                        );
                        false -> xan_t18a_member_states(
                            Sv,
                            Mid,
                            al_cdr(Ms),
                            al_cdr(Vs),
                            al_wrap((I + 1)),
                            St,
                            Macc,
                            al_cons(al_car(pr), Facc)
                        )
                    end
                end
            )
    end.

%% Exact-predicate split: the matched side narrows to the `yes` members (an unchecked `bool` stays unvalidated);
%% the rejected side is case-split on the runtime tags of the `no` members, so later arms can close it.
% local
% -spec xan_t18a_ty_split_pred(any(), boolean(), any(), any(), any(), any()) -> any().
xan_t18a_ty_split_pred(Op, Pol, Sv, Base, Nk, St) ->
    xan_let_ok(
        (r(xan_t18a_pred_split(Op, Sv, Base, St)))(),
        begin
            Ms = case al_truthy(Pol) of
                true -> al_at(r, 0);
                false -> al_at(r, 1)
            end,
            Fs = case al_truthy(Pol) of
                true -> al_at(r, 1);
                false -> al_at(r, 0)
            end,
            K = case al_truthy(xan_bool_or_opt_bool_p(Nk)) of
                true -> xan_utd_kind(Nk);
                false -> Nk
            end,
            Tags = xan_t18a_no_tags(
                xan_t18a_members(Base),
                xan_list_map(fun(M) -> xan_t18a_cm_or_yes(Op, Pol, M) end, xan_t18a_members(Base)),
                nil
            ),
            xan_let_ok(
                (fs2(
                    case (Tags =:= nil orelse Tags =:= []) of
                        true -> al_cons(true, Fs);
                        false -> xan_t18a_tag_split(Sv, Fs, Tags, nil)
                    end
                ))(),
                al_cons(true, al_vec([xan_t18a_narrow_all(Sv, K, Ms, nil), fs2]))
            )
        end
    ).

%% Membership of `m` on the rejected side of `(op v)` with polarity `pol`: `no` when the predicate selects it.
% local
% -spec xan_t18a_cm_or_yes(any(), boolean(), any()) -> any().
xan_t18a_cm_or_yes(Op, Pol, M) ->
    P = (xan_pred_kind_match(Op, M) =:= yes),
    case (P =:= Pol) of
        true -> yes;
        false -> no
    end.

%% Distinct runtime tags of the rejected members, or nil when one has none (then no case split is made).
% local
xan_t18a_no_tags(Ms, Vs, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Vs) =:= yes) of
            true -> xan_t18a_no_tags(al_cdr(Ms), al_cdr(Vs), Acc);
            false -> Tg = xan_kind_disjoint_tag(al_car(Ms)),
            case (Tg =:= nil orelse Tg =:= []) of
                true -> nil;
                false -> case al_truthy(member(Tg, Acc)) of
                    true -> xan_t18a_no_tags(al_cdr(Ms), al_cdr(Vs), Acc);
                    false -> xan_t18a_no_tags(al_cdr(Ms), al_cdr(Vs), al_cons(Tg, Acc))
                end
            end
        end
    end.

%% One state per possible runtime tag of the value (a validated union holds one of its members' tags).
% local
xan_t18a_tag_split(Sv, Sts, Tags, Acc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> xan_vc_prune_states(lists:reverse(Acc), nil);
        false ->
            Root = xan_vc_narrow_root_vid(Sv, al_at(al_car(Sts), 1)),
            xan_t18a_tag_split(
                Sv,
                al_cdr(Sts),
                Tags,
                xan_rev_append(
                    xan_list_map(fun(Tg) -> xan_st_assert_val_tag_eq(al_car(Sts), Root, Tg) end, Tags),
                    Acc
                )
            )
    end.

%% Class-test split: the matched side gets the class's natural kind (its runtime test establishes it).
% local
xan_t18a_ty_split_cls(C, Ty, Sv, Base, St) ->
    Nk = xan_t18a_nat_kind(C),
    case (Nk =:= nil orelse Nk =:= []) of
        true -> al_cons(nil, ("Unmodelled type pattern " ++ format_sexp(Ty) ++ " against a value of kind " ++ al_str(Base)));
        false ->
            xan_let_ok(
                (r(xan_t18a_cls_split(C, Ty, Sv, Base, St)))(),
                al_cons(true, al_vec([
                    xan_t18a_same_int(Sv, Base, xan_t18a_narrow_all(Sv, Nk, al_at(r, 0), nil), nil),
                    al_at(r, 1)
                ]))
            )
    end.

%% A fixnum view of an exact-integer scrutinee equals it (LIA), as the `fixnump` narrowing of a typed `if` does.
% local
xan_t18a_same_int(Sv, Base, Brs, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((al_at(al_car(Brs), 1) =:= int) andalso al_truthy(xan_int_k_p(Base))) of
            true -> B = al_car(Brs),
            xan_t18a_same_int(
                Sv,
                Base,
                al_cdr(Brs),
                al_cons(al_vec([
                    al_at(B, 0),
                    int,
                    xan_st_add_eq_int(al_at(B, 2), xan_lin_add(xan_lin_var(al_at(B, 0)), xan_lin_var_c(Sv, -1)))
                ]), Acc)
            );
            false -> xan_t18a_same_int(Sv, Base, al_cdr(Brs), al_cons(al_car(Brs), Acc))
        end
    end.

%% Value kind of a map kind (`any` for a bare `map`).
% local
xan_t18a_map_vk(K) ->
    case ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= map) andalso al_pairp(al_cdr(K))) of
        true -> al_cdr(al_cdr(K));
        false -> any
    end.

%% True for a bare or parameterized map kind.
% local
% -spec xan_t18a_map_k_p(any()) -> boolean().
xan_t18a_map_k_p(K) ->
    ((K =:= map) orelse ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= map))).

%% Map views of a scrutinee: `(cons t (vec rows fall-states))`, each row `(vec map-term value-kind st)`. A value
%% that may not be a map is split on `mapp` first; a structural record (struct-encoded) fails closed.
% local
xan_t18a_map_view(Sv, Sk0, St) ->
    Base = xan_t18a_base(Sk0),
    Ms = xan_t18a_members(Base),
    Maps = xan_t18a_filter(fun(M) -> xan_t18a_map_k_p(M) end, Ms),
    Anyp = xan_list_any_p(fun(M_1) -> xan_t18a_opaque_p(M_1) end, Ms),
    case al_truthy(xan_t18a_map_k_p(Base)) of
        true -> al_cons(true, al_vec([[al_vec([Sv, xan_t18a_map_vk(Base), St])], nil]));
        false -> case al_truthy(xan_list_any_p(fun(M_2) -> xan_t18a_rec_kind_p(M_2) end, Ms)) of
            true -> al_cons(nil, ("Unmodelled record pattern on a structural record value of kind " ++ al_str(Base) ++ " (alien-verify models record patterns over map values)"));
            false -> case ((Maps =:= nil orelse Maps =:= []) andalso (not al_truthy(Anyp))) of
                true -> al_cons(true, al_vec([nil, [St]]));
                false -> Mk = case ((not al_truthy(Anyp)) andalso al_null(al_cdr(Maps))) of
                    true -> al_car(Maps);
                    false -> map
                end,
                xan_let_ok(
                    (r(xan_t18a_pred_split(mapp, Sv, Base, St)))(),
                    al_cons(true, al_vec([
                        xan_list_map(
                            fun(B) -> al_vec([al_at(B, 0), xan_t18a_map_vk(Mk), al_at(B, 2)]) end,
                            xan_t18a_narrow_all(Sv, Mk, al_at(r, 0), nil)
                        ),
                        al_at(r, 1)
                    ]))
                )
            end
        end
    end.

%% Keep the elements satisfying `pred`.
% local
xan_t18a_filter(Pred, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(Pred(al_car(Xs))) of
            true -> al_cons(al_car(Xs), xan_t18a_filter(Pred, al_cdr(Xs)));
            false -> xan_t18a_filter(Pred, al_cdr(Xs))
        end
    end.

%% A member kind that says nothing about the runtime value (`any`, a type parameter or an unvalidated kind).
% local
% -spec xan_t18a_opaque_p(any()) -> boolean().
xan_t18a_opaque_p(M) ->
    case (M =:= any) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= tparam)) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xan_utd_p(M)
            end
    end.

%% Match a sub-pattern against one value on one state (field values are never trusted invariant carriers).
% local
xan_t18a_sub(P, Vid, K, Env, St, Genv) ->
    xan_vc_match_arm_sts(P, Vid, K, Env, [St], Genv, nil, nil, nil, nil).

%% Pending defaults of an arm, in written order, under a reserved environment key.
% local
xan_t18a_pend_key() ->
    '__xt18a_pend'.

%% Rows `(vec env st present-count)` from matched `(env . st)` pairs.
% local
% -spec xan_t18a_rows(any(), integer(), any()) -> any().
xan_t18a_rows(Ests, Cnt, Acc) ->
    case (Ests =:= nil orelse Ests =:= []) of
        true -> Acc;
        false ->
            xan_t18a_rows(
                al_cdr(Ests),
                Cnt,
                al_cons(al_vec([al_car(al_car(Ests)), al_cdr(al_car(Ests)), Cnt]), Acc)
            )
    end.

%% One field on one row: probe presence (`map-has`, the same term user code reads) and the value, then apply the
%% field's mode. Returns `(cons t (vec rows fall-states))`.
% local
% -spec xan_t18a_field_row(any(), any(), integer(), any(), any(), any(), any(), any()) -> any().
xan_t18a_field_row(K, Mode, Idx, Sub, Mid, Vk, Row, Genv) ->
    Env = al_at(Row, 0),
    Cnt = al_at(Row, 2),
    Kr = xan_st_lit(al_at(Row, 1), K, sym),
    Hr = xan_st_app(al_cdr(Kr), "map-has", 'map-has', [Mid, al_car(Kr)], bool),
    Vr = xan_st_app(al_cdr(Hr), "t18a-map-get", 't18a-map-get', [Mid, al_car(Kr)], Vk),
    S0 = al_cdr(Vr),
    Uk = xan_utd_kind(Vk),
    xan_let_ok(
        (ps(xan_vc_prune_states([xan_st_add_tne(S0, al_car(Hr), xan_st_false_id())], nil)))(as(xan_vc_prune_states([xan_st_add_teq(S0, al_car(Hr), xan_st_false_id())], nil))),
        case (Mode =:= dflt) of
            true -> al_cons(true, al_vec([
            xan_append_fast(
                xan_list_map(
                    fun(S) -> al_vec([
                            case (Sub =:= '_') of
                                true -> Env;
                                false -> al_put(Env, Sub, al_cons(al_car(Vr), Uk))
                            end,
                            S,
                            al_wrap((Cnt + 1))
                        ]) end,
                    ps
                ),
                xan_list_map(
                    fun(S_1) -> al_vec([
                            al_put(Env, xan_t18a_pend_key(), xan_append_fast(al_map_get_or(Env, xan_t18a_pend_key(), nil), [al_cons(Sub, Idx)])),
                            S_1,
                            Cnt
                        ]) end,
                    as
                )
            ),
            nil
        ]));
            false -> xan_t18a_field_sub(Mode, Sub, al_car(Vr), Uk, Env, Cnt, ps, as, Genv)
        end
    ).

%% Required / optional field: the sub-pattern runs on the present value; an absent optional key matches it
%% against nil, an absent required key falls through.
% local
% -spec xan_t18a_field_sub(any(), any(), any(), any(), any(), integer(), any(), any(), any()) -> any().
xan_t18a_field_sub(Mode, Sub, Vid, Uk, Env, Cnt, Ps, As, Genv) ->
    xan_let_ok(
        (pr(
            case (Ps =:= nil orelse Ps =:= []) of
                true -> al_cons(true, al_vec([nil, nil]));
                false -> xan_t18a_sub(Sub, Vid, Uk, Env, al_car(Ps), Genv)
            end
        ))(ar(
            case ((As =:= nil orelse As =:= []) orelse (Mode =:= req)) of
                true -> al_cons(true, al_vec([nil, nil]));
                false -> xan_t18a_sub(Sub, xan_st_false_id(), null, Env, al_car(As), Genv)
            end
        )),
        al_cons(true, al_vec([
            xan_t18a_rows(al_at(ar, 0), Cnt, xan_t18a_rows(al_at(pr, 0), al_wrap((Cnt + 1)), nil)),
            xan_append_fast(
                al_at(pr, 1),
                xan_append_fast(
                    al_at(ar, 1),
                    case (Mode =:= req) of
                        true -> As;
                        false -> nil
                    end
                )
            )
        ]))
    ).

%% Apply one field to every row.
% local
xan_t18a_field_rows(F, Mid, Vk, Rows, Genv, Racc, Facc) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> al_cons(true, al_vec([Racc, Facc]));
        false ->
            Spec = al_car(al_cdr(al_car(al_cdr(F)))),
            xan_let_ok(
                (r(
                    xan_t18a_field_row(
                        al_nth(0, Spec),
                        al_nth(1, Spec),
                        al_nth(2, Spec),
                        al_nth(2, F),
                        Mid,
                        Vk,
                        al_car(Rows),
                        Genv
                    )
                ))(),
                xan_t18a_field_rows(
                    F,
                    Mid,
                    Vk,
                    al_cdr(Rows),
                    Genv,
                    xan_append_fast(Racc, al_at(r, 0)),
                    xan_append_fast(Facc, al_at(r, 1))
                )
            )
    end.

%% Apply the fields in written order (a nested record's probes run only on rows where its parent field matched).
% local
xan_t18a_fields(Fs, Mid, Vk, Rows, Genv, Facc) ->
    case ((Fs =:= nil orelse Fs =:= []) orelse (Rows =:= nil orelse Rows =:= [])) of
        true -> al_cons(true, al_vec([Rows, Facc]));
        false ->
            xan_let_ok(
                (r(xan_t18a_field_rows(al_car(Fs), Mid, Vk, Rows, Genv, nil, nil)))(),
                xan_t18a_fields(al_cdr(Fs), Mid, Vk, al_at(r, 0), Genv, xan_append_fast(Facc, al_at(r, 1)))
            )
    end.

%% Number of distinct literal keys a state's hypotheses prove present in map term `mid` (`map-has` terms
%% recorded as not false): a sound lower bound on the map's length.
% local
xan_t18a_known_keys(Mid, St) ->
    xan_proper_list_len(xan_t18a_known_loop(Mid, al_at(St, 1), al_at(St, 5), nil)).

%% Loop of xan-t18a-known-keys over the term-disequality hypotheses.
% local
xan_t18a_known_loop(Mid, Terms, Tnes, Acc) ->
    case (Tnes =:= nil orelse Tnes =:= []) of
        true -> Acc;
        false ->
            P = al_car(Tnes),
            Hid = case (al_cdr(P) =:= xan_st_false_id()) of
                true -> al_car(P);
                false -> case (al_car(P) =:= xan_st_false_id()) of
                    true -> al_cdr(P);
                    false -> -1
                end
            end,
            D = case maps:is_key(Hid, Terms) of
                true -> maps:get(Hid, Terms, nil);
                false -> nil
            end,
            Kid = case ((not (D =:= nil orelse D =:= [])) andalso
                (al_at(D, 0) =:= app) andalso
                (al_at(D, 1) =:= 'map-has') andalso
                al_pairp(al_at(D, 2)) andalso
                (al_car(al_at(D, 2)) =:= Mid) andalso
                al_pairp(al_cdr(al_at(D, 2))) andalso
                al_truthy(xan_t18a_lit_sym_term_p(al_car(al_cdr(al_at(D, 2))), Terms))) of
                true -> al_car(al_cdr(al_at(D, 2)));
                false -> nil
            end,
            xan_t18a_known_loop(
                Mid,
                Terms,
                al_cdr(Tnes),
                case ((Kid =:= nil orelse Kid =:= []) orelse al_truthy(member(Kid, Acc))) of
                    true -> Acc;
                    false -> al_cons(Kid, Acc)
                end
            )
    end.

%% True for a hash-consed symbol literal term (distinct ids are distinct symbols).
% local
% -spec xan_t18a_lit_sym_term_p(any(), any()) -> boolean().
xan_t18a_lit_sym_term_p(Tid, Terms) ->
    D = case maps:is_key(Tid, Terms) of
        true -> maps:get(Tid, Terms, nil);
        false -> nil
    end,
    ((not (D =:= nil orelse D =:= [])) andalso
        (al_at(D, 0) =:= app) andalso
        al_pairp(al_at(D, 1)) andalso
        (al_car(al_at(D, 1)) =:= lit) andalso
        is_atom(al_cdr(al_at(D, 1))) andalso
        (not al_null(al_cdr(al_at(D, 1)))) andalso
        (al_at(D, 3) =:= sym)).

%% Closed record: the map's length equals the number of listed keys present on the row (and is at least the
%% number of distinct keys the path already proves present).
% local
xan_t18a_closed_rows(Mid, Rows, Macc, Facc) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> al_cons(true, al_vec([Macc, Facc]));
        false ->
            Row = al_car(Rows),
            Cnt = al_at(Row, 2),
            Lr = xan_st_app(al_at(Row, 1), "t18a-map-len", 't18a-map-len', [Mid], int),
            Lid = al_car(Lr),
            S1 = xan_st_add_le(
                al_cdr(Lr),
                xan_lin_add(xan_lin_var_c(Lid, -1), xan_lin_const(xan_t18a_known_keys(Mid, al_cdr(Lr))))
            ),
            xan_let_ok(
                (mp(
                    xan_vc_prune_states(
                        [xan_st_add_eq_int(S1, xan_lin_add(xan_lin_var(Lid), xan_lin_const((0 - Cnt))))],
                        nil
                    )
                ))(fp(
                    xan_vc_prune_states(
                        [
                            xan_st_add_le(S1, xan_lin_add(xan_lin_var(Lid), xan_lin_const((1 - Cnt)))),
                            xan_st_add_le(S1, xan_lin_add(xan_lin_var_c(Lid, -1), xan_lin_const((Cnt + 1))))
                        ],
                        nil
                    )
                )),
                xan_t18a_closed_rows(
                    Mid,
                    al_cdr(Rows),
                    xan_append_fast(Macc, xan_list_map(fun(S) -> al_cons(al_at(Row, 0), S) end, mp)),
                    xan_append_fast(Facc, fp)
                )
            )
    end.

%% A record pattern on one map view.
% local
xan_t18a_rec_row(Closed, Fs, Mv, Env, Genv) ->
    xan_let_ok(
        (r(xan_t18a_fields(Fs, al_at(Mv, 0), al_at(Mv, 1), [al_vec([Env, al_at(Mv, 2), 0])], Genv, nil)))(),
        case al_truthy(Closed) of
            true ->
                xan_let_ok(
                    (c(xan_t18a_closed_rows(al_at(Mv, 0), al_at(r, 0), nil, nil)))(),
                    al_cons(true, al_vec([al_at(c, 0), xan_append_fast(al_at(r, 1), al_at(c, 1))]))
                );
            false ->
                al_cons(true, al_vec([
            xan_list_map(fun(Row) -> al_cons(al_at(Row, 0), al_at(Row, 1)) end, al_at(r, 0)),
            al_at(r, 1)
        ]))
        end
    ).

%% A record pattern on every map view.
% local
xan_t18a_rec_views(Closed, Fs, Mvs, Env, Genv, Macc, Facc) ->
    case (Mvs =:= nil orelse Mvs =:= []) of
        true -> al_cons(true, al_vec([Macc, Facc]));
        false ->
            xan_let_ok(
                (r(xan_t18a_rec_row(Closed, Fs, al_car(Mvs), Env, Genv)))(),
                xan_t18a_rec_views(
                    Closed,
                    Fs,
                    al_cdr(Mvs),
                    Env,
                    Genv,
                    xan_append_fast(Macc, al_at(r, 0)),
                    xan_append_fast(Facc, al_at(r, 1))
                )
            )
    end.

%% True for a pattern this shard models (`__xt18a_end` is the typed-match fallthrough marker).
% -spec xan_t18a_pat_p(any()) -> boolean().
xan_t18a_pat_p(Pat) ->
    case (Pat =:= '__xt18a_end') of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xan_t18a_new_pat_p(Pat) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    ((is_list(Pat) andalso Pat =/= []) andalso (al_car(Pat) =:= '__xt18a_srec'))
            end
    end.

%% Match a Wave-T18A pattern on one state: `(cons t (vec matched-(env . st) fall-states))` like xan-vc-match-pat.
xan_t18a_vc_match_pat(Pat, Sv, Sk0, Env, St, Genv, TrustInv) ->
    case (Pat =:= '__xt18a_end') of
        true -> al_cons(nil, "Match failure: a typed match falls through every arm on a reachable path (runtime error \"Match failure\")");
        false -> case (al_car(Pat) =:= '__xt18a_ty') of
            true -> Ty = al_car(al_cdr(al_car(al_cdr(Pat)))),
            xan_let_ok(
                (c(xan_t18a_ty_class(Ty, Genv)))(cs(xan_t18a_bool_cases(Sv, Sk0, St)), sp(xan_t18a_ty_split_sts(c, Ty, Sv, Sk0, cs, nil, nil))),
                xan_t18a_ty_subs(al_nth(2, Pat), al_at(sp, 0), Env, Genv, TrustInv, nil, al_at(sp, 1))
            );
            false -> case (al_car(Pat) =:= '__xt18a_srec') of
                true -> xan_t18a_vc_srec(Pat, Sv, Sk0, Env, St, Genv);
                false -> xan_let_ok(
                    (mv(xan_t18a_map_view(Sv, Sk0, St)))(r(
                        xan_t18a_rec_views(
                            (al_car(al_car(al_cdr(al_car(al_cdr(Pat))))) =:= closed),
                            al_cdr(al_cdr(Pat)),
                            al_at(mv, 0),
                            Env,
                            Genv,
                            nil,
                            nil
                        )
                    )),
                    al_cons(true, al_vec([al_at(r, 0), xan_append_fast(al_at(mv, 1), al_at(r, 1))]))
                )
            end
        end
    end.

%% Type pattern split over several states: `(cons t (vec matched-values fall-states))` as `xan-t18a-ty-split`.
% local
xan_t18a_ty_split_sts(C, Ty, Sv, Sk0, Sts, Macc, Facc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> al_cons(true, al_vec([Macc, Facc]));
        false ->
            xan_let_ok(
                (r(xan_t18a_ty_split(C, Ty, Sv, Sk0, al_car(Sts))))(),
                xan_t18a_ty_split_sts(
                    C,
                    Ty,
                    Sv,
                    Sk0,
                    al_cdr(Sts),
                    xan_append_fast(Macc, al_at(r, 0)),
                    xan_append_fast(Facc, al_at(r, 1))
                )
            )
    end.

%% Case split of a validated scrutinee with a `bool` member (a validated `bool` is exactly `t` or `nil`): the value is
%% `t` (symbol tag), `nil` (null tag) or, when other members remain, neither (tagged by those members when each has a
%% disjoint tag), so the `t` and `nil` arms of a typed match each close their half. An unvalidated value is not split.
% local
xan_t18a_bool_cases(Sv, Sk0, St) ->
    Ms = case al_truthy(xan_utd_p(Sk0)) of
        true -> nil;
        false -> xan_t18a_members(xan_t18a_base(Sk0))
    end,
    case (not al_truthy(member(bool, Ms))) of
        true -> [true | [St]];
        false ->
            Root = xan_vc_narrow_root_vid(Sv, al_at(St, 1)),
            Others = xan_t18a_filter(fun(M) -> (not (M =:= bool)) end, Ms),
            Tags = xan_t18a_no_tags(Others, xan_list_map(fun(M_1) -> no end, Others), nil),
            Rest = xan_t18a_bool_ne(Sv, Root, St),
            Rs = case (Others =:= nil orelse Others =:= []) of
                true -> nil;
                false -> case (Tags =:= nil orelse Tags =:= []) of
                    true -> [Rest];
                    false -> xan_list_map(fun(Tg) -> xan_st_assert_val_tag_eq(Rest, Root, Tg) end, Tags)
                end
            end,
            xan_vc_prune_states(
                [xan_t18a_bool_is(Sv, Root, xan_st_true_id(), 3, St) | al_cons(xan_t18a_bool_is(Sv, Root, xan_st_false_id(), 14, St), Rs)],
                nil
            )
    end.

%% State where the scrutinee (its narrowed view and root term alike, one runtime value) is the boolean term `b`.
% local
% -spec xan_t18a_bool_is(any(), any(), integer(), integer(), any()) -> any().
xan_t18a_bool_is(Sv, Root, B, Tag, St) ->
    xan_st_assert_val_tag_eq(xan_st_add_teq(xan_st_add_teq(St, Sv, B), Root, B), Root, Tag).

%% State where the scrutinee is neither `t` nor `nil`.
% local
xan_t18a_bool_ne(Sv, Root, St) ->
    S1 = xan_st_add_tne(xan_st_add_tne(St, Sv, xan_st_true_id()), Sv, xan_st_false_id()),
    xan_st_add_tne(xan_st_add_tne(S1, Root, xan_st_true_id()), Root, xan_st_false_id()).

%% The inner pattern of a type pattern on every narrowed value.
%% A value narrowed to a data type is expanded into its variants first, as the ADT match does for its scrutinee.
% local
xan_t18a_ty_subs(P, Brs, Env, Genv, TrustInv, Macc, Facc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, al_vec([Macc, Facc]));
        false ->
            B = al_car(Brs),
            K = al_at(B, 1),
            Adt = ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= data)),
            xan_let_ok(
                (sts(
                    case al_truthy(Adt) of
                        true -> xan_vc_expand_adt_sts(al_at(B, 0), K, [al_at(B, 2)], Genv, nil);
                        false -> [true | [al_at(B, 2)]]
                    end
                ))(r(
                    xan_vc_match_arm_sts(
                        P,
                        al_at(B, 0),
                        K,
                        Env,
                        sts,
                        Genv,
                        nil,
                        case al_truthy(TrustInv) of true -> (not al_truthy(xan_utd_p(K))); false -> nil end,
                        nil,
                        nil
                    )
                )),
                xan_t18a_ty_subs(
                    P,
                    al_cdr(Brs),
                    Env,
                    Genv,
                    TrustInv,
                    xan_append_fast(Macc, al_at(r, 0)),
                    xan_append_fast(Facc, al_at(r, 1))
                )
            )
    end.

%% Synthetic guard carrying an arm's defaults: `(__xt18a_dg (__xt18a_ds d ...) guard)`.
% -spec xan_t18a_dg_p(any()) -> boolean().
xan_t18a_dg_p(G) ->
    ((is_list(G) andalso G =/= []) andalso
        (al_car(G) =:= '__xt18a_dg') andalso
        al_pairp(al_cdr(G)) andalso
        al_pairp(al_car(al_cdr(G))) andalso
        (al_car(al_car(al_cdr(G))) =:= '__xt18a_ds')).

%% True when a clause guard is a real `:when` guard (not only the carrier of defaults).
% -spec xan_t18a_real_guard_p(any(), any()) -> boolean().
xan_t18a_real_guard_p(Hasg, G) ->
    case al_truthy(Hasg) of
        true ->
            (not (al_truthy(xan_t18a_dg_p(G)) andalso (al_nth(2, G) =:= true)));
        false -> nil
    end.

%% Guard phase of a match arm: phase 2 first (every pending default of each matched state, in written order,
%% evaluated in the scope enclosing the match), then the real `:when` guard. Returns `(cons t (run . guard-false))`.
xan_t18a_guard_ests(Hasg, Guard, Ests, Env, Genv) ->
    case al_truthy(xan_t18a_dg_p(Guard)) of
        true -> xan_let_ok(
            (e2(xan_t18a_run_dflts(Ests, al_cdr(al_car(al_cdr(Guard))), Env, Genv, nil)))(),
            case (al_nth(2, Guard) =:= true) of
                true -> [true | [e2]];
                false -> xan_vc_eval_guard_ests(al_nth(2, Guard), e2, Genv, nil, nil)
            end
        );
        false -> case al_truthy(xan_list_any_p(fun(Es) -> maps:is_key(xan_t18a_pend_key(), al_car(Es)) end, Ests)) of
            true -> al_cons(nil, "Internal verifier error: record pattern defaults without their carrier guard");
            false -> case al_truthy(Hasg) of
                true -> xan_vc_eval_guard_ests(Guard, Ests, Genv, nil, nil);
                false -> [true | [Ests]]
            end
        end
    end.

%% Run the pending defaults of every matched state.
% local
xan_t18a_run_dflts(Ests, Ds, Env, Genv, Acc) ->
    case (Ests =:= nil orelse Ests =:= []) of
        true -> al_cons(true, Acc);
        false ->
            Es = al_car(Ests),
            Pend = al_map_get_or(al_car(Es), xan_t18a_pend_key(), nil),
            xan_let_ok(
                (r(
                    xan_t18a_run_pend(
                        Pend,
                        Ds,
                        Env,
                        [al_cons(maps:remove(xan_t18a_pend_key(), al_car(Es)), al_cdr(Es))],
                        Genv
                    )
                ))(),
                case (al_wrap((xan_proper_list_len(Acc) + xan_proper_list_len(r))) > 128) of
                    true -> al_cons(nil, "Verification failed: branch limit (128) exceeded");
                    false -> xan_t18a_run_dflts(al_cdr(Ests), Ds, Env, Genv, xan_append_fast(Acc, r))
                end
            )
    end.

%% Evaluate pending defaults `(binder . index)` in order on every state, binding each result.
% local
xan_t18a_run_pend(Pend, Ds, Env, Ests, Genv) ->
    case (Pend =:= nil orelse Pend =:= []) of
        true -> al_cons(true, Ests);
        false ->
            xan_let_ok(
                (r(xan_t18a_eval_dflt(al_car(al_car(Pend)), al_nth(al_cdr(al_car(Pend)), Ds), Env, Ests, Genv, nil)))(),
                xan_t18a_run_pend(al_cdr(Pend), Ds, Env, r, Genv)
            )
    end.

%% One default on every state: evaluated with the enclosing environment, bound into the arm's environment.
% local
xan_t18a_eval_dflt(B, D, Env, Ests, Genv, Acc) ->
    case (Ests =:= nil orelse Ests =:= []) of
        true -> al_cons(true, Acc);
        false ->
            Es = al_car(Ests),
            xan_let_ok(
                (brs(xan_vc_eval(D, Env, al_cdr(Es), Genv, nil)))(),
                xan_t18a_eval_dflt(
                    B,
                    D,
                    Env,
                    al_cdr(Ests),
                    Genv,
                    xan_append_fast(
                        Acc,
                        xan_list_map(
                            fun(Br) -> al_cons(case (B =:= '_') of
                                true -> al_car(Es);
                                false -> al_put(al_car(Es), B, al_cons(al_at(Br, 0), al_at(Br, 1)))
                            end, al_at(Br, 2)) end,
                            brs
                        )
                    )
                )
            )
    end.

%% A typed match carries the `__xt18a_end` arm (its static exhaustiveness belongs to the compiler's checker).
% -spec xan_t18a_typed_cls_p(any()) -> boolean().
xan_t18a_typed_cls_p(Cls) ->
    case (is_list(Cls) andalso Cls =/= []) of
        true ->
            xan_list_any_p(
                fun(Cl) -> ((is_list(Cl) andalso Cl =/= []) andalso (al_car(Cl) =:= '__xt18a_end')) end,
                Cls
            );
        false -> nil
    end.

%% Pattern heads the audit walks as structure: record, field and type encodings.
% -spec xan_t18a_pat_head_p(any()) -> boolean().
xan_t18a_pat_head_p(Hd) ->
    ((Hd =:= '__xt18a_rec') orelse
        (Hd =:= '__xt18a_f') orelse
        (Hd =:= '__xt18a_ty') orelse
        (Hd =:= '__xt18a_srec') orelse
        (Hd =:= '__xt18a_sf')).

%% Expression heads of the synthetic default carrier.
% -spec xan_t18a_expr_head_p(any()) -> boolean().
xan_t18a_expr_head_p(Hd) ->
    ((Hd =:= '__xt18a_dg') orelse (Hd =:= '__xt18a_ds')).

%% True when every arm of a match can run on a structural record scrutinee: record, type, wildcard and
%% fallthrough-marker patterns only.
% -spec xan_t18a_t15_arms_p(any()) -> boolean().
xan_t18a_t15_arms_p(Cls) ->
    xan_list_all_p(
        fun(Cl) -> case (is_list(Cl) andalso Cl =/= []) of
                true ->
                    begin
                        P = al_car(Cl),
                        case (P =:= '_') of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case (P =:= '__xt18a_end') of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        xan_t18a_new_pat_p(P)
                                end
                        end
                    end;
                false -> nil
            end end,
        Cls
    ).

%% Wave-T15 delegation for `(match r ...)` on a record value `r`: record patterns are resolved against the record's
%% declared fields (accessors, presence flags, closedness) and the arms are rewritten by the Wave-T15 walker.
xan_t18a_t15_match(E, Sr, Wenv, Want) ->
    Rc = al_at(Wenv, 1),
    Cls = xan_list_map(
        fun(Cl) -> al_cons(xan_t18a_t15_pat(al_car(Cl), al_at(Sr, 2), Rc), al_cdr(Cl)) end,
        al_cdr(al_cdr(E))
    ),
    R = xan_t15_rw_arms(Cls, Wenv, Want, true, nil, nil),
    case al_null(al_at(R, 0)) of
        true -> R;
        false -> xan_t15_ok([match | al_cons(al_at(Sr, 1), al_at(R, 1))], xan_t15_join_kinds(al_at(R, 2)))
    end.

%% Resolve one pattern against record shape `sname` (other patterns are kept).
% local
% -spec xan_t18a_t15_pat(any(), string(), any()) -> any().
xan_t18a_t15_pat(P, Sname, Rc) ->
    case ((is_list(P) andalso P =/= []) andalso (al_car(P) =:= '__xt18a_ty')) of
        true -> ['__xt18a_ty', al_car(al_cdr(P)), xan_t18a_t15_pat(al_nth(2, P), Sname, Rc)];
        false -> case ((is_list(P) andalso P =/= []) andalso
            (al_car(P) =:= '__xt18a_rec') andalso
            maps:is_key(Sname, al_at(Rc, 1))) of
            true -> Ri = maps:get(Sname, al_at(Rc, 1), nil),
            Fs = al_cdr(al_cdr(P)),
            Listed = xan_list_map(fun(F) -> al_str(al_car(al_car(al_cdr(al_car(al_cdr(F)))))) end, Fs),
            ['__xt18a_srec' | al_cons([
    quote,
    [
        (al_car(al_car(al_cdr(al_car(al_cdr(P))))) =:= closed),
        al_at(Ri, 1),
        xan_t18a_t15_unlisted(Ri, al_at(Ri, 2), Listed, nil)
    ]
], xan_list_map(fun(F_1) -> xan_t18a_t15_field(F_1, Ri, Rc) end, Fs))];
            false -> P
        end
    end.

%% Presence of every declared key a pattern does not list: `t` (required, always present), `(slot accessor)` (a
%% never-nil optional key) or its flag accessor.
% local
xan_t18a_t15_unlisted(Ri, Fs, Listed, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(member(al_at(al_car(Fs), 0), Listed)) of
            true -> xan_t18a_t15_unlisted(Ri, al_cdr(Fs), Listed, Acc);
            false -> xan_t18a_t15_unlisted(
                Ri,
                al_cdr(Fs),
                Listed,
                al_cons(case al_truthy(al_at(al_car(Fs), 1)) of
                    true -> true;
                    false -> case al_truthy(xan_t15_nonnil_ty_p(al_at(al_car(Fs), 2))) of
                        true -> [slot, xan_t15_rec_op(al_at(Ri, 0), xan_t15_kfield(al_at(al_car(Fs), 3)))];
                        false -> xan_t15_rec_op(al_at(Ri, 0), xan_t15_hfield(al_at(al_car(Fs), 3)))
                    end
                end, Acc)
            )
        end
    end.

%% One field: `(__xt18a_sf (quote (k mode idx value-accessor presence-accessor)) sub)`; an undeclared key has no
%% accessors, a required key no presence flag, and an optional key of a never-nil type is present exactly when its
%% slot is non-nil (`slot`, the Wave-T15 get-or rule); a record sub-pattern of a record-typed field is resolved too.
% local
xan_t18a_t15_field(F, Ri, Rc) ->
    Spec = al_car(al_cdr(al_car(al_cdr(F)))),
    K = al_str(al_car(Spec)),
    Fd = xan_t18a_t15_field_of(al_at(Ri, 2), K),
    Kacc = case (Fd =:= nil orelse Fd =:= []) of
        true -> nil;
        false -> xan_t15_rec_op(al_at(Ri, 0), xan_t15_kfield(al_at(Fd, 3)))
    end,
    Hacc = case ((Fd =:= nil orelse Fd =:= []) orelse al_truthy(al_at(Fd, 1))) of
        true -> nil;
        false -> case al_truthy(xan_t15_nonnil_ty_p(al_at(Fd, 2))) of
            true -> slot;
            false -> xan_t15_rec_op(al_at(Ri, 0), xan_t15_hfield(al_at(Fd, 3)))
        end
    end,
    Fty = case (Fd =:= nil orelse Fd =:= []) of
        true -> nil;
        false -> al_at(Fd, 2)
    end,
    Sub = case (is_atom(Fty) andalso
        (not (Fty =:= nil orelse Fty =:= [])) andalso
        maps:is_key(al_str(Fty), al_at(Rc, 1))) of
        true -> xan_t18a_t15_pat(al_nth(2, F), al_str(Fty), Rc);
        false -> al_nth(2, F)
    end,
    ['__xt18a_sf', [quote, [al_car(Spec), al_nth(1, Spec), al_nth(2, Spec), Kacc, Hacc]], Sub].

%% Declared field of a record shape by key.
% local
% -spec xan_t18a_t15_field_of(any(), string()) -> any().
xan_t18a_t15_field_of(Fs, K) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_at(al_car(Fs), 0) =:= K) of
            true -> al_car(Fs);
            false -> xan_t18a_t15_field_of(al_cdr(Fs), K)
        end
    end.

%% Evaluate accessor `acc` on the scrutinee through a reserved binder, reusing the struct model's facts.
% local
xan_t18a_acc_env(Sv, Sk, Env) ->
    al_put(Env, '__xt18a_s', al_cons(Sv, Sk)).

%% One resolved field on one row `(vec env st)`: returns `(cons t (vec rows fall-states))`.
% local
% -spec xan_t18a_sfield_row(any(), any(), any(), any(), boolean(), any(), any()) -> any().
xan_t18a_sfield_row(Spec, Sub, Sv, Sk, Rclosed, Row, Genv) ->
    Env = al_at(Row, 0),
    St = al_at(Row, 1),
    Mode = al_nth(1, Spec),
    Kacc = al_nth(3, Spec),
    Hacc = al_nth(4, Spec),
    case ((Kacc =:= nil orelse Kacc =:= []) andalso (not al_truthy(Rclosed))) of
        true -> al_cons(nil, ("Unmodelled record pattern: key " ++ al_str(al_car(Spec)) ++ " is not declared by an open record type"));
        false -> case (Kacc =:= nil orelse Kacc =:= []) of
            true -> xan_t18a_sfield_absent(Spec, Sub, Env, St, Genv);
            false -> case (Hacc =:= slot) of
                true -> xan_t18a_sfield_slot(Spec, Sub, Sv, Sk, Env, St, Genv);
                false -> xan_let_ok(
                    (pr(
                        case (Hacc =:= nil orelse Hacc =:= []) of
                            true -> [true | [[St]]];
                            false -> xan_vc_eval_cond([Hacc, '__xt18a_s'], xan_t18a_acc_env(Sv, Sk, Env), St, Genv)
                        end
                    ))(vr(xan_t18a_sfield_present(Spec, Sub, Sv, Sk, Env, al_car(pr), Genv, nil, nil)), ar(xan_t18a_sfield_absent_all(Spec, Sub, Env, al_cdr(pr), Genv, nil, nil))),
                    al_cons(true, al_vec([xan_append_fast(al_at(vr, 0), al_at(ar, 0)), xan_append_fast(al_at(vr, 1), al_at(ar, 1))]))
                )
            end
        end
    end.

%% Never-nil optional field: read the slot once; its nil side is the absent key, its non-nil side the present value.
% local
xan_t18a_sfield_slot(Spec, Sub, Sv, Sk, Env, St, Genv) ->
    xan_let_ok(
        (brs(xan_vc_eval([al_nth(3, Spec), '__xt18a_s'], xan_t18a_acc_env(Sv, Sk, Env), St, Genv, nil)))(vs(xan_t18a_views_all(brs, Genv, nil))),
        begin
            Nils = xan_t18a_filter(fun(V) -> (al_at(V, 1) =:= null) end, vs),
            Vals = xan_t18a_filter(fun(V_1) -> (not (al_at(V_1, 1) =:= null)) end, vs),
            xan_let_ok(
                (pr(xan_t18a_sfield_views(al_nth(1, Spec), Sub, Env, Vals, Genv, nil, nil)))(ar(
                    xan_t18a_sfield_absent_all(
                        Spec,
                        Sub,
                        Env,
                        xan_list_map(fun(V_2) -> al_at(V_2, 2) end, Nils),
                        Genv,
                        nil,
                        nil
                    )
                )),
                al_cons(true, al_vec([xan_append_fast(al_at(pr, 0), al_at(ar, 0)), xan_append_fast(al_at(pr, 1), al_at(ar, 1))]))
            )
        end
    ).

%% Non-nil views of every read branch.
% local
xan_t18a_views_all(Brs, Genv, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, Acc);
        false ->
            xan_let_ok(
                (vs(xan_t18a_nonnull_views(al_car(Brs), Genv)))(),
                xan_t18a_views_all(al_cdr(Brs), Genv, xan_append_fast(Acc, vs))
            )
    end.

%% Present field on every state: read the value and match (or bind) the sub-pattern.
% local
xan_t18a_sfield_present(Spec, Sub, Sv, Sk, Env, Sts, Genv, Racc, Facc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> al_cons(true, al_vec([Racc, Facc]));
        false ->
            xan_let_ok(
                (brs(xan_vc_eval([al_nth(3, Spec), '__xt18a_s'], xan_t18a_acc_env(Sv, Sk, Env), al_car(Sts), Genv, nil)))(r(xan_t18a_sfield_brs(al_nth(1, Spec), Sub, Env, brs, Genv, nil, nil))),
                xan_t18a_sfield_present(
                    Spec,
                    Sub,
                    Sv,
                    Sk,
                    Env,
                    al_cdr(Sts),
                    Genv,
                    xan_append_fast(Racc, al_at(r, 0)),
                    xan_append_fast(Facc, al_at(r, 1))
                )
            )
    end.

%% Match or bind the sub-pattern on every read value branch; a nullable slot is split on `null` first so the
%% non-nil side carries the narrowed kind (exact: a nil value simply matches the sub-pattern against nil).
% local
xan_t18a_sfield_brs(Mode, Sub, Env, Brs, Genv, Racc, Facc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, al_vec([Racc, Facc]));
        false ->
            B = al_car(Brs),
            xan_let_ok(
                (vs(xan_t18a_nonnull_views(B, Genv)))(),
                xan_let_ok(
                    (r(xan_t18a_sfield_views(Mode, Sub, Env, vs, Genv, nil, nil)))(),
                    xan_t18a_sfield_brs(
                        Mode,
                        Sub,
                        Env,
                        al_cdr(Brs),
                        Genv,
                        xan_append_fast(Racc, al_at(r, 0)),
                        xan_append_fast(Facc, al_at(r, 1))
                    )
                )
            )
    end.

%% Views `(vec vid kind st)` of a read value: itself, or for a nullable kind its nil and narrowed non-nil sides.
% local
xan_t18a_nonnull_views(B, Genv) ->
    case (not al_truthy(xan_opt_kind_p(xan_strip_utd(al_at(B, 1))))) of
        true -> [true | [B]];
        false ->
            Env = al_put(#{}, '__xt18a_v', al_cons(al_at(B, 0), al_at(B, 1))),
            xan_let_ok(
                (cr(xan_vc_eval_cond([null, '__xt18a_v'], Env, al_at(B, 2), Genv)))(),
                begin
                    Nn = xan_vc_narrow_nonnull_ests([null, '__xt18a_v'], nil, xan_vc_tag_env(Env, al_cdr(cr), nil)),
                    al_cons(true, xan_append_fast(
                    xan_list_map(fun(S) -> al_vec([xan_st_false_id(), null, S]) end, al_car(cr)),
                    xan_list_map(
                        fun(Es) -> Bk = maps:get('__xt18a_v', al_car(Es), nil),
                            al_vec([al_car(Bk), al_cdr(Bk), al_cdr(Es)]) end,
                        Nn
                    )
                ))
                end
            )
    end.

%% Match or bind the sub-pattern on each value view.
% local
xan_t18a_sfield_views(Mode, Sub, Env, Vs, Genv, Racc, Facc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> al_cons(true, al_vec([Racc, Facc]));
        false -> case (Mode =:= dflt) of
            true -> B = al_car(Vs),
            xan_t18a_sfield_views(
                Mode,
                Sub,
                Env,
                al_cdr(Vs),
                Genv,
                al_cons(al_vec([
                    case (Sub =:= '_') of
                        true -> Env;
                        false -> al_put(Env, Sub, al_cons(al_at(B, 0), al_at(B, 1)))
                    end,
                    al_at(B, 2)
                ]), Racc),
                Facc
            );
            false -> B_1 = al_car(Vs),
            xan_let_ok(
                (r(
                    xan_vc_match_arm_sts(
                        Sub,
                        al_at(B_1, 0),
                        al_at(B_1, 1),
                        Env,
                        [al_at(B_1, 2)],
                        Genv,
                        nil,
                        nil,
                        nil,
                        nil
                    )
                ))(),
                xan_t18a_sfield_views(
                    Mode,
                    Sub,
                    Env,
                    al_cdr(Vs),
                    Genv,
                    xan_append_fast(Racc, xan_list_map(fun(Es) -> al_vec([al_car(Es), al_cdr(Es)]) end, al_at(r, 0))),
                    xan_append_fast(Facc, al_at(r, 1))
                )
            )
        end
    end.

%% Absent field on every state.
% local
xan_t18a_sfield_absent_all(Spec, Sub, Env, Sts, Genv, Racc, Facc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> al_cons(true, al_vec([Racc, Facc]));
        false ->
            xan_let_ok(
                (r(xan_t18a_sfield_absent(Spec, Sub, Env, al_car(Sts), Genv)))(),
                xan_t18a_sfield_absent_all(
                    Spec,
                    Sub,
                    Env,
                    al_cdr(Sts),
                    Genv,
                    xan_append_fast(Racc, al_at(r, 0)),
                    xan_append_fast(Facc, al_at(r, 1))
                )
            )
    end.

%% Absent field on one state: a required key falls through, an optional one matches nil, a default is pending.
% local
xan_t18a_sfield_absent(Spec, Sub, Env, St, Genv) ->
    Mode = al_nth(1, Spec),
    case (Mode =:= req) of
        true -> al_cons(true, al_vec([nil, [St]]));
        false -> case (Mode =:= dflt) of
            true -> al_cons(true, al_vec([
    [
        al_vec([
            al_put(Env, xan_t18a_pend_key(), xan_append_fast(al_map_get_or(Env, xan_t18a_pend_key(), nil), [al_cons(Sub, al_nth(2, Spec))])),
            St
        ])
    ],
    nil
]));
            false -> xan_let_ok(
                (r(xan_vc_match_arm_sts(Sub, xan_st_false_id(), null, Env, [St], Genv, nil, nil, nil, nil)))(),
                al_cons(true, al_vec([xan_list_map(fun(Es) -> al_vec([al_car(Es), al_cdr(Es)]) end, al_at(r, 0)), al_at(r, 1)]))
            )
        end
    end.

%% Apply one resolved field to every row.
% local
% -spec xan_t18a_sfield_rows(any(), any(), any(), boolean(), any(), any(), any(), any()) -> any().
xan_t18a_sfield_rows(F, Sv, Sk, Rclosed, Rows, Genv, Racc, Facc) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> al_cons(true, al_vec([Racc, Facc]));
        false ->
            xan_let_ok(
                (r(
                    xan_t18a_sfield_row(
                        al_car(al_cdr(al_car(al_cdr(F)))),
                        al_nth(2, F),
                        Sv,
                        Sk,
                        Rclosed,
                        al_car(Rows),
                        Genv
                    )
                ))(),
                xan_t18a_sfield_rows(
                    F,
                    Sv,
                    Sk,
                    Rclosed,
                    al_cdr(Rows),
                    Genv,
                    xan_append_fast(Racc, al_at(r, 0)),
                    xan_append_fast(Facc, al_at(r, 1))
                )
            )
    end.

%% Closed pattern on a closed record: every declared key the pattern does not list must be absent.
% local
xan_t18a_unlisted_rows(Accs, Sv, Sk, Rows, Genv, Facc) ->
    case ((Accs =:= nil orelse Accs =:= []) orelse (Rows =:= nil orelse Rows =:= [])) of
        true -> al_cons(true, al_vec([Rows, Facc]));
        false -> case (al_car(Accs) =:= true) of
            true -> al_cons(true, al_vec([nil, xan_append_fast(Facc, xan_list_map(fun(R) -> al_at(R, 1) end, Rows))]));
            false -> case al_pairp(al_car(Accs)) of
                true -> xan_let_ok(
                    (r(xan_t18a_slot_rows(al_car(al_cdr(al_car(Accs))), Sv, Sk, Rows, Genv, nil, nil)))(),
                    xan_t18a_unlisted_rows(al_cdr(Accs), Sv, Sk, al_at(r, 0), Genv, xan_append_fast(Facc, al_at(r, 1)))
                );
                false -> xan_let_ok(
                    (r(xan_t18a_flag_rows(al_car(Accs), Sv, Sk, Rows, Genv, nil, nil)))(),
                    xan_t18a_unlisted_rows(al_cdr(Accs), Sv, Sk, al_at(r, 0), Genv, xan_append_fast(Facc, al_at(r, 1)))
                )
            end
        end
    end.

%% Split rows on a never-nil optional slot: nil (absent) rows continue, non-nil (present) ones fall through.
% local
xan_t18a_slot_rows(Kacc, Sv, Sk, Rows, Genv, Racc, Facc) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> al_cons(true, al_vec([Racc, Facc]));
        false ->
            Row = al_car(Rows),
            xan_let_ok(
                (brs(xan_vc_eval([Kacc, '__xt18a_s'], xan_t18a_acc_env(Sv, Sk, al_at(Row, 0)), al_at(Row, 1), Genv, nil)))(vs(xan_t18a_views_all(brs, Genv, nil))),
                xan_t18a_slot_rows(
                    Kacc,
                    Sv,
                    Sk,
                    al_cdr(Rows),
                    Genv,
                    xan_append_fast(
                        Racc,
                        xan_list_map(
                            fun(V) -> al_vec([al_at(Row, 0), al_at(V, 2)]) end,
                            xan_t18a_filter(fun(V_1) -> (al_at(V_1, 1) =:= null) end, vs)
                        )
                    ),
                    xan_append_fast(
                        Facc,
                        xan_list_map(
                            fun(V_2) -> al_at(V_2, 2) end,
                            xan_t18a_filter(fun(V_3) -> (not (al_at(V_3, 1) =:= null)) end, vs)
                        )
                    )
                )
            )
    end.

%% Split rows on a presence flag: absent rows continue, present ones fall through.
% local
xan_t18a_flag_rows(Hacc, Sv, Sk, Rows, Genv, Racc, Facc) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> al_cons(true, al_vec([Racc, Facc]));
        false ->
            Row = al_car(Rows),
            xan_let_ok(
                (cr(xan_vc_eval_cond([Hacc, '__xt18a_s'], xan_t18a_acc_env(Sv, Sk, al_at(Row, 0)), al_at(Row, 1), Genv)))(),
                xan_t18a_flag_rows(
                    Hacc,
                    Sv,
                    Sk,
                    al_cdr(Rows),
                    Genv,
                    xan_append_fast(Racc, xan_list_map(fun(S) -> al_vec([al_at(Row, 0), S]) end, al_cdr(cr))),
                    xan_append_fast(Facc, al_car(cr))
                )
            )
    end.

%% A resolved record pattern on a structural record value (validated by its typed boundary).
xan_t18a_vc_srec(Pat, Sv, Sk0, Env, St, Genv) ->
    Spec = al_car(al_cdr(al_car(al_cdr(Pat)))),
    Pclosed = al_nth(0, Spec),
    Rclosed = al_nth(1, Spec),
    case (not al_truthy(xan_t18a_rec_kind_p(Sk0))) of
        true -> al_cons(nil, ("Unmodelled record pattern on a value of kind " ++ al_str(Sk0) ++ " (a structural record is expected)"));
        false -> case (al_truthy(Pclosed) andalso (not al_truthy(Rclosed))) of
            true -> al_cons(nil, "Unmodelled record pattern: a closed pattern on an open record type");
            false -> xan_let_ok(
                (r(xan_t18a_sfields(al_cdr(al_cdr(Pat)), Sv, Sk0, Rclosed, [al_vec([Env, St])], Genv, nil)))(c(
                    case al_truthy(Pclosed) of
                        true -> xan_t18a_unlisted_rows(al_nth(2, Spec), Sv, Sk0, al_at(r, 0), Genv, nil);
                        false -> al_cons(true, al_vec([al_at(r, 0), nil]))
                    end
                )),
                al_cons(true, al_vec([
                    xan_list_map(fun(Row) -> al_cons(al_at(Row, 0), al_at(Row, 1)) end, al_at(c, 0)),
                    xan_append_fast(al_at(r, 1), al_at(c, 1))
                ]))
            )
        end
    end.

%% Apply the resolved fields in written order.
% local
% -spec xan_t18a_sfields(any(), any(), any(), boolean(), any(), any(), any()) -> any().
xan_t18a_sfields(Fs, Sv, Sk, Rclosed, Rows, Genv, Facc) ->
    case ((Fs =:= nil orelse Fs =:= []) orelse (Rows =:= nil orelse Rows =:= [])) of
        true -> al_cons(true, al_vec([Rows, Facc]));
        false ->
            xan_let_ok(
                (r(xan_t18a_sfield_rows(al_car(Fs), Sv, Sk, Rclosed, Rows, Genv, nil, nil)))(),
                xan_t18a_sfields(al_cdr(Fs), Sv, Sk, Rclosed, al_at(r, 0), Genv, xan_append_fast(Facc, al_at(r, 1)))
            )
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

