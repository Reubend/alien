% [Alien pure view (erlang) | 89 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xar_sw_render_stmts/6, xar_sw_bind_params/4, xar_render_swift_program_full/4]).

%% Emit a rendered Swift expression as a `return` statement in return mode or a bare statement in void mode (eliding bare `nil`).
% local
% -spec xar_sw_emit_ret_str(string(), string(), integer()) -> string().
xar_sw_emit_ret_str(S, Mode, Lvl) ->
    Pad = xar_sw_indent(Lvl),
    S2 = xar_indent_cont(S, Pad),
    case ((Mode =:= "void") andalso (S =:= "nil")) of
        true -> "";
        false -> case (Mode =:= "void") of
            true -> (Pad ++ S2 ++ "\n");
            false -> (Pad ++ "return " ++ S2 ++ "\n")
        end
    end.

%% Ensure a Swift `case:` / `default:` arm body contains at least one executable statement (emitting `break` if empty).
% local
% -spec xar_sw_nonempty_case_body(string(), integer()) -> string().
xar_sw_nonempty_case_body(Bstr, Lvl) ->
    case (al_len(Bstr) =:= 0) of
        true -> (xar_sw_indent(Lvl) ++ "break\n");
        false -> Bstr
    end.

%% Emit a fallback statement for empty return-mode blocks (`return nil` or `fatalError`), or empty in void mode.
% local
% -spec xar_sw_emit_pass(string(), integer()) -> string().
xar_sw_emit_pass(Mode, Lvl) ->
    case (Mode =:= "void") of
        true -> "";
        false -> case (Mode =:= "ret-typed") of
            true -> (xar_sw_indent(Lvl) ++ "fatalError(\"non-exhaustive\")\n");
            false -> (xar_sw_indent(Lvl) ++ "return nil\n")
        end
    end.

%% Format a single Swift local `let` or mutable `var` binding line, using `_ =` for wildcards and optional `: Type`.
% local
% -spec xar_sw_emit_let_line(string(), string(), any(), boolean(), boolean(), string()) -> string().
xar_sw_emit_let_line(Nm, Rstr, TyS, IsMut, IsU, Pad) ->
    R2 = xar_indent_cont(Rstr, Pad),
    Kw = case al_truthy(IsMut) of
        true -> "var ";
        false -> "let "
    end,
    Ucmt = case al_truthy(IsU) of
        true -> " // !unique";
        false -> ""
    end,
    case (Nm =:= "_") of
        true -> (Pad ++ "_ = " ++ R2 ++ Ucmt ++ "\n");
        false -> case (not (TyS =:= nil orelse TyS =:= [])) of
            true -> (Pad ++ Kw ++ Nm ++ ": " ++ TyS ++ " = " ++ R2 ++ Ucmt ++ "\n");
            false -> (Pad ++ Kw ++ Nm ++ " = " ++ R2 ++ Ucmt ++ "\n")
        end
    end.

%% Evaluate parallel `let`/`par-let` RHS expressions in the outer scope before allocating fresh Swift names.
% local
xar_sw_let_prep_loop(Bnds, Body, OuterEnv, Env, Stbl, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, lists:reverse(Acc), Env, Stbl};
        false ->
            B = al_car(Bnds),
            Lhs = case (is_list(B) andalso B =/= []) of
                true -> al_car(B);
                false -> B
            end,
            Rhs = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_car(al_cdr(B));
                false -> nil
            end,
            Rstr = xar_sw_render_expr(Rhs, OuterEnv, Stbl),
            {values, Sym, HasTy, Ty} = xar_split_let_lhs(Lhs),
            {values, Nm, Env2} = xar_sw_env_alloc_wild(Sym, Env),
            TyS = case al_truthy(HasTy) of
                true -> xar_sw_render_type(Ty, xar_env_kw(Env), OuterEnv, Stbl);
                false -> nil
            end,
            IsMut = xar_sk_sym_mut_p(Sym, Body, "__sw_muts", Stbl),
            IsU = case al_truthy(HasTy) of true -> xar_ty_is_unique_p(Ty); false -> nil end,
            Stbl2 = xar_t15_sk_bind_var_ty(Stbl, Sym, HasTy, Ty, Rhs),
            xar_sw_let_prep_loop(
                al_cdr(Bnds),
                Body,
                OuterEnv,
                Env2,
                Stbl2,
                al_cons(al_vec([Nm, Rstr, TyS, IsMut, IsU]), Acc)
            )
    end.

%% Emit prepared Swift `let`/`var` declarations at the requested indentation level.
% local
% -spec xar_sw_emit_let_bnds(any(), integer(), any()) -> string().
xar_sw_emit_let_bnds(Pbnds, Lvl, Acc) ->
    case (Pbnds =:= nil orelse Pbnds =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            B = al_car(Pbnds),
            Line = xar_sw_emit_let_line(
                al_at(B, 0),
                al_at(B, 1),
                al_at(B, 2),
                al_at(B, 3),
                al_at(B, 4),
                xar_sw_indent(Lvl)
            ),
            xar_sw_emit_let_bnds(al_cdr(Pbnds), Lvl, al_cons(Line, Acc))
    end.

%% Emit sequential `let*` bindings in Swift, extending scope after each binding.
% local
% -spec xar_sw_letstar_emit_loop(any(), any(), integer(), any(), any(), any()) -> any().
xar_sw_letstar_emit_loop(Bnds, Body, Lvl, Env, Stbl, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, Env, Stbl, bytes_concat(lists:reverse(Acc))};
        false ->
            B = al_car(Bnds),
            Lhs = case (is_list(B) andalso B =/= []) of
                true -> al_car(B);
                false -> B
            end,
            Rhs = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_car(al_cdr(B));
                false -> nil
            end,
            Rstr = xar_sw_render_expr(Rhs, Env, Stbl),
            {values, Sym, HasTy, Ty} = xar_split_let_lhs(Lhs),
            TyS = case al_truthy(HasTy) of
                true -> xar_sw_render_type(Ty, xar_env_kw(Env), Env, Stbl);
                false -> nil
            end,
            IsMut = xar_sk_sym_mut_p(Sym, al_cons(al_cdr(Bnds), Body), "__sw_muts", Stbl),
            IsU = case al_truthy(HasTy) of true -> xar_ty_is_unique_p(Ty); false -> nil end,
            Stbl2 = xar_t15_sk_bind_var_ty(Stbl, Sym, HasTy, Ty, Rhs),
            {values, Nm, Env2} = xar_sw_env_alloc_wild(Sym, Env),
            Line = xar_sw_emit_let_line(Nm, Rstr, TyS, IsMut, IsU, xar_sw_indent(Lvl)),
            xar_sw_letstar_emit_loop(al_cdr(Bnds), Body, Lvl, Env2, Stbl2, al_cons(Line, Acc))
    end.

%% Check whether any `mv-let`/`bind` target symbol is mutated by `setq` inside `body`.
% local
% -spec xar_sw_mvlet_any_mut_p(any(), any(), any()) -> boolean().
xar_sw_mvlet_any_mut_p(Vars, Body, Stbl) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> nil;
        false ->
            {values, Sym, _Ht, _Ty} = xar_split_let_lhs(al_car(Vars)),
            case al_truthy(xar_sk_sym_mut_p(Sym, Body, "__sw_muts", Stbl)) of
                true -> true;
                false -> xar_sw_mvlet_any_mut_p(al_cdr(Vars), Body, Stbl)
            end
    end.

%% Allocate Swift local variable names for `mv-let`/`bind` tuple destructuring.
% local
xar_sw_mvlet_bind_loop(Vars, Env, Acc) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> {values, lists:reverse(Acc), Env};
        false ->
            {values, Sym, _Ht, _Ty} = xar_split_let_lhs(al_car(Vars)),
            {values, Nm, Env2} = xar_sw_env_alloc_wild(Sym, Env),
            xar_sw_mvlet_bind_loop(al_cdr(Vars), Env2, al_cons(Nm, Acc))
    end.

%% Emit a Swift tuple destructuring `let (a, b) = ...` (or `var` when mutated) for `mv-let`/`bind`.
% local
% -spec xar_sw_emit_mvlet(any(), any(), any(), integer(), any(), any()) -> any().
xar_sw_emit_mvlet(Vars, Prod, Body, Lvl, Env, Stbl) ->
    Pad = xar_sw_indent(Lvl),
    case ((Vars =:= nil orelse Vars =:= []) orelse (not al_truthy(xar_proper_list_p(Vars)))) of
        true -> {values, Env, xar_sw_emit_ret_str(xar_sw_render_expr(Prod, Env, Stbl), "void", Lvl)};
        false ->
            {values, Nms, Env2} = xar_sw_mvlet_bind_loop(Vars, Env, nil),
            Rhs = xar_indent_cont(xar_sw_render_expr(Prod, Env, Stbl), Pad),
            Kw = case al_truthy(xar_sw_mvlet_any_mut_p(Vars, Body, Stbl)) of
                true -> "var ";
                false -> "let "
            end,
            Lhs = case al_null(al_cdr(Nms)) of
                true -> al_car(Nms);
                false -> ("(" ++ string_join(Nms, ", ") ++ ")")
            end,
            {values, Env2, (Pad ++ Kw ++ Lhs ++ " = " ++ Rhs ++ "\n")}
    end.

%% Tail-recursively render arbitrarily deep nested Swift `if`/`cond` statements in O(1) stack and O(N) time.
% local
% -spec xar_sw_ifcond_loop(any(), string(), any(), any(), any()) -> string().
xar_sw_ifcond_loop(Work, Mode, Env, Stbl, Acc) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Fr = al_car(Work),
            Rem = al_cdr(Work),
            Tag = al_at(Fr, 0),
            case (Tag =:= raw) of
                true -> xar_sw_ifcond_loop(Rem, Mode, Env, Stbl, al_cons(al_at(Fr, 1), Acc));
                false -> case (Tag =:= stmts) of
                    true -> xar_sw_ifcond_loop(
                        Rem,
                        Mode,
                        Env,
                        Stbl,
                        al_cons(xar_sw_render_stmts(al_at(Fr, 1), Mode, al_at(Fr, 2), Env, Stbl, nil), Acc)
                    );
                    false -> case (Tag =:= stmt) of
                        true -> E = al_at(Fr, 1),
                        Lvl = al_at(Fr, 2),
                        Ip = xar_if_parts(E),
                        case (not (Ip =:= nil orelse Ip =:= [])) of
                            true -> xar_sw_ifcond_loop(
                                al_cons(al_vec(['if-chain', al_at(Ip, 0), al_at(Ip, 1), al_at(Ip, 2), Lvl, true]), Rem),
                                Mode,
                                Env,
                                Stbl,
                                Acc
                            );
                            false -> case ((is_list(E) andalso E =/= []) andalso is_atom(al_car(E)) andalso (al_car(E) =:= 'cond')) of
                                true -> xar_sw_ifcond_loop(al_cons(al_vec(['cond-chain', al_cdr(E), Lvl, true]), Rem), Mode, Env, Stbl, Acc);
                                false -> xar_sw_ifcond_loop(
                                    Rem,
                                    Mode,
                                    Env,
                                    Stbl,
                                    al_cons(xar_sw_render_stmts([E], Mode, Lvl, Env, Stbl, nil), Acc)
                                )
                            end
                        end;
                        false -> case (Tag =:= 'if-chain') of
                            true -> Tst = al_at(Fr, 1),
                            Thn = al_at(Fr, 2),
                            Els = al_at(Fr, 3),
                            Lvl_1 = al_at(Fr, 4),
                            IsFirst = al_at(Fr, 5),
                            Pad = xar_sw_indent(Lvl_1),
                            Cstr = xar_indent_cont(xar_sw_render_cond(Tst, Env, Stbl), Pad),
                            Hdr = (Pad ++ case al_truthy(IsFirst) of
    true -> "if ";
    false -> "} else if "
end ++ Cstr ++ " {\n"),
                            Eip = xar_if_parts(Els),
                            After = case (not (Eip =:= nil orelse Eip =:= [])) of
                                true -> al_cons(al_vec(['if-chain', al_at(Eip, 0), al_at(Eip, 1), al_at(Eip, 2), Lvl_1, nil]), Rem);
                                false -> case ((Els =:= nil orelse Els =:= []) andalso (Mode =:= "void")) of
                                    true -> al_cons(al_vec([raw, (Pad ++ "}\n")]), Rem);
                                    false -> [al_vec([raw, (Pad ++ "} else {\n")]) | [al_vec([stmt, Els, al_wrap((Lvl_1 + 1))]) | al_cons(al_vec([raw, (Pad ++ "}\n")]), Rem)]]
                                end
                            end,
                            xar_sw_ifcond_loop(
                                al_cons(al_vec([stmt, Thn, al_wrap((Lvl_1 + 1))]), After),
                                Mode,
                                Env,
                                Stbl,
                                al_cons(Hdr, Acc)
                            );
                            false -> Clauses = al_at(Fr, 1),
                            Lvl_2 = al_at(Fr, 2),
                            IsFirst_1 = al_at(Fr, 3),
                            case (not (is_list(Clauses) andalso Clauses =/= [])) of
                                true ->
                                    Tail = case (not (Mode =:= "void")) of
                                        true -> Pad_1 = xar_sw_indent(Lvl_2),
                                        case al_truthy(IsFirst_1) of
                                            true -> xar_sw_emit_pass(Mode, Lvl_2);
                                            false -> (Pad_1 ++ "} else {\n" ++ xar_sw_emit_pass(Mode, al_wrap((Lvl_2 + 1))) ++ Pad_1 ++ "}\n")
                                        end;
                                        false -> case al_truthy(IsFirst_1) of
                                            true -> "";
                                            false -> (xar_sw_indent(Lvl_2) ++ "}\n")
                                        end
                                    end,
                                    xar_sw_ifcond_loop(
                                        Rem,
                                        Mode,
                                        Env,
                                        Stbl,
                                        case (al_len(Tail) =:= 0) of
                                            true -> Acc;
                                            false -> al_cons(Tail, Acc)
                                        end
                                    );
                                false ->
                                    Cl = al_car(Clauses),
                                    Crem = al_cdr(Clauses),
                                    case (not (is_list(Cl) andalso Cl =/= [])) of
                                        true ->
                                            xar_sw_ifcond_loop(
                                                al_cons(al_vec(['cond-chain', Crem, Lvl_2, IsFirst_1]), Rem),
                                                Mode,
                                                Env,
                                                Stbl,
                                                Acc
                                            );
                                        false ->
                                            Tst_1 = al_car(Cl),
                                            Body = case al_null(al_cdr(Cl)) of
                                                true -> [Tst_1];
                                                false -> al_cdr(Cl)
                                            end,
                                            IsElse = (((Tst_1 =:= true) andalso al_null(maps:get("t", xar_env_rmap(Env), nil))) orelse
                                                ((is_list(Tst_1) andalso Tst_1 =/= []) andalso
                                                    (al_car(Tst_1) =:= quote) andalso
                                                    (al_car(al_cdr(Tst_1)) =:= true))),
                                            Pad_2 = xar_sw_indent(Lvl_2),
                                            case al_truthy(IsElse) of
                                                true ->
                                                    case al_truthy(IsFirst_1) of
                                                        true -> xar_sw_ifcond_loop(xar_ifcond_push_body(Body, Lvl_2, Rem), Mode, Env, Stbl, Acc);
                                                        false ->
                                                            xar_sw_ifcond_loop(
                                                                xar_ifcond_push_body(Body, al_wrap((Lvl_2 + 1)), al_cons(al_vec([raw, (Pad_2 ++ "}\n")]), Rem)),
                                                                Mode,
                                                                Env,
                                                                Stbl,
                                                                al_cons((Pad_2 ++ "} else {\n"), Acc)
                                                            )
                                                    end;
                                                false ->
                                                    Cstr_1 = xar_indent_cont(xar_sw_render_cond(Tst_1, Env, Stbl), Pad_2),
                                                    Hdr_1 = (Pad_2 ++ case al_truthy(IsFirst_1) of
    true -> "if ";
    false -> "} else if "
end ++ Cstr_1 ++ " {\n"),
                                                    xar_sw_ifcond_loop(
                                                        xar_ifcond_push_body(
                                                            Body,
                                                            al_wrap((Lvl_2 + 1)),
                                                            al_cons(al_vec(['cond-chain', Crem, Lvl_2, nil]), Rem)
                                                        ),
                                                        Mode,
                                                        Env,
                                                        Stbl,
                                                        al_cons(Hdr_1, Acc)
                                                    )
                                            end
                                    end
                            end
                        end
                    end
                end
            end
    end.

%% Render nested `(if ...)` trees as flat Swift `if` / `else if` / `else` chains.
% local
% -spec xar_sw_render_if_chain(any(), any(), any(), string(), integer(), any(), any(), boolean(), any()) -> string().
xar_sw_render_if_chain(Tst, Thn, Els, Mode, Lvl, Env, Stbl, IsFirst, Acc) ->
    xar_sw_ifcond_loop([al_vec(['if-chain', Tst, Thn, Els, Lvl, IsFirst])], Mode, Env, Stbl, Acc).

%% Render `(cond ...)` clauses as Swift `if` / `else if` / `else` statements.
% local
% -spec xar_sw_render_cond_chain(any(), string(), integer(), any(), any(), boolean(), any()) -> string().
xar_sw_render_cond_chain(Clauses, Mode, Lvl, Env, Stbl, IsFirst, Acc) ->
    xar_sw_ifcond_loop([al_vec(['cond-chain', Clauses, Lvl, IsFirst])], Mode, Env, Stbl, Acc).

%% Render a list of `(case ...)` datum keys as comma-separated Swift `case` literals.
% local
% -spec xar_sw_case_keys_list(any(), any()) -> string().
xar_sw_case_keys_list(Ks, Acc) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> string_join(lists:reverse(Acc), ", ");
        false -> xar_sw_case_keys_list(al_cdr(Ks), al_cons(xar_sw_render_quote(al_car(Ks)), Acc))
    end.

%% Emit Swift `switch` `case`/`default` arms for `(case ...)`, filling a `default:` arm for exhaustiveness.
% local
% -spec xar_sw_render_case_clauses(any(), string(), integer(), any(), any(), boolean(), any()) -> string().
xar_sw_render_case_clauses(Clauses, Mode, Lvl, Env, Stbl, HasDef, Acc) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true ->
            Pad = xar_sw_indent(Lvl),
            Acc2 = case al_truthy(HasDef) of
                true -> Acc;
                false ->
                    al_cons((Pad ++ "default:\n" ++ case (Mode =:= "void") of
    true -> (xar_sw_indent(al_wrap((Lvl + 1))) ++ "break\n");
    false -> xar_sw_emit_pass(Mode, al_wrap((Lvl + 1)))
end), Acc)
            end,
            bytes_concat(lists:reverse(Acc2));
        false ->
            Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_sw_render_case_clauses(Rem, Mode, Lvl, Env, Stbl, HasDef, Acc);
                false ->
                    Kpat = al_car(Cl),
                    Body = case al_null(al_cdr(Cl)) of
                        true -> [nil];
                        false -> al_cdr(Cl)
                    end,
                    IsElse = xar_case_default_p(Kpat),
                    Pad_1 = xar_sw_indent(Lvl),
                    Keys = case al_truthy(IsElse) of
                        true -> nil;
                        false -> xar_case_keys(Kpat)
                    end,
                    case ((not al_truthy(IsElse)) andalso (Keys =:= nil orelse Keys =:= [])) of
                        true -> xar_sw_render_case_clauses(Rem, Mode, Lvl, Env, Stbl, HasDef, Acc);
                        false -> case (al_truthy(IsElse) andalso al_truthy(HasDef)) of
                            true -> xar_sw_render_case_clauses(nil, Mode, Lvl, Env, Stbl, HasDef, Acc);
                            false -> Lbl = case al_truthy(IsElse) of
                                true -> (Pad_1 ++ "default:\n");
                                false -> (Pad_1 ++ "case " ++ xar_sw_case_keys_list(Keys, nil) ++ ":\n")
                            end,
                            Bstr = xar_sw_nonempty_case_body(
                                xar_sw_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env, Stbl, nil),
                                al_wrap((Lvl + 1))
                            ),
                            xar_sw_render_case_clauses(
                                case al_truthy(IsElse) of
                                    true -> nil;
                                    false -> Rem
                                end,
                                Mode,
                                Lvl,
                                Env,
                                Stbl,
                                case HasDef of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> IsElse end,
                                [Bstr | al_cons(Lbl, Acc)]
                            )
                        end
                    end
            end
    end.

%% Render `(case key ...)` as a native Swift `switch key { ... }` statement.
% local
% -spec xar_sw_render_case_stmt(any(), any(), string(), integer(), any(), any()) -> string().
xar_sw_render_case_stmt(Key, Clauses, Mode, Lvl, Env, Stbl) ->
    Pad = xar_sw_indent(Lvl),
    Kstr = xar_indent_cont(xar_sw_render_expr(Key, Env, Stbl), Pad),
    (Pad ++ "switch " ++ Kstr ++ " {\n" ++ xar_sw_render_case_clauses(Clauses, Mode, Lvl, Env, Stbl, nil, nil) ++ Pad ++ "}\n").

%% Check whether a single pattern is valid inside a Swift `switch` `case` (`allow-or` permits top-level `or` only).
% local
% -spec xar_sw_switch_pat_p(any(), any(), any(), boolean()) -> boolean().
xar_sw_switch_pat_p(Pat, Env, Stbl, AllowOr) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_float(Pat) orelse
        is_list(Pat)) of
        true -> true;
        false -> case is_atom(Pat) of
            true -> true;
            false -> case (not (is_list(Pat) andalso Pat =/= [])) of
                true -> nil;
                false -> case (is_atom(al_car(Pat)) andalso (al_car(Pat) =:= quote)) of
                    true -> true;
                    false -> case (al_truthy(AllowOr) andalso
                        is_atom(al_car(Pat)) andalso
                        (al_car(Pat) =:= 'or') andalso
                        al_truthy(xar_proper_list_p(al_cdr(Pat)))) of
                        true -> xar_all_p(al_cdr(Pat), fun(P) -> xar_sw_switch_pat_p(P, Env, Stbl, nil) end);
                        false -> case (is_atom(al_car(Pat)) andalso
                            al_truthy(xar_proper_list_p(al_cdr(Pat))) andalso
                            (not al_null(xar_sw_prescan_lookup("__sw_adts", al_str(al_car(Pat)), Env, Stbl)))) of
                            true -> xar_all_p(al_cdr(Pat), fun(P_1) -> xar_sw_switch_pat_p(P_1, Env, Stbl, nil) end);
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Check whether every clause in a `(match ...)` is compatible with native Swift `switch` syntax.
% local
% -spec xar_sw_switch_clauses_p(any(), any(), any()) -> boolean().
xar_sw_switch_clauses_p(Clauses, Env, Stbl) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> true;
        false -> case (not (is_list(Clauses) andalso Clauses =/= [])) of
            true -> nil;
            false -> Cl = al_car(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_sw_switch_clauses_p(al_cdr(Clauses), Env, Stbl);
                false ->
                    {values, Pat, _Hg, _G, _B} = xar_split_match_clause(Cl),
                    case al_truthy(xar_sw_switch_pat_p(Pat, Env, Stbl, true)) of
                        true -> xar_sw_switch_clauses_p(al_cdr(Clauses), Env, Stbl);
                        false -> nil
                    end
            end
        end
    end.

%% Record unguarded ADT variants covered by one pattern (including `or` alternatives) using bare lowercase names.
% local
xar_sw_collect_pat_adt(Pat, Env, Stbl, OwnerKey, Seen) ->
    case ((is_list(Pat) andalso Pat =/= []) andalso is_atom(al_car(Pat)) andalso (al_car(Pat) =:= 'or')) of
        true -> xar_sw_collect_pat_adt_list(al_cdr(Pat), Env, Stbl, OwnerKey, Seen);
        false -> Vraw = case is_atom(Pat) of
            true -> al_str(Pat);
            false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                is_atom(al_car(Pat)) andalso
                al_truthy(xar_proper_list_p(al_cdr(Pat))) andalso
                al_truthy(xar_all_p(
                    al_cdr(Pat),
                    fun(A) -> (is_atom(A) andalso
                            (not (al_str(A) =:= "nil")) andalso
                            (not (al_str(A) =:= "t")) andalso
                            al_null(xar_sw_prescan_lookup("__sw_adts", al_str(A), Env, Stbl))) end
                ))) of
                true -> al_str(al_car(Pat));
                false -> nil
            end
        end,
        Vinfo = case (Vraw =:= nil orelse Vraw =:= []) of
            true -> nil;
            false -> xar_sw_prescan_lookup("__sw_adts", Vraw, Env, Stbl)
        end,
        case (Vinfo =:= nil orelse Vinfo =:= []) of
            true -> {values, OwnerKey, Seen};
            false ->
                Ok2 = case (OwnerKey =:= nil orelse OwnerKey =:= []) of
                    true -> al_at(Vinfo, 4);
                    false -> OwnerKey
                end,
                case (not (Ok2 =:= al_at(Vinfo, 4))) of
                    true -> {values, OwnerKey, Seen};
                    false ->
                        {values, _Tm, Mem} = xar_resolve_mod_sym(Vraw, nil, Env, Stbl),
                        Bare = case (Mem =:= nil orelse Mem =:= []) of
                            true -> Vraw;
                            false -> Mem
                        end,
                        {values, Ok2, al_put(Seen, string:lowercase(Bare), true)}
                end
        end
    end.

%% Fold `xar-sw-collect-pat-adt` across the alternatives of an unguarded `(or ...)` pattern.
% local
xar_sw_collect_pat_adt_list(Pats, Env, Stbl, OwnerKey, Seen) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> {values, OwnerKey, Seen};
        false ->
            {values, Ok2, Seen2} = xar_sw_collect_pat_adt(al_car(Pats), Env, Stbl, OwnerKey, Seen),
            xar_sw_collect_pat_adt_list(al_cdr(Pats), Env, Stbl, Ok2, Seen2)
    end.

%% Collect unguarded ADT variant names covered by a `(match ...)` clause list to detect exhaustiveness.
% local
xar_sw_collect_adt_covered(Clauses, Env, Stbl, OwnerKey, Seen) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true -> {values, OwnerKey, Seen};
        false ->
            Cl = al_car(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_sw_collect_adt_covered(al_cdr(Clauses), Env, Stbl, OwnerKey, Seen);
                false ->
                    {values, Pat, HasG, _G, _B} = xar_split_match_clause(Cl),
                    case al_truthy(HasG) of
                        true -> xar_sw_collect_adt_covered(al_cdr(Clauses), Env, Stbl, OwnerKey, Seen);
                        false ->
                            {values, Ok2, Seen2} = xar_sw_collect_pat_adt(Pat, Env, Stbl, OwnerKey, Seen),
                            xar_sw_collect_adt_covered(al_cdr(Clauses), Env, Stbl, Ok2, Seen2)
                    end
            end
    end.

%% Check whether all variants of the matched ADT are unconditionally covered (so no `default:` is needed).
% local
% -spec xar_sw_adt_exhaustive_p(any(), any(), any()) -> boolean().
xar_sw_adt_exhaustive_p(Clauses, Env, Stbl) ->
    {values, Okey, Seen} = xar_sw_collect_adt_covered(Clauses, Env, Stbl, nil, #{}),
    case ((Okey =:= nil orelse Okey =:= []) orelse (Stbl =:= nil orelse Stbl =:= [])) of
        true -> nil;
        false ->
            Vraws = maps:get(("__adt_vraws_" ++ Okey), Stbl, nil),
            case (is_list(Vraws) andalso Vraws =/= []) of
                true ->
                    xar_all_p(Vraws, fun(Vr) -> maps:is_key(string:lowercase(al_str(Vr)), Seen) end);
                false -> nil
            end
    end.

%% Merge two Swift environments produced by sibling `(or ...)` pattern alternatives from a shared pre-`or` base.
% local
xar_sw_merge_or_env(Env1, Env2) ->
    al_vec([
        xar_merge_map(xar_env_rmap(Env1), xar_env_rmap(Env2)),
        xar_merge_map(xar_env_used(Env1), xar_env_used(Env2)),
        xar_env_kw(Env1),
        xar_env_curmod(Env1),
        xar_env_aliases(Env1),
        xar_env_unqual(Env1)
    ]).

%% Render each alternative of a Swift `switch` `(or ...)` pattern from the same pre-`or` `env` so shared binder names match.
% local
xar_sw_render_switch_or_pats(Pats, BaseEnv, EnvAcc, Stbl, Acc) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true ->
            {values, lists:reverse(Acc), case (EnvAcc =:= nil orelse EnvAcc =:= []) of
    true -> BaseEnv;
    false -> EnvAcc
end};
        false ->
            {values, Ps, Env2} = xar_sw_render_switch_pat(al_car(Pats), BaseEnv, Stbl),
            NextEnv = case (EnvAcc =:= nil orelse EnvAcc =:= []) of
                true -> Env2;
                false -> xar_sw_merge_or_env(EnvAcc, Env2)
            end,
            xar_sw_render_switch_or_pats(al_cdr(Pats), BaseEnv, NextEnv, Stbl, al_cons(Ps, Acc))
    end.

%% Render a list of Swift `switch` sub-patterns while accumulating newly bound pattern variables in `env`.
% local
xar_sw_render_switch_subpats(Pats, Env, Stbl, Acc) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> {values, string_join(lists:reverse(Acc), ", "), Env};
        false ->
            {values, Ps, Env2} = xar_sw_render_switch_pat(al_car(Pats), Env, Stbl),
            xar_sw_render_switch_subpats(al_cdr(Pats), Env2, Stbl, al_cons(Ps, Acc))
    end.

%% Render a single pattern into Swift `switch` pattern syntax (`.bar(let x)`, literals, `_`, or `,`-joined `or`).
% local
xar_sw_render_switch_pat(Pat, Env, Stbl) ->
    case (Pat =:= nil orelse Pat =:= []) of
        true -> {values, "nil", Env};
        false -> case (Pat =:= true) of
            true -> {values, "true", Env};
            false -> case is_number(Pat) of
                true -> {values, xar_sw_int_lit(Pat), Env};
                false -> case is_float(Pat) of
                    true -> {values, xar_sw_f64_lit(Pat), Env};
                    false -> case is_list(Pat) of
                        true -> {values, xar_sw_escape_str(Pat), Env};
                        false -> case is_atom(Pat) of
                            true -> Nm = al_str(Pat),
                            case (Nm =:= "_") of
                                true -> {values, "_", Env};
                                false -> case (Nm =:= "nil") of
                                    true -> {values, "nil", Env};
                                    false -> case (Nm =:= "t") of
                                        true -> {values, "true", Env};
                                        false -> Vinfo = xar_sw_prescan_lookup("__sw_adts", Nm, Env, Stbl),
                                        case ((not (Vinfo =:= nil orelse Vinfo =:= [])) andalso al_truthy(al_at(Vinfo, 3))) of
                                            true -> {values, ("." ++ al_at(Vinfo, 2)), Env};
                                            false ->
                                                {values, Vnm, Env2} = xar_sw_env_alloc(Pat, Env),
                                                {values, ("let " ++ Vnm), Env2}
                                        end
                                    end
                                end
                            end;
                            false -> case ((is_list(Pat) andalso Pat =/= []) andalso is_atom(al_car(Pat)) andalso (al_car(Pat) =:= quote)) of
                                true -> {values, xar_sw_render_quote(al_car(al_cdr(Pat))), Env};
                                false -> case ((is_list(Pat) andalso Pat =/= []) andalso is_atom(al_car(Pat)) andalso (al_car(Pat) =:= 'or')) of
                                    true -> {values, Plist, Env2_1} = xar_sw_render_switch_or_pats(al_cdr(Pat), Env, nil, Stbl, nil),
                                    {values, string_join(Plist, ", "), Env2_1};
                                    false -> case ((is_list(Pat) andalso Pat =/= []) andalso is_atom(al_car(Pat))) of
                                        true -> Vinfo_1 = xar_sw_prescan_lookup("__sw_adts", al_str(al_car(Pat)), Env, Stbl),
                                        case (not (Vinfo_1 =:= nil orelse Vinfo_1 =:= [])) of
                                            true ->
                                                Cname = al_at(Vinfo_1, 2),
                                                case al_null(al_cdr(Pat)) of
                                                    true -> {values, ("." ++ Cname), Env};
                                                    false ->
                                                        {values, ArgsS, Env2_2} = xar_sw_render_switch_subpats(al_cdr(Pat), Env, Stbl, nil),
                                                        {values, ("." ++ Cname ++ "(" ++ ArgsS ++ ")"), Env2_2}
                                                end;
                                            false -> {values, "_", Env}
                                        end;
                                        false -> {values, "_", Env}
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Check whether a Swift switch pattern is an unconditional catch-all (`_` or bare variable `let x`).
% local
% -spec xar_sw_catchall_pat_p(string(), boolean()) -> boolean().
xar_sw_catchall_pat_p(Pstr, HasG) ->
    case (not al_truthy(HasG)) of
        true ->
            case (Pstr =:= "_") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (al_len(Pstr) > 4) of true -> string_eq_at(Pstr, 0, "let "); false -> nil end
            end;
        false -> nil
    end.

%% Format a Swift `case ...:` header, attaching `where <guard>` to each alternative of a guarded `(or ...)` pattern.
% local
% -spec xar_sw_fmt_switch_case_hdr(any(), any(), any(), string(), any(), any()) -> any().
xar_sw_fmt_switch_case_hdr(Pat, HasG, Guard, Pad, Env, Stbl) ->
    case (al_truthy(HasG) andalso
        (is_list(Pat) andalso Pat =/= []) andalso
        is_atom(al_car(Pat)) andalso
        (al_car(Pat) =:= 'or')) of
        true ->
            {values, Plist, Env2} = xar_sw_render_switch_or_pats(al_cdr(Pat), Env, nil, Stbl, nil),
            Gstr = xar_sw_render_cond(Guard, Env2, Stbl),
            Items = xar_map_list(Plist, fun(P) -> (P ++ " where " ++ Gstr) end),
            {values, (Pad ++ "case " ++ string_join(Items, ", ") ++ ":\n"), string_join(Plist, ", "), Env2};
        false ->
            {values, Pstr, Env2_1} = xar_sw_render_switch_pat(Pat, Env, Stbl),
            Gstr_1 = case al_truthy(HasG) of
                true -> (" where " ++ xar_sw_render_cond(Guard, Env2_1, Stbl));
                false -> ""
            end,
            Hdr = case ((Pstr =:= "_") andalso (not al_truthy(HasG))) of
                true -> (Pad ++ "default:\n");
                false -> (Pad ++ "case " ++ Pstr ++ Gstr_1 ++ ":\n")
            end,
            {values, Hdr, Pstr, Env2_1}
    end.

%% Emit Swift `switch` arms for a switch-compatible `(match ...)` with native `where` guards and exhaustiveness fallback.
% local
% -spec xar_sw_render_match_switch_clauses(any(), string(), integer(), any(), any(), boolean(), boolean(), boolean(), any()) -> string().
xar_sw_render_match_switch_clauses(Clauses, Mode, Lvl, Env, Stbl, IsAdt, IsExh, HasDef, Acc) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true ->
            Pad = xar_sw_indent(Lvl),
            Acc2 = case (al_truthy(HasDef) orelse al_truthy(IsExh)) of
                true -> Acc;
                false ->
                    al_cons((Pad ++ "default:\n" ++ case (Mode =:= "void") of
    true -> (xar_sw_indent(al_wrap((Lvl + 1))) ++ "break\n");
    false -> xar_sw_emit_pass(Mode, al_wrap((Lvl + 1)))
end), Acc)
            end,
            bytes_concat(lists:reverse(Acc2));
        false ->
            Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_sw_render_match_switch_clauses(Rem, Mode, Lvl, Env, Stbl, IsAdt, IsExh, HasDef, Acc);
                false ->
                    {values, Pat, HasG, Guard, RawBody} = xar_split_match_clause(Cl),
                    Body = case (RawBody =:= nil orelse RawBody =:= []) of
                        true -> [nil];
                        false -> RawBody
                    end,
                    Pad_1 = xar_sw_indent(Lvl),
                    IsWild = case (not al_truthy(HasG)) of
                        true ->
                            case (Pat =:= '_') of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_truthy(IsAdt) of true -> (Pat =:= true); false -> nil end
                            end;
                        false -> nil
                    end,
                    case al_truthy(IsWild) of
                        true ->
                            Bstr = xar_sw_nonempty_case_body(
                                xar_sw_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env, Stbl, nil),
                                al_wrap((Lvl + 1))
                            ),
                            bytes_concat(lists:reverse([Bstr | al_cons((Pad_1 ++ "default:\n"), Acc)]));
                        false ->
                            {values, Hdr, Pstr, Env2} = xar_sw_fmt_switch_case_hdr(Pat, HasG, Guard, Pad_1, Env, Stbl),
                            Bstr_1 = xar_sw_nonempty_case_body(
                                xar_sw_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env2, Stbl, nil),
                                al_wrap((Lvl + 1))
                            ),
                            NowDef = case HasDef of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xar_sw_catchall_pat_p(Pstr, HasG)
                            end,
                            xar_sw_render_match_switch_clauses(
                                case al_truthy(NowDef) of
                                    true -> nil;
                                    false -> Rem
                                end,
                                Mode,
                                Lvl,
                                Env,
                                Stbl,
                                IsAdt,
                                IsExh,
                                NowDef,
                                [Bstr_1 | al_cons(Hdr, Acc)]
                            )
                    end
            end
    end.

%% Conjoin non-trivial Swift boolean predicates with ` && `, collapsing to `"true"` when empty.
% local
% -spec xar_sw_join_conds(any()) -> string().
xar_sw_join_conds(Cs) ->
    Kept = xar_filter(Cs, fun(C) -> (not (C =:= "true")) end),
    case (Kept =:= nil orelse Kept =:= []) of
        true -> "true";
        false -> case al_null(al_cdr(Kept)) of
            true -> al_car(Kept);
            false -> string_join(Kept, " && ")
        end
    end.

%% Build element predicates for a `(list ...)` or `(vec ...)` pattern in Swift fallback matching.
% local
% -spec xar_sw_pat_idx_conds(any(), integer(), string(), any(), any(), any()) -> any().
xar_sw_pat_idx_conds(Pats, Idx, Scrut, Env, Stbl, Acc) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            C = xar_sw_pat_cond(al_car(Pats), (Scrut ++ "[" ++ al_str(Idx) ++ "]"), Env, Stbl),
            xar_sw_pat_idx_conds(
                al_cdr(Pats),
                al_wrap((Idx + 1)),
                Scrut,
                Env,
                Stbl,
                case (C =:= "true") of
                    true -> Acc;
                    false -> al_cons(C, Acc)
                end
            )
    end.

%% Build named field predicates for a struct pattern in Swift fallback matching.
% local
% -spec xar_sw_pat_field_conds(any(), any(), string(), any(), any(), any()) -> any().
xar_sw_pat_field_conds(Fields, Pats, Scrut, Env, Stbl, Acc) ->
    case ((not (is_list(Fields) andalso Fields =/= [])) orelse (not (is_list(Pats) andalso Pats =/= []))) of
        true -> lists:reverse(Acc);
        false ->
            Fnm = xar_sw_member_ident(al_str(al_car(Fields)), xar_env_kw(Env)),
            C = xar_sw_pat_cond(al_car(Pats), (Scrut ++ "." ++ Fnm), Env, Stbl),
            xar_sw_pat_field_conds(
                al_cdr(Fields),
                al_cdr(Pats),
                Scrut,
                Env,
                Stbl,
                case (C =:= "true") of
                    true -> Acc;
                    false -> al_cons(C, Acc)
                end
            )
    end.

%% Build binder names `let _p0, let _p1` and sub-pattern predicates for an ADT fallback match in Swift.
% local
% -spec xar_sw_pat_adt_cond_args(any(), integer(), any(), any(), any(), any()) -> any().
xar_sw_pat_adt_cond_args(Pats, Idx, Env, Stbl, AccB, AccC) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> {values, string_join(lists:reverse(AccB), ", "), xar_sw_join_conds(lists:reverse(AccC))};
        false ->
            Vn = ("_p" ++ al_str(Idx)),
            C = xar_sw_pat_cond(al_car(Pats), Vn, Env, Stbl),
            xar_sw_pat_adt_cond_args(
                al_cdr(Pats),
                al_wrap((Idx + 1)),
                Env,
                Stbl,
                al_cons(("let " ++ Vn), AccB),
                al_cons(C, AccC)
            )
    end.

%% Compile a general non-switch match pattern (`cons`, `list`, `vec`, `or`, ADT, struct) to a Swift boolean check.
% local
% -spec xar_sw_pat_cond(any(), string(), any(), any()) -> string().
xar_sw_pat_cond(Pat, Scrut, Env, Stbl) ->
    Kw = xar_env_kw(Env),
    case (Pat =:= nil orelse Pat =:= []) of
        true -> (Scrut ++ " == nil");
        false -> case (Pat =:= true) of
            true -> (Scrut ++ " == true");
            false -> case (is_number(Pat) orelse is_float(Pat) orelse is_list(Pat)) of
                true -> (Scrut ++ " == " ++ xar_sw_render_expr(Pat, Env, Stbl));
                false -> case is_atom(Pat) of
                    true -> Nm = al_str(Pat),
                    Vinfo = xar_sw_prescan_lookup("__sw_adts", al_str(Pat), Env, Stbl),
                    case (Nm =:= "nil") of
                        true -> (Scrut ++ " == nil");
                        false -> case (Nm =:= "t") of
                            true -> (Scrut ++ " == true");
                            false -> case ((not (Vinfo =:= nil orelse Vinfo =:= [])) andalso al_truthy(al_at(Vinfo, 3))) of
                                true -> ("({ if case " ++ xar_sw_qual_type(al_at(Vinfo, 0), al_at(Vinfo, 1), Env, Kw) ++ "." ++ al_at(Vinfo, 2) ++ " = " ++ Scrut ++ " { return true }; return false }())");
                                false -> "true"
                            end
                        end
                    end;
                    false -> case (not (is_list(Pat) andalso Pat =/= [])) of
                        true -> "true";
                        false -> case (is_atom(al_car(Pat)) andalso (al_car(Pat) =:= quote)) of
                            true -> (Scrut ++ " == " ++ xar_sw_render_quote(al_car(al_cdr(Pat))));
                            false -> case (is_atom(al_car(Pat)) andalso (al_car(Pat) =:= 'or')) of
                                true -> ("(" ++ string_join(
    xar_map_list(xar_proper_prefix(al_cdr(Pat)), fun(P) -> xar_sw_pat_cond(P, Scrut, Env, Stbl) end),
    " || "
) ++ ")");
                                false -> case (is_atom(al_car(Pat)) andalso
                                    (al_car(Pat) =:= cons) andalso
                                    (xar_proper_list_len(al_cdr(Pat)) =:= 2)) of
                                    true -> xar_sw_join_conds(
                                        [
                                            xar_sw_pat_cond(al_car(al_cdr(Pat)), (Scrut ++ ".0"), Env, Stbl),
                                            xar_sw_pat_cond(al_car(al_cdr(al_cdr(Pat))), (Scrut ++ ".1"), Env, Stbl)
                                        ]
                                    );
                                    false -> case (is_atom(al_car(Pat)) andalso ((al_car(Pat) =:= list) orelse (al_car(Pat) =:= vec))) of
                                        true -> xar_sw_join_conds(al_cons((Scrut ++ ".count == " ++ al_str(xar_proper_list_len(al_cdr(Pat)))), xar_sw_pat_idx_conds(al_cdr(Pat), 0, Scrut, Env, Stbl, nil)));
                                        false -> case is_atom(al_car(Pat)) of
                                            true -> Vinfo_1 = xar_sw_prescan_lookup("__sw_adts", al_str(al_car(Pat)), Env, Stbl),
                                            case (not (Vinfo_1 =:= nil orelse Vinfo_1 =:= [])) of
                                                true -> Qcase = (xar_sw_qual_type(al_at(Vinfo_1, 0), al_at(Vinfo_1, 1), Env, Kw) ++ "." ++ al_at(Vinfo_1, 2)),
                                                case al_null(al_cdr(Pat)) of
                                                    true -> ("({ if case " ++ Qcase ++ " = " ++ Scrut ++ " { return true }; return false }())");
                                                    false ->
                                                        {values, Bstr, Cstr} = xar_sw_pat_adt_cond_args(al_cdr(Pat), 0, Env, Stbl, nil, nil),
                                                        ("({ if case " ++ Qcase ++ "(" ++ Bstr ++ ") = " ++ Scrut ++ " { return " ++ Cstr ++ " }; return false }())")
                                                end;
                                                false -> case al_truthy(xar_stbl_has_in_p(al_str(al_car(Pat)), Env, Stbl)) of
                                                    true -> xar_sw_join_conds(
                                                        al_cons((Scrut ++ " is " ++ xar_sw_lookup_pascal(al_str(al_car(Pat)), Env, Stbl, Kw)), xar_sw_pat_field_conds(
                                                            xar_stbl_get_fields_in(al_str(al_car(Pat)), Env, Stbl),
                                                            al_cdr(Pat),
                                                            Scrut,
                                                            Env,
                                                            Stbl,
                                                            nil
                                                        ))
                                                    );
                                                    false -> "true"
                                                end
                                            end;
                                            false -> "true"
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

%% Build Swift pattern-extraction IIFE for the `idx`-th payload element of an ADT case in fallback matching.
% local
% -spec xar_sw_adt_extract_expr(string(), integer(), integer(), string(), integer(), any()) -> string().
xar_sw_adt_extract_expr(Qcase, Arity, Idx, Access, Cur, Acc) ->
    case (Cur >= Arity) of
        true -> ("({ if case " ++ Qcase ++ "(" ++ string_join(lists:reverse(Acc), ", ") ++ ") = " ++ Access ++ " { return _e }; fatalError(\"match\") }())");
        false ->
            xar_sw_adt_extract_expr(
                Qcase,
                Arity,
                Idx,
                Access,
                al_wrap((Cur + 1)),
                al_cons(case (Cur =:= Idx) of
                    true -> "let _e";
                    false -> "_"
                end, Acc)
            )
    end.

%% Collect positional payload bindings for an ADT pattern in Swift fallback matching.
% local
% -spec xar_sw_pat_adt_binds(string(), integer(), any(), integer(), string(), any(), any(), any()) -> any().
xar_sw_pat_adt_binds(Qcase, Arity, Pats, Idx, Access, Env, Stbl, Acc) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> Acc;
        false ->
            Ax = xar_sw_adt_extract_expr(Qcase, Arity, Idx, Access, 0, nil),
            xar_sw_pat_adt_binds(
                Qcase,
                Arity,
                al_cdr(Pats),
                al_wrap((Idx + 1)),
                Access,
                Env,
                Stbl,
                xar_sw_pat_binds(al_car(Pats), Ax, Env, Stbl, Acc)
            )
    end.

%% Collect `(sym . access-expr)` bindings from a general non-switch pattern for Swift fallback matching.
% local
% -spec xar_sw_pat_binds(any(), string(), any(), any(), any()) -> any().
xar_sw_pat_binds(Pat, Access, Env, Stbl, Acc) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_float(Pat) orelse
        is_list(Pat)) of
        true -> Acc;
        false -> case is_atom(Pat) of
            true -> Nm = al_str(Pat),
            case ((Nm =:= "_") orelse
                (Nm =:= "nil") orelse
                (Nm =:= "t") orelse
                (not al_null(xar_sw_prescan_lookup("__sw_adts", Nm, Env, Stbl)))) of
                true -> Acc;
                false -> al_cons(al_cons(Pat, Access), Acc)
            end;
            false -> case (not (is_list(Pat) andalso Pat =/= [])) of
                true -> Acc;
                false -> case (is_atom(al_car(Pat)) andalso ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= 'or'))) of
                    true -> Acc;
                    false -> case (is_atom(al_car(Pat)) andalso
                        (al_car(Pat) =:= cons) andalso
                        (xar_proper_list_len(al_cdr(Pat)) =:= 2)) of
                        true -> xar_sw_pat_binds(
                            al_car(al_cdr(al_cdr(Pat))),
                            (Access ++ ".1"),
                            Env,
                            Stbl,
                            xar_sw_pat_binds(al_car(al_cdr(Pat)), (Access ++ ".0"), Env, Stbl, Acc)
                        );
                        false -> case (is_atom(al_car(Pat)) andalso ((al_car(Pat) =:= list) orelse (al_car(Pat) =:= vec))) of
                            true -> xar_sw_pat_idx_binds(al_cdr(Pat), 0, Access, Env, Stbl, Acc);
                            false -> case is_atom(al_car(Pat)) of
                                true -> Vinfo = xar_sw_prescan_lookup("__sw_adts", al_str(al_car(Pat)), Env, Stbl),
                                case (not (Vinfo =:= nil orelse Vinfo =:= [])) of
                                    true -> Qcase = (xar_sw_qual_type(al_at(Vinfo, 0), al_at(Vinfo, 1), Env, xar_env_kw(Env)) ++ "." ++ al_at(Vinfo, 2)),
                                    xar_sw_pat_adt_binds(
                                        Qcase,
                                        xar_proper_list_len(al_cdr(Pat)),
                                        al_cdr(Pat),
                                        0,
                                        Access,
                                        Env,
                                        Stbl,
                                        Acc
                                    );
                                    false -> case al_truthy(xar_stbl_has_in_p(al_str(al_car(Pat)), Env, Stbl)) of
                                        true -> xar_sw_pat_field_binds(
                                            xar_stbl_get_fields_in(al_str(al_car(Pat)), Env, Stbl),
                                            al_cdr(Pat),
                                            Access,
                                            Env,
                                            Stbl,
                                            Acc
                                        );
                                        false -> Acc
                                    end
                                end;
                                false -> Acc
                            end
                        end
                    end
                end
            end
        end
    end.

%% Collect indexed element bindings for `(list ...)` / `(vec ...)` fallback patterns in Swift.
% local
% -spec xar_sw_pat_idx_binds(any(), integer(), string(), any(), any(), any()) -> any().
xar_sw_pat_idx_binds(Pats, Idx, Access, Env, Stbl, Acc) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> Acc;
        false ->
            xar_sw_pat_idx_binds(
                al_cdr(Pats),
                al_wrap((Idx + 1)),
                Access,
                Env,
                Stbl,
                xar_sw_pat_binds(al_car(Pats), (Access ++ "[" ++ al_str(Idx) ++ "]"), Env, Stbl, Acc)
            )
    end.

%% Collect named struct field bindings for fallback struct patterns in Swift.
% local
% -spec xar_sw_pat_field_binds(any(), any(), string(), any(), any(), any()) -> any().
xar_sw_pat_field_binds(Fields, Pats, Access, Env, Stbl, Acc) ->
    case ((not (is_list(Fields) andalso Fields =/= [])) orelse (not (is_list(Pats) andalso Pats =/= []))) of
        true -> Acc;
        false ->
            Fnm = xar_sw_member_ident(al_str(al_car(Fields)), xar_env_kw(Env)),
            xar_sw_pat_field_binds(
                al_cdr(Fields),
                al_cdr(Pats),
                Access,
                Env,
                Stbl,
                xar_sw_pat_binds(al_car(Pats), (Access ++ "." ++ Fnm), Env, Stbl, Acc)
            )
    end.

%% Emit Swift `let` statements for collected fallback pattern bindings.
% local
% -spec xar_sw_emit_pat_binds(any(), integer(), any(), any()) -> any().
xar_sw_emit_pat_binds(Bnds, Lvl, Env, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, Env, bytes_concat(lists:reverse(Acc))};
        false ->
            {values, Nm, Env2} = xar_sw_env_alloc_wild(al_car(al_car(Bnds)), Env),
            Line = (xar_sw_indent(Lvl) ++ "let " ++ Nm ++ " = " ++ al_cdr(al_car(Bnds)) ++ "\n"),
            xar_sw_emit_pat_binds(al_cdr(Bnds), Lvl, Env2, al_cons(Line, Acc))
    end.

%% Map pattern variable symbols directly to their access expressions inside a Swift fallback `:when` guard.
% local
xar_sw_guard_env(Bnds, Env) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> Env;
        false ->
            Sym = al_car(al_car(Bnds)),
            Ax = al_cdr(al_car(Bnds)),
            Rm = al_put(xar_env_rmap(Env), al_str(Sym), Ax),
            xar_sw_guard_env(
                al_cdr(Bnds),
                al_vec([
                    Rm,
                    xar_env_used(Env),
                    xar_env_kw(Env),
                    xar_env_curmod(Env),
                    xar_env_aliases(Env),
                    xar_env_unqual(Env)
                ])
            )
    end.

%% Check whether any pattern in `pats` binds a variable in Swift fallback matching.
% local
% -spec xar_sw_pats_any_bind_p(any(), any(), any()) -> boolean().
xar_sw_pats_any_bind_p(Pats, Env, Stbl) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> nil;
        false -> case al_truthy(xar_sw_pat_has_bind_p(al_car(Pats), Env, Stbl)) of
            true -> true;
            false -> xar_sw_pats_any_bind_p(al_cdr(Pats), Env, Stbl)
        end
    end.

%% Return true when a Swift fallback pattern binds at least one variable (excluding wildcards, literals, and ADT constructors).
% local
% -spec xar_sw_pat_has_bind_p(any(), any(), any()) -> boolean().
xar_sw_pat_has_bind_p(Pat, Env, Stbl) ->
    case is_atom(Pat) of
        true -> Nm = al_str(Pat),
        ((not (Nm =:= "_")) andalso
            (not (Nm =:= "nil")) andalso
            (not (Nm =:= "t")) andalso
            al_null(xar_sw_prescan_lookup("__sw_adts", Nm, Env, Stbl)));
        false -> case (not (is_list(Pat) andalso Pat =/= [])) of
            true -> nil;
            false -> case (is_atom(al_car(Pat)) andalso (al_car(Pat) =:= quote)) of
                true -> nil;
                false -> xar_sw_pats_any_bind_p(al_cdr(Pat), Env, Stbl)
            end
        end
    end.

%% Flatten expanded alternatives of a binding `(or ...)` pattern for Swift fallback matching.
% local
xar_sw_expand_or_alts(Alts, Env, Stbl, Acc) ->
    case (not (is_list(Alts) andalso Alts =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xar_sw_expand_or_alts(
                al_cdr(Alts),
                Env,
                Stbl,
                xar_rev_prepend(xar_sw_expand_binding_or_pat(al_car(Alts), Env, Stbl), Acc)
            )
    end.

%% Prepend reversed elements of `xs` onto `acc` for tail-safe list concatenation.
% local
xar_rev_prepend(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xar_rev_prepend(al_cdr(Xs), al_cons(al_car(Xs), Acc))
    end.

%% Form `(cons h tc)` combinations across `tail-combos` for one head pattern `h`.
% local
xar_sw_pat_prod_one(H, TailCombos, Acc) ->
    case (TailCombos =:= nil orelse TailCombos =:= []) of
        true -> Acc;
        false -> xar_sw_pat_prod_one(H, al_cdr(TailCombos), al_cons(al_cons(H, al_car(TailCombos)), Acc))
    end.

%% Compute the Cartesian product of head pattern choices and tail argument combinations.
% local
xar_sw_pat_product(Heads, TailCombos, Acc) ->
    case (Heads =:= nil orelse Heads =:= []) of
        true -> lists:reverse(Acc);
        false -> xar_sw_pat_product(al_cdr(Heads), TailCombos, xar_sw_pat_prod_one(al_car(Heads), TailCombos, Acc))
    end.

%% Expand each sub-pattern of a compound pattern into argument-list combinations.
% local
xar_sw_expand_pat_args(Args, Env, Stbl) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> [nil];
        false ->
            Hs = xar_sw_expand_binding_or_pat(al_car(Args), Env, Stbl),
            Tcs = xar_sw_expand_pat_args(al_cdr(Args), Env, Stbl),
            case ((is_list(Hs) andalso Hs =/= []) andalso
                al_null(al_cdr(Hs)) andalso
                (is_list(Tcs) andalso Tcs =/= []) andalso
                al_null(al_cdr(Tcs))) of
                true -> [al_cons(al_car(Hs), al_car(Tcs))];
                false -> xar_sw_pat_product(Hs, Tcs, nil)
            end
    end.

%% Expand binding `(or ...)` patterns into per-alternative patterns while keeping non-binding `or` compact.
% local
xar_sw_expand_binding_or_pat(Pat, Env, Stbl) ->
    case ((not (is_list(Pat) andalso Pat =/= [])) orelse
        (not is_atom(al_car(Pat))) orelse
        (al_car(Pat) =:= quote)) of
        true -> [Pat];
        false -> case (al_car(Pat) =:= 'or') of
            true -> case al_truthy(xar_sw_pats_any_bind_p(al_cdr(Pat), Env, Stbl)) of
                true -> xar_sw_expand_or_alts(al_cdr(Pat), Env, Stbl, nil);
                false -> [Pat]
            end;
            false -> case (not al_truthy(xar_sw_pats_any_bind_p(al_cdr(Pat), Env, Stbl))) of
                true -> [Pat];
                false -> Combos = xar_sw_expand_pat_args(al_cdr(Pat), Env, Stbl),
                case ((is_list(Combos) andalso Combos =/= []) andalso al_null(al_cdr(Combos))) of
                    true -> [Pat];
                    false -> xar_map_list(Combos, fun(As) -> al_cons(al_car(Pat), As) end)
                end
            end
        end
    end.

%% Prepend `(cons p tail)` for each expanded pattern `p` onto reversed clause accumulator `acc`.
% local
xar_sw_prepend_expanded(Pats, Tail, Acc) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> Acc;
        false -> xar_sw_prepend_expanded(al_cdr(Pats), Tail, al_cons(al_cons(al_car(Pats), Tail), Acc))
    end.

%% Expand Swift fallback match clauses containing binding `(or ...)` patterns into per-alternative clauses.
% local
xar_sw_expand_match_clauses(Clauses, Env, Stbl, Acc) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Cl = al_car(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_sw_expand_match_clauses(al_cdr(Clauses), Env, Stbl, al_cons(Cl, Acc));
                false ->
                    Pats = xar_sw_expand_binding_or_pat(al_car(Cl), Env, Stbl),
                    xar_sw_expand_match_clauses(
                        al_cdr(Clauses),
                        Env,
                        Stbl,
                        xar_sw_prepend_expanded(Pats, al_cdr(Cl), Acc)
                    )
            end
    end.

%% Emit `if`/`else if`/`else` fallback clauses for non-switch `(match ...)` forms in Swift.
% local
% -spec xar_sw_render_match_if_clauses(string(), any(), string(), integer(), any(), any(), boolean(), any()) -> string().
xar_sw_render_match_if_clauses(Scrut, Clauses, Mode, Lvl, Env, Stbl, First, Acc) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true ->
            Pad = xar_sw_indent(Lvl),
            case (Mode =:= "void") of
                true ->
                    bytes_concat(
                        lists:reverse(case al_truthy(First) of
                            true -> Acc;
                            false -> al_cons((Pad ++ "}\n"), Acc)
                        end)
                    );
                false ->
                    Tail = case al_truthy(First) of
                        true -> xar_sw_emit_pass(Mode, Lvl);
                        false -> (Pad ++ "} else {\n" ++ xar_sw_emit_pass(Mode, al_wrap((Lvl + 1))) ++ Pad ++ "}\n")
                    end,
                    bytes_concat(lists:reverse(al_cons(Tail, Acc)))
            end;
        false ->
            {values, Pat, HasG, Guard, RawBody} = xar_split_match_clause(al_car(Clauses)),
            Body = case (RawBody =:= nil orelse RawBody =:= []) of
                true -> [nil];
                false -> RawBody
            end,
            Pad_1 = xar_sw_indent(Lvl),
            IsWild = (Pat =:= '_'),
            CondBase = case al_truthy(IsWild) of
                true -> "true";
                false -> xar_sw_pat_cond(Pat, Scrut, Env, Stbl)
            end,
            Bnds = case al_truthy(IsWild) of
                true -> nil;
                false -> lists:reverse(xar_sw_pat_binds(Pat, Scrut, Env, Stbl, nil))
            end,
            IsElse = ((not al_truthy(HasG)) andalso (CondBase =:= "true")),
            case (al_truthy(First) andalso al_truthy(IsElse)) of
                true -> {values, Env2, Bs} = xar_sw_emit_pat_binds(Bnds, Lvl, Env, nil),
                bytes_concat(lists:reverse([xar_sw_render_stmts(Body, Mode, Lvl, Env2, Stbl, nil) | al_cons(Bs, Acc)]));
                false -> case al_truthy(IsElse) of
                    true -> {values, Env2_1, Bs_1} = xar_sw_emit_pat_binds(Bnds, al_wrap((Lvl + 1)), Env, nil),
                    Bstr = xar_sw_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env2_1, Stbl, nil),
                    bytes_concat(lists:reverse([(Pad_1 ++ "}\n") | [Bstr | [Bs_1 | al_cons((Pad_1 ++ "} else {\n"), Acc)]]]));
                    false -> Genv = case al_truthy(HasG) of
                        true -> xar_sw_guard_env(Bnds, Env);
                        false -> Env
                    end,
                    Gstr = case al_truthy(HasG) of
                        true -> xar_sw_render_cond(Guard, Genv, Stbl);
                        false -> nil
                    end,
                    Cfull = case (not al_truthy(HasG)) of
                        true -> CondBase;
                        false -> case (CondBase =:= "true") of
                            true -> Gstr;
                            false -> (CondBase ++ " && " ++ Gstr)
                        end
                    end,
                    Hdr = (Pad_1 ++ case al_truthy(First) of
    true -> "if ";
    false -> "} else if "
end ++ Cfull ++ " {\n"),
                    {values, Env2_2, Bs_2} = xar_sw_emit_pat_binds(Bnds, al_wrap((Lvl + 1)), Env, nil),
                    Bstr_1 = xar_sw_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env2_2, Stbl, nil),
                    xar_sw_render_match_if_clauses(
                        Scrut,
                        al_cdr(Clauses),
                        Mode,
                        Lvl,
                        Env,
                        Stbl,
                        nil,
                        [Bstr_1 | [Bs_2 | al_cons(Hdr, Acc)]]
                    )
                end
            end
    end.

%% Render `(match scrut ...)` in Swift as native `switch` when compatible or `if`/`else if` fallback otherwise.
% local
% -spec xar_sw_render_match_stmt(any(), any(), string(), integer(), any(), any()) -> string().
xar_sw_render_match_stmt(Scrut, Clauses, Mode, Lvl, Env, Stbl) ->
    Pad = xar_sw_indent(Lvl),
    Sstr = xar_indent_cont(xar_sw_render_expr(Scrut, Env, Stbl), Pad),
    IsAdt = xar_match_adt_in_p(Clauses, Env, Stbl),
    case al_truthy(xar_sw_switch_clauses_p(Clauses, Env, Stbl)) of
        true ->
            IsExh = case al_truthy(IsAdt) of true -> xar_sw_adt_exhaustive_p(Clauses, Env, Stbl); false -> nil end,
            (Pad ++ "switch " ++ Sstr ++ " {\n" ++ xar_sw_render_match_switch_clauses(Clauses, Mode, Lvl, Env, Stbl, IsAdt, IsExh, nil, nil) ++ Pad ++ "}\n");
        false ->
            Cls2 = xar_sw_expand_match_clauses(Clauses, Env, Stbl, nil),
            {values, Mv, Env2} = xar_sw_env_alloc('__match', Env),
            (Pad ++ "let " ++ Mv ++ " = " ++ Sstr ++ "\n" ++ xar_sw_render_match_if_clauses(Mv, Cls2, Mode, Lvl, Env2, Stbl, true, nil))
    end.

%% Render `(recv-match ...)` in Swift via `alRecv()` / `alRecvTimeout(...)` followed by pattern matching.
% local
% -spec xar_sw_render_recv_match_stmt(any(), string(), integer(), any(), any()) -> string().
xar_sw_render_recv_match_stmt(Clauses, Mode, Lvl, Env, Stbl) ->
    {values, Pcls, HasAfter, ToE, Abody} = xar_split_recv_clauses(Clauses, nil),
    Pad = xar_sw_indent(Lvl),
    case (not al_truthy(HasAfter)) of
        true ->
            {values, Mv, Env2} = xar_sw_env_alloc('__msg', Env),
            (Pad ++ "let " ++ Mv ++ " = alRecv() // recv-match\n" ++ case (Pcls =:= nil orelse Pcls =:= []) of
    true -> xar_sw_emit_pass(Mode, Lvl);
    false -> xar_sw_render_match_stmt(al_sym(Mv), Pcls, Mode, Lvl, Env2, Stbl)
end);
        false ->
            {values, Mv_1, Env2_1} = xar_sw_env_alloc('__msg', Env),
            Tstr = xar_sw_render_expr(ToE, Env, Stbl),
            Astr = xar_sw_render_stmts(Abody, Mode, al_wrap((Lvl + 1)), Env2_1, Stbl, nil),
            Mstr = case (Pcls =:= nil orelse Pcls =:= []) of
                true -> xar_sw_emit_pass(Mode, al_wrap((Lvl + 1)));
                false -> xar_sw_render_match_stmt(al_sym(Mv_1), Pcls, Mode, al_wrap((Lvl + 1)), Env2_1, Stbl)
            end,
            (Pad ++ "let " ++ Mv_1 ++ " = alRecvTimeout(" ++ Tstr ++ ") // recv-match\n" ++ Pad ++ "if " ++ Mv_1 ++ " == nil {\n" ++ Astr ++ Pad ++ "} else {\n" ++ Mstr ++ Pad ++ "}\n")
    end.

%% Render a single tail or void Swift statement form.
% local
% -spec xar_sw_render_one_stmt(any(), string(), integer(), any(), any(), any()) -> string().
xar_sw_render_one_stmt(Cur, Mode, Lvl, Env, Stbl, Acc) ->
    case (not ((is_list(Cur) andalso Cur =/= []) andalso is_atom(al_car(Cur)))) of
        true -> bytes_concat(lists:reverse(al_cons(xar_sw_emit_ret_str(xar_sw_render_expr(Cur, Env, Stbl), Mode, Lvl), Acc)));
        false ->
            Hn = al_str(al_car(Cur)),
            Args = al_cdr(Cur),
            case (Hn =:= "progn") of
                true -> case (Args =:= nil orelse Args =:= []) of
                    true -> bytes_concat(lists:reverse(al_cons(xar_sw_emit_pass(Mode, Lvl), Acc)));
                    false -> xar_sw_render_stmts(Args, Mode, Lvl, Env, Stbl, Acc)
                end;
                false -> case (Hn =:= "with-arena") of
                    true -> Pad = xar_sw_indent(Lvl),
                    bytes_concat(
                        lists:reverse(al_cons((Pad ++ "// with-arena\n" ++ xar_sw_render_stmts(
                            case (Args =:= nil orelse Args =:= []) of
                                true -> [nil];
                                false -> Args
                            end,
                            Mode,
                            Lvl,
                            Env,
                            Stbl,
                            nil
                        )), Acc))
                    );
                    false -> case al_truthy(xar_str_eq2(Hn, "let", "par-let")) of
                        true -> case (not (is_list(Args) andalso Args =/= [])) of
                            true -> bytes_concat(lists:reverse(al_cons(xar_sw_emit_pass(Mode, Lvl), Acc)));
                            false ->
                                Bnds = al_car(Args),
                                Body = case al_null(al_cdr(Args)) of
                                    true -> [nil];
                                    false -> al_cdr(Args)
                                end,
                                case (not al_truthy(xar_proper_list_p(Bnds))) of
                                    true -> xar_sw_render_stmts(Body, Mode, Lvl, Env, Stbl, Acc);
                                    false ->
                                        {values, Pbnds, Env2, Stbl2} = xar_sw_let_prep_loop(Bnds, Body, Env, Env, Stbl, nil),
                                        Cmt = case (Hn =:= "par-let") of
                                            true -> (xar_sw_indent(Lvl) ++ "// par-let\n");
                                            false -> ""
                                        end,
                                        Bstr = (Cmt ++ xar_sw_emit_let_bnds(Pbnds, Lvl, nil)),
                                        xar_sw_render_stmts(Body, Mode, Lvl, Env2, Stbl2, al_cons(Bstr, Acc))
                                end
                        end;
                        false -> case (Hn =:= "let*") of
                            true -> case (not (is_list(Args) andalso Args =/= [])) of
                                true -> bytes_concat(lists:reverse(al_cons(xar_sw_emit_pass(Mode, Lvl), Acc)));
                                false ->
                                    Bnds_1 = al_car(Args),
                                    Body_1 = case al_null(al_cdr(Args)) of
                                        true -> [nil];
                                        false -> al_cdr(Args)
                                    end,
                                    case (not al_truthy(xar_proper_list_p(Bnds_1))) of
                                        true -> xar_sw_render_stmts(Body_1, Mode, Lvl, Env, Stbl, Acc);
                                        false ->
                                            {values, Env2_1, Stbl2_1, Bstr_1} = xar_sw_letstar_emit_loop(Bnds_1, Body_1, Lvl, Env, Stbl, nil),
                                            xar_sw_render_stmts(Body_1, Mode, Lvl, Env2_1, Stbl2_1, al_cons(Bstr_1, Acc))
                                    end
                            end;
                            false -> case al_truthy(xar_str_eq2(Hn, "mv-let", "bind")) of
                                true -> case (not ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args)))) of
                                    true -> bytes_concat(lists:reverse(al_cons(xar_sw_emit_pass(Mode, Lvl), Acc)));
                                    false ->
                                        Body_2 = case al_null(al_cdr(al_cdr(Args))) of
                                            true -> [nil];
                                            false -> al_cdr(al_cdr(Args))
                                        end,
                                        {values, Env2_2, Bstr_2} = xar_sw_emit_mvlet(al_car(Args), al_car(al_cdr(Args)), Body_2, Lvl, Env, Stbl),
                                        xar_sw_render_stmts(Body_2, Mode, Lvl, Env2_2, Stbl, al_cons(Bstr_2, Acc))
                                end;
                                false -> case ((Hn =:= "if") andalso (xar_proper_list_len(Args) >= 2)) of
                                    true -> Els = case al_pairp(al_cdr(al_cdr(Args))) of
                                        true -> al_car(al_cdr(al_cdr(Args)));
                                        false -> nil
                                    end,
                                    bytes_concat(lists:reverse(al_cons(xar_sw_render_if_chain(al_car(Args), al_car(al_cdr(Args)), Els, Mode, Lvl, Env, Stbl, true, nil), Acc)));
                                    false -> case (Hn =:= "cond") of
                                        true -> bytes_concat(lists:reverse(al_cons(xar_sw_render_cond_chain(Args, Mode, Lvl, Env, Stbl, true, nil), Acc)));
                                        false -> case (Hn =:= "->>") of
                                            true -> xar_sw_render_stmts([xar_desugar_thread(Args, Env)], Mode, Lvl, Env, Stbl, Acc);
                                            false -> case (Hn =:= "case") of
                                                true -> case (not (is_list(Args) andalso Args =/= [])) of
                                                    true -> bytes_concat(lists:reverse(al_cons(xar_sw_emit_pass(Mode, Lvl), Acc)));
                                                    false -> bytes_concat(lists:reverse(al_cons(xar_sw_render_case_stmt(al_car(Args), al_cdr(Args), Mode, Lvl, Env, Stbl), Acc)))
                                                end;
                                                false -> case (Hn =:= "match") of
                                                    true -> case (not (is_list(Args) andalso Args =/= [])) of
                                                        true -> bytes_concat(lists:reverse(al_cons(xar_sw_emit_pass(Mode, Lvl), Acc)));
                                                        false -> bytes_concat(lists:reverse(al_cons(xar_sw_render_match_stmt(al_car(Args), al_cdr(Args), Mode, Lvl, Env, Stbl), Acc)))
                                                    end;
                                                    false -> case (Hn =:= "recv-match") of
                                                        true -> bytes_concat(lists:reverse(al_cons(xar_sw_render_recv_match_stmt(Args, Mode, Lvl, Env, Stbl), Acc)));
                                                        false -> case (Hn =:= "error") of
                                                            true -> Vals = xar_sw_render_expr_list(Args, Env, Stbl, nil),
                                                            bytes_concat(lists:reverse(al_cons((xar_sw_indent(Lvl) ++ "fatalError(" ++ al_list_head_or(Vals, "\"error\"") ++ ")\n"), Acc)));
                                                            false -> case (Hn =:= "setq") of
                                                                true -> case (not ((xar_proper_list_len(Args) =:= 2) andalso is_atom(al_car(Args)))) of
                                                                    true -> bytes_concat(lists:reverse(al_cons(xar_sw_emit_pass(Mode, Lvl), Acc)));
                                                                    false ->
                                                                        Pad_1 = xar_sw_indent(Lvl),
                                                                        Vnm = xar_sw_env_lookup(al_str(al_car(Args)), Env, Stbl),
                                                                        Val = xar_indent_cont(xar_sw_render_expr(al_car(al_cdr(Args)), Env, Stbl), Pad_1),
                                                                        Tail = case (Mode =:= "void") of
                                                                            true -> "";
                                                                            false -> (Pad_1 ++ "return " ++ Vnm ++ "\n")
                                                                        end,
                                                                        bytes_concat(lists:reverse(al_cons((Pad_1 ++ Vnm ++ " = " ++ Val ++ "\n" ++ Tail), Acc)))
                                                                end;
                                                                false -> case (Hn =:= "while") of
                                                                    true -> case (not (is_list(Args) andalso Args =/= [])) of
                                                                        true -> bytes_concat(lists:reverse(al_cons(xar_sw_emit_pass(Mode, Lvl), Acc)));
                                                                        false ->
                                                                            Pad_2 = xar_sw_indent(Lvl),
                                                                            Cstr = xar_indent_cont(xar_sw_render_cond(al_car(Args), Env, Stbl), Pad_2),
                                                                            Bstr_3 = xar_sw_render_stmts(al_cdr(Args), "void", al_wrap((Lvl + 1)), Env, Stbl, nil),
                                                                            Tail_1 = case (Mode =:= "void") of
                                                                                true -> "";
                                                                                false -> xar_sw_emit_ret_str("nil", Mode, Lvl)
                                                                            end,
                                                                            bytes_concat(lists:reverse(al_cons((Pad_2 ++ "while " ++ Cstr ++ " {\n" ++ Bstr_3 ++ Pad_2 ++ "}\n" ++ Tail_1), Acc)))
                                                                    end;
                                                                    false -> bytes_concat(lists:reverse(al_cons(xar_sw_emit_ret_str(xar_sw_render_expr(Cur, Env, Stbl), Mode, Lvl), Acc)))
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

%% Render a sequence of Alien body forms into Swift statements in return or void mode.
% -spec xar_sw_render_stmts(any(), string(), integer(), any(), any(), any()) -> string().
xar_sw_render_stmts(Stmts, Mode, Lvl, Env, Stbl, Acc) ->
    case (not (is_list(Stmts) andalso Stmts =/= [])) of
        true -> bytes_concat(lists:reverse(al_cons(xar_sw_emit_pass(Mode, Lvl), Acc)));
        false ->
            Cur = al_car(Stmts),
            Rem = al_cdr(Stmts),
            case (is_list(Rem) andalso Rem =/= []) of
                true ->
                    S1 = xar_sw_render_one_stmt(Cur, "void", Lvl, Env, Stbl, nil),
                    xar_sw_render_stmts(Rem, Mode, Lvl, Env, Stbl, al_cons(S1, Acc));
                false -> xar_sw_render_one_stmt(Cur, Mode, Lvl, Env, Stbl, Acc)
            end
    end.

%% Bind function/closure parameters into Swift scope, collecting names, types, `&rest` flag, refinements, and `!unique`.
% local
xar_sw_bind_params_loop(Ps, IsMacro, Env, Stbl, AccN, AccT, AccP, AccU) ->
    Kw = xar_env_kw(Env),
    case (Ps =:= nil orelse Ps =:= []) of
        true -> {values, lists:reverse(AccN), lists:reverse(AccT), nil, lists:reverse(AccP), lists:reverse(AccU), Env};
        false -> case ((is_list(Ps) andalso Ps =/= []) andalso
            is_atom(al_car(Ps)) andalso
            (string:lowercase(al_str(al_car(Ps))) =:= "&rest")) of
            true -> case al_pairp(al_cdr(Ps)) of
                true ->
                    {values, Sym, HasTy, Ty, HasPred, Pred} = xar_split_typed_param(al_car(al_cdr(Ps))),
                    {values, Nm, Env2} = xar_sw_env_alloc_wild(Sym, Env),
                    Tys = case al_truthy(HasTy) of
                        true -> xar_sw_render_type(xar_rest_elem_ty(Ty, Env, Stbl), Kw, Env, Stbl);
                        false -> "Any?"
                    end,
                    Np = case al_truthy(HasPred) of
                        true -> al_cons(Pred, AccP);
                        false -> AccP
                    end,
                    {values, lists:reverse(al_cons(Nm, AccN)), lists:reverse(al_cons(Tys, AccT)), true, lists:reverse(Np), lists:reverse(AccU), Env2};
                false -> {values, lists:reverse(AccN), lists:reverse(AccT), nil, lists:reverse(AccP), lists:reverse(AccU), Env}
            end;
            false -> case (is_list(Ps) andalso Ps =/= []) of
                true -> {values, Sym_1, HasTy_1, Ty_1, HasPred_1, Pred_1} = xar_split_typed_param(al_car(Ps)),
                {values, Nm_1, Env2_1} = xar_sw_env_alloc_wild(Sym_1, Env),
                Tys_1 = case al_truthy(HasTy_1) of
                    true -> xar_sw_render_type(xar_t21_bor_erase(Ty_1), Kw, Env, Stbl);
                    false -> "Any?"
                end,
                Np_1 = case al_truthy(HasPred_1) of
                    true -> al_cons(Pred_1, AccP);
                    false -> AccP
                end,
                Nu = case (al_truthy(HasTy_1) andalso al_truthy(xar_ty_is_unique_p(Ty_1))) of
                    true -> al_cons((Nm_1 ++ ": " ++ al_str(Ty_1)), AccU);
                    false -> AccU
                end,
                xar_sw_bind_params_loop(
                    al_cdr(Ps),
                    IsMacro,
                    Env2_1,
                    Stbl,
                    al_cons(Nm_1, AccN),
                    al_cons(Tys_1, AccT),
                    Np_1,
                    Nu
                );
                false -> case is_atom(Ps) of
                    true -> {values, Nm_2, Env2_2} = xar_sw_env_alloc_wild(Ps, Env),
                    {values, lists:reverse(al_cons(Nm_2, AccN)), lists:reverse(al_cons("Any?", AccT)), IsMacro, lists:reverse(AccP), lists:reverse(AccU), Env2_2};
                    false -> {values, lists:reverse(AccN), lists:reverse(AccT), nil, lists:reverse(AccP), lists:reverse(AccU), Env}
                end
            end
        end
    end.

%% Bind a parameter list in a fresh local used-set and merge bound names into the outer scope.
xar_sw_bind_params(Params, IsMacro, Env0, Stbl) ->
    TopUsed = xar_env_used(Env0),
    ParamEnv0 = xar_env_with_used(Env0, #{}),
    {values, Pnames, Ptypes, HasRest, Preqs, UniqPs, Env1Raw} = xar_sw_bind_params_loop(Params, IsMacro, ParamEnv0, Stbl, nil, nil, nil, nil),
    Env1 = xar_env_with_used(Env1Raw, xar_merge_used_loop(maps:keys(xar_env_used(Env1Raw)), TopUsed)),
    {values, Pnames, Ptypes, HasRest, Preqs, UniqPs, Env1}.

%% Format Swift function parameter declarations using unlabeled `_ name: Type` (or `_: Type` for wildcards and `Type...` for `&rest`).
% local
% -spec xar_sw_fmt_fn_params(any(), any(), any(), any()) -> string().
xar_sw_fmt_fn_params(Pnames, Ptypes, HasRest, Acc) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            Nm = al_car(Pnames),
            Ty = al_car(Ptypes),
            IsLast = al_null(al_cdr(Pnames)),
            Pname = case (Nm =:= "_") of
                true -> "_";
                false -> ("_ " ++ Nm)
            end,
            Entry = case (al_truthy(HasRest) andalso al_truthy(IsLast)) of
                true -> (Pname ++ ": " ++ Ty ++ "...");
                false -> (Pname ++ ": " ++ Ty)
            end,
            xar_sw_fmt_fn_params(al_cdr(Pnames), al_cdr(Ptypes), HasRest, al_cons(Entry, Acc))
    end.

%% Emit Swift `precondition(...)` checks for `requires` or `ensures` contracts at indentation `lvl`.
% local
% -spec xar_sw_render_preconds(any(), string(), integer(), any(), any(), any()) -> string().
xar_sw_render_preconds(Exprs, Kind, Lvl, Env, Stbl, Acc) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Es = xar_sw_render_cond(al_car(Exprs), Env, Stbl),
            Line = (xar_sw_indent(Lvl) ++ "precondition(" ++ Es ++ ", \"" ++ Kind ++ " contract failed\")\n"),
            xar_sw_render_preconds(al_cdr(Exprs), Kind, Lvl, Env, Stbl, al_cons(Line, Acc))
    end.

%% Emit Swift `// decreases: ...` contract notes at indentation `lvl`.
% local
% -spec xar_sw_render_contract_cmts(any(), string(), integer(), any(), any(), any()) -> string().
xar_sw_render_contract_cmts(Exprs, Kind, Lvl, Env, Stbl, Acc) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Es = xar_sanitize_comment(xar_sw_render_expr(al_car(Exprs), Env, Stbl), nil),
            Line = (xar_sw_indent(Lvl) ++ "// " ++ Kind ++ ": " ++ Es ++ "\n"),
            xar_sw_render_contract_cmts(al_cdr(Exprs), Kind, Lvl, Env, Stbl, al_cons(Line, Acc))
    end.

%% Render a Swift function body, wrapping in a `let result = ...` check block when `ensures` contracts exist.
% local
% -spec xar_sw_render_fn_body(any(), string(), string(), integer(), any(), any(), any()) -> string().
xar_sw_render_fn_body(Body, RetMode, RetAnn, Lvl, Ens, Env1, Stbl) ->
    case (Ens =:= nil orelse Ens =:= []) of
        true -> xar_sw_render_stmts(Body, RetMode, Lvl, Env1, Stbl, nil);
        false ->
            {values, ResNm, EnvEns} = xar_sw_env_alloc(result, Env1),
            Pad = xar_sw_indent(Lvl),
            ResBind = case (al_null(al_cdr(Body)) andalso (not al_truthy(xar_go_compound_form_p(al_car(Body))))) of
                true -> (Pad ++ "let " ++ ResNm ++ " = " ++ xar_sw_render_expr(al_car(Body), Env1, Stbl) ++ "\n");
                false -> (Pad ++ "let " ++ ResNm ++ ": " ++ RetAnn ++ " = {\n" ++ xar_sw_render_stmts(Body, RetMode, al_wrap((Lvl + 1)), Env1, Stbl, nil) ++ Pad ++ "}()\n")
            end,
            (ResBind ++ xar_sw_render_preconds(Ens, "ensures", Lvl, EnvEns, Stbl, nil) ++ Pad ++ "return " ++ ResNm ++ "\n")
    end.

%% Record `Bool`-typed Swift parameters in `stbl["__sw_lbools"]` so conditions test them directly without `!= nil`.
% local
xar_sw_record_bool_params(Pnames, Ptypes, Stbl) ->
    case ((Pnames =:= nil orelse Pnames =:= []) orelse (Ptypes =:= nil orelse Ptypes =:= [])) of
        true -> Stbl;
        false ->
            S1 = case (al_car(Ptypes) =:= "Bool") of
                true -> xar_sw_put_in(Stbl, "__sw_lbools", al_car(Pnames), true);
                false -> Stbl
            end,
            xar_sw_record_bool_params(al_cdr(Pnames), al_cdr(Ptypes), S1)
    end.

%% Render a `def`/`def-`/`defun`/`defmacro` form as an idiomatic Swift `func` or `private func` (or `static func` in a module).
% local
% -spec xar_sw_render_defun_env(any(), string(), integer(), boolean(), any(), any()) -> string().
xar_sw_render_defun_env(Form, KindTag, Lvl, InMod, Env0, Stbl) ->
    {values, _FnSym, FnRaw, Tparams0} = xar_split_fn_hdr(al_car(al_cdr(Form))),
    {values, TparamsAll, Evars} = xar_partition_tparams(Tparams0),
    Lenvs = xar_t12_len_tparams(Form, TparamsAll),
    Tparams = xar_t12_strip_len_tps(TparamsAll, Lenvs, nil),
    Params = al_car(al_cdr(al_cdr(Form))),
    Rest = al_cdr(al_cdr(al_cdr(Form))),
    Kw = xar_env_kw(Env0),
    Pad = xar_sw_indent(Lvl),
    FnName = xar_sw_sanitize_ident(FnRaw, Kw),
    ModCtx = xar_env_to_mod_ctx(Env0),
    {values, Tvars, Tpset0} = xar_disambig_tparams(Tparams, Kw, true),
    TpsetOwn = xar_t12_tpset_with_lens(Tpset0, Lenvs),
    Tpset = xar_t15_sk_merge_tpset(
        case (Stbl =:= nil orelse Stbl =:= []) of
            true -> nil;
            false -> maps:get("__cur_tpset", Stbl, nil)
        end,
        TpsetOwn
    ),
    Evset = case (Evars =:= nil orelse Evars =:= []) of
        true -> nil;
        false -> xar_tparam_strs_to_set(Evars, #{})
    end,
    StblTp = xar_stbl_with_evset(xar_stbl_with_tpset(Stbl, Tpset), Evset),
    Vis = case ((KindTag =:= "local") andalso al_truthy(InMod)) of
        true -> "private static ";
        false -> case (KindTag =:= "local") of
            true -> "private ";
            false -> case al_truthy(InMod) of
                true -> "static ";
                false -> ""
            end
        end
    end,
    case (not ((Params =:= nil orelse Params =:= []) orelse
        (is_list(Params) andalso Params =/= []) orelse
        is_atom(Params))) of
        true -> (Pad ++ Vis ++ "let " ++ FnName ++ " = " ++ xar_sw_render_expr(Params, Env0, Stbl) ++ "\n\n");
        false ->
            {values, TvarsAll, Wparams, Wstr, StblW} = xar_t15_sw_prep_where(xar_t15_where(al_car(al_cdr(Form))), Tvars, Params, Tpset, Env0, StblTp),
            {values, HasRet, RawRet, HasCap, CapSpec, Reqs0, Ens0, Decs, Body} = xar_split_defun_parts_ev(Rest, Evset),
            {values, RetTyExpr, HasRpred, Rpred} = case al_truthy(HasRet) of
                true -> xar_split_ret_refinement_tp(RawRet, StblW, Tpset, ModCtx);
                false -> {values, nil, nil, nil}
            end,
            {values, Pnames, Ptypes, HasRest, ParamReqs, UniqPs, Env1} = xar_sw_bind_params(Params, (KindTag =:= "macro"), Env0, StblW),
            Tdecl = case (TvarsAll =:= nil orelse TvarsAll =:= []) of
                true -> "";
                false -> ("<" ++ string_join(TvarsAll, ", ") ++ ">")
            end,
            StblM = al_put(al_put(StblW, "__sw_lbools", #{}), "__sw_muts", xar_sk_collect_muts(Body, #{})),
            StblFn = xar_stbl_with_param_tys(xar_sw_record_bool_params(Pnames, Ptypes, StblM), Params),
            Reqs = xar_append_fast(ParamReqs, Reqs0),
            Ens = case al_truthy(HasRpred) of
                true -> al_cons(Rpred, Ens0);
                false -> Ens0
            end,
            RetAnn = case al_truthy(HasRet) of
                true -> xar_sw_render_type_tp(RetTyExpr, Kw, Env1, StblFn, Tpset);
                false -> "Any?"
            end,
            RetMode = case ((RetAnn =:= "Any?") orelse (RetAnn =:= "Any")) of
                true -> "ret";
                false -> "ret-typed"
            end,
            CapS = case al_truthy(HasCap) of
                true -> xar_fmt_cap_spec(CapSpec);
                false -> case (not (Evars =:= nil orelse Evars =:= [])) of
                    true -> string_join(Evars, " ");
                    false -> nil
                end
            end,
            MCmt = case (KindTag =:= "macro") of
                true -> (Pad ++ "// macro\n");
                false -> ""
            end,
            CCmt = case (CapS =:= nil orelse CapS =:= []) of
                true -> "";
                false -> (Pad ++ "// !caps: " ++ xar_sanitize_comment(CapS, nil) ++ "\n")
            end,
            UAll = case (al_truthy(HasRet) andalso al_truthy(xar_ty_is_unique_p(RetTyExpr))) of
                true -> xar_append_fast(UniqPs, [("-> " ++ al_str(RetTyExpr))]);
                false -> UniqPs
            end,
            UCmt = case (UAll =:= nil orelse UAll =:= []) of
                true -> "";
                false -> (Pad ++ "// !unique: " ++ xar_sanitize_comment(string_join(UAll, ", "), nil) ++ "\n")
            end,
            Pstr = xar_t15_sk_join_params(Wparams, xar_sw_fmt_fn_params(Pnames, Ptypes, HasRest, nil)),
            Blvl = al_wrap((Lvl + 1)),
            (MCmt ++ CCmt ++ UCmt ++ Pad ++ Vis ++ "func " ++ FnName ++ Tdecl ++ "(" ++ Pstr ++ ") -> " ++ RetAnn ++ Wstr ++ " {\n" ++ xar_sw_render_contract_cmts(Decs, "decreases", Blvl, Env1, StblFn, nil) ++ xar_sw_render_preconds(Reqs, "requires", Blvl, Env1, StblFn, nil) ++ xar_sw_render_fn_body(Body, RetMode, RetAnn, Blvl, Ens, Env1, StblFn) ++ Pad ++ "}\n\n")
    end.

%% Format Swift `struct` field declarations (`let field: Type`) indented at `lvl`.
% local
% -spec xar_sw_struct_field_lines(any(), integer(), any(), any(), any(), any(), any()) -> string().
xar_sw_struct_field_lines(Fields, Lvl, Env, Stbl, Kw, Tpset, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            {values, Fsym, HasTy, Ty} = xar_split_typed_item(al_car(Fields)),
            Fnm = xar_sw_member_ident(al_str(Fsym), Kw),
            Fty = case al_truthy(HasTy) of
                true -> xar_sw_render_type_tp(Ty, Kw, Env, Stbl, Tpset);
                false -> "Any"
            end,
            xar_sw_struct_field_lines(
                al_cdr(Fields),
                Lvl,
                Env,
                Stbl,
                Kw,
                Tpset,
                al_cons((xar_sw_indent(Lvl) ++ "let " ++ Fnm ++ ": " ++ Fty ++ "\n"), Acc)
            )
    end.

%% Render `(struct ...)` / `(defstruct ...)` as a clean Swift `struct` declaration.
% local
% -spec xar_sw_render_struct_env(any(), integer(), any(), any()) -> string().
xar_sw_render_struct_env(Form, Lvl, Env, Stbl) ->
    {values, _Ssym, SnameRaw, Tparams} = xar_split_type_hdr(al_car(al_cdr(Form))),
    Kw = xar_env_kw(Env),
    Pad = xar_sw_indent(Lvl),
    Cname = xar_sw_lookup_pascal(SnameRaw, Env, Stbl, Kw),
    {values, Tvars, Tpset} = xar_disambig_tparams(Tparams, Kw, true),
    Tdecl = case (Tvars =:= nil orelse Tvars =:= []) of
        true -> "";
        false -> ("<" ++ string_join(Tvars, ", ") ++ ">")
    end,
    StblTp = xar_stbl_with_hdr_params(Stbl, Tpset, Tparams),
    Fields = xar_struct_fields_ctx(
        Form,
        StblTp,
        case (Tpset =:= nil orelse Tpset =:= []) of
            true -> #{};
            false -> Tpset
        end,
        xar_env_to_mod_ctx(Env)
    ),
    case (Fields =:= nil orelse Fields =:= []) of
        true -> (Pad ++ "struct " ++ Cname ++ Tdecl ++ " {}\n\n");
        false -> (Pad ++ "struct " ++ Cname ++ Tdecl ++ " {\n" ++ xar_sw_struct_field_lines(Fields, al_wrap((Lvl + 1)), Env, StblTp, Kw, Tpset, nil) ++ Pad ++ "}\n\n")
    end.

%% Test whether a type expression mentions `tlow` directly or recursively (requiring Swift `indirect enum`).
% local
% -spec xar_sw_ty_mentions_p(any(), string()) -> boolean().
xar_sw_ty_mentions_p(Ty, Tlow) ->
    case is_atom(Ty) of
        true -> {values, _B, Nm} = xar_strip_bang(string:lowercase(al_str(Ty))),
        (Nm =:= Tlow);
        false -> case (is_list(Ty) andalso Ty =/= []) of
            true -> case xar_sw_ty_mentions_p(al_car(Ty), Tlow) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xar_sw_ty_mentions_p(al_cdr(Ty), Tlow)
            end;
            false -> nil
        end
    end.

%% Test whether any variant of a `(data ...)` declaration recursively references `tlow`.
% local
% -spec xar_sw_data_recursive_p(any(), string()) -> boolean().
xar_sw_data_recursive_p(Variants, Tlow) ->
    case (not (is_list(Variants) andalso Variants =/= [])) of
        true -> nil;
        false ->
            V = al_car(Variants),
            case ((is_list(V) andalso V =/= []) andalso al_truthy(xar_sw_ty_mentions_p(al_cdr(V), Tlow))) of
                true -> true;
                false -> xar_sw_data_recursive_p(al_cdr(Variants), Tlow)
            end
    end.

%% Format the associated-value types of a Swift `enum` `case` declaration.
% local
% -spec xar_sw_enum_case_types(any(), any(), any(), any(), any(), any()) -> string().
xar_sw_enum_case_types(Fields, Env, Stbl, Kw, Tpset, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            {values, _Fs, HasTy, Ty} = xar_split_typed_item(al_car(Fields)),
            xar_sw_enum_case_types(
                al_cdr(Fields),
                Env,
                Stbl,
                Kw,
                Tpset,
                al_cons(case al_truthy(HasTy) of
                    true -> xar_sw_render_type_tp(Ty, Kw, Env, Stbl, Tpset);
                    false -> "Any"
                end, Acc)
            )
    end.

%% Render each variant of a `(data ...)` declaration as a Swift `case name(...)` line.
% local
% -spec xar_sw_render_data_cases(any(), integer(), any(), any(), any(), any(), any()) -> string().
xar_sw_render_data_cases(Variants, Lvl, Env, Stbl, Kw, Tpset, Acc) ->
    case (not (is_list(Variants) andalso Variants =/= [])) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            V = al_car(Variants),
            Vraw = case (is_list(V) andalso V =/= []) of
                true -> al_str(al_car(V));
                false -> al_str(V)
            end,
            Cname = xar_sw_member_ident(Vraw, Kw),
            Fields = case (is_list(V) andalso V =/= []) of
                true -> al_cdr(V);
                false -> nil
            end,
            Pad = xar_sw_indent(Lvl),
            Line = case (Fields =:= nil orelse Fields =:= []) of
                true -> (Pad ++ "case " ++ Cname ++ "\n");
                false -> (Pad ++ "case " ++ Cname ++ "(" ++ xar_sw_enum_case_types(Fields, Env, Stbl, Kw, Tpset, nil) ++ ")\n")
            end,
            xar_sw_render_data_cases(al_cdr(Variants), Lvl, Env, Stbl, Kw, Tpset, al_cons(Line, Acc))
    end.

%% Render `(data ...)` as an idiomatic Swift `enum` (or `indirect enum` when self-recursive).
% local
% -spec xar_sw_render_data_env(any(), integer(), any(), any()) -> string().
xar_sw_render_data_env(Form, Lvl, Env, Stbl) ->
    {values, _Tsym, TnameRaw, Tparams} = xar_split_type_hdr(al_car(al_cdr(Form))),
    Kw = xar_env_kw(Env),
    Pad = xar_sw_indent(Lvl),
    Tname = xar_sw_lookup_pascal(TnameRaw, Env, Stbl, Kw),
    Vs = al_cdr(al_cdr(Form)),
    IsRec = xar_sw_data_recursive_p(Vs, string:lowercase(TnameRaw)),
    {values, Tvars, Tpset} = xar_disambig_tparams(Tparams, Kw, true),
    Tdecl = case (Tvars =:= nil orelse Tvars =:= []) of
        true -> "";
        false -> ("<" ++ string_join(Tvars, ", ") ++ ">")
    end,
    StblTp = xar_stbl_with_hdr_params(Stbl, Tpset, Tparams),
    (Pad ++ case al_truthy(IsRec) of
    true -> "indirect enum ";
    false -> "enum "
end ++ Tname ++ Tdecl ++ " {\n" ++ xar_sw_render_data_cases(Vs, al_wrap((Lvl + 1)), Env, StblTp, Kw, Tpset, nil) ++ Pad ++ "}\n\n").

%% Render `(type Alias Target)` as a Swift `typealias`.
% local
% -spec xar_sw_render_type_alias_env(any(), integer(), any(), any()) -> string().
xar_sw_render_type_alias_env(Form, Lvl, Env, Stbl) ->
    {values, _Tsym, TnameRaw, Tparams} = xar_split_type_hdr(al_car(al_cdr(Form))),
    Kw = xar_env_kw(Env),
    Pad = xar_sw_indent(Lvl),
    Cname = xar_sw_lookup_pascal(TnameRaw, Env, Stbl, Kw),
    {values, Tvars, Tpset} = xar_disambig_tparams(Tparams, Kw, true),
    Tdecl = case (Tvars =:= nil orelse Tvars =:= []) of
        true -> "";
        false -> ("<" ++ string_join(Tvars, ", ") ++ ">")
    end,
    StblTp = xar_stbl_with_hdr_params(Stbl, Tpset, Tparams),
    Rhs = xar_sw_render_type_tp(al_car(al_cdr(al_cdr(Form))), Kw, Env, StblTp, Tpset),
    (Pad ++ "typealias " ++ Cname ++ Tdecl ++ " = " ++ Rhs ++ "\n\n").

%% Render a trait method requirement line inside a Swift `protocol`.
% local
% -spec xar_sw_trait_methods(any(), integer(), any(), any(), any(), any(), any()) -> string().
xar_sw_trait_methods(Ms, Lvl, Env, Stbl, Kw, Tpset, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            {values, Mraw, Params, HasRet, Ret} = xar_trait_method_parts(al_car(Ms)),
            {values, Pn, Pt, _Hr, _Pr, _Uq, _E2} = xar_sw_bind_params(Params, nil, Env, Stbl),
            Rty = case al_truthy(HasRet) of
                true -> xar_sw_render_type_tp(Ret, Kw, Env, Stbl, Tpset);
                false -> "Any"
            end,
            xar_sw_trait_methods(
                al_cdr(Ms),
                Lvl,
                Env,
                Stbl,
                Kw,
                Tpset,
                al_cons((xar_sw_indent(Lvl) ++ "func " ++ xar_sw_sanitize_ident(Mraw, Kw) ++ "(" ++ xar_sw_fmt_fn_params(Pn, Pt, nil, nil) ++ ") -> " ++ Rty ++ "\n"), Acc)
            )
    end.

%% Render a `(trait ...)` declaration as a Swift `protocol` (dispatching Wave-T15 traits to witness protocols).
% local
% -spec xar_sw_render_trait_env(any(), integer(), any(), any()) -> string().
xar_sw_render_trait_env(F, Lvl, Env, Stbl) ->
    case al_truthy(xar_t18b_trait_is_dyn_p(F)) of
        true -> xar_t18b_sw_dyn_trait(F, Lvl, Env, Stbl);
        false -> case al_truthy(xar_t15_trait_p(F)) of
            true -> (xar_t18b_trait_eff_comment(F, (xar_sw_indent(Lvl) ++ "// ")) ++ xar_t15_sw_render_trait(F, Lvl, Env, Stbl));
            false -> {values, Traw, Tyvar} = xar_trait_hdr(F),
            Kw = xar_env_kw(Env),
            Pad = xar_sw_indent(Lvl),
            Tname = xar_sw_lookup_pascal(Traw, Env, Stbl, Kw),
            Tpset = case (Tyvar =:= "") of
                true -> nil;
                false -> al_put(#{}, Tyvar, "Self")
            end,
            StblTp = xar_stbl_with_tpset(Stbl, Tpset),
            (xar_t18b_trait_eff_comment(F, (Pad ++ "// ")) ++ Pad ++ "protocol " ++ Tname ++ " {\n" ++ xar_sw_trait_methods(xar_trait_methods(F), al_wrap((Lvl + 1)), Env, StblTp, Kw, Tpset, nil) ++ Pad ++ "}\n\n")
        end
    end.

%% Render an `(impl ...)` block in Swift (dispatching Wave-T15 impls to concrete `enum` or generic `struct` witnesses).
% local
% -spec xar_sw_render_impl_env(any(), integer(), boolean(), any(), any()) -> string().
xar_sw_render_impl_env(F, Lvl, InMod, Env, Stbl) ->
    case al_truthy(xar_t15_impl_p(F, Env, Stbl)) of
        true -> xar_t15_sw_render_impl(F, Lvl, Env, Stbl);
        false ->
            {values, Traw, Ty} = xar_impl_hdr(F),
            Pad = xar_sw_indent(Lvl),
            Hdr = (Pad ++ "// impl (" ++ xar_sanitize_comment((Traw ++ " " ++ xar_ty_expr_label(Ty)), nil) ++ ")\n"),
            Ds = xar_impl_members(F),
            (Hdr ++ xar_sw_render_impl_bodies(Ds, Lvl, InMod, Env, Stbl, nil))
    end.

%% Render each method of an `(impl ...)` block as a Swift function.
% local
% -spec xar_sw_render_impl_bodies(any(), integer(), boolean(), any(), any(), any()) -> string().
xar_sw_render_impl_bodies(Ds, Lvl, InMod, Env, Stbl, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xar_sw_render_impl_bodies(
                al_cdr(Ds),
                Lvl,
                InMod,
                Env,
                Stbl,
                al_cons(xar_sw_render_defun_env(al_car(Ds), "pub", Lvl, InMod, Env, Stbl), Acc)
            )
    end.

%% Render an external `(import ...)` form as a Swift comment while eliding inline module imports.
% local
% -spec xar_sw_render_import(any(), integer(), any()) -> string().
xar_sw_render_import(Args, Lvl, Stbl) ->
    case ((Args =:= nil orelse Args =:= []) orelse (not is_atom(al_car(Args)))) of
        true -> "";
        false ->
            Mraw = al_str(al_car(Args)),
            Mlow = string:lowercase(Mraw),
            case al_truthy(xar_inline_mod_p(Mlow, Stbl)) of
                true -> "";
                false ->
                    {values, HasAl, Alias, HasOn, Onlys} = xar_parse_import_opts(al_cdr(Args), nil, nil, nil, nil),
                    Ap = case al_truthy(HasAl) of
                        true -> (" as " ++ al_str(Alias));
                        false -> ""
                    end,
                    Op = case (al_truthy(HasOn) andalso al_truthy(xar_proper_list_p(Onlys))) of
                        true -> (" (" ++ string_join(xar_export_names(Onlys, nil), ", ") ++ ")");
                        false -> ""
                    end,
                    (xar_sw_indent(Lvl) ++ "// import " ++ xar_sanitize_comment((Mraw ++ Ap ++ Op), nil) ++ "\n\n")
            end
    end.

%% Render an inline `(module M ...)` block as a Swift `enum ModName { ... }` namespace.
% local
% -spec xar_sw_render_module_env(any(), integer(), any(), any(), any(), any(), any()) -> string().
xar_sw_render_module_env(Form, Lvl, Env, Stbl, Annotate, Docmap, DocPfx) ->
    Mname = al_str(al_car(al_cdr(Form))),
    Mlow = string:lowercase(Mname),
    Kw = xar_env_kw(Env),
    Pad = xar_sw_indent(Lvl),
    Ns = xar_sw_mod_ns(Mlow, Kw),
    Body = al_cdr(al_cdr(Form)),
    Menv0 = xar_env_with_mod(xar_env_with_used(xar_sw_env_empty(Stbl), xar_env_used(Env)), Mlow, #{}, #{}),
    Menv = xar_sw_env_seed_top_defs(Body, Menv0, Stbl),
    Bstr = xar_sw_render_top_loop(Body, Stbl, Annotate, Menv, Docmap, DocPfx, al_wrap((Lvl + 1)), true, 0, nil),
    (Pad ++ "enum " ++ Ns ++ " {\n" ++ Bstr ++ Pad ++ "}\n\n").

%% Dispatch a top-level or module form to its Swift declaration renderer.
% local
% -spec xar_sw_render_top_form(any(), integer(), boolean(), any(), any(), any(), any(), any(), any()) -> string().
xar_sw_render_top_form(F, Lvl, InMod, Env, Stbl, Annotate, Docmap, DocPfx, Idx) ->
    case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
        true ->
            Hn = al_str(al_car(F)),
            Flen = xar_proper_list_len(F),
            Pad = xar_sw_indent(Lvl),
            case ((Flen >= 3) andalso
                ((((Hn =:= "defun") orelse (Hn =:= "defun-local") orelse (Hn =:= "def") orelse (Hn =:= "def-")) andalso
                        al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) orelse
                    ((Hn =:= "defmacro") andalso is_atom(al_car(al_cdr(F)))))) of
                true -> Ktag = case al_truthy(xar_str_eq2(Hn, "defun-local", "def-")) of
                    true -> "local";
                    false -> case (Hn =:= "defmacro") of
                        true -> "macro";
                        false -> "pub"
                    end
                end,
                xar_sw_render_defun_env(F, Ktag, Lvl, InMod, Env, Stbl);
                false -> case (al_truthy(xar_str_eq2(Hn, "defstruct", "struct")) andalso
                    (Flen >= 2) andalso
                    (is_atom(al_car(al_cdr(F))) orelse
                        (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                    true -> xar_sw_render_struct_env(F, Lvl, Env, Stbl);
                    false -> case ((Hn =:= "data") andalso
                        (Flen >= 2) andalso
                        (is_atom(al_car(al_cdr(F))) orelse
                            (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                        true -> xar_sw_render_data_env(F, Lvl, Env, Stbl);
                        false -> case ((Hn =:= "type") andalso
                            (Flen >= 3) andalso
                            (is_atom(al_car(al_cdr(F))) orelse
                                (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                            true -> xar_sw_render_type_alias_env(F, Lvl, Env, Stbl);
                            false -> case al_truthy(xar_t21a_newtype_form_p(F)) of
                                true -> xar_t21a_render_sw_decl(F, Lvl, Env, Stbl);
                                false -> case ((Hn =:= "defvar") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                                    true -> Vnm = xar_sw_sanitize_ident(al_str(al_car(al_cdr(F))), xar_env_kw(Env)),
                                    Vval = case (Flen >= 3) of
                                        true -> xar_sw_render_expr(al_car(al_cdr(al_cdr(F))), Env, Stbl);
                                        false -> "nil"
                                    end,
                                    (Pad ++ case al_truthy(InMod) of
    true -> "static ";
    false -> ""
end ++ "var " ++ Vnm ++ " = " ++ Vval ++ "\n\n");
                                    false -> case (Hn =:= "export") of
                                        true -> (Pad ++ "// export: " ++ xar_sanitize_comment(string_join(xar_export_names(al_cdr(F), nil), ", "), nil) ++ "\n\n");
                                        false -> case (Hn =:= "extern-c") of
                                            true -> xar_sw_indent_block(xar_render_extern_c(F, Env, "swift"), Pad);
                                            false -> case (Hn =:= "export-c") of
                                                true -> xar_sw_indent_block(xar_render_export_c(F, Env, "swift"), Pad);
                                                false -> case (Hn =:= "import") of
                                                    true -> xar_sw_render_import(al_cdr(F), Lvl, Stbl);
                                                    false -> case ((Hn =:= "module") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                                                        true -> Cpfx = case (DocPfx =:= "t:") of
                                                            true -> ("m:" ++ al_str(Idx) ++ ":");
                                                            false -> ""
                                                        end,
                                                        xar_sw_render_module_env(F, Lvl, Env, Stbl, Annotate, Docmap, Cpfx);
                                                        false -> case al_truthy(xar_trait_form_p(F)) of
                                                            true -> xar_sw_render_trait_env(F, Lvl, Env, Stbl);
                                                            false -> case al_truthy(xar_impl_form_p(F)) of
                                                                true -> xar_sw_render_impl_env(F, Lvl, InMod, Env, Stbl);
                                                                false -> xar_sw_render_bare_top(F, Lvl, InMod, Idx, Env, Stbl)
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
            end;
        false -> xar_sw_render_bare_top(F, Lvl, InMod, Idx, Env, Stbl)
    end.

%% Emit a bare top-level or module-level expression in Swift, wrapping inside `private static func` when inside a module enum.
% local
% -spec xar_sw_render_bare_top(any(), integer(), boolean(), integer(), any(), any()) -> string().
xar_sw_render_bare_top(F, Lvl, InMod, Idx, Env, Stbl) ->
    case al_truthy(InMod) of
        true ->
            Pad = xar_sw_indent(Lvl),
            (Pad ++ "private static func alInit" ++ al_str(Idx) ++ "() {\n" ++ xar_sw_render_stmts([F], "void", al_wrap((Lvl + 1)), Env, Stbl, nil) ++ Pad ++ "}\n\n");
        false -> xar_sw_render_stmts([F], "void", Lvl, Env, Stbl, nil)
    end.

%% Indent each line of a docblock or annotation comment block by `pad` when rendering inside a Swift module enum.
% local
% -spec xar_sw_indent_block(string(), string()) -> string().
xar_sw_indent_block(S, Pad) ->
    case ((al_len(S) =:= 0) orelse (al_len(Pad) =:= 0)) of
        true -> S;
        false ->
            (Pad ++ xar_indent_cont(
    case (al_at(S, al_wrap((al_len(S) - 1))) =:= 10) of
        true -> al_sub(S, 0, al_wrap((al_len(S) - 1)));
        false -> S
    end,
    Pad
) ++ "\n")
    end.

%% Walk top-level or module forms in order, applying imports and prepending docblocks and optional `--annotate` lines.
% local
% -spec xar_sw_render_top_loop(any(), any(), any(), any(), any(), any(), integer(), boolean(), integer(), any()) -> string().
xar_sw_render_top_loop(Forms, Stbl, Annotate, Env, Docmap, DocPfx, Lvl, InMod, Idx, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            F = al_car(Forms),
            IsImp = ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (al_str(al_car(F)) =:= "import")),
            Env2 = case al_truthy(IsImp) of
                true -> xar_sw_env_apply_import(Env, F, Stbl);
                false -> Env
            end,
            Code = xar_sw_render_top_form(F, Lvl, InMod, Env, Stbl, Annotate, Docmap, DocPfx, Idx),
            case (al_truthy(IsImp) andalso (al_len(Code) =:= 0)) of
                true ->
                    xar_sw_render_top_loop(
                        al_cdr(Forms),
                        Stbl,
                        Annotate,
                        Env2,
                        Docmap,
                        DocPfx,
                        Lvl,
                        InMod,
                        al_wrap((Idx + 1)),
                        Acc
                    );
                false ->
                    Pad = xar_sw_indent(Lvl),
                    Ann = case al_truthy(Annotate) of
                        true -> xar_sw_indent_block(xar_annotate_line(F, "swift"), Pad);
                        false -> ""
                    end,
                    Doc = xar_sw_indent_block(xar_render_docblock_for(F, Docmap, DocPfx, Idx, "swift"), Pad),
                    xar_sw_render_top_loop(
                        al_cdr(Forms),
                        Stbl,
                        Annotate,
                        Env2,
                        Docmap,
                        DocPfx,
                        Lvl,
                        InMod,
                        al_wrap((Idx + 1)),
                        [Code | [Doc | al_cons(Ann, Acc)]]
                    )
            end
    end.

%% Insert `key -> val` into nested prescan table `stbl[tbl]`.
% local
% -spec xar_sw_put_in(any(), string(), string(), any()) -> any().
xar_sw_put_in(Stbl, Tbl, Key, Val) ->
    M0 = maps:get(Tbl, Stbl, nil),
    al_put(Stbl, Tbl, al_put(case (M0 =:= nil orelse M0 =:= []) of
    true -> #{};
    false -> M0
end, Key, Val)).

%% Collect rendered Swift member field names from a struct field list.
% local
xar_sw_collect_field_names(Fields, Kw, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            {values, Fsym, _Ht, _Ty} = xar_split_typed_item(al_car(Fields)),
            xar_sw_collect_field_names(al_cdr(Fields), Kw, al_cons(xar_sw_member_ident(al_str(Fsym), Kw), Acc))
    end.

%% Register Swift `<struct>-<field>` accessors and `<struct>-with-<field>` updaters in `stbl`.
% local
% -spec xar_sw_prescan_struct_fields(any(), string(), string(), any(), any(), any(), any()) -> any().
xar_sw_prescan_struct_fields(ModPfx, Slow, Sname, AllFnms, Fields, Kw, Stbl) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> Stbl;
        false ->
            {values, Fsym, _Ht, _Ty} = xar_split_typed_item(al_car(Fields)),
            Flow = string:lowercase(al_str(Fsym)),
            Fnm = xar_sw_member_ident(al_str(Fsym), Kw),
            Akey = case (ModPfx =:= nil orelse ModPfx =:= []) of
                true -> (Slow ++ "-" ++ Flow);
                false -> (ModPfx ++ "/" ++ Slow ++ "-" ++ Flow)
            end,
            Ukey = case (ModPfx =:= nil orelse ModPfx =:= []) of
                true -> (Slow ++ "-with-" ++ Flow);
                false -> (ModPfx ++ "/" ++ Slow ++ "-with-" ++ Flow)
            end,
            S1 = xar_sw_put_in(Stbl, "__sw_accs", Akey, Fnm),
            S2 = xar_sw_put_in(S1, "__sw_upds", Ukey, al_vec([ModPfx, Sname, AllFnms, Fnm])),
            xar_sw_prescan_struct_fields(ModPfx, Slow, Sname, AllFnms, al_cdr(Fields), Kw, S2)
    end.

%% Register Swift ADT variant constructors (`(vec mod owner case-name is-zero-field owner-key)`) in `stbl`.
% local
% -spec xar_sw_prescan_data_variants(any(), any(), string(), string(), any(), any()) -> any().
xar_sw_prescan_data_variants(Vs, ModPfx, Tname, Okey, Kw, Stbl) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Stbl;
        false ->
            V = al_car(Vs),
            Vraw = case (is_list(V) andalso V =/= []) of
                true -> al_str(al_car(V));
                false -> al_str(V)
            end,
            Vlow = string:lowercase(Vraw),
            Vkey = case (ModPfx =:= nil orelse ModPfx =:= []) of
                true -> Vlow;
                false -> (ModPfx ++ "/" ++ Vlow)
            end,
            Cname = xar_sw_member_ident(Vraw, Kw),
            IsZero = ((not (is_list(V) andalso V =/= [])) orelse al_null(al_cdr(V))),
            S1 = xar_sw_put_in(Stbl, "__sw_adts", Vkey, al_vec([ModPfx, Tname, Cname, IsZero, Okey])),
            xar_sw_prescan_data_variants(al_cdr(Vs), ModPfx, Tname, Okey, Kw, S1)
    end.

%% Prescan structs, ADTs, and `-> bool` functions across top-level and inline module forms.
% local
xar_sw_prescan_extras(Forms, ModPfx, Kw, Stbl) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Stbl;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true -> xar_sw_prescan_extras(Rem, ModPfx, Kw, Stbl);
                false ->
                    Hn = al_str(al_car(F)),
                    Flen = xar_proper_list_len(F),
                    case ((Hn =:= "module") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                        true -> S1 = xar_sw_prescan_extras(al_cdr(al_cdr(F)), string:lowercase(al_str(al_car(al_cdr(F)))), Kw, Stbl),
                        xar_sw_prescan_extras(Rem, ModPfx, Kw, S1);
                        false -> case ((Flen >= 3) andalso
                            ((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) andalso
                            al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) of
                            true -> {values, _Fsym, Fraw, _Tps} = xar_split_fn_hdr(al_car(al_cdr(F))),
                            {values, HasRet, RawRet, _Hc, _Cs, _Rq, _En, _Dc, _Bd} = xar_split_defun_parts_ev(al_cdr(al_cdr(al_cdr(F))), nil),
                            IsB = case al_truthy(HasRet) of
                                true ->
                                    case is_atom(RawRet) of
                                        true ->
                                            xar_str_eq2(string:lowercase(al_str(RawRet)), "bool", "boolean");
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            Fkey = case (ModPfx =:= nil orelse ModPfx =:= []) of
                                true -> string:lowercase(Fraw);
                                false -> (ModPfx ++ "/" ++ string:lowercase(Fraw))
                            end,
                            S1_1 = case al_truthy(IsB) of
                                true -> xar_sw_put_in(Stbl, "__sw_bfns", Fkey, true);
                                false -> Stbl
                            end,
                            S2 = case al_truthy(HasRet) of
                                true -> al_put(S1_1, ("__t15_ret_" ++ Fkey), RawRet);
                                false -> S1_1
                            end,
                            xar_sw_prescan_extras(Rem, ModPfx, Kw, S2);
                            false -> case (al_truthy(xar_str_eq2(Hn, "struct", "defstruct")) andalso
                                (Flen >= 2) andalso
                                (is_atom(al_car(al_cdr(F))) orelse
                                    (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                                true -> {values, _Ssym, Sraw, _Tps_1} = xar_split_type_hdr(al_car(al_cdr(F))),
                                Slow = string:lowercase(Sraw),
                                Menv = xar_env_with_mod(xar_sw_env_empty(Stbl), ModPfx, #{}, #{}),
                                Sname = xar_sw_lookup_pascal(Sraw, Menv, Stbl, Kw),
                                Fields = xar_struct_fields_ctx(F, Stbl, #{}, xar_env_to_mod_ctx(Menv)),
                                Fnms = xar_sw_collect_field_names(Fields, Kw, nil),
                                Mkey = case (ModPfx =:= nil orelse ModPfx =:= []) of
                                    true -> ("make-" ++ Slow);
                                    false -> (ModPfx ++ "/make-" ++ Slow)
                                end,
                                Pkey = case (ModPfx =:= nil orelse ModPfx =:= []) of
                                    true -> (Slow ++ "-p");
                                    false -> (ModPfx ++ "/" ++ Slow ++ "-p")
                                end,
                                S1_2 = xar_sw_put_in(Stbl, "__sw_ctors", Mkey, al_vec([ModPfx, Sname, Fnms])),
                                _Th1 = Sname,
                                _Th2 = al_vec([ModPfx, _Th1]),
                                _Th3 = xar_sw_put_in(S1_2, "__sw_preds", Pkey, _Th2),
                                _Th4 = xar_sw_prescan_struct_fields(ModPfx, Slow, Sname, Fnms, Fields, Kw, _Th3),
                                xar_sw_prescan_extras(Rem, ModPfx, Kw, _Th4);
                                false -> case ((Hn =:= "data") andalso
                                    (Flen >= 3) andalso
                                    (is_atom(al_car(al_cdr(F))) orelse
                                        (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                                    true -> {values, _Tsym, Traw, _Tps_2} = xar_split_type_hdr(al_car(al_cdr(F))),
                                    Menv_1 = xar_env_with_mod(xar_sw_env_empty(Stbl), ModPfx, #{}, #{}),
                                    Tname = xar_sw_lookup_pascal(Traw, Menv_1, Stbl, Kw),
                                    Tlow = string:lowercase(Traw),
                                    Okey = case (ModPfx =:= nil orelse ModPfx =:= []) of
                                        true -> Tlow;
                                        false -> (ModPfx ++ "/" ++ Tlow)
                                    end,
                                    S1_3 = xar_sw_prescan_data_variants(al_cdr(al_cdr(F)), ModPfx, Tname, Okey, Kw, Stbl),
                                    xar_sw_prescan_extras(Rem, ModPfx, Kw, S1_3);
                                    false -> xar_sw_prescan_extras(Rem, ModPfx, Kw, Stbl)
                                end
                            end
                        end
                    end
            end
    end.

%% Emit the Swift header banner comment with function/struct/effect counts.
% local
% -spec xar_sw_render_banner(any()) -> string().
xar_sw_render_banner(Stats) ->
    Df = al_at(Stats, 0),
    St = al_at(Stats, 1),
    Ef = al_at(Stats, 2),
    Eff = xar_format_effects(Stats),
    EffLine = case (Eff =:= nil orelse Eff =:= []) of
        true -> "";
        false -> ("// effects: " ++ Eff ++ "\n")
    end,
    ("// Generated by alien-render --lang swift\n" ++ "// [Alien pure view (swift) | " ++ al_str(Df) ++ " fns, " ++ al_str(St) ++ " structs | " ++ al_str(Ef) ++ " effectful]\n" ++ EffLine ++ "\n").

%% Full Swift rendering pipeline combining prescan, injective mangling, native struct/ADT lowering, and UTF-8 hygiene.
xar_render_swift_program_full(Forms0, Annotate, Cases, Docs) ->
    R = begin
        % with-arena
        {values, Forms, Info} = xar_t11_prepare(Forms0, "swift"),
        Stats = xar_prescan_with_cases(Forms, Cases),
        Kw = xar_sw_build_mangle(Forms, al_at(Stats, 7)),
        Stbl0 = xar_t11_stbl(xar_fix_pascal_collisions(al_put(al_at(Stats, 7), "__kw_swift", Kw)), Info, "swift"),
        Stbl = xar_sw_prescan_extras(Forms, nil, Kw, Stbl0),
        Env0 = xar_sw_env_seed_top_defs(Forms, xar_sw_env_empty(Stbl), Stbl),
        Banner = xar_sw_render_banner(Stats),
        Body = xar_sw_render_top_loop(Forms, Stbl, Annotate, Env0, Docs, "t:", 0, nil, 0, nil),
        Out = xar_go_fix_utf8((Banner ++ xar_t18_swift_prelude(Body) ++ xar_t21_swift_prelude(Body) ++ Body)),
        al_vec([Out, al_at(Stats, 0), al_at(Stats, 1), al_at(Stats, 2), xar_count_lines(Out)])
    end,
    {values, al_at(R, 0), al_at(R, 1), al_at(R, 2), al_at(R, 3), al_at(R, 4)}.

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

al_list_head_or(nil, D) -> D;
al_list_head_or([], D) -> D;
al_list_head_or([H | _], _) -> H;
al_list_head_or(_, _) -> erlang:error(badarg).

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

