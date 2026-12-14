% [Alien pure view (erlang) | 220 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xal_thread_bad_head_p/1, xal_has_thread_loop/1, xal_thread_used_loop/2, xal_thread_fresh/2, xal_thread_apply_step/2, xal_thread_build_letstar/5, xal_thread_expand_list/4, xal_thread_expand_bnds/4, xal_thread_expand_cond/4, xal_thread_expand_case/4, xal_thread_expand_match/4, xal_thread_expand_expr/3, xal_thread_expand_params/4, xal_thread_expand_rest/3, xal_thread_expand_top_loop/4, xal_expand_thread_forms/1, xal_fail_mv4/1, xal_pat_has_or_p/1, xal_pats_have_or_p/1, xal_pat_disj_count/1, xal_pat_disj_count_sum/2, xal_pat_disj_count_prod/2, xal_pat_disjuncts/1, xal_pat_disjuncts_alts/2, xal_pat_combos/1, xal_pat_combos_each/3, xal_cons_each/2, xal_mnorm_pat/1, xal_mnorm_clauses/2, xal_mnorm_match_form/1, xal_mnorm_eval/2, xal_mnorm_cont/2, xal_fail_vec4/1, xal_collect_stk_from_defuns/2, xal_collect_stk_from_laws/2, xal_translate_validate/5, xal_collect_req_names/3, xal_find_req_mention/2, xal_check_untyped_req_calls/3, xal_translate_emit_opts/8, xal_translate_emit/6, xal_roots_prune/2, xal_translate_program_opts/3, xal_translate_program_roots/4, xal_translate_program/2, xal_t9c_precheck_raw/1]).

%% Rejects special forms and declarations from being used as thread-last (`->>`) pipeline steps.
xal_thread_bad_head_p(Hn) ->
    ((Hn =:= "quote") orelse
        (Hn =:= "__xa_vec_lit") orelse
        (Hn =:= "if") orelse
        (Hn =:= "cond") orelse
        (Hn =:= "case") orelse
        (Hn =:= "match") orelse
        (Hn =:= "recv-match") orelse
        (Hn =:= "if-some") orelse
        (Hn =:= "when-some") orelse
        (Hn =:= "if-match") orelse
        (Hn =:= "when-match") orelse
        (Hn =:= "pack-dyn") orelse
        (Hn =:= "let") orelse
        (Hn =:= "let*") orelse
        (Hn =:= "par-let") orelse
        (Hn =:= "mv-let") orelse
        (Hn =:= "bind") orelse
        (Hn =:= "lambda") orelse
        (Hn =:= "progn") orelse
        (Hn =:= "and") orelse
        (Hn =:= "or") orelse
        (Hn =:= "def") orelse
        (Hn =:= "defun") orelse
        (Hn =:= "def-") orelse
        (Hn =:= "defun-local") orelse
        (Hn =:= "struct") orelse
        (Hn =:= "defstruct") orelse
        (Hn =:= "newtype") orelse
        (Hn =:= "data") orelse
        (Hn =:= "module") orelse
        (Hn =:= "import") orelse
        (Hn =:= "export") orelse
        (Hn =:= "setq") orelse
        (Hn =:= "defvar") orelse
        (Hn =:= "while") orelse
        (Hn =:= "with-arena") orelse
        (Hn =:= "catch-return") orelse
        (Hn =:= "return-val") orelse
        (Hn =:= "values") orelse
        (Hn =:= "future") orelse
        (Hn =:= "map") orelse
        (Hn =:= "->>") orelse
        (Hn =:= "quasiquote") orelse
        (Hn =:= "unquote") orelse
        (Hn =:= "unquote-splicing") orelse
        (Hn =:= "defmacro") orelse
        (Hn =:= "nil") orelse
        (Hn =:= "t")).

%% Fast scan checking whether any form in the program mentions the `->>` threading macro.
xal_has_thread_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case (E =:= '->>') of
                true -> true;
                false -> case (is_list(E) andalso E =/= []) of
                    true -> xal_has_thread_loop([al_car(E) | al_cons(al_cdr(E), Rem)]);
                    false -> xal_has_thread_loop(Rem)
                end
            end
    end.

%% Collects every symbol appearing in the program so fresh `->>` temp bindings (`__th_N`) cannot capture user vars.
xal_thread_used_loop(Stk, Used) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Used;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(E) of
                true -> xal_thread_used_loop(Rem, al_put(Used, string:lowercase(al_str(E)), true));
                false -> case (is_list(E) andalso E =/= []) of
                    true -> xal_thread_used_loop([al_car(E) | al_cons(al_cdr(E), Rem)], Used);
                    false -> xal_thread_used_loop(Rem, Used)
                end
            end
    end.

%% Allocates the next hygienic `__th_N` temporary symbol not present in the program's used-symbol set.
xal_thread_fresh(N, Used) ->
    Nm = ("__th_" ++ al_str(N)),
    case maps:is_key(Nm, Used) of
        true -> xal_thread_fresh(al_wrap((N + 1)), Used);
        false -> {values, al_sym(Nm), al_wrap((N + 1)), al_put(Used, Nm, true)}
    end.

%% Appends the threaded temporary symbol as the last argument of one `->>` step (bare fn or call list).
xal_thread_apply_step(St, Tsym) ->
    case is_atom(St) of
        true -> case ((St =:= nil orelse St =:= []) orelse
            (St =:= true) orelse
            al_truthy(xal_thread_bad_head_p(string:lowercase(al_str(St))))) of
            true -> al_cons(nil, ("Invalid ->> step: " ++ format_sexp(St)));
            false -> [true | [St, Tsym]]
        end;
        false -> case ((is_list(St) andalso St =/= []) andalso al_truthy(xal_proper_list_p(St))) of
            true -> Shd = al_car(St),
            case ((is_list(Shd) andalso Shd =/= []) orelse
                (is_atom(Shd) andalso
                    (not (Shd =:= nil orelse Shd =:= [])) andalso
                    (not (Shd =:= true)) andalso
                    (not al_truthy(xal_thread_bad_head_p(string:lowercase(al_str(Shd))))))) of
                true -> al_cons(true, (St ++ [Tsym]));
                false -> al_cons(nil, ("Invalid ->> step: " ++ format_sexp(St)))
            end;
            false -> al_cons(nil, ("Invalid ->> step: " ++ format_sexp(St)))
        end
    end.

%% Lowers a multi-step `->>` pipeline into a hygienic `let*` chain matching the compiler's `->>` expansion.
xal_thread_build_letstar(Steps, PrevSym, N, Used, Acc) ->
    Ar = xal_thread_apply_step(al_car(Steps), PrevSym),
    case al_null(al_car(Ar)) of
        true -> {values, nil, al_cdr(Ar), N, Used};
        false -> case al_null(al_cdr(Steps)) of
            true -> {values, true, ['let*', lists:reverse(Acc), al_cdr(Ar)], N, Used};
            false -> {values, Nsym, N1, U1} = xal_thread_fresh(N, Used),
            xal_thread_build_letstar(al_cdr(Steps), Nsym, N1, U1, al_cons([Nsym, al_cdr(Ar)], Acc))
        end
    end.

%% Expands `->>` forms across a list of argument or body expressions while threading the hygiene counter.
xal_thread_expand_list(Xs, N, Used, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> {values, true, lists:reverse(Acc), N, Used};
        false ->
            {values, Ok, V, N1, U1} = xal_thread_expand_expr(al_car(Xs), N, Used),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, V, N1, U1};
                false -> xal_thread_expand_list(al_cdr(Xs), N1, U1, al_cons(V, Acc))
            end
    end.

%% Expands `->>` forms inside `let`/`let*`/`par-let` initializer expressions.
xal_thread_expand_bnds(Bnds, N, Used, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, true, lists:reverse(Acc), N, Used};
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso
                al_truthy(xal_proper_list_p(B)) andalso
                (xal_proper_list_len(B) =:= 2)) of
                true ->
                    {values, Ok, Rv, N1, U1} = xal_thread_expand_expr(al_car(al_cdr(B)), N, Used),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, Rv, N1, U1};
                        false -> xal_thread_expand_bnds(al_cdr(Bnds), N1, U1, al_cons([al_car(B), Rv], Acc))
                    end;
                false -> xal_thread_expand_bnds(al_cdr(Bnds), N, Used, al_cons(B, Acc))
            end
    end.

%% Expands `->>` forms across all test and body expressions of `cond` clauses.
xal_thread_expand_cond(Cls, N, Used, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> {values, true, lists:reverse(Acc), N, Used};
        false ->
            Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xal_proper_list_p(Cl))) of
                true ->
                    {values, Ok, Cl2, N1, U1} = xal_thread_expand_list(Cl, N, Used, nil),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, Cl2, N1, U1};
                        false -> xal_thread_expand_cond(al_cdr(Cls), N1, U1, al_cons(Cl2, Acc))
                    end;
                false -> xal_thread_expand_cond(al_cdr(Cls), N, Used, al_cons(Cl, Acc))
            end
    end.

%% Expands `->>` forms inside `case` clause bodies without altering datum key lists.
xal_thread_expand_case(Cls, N, Used, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> {values, true, lists:reverse(Acc), N, Used};
        false ->
            Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xal_proper_list_p(Cl))) of
                true ->
                    {values, Ok, B2, N1, U1} = xal_thread_expand_list(al_cdr(Cl), N, Used, nil),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, B2, N1, U1};
                        false -> xal_thread_expand_case(al_cdr(Cls), N1, U1, al_cons(al_cons(al_car(Cl), B2), Acc))
                    end;
                false -> xal_thread_expand_case(al_cdr(Cls), N, Used, al_cons(Cl, Acc))
            end
    end.

%% Expands `->>` forms inside `match` `:when` guards and arm bodies while leaving patterns intact.
xal_thread_expand_match(Cls, N, Used, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> {values, true, lists:reverse(Acc), N, Used};
        false ->
            Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso
                al_truthy(xal_proper_list_p(Cl)) andalso
                al_pairp(al_cdr(Cl))) of
                true ->
                    Pat = al_car(Cl),
                    Rest = al_cdr(Cl),
                    case (is_atom(al_car(Rest)) andalso
                        (string:lowercase(al_str(al_car(Rest))) =:= ":when") andalso
                        al_pairp(al_cdr(Rest)) andalso
                        al_pairp(al_cdr(al_cdr(Rest)))) of
                        true ->
                            {values, Ok, G2, N1, U1} = xal_thread_expand_expr(al_car(al_cdr(Rest)), N, Used),
                            case (Ok =:= nil orelse Ok =:= []) of
                                true -> {values, nil, G2, N1, U1};
                                false ->
                                    {values, Ok2, B2, N2, U2} = xal_thread_expand_list(al_cdr(al_cdr(Rest)), N1, U1, nil),
                                    case (Ok2 =:= nil orelse Ok2 =:= []) of
                                        true -> {values, nil, B2, N2, U2};
                                        false -> xal_thread_expand_match(al_cdr(Cls), N2, U2, al_cons([Pat | [al_car(Rest) | al_cons(G2, B2)]], Acc))
                                    end
                            end;
                        false ->
                            {values, Ok_1, B2_1, N1_1, U1_1} = xal_thread_expand_list(Rest, N, Used, nil),
                            case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                                true -> {values, nil, B2_1, N1_1, U1_1};
                                false -> xal_thread_expand_match(al_cdr(Cls), N1_1, U1_1, al_cons(al_cons(Pat, B2_1), Acc))
                            end
                    end;
                false -> xal_thread_expand_match(al_cdr(Cls), N, Used, al_cons(Cl, Acc))
            end
    end.

%% Recursively expands every `->>` expression into hygienic `let*` chains while skipping quoted datums.
xal_thread_expand_expr(Expr, N, Used) ->
    case (not (is_list(Expr) andalso Expr =/= [])) of
        true -> {values, true, Expr, N, Used};
        false -> case (not al_truthy(xal_proper_list_p(Expr))) of
            true -> case (is_atom(al_car(Expr)) andalso (string:lowercase(al_str(al_car(Expr))) =:= "->>")) of
                true -> {values, nil, "Malformed ->>: improper argument list", N, Used};
                false -> {values, true, Expr, N, Used}
            end;
            false -> Hd = al_car(Expr),
            Args = al_cdr(Expr),
            case (not is_atom(Hd)) of
                true -> xal_thread_expand_list(Expr, N, Used, nil);
                false ->
                    Hn = string:lowercase(al_str(Hd)),
                    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                        true -> {values, true, Expr, N, Used};
                        false -> case (Hn =:= "->>") of
                            true -> case (Args =:= nil orelse Args =:= []) of
                                true -> {values, nil, "Syntax error: ->> requires at least 1 argument", N, Used};
                                false -> case al_null(al_cdr(Args)) of
                                    true -> xal_thread_expand_expr(al_car(Args), N, Used);
                                    false -> {values, Tsym, N1, U1} = xal_thread_fresh(N, Used),
                                    {values, Ok, Built, N2, U2} = xal_thread_build_letstar(al_cdr(Args), Tsym, N1, U1, [[Tsym, al_car(Args)]]),
                                    case (Ok =:= nil orelse Ok =:= []) of
                                        true -> {values, nil, Built, N2, U2};
                                        false -> xal_thread_expand_expr(Built, N2, U2)
                                    end
                                end
                            end;
                            false -> case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                al_truthy(xal_proper_list_p(al_car(Args)))) of
                                true -> {values, Ok_1, B2, N1_1, U1_1} = xal_thread_expand_bnds(al_car(Args), N, Used, nil),
                                case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                                    true -> {values, nil, B2, N1_1, U1_1};
                                    false ->
                                        {values, Ok2, Bd2, N2_1, U2_1} = xal_thread_expand_list(al_cdr(Args), N1_1, U1_1, nil),
                                        case (Ok2 =:= nil orelse Ok2 =:= []) of
                                            true -> {values, nil, Bd2, N2_1, U2_1};
                                            false -> {values, true, [Hd | al_cons(B2, Bd2)], N2_1, U2_1}
                                        end
                                end;
                                false -> case (((Hn =:= "mv-let") orelse (Hn =:= "bind")) andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    al_pairp(al_cdr(Args))) of
                                    true -> {values, Ok_2, P2, N1_2, U1_2} = xal_thread_expand_expr(al_car(al_cdr(Args)), N, Used),
                                    case (Ok_2 =:= nil orelse Ok_2 =:= []) of
                                        true -> {values, nil, P2, N1_2, U1_2};
                                        false ->
                                            {values, Ok2_1, Bd2_1, N2_2, U2_2} = xal_thread_expand_list(al_cdr(al_cdr(Args)), N1_2, U1_2, nil),
                                            case (Ok2_1 =:= nil orelse Ok2_1 =:= []) of
                                                true -> {values, nil, Bd2_1, N2_2, U2_2};
                                                false -> {values, true, [Hd | [al_car(Args) | al_cons(P2, Bd2_1)]], N2_2, U2_2}
                                            end
                                    end;
                                    false -> case ((Hn =:= "lambda") andalso (is_list(Args) andalso Args =/= [])) of
                                        true -> Rest = al_cdr(Args),
                                        case ((is_list(Rest) andalso Rest =/= []) andalso
                                            al_truthy(xal_arrow_sym_p(al_car(Rest))) andalso
                                            al_pairp(al_cdr(Rest)) andalso
                                            al_pairp(al_cdr(al_cdr(Rest)))) of
                                            true ->
                                                {values, Ok_3, Bd2_2, N1_3, U1_3} = xal_thread_expand_list(al_cdr(al_cdr(Rest)), N, Used, nil),
                                                case (Ok_3 =:= nil orelse Ok_3 =:= []) of
                                                    true -> {values, nil, Bd2_2, N1_3, U1_3};
                                                    false -> {values, true, [Hd | [al_car(Args) | [al_car(Rest) | al_cons(al_car(al_cdr(Rest)), Bd2_2)]]], N1_3, U1_3}
                                                end;
                                            false ->
                                                {values, Ok_4, Bd2_3, N1_4, U1_4} = xal_thread_expand_list(Rest, N, Used, nil),
                                                case (Ok_4 =:= nil orelse Ok_4 =:= []) of
                                                    true -> {values, nil, Bd2_3, N1_4, U1_4};
                                                    false -> {values, true, [Hd | al_cons(al_car(Args), Bd2_3)], N1_4, U1_4}
                                                end
                                        end;
                                        false -> case (Hn =:= "cond") of
                                            true -> {values, Ok_5, C2, N1_5, U1_5} = xal_thread_expand_cond(Args, N, Used, nil),
                                            case (Ok_5 =:= nil orelse Ok_5 =:= []) of
                                                true -> {values, nil, C2, N1_5, U1_5};
                                                false -> {values, true, al_cons(Hd, C2), N1_5, U1_5}
                                            end;
                                            false -> case ((Hn =:= "case") andalso (is_list(Args) andalso Args =/= [])) of
                                                true -> {values, Ok_6, K2, N1_6, U1_6} = xal_thread_expand_expr(al_car(Args), N, Used),
                                                case (Ok_6 =:= nil orelse Ok_6 =:= []) of
                                                    true -> {values, nil, K2, N1_6, U1_6};
                                                    false ->
                                                        {values, Ok2_2, C2_1, N2_3, U2_3} = xal_thread_expand_case(al_cdr(Args), N1_6, U1_6, nil),
                                                        case (Ok2_2 =:= nil orelse Ok2_2 =:= []) of
                                                            true -> {values, nil, C2_1, N2_3, U2_3};
                                                            false -> {values, true, [Hd | al_cons(K2, C2_1)], N2_3, U2_3}
                                                        end
                                                end;
                                                false -> case ((Hn =:= "match") andalso (is_list(Args) andalso Args =/= [])) of
                                                    true -> {values, Ok_7, S2, N1_7, U1_7} = xal_thread_expand_expr(al_car(Args), N, Used),
                                                    case (Ok_7 =:= nil orelse Ok_7 =:= []) of
                                                        true -> {values, nil, S2, N1_7, U1_7};
                                                        false ->
                                                            {values, Ok2_3, C2_2, N2_4, U2_4} = xal_thread_expand_match(al_cdr(Args), N1_7, U1_7, nil),
                                                            case (Ok2_3 =:= nil orelse Ok2_3 =:= []) of
                                                                true -> {values, nil, C2_2, N2_4, U2_4};
                                                                false -> {values, true, [Hd | al_cons(S2, C2_2)], N2_4, U2_4}
                                                            end
                                                    end;
                                                    false -> {values, Ok_8, A2, N1_8, U1_8} = xal_thread_expand_list(Args, N, Used, nil),
                                                    case (Ok_8 =:= nil orelse Ok_8 =:= []) of
                                                        true -> {values, nil, A2, N1_8, U1_8};
                                                        false -> {values, true, al_cons(Hd, A2), N1_8, U1_8}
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

%% Expands `->>` forms appearing inside parameter refinement predicates `(x ty pred)`.
xal_thread_expand_params(Ps, N, Used, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> {values, true, lists:reverse(Acc), N, Used};
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso
                al_truthy(xal_proper_list_p(P)) andalso
                (xal_proper_list_len(P) =:= 3)) of
                true ->
                    {values, Ok, Pr2, N1, U1} = xal_thread_expand_expr(al_nth(2, P), N, Used),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, Pr2, N1, U1};
                        false -> xal_thread_expand_params(al_cdr(Ps), N1, U1, al_cons([al_car(P), al_car(al_cdr(P)), Pr2], Acc))
                    end;
                false -> xal_thread_expand_params(al_cdr(Ps), N, Used, al_cons(P, Acc))
            end
    end.

%% Expands `->>` forms across a function's return refinement, contracts, and body after its parameter list.
xal_thread_expand_rest(Rest, N, Used) ->
    case ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (string:lowercase(al_str(al_car(Rest))) =:= "->") andalso
        al_pairp(al_cdr(Rest)) andalso
        al_pairp(al_cdr(al_cdr(Rest)))) of
        true -> Rt = al_car(al_cdr(Rest)),
        After = al_cdr(al_cdr(Rest)),
        {values, Ok, Rt2, N1, U1} = case ((is_list(Rt) andalso Rt =/= []) andalso
            al_truthy(xal_proper_list_p(Rt)) andalso
            (xal_proper_list_len(Rt) =:= 2) andalso
            al_pairp(al_car(al_cdr(Rt)))) of
            true ->
                {values, Okp, Pr2, Np, Up} = xal_thread_expand_expr(al_car(al_cdr(Rt)), N, Used),
                case (Okp =:= nil orelse Okp =:= []) of
                    true -> {values, nil, Pr2, Np, Up};
                    false -> {values, true, [al_car(Rt), Pr2], Np, Up}
                end;
            false -> {values, true, Rt, N, Used}
        end,
        case (Ok =:= nil orelse Ok =:= []) of
            true -> {values, nil, Rt2, N1, U1};
            false -> case ((is_list(After) andalso After =/= []) andalso
                al_truthy(xal_cap_form_p(al_car(After))) andalso
                al_pairp(al_cdr(After))) of
                true -> {values, Ok2, B2, N2, U2} = xal_thread_expand_list(al_cdr(After), N1, U1, nil),
                case (Ok2 =:= nil orelse Ok2 =:= []) of
                    true -> {values, nil, B2, N2, U2};
                    false -> {values, true, [al_car(Rest) | [Rt2 | al_cons(al_car(After), B2)]], N2, U2}
                end;
                false -> {values, Ok2_1, B2_1, N2_1, U2_1} = xal_thread_expand_list(After, N1, U1, nil),
                case (Ok2_1 =:= nil orelse Ok2_1 =:= []) of
                    true -> {values, nil, B2_1, N2_1, U2_1};
                    false -> {values, true, [al_car(Rest) | al_cons(Rt2, B2_1)], N2_1, U2_1}
                end
            end
        end;
        false -> case ((is_list(Rest) andalso Rest =/= []) andalso
            al_truthy(xal_cap_form_p(al_car(Rest))) andalso
            al_pairp(al_cdr(Rest))) of
            true -> {values, Ok_1, B2_2, N1_1, U1_1} = xal_thread_expand_list(al_cdr(Rest), N, Used, nil),
            case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                true -> {values, nil, B2_2, N1_1, U1_1};
                false -> {values, true, al_cons(al_car(Rest), B2_2), N1_1, U1_1}
            end;
            false -> xal_thread_expand_list(Rest, N, Used, nil)
        end
    end.

%% Expands `->>` across all top-level functions, laws, and expressions while leaving type declarations untouched.
xal_thread_expand_top_loop(Forms, N, Used, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                al_truthy(xal_proper_list_p(F)) andalso
                is_atom(al_car(F))) of
                true -> Hn = string:lowercase(al_str(al_car(F))),
                case ((Hn =:= "struct") orelse
                    (Hn =:= "defstruct") orelse
                    (Hn =:= "data") orelse
                    (Hn =:= "type") orelse
                    (Hn =:= "export") orelse
                    (Hn =:= "extern-c") orelse
                    (Hn =:= "export-c")) of
                    true -> xal_thread_expand_top_loop(al_cdr(Forms), N, Used, al_cons(F, Acc));
                    false -> case (((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) andalso
                        al_pairp(al_cdr(F)) andalso
                        al_pairp(al_cdr(al_cdr(F))) andalso
                        al_truthy(xal_proper_list_p(al_nth(2, F)))) of
                        true -> {values, Ok, Ps2, N1, U1} = xal_thread_expand_params(al_nth(2, F), N, Used, nil),
                        case (Ok =:= nil orelse Ok =:= []) of
                            true -> al_cons(nil, Ps2);
                            false ->
                                {values, Ok2, R2, N2, U2} = xal_thread_expand_rest(al_cdr(al_cdr(al_cdr(F))), N1, U1),
                                case (Ok2 =:= nil orelse Ok2 =:= []) of
                                    true -> al_cons(nil, R2);
                                    false ->
                                        xal_thread_expand_top_loop(
                                            al_cdr(Forms),
                                            N2,
                                            U2,
                                            al_cons([al_car(F) | [al_car(al_cdr(F)) | al_cons(Ps2, R2)]], Acc)
                                        )
                                end
                        end;
                        false -> case (((Hn =:= "law") orelse (Hn =:= "bidi-law") orelse (Hn =:= "verify-theorem")) andalso
                            (xal_proper_list_len(F) >= 5) andalso
                            is_atom(al_car(al_cdr(F))) andalso
                            al_truthy(xal_proper_list_p(al_nth(2, F)))) of
                            true -> {values, Ok1, L2, N1_1, U1_1} = xal_thread_expand_expr(al_nth(3, F), N, Used),
                            case (Ok1 =:= nil orelse Ok1 =:= []) of
                                true -> al_cons(nil, L2);
                                false ->
                                    {values, Ok2_1, R2_1, N2_1, U2_1} = xal_thread_expand_expr(al_nth(4, F), N1_1, U1_1),
                                    case (Ok2_1 =:= nil orelse Ok2_1 =:= []) of
                                        true -> al_cons(nil, R2_1);
                                        false ->
                                            xal_thread_expand_top_loop(
                                                al_cdr(Forms),
                                                N2_1,
                                                U2_1,
                                                al_cons([al_car(F) | [al_car(al_cdr(F)) | [al_nth(2, F) | [L2 | al_cons(R2_1, al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(F))))))]]]], Acc)
                                            )
                                    end
                            end;
                            false -> {values, Ok_1, F2, N1_2, U1_2} = xal_thread_expand_expr(F, N, Used),
                            case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                                true -> al_cons(nil, F2);
                                false -> xal_thread_expand_top_loop(al_cdr(Forms), N1_2, U1_2, al_cons(F2, Acc))
                            end
                        end
                    end
                end;
                false -> case ((is_list(F) andalso F =/= []) andalso
                    is_atom(al_car(F)) andalso
                    (string:lowercase(al_str(al_car(F))) =:= "->>")) of
                    true -> al_cons(nil, "Malformed ->>: improper argument list");
                    false -> xal_thread_expand_top_loop(al_cdr(Forms), N, Used, al_cons(F, Acc))
                end
            end
    end.

%% Top-level `->>` expansion pass running after module flattening so extractor and compiler desugar identically.
xal_expand_thread_forms(Forms) ->
    case (not al_truthy(xal_has_thread_loop([Forms]))) of
        true -> al_cons(true, Forms);
        false ->
            Used = xal_thread_used_loop([Forms], #{}),
            xal_thread_expand_top_loop(Forms, 1, Used, nil)
    end.

%% Returns a 4-value failure tuple `(nil msg 0 0)` for `xal-translate-program`.
xal_fail_mv4(Msg) ->
    {values, nil, Msg, 0, 0}.

%% Tests whether a pattern contains an `or` sub-pattern outside quoted data.
xal_pat_has_or_p(Pat) ->
    case (not (is_list(Pat) andalso Pat =/= [])) of
        true -> nil;
        false -> case (not al_truthy(xal_proper_list_p(Pat))) of
            true -> nil;
            false -> case ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit')) of
                true -> nil;
                false -> case (al_car(Pat) =:= 'or') of
                    true -> true;
                    false -> xal_pats_have_or_p(al_cdr(Pat))
                end
            end
        end
    end.

%% Tests whether any pattern in a list contains an `or` sub-pattern.
xal_pats_have_or_p(Pats) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> nil;
        false -> case al_truthy(xal_pat_has_or_p(al_car(Pats))) of
            true -> true;
            false -> xal_pats_have_or_p(al_cdr(Pats))
        end
    end.

%% Counts the or-free disjuncts of a pattern, saturating at 129 so huge products are never built.
xal_pat_disj_count(Pat) ->
    case ((not (is_list(Pat) andalso Pat =/= [])) orelse
        (not al_truthy(xal_proper_list_p(Pat))) orelse
        (al_car(Pat) =:= quote) orelse
        (al_car(Pat) =:= '__xa_vec_lit')) of
        true -> 1;
        false -> case (al_car(Pat) =:= 'or') of
            true -> xal_pat_disj_count_sum(al_cdr(Pat), 0);
            false -> xal_pat_disj_count_prod(al_cdr(Pat), 1)
        end
    end.

%% Saturating sum of the disjunct counts of `or` alternatives.
xal_pat_disj_count_sum(Alts, Acc) ->
    case (Acc > 128) of
        true -> 129;
        false -> case (Alts =:= nil orelse Alts =:= []) of
            true -> Acc;
            false -> xal_pat_disj_count_sum(al_cdr(Alts), al_wrap((Acc + xal_pat_disj_count(al_car(Alts)))))
        end
    end.

%% Saturating product of the disjunct counts of compound-pattern arguments (0 when an argument is an empty `or`).
xal_pat_disj_count_prod(Args, Acc) ->
    case (Acc =:= 0) of
        true -> 0;
        false -> case (Acc > 128) of
            true -> 129;
            false -> case (Args =:= nil orelse Args =:= []) of
                true -> Acc;
                false -> xal_pat_disj_count_prod(al_cdr(Args), al_wrap((Acc * xal_pat_disj_count(al_car(Args)))))
            end
        end
    end.

%% Lists a pattern's or-free disjuncts, leftmost `or` varying slowest (the compiler's distribution order).
xal_pat_disjuncts(Pat) ->
    case ((not (is_list(Pat) andalso Pat =/= [])) orelse
        (not al_truthy(xal_proper_list_p(Pat))) orelse
        (al_car(Pat) =:= quote) orelse
        (al_car(Pat) =:= '__xa_vec_lit')) of
        true -> [Pat];
        false -> case (al_car(Pat) =:= 'or') of
            true -> xal_pat_disjuncts_alts(al_cdr(Pat), nil);
            false -> xal_cons_each(al_car(Pat), xal_pat_combos(al_cdr(Pat)))
        end
    end.

%% Concatenates the disjuncts of each `or` alternative in order.
xal_pat_disjuncts_alts(Alts, Racc) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> lists:reverse(Racc);
        false -> xal_pat_disjuncts_alts(al_cdr(Alts), xal_rev_append(xal_pat_disjuncts(al_car(Alts)), Racc))
    end.

%% Cartesian product of the arguments' disjunct lists, leftmost argument varying slowest.
xal_pat_combos(Args) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> [nil];
        false ->
            Rest = xal_pat_combos(al_cdr(Args)),
            xal_pat_combos_each(xal_pat_disjuncts(al_car(Args)), Rest, nil)
    end.

%% Prefixes every combination in `rest` with each disjunct of the current argument, in order.
xal_pat_combos_each(Ds, Rest, Racc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> lists:reverse(Racc);
        false -> xal_pat_combos_each(al_cdr(Ds), Rest, xal_rev_append(xal_cons_each(al_car(Ds), Rest), Racc))
    end.

%% Conses `x` onto every list in `xss`.
xal_cons_each(X, Xss) ->
    case (Xss =:= nil orelse Xss =:= []) of
        true -> nil;
        false -> al_cons(al_cons(X, al_car(Xss)), xal_cons_each(X, al_cdr(Xss)))
    end.

%% Normalizes one match clause pattern: bare `else` -> `_`; nested `or`s distributed (empty `or`s are left for the
%% validator to reject; more than 128 disjuncts fails closed like the compiler).
xal_mnorm_pat(Pat) ->
    case (is_atom(Pat) andalso
        (not (Pat =:= nil orelse Pat =:= [])) andalso
        (string:lowercase(al_str(Pat)) =:= "else")) of
        true -> al_cons(true, '_');
        false -> case (not al_truthy(xal_pat_has_or_p(Pat))) of
            true -> al_cons(true, Pat);
            false -> N = xal_pat_disj_count(Pat),
            case (N =:= 0) of
                true -> al_cons(true, Pat);
                false -> case (N > 128) of
                    true -> al_cons(nil, "Match error: or-pattern expansion exceeds 128 branches");
                    false -> Ds = xal_pat_disjuncts(Pat),
                    al_cons(true, case al_null(al_cdr(Ds)) of
    true -> al_car(Ds);
    false -> al_cons('or', Ds)
end)
                end
            end
        end
    end.

%% Normalizes the pattern of every clause in a `match`/`recv-match` clause list (non-pattern entries kept).
xal_mnorm_clauses(Cls, Racc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, lists:reverse(Racc));
        false -> case (not (is_list(Cls) andalso Cls =/= [])) of
            true -> al_cons(true, xal_rev_append(Racc, Cls));
            false -> case (not al_pairp(al_car(Cls))) of
                true -> xal_mnorm_clauses(al_cdr(Cls), al_cons(al_car(Cls), Racc));
                false -> case (al_pairp(al_car(al_car(Cls))) andalso
                    is_atom(al_car(al_car(al_car(Cls)))) andalso
                    (string:lowercase(al_str(al_car(al_car(al_car(Cls))))) =:= ":after")) of
                    true -> xal_mnorm_clauses(al_cdr(Cls), al_cons(al_car(Cls), Racc));
                    false -> xal_let_ok(
                        (np(xal_mnorm_pat(al_car(al_car(Cls)))))(),
                        xal_mnorm_clauses(al_cdr(Cls), al_cons(al_cons(np, al_cdr(al_car(Cls))), Racc))
                    )
                end
            end
        end
    end.

%% Normalizes the clause patterns of one `match`/`recv-match` form.
xal_mnorm_match_form(E) ->
    case (al_car(E) =:= 'recv-match') of
        true -> xal_let_ok((ncls(xal_mnorm_clauses(al_cdr(E), nil)))(), [true | al_cons(al_car(E), ncls)]);
        false -> case al_pairp(al_cdr(E)) of
            true -> xal_let_ok(
                (ncls(xal_mnorm_clauses(al_cdr(al_cdr(E)), nil)))(),
                [true | [al_car(E) | al_cons(al_car(al_cdr(E)), ncls)]]
            );
            false -> al_cons(true, E)
        end
    end.

%% Explicit-stack rewriter applying `xal-mnorm-match-form` to every `match`/`recv-match` in an expression tree;
%% quoted data and `case` clause key datum lists are left untouched. Returns `(t . expr)` or `(nil . err)`.
xal_mnorm_eval(E, Kstk) ->
    case ((not (is_list(E) andalso E =/= [])) orelse
        (not al_truthy(xal_proper_list_p(E))) orelse
        (al_car(E) =:= quote) orelse
        (al_car(E) =:= '__xa_vec_lit') orelse
        (al_car(E) =:= quasiquote)) of
        true -> xal_mnorm_cont(al_cons(true, E), Kstk);
        false -> case ((al_car(E) =:= 'case') andalso al_pairp(al_cdr(E))) of
            true -> xal_mnorm_eval(al_car(al_cdr(E)), al_cons(al_vec([[al_car(E)], al_cdr(al_cdr(E)), true]), Kstk));
            false -> R = case ((al_car(E) =:= match) orelse (al_car(E) =:= 'recv-match')) of
                true -> xal_mnorm_match_form(E);
                false -> al_cons(true, E)
            end,
            case al_null(al_car(R)) of
                true -> R;
                false -> xal_mnorm_eval(al_car(al_cdr(R)), al_cons(al_vec([nil, al_cdr(al_cdr(R)), nil]), Kstk))
            end
        end
    end.

%% Continuation step of `xal-mnorm-eval` rebuilding normalized lists bottom-up while keeping `case` key datums verbatim.
xal_mnorm_cont(Res, Kstk) ->
    case al_null(al_car(Res)) of
        true -> Res;
        false -> case (Kstk =:= nil orelse Kstk =:= []) of
            true -> Res;
            false -> Fr = al_car(Kstk),
            Done = al_cons(al_cdr(Res), al_at(Fr, 0)),
            Todo = al_at(Fr, 1),
            IsCase = al_at(Fr, 2),
            case (Todo =:= nil orelse Todo =:= []) of
                true -> xal_mnorm_cont(al_cons(true, lists:reverse(Done)), al_cdr(Kstk));
                false -> case al_truthy(IsCase) of
                    true -> Cl = al_car(Todo),
                    Rem = al_cdr(Todo),
                    case ((is_list(Cl) andalso Cl =/= []) andalso
                        al_truthy(xal_proper_list_p(Cl)) andalso
                        al_pairp(al_cdr(Cl))) of
                        true ->
                            xal_mnorm_eval(
                                al_car(al_cdr(Cl)),
                                [al_vec([[al_car(Cl)], al_cdr(al_cdr(Cl)), nil]) | al_cons(al_vec([Done, Rem, true]), al_cdr(Kstk))]
                            );
                        false -> xal_mnorm_cont(al_cons(true, Cl), al_cons(al_vec([Done, Rem, true]), al_cdr(Kstk)))
                    end;
                    false -> xal_mnorm_eval(al_car(Todo), al_cons(al_vec([Done, al_cdr(Todo), nil]), al_cdr(Kstk)))
                end
            end
        end
    end.

%% Packs a 4-slot failure vector `(vec nil msg 0 0)` for arena-wrapped translation steps.
xal_fail_vec4(Msg) ->
    al_vec([nil, Msg, 0, 0]).

%% Push all defun bodies and `requires`/`ensures`/`decreases` clauses onto one flat worklist for shared static soundness gates.
xal_collect_stk_from_defuns(Defuns, Acc) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> Acc;
        false ->
            Drec = al_car(Defuns),
            xal_collect_stk_from_defuns(
                al_cdr(Defuns),
                xal_rev_append(
                    al_at(Drec, 6),
                    xal_rev_append(al_at(Drec, 7), xal_rev_append(al_at(Drec, 8), xal_rev_append(al_at(Drec, 2), Acc)))
                )
            )
    end.

%% Push both sides of every parsed law onto the shared static-validation expression worklist.
xal_collect_stk_from_laws(Laws, Acc) ->
    case (Laws =:= nil orelse Laws =:= []) of
        true -> Acc;
        false ->
            F = al_car(Laws),
            xal_collect_stk_from_laws(al_cdr(Laws), [al_nth(3, F) | al_cons(al_nth(4, F), Acc)])
    end.

%% Runs all static soundness and hygiene gates (duplicates, collisions, matches, div0, typed-vecs, type topo-sort).
xal_translate_validate(Tdecls, Defuns, Laws, TopOther, Tenv) ->
    Stk0 = xal_rev_append(TopOther, nil),
    Stk1 = xal_collect_stk_from_laws(Laws, Stk0),
    Stk2 = xal_collect_stk_from_defuns(Defuns, Stk1),
    xal_let_ok(
        (a__dup(xal_check_dup_tdecls_loop(Tdecls, #{}, #{})))(a__col(xal_check_lean_collisions(Tdecls, Defuns, Laws, Tenv)), a__mat(xal_check_match_dups_loop(Stk2, Tenv)), a__dz(xal_check_div0_loop(Stk2)), a__iv(xal_check_i64vec_parsed(Defuns, Laws, TopOther, Tenv)), a__in(xal_check_intnum_parsed(Defuns, Laws, TopOther, Tenv))),
        xal_topo_sort_tdecls(Tdecls)
    ).

%% PROOF-2: a function with `requires` carries a proof obligation at every call site, which only the
%% typed extraction generates (_h_req).  An untyped function (extracted to the AVal model) that calls
%% or references such a function would silently skip the obligation, so fail closed (same rule as
%% alien-verify: "cannot call typed/contracted function ... from untyped function").
%% Lists functions whose preconditions or proof-carrying signatures require a checked caller.
xal_collect_req_names(Defuns, Tenv, Acc) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> Acc;
        false -> case ((not al_null(al_at(al_car(Defuns), 6))) orelse
            al_truthy(xal_t14_signature_proof_p(al_car(Defuns), Tenv))) of
            true -> xal_collect_req_names(al_cdr(Defuns), Tenv, al_put(Acc, al_at(al_car(Defuns), 0), true));
            false -> xal_collect_req_names(al_cdr(Defuns), Tenv, Acc)
        end
    end.

%% Scans an untyped function body for any call or reference to a precondition-bearing function.
xal_find_req_mention(Stk, Reqs) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            case (E =:= nil orelse E =:= []) of
                true -> xal_find_req_mention(al_cdr(Stk), Reqs);
                false -> case is_atom(E) of
                    true -> case maps:is_key(E, Reqs) of
                        true -> E;
                        false -> xal_find_req_mention(al_cdr(Stk), Reqs)
                    end;
                    false -> case (is_list(E) andalso E =/= []) of
                        true -> xal_find_req_mention([al_car(E) | al_cons(al_cdr(E), al_cdr(Stk))], Reqs);
                        false -> case (is_tuple(E) andalso element(1, E) =:= al_vec) of
                            true -> xal_find_req_mention(al_cdr(Stk), Reqs);
                            false -> xal_find_req_mention(al_cdr(Stk), Reqs)
                        end
                    end
                end
            end
    end.

%% Enforces PROOF-2 by rejecting untyped functions that call or mention functions with unchecked `requires` contracts.
xal_check_untyped_req_calls(Defuns, Tsigs, Reqs) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> [true];
        false -> case maps:is_key(al_at(al_car(Defuns), 0), Tsigs) of
            true -> xal_check_untyped_req_calls(al_cdr(Defuns), Tsigs, Reqs);
            false -> Hit = xal_find_req_mention(al_at(al_car(Defuns), 2), Reqs),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xal_check_untyped_req_calls(al_cdr(Defuns), Tsigs, Reqs);
                false -> al_cons(nil, ("Lean verify error: untyped function '" ++ al_str(al_at(al_car(Defuns), 0)) ++ "' calls or references '" ++ al_str(Hit) ++ "' which has requires or a proof-carrying signature; add type annotations to the caller so the precondition is checked"))
            end
        end
    end.

%% Reject precondition-bearing references in laws: their AVal backend has no call-site proof arguments.
% local
% -spec xal_check_law_req_calls(list(any()), #{atom() => boolean()}) -> {boolean(), any()}.
xal_check_law_req_calls(Laws, Reqs) ->
    case (Laws =:= nil orelse Laws =:= []) of
        true -> [true];
        false ->
            Law = al_car(Laws),
            Hit = xal_find_req_mention([al_nth(3, Law), al_nth(4, Law)], Reqs),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xal_check_law_req_calls(al_cdr(Laws), Reqs);
                false -> al_cons(nil, ("Lean verify error: law '" ++ al_str(al_nth(1, Law)) ++ "' calls or references '" ++ al_str(Hit) ++ "' which has requires; use a typed ensures instead"))
            end
    end.

%% Returns the theorem name declared on the line starting at i (`theorem n` or `@[attr] theorem n`), or nil.
% local
% -spec xal_line_theorem_name(string(), integer(), integer()) -> any().
xal_line_theorem_name(S, I, Eol) ->
    AtP = string_eq_at(S, I, "@["),
    K = case al_truthy(string_eq_at(S, I, "theorem ")) of
        true -> al_wrap((I + 8));
        false -> case al_truthy(AtP) of
            true -> J = string_find(S, "] theorem ", I),
            case ((J >= 0) andalso (J < Eol)) of
                true -> al_wrap((J + 10));
                false -> -1
            end;
            false -> -1
        end
    end,
    case (K < 0) of
        true -> nil;
        false ->
            E = string_find(S, " ", K),
            case ((E < 0) orelse (E > Eol) orelse (E =:= K)) of
                true -> nil;
                false -> al_sub(S, K, E)
            end
    end.

%% Renders one `#print axioms` line per name, in reverse list order onto acc.
% local
% -spec xal_axiom_audit_lines(list(string()), list(string())) -> list(string()).
xal_axiom_audit_lines(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> xal_axiom_audit_lines(al_cdr(Names), al_cons(("#print axioms " ++ al_car(Names) ++ "\n"), Acc))
    end.

%% Collects, in reverse order, the public theorem names declared at line starts of s from byte i on.
% local
% -spec xal_collect_theorem_names(string(), integer(), list(string())) -> list(string()).
xal_collect_theorem_names(S, I, Acc) ->
    case (I >= al_len(S)) of
        true -> Acc;
        false ->
            Nl = bytes_find_byte(S, I, 10),
            Eol = case (Nl < 0) of
                true -> al_len(S);
                false -> Nl
            end,
            Nm = xal_line_theorem_name(S, I, Eol),
            Acc2 = case (Nm =:= nil orelse Nm =:= []) of
                true -> Acc;
                false -> al_cons(Nm, Acc)
            end,
            case (Nl < 0) of
                true -> Acc2;
                false -> xal_collect_theorem_names(S, al_wrap((Nl + 1)), Acc2)
            end
    end.

%% Renders a `#print axioms` line for each inlined prelude theorem when the body already audits its own theorems,
%% so a file that carries any audit command audits every public theorem it declares (full-coverage proof gate).
% local
% -spec xal_prelude_axiom_audits(string(), string(), any()) -> string().
xal_prelude_axiom_audits(SPre, Body, UsePre) ->
    case (al_truthy(UsePre) orelse (not al_truthy(xal_str_contains_p(Body, "\n#print axioms ")))) of
        true -> "";
        false ->
            Rnames = xal_collect_theorem_names(SPre, 0, nil),
            case (Rnames =:= nil orelse Rnames =:= []) of
                true -> "";
                false -> ("-- Axiom audits of the inlined prelude theorems\n" ++ string_join(xal_axiom_audit_lines(Rnames, nil), "") ++ "\n")
            end
    end.

%% Runs call-graph/SCC/fuel analysis and emits the Lean 4 namespace with either inline prelude or AlienPrelude .olean import;
%% `rec-preds` is the Lean text of the Wave-T15 record shape predicates, emitted after the type declarations.
xal_translate_emit_opts(ModName, Defuns, TdeclsOrd, Laws, DefMap, Tenv, UsePre, RecPreds) ->
    Cg = xal_build_callgraph_loop(Defuns, DefMap, #{}),
    Cyc = xal_find_cycles(Defuns, Cg),
    {values, Nf, Mut} = xal_fuel_closures(Cg, Cyc),
    {values, Nonf, Mutf, Wrapf} = xal_split_defuns_loop(Defuns, Nf, Mut, nil, nil, nil),
    NonfOrd = xal_topo_sort(Nonf, Cg),
    WrapfOrd = xal_topo_sort(Wrapf, Cg),
    CgNoself = xal_build_noself_cg_loop(Mutf, Cg, #{}),
    MutfOrd = xal_topo_sort(Mutf, CgNoself),
    SPre = case (UsePre =:= open) of
        true -> xal_emit_prelude_open(ModName);
        false -> case al_truthy(UsePre) of
            true -> xal_emit_prelude_import(ModName);
            false -> xal_emit_prelude(ModName)
        end
    end,
    STypes = xal_emit_type_decls_loop(TdeclsOrd, xal_tenv_smap(Tenv), xal_tenv_dmap(Tenv), nil),
    NonfRes = xal_emit_nonfuel_defuns_loop(NonfOrd, Nf, #{}, Tenv, Cg, nil),
    case al_null(al_at(NonfRes, 0)) of
        true -> al_vec([nil, al_at(NonfRes, 1), 0, 0]);
        false ->
            SNonf = al_at(NonfRes, 1),
            Tsigs1 = al_at(NonfRes, 2),
            SMut = case (Mutf =:= nil orelse Mutf =:= []) of
                true -> "";
                false -> case al_null(al_cdr(Mutf)) of
                    true -> xal_emit_mutual_defun(al_car(Mutf), Nf, Tenv);
                    false -> ("mutual\n" ++ xal_emit_defuns_loop(Mutf, 2, Nf, Tenv, nil) ++ "end\n\n")
                end
            end,
            SWrap = xal_emit_defuns_loop(WrapfOrd, 3, Nf, Tenv, nil),
            MutTRes = xal_emit_rec_typed_loop(MutfOrd, Cyc, Cg, Nf, Tsigs1, Tenv, nil),
            case al_null(al_at(MutTRes, 0)) of
                true -> al_vec([nil, al_at(MutTRes, 1), 0, 0]);
                false ->
                    WrapTRes = xal_emit_rec_typed_loop(WrapfOrd, Cyc, Cg, Nf, al_at(MutTRes, 2), Tenv, nil),
                    case al_null(al_at(WrapTRes, 0)) of
                        true -> al_vec([nil, al_at(WrapTRes, 1), 0, 0]);
                        false ->
                            Reqs = xal_collect_req_names(Defuns, Tenv, #{}),
                            Rq = xal_let_ok(
                                (a__c(xal_t14_check_untyped_ctors(Defuns, al_at(WrapTRes, 2), Tenv)))(),
                                case (al_len(Reqs) =:= 0) of
                                    true -> [true];
                                    false ->
                                        xal_let_ok(
                                            (a__r(xal_check_law_req_calls(Laws, Reqs)))(),
                                            xal_check_untyped_req_calls(Defuns, al_at(WrapTRes, 2), Reqs)
                                        )
                                end
                            ),
                            case al_null(al_car(Rq)) of
                                true -> al_vec([nil, al_cdr(Rq), 0, 0]);
                                false ->
                                    SRecT = (al_at(MutTRes, 1) ++ al_at(WrapTRes, 1)),
                                    SLaws = xal_emit_laws_loop(Laws, Nf, DefMap, Cg, Tenv, nil),
                                    Body = bytes_concat([STypes, RecPreds, SNonf, SMut, SWrap, SRecT, SLaws]),
                                    Out = bytes_concat([SPre, Body, xal_prelude_axiom_audits(SPre, Body, UsePre), "end ", ModName, "\n"]),
                                    Dcnt = xal_proper_list_len(Defuns),
                                    Lcnt = xal_count_lines(Out),
                                    al_vec([true, Out, Dcnt, Lcnt])
                            end
                    end
            end
    end.

%% Runs call-graph/SCC/fuel analysis and emits the standalone Lean 4 namespace with inline prelude.
xal_translate_emit(ModName, Defuns, TdeclsOrd, Laws, DefMap, Tenv) ->
    xal_translate_emit_opts(ModName, Defuns, TdeclsOrd, Laws, DefMap, Tenv, nil, "").

%% Test for a possible normalizer target before rebuilding ordinary programs. Dotted and quoted data can
%% trigger the slow path, but no match/recv-match head that the rewriter could visit is missed.
% local
% -spec xal_mnorm_needed_p(any(), list(any())) -> boolean().
xal_mnorm_needed_p(E, Pending) ->
    case (is_list(E) andalso E =/= []) of
        true -> Hd = al_car(E),
        case (Hd =:= match) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case (Hd =:= 'recv-match') of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        case (is_list(Hd) andalso Hd =/= []) of
                            true -> xal_mnorm_needed_p(Hd, al_cons(al_cdr(E), Pending));
                            false -> xal_mnorm_needed_p(al_cdr(E), Pending)
                        end
                end
        end;
        false -> case (Pending =:= nil orelse Pending =:= []) of
            true -> nil;
            false -> xal_mnorm_needed_p(al_car(Pending), al_cdr(Pending))
        end
    end.

%% Name of a top-level definition form (generic `(name a !e)` headers included), or nil for any other form.
% local
xal_roots_def_name(F) ->
    case ((is_list(F) andalso F =/= []) andalso
        al_pairp(al_cdr(F)) andalso
        ((al_car(F) =:= def) orelse
            (al_car(F) =:= 'def-') orelse
            (al_car(F) =:= defun) orelse
            (al_car(F) =:= 'defun-local'))) of
        true ->
            H = al_car(al_cdr(F)),
            case is_atom(H) of
                true -> H;
                false -> case ((is_list(H) andalso H =/= []) andalso is_atom(al_car(H))) of
                    true -> al_car(H);
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Indexes the definitions of a flattened program by name.
% local
xal_roots_def_map(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            Nm = xal_roots_def_name(al_car(Forms)),
            xal_roots_def_map(
                al_cdr(Forms),
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, Nm, al_car(Forms))
                end
            )
    end.

%% Definition names matching one requested root: the exact name, or a module-qualified `m/name` for `name`.
% local
xal_roots_matches(Root, Keys, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            K = al_str(al_car(Keys)),
            Hit = ((K =:= Root) orelse
                ((al_len(K) > al_len(Root)) andalso
                    (al_sub(K, al_wrap((al_len(K) - al_wrap((al_len(Root) + 1)))), al_len(K)) =:= ("/" ++ Root)))),
            xal_roots_matches(
                Root,
                al_cdr(Keys),
                case al_truthy(Hit) of
                    true -> al_cons(al_car(Keys), Acc);
                    false -> Acc
                end
            )
    end.

%% Resolves every root to exactly one definition, failing closed on a missing or ambiguous name.
% local
xal_roots_resolve_all(Roots, Keys, Acc) ->
    case (Roots =:= nil orelse Roots =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Ms = xal_roots_matches(al_car(Roots), Keys, nil),
            case (Ms =:= nil orelse Ms =:= []) of
                true -> al_cons(nil, ("--roots: no definition named " ++ al_car(Roots)));
                false -> case (not al_null(al_cdr(Ms))) of
                    true -> al_cons(nil, ("--roots: ambiguous definition name " ++ al_car(Roots)));
                    false -> xal_roots_resolve_all(al_cdr(Roots), Keys, al_cons(al_car(Ms), Acc))
                end
            end
    end.

%% Marks every definition reachable from the worklist: any symbol occurring in a kept body that names a definition
%% is kept (a conservative over-approximation of the call graph, so no callee is ever dropped).
% local
xal_roots_close(Stk, Defs, Keep) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Keep;
        false ->
            X = al_car(Stk),
            Rest = al_cdr(Stk),
            case (is_list(X) andalso X =/= []) of
                true -> xal_roots_close([al_car(X) | al_cons(al_cdr(X), Rest)], Defs, Keep);
                false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                    true -> xal_roots_close(xal_rev_append(lists:reverse(xal_vec_to_list(X)), Rest), Defs, Keep);
                    false -> case (is_atom(X) andalso
                        (not (X =:= nil orelse X =:= [])) andalso
                        maps:is_key(X, Defs) andalso
                        (not maps:is_key(X, Keep))) of
                        true -> xal_roots_close(al_cons(maps:get(X, Defs, nil), Rest), Defs, al_put(Keep, X, true));
                        false -> xal_roots_close(Rest, Defs, Keep)
                    end
                end
            end
    end.

%% Keeps every non-definition form and exactly the definitions reachable from the roots, in source order.
% local
xal_roots_filter(Forms, Keep, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nm = xal_roots_def_name(al_car(Forms)),
            xal_roots_filter(
                al_cdr(Forms),
                Keep,
                case ((Nm =:= nil orelse Nm =:= []) orelse maps:is_key(Nm, Keep)) of
                    true -> al_cons(al_car(Forms), Acc);
                    false -> Acc
                end
            )
    end.

%% `--roots` slicing: prunes a flattened program to the call-graph closure of the named roots, failing closed on an
%% unknown root and re-running the non-UTF-8 literal check over what is kept (only pruned code may hold such bytes).
xal_roots_prune(Forms, Roots) ->
    Defs = xal_roots_def_map(Forms, #{}),
    xal_let_ok(
        (resolved(xal_roots_resolve_all(Roots, maps:keys(Defs), nil)))(),
        begin
            Keep = xal_roots_close(
                xal_list_map(fun(K) -> maps:get(K, Defs, nil) end, resolved),
                Defs,
                xal_roots_mark(resolved, #{})
            ),
            Kept = xal_roots_filter(Forms, Keep, nil),
            case al_truthy(xal_has_non_utf8_p([Kept])) of
                true -> al_cons(nil, xal_non_utf8_msg());
                false -> al_cons(true, Kept)
            end
        end
    ).

%% Seeds the reachability set with the resolved roots themselves.
% local
xal_roots_mark(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> xal_roots_mark(al_cdr(Names), al_put(Acc, al_car(Names), true))
    end.

%% End-to-end AST-to-Lean 4 pipeline with optional precompiled AlienPrelude import (for --self-test).
xal_translate_program_opts(Forms0, ModName, UsePre) ->
    xal_translate_program_roots(Forms0, ModName, UsePre, nil).

%% Pipeline core: `roots` (a list of definition names, or nil for the whole program) slices the flattened program
%% before the purity audit, so only the named definitions and their callees must have a Lean model.
xal_translate_program_roots(Forms0, ModName, UsePre, Roots) ->
    xal_let_ok_or(
        fun xal_fail_mv4/1,
        (a__internal(
            case al_truthy(xal_has_sym_loop([Forms0], '__xat_match_field')) of
                true -> al_cons(nil, "Type error: reserved ADT field marker");
                false -> case (not al_null(xal_t15_find_sym([Forms0], "__xal_t18_"))) of
                    true -> al_cons(nil, "Reserved extractor name is not allowed in source: __xal_t18_");
                    false -> [true]
                end
            end
        ))(t21af(xal_t21a_desugar(Forms0)), rf0(xal_t21_refine_desugar(t21af)), t18f(xal_t18a_desugar(xal_mv_box_forms(rf0))), nforms(
            case al_truthy(xal_mnorm_needed_p(t18f, nil)) of
                true -> xal_mnorm_eval(t18f, nil);
                false -> al_cons(true, t18f)
            end
        ), a__pc(xal_t9c_precheck_raw(nforms)), mforms(xal_expand_modules(nforms)), t21f(xal_t21_dyn_desugar(mforms, nforms, Roots)), t18bf(xal_t18b_desugar(t21f, Roots)), t15(xal_t15_desugar(t18bf)), tforms(xal_t9c_desugar(al_at(t15, 0))), forms1(xal_expand_thread_forms(tforms)), forms(
            case (Roots =:= nil orelse Roots =:= []) of
                true -> al_cons(true, forms1);
                false -> xal_roots_prune(forms1, Roots)
            end
        ), pinfo(xal_verify_purity_and_parse(forms))),
        begin
            Parsed = al_cdr(pinfo),
            {values, Defuns, Tdecls0, Laws, DefMap, Tenv00, TopOther} = xal_collect_parsed_loop(Parsed, nil, nil, nil, nil, #{}, #{}, #{}, #{}, #{}),
            {values, Tdecls, Tenv0} = xal_t21a_resolve_tenv(Tdecls0, Tenv00),
            Tenv = xal_tenv_with_rmap(Tenv0, al_at(t15, 2)),
            Vres = begin
                % with-arena
                xal_translate_validate(Tdecls, Defuns, Laws, TopOther, Tenv)
            end,
            case al_null(al_car(Vres)) of
                true -> {values, nil, al_cdr(Vres), 0, 0};
                false ->
                    T14 = xal_t14_check_unextracted(Parsed, TopOther, Defuns, Tenv, xal_t12_ctor_ref_names(forms)),
                    case al_null(al_car(T14)) of
                        true -> {values, nil, al_cdr(T14), 0, 0};
                        false ->
                            R = xal_translate_emit_opts(ModName, Defuns, al_cdr(Vres), Laws, DefMap, Tenv, UsePre, al_at(t15, 1)),
                            {values, al_at(R, 0), al_at(R, 1), al_at(R, 2), al_at(R, 3)}
                    end
            end
        end
    ).

%% End-to-end AST-to-Lean 4 pipeline: module expansion, `->>` desugaring, purity/soundness audits, and standalone emission.
xal_translate_program(Forms0, ModName) ->
    xal_translate_program_opts(Forms0, ModName, nil).

%% Lowercased head symbol of a list form; the empty string marks anything that is not a symbol-headed list.
% local
% -spec xal_t9c_head(any()) -> string().
xal_t9c_head(F) ->
    case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F)))) of
        true -> string:lowercase(al_str(al_car(F)));
        false -> ""
    end.

%% Push vector elements onto a worklist so the reserved-namespace scan inspects vector literals too.
% local
% -spec xal_t9c_push_vec(any(), integer(), list(any())) -> list(any()).
xal_t9c_push_vec(V, I, Stk) ->
    case (I < 0) of
        true -> Stk;
        false -> xal_t9c_push_vec(V, al_wrap((I - 1)), al_cons(al_at(V, I), Stk))
    end.

%% First symbol anywhere in the worklist that invades the generated `__xat_` namespace, or nil when user code
%% leaves the reserved namespace alone.
% local
% -spec xal_t9c_reserved_hit(list(any())) -> string() | nil.
xal_t9c_reserved_hit(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (is_atom(al_car(Stk)) andalso
            (not al_null(al_car(Stk))) andalso
            al_truthy(xal_str_contains_p(string:lowercase(al_str(al_car(Stk))), "__xat_"))) of
            true -> al_str(al_car(Stk));
            false -> case al_pairp(al_car(Stk)) of
                true -> xal_t9c_reserved_hit([caar(Stk) | al_cons(cdar(Stk), al_cdr(Stk))]);
                false -> case al_vecp(al_car(Stk)) of
                    true -> xal_t9c_reserved_hit(xal_t9c_push_vec(al_car(Stk), al_wrap((al_len(al_car(Stk)) - 1)), al_cdr(Stk)));
                    false -> xal_t9c_reserved_hit(al_cdr(Stk))
                end
            end
        end
    end.

%% Reports whether any `!`-sigil symbol occurs in a form, the gate that keeps trait methods and impl members pure.
% local
% -spec xal_t9c_has_bang(list(any())) -> boolean().
xal_t9c_has_bang(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_truthy(xal_sym_bang_p(al_car(Stk))) of
            true -> true;
            false -> case al_pairp(al_car(Stk)) of
                true -> xal_t9c_has_bang([caar(Stk) | al_cons(cdar(Stk), al_cdr(Stk))]);
                false -> xal_t9c_has_bang(al_cdr(Stk))
            end
        end
    end.

%% A 2+-element list anywhere in a def header tail is the `(tyvar Trait ...)` marker of a constrained generic.
% local
% -spec xal_t9c_has_constraint_p(any()) -> boolean().
xal_t9c_has_constraint_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Xs)) andalso
            al_truthy(xal_proper_list_p(al_car(Xs))) andalso
            (xal_proper_list_len(al_car(Xs)) >= 2)) of
            true -> true;
            false -> xal_t9c_has_constraint_p(al_cdr(Xs))
        end
    end.

%% Classifies a form as one of the three T9C constructs, returning nil for every ordinary top-level form.
% local
% -spec xal_t9c_kind(any()) -> any().
xal_t9c_kind(F) ->
    Hn = xal_t9c_head(F),
    case (Hn =:= "trait") of
        true -> trait;
        false -> case (Hn =:= "impl") of
            true -> impl;
            false -> case (((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) andalso
                al_pairp(al_cdr(F)) andalso
                al_pairp(al_car(al_cdr(F))) andalso
                al_truthy(xal_proper_list_p(al_car(al_cdr(F)))) andalso
                al_truthy(xal_t9c_has_constraint_p(al_cdr(al_car(al_cdr(F)))))) of
                true -> generic;
                false -> nil
            end
        end
    end.

%% Lets programs without any trait construct skip the whole pass unchanged.
% local
% -spec xal_t9c_any_p(any()) -> boolean().
xal_t9c_any_p(Forms) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false -> case (not al_null(xal_t9c_kind(al_car(Forms)))) of
            true -> true;
            false -> xal_t9c_any_p(al_cdr(Forms))
        end
    end.

%% Residual guard against an UNFLATTENED module form reaching the trait pass. Module-scoped `(trait ...)` and
%% `(impl ...)` are fully modelled: the module flattener runs first and hands this pass the qualified `m/Name`
%% declarations, so this check can only fire on a module body the flattener did not rewrite.
% local
% -spec xal_t9c_check_modules(any(), boolean()) -> xal_respair().
xal_t9c_check_modules(Forms, Inmod) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> [true];
        false ->
            F = al_car(Forms),
            K = xal_t9c_kind(F),
            case (al_truthy(Inmod) andalso (not (K =:= nil orelse K =:= []))) of
                true -> al_cons(nil, ("Trait error: " ++ al_str(K) ++ " declarations inside a module are not yet modelled by Lean 4 extraction"));
                false -> case ((xal_t9c_head(F) =:= "module") andalso
                    al_truthy(xal_proper_list_p(F)) andalso
                    al_pairp(al_cdr(F))) of
                    true -> xal_let_ok(
                        (a__r(xal_t9c_check_modules(al_cdr(al_cdr(F)), true)))(),
                        xal_t9c_check_modules(al_cdr(Forms), Inmod)
                    );
                    false -> xal_t9c_check_modules(al_cdr(Forms), Inmod)
                end
            end
    end.

%% Splits a list after `n` elements so a def's signature prefix can be kept verbatim.
% local
% -spec xal_t9c_split_at(any(), integer(), list(any())) -> {any(), any()}.
xal_t9c_split_at(Xs, N, Acc) ->
    case ((N =< 0) orelse (not (is_list(Xs) andalso Xs =/= []))) of
        true -> al_cons(lists:reverse(Acc), Xs);
        false -> xal_t9c_split_at(al_cdr(Xs), al_wrap((N - 1)), al_cons(al_car(Xs), Acc))
    end.

%% Recognizes a def's effect annotation, either one `!tag` symbol or a parenthesized list of them.
% local
% -spec xal_t9c_eff_spec_p(any()) -> boolean().
xal_t9c_eff_spec_p(X) ->
    case xal_sym_bang_p(X) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(X) andalso X =/= []) of
                true ->
                    case al_truthy(xal_proper_list_p(X)) of
                        true ->
                            xal_list_all_p(fun(Y) -> xal_sym_bang_p(Y) end, X);
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Structural type comparison with ASCII case folding: an impl signature must equal the trait signature with
%% the trait type variable substituted.
% local
% -spec xal_t9c_type_eq_p(any(), any()) -> boolean().
xal_t9c_type_eq_p(A, B) ->
    case (is_atom(A) andalso is_atom(B)) of
        true -> (string:lowercase(al_str(A)) =:= string:lowercase(al_str(B)));
        false -> case ((is_list(A) andalso A =/= []) andalso (is_list(B) andalso B =/= [])) of
            true -> case al_truthy(xal_t9c_type_eq_p(al_car(A), al_car(B))) of
                true ->
                    xal_t9c_type_eq_p(al_cdr(A), al_cdr(B));
                false -> nil
            end;
            false -> (A =:= B)
        end
    end.

%% Compares two typed parameter lists position by position, ignoring the parameter names.
% local
% -spec xal_t9c_param_types_eq_p(any(), any()) -> boolean().
xal_t9c_param_types_eq_p(A, B) ->
    case ((not (is_list(A) andalso A =/= [])) andalso (not (is_list(B) andalso B =/= []))) of
        true -> true;
        false -> case ((not (is_list(A) andalso A =/= [])) orelse (not (is_list(B) andalso B =/= []))) of
            true -> nil;
            false -> case (not al_truthy(xal_t9c_type_eq_p(al_nth(1, al_car(A)), al_nth(1, al_car(B))))) of
                true -> nil;
                false -> xal_t9c_param_types_eq_p(al_cdr(A), al_cdr(B))
            end
        end
    end.

%% Parallel symbol substitution over a form tree, used for type instantiation and positional contract renaming;
%% quoted data is never rewritten.
% local
% -spec xal_t9c_subst(any(), #{string() => any()}) -> any().
xal_t9c_subst(E, Sub) ->
    case (is_atom(E) andalso (not (E =:= nil orelse E =:= []))) of
        true -> Low = string:lowercase(al_str(E)),
        case maps:is_key(Low, Sub) of
            true -> maps:get(Low, Sub, nil);
            false -> E
        end;
        false -> case (not (is_list(E) andalso E =/= [])) of
            true -> E;
            false -> case ((al_car(E) =:= quote) orelse (al_car(E) =:= quasiquote)) of
                true -> E;
                false -> xal_t9c_subst_list(E, Sub, nil)
            end
        end
    end.

%% Spine-iterative helper of the substituting tree walk, preserving any dotted tail.
% local
% -spec xal_t9c_subst_list(any(), #{string() => any()}, list(any())) -> any().
xal_t9c_subst_list(Xs, Sub, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> xal_rev_append(Acc, Xs);
            false -> xal_t9c_subst_list(al_cdr(Xs), Sub, al_cons(xal_t9c_subst(al_car(Xs), Sub), Acc))
        end
    end.

%% Parses a typed parameter list into `(name type)` pairs, rejecting bare or malformed trait parameters.
% local
% -spec xal_t9c_parse_params(any(), string(), #{string() => boolean()}, list(any())) -> xal_respair().
xal_t9c_parse_params(Ps, What, Seen, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> al_cons(nil, ("Trait error: malformed parameter list in " ++ What));
            false -> P = al_car(Ps),
            case (not ((is_list(P) andalso P =/= []) andalso
                al_truthy(xal_proper_list_p(P)) andalso
                (xal_proper_list_len(P) =:= 2) andalso
                is_atom(al_car(P)) andalso
                (not al_null(al_car(P))))) of
                true -> al_cons(nil, ("Trait error: every parameter of " ++ What ++ " must be a typed (name type) pair"));
                false ->
                    Low = string:lowercase(al_str(al_car(P))),
                    case maps:is_key(Low, Seen) of
                        true -> al_cons(nil, ("Trait error: duplicate parameter " ++ Low ++ " in " ++ What));
                        false -> case (Low =:= "result") of
                            true -> al_cons(nil, ("Trait error: " ++ What ++ " may not name a parameter result (result names the return value in contracts)"));
                            false -> xal_t9c_parse_params(al_cdr(Ps), What, al_put(Seen, Low, true), al_cons(P, Acc))
                        end
                    end
            end
        end
    end.

%% A trait method spec is bodyless: everything after the return type must be a `requires` or `ensures` contract.
% local
% -spec xal_t9c_only_contracts(any(), string()) -> xal_respair().
xal_t9c_only_contracts(Xs, What) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, true);
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> al_cons(nil, ("Trait error: malformed contract list in " ++ What));
            false -> case al_truthy(begin
                Hn = xal_t9c_head(al_car(Xs)),
                ((Hn =:= "requires") orelse (Hn =:= "ensures"))
            end) of
                true -> xal_t9c_only_contracts(al_cdr(Xs), What);
                false -> al_cons(nil, ("Trait error: " ++ What ++ " must be bodyless with only requires/ensures contracts"))
            end
        end
    end.

%% Splits a def tail into its leading contracts and the remaining body forms.
% local
% -spec xal_t9c_split_contracts(any(), list(any())) -> {any(), any()}.
xal_t9c_split_contracts(Xs, Acc) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        al_truthy(begin
            Hn = xal_t9c_head(al_car(Xs)),
            ((Hn =:= "requires") orelse (Hn =:= "ensures"))
        end)) of
        true -> xal_t9c_split_contracts(al_cdr(Xs), al_cons(al_car(Xs), Acc));
        false -> al_cons(lists:reverse(Acc), Xs)
    end.

%% A punctuation-only head is an operator spelling, never a legal trait method or constrained generic name,
%% so the reserved-name test requires at least one ASCII letter.
% local
% -spec xal_t9c_has_letter_p(string(), integer()) -> boolean().
xal_t9c_has_letter_p(S, I) ->
    case (I >= al_len(S)) of
        true -> nil;
        false -> case ((al_at(S, I) >= 97) andalso (al_at(S, I) =< 122)) of
            true -> true;
            false -> case ((al_at(S, I) >= 65) andalso (al_at(S, I) =< 90)) of
                true -> true;
                false -> xal_t9c_has_letter_p(S, al_wrap((I + 1)))
            end
        end
    end.

%% A trait method or constrained generic name becomes a call head during resolution, so a name that shadows a
%% builtin, special form, declaration keyword, contract clause or type name would redirect unrelated calls
%% into an impl and model a program the compiler never produces; such names are refused.
%% Rejects a name that would capture an unrelated call: a builtin, special form, declaration keyword, type
%% name, punctuation-only or `__` name.  A module-qualified `m/cmp` produced by the flattener is exempt from
%% the builtin and type-name checks (qualification already prevents capture) but keeps the `__` and
%% has-a-letter rules.
% local
% -spec xal_t9c_reserved_name_p(any()) -> boolean().
xal_t9c_reserved_name_p(Nm) ->
    case (not (is_atom(Nm) andalso (not (Nm =:= nil orelse Nm =:= [])) andalso (not (Nm =:= true)))) of
        true -> true;
        false ->
            Low = string:lowercase(al_str(Nm)),
            case al_truthy(xal_t9c_qual_name_p(Low)) of
                true -> xal_t9c_reserved_base_p(xal_t9c_base_name(Low));
                false ->
                    case xal_t9c_reserved_base_p(Low) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (xal_last_slash_loop(Low, 0, -1) >= 0)
                    end
            end
    end.

%% The reserved-name test on one unqualified name, applied to the BASE component of a flattened `m/cmp`
%% exactly as the compiler's own trait-method check does, so a module trait may not name a method `len`.
% local
% -spec xal_t9c_reserved_base_p(string()) -> boolean().
xal_t9c_reserved_base_p(Low) ->
    Nm = al_sym(Low),
    case xal_impure_op_p(Nm) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xal_pure_builtin_p(Nm) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xal_thread_bad_head_p(Low) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xal_known_type_sym_p(Nm) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xal_reserved_type_name_p(Nm) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case xal_rest_sym_p(Nm) of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (Low =:= "type") of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (Low =:= "trait") of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case (Low =:= "impl") of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case (Low =:= "result") of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case (Low =:= "->") of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case (Low =:= "_") of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case (Low =:= "law") of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            case (Low =:= "bidi-law") of
                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                _ ->
                                                                                                                    case (Low =:= "verify-theorem") of
                                                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                        _ ->
                                                                                                                            case (Low =:= "requires") of
                                                                                                                                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                                                _ ->
                                                                                                                                    case (Low =:= "ensures") of
                                                                                                                                        AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                                                                                                                                        _ ->
                                                                                                                                            case (Low =:= "decreases") of
                                                                                                                                                AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
                                                                                                                                                _ ->
                                                                                                                                                    case (Low =:= "extern-c") of
                                                                                                                                                        AlOr_19 when AlOr_19 =/= nil, AlOr_19 =/= false -> AlOr_19;
                                                                                                                                                        _ ->
                                                                                                                                                            case (Low =:= "export-c") of
                                                                                                                                                                AlOr_20 when AlOr_20 =/= nil, AlOr_20 =/= false -> AlOr_20;
                                                                                                                                                                _ ->
                                                                                                                                                                    case (Low =:= "recv-match") of
                                                                                                                                                                        AlOr_21 when AlOr_21 =/= nil, AlOr_21 =/= false -> AlOr_21;
                                                                                                                                                                        _ ->
                                                                                                                                                                            case (Low =:= "when") of
                                                                                                                                                                                AlOr_22 when AlOr_22 =/= nil, AlOr_22 =/= false -> AlOr_22;
                                                                                                                                                                                _ ->
                                                                                                                                                                                    case (Low =:= "unless") of
                                                                                                                                                                                        AlOr_23 when AlOr_23 =/= nil, AlOr_23 =/= false -> AlOr_23;
                                                                                                                                                                                        _ ->
                                                                                                                                                                                            case (Low =:= "assert") of
                                                                                                                                                                                                AlOr_24 when AlOr_24 =/= nil, AlOr_24 =/= false -> AlOr_24;
                                                                                                                                                                                                _ ->
                                                                                                                                                                                                    case (Low =:= "unquote") of
                                                                                                                                                                                                        AlOr_25 when AlOr_25 =/= nil, AlOr_25 =/= false -> AlOr_25;
                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                            case (Low =:= "unquote-splicing") of
                                                                                                                                                                                                                AlOr_26 when AlOr_26 =/= nil, AlOr_26 =/= false -> AlOr_26;
                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                    case (Low =:= "quasiquote") of
                                                                                                                                                                                                                        AlOr_27 when AlOr_27 =/= nil, AlOr_27 =/= false -> AlOr_27;
                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                            case xal_str_starts_with_p(Low, "__") of
                                                                                                                                                                                                                                AlOr_28 when AlOr_28 =/= nil, AlOr_28 =/= false -> AlOr_28;
                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                    (not al_truthy(xal_t9c_has_letter_p(Low, 0)))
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

%% Registers one struct field's generated accessor and `-with-` updater names.
% local
% -spec xal_t9c_put_field(any(), any(), #{string() => boolean()}) -> #{string() => boolean()}.
xal_t9c_put_field(Sn, Fn, Acc) ->
    al_put(al_put(Acc, string:lowercase(al_str(xal_struct_op_sym_get(Sn, Fn))), true), string:lowercase(al_str(xal_struct_op_sym_set(Sn, Fn))), true).

%% Registers every symbol of an `export` list so a module export cannot be captured after an unqualified import.
% local
% -spec xal_t9c_put_syms(any(), #{string() => boolean()}) -> #{string() => boolean()}.
xal_t9c_put_syms(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> case (is_atom(al_car(Xs)) andalso (not al_null(al_car(Xs))) andalso (not (al_car(Xs) =:= true))) of
            true -> xal_t9c_put_syms(al_cdr(Xs), al_put(Acc, string:lowercase(al_str(al_car(Xs))), true));
            false -> xal_t9c_put_syms(al_cdr(Xs), Acc)
        end
    end.

%% Collects a struct's field operator names in both the flat and parenthesized field-list spellings; a field
%% entry this pass cannot read fails the program closed rather than leaving a capturable free name.
% local
% -spec xal_t9c_struct_ops(any(), any(), #{string() => boolean()}) -> xal_respair().
xal_t9c_struct_ops(Sn, Flds, Acc) ->
    case (Flds =:= nil orelse Flds =:= []) of
        true -> al_cons(true, Acc);
        false -> case (not (is_list(Flds) andalso Flds =/= [])) of
            true -> al_cons(nil, "Trait error: unreadable struct field list; a trait method could capture its operators");
            false -> Fd = al_car(Flds),
            case (is_atom(Fd) andalso (not (Fd =:= nil orelse Fd =:= [])) andalso (not (Fd =:= true))) of
                true -> xal_t9c_struct_ops(Sn, al_cdr(Flds), xal_t9c_put_field(Sn, Fd, Acc));
                false -> case ((is_list(Fd) andalso Fd =/= []) andalso is_atom(al_car(Fd)) andalso (not al_null(al_car(Fd)))) of
                    true -> xal_t9c_struct_ops(Sn, al_cdr(Flds), xal_t9c_put_field(Sn, al_car(Fd), Acc));
                    false -> case ((is_list(Fd) andalso Fd =/= []) andalso al_pairp(al_car(Fd))) of
                        true -> xal_let_ok((inner(xal_t9c_struct_ops(Sn, Fd, Acc)))(), xal_t9c_struct_ops(Sn, al_cdr(Flds), inner));
                        false -> al_cons(nil, "Trait error: unreadable struct field; a trait method could capture its operators")
                    end
                end
            end
        end
    end.

%% Collects a `data` declaration's variant constructor names, bare nullary variants included, with each variant's
%% generated `<variant>-p` predicate (as the native verifier's `xan-t9c-sop-var` does); an unreadable variant fails the
%% program closed.
% local
% -spec xal_t9c_data_ops(any(), #{string() => boolean()}) -> xal_respair().
xal_t9c_data_ops(Vs, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> al_cons(true, Acc);
        false -> case (not (is_list(Vs) andalso Vs =/= [])) of
            true -> al_cons(nil, "Trait error: unreadable data variant list; a trait method could capture its constructors");
            false -> V = al_car(Vs),
            case (is_atom(V) andalso (not (V =:= nil orelse V =:= [])) andalso (not (V =:= true))) of
                true -> Vlow = string:lowercase(al_str(V)),
                xal_t9c_data_ops(al_cdr(Vs), al_put(al_put(Acc, Vlow, true), (Vlow ++ "-p"), true));
                false -> case ((is_list(V) andalso V =/= []) andalso is_atom(al_car(V)) andalso (not al_null(al_car(V)))) of
                    true -> Vlow_1 = string:lowercase(al_str(al_car(V))),
                    xal_let_ok(
                        (a(xal_t9c_var_field_ops(Vlow_1, al_cdr(V), al_put(al_put(Acc, Vlow_1, true), (Vlow_1 ++ "-p"), true))))(),
                        xal_t9c_data_ops(al_cdr(Vs), a)
                    );
                    false -> al_cons(nil, "Trait error: unreadable data variant; a trait method could capture its constructors")
                end
            end
        end
    end.

%% Registers the accessor names one data variant's fields generate, so no trait method can capture one.
% local
% -spec xal_t9c_var_field_ops(string(), any(), #{string() => boolean()}) -> xal_respair().
xal_t9c_var_field_ops(Vlow, Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> al_cons(true, Acc);
        false -> case (not (is_list(Fs) andalso Fs =/= [])) of
            true -> al_cons(nil, "Trait error: unreadable data variant field list; a trait method could capture its accessors");
            false -> case (al_pairp(al_car(Fs)) andalso al_pairp(al_car(al_car(Fs)))) of
                true -> xal_let_ok(
                    (inner(xal_t9c_var_field_ops(Vlow, al_car(Fs), Acc)))(),
                    xal_t9c_var_field_ops(Vlow, al_cdr(Fs), inner)
                );
                false -> case (al_pairp(al_car(Fs)) andalso
                    is_atom(al_car(al_car(Fs))) andalso
                    (not al_null(al_car(al_car(Fs))))) of
                    true -> xal_t9c_var_field_ops(
                        Vlow,
                        al_cdr(Fs),
                        al_put(Acc, (Vlow ++ "-" ++ string:lowercase(al_str(al_car(al_car(Fs))))), true)
                    );
                    false -> case (is_atom(al_car(Fs)) andalso (not al_null(al_car(Fs))) andalso (not (al_car(Fs) =:= true))) of
                        true -> xal_t9c_var_field_ops(
                            Vlow,
                            al_cdr(Fs),
                            al_put(Acc, (Vlow ++ "-" ++ string:lowercase(al_str(al_car(Fs)))), true)
                        );
                        false -> al_cons(nil, "Trait error: unreadable data variant field; a trait method could capture its accessors")
                    end
                end
            end
        end
    end.

%% Collects every call head a program's declarations introduce, generated struct and data operators, FFI
%% bindings, export lists and module bodies included (an unqualified import lands those at top level), so no
%% trait method or constrained generic can capture one of them.
% local
% -spec xal_t9c_decl_names(any(), #{string() => boolean()}) -> xal_respair().
xal_t9c_decl_names(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> al_cons(true, Acc);
        false ->
            F = al_car(Forms),
            Hn = xal_t9c_head(F),
            Hdr = case ((is_list(F) andalso F =/= []) andalso al_pairp(al_cdr(F))) of
                true -> al_car(al_cdr(F));
                false -> nil
            end,
            Nm = case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= [])) andalso (not (Hdr =:= true))) of
                true -> Hdr;
                false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
                    is_atom(al_car(Hdr)) andalso
                    (not al_null(al_car(Hdr)))) of
                    true -> al_car(Hdr);
                    false -> nil
                end
            end,
            Acc1 = case (Nm =:= nil orelse Nm =:= []) of
                true -> Acc;
                false -> al_put(Acc, string:lowercase(al_str(Nm)), true)
            end,
            case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
                true -> case (Nm =:= nil orelse Nm =:= []) of
                    true -> al_cons(nil, "Trait error: unreadable struct declaration; a trait method could capture its operators");
                    false ->
                        xal_let_ok(
                            (a(
                                xal_t9c_struct_ops(
                                    Nm,
                                    al_cdr(al_cdr(F)),
                                    al_put(al_put(Acc1, string:lowercase(al_str(xal_struct_op_sym_make(Nm))), true), string:lowercase(al_str(xal_struct_op_sym_pred(Nm))), true)
                                )
                            ))(),
                            xal_t9c_decl_names(al_cdr(Forms), a)
                        )
                end;
                false -> case (Hn =:= "data") of
                    true -> case (Nm =:= nil orelse Nm =:= []) of
                        true -> al_cons(nil, "Trait error: unreadable data declaration; a trait method could capture its constructors");
                        false ->
                            xal_let_ok(
                                (a(
                                    xal_t9c_data_ops(
                                        al_cdr(al_cdr(F)),
                                        al_put(Acc1, string:lowercase(al_str(xal_struct_op_sym_pred(Nm))), true)
                                    )
                                ))(),
                                xal_t9c_decl_names(al_cdr(Forms), a)
                            )
                    end;
                    false -> case (Hn =:= "module") of
                        true -> xal_let_ok((a(xal_t9c_decl_names(al_cdr(al_cdr(F)), Acc1)))(), xal_t9c_decl_names(al_cdr(Forms), a));
                        false -> case (Hn =:= "export") of
                            true -> xal_t9c_decl_names(al_cdr(Forms), xal_t9c_put_syms(al_cdr(F), Acc));
                            false -> case ((Hn =:= "type") orelse (Hn =:= "extern-c") orelse (Hn =:= "export-c") orelse (Hn =:= "defvar")) of
                                true -> xal_t9c_decl_names(al_cdr(Forms), Acc1);
                                false -> case (((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) andalso
                                    al_null(xal_t9c_kind(F))) of
                                    true -> xal_t9c_decl_names(al_cdr(Forms), Acc1);
                                    false -> xal_t9c_decl_names(al_cdr(Forms), Acc)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% True when at least one typed parameter of a trait method carries the trait's type variable.
% local
% -spec xal_t9c_params_have_tv_p(any(), string()) -> boolean().
xal_t9c_params_have_tv_p(Ps, Tvlow) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case al_truthy(begin
            Ty = al_nth(1, al_car(Ps)),
            (is_atom(Ty) andalso
                (not (Ty =:= nil orelse Ty =:= [])) andalso
                (string:lowercase(al_str(Ty)) =:= Tvlow))
        end) of
            true -> true;
            false -> xal_t9c_params_have_tv_p(al_cdr(Ps), Tvlow)
        end
    end.

%% True when a lowercased name is a module-qualified `mod/base` produced by the flattener: exactly one `/`,
%% with a non-empty module prefix and a non-empty base component.
% local
% -spec xal_t9c_qual_name_p(string()) -> boolean().
xal_t9c_qual_name_p(Low) ->
    Sl = xal_last_slash_loop(Low, 0, -1),
    ((Sl > 0) andalso
        (al_wrap((Sl + 1)) < al_len(Low)) andalso
        (Sl =:= xal_t9c_first_slash(Low, 0))).

%% Index of the first `/` byte of a name, or -1 when it has none.
% local
% -spec xal_t9c_first_slash(string(), integer()) -> integer().
xal_t9c_first_slash(S, I) ->
    case (I >= al_len(S)) of
        true -> -1;
        false -> case (al_at(S, I) =:= 47) of
            true -> I;
            false -> xal_t9c_first_slash(S, al_wrap((I + 1)))
        end
    end.

%% The unqualified base component of a flattened `mod/name`, the spelling the compiler's naming contract
%% uses for the METHOD component of an `__xat_impl_...` helper.
% local
% -spec xal_t9c_base_name(string()) -> string().
xal_t9c_base_name(Low) ->
    Sl = xal_last_slash_loop(Low, 0, -1),
    case (Sl < 0) of
        true -> Low;
        false -> al_sub(Low, al_wrap((Sl + 1)), al_len(Low))
    end.

%% Tests whether a symbol carries a `/`, the marker of a module-qualified name.
% local
% -spec xal_t9c_slash_sym_p(any()) -> boolean().
xal_t9c_slash_sym_p(S) ->
    (is_atom(S) andalso
        (not (S =:= nil orelse S =:= [])) andalso
        (not (S =:= true)) andalso
        (xal_last_slash_loop(string:lowercase(al_str(S)), 0, -1) >= 0)).

%% Rejects a hand-written `/` in a trait or trait-method declaration name before module flattening: only the
%% flattener may introduce the qualified `m/ord` spelling, so `(trait (Ord/x a) ...)` stays rejected.
% local
% -spec xal_t9c_precheck_trait_body(any()) -> xal_respair().
xal_t9c_precheck_trait_body(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> [true];
        false -> case al_truthy(xal_mod_super_kw_p(al_car(Xs))) of
            true -> case al_pairp(al_cdr(Xs)) of
                true -> xal_t9c_precheck_trait_body(al_cdr(al_cdr(Xs)));
                false -> [true]
            end;
            false -> case (al_pairp(al_car(Xs)) andalso
                al_truthy(xal_proper_list_p(al_car(Xs))) andalso
                al_pairp(al_cdr(al_car(Xs))) andalso
                is_atom(al_car(al_car(Xs))) andalso
                (not al_null(al_car(al_car(Xs))))) of
                true -> M = al_car(Xs),
                H = string:lowercase(al_str(al_car(M))),
                Nm = case ((H =:= "def") orelse (H =:= "defun")) of
                    true -> case al_pairp(al_car(al_cdr(M))) of
                        true -> al_car(al_car(al_cdr(M)));
                        false -> al_car(al_cdr(M))
                    end;
                    false -> case (H =:= ":type") of
                        true -> al_car(al_cdr(M));
                        false -> al_car(M)
                    end
                end,
                case al_truthy(xal_t9c_slash_sym_p(Nm)) of
                    true -> al_cons(nil, ("Trait error: invalid trait method name " ++ al_str(Nm)));
                    false -> xal_t9c_precheck_trait_body(al_cdr(Xs))
                end;
                false -> xal_t9c_precheck_trait_body(al_cdr(Xs))
            end
        end
    end.

%% Pre-flattening scan of one form (recursing into module bodies) for hand-written qualified trait names.
% local
% -spec xal_t9c_precheck_form(any()) -> xal_respair().
xal_t9c_precheck_form(F) ->
    Hn = xal_t9c_head(F),
    case (Hn =:= "module") of
        true -> case al_truthy(xal_proper_list_p(F)) of
            true -> xal_t9c_precheck_list(al_cdr(al_cdr(F)));
            false -> [true]
        end;
        false -> case (Hn =:= "trait") of
            true -> Hdr = case (al_truthy(xal_proper_list_p(F)) andalso al_pairp(al_cdr(F))) of
                true -> al_car(al_cdr(F));
                false -> nil
            end,
            case al_truthy(xal_t9c_slash_sym_p(
                case (is_list(Hdr) andalso Hdr =/= []) of
                    true -> al_car(Hdr);
                    false -> Hdr
                end
            )) of
                true -> al_cons(nil, ("Trait error: invalid trait name " ++ al_str(case (is_list(Hdr) andalso Hdr =/= []) of
    true -> al_car(Hdr);
    false -> Hdr
end)));
                false -> case al_truthy(xal_proper_list_p(F)) of
                    true -> xal_t9c_precheck_trait_body(al_cdr(al_cdr(F)));
                    false -> [true]
                end
            end;
            false -> [true]
        end
    end.

%% Threads the pre-flattening trait-name scan across a list of forms.
% local
% -spec xal_t9c_precheck_list(any()) -> xal_respair().
xal_t9c_precheck_list(Forms) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> [true];
        false -> xal_let_ok((r(xal_t9c_precheck_form(al_car(Forms))))(), xal_t9c_precheck_list(al_cdr(Forms)))
    end.

%% Wave-T11 entry point: refuses hand-written module-qualified trait and trait-method declaration names
%% before `xal-expand-modules` introduces the flattener's own `m/ord` and `m/cmp` spellings.
% -spec xal_t9c_precheck_raw(any()) -> xal_respair().
xal_t9c_precheck_raw(Forms) ->
    xal_t9c_precheck_list(Forms).

%% Validates one bodyless trait method spec and records its name, parameters, return type, contracts and an
%% empty default body.
% local
% -spec xal_t9c_parse_method(any(), atom(), string(), #{string() => boolean()}) -> xal_respair().
xal_t9c_parse_method(M, Tname, Tvlow, Decls) ->
    case (not ((is_list(M) andalso M =/= []) andalso
        al_truthy(xal_proper_list_p(M)) andalso
        (xal_proper_list_len(M) >= 4))) of
        true -> al_cons(nil, ("Trait error: malformed method spec in trait " ++ al_str(Tname)));
        false -> case (not (is_atom(al_car(M)) andalso (not al_null(al_car(M))) andalso (not (al_car(M) =:= true)))) of
            true -> al_cons(nil, ("Trait error: a method name in trait " ++ al_str(Tname) ++ " must be a symbol"));
            false -> case al_truthy(xal_t9c_reserved_name_p(al_car(M))) of
                true -> al_cons(nil, ("Trait error: reserved name: method " ++ al_str(al_car(M)) ++ " of trait " ++ al_str(Tname) ++ " shadows a builtin, special form, declaration keyword or type name"));
                false -> case maps:is_key(string:lowercase(al_str(al_car(M))), Decls) of
                    true -> al_cons(nil, ("Trait error: reserved name: method " ++ al_str(al_car(M)) ++ " of trait " ++ al_str(Tname) ++ " collides with a declaration or generated operator of this program"));
                    false -> case (not (al_nth(2, M) =:= '->')) of
                        true -> al_cons(nil, ("Trait error: method " ++ al_str(al_car(M)) ++ " of trait " ++ al_str(Tname) ++ " needs an explicit -> return type"));
                        false -> case al_truthy(xal_t9c_has_bang(M)) of
                            true -> al_cons(nil, ("Trait error: method " ++ al_str(al_car(M)) ++ " of trait " ++ al_str(Tname) ++ " may not carry an effect tag"));
                            false -> What = ("method " ++ al_str(al_car(M)) ++ " of trait " ++ al_str(Tname)),
                            Cs = al_cdr(al_cdr(al_cdr(al_cdr(M)))),
                            xal_let_ok(
                                (ps(xal_t9c_parse_params(al_car(al_cdr(M)), What, #{}, nil)))(a__c(xal_t9c_only_contracts(Cs, What))),
                                case (not al_truthy(xal_t9c_params_have_tv_p(ps, Tvlow))) of
                                    true -> al_cons(nil, ("Trait error: " ++ What ++ " has no receiver parameter of type " ++ Tvlow));
                                    false -> al_cons(true, al_vec([al_car(M), ps, al_nth(3, M), Cs, nil]))
                                end
                            )
                        end
                    end
                end
            end
        end
    end.

%% Validates a trait DEFAULT method `(def m ((x a) ...) -> R contracts... body...)`: an impl that omits the
%% method inherits this body, instantiated and verified at the impl's concrete type.
% local
% -spec xal_t9c_parse_default_method(any(), atom(), string(), #{string() => boolean()}) -> xal_respair().
xal_t9c_parse_default_method(D, Tname, Tvlow, Decls) ->
    case (not ((is_list(D) andalso D =/= []) andalso
        al_truthy(xal_proper_list_p(D)) andalso
        (xal_proper_list_len(D) >= 5))) of
        true -> al_cons(nil, ("Trait error: malformed default method in trait " ++ al_str(Tname)));
        false -> case (not (is_atom(al_car(al_cdr(D))) andalso
            (not al_null(al_car(al_cdr(D)))) andalso
            (not (al_car(al_cdr(D)) =:= true)))) of
            true -> al_cons(nil, ("Trait error: a default method of trait " ++ al_str(Tname) ++ " needs a plain symbol name (no type parameters)"));
            false -> case al_truthy(xal_t9c_has_bang(D)) of
                true -> al_cons(nil, ("Trait error: default method " ++ al_str(al_car(al_cdr(D))) ++ " of trait " ++ al_str(Tname) ++ " may not carry an effect tag"));
                false -> Nm = al_car(al_cdr(D)),
                Rest = al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(D))))),
                Sp = xal_t9c_split_contracts(Rest, nil),
                Cs = al_car(Sp),
                Body = al_cdr(Sp),
                Hdr = [Nm | [al_nth(2, D) | ['->' | al_cons(al_nth(4, D), Cs)]]],
                case (not (al_nth(3, D) =:= '->')) of
                    true -> al_cons(nil, ("Trait error: default method " ++ al_str(Nm) ++ " of trait " ++ al_str(Tname) ++ " needs an explicit -> return type"));
                    false -> case (Body =:= nil orelse Body =:= []) of
                        true -> al_cons(nil, ("Trait error: default method " ++ al_str(Nm) ++ " of trait " ++ al_str(Tname) ++ " has no body"));
                        false -> xal_let_ok(
                            (mr(xal_t9c_parse_method(Hdr, Tname, Tvlow, Decls)))(),
                            al_cons(true, al_vec([al_at(mr, 0), al_at(mr, 1), al_at(mr, 2), al_at(mr, 3), Body]))
                        )
                    end
                end
            end
        end
    end.

%% Collects a trait's method specs and default methods, enforcing name uniqueness inside the trait and across
%% every declared trait.
% local
% -spec xal_t9c_parse_methods(any(), atom(), string(), #{string() => string()}, #{string() => boolean()}, list(any())) -> xal_respair().
xal_t9c_parse_methods(Ms, Tname, Tvlow, Owners, Decls, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> [true | al_cons(lists:reverse(Acc), Owners)];
        false -> case (not (is_list(Ms) andalso Ms =/= [])) of
            true -> al_cons(nil, ("Trait error: malformed method list in trait " ++ al_str(Tname)));
            false -> xal_let_ok(
                (mr(
                    case al_truthy(xal_t9c_dflt_method_p(al_car(Ms))) of
                        true -> xal_t9c_parse_default_method(al_car(Ms), Tname, Tvlow, Decls);
                        false -> xal_t9c_parse_method(al_car(Ms), Tname, Tvlow, Decls)
                    end
                ))(),
                begin
                    Low = string:lowercase(al_str(al_at(mr, 0))),
                    case maps:is_key(Low, Owners) of
                        true -> al_cons(nil, ("Trait error: duplicate trait method name " ++ Low));
                        false ->
                            xal_t9c_parse_methods(
                                al_cdr(Ms),
                                Tname,
                                Tvlow,
                                al_put(Owners, Low, string:lowercase(al_str(Tname))),
                                Decls,
                                al_cons(mr, Acc)
                            )
                    end
                end
            )
        end
    end.

%% Recognizes a trait body element written as a full `(def ...)`, which declares a DEFAULT method.
% local
% -spec xal_t9c_dflt_method_p(any()) -> boolean().
xal_t9c_dflt_method_p(M) ->
    H = xal_t9c_head(M),
    ((H =:= "def") orelse (H =:= "defun")).

%% Splits an optional leading `:super <supertraits>` option off a trait body, returning the lowercased
%% supertrait names and the remaining method list.
% local
% -spec xal_t9c_split_super(any(), atom(), string()) -> xal_respair().
xal_t9c_split_super(Xs, Tname, Tvlow) ->
    case (not ((is_list(Xs) andalso Xs =/= []) andalso al_truthy(xal_mod_super_kw_p(al_car(Xs))))) of
        true -> [true | al_cons(nil, Xs)];
        false -> case (not al_pairp(al_cdr(Xs))) of
            true -> al_cons(nil, ("Trait error: :super of trait " ++ al_str(Tname) ++ " needs a supertrait list"));
            false -> xal_let_ok(
                (a__a(xal_t9c_super_args_ok_p(al_car(al_cdr(Xs)), Tname, Tvlow)))(ss(xal_t9c_super_names(al_car(al_cdr(Xs)), Tname, nil))),
                [true | al_cons(ss, al_cdr(al_cdr(Xs)))]
            )
        end
    end.

%% A supertrait must be applied to the trait's OWN type variable: `:super (Eq a)` on `(trait (Ord a) ...)`,
%% never `(Eq i64)` or `(Eq b)`, which would name an unrelated instance.
% local
% -spec xal_t9c_super_args_ok_p(any(), atom(), string()) -> xal_respair().
xal_t9c_super_args_ok_p(Ss, Tname, Tvlow) ->
    case (not (is_list(Ss) andalso Ss =/= [])) of
        true -> [true];
        false -> case (is_atom(al_car(Ss)) andalso (not al_null(al_car(Ss))) andalso (not (al_car(Ss) =:= true))) of
            true -> case ((xal_proper_list_len(Ss) =:= 2) andalso
                is_atom(al_nth(1, Ss)) andalso
                (string:lowercase(al_str(al_nth(1, Ss))) =:= Tvlow)) of
                true -> [true];
                false -> al_cons(nil, ("Trait error: supertrait " ++ format_sexp(Ss) ++ " of trait " ++ al_str(Tname) ++ " must be applied to the trait type parameter " ++ Tvlow))
            end;
            false -> xal_t9c_super_args_list_ok_p(Ss, Tname, Tvlow)
        end
    end.

%% Checks every element of a `:super ((Eq a) (Show a))` list.
% local
% -spec xal_t9c_super_args_list_ok_p(any(), atom(), string()) -> xal_respair().
xal_t9c_super_args_list_ok_p(Ss, Tname, Tvlow) ->
    case (not (is_list(Ss) andalso Ss =/= [])) of
        true -> [true];
        false ->
            xal_let_ok(
                (a__r(xal_t9c_super_args_ok_p(al_car(Ss), Tname, Tvlow)))(),
                xal_t9c_super_args_list_ok_p(al_cdr(Ss), Tname, Tvlow)
            )
    end.

%% Reads one `:super` argument, accepting a single `(Eq a)` application or a list of them, and returning the
%% lowercased supertrait names.
% local
% -spec xal_t9c_super_names(any(), atom(), list(string())) -> xal_respair().
xal_t9c_super_names(Ss, Tname, Acc) ->
    case ((is_list(Ss) andalso Ss =/= []) andalso
        al_truthy(xal_proper_list_p(Ss)) andalso
        is_atom(al_car(Ss)) andalso
        (not al_null(al_car(Ss))) andalso
        (not (al_car(Ss) =:= true))) of
        true -> [true | [string:lowercase(al_str(al_car(Ss)))]];
        false -> case (Ss =:= nil orelse Ss =:= []) of
            true -> al_cons(nil, ("Trait error: empty :super list on trait " ++ al_str(Tname)));
            false -> case (is_list(Ss) andalso Ss =/= []) of
                true -> xal_t9c_super_names_loop(Ss, Tname, nil);
                false -> case (is_atom(Ss) andalso (not (Ss =:= nil orelse Ss =:= []))) of
                    true -> [true | [string:lowercase(al_str(Ss))]];
                    false -> al_cons(nil, ("Trait error: malformed :super list on trait " ++ al_str(Tname)))
                end
            end
        end
    end.

%% Reads every element of a `:super ((Eq a) (Show a))` list.
% local
% -spec xal_t9c_super_names_loop(any(), atom(), list(string())) -> xal_respair().
xal_t9c_super_names_loop(Ss, Tname, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not (is_list(Ss) andalso Ss =/= [])) of
            true -> al_cons(nil, ("Trait error: malformed :super list on trait " ++ al_str(Tname)));
            false -> S = al_car(Ss),
            case ((is_list(S) andalso S =/= []) andalso
                al_truthy(xal_proper_list_p(S)) andalso
                is_atom(al_car(S)) andalso
                (not al_null(al_car(S)))) of
                true -> xal_t9c_super_names_loop(al_cdr(Ss), Tname, al_cons(string:lowercase(al_str(al_car(S))), Acc));
                false -> case (is_atom(S) andalso (not (S =:= nil orelse S =:= [])) andalso (not (S =:= true))) of
                    true -> xal_t9c_super_names_loop(al_cdr(Ss), Tname, al_cons(string:lowercase(al_str(S)), Acc));
                    false -> al_cons(nil, ("Trait error: malformed supertrait in :super of trait " ++ al_str(Tname)))
                end
            end
        end
    end.

%% Validates a `(trait (Name tyvar) [:super ...] spec ...)` declaration and returns its record with the updated owner map.
% local
% -spec xal_t9c_parse_trait(any(), #{string() => string()}, #{string() => boolean()}) -> xal_respair().
xal_t9c_parse_trait(F, Owners, Decls) ->
    Hdr = case (al_truthy(xal_proper_list_p(F)) andalso al_pairp(al_cdr(F))) of
        true -> al_car(al_cdr(F));
        false -> nil
    end,
    case (not (al_truthy(xal_proper_list_p(F)) andalso (xal_proper_list_len(F) >= 3))) of
        true -> al_cons(nil, "Trait error: a trait needs a (TraitName tyvar) header and at least one method spec");
        false -> case (not ((is_list(Hdr) andalso Hdr =/= []) andalso
            al_truthy(xal_proper_list_p(Hdr)) andalso
            (xal_proper_list_len(Hdr) =:= 2) andalso
            is_atom(al_car(Hdr)) andalso
            (not al_null(al_car(Hdr))) andalso
            (not (al_car(Hdr) =:= true)))) of
            true -> al_cons(nil, "Trait error: malformed trait header, expected (TraitName tyvar)");
            false -> case (al_truthy(xal_decl_reserved_type_name_p(al_car(Hdr))) orelse
                (al_truthy(xal_known_type_sym_p(al_car(Hdr))) andalso
                    (not al_truthy(xal_num_type_p(al_car(Hdr))))) orelse
                al_truthy(begin
                    Low = string:lowercase(al_str(al_car(Hdr))),
                    ((xal_last_slash_loop(Low, 0, -1) >= 0) andalso (not al_truthy(xal_t9c_qual_name_p(Low))))
                end)) of
                true -> al_cons(nil, ("Trait error: invalid trait name " ++ al_str(al_car(Hdr))));
                false -> case (not al_truthy(xal_tparam_sym_valid_p(al_car(al_cdr(Hdr))))) of
                    true -> al_cons(nil, ("Trait error: invalid trait type parameter " ++ al_str(al_car(al_cdr(Hdr)))));
                    false -> xal_let_ok(
                        (sr(xal_t9c_split_super(al_cdr(al_cdr(F)), al_car(Hdr), string:lowercase(al_str(al_car(al_cdr(Hdr)))))))(),
                        case al_null(al_cdr(sr)) of
                            true -> al_cons(nil, ("Trait error: trait " ++ al_str(al_car(Hdr)) ++ " declares no method"));
                            false ->
                                xal_let_ok(
                                    (mr(
                                        xal_t9c_parse_methods(
                                            al_cdr(sr),
                                            al_car(Hdr),
                                            string:lowercase(al_str(al_car(al_cdr(Hdr)))),
                                            Owners,
                                            Decls,
                                            nil
                                        )
                                    ))(),
                                    [true | al_cons(al_vec([al_car(Hdr), al_car(al_cdr(Hdr)), al_car(mr), al_car(sr)]), al_cdr(mr))]
                                )
                        end
                    )
                end
            end
        end
    end.

%% First T9C pass: builds the trait table and the global method-to-trait owner map.
% local
% -spec xal_t9c_collect_traits(any(), #{string() => any()}, #{string() => string()}, #{string() => boolean()}) -> xal_respair().
xal_t9c_collect_traits(Forms, Traits, Owners, Decls) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> [true | al_cons(Traits, Owners)];
        false -> case (xal_t9c_kind(al_car(Forms)) =:= trait) of
            true -> xal_let_ok(
                (tr(xal_t9c_parse_trait(al_car(Forms), Owners, Decls)))(),
                begin
                    Low = string:lowercase(al_str(al_at(al_car(tr), 0))),
                    case maps:is_key(Low, Traits) of
                        true -> al_cons(nil, ("Trait error: duplicate trait declaration " ++ Low));
                        false -> xal_t9c_collect_traits(al_cdr(Forms), al_put(Traits, Low, al_car(tr)), al_cdr(tr), Decls)
                    end
                end
            );
            false -> xal_t9c_collect_traits(al_cdr(Forms), Traits, Owners, Decls)
        end
    end.

%% Finds a trait method record by its lowercased name.
% local
% -spec xal_t9c_find_method(list(any()), string()) -> any().
xal_t9c_find_method(Ms, Low) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case (string:lowercase(al_str(al_at(al_car(Ms), 0))) =:= Low) of
            true -> al_car(Ms);
            false -> xal_t9c_find_method(al_cdr(Ms), Low)
        end
    end.

%% Reports the first trait method an impl failed to define, so a partial impl can never reach the kernel.
% local
% -spec xal_t9c_missing_method(list(any()), #{string() => boolean()}) -> string() | nil.
xal_t9c_missing_method(Ms, Got) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case maps:is_key(string:lowercase(al_str(al_at(al_car(Ms), 0))), Got) of
            true -> xal_t9c_missing_method(al_cdr(Ms), Got);
            false -> string:lowercase(al_str(al_at(al_car(Ms), 0)))
        end
    end.

%% Splits an impl member def into its name, parameters, return type, own contracts and body forms.
% local
% -spec xal_t9c_parse_member(any(), string()) -> xal_respair().
xal_t9c_parse_member(D, What) ->
    case (not (xal_t9c_head(D) =:= "def")) of
        true -> al_cons(nil, ("Trait error: every member of " ++ What ++ " must be a `def` form"));
        false -> case (not (al_truthy(xal_proper_list_p(D)) andalso (xal_proper_list_len(D) >= 5))) of
            true -> al_cons(nil, ("Trait error: malformed member def in " ++ What));
            false -> case (not (is_atom(al_car(al_cdr(D))) andalso
                (not al_null(al_car(al_cdr(D)))) andalso
                (not (al_car(al_cdr(D)) =:= true)))) of
                true -> al_cons(nil, ("Trait error: a member of " ++ What ++ " must have a plain method name"));
                false -> case (not (al_nth(3, D) =:= '->')) of
                    true -> al_cons(nil, ("Trait error: member " ++ al_str(al_car(al_cdr(D))) ++ " of " ++ What ++ " needs an explicit -> return type"));
                    false -> case al_truthy(xal_t9c_has_bang(D)) of
                        true -> al_cons(nil, ("Trait error: member " ++ al_str(al_car(al_cdr(D))) ++ " of " ++ What ++ " may not carry an effect tag"));
                        false -> Rest = al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(D))))),
                        Sp = xal_t9c_split_contracts(Rest, nil),
                        case (not al_pairp(al_cdr(Sp))) of
                            true -> al_cons(nil, ("Trait error: member " ++ al_str(al_car(al_cdr(D))) ++ " of " ++ What ++ " has no body"));
                            false ->
                                xal_let_ok(
                                    (ps(
                                        xal_t9c_parse_params(
                                            al_nth(2, D),
                                            ("member " ++ al_str(al_car(al_cdr(D))) ++ " of " ++ What),
                                            #{},
                                            nil
                                        )
                                    ))(),
                                    al_cons(true, al_vec([al_car(al_cdr(D)), ps, al_nth(4, D), al_car(Sp), al_cdr(Sp)]))
                                )
                        end
                    end
                end
            end
        end
    end.

%% Builds the positional rename carrying a trait method's parameter names onto one impl's parameter names,
%% keeping parameter renaming separate from type-variable substitution so value binders never become type names.
% local
% -spec xal_t9c_contract_sub(any(), any(), #{string() => any()}) -> #{string() => any()}.
xal_t9c_contract_sub(Tps, Ips, Sub) ->
    case ((not (is_list(Tps) andalso Tps =/= [])) orelse (not (is_list(Ips) andalso Ips =/= []))) of
        true -> Sub;
        false ->
            xal_t9c_contract_sub(
                al_cdr(Tps),
                al_cdr(Ips),
                al_put(Sub, string:lowercase(al_str(al_car(al_car(Tps)))), al_car(al_car(Ips)))
            )
    end.

%% Collects the lowercase target names of a parameter rename map so inner binders colliding with them can be
%% alpha-renamed away instead of capturing free occurrences of the renamed trait parameters.
% local
% -spec xal_t9c_contract_targets(any(), #{string() => boolean()}) -> #{string() => boolean()}.
xal_t9c_contract_targets(Ips, Acc) ->
    case (not (is_list(Ips) andalso Ips =/= [])) of
        true -> Acc;
        false ->
            xal_t9c_contract_targets(
                al_cdr(Ips),
                al_put(Acc, string:lowercase(al_str(al_car(al_car(Ips)))), true)
            )
    end.

%% Alpha-renames one local binder `(name [ty])` or `name` if it collides with `targets`, otherwise drops it from
%% `psub` when it shadows a renamed trait parameter, and substitutes any type annotation with `tsub` only.
% local
% -spec xal_t9c_sc_binder(any(), #{string() => any()}, #{string() => any()}, #{string() => boolean()}, integer()) -> list(any()).
xal_t9c_sc_binder(Bv, Psub, Tsub, Targets, Seq) ->
    Typed = case (is_list(Bv) andalso Bv =/= []) of
        true ->
            case al_truthy(xal_proper_list_p(Bv)) of
                true ->
                    ((xal_proper_list_len(Bv) =:= 2) andalso is_atom(al_car(Bv)) andalso (not al_null(al_car(Bv))));
                false -> nil
            end;
        false -> nil
    end,
    Nm = case al_truthy(Typed) of
        true -> al_car(Bv);
        false -> case (is_atom(Bv) andalso (not (Bv =:= nil orelse Bv =:= []))) of
            true -> Bv;
            false -> nil
        end
    end,
    case (Nm =:= nil orelse Nm =:= []) of
        true -> al_vec([Bv, Psub, Targets, Seq]);
        false ->
            Low = string:lowercase(al_str(Nm)),
            Nt = case al_truthy(Typed) of
                true -> xal_t9c_subst(al_nth(1, Bv), Tsub);
                false -> nil
            end,
            case maps:is_key(Low, Targets) of
                true ->
                    Fresh = al_sym(("__xat_cv_" ++ al_str(Seq))),
                    Nbv = case al_truthy(Typed) of
                        true -> [Fresh, Nt];
                        false -> Fresh
                    end,
                    al_vec([
                        Nbv,
                        al_put(Psub, Low, Fresh),
                        al_put(Targets, string:lowercase(al_str(Fresh)), true),
                        al_wrap((Seq + 1))
                    ]);
                false ->
                    Nbv_1 = case al_truthy(Typed) of
                        true -> [Nm, Nt];
                        false -> Nm
                    end,
                    al_vec([
                        Nbv_1,
                        case maps:is_key(Low, Psub) of
                            true -> maps:remove(Low, Psub);
                            false -> Psub
                        end,
                        Targets,
                        Seq
                    ])
            end
    end.

%% Alpha-renames a list of parameter/bind binders for capture-avoiding contract substitution.
% local
% -spec xal_t9c_sc_binders(any(), #{string() => any()}, #{string() => any()}, #{string() => boolean()}, integer(), list(any())) -> list(any()).
xal_t9c_sc_binders(Ps, Psub, Tsub, Targets, Seq, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> al_vec([xal_rev_append(Acc, Ps), Psub, Targets, Seq]);
        false ->
            R = xal_t9c_sc_binder(al_car(Ps), Psub, Tsub, Targets, Seq),
            xal_t9c_sc_binders(
                al_cdr(Ps),
                al_at(R, 1),
                Tsub,
                al_at(R, 2),
                al_at(R, 3),
                al_cons(al_at(R, 0), Acc)
            )
    end.

%% Alpha-renames variables bound inside a `match` pattern while leaving constructor heads and literals untouched.
% local
% -spec xal_t9c_sc_pat(any(), #{string() => any()}, #{string() => boolean()}, integer()) -> list(any()).
xal_t9c_sc_pat(Pat, Psub, Targets, Seq) ->
    case (is_atom(Pat) andalso
        (not (Pat =:= nil orelse Pat =:= [])) andalso
        (not (Pat =:= true)) andalso
        (not (al_str(Pat) =:= "_"))) of
        true -> Low = string:lowercase(al_str(Pat)),
        case maps:is_key(Low, Targets) of
            true ->
                Fresh = al_sym(("__xat_cv_" ++ al_str(Seq))),
                al_vec([
                    Fresh,
                    al_put(Psub, Low, Fresh),
                    al_put(Targets, string:lowercase(al_str(Fresh)), true),
                    al_wrap((Seq + 1))
                ]);
            false ->
                al_vec([
                    Pat,
                    case maps:is_key(Low, Psub) of
                        true -> maps:remove(Low, Psub);
                        false -> Psub
                    end,
                    Targets,
                    Seq
                ])
        end;
        false -> case ((is_list(Pat) andalso Pat =/= []) andalso al_truthy(xal_proper_list_p(Pat))) of
            true -> case (is_atom(al_car(Pat)) andalso
                (not al_null(al_car(Pat))) andalso
                ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= quasiquote))) of
                true -> al_vec([Pat, Psub, Targets, Seq]);
                false ->
                    R = xal_t9c_sc_pat_list(al_cdr(Pat), Psub, Targets, Seq, nil),
                    al_vec([al_cons(al_car(Pat), al_at(R, 0)), al_at(R, 1), al_at(R, 2), al_at(R, 3)])
            end;
            false -> al_vec([Pat, Psub, Targets, Seq])
        end
    end.

%% Alpha-renames each subpattern of a constructor pattern in order.
% local
% -spec xal_t9c_sc_pat_list(any(), #{string() => any()}, #{string() => boolean()}, integer(), list(any())) -> list(any()).
xal_t9c_sc_pat_list(Ps, Psub, Targets, Seq, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> al_vec([xal_rev_append(Acc, Ps), Psub, Targets, Seq]);
        false ->
            R = xal_t9c_sc_pat(al_car(Ps), Psub, Targets, Seq),
            xal_t9c_sc_pat_list(al_cdr(Ps), al_at(R, 1), al_at(R, 2), al_at(R, 3), al_cons(al_at(R, 0), Acc))
    end.

%% Capture-avoidingly substitutes a list of contract expressions, threading the fresh-binder counter.
% local
% -spec xal_t9c_sc_list(any(), #{string() => any()}, #{string() => any()}, #{string() => boolean()}, integer(), list(any())) -> {any(), integer()}.
xal_t9c_sc_list(Xs, Psub, Tsub, Targets, Seq, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Acc), Seq);
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> al_cons(xal_rev_append(Acc, Xs), Seq);
            false -> R = xal_t9c_subst_contract(al_car(Xs), Psub, Tsub, Targets, Seq),
            xal_t9c_sc_list(al_cdr(Xs), Psub, Tsub, Targets, al_cdr(R), al_cons(al_car(R), Acc))
        end
    end.

%% Capture-avoidingly substitutes `let`/`let*`/`par-let` bindings in a trait contract.
% local
% -spec xal_t9c_sc_binds(any(), #{string() => any()}, #{string() => any()}, #{string() => any()}, #{string() => boolean()}, boolean(), integer(), list(any())) -> list(any()).
xal_t9c_sc_binds(Bs, Ipsub, Cpsub, Tsub, Targets, Seq, Cnt, Acc) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> al_vec([xal_rev_append(Acc, Bs), Cpsub, Targets, Cnt]);
        false -> case (not (al_pairp(al_car(Bs)) andalso
            al_truthy(xal_proper_list_p(al_car(Bs))) andalso
            (xal_proper_list_len(al_car(Bs)) =:= 2))) of
            true -> xal_t9c_sc_binds(al_cdr(Bs), Ipsub, Cpsub, Tsub, Targets, Seq, Cnt, al_cons(al_car(Bs), Acc));
            false -> B = al_car(Bs),
            Ir = xal_t9c_subst_contract(al_nth(1, B), Ipsub, Tsub, Targets, Cnt),
            Br = xal_t9c_sc_binder(al_car(B), Cpsub, Tsub, Targets, al_cdr(Ir)),
            xal_t9c_sc_binds(
                al_cdr(Bs),
                case al_truthy(Seq) of
                    true -> al_at(Br, 1);
                    false -> Ipsub
                end,
                al_at(Br, 1),
                Tsub,
                al_at(Br, 2),
                Seq,
                al_at(Br, 3),
                al_cons([al_at(Br, 0), al_car(Ir)], Acc)
            )
        end
    end.

%% Capture-avoidingly substitutes `match` clauses in a trait contract.
% local
% -spec xal_t9c_sc_match_cls(any(), #{string() => any()}, #{string() => any()}, #{string() => boolean()}, integer(), list(any())) -> {any(), integer()}.
xal_t9c_sc_match_cls(Cls, Psub, Tsub, Targets, Seq, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(lists:reverse(Acc), Seq);
        false -> case (not (is_list(Cls) andalso Cls =/= [])) of
            true -> al_cons(xal_rev_append(Acc, Cls), Seq);
            false -> Sp = xal_split_match_clause(al_car(Cls)),
            case al_null(al_at(Sp, 0)) of
                true -> xal_t9c_sc_match_cls(al_cdr(Cls), Psub, Tsub, Targets, Seq, al_cons(al_car(Cls), Acc));
                false ->
                    Pr = xal_t9c_sc_pat(al_at(Sp, 1), Psub, Targets, Seq),
                    Gr = case al_truthy(al_at(Sp, 2)) of
                        true -> xal_t9c_subst_contract(al_at(Sp, 3), al_at(Pr, 1), Tsub, al_at(Pr, 2), al_at(Pr, 3));
                        false -> al_cons(nil, al_at(Pr, 3))
                    end,
                    Br = xal_t9c_sc_list(al_at(Sp, 4), al_at(Pr, 1), Tsub, al_at(Pr, 2), al_cdr(Gr), nil),
                    Cl2 = case al_truthy(al_at(Sp, 2)) of
                        true -> [al_at(Pr, 0) | [al_car(al_cdr(al_car(Cls))) | al_cons(al_car(Gr), al_car(Br))]];
                        false -> al_cons(al_at(Pr, 0), al_car(Br))
                    end,
                    xal_t9c_sc_match_cls(al_cdr(Cls), Psub, Tsub, Targets, al_cdr(Br), al_cons(Cl2, Acc))
            end
        end
    end.

%% Capture-avoidingly substitutes `case` clause bodies in a trait contract without touching literal datum keys.
% local
% -spec xal_t9c_sc_case_cls(any(), #{string() => any()}, #{string() => any()}, #{string() => boolean()}, integer(), list(any())) -> {any(), integer()}.
xal_t9c_sc_case_cls(Cls, Psub, Tsub, Targets, Seq, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(lists:reverse(Acc), Seq);
        false -> case (not (is_list(Cls) andalso Cls =/= [])) of
            true -> al_cons(xal_rev_append(Acc, Cls), Seq);
            false -> case (not (al_pairp(al_car(Cls)) andalso al_truthy(xal_proper_list_p(al_car(Cls))))) of
                true -> xal_t9c_sc_case_cls(al_cdr(Cls), Psub, Tsub, Targets, Seq, al_cons(al_car(Cls), Acc));
                false -> Br = xal_t9c_sc_list(al_cdr(al_car(Cls)), Psub, Tsub, Targets, Seq, nil),
                xal_t9c_sc_case_cls(
                    al_cdr(Cls),
                    Psub,
                    Tsub,
                    Targets,
                    al_cdr(Br),
                    al_cons(al_cons(al_car(al_car(Cls)), al_car(Br)), Acc)
                )
            end
        end
    end.

%% Capture-avoidingly substitutes `cond` clauses in a trait contract.
% local
% -spec xal_t9c_sc_cond_cls(any(), #{string() => any()}, #{string() => any()}, #{string() => boolean()}, integer(), list(any())) -> {any(), integer()}.
xal_t9c_sc_cond_cls(Cls, Psub, Tsub, Targets, Seq, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(lists:reverse(Acc), Seq);
        false -> case (not (is_list(Cls) andalso Cls =/= [])) of
            true -> al_cons(xal_rev_append(Acc, Cls), Seq);
            false -> case (not (al_pairp(al_car(Cls)) andalso al_truthy(xal_proper_list_p(al_car(Cls))))) of
                true -> xal_t9c_sc_cond_cls(al_cdr(Cls), Psub, Tsub, Targets, Seq, al_cons(al_car(Cls), Acc));
                false -> Br = xal_t9c_sc_list(al_car(Cls), Psub, Tsub, Targets, Seq, nil),
                xal_t9c_sc_cond_cls(al_cdr(Cls), Psub, Tsub, Targets, al_cdr(Br), al_cons(al_car(Br), Acc))
            end
        end
    end.

%% Capture-avoiding, scope-aware substitution for trait contracts: renames free trait parameters via `psub`
%% (alpha-renaming any colliding local binder), substitutes type annotations via `tsub` only, and preserves quotes.
% local
% -spec xal_t9c_subst_contract(any(), #{string() => any()}, #{string() => any()}, #{string() => boolean()}, integer()) -> {any(), integer()}.
xal_t9c_subst_contract(E, Psub, Tsub, Targets, Seq) ->
    case (is_atom(E) andalso (not (E =:= nil orelse E =:= []))) of
        true -> Low = string:lowercase(al_str(E)),
        al_cons(case maps:is_key(Low, Psub) of
    true -> maps:get(Low, Psub, nil);
    false -> E
end, Seq);
        false -> case (not (is_list(E) andalso E =/= [])) of
            true -> al_cons(E, Seq);
            false -> case (not al_truthy(xal_proper_list_p(E))) of
                true -> al_cons(E, Seq);
                false -> case ((al_car(E) =:= quote) orelse (al_car(E) =:= quasiquote) orelse (al_car(E) =:= '__xa_vec_lit')) of
                    true -> al_cons(E, Seq);
                    false -> Hn = xal_t9c_head(E),
                    case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso al_pairp(al_cdr(E))) of
                        true -> Br = xal_t9c_sc_binds(al_car(al_cdr(E)), Psub, Psub, Tsub, Targets, (Hn =:= "let*"), Seq, nil),
                        Bod = xal_t9c_sc_list(al_cdr(al_cdr(E)), al_at(Br, 1), Tsub, al_at(Br, 2), al_at(Br, 3), nil),
                        al_cons([al_car(E) | al_cons(al_at(Br, 0), al_car(Bod))], al_cdr(Bod));
                        false -> case ((Hn =:= "lambda") andalso al_pairp(al_cdr(E))) of
                            true -> Pr = xal_t9c_sc_binders(al_car(al_cdr(E)), Psub, Tsub, Targets, Seq, nil),
                            Rest = al_cdr(al_cdr(E)),
                            Hasr = ((is_list(Rest) andalso Rest =/= []) andalso
                                (al_car(Rest) =:= '->') andalso
                                al_pairp(al_cdr(Rest))),
                            Pre = case al_truthy(Hasr) of
                                true -> ['->', xal_t9c_subst(al_nth(1, Rest), Tsub)];
                                false -> nil
                            end,
                            Bod_1 = xal_t9c_sc_list(
                                case al_truthy(Hasr) of
                                    true -> al_cdr(al_cdr(Rest));
                                    false -> Rest
                                end,
                                al_at(Pr, 1),
                                Tsub,
                                al_at(Pr, 2),
                                al_at(Pr, 3),
                                nil
                            ),
                            al_cons([al_car(E) | al_cons(al_at(Pr, 0), xal_append_fast(Pre, al_car(Bod_1)))], al_cdr(Bod_1));
                            false -> case (((Hn =:= "bind") orelse (Hn =:= "mv-let")) andalso
                                al_pairp(al_cdr(E)) andalso
                                al_pairp(al_cdr(al_cdr(E)))) of
                                true -> Prod = xal_t9c_subst_contract(al_nth(2, E), Psub, Tsub, Targets, Seq),
                                Pr_1 = xal_t9c_sc_binders(al_car(al_cdr(E)), Psub, Tsub, Targets, al_cdr(Prod), nil),
                                Bod_2 = xal_t9c_sc_list(
                                    al_cdr(al_cdr(al_cdr(E))),
                                    al_at(Pr_1, 1),
                                    Tsub,
                                    al_at(Pr_1, 2),
                                    al_at(Pr_1, 3),
                                    nil
                                ),
                                al_cons([al_car(E) | [al_at(Pr_1, 0) | al_cons(al_car(Prod), al_car(Bod_2))]], al_cdr(Bod_2));
                                false -> case ((Hn =:= "match") andalso al_pairp(al_cdr(E))) of
                                    true -> Sr = xal_t9c_subst_contract(al_car(al_cdr(E)), Psub, Tsub, Targets, Seq),
                                    Cr = xal_t9c_sc_match_cls(al_cdr(al_cdr(E)), Psub, Tsub, Targets, al_cdr(Sr), nil),
                                    al_cons([al_car(E) | al_cons(al_car(Sr), al_car(Cr))], al_cdr(Cr));
                                    false -> case ((Hn =:= "case") andalso al_pairp(al_cdr(E))) of
                                        true -> Sr_1 = xal_t9c_subst_contract(al_car(al_cdr(E)), Psub, Tsub, Targets, Seq),
                                        Cr_1 = xal_t9c_sc_case_cls(al_cdr(al_cdr(E)), Psub, Tsub, Targets, al_cdr(Sr_1), nil),
                                        al_cons([al_car(E) | al_cons(al_car(Sr_1), al_car(Cr_1))], al_cdr(Cr_1));
                                        false -> case (Hn =:= "cond") of
                                            true -> Cr_2 = xal_t9c_sc_cond_cls(al_cdr(E), Psub, Tsub, Targets, Seq, nil),
                                            al_cons(al_cons(al_car(E), al_car(Cr_2)), al_cdr(Cr_2));
                                            false -> case is_atom(al_car(E)) of
                                                true -> Ar = xal_t9c_sc_list(al_cdr(E), Psub, Tsub, Targets, Seq, nil),
                                                al_cons(al_cons(al_car(E), al_car(Ar)), al_cdr(Ar));
                                                false -> xal_t9c_sc_list(E, Psub, Tsub, Targets, Seq, nil)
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

%% Lowercase hex digit of one nibble, the alphabet of the `z<hh>` escape of the shared naming contract.
% local
% -spec xal_t9c_hex(integer()) -> string().
xal_t9c_hex(V) ->
    al_sub("0123456789abcdef", V, al_wrap((V + 1))).

%% Z-encodes one lowercased name component in O(N) time using chunk accumulation and `bytes-concat`.
% local
% -spec xal_t9c_zenc_loop(string(), integer(), integer(), integer(), any()) -> string().
xal_t9c_zenc_loop(S, I, N, Seg, Acc) ->
    case (I >= N) of
        true ->
            case ((Acc =:= nil orelse Acc =:= []) andalso (Seg =:= 0)) of
                true -> S;
                false ->
                    bytes_concat(
                        lists:reverse(case (Seg < N) of
                            true -> al_cons(al_sub(S, Seg, N), Acc);
                            false -> Acc
                        end)
                    )
            end;
        false ->
            C = al_at(S, I),
            case ((not (C =:= 122)) andalso
                (((C >= 97) andalso (C =< 122)) orelse ((C >= 48) andalso (C =< 57)))) of
                true -> xal_t9c_zenc_loop(S, al_wrap((I + 1)), N, Seg, Acc);
                false ->
                    Acc1 = case (I > Seg) of
                        true -> al_cons(al_sub(S, Seg, I), Acc);
                        false -> Acc
                    end,
                    Esc = case (C =:= 122) of
                        true -> "zz";
                        false -> ("z" ++ xal_t9c_hex((C bsr 4)) ++ xal_t9c_hex((C band 15)))
                    end,
                    xal_t9c_zenc_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), al_cons(Esc, Acc1))
            end
    end.

%% Z-encoded component of a generated name.
% local
% -spec xal_t9c_zenc(string()) -> string().
xal_t9c_zenc(S) ->
    xal_t9c_zenc_loop(S, 0, al_len(S), 0, nil).

%% The compiler's impl helper name `__xat_impl_<trait>_<type>_<method>`, so an extracted theorem names the very
%% function the compiled binary calls.  The trait component carries the qualified `m/ord`, while the method
%% component uses the unqualified BASE name `cmp`, matching `xa-tr-base-name`.
% local
% -spec xal_t9c_impl_name(string(), string(), string()) -> atom().
xal_t9c_impl_name(Tlow, Ty, Mlow) ->
    al_sym(("__xat_impl_" ++ xal_t9c_zenc(Tlow) ++ "_" ++ xal_t9c_zenc(Ty) ++ "_" ++ xal_t9c_zenc(xal_t9c_base_name(Mlow)))).

%% Checks one impl member against its trait method and lowers it to a concrete `__xat_impl_...` defun whose
%% trait contracts, renamed positionally without variable capture, precede the impl's own contracts and body.
% local
% -spec xal_t9c_lower_member(any(), list(any()), string(), string(), any(), string()) -> xal_respair().
xal_t9c_lower_member(Mem, Trec, Tlow, Ctys, Hty, What) ->
    xal_let_ok(
        (mr(xal_t9c_parse_member(Mem, What)))(),
        begin
            Mlow = string:lowercase(al_str(al_at(mr, 0))),
            Tm = xal_t9c_find_method(al_at(Trec, 2), Mlow),
            case (Tm =:= nil orelse Tm =:= []) of
                true -> al_cons(nil, ("Trait error: " ++ What ++ " defines unknown method " ++ Mlow));
                false -> case (not (xal_proper_list_len(al_at(mr, 1)) =:= xal_proper_list_len(al_at(Tm, 1)))) of
                    true -> al_cons(nil, ("Trait error: " ++ What ++ " method " ++ Mlow ++ " has the wrong parameter count"));
                    false -> Tsub = al_put(#{}, string:lowercase(al_str(al_at(Trec, 1))), Hty),
                    Wantp = xal_t9c_subst(al_at(Tm, 1), Tsub),
                    Wantr = xal_t9c_subst(al_at(Tm, 2), Tsub),
                    case (not al_truthy(xal_t9c_param_types_eq_p(Wantp, al_at(mr, 1)))) of
                        true -> al_cons(nil, ("Trait error: " ++ What ++ " method " ++ Mlow ++ " has a parameter type that differs from the trait signature"));
                        false -> case (not al_truthy(xal_t9c_type_eq_p(Wantr, al_at(mr, 2)))) of
                            true -> al_cons(nil, ("Trait error: " ++ What ++ " method " ++ Mlow ++ " has a return type that differs from the trait signature"));
                            false -> Psub = xal_t9c_contract_sub(al_at(Tm, 1), al_at(mr, 1), #{}),
                            Targets = xal_t9c_contract_targets(al_at(mr, 1), #{}),
                            Tcs = al_car(xal_t9c_sc_list(al_at(Tm, 3), Psub, Tsub, Targets, 0, nil)),
                            Nm = xal_t9c_impl_name(Tlow, Ctys, Mlow),
                            [true | [Mlow | [def | [Nm | [al_at(mr, 1) | ['->' | al_cons(al_at(mr, 2), xal_append_fast(Tcs, xal_append_fast(al_at(mr, 3), al_at(mr, 4))))]]]]]]
                        end
                    end
                end
            end
        end
    ).

%% Lowers every member of one impl block in source order, rejecting duplicate members.
% local
% -spec xal_t9c_lower_members(any(), list(any()), string(), string(), any(), string(), #{string() => boolean()}, list(any())) -> xal_respair().
xal_t9c_lower_members(Ms, Trec, Tlow, Ctys, Hty, What, Got, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> [true | al_cons(lists:reverse(Acc), Got)];
        false -> case (not (is_list(Ms) andalso Ms =/= [])) of
            true -> al_cons(nil, ("Trait error: malformed member list in " ++ What));
            false -> xal_let_ok(
                (lr(xal_t9c_lower_member(al_car(Ms), Trec, Tlow, Ctys, Hty, What)))(),
                case maps:is_key(al_car(lr), Got) of
                    true -> al_cons(nil, ("Trait error: duplicate member " ++ al_car(lr) ++ " in " ++ What));
                    false ->
                        xal_t9c_lower_members(
                            al_cdr(Ms),
                            Trec,
                            Tlow,
                            Ctys,
                            Hty,
                            What,
                            al_put(Got, al_car(lr), true),
                            al_cons(al_cdr(lr), Acc)
                        )
                end
            )
        end
    end.

%% The lowercased supertrait names of a parsed trait record (empty for a trait with no `:super`).
% local
% -spec xal_t9c_trait_supers(list(any())) -> list(string()).
xal_t9c_trait_supers(Trec) ->
    case (al_len(Trec) >= 4) of
        true -> al_at(Trec, 3);
        false -> nil
    end.

%% The default body of a trait method record, or nil for a bodyless spec.
% local
% -spec xal_t9c_method_body(list(any())) -> any().
xal_t9c_method_body(M) ->
    case (al_len(M) >= 5) of
        true -> al_at(M, 4);
        false -> nil
    end.

%% Worklist closure over the supertrait relation: every name must be a declared trait, and the bounded fuel
%% makes the walk total even on a malformed table.
% local
% -spec xal_t9c_closure_loop(list(string()), #{string() => any()}, integer(), #{string() => boolean()}, list(string())) -> xal_respair().
xal_t9c_closure_loop(Work, Traits, Fuel, Seen, Acc) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (Fuel =< 0) of
            true -> al_cons(nil, "Trait error: supertrait chain is too deep");
            false -> case (not maps:is_key(al_car(Work), Traits)) of
                true -> al_cons(nil, ("Trait error: undeclared supertrait " ++ al_car(Work)));
                false -> case maps:is_key(al_car(Work), Seen) of
                    true -> xal_t9c_closure_loop(al_cdr(Work), Traits, al_wrap((Fuel - 1)), Seen, Acc);
                    false -> xal_t9c_closure_loop(
                        xal_append_fast(xal_t9c_trait_supers(maps:get(al_car(Work), Traits, nil)), al_cdr(Work)),
                        Traits,
                        al_wrap((Fuel - 1)),
                        al_put(Seen, al_car(Work), true),
                        al_cons(al_car(Work), Acc)
                    )
                end
            end
        end
    end.

%% Transitive supertrait closure of one trait's direct supertraits.
% local
% -spec xal_t9c_supers_of(string(), #{string() => any()}) -> xal_respair().
xal_t9c_supers_of(Tlow, Traits) ->
    xal_t9c_closure_loop(xal_t9c_trait_supers(maps:get(Tlow, Traits, nil)), Traits, 512, #{}, nil).

%% Rejects an undeclared supertrait and any supertrait cycle (a trait that is its own supertrait).
% local
% -spec xal_t9c_check_supers(list(string()), #{string() => any()}) -> xal_respair().
xal_t9c_check_supers(Keys, Traits) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> [true];
        false ->
            xal_let_ok(
                (cl(xal_t9c_supers_of(al_car(Keys), Traits)))(),
                case al_truthy(xal_t9c_str_mem_p(al_car(Keys), cl)) of
                    true -> al_cons(nil, ("Trait error: supertrait cycle involving trait " ++ al_car(Keys)));
                    false -> xal_t9c_check_supers(al_cdr(Keys), Traits)
                end
            )
    end.

%% Collects every `(impl (Trait Ty) ...)` pair of the program, so an impl's supertrait obligations can be
%% checked against impls declared later in the file.
% local
% -spec xal_t9c_impl_pairs(any(), #{string() => boolean()}, list(any())) -> list(any()).
xal_t9c_impl_pairs(Forms, Mts, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            case ((not (xal_t9c_kind(F) =:= impl)) orelse al_truthy(xal_t9c_param_impl_p(F))) of
                true -> xal_t9c_impl_pairs(al_cdr(Forms), Mts, Acc);
                false ->
                    Hdr = case (al_truthy(xal_proper_list_p(F)) andalso al_pairp(al_cdr(F))) of
                        true -> al_car(al_cdr(F));
                        false -> nil
                    end,
                    xal_t9c_impl_pairs(
                        al_cdr(Forms),
                        Mts,
                        case (not ((is_list(Hdr) andalso Hdr =/= []) andalso
                            al_truthy(xal_proper_list_p(Hdr)) andalso
                            (xal_proper_list_len(Hdr) =:= 2) andalso
                            is_atom(al_car(Hdr)) andalso
                            (not al_null(al_car(Hdr))))) of
                            true -> Acc;
                            false -> case (is_atom(al_nth(1, Hdr)) andalso (not al_null(al_nth(1, Hdr)))) of
                                true -> al_cons(al_cons(string:lowercase(al_str(al_car(Hdr))), string:lowercase(al_str(al_nth(1, Hdr)))), Acc);
                                false -> case al_pairp(al_nth(1, Hdr)) of
                                    true -> al_cons(al_cons(string:lowercase(al_str(al_car(Hdr))), xal_t9c_ty_key(xal_t9c_ty_of(al_nth(1, Hdr), #{}, Mts))), Acc);
                                    false -> Acc
                                end
                            end
                        end
                    )
            end
    end.

%% Tests membership of a `(trait . type)` impl pair in the program's collected impl list.
% local
% -spec xal_t9c_pair_mem_p(string(), string(), list(any())) -> boolean().
xal_t9c_pair_mem_p(Tlow, Ty, Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Ps)) =:= Tlow) andalso (al_cdr(al_car(Ps)) =:= Ty)) of
            true -> true;
            false -> xal_t9c_pair_mem_p(Tlow, Ty, al_cdr(Ps))
        end
    end.

%% Every supertrait of an implemented trait must itself be implemented for the same concrete type.
% local
% -spec xal_t9c_check_super_impls_1(list(string()), string(), string(), list(any())) -> xal_respair().
xal_t9c_check_super_impls_1(Sups, Ty, Tlow, Ps) ->
    case (Sups =:= nil orelse Sups =:= []) of
        true -> [true];
        false -> case al_truthy(xal_t9c_pair_mem_p(al_car(Sups), Ty, Ps)) of
            true -> xal_t9c_check_super_impls_1(al_cdr(Sups), Ty, Tlow, Ps);
            false -> al_cons(nil, ("Trait error: impl of trait " ++ Tlow ++ " for " ++ Ty ++ " needs an impl of its supertrait " ++ al_car(Sups) ++ " for " ++ Ty))
        end
    end.

%% Checks the supertrait obligation of every impl in the program.
% local
% -spec xal_t9c_check_super_impls(list(any()), list(any()), #{string() => any()}) -> xal_respair().
xal_t9c_check_super_impls(Ps, All, Traits) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [true];
        false ->
            Tlow = al_car(al_car(Ps)),
            case (not maps:is_key(Tlow, Traits)) of
                true -> xal_t9c_check_super_impls(al_cdr(Ps), All, Traits);
                false ->
                    xal_let_ok(
                        (sups(xal_t9c_supers_of(Tlow, Traits)))(a__r(xal_t9c_check_super_impls_1(sups, al_cdr(al_car(Ps)), Tlow, All))),
                        xal_t9c_check_super_impls(al_cdr(Ps), All, Traits)
                    )
            end
    end.

%% Instantiates every trait default method an impl omitted, at the impl's concrete type, and lowers it like an
%% ordinary member so the trait's contracts are verified at that type; a bodyless method stays mandatory.
% local
% -spec xal_t9c_add_defaults(list(any()), list(any()), string(), string(), any(), string(), #{string() => boolean()}, list(any())) -> xal_respair().
xal_t9c_add_defaults(Ms, Trec, Tlow, Ctys, Hty, What, Got, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case maps:is_key(string:lowercase(al_str(al_at(al_car(Ms), 0))), Got) of
            true -> xal_t9c_add_defaults(al_cdr(Ms), Trec, Tlow, Ctys, Hty, What, Got, Acc);
            false -> case al_null(xal_t9c_method_body(al_car(Ms))) of
                true -> al_cons(nil, ("Trait error: " ++ What ++ " is missing method " ++ string:lowercase(al_str(al_at(al_car(Ms), 0)))));
                false -> M = al_car(Ms),
                Tvlow = string:lowercase(al_str(al_at(Trec, 1))),
                Tsub = al_put(#{}, Tvlow, Hty),
                Tvset = al_put(#{}, Tvlow, true),
                Nps = xal_t9c_subst_binders(al_at(M, 1), Tsub, nil),
                Nret = xal_t9c_subst(al_at(M, 2), Tsub),
                xal_let_ok(
                    (nbody(xal_t9c_inst_list(xal_t9c_method_body(M), Tsub, Tvset, nil)))(),
                    begin
                        Synth = [def | [al_at(M, 0) | [Nps | ['->' | al_cons(Nret, nbody)]]]],
                        xal_let_ok(
                            (lr(xal_t9c_lower_member(Synth, Trec, Tlow, Ctys, Hty, What)))(),
                            xal_t9c_add_defaults(al_cdr(Ms), Trec, Tlow, Ctys, Hty, What, Got, al_cons(al_cdr(lr), Acc))
                        )
                    end
                )
            end
        end
    end.

%% Validates an `(impl (Trait Ty) def ...)` block and returns its key together with the generated defuns.
%% `Ty` is a type NAME or, for a monomorphized parameterized impl, a concrete container type expression
%% whose canonical key (`(list i64)`) becomes the type component of the lowered helper names.
% local
% -spec xal_t9c_lower_impl(any(), #{string() => any()}, #{string() => boolean()}, #{string() => boolean()}, boolean()) -> xal_respair().
xal_t9c_lower_impl(F, Traits, Impls, Mts, Gen) ->
    Hdr = case (al_truthy(xal_proper_list_p(F)) andalso al_pairp(al_cdr(F))) of
        true -> al_car(al_cdr(F));
        false -> nil
    end,
    case (not (al_truthy(xal_proper_list_p(F)) andalso (xal_proper_list_len(F) >= 2))) of
        true -> al_cons(nil, "Trait error: malformed impl block");
        false -> case (not ((is_list(Hdr) andalso Hdr =/= []) andalso
            al_truthy(xal_proper_list_p(Hdr)) andalso
            (xal_proper_list_len(Hdr) =:= 2) andalso
            is_atom(al_car(Hdr)) andalso
            (not al_null(al_car(Hdr))) andalso
            ((is_atom(al_nth(1, Hdr)) andalso (not al_null(al_nth(1, Hdr)))) orelse
                (al_pairp(al_nth(1, Hdr)) andalso al_truthy(xal_proper_list_p(al_nth(1, Hdr))))))) of
            true -> al_cons(nil, "Trait error: malformed impl header, expected (TraitName ConcreteType)");
            false -> Tlow = string:lowercase(al_str(al_car(Hdr))),
            Hty = al_nth(1, Hdr),
            Cty = xal_t9c_ty_of(Hty, #{}, Mts),
            Ctys = case is_atom(Hty) of
                true -> string:lowercase(al_str(Hty));
                false -> case (Cty =:= nil orelse Cty =:= []) of
                    true -> format_sexp(Hty);
                    false -> xal_t9c_ty_key(Cty)
                end
            end,
            What = ("impl (" ++ Tlow ++ " " ++ Ctys ++ ")"),
            Key = (Tlow ++ "/" ++ Ctys),
            case (not maps:is_key(Tlow, Traits)) of
                true -> al_cons(nil, ("Trait error: impl of undeclared trait " ++ Tlow));
                false -> case (not (al_truthy(xal_t9c_concrete_ty_p(Cty, Mts)) orelse
                    (al_truthy(Gen) andalso al_truthy(xal_t9c_container_ty_p(Cty, Mts))))) of
                    true -> al_cons(nil, ("Trait error: unmodeled trait type " ++ Ctys ++ "; only i64, bool, str and declared pure struct or data types whose fields are" ++ " themselves modelled may carry an impl, and a container type only through a" ++ " parameterized impl"));
                    false -> case maps:is_key(Key, Impls) of
                        true -> al_cons(nil, ("Trait error: duplicate impl of trait " ++ Tlow ++ " for " ++ Ctys));
                        false -> Trec = maps:get(Tlow, Traits, nil),
                        xal_let_ok(
                            (lr(xal_t9c_lower_members(al_cdr(al_cdr(F)), Trec, Tlow, Ctys, Hty, What, #{}, nil)))(),
                            xal_let_ok(
                                (dr(xal_t9c_add_defaults(al_at(Trec, 2), Trec, Tlow, Ctys, Hty, What, al_cdr(lr), nil)))(),
                                [true | al_cons(Key, xal_append_fast(al_car(lr), dr))]
                            )
                        )
                    end
                end
            end
        end
    end.

%% Validates one type variable's list of trait bounds `(Trait1 Trait2 ...)`, rejecting undeclared or duplicate bounds.
% local
% -spec xal_t9c_parse_bounds(any(), atom(), any(), #{string() => any()}, #{string() => boolean()}, list(string())) -> xal_respair().
xal_t9c_parse_bounds(Ts, Fname, Tv, Traits, Seen, Acc) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Tn = al_car(Ts),
            Tlow = case (is_atom(Tn) andalso (not (Tn =:= nil orelse Tn =:= []))) of
                true -> string:lowercase(al_str(Tn));
                false -> ""
            end,
            case (not maps:is_key(Tlow, Traits)) of
                true -> al_cons(nil, ("Trait error: generic " ++ al_str(Fname) ++ " constrains " ++ al_str(Tv) ++ " by undeclared trait " ++ al_str(Tn)));
                false -> case maps:is_key(Tlow, Seen) of
                    true -> al_cons(nil, ("Trait error: duplicate trait constraint " ++ Tlow ++ " on " ++ al_str(Tv) ++ " in generic " ++ al_str(Fname)));
                    false -> xal_t9c_parse_bounds(al_cdr(Ts), Fname, Tv, Traits, al_put(Seen, Tlow, true), al_cons(Tlow, Acc))
                end
            end
    end.

%% Closes a type variable's declared trait bounds under the supertrait relation: a bound `Ord` whose
%% `:super` names `Eq` grants `Eq` on that variable inside the constrained generic.
% local
% -spec xal_t9c_close_bounds(list(string()), #{string() => any()}) -> xal_respair().
xal_t9c_close_bounds(Bs, Traits) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> al_cons(true, Bs);
        false -> xal_t9c_closure_loop(Bs, Traits, 512, #{}, nil)
    end.

%% Parses a constrained generic header, partitioning `(tyvar Trait ...)` constraints from preserved `!e` binders
%% and rejecting a bare value type parameter or a constraint naming an undeclared or duplicate trait.
% local
% -spec xal_t9c_parse_hdr(any(), atom(), #{string() => any()}, #{string() => boolean()}, list(any()), list(any())) -> xal_respair().
xal_t9c_parse_hdr(Xs, Fname, Traits, Seen, Cacc, Eacc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [true | al_cons(lists:reverse(Cacc), lists:reverse(Eacc))];
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> al_cons(nil, ("Trait error: malformed header of generic " ++ al_str(Fname)));
            false -> case al_truthy(xal_sym_bang_p(al_car(Xs))) of
                true -> case (not al_truthy(xal_eff_var_sym_p(al_car(Xs)))) of
                    true -> al_cons(nil, ("Trait error: invalid effect binder " ++ al_str(al_car(Xs)) ++ " in generic " ++ al_str(Fname)));
                    false -> xal_t9c_parse_hdr(al_cdr(Xs), Fname, Traits, Seen, Cacc, al_cons(al_car(Xs), Eacc))
                end;
                false -> case (not (al_pairp(al_car(Xs)) andalso
                    al_truthy(xal_proper_list_p(al_car(Xs))) andalso
                    (xal_proper_list_len(al_car(Xs)) >= 2))) of
                    true -> al_cons(nil, ("Trait error: every type parameter of constrained generic " ++ al_str(Fname) ++ " must be a (tyvar Trait ...) constraint"));
                    false -> Tv = al_car(al_car(Xs)),
                    case (not al_truthy(xal_tparam_sym_valid_p(Tv))) of
                        true -> al_cons(nil, ("Trait error: invalid constrained type parameter " ++ al_str(Tv) ++ " in generic " ++ al_str(Fname)));
                        false -> case maps:is_key(string:lowercase(al_str(Tv)), Seen) of
                            true -> al_cons(nil, ("Trait error: duplicate type parameter " ++ al_str(Tv) ++ " in generic " ++ al_str(Fname)));
                            false -> xal_let_ok(
                                (bnds0(xal_t9c_parse_bounds(al_cdr(al_car(Xs)), Fname, Tv, Traits, #{}, nil)))(bnds(xal_t9c_close_bounds(bnds0, Traits))),
                                xal_t9c_parse_hdr(
                                    al_cdr(Xs),
                                    Fname,
                                    Traits,
                                    al_put(Seen, string:lowercase(al_str(Tv)), true),
                                    al_cons(al_cons(Tv, bnds), Cacc),
                                    Eacc
                                )
                            )
                        end
                    end
                end
            end
        end
    end.

%% True for a type expression built only from proper lists: a dotted one is refused rather than carried into
%% substitution, where it would crash the pass instead of failing closed.
% local
% -spec xal_t9c_ty_proper_p(any()) -> boolean().
xal_t9c_ty_proper_p(Ty) ->
    case (not (is_list(Ty) andalso Ty =/= [])) of
        true -> true;
        false -> case (not al_truthy(xal_proper_list_p(Ty))) of
            true -> nil;
            false -> xal_t9c_ty_proper_list_p(Ty)
        end
    end.

%% Component check of `xal-t9c-ty-proper-p`.
% local
% -spec xal_t9c_ty_proper_list_p(any()) -> boolean().
xal_t9c_ty_proper_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case (not al_truthy(xal_t9c_ty_proper_p(al_car(Xs)))) of
                true -> nil;
                false -> xal_t9c_ty_proper_list_p(al_cdr(Xs))
            end
        end
    end.

%% Refuses a constrained generic whose parameter list carries a type expression this pass cannot substitute.
% local
% -spec xal_t9c_params_proper_p(any(), atom()) -> xal_respair().
xal_t9c_params_proper_p(Ps, Fname) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> al_cons(true, true);
        false -> case (al_pairp(al_car(Ps)) andalso
            al_truthy(xal_proper_list_p(al_car(Ps))) andalso
            (xal_proper_list_len(al_car(Ps)) >= 2) andalso
            (not al_truthy(xal_t9c_ty_proper_p(al_nth(1, al_car(Ps)))))) of
            true -> al_cons(nil, ("Trait error: malformed parameter type in constrained generic " ++ al_str(Fname)));
            false -> xal_t9c_params_proper_p(al_cdr(Ps), Fname)
        end
    end.

%% Parses a constrained generic def into `(vec keyword name constraints effects params signature tail)`.
% local
% -spec xal_t9c_parse_generic(any(), #{string() => any()}, #{string() => boolean()}) -> xal_respair().
xal_t9c_parse_generic(F, Traits, Decls) ->
    Hdr = case (al_truthy(xal_proper_list_p(F)) andalso al_pairp(al_cdr(F))) of
        true -> al_car(al_cdr(F));
        false -> nil
    end,
    case (not (al_truthy(xal_proper_list_p(F)) andalso
        (xal_proper_list_len(F) >= 4) andalso
        (is_list(Hdr) andalso Hdr =/= []) andalso
        al_truthy(xal_proper_list_p(Hdr)) andalso
        is_atom(al_car(Hdr)) andalso
        (not al_null(al_car(Hdr))) andalso
        (not (al_car(Hdr) =:= true)))) of
        true -> al_cons(nil, "Trait error: malformed constrained generic def");
        false -> Fname = al_car(Hdr),
        case (al_truthy(xal_t9c_reserved_name_p(Fname)) orelse
            maps:is_key(string:lowercase(al_str(Fname)), Decls)) of
            true -> al_cons(nil, ("Trait error: reserved name: constrained generic " ++ al_str(Fname) ++ " shadows a builtin, special form, declaration keyword, type name" ++ " or another declaration of this program"));
            false ->
                xal_let_ok(
                    (a__pp(xal_t9c_params_proper_p(al_nth(2, F), Fname)))(hr(xal_t9c_parse_hdr(al_cdr(Hdr), Fname, Traits, #{}, nil, nil))),
                    begin
                        Rest = al_cdr(al_cdr(al_cdr(F))),
                        N1 = case ((is_list(Rest) andalso Rest =/= []) andalso
                            (al_car(Rest) =:= '->') andalso
                            al_pairp(al_cdr(Rest))) of
                            true -> 2;
                            false -> 0
                        end,
                        Sp1 = xal_t9c_split_at(Rest, N1, nil),
                        N2 = case (al_pairp(al_cdr(Sp1)) andalso al_truthy(xal_t9c_eff_spec_p(al_car(al_cdr(Sp1))))) of
                            true -> 1;
                            false -> 0
                        end,
                        Sp2 = xal_t9c_split_at(al_cdr(Sp1), N2, nil),
                        al_cons(true, al_vec([
                        al_car(F),
                        Fname,
                        al_car(hr),
                        al_cdr(hr),
                        al_nth(2, F),
                        xal_append_fast(al_car(Sp1), al_car(Sp2)),
                        al_cdr(Sp2)
                    ]))
                    end
                )
        end
    end.

%% Maps each constrained type variable to its concrete instantiation for one product combination.
% local
% -spec xal_t9c_build_sub(list(any()), list(string()), #{string() => any()}) -> #{string() => any()}.
xal_t9c_build_sub(Cs, Tys, Sub) ->
    case ((Cs =:= nil orelse Cs =:= []) orelse (Tys =:= nil orelse Tys =:= [])) of
        true -> Sub;
        false ->
            xal_t9c_build_sub(
                al_cdr(Cs),
                al_cdr(Tys),
                al_put(Sub, string:lowercase(al_str(al_car(al_car(Cs)))), al_sym(al_car(Tys)))
            )
    end.

%% Set of a generic's constrained type variables mapped to their lists of required trait names.
% local
% -spec xal_t9c_tvset(list(any()), #{string() => any()}) -> #{string() => any()}.
xal_t9c_tvset(Cs, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Acc;
        false ->
            xal_t9c_tvset(
                al_cdr(Cs),
                al_put(Acc, string:lowercase(al_str(al_car(al_car(Cs)))), al_cdr(al_car(Cs)))
            )
    end.

%% Collects z-encoded instance type suffixes in O(N) time.
% local
% -spec xal_t9c_inst_parts(list(string()), any()) -> list(string()).
xal_t9c_inst_parts(Tys, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_t9c_inst_parts(al_cdr(Tys), [xal_t9c_zenc(al_car(Tys)) | al_cons("_", Acc)])
    end.

%% Builds the locked instance name `<fname>__xat_<ty1>[_<ty2>...]`.
% local
% -spec xal_t9c_inst_name(atom(), list(string()), string()) -> string().
xal_t9c_inst_name(Fname, Tys, Acc) ->
    bytes_concat([al_str(Fname) | ["__xat" | al_cons(Acc, xal_t9c_inst_parts(Tys, nil))]]).

%% Rewrites a binder's declared type while leaving the bound name alone (supporting inline-refined params too).
% local
% -spec xal_t9c_subst_binder(any(), #{string() => any()}) -> any().
xal_t9c_subst_binder(Bv, Sub) ->
    case ((is_list(Bv) andalso Bv =/= []) andalso
        al_truthy(xal_proper_list_p(Bv)) andalso
        (xal_proper_list_len(Bv) =:= 2)) of
        true -> [al_car(Bv), xal_t9c_subst(al_nth(1, Bv), Sub)];
        false -> case ((is_list(Bv) andalso Bv =/= []) andalso
            al_truthy(xal_proper_list_p(Bv)) andalso
            (xal_proper_list_len(Bv) =:= 3)) of
            true -> [al_car(Bv), xal_t9c_subst(al_nth(1, Bv), Sub), al_nth(2, Bv)];
            false -> Bv
        end
    end.

%% Substitutes the declared type of every typed entry in a parameter or binder list.
% local
% -spec xal_t9c_subst_binders(any(), #{string() => any()}, list(any())) -> any().
xal_t9c_subst_binders(Ps, Sub, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> xal_rev_append(Acc, Ps);
        false -> xal_t9c_subst_binders(al_cdr(Ps), Sub, al_cons(xal_t9c_subst_binder(al_car(Ps), Sub), Acc))
    end.

%% Instantiates a generic body: type variables are replaced inside type annotations only, and one found in a
%% value position fails closed instead of silently becoming a concrete type name.
% local
% -spec xal_t9c_inst_expr(any(), #{string() => any()}, #{string() => any()}) -> xal_respair().
xal_t9c_inst_expr(E, Sub, Tvset) ->
    case (is_atom(E) andalso
        (not (E =:= nil orelse E =:= [])) andalso
        maps:is_key(string:lowercase(al_str(E)), Tvset)) of
        true -> al_cons(nil, ("Trait error: type variable " ++ string:lowercase(al_str(E)) ++ " used in a value position of a constrained generic"));
        false -> case (not (is_list(E) andalso E =/= [])) of
            true -> al_cons(true, E);
            false -> case ((al_car(E) =:= quote) orelse (al_car(E) =:= quasiquote)) of
                true -> al_cons(true, E);
                false -> Hn = xal_t9c_head(E),
                case ((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) of
                    true -> xal_t9c_inst_let(E, Sub, Tvset);
                    false -> case (Hn =:= "lambda") of
                        true -> xal_t9c_inst_lambda(E, Sub, Tvset);
                        false -> case ((Hn =:= "bind") orelse (Hn =:= "mv-let")) of
                            true -> xal_t9c_inst_bind(E, Sub, Tvset);
                            false -> xal_t9c_inst_list(E, Sub, Tvset, nil)
                        end
                    end
                end
            end
        end
    end.

%% Instantiates each element of a form list, preserving any dotted tail.
% local
% -spec xal_t9c_inst_list(any(), #{string() => any()}, #{string() => any()}, list(any())) -> xal_respair().
xal_t9c_inst_list(Xs, Sub, Tvset, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> al_cons(true, xal_rev_append(Acc, Xs));
            false -> xal_let_ok(
                (r(xal_t9c_inst_expr(al_car(Xs), Sub, Tvset)))(),
                xal_t9c_inst_list(al_cdr(Xs), Sub, Tvset, al_cons(r, Acc))
            )
        end
    end.

%% Instantiates a `let`-family form: binder annotations are substituted, initializers and body are walked.
% local
% -spec xal_t9c_inst_let(any(), #{string() => any()}, #{string() => any()}) -> xal_respair().
xal_t9c_inst_let(E, Sub, Tvset) ->
    case (not al_pairp(al_cdr(E))) of
        true -> xal_t9c_inst_list(E, Sub, Tvset, nil);
        false ->
            xal_let_ok(
                (bs(xal_t9c_inst_binds(al_car(al_cdr(E)), Sub, Tvset, nil)))(body(xal_t9c_inst_list(al_cdr(al_cdr(E)), Sub, Tvset, nil))),
                [true | [al_car(E) | al_cons(bs, body)]]
            )
    end.

%% Substitutes each typed binder's annotation and instantiates its initializer.
% local
% -spec xal_t9c_inst_binds(any(), #{string() => any()}, #{string() => any()}, list(any())) -> xal_respair().
xal_t9c_inst_binds(Bs, Sub, Tvset, Acc) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> al_cons(true, xal_rev_append(Acc, Bs));
        false -> case (not (al_pairp(al_car(Bs)) andalso
            al_truthy(xal_proper_list_p(al_car(Bs))) andalso
            (xal_proper_list_len(al_car(Bs)) =:= 2))) of
            true -> xal_let_ok(
                (r(xal_t9c_inst_expr(al_car(Bs), Sub, Tvset)))(),
                xal_t9c_inst_binds(al_cdr(Bs), Sub, Tvset, al_cons(r, Acc))
            );
            false -> xal_let_ok(
                (ir(xal_t9c_inst_expr(al_nth(1, al_car(Bs)), Sub, Tvset)))(),
                xal_t9c_inst_binds(
                    al_cdr(Bs),
                    Sub,
                    Tvset,
                    al_cons([xal_t9c_subst_binder(al_car(al_car(Bs)), Sub), ir], Acc)
                )
            )
        end
    end.

%% Instantiates a lambda: parameter and return annotations are substituted, the body is walked.
% local
% -spec xal_t9c_inst_lambda(any(), #{string() => any()}, #{string() => any()}) -> xal_respair().
xal_t9c_inst_lambda(E, Sub, Tvset) ->
    case (not al_pairp(al_cdr(E))) of
        true -> al_cons(true, E);
        false ->
            Ps = xal_t9c_subst_binders(al_car(al_cdr(E)), Sub, nil),
            Rest = al_cdr(al_cdr(E)),
            Hasr = ((is_list(Rest) andalso Rest =/= []) andalso
                (al_car(Rest) =:= '->') andalso
                al_pairp(al_cdr(Rest))),
            Pre = case al_truthy(Hasr) of
                true -> ['->', xal_t9c_subst(al_nth(1, Rest), Sub)];
                false -> nil
            end,
            Body = case al_truthy(Hasr) of
                true -> al_cdr(al_cdr(Rest));
                false -> Rest
            end,
            xal_let_ok(
                (br(xal_t9c_inst_list(Body, Sub, Tvset, nil)))(),
                [true | [al_car(E) | al_cons(Ps, xal_append_fast(Pre, br))]]
            )
    end.

%% Instantiates `bind` / `mv-let`: binder annotations are substituted, producer and body are walked.
% local
% -spec xal_t9c_inst_bind(any(), #{string() => any()}, #{string() => any()}) -> xal_respair().
xal_t9c_inst_bind(E, Sub, Tvset) ->
    case (not (al_pairp(al_cdr(E)) andalso al_pairp(al_cdr(al_cdr(E))))) of
        true -> xal_t9c_inst_list(E, Sub, Tvset, nil);
        false ->
            xal_let_ok(
                (pr(xal_t9c_inst_expr(al_nth(2, E), Sub, Tvset)))(br(xal_t9c_inst_list(al_cdr(al_cdr(al_cdr(E))), Sub, Tvset, nil))),
                [true | [al_car(E) | [xal_t9c_subst_binders(al_car(al_cdr(E)), Sub, nil) | al_cons(pr, br)]]]
            )
    end.

%% Builds one monomorphic instance of a constrained generic for a concrete type assignment.
% local
% -spec xal_t9c_make_instance(list(any()), list(string())) -> xal_respair().
xal_t9c_make_instance(G, Tys) ->
    Sub = xal_t9c_build_sub(al_at(G, 2), Tys, #{}),
    Tvset = xal_t9c_tvset(al_at(G, 2), #{}),
    Nm = al_sym(xal_t9c_inst_name(al_at(G, 1), Tys, "")),
    Hdr = case al_null(al_at(G, 3)) of
        true -> Nm;
        false -> al_cons(Nm, al_at(G, 3))
    end,
    Ps = xal_t9c_subst_binders(al_at(G, 4), Sub, nil),
    Pre = xal_t9c_subst(al_at(G, 5), Sub),
    xal_let_ok(
        (tail(xal_t9c_inst_list(al_at(G, 6), Sub, Tvset, nil)))(),
        [true | [al_at(G, 0) | [Hdr | al_cons(Ps, xal_append_fast(Pre, tail))]]]
    ).

%% True when `ty` implements every trait in `tr-list`.
% local
% -spec xal_t9c_has_all_impls_p(list(string()), string(), #{string() => boolean()}) -> boolean().
xal_t9c_has_all_impls_p(TrList, Ty, Impls) ->
    case (TrList =:= nil orelse TrList =:= []) of
        true -> true;
        false -> case (not maps:is_key((al_car(TrList) ++ "/" ++ Ty), Impls)) of
            true -> nil;
            false -> xal_t9c_has_all_impls_p(al_cdr(TrList), Ty, Impls)
        end
    end.

%% Concrete types implementing every trait in `tr-list`, in the locked i64, bool, str order.
% local
% -spec xal_t9c_impl_types(list(string()), #{string() => boolean()}, list(string()), list(string())) -> list(string()).
xal_t9c_impl_types(TrList, Impls, Cands, Acc) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xal_t9c_has_all_impls_p(TrList, al_car(Cands), Impls)) of
            true -> xal_t9c_impl_types(TrList, Impls, al_cdr(Cands), al_cons(al_car(Cands), Acc));
            false -> xal_t9c_impl_types(TrList, Impls, al_cdr(Cands), Acc)
        end
    end.

%% Per-constraint candidate type lists in header order; a constraint set with no common impl fails closed.
% local
% -spec xal_t9c_cand_lists(list(any()), #{string() => boolean()}, list(string()), list(any())) -> xal_respair().
xal_t9c_cand_lists(Cs, Impls, Cands, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            TrList = al_cdr(al_car(Cs)),
            Tys = xal_t9c_impl_types(TrList, Impls, Cands, nil),
            case (Tys =:= nil orelse Tys =:= []) of
                true -> al_cons(nil, ("Trait error: missing impl: trait " ++ al_car(TrList) ++ " has no matching impl"));
                false -> xal_t9c_cand_lists(al_cdr(Cs), Impls, Cands, al_cons(Tys, Acc))
            end
    end.

%% Prefixes one concrete type onto every tail combination of the cartesian product.
% local
% -spec xal_t9c_prod_cons(string(), list(any()), list(any())) -> list(any()).
xal_t9c_prod_cons(H, Tails, Acc) ->
    case (Tails =:= nil orelse Tails =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_t9c_prod_cons(H, al_cdr(Tails), al_cons(al_cons(H, al_car(Tails)), Acc))
    end.

%% Joins each head type's expansions so the first type variable varies slowest.
% local
% -spec xal_t9c_prod_join(list(string()), list(any()), list(any())) -> list(any()).
xal_t9c_prod_join(Heads, Tails, Acc) ->
    case (Heads =:= nil orelse Heads =:= []) of
        true -> Acc;
        false ->
            xal_t9c_prod_join(
                al_cdr(Heads),
                Tails,
                xal_append_fast(Acc, xal_t9c_prod_cons(al_car(Heads), Tails, nil))
            )
    end.

%% Cartesian product of the per-constraint type lists, in header order.
% local
% -spec xal_t9c_prod(list(any())) -> list(any()).
xal_t9c_prod(Lists) ->
    case (Lists =:= nil orelse Lists =:= []) of
        true -> [nil];
        false -> xal_t9c_prod_join(al_car(Lists), xal_t9c_prod(al_cdr(Lists)), nil)
    end.

%% Builds every instance of one combination list, keeping product order.
% local
% -spec xal_t9c_make_instances(list(any()), list(any()), list(any())) -> xal_respair().
xal_t9c_make_instances(G, Combos, Acc) ->
    case (Combos =:= nil orelse Combos =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xal_let_ok(
                (inst(xal_t9c_make_instance(G, al_car(Combos))))(),
                xal_t9c_make_instances(G, al_cdr(Combos), al_cons(inst, Acc))
            )
    end.

%% Expands one constrained generic into its instances while enforcing the 64-instance per-program cap.
% local
% -spec xal_t9c_expand_generic(list(any()), #{string() => boolean()}, list(string()), integer()) -> xal_respair().
xal_t9c_expand_generic(G, Impls, Cands, Budget) ->
    xal_let_ok(
        (lists(xal_t9c_cand_lists(al_at(G, 2), Impls, Cands, nil)))(),
        case (xal_t9c_prod_count(lists, 1, Budget) > Budget) of
            true -> al_cons(nil, "Trait error: constrained generic expansion exceeds the 64-instance per-program cap");
            false ->
                Combos = xal_t9c_prod(lists),
                N = xal_proper_list_len(Combos),
                case (N > Budget) of
                    true -> al_cons(nil, "Trait error: constrained generic expansion exceeds the 64-instance per-program cap");
                    false ->
                        xal_let_ok(
                            (insts(xal_t9c_make_instances(G, Combos, nil)))(),
                            [true | al_cons(insts, al_wrap((Budget - N)))]
                        )
                end
        end
    ).

%% Size of the cartesian product, saturating at `cap` so a huge count is reported without being built.
% local
% -spec xal_t9c_prod_count(list(any()), integer(), integer()) -> integer().
xal_t9c_prod_count(Lists, Acc, Cap) ->
    case (Lists =:= nil orelse Lists =:= []) of
        true -> Acc;
        false -> case (Acc > Cap) of
            true -> Acc;
            false -> xal_t9c_prod_count(al_cdr(Lists), al_wrap((Acc * xal_proper_list_len(al_car(Lists)))), Cap)
        end
    end.

%% Membership check for a trait name inside one type variable's list of required trait bounds.
% local
% -spec xal_t9c_str_mem_p(string(), any()) -> boolean().
xal_t9c_str_mem_p(S, Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (S =:= al_car(Xs)) of
            true -> true;
            false -> xal_t9c_str_mem_p(S, al_cdr(Xs))
        end
    end.

%% True when every trait in `req` appears in `have`.
% local
% -spec xal_t9c_bounds_subset_p(list(string()), any()) -> boolean().
xal_t9c_bounds_subset_p(Req, Have) ->
    case (Req =:= nil orelse Req =:= []) of
        true -> true;
        false -> case (not al_truthy(xal_t9c_str_mem_p(al_car(Req), Have))) of
            true -> nil;
            false -> xal_t9c_bounds_subset_p(al_cdr(Req), Have)
        end
    end.

%% The scalars this extractor models exactly, the base case of every modelled type.
% local
% -spec xal_t9c_scalar_ty_p(any()) -> boolean().
xal_t9c_scalar_ty_p(S) ->
    (is_list(S) andalso
        ((S =:= "i64") orelse (S =:= "int") orelse (S =:= "bool") orelse (S =:= "str"))).

%% Canonical name of a declared type, type variable or scalar, or nil when the extractor does not model it.
% local
% -spec xal_t9c_named_ty(any(), #{string() => any()}, #{string() => boolean()}) -> string() | nil.
xal_t9c_named_ty(Ty, Tvmap, Mts) ->
    case (not (is_atom(Ty) andalso (not (Ty =:= nil orelse Ty =:= [])) andalso (not (Ty =:= true)))) of
        true -> nil;
        false ->
            S = string:lowercase(al_str(Ty)),
            case al_truthy(xal_t9c_scalar_ty_p(S)) of
                true -> S;
                false -> case maps:is_key(S, Tvmap) of
                    true -> S;
                    false -> case maps:is_key(S, Mts) of
                        true -> S;
                        false -> nil
                    end
                end
            end
    end.

%% Static type of a declared annotation for T9C dispatch: a scalar, a declared pure struct or data type, a
%% header type variable while checking a generic pre-substitution, one of the container shapes an element is
%% read back out of (`("list" T)`, `("vec" T)`, `("pair" A B)`), an optional `("?" T)` or map `("map" K V)` that
%% constrained-generic solving matches structurally, or nil (unknown), which fails closed.
% local
% -spec xal_t9c_ty_of(any(), #{string() => any()}, #{string() => boolean()}) -> any().
xal_t9c_ty_of(Ty, Tvmap, Mts) ->
    case is_atom(Ty) of
        true -> xal_t9c_named_ty(Ty, Tvmap, Mts);
        false -> case (not ((is_list(Ty) andalso Ty =/= []) andalso
            al_truthy(xal_proper_list_p(Ty)) andalso
            is_atom(al_car(Ty)) andalso
            (not al_null(al_car(Ty))))) of
            true -> nil;
            false -> H = string:lowercase(al_str(al_car(Ty))),
            N = xal_proper_list_len(Ty),
            case ((N =:= 2) andalso (H =:= "list")) of
                true -> E = xal_t9c_ty_of(al_nth(1, Ty), Tvmap, Mts),
                case (E =:= nil orelse E =:= []) of
                    true -> nil;
                    false -> ["list", E]
                end;
                false -> case ((N =:= 2) andalso (H =:= "pvec")) of
                    true -> E_1 = xal_t9c_ty_of(al_nth(1, Ty), Tvmap, Mts),
                    case (E_1 =:= nil orelse E_1 =:= []) of
                        true -> nil;
                        false -> ["pvec", E_1]
                    end;
                    false -> case ((N =:= 2) andalso (H =:= "vec")) of
                        true -> E_2 = xal_t9c_ty_of(al_nth(1, Ty), Tvmap, Mts),
                        case (E_2 =:= nil orelse E_2 =:= []) of
                            true -> nil;
                            false -> ["vec", E_2]
                        end;
                        false -> case ((N =:= 3) andalso (H =:= "vec") andalso is_number(al_nth(2, Ty))) of
                            true -> E_3 = xal_t9c_ty_of(al_nth(1, Ty), Tvmap, Mts),
                            case (E_3 =:= nil orelse E_3 =:= []) of
                                true -> nil;
                                false -> ["vec", E_3]
                            end;
                            false -> case ((N =:= 3) andalso (H =:= "pair")) of
                                true -> A = xal_t9c_ty_of(al_nth(1, Ty), Tvmap, Mts),
                                B = xal_t9c_ty_of(al_nth(2, Ty), Tvmap, Mts),
                                case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
                                    true -> nil;
                                    false -> ["pair", A, B]
                                end;
                                false -> case ((N =:= 2) andalso (H =:= "?")) of
                                    true -> E_4 = xal_t9c_ty_of(al_nth(1, Ty), Tvmap, Mts),
                                    case (E_4 =:= nil orelse E_4 =:= []) of
                                        true -> nil;
                                        false -> ["?", E_4]
                                    end;
                                    false -> case ((N =:= 3) andalso (H =:= "map")) of
                                        true -> K = xal_t9c_ty_of(al_nth(1, Ty), Tvmap, Mts),
                                        V = xal_t9c_ty_of(al_nth(2, Ty), Tvmap, Mts),
                                        case ((K =:= nil orelse K =:= []) orelse (V =:= nil orelse V =:= [])) of
                                            true -> nil;
                                            false -> ["map", K, V]
                                        end;
                                        false -> case ((N =:= 2) andalso al_pairp(al_car(al_cdr(Ty)))) of
                                            true -> xal_t9c_named_ty(al_car(Ty), Tvmap, Mts);
                                            false -> nil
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

%% Head of a container type value produced by `xal-t9c-ty-of`, or the empty string for a named type.
% local
% -spec xal_t9c_cty_head(any()) -> string().
xal_t9c_cty_head(Ty) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xal_proper_list_p(Ty)) andalso
        is_list(al_car(Ty))) of
        true -> al_car(Ty);
        false -> ""
    end.

%% Type `car` reads: the element of a list, or the left component of a pair.
% local
% -spec xal_t9c_car_ty(any()) -> any().
xal_t9c_car_ty(Ty) ->
    H = xal_t9c_cty_head(Ty),
    case ((H =:= "list") orelse (H =:= "pvec")) of
        true -> al_nth(1, Ty);
        false -> case (H =:= "pair") of
            true -> al_nth(1, Ty);
            false -> nil
        end
    end.

%% Type `cdr` returns: a list spine keeps its own type, a pair yields its right component.
% local
% -spec xal_t9c_cdr_ty(any()) -> any().
xal_t9c_cdr_ty(Ty) ->
    H = xal_t9c_cty_head(Ty),
    case (H =:= "list") of
        true -> Ty;
        false -> case (H =:= "pair") of
            true -> al_nth(2, Ty);
            false -> nil
        end
    end.

%% Element type `at` and `vec-ref` read out of a vector.
% local
% -spec xal_t9c_vec_elem_ty(any()) -> any().
xal_t9c_vec_elem_ty(Ty) ->
    H = xal_t9c_cty_head(Ty),
    case ((H =:= "vec") orelse (H =:= "pvec")) of
        true -> al_nth(1, Ty);
        false -> nil
    end.

%% True for a concrete type a trait may be implemented at: a modelled scalar or a declared pure struct or
%% data type, never a container and never a type variable.
% local
% -spec xal_t9c_concrete_ty_p(any(), #{string() => boolean()}) -> boolean().
xal_t9c_concrete_ty_p(S, Mts) ->
    case is_list(S) of
        true ->
            case xal_t9c_scalar_ty_p(S) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    maps:is_key(S, Mts)
            end;
        false -> nil
    end.

%% Field types one struct declaration declares, with a readability flag: an unreadable field spec leaves the
%% whole declaration unmodelled rather than modelled with a guessed field.
% local
% -spec xal_t9c_mts_sfields(any(), list(any())) -> {boolean(), any()}.
xal_t9c_mts_sfields(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case ((is_list(Fs) andalso Fs =/= []) andalso
            al_pairp(al_car(Fs)) andalso
            al_pairp(al_car(al_car(Fs)))) of
            true -> Inner = xal_t9c_mts_sfields(al_car(Fs), nil),
            case al_null(al_car(Inner)) of
                true -> [nil];
                false ->
                    Rest = xal_t9c_mts_sfields(al_cdr(Fs), nil),
                    case al_null(al_car(Rest)) of
                        true -> [nil];
                        false -> al_cons(true, xal_append_fast(lists:reverse(Acc), xal_append_fast(al_cdr(Inner), al_cdr(Rest))))
                    end
            end;
            false -> case (not ((is_list(Fs) andalso Fs =/= []) andalso
                al_pairp(al_car(Fs)) andalso
                al_truthy(xal_proper_list_p(al_car(Fs))) andalso
                (xal_proper_list_len(al_car(Fs)) >= 2) andalso
                is_atom(al_car(al_car(Fs))) andalso
                (not al_null(al_car(al_car(Fs)))))) of
                true -> [nil];
                false -> xal_t9c_mts_sfields(al_cdr(Fs), al_cons(xal_t21a_strip_ntbase(al_nth(1, al_car(Fs))), Acc))
            end
        end
    end.

%% Flattens a grouped field list into the flat `(name type ...)` specs the operation tables index.
% local
% -spec xal_t9c_flat_fields(any(), list(any())) -> list(any()).
xal_t9c_flat_fields(Fs, Acc) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Fs)) andalso al_pairp(al_car(al_car(Fs)))) of
            true -> xal_t9c_flat_fields(al_cdr(Fs), xal_rev_append(xal_t9c_flat_fields(al_car(Fs), nil), Acc));
            false -> xal_t9c_flat_fields(al_cdr(Fs), al_cons(xal_t21a_flat_field(al_car(Fs)), Acc))
        end
    end.

%% Field types of every variant of one data declaration, with the same readability flag.
% local
% -spec xal_t9c_mts_dfields(any(), list(any())) -> {boolean(), any()}.
xal_t9c_mts_dfields(Vars, Acc) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> al_cons(true, Acc);
        false -> case (is_atom(al_car(Vars)) andalso
            (not al_null(al_car(Vars))) andalso
            (not (al_car(Vars) =:= true))) of
            true -> xal_t9c_mts_dfields(al_cdr(Vars), Acc);
            false -> case (al_pairp(al_car(Vars)) andalso
                al_truthy(xal_proper_list_p(al_car(Vars))) andalso
                is_atom(al_car(al_car(Vars))) andalso
                (not al_null(al_car(al_car(Vars))))) of
                true -> R = xal_t9c_mts_sfields(al_cdr(al_car(Vars)), nil),
                case al_null(al_car(R)) of
                    true -> [nil];
                    false -> xal_t9c_mts_dfields(al_cdr(Vars), xal_append_fast(Acc, al_cdr(R)))
                end;
                false -> [nil]
            end
        end
    end.

%% Candidate declared types with their field types, in declaration order. A parameterized header or an
%% unreadable field shape is left out, so such a type is never modelled and every impl on it fails closed.
% local
% -spec xal_t9c_mts_cands(any(), #{string() => any()}, list(string())) -> {any(), any()}.
xal_t9c_mts_cands(Forms, Acc, Order) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> al_cons(Acc, lists:reverse(Order));
        false ->
            F = al_car(Forms),
            Hn = xal_t9c_head(F),
            Nm = case ((is_list(F) andalso F =/= []) andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(al_cdr(F))) andalso
                (not al_null(al_car(al_cdr(F)))) andalso
                (not (al_car(al_cdr(F)) =:= true))) of
                true -> al_car(al_cdr(F));
                false -> nil
            end,
            R = case (Nm =:= nil orelse Nm =:= []) of
                true -> [nil];
                false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
                    true -> xal_t9c_mts_sfields(al_cdr(al_cdr(F)), nil);
                    false -> case (Hn =:= "data") of
                        true -> xal_t9c_mts_dfields(al_cdr(al_cdr(F)), nil);
                        false -> [nil]
                    end
                end
            end,
            case al_null(al_car(R)) of
                true -> xal_t9c_mts_cands(al_cdr(Forms), Acc, Order);
                false ->
                    xal_t9c_mts_cands(
                        al_cdr(Forms),
                        al_put(Acc, string:lowercase(al_str(Nm)), al_cdr(R)),
                        al_cons(string:lowercase(al_str(Nm)), Order)
                    )
            end
    end.

%% True when every field type of one candidate is a modelled scalar or a type still in the candidate set.
% local
% -spec xal_t9c_mts_fields_ok_p(any(), #{string() => boolean()}) -> boolean().
xal_t9c_mts_fields_ok_p(Tys, Cur) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> true;
        false -> case (not (is_atom(al_car(Tys)) andalso
            (not al_null(al_car(Tys))) andalso
            (not (al_car(Tys) =:= true)) andalso
            al_truthy(begin
                S = string:lowercase(al_str(al_car(Tys))),
                case xal_t9c_scalar_ty_p(S) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        maps:is_key(S, Cur)
                end
            end))) of
            true -> nil;
            false -> xal_t9c_mts_fields_ok_p(al_cdr(Tys), Cur)
        end
    end.

%% One removal round over the surviving set, dropping every type that declares an unmodelled field type.
% local
% -spec xal_t9c_mts_round(list(string()), #{string() => any()}, #{string() => boolean()}, #{string() => boolean()}) -> #{string() => boolean()}.
xal_t9c_mts_round(Keys, Cands, Cur, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            xal_t9c_mts_round(
                al_cdr(Keys),
                Cands,
                Cur,
                case al_truthy(xal_t9c_mts_fields_ok_p(al_map_get_or(Cands, al_car(Keys), nil), Cur)) of
                    true -> al_put(Acc, al_car(Keys), true);
                    false -> Acc
                end
            )
    end.

%% Greatest fixpoint of the removal round: one unmodelled field (a float, a container, an unknown name)
%% removes its owner and every type that reaches it, while recursive declarations of modelled fields survive.
% local
% -spec xal_t9c_mts_fix(#{string() => any()}, #{string() => boolean()}, integer()) -> #{string() => boolean()}.
xal_t9c_mts_fix(Cands, Cur, Fuel) ->
    Nxt = xal_t9c_mts_round(maps:keys(Cur), Cands, Cur, #{}),
    case ((al_len(Nxt) =:= al_len(Cur)) orelse (Fuel =< 0)) of
        true -> Nxt;
        false -> xal_t9c_mts_fix(Cands, Nxt, al_wrap((Fuel - 1)))
    end.

%% Seeds the fixpoint with every candidate name.
% local
% -spec xal_t9c_mts_seed(list(string()), #{string() => boolean()}) -> #{string() => boolean()}.
xal_t9c_mts_seed(Keys, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false -> xal_t9c_mts_seed(al_cdr(Keys), al_put(Acc, al_car(Keys), true))
    end.

%% Keeps the declaration order of the modelled types, so monomorphization order stays deterministic.
% local
% -spec xal_t9c_mts_keep(list(string()), #{string() => boolean()}, list(string())) -> list(string()).
xal_t9c_mts_keep(Order, Mts, Acc) ->
    case (Order =:= nil orelse Order =:= []) of
        true -> lists:reverse(Acc);
        false -> case maps:is_key(al_car(Order), Mts) of
            true -> xal_t9c_mts_keep(al_cdr(Order), Mts, al_cons(al_car(Order), Acc));
            false -> xal_t9c_mts_keep(al_cdr(Order), Mts, Acc)
        end
    end.

%% Declared struct and data types this extractor models exactly, as a set and in declaration order.
% local
% -spec xal_t9c_mts(any()) -> {any(), any()}.
xal_t9c_mts(Forms) ->
    Cr = xal_t9c_mts_cands(Forms, #{}, nil),
    Mts = xal_t9c_mts_fix(al_car(Cr), xal_t9c_mts_seed(al_cdr(Cr), #{}), xal_proper_list_len(al_cdr(Cr))),
    al_cons(Mts, xal_t9c_mts_keep(al_cdr(Cr), Mts, nil)).

%% Result types of the accessors and functional updaters one struct declaration generates.
% local
% -spec xal_t9c_sop_fields(string(), any(), any(), #{string() => any()}, #{string() => boolean()}, #{string() => any()}) -> #{string() => any()}.
xal_t9c_sop_fields(Nstr, Nm, Fs, Tvmap, Mts, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false ->
            Fnm = string:lowercase(al_str(al_car(al_car(Fs)))),
            Fty = xal_t9c_ty_of(al_nth(1, al_car(Fs)), Tvmap, Mts),
            xal_t9c_sop_fields(
                Nstr,
                Nm,
                al_cdr(Fs),
                Tvmap,
                Mts,
                al_put(case (Fty =:= nil orelse Fty =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, (Nstr ++ "-" ++ Fnm), Fty)
                end, (Nstr ++ "-with-" ++ Fnm), Nstr)
            )
    end.

%% Result types of the operations one data variant generates: its constructor, predicate and accessors.
% local
% -spec xal_t9c_sop_var(string(), any(), #{string() => any()}, #{string() => boolean()}, #{string() => any()}) -> #{string() => any()}.
xal_t9c_sop_var(Nstr, V, Tvmap, Mts, Acc) ->
    case (is_atom(V) andalso (not (V =:= nil orelse V =:= [])) andalso (not (V =:= true))) of
        true -> al_put(al_put(Acc, string:lowercase(al_str(V)), Nstr), (string:lowercase(al_str(V)) ++ "-p"), "bool");
        false ->
            Vstr = string:lowercase(al_str(al_car(V))),
            xal_t9c_sop_vfields(
                Vstr,
                xal_t9c_flat_fields(al_cdr(V), nil),
                Tvmap,
                Mts,
                al_put(al_put(Acc, Vstr, Nstr), (Vstr ++ "-p"), "bool")
            )
    end.

%% Accessor result types of one data variant's fields.
% local
% -spec xal_t9c_sop_vfields(string(), any(), #{string() => any()}, #{string() => boolean()}, #{string() => any()}) -> #{string() => any()}.
xal_t9c_sop_vfields(Vstr, Fs, Tvmap, Mts, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false ->
            Fnm = string:lowercase(al_str(al_car(al_car(Fs)))),
            Fty = xal_t9c_ty_of(al_nth(1, al_car(Fs)), Tvmap, Mts),
            xal_t9c_sop_vfields(
                Vstr,
                al_cdr(Fs),
                Tvmap,
                Mts,
                case (Fty =:= nil orelse Fty =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, (Vstr ++ "-" ++ Fnm), Fty)
                end
            )
    end.

%% Result types of every operation the readable struct and data declarations generate, so a trait call on a
%% field read or on a freshly constructed record resolves at the type the compiler gives it.
% local
% -spec xal_t9c_sops(any(), #{string() => boolean()}, #{string() => any()}) -> #{string() => any()}.
xal_t9c_sops(Forms, Mts, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            Hn = xal_t9c_head(F),
            Nm = case ((is_list(F) andalso F =/= []) andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(al_cdr(F))) andalso
                (not al_null(al_car(al_cdr(F)))) andalso
                (not (al_car(al_cdr(F)) =:= true))) of
                true -> al_car(al_cdr(F));
                false -> nil
            end,
            Nstr = case (Nm =:= nil orelse Nm =:= []) of
                true -> "";
                false -> string:lowercase(al_str(Nm))
            end,
            case (Nm =:= nil orelse Nm =:= []) of
                true -> xal_t9c_sops(al_cdr(Forms), Mts, Acc);
                false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
                    true -> R = xal_t9c_mts_sfields(al_cdr(al_cdr(F)), nil),
                    case al_null(al_car(R)) of
                        true -> xal_t9c_sops(al_cdr(Forms), Mts, Acc);
                        false ->
                            xal_t9c_sops(
                                al_cdr(Forms),
                                Mts,
                                xal_t9c_sop_fields(
                                    Nstr,
                                    Nm,
                                    xal_t9c_flat_fields(al_cdr(al_cdr(F)), nil),
                                    #{},
                                    Mts,
                                    al_put(al_put(Acc, string:lowercase(al_str(xal_struct_op_sym_make(Nm))), Nstr), (Nstr ++ "-p"), "bool")
                                )
                            )
                    end;
                    false -> case (Hn =:= "data") of
                        true -> R_1 = xal_t9c_mts_dfields(al_cdr(al_cdr(F)), nil),
                        case al_null(al_car(R_1)) of
                            true -> xal_t9c_sops(al_cdr(Forms), Mts, Acc);
                            false ->
                                xal_t9c_sops(
                                    al_cdr(Forms),
                                    Mts,
                                    xal_t9c_sop_vars(Nstr, al_cdr(al_cdr(F)), Mts, al_put(Acc, (Nstr ++ "-p"), "bool"))
                                )
                        end;
                        false -> xal_t9c_sops(al_cdr(Forms), Mts, Acc)
                    end
                end
            end
    end.

%% Walks every variant of one data declaration.
% local
% -spec xal_t9c_sop_vars(string(), any(), #{string() => boolean()}, #{string() => any()}) -> #{string() => any()}.
xal_t9c_sop_vars(Nstr, Vars, Mts, Acc) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> Acc;
        false -> xal_t9c_sop_vars(Nstr, al_cdr(Vars), Mts, xal_t9c_sop_var(Nstr, al_car(Vars), #{}, Mts, Acc))
    end.

%% Declared parameters of every plain (non-parameterized) def and of the constructors, accessors and updaters the
%% readable struct and data declarations generate, one `(type . annotation)` pair per parameter (an untyped one is
%% `(nil . nil)`), so a generic body cannot pass a value of a caller type variable where one declares a concrete type.
% local
% -spec xal_t9c_psigs(any(), #{string() => boolean()}, #{string() => any()}) -> #{string() => any()}.
xal_t9c_psigs(Forms, Mts, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            Hn = xal_t9c_head(F),
            Nm = case ((is_list(F) andalso F =/= []) andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(al_cdr(F))) andalso
                (not al_null(al_car(al_cdr(F)))) andalso
                (not (al_car(al_cdr(F)) =:= true))) of
                true -> al_car(al_cdr(F));
                false -> nil
            end,
            Nstr = case (Nm =:= nil orelse Nm =:= []) of
                true -> "";
                false -> string:lowercase(al_str(Nm))
            end,
            case (Nm =:= nil orelse Nm =:= []) of
                true -> xal_t9c_psigs(al_cdr(Forms), Mts, Acc);
                false -> case (((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) andalso
                    al_pairp(al_cdr(al_cdr(F)))) of
                    true -> xal_t9c_psigs(al_cdr(Forms), Mts, al_put(Acc, Nstr, xal_t9c_psig_params(al_nth(2, F), Mts, nil)));
                    false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
                        true -> Fs = xal_t9c_flat_fields(al_cdr(al_cdr(F)), nil),
                        Self = al_cons(Nstr, Nm),
                        xal_t9c_psigs(
                            al_cdr(Forms),
                            Mts,
                            xal_t9c_psig_sfields(
                                Nstr,
                                Self,
                                Fs,
                                Mts,
                                al_put(al_put(Acc, ("make-" ++ Nstr), xal_t9c_psig_params(Fs, Mts, nil)), string:lowercase(al_str(xal_struct_op_sym_make(Nm))), xal_t9c_psig_params(Fs, Mts, nil))
                            )
                        );
                        false -> case (Hn =:= "data") of
                            true -> xal_t9c_psigs(al_cdr(Forms), Mts, xal_t9c_psig_vars(al_cons(Nstr, Nm), al_cdr(al_cdr(F)), Mts, Acc));
                            false -> xal_t9c_psigs(al_cdr(Forms), Mts, Acc)
                        end
                    end
                end
            end
    end.

%% `(type . annotation)` pairs of one parameter or field list, in order.
% local
% -spec xal_t9c_psig_params(any(), #{string() => boolean()}, list(any())) -> list(any()).
xal_t9c_psig_params(Ps, Mts, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xal_t9c_psig_params(
                al_cdr(Ps),
                Mts,
                al_cons(case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P)) andalso is_atom(al_car(P))) of
                    true -> al_cons(xal_t9c_ty_of(al_nth(1, P), #{}, Mts), al_nth(1, P));
                    false -> [nil]
                end, Acc)
            )
    end.

%% Accessor and updater parameters of one struct's fields: `<s>-<f>` takes the struct, `<s>-with-<f>` the struct and
%% the field's type.
% local
% -spec xal_t9c_psig_sfields(string(), any(), any(), #{string() => boolean()}, #{string() => any()}) -> #{string() => any()}.
xal_t9c_psig_sfields(Nstr, Self, Fs, Mts, Acc) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> Acc;
        false ->
            Fd = al_car(Fs),
            Ok = ((is_list(Fd) andalso Fd =/= []) andalso
                al_pairp(al_cdr(Fd)) andalso
                is_atom(al_car(Fd)) andalso
                (not al_null(al_car(Fd)))),
            Fnm = case al_truthy(Ok) of
                true -> string:lowercase(al_str(al_car(Fd)));
                false -> ""
            end,
            xal_t9c_psig_sfields(
                Nstr,
                Self,
                al_cdr(Fs),
                Mts,
                case (not al_truthy(Ok)) of
                    true -> Acc;
                    false -> al_put(al_put(Acc, (Nstr ++ "-" ++ Fnm), [Self]), (Nstr ++ "-with-" ++ Fnm), [Self, al_cons(xal_t9c_ty_of(al_nth(1, Fd), #{}, Mts), al_nth(1, Fd))])
                end
            )
    end.

%% Constructor and accessor parameters of every variant of one data declaration: a variant constructor takes its
%% fields and a field accessor `<v>-<f>` the data type.
% local
% -spec xal_t9c_psig_vars(any(), any(), #{string() => boolean()}, #{string() => any()}) -> #{string() => any()}.
xal_t9c_psig_vars(Self, Vars, Mts, Acc) ->
    case (not (is_list(Vars) andalso Vars =/= [])) of
        true -> Acc;
        false ->
            V = al_car(Vars),
            xal_t9c_psig_vars(
                Self,
                al_cdr(Vars),
                Mts,
                case ((is_list(V) andalso V =/= []) andalso is_atom(al_car(V)) andalso (not al_null(al_car(V)))) of
                    true ->
                        Vstr = string:lowercase(al_str(al_car(V))),
                        Fs = xal_t9c_flat_fields(al_cdr(V), nil),
                        xal_t9c_psig_vfields(Vstr, Self, Fs, al_put(Acc, Vstr, xal_t9c_psig_params(Fs, Mts, nil)));
                    false -> Acc
                end
            )
    end.

%% Field accessor parameters `<v>-<f>` of one data variant.
% local
% -spec xal_t9c_psig_vfields(string(), any(), any(), #{string() => any()}) -> #{string() => any()}.
xal_t9c_psig_vfields(Vstr, Self, Fs, Acc) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> Acc;
        false ->
            xal_t9c_psig_vfields(
                Vstr,
                Self,
                al_cdr(Fs),
                case (al_pairp(al_car(Fs)) andalso
                    is_atom(al_car(al_car(Fs))) andalso
                    (not al_null(al_car(al_car(Fs))))) of
                    true -> al_put(Acc, (Vstr ++ "-" ++ string:lowercase(al_str(al_car(al_car(Fs))))), [Self]);
                    false -> Acc
                end
            )
    end.

%% Carries the declaration-generated operation types into the return-type table, never over a type a
%% definition of the same name already supplied.
% local
% -spec xal_t9c_defret_sops(list(string()), #{string() => any()}, #{string() => any()}) -> #{string() => any()}.
xal_t9c_defret_sops(Keys, Sops, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            xal_t9c_defret_sops(
                al_cdr(Keys),
                Sops,
                case al_null(al_map_get_or(Acc, al_car(Keys), nil)) of
                    true -> al_put(Acc, al_car(Keys), maps:get(al_car(Keys), Sops, nil));
                    false -> Acc
                end
            )
    end.

%% Collects all binder names from a parameter or `bind` list so shadowing checks can reject colliding locals.
% local
% -spec xal_t9c_binder_names(any(), list(any())) -> list(any()).
xal_t9c_binder_names(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xal_t9c_binder_names(
                al_cdr(Ps),
                case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
                    true -> al_cons(al_car(P), Acc);
                    false -> case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                        true -> al_cons(P, Acc);
                        false -> Acc
                    end
                end
            )
    end.

%% Collects every symbol in a pattern tree so `match` arms cannot shadow trait methods or constrained generics.
% local
% -spec xal_t9c_pat_names(list(any()), list(any())) -> list(any()).
xal_t9c_pat_names(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> case (is_atom(al_car(Stk)) andalso (not al_null(al_car(Stk)))) of
            true -> xal_t9c_pat_names(al_cdr(Stk), al_cons(al_car(Stk), Acc));
            false -> case al_pairp(al_car(Stk)) of
                true -> xal_t9c_pat_names([caar(Stk) | al_cons(cdar(Stk), al_cdr(Stk))], Acc);
                false -> xal_t9c_pat_names(al_cdr(Stk), Acc)
            end
        end
    end.

%% Refuses any local binder that shadows a trait method or constrained generic name, preventing silent mis-dispatch
%% into an impl when runtime calls would resolve to the local binding instead.
% local
% -spec xal_t9c_check_shadow(list(any()), list(any())) -> xal_respair().
xal_t9c_check_shadow(Names, Ctx) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(true, true);
        false ->
            Nm = al_car(Names),
            case (not (is_atom(Nm) andalso (not (Nm =:= nil orelse Nm =:= [])))) of
                true -> xal_t9c_check_shadow(al_cdr(Names), Ctx);
                false ->
                    Low = string:lowercase(al_str(Nm)),
                    case maps:is_key(Low, al_at(Ctx, 0)) of
                        true -> al_cons(nil, ("Trait error: binder " ++ Low ++ " may not shadow trait method " ++ Low));
                        false -> case maps:is_key(Low, al_at(Ctx, 3)) of
                            true -> al_cons(nil, ("Trait error: binder " ++ Low ++ " may not shadow constrained generic " ++ Low));
                            false -> xal_t9c_check_shadow(al_cdr(Names), Ctx)
                        end
                    end
            end
    end.

%% Clears every symbol a pattern or binder list can bind: this pass types only a def's own parameters and
%% `let` binders, so a shadowed name must lose its declared type rather than keep a stale one.
% local
% -spec xal_t9c_clear_pat(list(any()), #{string() => any()}) -> #{string() => any()}.
xal_t9c_clear_pat(Stk, Env) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Env;
        false -> case (is_atom(al_car(Stk)) andalso (not al_null(al_car(Stk)))) of
            true -> xal_t9c_clear_pat(al_cdr(Stk), al_put(Env, string:lowercase(al_str(al_car(Stk))), nil));
            false -> case al_pairp(al_car(Stk)) of
                true -> xal_t9c_clear_pat([caar(Stk) | al_cons(cdar(Stk), al_cdr(Stk))], Env);
                false -> xal_t9c_clear_pat(al_cdr(Stk), Env)
            end
        end
    end.

%% Seeds a def body's static type environment from its typed or refined parameters; untyped ones stay unknown.
% local
% -spec xal_t9c_param_env(any(), #{string() => any()}, #{string() => boolean()}, #{string() => any()}) -> #{string() => any()}.
xal_t9c_param_env(Ps, Tvmap, Mts, Env) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Env;
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso
                al_truthy(xal_proper_list_p(P)) andalso
                al_truthy(begin
                    N = xal_proper_list_len(P),
                    ((N =:= 2) orelse (N =:= 3))
                end) andalso
                is_atom(al_car(P)) andalso
                (not al_null(al_car(P)))) of
                true -> xal_t9c_param_env(
                    al_cdr(Ps),
                    Tvmap,
                    Mts,
                    al_put(Env, string:lowercase(al_str(al_car(P))), xal_t9c_ty_of(al_nth(1, P), Tvmap, Mts))
                );
                false -> case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                    true -> xal_t9c_param_env(al_cdr(Ps), Tvmap, Mts, al_put(Env, string:lowercase(al_str(P)), nil));
                    false -> xal_t9c_param_env(al_cdr(Ps), Tvmap, Mts, Env)
                end
            end
    end.

%% Rewrites a call's arguments, returning the rewritten list together with their inferred static types.
% local
% -spec xal_t9c_rw_args(any(), #{string() => any()}, list(any()), list(any()), list(any())) -> xal_respair().
xal_t9c_rw_args(Xs, Env, Ctx, Aacc, Tacc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> al_cons(true, al_vec([lists:reverse(Aacc), lists:reverse(Tacc)]));
        false ->
            xal_let_ok(
                (r(xal_t9c_rw(al_car(Xs), Env, Ctx)))(),
                xal_t9c_rw_args(al_cdr(Xs), Env, Ctx, al_cons(al_at(r, 0), Aacc), al_cons(al_at(r, 1), Tacc))
            )
    end.

%% Rewrites every expression of a form list under one environment, preserving order and any dotted tail.
% local
% -spec xal_t9c_rw_list(any(), #{string() => any()}, list(any()), list(any())) -> xal_respair().
xal_t9c_rw_list(Xs, Env, Ctx, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> al_cons(true, xal_rev_append(Acc, Xs));
            false -> xal_let_ok(
                (r(xal_t9c_rw(al_car(Xs), Env, Ctx)))(),
                xal_t9c_rw_list(al_cdr(Xs), Env, Ctx, al_cons(al_at(r, 0), Acc))
            )
        end
    end.

%% True when every inferred argument type in `tys` is `"i64"`.
% local
% -spec xal_t9c_all_i64_tys_p(list(any())) -> boolean().
xal_t9c_all_i64_tys_p(Tys) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> true;
        false -> case (not (al_car(Tys) =:= "i64")) of
            true -> nil;
            false -> xal_t9c_all_i64_tys_p(al_cdr(Tys))
        end
    end.

%% Infers the static result type of a plain call to a total builtin or declared def, returning nil when unknown.
%% `string-length` and `char-code` stay unknown: the compiler's resolver does not type them as receivers either. Inside
%% a generic body (`'check` mode), operand-typed builtins (`fx*`, `<`/`>`/`<=`/`>=`, `cat`/`string-append`) and plain
%% defs or struct/data ops with non-`any` parameters stay unknown if any required operand has unknown type, since that
%% operand may hide a caller type variable (for example `(car (list x))`) that the compiler rejects there.
% local
% -spec xal_t9c_plain_ret_ty(string(), list(any()), list(any())) -> any().
xal_t9c_plain_ret_ty(Hn, Atys, Ctx) ->
    Dr = al_map_get_or(al_at(Ctx, 4), Hn, nil),
    Chk = (al_at(Ctx, 6) =:= check),
    case (not (Dr =:= nil orelse Dr =:= [])) of
        true -> case (al_truthy(Chk) andalso
            maps:is_key(Hn, al_at(Ctx, 8)) andalso
            (not al_truthy(xal_t9c_psig_all_known_p(maps:get(Hn, al_at(Ctx, 8), nil), Atys)))) of
            true -> nil;
            false -> Dr
        end;
        false -> case ((Hn =:= "car") andalso (xal_proper_list_len(Atys) =:= 1)) of
            true -> xal_t9c_car_ty(al_car(Atys));
            false -> case ((Hn =:= "cdr") andalso (xal_proper_list_len(Atys) =:= 1)) of
                true -> xal_t9c_cdr_ty(al_car(Atys));
                false -> case (((Hn =:= "at") orelse (Hn =:= "vec-ref")) andalso (xal_proper_list_len(Atys) =:= 2)) of
                    true -> xal_t9c_vec_elem_ty(al_car(Atys));
                    false -> case ((Hn =:= "fx+") orelse
                        (Hn =:= "fx-") orelse
                        (Hn =:= "fx*") orelse
                        (Hn =:= "fxand") orelse
                        (Hn =:= "fxor") orelse
                        (Hn =:= "fxxor") orelse
                        (Hn =:= "fxshl") orelse
                        (Hn =:= "fxshr") orelse
                        (Hn =:= "fxmulhi")) of
                        true -> case (al_truthy(Chk) andalso (not al_truthy(xal_t9c_all_known_p(Atys)))) of
                            true -> nil;
                            false -> "i64"
                        end;
                        false -> case (Hn =:= "len") of
                            true -> "i64";
                            false -> case (((Hn =:= "+") orelse (Hn =:= "-") orelse (Hn =:= "*")) andalso
                                (is_list(Atys) andalso Atys =/= []) andalso
                                al_truthy(xal_t9c_all_i64_tys_p(Atys))) of
                                true -> "i64";
                                false -> case ((Hn =:= "not") orelse
                                    (Hn =:= "null") orelse
                                    (Hn =:= "=") orelse
                                    (Hn =:= "equal") orelse
                                    (Hn =:= "eq")) of
                                    true -> "bool";
                                    false -> case ((Hn =:= "<") orelse
                                        (Hn =:= ">") orelse
                                        (Hn =:= "<=") orelse
                                        (Hn =:= ">=") orelse
                                        (Hn =:= "fx=") orelse
                                        (Hn =:= "fx<") orelse
                                        (Hn =:= "fx>") orelse
                                        (Hn =:= "fx<=") orelse
                                        (Hn =:= "fx>=")) of
                                        true -> case (al_truthy(Chk) andalso (not al_truthy(xal_t9c_all_known_p(Atys)))) of
                                            true -> nil;
                                            false -> "bool"
                                        end;
                                        false -> case (Hn =:= "str") of
                                            true -> "str";
                                            false -> case ((Hn =:= "cat") orelse (Hn =:= "string-append")) of
                                                true -> case (al_truthy(Chk) andalso (not al_truthy(xal_t9c_all_known_p(Atys)))) of
                                                    true -> nil;
                                                    false -> "str"
                                                end;
                                                false -> case ((Hn =:= "if") andalso (xal_proper_list_len(Atys) =:= 3)) of
                                                    true -> xal_t9c_join_ty(al_nth(1, Atys), al_nth(2, Atys));
                                                    false -> case ((Hn =:= "progn") andalso (is_list(Atys) andalso Atys =/= [])) of
                                                        true -> al_nth(al_wrap((xal_proper_list_len(Atys) - 1)), Atys);
                                                        false -> case (Hn =:= "list") of
                                                            true -> xal_t9c_lit_ty("list-lit", Atys);
                                                            false -> case (Hn =:= "vec") of
                                                                true -> xal_t9c_lit_ty("vec-lit", Atys);
                                                                false -> case ((Hn =:= "cons") andalso (xal_proper_list_len(Atys) =:= 2)) of
                                                                    true -> xal_t9c_cons_lit_ty(al_car(Atys), al_nth(1, Atys));
                                                                    false -> case ((Hn =:= "reverse") andalso (xal_proper_list_len(Atys) =:= 1)) of
                                                                        true -> xal_t9c_as_lit_ty("list", al_car(Atys));
                                                                        false -> case ((Hn =:= "append") andalso (is_list(Atys) andalso Atys =/= [])) of
                                                                            true -> xal_t9c_append_lit_ty(Atys, ["list-lit"]);
                                                                            false -> nil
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
            end
        end
    end.

%% True when no inferred type in `tys` is unknown.
% local
% -spec xal_t9c_all_known_p(list(any())) -> boolean().
xal_t9c_all_known_p(Tys) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> true;
        false -> case al_null(al_car(Tys)) of
            true -> nil;
            false -> xal_t9c_all_known_p(al_cdr(Tys))
        end
    end.

%% Type of an `if` whose branches have types `t1` and `t2`: their common type, or the literal form of a list or
%% vector both branches are (a declared `(list T)` joins a `(list ...)` literal of T, or nil, as `("list-lit" T)`).
% local
% -spec xal_t9c_join_ty(any(), any()) -> any().
xal_t9c_join_ty(T1, T2) ->
    case ((not (T1 =:= nil orelse T1 =:= [])) andalso (T1 =:= T2)) of
        true -> T1;
        false -> case ((T1 =:= nil orelse T1 =:= []) orelse (T2 =:= nil orelse T2 =:= [])) of
            true -> nil;
            false -> L1 = xal_t9c_as_lit_ty("list", T1),
            L2 = xal_t9c_as_lit_ty("list", T2),
            V1 = xal_t9c_as_lit_ty("vec", T1),
            V2 = xal_t9c_as_lit_ty("vec", T2),
            case ((not (L1 =:= nil orelse L1 =:= [])) andalso (not (L2 =:= nil orelse L2 =:= []))) of
                true -> xal_t9c_meet_lit_ty(L1, L2);
                false -> case ((not (V1 =:= nil orelse V1 =:= [])) andalso (not (V2 =:= nil orelse V2 =:= []))) of
                    true -> xal_t9c_meet_lit_ty(V1, V2);
                    false -> nil
                end
            end
        end
    end.

%% Literal form `("list-lit" ...)` (or `("vec-lit" ...)` for `kind` "vec") of a declared or literal container type of
%% that kind, else nil.
% local
% -spec xal_t9c_as_lit_ty(string(), any()) -> any().
xal_t9c_as_lit_ty(Kind, Ty) ->
    H = xal_t9c_cty_head(Ty),
    Lit = (Kind ++ "-lit"),
    case (H =:= Lit) of
        true -> Ty;
        false -> case ((H =:= Kind) andalso (xal_proper_list_len(Ty) =:= 2)) of
            true -> [Lit, al_nth(1, Ty)];
            false -> nil
        end
    end.

%% Common literal type of two literal container types of one kind: an empty literal takes the other's element type,
%% equal element types are kept, and different ones are unknown.
% local
% -spec xal_t9c_meet_lit_ty(any(), any()) -> any().
xal_t9c_meet_lit_ty(A, B) ->
    case al_null(al_cdr(A)) of
        true -> B;
        false -> case al_null(al_cdr(B)) of
            true -> A;
            false -> case (al_nth(1, A) =:= al_nth(1, B)) of
                true -> A;
                false -> nil
            end
        end
    end.

%% Type of `(append l ...)`: the literal list type every argument shares, or nil when one is not a list of the
%% common element type.
% local
% -spec xal_t9c_append_lit_ty(list(any()), any()) -> any().
xal_t9c_append_lit_ty(Tys, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> Acc;
        false -> L = xal_t9c_as_lit_ty("list", al_car(Tys)),
        case (L =:= nil orelse L =:= []) of
            true -> nil;
            false ->
                M = xal_t9c_meet_lit_ty(Acc, L),
                case (M =:= nil orelse M =:= []) of
                    true -> nil;
                    false -> xal_t9c_append_lit_ty(al_cdr(Tys), M)
                end
        end
    end.

%% Literal container type `(head T)` when every element type is the one named type T, `(head)` when there are no
%% elements, else nil (unknown).
% local
% -spec xal_t9c_lit_ty(string(), list(any())) -> any().
xal_t9c_lit_ty(Head, Atys) ->
    case (Atys =:= nil orelse Atys =:= []) of
        true -> [Head];
        false -> case (is_list(al_car(Atys)) andalso al_truthy(xal_t9c_all_ty_p(al_cdr(Atys), al_car(Atys)))) of
            true -> [Head, al_car(Atys)];
            false -> nil
        end
    end.

%% True when every type in `tys` is the named type `ty`.
% local
% -spec xal_t9c_all_ty_p(list(any()), string()) -> boolean().
xal_t9c_all_ty_p(Tys, Ty) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> true;
        false -> case (not (al_car(Tys) =:= Ty)) of
            true -> nil;
            false -> xal_t9c_all_ty_p(al_cdr(Tys), Ty)
        end
    end.

%% Type of `(cons e l)`: a literal list of e's named type when l is a list (literal or declared) of that type or the
%% empty literal, a literal pair `("pair-lit" E L)` when l has a known non-list type, else nil (unknown).
% local
% -spec xal_t9c_cons_lit_ty(any(), any()) -> any().
xal_t9c_cons_lit_ty(Ety, Lty) ->
    H = xal_t9c_cty_head(Lty),
    case ((Ety =:= nil orelse Ety =:= []) orelse (Lty =:= nil orelse Lty =:= [])) of
        true -> nil;
        false -> case ((H =:= "list") orelse (H =:= "list-lit")) of
            true -> case (not is_list(Ety)) of
                true -> nil;
                false -> case ((H =:= "list-lit") andalso al_null(al_cdr(Lty))) of
                    true -> ["list-lit", Ety];
                    false -> case (al_nth(1, Lty) =:= Ety) of
                        true -> ["list-lit", Ety];
                        false -> nil
                    end
                end
            end;
            false -> ["pair-lit", Ety, Lty]
        end
    end.

%% Collects def parameters whose static type is a runtime-guarded non-callable scalar (`i64` or `str`; never `bool`,
%% container elements, or local bindings), used solely to restrict `xal-t9c-fold-functionp-p` to sound cases.
% local
% -spec xal_t9c_guarded_params(any(), #{string() => any()}, #{string() => boolean()}, #{string() => boolean()}) -> #{string() => boolean()}.
xal_t9c_guarded_params(Ps, Tvmap, Mts, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso
                al_truthy(xal_proper_list_p(P)) andalso
                al_truthy(begin
                    N = xal_proper_list_len(P),
                    ((N =:= 2) orelse (N =:= 3))
                end) andalso
                is_atom(al_car(P)) andalso
                (not al_null(al_car(P)))) of
                true ->
                    Ty = xal_t9c_ty_of(al_nth(1, P), Tvmap, Mts),
                    xal_t9c_guarded_params(
                        al_cdr(Ps),
                        Tvmap,
                        Mts,
                        case ((Ty =:= "i64") orelse (Ty =:= "str")) of
                            true -> al_put(Acc, string:lowercase(al_str(al_car(P))), true);
                            false -> Acc
                        end
                    );
                false -> xal_t9c_guarded_params(al_cdr(Ps), Tvmap, Mts, Acc)
            end
    end.

%% True when any top-level, module, or progn declaration introduces a macro or name matching `target`.
% local
% -spec xal_t9c_macro_or_progn_defines_p(any(), string()) -> boolean().
xal_t9c_macro_or_progn_defines_p(Forms, Target) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false ->
            F = al_car(Forms),
            Hn = xal_t9c_head(F),
            Hdr = case ((is_list(F) andalso F =/= []) andalso al_pairp(al_cdr(F))) of
                true -> al_car(al_cdr(F));
                false -> nil
            end,
            Nm = case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= [])) andalso (not (Hdr =:= true))) of
                true -> Hdr;
                false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
                    is_atom(al_car(Hdr)) andalso
                    (not al_null(al_car(Hdr)))) of
                    true -> al_car(Hdr);
                    false -> nil
                end
            end,
            case ((Hn =:= "defmacro") andalso
                (not (Nm =:= nil orelse Nm =:= [])) andalso
                (string:lowercase(al_str(Nm)) =:= Target)) of
                true -> true;
                false -> case (Hn =:= "module") of
                    true -> case xal_t9c_macro_or_progn_defines_p(al_cdr(al_cdr(F)), Target) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xal_t9c_macro_or_progn_defines_p(al_cdr(Forms), Target)
                    end;
                    false -> case (Hn =:= "progn") of
                        true -> Pr = xal_t9c_decl_names(al_cdr(F), #{}),
                        case al_null(al_car(Pr)) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case maps:is_key(Target, al_cdr(Pr)) of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        case xal_t9c_macro_or_progn_defines_p(al_cdr(F), Target) of
                                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                            _ ->
                                                xal_t9c_macro_or_progn_defines_p(al_cdr(Forms), Target)
                                        end
                                end
                        end;
                        false -> xal_t9c_macro_or_progn_defines_p(al_cdr(Forms), Target)
                    end
                end
            end
    end.

%% Replaces slot 10 (the runtime-guarded scalar parameter set) in T9C rewrite context `ctx`.
% local
% -spec xal_t9c_with_guarded(list(any()), #{string() => boolean()}) -> list(any()).
xal_t9c_with_guarded(Ctx, Gp) ->
    al_vec([
        al_at(Ctx, 0),
        al_at(Ctx, 1),
        al_at(Ctx, 2),
        al_at(Ctx, 3),
        al_at(Ctx, 4),
        al_at(Ctx, 5),
        al_at(Ctx, 6),
        al_at(Ctx, 7),
        al_at(Ctx, 8),
        al_at(Ctx, 9),
        Gp,
        al_at(Ctx, 11)
    ]).

%% Deletes every symbol name in `names` from guarded-parameter map `gp`.
% local
% -spec xal_t9c_del_guarded(list(any()), #{string() => boolean()}) -> #{string() => boolean()}.
xal_t9c_del_guarded(Names, Gp) ->
    case ((Names =:= nil orelse Names =:= []) orelse (al_len(Gp) =:= 0)) of
        true -> Gp;
        false ->
            Nm = al_car(Names),
            xal_t9c_del_guarded(
                al_cdr(Names),
                case (is_atom(Nm) andalso (not (Nm =:= nil orelse Nm =:= []))) of
                    true -> maps:remove(string:lowercase(al_str(Nm)), Gp);
                    false -> Gp
                end
            )
    end.

%% Drops shadowed binder names from slot 10 of `ctx`, returning `ctx` unchanged in O(1) when no guarded params remain.
% local
% -spec xal_t9c_drop_guarded(list(any()), list(any())) -> list(any()).
xal_t9c_drop_guarded(Names, Ctx) ->
    Gp = al_at(Ctx, 10),
    case ((Names =:= nil orelse Names =:= []) orelse (al_len(Gp) =:= 0)) of
        true -> Ctx;
        false -> xal_t9c_with_guarded(Ctx, xal_t9c_del_guarded(Names, Gp))
    end.

%% Folds functionp only when unshadowed globally and locally on a runtime-guarded scalar def parameter (`i64` or `str`).
% local
% -spec xal_t9c_fold_functionp_p(string(), any(), list(any()), #{string() => any()}, list(any())) -> boolean().
xal_t9c_fold_functionp_p(Hn, Args, ArgTypes, Env, Ctx) ->
    case (al_at(Ctx, 6) =:= rw) of
        true ->
            case al_truthy(al_at(Ctx, 11)) of
                true ->
                    ((Hn =:= "functionp") andalso
                        (not maps:is_key(Hn, Env)) andalso
                        (not maps:is_key(Hn, al_at(Ctx, 8))) andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        al_null(al_cdr(Args)) andalso
                        is_atom(al_car(Args)) andalso
                        (not al_null(al_car(Args))) andalso
                        maps:is_key(string:lowercase(al_str(al_car(Args))), al_at(Ctx, 10)));
                false -> nil
            end;
        false -> nil
    end.

%% Rewrites an ordinary call or special form, inferring concrete scalar types from known defs, `if`, and total builtins.
%% Inside a generic body (`'check` mode) a named call's arguments are first checked by `xal-t9c-check-plain-args`.
% local
% -spec xal_t9c_rw_plain(any(), string(), #{string() => any()}, list(any())) -> xal_respair().
xal_t9c_rw_plain(E, Hn, Env, Ctx) ->
    xal_let_ok(
        (hr(
            case is_atom(al_car(E)) of
                true -> al_cons(true, al_vec([al_car(E), nil]));
                false -> xal_t9c_rw(al_car(E), Env, Ctx)
            end
        ))(ar(xal_t9c_rw_args(al_cdr(E), Env, Ctx, nil, nil)), a__ck(
            case ((al_at(Ctx, 6) =:= check) andalso is_atom(al_car(E)) andalso (not maps:is_key(Hn, Env))) of
                true -> xal_t9c_check_plain_args(Hn, al_at(ar, 1), Ctx);
                false -> al_cons(true, true)
            end
        )),
        case al_truthy(xal_t9c_fold_functionp_p(Hn, al_at(ar, 0), al_at(ar, 1), Env, Ctx)) of
            true -> al_cons(true, al_vec([nil, "bool"]));
            false -> al_cons(true, al_vec([al_cons(al_at(hr, 0), al_at(ar, 0)), xal_t9c_plain_ret_ty(Hn, al_at(ar, 1), Ctx)]))
        end
    ).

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

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

