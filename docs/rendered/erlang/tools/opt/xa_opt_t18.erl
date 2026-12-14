% [Alien pure view (erlang) | 37 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xao_t18_rec_pat_p/1, xao_t18_ty_pat_p/1, xao_t18_opt_kw_p/1, xao_t18_kw_sym_p/1, xao_t18_pun_sym/1, xao_t18_valid_var_sym_p/1, xao_t18_collect_rec_pat_vars/2, xao_t18_collect_pat_dflts/2, xao_t18_parse_some/2, xao_t18_parse_ifmatch/1, xao_t18_improper_push_pat/2, xao_t18_check_thread_pat/2, xao_t18_check_thread_some/2, xao_t18_check_thread_ifmatch/2, xao_t18_push_pat_dflts_sh/3, xao_t18_push_some_sh/4, xao_t18_push_ifmatch_sh/3, xao_t18_pat_walk_rec/4, xao_t18_pat_walk_ty/4, xao_t18_taint_push_pat_dflts/3, xao_t18_taint_push_some/5, xao_t18_taint_push_ifmatch/5, xao_t18_ni_push_some/5, xao_t18_ni_push_ifmatch/5, xao_t18_opt_pat_d/10, xao_t18_opt_pat/9, xao_t18_opt_some/11, xao_t18_opt_ifmatch/11, xao_t18_vstep_pat/9, xao_t18_vstep_some/10, xao_t18_vstep_ifmatch/10]).

%% True when `pat` is a `(record ...)` pattern form.
% -spec xao_t18_rec_pat_p(any()) -> boolean().
xao_t18_rec_pat_p(Pat) ->
    case (is_list(Pat) andalso Pat =/= []) of
        true ->
            case al_truthy(xao_proper_list_p(Pat)) of
                true ->
                    case al_truthy(xao_non_nil_sym_p(al_car(Pat))) of
                        true ->
                            (string:lowercase(al_str(al_car(Pat))) =:= "record");
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when `pat` is a `(: ...)` type pattern form.
% -spec xao_t18_ty_pat_p(any()) -> boolean().
xao_t18_ty_pat_p(Pat) ->
    case (is_list(Pat) andalso Pat =/= []) of
        true ->
            case al_truthy(xao_proper_list_p(Pat)) of
                true ->
                    case al_truthy(xao_non_nil_sym_p(al_car(Pat))) of
                        true ->
                            (string:lowercase(al_str(al_car(Pat))) =:= ":");
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when `x` is the keyword symbol `:opt` (case-insensitive).
% -spec xao_t18_opt_kw_p(any()) -> boolean().
xao_t18_opt_kw_p(X) ->
    case al_truthy(xao_non_nil_sym_p(X)) of
        true ->
            (string:lowercase(al_str(X)) =:= ":opt");
        false -> nil
    end.

%% True when `x` is a keyword symbol (`:foo`, length >= 2).
% -spec xao_t18_kw_sym_p(any()) -> boolean().
xao_t18_kw_sym_p(X) ->
    case al_truthy(xao_non_nil_sym_p(X)) of
        true ->
            begin
                S = al_str(X),
                ((al_len(S) > 1) andalso (al_at(S, 0) =:= 58))
            end;
        false -> nil
    end.

%% Extracts the bound variable symbol from a pun key `:host` -> `host`, or nil for `:_`/`:t`/`:nil`.
xao_t18_pun_sym(K) ->
    case (not al_truthy(xao_t18_kw_sym_p(K))) of
        true -> nil;
        false ->
            Ks = al_str(K),
            Bstr = al_sub(Ks, 1, al_len(Ks)),
            Blow = string:lowercase(Bstr),
            case ((Blow =:= "_") orelse (Blow =:= "t") orelse (Blow =:= "nil")) of
                true -> nil;
                false -> al_sym(Bstr)
            end
    end.

%% True when `x` is a valid non-nil, non-t, non-keyword variable symbol for binding forms.
% -spec xao_t18_valid_var_sym_p(any()) -> boolean().
xao_t18_valid_var_sym_p(X) ->
    case ((not al_truthy(xao_non_nil_sym_p(X))) orelse (X =:= true)) of
        true -> nil;
        false ->
            S = string:lowercase(al_str(X)),
            ((not (S =:= "nil")) andalso (not (S =:= "t")) andalso (not al_truthy(xao_t18_kw_sym_p(X))))
    end.

%% Collects bound variables from `(record fpat ... [&open])` args: puns, sub-pattern binders, and default binders
%% (never keys, `:opt`, `&open`, or default expressions).
xao_t18_collect_rec_pat_vars(Args, Acc) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> Acc;
        false ->
            El = al_car(Args),
            xao_t18_collect_rec_pat_vars(
                al_cdr(Args),
                case ((is_list(El) andalso El =/= []) andalso al_truthy(xao_proper_list_p(El))) of
                    true ->
                        N = xao_proper_list_len(El),
                        case (N =:= 1) of
                            true -> Bs = xao_t18_pun_sym(al_car(El)),
                            case (Bs =:= nil orelse Bs =:= []) of
                                true -> Acc;
                                false -> al_cons(Bs, Acc)
                            end;
                            false -> case ((N =:= 2) andalso (not al_truthy(xao_t18_opt_kw_p(al_car(al_cdr(El)))))) of
                                true -> xao_collect_match_subpat_vars(al_car(al_cdr(El)), Acc);
                                false -> case ((N =:= 3) andalso al_truthy(xao_t18_opt_kw_p(al_car(al_cdr(El))))) of
                                    true -> xao_collect_match_subpat_vars(al_nth(2, El), Acc);
                                    false -> case ((N =:= 4) andalso
                                        al_truthy(xao_t18_opt_kw_p(al_car(al_cdr(El)))) andalso
                                        al_truthy(xao_non_nil_sym_p(al_nth(2, El)))) of
                                        true -> Bx = al_nth(2, El),
                                        Blow = string:lowercase(al_str(Bx)),
                                        case ((Blow =:= "_") orelse (Blow =:= "t") orelse (Blow =:= "nil")) of
                                            true -> Acc;
                                            false -> al_cons(Bx, Acc)
                                        end;
                                        false -> Acc
                                    end
                                end
                            end
                        end;
                    false -> Acc
                end
            )
    end.

%% Collects every record default expression nested inside `pat`, skipping quoted data, types in `(: p T)`, and keys.
xao_t18_collect_pat_dflts(Pat, Acc) ->
    case (not ((is_list(Pat) andalso Pat =/= []) andalso
        al_truthy(xao_proper_list_p(Pat)) andalso
        al_truthy(xao_non_nil_sym_p(al_car(Pat))))) of
        true -> Acc;
        false -> case ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit')) of
            true -> Acc;
            false -> case al_truthy(xao_t18_ty_pat_p(Pat)) of
                true -> case (al_pairp(al_cdr(Pat)) andalso al_pairp(al_cdr(al_cdr(Pat)))) of
                    true -> xao_t18_collect_pat_dflts(al_car(al_cdr(Pat)), Acc);
                    false -> Acc
                end;
                false -> case al_truthy(xao_t18_rec_pat_p(Pat)) of
                    true -> xao_t18_collect_rec_dflts(al_cdr(Pat), Acc);
                    false -> xao_t18_collect_pats_dflts(al_cdr(Pat), Acc)
                end
            end
        end
    end.

%% Helper collecting default expressions from record field patterns.
% local
xao_t18_collect_rec_dflts(Args, Acc) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> Acc;
        false ->
            El = al_car(Args),
            xao_t18_collect_rec_dflts(
                al_cdr(Args),
                case ((is_list(El) andalso El =/= []) andalso al_truthy(xao_proper_list_p(El))) of
                    true ->
                        N = xao_proper_list_len(El),
                        case ((N =:= 2) andalso (not al_truthy(xao_t18_opt_kw_p(al_car(al_cdr(El)))))) of
                            true -> xao_t18_collect_pat_dflts(al_car(al_cdr(El)), Acc);
                            false -> case ((N =:= 3) andalso al_truthy(xao_t18_opt_kw_p(al_car(al_cdr(El))))) of
                                true -> xao_t18_collect_pat_dflts(al_nth(2, El), Acc);
                                false -> case ((N =:= 4) andalso al_truthy(xao_t18_opt_kw_p(al_car(al_cdr(El))))) of
                                    true -> al_cons(al_nth(3, El), Acc);
                                    false -> Acc
                                end
                            end
                        end;
                    false -> Acc
                end
            )
    end.

%% Helper collecting default expressions across a list of sub-patterns.
% local
xao_t18_collect_pats_dflts(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false -> xao_t18_collect_pats_dflts(al_cdr(Ps), xao_t18_collect_pat_dflts(al_car(Ps), Acc))
    end.

%% Verifies every binding in a multi-binding `if-some`/`when-some` list has a valid variable symbol.
% local
% -spec xao_t18_some_bnds_vars_ok_p(any()) -> boolean().
xao_t18_some_bnds_vars_ok_p(Bnds) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> true;
        false ->
            B = al_car(Bnds),
            V = xao_bind_var_sym(B),
            case al_truthy(xao_t18_valid_var_sym_p(V)) of
                true -> xao_t18_some_bnds_vars_ok_p(al_cdr(Bnds));
                false -> nil
            end
    end.

%% Parses `(if-some bnds then [else])` or `(when-some bnds body ...)` into
%% `#(is-single norm-bnds body-list has-else else-expr)`, or nil if malformed.
xao_t18_parse_some(Expr, Tctx) ->
    case (not ((is_list(Expr) andalso Expr =/= []) andalso
        al_truthy(xao_proper_list_p(Expr)) andalso
        al_truthy(xao_non_nil_sym_p(al_car(Expr))))) of
        true -> nil;
        false ->
            Hd = al_car(Expr),
            IsIf = (Hd =:= 'if-some'),
            IsWh = (Hd =:= 'when-some'),
            Args = al_cdr(Expr),
            N = xao_proper_list_len(Args),
            case (not (al_truthy(IsIf) orelse al_truthy(IsWh))) of
                true -> nil;
                false -> case (al_truthy(IsIf) andalso ((N < 2) orelse (N > 3))) of
                    true -> nil;
                    false -> case (al_truthy(IsWh) andalso (N < 2)) of
                        true -> nil;
                        false -> Bnds = al_car(Args),
                        case (not ((is_list(Bnds) andalso Bnds =/= []) andalso al_truthy(xao_proper_list_p(Bnds)))) of
                            true -> nil;
                            false ->
                                Nb = case is_atom(al_car(Bnds)) of
                                    true -> case ((xao_proper_list_len(Bnds) =:= 2) andalso al_truthy(xao_t18_valid_var_sym_p(al_car(Bnds)))) of
                                        true -> [true | [[al_car(Bnds), al_car(al_cdr(Bnds))]]];
                                        false -> nil
                                    end;
                                    false -> case al_pairp(al_car(Bnds)) of
                                        true -> case (al_truthy(xao_valid_let_binds_with_p(Bnds, nil, Tctx)) andalso
                                            al_truthy(xao_t18_some_bnds_vars_ok_p(Bnds))) of
                                            true -> al_cons(nil, Bnds);
                                            false -> nil
                                        end;
                                        false -> nil
                                    end
                                end,
                                case (Nb =:= nil orelse Nb =:= []) of
                                    true -> nil;
                                    false -> case al_truthy(IsIf) of
                                        true -> al_vec([
                                            al_car(Nb),
                                            al_cdr(Nb),
                                            [al_car(al_cdr(Args))],
                                            (N =:= 3),
                                            case (N =:= 3) of
                                                true -> al_nth(2, Args);
                                                false -> nil
                                            end
                                        ]);
                                        false -> al_vec([al_car(Nb), al_cdr(Nb), al_cdr(Args), nil, nil])
                                    end
                                end
                        end
                    end
                end
            end
    end.

%% Parses `(if-match pat e then [else])` or `(when-match pat e body ...)` into
%% `#(pat e body-list has-else else-expr)`, or nil if malformed.
xao_t18_parse_ifmatch(Expr) ->
    case (not ((is_list(Expr) andalso Expr =/= []) andalso
        al_truthy(xao_proper_list_p(Expr)) andalso
        al_truthy(xao_non_nil_sym_p(al_car(Expr))))) of
        true -> nil;
        false ->
            Hd = al_car(Expr),
            IsIf = (Hd =:= 'if-match'),
            IsWh = (Hd =:= 'when-match'),
            Args = al_cdr(Expr),
            N = xao_proper_list_len(Args),
            case (not (al_truthy(IsIf) orelse al_truthy(IsWh))) of
                true -> nil;
                false -> case (al_truthy(IsIf) andalso ((N < 3) orelse (N > 4))) of
                    true -> nil;
                    false -> case (al_truthy(IsWh) andalso (N < 3)) of
                        true -> nil;
                        false -> case al_truthy(IsIf) of
                            true -> al_vec([
                                al_car(Args),
                                al_car(al_cdr(Args)),
                                [al_nth(2, Args)],
                                (N =:= 4),
                                case (N =:= 4) of
                                    true -> al_nth(3, Args);
                                    false -> nil
                                end
                            ]);
                            false -> al_vec([al_car(Args), al_car(al_cdr(Args)), al_cdr(al_cdr(Args)), nil, nil])
                        end
                    end
                end
            end
    end.

%% Pushes record default expressions from `pat` onto `xao-improper-loop`'s worklist at depth 0.
xao_t18_improper_push_pat(Pat, Stk) ->
    xao_improper_push(xao_t18_collect_pat_dflts(Pat, nil), 0, Stk).

%% Validates `->>` steps inside record pattern default expressions of `pat`.
% -spec xao_t18_check_thread_pat(any(), any()) -> any().
xao_t18_check_thread_pat(Pat, Macros) ->
    xao_check_thread_list(xao_t18_collect_pat_dflts(Pat, nil), Macros).

%% Validates `->>` steps across `if-some`/`when-some` initializers and branch bodies.
% -spec xao_t18_check_thread_some(any(), any()) -> any().
xao_t18_check_thread_some(Args, Macros) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args)))) of
        true -> nil;
        false ->
            Bnds = al_car(Args),
            Err = case (not ((is_list(Bnds) andalso Bnds =/= []) andalso al_truthy(xao_proper_list_p(Bnds)))) of
                true -> nil;
                false -> case is_atom(al_car(Bnds)) of
                    true -> case al_pairp(al_cdr(Bnds)) of
                        true -> xao_check_thread_expr(al_car(al_cdr(Bnds)), Macros);
                        false -> nil
                    end;
                    false -> xao_check_thread_bnds(Bnds, Macros)
                end
            end,
            case (Err =:= nil orelse Err =:= []) of
                true -> xao_check_thread_list(al_cdr(Args), Macros);
                false -> Err
            end
    end.

%% Validates `->>` steps across `if-match`/`when-match` scrutinee, pattern defaults, and branch bodies.
% -spec xao_t18_check_thread_ifmatch(any(), any()) -> any().
xao_t18_check_thread_ifmatch(Args, Macros) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args)))) of
        true -> nil;
        false ->
            E0 = xao_t18_check_thread_pat(al_car(Args), Macros),
            case (not (E0 =:= nil orelse E0 =:= [])) of
                true -> E0;
                false ->
                    E1 = xao_check_thread_expr(al_car(al_cdr(Args)), Macros),
                    case (E1 =:= nil orelse E1 =:= []) of
                        true -> xao_check_thread_list(al_cdr(al_cdr(Args)), Macros);
                        false -> E1
                    end
            end
    end.

%% Pushes record defaults inside `pat` paired with enclosing `sh` onto the purity worklist.
xao_t18_push_pat_dflts_sh(Pat, Sh, Stk) ->
    xao_push_exprs_sh(xao_t18_collect_pat_dflts(Pat, nil), Sh, Stk).

%% Purity worklist expansion for `if-some`/`when-some` (sequential binders over then/body; enclosing `sh` for else).
xao_t18_push_some_sh(Expr, Sh, Rem, Tctx) ->
    Sp = xao_t18_parse_some(Expr, Tctx),
    case (Sp =:= nil orelse Sp =:= []) of
        true -> nil;
        false ->
            _Th1 = case al_truthy(al_at(Sp, 3)) of
                true -> al_cons(al_cons(al_at(Sp, 4), Sh), Rem);
                false -> Rem
            end,
            _Th2 = xao_push_letstar_sh(al_at(Sp, 1), Sh, al_at(Sp, 2), _Th1),
            al_cons(true, _Th2)
    end.

%% Purity worklist expansion for `if-match`/`when-match` (pat binders over then/body; enclosing `sh` for e, defaults, else).
xao_t18_push_ifmatch_sh(Expr, Sh, Rem) ->
    Sp = xao_t18_parse_ifmatch(Expr),
    case (Sp =:= nil orelse Sp =:= []) of
        true -> nil;
        false ->
            Pat = al_at(Sp, 0),
            Pvars = xao_collect_match_pat_vars(Pat, nil),
            Csh = xao_shadow_add_syms(Pvars, Sh),
            _Th1 = case al_truthy(al_at(Sp, 3)) of
                true -> al_cons(al_cons(al_at(Sp, 4), Sh), Rem);
                false -> Rem
            end,
            _Th2 = xao_push_exprs_sh(al_at(Sp, 2), Csh, _Th1),
            _Th3 = xao_t18_push_pat_dflts_sh(Pat, Sh, _Th2),
            _Th4 = al_cons(al_cons(al_at(Sp, 1), Sh), _Th3),
            al_cons(true, _Th4)
    end.

%% Walks a `(record ...)` pattern in `xao-pat-walk`: puns and default binders taint as `'num`; sub-patterns walk with
%% unknown field type (fail-closed); keys and default expressions are never binders.
xao_t18_pat_walk_rec(Args, Ctors, Aliases, Acc) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> Acc;
        false ->
            El = al_car(Args),
            xao_t18_pat_walk_rec(
                al_cdr(Args),
                Ctors,
                Aliases,
                case ((is_list(El) andalso El =/= []) andalso al_truthy(xao_proper_list_p(El))) of
                    true ->
                        N = xao_proper_list_len(El),
                        case (N =:= 1) of
                            true -> Bs = xao_t18_pun_sym(al_car(El)),
                            case (Bs =:= nil orelse Bs =:= []) of
                                true -> Acc;
                                false -> xao_pat_acc_put(Acc, Bs, num)
                            end;
                            false -> case ((N =:= 2) andalso (not al_truthy(xao_t18_opt_kw_p(al_car(al_cdr(El)))))) of
                                true -> xao_pat_walk(al_car(al_cdr(El)), nil, nil, nil, nil, Ctors, Aliases, Acc);
                                false -> case ((N =:= 3) andalso al_truthy(xao_t18_opt_kw_p(al_car(al_cdr(El))))) of
                                    true -> xao_pat_walk(al_nth(2, El), nil, nil, nil, nil, Ctors, Aliases, Acc);
                                    false -> case ((N =:= 4) andalso
                                        al_truthy(xao_t18_opt_kw_p(al_car(al_cdr(El)))) andalso
                                        al_truthy(xao_non_nil_sym_p(al_nth(2, El)))) of
                                        true -> Bx = al_nth(2, El),
                                        Blow = string:lowercase(al_str(Bx)),
                                        case ((Blow =:= "_") orelse (Blow =:= "t") orelse (Blow =:= "nil")) of
                                            true -> Acc;
                                            false -> xao_pat_acc_put(Acc, Bx, num)
                                        end;
                                        false -> Acc
                                    end
                                end
                            end
                        end;
                    false -> Acc
                end
            )
    end.

%% Walks a `(: p T)` pattern in `xao-pat-walk`: only `p` is walked (under type `T`); `T` is never a binder.
xao_t18_pat_walk_ty(Args, Ctors, Aliases, Acc) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_null(al_cdr(al_cdr(Args)))) of
        true -> xao_pat_walk(al_car(Args), al_car(al_cdr(Args)), Aliases, nil, nil, Ctors, Aliases, Acc);
        false -> Acc
    end.

%% Pushes record defaults inside `pat` paired with enclosing `iv0` onto the taint worklist.
xao_t18_taint_push_pat_dflts(Pat, Iv0, Stk) ->
    xao_taint_push_list(xao_t18_collect_pat_dflts(Pat, nil), Iv0, Stk).

%% Pushes `if-some`/`when-some` initializers, then/body, and optional else onto the taint worklist.
xao_t18_taint_push_some(E, Shadow, Iv, Tctx, Rem) ->
    Sp = xao_t18_parse_some(E, Tctx),
    case (Sp =:= nil orelse Sp =:= []) of
        true -> [al_cons(al_car(E), Iv) | al_cons(al_cons(al_cdr(E), Iv), Rem)];
        false ->
            Bnds = al_at(Sp, 1),
            Body = al_at(Sp, 2),
            AllEs = case al_truthy(al_at(Sp, 3)) of
                true -> al_cons(al_at(Sp, 4), Body);
                false -> Body
            end,
            Muts = xao_collect_setq_vars_list(AllEs, xao_binds_rhs_setq_syms(Bnds, nil)),
            Iv0 = xao_intvars_del_mut_syms(Muts, Iv),
            Stk0 = case al_truthy(al_at(Sp, 3)) of
                true -> al_cons(al_cons(al_at(Sp, 4), Iv0), Rem);
                false -> Rem
            end,
            xao_taint_push_letstar(Bnds, Body, Shadow, Iv0, Muts, Tctx, Stk0)
    end.

%% Pushes `if-match`/`when-match` scrutinee, defaults, then/body, and optional else onto the taint worklist.
xao_t18_taint_push_ifmatch(E, Shadow, Iv, Tctx, Rem) ->
    Sp = xao_t18_parse_ifmatch(E),
    case (Sp =:= nil orelse Sp =:= []) of
        true -> [al_cons(al_car(E), Iv) | al_cons(al_cons(al_cdr(E), Iv), Rem)];
        false ->
            Pat = al_at(Sp, 0),
            Scrut = al_at(Sp, 1),
            ScrutK = xao_scrutinee_pvar_kind_ctx(
                Scrut,
                xao_expr_may_be_non_int_ctx_p(Scrut, Shadow, Iv, Tctx),
                Shadow,
                Iv,
                Tctx
            ),
            Iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(Scrut, nil), Iv),
            Civ = xao_match_clause_iv(Pat, Scrut, ScrutK, Shadow, Iv0, Tctx),
            _Th1 = case al_truthy(al_at(Sp, 3)) of
                true -> al_cons(al_cons(al_at(Sp, 4), Iv0), Rem);
                false -> Rem
            end,
            _Th2 = xao_taint_push_list(al_at(Sp, 2), Civ, _Th1),
            _Th3 = xao_t18_taint_push_pat_dflts(Pat, Iv0, _Th2),
            al_cons(al_cons(Scrut, Iv), _Th3)
    end.

%% Non-int branch push for `if-some`/`when-some` (`when-some` and 2-arg `if-some` may return nil, hence non-int).
xao_t18_ni_push_some(E, Sh, Iv, Tctx, Rem) ->
    Sp = xao_t18_parse_some(E, Tctx),
    case ((Sp =:= nil orelse Sp =:= []) orelse (not al_truthy(al_at(Sp, 3)))) of
        true -> [nil];
        false ->
            Bnds = al_at(Sp, 1),
            ThenE = al_car(al_at(Sp, 2)),
            ElseE = al_at(Sp, 4),
            Muts = xao_collect_setq_vars_list([ThenE, ElseE], xao_binds_rhs_setq_syms(Bnds, nil)),
            Iv0 = xao_intvars_del_mut_syms(Muts, Iv),
            {values, Bsh, Biv} = xao_letstar_final_envs_ctx(Bnds, Sh, Iv0, Muts, Tctx),
            [true | [al_vec([ThenE, Bsh, Biv]) | al_cons(al_vec([ElseE, Sh, Iv0]), Rem)]]
    end.

%% Non-int branch push for `if-match`/`when-match` (`when-match` and 3-arg `if-match` may return nil, hence non-int).
xao_t18_ni_push_ifmatch(E, Sh, Iv, Tctx, Rem) ->
    Sp = xao_t18_parse_ifmatch(E),
    case ((Sp =:= nil orelse Sp =:= []) orelse (not al_truthy(al_at(Sp, 3)))) of
        true -> [nil];
        false ->
            Pat = al_at(Sp, 0),
            Scrut = al_at(Sp, 1),
            ThenE = al_car(al_at(Sp, 2)),
            ElseE = al_at(Sp, 4),
            ScrutK = xao_scrutinee_pvar_kind_ctx(Scrut, xao_expr_may_be_non_int_ctx_p(Scrut, Sh, Iv, Tctx), Sh, Iv, Tctx),
            Iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(Scrut, nil), Iv),
            Pvars = xao_collect_match_pat_vars(Pat, nil),
            Csh = xao_shadow_add_syms(Pvars, Sh),
            Civ = xao_match_clause_iv(Pat, Scrut, ScrutK, Sh, Iv0, Tctx),
            [true | [al_vec([ThenE, Csh, Civ]) | al_cons(al_vec([ElseE, Sh, Iv0]), Rem)]]
    end.

%% Depth-bounded pattern default optimizer (capped at depth 256 so hostile deep patterns stay untouched without stack overflow).
% -spec xao_t18_opt_pat_d(any(), any(), integer(), integer(), any(), any(), any(), boolean(), any(), integer()) -> any().
xao_t18_opt_pat_d(Pat, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Depth) ->
    case (Depth >= 256) of
        true -> {values, Pat, true, nil, nil};
        false -> case (not ((is_list(Pat) andalso Pat =/= []) andalso
            al_truthy(xao_proper_list_p(Pat)) andalso
            al_truthy(xao_non_nil_sym_p(al_car(Pat))))) of
            true -> {values, Pat, true, nil, nil};
            false -> case ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit')) of
                true -> {values, Pat, true, nil, nil};
                false -> case al_truthy(xao_t18_ty_pat_p(Pat)) of
                    true -> case (al_pairp(al_cdr(Pat)) andalso al_pairp(al_cdr(al_cdr(Pat)))) of
                        true ->
                            {values, Op, Ok, Chg, Certs} = xao_t18_opt_pat_d(
                                al_car(al_cdr(Pat)),
                                Laws,
                                MaxIters,
                                NodeCap,
                                ImpureFns,
                                Shadow,
                                IntVars,
                                HasSetq,
                                Epset,
                                al_wrap((Depth + 1))
                            ),
                            {values, case al_truthy(Chg) of
    true -> [al_car(Pat) | al_cons(Op, al_cdr(al_cdr(Pat)))];
    false -> Pat
end, Ok, Chg, Certs};
                        false -> {values, Pat, true, nil, nil}
                    end;
                    false -> case al_truthy(xao_t18_rec_pat_p(Pat)) of
                        true -> {values, Oflds, Ok_1, Chg_1, Certs_1} = xao_t18_opt_rec_fields(
                            al_cdr(Pat),
                            Laws,
                            MaxIters,
                            NodeCap,
                            ImpureFns,
                            Shadow,
                            IntVars,
                            HasSetq,
                            Epset,
                            al_wrap((Depth + 1)),
                            nil,
                            nil,
                            true,
                            nil
                        ),
                        {values, case al_truthy(Chg_1) of
    true -> al_cons(al_car(Pat), Oflds);
    false -> Pat
end, Ok_1, Chg_1, Certs_1};
                        false -> {values, Osubs, Ok_2, Chg_2, Certs_2} = xao_t18_opt_pat_list(
                            al_cdr(Pat),
                            Laws,
                            MaxIters,
                            NodeCap,
                            ImpureFns,
                            Shadow,
                            IntVars,
                            HasSetq,
                            Epset,
                            al_wrap((Depth + 1)),
                            nil,
                            nil,
                            true,
                            nil
                        ),
                        {values, case al_truthy(Chg_2) of
    true -> al_cons(al_car(Pat), Osubs);
    false -> Pat
end, Ok_2, Chg_2, Certs_2}
                    end
                end
            end
        end
    end.

%% Optimizes ONLY default expressions `dflt` inside `(:k :opt x dflt)` anywhere in `pat`, using the enclosing
%% `shadow` and `int-vars`; never rewrites inside `T` of `(: p T)`, record keys, or binders.
% -spec xao_t18_opt_pat(any(), any(), integer(), integer(), any(), any(), any(), boolean(), any()) -> any().
xao_t18_opt_pat(Pat, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset) ->
    xao_t18_opt_pat_d(Pat, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, 0).

%% Helper optimizing default expressions and nested sub-patterns across `(record ...)` field patterns.
% local
% -spec xao_t18_opt_rec_fields(any(), any(), integer(), integer(), any(), any(), any(), boolean(), any(), integer(), any(), any(), boolean(), boolean()) -> any().
xao_t18_opt_rec_fields(Xs, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Depth, Acc, Certs, AllOk, AnyChg) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> {values, lists:reverse(Acc), AllOk, AnyChg, Certs};
        false ->
            El = al_car(Xs),
            {values, Nel, Ok, Chg, Lcerts} = case ((is_list(El) andalso El =/= []) andalso al_truthy(xao_proper_list_p(El))) of
                true ->
                    N = xao_proper_list_len(El),
                    case ((N =:= 2) andalso (not al_truthy(xao_t18_opt_kw_p(al_car(al_cdr(El)))))) of
                        true -> {values, Op, Ok1, Chg1, Cs1} = xao_t18_opt_pat_d(
                            al_car(al_cdr(El)),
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
                        {values, case al_truthy(Chg1) of
    true -> [al_car(El), Op];
    false -> El
end, Ok1, Chg1, Cs1};
                        false -> case ((N =:= 3) andalso al_truthy(xao_t18_opt_kw_p(al_car(al_cdr(El))))) of
                            true -> {values, Op_1, Ok1_1, Chg1_1, Cs1_1} = xao_t18_opt_pat_d(
                                al_nth(2, El),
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
                            {values, case al_truthy(Chg1_1) of
    true -> [al_car(El), al_car(al_cdr(El)), Op_1];
    false -> El
end, Ok1_1, Chg1_1, Cs1_1};
                            false -> case ((N =:= 4) andalso al_truthy(xao_t18_opt_kw_p(al_car(al_cdr(El))))) of
                                true -> {values, Od, _Ds, Ok1_2, Chg1_2, Pc1} = xao_optimize_expr_rec_d(
                                    al_nth(3, El),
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
                                {values, case al_truthy(Chg1_2) of
    true -> [al_car(El), al_car(al_cdr(El)), al_nth(2, El), Od];
    false -> El
end, Ok1_2, Chg1_2, case al_truthy(Chg1_2) of
    true -> [Pc1];
    false -> nil
end};
                                false -> {values, El, true, nil, nil}
                            end
                        end
                    end;
                false -> {values, El, true, nil, nil}
            end,
            xao_t18_opt_rec_fields(
                al_cdr(Xs),
                Laws,
                MaxIters,
                NodeCap,
                ImpureFns,
                Shadow,
                IntVars,
                HasSetq,
                Epset,
                Depth,
                al_cons(Nel, Acc),
                xao_append_fast(Lcerts, Certs),
                case al_truthy(AllOk) of true -> Ok; false -> nil end,
                case AnyChg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg end
            )
    end.

%% Helper mapping `xao-t18-opt-pat-d` across sub-patterns of a compound pattern.
% local
% -spec xao_t18_opt_pat_list(any(), any(), integer(), integer(), any(), any(), any(), boolean(), any(), integer(), any(), any(), boolean(), boolean()) -> any().
xao_t18_opt_pat_list(Xs, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Depth, Acc, Certs, AllOk, AnyChg) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> {values, lists:reverse(Acc), AllOk, AnyChg, Certs};
        false ->
            {values, Op, Ok, Chg, Lcerts} = xao_t18_opt_pat_d(
                al_car(Xs),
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
            xao_t18_opt_pat_list(
                al_cdr(Xs),
                Laws,
                MaxIters,
                NodeCap,
                ImpureFns,
                Shadow,
                IntVars,
                HasSetq,
                Epset,
                Depth,
                al_cons(Op, Acc),
                xao_append_fast(Lcerts, Certs),
                case al_truthy(AllOk) of true -> Ok; false -> nil end,
                case AnyChg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Chg end
            )
    end.

%% Optimizes `(if-some bnds then [else])` or `(when-some bnds body ...)` with sequential binder scoping.
% -spec xao_t18_opt_some(any(), any(), any(), integer(), integer(), any(), any(), any(), boolean(), any(), integer()) -> any().
xao_t18_opt_some(Hd, Expr, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Depth) ->
    Sp = xao_t18_parse_some(Expr, Epset),
    case (Sp =:= nil orelse Sp =:= []) of
        true -> {values, Expr, nil, true, nil, nil};
        false ->
            IsSingle = al_at(Sp, 0),
            Bnds = al_at(Sp, 1),
            Body = al_at(Sp, 2),
            HasElse = al_at(Sp, 3),
            ElseE = al_at(Sp, 4),
            AllEs = case al_truthy(HasElse) of
                true -> al_cons(ElseE, Body);
                false -> Body
            end,
            Muts = case al_truthy(HasSetq) of
                true -> xao_collect_setq_vars_list(AllEs, xao_binds_rhs_setq_syms(Bnds, nil));
                false -> nil
            end,
            Iv0 = case (Muts =:= nil orelse Muts =:= []) of
                true -> IntVars;
                false -> xao_intvars_del_mut_syms(Muts, IntVars)
            end,
            {values, Obnds, Bsh, Biv, Binfo} = xao_opt_letstar_bindings(
                Bnds,
                Laws,
                MaxIters,
                NodeCap,
                ImpureFns,
                Shadow,
                Iv0,
                HasSetq,
                Epset,
                Muts,
                Depth,
                nil,
                nil,
                true,
                nil
            ),
            Ok1 = al_at(Binfo, 0),
            Chg1 = al_at(Binfo, 1),
            Bcerts = al_at(Binfo, 2),
            {values, Obody, Ok2, Chg2, BodyCerts} = xao_opt_expr_list_d(
                Body,
                Laws,
                MaxIters,
                NodeCap,
                ImpureFns,
                Bsh,
                Biv,
                HasSetq,
                Epset,
                Depth,
                nil,
                nil,
                true,
                nil
            ),
            {values, Oelse, Ok3, Chg3, Ecert} = case al_truthy(HasElse) of
                true ->
                    {values, Oe, _Es, Okc, Chgc, Epc} = xao_optimize_expr_rec_d(
                        ElseE,
                        Laws,
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        Shadow,
                        Iv0,
                        HasSetq,
                        Epset,
                        Depth
                    ),
                    {values, Oe, Okc, Chgc, [Epc]};
                false -> {values, nil, true, nil, nil}
            end,
            Anyc = case Chg1 of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case Chg2 of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Chg3 end
            end,
            Rbnds = case al_truthy(IsSingle) of
                true -> al_car(Obnds);
                false -> Obnds
            end,
            Tail = case al_truthy(HasElse) of
                true -> [al_car(Obody), Oelse];
                false -> Obody
            end,
            Out = case al_truthy(Anyc) of
                true -> [Hd | al_cons(Rbnds, Tail)];
                false -> Expr
            end,
            Certs = xao_append_fast(xao_bcerts_pcerts(Bcerts, nil), xao_append_fast(BodyCerts, Ecert)),
            {values, Out, nil, case al_truthy(Ok1) of
    true ->
        case al_truthy(Ok2) of true -> Ok3; false -> nil end;
    false -> nil
end, Anyc, case al_truthy(Anyc) of
    true -> al_vec([opaque, Certs]);
    false -> nil
end}
    end.

%% Optimizes `(if-match pat e then [else])` or `(when-match pat e body ...)` with pattern scoping over then/body only.
% -spec xao_t18_opt_ifmatch(any(), any(), any(), integer(), integer(), any(), any(), any(), boolean(), any(), integer()) -> any().
xao_t18_opt_ifmatch(Hd, Expr, Laws, MaxIters, NodeCap, ImpureFns, Shadow, IntVars, HasSetq, Epset, Depth) ->
    Sp = xao_t18_parse_ifmatch(Expr),
    case (Sp =:= nil orelse Sp =:= []) of
        true -> {values, Expr, nil, true, nil, nil};
        false ->
            Pat = al_at(Sp, 0),
            Scrut = al_at(Sp, 1),
            Body = al_at(Sp, 2),
            HasElse = al_at(Sp, 3),
            ElseE = al_at(Sp, 4),
            {values, Oscrut, _Ss, Ok0, Chg0, Spc} = xao_optimize_expr_rec_d(
                Scrut,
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
            ScrutK = xao_scrutinee_pvar_kind_ctx(
                Scrut,
                xao_expr_may_be_non_int_ctx_p(Scrut, Shadow, IntVars, Epset),
                Shadow,
                IntVars,
                Epset
            ),
            Iv0 = xao_drop_setq_iv(Scrut, HasSetq, IntVars),
            {values, Opat, Ok1, Chg1, Pcerts} = xao_t18_opt_pat_d(Pat, Laws, MaxIters, NodeCap, ImpureFns, Shadow, Iv0, HasSetq, Epset, Depth),
            Iv1 = xao_drop_setq_iv_list(xao_t18_collect_pat_dflts(Pat, nil), HasSetq, Iv0),
            Pvars = xao_collect_match_pat_vars(Pat, nil),
            Csh = xao_shadow_add_syms(Pvars, Shadow),
            Civ = xao_match_clause_iv(Pat, Scrut, ScrutK, Shadow, Iv1, Epset),
            {values, Obody, Ok2, Chg2, Bcerts} = xao_opt_expr_list_d(
                Body,
                Laws,
                MaxIters,
                NodeCap,
                ImpureFns,
                Csh,
                Civ,
                HasSetq,
                Epset,
                Depth,
                nil,
                nil,
                true,
                nil
            ),
            {values, Oelse, Ok3, Chg3, Ecert} = case al_truthy(HasElse) of
                true ->
                    {values, Oe, _Es, Okc, Chgc, Epc} = xao_optimize_expr_rec_d(
                        ElseE,
                        Laws,
                        MaxIters,
                        NodeCap,
                        ImpureFns,
                        Shadow,
                        Iv0,
                        HasSetq,
                        Epset,
                        Depth
                    ),
                    {values, Oe, Okc, Chgc, [Epc]};
                false -> {values, nil, true, nil, nil}
            end,
            Anyc = case Chg0 of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case Chg1 of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case Chg2 of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> Chg3 end
                    end
            end,
            Tail = case al_truthy(HasElse) of
                true -> [al_car(Obody), Oelse];
                false -> Obody
            end,
            Out = case al_truthy(Anyc) of
                true -> [Hd | [Opat | al_cons(Oscrut, Tail)]];
                false -> Expr
            end,
            Certs = al_cons(Spc, xao_append_fast(Pcerts, xao_append_fast(Bcerts, Ecert))),
            {values, Out, nil, case al_truthy(Ok0) of
    true ->
        case al_truthy(Ok1) of
            true ->
                case al_truthy(Ok2) of true -> Ok3; false -> nil end;
            false -> nil
        end;
    false -> nil
end, Anyc, case al_truthy(Anyc) of
    true -> al_vec([opaque, Certs]);
    false -> nil
end}
    end.

%% Verifies that two patterns `p1` and `p2` differ ONLY in one record default expression, justified in enclosing `shadow`/`int-vars`.
% -spec xao_t18_vstep_pat(any(), any(), any(), any(), any(), any(), any(), any(), any()) -> boolean().
xao_t18_vstep_pat(P1, P2, RuleName, Dir, LawMap, ImpureFns, Shadow, IntVars, Tctx) ->
    case (P1 =:= P2) of
        true -> nil;
        false -> case (not ((is_list(P1) andalso P1 =/= []) andalso
            (is_list(P2) andalso P2 =/= []) andalso
            al_truthy(xao_proper_list_p(P1)) andalso
            al_truthy(xao_proper_list_p(P2)) andalso
            al_truthy(xao_non_nil_sym_p(al_car(P1))) andalso
            (al_car(P1) =:= al_car(P2)) andalso
            al_truthy(xao_list_len_eq(P1, xao_proper_list_len(P2))))) of
            true -> nil;
            false -> case ((al_car(P1) =:= quote) orelse (al_car(P1) =:= '__xa_vec_lit')) of
                true -> nil;
                false -> case al_truthy(xao_t18_ty_pat_p(P1)) of
                    true -> case al_truthy(xao_list_len_eq(P1, 3)) of
                        true ->
                            case (al_nth(2, P1) =:= al_nth(2, P2)) of
                                true ->
                                    xao_t18_vstep_pat(
                                        al_car(al_cdr(P1)),
                                        al_car(al_cdr(P2)),
                                        RuleName,
                                        Dir,
                                        LawMap,
                                        ImpureFns,
                                        Shadow,
                                        IntVars,
                                        Tctx
                                    );
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case al_truthy(xao_t18_rec_pat_p(P1)) of
                        true -> D = xao_find_single_diff_loop(al_cdr(P1), al_cdr(P2), nil),
                        case (not (D =:= nil orelse D =:= [])) of
                            true ->
                                xao_t18_vstep_rec_field(
                                    al_car(al_cdr(D)),
                                    al_cdr(al_cdr(D)),
                                    RuleName,
                                    Dir,
                                    LawMap,
                                    ImpureFns,
                                    Shadow,
                                    IntVars,
                                    Tctx
                                );
                            false -> nil
                        end;
                        false -> D_1 = xao_find_single_diff_loop(al_cdr(P1), al_cdr(P2), nil),
                        case (not (D_1 =:= nil orelse D_1 =:= [])) of
                            true ->
                                xao_t18_vstep_pat(
                                    al_car(al_cdr(D_1)),
                                    al_cdr(al_cdr(D_1)),
                                    RuleName,
                                    Dir,
                                    LawMap,
                                    ImpureFns,
                                    Shadow,
                                    IntVars,
                                    Tctx
                                );
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Verifies a single-field difference in a `(record ...)` pattern: only sub-patterns or the default expression may differ
%% (keys, `:opt`, and binders must match verbatim).
% local
% -spec xao_t18_vstep_rec_field(any(), any(), any(), any(), any(), any(), any(), any(), any()) -> boolean().
xao_t18_vstep_rec_field(F1, F2, RuleName, Dir, LawMap, ImpureFns, Shadow, IntVars, Tctx) ->
    case (not ((is_list(F1) andalso F1 =/= []) andalso
        (is_list(F2) andalso F2 =/= []) andalso
        al_truthy(xao_proper_list_p(F1)) andalso
        al_truthy(xao_proper_list_p(F2)) andalso
        al_truthy(xao_list_len_eq(F1, xao_proper_list_len(F2))) andalso
        (al_car(F1) =:= al_car(F2)))) of
        true -> nil;
        false ->
            N = xao_proper_list_len(F1),
            case ((N =:= 2) andalso (not al_truthy(xao_t18_opt_kw_p(al_car(al_cdr(F1)))))) of
                true -> xao_t18_vstep_pat(
                    al_car(al_cdr(F1)),
                    al_car(al_cdr(F2)),
                    RuleName,
                    Dir,
                    LawMap,
                    ImpureFns,
                    Shadow,
                    IntVars,
                    Tctx
                );
                false -> case ((N =:= 3) andalso
                    al_truthy(xao_t18_opt_kw_p(al_car(al_cdr(F1)))) andalso
                    (al_car(al_cdr(F1)) =:= al_car(al_cdr(F2)))) of
                    true -> xao_t18_vstep_pat(
                        al_nth(2, F1),
                        al_nth(2, F2),
                        RuleName,
                        Dir,
                        LawMap,
                        ImpureFns,
                        Shadow,
                        IntVars,
                        Tctx
                    );
                    false -> case ((N =:= 4) andalso
                        al_truthy(xao_t18_opt_kw_p(al_car(al_cdr(F1)))) andalso
                        (al_car(al_cdr(F1)) =:= al_car(al_cdr(F2))) andalso
                        (al_nth(2, F1) =:= al_nth(2, F2))) of
                        true -> xao_verify_one_step_ctx_eff(
                            al_nth(3, F1),
                            al_nth(3, F2),
                            RuleName,
                            Dir,
                            LawMap,
                            ImpureFns,
                            Shadow,
                            IntVars,
                            Tctx
                        );
                        false -> nil
                    end
                end
            end
    end.

%% Congruence step verifier for `if-some` and `when-some` (bindings sequentially, then/body under final envs, else under enclosing envs).
% -spec xao_t18_vstep_some(any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> boolean().
xao_t18_vstep_some(Hd, From, To, RuleName, Dir, LawMap, ImpureFns, Shadow, IntVars, Tctx) ->
    Sp1 = xao_t18_parse_some(From, Tctx),
    Sp2 = xao_t18_parse_some(To, Tctx),
    case ((Sp1 =:= nil orelse Sp1 =:= []) orelse
        (Sp2 =:= nil orelse Sp2 =:= []) orelse
        (not (al_at(Sp1, 0) =:= al_at(Sp2, 0))) orelse
        (not (al_at(Sp1, 3) =:= al_at(Sp2, 3)))) of
        true -> nil;
        false ->
            B1 = al_at(Sp1, 1),
            B2 = al_at(Sp2, 1),
            Bd1 = al_at(Sp1, 2),
            Bd2 = al_at(Sp2, 2),
            HasElse = al_at(Sp1, 3),
            El1 = al_at(Sp1, 4),
            El2 = al_at(Sp2, 4),
            AllEs = case al_truthy(HasElse) of
                true -> al_cons(El1, Bd1);
                false -> Bd1
            end,
            Muts = xao_collect_setq_vars_list(AllEs, xao_binds_rhs_setq_syms(B1, nil)),
            Iv0 = xao_intvars_del_mut_syms(Muts, IntVars),
            case ((B1 =:= B2) andalso (Bd1 =:= Bd2) andalso al_truthy(HasElse)) of
                true -> xao_verify_one_step_ctx_eff(El1, El2, RuleName, Dir, LawMap, ImpureFns, Shadow, Iv0, Tctx);
                false -> case ((B1 =:= B2) andalso (El1 =:= El2)) of
                    true -> {values, Bsh, Biv} = xao_letstar_final_envs_ctx(B1, Shadow, Iv0, Muts, Tctx),
                    D = xao_find_single_diff_prefix(Bd1, Bd2, Biv, nil),
                    case (not (D =:= nil orelse D =:= [])) of
                        true ->
                            begin
                                Rec = al_cdr(D),
                                xao_verify_one_step_ctx_eff(
                                    al_at(Rec, 0),
                                    al_at(Rec, 1),
                                    RuleName,
                                    Dir,
                                    LawMap,
                                    ImpureFns,
                                    Bsh,
                                    al_at(Rec, 2),
                                    Tctx
                                )
                            end;
                        false -> nil
                    end;
                    false -> case ((Bd1 =:= Bd2) andalso (El1 =:= El2)) of
                        true -> D_1 = xao_find_letstar_bind_diff_ctx(B1, B2, Shadow, Iv0, Muts, nil, Tctx),
                        case (not (D_1 =:= nil orelse D_1 =:= [])) of
                            true ->
                                begin
                                    Rec_1 = al_cdr(D_1),
                                    xao_verify_one_step_ctx_eff(
                                        al_at(Rec_1, 0),
                                        al_at(Rec_1, 1),
                                        RuleName,
                                        Dir,
                                        LawMap,
                                        ImpureFns,
                                        al_at(Rec_1, 2),
                                        al_at(Rec_1, 3),
                                        Tctx
                                    )
                                end;
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% Congruence step verifier for `if-match` and `when-match`.
% -spec xao_t18_vstep_ifmatch(any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> boolean().
xao_t18_vstep_ifmatch(Hd, From, To, RuleName, Dir, LawMap, ImpureFns, Shadow, IntVars, Tctx) ->
    Sp1 = xao_t18_parse_ifmatch(From),
    Sp2 = xao_t18_parse_ifmatch(To),
    case ((Sp1 =:= nil orelse Sp1 =:= []) orelse
        (Sp2 =:= nil orelse Sp2 =:= []) orelse
        (not (al_at(Sp1, 3) =:= al_at(Sp2, 3)))) of
        true -> nil;
        false ->
            P1 = al_at(Sp1, 0),
            P2 = al_at(Sp2, 0),
            S1 = al_at(Sp1, 1),
            S2 = al_at(Sp2, 1),
            Bd1 = al_at(Sp1, 2),
            Bd2 = al_at(Sp2, 2),
            HasElse = al_at(Sp1, 3),
            El1 = al_at(Sp1, 4),
            El2 = al_at(Sp2, 4),
            Iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(S1, nil), IntVars),
            case ((P1 =:= P2) andalso (Bd1 =:= Bd2) andalso (El1 =:= El2)) of
                true -> xao_verify_one_step_ctx_eff(S1, S2, RuleName, Dir, LawMap, ImpureFns, Shadow, IntVars, Tctx);
                false -> case ((S1 =:= S2) andalso (Bd1 =:= Bd2) andalso (El1 =:= El2)) of
                    true -> xao_t18_vstep_pat(P1, P2, RuleName, Dir, LawMap, ImpureFns, Shadow, Iv0, Tctx);
                    false -> case ((P1 =:= P2) andalso (S1 =:= S2) andalso (Bd1 =:= Bd2) andalso al_truthy(HasElse)) of
                        true -> xao_verify_one_step_ctx_eff(El1, El2, RuleName, Dir, LawMap, ImpureFns, Shadow, Iv0, Tctx);
                        false -> case ((P1 =:= P2) andalso (S1 =:= S2) andalso (El1 =:= El2)) of
                            true -> Pvars = xao_collect_match_pat_vars(P1, nil),
                            Csh = xao_shadow_add_syms(Pvars, Shadow),
                            Iv1 = xao_intvars_del_mut_syms(xao_collect_setq_vars_list(xao_t18_collect_pat_dflts(P1, nil), nil), Iv0),
                            ScrutK = xao_scrutinee_pvar_kind_ctx(
                                S1,
                                xao_expr_may_be_non_int_ctx_p(S1, Shadow, IntVars, Tctx),
                                Shadow,
                                IntVars,
                                Tctx
                            ),
                            Civ = xao_match_clause_iv(P1, S1, ScrutK, Shadow, Iv1, Tctx),
                            D = xao_find_single_diff_prefix(Bd1, Bd2, Civ, nil),
                            case (not (D =:= nil orelse D =:= [])) of
                                true ->
                                    begin
                                        Rec = al_cdr(D),
                                        xao_verify_one_step_ctx_eff(
                                            al_at(Rec, 0),
                                            al_at(Rec, 1),
                                            RuleName,
                                            Dir,
                                            LawMap,
                                            ImpureFns,
                                            Csh,
                                            al_at(Rec, 2),
                                            Tctx
                                        )
                                    end;
                                false -> nil
                            end;
                            false -> nil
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

