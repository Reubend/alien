% [Alien pure view (erlang) | 38 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xae_list_tail/2, xae_list_nth/2, xae_bind_names/2, xae_bind_name/1, xae_bind_one/2, xae_uses_push/3, xae_uses_clauses/4, xae_pat_vars/1, xae_uses_loop/2, xae_uses_let/4, xae_uses_let_inits/4, xae_uses_qq_elems/3, xae_uses_unquotes/3, xae_uses_steps/3, xae_uses_cond_clauses/3, xae_def_body/1, xae_eff_form_p/1, xae_bang_name_p/1, xae_param_names/2, xae_form_uses/2, xae_uses_specs/3, xae_uses_variant_specs/2, xae_trait_uses/2, xae_mod_impl_uses/2, xae_mod_body_uses/2, xae_mod_own_trait_methods/2, xae_mod_spec_head_set/3, xae_trait_elem_name/1, xae_kw_name_p/1, xae_mod_scope_binds/6, xae_mod_import_binds/5, xae_mod_scope_binds_all/3, xae_mod_trait_bind_hit/2, xae_mod_chk_scope_binds/2, xae_mod_priv_hit/2, xae_mod_chk_all_privs_pre/2, xae_trait_chk_unqual_names/2, xae_mod_priv_of_fn/1]).

%% Tail of `x` after `n` elements, or nil when the structure runs out (improper lists included).
% -spec xae_list_tail(any(), integer()) -> any().
xae_list_tail(X, N) ->
    case (not (is_list(X) andalso X =/= [])) of
        true -> nil;
        false -> case (N =< 0) of
            true -> X;
            false -> xae_list_tail(al_cdr(X), al_wrap((N - 1)))
        end
    end.

%% Element `n` of `x`, or nil when `x` is shorter or improper.
% -spec xae_list_nth(any(), integer()) -> any().
xae_list_nth(X, N) ->
    Tl = xae_list_tail(X, N),
    case (is_list(Tl) andalso Tl =/= []) of
        true -> al_car(Tl);
        false -> nil
    end.

%% Adds the lowercase names a `let`-style binding list binds to `bnd`, typed binders `((name T) init)` included.
% -spec xae_bind_names(any(), xae_str_set()) -> xae_str_set().
xae_bind_names(Bs, Bnd) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Bnd;
        false -> xae_bind_names(al_cdr(Bs), xae_bind_one(xae_bind_name(al_car(Bs)), Bnd))
    end.

%% The name one binding pair binds, plain `(name init)` or typed `((name T) init)`, or nil.
% -spec xae_bind_name(any()) -> any().
xae_bind_name(B) ->
    case (not (is_list(B) andalso B =/= [])) of
        true -> nil;
        false ->
            H = al_car(B),
            case (is_atom(H) andalso (not (H =:= nil orelse H =:= []))) of
                true -> H;
                false -> case ((is_list(H) andalso H =/= []) andalso is_atom(al_car(H)) andalso (not al_null(al_car(H)))) of
                    true -> al_car(H);
                    false -> nil
                end
            end
    end.

%% Adds one binder name to `bnd`.
% -spec xae_bind_one(any(), xae_str_set()) -> xae_str_set().
xae_bind_one(Nm, Bnd) ->
    case (Nm =:= nil orelse Nm =:= []) of
        true -> Bnd;
        false -> al_put(Bnd, string:lowercase(al_str(Nm)), true)
    end.

%% Pushes each element of `xs` onto the call-head work stack under binder set `bnd`.
% -spec xae_uses_push(any(), xae_str_set(), list(any())) -> list(any()).
xae_uses_push(Xs, Bnd, Stk) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Stk;
        false -> xae_uses_push(al_cdr(Xs), Bnd, al_cons(al_cons(al_car(Xs), Bnd), Stk))
    end.

%% Pushes each clause body of a `match` (`patp`: under the pattern's variables, never its constructor head) or of a
%% `case` (its keys are data, and bind nothing).
% -spec xae_uses_clauses(any(), xae_str_set(), boolean(), list(any())) -> list(any()).
xae_uses_clauses(Cs, Bnd, Patp, Stk) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> Stk;
        false ->
            xae_uses_clauses(
                al_cdr(Cs),
                Bnd,
                Patp,
                begin
                    C = al_car(Cs),
                    case (not (is_list(C) andalso C =/= [])) of
                        true -> Stk;
                        false ->
                            xae_uses_push(
                                xae_list_tail(C, 1),
                                case al_truthy(Patp) of
                                    true -> xae_sym_set_loop(xae_pat_vars(al_car(C)), Bnd);
                                    false -> Bnd
                                end,
                                Stk
                            )
                    end
                end
            )
    end.

%% The variable positions of a match pattern: every element but a constructor head, which names a data variant.
% -spec xae_pat_vars(any()) -> any().
xae_pat_vars(P) ->
    case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
        true -> xae_list_tail(P, 1);
        false -> [P]
    end.

%% Lowercase names called in head position, as the compiler's `xa-mod-uses-loop` collects them: lexically bound names
%% (parameters, `let` / `bind` / `lambda` / `match` binders) and quoted data never count, while threading steps and
%% the unquoted parts of a quasiquote template do.
% -spec xae_uses_loop(list(any()), xae_str_set()) -> xae_str_set().
xae_uses_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            It = al_car(Stk),
            X = al_car(It),
            Bnd = al_cdr(It),
            Rem = al_cdr(Stk),
            Hn = case (is_list(X) andalso X =/= []) of
                true -> xae_top_head(X);
                false -> ""
            end,
            case (not (is_list(X) andalso X =/= [])) of
                true -> xae_uses_loop(Rem, Acc);
                false -> case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                    true -> xae_uses_loop(Rem, Acc);
                    false -> case (Hn =:= "quasiquote") of
                        true -> xae_uses_loop(xae_uses_unquotes([al_cons(xae_list_nth(X, 1), 0)], Bnd, Rem), Acc);
                        false -> case ((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) of
                            true -> xae_uses_loop(xae_uses_let(X, Hn, Bnd, Rem), Acc);
                            false -> case ((Hn =:= "lambda") orelse (Hn =:= "bind") orelse (Hn =:= "mv-let")) of
                                true -> xae_uses_loop(
                                    xae_uses_push(
                                        xae_list_tail(
                                            X,
                                            case (Hn =:= "lambda") of
                                                true -> 2;
                                                false -> 3
                                            end
                                        ),
                                        xae_sym_set_loop([xae_list_nth(X, 1)], Bnd),
                                        case (Hn =:= "lambda") of
                                            true -> Rem;
                                            false -> xae_uses_push([xae_list_nth(X, 2)], Bnd, Rem)
                                        end
                                    ),
                                    Acc
                                );
                                false -> case ((Hn =:= "match") orelse (Hn =:= "recv-match")) of
                                    true -> xae_uses_loop(
                                        xae_uses_clauses(xae_list_tail(X, 2), Bnd, true, xae_uses_push([xae_list_nth(X, 1)], Bnd, Rem)),
                                        Acc
                                    );
                                    false -> case (Hn =:= "case") of
                                        true -> xae_uses_loop(
                                            xae_uses_clauses(xae_list_tail(X, 2), Bnd, nil, xae_uses_push([xae_list_nth(X, 1)], Bnd, Rem)),
                                            Acc
                                        );
                                        false -> case (Hn =:= "cond") of
                                            true -> xae_uses_loop(xae_uses_cond_clauses(xae_list_tail(X, 1), Bnd, Rem), Acc);
                                            false -> case ((Hn =:= "->>") orelse (Hn =:= "->")) of
                                                true -> xae_uses_loop(xae_uses_steps(xae_list_tail(X, 1), Bnd, Rem), Acc);
                                                false -> H = al_car(X),
                                                Nm = case (is_atom(H) andalso (not (H =:= nil orelse H =:= []))) of
                                                    true -> string:lowercase(al_str(H));
                                                    false -> nil
                                                end,
                                                Acc2 = case ((Nm =:= nil orelse Nm =:= []) orelse maps:is_key(Nm, Bnd)) of
                                                    true -> Acc;
                                                    false -> al_put(Acc, Nm, true)
                                                end,
                                                xae_uses_loop(
                                                    xae_uses_push(
                                                        case (is_list(H) andalso H =/= []) of
                                                            true -> X;
                                                            false -> xae_list_tail(X, 1)
                                                        end,
                                                        Bnd,
                                                        Rem
                                                    ),
                                                    Acc2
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
    end.

%% Pushes a `let` family form: the body sees every binder, while a `let*` initializer sees only the binders before
%% it and a `let` or `par-let` initializer only the outer ones.
% -spec xae_uses_let(any(), string(), xae_str_set(), list(any())) -> list(any()).
xae_uses_let(X, Hn, Bnd, Rem) ->
    Bs = xae_list_nth(X, 1),
    Nb = xae_bind_names(Bs, Bnd),
    xae_uses_let_inits(Bs, (Hn =:= "let*"), Bnd, xae_uses_push(xae_list_tail(X, 2), Nb, Rem)).

%% Pushes each initializer of a binding list under the binders in scope for it.
% -spec xae_uses_let_inits(any(), boolean(), xae_str_set(), list(any())) -> list(any()).
xae_uses_let_inits(Bs, Seq, Bnd, Stk) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Stk;
        false ->
            xae_uses_let_inits(
                al_cdr(Bs),
                Seq,
                case al_truthy(Seq) of
                    true -> xae_bind_one(xae_bind_name(al_car(Bs)), Bnd);
                    false -> Bnd
                end,
                xae_uses_push(xae_list_tail(al_car(Bs), 1), Bnd, Stk)
            )
    end.

%% Pushes vector template elements at the current quote depth rather than interpreting their list spine as syntax.
% -spec xae_uses_qq_elems(any(), integer(), list(any())) -> list(any()).
xae_uses_qq_elems(Xs, Depth, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xae_uses_qq_elems(al_cdr(Xs), Depth, al_cons(al_cons(al_car(Xs), Depth), Stk));
            false -> al_cons(al_cons(Xs, Depth), Stk)
        end
    end.

%% Pushes only live, depth-zero unquotes onto the call-head stack under the surrounding lexical bindings.
% -spec xae_uses_unquotes(list(any()), xae_str_set(), list(any())) -> list(any()).
xae_uses_unquotes(Stk, Bnd, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            It = al_car(Stk),
            X = al_car(It),
            Depth = al_cdr(It),
            Rem = al_cdr(Stk),
            case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                true -> xae_uses_unquotes(xae_mfl_push_vec(X, al_wrap((al_len(X) - 1)), Depth, Rem), Bnd, Acc);
                false -> case (not (is_list(X) andalso X =/= [])) of
                    true -> xae_uses_unquotes(Rem, Bnd, Acc);
                    false -> Hn = xae_top_head(X),
                    Args = al_cdr(X),
                    Unary = ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))),
                    case (Hn =:= "__xa_vec_lit") of
                        true -> xae_uses_unquotes(xae_uses_qq_elems(Args, Depth, Rem), Bnd, Acc);
                        false -> case (al_truthy(Unary) andalso (Hn =:= "quasiquote")) of
                            true -> xae_uses_unquotes(al_cons(al_cons(al_car(Args), al_wrap((Depth + 1))), Rem), Bnd, Acc);
                            false -> case (al_truthy(Unary) andalso ((Hn =:= "unquote") orelse (Hn =:= "unquote-splicing"))) of
                                true -> case (Depth =:= 0) of
                                    true -> xae_uses_unquotes(Rem, Bnd, al_cons(al_cons(al_car(Args), Bnd), Acc));
                                    false -> xae_uses_unquotes(al_cons(al_cons(al_car(Args), al_wrap((Depth - 1))), Rem), Bnd, Acc)
                                end;
                                false -> xae_uses_unquotes([al_cons(al_car(X), Depth) | al_cons(al_cons(Args, Depth), Rem)], Bnd, Acc)
                            end
                        end
                    end
                end
            end
    end.

%% Pushes the steps of a `->>` / `->` chain: a bare symbol step names the function the chain calls.
% -spec xae_uses_steps(any(), xae_str_set(), list(any())) -> list(any()).
xae_uses_steps(Xs, Bnd, Stk) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Stk;
        false ->
            xae_uses_steps(
                al_cdr(Xs),
                Bnd,
                case (is_atom(al_car(Xs)) andalso (not al_null(al_car(Xs)))) of
                    true -> al_cons(al_cons([al_car(Xs)], Bnd), Stk);
                    false -> al_cons(al_cons(al_car(Xs), Bnd), Stk)
                end
            )
    end.

%% Pushes every element of each `cond` clause: a clause is a test plus body forms, never a call.
% -spec xae_uses_cond_clauses(any(), xae_str_set(), list(any())) -> list(any()).
xae_uses_cond_clauses(Cs, Bnd, Stk) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> Stk;
        false ->
            xae_uses_cond_clauses(
                al_cdr(Cs),
                Bnd,
                case al_pairp(al_car(Cs)) of
                    true -> xae_uses_push(al_car(Cs), Bnd, Stk);
                    false -> Stk
                end
            )
    end.

%% Body forms of a definition: the `-> <type>` return annotation and the effect tags after it name types and effects,
%% not calls, so the scanner starts after them.
% -spec xae_def_body(any()) -> any().
xae_def_body(Rest) ->
    case (not (is_list(Rest) andalso Rest =/= [])) of
        true -> nil;
        false -> case (is_atom(al_car(Rest)) andalso (al_str(al_car(Rest)) =:= "->")) of
            true -> xae_def_body(xae_list_tail(Rest, 2));
            false -> case al_truthy(xae_eff_form_p(al_car(Rest))) of
                true -> xae_def_body(al_cdr(Rest));
                false -> Rest
            end
        end
    end.

%% Whether a form is an effect tag (`!io`) or a list of them.
% -spec xae_eff_form_p(any()) -> boolean().
xae_eff_form_p(X) ->
    case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
        true -> xae_bang_name_p(al_str(X));
        false -> case ((is_list(X) andalso X =/= []) andalso is_atom(al_car(X)) andalso (not al_null(al_car(X)))) of
            true -> xae_bang_name_p(al_str(al_car(X)));
            false -> nil
        end
    end.

%% Whether a symbol name starts with `!`.
% -spec xae_bang_name_p(string()) -> boolean().
xae_bang_name_p(S) ->
    ((al_len(S) > 1) andalso (al_sub(S, 0, 1) =:= "!")).

%% Adds the lowercase parameter names of a definition header's parameter list to `bnd`.
% -spec xae_param_names(any(), xae_str_set()) -> xae_str_set().
xae_param_names(Ps, Bnd) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Bnd;
        false ->
            xae_param_names(
                al_cdr(Ps),
                begin
                    P = al_car(Ps),
                    case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                        true -> al_put(Bnd, string:lowercase(al_str(P)), true);
                        false -> case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
                            true -> al_put(Bnd, string:lowercase(al_str(al_car(P))), true);
                            false -> Bnd
                        end
                    end
                end
            )
    end.

%% Call heads of one module-body form (the compiler's `xa-mod-form-uses`): a definition's body under its parameter
%% names, an impl block's methods, a `defmacro` body raw, or a top-level expression.
% -spec xae_form_uses(any(), xae_str_set()) -> xae_str_set().
xae_form_uses(F, Acc) ->
    Hn = xae_top_head(F),
    case ((Hn =:= "import") orelse (Hn =:= "export") orelse (Hn =:= "type")) of
        true -> Acc;
        false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
            true -> xae_uses_loop(xae_uses_specs(xae_list_tail(F, 2), #{}, nil), Acc);
            false -> case (Hn =:= "data") of
                true -> xae_uses_loop(xae_uses_variant_specs(xae_list_tail(F, 2), nil), Acc);
                false -> case (Hn =:= "trait") of
                    true -> xae_trait_uses(xae_list_tail(F, 2), Acc);
                    false -> case ((Hn =:= "defmacro") andalso al_pairp(al_cdr(F))) of
                        true -> xae_sym_set_loop([xae_list_tail(F, 2)], Acc);
                        false -> case (((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) andalso
                            al_pairp(al_cdr(F))) of
                            true -> Bnd = xae_param_names(xae_list_nth(F, 2), #{}),
                            xae_uses_loop(
                                xae_uses_push(xae_def_body(xae_list_tail(F, 3)), Bnd, xae_uses_specs(xae_list_nth(F, 2), Bnd, nil)),
                                Acc
                            );
                            false -> case ((Hn =:= "impl") andalso al_pairp(al_cdr(F))) of
                                true -> xae_mod_impl_uses(xae_list_tail(F, 2), Acc);
                                false -> xae_uses_loop([al_cons(F, #{})], Acc)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Pushes the refinement predicate of each `(name type pred ...)` spec: a predicate is code, a type is not.
% -spec xae_uses_specs(any(), xae_str_set(), list(any())) -> list(any()).
xae_uses_specs(Ps, Bnd, Stk) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Stk;
        false ->
            xae_uses_specs(
                al_cdr(Ps),
                Bnd,
                case al_pairp(al_car(Ps)) of
                    true -> xae_uses_push(xae_list_tail(al_car(Ps), 2), Bnd, Stk);
                    false -> Stk
                end
            )
    end.

%% Pushes the refinement predicates of every variant's fields in a `data` declaration.
% -spec xae_uses_variant_specs(any(), list(any())) -> list(any()).
xae_uses_variant_specs(Vs, Stk) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Stk;
        false ->
            xae_uses_variant_specs(
                al_cdr(Vs),
                case al_pairp(al_car(Vs)) of
                    true -> xae_uses_specs(xae_list_tail(al_car(Vs), 1), #{}, Stk);
                    false -> Stk
                end
            )
    end.

%% Call heads of the default method bodies a trait declaration carries; its signatures declare no calls.
% -spec xae_trait_uses(any(), xae_str_set()) -> xae_str_set().
xae_trait_uses(Ms, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> Acc;
        false ->
            xae_trait_uses(
                al_cdr(Ms),
                case (al_pairp(al_car(Ms)) andalso
                    is_atom(al_car(al_car(Ms))) andalso
                    al_truthy(begin
                        H = string:lowercase(al_str(al_car(al_car(Ms)))),
                        ((H =:= "def") orelse (H =:= "def-") orelse (H =:= "defun") orelse (H =:= "defun-local"))
                    end)) of
                    true -> xae_form_uses(al_car(Ms), Acc);
                    false -> Acc
                end
            )
    end.

%% Call heads of an impl block's method definitions.
% -spec xae_mod_impl_uses(any(), xae_str_set()) -> xae_str_set().
xae_mod_impl_uses(Ms, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> Acc;
        false ->
            xae_mod_impl_uses(
                al_cdr(Ms),
                case al_pairp(al_car(Ms)) of
                    true -> xae_form_uses(al_car(Ms), Acc);
                    false -> Acc
                end
            )
    end.

%% Call heads of a whole module body.
% -spec xae_mod_body_uses(any(), xae_str_set()) -> xae_str_set().
xae_mod_body_uses(Body, Acc) ->
    case (not (is_list(Body) andalso Body =/= [])) of
        true -> Acc;
        false -> xae_mod_body_uses(al_cdr(Body), xae_form_uses(al_car(Body), Acc))
    end.

%% Lowercase method names of the `(trait ...)` forms in a module body, as a set.
% -spec xae_mod_own_trait_methods(any(), xae_str_set()) -> xae_str_set().
xae_mod_own_trait_methods(Body, Acc) ->
    case (not (is_list(Body) andalso Body =/= [])) of
        true -> Acc;
        false ->
            xae_mod_own_trait_methods(
                al_cdr(Body),
                case (xae_top_head(al_car(Body)) =:= "trait") of
                    true -> xae_mod_spec_head_set(xae_list_tail(al_car(Body), 2), nil, Acc);
                    false -> Acc
                end
            )
    end.

%% Method names a trait body declares: a signature names itself by its head, a default method by the name after
%% `def`, while a `:super` keyword and the supertrait spec that follows it name no method at all.
% -spec xae_mod_spec_head_set(any(), boolean(), xae_str_set()) -> xae_str_set().
xae_mod_spec_head_set(Ms, Skip, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> Acc;
        false ->
            X = al_car(Ms),
            Kw = case is_atom(X) of
                true ->
                    case (not (X =:= nil orelse X =:= [])) of true -> xae_kw_name_p(al_str(X)); false -> nil end;
                false -> nil
            end,
            Nm = case (al_truthy(Skip) orelse al_truthy(Kw)) of
                true -> nil;
                false -> xae_trait_elem_name(X)
            end,
            xae_mod_spec_head_set(
                al_cdr(Ms),
                Kw,
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, string:lowercase(al_str(Nm)), true)
                end
            )
    end.

%% Method name of one trait body element, or nil when it declares none.
% -spec xae_trait_elem_name(any()) -> any().
xae_trait_elem_name(X) ->
    case (not (is_list(X) andalso X =/= [])) of
        true -> nil;
        false -> case (not is_atom(al_car(X))) of
            true -> nil;
            false -> case al_truthy(begin
                H = string:lowercase(al_str(al_car(X))),
                ((H =:= "def") orelse (H =:= "def-") orelse (H =:= "defun") orelse (H =:= "defun-local"))
            end) of
                true -> Hdr = xae_list_nth(X, 1),
                case (is_list(Hdr) andalso Hdr =/= []) of
                    true -> al_car(Hdr);
                    false -> Hdr
                end;
                false -> case (string_find(al_str(al_car(X)), "/", 0) >= 0) of
                    true -> nil;
                    false -> al_car(X)
                end
            end
        end
    end.

%% Whether a symbol name is a keyword (`:super`).
% -spec xae_kw_name_p(string()) -> boolean().
xae_kw_name_p(S) ->
    ((al_len(S) > 1) andalso (al_sub(S, 0, 1) =:= ":")).

%% Adds each name of `ks` the body calls to `acc` as `name -> "<what> in module <mname>"`, skipping its own trait
%% methods (`own`); `pfx` is nil for the body's own definitions and macros or the module an import binds `ks` from.
% -spec xae_mod_scope_binds(xae_str_list(), xae_str_set(), xae_str_set(), any(), string(), xae_str_map()) -> xae_str_map().
xae_mod_scope_binds(Ks, Own, Uses, Pfx, Mname, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xae_mod_scope_binds(
                al_cdr(Ks),
                Own,
                Uses,
                Pfx,
                Mname,
                case (maps:is_key(al_car(Ks), Own) orelse (not maps:is_key(al_car(Ks), Uses))) of
                    true -> Acc;
                    false ->
                        al_put(Acc, al_car(Ks), (case (Pfx =:= nil orelse Pfx =:= []) of
                    true -> ("the definition of " ++ al_car(Ks));
                    false -> ("imported " ++ Pfx ++ "/" ++ al_car(Ks))
                end ++ " in module " ++ Mname))
                end
            )
    end.

%% Adds the names each unqualified `(import ...)` clause of a module body binds and calls (`:only` names, or every
%% export when there is neither `:as` nor `:only`) to `acc` through `xae-mod-scope-binds`.
% -spec xae_mod_import_binds(any(), #{string() => list()}, xae_str_set(), string(), xae_str_map()) -> xae_str_map().
xae_mod_import_binds(Body, Modmap, Uses, Mname, Acc) ->
    case (not (is_list(Body) andalso Body =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Body),
            Tname = case ((xae_top_head(F) =:= "import") andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(al_cdr(F))) andalso
                (not al_null(al_car(al_cdr(F))))) of
                true -> string:lowercase(al_str(al_car(al_cdr(F))));
                false -> nil
            end,
            Mrec = case (Tname =:= nil orelse Tname =:= []) of
                true -> nil;
                false -> maps:get(Tname, Modmap, nil)
            end,
            Opts = case (Mrec =:= nil orelse Mrec =:= []) of
                true -> nil;
                false -> xae_mod_parse_imp_opts(al_cdr(al_cdr(F)), Tname, al_at(Mrec, 0), nil, #{}, nil)
            end,
            Ks = case ((Opts =:= nil orelse Opts =:= []) orelse (not al_null(al_at(Opts, 0)))) of
                true -> nil;
                false ->
                    maps:keys(case al_truthy(al_at(Opts, 2)) of
    true -> al_at(Opts, 1);
    false -> al_at(Mrec, 0)
end)
            end,
            xae_mod_import_binds(
                al_cdr(Body),
                Modmap,
                Uses,
                Mname,
                xae_mod_scope_binds(Ks, #{}, Uses, Tname, Mname, Acc)
            )
    end.

%% Every unqualified name the `(module ...)` bodies of `forms` bind and call, merged into one map
%% `name -> "<what> in module <m>"` for the trait-method capture checks.
% -spec xae_mod_scope_binds_all(any(), #{string() => list()}, xae_str_map()) -> xae_str_map().
xae_mod_scope_binds_all(Forms, Modmap, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            Mname = case ((xae_top_head(F) =:= "module") andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(al_cdr(F))) andalso
                (not al_null(al_car(al_cdr(F))))) of
                true -> string:lowercase(al_str(al_car(al_cdr(F))));
                false -> nil
            end,
            Mrec = case (Mname =:= nil orelse Mname =:= []) of
                true -> nil;
                false -> maps:get(Mname, Modmap, nil)
            end,
            Body = case (Mrec =:= nil orelse Mrec =:= []) of
                true -> nil;
                false -> al_cdr(al_cdr(F))
            end,
            Uses = case (Mrec =:= nil orelse Mrec =:= []) of
                true -> #{};
                false -> xae_mod_body_uses(Body, #{})
            end,
            xae_mod_scope_binds_all(
                al_cdr(Forms),
                Modmap,
                case (Mrec =:= nil orelse Mrec =:= []) of
                    true -> Acc;
                    false ->
                        xae_mod_import_binds(
                            Body,
                            Modmap,
                            Uses,
                            Mname,
                            xae_mod_scope_binds(
                                maps:keys(al_at(Mrec, 1)),
                                xae_mod_own_trait_methods(Body, #{}),
                                Uses,
                                nil,
                                Mname,
                                Acc
                            )
                        )
                end
            )
    end.

%% First `(method . trait)` of the top-level traits of `forms` whose method name is a key of `binds`, or nil.
% -spec xae_mod_trait_bind_hit(any(), xae_str_map()) -> any().
xae_mod_trait_bind_hit(Forms, Binds) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false ->
            F = xae_unwrap_mod_top(al_car(Forms)),
            Hit = case ((xae_top_head(F) =:= "trait") andalso
                al_pairp(al_cdr(F)) andalso
                al_pairp(al_car(al_cdr(F))) andalso
                is_atom(al_car(al_car(al_cdr(F))))) of
                true ->
                    xae_trait_macro_hit_ms(
                        al_cdr(al_cdr(F)),
                        string:lowercase(al_str(al_car(al_car(al_cdr(F))))),
                        Binds
                    );
                false -> nil
            end,
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xae_mod_trait_bind_hit(al_cdr(Forms), Binds);
                false -> Hit
            end
    end.

%% Rejects any top-level trait of `forms`, written or emitted by a macro wave, whose method name a module-scope
%% binding of `binds` takes and calls.
% -spec xae_mod_chk_scope_binds(any(), xae_str_map()) -> boolean().
xae_mod_chk_scope_binds(Forms, Binds) ->
    case (al_len(Binds) =:= 0) of
        true -> true;
        false ->
            Hit = xae_mod_trait_bind_hit(Forms, Binds),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> true;
                false -> xae_raise(("Trait error: method " ++ al_car(Hit) ++ " of trait " ++ al_cdr(Hit) ++ " collides with " ++ maps:get(al_car(Hit), Binds, nil)))
            end
    end.

%% The private `(name . owning-module)` a lowercase name resolves to in `privmap`, or nil: an impl helper is as private
%% as the trait it implements and a `<mod>/<fn>__xat_<suffix>` specialization as `<mod>/<fn>` (`xa-mod-priv-hit`).
% -spec xae_mod_priv_hit(string(), xae_str_map()) -> any().
xae_mod_priv_hit(Low, Privmap) ->
    Pmod = maps:get(Low, Privmap, nil),
    case (not (Pmod =:= nil orelse Pmod =:= [])) of
        true -> al_cons(Low, Pmod);
        false ->
            Tr = xae_xat_helper_trait(Low),
            Cut = case (Tr =:= nil orelse Tr =:= []) of
                true -> xae_xat_rfind(Low, "__xat_");
                false -> -1
            end,
            case (not (Tr =:= nil orelse Tr =:= [])) of
                true -> case (string_find(Tr, "/", 0) >= 0) of
                    true -> xae_mod_priv_hit(Tr, Privmap);
                    false -> nil
                end;
                false -> case ((Cut > 0) andalso (string_find(Low, "/", 0) >= 0)) of
                    true -> xae_mod_priv_hit(al_sub(Low, 0, Cut), Privmap);
                    false -> nil
                end
            end
    end.

%% Pre-macro privacy audit checking that no form (including defmacro bodies) references another module's private symbols.
xae_mod_chk_all_privs_pre(Forms, Privmap) ->
    case ((al_len(Privmap) =:= 0) orelse (Forms =:= nil orelse Forms =:= [])) of
        true -> true;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "__xa_mod_top") andalso
                        al_pairp(al_cdr(F)) andalso
                        al_pairp(al_cdr(al_cdr(F))) andalso
                        al_null(al_cdr(al_cdr(al_cdr(F))))) of
                        true -> xae_mod_chk_priv_stk([al_nth(2, F)], Privmap, al_car(al_cdr(F))),
                        xae_mod_chk_all_privs_pre(al_cdr(Forms), Privmap);
                        false -> case (((Hn =:= "def") orelse
                                (Hn =:= "defun") orelse
                                (Hn =:= "def-") orelse
                                (Hn =:= "defun-local") orelse
                                (Hn =:= "defmacro")) andalso
                            al_pairp(al_cdr(F)) andalso
                            (not al_null(xae_def_hdr_name(al_car(al_cdr(F)))))) of
                            true -> Chk = case al_pairp(al_car(al_cdr(F))) of
                                true -> al_cons(al_cdr(al_car(al_cdr(F))), al_cdr(al_cdr(F)));
                                false -> al_cdr(al_cdr(F))
                            end,
                            xae_mod_chk_priv_stk(
                                [Chk],
                                Privmap,
                                xae_mod_priv_of_fn(al_str(xae_def_hdr_name(al_car(al_cdr(F)))))
                            ),
                            xae_mod_chk_all_privs_pre(al_cdr(Forms), Privmap);
                            false -> case (((Hn =:= "struct") orelse (Hn =:= "defstruct") orelse (Hn =:= "data") orelse (Hn =:= "type")) andalso
                                al_pairp(al_cdr(F)) andalso
                                (not al_null(xae_def_hdr_name(al_car(al_cdr(F)))))) of
                                true -> xae_mod_chk_priv_stk(
                                    [al_cdr(al_cdr(F))],
                                    Privmap,
                                    xae_mod_priv_of_fn(al_str(xae_def_hdr_name(al_car(al_cdr(F)))))
                                ),
                                xae_mod_chk_all_privs_pre(al_cdr(Forms), Privmap);
                                false -> case (Hn =:= "export") of
                                    true -> xae_mod_chk_export_priv(al_cdr(F), Privmap),
                                    xae_mod_chk_all_privs_pre(al_cdr(Forms), Privmap);
                                    false -> xae_mod_chk_priv_stk([F], Privmap, nil),
                                    xae_mod_chk_all_privs_pre(al_cdr(Forms), Privmap)
                                end
                            end
                        end
                    end;
                false ->
                    xae_mod_chk_priv_stk([F], Privmap, nil),
                    xae_mod_chk_all_privs_pre(al_cdr(Forms), Privmap)
            end
    end.

%% Rejects a top-level `trait` (a macro-generated one included) whose name an unqualified top-level import binds,
%% exactly as module flattening rejects a written one (the compiler's `xa-umac-chk-trait-names`).
% -spec xae_trait_chk_unqual_names(any(), any()) -> boolean().
xae_trait_chk_unqual_names(Forms, Unqual) ->
    case ((not (is_list(Forms) andalso Forms =/= [])) orelse (al_len(Unqual) =:= 0)) of
        true -> true;
        false ->
            F = xae_unwrap_mod_top(al_car(Forms)),
            Tn = case ((xae_top_head(F) =:= "trait") andalso
                al_pairp(al_cdr(F)) andalso
                al_pairp(al_car(al_cdr(F))) andalso
                is_atom(al_car(al_car(al_cdr(F)))) andalso
                (not al_null(al_car(al_car(al_cdr(F)))))) of
                true -> string:lowercase(al_str(al_car(al_car(al_cdr(F)))));
                false -> nil
            end,
            Hit = case (Tn =:= nil orelse Tn =:= []) of
                true -> nil;
                false -> maps:get(Tn, Unqual, nil)
            end,
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xae_trait_chk_unqual_names(al_cdr(Forms), Unqual);
                false -> xae_raise(("Module error: top-level definition of " ++ Tn ++ " conflicts with imported " ++ al_cdr(Hit)))
            end
    end.

%% Extracts the owning module prefix from a qualified function name, or nil for top-level definitions.
% -spec xae_mod_priv_of_fn(string()) -> any().
xae_mod_priv_of_fn(Fnm) ->
    Low = string:lowercase(Fnm),
    Sl = xae_mod_last_slash(Low, 0, -1),
    case (Sl < 0) of
        true -> nil;
        false -> al_sub(Low, 0, Sl)
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

