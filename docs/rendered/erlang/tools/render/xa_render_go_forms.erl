% [Alien pure view (erlang) | 70 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xar_go_emit_ret_str/4, xar_go_emit_pass/3, xar_go_emit_let_line/5, xar_go_let_prep_loop/5, xar_go_emit_let_bnds/3, xar_go_letstar_emit_loop/5, xar_go_mvlet_bind_loop/5, xar_go_emit_mvlet/6, xar_go_render_if_chain/10, xar_go_render_cond_chain/8, xar_go_switch_keys_list/2, xar_go_render_switch_clauses/8, xar_go_render_case_stmt/7, xar_go_render_match_stmt/7, xar_go_render_recv_match_stmt/6, xar_go_render_stmts/7, xar_go_record_param_types/3, xar_go_fmt_params/4, xar_go_render_defun_env/4, xar_go_fmt_tparams_decl/2, xar_go_trait_name_in/4, xar_go_sig_params/6, xar_go_sig_args/3, xar_go_trait_methods/6, xar_go_render_trait_env/3, xar_go_default_ref/5, xar_go_defaults_name/2, xar_go_trait_defaults/7, xar_go_mod_fn_name_for/4, xar_go_mod_fn_name/4, xar_go_impl_methods/7, xar_go_any_params/3, xar_go_assert_args/6, xar_go_forwarder_clauses/9, xar_go_any_tparams_stbl/2, xar_go_common_ret_type/6, xar_go_trait_forwarders/8, xar_go_impl_ty_label/3, xar_go_render_impl_env/3, xar_go_impl_embeds/9, xar_go_impl_recv_in/4, xar_go_render_impl_bodies/4, xar_go_fmt_tparams_use/1, xar_go_prep_struct_fields/10, xar_go_struct_field_lines/3, xar_go_render_defstruct_env/3, xar_go_render_data_variants/9, xar_go_render_data_env/3, xar_go_render_type_alias_env/3, xar_go_render_import/2, xar_go_render_module_env/6, xar_go_render_top_form/7, xar_go_render_top_loop/8, xar_go_prelude_code/1, xar_go_render_prelude/1, xar_go_render_banner/2, xar_go_extract_param_tys/3, xar_go_prescan_data_variants/9, xar_go_prescan_extras/4, xar_render_go_program_full/4, xar_render_go_program_src/3, al_toplevel/0]).

%% Emit a rendered Go expression as a `return` statement in return mode or a bare call / `_ =` statement in void mode.
xar_go_emit_ret_str(S, Mode, Lvl, _MultiRet) ->
    Pad = xar_go_indent(Lvl),
    S2 = xar_indent_cont(S, Pad),
    case (Mode =:= "void") of
        true ->
            case al_truthy(xar_go_call_stmt_p(S)) of
                true -> (Pad ++ S2 ++ "\n");
                false -> (Pad ++ "_ = " ++ S2 ++ "\n")
            end;
        false -> (Pad ++ "return " ++ S2 ++ "\n")
    end.

%% Emit a fallback return statement for empty return-mode blocks, or empty text in void mode.
xar_go_emit_pass(Mode, Lvl, MultiRet) ->
    xar_go_emit_nil_fallback(Mode, Lvl, MultiRet).

%% Format a single Go local binding as `_ =`, typed `var`, or short `:=` declaration with optional `// !unique` marker.
xar_go_emit_let_line(Nm, Rstr, TyS, IsU, Pad) ->
    R2 = xar_indent_cont(Rstr, Pad),
    Ucmt = case al_truthy(IsU) of
        true -> " // !unique";
        false -> ""
    end,
    case (Nm =:= "_") of
        true -> (Pad ++ "_ = " ++ R2 ++ Ucmt ++ "\n");
        false -> case (not (TyS =:= nil orelse TyS =:= [])) of
            true -> (Pad ++ "var " ++ Nm ++ " " ++ TyS ++ " = " ++ R2 ++ Ucmt ++ "\n");
            false -> (Pad ++ Nm ++ " := " ++ R2 ++ Ucmt ++ "\n")
        end
    end.

%% Evaluate parallel `let`/`par-let` RHS expressions in the outer scope before allocating fresh Go names for the LHS bindings.
xar_go_let_prep_loop(Bnds, OuterEnv, Env, Stbl, Acc) ->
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
            Rstr = xar_go_render_expr(Rhs, OuterEnv, Stbl),
            {values, Sym, HasTy, Ty} = xar_split_let_lhs(Lhs),
            {values, Nm, Env2} = xar_go_env_alloc_wild(Sym, Env),
            TyS = case al_truthy(HasTy) of
                true -> xar_go_render_type(Ty, xar_env_kw(Env), OuterEnv, Stbl);
                false -> nil
            end,
            Ity = case (TyS =:= nil orelse TyS =:= []) of
                true ->
                    case xar_t18_go_let_type(Sym, Rhs, OuterEnv, Stbl) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xar_t15_go_let_inferred_ty(Rhs, OuterEnv, Stbl)
                    end;
                false -> TyS
            end,
            Stbl2 = case ((not (Stbl =:= nil orelse Stbl =:= [])) andalso
                is_list(Ity) andalso
                (not (Nm =:= "_")) andalso
                (not (Ity =:= "any"))) of
                true -> al_put(Stbl, ("__go_ltype_" ++ Nm), Ity);
                false -> Stbl
            end,
            IsU = case al_truthy(HasTy) of true -> xar_ty_is_unique_p(Ty); false -> nil end,
            xar_go_let_prep_loop(
                al_cdr(Bnds),
                OuterEnv,
                Env2,
                Stbl2,
                al_cons(al_vec([Nm, Rstr, TyS, IsU]), Acc)
            )
    end.

%% Emit prepared `let`/`par-let` variable declarations at the requested Go indentation level.
xar_go_emit_let_bnds(Pbnds, Lvl, Acc) ->
    case (Pbnds =:= nil orelse Pbnds =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            B = al_car(Pbnds),
            Line = xar_go_emit_let_line(al_at(B, 0), al_at(B, 1), al_at(B, 2), al_at(B, 3), xar_go_indent(Lvl)),
            xar_go_emit_let_bnds(al_cdr(Pbnds), Lvl, al_cons(Line, Acc))
    end.

%% Emit sequential `let*` bindings in Go, extending the lexical scope after each binding so later RHS forms see earlier names.
xar_go_letstar_emit_loop(Bnds, Lvl, Env, Stbl, Acc) ->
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
            Rstr = xar_go_render_expr(Rhs, Env, Stbl),
            {values, Sym, HasTy, Ty} = xar_split_let_lhs(Lhs),
            TyS = case al_truthy(HasTy) of
                true -> xar_go_render_type(Ty, xar_env_kw(Env), Env, Stbl);
                false -> nil
            end,
            IsU = case al_truthy(HasTy) of true -> xar_ty_is_unique_p(Ty); false -> nil end,
            {values, Nm, Env2} = xar_go_env_alloc_wild(Sym, Env),
            Ity = case (TyS =:= nil orelse TyS =:= []) of
                true -> xar_t15_go_let_inferred_ty(Rhs, Env, Stbl);
                false -> TyS
            end,
            Stbl2 = case ((not (Stbl =:= nil orelse Stbl =:= [])) andalso
                is_list(Ity) andalso
                (not (Nm =:= "_")) andalso
                (not (Ity =:= "any"))) of
                true -> al_put(Stbl, ("__go_ltype_" ++ Nm), Ity);
                false -> Stbl
            end,
            Line = xar_go_emit_let_line(Nm, Rstr, TyS, IsU, xar_go_indent(Lvl)),
            xar_go_letstar_emit_loop(al_cdr(Bnds), Lvl, Env2, Stbl2, al_cons(Line, Acc))
    end.

%% Check whether raw symbol `sym` appears anywhere inside AST `x` so unused Go `bind` variables can emit `_`.
% local
% -spec xar_go_sym_in_body_p(any(), any()) -> boolean().
xar_go_sym_in_body_p(Sym, X) ->
    case is_atom(X) of
        true -> (X =:= Sym);
        false -> case (is_list(X) andalso X =/= []) of
            true -> case xar_go_sym_in_body_p(Sym, al_car(X)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xar_go_sym_in_body_p(Sym, al_cdr(X))
            end;
            false -> nil
        end
    end.

%% Allocate Go target variable names for `mv-let`/`bind` and track whether at least one non-blank variable requires `:=`.
xar_go_mvlet_bind_loop(Vars, Body, Env, Acc, HasNonwild) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> {values, lists:reverse(Acc), Env, HasNonwild};
        false ->
            {values, Sym, _Ht, _Ty} = xar_split_let_lhs(al_car(Vars)),
            UseSym = case (is_atom(Sym) andalso
                (not (al_str(Sym) =:= "_")) andalso
                (not al_truthy(xar_go_sym_in_body_p(Sym, Body)))) of
                true -> '_';
                false -> Sym
            end,
            {values, Nm, Env2} = xar_go_env_alloc_wild(UseSym, Env),
            xar_go_mvlet_bind_loop(
                al_cdr(Vars),
                Body,
                Env2,
                al_cons(Nm, Acc),
                case HasNonwild of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (not (Nm =:= "_"))
                end
            )
    end.

%% Emit a Go multi-value destructuring assignment for `mv-let`/`bind`, unpacking direct `(values ...)` producers cleanly.
xar_go_emit_mvlet(Vars, Prod, Body, Lvl, Env, Stbl) ->
    Pad = xar_go_indent(Lvl),
    case ((Vars =:= nil orelse Vars =:= []) orelse (not al_truthy(xar_proper_list_p(Vars)))) of
        true -> {values, Env, xar_go_emit_ret_str(xar_go_render_expr(Prod, Env, Stbl), "void", Lvl, nil)};
        false ->
            {values, Nms, Env2, HasNw} = xar_go_mvlet_bind_loop(Vars, Body, Env, nil, nil),
            Op = case al_truthy(HasNw) of
                true -> " := ";
                false -> " = "
            end,
            Rhs = case ((is_list(Prod) andalso Prod =/= []) andalso
                is_atom(al_car(Prod)) andalso
                (al_car(Prod) =:= values) andalso
                (xar_proper_list_len(al_cdr(Prod)) =:= xar_proper_list_len(Nms))) of
                true -> string_join(xar_go_render_expr_list(al_cdr(Prod), Env, Stbl, nil), ", ");
                false -> xar_go_render_expr(Prod, Env, Stbl)
            end,
            {values, Env2, (Pad ++ string_join(Nms, ", ") ++ Op ++ Rhs ++ "\n")}
    end.

%% Tail-recursively render arbitrarily deep nested Go `if`/`cond` statements in O(1) stack and O(N) time.
% local
% -spec xar_go_ifcond_loop(any(), any(), any(), any(), any()) -> string().
xar_go_ifcond_loop(Work, Mode, Stbl, MultiRet, Acc) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Fr = al_car(Work),
            Rem = al_cdr(Work),
            Tag = al_at(Fr, 0),
            case (Tag =:= raw) of
                true -> xar_go_ifcond_loop(Rem, Mode, Stbl, MultiRet, al_cons(al_at(Fr, 1), Acc));
                false -> case (Tag =:= stmts) of
                    true -> xar_go_ifcond_loop(
                        Rem,
                        Mode,
                        Stbl,
                        MultiRet,
                        al_cons(xar_go_render_stmts(al_at(Fr, 1), Mode, al_at(Fr, 2), al_at(Fr, 3), Stbl, MultiRet, nil), Acc)
                    );
                    false -> case (Tag =:= stmt) of
                        true -> E = al_at(Fr, 1),
                        Lvl = al_at(Fr, 2),
                        Env = al_at(Fr, 3),
                        Ip = xar_if_parts(E),
                        case (not (Ip =:= nil orelse Ip =:= [])) of
                            true -> xar_go_ifcond_loop(
                                al_cons(al_vec(['if-chain', al_at(Ip, 0), al_at(Ip, 1), al_at(Ip, 2), Lvl, true, Env]), Rem),
                                Mode,
                                Stbl,
                                MultiRet,
                                Acc
                            );
                            false -> case ((is_list(E) andalso E =/= []) andalso is_atom(al_car(E)) andalso (al_car(E) =:= 'cond')) of
                                true -> xar_go_ifcond_loop(
                                    al_cons(al_vec(['cond-chain', al_cdr(E), Lvl, true, Env]), Rem),
                                    Mode,
                                    Stbl,
                                    MultiRet,
                                    Acc
                                );
                                false -> xar_go_ifcond_loop(
                                    Rem,
                                    Mode,
                                    Stbl,
                                    MultiRet,
                                    al_cons(xar_go_render_stmts([E], Mode, Lvl, Env, Stbl, MultiRet, nil), Acc)
                                )
                            end
                        end;
                        false -> case (Tag =:= 'if-chain') of
                            true -> Tst = al_at(Fr, 1),
                            Thn = al_at(Fr, 2),
                            Els = al_at(Fr, 3),
                            Lvl_1 = al_at(Fr, 4),
                            IsFirst = al_at(Fr, 5),
                            Env_1 = al_at(Fr, 6),
                            Pad = xar_go_indent(Lvl_1),
                            Cstr = xar_indent_cont(xar_go_render_cond(Tst, Env_1, Stbl), Pad),
                            Hdr = (Pad ++ case al_truthy(IsFirst) of
    true -> "if ";
    false -> "} else if "
end ++ Cstr ++ " {\n"),
                            Eip = xar_if_parts(Els),
                            After = case (not (Eip =:= nil orelse Eip =:= [])) of
                                true -> al_cons(al_vec(['if-chain', al_at(Eip, 0), al_at(Eip, 1), al_at(Eip, 2), Lvl_1, nil, Env_1]), Rem);
                                false -> case ((Els =:= nil orelse Els =:= []) andalso (Mode =:= "void")) of
                                    true -> al_cons(al_vec([raw, (Pad ++ "}\n")]), Rem);
                                    false -> case ((Els =:= nil orelse Els =:= []) andalso (Mode =:= "ret-typed")) of
                                        true -> al_cons(al_vec([
    raw,
    (Pad ++ "} else {\n" ++ xar_go_emit_nil_fallback(Mode, al_wrap((Lvl_1 + 1)), MultiRet) ++ Pad ++ "}\n")
]), Rem);
                                        false -> [al_vec([raw, (Pad ++ "} else {\n")]) | [al_vec([stmt, Els, al_wrap((Lvl_1 + 1)), Env_1]) | al_cons(al_vec([raw, (Pad ++ "}\n")]), Rem)]]
                                    end
                                end
                            end,
                            xar_go_ifcond_loop(
                                al_cons(al_vec([stmt, Thn, al_wrap((Lvl_1 + 1)), Env_1]), After),
                                Mode,
                                Stbl,
                                MultiRet,
                                al_cons(Hdr, Acc)
                            );
                            false -> Clauses = al_at(Fr, 1),
                            Lvl_2 = al_at(Fr, 2),
                            IsFirst_1 = al_at(Fr, 3),
                            Env_2 = al_at(Fr, 4),
                            case (not (is_list(Clauses) andalso Clauses =/= [])) of
                                true ->
                                    Tail = case (not (Mode =:= "void")) of
                                        true -> Pad_1 = xar_go_indent(Lvl_2),
                                        case al_truthy(IsFirst_1) of
                                            true -> xar_go_emit_nil_fallback(Mode, Lvl_2, MultiRet);
                                            false -> (Pad_1 ++ "} else {\n" ++ xar_go_emit_nil_fallback(Mode, al_wrap((Lvl_2 + 1)), MultiRet) ++ Pad_1 ++ "}\n")
                                        end;
                                        false -> case al_truthy(IsFirst_1) of
                                            true -> "";
                                            false -> (xar_go_indent(Lvl_2) ++ "}\n")
                                        end
                                    end,
                                    xar_go_ifcond_loop(
                                        Rem,
                                        Mode,
                                        Stbl,
                                        MultiRet,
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
                                            xar_go_ifcond_loop(
                                                al_cons(al_vec(['cond-chain', Crem, Lvl_2, IsFirst_1, Env_2]), Rem),
                                                Mode,
                                                Stbl,
                                                MultiRet,
                                                Acc
                                            );
                                        false ->
                                            Tst_1 = al_car(Cl),
                                            NoBody = al_null(al_cdr(Cl)),
                                            Body = case al_truthy(NoBody) of
                                                true -> [Tst_1];
                                                false -> al_cdr(Cl)
                                            end,
                                            IsElse = (((Tst_1 =:= true) andalso al_null(maps:get("t", xar_env_rmap(Env_2), nil))) orelse
                                                ((is_list(Tst_1) andalso Tst_1 =/= []) andalso
                                                    (al_car(Tst_1) =:= quote) andalso
                                                    (al_car(al_cdr(Tst_1)) =:= true))),
                                            Pad_2 = xar_go_indent(Lvl_2),
                                            Bfr = case ((is_list(Body) andalso Body =/= []) andalso al_null(al_cdr(Body))) of
                                                true ->
                                                    al_vec([
                                                        stmt,
                                                        al_car(Body),
                                                        case (al_truthy(IsElse) andalso al_truthy(IsFirst_1)) of
                                                            true -> Lvl_2;
                                                            false -> al_wrap((Lvl_2 + 1))
                                                        end,
                                                        Env_2
                                                    ]);
                                                false ->
                                                    al_vec([
                                                        stmts,
                                                        Body,
                                                        case (al_truthy(IsElse) andalso al_truthy(IsFirst_1)) of
                                                            true -> Lvl_2;
                                                            false -> al_wrap((Lvl_2 + 1))
                                                        end,
                                                        Env_2
                                                    ])
                                            end,
                                            case al_truthy(IsElse) of
                                                true -> case al_truthy(IsFirst_1) of
                                                    true -> xar_go_ifcond_loop(al_cons(Bfr, Rem), Mode, Stbl, MultiRet, Acc);
                                                    false ->
                                                        xar_go_ifcond_loop(
                                                            [Bfr | al_cons(al_vec([raw, (Pad_2 ++ "}\n")]), Rem)],
                                                            Mode,
                                                            Stbl,
                                                            MultiRet,
                                                            al_cons((Pad_2 ++ "} else {\n"), Acc)
                                                        )
                                                end;
                                                false -> case al_truthy(NoBody) of
                                                    true -> {values, Cv, Env2} = xar_go_env_alloc('__xar_cond', Env_2),
                                                    Tstr = xar_indent_cont(xar_go_render_expr(Tst_1, Env_2, Stbl), Pad_2),
                                                    Hdr_1 = (Pad_2 ++ case al_truthy(IsFirst_1) of
    true -> "if ";
    false -> "} else if "
end ++ Cv ++ " := " ++ Tstr ++ "; alTruthy(" ++ Cv ++ ") {\n"),
                                                    Bstr = xar_go_emit_ret_str(Cv, Mode, al_wrap((Lvl_2 + 1)), MultiRet),
                                                    xar_go_ifcond_loop(
                                                        al_cons(al_vec(['cond-chain', Crem, Lvl_2, nil, Env2]), Rem),
                                                        Mode,
                                                        Stbl,
                                                        MultiRet,
                                                        [Bstr | al_cons(Hdr_1, Acc)]
                                                    );
                                                    false -> Cstr_1 = xar_indent_cont(xar_go_render_cond(Tst_1, Env_2, Stbl), Pad_2),
                                                    Hdr_2 = (Pad_2 ++ case al_truthy(IsFirst_1) of
    true -> "if ";
    false -> "} else if "
end ++ Cstr_1 ++ " {\n"),
                                                    xar_go_ifcond_loop(
                                                        [Bfr | al_cons(al_vec(['cond-chain', Crem, Lvl_2, nil, Env_2]), Rem)],
                                                        Mode,
                                                        Stbl,
                                                        MultiRet,
                                                        al_cons(Hdr_2, Acc)
                                                    )
                                                end
                                            end
                                    end
                            end
                        end
                    end
                end
            end
    end.

%% Render nested `(if ...)` trees as flat Go `if` / `else if` / `else` chains, omitting empty `else` blocks in void mode.
xar_go_render_if_chain(Tst, Thn, Els, Mode, Lvl, Env, Stbl, IsFirst, MultiRet, Acc) ->
    xar_go_ifcond_loop(
        [al_vec(['if-chain', Tst, Thn, Els, Lvl, IsFirst, Env])],
        Mode,
        Stbl,
        MultiRet,
        Acc
    ).

%% Render `(cond ...)` clauses as Go `if` / `else if` / `else` statements, preserving single-eval test-only clauses.
xar_go_render_cond_chain(Clauses, Mode, Lvl, Env, Stbl, IsFirst, MultiRet, Acc) ->
    xar_go_ifcond_loop([al_vec(['cond-chain', Clauses, Lvl, IsFirst, Env])], Mode, Stbl, MultiRet, Acc).

%% Render a list of `(case ...)` datum keys as comma-separated Go `case` literal expressions.
xar_go_switch_keys_list(Ks, Acc) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> string_join(lists:reverse(Acc), ", ");
        false -> xar_go_switch_keys_list(al_cdr(Ks), al_cons(xar_go_render_quote(al_car(Ks)), Acc))
    end.

%% Emit Go `switch` `case`/`default` arms, dropping unreachable clauses after the first `t`/`else` default and filling missing returns.
xar_go_render_switch_clauses(Clauses, Mode, Lvl, Env, Stbl, HasDef, MultiRet, Acc) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true ->
            Acc2 = case ((not al_truthy(HasDef)) andalso (not (Mode =:= "void"))) of
                true -> al_cons((xar_go_indent(Lvl) ++ "default:\n" ++ xar_go_emit_nil_fallback(Mode, al_wrap((Lvl + 1)), MultiRet)), Acc);
                false -> Acc
            end,
            bytes_concat(lists:reverse(Acc2));
        false ->
            Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_go_render_switch_clauses(Rem, Mode, Lvl, Env, Stbl, HasDef, MultiRet, Acc);
                false ->
                    Kpat = al_car(Cl),
                    Body = case al_null(al_cdr(Cl)) of
                        true -> [nil];
                        false -> al_cdr(Cl)
                    end,
                    IsElse = xar_case_default_p(Kpat),
                    Pad = xar_go_indent(Lvl),
                    Keys = case al_truthy(IsElse) of
                        true -> nil;
                        false -> xar_case_keys(Kpat)
                    end,
                    case ((not al_truthy(IsElse)) andalso (Keys =:= nil orelse Keys =:= [])) of
                        true -> xar_go_render_switch_clauses(Rem, Mode, Lvl, Env, Stbl, HasDef, MultiRet, Acc);
                        false -> case (al_truthy(IsElse) andalso al_truthy(HasDef)) of
                            true -> xar_go_render_switch_clauses(nil, Mode, Lvl, Env, Stbl, HasDef, MultiRet, Acc);
                            false -> Lbl = case al_truthy(IsElse) of
                                true -> (Pad ++ "default:\n");
                                false -> (Pad ++ "case " ++ xar_go_switch_keys_list(Keys, nil) ++ ":\n")
                            end,
                            Bstr = xar_go_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env, Stbl, MultiRet, nil),
                            xar_go_render_switch_clauses(
                                case al_truthy(IsElse) of
                                    true -> nil;
                                    false -> Rem
                                end,
                                Mode,
                                Lvl,
                                Env,
                                Stbl,
                                case HasDef of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> IsElse end,
                                MultiRet,
                                [Bstr | al_cons(Lbl, Acc)]
                            )
                        end
                    end
            end
    end.

%% Render `(case ...)` as a Go `switch`, binding the key to a local variable first so composite literals cannot collide with `{`.
xar_go_render_case_stmt(Key, Clauses, Mode, Lvl, Env, Stbl, MultiRet) ->
    Pad = xar_go_indent(Lvl),
    Kstr = xar_indent_cont(xar_go_render_expr(Key, Env, Stbl), Pad),
    {values, Kv, Env2} = xar_go_env_alloc('__xar_case_k', Env),
    (Pad ++ Kv ++ " := " ++ Kstr ++ "\n" ++ Pad ++ "switch " ++ Kv ++ " {\n" ++ xar_go_render_switch_clauses(Clauses, Mode, Lvl, Env2, Stbl, nil, MultiRet, nil) ++ Pad ++ "}\n").

%% Render `(match ...)` in Go by binding the scrutinee once (widening direct ADT constructor
%% literals to `any` so Go type assertions stay valid), propagating any known local struct type,
%% and emitting the clause `if`/`else if` chain.
xar_go_render_match_stmt(Scrut, Clauses, Mode, Lvl, Env, Stbl, MultiRet) ->
    Pad = xar_go_indent(Lvl),
    Sstr = xar_indent_cont(xar_go_render_expr(Scrut, Env, Stbl), Pad),
    IsAdt = xar_match_adt_in_p(Clauses, Env, Stbl),
    IsAdtLit = case case (is_list(Scrut) andalso Scrut =/= []) of
        true ->
            case is_atom(al_car(Scrut)) of
                true ->
                    xar_adt_ctor_head_p(al_str(al_car(Scrut)), Env, Stbl);
                false -> nil
            end;
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case is_atom(Scrut) of
                true ->
                    case al_null(maps:get(al_str(Scrut), xar_env_rmap(Env), nil)) of
                        true ->
                            xar_adt_zero_field_in_p(Scrut, Env, Stbl);
                        false -> nil
                    end;
                false -> nil
            end
    end,
    {values, Mv, Env2} = xar_go_env_alloc('__xar_m', Env),
    Slt = case (is_atom(Scrut) andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
        true -> maps:get(("__go_ltype_" ++ Sstr), Stbl, nil);
        false -> nil
    end,
    Stbl2 = case is_list(Slt) of
        true -> al_put(Stbl, ("__go_ltype_" ++ Mv), Slt);
        false -> Stbl
    end,
    Mstr = xar_go_render_match_clauses(Mv, Clauses, Mode, Lvl, Env2, Stbl2, true, IsAdt, MultiRet, nil),
    BindS = case (not al_truthy(xar_str_contains_p(Mstr, Mv))) of
        true -> (Pad ++ "_ = " ++ Sstr ++ "\n");
        false -> case al_truthy(IsAdtLit) of
            true -> (Pad ++ "var " ++ Mv ++ " any = " ++ Sstr ++ "\n");
            false -> (Pad ++ Mv ++ " := " ++ Sstr ++ "\n")
        end
    end,
    (BindS ++ Mstr).

%% Render `(recv-match ...)` in Go using `alRecv()` or `alRecvTimeout(...)` with timeout and message-matching branches.
xar_go_render_recv_match_stmt(Clauses, Mode, Lvl, Env, Stbl, MultiRet) ->
    {values, Pcls, HasAfter, ToE, Abody} = xar_split_recv_clauses(Clauses, nil),
    Pad = xar_go_indent(Lvl),
    IsAdt = xar_match_adt_in_p(Pcls, Env, Stbl),
    case (not al_truthy(HasAfter)) of
        true ->
            {values, Mv, Env2} = xar_go_env_alloc('__xar_msg', Env),
            (Pad ++ Mv ++ " := alRecv() // recv-match\n" ++ case (Pcls =:= nil orelse Pcls =:= []) of
    true -> xar_go_emit_pass(Mode, Lvl, MultiRet);
    false -> xar_go_render_match_clauses(Mv, Pcls, Mode, Lvl, Env2, Stbl, true, IsAdt, MultiRet, nil)
end);
        false ->
            {values, Msgv, Env1} = xar_go_env_alloc('__xar_msg', Env),
            {values, Mv_1, Env2_1} = xar_go_env_alloc('__xar_m', Env1),
            Tstr = xar_go_render_expr(ToE, Env, Stbl),
            Pad1 = xar_go_indent(al_wrap((Lvl + 1))),
            Astr = xar_go_render_stmts(Abody, Mode, al_wrap((Lvl + 1)), Env1, Stbl, MultiRet, nil),
            Mstr = case (Pcls =:= nil orelse Pcls =:= []) of
                true -> xar_go_emit_pass(Mode, al_wrap((Lvl + 1)), MultiRet);
                false ->
                    xar_go_render_match_clauses(
                        Mv_1,
                        Pcls,
                        Mode,
                        al_wrap((Lvl + 1)),
                        Env2_1,
                        Stbl,
                        true,
                        IsAdt,
                        MultiRet,
                        nil
                    )
            end,
            (Pad ++ Msgv ++ " := alRecvTimeout(" ++ Tstr ++ ") // recv-match\n" ++ Pad ++ "if " ++ Msgv ++ " == nil {\n" ++ Astr ++ Pad ++ "} else {\n" ++ case (Pcls =:= nil orelse Pcls =:= []) of
    true -> "";
    false -> (Pad1 ++ Mv_1 ++ " := alAt(" ++ Msgv ++ ", 1)\n")
end ++ Mstr ++ Pad ++ "}\n")
    end.

%% Render a sequence of Alien body forms into Go statements in either `ret` or `void` mode, wrapping
%% non-tail binding blocks in `{ ... }` so sequential `let`/`let*` bindings never redeclare Go locals.
xar_go_render_stmts(Stmts, Mode, Lvl, Env, Stbl, MultiRet, Acc) ->
    case (not (is_list(Stmts) andalso Stmts =/= [])) of
        true -> bytes_concat(lists:reverse(al_cons(xar_go_emit_pass(Mode, Lvl, MultiRet), Acc)));
        false ->
            Cur = al_car(Stmts),
            Rem = al_cdr(Stmts),
            case (is_list(Rem) andalso Rem =/= []) of
                true -> S1 = case al_truthy(xar_stmt_needs_block_p(Cur, true)) of
                    true ->
                        Pad = xar_go_indent(Lvl),
                        (Pad ++ "{\n" ++ xar_go_render_stmts([Cur], "void", al_wrap((Lvl + 1)), Env, Stbl, nil, nil) ++ Pad ++ "}\n");
                    false -> xar_go_render_stmts([Cur], "void", Lvl, Env, Stbl, nil, nil)
                end,
                xar_go_render_stmts(Rem, Mode, Lvl, Env, Stbl, MultiRet, al_cons(S1, Acc));
                false -> case ((is_list(Cur) andalso Cur =/= []) andalso is_atom(al_car(Cur))) of
                    true -> Hn = al_str(al_car(Cur)),
                    Args = al_cdr(Cur),
                    case (Hn =:= "progn") of
                        true -> case (Args =:= nil orelse Args =:= []) of
                            true -> bytes_concat(lists:reverse(al_cons(xar_go_emit_pass(Mode, Lvl, MultiRet), Acc)));
                            false -> xar_go_render_stmts(Args, Mode, Lvl, Env, Stbl, MultiRet, Acc)
                        end;
                        false -> case (Hn =:= "with-arena") of
                            true -> Pad_1 = xar_go_indent(Lvl),
                            Cbody = case (Args =:= nil orelse Args =:= []) of
                                true -> [nil];
                                false -> Args
                            end,
                            bytes_concat(lists:reverse(al_cons((Pad_1 ++ "// with-arena\n" ++ xar_go_render_stmts(Cbody, Mode, Lvl, Env, Stbl, MultiRet, nil)), Acc)));
                            false -> case (al_truthy(xar_str_eq2(Hn, "let", "par-let")) andalso (is_list(Args) andalso Args =/= [])) of
                                true -> Bnds = al_car(Args),
                                Body = case al_null(al_cdr(Args)) of
                                    true -> [nil];
                                    false -> al_cdr(Args)
                                end,
                                IsPar = (Hn =:= "par-let"),
                                Pad_2 = xar_go_indent(Lvl),
                                case (not al_truthy(xar_proper_list_p(Bnds))) of
                                    true -> xar_go_render_stmts(Body, Mode, Lvl, Env, Stbl, MultiRet, Acc);
                                    false ->
                                        {values, Pbnds, Env2, Stbl2} = xar_go_let_prep_loop(Bnds, Env, Env, Stbl, nil),
                                        Cmt = case al_truthy(IsPar) of
                                            true -> (Pad_2 ++ "// par-let\n");
                                            false -> ""
                                        end,
                                        Bstr = (Cmt ++ xar_go_emit_let_bnds(Pbnds, Lvl, nil)),
                                        xar_go_render_stmts(Body, Mode, Lvl, Env2, Stbl2, MultiRet, al_cons(Bstr, Acc))
                                end;
                                false -> case ((Hn =:= "let*") andalso (is_list(Args) andalso Args =/= [])) of
                                    true -> Bnds_1 = al_car(Args),
                                    Body_1 = case al_null(al_cdr(Args)) of
                                        true -> [nil];
                                        false -> al_cdr(Args)
                                    end,
                                    case (not al_truthy(xar_proper_list_p(Bnds_1))) of
                                        true -> xar_go_render_stmts(Body_1, Mode, Lvl, Env, Stbl, MultiRet, Acc);
                                        false ->
                                            {values, Env2_1, Stbl2_1, Bstr_1} = xar_go_letstar_emit_loop(Bnds_1, Lvl, Env, Stbl, nil),
                                            xar_go_render_stmts(Body_1, Mode, Lvl, Env2_1, Stbl2_1, MultiRet, al_cons(Bstr_1, Acc))
                                    end;
                                    false -> case (al_truthy(xar_str_eq2(Hn, "mv-let", "bind")) andalso
                                        (is_list(Args) andalso Args =/= []) andalso
                                        al_pairp(al_cdr(Args))) of
                                        true -> Vars = al_car(Args),
                                        Prod = al_car(al_cdr(Args)),
                                        Body_2 = case al_null(al_cdr(al_cdr(Args))) of
                                            true -> [nil];
                                            false -> al_cdr(al_cdr(Args))
                                        end,
                                        {values, Env2_2, Bstr_2} = xar_go_emit_mvlet(Vars, Prod, Body_2, Lvl, Env, Stbl),
                                        xar_go_render_stmts(Body_2, Mode, Lvl, Env2_2, Stbl, MultiRet, al_cons(Bstr_2, Acc));
                                        false -> case (Hn =:= "if") of
                                            true -> N = xar_proper_list_len(Args),
                                            case (N < 2) of
                                                true -> bytes_concat(lists:reverse(al_cons(xar_go_emit_pass(Mode, Lvl, MultiRet), Acc)));
                                                false ->
                                                    Tst = al_car(Args),
                                                    Thn = al_car(al_cdr(Args)),
                                                    Els = case (N >= 3) of
                                                        true -> al_car(al_cdr(al_cdr(Args)));
                                                        false -> nil
                                                    end,
                                                    S = xar_go_render_if_chain(Tst, Thn, Els, Mode, Lvl, Env, Stbl, true, MultiRet, nil),
                                                    bytes_concat(lists:reverse(al_cons(S, Acc)))
                                            end;
                                            false -> case (Hn =:= "cond") of
                                                true -> bytes_concat(lists:reverse(al_cons(xar_go_render_cond_chain(Args, Mode, Lvl, Env, Stbl, true, MultiRet, nil), Acc)));
                                                false -> case (Hn =:= "->>") of
                                                    true -> xar_go_render_stmts([xar_desugar_thread(Args, Env)], Mode, Lvl, Env, Stbl, MultiRet, Acc);
                                                    false -> case ((Hn =:= "case") andalso (is_list(Args) andalso Args =/= [])) of
                                                        true -> bytes_concat(lists:reverse(al_cons(xar_go_render_case_stmt(al_car(Args), al_cdr(Args), Mode, Lvl, Env, Stbl, MultiRet), Acc)));
                                                        false -> case ((Hn =:= "match") andalso (is_list(Args) andalso Args =/= [])) of
                                                            true -> bytes_concat(lists:reverse(al_cons(xar_go_render_match_stmt(al_car(Args), al_cdr(Args), Mode, Lvl, Env, Stbl, MultiRet), Acc)));
                                                            false -> case ((Hn =:= "recv-match") andalso (is_list(Args) andalso Args =/= [])) of
                                                                true -> bytes_concat(lists:reverse(al_cons(xar_go_render_recv_match_stmt(Args, Mode, Lvl, Env, Stbl, MultiRet), Acc)));
                                                                false -> case (Hn =:= "error") of
                                                                    true -> Pad_3 = xar_go_indent(Lvl),
                                                                    Vals = xar_go_render_expr_list(Args, Env, Stbl, nil),
                                                                    ArgS = al_list_head_or(Vals, "\"error\""),
                                                                    bytes_concat(lists:reverse(al_cons((Pad_3 ++ "panic(" ++ ArgS ++ ")\n"), Acc)));
                                                                    false -> case ((Hn =:= "setq") andalso (xar_proper_list_len(Args) =:= 2) andalso is_atom(al_car(Args))) of
                                                                        true -> Pad_4 = xar_go_indent(Lvl),
                                                                        Vnm = xar_go_env_lookup(al_str(al_car(Args)), Env, Stbl),
                                                                        Val = xar_indent_cont(xar_go_render_expr(al_car(al_cdr(Args)), Env, Stbl), Pad_4),
                                                                        Asgn = (Pad_4 ++ Vnm ++ " = " ++ Val ++ "\n"),
                                                                        Tail = case (Mode =:= "void") of
                                                                            true -> "";
                                                                            false -> (Pad_4 ++ "return " ++ Vnm ++ "\n")
                                                                        end,
                                                                        bytes_concat(lists:reverse(al_cons((Asgn ++ Tail), Acc)));
                                                                        false -> case ((Hn =:= "while") andalso (is_list(Args) andalso Args =/= [])) of
                                                                            true -> Pad_5 = xar_go_indent(Lvl),
                                                                            Cstr = xar_indent_cont(xar_go_render_cond(al_car(Args), Env, Stbl), Pad_5),
                                                                            Bstr_3 = xar_go_render_stmts(al_cdr(Args), "void", al_wrap((Lvl + 1)), Env, Stbl, nil, nil),
                                                                            LoopS = (Pad_5 ++ "for " ++ Cstr ++ " {\n" ++ Bstr_3 ++ Pad_5 ++ "}\n"),
                                                                            Tail_1 = case (Mode =:= "void") of
                                                                                true -> "";
                                                                                false -> xar_go_emit_ret_str("nil", Mode, Lvl, MultiRet)
                                                                            end,
                                                                            bytes_concat(lists:reverse(al_cons((LoopS ++ Tail_1), Acc)));
                                                                            false -> case (Hn =:= "catch-return") of
                                                                                true -> Pad_6 = xar_go_indent(Lvl),
                                                                                Cbody_1 = case (Args =:= nil orelse Args =:= []) of
                                                                                    true -> [nil];
                                                                                    false -> Args
                                                                                end,
                                                                                StblAny = case (Stbl =:= nil orelse Stbl =:= []) of
                                                                                    true -> nil;
                                                                                    false -> al_put(Stbl, "__go_cur_ret_ty", nil)
                                                                                end,
                                                                                Bstr_4 = xar_go_render_stmts(Cbody_1, "ret", al_wrap((Lvl + 1)), Env, StblAny, nil, nil),
                                                                                Call = ("alCatchReturn(func() any {\n" ++ Bstr_4 ++ Pad_6 ++ "})"),
                                                                                bytes_concat(lists:reverse(al_cons(xar_go_emit_ret_str(Call, Mode, Lvl, MultiRet), Acc)));
                                                                                false -> case (Hn =:= "return-val") of
                                                                                    true -> Pad_7 = xar_go_indent(Lvl),
                                                                                    Vstr = case (Args =:= nil orelse Args =:= []) of
                                                                                        true -> "nil";
                                                                                        false -> xar_indent_cont(xar_go_render_expr(al_car(Args), Env, Stbl), Pad_7)
                                                                                    end,
                                                                                    bytes_concat(lists:reverse(al_cons((Pad_7 ++ "alReturnVal(" ++ Vstr ++ ")\n"), Acc)));
                                                                                    false -> case (Hn =:= "values") of
                                                                                        true -> Vals_1 = xar_go_render_expr_list(Args, Env, Stbl, nil),
                                                                                        N_1 = xar_proper_list_len(Vals_1),
                                                                                        Pad_8 = xar_go_indent(Lvl),
                                                                                        case (Mode =:= "void") of
                                                                                            true -> bytes_concat(lists:reverse(al_cons((Pad_8 ++ "_ = alValues(" ++ xar_indent_cont(string_join(Vals_1, ", "), Pad_8) ++ ")\n"), Acc)));
                                                                                            false -> case (N_1 =:= 0) of
                                                                                                true -> bytes_concat(lists:reverse(al_cons((Pad_8 ++ "return nil\n"), Acc)));
                                                                                                false -> case (N_1 =:= 1) of
                                                                                                    true -> bytes_concat(lists:reverse(al_cons((Pad_8 ++ "return " ++ xar_indent_cont(al_car(Vals_1), Pad_8) ++ "\n"), Acc)));
                                                                                                    false -> case al_truthy(MultiRet) of
                                                                                                        true -> bytes_concat(lists:reverse(al_cons((Pad_8 ++ "return " ++ xar_indent_cont(string_join(Vals_1, ", "), Pad_8) ++ "\n"), Acc)));
                                                                                                        false -> bytes_concat(lists:reverse(al_cons((Pad_8 ++ "return alValues(" ++ xar_indent_cont(string_join(Vals_1, ", "), Pad_8) ++ ")\n"), Acc)))
                                                                                                    end
                                                                                                end
                                                                                            end
                                                                                        end;
                                                                                        false -> Estr = case (Mode =:= "void") of
                                                                                            true -> xar_go_render_expr(Cur, Env, Stbl);
                                                                                            false -> xar_go_render_ret_expr(Cur, Env, Stbl)
                                                                                        end,
                                                                                        bytes_concat(lists:reverse(al_cons(xar_go_emit_ret_str(Estr, Mode, Lvl, MultiRet), Acc)))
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
                    end;
                    false -> Estr_1 = case (Mode =:= "void") of
                        true -> xar_go_render_expr(Cur, Env, Stbl);
                        false -> xar_go_render_ret_expr(Cur, Env, Stbl)
                    end,
                    bytes_concat(lists:reverse(al_cons(xar_go_emit_ret_str(Estr_1, Mode, Lvl, MultiRet), Acc)))
                end
            end
    end.

%% Record rendered Go parameter types in the function-local symbol table so `match` can recognize
%% concrete 1-variant struct scrutinees.
xar_go_record_param_types(Pnames, Ptypes, Stbl) ->
    case ((Pnames =:= nil orelse Pnames =:= []) orelse (Ptypes =:= nil orelse Ptypes =:= [])) of
        true -> Stbl;
        false ->
            Nm = al_car(Pnames),
            Ty = al_car(Ptypes),
            xar_go_record_param_types(
                al_cdr(Pnames),
                al_cdr(Ptypes),
                case (is_list(Ty) andalso (not (Ty =:= "any"))) of
                    true -> al_put(Stbl, ("__go_ltype_" ++ Nm), Ty);
                    false -> Stbl
                end
            )
    end.

%% Format bound parameter names and Go types into a parameter list, emitting `...T` for variadic `&rest` parameters.
xar_go_fmt_params(Pnames, Ptypes, HasRest, Acc) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            Nm = al_car(Pnames),
            Ty = al_car(Ptypes),
            IsLast = al_null(al_cdr(Pnames)),
            Entry = case (al_truthy(HasRest) andalso al_truthy(IsLast)) of
                true -> (Nm ++ " ..." ++ Ty);
                false -> (Nm ++ " " ++ Ty)
            end,
            xar_go_fmt_params(al_cdr(Pnames), al_cdr(Ptypes), HasRest, al_cons(Entry, Acc))
    end.

%% Render a top-level or module `def`/`defun`/`def-`/`defmacro` as a Go `func` (with optional generic type params) or `var` constant.
xar_go_render_defun_env(Form, KindTag, Env0, Stbl) ->
    {values, _FnSym, FnRaw, Tparams0} = xar_split_fn_hdr(al_car(al_cdr(Form))),
    {values, TparamsAll, Evars} = xar_partition_tparams(Tparams0),
    Lenvs = xar_t12_len_tparams(Form, TparamsAll),
    Tparams = xar_t12_strip_len_tps(TparamsAll, Lenvs, nil),
    Params = al_car(al_cdr(al_cdr(Form))),
    Rest = al_cdr(al_cdr(al_cdr(Form))),
    Kw = xar_env_kw(Env0),
    Cm = xar_env_curmod(Env0),
    BaseFn = xar_go_sanitize_ident(FnRaw, Kw),
    FnName = case ((not (Cm =:= nil orelse Cm =:= [])) andalso (not al_truthy(xar_go_sole_mod_p(Cm, Stbl)))) of
        true -> xar_go_fix_head((xar_go_mod_flat_pfx(Cm, Kw) ++ "__" ++ BaseFn), Kw);
        false -> BaseFn
    end,
    ModCtx = xar_env_to_mod_ctx(Env0),
    {values, Tvars0, Tpset0} = xar_disambig_tparams(Tparams, Kw, true),
    Tpset = xar_t12_tpset_with_lens(Tpset0, Lenvs),
    Bounds = xar_tparam_bounds(Tparams, xar_hdr_constraints(al_car(al_cdr(Form))), nil),
    Evset = case (Evars =:= nil orelse Evars =:= []) of
        true -> nil;
        false -> xar_tparam_strs_to_set(Evars, #{})
    end,
    StblTp0 = xar_stbl_with_evset(xar_stbl_with_tpset(Stbl, Tpset), Evset),
    {values, Tvars, Dnames, Dtypes, StblTp} = xar_t15_go_defun_where(al_car(al_cdr(Form)), Tvars0, Tpset, Env0, StblTp0),
    Tdecl = xar_go_fmt_tparams_decl(Tvars, nil),
    ReqNote = case al_truthy(xar_any_bounds_p(Bounds)) of
        true -> ("// requires: " ++ xar_sanitize_comment(xar_bounds_note(Tvars0, Bounds, Stbl, Kw, nil), nil) ++ " (checked by Alien; Go reaches impls through the trait forwarders)\n");
        false -> ""
    end,
    case (not ((Params =:= nil orelse Params =:= []) orelse
        (is_list(Params) andalso Params =/= []) orelse
        is_atom(Params))) of
        true -> ("var " ++ FnName ++ " = " ++ xar_go_render_expr(Params, Env0, Stbl) ++ "\n\n");
        false ->
            {values, HasRet, RawRet, HasCap, CapSpec, Reqs0, Ens0, Decs, Body} = xar_split_defun_parts_ev(Rest, Evset),
            {values, RetTyExpr, HasRpred, Rpred} = case al_truthy(HasRet) of
                true -> xar_split_ret_refinement_tp(RawRet, StblTp, Tpset, ModCtx);
                false -> {values, nil, nil, nil}
            end,
            {values, Pnames0, Ptypes0, HasRest, ParamReqs, UniqPs, Env1Raw} = xar_go_bind_params(Params, (KindTag =:= "macro"), Env0, StblTp),
            Pnames = xar_append_fast(Dnames, Pnames0),
            Ptypes = xar_append_fast(Dtypes, Ptypes0),
            Env1 = xar_t15_go_bind_dicts_env(Dnames, Env1Raw),
            StblFn0 = xar_go_record_param_types(Pnames, Ptypes, StblTp),
            StblFn = xar_t15_go_record_param_atys(Pnames0, Params, StblFn0),
            Reqs = xar_append_fast(ParamReqs, Reqs0),
            Ens = case al_truthy(HasRpred) of
                true -> al_cons(Rpred, Ens0);
                false -> Ens0
            end,
            InferredMv = case al_truthy(HasRet) of
                true -> 0;
                false -> xar_go_body_values_arity(Body)
            end,
            MultiRet = case case al_truthy(HasRet) of true -> xar_go_multi_ret_ty_p(RetTyExpr); false -> nil end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (InferredMv >= 2)
            end,
            RetAnn = case al_truthy(HasRet) of
                true -> xar_go_render_ret_type_tp(RetTyExpr, Kw, Env1, StblFn, Tpset);
                false -> case (InferredMv >= 2) of
                    true -> xar_go_any_tuple(InferredMv, nil);
                    false -> "any"
                end
            end,
            RetMode = case ((RetAnn =:= "any") orelse (al_len(RetAnn) =:= 0)) of
                true -> "ret";
                false -> "ret-typed"
            end,
            StblBody = case ((RetMode =:= "ret-typed") andalso (not al_truthy(MultiRet))) of
                true -> al_put(StblFn, "__go_cur_ret_ty", RetAnn);
                false -> al_put(StblFn, "__go_cur_ret_ty", nil)
            end,
            RetSp = case (al_len(RetAnn) =:= 0) of
                true -> "";
                false -> (" " ++ RetAnn)
            end,
            UniqAll = case (al_truthy(HasRet) andalso al_truthy(xar_ty_is_unique_p(RetTyExpr))) of
                true -> xar_append_fast(UniqPs, [("-> " ++ al_str(RetTyExpr))]);
                false -> UniqPs
            end,
            CapS = case al_truthy(HasCap) of
                true -> xar_fmt_cap_spec(CapSpec);
                false -> case (not (Evars =:= nil orelse Evars =:= [])) of
                    true -> string_join(Evars, " ");
                    false -> nil
                end
            end,
            KindCmt = case (KindTag =:= "local") of
                true -> "// local\n";
                false -> case (KindTag =:= "macro") of
                    true -> "// macro\n";
                    false -> ""
                end
            end,
            CapCmt = case (CapS =:= nil orelse CapS =:= []) of
                true -> "";
                false -> ("// !caps: " ++ xar_sanitize_comment(CapS, nil) ++ "\n")
            end,
            UniqCmt = case (UniqAll =:= nil orelse UniqAll =:= []) of
                true -> "";
                false -> ("// !unique: " ++ xar_sanitize_comment(string_join(UniqAll, ", "), nil) ++ "\n")
            end,
            BorCmt = xar_t21_bor_comment(Params, Pnames0, "// &borrow: "),
            DecS = xar_go_render_contract_comments(Decs, "decreases", Env1, StblFn, nil),
            ReqS = xar_go_render_contract_asserts(Reqs, "requires", Env1, StblFn, nil),
            Pstr = xar_go_fmt_params(Pnames, Ptypes, HasRest, nil),
            Bstr = case (Ens =:= nil orelse Ens =:= []) of
                true -> xar_go_render_stmts(Body, RetMode, 1, Env1, StblBody, MultiRet, nil);
                false -> case al_truthy(MultiRet) of
                    true -> (xar_go_render_contract_comments(Ens, "ensures", Env1, StblFn, nil) ++ xar_go_render_stmts(Body, RetMode, 1, Env1, StblBody, MultiRet, nil));
                    false -> {values, ResNm, EnvEns} = xar_go_env_alloc(result, Env1),
                    ResBind = case (al_null(al_cdr(Body)) andalso (not al_truthy(xar_go_compound_form_p(al_car(Body))))) of
                        true -> ("\t" ++ ResNm ++ " := " ++ xar_go_render_ret_expr(al_car(Body), Env1, StblBody) ++ "\n");
                        false -> ("\t" ++ ResNm ++ " := func()" ++ RetSp ++ " {\n" ++ xar_go_render_stmts(Body, RetMode, 2, Env1, StblBody, nil, nil) ++ "\t}()\n")
                    end,
                    (ResBind ++ xar_go_render_contract_asserts(Ens, "ensures", EnvEns, StblFn, nil) ++ "\treturn " ++ ResNm ++ "\n")
                end
            end,
            (KindCmt ++ ReqNote ++ CapCmt ++ UniqCmt ++ BorCmt ++ "func " ++ FnName ++ Tdecl ++ "(" ++ Pstr ++ ")" ++ RetSp ++ " {\n" ++ DecS ++ ReqS ++ Bstr ++ "}\n\n")
    end.

%% Format Go generic type parameter declarations as `[T any, U any]` when non-empty.
xar_go_fmt_tparams_decl(Tvars, Acc) ->
    case (Tvars =:= nil orelse Tvars =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> "";
                false -> ("[" ++ string_join(lists:reverse(Acc), ", ") ++ "]")
            end;
        false -> xar_go_fmt_tparams_decl(al_cdr(Tvars), al_cons((al_car(Tvars) ++ " any"), Acc))
    end.

%% Exported Go name of a trait resolved in `env`, prefixing non-sole inline modules (`M__Ord`)
%% and honoring the declaration's own casing.
% -spec xar_go_trait_name_in(string(), any(), any(), any()) -> string().
xar_go_trait_name_in(Traw, Env, Stbl, Kw) ->
    Tkey = xar_resolve_trait_key_env(Traw, Env, Stbl),
    Tmod = xar_trait_key_mod(Tkey, Stbl),
    Tbase = xar_trait_key_base(Tkey, Stbl),
    Pbase = xar_go_pascal_ident(al_map_get_or(Stbl, ("__trait_pascal_" ++ Tkey), Tbase), Kw),
    case ((not (Tmod =:= nil orelse Tmod =:= [])) andalso (not al_truthy(xar_go_sole_mod_p(Tmod, Stbl)))) of
        true -> xar_go_fix_head((xar_go_mod_pascal_pfx(Tmod, Kw) ++ "__" ++ Pbase), Kw);
        false -> Pbase
    end.

%% Format the `name Type` parameters of a Go trait method or generated forwarder.
% -spec xar_go_sig_params(any(), any(), any(), any(), any(), xar_strlist()) -> string().
xar_go_sig_params(Params, Env, Stbl, Kw, Tpset, Acc) ->
    case (not (is_list(Params) andalso Params =/= [])) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            {values, Psym, HasTy, Ty} = xar_split_typed_item(al_car(Params)),
            xar_go_sig_params(
                al_cdr(Params),
                Env,
                Stbl,
                Kw,
                Tpset,
                al_cons((xar_go_sanitize_ident(al_str(Psym), Kw) ++ " " ++ case al_truthy(HasTy) of
                    true -> xar_go_render_type_tp(Ty, Kw, Env, Stbl, Tpset);
                    false -> "any"
                end), Acc)
            )
    end.

%% Argument list of a generated Go forwarder, the parameter names in declaration order.
% -spec xar_go_sig_args(any(), any(), xar_strlist()) -> string().
xar_go_sig_args(Params, Kw, Acc) ->
    case (not (is_list(Params) andalso Params =/= [])) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            {values, Psym, _Ht, _Ty} = xar_split_typed_item(al_car(Params)),
            xar_go_sig_args(al_cdr(Params), Kw, al_cons(xar_go_sanitize_ident(al_str(Psym), Kw), Acc))
    end.

%% Emit the method set of a Go trait interface.
% -spec xar_go_trait_methods(any(), any(), any(), any(), any(), xar_strlist()) -> string().
xar_go_trait_methods(Ms, Env, Stbl, Kw, Tpset, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            {values, Mraw, Params, HasRet, Ret} = xar_trait_method_parts(al_car(Ms)),
            xar_go_trait_methods(
                al_cdr(Ms),
                Env,
                Stbl,
                Kw,
                Tpset,
                al_cons(("\t" ++ xar_go_sanitize_ident(Mraw, Kw) ++ "(" ++ xar_go_sig_params(Params, Env, Stbl, Kw, Tpset, nil) ++ ") " ++ case al_truthy(HasRet) of
                    true -> xar_go_render_ret_type_tp(Ret, Kw, Env, Stbl, Tpset);
                    false -> "any"
                end ++ "\n"), Acc)
            )
    end.

%% Render a Wave-T9C trait as a Go constraint interface embedding its supertraits, plus the defaults
%% struct its impls embed.
xar_go_render_trait_env(F, Env, Stbl) ->
    case al_truthy(xar_t15_trait_p(F)) of
        true -> (xar_t18b_trait_eff_comment(F, "// ") ++ xar_t15_go_render_trait(F, Env, Stbl) ++ xar_t18b_go_t15_dyn_iface(F, Env, Stbl));
        false -> case al_truthy(xar_t18b_trait_is_dyn_p(F)) of
            true -> xar_t18b_go_dyn_trait(F, Env, Stbl);
            false -> {values, Traw, Tyvar} = xar_trait_hdr(F),
            Kw = xar_env_kw(Env),
            Tname = xar_go_trait_name_in(Traw, Env, Stbl, Kw),
            Tv = case (Tyvar =:= "") of
                true -> "";
                false -> xar_go_pascal_ident(Tyvar, Kw)
            end,
            Tpset = case (Tyvar =:= "") of
                true -> nil;
                false -> al_put(#{}, Tyvar, Tv)
            end,
            StblTp = xar_stbl_with_tpset(Stbl, Tpset),
            Body = xar_go_trait_methods(xar_trait_methods(F), Env, StblTp, Kw, Tpset, nil),
            Sups = xar_map_list(
                xar_trait_super_raws(F),
                fun(R) -> ("\t" ++ xar_go_trait_name_in(R, Env, Stbl, Kw) ++ case (Tv =:= "") of
                    true -> "";
                    false -> ("[" ++ Tv ++ "]")
                end ++ "\n") end
            ),
            ("// " ++ xar_sanitize_comment(xar_trait_note(Tname), nil) ++ "\n" ++ xar_t18b_trait_eff_comment(F, "// ") ++ "type " ++ Tname ++ case (Tv =:= "") of
    true -> "";
    false -> ("[" ++ Tv ++ " any]")
end ++ " interface {\n" ++ bytes_concat(Sups) ++ Body ++ "}\n\n" ++ xar_go_trait_defaults(F, Tname, Tv, Env, StblTp, Kw, Tpset))
        end
    end.

%% Go spelling of the reference a trait's defaults struct makes to one default's shared function,
%% resolved through the scope like any call so a module-homed function gets its flattened name.
% -spec xar_go_default_ref(any(), string(), any(), any(), any()) -> string().
xar_go_default_ref(Tf, Mlow, Env, Stbl, Kw) ->
    xar_go_render_expr(xar_trait_default_ref(Tf, Mlow), Env, Stbl).

%% Collision-free Go name of the struct carrying a trait's default methods (`OrdDefaults`).
% -spec xar_go_defaults_name(string(), any()) -> string().
xar_go_defaults_name(Tname, Stbl) ->
    xar_t11_fresh((Tname ++ "Defaults"), Stbl).

%% Emit a trait's Go default-method helper: an empty generic struct whose methods forward to the
%% shared default functions, which every impl struct embeds so an omitted method is promoted from it.
% -spec xar_go_trait_defaults(any(), string(), string(), any(), any(), any(), any()) -> string().
xar_go_trait_defaults(F, Tname, Tv, Env, Stbl, Kw, Tpset) ->
    Ds = xar_filter(xar_trait_defaults(F), fun(D) -> (not al_truthy(xar_default_mono_p(F, D))) end),
    case (Ds =:= nil orelse Ds =:= []) of
        true -> "";
        false ->
            {values, Traw, _Tyv} = xar_trait_hdr(F),
            Dn = xar_go_defaults_name(Tname, Stbl),
            Recv = case (Tv =:= "") of
                true -> Dn;
                false -> (Dn ++ "[" ++ Tv ++ "]")
            end,
            Tlow = string:lowercase(Traw),
            ("// " ++ Dn ++ " supplies " ++ Tname ++ "'s default methods: an impl struct embeds it and inherits each method it omits.\n" ++ "type " ++ Dn ++ case (Tv =:= "") of
    true -> "";
    false -> ("[" ++ Tv ++ " any]")
end ++ " struct{}\n\n" ++ bytes_concat(
    xar_map_list(
        Ds,
        fun(D_1) -> {values, Params, HasRet, Ret, _Body} = xar_default_parts(D_1),
            ("func (" ++ Recv ++ ") " ++ xar_go_sanitize_ident(al_str(al_car(al_cdr(D_1))), Kw) ++ "(" ++ xar_go_sig_params(Params, Env, Stbl, Kw, Tpset, nil) ++ ") " ++ case al_truthy(HasRet) of
            true -> xar_go_render_ret_type_tp(Ret, Kw, Env, Stbl, Tpset);
            false -> "any"
        end ++ " {\n" ++ "\treturn " ++ xar_go_default_ref(F, string:lowercase(al_str(al_car(al_cdr(D_1)))), Env, Stbl, Kw) ++ "(" ++ xar_go_sig_args(Params, Kw, nil) ++ ")\n}\n\n") end
    )
))
    end.

%% Resolve a per-impl or forwarder function name in Go for module `mod`, applying the flattened
%% inline-module prefix when `mod` is non-nil and not the sole package module.
% -spec xar_go_mod_fn_name_for(string(), any(), any(), any()) -> string().
xar_go_mod_fn_name_for(Raw, Mod, Stbl, Kw) ->
    Base = xar_go_sanitize_ident(Raw, Kw),
    case ((not (Mod =:= nil orelse Mod =:= [])) andalso (not al_truthy(xar_go_sole_mod_p(Mod, Stbl)))) of
        true -> xar_go_fix_head((xar_go_mod_flat_pfx(Mod, Kw) ++ "__" ++ Base), Kw);
        false -> Base
    end.

%% Resolve a per-impl function name in Go using the active scope's enclosing module.
% -spec xar_go_mod_fn_name(string(), any(), any(), any()) -> string().
xar_go_mod_fn_name(Raw, Env, Stbl, Kw) ->
    xar_go_mod_fn_name_for(Raw, xar_env_curmod(Env), Stbl, Kw).

%% Emit the Go dictionary methods of one impl, each forwarding to the per-impl function that carries
%% the rendered body (instantiated explicitly with a parameterized impl's type parameters).
% -spec xar_go_impl_methods(any(), string(), string(), any(), any(), any(), xar_strlist()) -> string().
xar_go_impl_methods(Ds, Recv, Base, Env, Stbl, Kw, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            D = al_car(Ds),
            Mlow = string:lowercase(xar_impl_member_name(D)),
            Lb = string_find(Recv, "[", 0),
            Fn = (xar_go_mod_fn_name((Base ++ "-" ++ Mlow), Env, Stbl, Kw) ++ case (Lb < 0) of
    true -> "";
    false -> al_sub(Recv, Lb, al_len(Recv))
end),
            {values, Params, HasRet, Ret} = xar_def_sig_parts(D),
            xar_go_impl_methods(
                al_cdr(Ds),
                Recv,
                Base,
                Env,
                Stbl,
                Kw,
                al_cons(("func (" ++ Recv ++ ") " ++ xar_go_sanitize_ident(Mlow, Kw) ++ "(" ++ xar_go_sig_params(Params, Env, Stbl, Kw, nil, nil) ++ ") " ++ case al_truthy(HasRet) of
                    true -> xar_go_render_ret_type(Ret, Kw, Env, Stbl);
                    false -> "any"
                end ++ " {\n" ++ "\treturn " ++ Fn ++ "(" ++ xar_go_sig_args(Params, Kw, nil) ++ ")\n}\n\n"), Acc)
            )
    end.

%% Format the `x any, y any` parameter list a Go forwarder declares: one forwarder spans every impl
%% of the method, so its parameters stay dynamically typed and each clause asserts its own types.
% -spec xar_go_any_params(any(), any(), xar_strlist()) -> string().
xar_go_any_params(Params, Kw, Acc) ->
    case (not (is_list(Params) andalso Params =/= [])) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            {values, Psym, _Ht, _Ty} = xar_split_typed_item(al_car(Params)),
            xar_go_any_params(
                al_cdr(Params),
                Kw,
                al_cons((xar_go_sanitize_ident(al_str(Psym), Kw) ++ " any"), Acc)
            )
    end.

%% Format one impl clause's arguments using the forwarder's own parameter names `fnames`, asserting
%% each argument to the type that impl declares so impls with different parameter names stay valid.
% -spec xar_go_assert_args(xar_strlist(), any(), any(), any(), any(), xar_strlist()) -> string().
xar_go_assert_args(Fnames, Params, Env, Stbl, Kw, Acc) ->
    case ((Fnames =:= nil orelse Fnames =:= []) orelse (not (is_list(Params) andalso Params =/= []))) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            {values, _Psym, HasTy, Ty} = xar_split_typed_item(al_car(Params)),
            Nm = al_car(Fnames),
            xar_go_assert_args(
                al_cdr(Fnames),
                al_cdr(Params),
                Env,
                Stbl,
                Kw,
                al_cons(case al_truthy(HasTy) of
                    true -> (Nm ++ ".(" ++ xar_go_render_type(Ty, Kw, Env, Stbl) ++ ")");
                    false -> Nm
                end, Acc)
            )
    end.

%% Emit one type-asserted `if` clause per impl record in a Go multi-impl forwarder, resolving each
%% impl's helper function and target type in that impl's own module scope, adding a `len(...)` check
%% for a length-indexed vector impl, instantiating a parameterized impl's function at `any` explicitly
%% (Go cannot infer it through a generic interface ADT), and leaving the last impl unguarded.
% -spec xar_go_forwarder_clauses(any(), string(), string(), xar_strlist(), string(), any(), any(), any(), xar_strlist()) -> string().
xar_go_forwarder_clauses(Recs, Tkey, Mlow, Fnames, Vn, Env, Stbl, Kw, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Rec = al_car(Recs),
            F = xar_impl_rec_form(Rec),
            Imod = xar_impl_rec_mod(Rec),
            Ienv = xar_impl_rec_env(Rec, Env),
            {values, _Traw, Ty} = xar_impl_hdr(F),
            Last = al_null(al_cdr(Recs)),
            D = al_car(xar_filter(xar_impl_members(F), fun(M) -> (string:lowercase(xar_impl_member_name(M)) =:= Mlow) end)),
            Cs = xar_impl_cons(F),
            Fn = (xar_go_mod_fn_name_for((xar_impl_base_raw_in(Tkey, Imod, Ty) ++ "-" ++ Mlow), Imod, Stbl, Kw) ++ case (Cs =:= nil orelse Cs =:= []) of
    true -> "";
    false -> ("[" ++ string_join(xar_map_list(Cs, fun(_C) -> "any" end), ", ") ++ "]")
end),
            StblA = xar_go_any_tparams_stbl(F, Stbl),
            Gty = xar_go_render_type(Ty, Kw, Ienv, StblA),
            Vlen = xar_ty_sized_len(Ty),
            Lchk = case (Vlen >= 0) of
                true -> (" && len(" ++ Vn ++ ".(" ++ Gty ++ ")) == " ++ al_str(Vlen));
                false -> ""
            end,
            {values, Params, _Hr, _Rt} = xar_def_sig_parts(D),
            Pclause = xar_t18b_go_pstruct_fwd_clause(F, D, Tkey, Mlow, Fnames, Vn, Last, Ienv, Stbl, Kw),
            Call = (Fn ++ "(" ++ xar_go_assert_args(Fnames, Params, Ienv, StblA, Kw, nil) ++ ")"),
            xar_go_forwarder_clauses(
                al_cdr(Recs),
                Tkey,
                Mlow,
                Fnames,
                Vn,
                Env,
                Stbl,
                Kw,
                al_cons(case (not (Pclause =:= nil orelse Pclause =:= [])) of
                    true -> Pclause;
                    false -> case al_truthy(Last) of
                        true -> ("\treturn " ++ Call ++ "\n");
                        false -> ("\tif _, ok := " ++ Vn ++ ".(" ++ Gty ++ "); ok" ++ Lchk ++ " {\n" ++ "\t\treturn " ++ Call ++ "\n\t}\n")
                    end
                end, Acc)
            )
    end.

%% Symbol table spelling a parameterized impl's type parameters as `any`, the element type a Go
%% forwarder asserts (`x.([]any)`) since a type switch cannot name a generic instantiation.
xar_go_any_tparams_stbl(Impl, Stbl) ->
    Cs = xar_impl_cons(Impl),
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Stbl;
        false -> xar_stbl_with_tpset(Stbl, xar_go_impl_tpset(Cs, xar_map_list(Cs, fun(_C) -> "any" end), #{}))
    end.

%% Check whether every impl record in `recs` renders the same Go return type for `mlow`; return that
%% common type, or `"any"` when impls disagree (such as a method returning the trait's type parameter `a`).
% -spec xar_go_common_ret_type(any(), string(), string(), any(), any(), any()) -> string().
xar_go_common_ret_type(Recs, Mlow, Cur, Env, Stbl, Kw) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> Cur;
        false ->
            Rec = al_car(Recs),
            F = xar_impl_rec_form(Rec),
            Ienv = xar_impl_rec_env(Rec, Env),
            D = al_car(xar_filter(xar_impl_members(F), fun(M) -> (string:lowercase(xar_impl_member_name(M)) =:= Mlow) end)),
            {values, _P, HasRet, Ret} = xar_def_sig_parts(D),
            Rty = case al_truthy(HasRet) of
                true -> xar_go_render_ret_type(Ret, Kw, Ienv, xar_go_any_tparams_stbl(F, Stbl));
                false -> "any"
            end,
            case (Cur =:= "") of
                true -> xar_go_common_ret_type(al_cdr(Recs), Mlow, Rty, Env, Stbl, Kw);
                false -> case (xar_strip_blk_cmts(Cur) =:= xar_strip_blk_cmts(Rty)) of
                    true -> xar_go_common_ret_type(al_cdr(Recs), Mlow, Cur, Env, Stbl, Kw);
                    false -> "any"
                end
            end
    end.

%% Emit the Go monomorphic forwarders of a trait: one package-level function per method (prefixed with
%% the trait's declaring module when non-sole), forwarding to the single impl or asserting types across several.
% -spec xar_go_trait_forwarders(any(), string(), any(), any(), any(), any(), any(), xar_strlist()) -> string().
xar_go_trait_forwarders(Mlows, Tkey, Tf, Recs, Env, Stbl, Kw, Acc) ->
    case (Mlows =:= nil orelse Mlows =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Mlow = al_car(Mlows),
            Tmod = xar_trait_key_mod(Tkey, Stbl),
            Defs = xar_filter(Recs, fun(R) -> xar_impl_has_member_p(xar_impl_rec_form(R), Mlow) end),
            Skip = ((Defs =:= nil orelse Defs =:= []) orelse
                (not al_truthy(xar_trait_owns_method_p(Tkey, Mlow, Stbl)))),
            xar_go_trait_forwarders(
                al_cdr(Mlows),
                Tkey,
                Tf,
                Recs,
                Env,
                Stbl,
                Kw,
                case al_truthy(Skip) of
                    true -> Acc;
                    false ->
                        R0 = al_car(Defs),
                        F0 = xar_impl_rec_form(R0),
                        D = al_car(xar_filter(xar_impl_members(F0), fun(M) -> (string:lowercase(xar_impl_member_name(M)) =:= Mlow) end)),
                        {values, Params, _HasRet, _Ret} = xar_def_sig_parts(D),
                        Didx = xar_trait_dispatch_idx(Mlow, Tf),
                        Names = xar_map_list(xar_param_syms(Params, nil), fun(Ps) -> xar_go_sanitize_ident(al_str(Ps), Kw) end),
                        Vn = case ((Didx < 0) orelse (Didx >= xar_proper_list_len(Names))) of
                            true -> "";
                            false -> al_nth(Didx, Names)
                        end,
                        Ordered = case al_null(al_cdr(Defs)) of
                            true -> Defs;
                            false -> case (Vn =:= "") of
                                true -> [R0];
                                false -> Defs
                            end
                        end,
                        RetS = xar_go_common_ret_type(Ordered, Mlow, "", Env, Stbl, Kw),
                        FwdNm = xar_go_mod_fn_name_for(Mlow, Tmod, Stbl, Kw),
                        al_cons(("// " ++ xar_sanitize_comment(
                    ("Alien resolves trait method " ++ Mlow ++ " statically; this view forwards to the impls."),
                    nil
                ) ++ "\n" ++ "func " ++ FwdNm ++ "(" ++ xar_go_any_params(Params, Kw, nil) ++ ") " ++ RetS ++ " {\n" ++ xar_go_forwarder_clauses(Ordered, Tkey, Mlow, Names, Vn, Env, Stbl, Kw, nil) ++ "}\n\n"), Acc)
                end
            )
    end.

%% Flatten an impl target type into a Go label resolved in `env`/`stbl`, qualifying non-sole module
%% types (`m-pt` -> `MPt`, `n-pt` -> `NPt`) so Go impl dict types never collide across modules.
% -spec xar_go_impl_ty_label(any(), any(), any()) -> string().
xar_go_impl_ty_label(Ty, Env, Stbl) ->
    case is_atom(Ty) of
        true -> Raw = al_str(Ty),
        case ((Env =:= nil orelse Env =:= []) orelse (Stbl =:= nil orelse Stbl =:= [])) of
            true -> string:lowercase(Raw);
            false ->
                {values, Tmod, Mem} = xar_resolve_mod_sym(Raw, true, Env, Stbl),
                case (Tmod =:= nil orelse Tmod =:= []) of
                    true -> string:lowercase(Raw);
                    false -> case al_truthy(xar_go_sole_mod_p(Tmod, Stbl)) of
                        true -> string:lowercase(Mem);
                        false -> (xar_slash_to_dash(Tmod) ++ "-" ++ string:lowercase(Mem))
                    end
                end
        end;
        false -> case (Ty =:= nil orelse Ty =:= []) of
            true -> "nil";
            false -> case (is_list(Ty) andalso Ty =/= []) of
                true -> string_join(xar_map_list(Ty, fun(X) -> xar_go_impl_ty_label(X, Env, Stbl) end), "-");
                false -> string:lowercase(al_str(Ty))
            end
        end
    end.

%% Render a Wave-T9C impl in Go: the per-impl functions, a dictionary type (generic for a parameterized
%% impl, embedding supertrait impls and inherited defaults) carrying the trait methods and prefixed by
%% the trait's and target type's modules when non-sole, a compile-time conformance check (concrete
%% impls of declared traits), and the monomorphic forwarders.
xar_go_render_impl_env(F, Env, Stbl) ->
    case al_truthy(xar_t15_impl_p(F, Env, Stbl)) of
        true -> (xar_t15_go_render_impl(F, Env, Stbl) ++ xar_t18b_go_dyn_impl_extra(F, Env, Stbl));
        false ->
            {values, Traw, Ty} = xar_impl_hdr(F),
            Kw = xar_env_kw(Env),
            Cm = xar_env_curmod(Env),
            Tkey = xar_resolve_trait_key_env(Traw, Env, Stbl),
            Tname = xar_go_trait_name_in(Traw, Env, Stbl, Kw),
            Base = xar_impl_base_raw_in(Tkey, Cm, Ty),
            Cs = xar_impl_cons(F),
            Tvars = xar_map_list(Cs, fun(C) -> xar_go_pascal_ident(string:lowercase(al_str(al_car(C))), Kw) end),
            Tpset = xar_go_impl_tpset(Cs, Tvars, #{}),
            StblIp = case (Cs =:= nil orelse Cs =:= []) of
                true -> Stbl;
                false -> xar_stbl_with_tpset(Stbl, Tpset)
            end,
            Recv0 = xar_go_impl_recv_in(F, Env, Stbl, Kw),
            Recv = case (Tvars =:= nil orelse Tvars =:= []) of
                true -> Recv0;
                false -> (Recv0 ++ "[" ++ string_join(Tvars, ", ") ++ "]")
            end,
            Ds = xar_filter(
                xar_impl_members(F),
                fun(D) -> case (not al_truthy(xar_impl_member_stub_p(F, D))) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xar_str_in_list_p(string:lowercase(xar_impl_member_name(D)), xar_impl_mono_stub_lows(F))
                    end end
            ),
            Bodies = xar_go_render_impl_bodies(xar_impl_renamed_members_in(F, Tkey, Cm), Env, Stbl, nil),
            Tf = xar_trait_form_of(Tkey, Stbl),
            IsDyn = case (not (Tf =:= nil orelse Tf =:= [])) of
                true ->
                    xar_t18b_trait_is_dyn_p(Tf);
                false -> nil
            end,
            Recs = xar_trait_impl_recs(Tkey, Stbl),
            Gen = case (Tf =:= nil orelse Tf =:= []) of
                true -> nil;
                false ->
                    {values, _Tr, Tyv} = xar_trait_hdr(Tf),
                    (not (Tyv =:= ""))
            end,
            Tystr = xar_go_render_type(Ty, Kw, Env, StblIp),
            Embeds = case (Tf =:= nil orelse Tf =:= []) of
                true -> nil;
                false -> xar_go_impl_embeds(F, Tf, Ty, Tystr, Gen, Tpset, Env, Stbl, Kw)
            end,
            Conf = case ((Tf =:= nil orelse Tf =:= []) orelse
                (not (Cs =:= nil orelse Cs =:= [])) orelse
                al_truthy(IsDyn)) of
                true -> "";
                false ->
                    ("var _ " ++ Tname ++ case al_truthy(Gen) of
    true -> ("[" ++ Tystr ++ "]");
    false -> ""
end ++ " = " ++ Recv0 ++ "{}\n\n")
            end,
            DynExtra = case al_truthy(IsDyn) of
                true -> xar_t18b_go_dyn_impl_extra(F, Env, Stbl);
                false -> ""
            end,
            PstructExtra = xar_t18b_go_pstruct_methods(F, Tkey, Base, Tvars, StblIp, Env, Stbl, Kw),
            Fwd = case al_truthy(xar_impl_is_last_rec_p(F, Cm, Recs)) of
                true ->
                    xar_go_trait_forwarders(
                        xar_trait_method_lows(Tf, xar_trait_impls(Tkey, Stbl)),
                        Tkey,
                        Tf,
                        Recs,
                        Env,
                        Stbl,
                        Kw,
                        nil
                    );
                false -> ""
            end,
            (Bodies ++ PstructExtra ++ "// " ++ xar_sanitize_comment(("Alien impl (" ++ Tname ++ " " ++ xar_ty_expr_label(Ty) ++ ")"), nil) ++ "\n" ++ case al_truthy(IsDyn) of
    true -> "";
    false ->
        ("type " ++ Recv0 ++ case (Tvars =:= nil orelse Tvars =:= []) of
    true -> "";
    false -> ("[" ++ string_join(xar_map_list(Tvars, fun(V) -> (V ++ " any") end), ", ") ++ "]")
end ++ case (Embeds =:= nil orelse Embeds =:= []) of
    true -> " struct{}\n\n";
    false -> (" struct {\n" ++ bytes_concat(xar_map_list(Embeds, fun(E) -> ("\t" ++ E ++ "\n") end)) ++ "}\n\n")
end ++ xar_go_impl_methods(Ds, Recv, Base, Env, StblIp, Kw, nil))
end ++ Conf ++ DynExtra ++ Fwd)
    end.

%% Map each lowercased parameterized-impl type parameter to its Go name.
% local
xar_go_impl_tpset(Cs, Tvars, M) ->
    case ((Cs =:= nil orelse Cs =:= []) orelse (Tvars =:= nil orelse Tvars =:= [])) of
        true -> M;
        false ->
            xar_go_impl_tpset(
                al_cdr(Cs),
                al_cdr(Tvars),
                al_put(M, string:lowercase(al_str(al_car(al_car(Cs)))), al_car(Tvars))
            )
    end.

%% Fields a Go impl struct embeds: the same type's impl structs of every supertrait (so the struct
%% satisfies the embedded interfaces) and the trait's defaults struct when the impl inherits a default.
% -spec xar_go_impl_embeds(any(), any(), any(), string(), any(), any(), any(), any(), any()) -> any().
xar_go_impl_embeds(F, Tf, Ty, Tystr, Gen, Tpset, Env, Stbl, Kw) ->
    Lab = xar_ty_expr_label(Ty),
    SupRecs = xar_go_super_impl_recs(xar_trait_super_raws(Tf), Lab, Env, Stbl, nil),
    SupFields = xar_map_list(
        SupRecs,
        fun(R) -> I = xar_impl_rec_form(R),
            Ienv = xar_impl_rec_env(R, Env),
            Cs = xar_impl_cons(I),
            (xar_go_impl_recv_in(I, Ienv, Stbl, Kw) ++ case (Cs =:= nil orelse Cs =:= []) of
            true -> "";
            false ->
                ("[" ++ string_join(
            xar_map_list(
                Cs,
                fun(C) -> V = string:lowercase(al_str(al_car(C))),
                    al_map_get_or(Tpset, V, xar_go_pascal_ident(V, Kw)) end
            ),
            ", "
        ) ++ "]")
        end) end
    ),
    Dflt = case (xar_proper_list_len(xar_impl_default_stub_lows(F)) =:= xar_proper_list_len(xar_impl_mono_stub_lows(F))) of
        true -> nil;
        false ->
            {values, Traw, _Tv} = xar_trait_hdr(Tf),
            [
                (xar_go_defaults_name(xar_go_trait_name_in(Traw, Env, Stbl, Kw), Stbl) ++ case al_truthy(Gen) of
                    true -> ("[" ++ Tystr ++ "]");
                    false -> ""
                end)
            ]
    end,
    xar_append_fast(SupFields, Dflt).

%% For each supertrait, the impl record of it for the same type (matched by type label) resolved in
%% `env`, when one exists, so a module-scoped supertrait's impl is found under its canonical key.
% local
% -spec xar_go_super_impl_recs(any(), string(), any(), any(), any()) -> any().
xar_go_super_impl_recs(Raws, Lab, Env, Stbl, Acc) ->
    case (Raws =:= nil orelse Raws =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Hit = al_car(xar_filter(
    xar_trait_impl_recs(xar_resolve_trait_key_env(al_car(Raws), Env, Stbl), Stbl),
    fun(R) -> {values, _T, Ity} = xar_impl_hdr(xar_impl_rec_form(R)),
        (xar_ty_expr_label(Ity) =:= Lab) end
)),
            xar_go_super_impl_recs(
                al_cdr(Raws),
                Lab,
                Env,
                Stbl,
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> Acc;
                    false -> al_cons(Hit, Acc)
                end
            )
    end.

%% Collision-free Go name of an impl's dictionary struct resolved in `env` (`OrdI64`, `M__OrdPt`),
%% qualifying a non-sole module's trait and target type so dict types never collide across modules.
% -spec xar_go_impl_recv_in(any(), any(), any(), any()) -> string().
xar_go_impl_recv_in(Impl, Env, Stbl, Kw) ->
    {values, Traw, Ty} = xar_impl_hdr(Impl),
    xar_t11_fresh(
        xar_go_fix_head(
            (xar_go_trait_name_in(Traw, Env, Stbl, Kw) ++ xar_go_pascal_ident(xar_go_impl_ty_label(Ty, Env, Stbl), Kw)),
            Kw
        ),
        Stbl
    ).

%% Render the per-impl member functions of an impl with the ordinary Go function renderer.
% -spec xar_go_render_impl_bodies(any(), any(), any(), xar_strlist()) -> string().
xar_go_render_impl_bodies(Ds, Env, Stbl, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xar_go_render_impl_bodies(
                al_cdr(Ds),
                Env,
                Stbl,
                al_cons(xar_go_render_defun_env(al_car(Ds), "pub", Env, Stbl), Acc)
            )
    end.

%% Format Go generic type argument applications as `[T, U]` when non-empty.
xar_go_fmt_tparams_use(Tvars) ->
    case (Tvars =:= nil orelse Tvars =:= []) of
        true -> "";
        false -> ("[" ++ string_join(Tvars, ", ") ++ "]")
    end.

%% Prepare deduplicated exported Go field names, constructor param names, and field types, adding `*` on direct self-recursive fields.
xar_go_prep_struct_fields(Fields, Env, Stbl, Kw, Slow, Tpset, AccFn, AccPn, AccT, SeenF) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> {values, lists:reverse(AccFn), lists:reverse(AccPn), lists:reverse(AccT)};
        false ->
            {values, Fsym, HasTy, Ty} = xar_split_typed_item(al_car(Fields)),
            Fbase = xar_go_field_name(al_str(Fsym), Kw),
            Fnm = case maps:is_key(Fbase, SeenF) of
                true -> xar_mangle_fresh(Fbase, 2, SeenF, SeenF);
                false -> Fbase
            end,
            Pnm = xar_go_sanitize_ident(al_str(Fsym), Kw),
            Fty0 = case al_truthy(HasTy) of
                true -> xar_go_render_type_tp(Ty, Kw, Env, Stbl, Tpset);
                false -> "any"
            end,
            IsSelf = case al_truthy(HasTy) of
                true ->
                    ((not (Slow =:= nil orelse Slow =:= [])) andalso
                        ((is_atom(Ty) andalso (string:lowercase(al_str(Ty)) =:= Slow)) orelse
                            ((is_list(Ty) andalso Ty =/= []) andalso
                                is_atom(al_car(Ty)) andalso
                                (string:lowercase(al_str(al_car(Ty))) =:= Slow))));
                false -> nil
            end,
            Fty = case al_truthy(IsSelf) of
                true -> ("*" ++ Fty0);
                false -> Fty0
            end,
            xar_go_prep_struct_fields(
                al_cdr(Fields),
                Env,
                Stbl,
                Kw,
                Slow,
                Tpset,
                al_cons(Fnm, AccFn),
                al_cons(Pnm, AccPn),
                al_cons(Fty, AccT),
                al_put(SeenF, Fnm, true)
            )
    end.

%% Format Go struct field declarations as tab-indented `Field Type` lines.
xar_go_struct_field_lines(Fnames, Ftypes, Acc) ->
    case (Fnames =:= nil orelse Fnames =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xar_go_struct_field_lines(
                al_cdr(Fnames),
                al_cdr(Ftypes),
                al_cons(("\t" ++ al_car(Fnames) ++ " " ++ al_car(Ftypes) ++ "\n"), Acc)
            )
    end.

%% Render `(struct ...)` / `(defstruct ...)` as a Go `type ... struct` declaration plus a `make*` constructor unless user-defined.
xar_go_render_defstruct_env(Form, Env, Stbl) ->
    {values, _Ssym, SnameRaw, Tparams} = xar_split_type_hdr(al_car(al_cdr(Form))),
    Kw = xar_env_kw(Env),
    Cm = xar_env_curmod(Env),
    Slow = string:lowercase(SnameRaw),
    Cname = xar_go_lookup_pascal(SnameRaw, Env, Stbl, Kw),
    {values, Tvars, Tpset} = xar_disambig_tparams(Tparams, Kw, true),
    Tdecl = xar_go_fmt_tparams_decl(Tvars, nil),
    Tuse = xar_go_fmt_tparams_use(Tvars),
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
    {values, Fnames, Pnames, Ftypes} = xar_go_prep_struct_fields(Fields, Env, StblTp, Kw, Slow, Tpset, nil, nil, nil, #{}),
    Tdef = case (Fnames =:= nil orelse Fnames =:= []) of
        true -> ("type " ++ Cname ++ Tdecl ++ " struct{}\n\n");
        false -> ("type " ++ Cname ++ Tdecl ++ " struct {\n" ++ xar_go_struct_field_lines(Fnames, Ftypes, nil) ++ "}\n\n")
    end,
    MakeRaw = ("make-" ++ SnameRaw),
    UserHasMake = (not al_null(maps:get(MakeRaw, xar_env_rmap(Env), nil))),
    MakeBase = xar_go_sanitize_ident(MakeRaw, Kw),
    MakeFn = case ((not (Cm =:= nil orelse Cm =:= [])) andalso (not al_truthy(xar_go_sole_mod_p(Cm, Stbl)))) of
        true -> xar_go_fix_head((xar_go_mod_flat_pfx(Cm, Kw) ++ "__" ++ MakeBase), Kw);
        false -> MakeBase
    end,
    Ctor = case al_truthy(UserHasMake) of
        true -> "";
        false -> ("func " ++ MakeFn ++ Tdecl ++ "(" ++ xar_go_ctor_params(Pnames, Ftypes, nil) ++ ") " ++ Cname ++ Tuse ++ " {\n" ++ "\treturn " ++ Cname ++ Tuse ++ "{" ++ xar_fmt_rust_closure_params(Fnames, Pnames, nil) ++ "}\n" ++ "}\n\n")
    end,
    (Tdef ++ Ctor).

%% Render each `(data ...)` ADT variant as a Go struct type, omitting the marker method for 1-variant
%% same-name ADTs and disambiguating any colliding variant struct name in multi-variant ADTs.
xar_go_render_data_variants(Variants, Env, Tname, Tvars, Tpset, Stbl, Kw, OmitIface, Acc) ->
    case (Variants =:= nil orelse Variants =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            V = al_car(Variants),
            Vraw = case (is_list(V) andalso V =/= []) of
                true -> al_str(al_car(V));
                false -> al_str(V)
            end,
            Vname0 = xar_go_lookup_pascal(Vraw, Env, Stbl, Kw),
            Vname = case ((not al_truthy(OmitIface)) andalso (Vname0 =:= Tname)) of
                true -> (Vname0 ++ "Variant");
                false -> Vname0
            end,
            Fields = case (is_list(V) andalso V =/= []) of
                true -> al_cdr(V);
                false -> nil
            end,
            Tdecl = xar_go_fmt_tparams_decl(Tvars, nil),
            Tuse = xar_go_fmt_tparams_use(Tvars),
            Marker = ("is" ++ Tname ++ "()"),
            {values, Fnames, _Pnames, Ftypes} = xar_go_prep_struct_fields(Fields, Env, Stbl, Kw, nil, Tpset, nil, nil, nil, #{}),
            Mdef = case al_truthy(OmitIface) of
                true -> "";
                false -> ("func (" ++ Vname ++ Tuse ++ ") " ++ Marker ++ " {}\n\n")
            end,
            Vdef = case (Fnames =:= nil orelse Fnames =:= []) of
                true -> ("type " ++ Vname ++ Tdecl ++ " struct{}\n\n" ++ Mdef);
                false -> ("type " ++ Vname ++ Tdecl ++ " struct {\n" ++ xar_go_struct_field_lines(Fnames, Ftypes, nil) ++ "}\n\n" ++ Mdef)
            end,
            xar_go_render_data_variants(
                al_cdr(Variants),
                Env,
                Tname,
                Tvars,
                Tpset,
                Stbl,
                Kw,
                OmitIface,
                al_cons(Vdef, Acc)
            )
    end.

%% Render an algebraic `(data ...)` type as a Go sealed marker interface followed by concrete variant
%% struct types, or directly as a concrete struct when a single variant shares the ADT's exact name.
xar_go_render_data_env(Form, Env, Stbl) ->
    {values, _Tsym, TnameRaw, Tparams} = xar_split_type_hdr(al_car(al_cdr(Form))),
    Kw = xar_env_kw(Env),
    Tname = xar_go_lookup_pascal(TnameRaw, Env, Stbl, Kw),
    {values, Tvars, Tpset} = xar_disambig_tparams(Tparams, Kw, true),
    StblTp = xar_stbl_with_hdr_params(Stbl, Tpset, Tparams),
    Tdecl = xar_go_fmt_tparams_decl(Tvars, nil),
    Vs = al_cdr(al_cdr(Form)),
    SingleSame = case (is_list(Vs) andalso Vs =/= []) of
        true ->
            case al_null(al_cdr(Vs)) of
                true ->
                    begin
                        V0 = al_car(Vs),
                        Vraw = case (is_list(V0) andalso V0 =/= []) of
                            true -> al_str(al_car(V0));
                            false -> al_str(V0)
                        end,
                        (xar_go_lookup_pascal(Vraw, Env, Stbl, Kw) =:= Tname)
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Iface = case al_truthy(SingleSame) of
        true -> "";
        false -> ("type " ++ Tname ++ Tdecl ++ " interface {\n\tis" ++ Tname ++ "()\n}\n\n")
    end,
    Vdefs = xar_go_render_data_variants(Vs, Env, Tname, Tvars, Tpset, StblTp, Kw, SingleSame, nil),
    (Iface ++ Vdefs).

%% Render a `(type Alias Target)` or generic `(type (Alias tp1 ...) Target)` declaration as a Go type alias.
xar_go_render_type_alias_env(Form, Env, Stbl) ->
    {values, _Tsym, TnameRaw, Tparams} = xar_split_type_hdr(al_car(al_cdr(Form))),
    Kw = xar_env_kw(Env),
    Cname = xar_go_lookup_pascal(TnameRaw, Env, Stbl, Kw),
    {values, Tvars, Tpset} = xar_disambig_tparams(Tparams, Kw, true),
    Tdecl = xar_go_fmt_tparams_decl(Tvars, nil),
    StblTp = xar_stbl_with_hdr_params(Stbl, Tpset, Tparams),
    Rhs = xar_go_render_type_tp(al_car(al_cdr(al_cdr(Form))), Kw, Env, StblTp, Tpset),
    ("type " ++ Cname ++ Tdecl ++ " = " ++ Rhs ++ "\n\n").

%% Render external `(import ...)` forms as Go comments while eliding imports of inline modules defined in the same file.
xar_go_render_import(Args, Stbl) ->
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
                    ("// import " ++ xar_sanitize_comment((Mraw ++ Ap ++ Op), nil) ++ "\n\n")
            end
    end.

%% Render a `(module ...)` block in Go by seeding a module-scoped environment and emitting its comment header and flattened body.
xar_go_render_module_env(Form, Env, Stbl, Annotate, Docmap, DocPfx) ->
    Mname = al_str(al_car(al_cdr(Form))),
    Mlow = string:lowercase(Mname),
    Body = al_cdr(al_cdr(Form)),
    Menv0 = xar_env_with_mod(xar_env_with_used(xar_go_env_empty(Stbl), xar_env_used(Env)), Mlow, #{}, #{}),
    Menv = xar_go_env_seed_top_defs(Body, Menv0, Stbl),
    Bstr = xar_go_render_top_loop(Body, Stbl, Annotate, Menv, Docmap, DocPfx, 0, nil),
    ("// module " ++ xar_sanitize_comment(Mname, nil) ++ "\n\n" ++ Bstr).

%% Dispatch a top-level or module form to its Go renderer, wrapping bare expressions in `func init()` blocks.
xar_go_render_top_form(F, Env, Stbl, Annotate, Docmap, DocPfx, Idx) ->
    case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
        true ->
            Hn = al_str(al_car(F)),
            Flen = xar_proper_list_len(F),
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
                xar_go_render_defun_env(F, Ktag, Env, Stbl);
                false -> case (al_truthy(xar_str_eq2(Hn, "defstruct", "struct")) andalso
                    (Flen >= 2) andalso
                    (is_atom(al_car(al_cdr(F))) orelse
                        (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                    true -> xar_go_render_defstruct_env(F, Env, Stbl);
                    false -> case ((Hn =:= "data") andalso
                        (Flen >= 2) andalso
                        (is_atom(al_car(al_cdr(F))) orelse
                            (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                        true -> xar_go_render_data_env(F, Env, Stbl);
                        false -> case (((Hn =:= "type") orelse (Hn =:= "newtype")) andalso
                            (Flen >= 3) andalso
                            (is_atom(al_car(al_cdr(F))) orelse
                                (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                            true -> case (Hn =:= "newtype") of
                                true -> xar_t21a_render_go_decl(F, Env, Stbl);
                                false -> xar_go_render_type_alias_env(F, Env, Stbl)
                            end;
                            false -> case ((Hn =:= "defvar") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                                true -> Vnm = xar_go_sanitize_ident(al_str(al_car(al_cdr(F))), xar_env_kw(Env)),
                                Vval = case (Flen >= 3) of
                                    true -> xar_go_render_expr(al_car(al_cdr(al_cdr(F))), Env, Stbl);
                                    false -> "nil"
                                end,
                                ("var " ++ Vnm ++ " = " ++ Vval ++ "\n\n");
                                false -> case (Hn =:= "export") of
                                    true -> ("// export: " ++ xar_sanitize_comment(string_join(xar_export_names(al_cdr(F), nil), ", "), nil) ++ "\n\n");
                                    false -> case (Hn =:= "extern-c") of
                                        true -> xar_render_extern_c(F, Env, "go");
                                        false -> case (Hn =:= "export-c") of
                                            true -> xar_render_export_c(F, Env, "go");
                                            false -> case (Hn =:= "import") of
                                                true -> xar_go_render_import(al_cdr(F), Stbl);
                                                false -> case ((Hn =:= "module") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                                                    true -> Cpfx = case (DocPfx =:= "t:") of
                                                        true -> ("m:" ++ al_str(Idx) ++ ":");
                                                        false -> ""
                                                    end,
                                                    xar_go_render_module_env(F, Env, Stbl, Annotate, Docmap, Cpfx);
                                                    false -> case al_truthy(xar_trait_form_p(F)) of
                                                        true -> xar_go_render_trait_env(F, Env, Stbl);
                                                        false -> case al_truthy(xar_impl_form_p(F)) of
                                                            true -> xar_go_render_impl_env(F, Env, Stbl);
                                                            false -> ("func init() {\n" ++ xar_go_render_stmts([F], "void", 1, Env, Stbl, nil, nil) ++ "}\n\n")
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
        false -> ("func init() {\n" ++ xar_go_render_stmts([F], "void", 1, Env, Stbl, nil, nil) ++ "}\n\n")
    end.

%% Walk top-level or module forms in order, applying imports to the scope and prepending positional docblocks and optional `--annotate` lines.
xar_go_render_top_loop(Forms, Stbl, Annotate, Env, Docmap, DocPfx, Idx, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            F = al_car(Forms),
            IsImp = ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (al_str(al_car(F)) =:= "import")),
            Env2 = case al_truthy(IsImp) of
                true -> xar_go_env_apply_import(Env, F, Stbl);
                false -> Env
            end,
            Code = xar_go_render_top_form(F, Env, Stbl, Annotate, Docmap, DocPfx, Idx),
            case (al_truthy(IsImp) andalso (al_len(Code) =:= 0)) of
                true -> xar_go_render_top_loop(al_cdr(Forms), Stbl, Annotate, Env2, Docmap, DocPfx, al_wrap((Idx + 1)), Acc);
                false ->
                    Ann = case al_truthy(Annotate) of
                        true -> xar_annotate_line(F, "go");
                        false -> ""
                    end,
                    Doc = xar_render_docblock_for(F, Docmap, DocPfx, Idx, "go"),
                    xar_go_render_top_loop(
                        al_cdr(Forms),
                        Stbl,
                        Annotate,
                        Env2,
                        Docmap,
                        DocPfx,
                        al_wrap((Idx + 1)),
                        [Code | [Doc | al_cons(Ann, Acc)]]
                    )
            end
    end.

%% ---- Selective Zero-Import Go Prelude ----
%% Emit Go value types, truthiness, equality and fixnum helpers.
% local
% -spec xar_go_prelude_values(map()) -> string().
xar_go_prelude_values(Used) ->
    xar_cge_m_prelude(
        Used,
        (("AlSym")("alSym"))("type AlSym string\n\n"),
        ("AlPid")("type AlPid[M any] any\n\n"),
        (("AlPair")("alCons", "alHead", "alTail", "alIsPair"))("type AlPair struct {\n\tHead any\n\tTail any\n}\n\n"),
        ("alSym")("func alSym(s string) AlSym { return AlSym(s) }\n"),
        ("alTruthy")("func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, \"\", [] are true)\n"),
        ("alAnd")("func alAnd(a any, b func() any) any { if alTruthy(a) { return b() }; return nil }\n"),
        ("alOr")("func alOr(a any, b func() any) any { if alTruthy(a) { return a }; return b() }\n"),
        ("alEq")("func alEq(a, b any) (eq bool) {\n", "\tswitch a.(type) {\n", "\tcase []any, map[any]any:\n", "\t\treturn false\n", "\t}\n", "\tdefer func() {\n", "\t\tif recover() != nil {\n", "\t\t\teq = false\n", "\t\t}\n", "\t}()\n", "\treturn a == b\n", "}\n"),
        ("alEqual")("func alEqual(a, b any) bool { // structural equality\n", "\tswitch x := a.(type) {\n", "\tcase []any:\n", "\t\ty, ok := b.([]any)\n", "\t\tif !ok || len(x) != len(y) {\n", "\t\t\treturn false\n", "\t\t}\n", "\t\tfor i := range x {\n", "\t\t\tif !alEqual(x[i], y[i]) {\n", "\t\t\t\treturn false\n", "\t\t\t}\n", "\t\t}\n", "\t\treturn true\n", "\tcase map[any]any:\n", "\t\ty, ok := b.(map[any]any)\n", "\t\tif !ok || len(x) != len(y) {\n", "\t\t\treturn false\n", "\t\t}\n", "\t\tfor k, v := range x {\n", "\t\t\tyv, exists := y[k]\n", "\t\t\tif !exists || !alEqual(v, yv) {\n", "\t\t\t\treturn false\n", "\t\t\t}\n", "\t\t}\n", "\t\treturn true\n", "\tcase AlPair:\n", "\t\ty, ok := b.(AlPair)\n", "\t\treturn ok && alEqual(x.Head, y.Head) && alEqual(x.Tail, y.Tail)\n", "\tdefault:\n", "\t\treturn alEq(a, b)\n", "\t}\n", "}\n"),
        ("alDiv")("func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored\n"),
        ("alMod")("func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored\n"),
        ("alWrap")("func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap\n"),
        ("alShl")("func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }\n"),
        ("alShr")("func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }\n")
    ).

%% Emit indexing and vector construction before vector operations.
% local
% -spec xar_go_prelude_vector_access(map()) -> string().
xar_go_prelude_vector_access(Used) ->
    xar_cge_m_prelude(
        Used,
        ("alAt")("func alAt(v any, i int64) any {\n", "\tswitch x := v.(type) {\n", "\tcase string:\n", "\t\tif i < 0 { i += int64(len(x)) }\n", "\t\treturn int64(x[i])\n", "\tcase []any:\n", "\t\tif i < 0 { i += int64(len(x)) }\n", "\t\treturn x[i]\n", "\tcase []float64:\n", "\t\tif i < 0 { i += int64(len(x)) }\n", "\t\treturn x[i]\n", "\tcase []int64:\n", "\t\tif i < 0 { i += int64(len(x)) }\n", "\t\treturn x[i]\n", "\tcase []float32:\n", "\t\tif i < 0 { i += int64(len(x)) }\n", "\t\treturn float64(x[i])\n", "\tcase []int32:\n", "\t\tif i < 0 { i += int64(len(x)) }\n", "\t\treturn int64(x[i])\n", "\tcase []uint8:\n", "\t\tif i < 0 { i += int64(len(x)) }\n", "\t\treturn int64(x[i])\n", "\tdefault:\n", "\t\treturn nil\n", "\t}\n", "}\n"),
        ("alVecRef")("func alVecRef(v any, i int64) any { return alAt(v, i) }\n"),
        ("alVecFromList")("func alVecFromList(xs any) []any {\n", "\tif s, ok := xs.([]any); ok {\n", "\t\tout := make([]any, len(s))\n", "\t\tcopy(out, s)\n", "\t\treturn out\n", "\t}\n", "\tvar out []any\n", "\tfor p, ok := xs.(AlPair); ok; p, ok = xs.(AlPair) {\n", "\t\tout = append(out, p.Head)\n", "\t\txs = p.Tail\n", "\t}\n", "\treturn out\n", "}\n")
    ).

%% Emit vector reduction, safe lookup, length and slicing helpers.
% local
% -spec xar_go_prelude_vector_ops(map()) -> string().
xar_go_prelude_vector_ops(Used) ->
    xar_cge_m_prelude(
        Used,
        ("alVecSum")("func alVecSum(v any) any {\n", "\tswitch xs := v.(type) {\n", "\tcase []float64:\n", "\t\tvar s float64\n", "\t\tfor _, x := range xs {\n", "\t\t\ts += x\n", "\t\t}\n", "\t\treturn s\n", "\tcase []float32:\n", "\t\tvar s float64\n", "\t\tfor _, x := range xs {\n", "\t\t\ts += float64(x)\n", "\t\t}\n", "\t\treturn s\n", "\tcase []int64:\n", "\t\tvar s int64\n", "\t\tfor _, x := range xs {\n", "\t\t\ts += x\n", "\t\t}\n", "\t\treturn s\n", "\tcase []int32:\n", "\t\tvar s int64\n", "\t\tfor _, x := range xs {\n", "\t\t\ts += int64(x)\n", "\t\t}\n", "\t\treturn s\n", "\tcase []uint8:\n", "\t\tvar s int64\n", "\t\tfor _, x := range xs {\n", "\t\t\ts += int64(x)\n", "\t\t}\n", "\t\treturn s\n", "\tcase []any:\n", "\t\tvar sf float64\n", "\t\tvar si int64\n", "\t\tisF := false\n", "\t\tfor _, e := range xs {\n", "\t\t\tswitch n := e.(type) {\n", "\t\t\tcase float64:\n", "\t\t\t\tif !isF {\n", "\t\t\t\t\tsf = float64(si)\n", "\t\t\t\t\tisF = true\n", "\t\t\t\t}\n", "\t\t\t\tsf += n\n", "\t\t\tcase int64:\n", "\t\t\t\tif isF {\n", "\t\t\t\t\tsf += float64(n)\n", "\t\t\t\t} else {\n", "\t\t\t\t\tsi += n\n", "\t\t\t\t}\n", "\t\t\tcase int:\n", "\t\t\t\tif isF {\n", "\t\t\t\t\tsf += float64(n)\n", "\t\t\t\t} else {\n", "\t\t\t\t\tsi += int64(n)\n", "\t\t\t\t}\n", "\t\t\t}\n", "\t\t}\n", "\t\tif isF {\n", "\t\t\treturn sf\n", "\t\t}\n", "\t\treturn si\n", "\tdefault:\n", "\t\treturn int64(0)\n", "\t}\n", "}\n"),
        ("alVecGetOr")("func alVecGetOr(v any, i any, d any) any {\n", "\txs, ok := v.([]any)\n", "\tif !ok {\n", "\t\tpanic(\"vec-get-or: expected vec\")\n", "\t}\n", "\tvar idx int64\n", "\tswitch iv := i.(type) {\n", "\tcase int64:\n", "\t\tidx = iv\n", "\tcase int:\n", "\t\tidx = int64(iv)\n", "\tdefault:\n", "\t\tpanic(\"vec-get-or: expected integer index\")\n", "\t}\n", "\tif idx < 0 {\n", "\t\tidx += int64(len(xs))\n", "\t}\n", "\tif idx < 0 || idx >= int64(len(xs)) {\n", "\t\treturn d\n", "\t}\n", "\treturn xs[idx]\n", "}\n"),
        ("alLen")("func alLen(v any) int64 {\n", "\tswitch x := v.(type) {\n", "\tcase string:\n", "\t\treturn int64(len(x))\n", "\tcase []any:\n", "\t\treturn int64(len(x))\n", "\tcase []float64:\n", "\t\treturn int64(len(x))\n", "\tcase []int64:\n", "\t\treturn int64(len(x))\n", "\tcase []float32:\n", "\t\treturn int64(len(x))\n", "\tcase []int32:\n", "\t\treturn int64(len(x))\n", "\tcase []uint8:\n", "\t\treturn int64(len(x))\n", "\tcase map[any]any:\n", "\t\treturn int64(len(x))\n", "\tcase AlPair:\n", "\t\tvar n int64\n", "\t\tcur := v\n", "\t\tfor p, ok := cur.(AlPair); ok; p, ok = cur.(AlPair) {\n", "\t\t\tn++\n", "\t\t\tcur = p.Tail\n", "\t\t}\n", "\t\tif s, ok := cur.([]any); ok {\n", "\t\t\tn += int64(len(s))\n", "\t\t}\n", "\t\treturn n\n", "\tdefault:\n", "\t\treturn 0\n", "\t}\n", "}\n"),
        ("alSub")("func alSub(s any, i, j int64) any {\n", "\tswitch x := s.(type) {\n", "\tcase string:\n", "\t\treturn x[i:j]\n", "\tcase []any:\n", "\t\treturn x[i:j]\n", "\tdefault:\n", "\t\treturn nil\n", "\t}\n", "}\n")
    ).

%% Emit conversions, list/map operations and control helpers.
% local
% -spec xar_go_prelude_runtime(map()) -> string().
xar_go_prelude_runtime(Used) ->
    xar_cge_m_prelude(
        Used,
        ("alInt")("func alInt(x any) int64 {\n", "\tswitch v := x.(type) {\n", "\tcase int64:\n", "\t\treturn v\n", "\tcase int:\n", "\t\treturn int64(v)\n", "\tcase float64:\n", "\t\treturn int64(v)\n", "\tcase string:\n", "\t\tvar n int64\n", "\t\tneg := false\n", "\t\ti := 0\n", "\t\tif i < len(v) && v[i] == '-' { neg = true; i++ }\n", "\t\tfor ; i < len(v) && v[i] >= '0' && v[i] <= '9'; i++ { n = n*10 + int64(v[i]-'0') }\n", "\t\tif neg { return -n }\n", "\t\treturn n\n", "\tdefault:\n", "\t\treturn 0\n", "\t}\n", "}\n"),
        ("alStr")("func alStr(x any) string {\n", "\tswitch v := x.(type) {\n", "\tcase string:\n", "\t\treturn v\n", "\tcase int64:\n", "\t\tif v == 0 { return \"0\" }\n", "\t\tneg := v < 0\n", "\t\tvar u uint64\n", "\t\tif neg { u = uint64(-v) } else { u = uint64(v) }\n", "\t\tvar buf [20]byte\n", "\t\ti := len(buf)\n", "\t\tfor u > 0 { i--; buf[i] = byte('0' + u%10); u /= 10 }\n", "\t\tif neg { i--; buf[i] = '-' }\n", "\t\treturn string(buf[i:])\n", "\tcase int:\n", "\t\treturn alStr(int64(v))\n", "\tcase bool:\n", "\t\tif v { return \"t\" }\n", "\t\treturn \"nil\"\n", "\tcase nil:\n", "\t\treturn \"nil\"\n", "\tdefault:\n", "\t\treturn \"\"\n", "\t}\n", "}\n"),
        ("alCat")("func alCat(parts ...any) string { out := \"\"; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }\n"),
        ("alCons")("func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }\n"),
        ("alHead")("func alHead(x any) any { return x.(AlPair).Head }\n"),
        ("alListHeadOr")("func alListHeadOr(xs any, d any) any {\n", "\tif xs == nil {\n", "\t\treturn d\n", "\t}\n", "\tswitch v := xs.(type) {\n", "\tcase AlPair:\n", "\t\treturn v.Head\n", "\tcase []any:\n", "\t\tif len(v) == 0 {\n", "\t\t\treturn d\n", "\t\t}\n", "\t\treturn v[0]\n", "\tdefault:\n", "\t\tpanic(\"list-head-or: expected list\")\n", "\t}\n", "}\n"),
        ("alTail")("func alTail(x any) any { return x.(AlPair).Tail }\n"),
        ("alIsPair")("func alIsPair(x any) bool { _, ok := x.(AlPair); return ok }\n"),
        ("alIsVec")("func alIsVec(x any) bool { _, ok := x.([]any); return ok }\n"),
        ("alList")("func alList(xs ...any) []any { return xs }\n"),
        ("alGet")("func alGet(m any, k any) any { if mp, ok := m.(map[any]any); ok { return mp[k] }; panic(\"get: expected map[any]any\") }\n"),
        ("alMapGetOr")("func alMapGetOr(m any, k any, d any) any {\n", "\tmp, ok := m.(map[any]any)\n", "\tif !ok {\n", "\t\tpanic(\"map-get-or: expected map\")\n", "\t}\n", "\tif v, found := mp[k]; found {\n", "\t\treturn v\n", "\t}\n", "\treturn d\n", "}\n"),
        ("alMapFold")("func alMapFold[A any, K comparable, V any](fn func(A, K, V) A, init A, m map[K]V) A {\n", "\tacc := init\n", "\tfor k, v := range m {\n", "\t\tacc = fn(acc, k, v)\n", "\t}\n", "\treturn acc\n", "}\n"),
        ("alPut")("func alPut(m any, k, v any) any {\n", "\tif mp, ok := m.(map[any]any); ok {\n", "\t\tout := make(map[any]any, len(mp)+1)\n", "\t\tfor mk, mv := range mp { out[mk] = mv }\n", "\t\tout[k] = v\n", "\t\treturn out\n", "\t}\n", "\treturn m\n", "}\n"),
        ("alHas")("func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic(\"map-has: expected map\") }\n"),
        ("alDel")("func alDel(m any, k any) map[any]any {\n", "\tmp, ok := m.(map[any]any)\n", "\tif !ok { panic(\"map-del: expected map\") }\n", "\tout := make(map[any]any, len(mp))\n", "\tfor mk, mv := range mp { if mk != k { out[mk] = mv } }\n", "\treturn out\n", "}\n"),
        ("alApply")("func alApply(fn any, args any) any { _ = args; return fn }\n"),
        ("alAssert")("func alAssert(ok bool, kind string) { if !ok { panic(kind + \" contract failed\") } }\n"),
        ("alBigInt")("func alBigInt(s string) any { panic(\"Alien integer literal \" + s + \" exceeds the Go view's 64-bit range\") }\n"),
        ("alNaN")("func alNaN() float64 { var z float64; return z / z }\n"),
        ("alInf")("func alInf(sign float64) float64 { var z float64; return sign / z }\n"),
        ("alNegZero")("func alNegZero() float64 { var z float64; return -z }\n"),
        ("alCatchReturn")("func alCatchReturn(fn func() any) (res any) {\n", "\tdefer func() {\n", "\t\tif r := recover(); r != nil {\n", "\t\t\tres = r\n", "\t\t}\n", "\t}()\n", "\treturn fn()\n", "}\n"),
        ("alReturnVal")("func alReturnVal(v any) any { panic(v) }\n"),
        ("alFuture")("func alFuture(fn func() any) chan any { ch := make(chan any, 1); go func() { ch <- fn() }(); return ch }\n"),
        ("alForce")("func alForce(ch chan any) any { return <-ch }\n"),
        ("alRecv")("func alRecv() any { return nil }\n"),
        ("alRecvTimeout")("func alRecvTimeout(ms int64) any { _ = ms; return nil }\n"),
        ("alQuasiquote")("func alQuasiquote(x any) any { return x }\n"),
        ("alUnquote")("func alUnquote(x any) any { return x }\n"),
        ("alUnquoteSplice")("func alUnquoteSplice(x any) any { return x }\n"),
        ("alValues")("func alValues(xs ...any) []any { return xs }\n")
    ).

%% Emit selected Go helpers in declaration dependency order.
xar_go_prelude_code(Used) ->
    (xar_go_prelude_values(Used) ++ xar_go_prelude_vector_access(Used) ++ xar_go_prelude_vector_ops(Used) ++ xar_go_prelude_runtime(Used) ++ xar_go_fpx_prelude(Used) ++ xar_t15_go_prelude_narrow(Used)).

%% Emit native binary64 FMA, exact binary32 FMA via round-to-odd, and binary16 bit converters.
% local
% -spec xar_go_fpx_prelude(map()) -> string().
xar_go_fpx_prelude(Used) ->
    xar_cge_m_prelude(
        Used,
        ("alF64Fma")("func alF64Fma(a, b, c float64) float64 { return alMath.FMA(a, b, c) }\n"),
        ("alF64Floor")("func alF64Floor(x float64) float64 { return alMath.Floor(x) }\n"),
        ("alF64Ceil")("func alF64Ceil(x float64) float64 { return alMath.Ceil(x) }\n"),
        ("alF64Trunc")("func alF64Trunc(x float64) float64 { return alMath.Trunc(x) }\n"),
        ("alF32Fma")("func alF32Fma(a, b, c float64) float64 {\n", "\ta, b, c = float64(float32(a)), float64(float32(b)), float64(float32(c))\n", "\tp := a * b // The binary32 product is exact in binary64.\n", "\tif alMath.Abs(p) < alMath.Abs(c) { p, c = c, p }\n", "\ts := p + c\n", "\tif alMath.IsInf(s, 0) || alMath.IsNaN(s) { return s }\n", "\terr := c - (s - p) // FastTwoSum residual.\n", "\tif err != 0 && alMath.Float64bits(s)&1 == 0 { s = alMath.Nextafter(s, alMath.Copysign(alMath.Inf(1), err)) }\n", "\treturn float64(float32(s)) // Round-to-odd above prevents double rounding.\n}\n"),
        ("alF16Widen")("func alF16Widen(h int64) float64 {\n", "\tsign, exp, frac := (uint64(h)&0x8000)<<48, (uint64(h)>>10)&31, uint64(h)&1023\n", "\tif exp == 0 { return alMath.Float64frombits(sign | alMath.Float64bits(float64(frac) * 0x1p-24)) }\n", "\tif exp == 31 {\n", "\t\texp = 2047\n", "\t\tif frac != 0 { frac |= 512 } // Quiet, preserving sign and payload.\n", "\t} else { exp += 1008 }\n", "\treturn alMath.Float64frombits(sign | exp<<52 | frac<<42)\n}\n"),
        ("alF16Narrow")("func alF16Narrow(x float64) int64 {\n", "\tbits := alMath.Float32bits(float32(x))\n", "\tsign, exp, frac := (bits>>16)&0x8000, (bits>>23)&255, bits&0x7fffff\n", "\tif exp == 255 && frac != 0 { return 0x7e00 }\n", "\tif exp >= 143 { return int64(sign | 0x7c00) }\n", "\tif exp < 102 { return int64(sign) }\n", "\tvar base, shift, mant uint32 = 0, 126 - exp, frac | 0x800000\n", "\tif exp >= 113 { base, shift, mant = (exp-112)<<10, 13, frac }\n", "\t// Add half minus one, plus the retained bit for ties-to-even.\n", "\trounded := (mant + ((1<<(shift-1))-1) + ((mant>>shift)&1)) >> shift\n", "\treturn int64(sign | (base + rounded))\n}\n")
    ).

%% Scan rendered Go body text for referenced helpers and types before emitting the selective prelude.
xar_go_render_prelude(Body) ->
    Names = xar_helpers_used_loop(xar_go_helper_names(), Body, nil),
    U0 = xar_list_to_set(Names),
    U0b = case al_truthy(xar_str_contains_p(Body, "alNarrow[")) of
        true -> al_put(U0, "alNarrow", true);
        false -> U0
    end,
    U1 = case (maps:is_key("alAnd", U0b) orelse maps:is_key("alOr", U0b)) of
        true -> al_put(U0b, "alTruthy", true);
        false -> U0b
    end,
    U2 = case maps:is_key("alVecRef", U1) of
        true -> al_put(U1, "alAt", true);
        false -> U1
    end,
    U2b = case maps:is_key("alEqual", U2) of
        true -> al_put(U2, "alEq", true);
        false -> U2
    end,
    U3 = case al_truthy(xar_str_contains_p(Body, "AlSym")) of
        true -> al_put(U2b, "AlSym", true);
        false -> U2b
    end,
    U4 = case al_truthy(xar_str_contains_p(Body, "AlPid")) of
        true -> al_put(U3, "AlPid", true);
        false -> U3
    end,
    U5 = case (al_truthy(xar_str_contains_p(Body, "AlPair")) orelse
        maps:is_key("alListHeadOr", U4) orelse
        maps:is_key("alVecFromList", U4) orelse
        maps:is_key("alLen", U4) orelse
        maps:is_key("alEqual", U4)) of
        true -> al_put(U4, "AlPair", true);
        false -> U4
    end,
    T21 = xar_t21_go_prelude(Body),
    case ((al_len(maps:keys(U5)) =:= 0) andalso (al_len(T21) =:= 0)) of
        true -> "";
        false -> ("// Alien semantics helpers used below\n" ++ xar_go_prelude_code(U5) ++ T21 ++ "\n")
    end.

%% Emit the Go view summary header comment, optional effect list, and `package <name>` declaration.
xar_go_render_banner(Stats, PkgName) ->
    Df = al_at(Stats, 0),
    St = al_at(Stats, 1),
    Ef = al_at(Stats, 2),
    Head = ("// [Alien pure view (go) | " ++ al_str(Df) ++ " fns, " ++ al_str(St) ++ " structs | " ++ al_str(Ef) ++ " effectful]\n"),
    Eff = xar_format_effects(Stats),
    EffLine = case (Eff =:= nil orelse Eff =:= []) of
        true -> "";
        false -> ("// effects: " ++ Eff ++ "\n")
    end,
    (Head ++ EffLine ++ "package " ++ PkgName ++ "\n\n").

%% Extract raw parameter type annotations (or nil for untyped params) from a Go function parameter list.
xar_go_extract_param_tys(Ps, Stbl, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false -> case (is_atom(al_car(Ps)) andalso (string:lowercase(al_str(al_car(Ps))) =:= "&rest")) of
            true -> case al_pairp(al_cdr(Ps)) of
                true ->
                    {values, _Sym, HasTy, Ty, _Hp, _Pred} = xar_split_typed_param(al_car(al_cdr(Ps))),
                    lists:reverse(al_cons(case al_truthy(HasTy) of
    true -> xar_rest_elem_ty(Ty, nil, Stbl);
    false -> nil
end, Acc));
                false -> lists:reverse(Acc)
            end;
            false -> {values, _Sym_1, HasTy_1, Ty_1, _Hp_1, _Pred_1} = xar_split_typed_param(al_car(Ps)),
            xar_go_extract_param_tys(
                al_cdr(Ps),
                Stbl,
                al_cons(case al_truthy(HasTy_1) of
                    true -> Ty_1;
                    false -> nil
                end, Acc)
            )
        end
    end.

%% Record Go generic-ADT parent links and colliding multi-variant `<Name>Variant` renames for every
%% variant of a `(data ...)` declaration in `stbl`.
xar_go_prescan_data_variants(Vs, ModPfx, Tlow, Tname, IsMulti, IsGen, Menv, Kw, Stbl) ->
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
            Vname = xar_go_lookup_pascal(Vraw, Menv, Stbl, Kw),
            Same = ((Tlow =:= Vlow) orelse (Tname =:= Vname)),
            S1 = case (al_truthy(Same) andalso (not al_truthy(IsMulti))) of
                true -> al_put(Stbl, ("__go_single___adt_" ++ Vkey), true);
                false -> case (al_truthy(Same) andalso al_truthy(IsMulti)) of
                    true -> al_put(Stbl, ("__go_vrename___adt_" ++ Vkey), (Vname ++ "Variant"));
                    false -> Stbl
                end
            end,
            S2 = case al_truthy(IsGen) of
                true -> al_put(S1, ("__go_vgeneric___adt_" ++ Vkey), Tname);
                false -> S1
            end,
            xar_go_prescan_data_variants(al_cdr(Vs), ModPfx, Tlow, Tname, IsMulti, IsGen, Menv, Kw, S2)
    end.

%% Prescan Go single-variant and multi-variant same-name ADTs, generic ADT variant links, and function
%% parameter type lists into `stbl` so constructors and matches emit `go vet`-clean Go code.
xar_go_prescan_extras(Forms, ModPfx, Kw, Stbl) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Stbl;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true -> xar_go_prescan_extras(Rem, ModPfx, Kw, Stbl);
                false ->
                    Hn = al_str(al_car(F)),
                    Flen = xar_proper_list_len(F),
                    case ((Hn =:= "module") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                        true -> Mpfx = string:lowercase(al_str(al_car(al_cdr(F)))),
                        S1 = xar_go_prescan_extras(al_cdr(al_cdr(F)), Mpfx, Kw, Stbl),
                        xar_go_prescan_extras(Rem, ModPfx, Kw, S1);
                        false -> case ((Hn =:= "data") andalso
                            (Flen >= 3) andalso
                            (is_atom(al_car(al_cdr(F))) orelse
                                (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                            true -> {values, _Tsym, Traw, Tps} = xar_split_type_hdr(al_car(al_cdr(F))),
                            Vs = al_cdr(al_cdr(F)),
                            Tlow = string:lowercase(Traw),
                            Menv = xar_env_with_mod(xar_go_env_empty(Stbl), ModPfx, #{}, #{}),
                            Tname = xar_go_lookup_pascal(Traw, Menv, Stbl, Kw),
                            IsMulti = ((is_list(Vs) andalso Vs =/= []) andalso al_pairp(al_cdr(Vs))),
                            IsGen = (not (Tps =:= nil orelse Tps =:= [])),
                            S1_1 = xar_go_prescan_data_variants(Vs, ModPfx, Tlow, Tname, IsMulti, IsGen, Menv, Kw, Stbl),
                            xar_go_prescan_extras(Rem, ModPfx, Kw, S1_1);
                            false -> case ((Flen >= 3) andalso
                                ((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) andalso
                                al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) of
                                true -> {values, _Fsym, Fraw, _Tps} = xar_split_fn_hdr(al_car(al_cdr(F))),
                                Params = al_car(al_cdr(al_cdr(F))),
                                Ptys = case (is_list(Params) andalso Params =/= []) of
                                    true -> xar_go_extract_param_tys(Params, Stbl, nil);
                                    false -> nil
                                end,
                                Flow = string:lowercase(Fraw),
                                Fkey = case (ModPfx =:= nil orelse ModPfx =:= []) of
                                    true -> Flow;
                                    false -> (ModPfx ++ "/" ++ Flow)
                                end,
                                Wcs = xar_t15_where(al_car(al_cdr(F))),
                                S0 = case (Ptys =:= nil orelse Ptys =:= []) of
                                    true -> Stbl;
                                    false -> al_put(Stbl, ("__go_fn_ptys_" ++ Fkey), Ptys)
                                end,
                                S1_2 = case (Wcs =:= nil orelse Wcs =:= []) of
                                    true -> S0;
                                    false -> al_put(S0, ("__go_fn_where_" ++ Fkey), Wcs)
                                end,
                                xar_go_prescan_extras(Rem, ModPfx, Kw, S1_2);
                                false -> xar_go_prescan_extras(Rem, ModPfx, Kw, Stbl)
                            end
                        end
                    end
            end
    end.

%% Full Go rendering pipeline combining the Wave-T11 preparation, prescan, injective mangling, sole-module package
%% detection, selective prelude, the checked exact-numeric preamble, and UTF-8 sanitization.
xar_render_go_program_full(Forms0, Annotate, Cases, Docs) ->
    R = begin
        % with-arena
        {values, Forms, Info} = xar_t11_prepare(Forms0, "go"),
        Stats = xar_prescan_with_cases(Forms, Cases),
        Kw = xar_go_build_mangle(Forms, al_at(Stats, 7)),
        SoleMod = xar_go_detect_sole_mod(Forms),
        PkgName = xar_go_pkg_name(SoleMod, Kw),
        Stbl0 = xar_t11_stbl(xar_fix_pascal_collisions(al_put(al_at(Stats, 7), "__kw_go", Kw)), Info, "go"),
        Stbl1 = case (SoleMod =:= nil orelse SoleMod =:= []) of
            true -> Stbl0;
            false -> al_put(Stbl0, "__go_sole_mod", SoleMod)
        end,
        Stbl = xar_go_prescan_extras(Forms, nil, Kw, Stbl1),
        Banner = xar_go_render_banner(Stats, PkgName),
        Env0 = xar_go_env_seed_top_defs(Forms, xar_go_env_empty(Stbl), Stbl),
        Body = xar_go_render_top_loop(Forms, Stbl, Annotate, Env0, Docs, "t:", 0, nil),
        Prelude = xar_go_render_prelude(Body),
        Numpre = xar_t11_num_prelude("go", Stbl),
        Out = xar_go_fix_utf8(
            case (al_len(Body) =:= 0) of
                true -> Banner;
                false ->
                    (Banner ++ case al_truthy(xar_str_contains_p(Prelude, "alMath.")) of
                true -> "import alMath \"math\"\n\n";
                false -> ""
            end ++ Prelude ++ Numpre ++ Body)
            end
        ),
        al_vec([Out, al_at(Stats, 0), al_at(Stats, 1), al_at(Stats, 2), xar_count_lines(Out)])
    end,
    {values, al_at(R, 0), al_at(R, 1), al_at(R, 2), al_at(R, 3), al_at(R, 4)}.

%% Render an Alien file to Go using raw source text to preserve declaration casing and `;;` docblocks.
xar_render_go_program_src(Src, Forms, Annotate) ->
    xar_render_go_program_full(Forms, Annotate, xar_scan_decl_cases(Src), xar_scan_docblocks(Src)).

al_toplevel() ->
    xar_cge_m_twin(
        def(
            'xar-l-bind-params-loop',
            ps('is-macro', env, stbl, 'acc-n', 'acc-t', 'acc-p', 'acc-u'),
            begin
                Kw = xar_env_kw(env),
                case (ps =:= nil orelse ps =:= []) of
                    true -> {values, lists:reverse('acc-n'), lists:reverse('acc-t'), nil, lists:reverse('acc-p'), lists:reverse('acc-u'), env};
                    false -> case ((is_list(ps) andalso ps =/= []) andalso
                        is_atom(al_car(ps)) andalso
                        (string:lowercase(al_str(al_car(ps))) =:= "&rest")) of
                        true -> case al_pairp(al_cdr(ps)) of
                            true ->
                                {values, Sym, HasTy, Ty, HasPred, Pred} = xar_split_typed_param(al_car(al_cdr(ps))),
                                {values, Nm, Env2} = xar_l_env_alloc_wild(Sym, env),
                                Tys = case al_truthy(HasTy) of
                                    true -> xar_l_render_type(xar_rest_elem_ty(Ty, env, stbl), Kw, env, stbl);
                                    false -> xar_l_pick("any", "AlVal")
                                end,
                                NaccP = case al_truthy(HasPred) of
                                    true -> al_cons(Pred, 'acc-p');
                                    false -> 'acc-p'
                                end,
                                {values, lists:reverse(al_cons(Nm, 'acc-n')), lists:reverse(al_cons(Tys, 'acc-t')), true, lists:reverse(NaccP), lists:reverse('acc-u'), Env2};
                            false -> {values, lists:reverse('acc-n'), lists:reverse('acc-t'), nil, lists:reverse('acc-p'), lists:reverse('acc-u'), env}
                        end;
                        false -> case (is_list(ps) andalso ps =/= []) of
                            true -> {values, Sym_1, HasTy_1, Ty_1, HasPred_1, Pred_1} = xar_split_typed_param(al_car(ps)),
                            {values, Nm_1, Env2_1} = xar_l_env_alloc_wild(Sym_1, env),
                            Tys_1 = case al_truthy(HasTy_1) of
                                true -> (xar_l_pick('xar-l-render-type', 'xar-l-render-param-type'))(xar_l_pick(xar_t21_bor_erase(Ty_1), Ty_1), Kw, env, stbl);
                                false -> xar_l_pick("any", "auto")
                            end,
                            NaccP_1 = case al_truthy(HasPred_1) of
                                true -> al_cons(Pred_1, 'acc-p');
                                false -> 'acc-p'
                            end,
                            NaccU = case (al_truthy(HasTy_1) andalso al_truthy(xar_ty_is_unique_p(Ty_1))) of
                                true -> al_cons((Nm_1 ++ ": " ++ al_str(Ty_1)), 'acc-u');
                                false -> 'acc-u'
                            end,
                            xar_l_bind_params_loop(
                                al_cdr(ps),
                                'is-macro',
                                Env2_1,
                                stbl,
                                al_cons(Nm_1, 'acc-n'),
                                al_cons(Tys_1, 'acc-t'),
                                NaccP_1,
                                NaccU
                            );
                            false -> case is_atom(ps) of
                                true -> {values, Nm_2, Env2_2} = xar_l_env_alloc_wild(ps, env),
                                {values, lists:reverse(al_cons(Nm_2, 'acc-n')), lists:reverse(al_cons(xar_l_pick("any", "auto"), 'acc-t')), 'is-macro', lists:reverse('acc-p'), lists:reverse('acc-u'), Env2_2};
                                false -> {values, lists:reverse('acc-n'), lists:reverse('acc-t'), nil, lists:reverse('acc-p'), lists:reverse('acc-u'), env}
                            end
                        end
                    end
                end
            end
        )
    ),
    xar_cge_m_twin(
        def(
            'xar-l-bind-params',
            params('is-macro', env0, stbl),
            begin
                TopUsed = xar_env_used(env0),
                ParamEnv0 = xar_env_with_used(env0, #{}),
                {values, Pnames, Ptypes, HasRest, Preqs, UniqPs, Env1Raw} = xar_l_bind_params_loop(params, 'is-macro', ParamEnv0, stbl, nil, nil, nil, nil),
                Env1 = xar_env_with_used(Env1Raw, xar_merge_used_loop(maps:keys(xar_env_used(Env1Raw)), TopUsed)),
                {values, Pnames, Ptypes, HasRest, Preqs, UniqPs, Env1}
            end
        )
    ),
    xar_cge_m_twin(
        def(
            'xar-l-render-contract-asserts',
            exprs(kind, env, stbl, acc),
            case (exprs =:= nil orelse exprs =:= []) of
                true -> bytes_concat(lists:reverse(acc));
                false ->
                    Es = xar_l_render_cond(al_car(exprs), env, stbl),
                    Line = (xar_l_pick("\talAssert(", "  al_assert(") ++ Es ++ ", \"" ++ kind ++ xar_l_pick("\")\n", "\");\n")),
                    xar_l_render_contract_asserts(al_cdr(exprs), kind, env, stbl, al_cons(Line, acc))
            end
        ),
        def(
            'xar-l-render-contract-comments',
            exprs(kind, env, stbl, acc),
            case (exprs =:= nil orelse exprs =:= []) of
                true -> bytes_concat(lists:reverse(acc));
                false ->
                    Es_1 = (xar_l_pick('xar-sanitize-comment', 'xar-l-sanitize-comment'))(xar_l_render_expr(al_car(exprs), env, stbl), nil),
                    Line_1 = (xar_l_pick("\t// ", "  // ") ++ kind ++ ": " ++ Es_1 ++ "\n"),
                    xar_l_render_contract_comments(al_cdr(exprs), kind, env, stbl, al_cons(Line_1, acc))
            end
        )
    ),
    xar_cge_m_twin(
        def(
            'xar-l-ctor-params',
            pnames(ftypes, acc),
            case (pnames =:= nil orelse pnames =:= []) of
                true -> string_join(lists:reverse(acc), ", ");
                false ->
                    xar_l_ctor_params(
                        al_cdr(pnames),
                        al_cdr(ftypes),
                        al_cons(xar_l_pick((al_car(pnames) ++ " " ++ al_car(ftypes)), (al_car(ftypes) ++ " " ++ al_car(pnames))), acc)
                    )
            end
        )
    ).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_assert(Cond, Kind) ->
    case al_truthy(Cond) of
        true -> ok;
        false -> erlang:error({contract_failed, Kind})
    end.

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

