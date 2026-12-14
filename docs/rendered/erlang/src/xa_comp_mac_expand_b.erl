% [Alien pure view (erlang) | 107 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_sb_std_or_int_name_p/1, xa_sb_check_no_std_redef/1, xa_sb_check_proper_list/2, xa_sb_check_quoted_loop/2, xa_sb_check_quoted/3, xa_sb_check_qq_vec/7, xa_sb_check_qq_loop/4, xa_sb_push_list_checked/4, xa_sb_check_decl_loop/2, xa_sb_check_let_bnds/4, xa_sb_check_cond_cls/4, xa_sb_check_case_cls/4, xa_sb_push_pat_args/6, xa_sb_check_pat_loop/3, xa_sb_check_match_cls/5, xa_sb_check_recv_cls/5, xa_sb_check_lam_params/3, xa_sb_check_typed_params/3, xa_sb_check_data_vars/1, xa_sb_ast_form/7, xa_sb_ast_loop/3, xa_sb_validate_ast/1, xa_pure_push_items/4, xa_pure_param_names/2, xa_pure_push_param_preds/3, xa_pure_push_let/5, xa_pure_push_letstar/4, xa_pure_push_cond/3, xa_pure_push_case/3, xa_pure_push_match/4, xa_pure_top_skip_p/1, xa_pure_syntax_loop/1, xa_pure_typed_binder_p/1, xa_pure_id_chk_loop/1, xa_pure_id_chk/1, xa_chk_binder_uniq_loop/1, xa_chk_binder_not_values_loop/1, xa_chk_lam_hdr_types/1, xa_check_pure_syntax/1, xa_fev_build_env/3, xa_fev_call_macro/6]).

%% Recognizes reserved `xa-std-*`, `xa-pvec-*`, and `__xa_*` internal names that sandboxed code may not redefine.
xa_sb_std_or_int_name_p(S) ->
    Low = string:lowercase(S),
    (((al_len(Low) >= 7) andalso (al_sub(Low, 0, 7) =:= "xa-std-")) orelse
        ((al_len(Low) >= 8) andalso (al_sub(Low, 0, 8) =:= "xa-pvec-")) orelse
        ((al_len(Low) >= 5) andalso (al_sub(Low, 0, 5) =:= "__xa_"))).

%% Sandbox preflight rejecting top-level definitions that attempt to shadow `xa-std-*` or `__xa_*` names.
xa_sb_check_no_std_redef(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> true;
        false ->
            F0 = al_car(Forms),
            F = case ((is_list(F0) andalso F0 =/= []) andalso
                (al_car(F0) =:= '__xa_mod_top') andalso
                al_pairp(al_cdr(al_cdr(F0)))) of
                true -> al_nth(2, F0);
                false -> F0
            end,
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "defun") orelse
                        (Hn =:= "defun-local") orelse
                        (Hn =:= "def") orelse
                        (Hn =:= "def-") orelse
                        (Hn =:= "defvar")) of
                        true ->
                            Nm = case al_pairp(al_cdr(F)) of
                                true -> xa_def_hdr_name(al_nth(1, F));
                                false -> nil
                            end,
                            case ((not (Nm =:= nil orelse Nm =:= [])) andalso al_truthy(xa_sb_std_or_int_name_p(al_str(Nm)))) of
                                true -> error("Sandbox forbids redefining stdlib/internal functions");
                                false -> xa_sb_check_no_std_redef(al_cdr(Forms))
                            end;
                        false -> xa_sb_check_no_std_redef(al_cdr(Forms))
                    end;
                false -> xa_sb_check_no_std_redef(al_cdr(Forms))
            end
    end.

%% Verifies a list is proper and bounded by `lim` elements under sandbox AST resource limits.
xa_sb_check_proper_list(Xs, Lim) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (Lim =< 0) of
            true -> error("Sandbox quoted literal too large");
            false -> case (is_list(Xs) andalso Xs =/= []) of
                true -> xa_sb_check_proper_list(al_cdr(Xs), (Lim - 1));
                false -> error("Sandbox improper list in code position")
            end
        end
    end.

%% Explicit-stack quota checker bounding quoted-datum size (<=4096 conses) and nesting depth (<=128) in sandbox mode.
xa_sb_check_quoted_loop(Qstk, Qcnt) ->
    case (Qcnt > 4096) of
        true -> error("Sandbox quoted literal too large");
        false -> case (Qstk =:= nil orelse Qstk =:= []) of
            true -> Qcnt;
            false -> Top = al_car(Qstk),
            Rem = al_cdr(Qstk),
            Val = al_car(Top),
            D = al_cdr(Top),
            case (D > 128) of
                true -> error("Sandbox AST depth limit exceeded");
                false -> case (is_list(Val) andalso Val =/= []) of
                    true -> S1 = al_cons(al_cons(al_cdr(Val), D), Rem),
                    xa_sb_check_quoted_loop(al_cons(al_cons(al_car(Val), (D + 1)), S1), (Qcnt + 1));
                    false -> xa_sb_check_quoted_loop(Rem, Qcnt)
                end
            end
        end
    end.

%% Validates a quoted literal against sandbox depth/size caps and charges its nodes to the 32,768 total AST budget.
xa_sb_check_quoted(Datum, Depth, Nodes) ->
    Qcnt = xa_sb_check_quoted_loop([al_cons(Datum, Depth)], 0),
    Nn = (Nodes + (Qcnt + 1)),
    case (Nn > 32768) of
        true -> error("Sandbox AST node limit exceeded");
        false -> Nn
    end.

%% Walks a quasiquoted `__xa_vec_lit` element list under sandbox quotas, queueing depth-0 `,@` splices as code
%% and other elements individually without treating tail sublists as dotted unquote/quasiquote forms.
xa_sb_check_qq_vec(Xs, D, Qqd, Qstk, Astk, Nodes, Qcnt) ->
    case (Qcnt > 4096) of
        true -> error("Sandbox quoted literal too large");
        false -> case (Nodes > 32768) of
            true -> error("Sandbox AST node limit exceeded");
            false -> case (Xs =:= nil orelse Xs =:= []) of
                true -> xa_sb_check_qq_loop(Qstk, Astk, Nodes, Qcnt);
                false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
                    true -> error("Malformed vector literal");
                    false -> El = al_car(Xs),
                    Rest = al_cdr(Xs),
                    case ((Qqd =:= 0) andalso
                        (is_list(El) andalso El =/= []) andalso
                        is_atom(al_car(El)) andalso
                        (string:lowercase(al_str(al_car(El))) =:= "unquote-splicing")) of
                        true ->
                            case al_null(xa_qq_one_arg_p(al_cdr(El))) of
                                true -> error("Sandbox improper list in code position");
                                false ->
                                    xa_sb_check_qq_vec(
                                        Rest,
                                        D,
                                        Qqd,
                                        Qstk,
                                        al_cons(al_cons(al_nth(1, El), (D + 1)), Astk),
                                        (Nodes + 2),
                                        (Qcnt + 1)
                                    )
                            end;
                        false -> xa_sb_check_qq_vec(Rest, D, Qqd, al_cons([El, (D + 1), Qqd], Qstk), Astk, (Nodes + 1), (Qcnt + 1))
                    end
                end
            end
        end
    end.

%% Sandbox AST quota validator for `quasiquote` templates that bounds literal nodes while queueing depth-0 unquotes.
xa_sb_check_qq_loop(Qstk, Astk, Nodes, Qcnt) ->
    case (Qcnt > 4096) of
        true -> error("Sandbox quoted literal too large");
        false -> case (Nodes > 32768) of
            true -> error("Sandbox AST node limit exceeded");
            false -> case (Qstk =:= nil orelse Qstk =:= []) of
                true -> al_cons(Astk, Nodes);
                false -> Top = al_car(Qstk),
                Rem = al_cdr(Qstk),
                Val = al_nth(0, Top),
                D = al_nth(1, Top),
                Qqd = al_nth(2, Top),
                case (D > 128) of
                    true -> error("Sandbox AST depth limit exceeded");
                    false -> case al_null((is_list(Val) andalso Val =/= [])) of
                        true -> xa_sb_check_qq_loop(Rem, Astk, (Nodes + 1), Qcnt);
                        false -> Hd = al_car(Val),
                        Tl = al_cdr(Val),
                        case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "__xa_vec_lit")) of
                            true -> xa_sb_check_qq_vec(Tl, D, Qqd, Rem, Astk, (Nodes + 1), (Qcnt + 1));
                            false -> case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "unquote")) of
                                true -> case al_null(xa_qq_one_arg_p(Tl)) of
                                    true -> error("Sandbox improper list in code position");
                                    false -> case (Qqd =:= 0) of
                                        true -> xa_sb_check_qq_loop(Rem, al_cons(al_cons(al_car(Tl), (D + 1)), Astk), (Nodes + 2), Qcnt);
                                        false -> xa_sb_check_qq_loop(al_cons([al_car(Tl), (D + 1), (Qqd - 1)], Rem), Astk, (Nodes + 1), (Qcnt + 1))
                                    end
                                end;
                                false -> case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "unquote-splicing")) of
                                    true -> case al_null(xa_qq_one_arg_p(Tl)) of
                                        true -> error("Sandbox improper list in code position");
                                        false -> case (Qqd =:= 0) of
                                            true -> error("unquote-splicing (,@) only valid inside list quasiquote");
                                            false -> xa_sb_check_qq_loop(al_cons([al_car(Tl), (D + 1), (Qqd - 1)], Rem), Astk, (Nodes + 1), (Qcnt + 1))
                                        end
                                    end;
                                    false -> case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "quasiquote")) of
                                        true -> case al_null(xa_qq_one_arg_p(Tl)) of
                                            true -> error("Sandbox improper list in code position");
                                            false -> xa_sb_check_qq_loop(al_cons([al_car(Tl), (D + 1), (Qqd + 1)], Rem), Astk, (Nodes + 1), (Qcnt + 1))
                                        end;
                                        false -> case ((Qqd =:= 0) andalso
                                            (is_list(Hd) andalso Hd =/= []) andalso
                                            is_atom(al_car(Hd)) andalso
                                            (string:lowercase(al_str(al_car(Hd))) =:= "unquote-splicing")) of
                                            true -> case al_null(xa_qq_one_arg_p(al_cdr(Hd))) of
                                                true -> error("Sandbox improper list in code position");
                                                false ->
                                                    xa_sb_check_qq_loop(
                                                        al_cons([Tl, D, 0], Rem),
                                                        al_cons(al_cons(al_nth(1, Hd), (D + 1)), Astk),
                                                        (Nodes + 2),
                                                        (Qcnt + 1)
                                                    )
                                            end;
                                            false -> S1 = al_cons([Tl, D, Qqd], Rem),
                                            xa_sb_check_qq_loop(al_cons([Hd, (D + 1), Qqd], S1), Astk, (Nodes + 1), (Qcnt + 1))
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

%% Pushes a proper list's elements onto the sandbox AST check stack while enforcing the 32,768-node budget.
xa_sb_push_list_checked(Xs, Depth, Stk, Nodes) ->
    case (Nodes > 32768) of
        true -> error("Sandbox AST node limit exceeded");
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> al_cons(Stk, Nodes);
            false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
                true -> error("Sandbox improper list in code position");
                false -> xa_sb_push_list_checked(al_cdr(Xs), Depth, al_cons(al_cons(al_car(Xs), Depth), Stk), (Nodes + 1))
            end
        end
    end.

%% Validates type/struct declaration subtrees against sandbox proper-list, depth (<=128), and total node limits.
xa_sb_check_decl_loop(Dstk, Nodes) ->
    case (Nodes > 32768) of
        true -> error("Sandbox AST node limit exceeded");
        false -> case (Dstk =:= nil orelse Dstk =:= []) of
            true -> Nodes;
            false -> Top = al_car(Dstk),
            Rem = al_cdr(Dstk),
            Node = al_car(Top),
            D = al_cdr(Top),
            case (D > 128) of
                true -> error("Sandbox AST depth limit exceeded");
                false -> case al_null((is_list(Node) andalso Node =/= [])) of
                    true -> xa_sb_check_decl_loop(Rem, (Nodes + 1));
                    false -> Pr = xa_sb_push_list_checked(Node, (D + 1), Rem, (Nodes + 1)),
                    xa_sb_check_decl_loop(al_car(Pr), al_cdr(Pr))
                end
            end
        end
    end.

%% Validates `let`/`let*` bindings and optional type annotations under sandbox AST depth and node caps.
xa_sb_check_let_bnds(Bnds, Depth, Stk, Nodes) ->
    case (Nodes > 32768) of
        true -> error("Sandbox AST node limit exceeded");
        false -> case (Bnds =:= nil orelse Bnds =:= []) of
            true -> al_cons(Stk, Nodes);
            false -> case al_null((is_list(Bnds) andalso Bnds =/= [])) of
                true -> error("Sandbox improper list in code position");
                false -> B = al_car(Bnds),
                case (al_null((is_list(B) andalso B =/= [])) orelse
                    al_null(al_pairp(al_cdr(B))) orelse
                    (not al_null(al_cdr(al_cdr(B))))) of
                    true -> error("Sandbox improper list in code position");
                    false ->
                        Lhs = al_car(B),
                        Rhs = al_nth(1, B),
                        case is_atom(Lhs) of
                            true -> xa_sb_check_let_bnds(al_cdr(Bnds), Depth, al_cons(al_cons(Rhs, (Depth + 2)), Stk), (Nodes + 2));
                            false -> case ((is_list(Lhs) andalso Lhs =/= []) andalso
                                is_atom(al_car(Lhs)) andalso
                                al_pairp(al_cdr(Lhs)) andalso
                                al_null(al_cdr(al_cdr(Lhs)))) of
                                true -> Nn = xa_sb_check_decl_loop([al_cons(al_nth(1, Lhs), (Depth + 2))], (Nodes + 2)),
                                xa_sb_check_let_bnds(al_cdr(Bnds), Depth, al_cons(al_cons(Rhs, (Depth + 2)), Stk), Nn);
                                false -> error("Sandbox improper list in code position")
                            end
                        end
                end
            end
        end
    end.

%% Validates `cond` clause shapes and charges their subexpressions to the sandbox AST node budget.
xa_sb_check_cond_cls(Cls, Depth, Stk, Nodes) ->
    case (Nodes > 32768) of
        true -> error("Sandbox AST node limit exceeded");
        false -> case (Cls =:= nil orelse Cls =:= []) of
            true -> al_cons(Stk, Nodes);
            false -> case al_null((is_list(Cls) andalso Cls =/= [])) of
                true -> error("Sandbox improper list in code position");
                false -> Cl = al_car(Cls),
                case al_null((is_list(Cl) andalso Cl =/= [])) of
                    true -> error("Sandbox improper list in code position");
                    false ->
                        Pr = xa_sb_push_list_checked(Cl, (Depth + 2), Stk, (Nodes + 1)),
                        xa_sb_check_cond_cls(al_cdr(Cls), Depth, al_car(Pr), al_cdr(Pr))
                end
            end
        end
    end.

%% Validates `case` key datums as quoted literals and queues clause bodies under sandbox AST caps.
xa_sb_check_case_cls(Cls, Depth, Stk, Nodes) ->
    case (Nodes > 32768) of
        true -> error("Sandbox AST node limit exceeded");
        false -> case (Cls =:= nil orelse Cls =:= []) of
            true -> al_cons(Stk, Nodes);
            false -> case al_null((is_list(Cls) andalso Cls =/= [])) of
                true -> error("Sandbox improper list in code position");
                false -> Cl = al_car(Cls),
                case al_null((is_list(Cl) andalso Cl =/= [])) of
                    true -> error("Sandbox improper list in code position");
                    false ->
                        Nn = xa_sb_check_quoted(al_car(Cl), (Depth + 2), (Nodes + 1)),
                        Pr = xa_sb_push_list_checked(al_cdr(Cl), (Depth + 2), Stk, Nn),
                        xa_sb_check_case_cls(al_cdr(Cls), Depth, al_car(Pr), al_cdr(Pr))
                end
            end
        end
    end.

%% Pushes pattern constructor arguments onto the sandbox pattern-complexity stack while counting `or` arity.
xa_sb_push_pat_args(Xs, Depth, Ordepth, Pstk, Nodes, Arms) ->
    case (Nodes > 32768) of
        true -> error("Sandbox AST node limit exceeded");
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> [Pstk, Nodes, Arms];
            false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
                true -> error("Sandbox improper list in code position");
                false -> xa_sb_push_pat_args(
                    al_cdr(Xs),
                    Depth,
                    Ordepth,
                    al_cons([al_car(Xs), Depth, Ordepth], Pstk),
                    (Nodes + 1),
                    (Arms + 1)
                )
            end
        end
    end.

%% Enforces sandbox limits on match patterns: depth <=128, `or` arity <=16, `or` nesting <=4, and Cartesian
%% product <=64.
xa_sb_check_pat_loop(Pstk, Nodes, Orprod) ->
    case (Nodes > 32768) of
        true -> error("Sandbox AST node limit exceeded");
        false -> case (Pstk =:= nil orelse Pstk =:= []) of
            true -> al_cons(Nodes, Orprod);
            false -> Top = al_car(Pstk),
            Rem = al_cdr(Pstk),
            Pat = al_nth(0, Top),
            D = al_nth(1, Top),
            Od = al_nth(2, Top),
            case (D > 128) of
                true -> error("Sandbox AST depth limit exceeded");
                false -> case al_null((is_list(Pat) andalso Pat =/= [])) of
                    true -> xa_sb_check_pat_loop(Rem, (Nodes + 1), Orprod);
                    false -> Hd = al_car(Pat),
                    case is_atom(Hd) of
                        true ->
                            Hn = string:lowercase(al_str(Hd)),
                            case (Hn =:= "quote") of
                                true -> case (al_null(al_pairp(al_cdr(Pat))) orelse (not al_null(al_cdr(al_cdr(Pat))))) of
                                    true -> error("Sandbox improper list in code position");
                                    false ->
                                        Nn = xa_sb_check_quoted(al_nth(1, Pat), (D + 1), (Nodes + 1)),
                                        xa_sb_check_pat_loop(Rem, Nn, Orprod)
                                end;
                                false -> case (Hn =:= "__xa_vec_lit") of
                                    true -> _Ok = xa_sb_check_proper_list(al_cdr(Pat), 4096),
                                    Nn_1 = xa_sb_check_quoted(al_cdr(Pat), (D + 1), (Nodes + 1)),
                                    xa_sb_check_pat_loop(Rem, Nn_1, Orprod);
                                    false -> case (Hn =:= "or") of
                                        true -> Nod = (Od + 1),
                                        Pr = xa_sb_push_pat_args(al_cdr(Pat), (D + 1), Nod, Rem, (Nodes + 1), 0),
                                        Arms = al_nth(2, Pr),
                                        Mult = case (Arms > 1) of
                                            true -> Arms;
                                            false -> 1
                                        end,
                                        Nprod = (Orprod * Mult),
                                        case ((Arms > 16) orelse (Nod > 4) orelse (Nprod > 64)) of
                                            true -> error("Sandbox match complexity limit exceeded: pattern or-expansion limit exceeded");
                                            false -> xa_sb_check_pat_loop(al_car(Pr), al_nth(1, Pr), Nprod)
                                        end;
                                        false -> Pr_1 = xa_sb_push_pat_args(al_cdr(Pat), (D + 1), Od, Rem, (Nodes + 1), 0),
                                        xa_sb_check_pat_loop(al_car(Pr_1), al_nth(1, Pr_1), Orprod)
                                    end
                                end
                            end;
                        false ->
                            Pr_2 = xa_sb_push_pat_args(Pat, (D + 1), Od, Rem, (Nodes + 1), 0),
                            xa_sb_check_pat_loop(al_car(Pr_2), al_nth(1, Pr_2), Orprod)
                    end
                end
            end
        end
    end.

%% Validates all `match` clauses under sandbox pattern-expansion (total product <=256) and AST node caps.
xa_sb_check_match_cls(Cls, Depth, Stk, Nodes, Ormult) ->
    case (Nodes > 32768) of
        true -> error("Sandbox AST node limit exceeded");
        false -> case (Cls =:= nil orelse Cls =:= []) of
            true -> [Stk, Nodes, Ormult];
            false -> case al_null((is_list(Cls) andalso Cls =/= [])) of
                true -> error("Sandbox improper list in code position");
                false -> Cl = al_car(Cls),
                case al_null((is_list(Cl) andalso Cl =/= [])) of
                    true -> error("Sandbox improper list in code position");
                    false ->
                        Ppr = xa_sb_check_pat_loop([[al_car(Cl), (Depth + 2), 0]], (Nodes + 1), 1),
                        Nn = al_car(Ppr),
                        Nm = case (al_cdr(Ppr) > 1) of
                            true -> (Ormult + al_cdr(Ppr));
                            false -> Ormult
                        end,
                        case (Nm > 256) of
                            true -> error("Sandbox match complexity limit exceeded");
                            false ->
                                Pr = xa_sb_push_list_checked(al_cdr(Cl), (Depth + 2), Stk, Nn),
                                xa_sb_check_match_cls(al_cdr(Cls), Depth, al_car(Pr), al_cdr(Pr), Nm)
                        end
                end
            end
        end
    end.

%% Validates `recv-match` patterns, `:when` guards, bodies, and `:after` arms under sandbox complexity limits.
xa_sb_check_recv_cls(Cls, Depth, Stk, Nodes, Ormult) ->
    case (Nodes > 32768) of
        true -> error("Sandbox AST node limit exceeded");
        false -> case (Cls =:= nil orelse Cls =:= []) of
            true -> [Stk, Nodes, Ormult];
            false -> case al_null((is_list(Cls) andalso Cls =/= [])) of
                true -> error("Sandbox improper list in code position");
                false -> Cl = al_car(Cls),
                case al_null((is_list(Cl) andalso Cl =/= [])) of
                    true -> error("Sandbox improper list in code position");
                    false ->
                        Pat = al_car(Cl),
                        case ((is_list(Pat) andalso Pat =/= []) andalso
                            is_atom(al_car(Pat)) andalso
                            (string:lowercase(al_str(al_car(Pat))) =:= ":after")) of
                            true ->
                                Pr1 = xa_sb_push_list_checked(al_cdr(Pat), (Depth + 2), Stk, (Nodes + 1)),
                                Pr2 = xa_sb_push_list_checked(al_cdr(Cl), (Depth + 2), al_car(Pr1), al_cdr(Pr1)),
                                xa_sb_check_recv_cls(al_cdr(Cls), Depth, al_car(Pr2), al_cdr(Pr2), Ormult);
                            false ->
                                Ppr = xa_sb_check_pat_loop([[Pat, (Depth + 2), 0]], (Nodes + 1), 1),
                                Nn = al_car(Ppr),
                                Nm = case (al_cdr(Ppr) > 1) of
                                    true -> (Ormult + al_cdr(Ppr));
                                    false -> Ormult
                                end,
                                case (Nm > 256) of
                                    true -> error("Sandbox match complexity limit exceeded");
                                    false ->
                                        Rest = al_cdr(Cl),
                                        Exprs = case ((is_list(Rest) andalso Rest =/= []) andalso
                                            is_atom(al_car(Rest)) andalso
                                            (string:lowercase(al_str(al_car(Rest))) =:= ":when")) of
                                            true -> al_cdr(Rest);
                                            false -> Rest
                                        end,
                                        Pr = xa_sb_push_list_checked(Exprs, (Depth + 2), Stk, Nn),
                                        xa_sb_check_recv_cls(al_cdr(Cls), Depth, al_car(Pr), al_cdr(Pr), Nm)
                                end
                        end
                end
            end
        end
    end.

%% Validates typed `lambda`/`bind`/`mv-let` binders (bare symbols or 2-element `(sym Type)` pairs) under sandbox AST limits.
xa_sb_check_lam_params(Ps, Depth, Nodes) ->
    case (Nodes > 32768) of
        true -> error("Sandbox AST node limit exceeded");
        false -> case (Ps =:= nil orelse Ps =:= []) of
            true -> Nodes;
            false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
                true -> error("Sandbox improper list in code position");
                false -> P = al_car(Ps),
                case is_atom(P) of
                    true -> xa_sb_check_lam_params(al_cdr(Ps), Depth, (Nodes + 1));
                    false -> case ((is_list(P) andalso P =/= []) andalso
                        is_atom(al_car(P)) andalso
                        al_pairp(al_cdr(P)) andalso
                        al_null(al_cdr(al_cdr(P)))) of
                        true -> Nn = xa_sb_check_decl_loop([al_cons(al_nth(1, P), (Depth + 2))], (Nodes + 1)),
                        xa_sb_check_lam_params(al_cdr(Ps), Depth, Nn);
                        false -> error("Sandbox improper list in code position")
                    end
                end
            end
        end
    end.

%% Validates typed `defun` parameters (including optional type expressions and refinement predicates) under
%% sandbox caps.
xa_sb_check_typed_params(Ps, Depth, Nodes) ->
    case (Nodes > 32768) of
        true -> error("Sandbox AST node limit exceeded");
        false -> case (Ps =:= nil orelse Ps =:= []) of
            true -> Nodes;
            false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
                true -> error("Sandbox improper list in code position");
                false -> P = al_car(Ps),
                case is_atom(P) of
                    true -> xa_sb_check_typed_params(al_cdr(Ps), Depth, (Nodes + 1));
                    false -> case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)) andalso al_pairp(al_cdr(P))) of
                        true -> case al_null(al_cdr(al_cdr(P))) of
                            true -> Nn = xa_sb_check_decl_loop([al_cons(al_nth(1, P), (Depth + 2))], (Nodes + 1)),
                            xa_sb_check_typed_params(al_cdr(Ps), Depth, Nn);
                            false -> case al_null(al_cdr(al_cdr(al_cdr(P)))) of
                                true -> Nn_1 = xa_sb_check_decl_loop([al_cons(al_nth(1, P), (Depth + 2))], (Nodes + 1)),
                                Nn2 = xa_sb_ast_loop([al_cons(al_nth(2, P), (Depth + 2))], Nn_1, 0),
                                xa_sb_check_typed_params(al_cdr(Ps), Depth, Nn2);
                                false -> error("Sandbox improper list in code position")
                            end
                        end;
                        false -> error("Sandbox improper list in code position")
                    end
                end
            end
        end
    end.

%% Ensures sandboxed `data` declarations do not define ADT variants shadowing `xa-std-*` or `__xa_*` names.
xa_sb_check_data_vars(Vs) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> true;
        false -> case al_null((is_list(Vs) andalso Vs =/= [])) of
            true -> error("Sandbox improper list in code position");
            false -> V = al_car(Vs),
            Vn = case is_atom(V) of
                true -> al_str(V);
                false -> case ((is_list(V) andalso V =/= []) andalso is_atom(al_car(V))) of
                    true -> al_str(al_car(V));
                    false -> ""
                end
            end,
            case ((al_len(Vn) > 0) andalso al_truthy(xa_sb_std_or_int_name_p(Vn))) of
                true -> error("Sandbox forbids redefining stdlib/internal functions");
                false -> xa_sb_check_data_vars(al_cdr(Vs))
            end
        end
    end.

%% Per-special-form sandbox AST validator checking proper-list shapes, stdlib redefinition bans, and complexity caps.
xa_sb_ast_form(Hd, Hn, Args, Depth, Rem, Nodes, Ormult) ->
    case (Hn =:= "quote") of
        true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse (not al_null(al_cdr(Args)))) of
            true -> error("Sandbox improper list in code position");
            false ->
                Nn = xa_sb_check_quoted(al_car(Args), (Depth + 1), Nodes),
                xa_sb_ast_loop(Rem, Nn, Ormult)
        end;
        false -> case (Hn =:= "quasiquote") of
            true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse (not al_null(al_cdr(Args)))) of
                true -> error("Sandbox improper list in code position");
                false ->
                    Qpr = xa_sb_check_qq_loop([[al_car(Args), (Depth + 1), 0]], Rem, (Nodes + 1), 0),
                    xa_sb_ast_loop(al_car(Qpr), al_cdr(Qpr), Ormult)
            end;
            false -> case (Hn =:= "__xa_vec_lit") of
                true -> _Ok = xa_sb_check_proper_list(Args, 4096),
                Nn_1 = xa_sb_check_quoted(Args, (Depth + 1), Nodes),
                xa_sb_ast_loop(Rem, Nn_1, Ormult);
                false -> case ((Hn =:= "let") orelse (Hn =:= "let*")) of
                    true -> case al_null((is_list(Args) andalso Args =/= [])) of
                        true -> error("Sandbox improper list in code position");
                        false ->
                            Bpr = xa_sb_check_let_bnds(al_car(Args), Depth, Rem, Nodes),
                            Pr = xa_sb_push_list_checked(al_cdr(Args), (Depth + 1), al_car(Bpr), al_cdr(Bpr)),
                            xa_sb_ast_loop(al_car(Pr), al_cdr(Pr), Ormult)
                    end;
                    false -> case (Hn =:= "cond") of
                        true -> Pr_1 = xa_sb_check_cond_cls(Args, Depth, Rem, Nodes),
                        xa_sb_ast_loop(al_car(Pr_1), al_cdr(Pr_1), Ormult);
                        false -> case (Hn =:= "case") of
                            true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                true -> error("Sandbox improper list in code position");
                                false ->
                                    Cpr = xa_sb_check_case_cls(
                                        al_cdr(Args),
                                        Depth,
                                        al_cons(al_cons(al_car(Args), (Depth + 1)), Rem),
                                        (Nodes + 1)
                                    ),
                                    xa_sb_ast_loop(al_car(Cpr), al_cdr(Cpr), Ormult)
                            end;
                            false -> case (Hn =:= "match") of
                                true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                    true -> error("Sandbox improper list in code position");
                                    false ->
                                        Mpr = xa_sb_check_match_cls(
                                            al_cdr(Args),
                                            Depth,
                                            al_cons(al_cons(al_car(Args), (Depth + 1)), Rem),
                                            (Nodes + 1),
                                            Ormult
                                        ),
                                        xa_sb_ast_loop(al_nth(0, Mpr), al_nth(1, Mpr), al_nth(2, Mpr))
                                end;
                                false -> case (Hn =:= "recv-match") of
                                    true -> Rpr = xa_sb_check_recv_cls(Args, Depth, Rem, (Nodes + 1), Ormult),
                                    xa_sb_ast_loop(al_nth(0, Rpr), al_nth(1, Rpr), al_nth(2, Rpr));
                                    false -> case (Hn =:= "lambda") of
                                        true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                            true -> error("Sandbox improper list in code position");
                                            false ->
                                                Nn_2 = xa_sb_check_lam_params(al_car(Args), Depth, Nodes),
                                                Lh = xa_parse_lambda_hdr(Args),
                                                Rn = case al_truthy(al_nth(2, Lh)) of
                                                    true -> xa_sb_check_decl_loop([al_cons(al_nth(3, Lh), (Depth + 1))], Nn_2);
                                                    false -> Nn_2
                                                end,
                                                Pr_2 = xa_sb_push_list_checked(al_nth(4, Lh), (Depth + 1), Rem, Rn),
                                                xa_sb_ast_loop(al_car(Pr_2), al_cdr(Pr_2), Ormult)
                                        end;
                                        false -> case ((Hn =:= "mv-let") orelse (Hn =:= "bind")) of
                                            true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                                true -> error("Sandbox improper list in code position");
                                                false ->
                                                    Nn_3 = xa_sb_check_lam_params(al_car(Args), Depth, Nodes),
                                                    Pr_3 = xa_sb_push_list_checked(al_cdr(Args), (Depth + 1), Rem, Nn_3),
                                                    xa_sb_ast_loop(al_car(Pr_3), al_cdr(Pr_3), Ormult)
                                            end;
                                            false -> case ((Hn =:= "defun") orelse (Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) of
                                                true -> Fn0 = case (is_list(Args) andalso Args =/= []) of
                                                    true -> xa_def_hdr_name(al_car(Args));
                                                    false -> nil
                                                end,
                                                case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                    (Fn0 =:= nil orelse Fn0 =:= []) orelse
                                                    al_null(al_pairp(al_cdr(Args)))) of
                                                    true -> error("Sandbox improper list in code position");
                                                    false -> case al_truthy(xa_sb_std_or_int_name_p(al_str(Fn0))) of
                                                        true -> error("Sandbox forbids redefining stdlib/internal functions");
                                                        false -> Hn0 = case al_pairp(al_car(Args)) of
                                                            true -> xa_sb_check_decl_loop([al_cons(al_car(Args), (Depth + 1))], (Nodes + 1));
                                                            false -> (Nodes + 1)
                                                        end,
                                                        Pn = xa_sb_check_typed_params(al_nth(1, Args), Depth, Hn0),
                                                        Rest = al_cdr(al_cdr(Args)),
                                                        case al_truthy(xa_defun_has_ret_p(Rest)) of
                                                            true ->
                                                                Rn_1 = xa_sb_check_decl_loop([al_cons(al_nth(1, Rest), (Depth + 1))], Pn),
                                                                Pr_4 = xa_sb_push_list_checked(al_cdr(al_cdr(Rest)), (Depth + 1), Rem, Rn_1),
                                                                xa_sb_ast_loop(al_car(Pr_4), al_cdr(Pr_4), Ormult);
                                                            false ->
                                                                Pr_5 = xa_sb_push_list_checked(Rest, (Depth + 1), Rem, Pn),
                                                                xa_sb_ast_loop(al_car(Pr_5), al_cdr(Pr_5), Ormult)
                                                        end
                                                    end
                                                end;
                                                false -> case (Hn =:= "defvar") of
                                                    true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(is_atom(al_car(Args)))) of
                                                        true -> error("Sandbox improper list in code position");
                                                        false -> case al_truthy(xa_sb_std_or_int_name_p(al_str(al_car(Args)))) of
                                                            true -> error("Sandbox forbids redefining stdlib/internal functions");
                                                            false -> Pr_6 = xa_sb_push_list_checked(al_cdr(Args), (Depth + 1), Rem, (Nodes + 1)),
                                                            xa_sb_ast_loop(al_car(Pr_6), al_cdr(Pr_6), Ormult)
                                                        end
                                                    end;
                                                    false -> case ((Hn =:= "defstruct") orelse (Hn =:= "struct") orelse (Hn =:= "data") orelse (Hn =:= "type")) of
                                                        true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                            (al_null(is_atom(al_car(Args))) andalso
                                                                (not (al_pairp(al_car(Args)) andalso is_atom(al_car(al_car(Args))))))) of
                                                            true -> error("Sandbox improper list in code position");
                                                            false ->
                                                                Tn0 = case is_atom(al_car(Args)) of
                                                                    true -> al_car(Args);
                                                                    false -> al_car(al_car(Args))
                                                                end,
                                                                case al_truthy(xa_sb_std_or_int_name_p(al_str(Tn0))) of
                                                                    true -> error("Sandbox forbids redefining stdlib/internal functions");
                                                                    false ->
                                                                        _Dok = case (Hn =:= "data") of
                                                                            true -> xa_sb_check_data_vars(al_cdr(Args));
                                                                            false -> true
                                                                        end,
                                                                        Dpr = xa_sb_push_list_checked(
                                                                            case al_pairp(al_car(Args)) of
                                                                                true -> Args;
                                                                                false -> al_cdr(Args)
                                                                            end,
                                                                            (Depth + 1),
                                                                            nil,
                                                                            (Nodes + 1)
                                                                        ),
                                                                        Nn_4 = xa_sb_check_decl_loop(al_car(Dpr), al_cdr(Dpr)),
                                                                        xa_sb_ast_loop(Rem, Nn_4, Ormult)
                                                                end
                                                        end;
                                                        false -> Pr_7 = xa_sb_push_list_checked(Args, (Depth + 1), Rem, Nodes),
                                                        xa_sb_ast_loop(al_car(Pr_7), al_cdr(Pr_7), Ormult)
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

%% Explicit-stack sandbox AST validation driver enforcing max depth (128), max nodes (32,768), and match expansion caps.
xa_sb_ast_loop(Stk, Nodes, Ormult) ->
    case (Nodes > 32768) of
        true -> error("Sandbox AST node limit exceeded");
        false -> case (Stk =:= nil orelse Stk =:= []) of
            true -> Nodes;
            false -> Top = al_car(Stk),
            Rem = al_cdr(Stk),
            Node = al_car(Top),
            Depth = al_cdr(Top),
            case (Depth > 128) of
                true -> error("Sandbox AST depth limit exceeded");
                false -> case al_null((is_list(Node) andalso Node =/= [])) of
                    true -> xa_sb_ast_loop(Rem, Nodes, Ormult);
                    false -> Hd = al_car(Node),
                    case is_atom(Hd) of
                        true -> xa_sb_ast_form(Hd, string:lowercase(al_str(Hd)), al_cdr(Node), Depth, Rem, Nodes, Ormult);
                        false ->
                            Pr = xa_sb_push_list_checked(Node, (Depth + 1), Rem, Nodes),
                            xa_sb_ast_loop(al_car(Pr), al_cdr(Pr), Ormult)
                    end
                end
            end
        end
    end.

%% Entry point validating raw user forms against all sandbox AST resource and redefinition invariants.
xa_sb_validate_ast(Forms) ->
    Init = xa_sb_push_list_checked(Forms, 0, nil, 0),
    xa_sb_ast_loop(al_car(Init), al_cdr(Init), 0).

%% Pushes expressions tagged with lexical bound-var set and top-level flag onto the `--pure` syntax check stack.
xa_pure_push_items(Xs, Bnd, Istop, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> xa_pure_push_items(al_cdr(Xs), Bnd, Istop, al_cons([al_car(Xs), Bnd, Istop], Stk))
    end.

%% Extracts parameter symbol names (from bare or typed specs) to extend lexical scope during `--pure` checking.
xa_pure_param_names(Ps, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            Sym0 = case (is_list(P) andalso P =/= []) of
                true -> al_car(P);
                false -> P
            end,
            Nacc = case is_atom(Sym0) of
                true -> al_cons(Sym0, Acc);
                false -> Acc
            end,
            xa_pure_param_names(al_cdr(Ps), Nacc)
    end.

%% Queues parameter refinement predicates onto the `--pure` syntax check stack under the function's parameter scope.
xa_pure_push_param_preds(Ps, Bnd, Stk) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Stk;
        false ->
            P = al_car(Ps),
            Ns = case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P)) andalso al_pairp(al_cdr(al_cdr(P)))) of
                true -> al_cons([al_nth(2, P), Bnd, nil], Stk);
                false -> Stk
            end,
            xa_pure_push_param_preds(al_cdr(Ps), Bnd, Ns)
    end.

%% Queues `let`/`par-let` initializer RHSs under outer scope and body forms under the extended lexical scope.
xa_pure_push_let(Bnds, Bnd, Body, Stk, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> xa_pure_push_items(Body, xa_sym_set_add_list(Acc, Bnd), nil, Stk);
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true ->
                    Bv = xa_mac_bnd_var(B),
                    Nacc = case is_atom(Bv) of
                        true -> al_cons(Bv, Acc);
                        false -> Acc
                    end,
                    xa_pure_push_let(al_cdr(Bnds), Bnd, Body, al_cons([al_nth(1, B), Bnd, nil], Stk), Nacc);
                false -> xa_pure_push_let(al_cdr(Bnds), Bnd, Body, Stk, Acc)
            end
    end.

%% Queues `let*` initializer RHSs sequentially with incrementally extended lexical scope before checking the body.
xa_pure_push_letstar(Bnds, Bnd, Body, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> xa_pure_push_items(Body, Bnd, nil, Stk);
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true ->
                    Bv = xa_mac_bnd_var(B),
                    Nbnd = case is_atom(Bv) of
                        true -> xa_avl_put(al_str(Bv), true, Bnd);
                        false -> Bnd
                    end,
                    xa_pure_push_letstar(al_cdr(Bnds), Nbnd, Body, al_cons([al_nth(1, B), Bnd, nil], Stk));
                false -> xa_pure_push_letstar(al_cdr(Bnds), Bnd, Body, Stk)
            end
    end.

%% Queues all test and body subforms of `cond` clauses onto the `--pure` syntax check stack.
xa_pure_push_cond(Cls, Bnd, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            Ns = case (is_list(Cl) andalso Cl =/= []) of
                true -> xa_pure_push_items(Cl, Bnd, nil, Stk);
                false -> Stk
            end,
            xa_pure_push_cond(al_cdr(Cls), Bnd, Ns)
    end.

%% Queues `case` clause body expressions for `--pure` syntax checking while skipping datum keys.
xa_pure_push_case(Cls, Bnd, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            Ns = case (is_list(Cl) andalso Cl =/= []) of
                true -> xa_pure_push_items(al_cdr(Cl), Bnd, nil, Stk);
                false -> Stk
            end,
            xa_pure_push_case(al_cdr(Cls), Bnd, Ns)
    end.

%% Queues `match`/`recv-match` clause guards, bodies, and `:after` timeouts with pattern-bound variables in scope.
xa_pure_push_match(Cls, Bnd, Isrecv, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> xa_pure_push_match(al_cdr(Cls), Bnd, Isrecv, Stk);
                false ->
                    Pat = al_car(Cl),
                    Crest = al_cdr(Cl),
                    case (al_truthy(Isrecv) andalso
                        (is_list(Pat) andalso Pat =/= []) andalso
                        is_atom(al_car(Pat)) andalso
                        (string:lowercase(al_str(al_car(Pat))) =:= ":after")) of
                        true ->
                            S1 = case al_pairp(al_cdr(Pat)) of
                                true -> al_cons([al_nth(1, Pat), Bnd, nil], Stk);
                                false -> Stk
                            end,
                            xa_pure_push_match(al_cdr(Cls), Bnd, Isrecv, xa_pure_push_items(Crest, Bnd, nil, S1));
                        false ->
                            Pvs = xa_mac_avl_vals_stk([xa_mac_pat_flat_vars_loop([Pat], nil, nil, nil)], nil),
                            Pbnd = xa_sym_set_add_list(Pvs, Bnd),
                            Exprs = case ((is_list(Crest) andalso Crest =/= []) andalso
                                is_atom(al_car(Crest)) andalso
                                (string:lowercase(al_str(al_car(Crest))) =:= ":when")) of
                                true -> al_cdr(Crest);
                                false -> Crest
                            end,
                            xa_pure_push_match(al_cdr(Cls), Bnd, Isrecv, xa_pure_push_items(Exprs, Pbnd, nil, Stk))
                    end
            end
    end.

%% Recognizes declarative top-level forms (`import`, `export`, `struct`, `data`, internal metas) skipped by
%% `--pure` checking.
xa_pure_top_skip_p(Hn) ->
    ((Hn =:= "import") orelse
        (Hn =:= "export") orelse
        (Hn =:= "extern-c") orelse
        (Hn =:= "export-c") orelse
        (Hn =:= "defstruct") orelse
        (Hn =:= "struct") orelse
        (Hn =:= "data") orelse
        (Hn =:= "type") orelse
        (Hn =:= "__xa_struct_meta") orelse
        (Hn =:= "__xa_data_meta") orelse
        (Hn =:= "__xa_type_meta") orelse
        (Hn =:= "__xa_newtype_meta") orelse
        (Hn =:= "__xa_mod_priv_meta")).

%% Explicit-stack `--pure` syntax gate rejecting imperative forms (`defvar`, `setq`, `while`) and typed
%% `lambda`/`bind` params.
xa_pure_syntax_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_nth(0, It),
            Bnd = al_nth(1, It),
            Istop = al_nth(2, It),
            case al_null((is_list(Expr) andalso Expr =/= [])) of
                true -> xa_pure_syntax_loop(Rem);
                false ->
                    Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> xa_pure_syntax_loop(xa_pure_push_items(Expr, Bnd, nil, Rem));
                        false ->
                            Raw = al_str(Hd),
                            Hn = string:lowercase(Raw),
                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                true -> xa_pure_syntax_loop(Rem);
                                false -> case (Hn =:= "quasiquote") of
                                    true -> case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                                        true -> xa_pure_syntax_loop(al_cons([xa_qq_expand_args(Args), Bnd, nil], Rem));
                                        false -> xa_pure_syntax_loop(Rem)
                                    end;
                                    false -> case (al_truthy(Istop) andalso (Hn =:= "defmacro")) of
                                        true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                            al_null(al_pairp(al_cdr(Args))) orelse
                                            al_null(al_pairp(al_cdr(al_cdr(Args))))) of
                                            true -> xa_pure_syntax_loop(Rem);
                                            false -> xa_pure_syntax_loop(xa_pure_push_items(al_cdr(al_cdr(Args)), Bnd, nil, Rem))
                                        end;
                                        false -> case (al_truthy(Istop) andalso (Hn =:= "module")) of
                                            true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                true -> xa_pure_syntax_loop(xa_pure_push_items(al_cdr(Args), Bnd, true, Rem));
                                                false -> xa_pure_syntax_loop(Rem)
                                            end;
                                            false -> case (al_truthy(Istop) andalso (Hn =:= "__xa_mod_top")) of
                                                true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                    true -> xa_pure_syntax_loop(al_cons([al_nth(1, Args), Bnd, true], Rem));
                                                    false -> xa_pure_syntax_loop(Rem)
                                                end;
                                                false -> case (al_truthy(Istop) andalso al_truthy(xa_pure_top_skip_p(Hn))) of
                                                    true -> xa_pure_syntax_loop(Rem);
                                                    false -> case (Hn =:= "defvar") of
                                                        true -> error("Pure error: Alien is strictly pure; defvar is not supported");
                                                        false -> case (Hn =:= "setq") of
                                                            true -> error("Pure error: Alien is strictly pure; setq is not supported");
                                                            false -> case (Hn =:= "while") of
                                                                true -> error("Pure error: Alien is strictly pure; while is not supported");
                                                                false -> case ((Hn =:= "defun") orelse (Hn =:= "defun-local") orelse (Hn =:= "def") orelse (Hn =:= "def-")) of
                                                                    true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                                        al_null(al_pairp(al_cdr(Args))) orelse
                                                                        al_null(al_pairp(al_cdr(al_cdr(Args))))) of
                                                                        true -> xa_pure_syntax_loop(Rem);
                                                                        false ->
                                                                            Ps = al_nth(1, Args),
                                                                            Fntps = case al_pairp(al_car(Args)) of
                                                                                true -> xa_str_list_to_avl(al_nth(2, xa_parse_fn_hdr(al_car(Args), "Function error")), nil);
                                                                                false -> nil
                                                                            end,
                                                                            Nbnd = xa_sym_set_add_list(xa_pure_param_names(Ps, nil), Bnd),
                                                                            Sig = xa_split_defun_sig(al_cdr(al_cdr(Args))),
                                                                            S1 = xa_pure_push_items(al_nth(4, Sig), Nbnd, nil, xa_pure_push_param_preds(Ps, Nbnd, Rem)),
                                                                            Sp = case (al_truthy(al_car(Sig)) andalso al_pairp(al_nth(1, Sig))) of
                                                                                true -> xa_split_ret_refinement_tp(al_nth(1, Sig), nil, nil, Fntps);
                                                                                false -> [nil]
                                                                            end,
                                                                            S2 = case al_null(al_cdr(Sp)) of
                                                                                true -> S1;
                                                                                false -> al_cons([al_cdr(Sp), xa_avl_put("result", true, Nbnd), nil], S1)
                                                                            end,
                                                                            xa_pure_syntax_loop(S2)
                                                                    end;
                                                                    false -> case ((Hn =:= "let") orelse (Hn =:= "par-let")) of
                                                                        true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                                                            true -> xa_pure_syntax_loop(Rem);
                                                                            false -> case al_truthy(xa_proper_list_p(al_car(Args))) of
                                                                                true -> xa_pure_syntax_loop(xa_pure_push_let(al_car(Args), Bnd, al_cdr(Args), Rem, nil));
                                                                                false -> xa_pure_syntax_loop(xa_pure_push_items(Args, Bnd, nil, Rem))
                                                                            end
                                                                        end;
                                                                        false -> case (Hn =:= "let*") of
                                                                            true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                                                                true -> xa_pure_syntax_loop(Rem);
                                                                                false -> xa_pure_syntax_loop(xa_pure_push_letstar(al_car(Args), Bnd, al_cdr(Args), Rem))
                                                                            end;
                                                                            false -> case ((Hn =:= "mv-let") orelse (Hn =:= "bind")) of
                                                                                true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                                                    true -> xa_pure_syntax_loop(Rem);
                                                                                    false ->
                                                                                        Nbnd_1 = xa_sym_set_add_list(xa_pure_param_names(xa_pure_id_chk(al_car(Args)), nil), Bnd),
                                                                                        xa_pure_syntax_loop(al_cons([al_nth(1, Args), Bnd, nil], xa_pure_push_items(al_cdr(al_cdr(Args)), Nbnd_1, nil, Rem)))
                                                                                end;
                                                                                false -> case (Hn =:= "lambda") of
                                                                                    true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                                                                        true -> xa_pure_syntax_loop(Rem);
                                                                                        false ->
                                                                                            _Idok = xa_pure_id_chk(xa_ref_lam_strip_preds(al_car(Args))),
                                                                                            Lh = xa_parse_lambda_hdr(Args),
                                                                                            _Retok = case (al_truthy(al_nth(2, Lh)) andalso al_truthy(xa_lam_ret_has_uniq_p(al_nth(3, Lh)))) of
                                                                                                true -> error("Type error: uniqueness annotation ! is not supported in lambda return type");
                                                                                                false -> true
                                                                                            end,
                                                                                            Nbnd_2 = xa_sym_set_add_list(al_nth(1, Lh), Bnd),
                                                                                            xa_pure_syntax_loop(xa_pure_push_items(al_nth(4, Lh), Nbnd_2, nil, Rem))
                                                                                    end;
                                                                                    false -> case (Hn =:= "cond") of
                                                                                        true -> xa_pure_syntax_loop(xa_pure_push_cond(Args, Bnd, Rem));
                                                                                        false -> case (Hn =:= "case") of
                                                                                            true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                                                                                true -> xa_pure_syntax_loop(Rem);
                                                                                                false -> xa_pure_syntax_loop(al_cons([al_car(Args), Bnd, nil], xa_pure_push_case(al_cdr(Args), Bnd, Rem)))
                                                                                            end;
                                                                                            false -> case (Hn =:= "match") of
                                                                                                true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                                                                                    true -> xa_pure_syntax_loop(Rem);
                                                                                                    false -> xa_pure_syntax_loop(al_cons([al_car(Args), Bnd, nil], xa_pure_push_match(al_cdr(Args), Bnd, nil, Rem)))
                                                                                                end;
                                                                                                false -> case (Hn =:= "recv-match") of
                                                                                                    true -> xa_pure_syntax_loop(xa_pure_push_match(Args, Bnd, true, Rem));
                                                                                                    false -> xa_pure_syntax_loop(xa_pure_push_items(Args, Bnd, nil, Rem))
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

%% Reports whether any binder in a `lambda`/`bind`/`mv-let` binder list carries a `(var Type)` annotation.
xa_pure_typed_binder_p(Ps) ->
    case (is_list(Ps) andalso Ps =/= []) of
        true ->
            case al_pairp(al_car(Ps)) of
                true -> true;
                false -> xa_pure_typed_binder_p(al_cdr(Ps))
            end;
        false -> nil
    end.

%% Tail-recursive validator for `lambda`/`bind`/`mv-let` binder lists accepting bare non-nil symbols or 2-elem `(sym Type)` without `!` unique types.
xa_pure_id_chk_loop(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> error("Malformed lambda/bind parameter specification");
            false -> P = al_car(Ps),
            case (is_atom(P) andalso al_null((P =:= nil orelse P =:= []))) of
                true -> xa_pure_id_chk_loop(al_cdr(Ps));
                false -> case ((is_list(P) andalso P =/= []) andalso
                    al_truthy(xa_proper_list_p(P)) andalso
                    is_atom(al_car(P)) andalso
                    al_null(al_null(al_car(P))) andalso
                    al_pairp(al_cdr(P)) andalso
                    al_null(al_cdr(al_cdr(P)))) of
                    true -> case al_truthy(xa_type_is_unique_p(al_nth(1, P))) of
                        true -> error("Type error: uniqueness annotation ! is not supported in lambda/bind (unique typed parameters are not supported)");
                        false ->
                            _B = xa_bor_chk_lambda_param(al_nth(1, P)),
                            xa_pure_id_chk_loop(al_cdr(Ps))
                    end;
                    false -> error("Malformed lambda/bind parameter specification")
                end
            end
        end
    end.

%% Validates `lambda`/`bind`/`mv-let` binder lists, allowing optional 2-elem `(var Type)` annotations while rejecting `!` unique types and malformed binders.
xa_pure_id_chk(Ps) ->
    _Ok = xa_pure_id_chk_loop(Ps),
    Ps.

%% Post-alias-expansion twin of the `!` check in `xa-pure-id-chk-loop` for `lambda`/`bind`/`mv-let` binders, so a binder
%% typed through `(type UV (!vec i64))` is rejected at every optimization level (and on every target) with the same message.
xa_chk_binder_uniq_loop(Ps) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> true;
        false -> case (al_pairp(al_car(Ps)) andalso
            al_pairp(al_cdr(al_car(Ps))) andalso
            al_truthy(xa_type_is_unique_p(al_nth(1, al_car(Ps))))) of
            true -> error("Type error: uniqueness annotation ! is not supported in lambda/bind (unique typed parameters are not supported)");
            false -> case (al_pairp(al_car(Ps)) andalso al_pairp(al_cdr(al_car(Ps)))) of
                true -> _B = xa_bor_chk_lambda_param(al_nth(1, al_car(Ps))),
                xa_chk_binder_uniq_loop(al_cdr(Ps));
                false -> xa_chk_binder_uniq_loop(al_cdr(Ps))
            end
        end
    end.

%% Post-alias-expansion check rejecting `(values ...)` annotations on `lambda`/`bind`/`mv-let` binders even under
%% `--no-typecheck`.
xa_chk_binder_not_values_loop(Ps) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> true;
        false -> case (al_pairp(al_car(Ps)) andalso al_pairp(al_cdr(al_car(Ps)))) of
            true -> _Ok = xa_chk_not_values_type(al_nth(1, al_car(Ps))),
            xa_chk_binder_not_values_loop(al_cdr(Ps));
            false -> xa_chk_binder_not_values_loop(al_cdr(Ps))
        end
    end.

%% Post-alias-expansion validation for `lambda` headers: rejects `!` unique parameter or return annotations and
%% `(values ...)` parameter annotations uniformly across optimization levels and `--no-typecheck`.
xa_chk_lam_hdr_types(Lh) ->
    Ps = al_nth(0, Lh),
    _Uq = xa_chk_binder_uniq_loop(Ps),
    _Nv = xa_chk_binder_not_values_loop(Ps),
    case (al_truthy(al_nth(2, Lh)) andalso al_truthy(xa_lam_ret_has_uniq_p(al_nth(3, Lh)))) of
        true -> error("Type error: uniqueness annotation ! is not supported in lambda/bind");
        false -> case al_truthy(al_nth(2, Lh)) of
            true -> xa_bor_chk_not_here(al_nth(3, Lh));
            false -> true
        end
    end.

%% Entry point verifying that all user forms obey Alien's pure-functional syntax subset (`--pure`).
xa_check_pure_syntax(Forms) ->
    xa_pure_syntax_loop(xa_pure_push_items(Forms, nil, true, nil)).

%% True when raw AST worklist `stk` holds a vector object, `__xa_vec_lit`, `__xa_qs`, or the empty symbol `||` (failing
%% closed to sandbox: quoted vectors compile as vectors, only quasiquote `__xa_qs` binders are admitted, and the sandbox
%% types `'||` as the singleton `sym:` that never widens to `sym`).
% local
xa_fev_has_veclit_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                true -> true;
                false -> case is_atom(X) of
                    true -> S = string:lowercase(al_str(X)),
                    case ((S =:= "__xa_vec_lit") orelse (S =:= "__xa_qs") orelse (S =:= "")) of
                        true -> true;
                        false -> xa_fev_has_veclit_p(Rem)
                    end;
                    false -> case (is_list(X) andalso X =/= []) of
                        true -> xa_fev_has_veclit_p([al_car(X) | al_cons(al_cdr(X), Rem)]);
                        false -> xa_fev_has_veclit_p(Rem)
                    end
                end
            end
    end.

%% Verify a quasiquote template is structurally valid (and contains no vector literals) before calling `xa-qq-expand-args`.
% local
xa_fev_qq_ok_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            E = al_car(It),
            D = al_cdr(It),
            case (is_tuple(E) andalso element(1, E) =:= al_vec) of
                true -> nil;
                false -> case (not (is_list(E) andalso E =/= [])) of
                    true -> xa_fev_qq_ok_p(Rem);
                    false -> Hd = al_car(E),
                    Tl = al_cdr(E),
                    case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "__xa_vec_lit")) of
                        true -> nil;
                        false -> case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "unquote")) of
                            true -> case ((is_list(Tl) andalso Tl =/= []) andalso al_null(al_cdr(Tl))) of
                                true ->
                                    case (D =:= 0) of
                                        true -> xa_fev_qq_ok_p(Rem);
                                        false -> xa_fev_qq_ok_p(al_cons(al_cons(al_car(Tl), al_wrap((D - 1))), Rem))
                                    end;
                                false -> nil
                            end;
                            false -> case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "unquote-splicing")) of
                                true -> case ((is_list(Tl) andalso Tl =/= []) andalso al_null(al_cdr(Tl)) andalso (D > 0)) of
                                    true -> xa_fev_qq_ok_p(al_cons(al_cons(al_car(Tl), al_wrap((D - 1))), Rem));
                                    false -> nil
                                end;
                                false -> case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "quasiquote")) of
                                    true -> case ((is_list(Tl) andalso Tl =/= []) andalso al_null(al_cdr(Tl))) of
                                        true -> xa_fev_qq_ok_p(al_cons(al_cons(al_car(Tl), al_wrap((D + 1))), Rem));
                                        false -> nil
                                    end;
                                    false -> case ((D =:= 0) andalso
                                        (is_list(Hd) andalso Hd =/= []) andalso
                                        is_atom(al_car(Hd)) andalso
                                        (string:lowercase(al_str(al_car(Hd))) =:= "unquote-splicing")) of
                                        true -> case (al_pairp(al_cdr(Hd)) andalso al_null(al_cdr(al_cdr(Hd)))) of
                                            true -> xa_fev_qq_ok_p(al_cons(al_cons(Tl, 0), Rem));
                                            false -> nil
                                        end;
                                        false -> xa_fev_qq_ok_p([al_cons(Hd, D) | al_cons(al_cons(Tl, D), Rem)])
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Lower a `->>` pipeline `(x step1 ...)` into nested calls; returns `(t . lowered)` or `nil` on malformed step.
% local
xa_fev_thread_loop(Cur, Steps) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> al_cons(true, Cur);
        false ->
            St = al_car(Steps),
            case (is_atom(St) andalso (not (St =:= nil orelse St =:= [])) andalso (not (St =:= true))) of
                true -> xa_fev_thread_loop([St, Cur], al_cdr(Steps));
                false -> case ((is_list(St) andalso St =/= []) andalso (xa_fev_plen(St, 0) >= 1)) of
                    true -> xa_fev_thread_loop(xa_append_fast(St, [Cur]), al_cdr(Steps));
                    false -> nil
                end
            end
    end.

%% True when `hn` is a supported direct-host builtin and `argc` matches its exact arity.
% local
xa_fev_bi_arity_ok_p(Hn, Argc) ->
    case al_truthy(xa_str_in(Hn, "list", "append", "cat", "string-append")) of
        true -> true;
        false -> case al_truthy(xa_str_in(
            Hn,
            "car",
            "cdr",
            "caar",
            "cadr",
            "cdar",
            "cddr",
            "reverse",
            "null",
            "not",
            "pairp",
            "symbolp",
            "stringp",
            "numberp",
            "f64p",
            "vecp",
            "str",
            "symbol-to-string",
            "sym",
            "string-to-symbol",
            "string-downcase",
            "len",
            "length",
            "string-length",
            "bytes-concat",
            "bytes-byte",
            "bytes-u32",
            "format-sexp",
            "error",
            "__xam_spl",
            "xa-std-proper-list-p"
        )) of
            true -> (Argc =:= 1);
            false -> case al_truthy(xa_str_in(
                Hn,
                "cons",
                "nth",
                "eq",
                "equal",
                "member",
                "assoc",
                "char-code-at",
                "at",
                "byte",
                "fx+",
                "fx-",
                "fx*",
                "fx/",
                "fxmod",
                "fx=",
                "fx<",
                "fx>",
                "fx<=",
                "fx>=",
                "-",
                "/",
                "mod",
                "=",
                "<",
                ">",
                "<=",
                ">=",
                "__xam_mg",
                "__xam_len",
                "__xam_drop"
            )) of
                true -> (Argc =:= 2);
                false -> case ((Hn =:= "+") orelse (Hn =:= "*")) of
                    true -> (Argc >= 2);
                    false -> case al_truthy(xa_str_in(Hn, "sub", "substring", "string-find", "string-eq-at")) of
                        true -> (Argc =:= 3);
                        false -> nil
                    end
                end
            end
        end
    end.

%% True when every binding in a `let`/`let*` header is a plain `(sym init)` form (rejecting duplicate binders in `let`).
% local
xa_fev_let_bnds_ok_p(Bs, IsStar, Seen) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> true;
        false -> case ((is_list(Bs) andalso Bs =/= []) andalso
            al_pairp(al_car(Bs)) andalso
            (xa_fev_plen(al_car(Bs), 0) =:= 2) andalso
            is_atom(al_car(al_car(Bs))) andalso
            (not al_null(al_car(al_car(Bs)))) andalso
            (not (al_car(al_car(Bs)) =:= true))) of
            true -> Bn = string:lowercase(al_str(al_car(al_car(Bs)))),
            case ((al_truthy(xa_chk_bad_bind_p(Bn, nil)) andalso (not (Bn =:= "__xa_qs"))) orelse
                ((not al_truthy(IsStar)) andalso maps:is_key(Bn, Seen))) of
                true -> nil;
                false ->
                    xa_fev_let_bnds_ok_p(
                        al_cdr(Bs),
                        IsStar,
                        case al_truthy(IsStar) of
                            true -> Seen;
                            false -> al_put(Seen, Bn, true)
                        end
                    )
            end;
            false -> nil
        end
    end.

%% Validate plain unannotated `lambda` parameter list into `(t . lowercase-symbols)`, or `nil` on invalid/duplicate params.
% local
xa_fev_lam_params_ok(Ps, Seen, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case ((is_list(Ps) andalso Ps =/= []) andalso
            is_atom(al_car(Ps)) andalso
            (not al_null(al_car(Ps))) andalso
            (not (al_car(Ps) =:= true))) of
            true -> Bn = string:lowercase(al_str(al_car(Ps))),
            case ((Bn =:= "&rest") orelse al_truthy(xa_chk_bad_bind_p(Bn, nil)) orelse maps:is_key(Bn, Seen)) of
                true -> nil;
                false -> xa_fev_lam_params_ok(al_cdr(Ps), al_put(Seen, Bn, true), al_cons(al_sym(Bn), Acc))
            end;
            false -> nil
        end
    end.

%% Bind lowercase symbols `xs` into lowercase-string lexical scope map `lex` (allowing shadowing of outer names).
% local
xa_fev_shadow_names(Xs, Lex) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Lex;
        false -> xa_fev_shadow_names(al_cdr(Xs), al_put(Lex, al_str(al_car(Xs)), true))
    end.

%% Insert a list of lowercase variable names into lexical scope map `lex`, returning `nil` on duplicates.
% local
xa_fev_put_names(Xs, Lex) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Lex;
        false -> case maps:is_key(al_car(Xs), Lex) of
            true -> nil;
            false -> xa_fev_put_names(al_cdr(Xs), al_put(Lex, al_car(Xs), true))
        end
    end.

%% Record one atomic `case` datum key into `seen`, returning `nil` on duplicate or unsupported key so the sandbox handles it.
% local
xa_fev_case_add_atom(K, Seen) ->
    case ((K =:= nil orelse K =:= []) orelse
        (is_list(K) andalso K =/= []) orelse
        (is_tuple(K) andalso element(1, K) =:= al_vec)) of
        true -> nil;
        false -> case (is_atom(K) orelse is_number(K) orelse is_float(K) orelse is_list(K)) of
            true -> Nk = case is_atom(K) of
                true -> al_sym(string:lowercase(al_str(K)));
                false -> K
            end,
            case maps:is_key(Nk, Seen) of
                true -> nil;
                false -> al_put(Seen, Nk, true)
            end;
            false -> nil
        end
    end.

%% Record a list of `case` datum keys into `seen`, returning updated `seen` or `nil` on duplicate/malformed key.
% local
xa_fev_case_add_list(Ks, Seen) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Seen;
        false -> case (not (is_list(Ks) andalso Ks =/= [])) of
            true -> nil;
            false -> S1 = xa_fev_case_add_atom(al_car(Ks), Seen),
            case (S1 =:= nil orelse S1 =:= []) of
                true -> nil;
                false -> xa_fev_case_add_list(al_cdr(Ks), S1)
            end
        end
    end.

%% Validate one `case` clause key spec (atom, proper key list, or last-only `t`/`else`) and update duplicate-key set `seen`.
% local
xa_fev_case_key_add(K, IsLast, Seen) ->
    case (K =:= nil orelse K =:= []) of
        true -> Seen;
        false -> case (is_atom(K) andalso ((K =:= true) orelse (string:lowercase(al_str(K)) =:= "else"))) of
            true -> case al_truthy(IsLast) of
                true -> Seen;
                false -> nil
            end;
            false -> case (is_list(K) andalso K =/= []) of
                true -> xa_fev_case_add_list(K, Seen);
                false -> xa_fev_case_add_atom(K, Seen)
            end
        end
    end.

%% Pre-pass one expression for the direct host macro evaluator, lowering `quasiquote` and `->>`, normalizing variable and
%% call-head symbols to lowercase interned symbols, and checking bindings, shadowing, and exact arities; returns `(t . expr)` or `nil`.
% local
xa_fev_prep_ev(E, Lex, Harity, Kstk) ->
    case ((E =:= nil orelse E =:= []) orelse
        (E =:= true) orelse
        is_number(E) orelse
        is_float(E) orelse
        is_list(E)) of
        true -> xa_fev_prep_co(E, Harity, Kstk);
        false -> case is_atom(E) of
            true -> Nm = string:lowercase(al_str(E)),
            case maps:is_key(Nm, Lex) of
                true -> xa_fev_prep_co(al_sym(Nm), Harity, Kstk);
                false -> nil
            end;
            false -> case (not (is_list(E) andalso E =/= [])) of
                true -> nil;
                false -> case ((not is_atom(al_car(E))) orelse al_null(al_car(E)) orelse (xa_fev_plen(E, 0) < 1)) of
                    true -> nil;
                    false -> Args = al_cdr(E),
                    Hn = string:lowercase(al_str(al_car(E))),
                    Hd = al_sym(Hn),
                    case (Hn =:= "quote") of
                        true -> case ((is_list(Args) andalso Args =/= []) andalso
                            al_null(al_cdr(Args)) andalso
                            (not al_truthy(xa_fev_has_veclit_p([al_car(Args)])))) of
                            true -> xa_fev_prep_co(al_cons(quote, Args), Harity, Kstk);
                            false -> nil
                        end;
                        false -> case (Hn =:= "quasiquote") of
                            true -> case ((is_list(Args) andalso Args =/= []) andalso
                                al_null(al_cdr(Args)) andalso
                                al_truthy(xa_fev_qq_ok_p([al_cons(al_car(Args), 0)]))) of
                                true -> xa_fev_prep_ev(xa_qq_expand_args(Args), Lex, Harity, Kstk);
                                false -> nil
                            end;
                            false -> case (Hn =:= "->>") of
                                true -> case (is_list(Args) andalso Args =/= []) of
                                    true ->
                                        Th = xa_fev_thread_loop(al_car(Args), al_cdr(Args)),
                                        case (Th =:= nil orelse Th =:= []) of
                                            true -> nil;
                                            false -> xa_fev_prep_ev(al_cdr(Th), Lex, Harity, Kstk)
                                        end;
                                    false -> nil
                                end;
                                false -> case (Hn =:= "if") of
                                    true -> N = xa_fev_plen(Args, 0),
                                    case ((N =:= 2) orelse (N =:= 3)) of
                                        true -> xa_fev_prep_list(Args, Lex, Harity, al_cons([1, Hd], Kstk));
                                        false -> nil
                                    end;
                                    false -> case ((Hn =:= "and") orelse (Hn =:= "or") orelse (Hn =:= "progn")) of
                                        true -> xa_fev_prep_list(Args, Lex, Harity, al_cons([1, Hd], Kstk));
                                        false -> case ((Hn =:= "let") orelse (Hn =:= "let*")) of
                                            true -> IsSt = (Hn =:= "let*"),
                                            case ((is_list(Args) andalso Args =/= []) andalso
                                                al_pairp(al_cdr(Args)) andalso
                                                al_truthy(xa_fev_let_bnds_ok_p(al_car(Args), IsSt, #{}))) of
                                                true -> xa_fev_prep_bnds(al_car(Args), nil, al_cdr(Args), Hd, Lex, Lex, IsSt, Harity, Kstk);
                                                false -> nil
                                            end;
                                            false -> case (Hn =:= "cond") of
                                                true -> xa_fev_prep_cond(Args, nil, Hd, Lex, Harity, Kstk);
                                                false -> case (Hn =:= "case") of
                                                    true -> case (is_list(Args) andalso Args =/= []) of
                                                        true -> xa_fev_prep_ev(al_car(Args), Lex, Harity, al_cons([4, Hd, al_cdr(Args), Lex], Kstk));
                                                        false -> nil
                                                    end;
                                                    false -> case (Hn =:= "lambda") of
                                                        true -> case ((is_list(Args) andalso Args =/= []) andalso
                                                            al_pairp(al_cdr(Args)) andalso
                                                            (not (is_atom(al_nth(1, Args)) andalso (string:lowercase(al_str(al_nth(1, Args))) =:= "->")))) of
                                                            true ->
                                                                Pr = xa_fev_lam_params_ok(al_car(Args), #{}, nil),
                                                                case (Pr =:= nil orelse Pr =:= []) of
                                                                    true -> nil;
                                                                    false ->
                                                                        Pnames = al_cdr(Pr),
                                                                        Body = al_cdr(Args),
                                                                        B0 = case al_null(al_cdr(Body)) of
                                                                            true -> al_car(Body);
                                                                            false -> al_cons(progn, Body)
                                                                        end,
                                                                        xa_fev_prep_ev(B0, xa_fev_shadow_names(Pnames, Lex), Harity, al_cons([7, Hd, Pnames], Kstk))
                                                                end;
                                                            false -> nil
                                                        end;
                                                        false -> case maps:is_key(Hn, Lex) of
                                                            true -> xa_fev_prep_list(Args, Lex, Harity, al_cons([1, Hd], Kstk));
                                                            false -> case maps:is_key(Hn, Harity) of
                                                                true -> case (xa_fev_plen(Args, 0) =:= maps:get(Hn, Harity, nil)) of
                                                                    true -> xa_fev_prep_list(Args, Lex, Harity, al_cons([1, Hd], Kstk));
                                                                    false -> nil
                                                                end;
                                                                false -> case al_truthy(xa_fev_bi_arity_ok_p(Hn, xa_fev_plen(Args, 0))) of
                                                                    true -> xa_fev_prep_list(Args, Lex, Harity, al_cons([1, Hd], Kstk));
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
    end.

%% Pre-pass a list of argument/body expressions under `lex` onto continuation stack `kstk`.
% local
xa_fev_prep_list(Xs, Lex, Harity, Kstk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_fev_prep_co(nil, Harity, Kstk);
        false -> xa_fev_prep_ev(al_car(Xs), Lex, Harity, al_cons([0, nil, al_cdr(Xs), Lex], Kstk))
    end.

%% Pre-pass `let`/`let*` binding initializers then body expressions tracking static lexical bindings.
% local
xa_fev_prep_bnds(Bs, Done, Body, Hd, Olex, Blex, IsSt, Harity, Kstk) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> xa_fev_prep_list(Body, Blex, Harity, al_cons([2, Hd, lists:reverse(Done)], Kstk));
        false ->
            B = al_car(Bs),
            Bn = string:lowercase(al_str(al_car(B))),
            Ilev = case al_truthy(IsSt) of
                true -> Blex;
                false -> Olex
            end,
            xa_fev_prep_ev(
                al_nth(1, B),
                Ilev,
                Harity,
                al_cons([3, Hd, al_sym(Bn), Done, al_cdr(Bs), Body, Olex, al_put(Blex, Bn, true), IsSt], Kstk)
            )
    end.

%% Pre-pass `cond` clauses validating non-empty clauses and honoring lexical shadowing of `else`.
% local
xa_fev_prep_cond(Cls, Done, Hd, Lex, Harity, Kstk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xa_fev_prep_co(al_cons(Hd, lists:reverse(Done)), Harity, Kstk);
        false ->
            Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso (xa_fev_plen(Cl, 0) >= 1)) of
                true ->
                    Ct = al_car(Cl),
                    case (is_atom(Ct) andalso
                        (string:lowercase(al_str(Ct)) =:= "else") andalso
                        (not maps:is_key("else", Lex))) of
                        true ->
                            case al_null(al_cdr(Cl)) of
                                true -> nil;
                                false ->
                                    xa_fev_prep_list(
                                        al_cdr(Cl),
                                        Lex,
                                        Harity,
                                        [[1, 'else'] | al_cons([5, Hd, Done, al_cdr(Cls), Lex], Kstk)]
                                    )
                            end;
                        false -> xa_fev_prep_list(Cl, Lex, Harity, al_cons([5, Hd, Done, al_cdr(Cls), Lex], Kstk))
                    end;
                false -> nil
            end
    end.

%% Pre-pass `case` clauses validating key specs (rejecting duplicates) and pre-passing clause body forms under `lex`.
% local
xa_fev_prep_case(Cls, Done, Hd, Scrut, Lex, Harity, Seen, Kstk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xa_fev_prep_co([Hd | al_cons(Scrut, lists:reverse(Done))], Harity, Kstk);
        false ->
            Cl = al_car(Cls),
            Rest = al_cdr(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso (xa_fev_plen(Cl, 0) >= 2)) of
                true ->
                    S1 = xa_fev_case_key_add(al_car(Cl), (Rest =:= nil orelse Rest =:= []), Seen),
                    case (S1 =:= nil orelse S1 =:= []) of
                        true -> nil;
                        false ->
                            xa_fev_prep_list(
                                al_cdr(Cl),
                                Lex,
                                Harity,
                                al_cons([6, Hd, Scrut, al_car(Cl), Done, Rest, Lex, S1], Kstk)
                            )
                    end;
                false -> nil
            end
    end.

%% Continuation dispatcher for `xa-fev-prep-ev`.
% local
xa_fev_prep_co(Val, Harity, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> al_cons(true, Val);
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            K = al_car(Fr),
            case (K =:= 0) of
                true -> Nd = al_cons(Val, al_nth(1, Fr)),
                Td = al_nth(2, Fr),
                case (Td =:= nil orelse Td =:= []) of
                    true -> xa_fev_prep_co(lists:reverse(Nd), Harity, Rem);
                    false -> xa_fev_prep_ev(al_car(Td), al_nth(3, Fr), Harity, al_cons([0, Nd, al_cdr(Td), al_nth(3, Fr)], Rem))
                end;
                false -> case (K =:= 1) of
                    true -> xa_fev_prep_co(al_cons(al_nth(1, Fr), Val), Harity, Rem);
                    false -> case (K =:= 2) of
                        true -> xa_fev_prep_co([al_nth(1, Fr) | al_cons(al_nth(2, Fr), Val)], Harity, Rem);
                        false -> case (K =:= 3) of
                            true -> xa_fev_prep_bnds(
                                al_nth(4, Fr),
                                al_cons([al_nth(2, Fr), Val], al_nth(3, Fr)),
                                al_nth(5, Fr),
                                al_nth(1, Fr),
                                al_nth(6, Fr),
                                al_nth(7, Fr),
                                al_nth(8, Fr),
                                Harity,
                                Rem
                            );
                            false -> case (K =:= 4) of
                                true -> xa_fev_prep_case(al_nth(2, Fr), nil, al_nth(1, Fr), Val, al_nth(3, Fr), Harity, #{}, Rem);
                                false -> case (K =:= 5) of
                                    true -> xa_fev_prep_cond(
                                        al_nth(3, Fr),
                                        al_cons(Val, al_nth(2, Fr)),
                                        al_nth(1, Fr),
                                        al_nth(4, Fr),
                                        Harity,
                                        Rem
                                    );
                                    false -> case (K =:= 6) of
                                        true -> xa_fev_prep_case(
                                            al_nth(5, Fr),
                                            al_cons(al_cons(al_nth(3, Fr), Val), al_nth(4, Fr)),
                                            al_nth(1, Fr),
                                            al_nth(2, Fr),
                                            al_nth(6, Fr),
                                            Harity,
                                            al_nth(7, Fr),
                                            Rem
                                        );
                                        false -> xa_fev_prep_co([al_nth(1, Fr), al_nth(2, Fr), Val], Harity, Rem)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Wrap base type tag `ty` in `d` nested `(list-of ...)` constructors.
% local
% -spec xa_fev_wrap_list_ty(any(), integer()) -> any().
xa_fev_wrap_list_ty(Ty, D) ->
    case (D =< 0) of
        true -> Ty;
        false -> xa_fev_wrap_list_ty(al_cons('list-of', Ty), al_wrap((D - 1)))
    end.

%% Tail-recursive parser for scalar/list or nested `(list T)` type annotations (up to depth 4), else `nil`.
% local
% -spec xa_fev_scalar_ty_loop(any(), integer()) -> any().
xa_fev_scalar_ty_loop(Rawt, D) ->
    case (is_atom(Rawt) andalso (not (Rawt =:= nil orelse Rawt =:= []))) of
        true -> S = string:lowercase(al_str(Rawt)),
        case ((S =:= "i64") orelse
            (S =:= "str") orelse
            (S =:= "bool") orelse
            (S =:= "sym") orelse
            (S =:= "any") orelse
            (S =:= "list")) of
            true -> xa_fev_wrap_list_ty(S, D);
            false -> nil
        end;
        false -> case ((D < 4) andalso
            (is_list(Rawt) andalso Rawt =/= []) andalso
            (xa_fev_plen(Rawt, 0) =:= 2) andalso
            is_atom(al_car(Rawt)) andalso
            (string:lowercase(al_str(al_car(Rawt))) =:= "list")) of
            true -> xa_fev_scalar_ty_loop(al_nth(1, Rawt), al_wrap((D + 1)));
            false -> nil
        end
    end.

%% Normalize a simple scalar/list or nested `(list T)` type annotation to a tag, else `nil`.
% local
xa_fev_scalar_ty(Rawt) ->
    xa_fev_scalar_ty_loop(Rawt, 0).

%% Parse helper parameter specs (bare symbols or 2-elem `(sym ScalarType)`) into `(names . tys)`, else `nil`.
% local
xa_fev_parse_hparams(Ps, Nacc, Tacc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(lists:reverse(Nacc), lists:reverse(Tacc));
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> nil;
            false -> P = al_car(Ps),
            case (is_atom(P) andalso
                (not (P =:= nil orelse P =:= [])) andalso
                (not (P =:= true)) andalso
                (not (string:lowercase(al_str(P)) =:= "&rest"))) of
                true -> Bn = string:lowercase(al_str(P)),
                case al_truthy(xa_chk_bad_bind_p(Bn, nil)) of
                    true -> nil;
                    false -> xa_fev_parse_hparams(al_cdr(Ps), al_cons(Bn, Nacc), al_cons(nil, Tacc))
                end;
                false -> case ((is_list(P) andalso P =/= []) andalso
                    (xa_fev_plen(P, 0) =:= 2) andalso
                    is_atom(al_car(P)) andalso
                    (not al_null(al_car(P))) andalso
                    (not (al_car(P) =:= true))) of
                    true -> Bn_1 = string:lowercase(al_str(al_car(P))),
                    Ty = xa_fev_scalar_ty(al_nth(1, P)),
                    case ((Ty =:= nil orelse Ty =:= []) orelse al_truthy(xa_chk_bad_bind_p(Bn_1, nil))) of
                        true -> nil;
                        false -> xa_fev_parse_hparams(al_cdr(Ps), al_cons(Bn_1, Nacc), al_cons(Ty, Tacc))
                    end;
                    false -> nil
                end
            end
        end
    end.

%% True when helper form head `hhd` is a type/data/struct declaration ignored unless its ops are actually called.
% local
xa_fev_type_decl_p(Hhd) ->
    ((Hhd =:= "struct") orelse
        (Hhd =:= "defstruct") orelse
        (Hhd =:= "data") orelse
        (Hhd =:= "type")).

%% Collect eligible helper names and exact arities into `harity`, recording struct/data generated ops as `-1`
%% (so any call fails closed to sandbox) and returning `nil` on duplicate or malformed helpers.
% local
xa_fev_collect_hnames(Helpers, Harity) ->
    case ((Helpers =:= nil orelse Helpers =:= []) orelse (Harity =:= nil orelse Harity =:= [])) of
        true -> Harity;
        false ->
            Hf = al_car(Helpers),
            case ((is_list(Hf) andalso Hf =/= []) andalso is_atom(al_car(Hf))) of
                true ->
                    Hhd = string:lowercase(al_str(al_car(Hf))),
                    case al_truthy(xa_fev_type_decl_p(Hhd)) of
                        true -> xa_fev_collect_hnames(al_cdr(Helpers), xa_umac_fev_add_tdecl(Hhd, Hf, Harity));
                        false -> case ((xa_fev_plen(Hf, 0) >= 4) andalso
                            is_atom(al_nth(1, Hf)) andalso
                            (not al_null(al_nth(1, Hf))) andalso
                            ((Hhd =:= "def") orelse
                                (Hhd =:= "defun") orelse
                                (Hhd =:= "def-") orelse
                                (Hhd =:= "defun-local"))) of
                            true -> Hnm = string:lowercase(al_str(al_nth(1, Hf))),
                            Np = xa_fev_plen(al_nth(2, Hf), 0),
                            case ((Np < 0) orelse maps:is_key(Hnm, Harity)) of
                                true -> nil;
                                false -> xa_fev_collect_hnames(al_cdr(Helpers), al_put(Harity, Hnm, Np))
                            end;
                            false -> nil
                        end
                    end;
                false -> nil
            end
    end.

%% True when any helper parameter type list contains an explicit non-nil type annotation.
% local
xa_fev_any_ty_p(Tys) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> nil;
        false -> case (not al_null(al_car(Tys))) of
            true -> true;
            false -> xa_fev_any_ty_p(al_cdr(Tys))
        end
    end.

%% Convert a list of lowercase string names to interned symbols for zero-alloc symbol-keyed `xa-fev-eval` envs.
% local
xa_fev_strs_to_syms(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_fev_strs_to_syms(al_cdr(Xs), al_cons(al_sym(al_car(Xs)), Acc))
    end.

%% Index eligible pure helpers into `(fn-map . has-typed-p)`, checking lexical scope, arity, and rejecting vector literals.
% local
xa_fev_index_helpers(Helpers, Harity, FnMap, TypedP) ->
    case (Helpers =:= nil orelse Helpers =:= []) of
        true -> al_cons(FnMap, TypedP);
        false ->
            Hf = al_car(Helpers),
            Hhd = string:lowercase(al_str(al_car(Hf))),
            case al_truthy(xa_fev_type_decl_p(Hhd)) of
                true -> xa_fev_index_helpers(al_cdr(Helpers), Harity, FnMap, TypedP);
                false ->
                    Hnm = string:lowercase(al_str(al_nth(1, Hf))),
                    Pinfo = xa_fev_parse_hparams(al_nth(2, Hf), nil, nil),
                    Lex0 = case (Pinfo =:= nil orelse Pinfo =:= []) of
                        true -> nil;
                        false -> xa_fev_put_names(al_car(Pinfo), #{})
                    end,
                    Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(Hf)))),
                    Cs = xa_split_defun_contracts(al_nth(4, Sig), nil, nil, nil),
                    Rty = case al_truthy(al_car(Sig)) of
                        true -> xa_fev_scalar_ty(al_nth(1, Sig));
                        false -> none
                    end,
                    Body = al_nth(4, Sig),
                    case ((Lex0 =:= nil orelse Lex0 =:= []) orelse
                        (Rty =:= nil orelse Rty =:= []) orelse
                        al_truthy(al_nth(2, Sig)) orelse
                        al_truthy(xa_fev_has_veclit_p(Body)) orelse
                        (not al_null(al_nth(0, Cs))) orelse
                        (not al_null(al_nth(1, Cs))) orelse
                        (not al_null(al_nth(2, Cs))) orelse
                        (Body =:= nil orelse Body =:= [])) of
                        true -> nil;
                        false ->
                            B0 = case al_null(al_cdr(Body)) of
                                true -> al_car(Body);
                                false -> al_cons(progn, Body)
                            end,
                            Bp = xa_fev_prep_ev(B0, Lex0, Harity, nil),
                            case (Bp =:= nil orelse Bp =:= []) of
                                true -> nil;
                                false ->
                                    Rty1 = case (Rty =:= none) of
                                        true -> nil;
                                        false -> Rty
                                    end,
                                    xa_fev_index_helpers(
                                        al_cdr(Helpers),
                                        Harity,
                                        al_put(FnMap, al_sym(Hnm), [xa_fev_strs_to_syms(al_car(Pinfo), nil), al_cdr(Pinfo), Rty1, al_cdr(Bp)]),
                                        case TypedP of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                case (not (Rty1 =:= nil orelse Rty1 =:= [])) of
                                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                    _ ->
                                                        xa_fev_any_ty_p(al_cdr(Pinfo))
                                                end
                                        end
                                    )
                            end
                    end
            end
    end.

%% Lower symbolic names in a `defmacro` fixed parameter list to lowercase strings.
% local
xa_fev_sym_names(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_fev_sym_names(al_cdr(Xs), al_cons(string:lowercase(al_str(al_car(Xs))), Acc))
    end.

%% Index eligible ready `defmacro` definitions into `mac-map`, rejecting empty macro names and vector literals.
% local
xa_fev_index_macros(Ready, Harity, MacMap) ->
    case (Ready =:= nil orelse Ready =:= []) of
        true -> MacMap;
        false ->
            Mf = al_car(Ready),
            Mname = string:lowercase(al_str(al_nth(1, Mf))),
            Ps = xa_umac_parse_params_loop(al_nth(2, Mf), nil, nil, Mname),
            Fixed = xa_fev_sym_names(al_car(Ps), nil),
            Rname = case al_null(al_cdr(Ps)) of
                true -> nil;
                false -> string:lowercase(al_str(al_cdr(Ps)))
            end,
            Lex0 = xa_fev_put_names(
                Fixed,
                case (Rname =:= nil orelse Rname =:= []) of
                    true -> al_put(#{}, "__xam_mid", true);
                    false -> al_put(al_put(#{}, "__xam_mid", true), Rname, true)
                end
            ),
            RawBody = al_cdr(al_cdr(al_cdr(Mf))),
            B0 = case al_null(al_cdr(RawBody)) of
                true -> al_car(RawBody);
                false -> al_cons(progn, RawBody)
            end,
            B1 = xa_umac_rw_gs_eval(B0, nil, 0, nil),
            Bp = case ((al_len(Mname) =:= 0) orelse
                (Lex0 =:= nil orelse Lex0 =:= []) orelse
                al_truthy(xa_fev_has_veclit_p(RawBody))) of
                true -> nil;
                false -> xa_fev_prep_ev(B1, Lex0, Harity, nil)
            end,
            case (Bp =:= nil orelse Bp =:= []) of
                true -> nil;
                false ->
                    xa_fev_index_macros(
                        al_cdr(Ready),
                        Harity,
                        al_put(MacMap, Mname, [
                            xa_fev_strs_to_syms(Fixed, nil),
                            case (Rname =:= nil orelse Rname =:= []) of
                                true -> nil;
                                false -> al_sym(Rname)
                            end,
                            xa_fev_plen(Fixed, 0),
                            al_cdr(Bp)
                        ])
                    )
            end
    end.

%% True when static type `act` is compatible with declared target type `exp` under Alien gradual typing.
%% True when static type `ty` is a `lambda` function descriptor `('fn arity . ret)`.
% local
xa_fev_fn_ty_p(Ty) ->
    ((is_list(Ty) andalso Ty =/= []) andalso (al_car(Ty) =:= fn)).

%% Check whether actual static type `act` is compatible with expected `exp` (treating `"lam-p"` like `"any"` for builtins).
% local
xa_fev_ty_compat_p(Act, Exp) ->
    case ((Exp =:= nil orelse Exp =:= []) orelse
        (Exp =:= "any") orelse
        (Act =:= "any") orelse
        (Act =:= "lam-p") orelse
        (Act =:= "bot") orelse
        (Act =:= Exp)) of
        true -> true;
        false -> case ((Act =:= "nil") andalso
            ((Exp =:= "bool") orelse
                (Exp =:= "list") orelse
                ((is_list(Exp) andalso Exp =/= []) andalso (al_car(Exp) =:= 'list-of')))) of
            true -> true;
            false -> case ((Act =:= "pair") andalso (Exp =:= "list")) of
                true -> true;
                false -> case ((is_list(Act) andalso Act =/= []) andalso (al_car(Act) =:= 'list-of') andalso (Exp =:= "list")) of
                    true -> true;
                    false -> nil
                end
            end
        end
    end.

%% Check helper-call argument types `atys` against `ptys`, rejecting unannotated lambda parameters (`"lam-p"`) into
%% concrete typed helper parameters so dead-branch call mismatches fall back to the sandbox compiler.
% local
xa_fev_tchk_uargs_p(Atys, Ptys) ->
    case ((Atys =:= nil orelse Atys =:= []) andalso (Ptys =:= nil orelse Ptys =:= [])) of
        true -> true;
        false -> case ((Atys =:= nil orelse Atys =:= []) orelse (Ptys =:= nil orelse Ptys =:= [])) of
            true -> nil;
            false -> case ((al_car(Atys) =:= "lam-p") andalso
                (not al_null(al_car(Ptys))) andalso
                (not (al_car(Ptys) =:= "any"))) of
                true -> nil;
                false -> case al_truthy(xa_fev_ty_compat_p(al_car(Atys), al_car(Ptys))) of
                    true -> xa_fev_tchk_uargs_p(al_cdr(Atys), al_cdr(Ptys));
                    false -> nil
                end
            end
        end
    end.

%% Join two branch static types conservatively, preserving `"lam-p"` polymorphism taint as `"unk"` when mixed.
% local
xa_fev_ty_join(T1, T2) ->
    case (T1 =:= "bot") of
        true -> T2;
        false -> case (T2 =:= "bot") of
            true -> T1;
            false -> case (T1 =:= T2) of
                true -> T1;
                false -> case ((T1 =:= "unk") orelse (T2 =:= "unk") orelse (T1 =:= "lam-p") orelse (T2 =:= "lam-p")) of
                    true -> "unk";
                    false -> case (((T1 =:= "pair") orelse
                            (T1 =:= "list") orelse
                            ((is_list(T1) andalso T1 =/= []) andalso (al_car(T1) =:= 'list-of'))) andalso
                        ((T2 =:= "pair") orelse
                            (T2 =:= "list") orelse
                            ((is_list(T2) andalso T2 =/= []) andalso (al_car(T2) =:= 'list-of')))) of
                        true -> "list";
                        false -> case ((T1 =:= "nil") andalso
                            ((T2 =:= "bool") orelse
                                (T2 =:= "list") orelse
                                ((is_list(T2) andalso T2 =/= []) andalso (al_car(T2) =:= 'list-of')))) of
                            true -> T2;
                            false -> case ((T2 =:= "nil") andalso
                                ((T1 =:= "bool") orelse
                                    (T1 =:= "list") orelse
                                    ((is_list(T1) andalso T1 =/= []) andalso (al_car(T1) =:= 'list-of')))) of
                                true -> T1;
                                false -> "any"
                            end
                        end
                    end
                end
            end
        end
    end.

%% Join a list of branch static types conservatively into `acc`.
% local
xa_fev_ty_join_all(Ts, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Acc;
        false -> xa_fev_ty_join_all(al_cdr(Ts), xa_fev_ty_join(Acc, al_car(Ts)))
    end.

%% Check every argument type in `atys` against helper parameter types `ptys`.
% local
xa_fev_tchk_args_p(Atys, Ptys) ->
    case ((Atys =:= nil orelse Atys =:= []) andalso (Ptys =:= nil orelse Ptys =:= [])) of
        true -> true;
        false -> case ((Atys =:= nil orelse Atys =:= []) orelse (Ptys =:= nil orelse Ptys =:= [])) of
            true -> nil;
            false -> case al_truthy(xa_fev_ty_compat_p(al_car(Atys), al_car(Ptys))) of
                true -> xa_fev_tchk_args_p(al_cdr(Atys), al_cdr(Ptys));
                false -> nil
            end
        end
    end.

%% Check every argument type in `atys` against a uniform expected type `exp`.
% local
xa_fev_tchk_all_p(Atys, Exp) ->
    case (Atys =:= nil orelse Atys =:= []) of
        true -> true;
        false -> case al_truthy(xa_fev_ty_compat_p(al_car(Atys), Exp)) of
            true -> xa_fev_tchk_all_p(al_cdr(Atys), Exp);
            false -> nil
        end
    end.

%% Static result type for list/pair accessors (`car`/`cdr`/`caar`/`cadr`/`cdar`/`cddr`) preserving `(list T)` element types
%% and tainting unannotated lambda parameters (`"lam-p"`) as `"unk"` so polymorphic dead-branch mismatches fall back.
% local
xa_fev_bi_list_acc(Hn, Ty) ->
    case (Ty =:= "lam-p") of
        true -> "unk";
        false -> case (Ty =:= "unk") of
            true -> "unk";
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso (al_car(Ty) =:= 'list-of')) of
                true -> El = al_cdr(Ty),
                case ((Hn =:= "car") orelse (Hn =:= "cadr")) of
                    true -> El;
                    false -> case ((Hn =:= "cdr") orelse (Hn =:= "cddr")) of
                        true -> Ty;
                        false -> case (Hn =:= "caar") of
                            true -> case ((is_list(El) andalso El =/= []) andalso (al_car(El) =:= 'list-of')) of
                                true -> al_cdr(El);
                                false -> case ((El =:= "any") orelse (El =:= "list") orelse (El =:= "pair") orelse (El =:= "bot")) of
                                    true -> "any";
                                    false -> nil
                                end
                            end;
                            false -> case ((is_list(El) andalso El =/= []) andalso (al_car(El) =:= 'list-of')) of
                                true -> El;
                                false -> case ((El =:= "any") orelse (El =:= "list") orelse (El =:= "pair") orelse (El =:= "bot")) of
                                    true -> "any";
                                    false -> nil
                                end
                            end
                        end
                    end
                end;
                false -> case ((Ty =:= "any") orelse
                    (Ty =:= "list") orelse
                    (Ty =:= "pair") orelse
                    (Ty =:= "nil") orelse
                    (Ty =:= "bot")) of
                    true -> "any";
                    false -> nil
                end
            end
        end
    end.

%% Static type check + result type for builtin `hn` applied to `atys`; returns type string or `nil` on mismatch.
% local
xa_fev_bi_tchk(Hn, Atys) ->
    case (Hn =:= "error") of
        true -> "bot";
        false -> case al_truthy(xa_str_in(Hn, "cat", "string-append", "string-downcase")) of
            true -> case al_truthy(xa_fev_tchk_all_p(Atys, "str")) of
                true -> "str";
                false -> nil
            end;
            false -> case al_truthy(xa_str_in(Hn, "sub", "substring")) of
                true -> case al_truthy(xa_fev_tchk_args_p(Atys, ["str", "i64", "i64"])) of
                    true -> "str";
                    false -> nil
                end;
                false -> case (Hn =:= "string-find") of
                    true -> case al_truthy(xa_fev_tchk_args_p(Atys, ["str", "str", "i64"])) of
                        true -> "i64";
                        false -> nil
                    end;
                    false -> case (Hn =:= "string-eq-at") of
                        true -> case al_truthy(xa_fev_tchk_args_p(Atys, ["str", "i64", "str"])) of
                            true -> "bool";
                            false -> nil
                        end;
                        false -> case al_truthy(xa_str_in(Hn, "char-code-at", "byte")) of
                            true -> case al_truthy(xa_fev_tchk_args_p(Atys, ["str", "i64"])) of
                                true -> "i64";
                                false -> nil
                            end;
                            false -> case (Hn =:= "string-length") of
                                true -> case al_truthy(xa_fev_tchk_args_p(Atys, ["str"])) of
                                    true -> "i64";
                                    false -> nil
                                end;
                                false -> case al_truthy(xa_str_in(Hn, "len", "length")) of
                                    true -> case al_truthy(xa_fev_fn_ty_p(al_car(Atys))) of
                                        true -> nil;
                                        false -> "i64"
                                    end;
                                    false -> case (Hn =:= "at") of
                                        true -> case ((not al_truthy(xa_fev_fn_ty_p(al_car(Atys)))) andalso
                                            al_truthy(xa_fev_ty_compat_p(al_nth(1, Atys), "i64"))) of
                                            true ->
                                                A0 = al_car(Atys),
                                                case (A0 =:= "str") of
                                                    true -> "i64";
                                                    false -> case ((is_list(A0) andalso A0 =/= []) andalso (al_car(A0) =:= 'list-of')) of
                                                        true -> al_cdr(A0);
                                                        false -> case ((A0 =:= "unk") orelse (A0 =:= "lam-p")) of
                                                            true -> "unk";
                                                            false -> "any"
                                                        end
                                                    end
                                                end;
                                            false -> nil
                                        end;
                                        false -> case al_truthy(xa_str_in(Hn, "str", "format-sexp")) of
                                            true -> "str";
                                            false -> case (Hn =:= "symbol-to-string") of
                                                true -> case al_truthy(xa_fev_tchk_args_p(Atys, ["sym"])) of
                                                    true -> "str";
                                                    false -> nil
                                                end;
                                                false -> case al_truthy(xa_str_in(Hn, "bytes-byte", "bytes-u32")) of
                                                    true -> case al_truthy(xa_fev_tchk_args_p(Atys, ["i64"])) of
                                                        true -> "str";
                                                        false -> nil
                                                    end;
                                                    false -> case (Hn =:= "bytes-concat") of
                                                        true -> case al_truthy(xa_fev_tchk_args_p(Atys, ["list"])) of
                                                            true -> "str";
                                                            false -> nil
                                                        end;
                                                        false -> case al_truthy(xa_str_in(Hn, "sym", "string-to-symbol")) of
                                                            true -> "sym";
                                                            false -> case al_truthy(xa_str_in(Hn, "fx+", "fx-", "fx*", "fx/", "fxmod", "-", "/", "mod")) of
                                                                true -> case al_truthy(xa_fev_tchk_args_p(Atys, ["i64", "i64"])) of
                                                                    true -> "i64";
                                                                    false -> nil
                                                                end;
                                                                false -> case ((Hn =:= "+") orelse (Hn =:= "*")) of
                                                                    true -> case al_truthy(xa_fev_tchk_all_p(Atys, "i64")) of
                                                                        true -> "i64";
                                                                        false -> nil
                                                                    end;
                                                                    false -> case al_truthy(xa_str_in(Hn, "fx=", "fx<", "fx>", "fx<=", "fx>=", "=", "<", ">", "<=", ">=")) of
                                                                        true -> case al_truthy(xa_fev_tchk_args_p(Atys, ["i64", "i64"])) of
                                                                            true -> "bool";
                                                                            false -> nil
                                                                        end;
                                                                        false -> case al_truthy(xa_str_in(
                                                                            Hn,
                                                                            "null",
                                                                            "not",
                                                                            "pairp",
                                                                            "symbolp",
                                                                            "stringp",
                                                                            "numberp",
                                                                            "f64p",
                                                                            "vecp",
                                                                            "eq",
                                                                            "equal",
                                                                            "xa-std-proper-list-p"
                                                                        )) of
                                                                            true -> "bool";
                                                                            false -> case (Hn =:= "nth") of
                                                                                true -> case al_truthy(xa_fev_ty_compat_p(al_car(Atys), "i64")) of
                                                                                    true ->
                                                                                        A1 = al_nth(1, Atys),
                                                                                        case ((is_list(A1) andalso A1 =/= []) andalso (al_car(A1) =:= 'list-of')) of
                                                                                            true -> al_cdr(A1);
                                                                                            false -> case ((A1 =:= "unk") orelse (A1 =:= "lam-p")) of
                                                                                                true -> "unk";
                                                                                                false -> "any"
                                                                                            end
                                                                                        end;
                                                                                    false -> nil
                                                                                end;
                                                                                false -> case al_truthy(xa_str_in(Hn, "car", "cdr", "caar", "cadr", "cdar", "cddr")) of
                                                                                    true -> xa_fev_bi_list_acc(Hn, al_car(Atys));
                                                                                    false -> case (Hn =:= "__xam_mg") of
                                                                                        true -> case al_truthy(xa_fev_tchk_args_p(Atys, ["i64", "str"])) of
                                                                                            true -> "sym";
                                                                                            false -> nil
                                                                                        end;
                                                                                        false -> case (Hn =:= "__xam_len") of
                                                                                            true -> case al_truthy(xa_fev_ty_compat_p(al_nth(1, Atys), "i64")) of
                                                                                                true -> "i64";
                                                                                                false -> nil
                                                                                            end;
                                                                                            false -> case (Hn =:= "__xam_drop") of
                                                                                                true -> case al_truthy(xa_fev_ty_compat_p(al_car(Atys), "i64")) of
                                                                                                    true -> "any";
                                                                                                    false -> nil
                                                                                                end;
                                                                                                false -> case (Hn =:= "reverse") of
                                                                                                    true -> A0_1 = al_car(Atys),
                                                                                                    case ((is_list(A0_1) andalso A0_1 =/= []) andalso (al_car(A0_1) =:= 'list-of')) of
                                                                                                        true -> A0_1;
                                                                                                        false -> "list"
                                                                                                    end;
                                                                                                    false -> case (Hn =:= "list") of
                                                                                                        true -> "list";
                                                                                                        false -> case (Hn =:= "cons") of
                                                                                                            true -> "pair";
                                                                                                            false -> "any"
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

%% Tail-recursive conservative static type checker over pre-passed expressions (invoked only when typed helpers exist
%% so dead-branch call/return mismatches fall back cleanly to the sandbox compiler).
% local
xa_fev_tchk_ev(E, Tenv, FnMap, Req, Kstk) ->
    case (E =:= nil orelse E =:= []) of
        true -> xa_fev_tchk_co("nil", FnMap, Req, Kstk);
        false -> case (E =:= true) of
            true -> xa_fev_tchk_co("bool", FnMap, Req, Kstk);
            false -> case is_float(E) of
                true -> xa_fev_tchk_co("f64", FnMap, Req, Kstk);
                false -> case is_number(E) of
                    true -> xa_fev_tchk_co(
                        begin
                            D = xa_typ_int_lit_type(E),
                            case (D =:= 1) of
                                true -> "i64";
                                false -> case ((D =:= 0) orelse (D =:= "i64b")) of
                                    true -> "any";
                                    false -> "int"
                                end
                            end
                        end,
                        FnMap,
                        Req,
                        Kstk
                    );
                    false -> case is_list(E) of
                        true -> xa_fev_tchk_co("str", FnMap, Req, Kstk);
                        false -> case is_atom(E) of
                            true -> xa_fev_tchk_co(
                                begin
                                    V = maps:get(E, Tenv, nil),
                                    case (V =:= nil orelse V =:= []) of
                                        true -> "any";
                                        false -> V
                                    end
                                end,
                                FnMap,
                                Req,
                                Kstk
                            );
                            false -> Hd = al_car(E),
                            Args = al_cdr(E),
                            case (Hd =:= quote) of
                                true -> Q = al_car(Args),
                                xa_fev_tchk_co(
                                    case ((is_list(Req) andalso Req =/= []) andalso
                                        (al_car(Req) =:= 'list-of') andalso
                                        (xa_fev_val_ty_fuel(Q, Req, 65536) > 0)) of
                                        true -> Req;
                                        false -> case (Q =:= nil orelse Q =:= []) of
                                            true -> "nil";
                                            false -> case (Q =:= true) of
                                                true -> "bool";
                                                false -> case is_atom(Q) of
                                                    true -> "sym";
                                                    false -> case is_list(Q) of
                                                        true -> "str";
                                                        false -> case is_float(Q) of
                                                            true -> "f64";
                                                            false -> case is_number(Q) of
                                                                true -> D_1 = xa_typ_int_lit_type(Q),
                                                                case (D_1 =:= 1) of
                                                                    true -> "i64";
                                                                    false -> case ((D_1 =:= 0) orelse (D_1 =:= "i64b")) of
                                                                        true -> "any";
                                                                        false -> "int"
                                                                    end
                                                                end;
                                                                false -> case (is_list(Q) andalso Q =/= []) of
                                                                    true -> "list";
                                                                    false -> "any"
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                    end,
                                    FnMap,
                                    Req,
                                    Kstk
                                );
                                false -> case (Hd =:= lambda) of
                                    true -> Pnames = al_car(Args),
                                    Body = al_nth(1, Args),
                                    xa_fev_tchk_ev(
                                        Body,
                                        xa_fev_tchk_lam_penv(Pnames, Tenv),
                                        FnMap,
                                        nil,
                                        al_cons([12, xa_fev_plen(Pnames, 0), Req], Kstk)
                                    );
                                    false -> case (Hd =:= 'if') of
                                        true -> xa_fev_tchk_ev(
                                            al_car(Args),
                                            Tenv,
                                            FnMap,
                                            nil,
                                            al_cons([
                                                0,
                                                al_nth(1, Args),
                                                case al_pairp(al_cdr(al_cdr(Args))) of
                                                    true -> al_nth(2, Args);
                                                    false -> nil
                                                end,
                                                Tenv,
                                                Req
                                            ], Kstk)
                                        );
                                        false -> case (Hd =:= progn) of
                                            true -> xa_fev_tchk_seq(Args, Tenv, FnMap, Req, Kstk);
                                            false -> case ((Hd =:= 'and') orelse (Hd =:= 'or')) of
                                                true -> case (Args =:= nil orelse Args =:= []) of
                                                    true -> xa_fev_tchk_co("bool", FnMap, Req, Kstk);
                                                    false -> xa_fev_tchk_list(Args, Tenv, FnMap, al_cons([7, (Hd =:= 'or'), Req], Kstk))
                                                end;
                                                false -> case ((Hd =:= 'let') orelse (Hd =:= 'let*')) of
                                                    true -> Bs = al_car(Args),
                                                    Body_1 = al_cdr(Args),
                                                    case (Bs =:= nil orelse Bs =:= []) of
                                                        true -> xa_fev_tchk_seq(Body_1, Tenv, FnMap, Req, Kstk);
                                                        false ->
                                                            xa_fev_tchk_ev(
                                                                al_nth(1, al_car(Bs)),
                                                                Tenv,
                                                                FnMap,
                                                                nil,
                                                                al_cons([2, al_car(al_car(Bs)), al_cdr(Bs), Body_1, Tenv, Tenv, (Hd =:= 'let*'), Req], Kstk)
                                                            )
                                                    end;
                                                    false -> case (Hd =:= 'cond') of
                                                        true -> case (Args =:= nil orelse Args =:= []) of
                                                            true -> xa_fev_tchk_co("nil", FnMap, Req, Kstk);
                                                            false -> xa_fev_tchk_cond(Args, "bot", nil, Tenv, FnMap, Req, Kstk)
                                                        end;
                                                        false -> case (Hd =:= 'case') of
                                                            true -> xa_fev_tchk_ev(al_car(Args), Tenv, FnMap, nil, al_cons([4, al_cdr(Args), Tenv, Req], Kstk));
                                                            false -> case maps:is_key(Hd, Tenv) of
                                                                true -> Tv = maps:get(Hd, Tenv, nil),
                                                                case ((Tv =:= "any") orelse (Tv =:= "lam-p")) of
                                                                    true -> case (Args =:= nil orelse Args =:= []) of
                                                                        true -> xa_fev_tchk_co("any", FnMap, Req, Kstk);
                                                                        false -> xa_fev_tchk_list(Args, Tenv, FnMap, al_cons([13, "any", Req], Kstk))
                                                                    end;
                                                                    false -> case ((is_list(Tv) andalso Tv =/= []) andalso
                                                                        (al_car(Tv) =:= fn) andalso
                                                                        (al_car(al_cdr(Tv)) =:= xa_fev_plen(Args, 0))) of
                                                                        true -> Rt0 = al_cdr(al_cdr(Tv)),
                                                                        Rt = case (Rt0 =:= "lam-p") of
                                                                            true -> "unk";
                                                                            false -> Rt0
                                                                        end,
                                                                        case (Args =:= nil orelse Args =:= []) of
                                                                            true -> xa_fev_tchk_co(Rt, FnMap, Req, Kstk);
                                                                            false -> xa_fev_tchk_list(Args, Tenv, FnMap, al_cons([13, Rt, Req], Kstk))
                                                                        end;
                                                                        false -> nil
                                                                    end
                                                                end;
                                                                false -> case (Args =:= nil orelse Args =:= []) of
                                                                    true -> xa_fev_tchk_call(Hd, nil, FnMap, Req, Kstk);
                                                                    false -> xa_fev_tchk_list(Args, Tenv, FnMap, al_cons([6, Hd, Req], Kstk))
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

%% Type-check a sequence of body expressions, enforcing `req` only on the tail expression.
% local
xa_fev_tchk_seq(Xs, Tenv, FnMap, Req, Kstk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_fev_tchk_co("nil", FnMap, Req, Kstk);
        false -> case al_null(al_cdr(Xs)) of
            true -> xa_fev_tchk_ev(al_car(Xs), Tenv, FnMap, Req, Kstk);
            false -> xa_fev_tchk_ev(al_car(Xs), Tenv, FnMap, nil, al_cons([8, al_cdr(Xs), Tenv, Req], Kstk))
        end
    end.

%% Type-check a list of expressions under `tenv`, delivering reversed types to `kstk`.
% local
xa_fev_tchk_list(Xs, Tenv, FnMap, Kstk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_fev_tchk_co(nil, FnMap, nil, Kstk);
        false -> xa_fev_tchk_ev(al_car(Xs), Tenv, FnMap, nil, al_cons([5, nil, al_cdr(Xs), Tenv], Kstk))
    end.

%% Type-check `cond` clauses, checking each clause body against `req` and accounting for implicit nil fallthrough.
% local
xa_fev_tchk_cond(Cls, AccTy, HasDef, Tenv, FnMap, Req, Kstk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true ->
            case ((not al_truthy(HasDef)) andalso
                (not (Req =:= nil orelse Req =:= [])) andalso
                (not al_truthy(xa_fev_ty_compat_p("nil", Req)))) of
                true -> nil;
                false ->
                    xa_fev_tchk_co(
                        case al_truthy(HasDef) of
                            true ->
                                case (AccTy =:= "bot") of
                                    true -> "nil";
                                    false -> AccTy
                                end;
                            false -> xa_fev_ty_join(AccTy, "nil")
                        end,
                        FnMap,
                        Req,
                        Kstk
                    )
            end;
        false ->
            Cl = al_car(Cls),
            Ct = al_car(Cl),
            Cb = al_cdr(Cl),
            case ((Ct =:= 'else') andalso (not maps:is_key('else', Tenv))) of
                true -> xa_fev_tchk_seq(Cb, Tenv, FnMap, Req, al_cons([3, al_cdr(Cls), AccTy, true, Tenv, Req], Kstk));
                false ->
                    xa_fev_tchk_ev(
                        Ct,
                        Tenv,
                        FnMap,
                        nil,
                        al_cons([
                            9,
                            Cb,
                            al_cdr(Cls),
                            AccTy,
                            case HasDef of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (Ct =:= true) end,
                            Tenv,
                            Req
                        ], Kstk)
                    )
            end
    end.

%% Type-check `case` clause bodies against `req` and account for implicit nil fallthrough when no default clause exists.
% local
xa_fev_tchk_case(Cls, AccTy, HasDef, Tenv, FnMap, Req, Kstk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true ->
            case ((not al_truthy(HasDef)) andalso
                (not (Req =:= nil orelse Req =:= [])) andalso
                (not al_truthy(xa_fev_ty_compat_p("nil", Req)))) of
                true -> nil;
                false ->
                    xa_fev_tchk_co(
                        case al_truthy(HasDef) of
                            true ->
                                case (AccTy =:= "bot") of
                                    true -> "nil";
                                    false -> AccTy
                                end;
                            false -> xa_fev_ty_join(AccTy, "nil")
                        end,
                        FnMap,
                        Req,
                        Kstk
                    )
            end;
        false ->
            Cl = al_car(Cls),
            Ck = al_car(Cl),
            DefP = case HasDef of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (is_atom(Ck) andalso ((Ck =:= true) orelse (string:lowercase(al_str(Ck)) =:= "else")))
            end,
            xa_fev_tchk_seq(
                al_cdr(Cl),
                Tenv,
                FnMap,
                Req,
                al_cons([10, al_cdr(Cls), AccTy, DefP, Tenv, Req], Kstk)
            )
    end.

%% Verify call `(hd . atys)` against helper signature or builtin table.
% local
xa_fev_tchk_call(Hd, Atys, FnMap, Req, Kstk) ->
    case maps:is_key(Hd, FnMap) of
        true ->
            Hf = maps:get(Hd, FnMap, nil),
            case al_truthy(xa_fev_tchk_uargs_p(Atys, al_nth(1, Hf))) of
                true ->
                    xa_fev_tchk_co(
                        begin
                            Rt = al_nth(2, Hf),
                            case (Rt =:= nil orelse Rt =:= []) of
                                true ->
                                    It = al_nth(4, Hf),
                                    case (It =:= nil orelse It =:= []) of
                                        true -> "bot";
                                        false -> It
                                    end;
                                false -> Rt
                            end
                        end,
                        FnMap,
                        Req,
                        Kstk
                    );
                false -> nil
            end;
        false ->
            Rt_1 = xa_fev_bi_tchk(al_str(Hd), Atys),
            case (Rt_1 =:= nil orelse Rt_1 =:= []) of
                true -> nil;
                false -> xa_fev_tchk_co(Rt_1, FnMap, Req, Kstk)
            end
    end.

%% Continuation dispatcher for `xa-fev-tchk-ev`, failing closed (`nil`) on any type mismatch against `req`.
% local
xa_fev_tchk_co(Ty, FnMap, Req, Kstk) ->
    case ((not (Req =:= nil orelse Req =:= [])) andalso (not al_truthy(xa_fev_ty_compat_p(Ty, Req)))) of
        true -> nil;
        false -> case (Kstk =:= nil orelse Kstk =:= []) of
            true -> Ty;
            false -> Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            K = al_car(Fr),
            case (K =:= 0) of
                true -> xa_fev_tchk_ev(
                    al_nth(1, Fr),
                    al_nth(3, Fr),
                    FnMap,
                    al_nth(4, Fr),
                    al_cons([1, al_nth(2, Fr), al_nth(3, Fr), al_nth(4, Fr)], Rem)
                );
                false -> case (K =:= 1) of
                    true -> xa_fev_tchk_ev(
                        al_nth(1, Fr),
                        al_nth(2, Fr),
                        FnMap,
                        al_nth(3, Fr),
                        al_cons([11, Ty, al_nth(3, Fr)], Rem)
                    );
                    false -> case (K =:= 2) of
                        true -> IsSt = al_nth(6, Fr),
                        Td = al_nth(2, Fr),
                        Nenv = al_put(al_nth(5, Fr), al_nth(1, Fr), Ty),
                        case (Td =:= nil orelse Td =:= []) of
                            true -> xa_fev_tchk_seq(al_nth(3, Fr), Nenv, FnMap, al_nth(7, Fr), Rem);
                            false ->
                                xa_fev_tchk_ev(
                                    al_nth(1, al_car(Td)),
                                    case al_truthy(IsSt) of
                                        true -> Nenv;
                                        false -> al_nth(4, Fr)
                                    end,
                                    FnMap,
                                    nil,
                                    al_cons([2, al_car(al_car(Td)), al_cdr(Td), al_nth(3, Fr), al_nth(4, Fr), Nenv, IsSt, al_nth(7, Fr)], Rem)
                                )
                        end;
                        false -> case (K =:= 3) of
                            true -> xa_fev_tchk_cond(
                                al_nth(1, Fr),
                                xa_fev_ty_join(al_nth(2, Fr), Ty),
                                al_nth(3, Fr),
                                al_nth(4, Fr),
                                FnMap,
                                al_nth(5, Fr),
                                Rem
                            );
                            false -> case (K =:= 4) of
                                true -> xa_fev_tchk_case(al_nth(1, Fr), "bot", nil, al_nth(2, Fr), FnMap, al_nth(3, Fr), Rem);
                                false -> case (K =:= 5) of
                                    true -> Nd = al_cons(Ty, al_nth(1, Fr)),
                                    Td_1 = al_nth(2, Fr),
                                    case (Td_1 =:= nil orelse Td_1 =:= []) of
                                        true -> xa_fev_tchk_co(lists:reverse(Nd), FnMap, nil, Rem);
                                        false ->
                                            xa_fev_tchk_ev(
                                                al_car(Td_1),
                                                al_nth(3, Fr),
                                                FnMap,
                                                nil,
                                                al_cons([5, Nd, al_cdr(Td_1), al_nth(3, Fr)], Rem)
                                            )
                                    end;
                                    false -> case (K =:= 6) of
                                        true -> xa_fev_tchk_call(al_nth(1, Fr), Ty, FnMap, al_nth(2, Fr), Rem);
                                        false -> case (K =:= 7) of
                                            true -> xa_fev_tchk_co(
                                                case al_truthy(al_nth(1, Fr)) of
                                                    true -> xa_fev_ty_join_all(Ty, "bot");
                                                    false -> case (al_car(lists:reverse(Ty)) =:= "bool") of
                                                        true -> "bool";
                                                        false -> "any"
                                                    end
                                                end,
                                                FnMap,
                                                al_nth(2, Fr),
                                                Rem
                                            );
                                            false -> case (K =:= 8) of
                                                true -> xa_fev_tchk_seq(al_nth(1, Fr), al_nth(2, Fr), FnMap, al_nth(3, Fr), Rem);
                                                false -> case (K =:= 9) of
                                                    true -> case al_null(al_nth(1, Fr)) of
                                                        true ->
                                                            xa_fev_tchk_cond(
                                                                al_nth(2, Fr),
                                                                xa_fev_ty_join(al_nth(3, Fr), Ty),
                                                                al_nth(4, Fr),
                                                                al_nth(5, Fr),
                                                                FnMap,
                                                                al_nth(6, Fr),
                                                                Rem
                                                            );
                                                        false ->
                                                            xa_fev_tchk_seq(
                                                                al_nth(1, Fr),
                                                                al_nth(5, Fr),
                                                                FnMap,
                                                                al_nth(6, Fr),
                                                                al_cons([3, al_nth(2, Fr), al_nth(3, Fr), al_nth(4, Fr), al_nth(5, Fr), al_nth(6, Fr)], Rem)
                                                            )
                                                    end;
                                                    false -> case (K =:= 10) of
                                                        true -> xa_fev_tchk_case(
                                                            al_nth(1, Fr),
                                                            xa_fev_ty_join(al_nth(2, Fr), Ty),
                                                            al_nth(3, Fr),
                                                            al_nth(4, Fr),
                                                            FnMap,
                                                            al_nth(5, Fr),
                                                            Rem
                                                        );
                                                        false -> case (K =:= 11) of
                                                            true -> xa_fev_tchk_co(xa_fev_ty_join(al_nth(1, Fr), Ty), FnMap, al_nth(2, Fr), Rem);
                                                            false -> case (K =:= 12) of
                                                                true -> xa_fev_tchk_co([fn | al_cons(al_nth(1, Fr), Ty)], FnMap, al_nth(2, Fr), Rem);
                                                                false -> xa_fev_tchk_co(al_nth(1, Fr), FnMap, al_nth(2, Fr), Rem)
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

%% Bind unannotated `lambda` parameters to `"lam-p"` in `tenv` so typed user helper calls on them fall back cleanly.
% local
xa_fev_tchk_lam_penv(Pnames, Env) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> Env;
        false -> xa_fev_tchk_lam_penv(al_cdr(Pnames), al_put(Env, al_car(Pnames), "lam-p"))
    end.

%% Push every element of list `xs` onto stack `stk` (elements only, never list tails).
% local
xa_fev_push_elems(Xs, Stk) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_fev_push_elems(al_cdr(Xs), al_cons(al_car(Xs), Stk));
        false -> Stk
    end.

%% True when any non-quoted subexpression in element stack `stk` is a `(lambda ...)` form.
% local
xa_fev_expr_has_lam_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(E) andalso E =/= [])) of
                true -> xa_fev_expr_has_lam_p(Rem);
                false -> case (al_car(E) =:= quote) of
                    true -> xa_fev_expr_has_lam_p(Rem);
                    false -> case (al_car(E) =:= lambda) of
                        true -> true;
                        false -> xa_fev_expr_has_lam_p(xa_fev_push_elems(E, Rem))
                    end
                end
            end
    end.

%% True when any indexed helper or macro body contains a `(lambda ...)` form.
% local
xa_fev_env_has_lam_p(Fks, FnMap, Mks, MacMap) ->
    case (is_list(Fks) andalso Fks =/= []) of
        true -> case al_truthy(xa_fev_expr_has_lam_p([al_nth(3, maps:get(al_car(Fks), FnMap, nil))])) of
            true -> true;
            false -> xa_fev_env_has_lam_p(al_cdr(Fks), FnMap, Mks, MacMap)
        end;
        false -> case (is_list(Mks) andalso Mks =/= []) of
            true -> case al_truthy(xa_fev_expr_has_lam_p([al_nth(3, maps:get(al_car(Mks), MacMap, nil))])) of
                true -> true;
                false -> xa_fev_env_has_lam_p(nil, FnMap, al_cdr(Mks), MacMap)
            end;
            false -> nil
        end
    end.

%% Build initial parameter type map for `xa-fev-tchk-ev`.
% local
xa_fev_tchk_penv(Pnames, Ptys, Env) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> Env;
        false ->
            xa_fev_tchk_penv(
                al_cdr(Pnames),
                case (Ptys =:= nil orelse Ptys =:= []) of
                    true -> nil;
                    false -> al_cdr(Ptys)
                end,
                al_put(Env, al_car(Pnames), case ((Ptys =:= nil orelse Ptys =:= []) orelse al_null(al_car(Ptys))) of
                    true -> "any";
                    false -> al_car(Ptys)
                end)
            )
    end.

%% Type-check every indexed helper body in `fn-map`.
% local
xa_fev_tchk_helpers(Ks, FnMap) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false ->
            Hf = maps:get(al_car(Ks), FnMap, nil),
            Tenv = xa_fev_tchk_penv(al_nth(0, Hf), al_nth(1, Hf), #{}),
            case al_null(xa_fev_tchk_ev(al_nth(3, Hf), Tenv, FnMap, al_nth(2, Hf), nil)) of
                true -> nil;
                false -> xa_fev_tchk_helpers(al_cdr(Ks), FnMap)
            end
    end.

%% Type-check every indexed macro body in `mac-map` against `fn-map`.
% local
xa_fev_tchk_macros(Ks, MacMap, FnMap) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false ->
            Mf = maps:get(al_car(Ks), MacMap, nil),
            T0 = al_put(#{}, '__xam_mid', "i64"),
            T1 = case al_null(al_nth(1, Mf)) of
                true -> T0;
                false -> al_put(T0, al_nth(1, Mf), "list")
            end,
            Tenv = xa_fev_tchk_penv(al_nth(0, Mf), nil, T1),
            case al_null(xa_fev_tchk_ev(al_nth(3, Mf), Tenv, FnMap, nil, nil)) of
                true -> nil;
                false -> xa_fev_tchk_macros(al_cdr(Ks), MacMap, FnMap)
            end
    end.

%% One untyped-helper inference pass: slot 4 := body type under `src` (`unk` on error; uninferred callees read `bot`).
% local
xa_fev_infer_pass(Ks, Src, Fm, Chg) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(Fm, Chg);
        false ->
            Hf = maps:get(al_car(Ks), Src, nil),
            Ty = case al_null(al_nth(2, Hf)) of
                true -> xa_fev_tchk_ev(al_nth(3, Hf), xa_fev_tchk_penv(al_nth(0, Hf), al_nth(1, Hf), #{}), Src, nil, nil);
                false -> true
            end,
            It = case (Ty =:= nil orelse Ty =:= []) of
                true -> "unk";
                false -> Ty
            end,
            case (Ty =:= true) of
                true -> xa_fev_infer_pass(al_cdr(Ks), Src, Fm, Chg);
                false ->
                    xa_fev_infer_pass(
                        al_cdr(Ks),
                        Src,
                        al_put(Fm, al_car(Ks), [al_nth(0, Hf), al_nth(1, Hf), nil, al_nth(3, Hf), It]),
                        case Chg of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                (not (It =:= al_nth(4, Hf)))
                        end
                    )
            end
    end.

%% Infer untyped helper result types (the sandbox compiler infers them) to a fixpoint within `n` passes, else `nil`.
% local
xa_fev_infer_rtys(Fm, N) ->
    R = xa_fev_infer_pass(maps:keys(Fm), Fm, Fm, nil),
    case (not al_truthy(al_cdr(R))) of
        true -> al_car(R);
        false -> case (N > 0) of
            true -> xa_fev_infer_rtys(al_car(R), al_wrap((N - 1)));
            false -> nil
        end
    end.

%% Build `(fn-map . mac-map)` for direct host macro evaluation when no builtins are shadowed, all ready macros and
%% helpers lie inside the pure Stage-0 subset, and static checks pass; returns `nil` to fall back to sandbox JIT.
xa_fev_build_env(Ready, Helpers, Forms) ->
    case (not al_null(xa_prep_shadow_names(Forms, nil))) of
        true -> nil;
        false ->
            Hset = xa_fev_collect_hnames(Helpers, #{}),
            case (Hset =:= nil orelse Hset =:= []) of
                true -> nil;
                false ->
                    Hres = xa_fev_index_helpers(Helpers, Hset, #{}, nil),
                    case (Hres =:= nil orelse Hres =:= []) of
                        true -> nil;
                        false ->
                            TypedP = al_cdr(Hres),
                            FnMap = case al_truthy(TypedP) of
                                true -> xa_fev_infer_rtys(al_car(Hres), 6);
                                false -> al_car(Hres)
                            end,
                            MacMap = xa_fev_index_macros(Ready, Hset, #{}),
                            case ((FnMap =:= nil orelse FnMap =:= []) orelse (MacMap =:= nil orelse MacMap =:= [])) of
                                true -> nil;
                                false -> case ((al_truthy(TypedP) orelse
                                        al_truthy(xa_fev_env_has_lam_p(maps:keys(FnMap), FnMap, maps:keys(MacMap), MacMap))) andalso
                                    (al_null(xa_fev_tchk_helpers(maps:keys(FnMap), FnMap)) orelse
                                        al_null(xa_fev_tchk_macros(maps:keys(MacMap), MacMap, FnMap)))) of
                                    true -> nil;
                                    false -> al_cons(FnMap, MacMap)
                                end
                            end
                    end
            end
    end.

%% Iterative fuel-charged runtime value guard supporting scalar, `list`, and nested `(list-of T)` specs; returns remaining fuel or -1.
% local
xa_fev_val_ty_stk(Stk, Fuel) ->
    case (Fuel =< 0) of
        true -> -1;
        false -> case (Stk =:= nil orelse Stk =:= []) of
            true -> Fuel;
            false -> It = al_car(Stk),
            Rem = al_cdr(Stk),
            V = al_car(It),
            Ty = al_cdr(It),
            case ((Ty =:= nil orelse Ty =:= []) orelse (Ty =:= "any")) of
                true -> xa_fev_val_ty_stk(Rem, Fuel);
                false -> case (Ty =:= "bool") of
                    true -> case ((V =:= nil orelse V =:= []) orelse (V =:= true)) of
                        true -> xa_fev_val_ty_stk(Rem, Fuel);
                        false -> -1
                    end;
                    false -> case (Ty =:= "i64") of
                        true -> case (is_number(V) andalso (not is_float(V)) andalso al_truthy(xa_fixnum_fits(V))) of
                            true -> xa_fev_val_ty_stk(Rem, Fuel);
                            false -> -1
                        end;
                        false -> case (Ty =:= "str") of
                            true -> case is_list(V) of
                                true -> xa_fev_val_ty_stk(Rem, Fuel);
                                false -> -1
                            end;
                            false -> case (Ty =:= "sym") of
                                true -> case is_atom(V) of
                                    true -> xa_fev_val_ty_stk(Rem, Fuel);
                                    false -> -1
                                end;
                                false -> case (Ty =:= "list") of
                                    true -> Pl = xa_fev_plen_lim(V, 0, Fuel),
                                    case (Pl >= 0) of
                                        true -> xa_fev_val_ty_stk(Rem, al_wrap((Fuel - al_wrap((Pl + 1)))));
                                        false -> -1
                                    end;
                                    false -> case ((is_list(Ty) andalso Ty =/= []) andalso (al_car(Ty) =:= 'list-of')) of
                                        true -> case (V =:= nil orelse V =:= []) of
                                            true -> xa_fev_val_ty_stk(Rem, al_wrap((Fuel - 1)));
                                            false -> case (is_list(V) andalso V =/= []) of
                                                true -> xa_fev_val_ty_stk(
                                                    [al_cons(al_car(V), al_cdr(Ty)) | al_cons(al_cons(al_cdr(V), Ty), Rem)],
                                                    al_wrap((Fuel - 1))
                                                );
                                                false -> -1
                                            end
                                        end;
                                        false -> -1
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Check whether runtime value `v` satisfies scalar/list/`(list T)` guard `ty`, charging fuel; returns remaining fuel or -1.
% local
xa_fev_val_ty_fuel(V, Ty, Fuel) ->
    case ((Ty =:= nil orelse Ty =:= []) orelse (Ty =:= "any")) of
        true -> Fuel;
        false -> case (is_list(Ty) andalso Ty =/= []) of
            true -> xa_fev_val_ty_stk([al_cons(V, Ty)], Fuel);
            false -> case (Ty =:= "bool") of
                true -> case ((V =:= nil orelse V =:= []) orelse (V =:= true)) of
                    true -> Fuel;
                    false -> -1
                end;
                false -> case (Ty =:= "i64") of
                    true -> case (is_number(V) andalso (not is_float(V)) andalso al_truthy(xa_fixnum_fits(V))) of
                        true -> Fuel;
                        false -> -1
                    end;
                    false -> case (Ty =:= "str") of
                        true -> case is_list(V) of
                            true -> Fuel;
                            false -> -1
                        end;
                        false -> case (Ty =:= "sym") of
                            true -> case is_atom(V) of
                                true -> Fuel;
                                false -> -1
                            end;
                            false -> case (Ty =:= "list") of
                                true -> Pl = xa_fev_plen_lim(V, 0, Fuel),
                                case (Pl >= 0) of
                                    true -> al_wrap((Fuel - al_wrap((Pl + 1))));
                                    false -> -1
                                end;
                                false -> -1
                            end
                        end
                    end
                end
            end
        end
    end.

%% Fast pointer-`eq` lookup of interned symbol `sy` in alist `env`, returning the `(sy . val)` cell or `nil`.
% local
xa_fev_env_find(Sy, Env) ->
    case (Env =:= nil orelse Env =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Env)) =:= Sy) of
            true -> al_car(Env);
            false -> xa_fev_env_find(Sy, al_cdr(Env))
        end
    end.

%% Bind helper arguments `vals` to `pnames` checking scalar/list guards and charging fuel; returns `(cons env rem-fuel)` or `nil`.
% local
xa_fev_bind_hargs(Pnames, Ptys, Vals, Env, Fuel) ->
    case ((Pnames =:= nil orelse Pnames =:= []) andalso (Vals =:= nil orelse Vals =:= [])) of
        true -> al_cons(Env, Fuel);
        false -> case ((Pnames =:= nil orelse Pnames =:= []) orelse (Vals =:= nil orelse Vals =:= [])) of
            true -> nil;
            false -> F1 = xa_fev_val_ty_fuel(al_car(Vals), al_car(Ptys), Fuel),
            case (F1 =< 0) of
                true -> nil;
                false ->
                    xa_fev_bind_hargs(
                        al_cdr(Pnames),
                        al_cdr(Ptys),
                        al_cdr(Vals),
                        al_cons(al_cons(al_car(Pnames), al_car(Vals)), Env),
                        F1
                    )
            end
        end
    end.

%% Bind macro call arguments `args` against `(fixed-names rest-name)` plus `__xam_mid`, returning alist env or `'bad` on arity error.
% local
xa_fev_bind_margs(Fixed, RestName, Args, Env) ->
    case (Fixed =:= nil orelse Fixed =:= []) of
        true -> case (not (RestName =:= nil orelse RestName =:= [])) of
            true -> al_cons(al_cons(RestName, Args), Env);
            false -> case (Args =:= nil orelse Args =:= []) of
                true -> Env;
                false -> bad
            end
        end;
        false -> case al_null((is_list(Args) andalso Args =/= [])) of
            true -> bad;
            false -> xa_fev_bind_margs(
                al_cdr(Fixed),
                RestName,
                al_cdr(Args),
                al_cons(al_cons(al_car(Fixed), al_car(Args)), Env)
            )
        end
    end.

%% Fuel-charged `case` key match: returns `(list t matched-bool rem-fuel)` or `nil` on fuel exhaustion (NEVER silently returns miss!).
% local
xa_fev_case_match(K, V, Fuel) ->
    case (Fuel =< 0) of
        true -> nil;
        false -> case (K =:= nil orelse K =:= []) of
            true -> [true, nil, al_wrap((Fuel - 1))];
            false -> case (is_atom(K) andalso ((K =:= true) orelse (string:lowercase(al_str(K)) =:= "else"))) of
                true -> [true, true, al_wrap((Fuel - 1))];
                false -> case (is_list(K) andalso K =/= []) of
                    true -> M = xa_fev_safe_member(V, K, Fuel),
                    case (M =:= nil orelse M =:= []) of
                        true -> nil;
                        false -> [true, (not al_null(al_nth(1, M))), al_nth(2, M)]
                    end;
                    false -> xa_fev_safe_equal([al_cons(K, V)], Fuel)
                end
            end
        end
    end.

%% Dispatch a `case` scrutinee value `v` against `clauses` in the CESK evaluator, bailing to sandbox on fuel exhaustion.
% local
xa_fev_case_step(V, Cls, Env, FnMap, Fuel, Mem, Depth, Kstk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xa_fev_co(nil, FnMap, Fuel, Mem, Depth, Kstk);
        false ->
            Cl = al_car(Cls),
            Mr = xa_fev_case_match(al_car(Cl), V, Fuel),
            case (Mr =:= nil orelse Mr =:= []) of
                true -> nil;
                false -> case al_truthy(al_nth(1, Mr)) of
                    true -> xa_fev_eval_seq(al_cdr(Cl), Env, FnMap, al_nth(2, Mr), Mem, Depth, Kstk);
                    false -> xa_fev_case_step(V, al_cdr(Cls), Env, FnMap, al_nth(2, Mr), Mem, Depth, Kstk)
                end
            end
    end.

%% Evaluate a non-empty sequence of body expressions in tail position (only the last expression is in tail position).
% local
xa_fev_eval_seq(Xs, Env, FnMap, Fuel, Mem, Depth, Kstk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_fev_co(nil, FnMap, Fuel, Mem, Depth, Kstk);
        false -> case al_null(al_cdr(Xs)) of
            true -> xa_fev_eval(al_car(Xs), Env, FnMap, Fuel, Mem, Depth, Kstk);
            false -> xa_fev_eval(al_car(Xs), Env, FnMap, Fuel, Mem, Depth, al_cons([4, al_cdr(Xs), Env], Kstk))
        end
    end.

%% Tail-recursive fuel- and memory-bounded CESK expression evaluator for pure Stage-0 macro bodies and helpers.
% local
xa_fev_eval(E, Env, FnMap, Fuel, Mem, Depth, Kstk) ->
    case ((Fuel =< 0) orelse (Mem =< 0)) of
        true -> nil;
        false ->
            F1 = al_wrap((Fuel - 1)),
            case ((E =:= nil orelse E =:= []) orelse
                (E =:= true) orelse
                is_number(E) orelse
                is_float(E) orelse
                is_list(E)) of
                true -> xa_fev_co(E, FnMap, F1, Mem, Depth, Kstk);
                false -> case is_atom(E) of
                    true -> Hit = xa_fev_env_find(E, Env),
                    case (not (Hit =:= nil orelse Hit =:= [])) of
                        true -> xa_fev_co(al_cdr(Hit), FnMap, F1, Mem, Depth, Kstk);
                        false -> nil
                    end;
                    false -> case (not (is_list(E) andalso E =/= [])) of
                        true -> nil;
                        false -> Hd = al_car(E),
                        Args = al_cdr(E),
                        case (Hd =:= quote) of
                            true -> xa_fev_co(al_car(Args), FnMap, F1, Mem, Depth, Kstk);
                            false -> case (Hd =:= lambda) of
                                true -> M1 = al_wrap((Mem - 64)),
                                case (M1 =< 0) of
                                    true -> nil;
                                    false -> xa_fev_co(al_vec(['__fev_clo', al_car(Args), al_nth(1, Args), Env]), FnMap, F1, M1, Depth, Kstk)
                                end;
                                false -> case (Hd =:= 'if') of
                                    true -> xa_fev_eval(
                                        al_car(Args),
                                        Env,
                                        FnMap,
                                        F1,
                                        Mem,
                                        Depth,
                                        al_cons([
                                            0,
                                            al_nth(1, Args),
                                            case al_pairp(al_cdr(al_cdr(Args))) of
                                                true -> al_nth(2, Args);
                                                false -> nil
                                            end,
                                            Env
                                        ], Kstk)
                                    );
                                    false -> case (Hd =:= 'cond') of
                                        true -> case (Args =:= nil orelse Args =:= []) of
                                            true -> xa_fev_co(nil, FnMap, F1, Mem, Depth, Kstk);
                                            false ->
                                                Ct = al_car(al_car(Args)),
                                                Cb = al_cdr(al_car(Args)),
                                                case ((Ct =:= 'else') andalso al_null(xa_fev_env_find('else', Env))) of
                                                    true -> xa_fev_eval_seq(Cb, Env, FnMap, F1, Mem, Depth, Kstk);
                                                    false -> xa_fev_eval(Ct, Env, FnMap, F1, Mem, Depth, al_cons([1, Cb, al_cdr(Args), Env], Kstk))
                                                end
                                        end;
                                        false -> case (Hd =:= 'and') of
                                            true -> case (Args =:= nil orelse Args =:= []) of
                                                true -> xa_fev_co(true, FnMap, F1, Mem, Depth, Kstk);
                                                false -> case al_null(al_cdr(Args)) of
                                                    true -> xa_fev_eval(al_car(Args), Env, FnMap, F1, Mem, Depth, Kstk);
                                                    false -> xa_fev_eval(al_car(Args), Env, FnMap, F1, Mem, Depth, al_cons([2, al_cdr(Args), Env], Kstk))
                                                end
                                            end;
                                            false -> case (Hd =:= 'or') of
                                                true -> case (Args =:= nil orelse Args =:= []) of
                                                    true -> xa_fev_co(nil, FnMap, F1, Mem, Depth, Kstk);
                                                    false -> case al_null(al_cdr(Args)) of
                                                        true -> xa_fev_eval(al_car(Args), Env, FnMap, F1, Mem, Depth, Kstk);
                                                        false -> xa_fev_eval(al_car(Args), Env, FnMap, F1, Mem, Depth, al_cons([3, al_cdr(Args), Env], Kstk))
                                                    end
                                                end;
                                                false -> case (Hd =:= progn) of
                                                    true -> xa_fev_eval_seq(Args, Env, FnMap, F1, Mem, Depth, Kstk);
                                                    false -> case ((Hd =:= 'let') orelse (Hd =:= 'let*')) of
                                                        true -> Bs = al_car(Args),
                                                        Body = al_cdr(Args),
                                                        case (Bs =:= nil orelse Bs =:= []) of
                                                            true -> xa_fev_eval_seq(Body, Env, FnMap, F1, Mem, Depth, Kstk);
                                                            false ->
                                                                xa_fev_eval(
                                                                    al_nth(1, al_car(Bs)),
                                                                    Env,
                                                                    FnMap,
                                                                    F1,
                                                                    al_wrap((Mem - 64)),
                                                                    Depth,
                                                                    al_cons([5, al_car(al_car(Bs)), nil, al_cdr(Bs), Body, Env, Env, (Hd =:= 'let*')], Kstk)
                                                                )
                                                        end;
                                                        false -> case (Hd =:= 'case') of
                                                            true -> xa_fev_eval(al_car(Args), Env, FnMap, F1, Mem, Depth, al_cons([6, al_cdr(Args), Env], Kstk));
                                                            false -> case (Args =:= nil orelse Args =:= []) of
                                                                true -> xa_fev_apply_call(Hd, nil, Env, FnMap, F1, Mem, Depth, Kstk);
                                                                false -> xa_fev_eval(
                                                                    al_car(Args),
                                                                    Env,
                                                                    FnMap,
                                                                    F1,
                                                                    Mem,
                                                                    Depth,
                                                                    al_cons([7, Hd, nil, al_cdr(Args), Env], Kstk)
                                                                )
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

%% Bind parallel `let` results `(name . val)` onto alist `env`.
% local
xa_fev_bind_pairs(Ps, Env) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Env;
        false -> xa_fev_bind_pairs(al_cdr(Ps), al_cons(al_car(Ps), Env))
    end.

%% Bind unannotated lambda parameter list `pnames` to `vals` on captured alist `env`, returning `'bad` on arity mismatch.
% local
xa_fev_bind_cargs(Pnames, Vals, Env) ->
    case ((Pnames =:= nil orelse Pnames =:= []) andalso (Vals =:= nil orelse Vals =:= [])) of
        true -> Env;
        false -> case ((Pnames =:= nil orelse Pnames =:= []) orelse (Vals =:= nil orelse Vals =:= [])) of
            true -> bad;
            false -> xa_fev_bind_cargs(al_cdr(Pnames), al_cdr(Vals), al_cons(al_cons(al_car(Pnames), al_car(Vals)), Env))
        end
    end.

%% Apply evaluated call `(hd . vals)` to a lexical closure, helper in `fn-map`, or pure builtin with tail-call frame reuse.
% local
xa_fev_apply_call(Hd, Vals, Env, FnMap, Fuel, Mem, Depth, Kstk) ->
    Ehit = xa_fev_env_find(Hd, Env),
    case (not (Ehit =:= nil orelse Ehit =:= [])) of
        true -> Clo = al_cdr(Ehit),
        case (not al_truthy(xa_fev_clo_p(Clo))) of
            true -> nil;
            false ->
                Nenv = xa_fev_bind_cargs(al_at(Clo, 1), Vals, al_at(Clo, 3)),
                case (Nenv =:= bad) of
                    true -> nil;
                    false -> case ((Kstk =:= nil orelse Kstk =:= []) orelse (al_car(al_car(Kstk)) =:= 8)) of
                        true -> xa_fev_eval(al_at(Clo, 2), Nenv, FnMap, Fuel, Mem, Depth, Kstk);
                        false -> case ((Depth >= 256) orelse (Mem =< 64)) of
                            true -> nil;
                            false -> xa_fev_eval(
                                al_at(Clo, 2),
                                Nenv,
                                FnMap,
                                Fuel,
                                al_wrap((Mem - 64)),
                                al_wrap((Depth + 1)),
                                al_cons([8, nil, Depth], Kstk)
                            )
                        end
                    end
                end
        end;
        false -> case maps:is_key(Hd, FnMap) of
            true -> Hf = maps:get(Hd, FnMap, nil),
            Br = xa_fev_bind_hargs(al_nth(0, Hf), al_nth(1, Hf), Vals, nil, Fuel),
            case (Br =:= nil orelse Br =:= []) of
                true -> nil;
                false ->
                    Nenv_1 = al_car(Br),
                    F1 = al_cdr(Br),
                    Rty = al_nth(2, Hf),
                    TailOk = ((Rty =:= nil orelse Rty =:= []) orelse
                        ((is_list(Kstk) andalso Kstk =/= []) andalso
                            (al_car(al_car(Kstk)) =:= 8) andalso
                            (al_nth(1, al_car(Kstk)) =:= Rty))),
                    case (al_truthy(TailOk) andalso
                        ((Kstk =:= nil orelse Kstk =:= []) orelse (al_car(al_car(Kstk)) =:= 8))) of
                        true -> xa_fev_eval(al_nth(3, Hf), Nenv_1, FnMap, F1, Mem, Depth, Kstk);
                        false -> case ((Depth >= 256) orelse (Mem =< 64)) of
                            true -> nil;
                            false -> xa_fev_eval(
                                al_nth(3, Hf),
                                Nenv_1,
                                FnMap,
                                F1,
                                al_wrap((Mem - 64)),
                                al_wrap((Depth + 1)),
                                al_cons([8, Rty, Depth], Kstk)
                            )
                        end
                    end
            end;
            false -> R = xa_fev_apply_bi_sym(Hd, Vals, Fuel, Mem),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> xa_fev_co(al_nth(1, R), FnMap, al_nth(2, R), al_nth(3, R), Depth, Kstk)
            end
        end
    end.

%% Continuation dispatcher for `xa-fev-eval`; returns `(list t val rem-fuel rem-mem)` on success or `nil` on fallback.
% local
xa_fev_co(Val, FnMap, Fuel, Mem, Depth, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> [true, Val, Fuel, Mem];
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            K = al_car(Fr),
            case (K =:= 0) of
                true -> xa_fev_eval(
                    case (Val =:= nil orelse Val =:= []) of
                        true -> al_nth(2, Fr);
                        false -> al_nth(1, Fr)
                    end,
                    al_nth(3, Fr),
                    FnMap,
                    Fuel,
                    Mem,
                    Depth,
                    Rem
                );
                false -> case (K =:= 1) of
                    true -> case (not (Val =:= nil orelse Val =:= [])) of
                        true ->
                            Cb = al_nth(1, Fr),
                            case (Cb =:= nil orelse Cb =:= []) of
                                true -> xa_fev_co(Val, FnMap, Fuel, Mem, Depth, Rem);
                                false -> xa_fev_eval_seq(Cb, al_nth(3, Fr), FnMap, Fuel, Mem, Depth, Rem)
                            end;
                        false ->
                            Rc = al_nth(2, Fr),
                            case (Rc =:= nil orelse Rc =:= []) of
                                true -> xa_fev_co(nil, FnMap, Fuel, Mem, Depth, Rem);
                                false ->
                                    Ct = al_car(al_car(Rc)),
                                    Cb_1 = al_cdr(al_car(Rc)),
                                    case ((Ct =:= 'else') andalso al_null(xa_fev_env_find('else', al_nth(3, Fr)))) of
                                        true -> xa_fev_eval_seq(Cb_1, al_nth(3, Fr), FnMap, Fuel, Mem, Depth, Rem);
                                        false ->
                                            xa_fev_eval(
                                                Ct,
                                                al_nth(3, Fr),
                                                FnMap,
                                                Fuel,
                                                Mem,
                                                Depth,
                                                al_cons([1, Cb_1, al_cdr(Rc), al_nth(3, Fr)], Rem)
                                            )
                                    end
                            end
                    end;
                    false -> case (K =:= 2) of
                        true -> case (Val =:= nil orelse Val =:= []) of
                            true -> xa_fev_co(nil, FnMap, Fuel, Mem, Depth, Rem);
                            false ->
                                Rs = al_nth(1, Fr),
                                case al_null(al_cdr(Rs)) of
                                    true -> xa_fev_eval(al_car(Rs), al_nth(2, Fr), FnMap, Fuel, Mem, Depth, Rem);
                                    false ->
                                        xa_fev_eval(
                                            al_car(Rs),
                                            al_nth(2, Fr),
                                            FnMap,
                                            Fuel,
                                            Mem,
                                            Depth,
                                            al_cons([2, al_cdr(Rs), al_nth(2, Fr)], Rem)
                                        )
                                end
                        end;
                        false -> case (K =:= 3) of
                            true -> case (not (Val =:= nil orelse Val =:= [])) of
                                true -> xa_fev_co(Val, FnMap, Fuel, Mem, Depth, Rem);
                                false ->
                                    Rs_1 = al_nth(1, Fr),
                                    case al_null(al_cdr(Rs_1)) of
                                        true -> xa_fev_eval(al_car(Rs_1), al_nth(2, Fr), FnMap, Fuel, Mem, Depth, Rem);
                                        false ->
                                            xa_fev_eval(
                                                al_car(Rs_1),
                                                al_nth(2, Fr),
                                                FnMap,
                                                Fuel,
                                                Mem,
                                                Depth,
                                                al_cons([3, al_cdr(Rs_1), al_nth(2, Fr)], Rem)
                                            )
                                    end
                            end;
                            false -> case (K =:= 4) of
                                true -> xa_fev_eval_seq(al_nth(1, Fr), al_nth(2, Fr), FnMap, Fuel, Mem, Depth, Rem);
                                false -> case (K =:= 5) of
                                    true -> IsSt = al_nth(7, Fr),
                                    Td = al_nth(3, Fr),
                                    Nenv = case al_truthy(IsSt) of
                                        true -> al_cons(al_cons(al_nth(1, Fr), Val), al_nth(6, Fr));
                                        false -> al_nth(6, Fr)
                                    end,
                                    Nd = case al_truthy(IsSt) of
                                        true -> nil;
                                        false -> al_cons(al_cons(al_nth(1, Fr), Val), al_nth(2, Fr))
                                    end,
                                    case (Td =:= nil orelse Td =:= []) of
                                        true ->
                                            xa_fev_eval_seq(
                                                al_nth(4, Fr),
                                                case al_truthy(IsSt) of
                                                    true -> Nenv;
                                                    false -> xa_fev_bind_pairs(lists:reverse(Nd), al_nth(5, Fr))
                                                end,
                                                FnMap,
                                                Fuel,
                                                Mem,
                                                Depth,
                                                Rem
                                            );
                                        false ->
                                            B = al_car(Td),
                                            xa_fev_eval(
                                                al_nth(1, B),
                                                case al_truthy(IsSt) of
                                                    true -> Nenv;
                                                    false -> al_nth(5, Fr)
                                                end,
                                                FnMap,
                                                Fuel,
                                                Mem,
                                                Depth,
                                                al_cons([5, al_car(B), Nd, al_cdr(Td), al_nth(4, Fr), al_nth(5, Fr), Nenv, IsSt], Rem)
                                            )
                                    end;
                                    false -> case (K =:= 6) of
                                        true -> xa_fev_case_step(Val, al_nth(1, Fr), al_nth(2, Fr), FnMap, Fuel, Mem, Depth, Rem);
                                        false -> case (K =:= 7) of
                                            true -> Nd_1 = al_cons(Val, al_nth(2, Fr)),
                                            Td_1 = al_nth(3, Fr),
                                            case (Td_1 =:= nil orelse Td_1 =:= []) of
                                                true -> xa_fev_apply_call(al_nth(1, Fr), lists:reverse(Nd_1), al_nth(4, Fr), FnMap, Fuel, Mem, Depth, Rem);
                                                false ->
                                                    xa_fev_eval(
                                                        al_car(Td_1),
                                                        al_nth(4, Fr),
                                                        FnMap,
                                                        Fuel,
                                                        Mem,
                                                        Depth,
                                                        al_cons([7, al_nth(1, Fr), Nd_1, al_cdr(Td_1), al_nth(4, Fr)], Rem)
                                                    )
                                            end;
                                            false -> F1 = xa_fev_val_ty_fuel(Val, al_nth(1, Fr), Fuel),
                                            case (F1 =< 0) of
                                                true -> nil;
                                                false -> xa_fev_co(Val, FnMap, F1, Mem, al_nth(2, Fr), Rem)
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

%% Invoke macro `mname` directly on raw unevaluated `args` at gensym id `mid` under step budget `fuel` and allocation
%% byte cap `mem`; returns `(list t expanded-form rem-fuel rem-mem)` on success or `nil` to fall back to sandbox JIT.
xa_fev_call_macro(Mname, Args, Mid, Fenv, Fuel, Mem) ->
    FnMap = al_car(Fenv),
    MacMap = al_cdr(Fenv),
    Mspec = maps:get(Mname, MacMap, nil),
    case (Mspec =:= nil orelse Mspec =:= []) of
        true -> nil;
        false ->
            Menv = xa_fev_bind_margs(al_nth(0, Mspec), al_nth(1, Mspec), Args, [al_cons('__xam_mid', Mid)]),
            case (Menv =:= bad) of
                true -> nil;
                false ->
                    R = xa_fev_eval(al_nth(3, Mspec), Menv, FnMap, Fuel, Mem, 0, nil),
                    case ((R =:= nil orelse R =:= []) orelse al_truthy(xa_fev_has_clo_p([al_nth(1, R)]))) of
                        true -> nil;
                        false -> R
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

