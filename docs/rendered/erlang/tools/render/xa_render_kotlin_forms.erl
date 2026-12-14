% [Alien pure view (erlang) | 99 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xar_kt_render_stmts/6, xar_kt_bind_params/4, xar_kt_record_param_types/3, xar_kt_collect_field_names/3, xar_render_kotlin_program_full/4]).

%% Remove one layer of wrapping parentheses around a Kotlin condition string when safe (string-aware balanced check).
% local
% -spec xar_kt_strip_outer_parens(string()) -> string().
xar_kt_strip_outer_parens(S) ->
    case al_truthy(xar_balanced_wrap_p(S, 40, 41)) of
        true -> al_sub(S, 1, al_wrap((al_len(S) - 1)));
        false -> S
    end.

%% Emit a rendered Kotlin expression as a `return` statement, a tail expression (in `run`/lambda), or a bare statement.
% local
% -spec xar_kt_emit_ret_str(string(), string(), integer()) -> string().
xar_kt_emit_ret_str(S, Mode, Lvl) ->
    Pad = xar_kt_indent(Lvl),
    S2 = xar_indent_cont(S, Pad),
    case ((Mode =:= "void") orelse (Mode =:= "expr") orelse (Mode =:= "expr-typed")) of
        true -> (Pad ++ S2 ++ "\n");
        false -> (Pad ++ "return " ++ S2 ++ "\n")
    end.

%% Emit a fallback statement for empty return/expression blocks, or empty text in void mode.
% local
% -spec xar_kt_emit_pass(string(), integer()) -> string().
xar_kt_emit_pass(Mode, Lvl) ->
    case (Mode =:= "void") of
        true -> "";
        false -> case (Mode =:= "expr") of
            true -> (xar_kt_indent(Lvl) ++ "null\n");
            false -> case ((Mode =:= "ret-typed") orelse (Mode =:= "expr-typed")) of
                true -> (xar_kt_indent(Lvl) ++ "error(\"non-exhaustive\")\n");
                false -> (xar_kt_indent(Lvl) ++ "return null\n")
            end
        end
    end.

%% Format a single Kotlin local `val` or mutable `var` binding line, emitting a bare expression for `_` discards.
% local
% -spec xar_kt_emit_let_line(string(), string(), any(), boolean(), boolean(), string()) -> string().
xar_kt_emit_let_line(Nm, Rstr, TyS, IsMut, IsU, Pad) ->
    R2 = xar_indent_cont(Rstr, Pad),
    Kw = case al_truthy(IsMut) of
        true -> "var ";
        false -> "val "
    end,
    Ucmt = case al_truthy(IsU) of
        true -> " // !unique";
        false -> ""
    end,
    case (Nm =:= "_") of
        true -> (Pad ++ R2 ++ Ucmt ++ "\n");
        false -> case (not (TyS =:= nil orelse TyS =:= [])) of
            true -> (Pad ++ Kw ++ Nm ++ ": " ++ TyS ++ " = " ++ R2 ++ Ucmt ++ "\n");
            false -> (Pad ++ Kw ++ Nm ++ " = " ++ R2 ++ Ucmt ++ "\n")
        end
    end.

%% Evaluate parallel `let`/`par-let` RHS expressions in the outer scope before allocating fresh Kotlin names.
% local
xar_kt_let_prep_loop(Bnds, Body, OuterEnv, Env, Stbl, Acc) ->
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
            Rstr = xar_kt_render_expr(Rhs, OuterEnv, Stbl),
            {values, Sym, HasTy, Ty} = xar_split_let_lhs(Lhs),
            {values, Nm, Env2} = xar_kt_env_alloc_wild(Sym, Env),
            TyS = case al_truthy(HasTy) of
                true -> xar_kt_render_type(Ty, xar_env_kw(Env), OuterEnv, Stbl);
                false -> nil
            end,
            IsMut = xar_sk_sym_mut_p(Sym, Body, "__kt_muts", Stbl),
            IsU = case al_truthy(HasTy) of true -> xar_ty_is_unique_p(Ty); false -> nil end,
            IsStr = case (not (Nm =:= "_")) of
                true ->
                    case is_list(TyS) of
                        true -> xar_kt_is_string_ty_p(TyS);
                        false -> xar_kt_str_expr_p(Rhs, OuterEnv, Stbl)
                    end;
                false -> nil
            end,
            Stbl2 = xar_t15_sk_bind_var_ty(
                case al_truthy(IsStr) of
                    true -> xar_kt_put_in(Stbl, "__kt_lstrs", Nm, true);
                    false -> Stbl
                end,
                Sym,
                HasTy,
                Ty,
                Rhs
            ),
            xar_kt_let_prep_loop(
                al_cdr(Bnds),
                Body,
                OuterEnv,
                Env2,
                Stbl2,
                al_cons(al_vec([Nm, Rstr, TyS, IsMut, IsU]), Acc)
            )
    end.

%% Emit prepared Kotlin `val`/`var` declarations at the requested indentation level.
% local
% -spec xar_kt_emit_let_bnds(any(), integer(), any()) -> string().
xar_kt_emit_let_bnds(Pbnds, Lvl, Acc) ->
    case (Pbnds =:= nil orelse Pbnds =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            B = al_car(Pbnds),
            Line = xar_kt_emit_let_line(
                al_at(B, 0),
                al_at(B, 1),
                al_at(B, 2),
                al_at(B, 3),
                al_at(B, 4),
                xar_kt_indent(Lvl)
            ),
            xar_kt_emit_let_bnds(al_cdr(Pbnds), Lvl, al_cons(Line, Acc))
    end.

%% Emit sequential `let*` bindings in Kotlin, extending lexical scope and string-type tracking after each binding.
% local
% -spec xar_kt_letstar_emit_loop(any(), any(), integer(), any(), any(), any()) -> any().
xar_kt_letstar_emit_loop(Bnds, Body, Lvl, Env, Stbl, Acc) ->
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
            Rstr = xar_kt_render_expr(Rhs, Env, Stbl),
            {values, Sym, HasTy, Ty} = xar_split_let_lhs(Lhs),
            TyS = case al_truthy(HasTy) of
                true -> xar_kt_render_type(Ty, xar_env_kw(Env), Env, Stbl);
                false -> nil
            end,
            IsMut = xar_sk_sym_mut_p(Sym, al_cons(al_cdr(Bnds), Body), "__kt_muts", Stbl),
            IsU = case al_truthy(HasTy) of true -> xar_ty_is_unique_p(Ty); false -> nil end,
            {values, Nm, Env2} = xar_kt_env_alloc_wild(Sym, Env),
            IsStr = case (not (Nm =:= "_")) of
                true ->
                    case is_list(TyS) of
                        true -> xar_kt_is_string_ty_p(TyS);
                        false -> xar_kt_str_expr_p(Rhs, Env, Stbl)
                    end;
                false -> nil
            end,
            Stbl2 = xar_t15_sk_bind_var_ty(
                case al_truthy(IsStr) of
                    true -> xar_kt_put_in(Stbl, "__kt_lstrs", Nm, true);
                    false -> Stbl
                end,
                Sym,
                HasTy,
                Ty,
                Rhs
            ),
            Line = xar_kt_emit_let_line(Nm, Rstr, TyS, IsMut, IsU, xar_kt_indent(Lvl)),
            xar_kt_letstar_emit_loop(al_cdr(Bnds), Body, Lvl, Env2, Stbl2, al_cons(Line, Acc))
    end.

%% Check whether any `mv-let`/`bind` target symbol is mutated by `setq` inside `body`.
% local
% -spec xar_kt_mvlet_any_mut_p(any(), any(), any()) -> boolean().
xar_kt_mvlet_any_mut_p(Vars, Body, Stbl) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> nil;
        false ->
            {values, Sym, _Ht, _Ty} = xar_split_let_lhs(al_car(Vars)),
            case al_truthy(xar_sk_sym_mut_p(Sym, Body, "__kt_muts", Stbl)) of
                true -> true;
                false -> xar_kt_mvlet_any_mut_p(al_cdr(Vars), Body, Stbl)
            end
    end.

%% Allocate Kotlin destructuring target variable names for `mv-let`/`bind`.
% local
xar_kt_mvlet_bind_loop(Vars, Env, Acc) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> {values, lists:reverse(Acc), Env};
        false ->
            {values, Sym, _Ht, _Ty} = xar_split_let_lhs(al_car(Vars)),
            {values, Nm, Env2} = xar_kt_env_alloc_wild(Sym, Env),
            xar_kt_mvlet_bind_loop(al_cdr(Vars), Env2, al_cons(Nm, Acc))
    end.

%% Emit a Kotlin destructuring `val (a, b) = ...` (or `var` when mutated) declaration for `mv-let`/`bind`.
% local
% -spec xar_kt_emit_mvlet(any(), any(), any(), integer(), any(), any()) -> any().
xar_kt_emit_mvlet(Vars, Prod, Body, Lvl, Env, Stbl) ->
    Pad = xar_kt_indent(Lvl),
    case ((Vars =:= nil orelse Vars =:= []) orelse (not al_truthy(xar_proper_list_p(Vars)))) of
        true -> {values, Env, xar_kt_emit_ret_str(xar_kt_render_expr(Prod, Env, Stbl), "void", Lvl)};
        false ->
            {values, Nms, Env2} = xar_kt_mvlet_bind_loop(Vars, Env, nil),
            Rhs = xar_indent_cont(xar_kt_render_expr(Prod, Env, Stbl), Pad),
            Kw = case al_truthy(xar_kt_mvlet_any_mut_p(Vars, Body, Stbl)) of
                true -> "var ";
                false -> "val "
            end,
            Lhs = case al_null(al_cdr(Nms)) of
                true -> al_car(Nms);
                false -> ("(" ++ string_join(Nms, ", ") ++ ")")
            end,
            {values, Env2, (Pad ++ Kw ++ Lhs ++ " = " ++ Rhs ++ "\n")}
    end.

%% Tail-recursively render arbitrarily deep nested Kotlin `if`/`when` statements in O(1) stack and O(N) time.
% local
% -spec xar_kt_ifcond_loop(any(), string(), any(), any(), any()) -> string().
xar_kt_ifcond_loop(Work, Mode, Env, Stbl, Acc) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Fr = al_car(Work),
            Rem = al_cdr(Work),
            Tag = al_at(Fr, 0),
            case (Tag =:= raw) of
                true -> xar_kt_ifcond_loop(Rem, Mode, Env, Stbl, al_cons(al_at(Fr, 1), Acc));
                false -> case (Tag =:= stmts) of
                    true -> xar_kt_ifcond_loop(
                        Rem,
                        Mode,
                        Env,
                        Stbl,
                        al_cons(xar_kt_render_stmts(al_at(Fr, 1), Mode, al_at(Fr, 2), Env, Stbl, nil), Acc)
                    );
                    false -> case (Tag =:= stmt) of
                        true -> E = al_at(Fr, 1),
                        Lvl = al_at(Fr, 2),
                        Ip = xar_if_parts(E),
                        case (not (Ip =:= nil orelse Ip =:= [])) of
                            true -> xar_kt_ifcond_loop(
                                al_cons(al_vec(['if-chain', al_at(Ip, 0), al_at(Ip, 1), al_at(Ip, 2), Lvl, true]), Rem),
                                Mode,
                                Env,
                                Stbl,
                                Acc
                            );
                            false -> case ((is_list(E) andalso E =/= []) andalso is_atom(al_car(E)) andalso (al_car(E) =:= 'cond')) of
                                true -> Pad = xar_kt_indent(Lvl),
                                xar_kt_ifcond_loop(
                                    [al_vec(['cond-br', al_cdr(E), al_wrap((Lvl + 1)), nil]) | al_cons(al_vec([raw, (Pad ++ "}\n")]), Rem)],
                                    Mode,
                                    Env,
                                    Stbl,
                                    al_cons((Pad ++ "when {\n"), Acc)
                                );
                                false -> xar_kt_ifcond_loop(
                                    Rem,
                                    Mode,
                                    Env,
                                    Stbl,
                                    al_cons(xar_kt_render_stmts([E], Mode, Lvl, Env, Stbl, nil), Acc)
                                )
                            end
                        end;
                        false -> case (Tag =:= 'if-chain') of
                            true -> Tst = al_at(Fr, 1),
                            Thn = al_at(Fr, 2),
                            Els = al_at(Fr, 3),
                            Lvl_1 = al_at(Fr, 4),
                            IsFirst = al_at(Fr, 5),
                            Pad_1 = xar_kt_indent(Lvl_1),
                            Cstr = xar_indent_cont(xar_kt_strip_outer_parens(xar_kt_render_cond(Tst, Env, Stbl)), Pad_1),
                            Hdr = (Pad_1 ++ case al_truthy(IsFirst) of
    true -> "if (";
    false -> "} else if ("
end ++ Cstr ++ ") {\n"),
                            Eip = xar_if_parts(Els),
                            After = case (not (Eip =:= nil orelse Eip =:= [])) of
                                true -> al_cons(al_vec(['if-chain', al_at(Eip, 0), al_at(Eip, 1), al_at(Eip, 2), Lvl_1, nil]), Rem);
                                false -> case ((Els =:= nil orelse Els =:= []) andalso (Mode =:= "void")) of
                                    true -> al_cons(al_vec([raw, (Pad_1 ++ "}\n")]), Rem);
                                    false -> [al_vec([raw, (Pad_1 ++ "} else {\n")]) | [al_vec([stmt, Els, al_wrap((Lvl_1 + 1))]) | al_cons(al_vec([raw, (Pad_1 ++ "}\n")]), Rem)]]
                                end
                            end,
                            xar_kt_ifcond_loop(
                                al_cons(al_vec([stmt, Thn, al_wrap((Lvl_1 + 1))]), After),
                                Mode,
                                Env,
                                Stbl,
                                al_cons(Hdr, Acc)
                            );
                            false -> Clauses = al_at(Fr, 1),
                            Lvl_2 = al_at(Fr, 2),
                            HasDef = al_at(Fr, 3),
                            case (not (is_list(Clauses) andalso Clauses =/= [])) of
                                true ->
                                    Acc2 = case (al_truthy(HasDef) orelse (Mode =:= "void")) of
                                        true -> Acc;
                                        false ->
                                            Pad_2 = xar_kt_indent(Lvl_2),
                                            al_cons((Pad_2 ++ "else -> {\n" ++ xar_kt_emit_pass(Mode, al_wrap((Lvl_2 + 1))) ++ Pad_2 ++ "}\n"), Acc)
                                    end,
                                    xar_kt_ifcond_loop(Rem, Mode, Env, Stbl, Acc2);
                                false ->
                                    Cl = al_car(Clauses),
                                    Crem = al_cdr(Clauses),
                                    case (not (is_list(Cl) andalso Cl =/= [])) of
                                        true -> xar_kt_ifcond_loop(al_cons(al_vec(['cond-br', Crem, Lvl_2, HasDef]), Rem), Mode, Env, Stbl, Acc);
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
                                            Pad_3 = xar_kt_indent(Lvl_2),
                                            Lhs = case al_truthy(IsElse) of
                                                true -> "else";
                                                false -> xar_indent_cont(xar_kt_render_cond(Tst_1, Env, Stbl), Pad_3)
                                            end,
                                            NextBr = al_vec([
                                                'cond-br',
                                                case al_truthy(IsElse) of
                                                    true -> nil;
                                                    false -> Crem
                                                end,
                                                Lvl_2,
                                                case HasDef of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> IsElse end
                                            ]),
                                            xar_kt_ifcond_loop(
                                                xar_ifcond_push_body(
                                                    Body,
                                                    al_wrap((Lvl_2 + 1)),
                                                    [al_vec([raw, (Pad_3 ++ "}\n")]) | al_cons(NextBr, Rem)]
                                                ),
                                                Mode,
                                                Env,
                                                Stbl,
                                                al_cons((Pad_3 ++ Lhs ++ " -> {\n"), Acc)
                                            )
                                    end
                            end
                        end
                    end
                end
            end
    end.

%% Render nested `(if ...)` trees as flat Kotlin `if (...) { ... } else if (...) { ... } else { ... }` chains.
% local
% -spec xar_kt_render_if_chain(any(), any(), any(), string(), integer(), any(), any(), boolean(), any()) -> string().
xar_kt_render_if_chain(Tst, Thn, Els, Mode, Lvl, Env, Stbl, IsFirst, Acc) ->
    xar_kt_ifcond_loop([al_vec(['if-chain', Tst, Thn, Els, Lvl, IsFirst])], Mode, Env, Stbl, Acc).

%% Render `(cond ...)` as an idiomatic Kotlin `when { ... }` block in O(1) stack and O(N) time.
% local
% -spec xar_kt_render_cond_stmt(any(), string(), integer(), any(), any()) -> string().
xar_kt_render_cond_stmt(Clauses, Mode, Lvl, Env, Stbl) ->
    Pad = xar_kt_indent(Lvl),
    xar_kt_ifcond_loop(
        [al_vec(['cond-br', Clauses, al_wrap((Lvl + 1)), nil]), al_vec([raw, (Pad ++ "}\n")])],
        Mode,
        Env,
        Stbl,
        [(Pad ++ "when {\n")]
    ).

%% Render a list of `(case ...)` datum keys as comma-separated Kotlin `when` branch keys.
% local
% -spec xar_kt_case_keys_list(any(), any()) -> string().
xar_kt_case_keys_list(Ks, Acc) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> string_join(lists:reverse(Acc), ", ");
        false -> xar_kt_case_keys_list(al_cdr(Ks), al_cons(xar_kt_render_quote(al_car(Ks)), Acc))
    end.

%% Emit Kotlin `when (key)` arms for `(case ...)`, adding `else ->` when needed in value-returning modes.
% local
% -spec xar_kt_render_case_clauses(any(), string(), integer(), any(), any(), boolean(), any()) -> string().
xar_kt_render_case_clauses(Clauses, Mode, Lvl, Env, Stbl, HasDef, Acc) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true ->
            Pad = xar_kt_indent(Lvl),
            Acc2 = case (al_truthy(HasDef) orelse (Mode =:= "void")) of
                true -> Acc;
                false -> al_cons((Pad ++ "else -> {\n" ++ xar_kt_emit_pass(Mode, al_wrap((Lvl + 1))) ++ Pad ++ "}\n"), Acc)
            end,
            bytes_concat(lists:reverse(Acc2));
        false ->
            Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_kt_render_case_clauses(Rem, Mode, Lvl, Env, Stbl, HasDef, Acc);
                false ->
                    Kpat = al_car(Cl),
                    Body = case al_null(al_cdr(Cl)) of
                        true -> [nil];
                        false -> al_cdr(Cl)
                    end,
                    IsElse = xar_case_default_p(Kpat),
                    Pad_1 = xar_kt_indent(Lvl),
                    Keys = case al_truthy(IsElse) of
                        true -> nil;
                        false -> xar_case_keys(Kpat)
                    end,
                    case ((not al_truthy(IsElse)) andalso (Keys =:= nil orelse Keys =:= [])) of
                        true -> xar_kt_render_case_clauses(Rem, Mode, Lvl, Env, Stbl, HasDef, Acc);
                        false -> case (al_truthy(IsElse) andalso al_truthy(HasDef)) of
                            true -> xar_kt_render_case_clauses(nil, Mode, Lvl, Env, Stbl, HasDef, Acc);
                            false -> Lhs = case al_truthy(IsElse) of
                                true -> "else";
                                false -> xar_kt_case_keys_list(Keys, nil)
                            end,
                            Bstr = xar_kt_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env, Stbl, nil),
                            xar_kt_render_case_clauses(
                                case al_truthy(IsElse) of
                                    true -> nil;
                                    false -> Rem
                                end,
                                Mode,
                                Lvl,
                                Env,
                                Stbl,
                                case HasDef of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> IsElse end,
                                al_cons((Pad_1 ++ Lhs ++ " -> {\n" ++ Bstr ++ Pad_1 ++ "}\n"), Acc)
                            )
                        end
                    end
            end
    end.

%% Render `(case key ...)` as a native Kotlin `when (key) { ... }` statement.
% local
% -spec xar_kt_render_case_stmt(any(), any(), string(), integer(), any(), any()) -> string().
xar_kt_render_case_stmt(Key, Clauses, Mode, Lvl, Env, Stbl) ->
    Pad = xar_kt_indent(Lvl),
    Kstr = xar_indent_cont(xar_kt_render_expr(Key, Env, Stbl), Pad),
    (Pad ++ "when (" ++ Kstr ++ ") {\n" ++ xar_kt_render_case_clauses(Clauses, Mode, al_wrap((Lvl + 1)), Env, Stbl, nil, nil) ++ Pad ++ "}\n").

%% Test whether a pattern symbol is a plain variable/wildcard binder (not `nil`, `t`, or an ADT constructor).
% local
% -spec xar_kt_plain_var_pat_p(any(), any(), any()) -> boolean().
xar_kt_plain_var_pat_p(P, Env, Stbl) ->
    case is_atom(P) of
        true ->
            begin
                Nm = al_str(P),
                ((not (Nm =:= "nil")) andalso
                    (not (Nm =:= "t")) andalso
                    al_null(xar_sw_prescan_lookup("__kt_adts", Nm, Env, Stbl)))
            end;
        false -> nil
    end.

%% Check whether a single pattern can be used directly as a Kotlin `when (expr)` subject branch (no nested conditions).
% local
% -spec xar_kt_when_subj_pat_p(any(), any(), any()) -> boolean().
xar_kt_when_subj_pat_p(Pat, Env, Stbl) ->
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
                    false -> case (is_atom(al_car(Pat)) andalso
                        al_truthy(xar_proper_list_p(al_cdr(Pat))) andalso
                        (not al_null(xar_sw_prescan_lookup("__kt_adts", al_str(al_car(Pat)), Env, Stbl)))) of
                        true -> xar_all_p(al_cdr(Pat), fun(P) -> xar_kt_plain_var_pat_p(P, Env, Stbl) end);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Record unguarded ADT variants covered by one pattern (including `or` alternatives) using bare lowercase names.
% local
xar_kt_collect_pat_adt(Pat, Env, Stbl, OwnerKey, Seen) ->
    case ((is_list(Pat) andalso Pat =/= []) andalso is_atom(al_car(Pat)) andalso (al_car(Pat) =:= 'or')) of
        true -> xar_kt_collect_pat_adt_list(al_cdr(Pat), Env, Stbl, OwnerKey, Seen);
        false -> Vraw = case is_atom(Pat) of
            true -> al_str(Pat);
            false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                is_atom(al_car(Pat)) andalso
                al_truthy(xar_proper_list_p(al_cdr(Pat))) andalso
                al_truthy(xar_all_p(al_cdr(Pat), fun(A) -> xar_kt_plain_var_pat_p(A, Env, Stbl) end))) of
                true -> al_str(al_car(Pat));
                false -> nil
            end
        end,
        Vinfo = case (Vraw =:= nil orelse Vraw =:= []) of
            true -> nil;
            false -> xar_sw_prescan_lookup("__kt_adts", Vraw, Env, Stbl)
        end,
        case (Vinfo =:= nil orelse Vinfo =:= []) of
            true -> {values, OwnerKey, Seen};
            false ->
                Ok2 = case (OwnerKey =:= nil orelse OwnerKey =:= []) of
                    true -> al_at(Vinfo, 6);
                    false -> OwnerKey
                end,
                case (not (Ok2 =:= al_at(Vinfo, 6))) of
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

%% Fold `xar-kt-collect-pat-adt` across the alternatives of an unguarded `(or ...)` pattern.
% local
xar_kt_collect_pat_adt_list(Pats, Env, Stbl, OwnerKey, Seen) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> {values, OwnerKey, Seen};
        false ->
            {values, Ok2, Seen2} = xar_kt_collect_pat_adt(al_car(Pats), Env, Stbl, OwnerKey, Seen),
            xar_kt_collect_pat_adt_list(al_cdr(Pats), Env, Stbl, Ok2, Seen2)
    end.

%% Collect unguarded ADT variant names covered by a `(match ...)` clause list to detect exhaustiveness.
% local
xar_kt_collect_adt_covered(Clauses, Env, Stbl, OwnerKey, Seen) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true -> {values, OwnerKey, Seen};
        false ->
            Cl = al_car(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_kt_collect_adt_covered(al_cdr(Clauses), Env, Stbl, OwnerKey, Seen);
                false ->
                    {values, Pat, HasG, _G, _B} = xar_split_match_clause(Cl),
                    case al_truthy(HasG) of
                        true -> xar_kt_collect_adt_covered(al_cdr(Clauses), Env, Stbl, OwnerKey, Seen);
                        false ->
                            {values, Ok2, Seen2} = xar_kt_collect_pat_adt(Pat, Env, Stbl, OwnerKey, Seen),
                            xar_kt_collect_adt_covered(al_cdr(Clauses), Env, Stbl, Ok2, Seen2)
                    end
            end
    end.

%% Check whether all variants of the matched ADT are unconditionally covered (so no `else ->` is needed).
% local
% -spec xar_kt_adt_exhaustive_p(any(), any(), any()) -> boolean().
xar_kt_adt_exhaustive_p(Clauses, Env, Stbl) ->
    {values, Okey, Seen} = xar_kt_collect_adt_covered(Clauses, Env, Stbl, nil, #{}),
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

%% Extract a canonical deduplication key for a Kotlin `when (expr)` branch head (or nil if wildcard/default).
% local
xar_kt_pat_head_key(Pat, Env, Stbl) ->
    Vraw = case is_atom(Pat) of
        true -> al_str(Pat);
        false -> case ((is_list(Pat) andalso Pat =/= []) andalso is_atom(al_car(Pat))) of
            true -> al_str(al_car(Pat));
            false -> nil
        end
    end,
    Vinfo = case (Vraw =:= nil orelse Vraw =:= []) of
        true -> nil;
        false -> xar_sw_prescan_lookup("__kt_adts", Vraw, Env, Stbl)
    end,
    case (Vinfo =:= nil orelse Vinfo =:= []) of
        true -> nil;
        false -> ("adt:" ++ al_at(Vinfo, 6) ++ ":" ++ al_at(Vinfo, 2))
    end.

%% Verify that all `match` clauses are unguarded, subject-compatible, and have distinct ADT branch heads.
% local
% -spec xar_kt_when_subj_ok_p(any(), any(), any(), any()) -> boolean().
xar_kt_when_subj_ok_p(Clauses, Env, Stbl, Seen) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> true;
        false -> case (not (is_list(Clauses) andalso Clauses =/= [])) of
            true -> nil;
            false -> Cl = al_car(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_kt_when_subj_ok_p(al_cdr(Clauses), Env, Stbl, Seen);
                false ->
                    {values, Pat, HasG, _G, _B} = xar_split_match_clause(Cl),
                    case (al_truthy(HasG) orelse (not al_truthy(xar_kt_when_subj_pat_p(Pat, Env, Stbl)))) of
                        true -> nil;
                        false ->
                            Hk = xar_kt_pat_head_key(Pat, Env, Stbl),
                            case (Hk =:= nil orelse Hk =:= []) of
                                true -> xar_kt_when_subj_ok_p(al_cdr(Clauses), Env, Stbl, Seen);
                                false -> case maps:is_key(Hk, Seen) of
                                    true -> nil;
                                    false -> xar_kt_when_subj_ok_p(al_cdr(Clauses), Env, Stbl, al_put(Seen, Hk, true))
                                end
                            end
                    end
            end
        end
    end.

%% Collect Kotlin `val x = scrut.field` bindings for an ADT or struct pattern's positional arguments.
% local
% -spec xar_kt_pat_field_binds(any(), any(), string(), any(), any(), any()) -> any().
xar_kt_pat_field_binds(Fnames, Pats, Access, Env, Stbl, Acc) ->
    case ((not (is_list(Fnames) andalso Fnames =/= [])) orelse (not (is_list(Pats) andalso Pats =/= []))) of
        true -> Acc;
        false ->
            xar_kt_pat_field_binds(
                al_cdr(Fnames),
                al_cdr(Pats),
                Access,
                Env,
                Stbl,
                xar_kt_pat_binds(al_car(Pats), (Access ++ "." ++ al_car(Fnames)), Env, Stbl, Acc)
            )
    end.

%% Collect indexed element bindings for `(list ...)` / `(vec ...)` patterns in Kotlin.
% local
% -spec xar_kt_pat_idx_binds(any(), integer(), string(), any(), any(), any()) -> any().
xar_kt_pat_idx_binds(Pats, Idx, Access, Env, Stbl, Acc) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> Acc;
        false ->
            xar_kt_pat_idx_binds(
                al_cdr(Pats),
                al_wrap((Idx + 1)),
                Access,
                Env,
                Stbl,
                xar_kt_pat_binds(al_car(Pats), (Access ++ "[" ++ al_str(Idx) ++ "]"), Env, Stbl, Acc)
            )
    end.

%% Collect `(sym . access-expr)` bindings from any Alien `match` pattern for Kotlin.
% local
% -spec xar_kt_pat_binds(any(), string(), any(), any(), any()) -> any().
xar_kt_pat_binds(Pat, Access, Env, Stbl, Acc) ->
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
                (not al_null(xar_sw_prescan_lookup("__kt_adts", Nm, Env, Stbl)))) of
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
                        true -> xar_kt_pat_binds(
                            al_car(al_cdr(al_cdr(Pat))),
                            (Access ++ ".second"),
                            Env,
                            Stbl,
                            xar_kt_pat_binds(al_car(al_cdr(Pat)), (Access ++ ".first"), Env, Stbl, Acc)
                        );
                        false -> case (is_atom(al_car(Pat)) andalso ((al_car(Pat) =:= list) orelse (al_car(Pat) =:= vec))) of
                            true -> xar_kt_pat_idx_binds(al_cdr(Pat), 0, Access, Env, Stbl, Acc);
                            false -> case is_atom(al_car(Pat)) of
                                true -> Vinfo = xar_sw_prescan_lookup("__kt_adts", al_str(al_car(Pat)), Env, Stbl),
                                case (not (Vinfo =:= nil orelse Vinfo =:= [])) of
                                    true -> xar_kt_pat_field_binds(al_at(Vinfo, 5), al_cdr(Pat), Access, Env, Stbl, Acc);
                                    false -> case al_truthy(xar_stbl_has_in_p(al_str(al_car(Pat)), Env, Stbl)) of
                                        true -> Fnms = xar_kt_collect_field_names(
                                            xar_stbl_get_fields_in(al_str(al_car(Pat)), Env, Stbl),
                                            xar_env_kw(Env),
                                            nil
                                        ),
                                        xar_kt_pat_field_binds(Fnms, al_cdr(Pat), Access, Env, Stbl, Acc);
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

%% Emit Kotlin `val x = expr` statements for collected pattern bindings.
% local
% -spec xar_kt_emit_pat_binds(any(), integer(), any(), any()) -> any().
xar_kt_emit_pat_binds(Bnds, Lvl, Env, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, Env, bytes_concat(lists:reverse(Acc))};
        false ->
            {values, Nm, Env2} = xar_kt_env_alloc_wild(al_car(al_car(Bnds)), Env),
            Line = case (Nm =:= "_") of
                true -> "";
                false -> (xar_kt_indent(Lvl) ++ "val " ++ Nm ++ " = " ++ al_cdr(al_car(Bnds)) ++ "\n")
            end,
            xar_kt_emit_pat_binds(al_cdr(Bnds), Lvl, Env2, al_cons(Line, Acc))
    end.

%% Render the Kotlin `when (scrut)` branch header (`is Foo.Bar`, literal, or `else`) for a subject-compatible pattern.
% local
% -spec xar_kt_when_subj_lhs(any(), any(), any(), boolean()) -> string().
xar_kt_when_subj_lhs(Pat, Env, Stbl, IsAdt) ->
    Kw = xar_env_kw(Env),
    case (Pat =:= nil orelse Pat =:= []) of
        true -> "null";
        false -> case (Pat =:= true) of
            true -> case al_truthy(IsAdt) of
                true -> "else";
                false -> "true"
            end;
            false -> case (is_number(Pat) orelse is_float(Pat) orelse is_list(Pat)) of
                true -> xar_kt_render_expr(Pat, Env, Stbl);
                false -> case is_atom(Pat) of
                    true -> Nm = al_str(Pat),
                    Vinfo = xar_sw_prescan_lookup("__kt_adts", Nm, Env, Stbl),
                    case (not (Vinfo =:= nil orelse Vinfo =:= [])) of
                        true -> ("is " ++ xar_kt_qual_type(al_at(Vinfo, 0), al_at(Vinfo, 1), Env, Kw) ++ "." ++ al_at(Vinfo, 2));
                        false -> case (Nm =:= "nil") of
                            true -> "null";
                            false -> case (Nm =:= "t") of
                                true -> case al_truthy(IsAdt) of
                                    true -> "else";
                                    false -> "true"
                                end;
                                false -> "else"
                            end
                        end
                    end;
                    false -> case ((is_list(Pat) andalso Pat =/= []) andalso is_atom(al_car(Pat)) andalso (al_car(Pat) =:= quote)) of
                        true -> xar_kt_render_quote(al_car(al_cdr(Pat)));
                        false -> case ((is_list(Pat) andalso Pat =/= []) andalso is_atom(al_car(Pat))) of
                            true -> Vinfo_1 = xar_sw_prescan_lookup("__kt_adts", al_str(al_car(Pat)), Env, Stbl),
                            case (not (Vinfo_1 =:= nil orelse Vinfo_1 =:= [])) of
                                true -> ("is " ++ xar_kt_qual_type(al_at(Vinfo_1, 0), al_at(Vinfo_1, 1), Env, Kw) ++ "." ++ al_at(Vinfo_1, 2));
                                false -> "else"
                            end;
                            false -> "else"
                        end
                    end
                end
            end
        end
    end.

%% Emit Kotlin `when (scrut)` branches for unguarded distinct ADT/literal `(match ...)` clauses.
% local
% -spec xar_kt_render_match_subj_clauses(string(), any(), string(), integer(), any(), any(), boolean(), boolean(), boolean(), any()) -> string().
xar_kt_render_match_subj_clauses(Scrut, Clauses, Mode, Lvl, Env, Stbl, IsAdt, IsExh, HasDef, Acc) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true ->
            Pad = xar_kt_indent(Lvl),
            Acc2 = case (al_truthy(HasDef) orelse al_truthy(IsExh) orelse (Mode =:= "void")) of
                true -> Acc;
                false -> al_cons((Pad ++ "else -> {\n" ++ xar_kt_emit_pass(Mode, al_wrap((Lvl + 1))) ++ Pad ++ "}\n"), Acc)
            end,
            bytes_concat(lists:reverse(Acc2));
        false ->
            Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_kt_render_match_subj_clauses(Scrut, Rem, Mode, Lvl, Env, Stbl, IsAdt, IsExh, HasDef, Acc);
                false ->
                    {values, Pat, _Hg, _G, RawBody} = xar_split_match_clause(Cl),
                    Body = case (RawBody =:= nil orelse RawBody =:= []) of
                        true -> [nil];
                        false -> RawBody
                    end,
                    Pad_1 = xar_kt_indent(Lvl),
                    Lhs = xar_kt_when_subj_lhs(Pat, Env, Stbl, IsAdt),
                    IsElse = (Lhs =:= "else"),
                    Bnds = lists:reverse(xar_kt_pat_binds(Pat, Scrut, Env, Stbl, nil)),
                    {values, Env2, Bs} = xar_kt_emit_pat_binds(Bnds, al_wrap((Lvl + 1)), Env, nil),
                    Bstr = xar_kt_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env2, Stbl, nil),
                    xar_kt_render_match_subj_clauses(
                        Scrut,
                        case al_truthy(IsElse) of
                            true -> nil;
                            false -> Rem
                        end,
                        Mode,
                        Lvl,
                        Env,
                        Stbl,
                        IsAdt,
                        IsExh,
                        case HasDef of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> IsElse end,
                        al_cons((Pad_1 ++ Lhs ++ " -> {\n" ++ Bs ++ Bstr ++ Pad_1 ++ "}\n"), Acc)
                    )
            end
    end.

%% Conjoin non-trivial Kotlin boolean predicates with ` && `, collapsing to `"true"` when empty.
% local
% -spec xar_kt_join_conds(any()) -> string().
xar_kt_join_conds(Cs) ->
    Kept = xar_filter(Cs, fun(C) -> (not (C =:= "true")) end),
    case (Kept =:= nil orelse Kept =:= []) of
        true -> "true";
        false -> case al_null(al_cdr(Kept)) of
            true -> al_car(Kept);
            false -> string_join(Kept, " && ")
        end
    end.

%% Build element sub-pattern predicates for `(list ...)` / `(vec ...)` patterns in Kotlin.
% local
% -spec xar_kt_pat_idx_conds(any(), integer(), string(), any(), any(), any()) -> any().
xar_kt_pat_idx_conds(Pats, Idx, Scrut, Env, Stbl, Acc) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            C = xar_kt_pat_cond(al_car(Pats), (Scrut ++ "[" ++ al_str(Idx) ++ "]"), Env, Stbl),
            xar_kt_pat_idx_conds(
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

%% Build field sub-pattern predicates for ADT or struct patterns in Kotlin.
% local
% -spec xar_kt_pat_field_conds(any(), any(), string(), any(), any(), any()) -> any().
xar_kt_pat_field_conds(Fnames, Pats, Scrut, Env, Stbl, Acc) ->
    case ((not (is_list(Fnames) andalso Fnames =/= [])) orelse (not (is_list(Pats) andalso Pats =/= []))) of
        true -> lists:reverse(Acc);
        false ->
            C = xar_kt_pat_cond(al_car(Pats), (Scrut ++ "." ++ al_car(Fnames)), Env, Stbl),
            xar_kt_pat_field_conds(
                al_cdr(Fnames),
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

%% Compile any Alien `match` pattern (including nested sub-patterns) to a Kotlin boolean predicate over `scrut`.
% local
% -spec xar_kt_pat_cond(any(), string(), any(), any()) -> string().
xar_kt_pat_cond(Pat, Scrut, Env, Stbl) ->
    Kw = xar_env_kw(Env),
    case (Pat =:= nil orelse Pat =:= []) of
        true -> (Scrut ++ " == null");
        false -> case (Pat =:= true) of
            true -> (Scrut ++ " == true");
            false -> case (is_number(Pat) orelse is_float(Pat) orelse is_list(Pat)) of
                true -> (Scrut ++ " == " ++ xar_kt_render_expr(Pat, Env, Stbl));
                false -> case is_atom(Pat) of
                    true -> Nm = al_str(Pat),
                    Vinfo = xar_sw_prescan_lookup("__kt_adts", Nm, Env, Stbl),
                    case (not (Vinfo =:= nil orelse Vinfo =:= [])) of
                        true -> (Scrut ++ " is " ++ xar_kt_qual_type(al_at(Vinfo, 0), al_at(Vinfo, 1), Env, Kw) ++ "." ++ al_at(Vinfo, 2));
                        false -> case (Nm =:= "nil") of
                            true -> (Scrut ++ " == null");
                            false -> case (Nm =:= "t") of
                                true -> (Scrut ++ " == true");
                                false -> "true"
                            end
                        end
                    end;
                    false -> case (not (is_list(Pat) andalso Pat =/= [])) of
                        true -> "true";
                        false -> case (is_atom(al_car(Pat)) andalso (al_car(Pat) =:= quote)) of
                            true -> (Scrut ++ " == " ++ xar_kt_render_quote(al_car(al_cdr(Pat))));
                            false -> case (is_atom(al_car(Pat)) andalso (al_car(Pat) =:= 'or')) of
                                true -> ("(" ++ string_join(
    xar_map_list(xar_proper_prefix(al_cdr(Pat)), fun(P) -> xar_kt_pat_cond(P, Scrut, Env, Stbl) end),
    " || "
) ++ ")");
                                false -> case (is_atom(al_car(Pat)) andalso
                                    (al_car(Pat) =:= cons) andalso
                                    (xar_proper_list_len(al_cdr(Pat)) =:= 2)) of
                                    true -> xar_kt_join_conds(
                                        [
                                            (Scrut ++ " is Pair<*, *>"),
                                            xar_kt_pat_cond(al_car(al_cdr(Pat)), (Scrut ++ ".first"), Env, Stbl),
                                            xar_kt_pat_cond(al_car(al_cdr(al_cdr(Pat))), (Scrut ++ ".second"), Env, Stbl)
                                        ]
                                    );
                                    false -> case (is_atom(al_car(Pat)) andalso ((al_car(Pat) =:= list) orelse (al_car(Pat) =:= vec))) of
                                        true -> xar_kt_join_conds(al_cons((Scrut ++ " is List<*> && " ++ Scrut ++ ".size == " ++ al_str(xar_proper_list_len(al_cdr(Pat)))), xar_kt_pat_idx_conds(al_cdr(Pat), 0, Scrut, Env, Stbl, nil)));
                                        false -> case is_atom(al_car(Pat)) of
                                            true -> Vinfo_1 = xar_sw_prescan_lookup("__kt_adts", al_str(al_car(Pat)), Env, Stbl),
                                            case (not (Vinfo_1 =:= nil orelse Vinfo_1 =:= [])) of
                                                true -> xar_kt_join_conds(al_cons((Scrut ++ " is " ++ xar_kt_qual_type(al_at(Vinfo_1, 0), al_at(Vinfo_1, 1), Env, Kw) ++ "." ++ al_at(Vinfo_1, 2)), xar_kt_pat_field_conds(al_at(Vinfo_1, 5), al_cdr(Pat), Scrut, Env, Stbl, nil)));
                                                false -> case al_truthy(xar_stbl_has_in_p(al_str(al_car(Pat)), Env, Stbl)) of
                                                    true -> Fnms = xar_kt_collect_field_names(xar_stbl_get_fields_in(al_str(al_car(Pat)), Env, Stbl), Kw, nil),
                                                    xar_kt_join_conds(al_cons((Scrut ++ " is " ++ xar_kt_lookup_pascal(al_str(al_car(Pat)), Env, Stbl, Kw)), xar_kt_pat_field_conds(Fnms, al_cdr(Pat), Scrut, Env, Stbl, nil)));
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

%% Emit Kotlin subjectless `when { ... }` branches for guarded or complex `(match ...)` clauses.
% local
% -spec xar_kt_render_match_when_clauses(string(), any(), string(), integer(), any(), any(), boolean(), boolean(), any()) -> string().
xar_kt_render_match_when_clauses(Scrut, Clauses, Mode, Lvl, Env, Stbl, IsAdt, HasDef, Acc) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true ->
            Pad = xar_kt_indent(Lvl),
            Acc2 = case (al_truthy(HasDef) orelse (Mode =:= "void")) of
                true -> Acc;
                false -> al_cons((Pad ++ "else -> {\n" ++ xar_kt_emit_pass(Mode, al_wrap((Lvl + 1))) ++ Pad ++ "}\n"), Acc)
            end,
            bytes_concat(lists:reverse(Acc2));
        false ->
            Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_kt_render_match_when_clauses(Scrut, Rem, Mode, Lvl, Env, Stbl, IsAdt, HasDef, Acc);
                false ->
                    {values, Pat, HasG, Guard, RawBody} = xar_split_match_clause(Cl),
                    Body = case (RawBody =:= nil orelse RawBody =:= []) of
                        true -> [nil];
                        false -> RawBody
                    end,
                    Pad_1 = xar_kt_indent(Lvl),
                    IsWild = case (Pat =:= '_') of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(IsAdt) of true -> (Pat =:= true); false -> nil end
                    end,
                    Cbase = case al_truthy(IsWild) of
                        true -> "true";
                        false -> xar_kt_pat_cond(Pat, Scrut, Env, Stbl)
                    end,
                    Bnds = case al_truthy(IsWild) of
                        true -> nil;
                        false -> lists:reverse(xar_kt_pat_binds(Pat, Scrut, Env, Stbl, nil))
                    end,
                    IsElse = ((not al_truthy(HasG)) andalso (Cbase =:= "true")),
                    Genv = case al_truthy(HasG) of
                        true -> xar_sw_guard_env(Bnds, Env);
                        false -> Env
                    end,
                    Gstr = case al_truthy(HasG) of
                        true -> xar_kt_render_cond(Guard, Genv, Stbl);
                        false -> nil
                    end,
                    Lhs = case al_truthy(IsElse) of
                        true -> "else";
                        false -> case (not al_truthy(HasG)) of
                            true -> Cbase;
                            false -> case (Cbase =:= "true") of
                                true -> Gstr;
                                false -> (Cbase ++ " && " ++ Gstr)
                            end
                        end
                    end,
                    {values, Env2, Bs} = xar_kt_emit_pat_binds(Bnds, al_wrap((Lvl + 1)), Env, nil),
                    Bstr = xar_kt_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env2, Stbl, nil),
                    xar_kt_render_match_when_clauses(
                        Scrut,
                        case al_truthy(IsElse) of
                            true -> nil;
                            false -> Rem
                        end,
                        Mode,
                        Lvl,
                        Env,
                        Stbl,
                        IsAdt,
                        case HasDef of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> IsElse end,
                        al_cons((Pad_1 ++ Lhs ++ " -> {\n" ++ Bs ++ Bstr ++ Pad_1 ++ "}\n"), Acc)
                    )
            end
    end.

%% Check whether any pattern in `pats` binds a variable in Kotlin matching.
% local
% -spec xar_kt_pats_any_bind_p(any(), any(), any()) -> boolean().
xar_kt_pats_any_bind_p(Pats, Env, Stbl) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> nil;
        false -> case al_truthy(xar_kt_pat_has_bind_p(al_car(Pats), Env, Stbl)) of
            true -> true;
            false -> xar_kt_pats_any_bind_p(al_cdr(Pats), Env, Stbl)
        end
    end.

%% Return true when a Kotlin match pattern binds at least one variable (excluding wildcards, literals, and ADT constructors).
% local
% -spec xar_kt_pat_has_bind_p(any(), any(), any()) -> boolean().
xar_kt_pat_has_bind_p(Pat, Env, Stbl) ->
    case is_atom(Pat) of
        true -> Nm = al_str(Pat),
        ((not (Nm =:= "_")) andalso
            (not (Nm =:= "nil")) andalso
            (not (Nm =:= "t")) andalso
            al_null(xar_sw_prescan_lookup("__kt_adts", Nm, Env, Stbl)));
        false -> case (not (is_list(Pat) andalso Pat =/= [])) of
            true -> nil;
            false -> case (is_atom(al_car(Pat)) andalso (al_car(Pat) =:= quote)) of
                true -> nil;
                false -> xar_kt_pats_any_bind_p(al_cdr(Pat), Env, Stbl)
            end
        end
    end.

%% Prepend reversed elements of `xs` onto `acc` for tail-safe list concatenation.
% local
xar_kt_rev_prepend(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xar_kt_rev_prepend(al_cdr(Xs), al_cons(al_car(Xs), Acc))
    end.

%% Flatten expanded alternatives of a binding `(or ...)` pattern for Kotlin matching.
% local
xar_kt_expand_or_alts(Alts, Env, Stbl, Acc) ->
    case (not (is_list(Alts) andalso Alts =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xar_kt_expand_or_alts(
                al_cdr(Alts),
                Env,
                Stbl,
                xar_kt_rev_prepend(xar_kt_expand_binding_or_pat(al_car(Alts), Env, Stbl), Acc)
            )
    end.

%% Form `(cons h tc)` combinations across `tail-combos` for one head pattern `h`.
% local
xar_kt_pat_prod_one(H, TailCombos, Acc) ->
    case (TailCombos =:= nil orelse TailCombos =:= []) of
        true -> Acc;
        false -> xar_kt_pat_prod_one(H, al_cdr(TailCombos), al_cons(al_cons(H, al_car(TailCombos)), Acc))
    end.

%% Compute the Cartesian product of head pattern choices and tail argument combinations.
% local
xar_kt_pat_product(Heads, TailCombos, Acc) ->
    case (Heads =:= nil orelse Heads =:= []) of
        true -> lists:reverse(Acc);
        false -> xar_kt_pat_product(al_cdr(Heads), TailCombos, xar_kt_pat_prod_one(al_car(Heads), TailCombos, Acc))
    end.

%% Expand each sub-pattern of a compound pattern into argument-list combinations.
% local
xar_kt_expand_pat_args(Args, Env, Stbl) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> [nil];
        false ->
            Hs = xar_kt_expand_binding_or_pat(al_car(Args), Env, Stbl),
            Tcs = xar_kt_expand_pat_args(al_cdr(Args), Env, Stbl),
            case ((is_list(Hs) andalso Hs =/= []) andalso
                al_null(al_cdr(Hs)) andalso
                (is_list(Tcs) andalso Tcs =/= []) andalso
                al_null(al_cdr(Tcs))) of
                true -> [al_cons(al_car(Hs), al_car(Tcs))];
                false -> xar_kt_pat_product(Hs, Tcs, nil)
            end
    end.

%% Expand binding `(or ...)` patterns into per-alternative patterns while keeping non-binding `or` compact.
% local
xar_kt_expand_binding_or_pat(Pat, Env, Stbl) ->
    case ((not (is_list(Pat) andalso Pat =/= [])) orelse
        (not is_atom(al_car(Pat))) orelse
        (al_car(Pat) =:= quote)) of
        true -> [Pat];
        false -> case (al_car(Pat) =:= 'or') of
            true -> case al_truthy(xar_kt_pats_any_bind_p(al_cdr(Pat), Env, Stbl)) of
                true -> xar_kt_expand_or_alts(al_cdr(Pat), Env, Stbl, nil);
                false -> [Pat]
            end;
            false -> case (not al_truthy(xar_kt_pats_any_bind_p(al_cdr(Pat), Env, Stbl))) of
                true -> [Pat];
                false -> Combos = xar_kt_expand_pat_args(al_cdr(Pat), Env, Stbl),
                case ((is_list(Combos) andalso Combos =/= []) andalso al_null(al_cdr(Combos))) of
                    true -> [Pat];
                    false -> xar_map_list(Combos, fun(As) -> al_cons(al_car(Pat), As) end)
                end
            end
        end
    end.

%% Prepend `(cons p tail)` for each expanded pattern `p` onto reversed clause accumulator `acc`.
% local
xar_kt_prepend_expanded(Pats, Tail, Acc) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> Acc;
        false -> xar_kt_prepend_expanded(al_cdr(Pats), Tail, al_cons(al_cons(al_car(Pats), Tail), Acc))
    end.

%% Expand Kotlin match clauses containing binding `(or ...)` patterns into separate per-alternative clauses.
% local
xar_kt_expand_match_clauses(Clauses, Env, Stbl, Acc) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Cl = al_car(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_kt_expand_match_clauses(al_cdr(Clauses), Env, Stbl, al_cons(Cl, Acc));
                false ->
                    Pats = xar_kt_expand_binding_or_pat(al_car(Cl), Env, Stbl),
                    xar_kt_expand_match_clauses(
                        al_cdr(Clauses),
                        Env,
                        Stbl,
                        xar_kt_prepend_expanded(Pats, al_cdr(Cl), Acc)
                    )
            end
    end.

%% Render `(match scrut ...)` as Kotlin `when (scrut)` when unguarded/distinct or `when { ... }` otherwise.
% local
% -spec xar_kt_render_match_stmt(any(), any(), string(), integer(), any(), any()) -> string().
xar_kt_render_match_stmt(Scrut, RawClauses, Mode, Lvl, Env, Stbl) ->
    Clauses = xar_kt_expand_match_clauses(RawClauses, Env, Stbl, nil),
    Pad = xar_kt_indent(Lvl),
    Sstr = xar_indent_cont(xar_kt_render_expr(Scrut, Env, Stbl), Pad),
    IsAdt = xar_match_adt_in_p(Clauses, Env, Stbl),
    IsSimpleVar = is_atom(Scrut),
    UseSubj = xar_kt_when_subj_ok_p(Clauses, Env, Stbl, #{}),
    IsExh = case al_truthy(IsAdt) of true -> xar_kt_adt_exhaustive_p(Clauses, Env, Stbl); false -> nil end,
    case al_truthy(IsSimpleVar) of
        true ->
            case al_truthy(UseSubj) of
                true ->
                    (Pad ++ "when (" ++ Sstr ++ ") {\n" ++ xar_kt_render_match_subj_clauses(
    Sstr,
    Clauses,
    Mode,
    al_wrap((Lvl + 1)),
    Env,
    Stbl,
    IsAdt,
    IsExh,
    nil,
    nil
) ++ Pad ++ "}\n");
                false ->
                    (Pad ++ "when {\n" ++ xar_kt_render_match_when_clauses(
    Sstr,
    Clauses,
    Mode,
    al_wrap((Lvl + 1)),
    Env,
    Stbl,
    IsAdt,
    nil,
    nil
) ++ Pad ++ "}\n")
            end;
        false ->
            {values, Mv, Env2} = xar_kt_env_alloc('__match', Env),
            case al_truthy(UseSubj) of
                true ->
                    (Pad ++ "val " ++ Mv ++ " = " ++ Sstr ++ "\n" ++ Pad ++ "when (" ++ Mv ++ ") {\n" ++ xar_kt_render_match_subj_clauses(
    Mv,
    Clauses,
    Mode,
    al_wrap((Lvl + 1)),
    Env2,
    Stbl,
    IsAdt,
    IsExh,
    nil,
    nil
) ++ Pad ++ "}\n");
                false -> (Pad ++ "val " ++ Mv ++ " = " ++ Sstr ++ "\n" ++ Pad ++ "when {\n" ++ xar_kt_render_match_when_clauses(Mv, Clauses, Mode, al_wrap((Lvl + 1)), Env2, Stbl, IsAdt, nil, nil) ++ Pad ++ "}\n")
            end
    end.

%% Render `(recv-match ...)` in Kotlin via `alRecv()` / `alRecvTimeout(...)` followed by pattern matching.
% local
% -spec xar_kt_render_recv_match_stmt(any(), string(), integer(), any(), any()) -> string().
xar_kt_render_recv_match_stmt(Clauses, Mode, Lvl, Env, Stbl) ->
    {values, Pcls, HasAfter, ToE, Abody} = xar_split_recv_clauses(Clauses, nil),
    Pad = xar_kt_indent(Lvl),
    case (not al_truthy(HasAfter)) of
        true ->
            {values, Mv, Env2} = xar_kt_env_alloc('__msg', Env),
            (Pad ++ "val " ++ Mv ++ " = alRecv() // recv-match\n" ++ case (Pcls =:= nil orelse Pcls =:= []) of
    true -> xar_kt_emit_pass(Mode, Lvl);
    false -> xar_kt_render_match_stmt(al_sym(Mv), Pcls, Mode, Lvl, Env2, Stbl)
end);
        false ->
            {values, Mv_1, Env2_1} = xar_kt_env_alloc('__msg', Env),
            Tstr = xar_kt_render_expr(ToE, Env, Stbl),
            Astr = xar_kt_render_stmts(Abody, Mode, al_wrap((Lvl + 1)), Env2_1, Stbl, nil),
            Mstr = case (Pcls =:= nil orelse Pcls =:= []) of
                true -> xar_kt_emit_pass(Mode, al_wrap((Lvl + 1)));
                false -> xar_kt_render_match_stmt(al_sym(Mv_1), Pcls, Mode, al_wrap((Lvl + 1)), Env2_1, Stbl)
            end,
            (Pad ++ "val " ++ Mv_1 ++ " = alRecvTimeout(" ++ Tstr ++ ") // recv-match\n" ++ Pad ++ "if (" ++ Mv_1 ++ " == null) {\n" ++ Astr ++ Pad ++ "} else {\n" ++ Mstr ++ Pad ++ "}\n")
    end.

%% Render a single tail, expression, or void Kotlin statement form.
% local
% -spec xar_kt_render_one_stmt(any(), string(), integer(), any(), any(), any()) -> string().
xar_kt_render_one_stmt(Cur, Mode, Lvl, Env, Stbl, Acc) ->
    case (not ((is_list(Cur) andalso Cur =/= []) andalso is_atom(al_car(Cur)))) of
        true -> bytes_concat(lists:reverse(al_cons(xar_kt_emit_ret_str(xar_kt_render_expr(Cur, Env, Stbl), Mode, Lvl), Acc)));
        false ->
            Hn = al_str(al_car(Cur)),
            Args = al_cdr(Cur),
            case (Hn =:= "progn") of
                true -> case (Args =:= nil orelse Args =:= []) of
                    true -> bytes_concat(lists:reverse(al_cons(xar_kt_emit_pass(Mode, Lvl), Acc)));
                    false -> xar_kt_render_stmts(Args, Mode, Lvl, Env, Stbl, Acc)
                end;
                false -> case (Hn =:= "with-arena") of
                    true -> Pad = xar_kt_indent(Lvl),
                    bytes_concat(
                        lists:reverse(al_cons((Pad ++ "// with-arena\n" ++ xar_kt_render_stmts(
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
                            true -> bytes_concat(lists:reverse(al_cons(xar_kt_emit_pass(Mode, Lvl), Acc)));
                            false ->
                                Bnds = al_car(Args),
                                Body = case al_null(al_cdr(Args)) of
                                    true -> [nil];
                                    false -> al_cdr(Args)
                                end,
                                case (not al_truthy(xar_proper_list_p(Bnds))) of
                                    true -> xar_kt_render_stmts(Body, Mode, Lvl, Env, Stbl, Acc);
                                    false ->
                                        {values, Pbnds, Env2, Stbl2} = xar_kt_let_prep_loop(Bnds, Body, Env, Env, Stbl, nil),
                                        Cmt = case (Hn =:= "par-let") of
                                            true -> (xar_kt_indent(Lvl) ++ "// par-let\n");
                                            false -> ""
                                        end,
                                        Bstr = (Cmt ++ xar_kt_emit_let_bnds(Pbnds, Lvl, nil)),
                                        xar_kt_render_stmts(Body, Mode, Lvl, Env2, Stbl2, al_cons(Bstr, Acc))
                                end
                        end;
                        false -> case (Hn =:= "let*") of
                            true -> case (not (is_list(Args) andalso Args =/= [])) of
                                true -> bytes_concat(lists:reverse(al_cons(xar_kt_emit_pass(Mode, Lvl), Acc)));
                                false ->
                                    Bnds_1 = al_car(Args),
                                    Body_1 = case al_null(al_cdr(Args)) of
                                        true -> [nil];
                                        false -> al_cdr(Args)
                                    end,
                                    case (not al_truthy(xar_proper_list_p(Bnds_1))) of
                                        true -> xar_kt_render_stmts(Body_1, Mode, Lvl, Env, Stbl, Acc);
                                        false ->
                                            {values, Env2_1, Stbl2_1, Bstr_1} = xar_kt_letstar_emit_loop(Bnds_1, Body_1, Lvl, Env, Stbl, nil),
                                            xar_kt_render_stmts(Body_1, Mode, Lvl, Env2_1, Stbl2_1, al_cons(Bstr_1, Acc))
                                    end
                            end;
                            false -> case al_truthy(xar_str_eq2(Hn, "mv-let", "bind")) of
                                true -> case (not ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args)))) of
                                    true -> bytes_concat(lists:reverse(al_cons(xar_kt_emit_pass(Mode, Lvl), Acc)));
                                    false ->
                                        Body_2 = case al_null(al_cdr(al_cdr(Args))) of
                                            true -> [nil];
                                            false -> al_cdr(al_cdr(Args))
                                        end,
                                        {values, Env2_2, Bstr_2} = xar_kt_emit_mvlet(al_car(Args), al_car(al_cdr(Args)), Body_2, Lvl, Env, Stbl),
                                        xar_kt_render_stmts(Body_2, Mode, Lvl, Env2_2, Stbl, al_cons(Bstr_2, Acc))
                                end;
                                false -> case ((Hn =:= "if") andalso (xar_proper_list_len(Args) >= 2)) of
                                    true -> Els = case al_pairp(al_cdr(al_cdr(Args))) of
                                        true -> al_car(al_cdr(al_cdr(Args)));
                                        false -> nil
                                    end,
                                    bytes_concat(lists:reverse(al_cons(xar_kt_render_if_chain(al_car(Args), al_car(al_cdr(Args)), Els, Mode, Lvl, Env, Stbl, true, nil), Acc)));
                                    false -> case (Hn =:= "cond") of
                                        true -> bytes_concat(lists:reverse(al_cons(xar_kt_render_cond_stmt(Args, Mode, Lvl, Env, Stbl), Acc)));
                                        false -> case (Hn =:= "->>") of
                                            true -> xar_kt_render_stmts([xar_desugar_thread(Args, Env)], Mode, Lvl, Env, Stbl, Acc);
                                            false -> case (Hn =:= "case") of
                                                true -> case (not (is_list(Args) andalso Args =/= [])) of
                                                    true -> bytes_concat(lists:reverse(al_cons(xar_kt_emit_pass(Mode, Lvl), Acc)));
                                                    false -> bytes_concat(lists:reverse(al_cons(xar_kt_render_case_stmt(al_car(Args), al_cdr(Args), Mode, Lvl, Env, Stbl), Acc)))
                                                end;
                                                false -> case (Hn =:= "match") of
                                                    true -> case (not (is_list(Args) andalso Args =/= [])) of
                                                        true -> bytes_concat(lists:reverse(al_cons(xar_kt_emit_pass(Mode, Lvl), Acc)));
                                                        false -> bytes_concat(lists:reverse(al_cons(xar_kt_render_match_stmt(al_car(Args), al_cdr(Args), Mode, Lvl, Env, Stbl), Acc)))
                                                    end;
                                                    false -> case (Hn =:= "recv-match") of
                                                        true -> bytes_concat(lists:reverse(al_cons(xar_kt_render_recv_match_stmt(Args, Mode, Lvl, Env, Stbl), Acc)));
                                                        false -> case (Hn =:= "error") of
                                                            true -> Vals = xar_kt_render_expr_list(Args, Env, Stbl, nil),
                                                            bytes_concat(lists:reverse(al_cons((xar_kt_indent(Lvl) ++ "error(" ++ al_list_head_or(Vals, "\"error\"") ++ ")\n"), Acc)));
                                                            false -> case (Hn =:= "setq") of
                                                                true -> case (not ((xar_proper_list_len(Args) =:= 2) andalso is_atom(al_car(Args)))) of
                                                                    true -> bytes_concat(lists:reverse(al_cons(xar_kt_emit_pass(Mode, Lvl), Acc)));
                                                                    false ->
                                                                        Pad_1 = xar_kt_indent(Lvl),
                                                                        Vnm = xar_kt_env_lookup(al_str(al_car(Args)), Env, Stbl),
                                                                        Val = xar_indent_cont(xar_kt_render_expr(al_car(al_cdr(Args)), Env, Stbl), Pad_1),
                                                                        Tail = case (Mode =:= "void") of
                                                                            true -> "";
                                                                            false -> xar_kt_emit_ret_str(Vnm, Mode, Lvl)
                                                                        end,
                                                                        bytes_concat(lists:reverse(al_cons((Pad_1 ++ Vnm ++ " = " ++ Val ++ "\n" ++ Tail), Acc)))
                                                                end;
                                                                false -> case (Hn =:= "while") of
                                                                    true -> case (not (is_list(Args) andalso Args =/= [])) of
                                                                        true -> bytes_concat(lists:reverse(al_cons(xar_kt_emit_pass(Mode, Lvl), Acc)));
                                                                        false ->
                                                                            Pad_2 = xar_kt_indent(Lvl),
                                                                            Cstr = xar_indent_cont(xar_kt_render_cond(al_car(Args), Env, Stbl), Pad_2),
                                                                            Bstr_3 = xar_kt_render_stmts(al_cdr(Args), "void", al_wrap((Lvl + 1)), Env, Stbl, nil),
                                                                            Tail_1 = case (Mode =:= "void") of
                                                                                true -> "";
                                                                                false -> xar_kt_emit_ret_str("null", Mode, Lvl)
                                                                            end,
                                                                            bytes_concat(lists:reverse(al_cons((Pad_2 ++ "while (" ++ Cstr ++ ") {\n" ++ Bstr_3 ++ Pad_2 ++ "}\n" ++ Tail_1), Acc)))
                                                                    end;
                                                                    false -> Es0 = xar_kt_render_expr(Cur, Env, Stbl),
                                                                    Es = case (((Mode =:= "ret-typed") orelse (Mode =:= "expr-typed")) andalso
                                                                        (not (Stbl =:= nil orelse Stbl =:= [])) andalso
                                                                        al_truthy(maps:get("__kt_ret_long", Stbl, nil)) andalso
                                                                        al_truthy(xar_t15_kt_len_call_p(Cur))) of
                                                                        true -> (Es0 ++ ".toLong()");
                                                                        false -> Es0
                                                                    end,
                                                                    bytes_concat(lists:reverse(al_cons(xar_kt_emit_ret_str(Es, Mode, Lvl), Acc)))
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

%% Render a sequence of Alien body forms into Kotlin statements in return, expression, or void mode.
% -spec xar_kt_render_stmts(any(), string(), integer(), any(), any(), any()) -> string().
xar_kt_render_stmts(Stmts, Mode, Lvl, Env, Stbl, Acc) ->
    case (not (is_list(Stmts) andalso Stmts =/= [])) of
        true -> bytes_concat(lists:reverse(al_cons(xar_kt_emit_pass(Mode, Lvl), Acc)));
        false ->
            Cur = al_car(Stmts),
            Rem = al_cdr(Stmts),
            case (is_list(Rem) andalso Rem =/= []) of
                true ->
                    S1 = xar_kt_render_one_stmt(Cur, "void", Lvl, Env, Stbl, nil),
                    xar_kt_render_stmts(Rem, Mode, Lvl, Env, Stbl, al_cons(S1, Acc));
                false -> xar_kt_render_one_stmt(Cur, Mode, Lvl, Env, Stbl, Acc)
            end
    end.

%% Allocate a Kotlin function parameter name, renaming bare `_` to a valid identifier (`_unused`) since Kotlin forbids `fun f(_: T)`.
% local
xar_kt_alloc_fn_param(Sym, Env) ->
    case (is_atom(Sym) andalso (not (al_str(Sym) =:= "_"))) of
        true -> xar_kt_env_alloc(Sym, Env);
        false -> xar_kt_env_alloc('_unused', Env)
    end.

%% Bind function/lambda parameters into Kotlin scope, collecting names, types, `&rest` flag, refinements, and `!unique`.
% local
xar_kt_bind_params_loop(Ps, IsMacro, Env, Stbl, AccN, AccT, AccP, AccU) ->
    Kw = xar_env_kw(Env),
    case (Ps =:= nil orelse Ps =:= []) of
        true -> {values, lists:reverse(AccN), lists:reverse(AccT), nil, lists:reverse(AccP), lists:reverse(AccU), Env};
        false -> case ((is_list(Ps) andalso Ps =/= []) andalso
            is_atom(al_car(Ps)) andalso
            (string:lowercase(al_str(al_car(Ps))) =:= "&rest")) of
            true -> case al_pairp(al_cdr(Ps)) of
                true ->
                    {values, Sym, HasTy, Ty, HasPred, Pred} = xar_split_typed_param(al_car(al_cdr(Ps))),
                    {values, Nm, Env2} = xar_kt_alloc_fn_param(Sym, Env),
                    Tys = case al_truthy(HasTy) of
                        true -> xar_kt_render_type(xar_rest_elem_ty(Ty, Env, Stbl), Kw, Env, Stbl);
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
                {values, Nm_1, Env2_1} = xar_kt_alloc_fn_param(Sym_1, Env),
                Tys_1 = case al_truthy(HasTy_1) of
                    true -> xar_kt_render_type(xar_t21_bor_erase(Ty_1), Kw, Env, Stbl);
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
                xar_kt_bind_params_loop(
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
                    true -> {values, Nm_2, Env2_2} = xar_kt_alloc_fn_param(Ps, Env),
                    {values, lists:reverse(al_cons(Nm_2, AccN)), lists:reverse(al_cons("Any?", AccT)), IsMacro, lists:reverse(AccP), lists:reverse(AccU), Env2_2};
                    false -> {values, lists:reverse(AccN), lists:reverse(AccT), nil, lists:reverse(AccP), lists:reverse(AccU), Env}
                end
            end
        end
    end.

%% Bind a parameter list in a fresh local used-set and merge bound names into the outer scope.
xar_kt_bind_params(Params, IsMacro, Env0, Stbl) ->
    TopUsed = xar_env_used(Env0),
    ParamEnv0 = xar_env_with_used(Env0, #{}),
    {values, Pnames, Ptypes, HasRest, Preqs, UniqPs, Env1Raw} = xar_kt_bind_params_loop(Params, IsMacro, ParamEnv0, Stbl, nil, nil, nil, nil),
    Env1 = xar_env_with_used(Env1Raw, xar_merge_used_loop(maps:keys(xar_env_used(Env1Raw)), TopUsed)),
    {values, Pnames, Ptypes, HasRest, Preqs, UniqPs, Env1}.

%% Format Kotlin function parameter declarations (`a: Long`, or `vararg rest: T` for `&rest`).
% local
% -spec xar_kt_fmt_fn_params(any(), any(), any(), any()) -> string().
xar_kt_fmt_fn_params(Pnames, Ptypes, HasRest, Acc) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            Nm = al_car(Pnames),
            Ty = al_car(Ptypes),
            IsLast = al_null(al_cdr(Pnames)),
            Entry = case (al_truthy(HasRest) andalso al_truthy(IsLast)) of
                true -> ("vararg " ++ Nm ++ ": " ++ Ty);
                false -> (Nm ++ ": " ++ Ty)
            end,
            xar_kt_fmt_fn_params(al_cdr(Pnames), al_cdr(Ptypes), HasRest, al_cons(Entry, Acc))
    end.

%% Emit Kotlin `require(...)` or `check(...)` contract assertions at indentation `lvl`.
% local
% -spec xar_kt_render_contracts(any(), string(), string(), integer(), any(), any(), any()) -> string().
xar_kt_render_contracts(Exprs, FnNm, Kind, Lvl, Env, Stbl, Acc) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Es = xar_kt_render_cond(al_car(Exprs), Env, Stbl),
            Line = (xar_kt_indent(Lvl) ++ FnNm ++ "(" ++ Es ++ ") { \"" ++ Kind ++ " contract failed\" }\n"),
            xar_kt_render_contracts(al_cdr(Exprs), FnNm, Kind, Lvl, Env, Stbl, al_cons(Line, Acc))
    end.

%% Emit Kotlin `// decreases: ...` contract notes at indentation `lvl`.
% local
% -spec xar_kt_render_contract_cmts(any(), string(), integer(), any(), any(), any()) -> string().
xar_kt_render_contract_cmts(Exprs, Kind, Lvl, Env, Stbl, Acc) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Es = xar_sanitize_comment(xar_kt_render_expr(al_car(Exprs), Env, Stbl), nil),
            Line = (xar_kt_indent(Lvl) ++ "// " ++ Kind ++ ": " ++ Es ++ "\n"),
            xar_kt_render_contract_cmts(al_cdr(Exprs), Kind, Lvl, Env, Stbl, al_cons(Line, Acc))
    end.

%% Render a Kotlin function body, wrapping in a `val result = ...` check block when `ensures` contracts exist.
% local
% -spec xar_kt_render_fn_body(any(), string(), string(), integer(), any(), any(), any()) -> string().
xar_kt_render_fn_body(Body, RetMode, RetAnn, Lvl, Ens, Env1, Stbl) ->
    case (Ens =:= nil orelse Ens =:= []) of
        true -> xar_kt_render_stmts(Body, RetMode, Lvl, Env1, Stbl, nil);
        false ->
            {values, ResNm, EnvEns} = xar_kt_env_alloc(result, Env1),
            Pad = xar_kt_indent(Lvl),
            ResBind = case (al_null(al_cdr(Body)) andalso (not al_truthy(xar_go_compound_form_p(al_car(Body))))) of
                true -> (Pad ++ "val " ++ ResNm ++ " = " ++ xar_kt_render_expr(al_car(Body), Env1, Stbl) ++ "\n");
                false ->
                    (Pad ++ "val " ++ ResNm ++ ": " ++ RetAnn ++ " = run {\n" ++ xar_kt_render_stmts(
    Body,
    case (RetMode =:= "ret-typed") of
        true -> "expr-typed";
        false -> "expr"
    end,
    al_wrap((Lvl + 1)),
    Env1,
    Stbl,
    nil
) ++ Pad ++ "}\n")
            end,
            (ResBind ++ xar_kt_render_contracts(Ens, "check", "ensures", Lvl, EnvEns, Stbl, nil) ++ Pad ++ "return " ++ ResNm ++ "\n")
    end.

%% Record `Boolean` and `String`-typed Kotlin parameters in `stbl` so conditions and `len` lower natively.
xar_kt_record_param_types(Pnames, Ptypes, Stbl) ->
    case ((Pnames =:= nil orelse Pnames =:= []) orelse (Ptypes =:= nil orelse Ptypes =:= [])) of
        true -> Stbl;
        false ->
            Nm = al_car(Pnames),
            Ty = al_car(Ptypes),
            S1 = case (Ty =:= "Boolean") of
                true -> xar_kt_put_in(Stbl, "__kt_lbools", Nm, true);
                false -> Stbl
            end,
            S2 = case al_truthy(xar_kt_is_string_ty_p(Ty)) of
                true -> xar_kt_put_in(S1, "__kt_lstrs", Nm, true);
                false -> S1
            end,
            xar_kt_record_param_types(al_cdr(Pnames), al_cdr(Ptypes), S2)
    end.

%% Render a `def`/`def-`/`defun`/`defmacro` form as an idiomatic Kotlin `fun` or `private fun`.
% local
% -spec xar_kt_render_defun_env(any(), string(), integer(), any(), any()) -> string().
xar_kt_render_defun_env(Form, KindTag, Lvl, Env0, Stbl) ->
    {values, _FnSym, FnRaw, Tparams0} = xar_split_fn_hdr(al_car(al_cdr(Form))),
    {values, TparamsAll, Evars} = xar_partition_tparams(Tparams0),
    Lenvs = xar_t12_len_tparams(Form, TparamsAll),
    Tparams = xar_t12_strip_len_tps(TparamsAll, Lenvs, nil),
    Params = al_car(al_cdr(al_cdr(Form))),
    Rest = al_cdr(al_cdr(al_cdr(Form))),
    Kw = xar_env_kw(Env0),
    Pad = xar_kt_indent(Lvl),
    FnName = xar_kt_sanitize_ident(FnRaw, Kw),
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
    Vis = case (KindTag =:= "local") of
        true -> "private ";
        false -> case (KindTag =:= "override") of
            true -> "override ";
            false -> ""
        end
    end,
    case (not ((Params =:= nil orelse Params =:= []) orelse
        (is_list(Params) andalso Params =/= []) orelse
        is_atom(Params))) of
        true -> (Pad ++ Vis ++ "val " ++ FnName ++ " = " ++ xar_kt_render_expr(Params, Env0, Stbl) ++ "\n\n");
        false ->
            {values, TvarsAll, Wparams, StblW} = xar_t15_kt_prep_where(xar_t15_where(al_car(al_cdr(Form))), Tvars, Params, Tpset, Env0, StblTp),
            {values, HasRet, RawRet, HasCap, CapSpec, Reqs0, Ens0, Decs, Body} = xar_split_defun_parts_ev(Rest, Evset),
            {values, RetTyExpr, HasRpred, Rpred} = case al_truthy(HasRet) of
                true -> xar_split_ret_refinement_tp(RawRet, StblW, Tpset, ModCtx);
                false -> {values, nil, nil, nil}
            end,
            {values, Pnames, Ptypes, HasRest, ParamReqs, UniqPs, Env1} = xar_kt_bind_params(Params, (KindTag =:= "macro"), Env0, StblW),
            Tdecl = case (TvarsAll =:= nil orelse TvarsAll =:= []) of
                true -> "";
                false -> ("<" ++ string_join(TvarsAll, ", ") ++ "> ")
            end,
            StblM = al_put(al_put(al_put(StblW, "__kt_lbools", #{}), "__kt_lstrs", #{}), "__kt_muts", xar_sk_collect_muts(Body, #{})),
            StblFn0 = xar_stbl_with_param_tys(xar_kt_record_param_types(Pnames, Ptypes, StblM), Params),
            Reqs = xar_append_fast(ParamReqs, Reqs0),
            Ens = case al_truthy(HasRpred) of
                true -> al_cons(Rpred, Ens0);
                false -> Ens0
            end,
            RetAnn = case al_truthy(HasRet) of
                true -> xar_kt_render_type_tp(RetTyExpr, Kw, Env1, StblFn0, Tpset);
                false -> "Any?"
            end,
            StblFn = case (RetAnn =:= "Long") of
                true -> al_put(StblFn0, "__kt_ret_long", true);
                false -> StblFn0
            end,
            RetMode = case (RetAnn =:= "Any?") of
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
            Pstr = xar_t15_sk_join_params(Wparams, xar_kt_fmt_fn_params(Pnames, Ptypes, HasRest, nil)),
            Blvl = al_wrap((Lvl + 1)),
            (MCmt ++ CCmt ++ UCmt ++ Pad ++ Vis ++ "fun " ++ Tdecl ++ FnName ++ "(" ++ Pstr ++ "): " ++ RetAnn ++ " {\n" ++ xar_kt_render_contract_cmts(Decs, "decreases", Blvl, Env1, StblFn, nil) ++ xar_kt_render_contracts(Reqs, "require", "requires", Blvl, Env1, StblFn, nil) ++ xar_kt_render_fn_body(Body, RetMode, RetAnn, Blvl, Ens, Env1, StblFn) ++ Pad ++ "}\n\n")
    end.

%% Format Kotlin `data class` constructor properties (`val field: Type`).
% local
% -spec xar_kt_struct_prop_list(any(), any(), any(), any(), any(), integer(), any()) -> any().
xar_kt_struct_prop_list(Fields, Env, Stbl, Kw, Tpset, Idx, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            {values, Fsym, HasTy, Ty} = xar_split_typed_item(al_car(Fields)),
            Fnm = case is_atom(Fsym) of
                true -> xar_kt_field_ident(al_str(Fsym), Kw);
                false -> ("v" ++ al_str(Idx))
            end,
            Fty = case al_truthy(HasTy) of
                true -> xar_kt_render_type_tp(Ty, Kw, Env, Stbl, Tpset);
                false -> "Any?"
            end,
            xar_kt_struct_prop_list(
                al_cdr(Fields),
                Env,
                Stbl,
                Kw,
                Tpset,
                al_wrap((Idx + 1)),
                al_cons(("val " ++ Fnm ++ ": " ++ Fty), Acc)
            )
    end.

%% Render `(struct ...)` / `(defstruct ...)` as a Kotlin `data class` (or `class` when empty).
% local
% -spec xar_kt_render_struct_env(any(), integer(), any(), any()) -> string().
xar_kt_render_struct_env(Form, Lvl, Env, Stbl) ->
    {values, _Ssym, SnameRaw, Tparams} = xar_split_type_hdr(al_car(al_cdr(Form))),
    Kw = xar_env_kw(Env),
    Pad = xar_kt_indent(Lvl),
    Cname = xar_kt_lookup_pascal(SnameRaw, Env, Stbl, Kw),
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
    Props = xar_kt_struct_prop_list(Fields, Env, StblTp, Kw, Tpset, 0, nil),
    case (Props =:= nil orelse Props =:= []) of
        true -> (Pad ++ "class " ++ Cname ++ Tdecl ++ "\n\n");
        false -> case ((xar_proper_list_len(Props) =< 2) andalso (al_len(string_join(Props, ", ")) =< 72)) of
            true -> (Pad ++ "data class " ++ Cname ++ Tdecl ++ "(" ++ string_join(Props, ", ") ++ ")\n\n");
            false -> Pad1 = xar_kt_indent(al_wrap((Lvl + 1))),
            (Pad ++ "data class " ++ Cname ++ Tdecl ++ "(\n" ++ Pad1 ++ string_join(Props, (",\n" ++ Pad1)) ++ "\n" ++ Pad ++ ")\n\n")
        end
    end.

%% Check whether a type expression places any declared type variable in a contravariant `(fn (args...) ...)` parameter position.
% local
% -spec xar_kt_contra_ty_p(any(), any()) -> boolean().
xar_kt_contra_ty_p(Ty, Tpset) ->
    case (not (is_list(Ty) andalso Ty =/= [])) of
        true -> nil;
        false -> case (is_atom(al_car(Ty)) andalso
            al_truthy(xar_str_eq2(string:lowercase(al_str(al_car(Ty))), "fn", "function")) andalso
            al_pairp(al_cdr(Ty))) of
            true -> case xar_kt_mentions_any_tp_p(al_car(al_cdr(Ty)), Tpset) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_pairp(al_cdr(al_cdr(Ty))) of
                        true ->
                            xar_kt_contra_ty_p(al_car(al_cdr(al_cdr(Ty))), Tpset);
                        false -> nil
                    end
            end;
            false -> case xar_kt_contra_ty_p(al_car(Ty), Tpset) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xar_kt_contra_ty_p(al_cdr(Ty), Tpset)
            end
        end
    end.

%% Check whether a type expression mentions any type parameter key in `tpset`.
% local
% -spec xar_kt_mentions_any_tp_p(any(), any()) -> boolean().
xar_kt_mentions_any_tp_p(Ty, Tpset) ->
    case (Tpset =:= nil orelse Tpset =:= []) of
        true -> nil;
        false -> case is_atom(Ty) of
            true -> maps:is_key(string:lowercase(al_str(Ty)), Tpset);
            false -> case (is_list(Ty) andalso Ty =/= []) of
                true -> case xar_kt_mentions_any_tp_p(al_car(Ty), Tpset) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xar_kt_mentions_any_tp_p(al_cdr(Ty), Tpset)
                end;
                false -> nil
            end
        end
    end.

%% Build `<out A, out B>` or `<A, B>` type parameter header for a Kotlin `sealed interface`.
% local
% -spec xar_kt_fmt_sealed_tparams(any(), boolean()) -> string().
xar_kt_fmt_sealed_tparams(Tvars, Covar) ->
    case (Tvars =:= nil orelse Tvars =:= []) of
        true -> "";
        false ->
            ("<" ++ string_join(
    xar_map_list(
        Tvars,
        fun(V) -> case al_truthy(Covar) of
                true -> ("out " ++ V);
                false -> V
            end end
    ),
    ", "
) ++ ">")
    end.

%% Build `<Nothing, ...>` supertype arguments for a covariant Kotlin `data object` ADT variant.
% local
% -spec xar_kt_nothing_args(any()) -> string().
xar_kt_nothing_args(Tvars) ->
    case (Tvars =:= nil orelse Tvars =:= []) of
        true -> "";
        false -> ("<" ++ string_join(xar_map_list(Tvars, fun(_V) -> "Nothing" end), ", ") ++ ">")
    end.

%% Render each variant of a `(data ...)` declaration inside a Kotlin `sealed interface`.
% local
% -spec xar_kt_render_data_variants(any(), integer(), string(), any(), boolean(), any(), any(), any(), any(), any()) -> string().
xar_kt_render_data_variants(Vs, Lvl, Tname, Tvars, Covar, Env, Stbl, Kw, Tpset, Acc) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            V = al_car(Vs),
            Vraw = case (is_list(V) andalso V =/= []) of
                true -> al_str(al_car(V));
                false -> al_str(V)
            end,
            Vcls = xar_kt_pascal_ident(Vraw, Kw),
            Fields = case (is_list(V) andalso V =/= []) of
                true -> al_cdr(V);
                false -> nil
            end,
            Pad = xar_kt_indent(Lvl),
            Tuse = case (Tvars =:= nil orelse Tvars =:= []) of
                true -> "";
                false -> ("<" ++ string_join(Tvars, ", ") ++ ">")
            end,
            Tdecl = xar_kt_fmt_sealed_tparams(Tvars, Covar),
            Line = case (Fields =:= nil orelse Fields =:= []) of
                true ->
                    case ((Tvars =:= nil orelse Tvars =:= []) orelse al_truthy(Covar)) of
                        true -> (Pad ++ "data object " ++ Vcls ++ " : " ++ Tname ++ xar_kt_nothing_args(Tvars) ++ "\n");
                        false -> (Pad ++ "class " ++ Vcls ++ Tdecl ++ " : " ++ Tname ++ Tuse ++ "\n")
                    end;
                false ->
                    Props = xar_kt_struct_prop_list(Fields, Env, Stbl, Kw, Tpset, 0, nil),
                    (Pad ++ "data class " ++ Vcls ++ Tdecl ++ "(" ++ string_join(Props, ", ") ++ ") : " ++ Tname ++ Tuse ++ "\n")
            end,
            xar_kt_render_data_variants(
                al_cdr(Vs),
                Lvl,
                Tname,
                Tvars,
                Covar,
                Env,
                Stbl,
                Kw,
                Tpset,
                al_cons(Line, Acc)
            )
    end.

%% Render `(data ...)` as an idiomatic Kotlin `sealed interface` with nested `data class` / `data object` variants.
% local
% -spec xar_kt_render_data_env(any(), integer(), any(), any()) -> string().
xar_kt_render_data_env(Form, Lvl, Env, Stbl) ->
    {values, _Tsym, TnameRaw, Tparams} = xar_split_type_hdr(al_car(al_cdr(Form))),
    Kw = xar_env_kw(Env),
    Pad = xar_kt_indent(Lvl),
    Tname = xar_kt_lookup_pascal(TnameRaw, Env, Stbl, Kw),
    Vs = al_cdr(al_cdr(Form)),
    {values, Tvars, Tpset} = xar_disambig_tparams(Tparams, Kw, true),
    StblTp = xar_stbl_with_hdr_params(Stbl, Tpset, Tparams),
    Covar = ((not (Tvars =:= nil orelse Tvars =:= [])) andalso
        (not al_truthy(xar_kt_contra_ty_p(Vs, Tpset)))),
    Tdecl = xar_kt_fmt_sealed_tparams(Tvars, Covar),
    (Pad ++ "sealed interface " ++ Tname ++ Tdecl ++ " {\n" ++ xar_kt_render_data_variants(
    Vs,
    al_wrap((Lvl + 1)),
    Tname,
    Tvars,
    Covar,
    Env,
    StblTp,
    Kw,
    Tpset,
    nil
) ++ Pad ++ "}\n\n").

%% Render `(type Alias Target)` as a Kotlin `typealias`.
% local
% -spec xar_kt_render_type_alias_env(any(), integer(), any(), any()) -> string().
xar_kt_render_type_alias_env(Form, Lvl, Env, Stbl) ->
    {values, _Tsym, TnameRaw, Tparams} = xar_split_type_hdr(al_car(al_cdr(Form))),
    Kw = xar_env_kw(Env),
    Pad = xar_kt_indent(Lvl),
    Cname = xar_kt_lookup_pascal(TnameRaw, Env, Stbl, Kw),
    {values, Tvars, Tpset} = xar_disambig_tparams(Tparams, Kw, true),
    Tdecl = case (Tvars =:= nil orelse Tvars =:= []) of
        true -> "";
        false -> ("<" ++ string_join(Tvars, ", ") ++ ">")
    end,
    StblTp = xar_stbl_with_hdr_params(Stbl, Tpset, Tparams),
    Rhs = xar_kt_render_type_tp(al_car(al_cdr(al_cdr(Form))), Kw, Env, StblTp, Tpset),
    (Pad ++ "typealias " ++ Cname ++ Tdecl ++ " = " ++ Rhs ++ "\n\n").

%% Render trait method signatures inside a Kotlin `interface`.
% local
% -spec xar_kt_trait_methods(any(), integer(), any(), any(), any(), any(), any()) -> string().
xar_kt_trait_methods(Ms, Lvl, Env, Stbl, Kw, Tpset, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            {values, Mraw, Params, HasRet, Ret} = xar_trait_method_parts(al_car(Ms)),
            {values, Pn, Pt, _Hr, _Pr, _Uq, _E2} = xar_kt_bind_params(Params, nil, Env, Stbl),
            Rty = case al_truthy(HasRet) of
                true -> xar_kt_render_type_tp(Ret, Kw, Env, Stbl, Tpset);
                false -> "Any?"
            end,
            xar_kt_trait_methods(
                al_cdr(Ms),
                Lvl,
                Env,
                Stbl,
                Kw,
                Tpset,
                al_cons((xar_kt_indent(Lvl) ++ "fun " ++ xar_kt_sanitize_ident(Mraw, Kw) ++ "(" ++ xar_kt_fmt_fn_params(Pn, Pt, nil, nil) ++ "): " ++ Rty ++ "\n"), Acc)
            )
    end.

%% Render a `(trait ...)` declaration as a Kotlin `interface` (dispatching Wave-T15 traits to multi-param/assoc interfaces).
% local
% -spec xar_kt_render_trait_env(any(), integer(), any(), any()) -> string().
xar_kt_render_trait_env(F, Lvl, Env, Stbl) ->
    case al_truthy(xar_t18b_trait_is_dyn_p(F)) of
        true -> xar_t18b_kt_dyn_trait(F, Lvl, Env, Stbl);
        false -> case al_truthy(xar_t15_trait_p(F)) of
            true -> (xar_t18b_trait_eff_comment(F, (xar_kt_indent(Lvl) ++ "// ")) ++ xar_t15_kt_render_trait(F, Lvl, Env, Stbl));
            false -> {values, Traw, Tyvar} = xar_trait_hdr(F),
            Kw = xar_env_kw(Env),
            Pad = xar_kt_indent(Lvl),
            Tname = xar_kt_lookup_pascal(Traw, Env, Stbl, Kw),
            Tv = case (Tyvar =:= "") of
                true -> "";
                false -> xar_kt_pascal_ident(Tyvar, Kw)
            end,
            Tpset = case (Tyvar =:= "") of
                true -> nil;
                false -> al_put(#{}, Tyvar, Tv)
            end,
            StblTp = xar_stbl_with_tpset(Stbl, Tpset),
            (xar_t18b_trait_eff_comment(F, (Pad ++ "// ")) ++ Pad ++ "interface " ++ Tname ++ case (Tv =:= "") of
    true -> "";
    false -> ("<" ++ Tv ++ ">")
end ++ " {\n" ++ xar_kt_trait_methods(xar_trait_methods(F), al_wrap((Lvl + 1)), Env, StblTp, Kw, Tpset, nil) ++ Pad ++ "}\n\n")
        end
    end.

%% Extract bare type-parameter symbols from a parameterized impl's constraint list (`((s Store))` -> `(s)`).
% local
xar_kt_impl_tp_syms(Cs, Acc) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(Cs),
            S = case (is_list(C) andalso C =/= []) of
                true -> al_car(C);
                false -> C
            end,
            xar_kt_impl_tp_syms(
                al_cdr(Cs),
                case is_atom(S) of
                    true -> al_cons(S, Acc);
                    false -> Acc
                end
            )
    end.

%% Attach enclosing impl type-parameter symbols onto an impl member's `def` header when non-empty.
% local
xar_kt_impl_add_tparams(D, Tps) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> D;
        false ->
            Hdr = al_car(al_cdr(D)),
            case is_atom(Hdr) of
                true -> [al_car(D) | al_cons(al_cons(Hdr, Tps), al_cdr(al_cdr(D)))];
                false -> case (is_list(Hdr) andalso Hdr =/= []) of
                    true -> [al_car(D) | al_cons(al_cons(al_car(Hdr), xar_append_fast(Tps, al_cdr(Hdr))), al_cdr(al_cdr(D)))];
                    false -> D
                end
            end
    end.

%% Check whether raw Alien type expression `ty` mentions lowercased trait type variable `tyvar`.
% local
% -spec xar_kt_mentions_tyvar_p(any(), string()) -> boolean().
xar_kt_mentions_tyvar_p(Ty, Tyvar) ->
    case is_atom(Ty) of
        true -> (string:lowercase(al_str(Ty)) =:= Tyvar);
        false -> case (is_list(Ty) andalso Ty =/= []) of
            true -> case xar_kt_mentions_tyvar_p(al_car(Ty), Tyvar) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xar_kt_mentions_tyvar_p(al_cdr(Ty), Tyvar)
            end;
            false -> nil
        end
    end.

%% Return the 0-based index of the first parameter whose raw type equals `tyvar`, or -1 if absent.
% local
% -spec xar_kt_find_tyvar_param(any(), string(), integer()) -> integer().
xar_kt_find_tyvar_param(Ps, Tyvar, Idx) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> -1;
        false ->
            {values, _Psym, HasTy, Ty} = xar_split_typed_item(al_car(Ps)),
            case (al_truthy(HasTy) andalso is_atom(Ty) andalso (string:lowercase(al_str(Ty)) =:= Tyvar)) of
                true -> Idx;
                false -> xar_kt_find_tyvar_param(al_cdr(Ps), Tyvar, al_wrap((Idx + 1)))
            end
    end.

%% Count top-level commas at nesting depth 1 inside `<...>` of a Kotlin type string, or -1 if unbalanced.
% local
% -spec xar_kt_count_targs_loop(string(), integer(), integer(), integer(), integer()) -> integer().
xar_kt_count_targs_loop(S, I, End, Depth, Commas) ->
    case (I >= End) of
        true ->
            case (Depth =:= 1) of
                true -> Commas;
                false -> -1
            end;
        false ->
            C = al_at(S, I),
            case (C =:= 60) of
                true -> xar_kt_count_targs_loop(S, al_wrap((I + 1)), End, al_wrap((Depth + 1)), Commas);
                false -> case (C =:= 62) of
                    true -> case (Depth =< 1) of
                        true -> -1;
                        false -> xar_kt_count_targs_loop(S, al_wrap((I + 1)), End, al_wrap((Depth - 1)), Commas)
                    end;
                    false -> case ((C =:= 44) andalso (Depth =:= 1)) of
                        true -> xar_kt_count_targs_loop(S, al_wrap((I + 1)), End, Depth, al_wrap((Commas + 1)));
                        false -> xar_kt_count_targs_loop(S, al_wrap((I + 1)), End, Depth, Commas)
                    end
                end
            end
    end.

%% Build `n` star-projection tokens joined by `", "` (`1` -> `"*"`, `2` -> `"*, *"`).
% local
% -spec xar_kt_stars(integer(), any()) -> string().
xar_kt_stars(N, Acc) ->
    case (N =< 0) of
        true -> string_join(Acc, ", ");
        false -> xar_kt_stars(al_wrap((N - 1)), al_cons("*", Acc))
    end.

%% Erase top-level Kotlin generic type arguments to star projections (`Wrap<S>` -> `Wrap<*>`); nil if invalid in `is`.
% local
% -spec xar_kt_erased_ty(string()) -> any().
xar_kt_erased_ty(Raw) ->
    S = xar_trim(xar_strip_blk_cmts(Raw)),
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false -> case ((S =:= "Any") orelse (S =:= "Any?")) of
            true -> "Any?";
            false -> case ((al_at(S, 0) =:= 40) orelse (al_at(S, al_wrap((N - 1))) =:= 63)) of
                true -> nil;
                false -> Lt = bytes_find_byte(S, 0, 60),
                case (Lt < 0) of
                    true -> S;
                    false -> case (not (al_at(S, al_wrap((N - 1))) =:= 62)) of
                        true -> nil;
                        false -> Commas = xar_kt_count_targs_loop(S, al_wrap((Lt + 1)), al_wrap((N - 1)), 1, 0),
                        case (Commas < 0) of
                            true -> nil;
                            false -> (al_sub(S, 0, al_wrap((Lt + 1))) ++ xar_kt_stars(al_wrap((Commas + 1)), nil) ++ ">")
                        end
                    end
                end
            end
        end
    end.

%% Check whether an impl form defines a member whose lowercased name equals `mlow`.
% local
% -spec xar_kt_impl_has_method_p(any(), string()) -> boolean().
xar_kt_impl_has_method_p(Ifrm, Mlow) ->
    (not al_null(al_car(xar_filter(
    xar_impl_members(Ifrm),
    fun(D) -> (string:lowercase(xar_impl_member_name(D)) =:= Mlow) end
)))).

%% Build argument expressions for one `when` branch of a Kotlin unary-trait fallback dispatcher.
% local
% -spec xar_kt_fwd_call_args(any(), any(), integer(), string(), string(), string(), boolean(), integer(), any()) -> any().
xar_kt_fwd_call_args(Pnames, RawPs, Ridx, Tyvar, FullTy, Erased, IsParam, Idx, Acc) ->
    case ((not (is_list(Pnames) andalso Pnames =/= [])) orelse
        (not (is_list(RawPs) andalso RawPs =/= []))) of
        true -> lists:reverse(Acc);
        false ->
            Pnm = al_car(Pnames),
            {values, _Ps, HasTy, Pty} = xar_split_typed_item(al_car(RawPs)),
            Arg = case (Idx =:= Ridx) of
                true -> case ((not al_truthy(IsParam)) andalso (not (Erased =:= FullTy))) of
                    true -> ("(" ++ Pnm ++ " as " ++ FullTy ++ ")");
                    false -> Pnm
                end;
                false -> case (al_truthy(HasTy) andalso is_atom(Pty) andalso (string:lowercase(al_str(Pty)) =:= Tyvar)) of
                    true -> ("(" ++ Pnm ++ " as " ++ case al_truthy(IsParam) of
    true -> Erased;
    false -> FullTy
end ++ ")");
                    false -> Pnm
                end
            end,
            xar_kt_fwd_call_args(
                al_cdr(Pnames),
                al_cdr(RawPs),
                Ridx,
                Tyvar,
                FullTy,
                Erased,
                IsParam,
                al_wrap((Idx + 1)),
                al_cons(Arg, Acc)
            )
    end.

%% Build `is T -> method(...)` branches across all impl records for one unary trait method, or `'skip`.
% local
% -spec xar_kt_fwd_branches(any(), string(), string(), integer(), string(), any(), any(), any(), string(), any(), any(), any(), any(), any()) -> any().
xar_kt_fwd_branches(Recs, Mlow, Mname, Ridx, Tyvar, Pnames, RawPs, Cm, Pad1, Env, Stbl, Kw, Seen, Acc) ->
    case (not (is_list(Recs) andalso Recs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            R = al_car(Recs),
            Ifrm = xar_impl_rec_form(R),
            Imod = xar_impl_rec_mod(R),
            case (not al_truthy(xar_kt_impl_has_method_p(Ifrm, Mlow))) of
                true ->
                    xar_kt_fwd_branches(
                        al_cdr(Recs),
                        Mlow,
                        Mname,
                        Ridx,
                        Tyvar,
                        Pnames,
                        RawPs,
                        Cm,
                        Pad1,
                        Env,
                        Stbl,
                        Kw,
                        Seen,
                        Acc
                    );
                false ->
                    {values, _Tr, Ity} = xar_impl_hdr(Ifrm),
                    Cs = xar_impl_cons(Ifrm),
                    IsParam = (is_list(Cs) andalso Cs =/= []),
                    RawTps = case al_truthy(IsParam) of
                        true -> xar_tparam_strs(xar_kt_impl_tp_syms(Cs, nil), nil);
                        false -> nil
                    end,
                    {values, _Tvs, Tpset} = xar_disambig_tparams(RawTps, Kw, true),
                    StblI = case (Tpset =:= nil orelse Tpset =:= []) of
                        true -> Stbl;
                        false -> xar_stbl_with_tpset(Stbl, Tpset)
                    end,
                    FullTy = xar_trim(xar_strip_blk_cmts(xar_kt_render_type_tp(Ity, Kw, Env, StblI, Tpset))),
                    Erased = xar_kt_erased_ty(FullTy),
                    case ((Erased =:= nil orelse Erased =:= []) orelse (Erased =:= "Any?")) of
                        true -> skip;
                        false -> case maps:is_key(Erased, Seen) of
                            true -> xar_kt_fwd_branches(
                                al_cdr(Recs),
                                Mlow,
                                Mname,
                                Ridx,
                                Tyvar,
                                Pnames,
                                RawPs,
                                Cm,
                                Pad1,
                                Env,
                                Stbl,
                                Kw,
                                Seen,
                                Acc
                            );
                            false -> Cpfx = case ((Imod =:= nil orelse Imod =:= []) orelse (Imod =:= Cm)) of
                                true -> "";
                                false -> (xar_kt_mod_ns(Imod, Kw) ++ ".")
                            end,
                            Cargs = xar_kt_fwd_call_args(Pnames, RawPs, Ridx, Tyvar, FullTy, Erased, IsParam, 0, nil),
                            Line = (Pad1 ++ "is " ++ Erased ++ " -> " ++ Cpfx ++ Mname ++ "(" ++ string_join(Cargs, ", ") ++ ")\n"),
                            xar_kt_fwd_branches(
                                al_cdr(Recs),
                                Mlow,
                                Mname,
                                Ridx,
                                Tyvar,
                                Pnames,
                                RawPs,
                                Cm,
                                Pad1,
                                Env,
                                Stbl,
                                Kw,
                                al_put(Seen, Erased, true),
                                al_cons(Line, Acc)
                            )
                        end
                    end
            end
    end.

%% Build parameter type strings for a Kotlin unary-trait fallback dispatcher (`Any?` wherever `tyvar` appears).
% local
% -spec xar_kt_fwd_param_tys(any(), string(), any(), any(), any(), any()) -> any().
xar_kt_fwd_param_tys(RawPs, Tyvar, Kw, Env, Stbl, Acc) ->
    case (not (is_list(RawPs) andalso RawPs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            {values, _Ps, HasTy, Pty} = xar_split_typed_item(al_car(RawPs)),
            Tstr = case (not al_truthy(HasTy)) of
                true -> "Any?";
                false -> case al_truthy(xar_kt_mentions_tyvar_p(Pty, Tyvar)) of
                    true -> "Any?";
                    false -> xar_kt_render_type_tp(Pty, Kw, Env, Stbl, nil)
                end
            end,
            xar_kt_fwd_param_tys(al_cdr(RawPs), Tyvar, Kw, Env, Stbl, al_cons(Tstr, Acc))
    end.

%% Find the trait method declaration matching lowercased name `mlow` inside `ms`, or `nil`.
% local
% -spec xar_kt_find_trait_method(any(), string()) -> any().
xar_kt_find_trait_method(Ms, Mlow) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> nil;
        false -> case (string:lowercase(al_str(al_car(al_car(Ms)))) =:= Mlow) of
            true -> al_car(Ms);
            false -> xar_kt_find_trait_method(al_cdr(Ms), Mlow)
        end
    end.

%% Emit `when`-based `Any?` fallback dispatchers for a unary trait's methods so generic callers resolve in Kotlin.
% local
% -spec xar_kt_trait_forwarders(any(), any(), any(), integer(), any(), any(), any(), any()) -> string().
xar_kt_trait_forwarders(Mlows, Tf, Recs, Lvl, Env, Stbl, Kw, Acc) ->
    case ((not (is_list(Mlows) andalso Mlows =/= [])) orelse (Tf =:= nil orelse Tf =:= [])) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Mlow = al_car(Mlows),
            Md = xar_kt_find_trait_method(xar_trait_methods(Tf), Mlow),
            case (Md =:= nil orelse Md =:= []) of
                true -> xar_kt_trait_forwarders(al_cdr(Mlows), Tf, Recs, Lvl, Env, Stbl, Kw, Acc);
                false ->
                    {values, _Tr, Tyvar} = xar_trait_hdr(Tf),
                    {values, Mraw, Params, HasRet, Ret} = xar_trait_method_parts(Md),
                    Ridx = case (Tyvar =:= "") of
                        true -> -1;
                        false -> xar_kt_find_tyvar_param(Params, Tyvar, 0)
                    end,
                    case (Ridx < 0) of
                        true -> xar_kt_trait_forwarders(al_cdr(Mlows), Tf, Recs, Lvl, Env, Stbl, Kw, Acc);
                        false ->
                            {values, Pn, _Pt, _Hr, _Pr, _Uq, _E2} = xar_kt_bind_params(Params, nil, Env, Stbl),
                            Mname = xar_kt_sanitize_ident(Mraw, Kw),
                            Ptys = xar_kt_fwd_param_tys(Params, Tyvar, Kw, Env, Stbl, nil),
                            Rty = case (not al_truthy(HasRet)) of
                                true -> "Any?";
                                false -> case al_truthy(xar_kt_mentions_tyvar_p(Ret, Tyvar)) of
                                    true -> "Any?";
                                    false -> xar_kt_render_type_tp(Ret, Kw, Env, Stbl, nil)
                                end
                            end,
                            Pad = xar_kt_indent(Lvl),
                            Pad1 = xar_kt_indent(al_wrap((Lvl + 1))),
                            Cm = xar_env_curmod(Env),
                            Rnm = al_nth(Ridx, Pn),
                            Brs = xar_kt_fwd_branches(Recs, Mlow, Mname, Ridx, Tyvar, Pn, Params, Cm, Pad1, Env, Stbl, Kw, #{}, nil),
                            case ((Brs =:= skip) orelse (Brs =:= nil orelse Brs =:= [])) of
                                true -> xar_kt_trait_forwarders(al_cdr(Mlows), Tf, Recs, Lvl, Env, Stbl, Kw, Acc);
                                false ->
                                    FnS = (Pad ++ "fun " ++ Mname ++ "(" ++ xar_kt_fmt_fn_params(Pn, Ptys, nil, nil) ++ "): " ++ Rty ++ " = when (" ++ Rnm ++ ") {\n" ++ bytes_concat(Brs) ++ Pad1 ++ "else -> error(\"no impl for " ++ Mname ++ "\")\n" ++ Pad ++ "}\n\n"),
                                    xar_kt_trait_forwarders(al_cdr(Mlows), Tf, Recs, Lvl, Env, Stbl, Kw, al_cons(FnS, Acc))
                            end
                    end
            end
    end.

%% Render an `(impl ...)` block in Kotlin (dispatching Wave-T15 impls to witness `object` or generic `class` declarations).
% local
% -spec xar_kt_render_impl_env(any(), integer(), any(), any()) -> string().
xar_kt_render_impl_env(F, Lvl, Env, Stbl) ->
    case al_truthy(xar_t15_impl_p(F, Env, Stbl)) of
        true ->
            Tkey = xar_resolve_trait_key_env(al_str(xar_t15_impl_trait(F)), Env, Stbl),
            Tf = xar_trait_form_of(Tkey, Stbl),
            case ((not (Tf =:= nil orelse Tf =:= [])) andalso al_truthy(xar_t18b_trait_is_dyn_p(Tf))) of
                true -> xar_t18b_kt_dyn_t15_impl(F, Lvl, Env, Stbl);
                false -> xar_t15_kt_render_impl(F, Lvl, Env, Stbl)
            end;
        false ->
            {values, Traw, Ty} = xar_impl_hdr(F),
            Kw = xar_env_kw(Env),
            Cm = xar_env_curmod(Env),
            Pad = xar_kt_indent(Lvl),
            Tkey_1 = xar_resolve_trait_key_env(Traw, Env, Stbl),
            Tf_1 = xar_trait_form_of(Tkey_1, Stbl),
            Recs = xar_trait_impl_recs(Tkey_1, Stbl),
            Tps = xar_kt_impl_tp_syms(xar_impl_cons(F), nil),
            Hdr = (Pad ++ "// impl (" ++ xar_sanitize_comment((Traw ++ " " ++ xar_ty_expr_label(Ty)), nil) ++ ")\n"),
            Bodies = xar_kt_render_impl_bodies(xar_impl_members(F), Tps, Lvl, Env, Stbl, nil),
            Fwd = case ((not (Tf_1 =:= nil orelse Tf_1 =:= [])) andalso al_truthy(xar_impl_is_last_rec_p(F, Cm, Recs))) of
                true ->
                    xar_kt_trait_forwarders(
                        xar_trait_method_lows(Tf_1, xar_trait_impls(Tkey_1, Stbl)),
                        Tf_1,
                        Recs,
                        Lvl,
                        Env,
                        Stbl,
                        Kw,
                        nil
                    );
                false -> ""
            end,
            (Hdr ++ Bodies ++ Fwd)
    end.

%% Render each method of an `(impl ...)` block as a Kotlin `fun`, carrying enclosing impl type parameters.
% local
% -spec xar_kt_render_impl_bodies(any(), any(), integer(), any(), any(), any()) -> string().
xar_kt_render_impl_bodies(Ds, Tps, Lvl, Env, Stbl, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xar_kt_render_impl_bodies(
                al_cdr(Ds),
                Tps,
                Lvl,
                Env,
                Stbl,
                al_cons(xar_kt_render_defun_env(xar_kt_impl_add_tparams(al_car(Ds), Tps), "pub", Lvl, Env, Stbl), Acc)
            )
    end.

%% Render an external `(import ...)` form as a Kotlin comment while eliding inline module imports.
% local
% -spec xar_kt_render_import(any(), integer(), any()) -> string().
xar_kt_render_import(Args, Lvl, Stbl) ->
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
                    (xar_kt_indent(Lvl) ++ "// import " ++ xar_sanitize_comment((Mraw ++ Ap ++ Op), nil) ++ "\n\n")
            end
    end.

%% Render an inline `(module M ...)` block as a Kotlin `object ModName { ... }` namespace.
% local
% -spec xar_kt_render_module_env(any(), integer(), any(), any(), any(), any(), any()) -> string().
xar_kt_render_module_env(Form, Lvl, Env, Stbl, Annotate, Docmap, DocPfx) ->
    Mname = al_str(al_car(al_cdr(Form))),
    Mlow = string:lowercase(Mname),
    Kw = xar_env_kw(Env),
    Pad = xar_kt_indent(Lvl),
    Ns = xar_kt_mod_ns(Mlow, Kw),
    Body = al_cdr(al_cdr(Form)),
    Menv0 = xar_env_with_mod(xar_env_with_used(xar_kt_env_empty(Stbl), xar_env_used(Env)), Mlow, #{}, #{}),
    Menv = xar_kt_env_seed_top_defs(Body, Menv0, Stbl),
    Bstr = xar_kt_render_top_loop(Body, Stbl, Annotate, Menv, Docmap, DocPfx, al_wrap((Lvl + 1)), 0, nil),
    (Pad ++ "object " ++ Ns ++ " {\n" ++ Bstr ++ Pad ++ "}\n\n").

%% Dispatch a top-level or module form to its Kotlin declaration renderer.
% local
% -spec xar_kt_render_top_form(any(), integer(), any(), any(), any(), any(), any(), any()) -> string().
xar_kt_render_top_form(F, Lvl, Env, Stbl, Annotate, Docmap, DocPfx, Idx) ->
    case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
        true ->
            Hn = al_str(al_car(F)),
            Flen = xar_proper_list_len(F),
            Pad = xar_kt_indent(Lvl),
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
                xar_kt_render_defun_env(F, Ktag, Lvl, Env, Stbl);
                false -> case (al_truthy(xar_str_eq2(Hn, "defstruct", "struct")) andalso
                    (Flen >= 2) andalso
                    (is_atom(al_car(al_cdr(F))) orelse
                        (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                    true -> xar_kt_render_struct_env(F, Lvl, Env, Stbl);
                    false -> case ((Hn =:= "data") andalso
                        (Flen >= 2) andalso
                        (is_atom(al_car(al_cdr(F))) orelse
                            (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                        true -> xar_kt_render_data_env(F, Lvl, Env, Stbl);
                        false -> case ((Hn =:= "type") andalso
                            (Flen >= 3) andalso
                            (is_atom(al_car(al_cdr(F))) orelse
                                (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                            true -> xar_kt_render_type_alias_env(F, Lvl, Env, Stbl);
                            false -> case al_truthy(xar_t21a_newtype_form_p(F)) of
                                true -> xar_t21a_render_kt_decl(F, Lvl, Env, Stbl);
                                false -> case ((Hn =:= "defvar") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                                    true -> Vnm = xar_kt_sanitize_ident(al_str(al_car(al_cdr(F))), xar_env_kw(Env)),
                                    Vval = case (Flen >= 3) of
                                        true -> xar_kt_render_expr(al_car(al_cdr(al_cdr(F))), Env, Stbl);
                                        false -> "null"
                                    end,
                                    (Pad ++ "var " ++ Vnm ++ " = " ++ Vval ++ "\n\n");
                                    false -> case (Hn =:= "export") of
                                        true -> (Pad ++ "// export: " ++ xar_sanitize_comment(string_join(xar_export_names(al_cdr(F), nil), ", "), nil) ++ "\n\n");
                                        false -> case (Hn =:= "extern-c") of
                                            true -> xar_kt_indent_block(xar_render_extern_c(F, Env, "kotlin"), Pad);
                                            false -> case (Hn =:= "export-c") of
                                                true -> xar_kt_indent_block(xar_render_export_c(F, Env, "kotlin"), Pad);
                                                false -> case (Hn =:= "import") of
                                                    true -> xar_kt_render_import(al_cdr(F), Lvl, Stbl);
                                                    false -> case ((Hn =:= "module") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                                                        true -> Cpfx = case (DocPfx =:= "t:") of
                                                            true -> ("m:" ++ al_str(Idx) ++ ":");
                                                            false -> ""
                                                        end,
                                                        xar_kt_render_module_env(F, Lvl, Env, Stbl, Annotate, Docmap, Cpfx);
                                                        false -> case al_truthy(xar_trait_form_p(F)) of
                                                            true -> xar_kt_render_trait_env(F, Lvl, Env, Stbl);
                                                            false -> case al_truthy(xar_impl_form_p(F)) of
                                                                true -> xar_kt_render_impl_env(F, Lvl, Env, Stbl);
                                                                false -> xar_kt_render_bare_top(F, Lvl, Idx, Env, Stbl)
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
        false -> xar_kt_render_bare_top(F, Lvl, Idx, Env, Stbl)
    end.

%% Wrap a bare top-level or module-level expression in Kotlin (`init { ... }` inside an `object`, `private fun alInit<idx>()` at file top level).
% local
% -spec xar_kt_render_bare_top(any(), integer(), integer(), any(), any()) -> string().
xar_kt_render_bare_top(F, Lvl, Idx, Env, Stbl) ->
    Pad = xar_kt_indent(Lvl),
    Hdr = case (Lvl > 0) of
        true -> "init {\n";
        false -> ("private fun alInit" ++ al_str(Idx) ++ "() {\n")
    end,
    (Pad ++ Hdr ++ xar_kt_render_stmts([F], "void", al_wrap((Lvl + 1)), Env, Stbl, nil) ++ Pad ++ "}\n\n").

%% Indent each line of a docblock or annotation comment block by `pad` when rendering inside a Kotlin module object.
% local
% -spec xar_kt_indent_block(string(), string()) -> string().
xar_kt_indent_block(S, Pad) ->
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
% -spec xar_kt_render_top_loop(any(), any(), any(), any(), any(), any(), integer(), integer(), any()) -> string().
xar_kt_render_top_loop(Forms, Stbl, Annotate, Env, Docmap, DocPfx, Lvl, Idx, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            F = al_car(Forms),
            IsImp = ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (al_str(al_car(F)) =:= "import")),
            Env2 = case al_truthy(IsImp) of
                true -> xar_kt_env_apply_import(Env, F, Stbl);
                false -> Env
            end,
            Code = xar_kt_render_top_form(F, Lvl, Env, Stbl, Annotate, Docmap, DocPfx, Idx),
            case (al_truthy(IsImp) andalso (al_len(Code) =:= 0)) of
                true ->
                    xar_kt_render_top_loop(
                        al_cdr(Forms),
                        Stbl,
                        Annotate,
                        Env2,
                        Docmap,
                        DocPfx,
                        Lvl,
                        al_wrap((Idx + 1)),
                        Acc
                    );
                false ->
                    Pad = xar_kt_indent(Lvl),
                    Ann = case al_truthy(Annotate) of
                        true -> xar_kt_indent_block(xar_annotate_line(F, "kotlin"), Pad);
                        false -> ""
                    end,
                    Doc = xar_kt_indent_block(xar_render_docblock_for(F, Docmap, DocPfx, Idx, "kotlin"), Pad),
                    xar_kt_render_top_loop(
                        al_cdr(Forms),
                        Stbl,
                        Annotate,
                        Env2,
                        Docmap,
                        DocPfx,
                        Lvl,
                        al_wrap((Idx + 1)),
                        [Code | [Doc | al_cons(Ann, Acc)]]
                    )
            end
    end.

%% Insert `key -> val` into nested prescan table `stbl[tbl]`.
% local
% -spec xar_kt_put_in(any(), string(), string(), any()) -> any().
xar_kt_put_in(Stbl, Tbl, Key, Val) ->
    M0 = maps:get(Tbl, Stbl, nil),
    al_put(Stbl, Tbl, al_put(case (M0 =:= nil orelse M0 =:= []) of
    true -> #{};
    false -> M0
end, Key, Val)).

%% Collect rendered Kotlin property names from a struct or ADT variant field list.
xar_kt_collect_field_names(Fields, Kw, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            {values, Fsym, _Ht, _Ty} = xar_split_typed_item(al_car(Fields)),
            Fnm = case is_atom(Fsym) of
                true -> xar_kt_field_ident(al_str(Fsym), Kw);
                false -> ("v" ++ al_str(xar_proper_list_len(Acc)))
            end,
            xar_kt_collect_field_names(al_cdr(Fields), Kw, al_cons(Fnm, Acc))
    end.

%% Check whether a raw Alien type expression denotes a `String` type (including refined `(str ...)` and `'sym`).
% local
% -spec xar_kt_alien_str_ty_p(any()) -> boolean().
xar_kt_alien_str_ty_p(Ty) ->
    case is_atom(Ty) of
        true -> {values, _B, Nm} = xar_strip_bang(string:lowercase(al_str(Ty))),
        ((Nm =:= "str") orelse
            (Nm =:= "string") orelse
            (Nm =:= "slice") orelse
            (Nm =:= "sym") orelse
            (Nm =:= "symbol"));
        false -> case al_truthy(xar_t12_sym_lit_p(Ty)) of
            true -> true;
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty))) of
                true -> Hn = string:lowercase(al_str(al_car(Ty))),
                case ((Hn =:= "str") orelse
                    (Hn =:= "string") orelse
                    (Hn =:= "slice") orelse
                    (Hn =:= "sym") orelse
                    (Hn =:= "symbol")) of
                    true -> true;
                    false -> case ((Hn =:= "?") andalso al_pairp(al_cdr(Ty))) of
                        true -> xar_kt_alien_str_ty_p(al_car(al_cdr(Ty)));
                        false -> case (Hn =:= "or") of
                            true -> (not al_null(xar_t12_sym_union_names(xar_flatten_or_args(al_cdr(Ty)))));
                            false -> nil
                        end
                    end
                end;
                false -> nil
            end
        end
    end.

%% Register Kotlin `<struct>-<field>` accessors, string-field markers, and `<struct>-with-<field>` `.copy(...)` updaters in `stbl`.
% local
% -spec xar_kt_prescan_struct_fields(any(), string(), any(), any(), any()) -> any().
xar_kt_prescan_struct_fields(ModPfx, Slow, Fields, Kw, Stbl) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> Stbl;
        false ->
            {values, Fsym, HasTy, Ty} = xar_split_typed_item(al_car(Fields)),
            Flow = string:lowercase(al_str(Fsym)),
            Fnm = xar_kt_field_ident(al_str(Fsym), Kw),
            Akey = case (ModPfx =:= nil orelse ModPfx =:= []) of
                true -> (Slow ++ "-" ++ Flow);
                false -> (ModPfx ++ "/" ++ Slow ++ "-" ++ Flow)
            end,
            Ukey = case (ModPfx =:= nil orelse ModPfx =:= []) of
                true -> (Slow ++ "-with-" ++ Flow);
                false -> (ModPfx ++ "/" ++ Slow ++ "-with-" ++ Flow)
            end,
            S1 = xar_kt_put_in(Stbl, "__kt_accs", Akey, Fnm),
            S2 = xar_kt_put_in(S1, "__kt_upds", Ukey, Fnm),
            S3 = case (al_truthy(HasTy) andalso al_truthy(xar_kt_alien_str_ty_p(Ty))) of
                true -> xar_kt_put_in(S2, "__kt_saccs", Akey, true);
                false -> S2
            end,
            xar_kt_prescan_struct_fields(ModPfx, Slow, al_cdr(Fields), Kw, S3)
    end.

%% Register Kotlin ADT variant constructors `(vec mod owner variant-class is-zero is-data-object field-names owner-key)` in `stbl`.
% local
% -spec xar_kt_prescan_data_variants(any(), any(), string(), string(), boolean(), any(), any()) -> any().
xar_kt_prescan_data_variants(Vs, ModPfx, Tname, Okey, IsObjOk, Kw, Stbl) ->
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
            Vcls = xar_kt_pascal_ident(Vraw, Kw),
            Fields = case (is_list(V) andalso V =/= []) of
                true -> al_cdr(V);
                false -> nil
            end,
            IsZero = (Fields =:= nil orelse Fields =:= []),
            Fnms = xar_kt_collect_field_names(Fields, Kw, nil),
            S1 = xar_kt_put_in(
                Stbl,
                "__kt_adts",
                Vkey,
                al_vec([
                    ModPfx,
                    Tname,
                    Vcls,
                    IsZero,
                    case al_truthy(IsZero) of true -> IsObjOk; false -> nil end,
                    Fnms,
                    Okey
                ])
            ),
            xar_kt_prescan_data_variants(al_cdr(Vs), ModPfx, Tname, Okey, IsObjOk, Kw, S1)
    end.

%% Register `-> bool` and `-> str` trait method signatures in `stbl` for Kotlin expression type tracking.
% local
xar_kt_prescan_trait_methods(Ms, ModPfx, Stbl) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Stbl;
        false ->
            {values, Mraw, _Ps, HasRet, Ret} = xar_trait_method_parts(al_car(Ms)),
            Mkey = case (ModPfx =:= nil orelse ModPfx =:= []) of
                true -> string:lowercase(Mraw);
                false -> (ModPfx ++ "/" ++ string:lowercase(Mraw))
            end,
            IsB = case al_truthy(HasRet) of
                true ->
                    case is_atom(Ret) of
                        true ->
                            xar_str_eq2(string:lowercase(al_str(Ret)), "bool", "boolean");
                        false -> nil
                    end;
                false -> nil
            end,
            IsS = case al_truthy(HasRet) of true -> xar_kt_alien_str_ty_p(Ret); false -> nil end,
            S1 = case al_truthy(IsB) of
                true -> xar_kt_put_in(Stbl, "__kt_bfns", Mkey, true);
                false -> Stbl
            end,
            S2 = case al_truthy(IsS) of
                true -> xar_kt_put_in(S1, "__kt_sfns", Mkey, true);
                false -> S1
            end,
            xar_kt_prescan_trait_methods(al_cdr(Ms), ModPfx, S2)
    end.

%% Prescan structs, ADTs, traits/impls, and `-> bool`/`-> str` functions across top-level and inline module forms.
% local
xar_kt_prescan_extras(Forms, ModPfx, Kw, Stbl) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Stbl;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true -> xar_kt_prescan_extras(Rem, ModPfx, Kw, Stbl);
                false ->
                    Hn = al_str(al_car(F)),
                    Flen = xar_proper_list_len(F),
                    case ((Hn =:= "module") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                        true -> S1 = xar_kt_prescan_extras(al_cdr(al_cdr(F)), string:lowercase(al_str(al_car(al_cdr(F)))), Kw, Stbl),
                        xar_kt_prescan_extras(Rem, ModPfx, Kw, S1);
                        false -> case al_truthy(xar_impl_form_p(F)) of
                            true -> S1_1 = xar_kt_prescan_extras(xar_impl_members(F), ModPfx, Kw, Stbl),
                            xar_kt_prescan_extras(Rem, ModPfx, Kw, S1_1);
                            false -> case al_truthy(xar_trait_form_p(F)) of
                                true -> S1_2 = xar_kt_prescan_trait_methods(xar_trait_methods(F), ModPfx, Stbl),
                                xar_kt_prescan_extras(Rem, ModPfx, Kw, S1_2);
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
                                    IsS = case al_truthy(HasRet) of true -> xar_kt_alien_str_ty_p(RawRet); false -> nil end,
                                    Fkey = case (ModPfx =:= nil orelse ModPfx =:= []) of
                                        true -> string:lowercase(Fraw);
                                        false -> (ModPfx ++ "/" ++ string:lowercase(Fraw))
                                    end,
                                    S1_3 = case al_truthy(IsB) of
                                        true -> xar_kt_put_in(Stbl, "__kt_bfns", Fkey, true);
                                        false -> Stbl
                                    end,
                                    S2 = case al_truthy(IsS) of
                                        true -> xar_kt_put_in(S1_3, "__kt_sfns", Fkey, true);
                                        false -> S1_3
                                    end,
                                    S3 = case al_truthy(HasRet) of
                                        true -> al_put(S2, ("__t15_ret_" ++ Fkey), RawRet);
                                        false -> S2
                                    end,
                                    xar_kt_prescan_extras(Rem, ModPfx, Kw, S3);
                                    false -> case (al_truthy(xar_str_eq2(Hn, "struct", "defstruct")) andalso
                                        (Flen >= 2) andalso
                                        (is_atom(al_car(al_cdr(F))) orelse
                                            (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                                        true -> {values, _Ssym, Sraw, _Tps_1} = xar_split_type_hdr(al_car(al_cdr(F))),
                                        Slow = string:lowercase(Sraw),
                                        Menv = xar_env_with_mod(xar_kt_env_empty(Stbl), ModPfx, #{}, #{}),
                                        Sname = xar_kt_lookup_pascal(Sraw, Menv, Stbl, Kw),
                                        Fields = xar_struct_fields_ctx(F, Stbl, #{}, xar_env_to_mod_ctx(Menv)),
                                        Mkey = case (ModPfx =:= nil orelse ModPfx =:= []) of
                                            true -> ("make-" ++ Slow);
                                            false -> (ModPfx ++ "/make-" ++ Slow)
                                        end,
                                        Pkey = case (ModPfx =:= nil orelse ModPfx =:= []) of
                                            true -> (Slow ++ "-p");
                                            false -> (ModPfx ++ "/" ++ Slow ++ "-p")
                                        end,
                                        S1_4 = xar_kt_put_in(Stbl, "__kt_ctors", Mkey, al_vec([ModPfx, Sname])),
                                        _Th1 = Sname,
                                        _Th2 = al_vec([ModPfx, _Th1]),
                                        _Th3 = xar_kt_put_in(S1_4, "__kt_preds", Pkey, _Th2),
                                        _Th4 = xar_kt_prescan_struct_fields(ModPfx, Slow, Fields, Kw, _Th3),
                                        xar_kt_prescan_extras(Rem, ModPfx, Kw, _Th4);
                                        false -> case ((Hn =:= "data") andalso
                                            (Flen >= 3) andalso
                                            (is_atom(al_car(al_cdr(F))) orelse
                                                (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                                            true -> {values, _Tsym, Traw, Tparams} = xar_split_type_hdr(al_car(al_cdr(F))),
                                            {values, Tvars, Tpset} = xar_disambig_tparams(Tparams, Kw, true),
                                            Menv_1 = xar_env_with_mod(xar_kt_env_empty(Stbl), ModPfx, #{}, #{}),
                                            Tname = xar_kt_lookup_pascal(Traw, Menv_1, Stbl, Kw),
                                            Tlow = string:lowercase(Traw),
                                            Okey = case (ModPfx =:= nil orelse ModPfx =:= []) of
                                                true -> Tlow;
                                                false -> (ModPfx ++ "/" ++ Tlow)
                                            end,
                                            Vs = al_cdr(al_cdr(F)),
                                            IsObjOk = ((Tvars =:= nil orelse Tvars =:= []) orelse (not al_truthy(xar_kt_contra_ty_p(Vs, Tpset)))),
                                            S1_5 = xar_kt_prescan_data_variants(Vs, ModPfx, Tname, Okey, IsObjOk, Kw, Stbl),
                                            xar_kt_prescan_extras(Rem, ModPfx, Kw, S1_5);
                                            false -> xar_kt_prescan_extras(Rem, ModPfx, Kw, Stbl)
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Emit the Kotlin header banner comment with function/struct/effect counts.
% local
% -spec xar_kt_render_banner(any()) -> string().
xar_kt_render_banner(Stats) ->
    Df = al_at(Stats, 0),
    St = al_at(Stats, 1),
    Ef = al_at(Stats, 2),
    Eff = xar_format_effects(Stats),
    EffLine = case (Eff =:= nil orelse Eff =:= []) of
        true -> "";
        false -> ("// effects: " ++ Eff ++ "\n")
    end,
    ("// Generated by alien-render --lang kotlin\n" ++ "// [Alien pure view (kotlin) | " ++ al_str(Df) ++ " fns, " ++ al_str(St) ++ " structs | " ++ al_str(Ef) ++ " effectful]\n" ++ EffLine ++ "\n").

%% Full Kotlin rendering pipeline combining prescan, injective mangling, native struct/ADT lowering, and UTF-8 hygiene.
xar_render_kotlin_program_full(Forms0, Annotate, Cases, Docs) ->
    R = begin
        % with-arena
        {values, Forms, Info} = xar_t11_prepare(Forms0, "kotlin"),
        Stats = xar_prescan_with_cases(Forms, Cases),
        Kw = xar_kt_build_mangle(Forms, al_at(Stats, 7)),
        Stbl0 = xar_t11_stbl(xar_fix_pascal_collisions(al_put(al_at(Stats, 7), "__kw_kotlin", Kw)), Info, "kotlin"),
        Stbl = xar_kt_prescan_extras(Forms, nil, Kw, Stbl0),
        Env0 = xar_kt_env_seed_top_defs(Forms, xar_kt_env_empty(Stbl), Stbl),
        Banner = xar_kt_render_banner(Stats),
        Body = xar_kt_render_top_loop(Forms, Stbl, Annotate, Env0, Docs, "t:", 0, 0, nil),
        Out = xar_go_fix_utf8((Banner ++ xar_t21_kotlin_prelude(Body) ++ Body)),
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

