% [Alien pure view (erlang) | 52 fns, 0 structs | 2 effectful]
-module(alien_mod).
-export([xal_sym_set_loop/2, xal_vec_onto/3, xal_form_head/1, xal_head2_p/3, xal_list_tail/2, xal_list_nth/2, xal_bind_names/2, xal_bind_name/1, xal_bind_one/2, xal_uses_push/3, xal_uses_clauses/4, xal_pat_vars/1, xal_uses_loop/2, xal_uses_let/4, xal_uses_let_inits/4, xal_uses_qq_elems/3, xal_uses_unquotes/3, xal_uses_steps/3, xal_uses_cond_clauses/3, xal_def_body/1, xal_eff_form_p/1, xal_bang_name_p/1, xal_param_names/2, xal_form_uses/2, xal_uses_specs/3, xal_uses_variant_specs/2, xal_trait_uses/2, xal_impl_uses/2, xal_mod_body_uses/2, xal_mod_own_methods/2, xal_spec_heads/3, xal_trait_elem_name/1, xal_kw_name_p/1, xal_mod_local_names/2, xal_decl_name/1, xal_decl_sym/1, xal_named_def/2, xal_struct_names/3, xal_field_names/3, xal_data_names/3, xal_variant_names/2, xal_variant_fields/3, xal_scope_owner_map/4, xal_unit_scope_owners/4, xal_put_scope_owners/6, xal_import_names_loop/3, xal_src_unqual_import_names/2, xal_import_owner_map/4, xal_put_owner/3, xal_xme_source_p/1, xal_xme_call_fn/2, xal_merge_owner_keys/3]).

%% Lowercase symbols of a work list of forms (vectors included) added to `acc`.
% -spec xal_sym_set_loop(list(any()), xal_strset()) -> xal_strset().
xal_sym_set_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> xal_sym_set_loop(
                    Rem,
                    case (X =:= nil orelse X =:= []) of
                        true -> Acc;
                        false -> al_put(Acc, string:lowercase(al_str(X)), true)
                    end
                );
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xal_sym_set_loop([al_car(X) | al_cons(al_cdr(X), Rem)], Acc);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xal_sym_set_loop(xal_vec_onto(X, al_wrap((al_len(X) - 1)), Rem), Acc);
                        false -> xal_sym_set_loop(Rem, Acc)
                    end
                end
            end
    end.

%% Elements `0..i` of vector `v` prepended in order onto `rem`.
% -spec xal_vec_onto(list(), integer(), list(any())) -> list(any()).
xal_vec_onto(V, I, Rem) ->
    case (I < 0) of
        true -> Rem;
        false -> xal_vec_onto(V, al_wrap((I - 1)), al_cons(al_at(V, I), Rem))
    end.

%% Lowercase head name of a symbol-headed form, or "".
% -spec xal_form_head(any()) -> string().
xal_form_head(F) ->
    case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F)))) of
        true -> string:lowercase(al_str(al_car(F)));
        false -> ""
    end.

%% True when `hn` is one of the two names.
% -spec xal_head2_p(string(), string(), string()) -> boolean().
xal_head2_p(Hn, A, B) ->
    ((Hn =:= A) orelse (Hn =:= B)).

%% Tail of `x` after `n` elements, or nil when the structure runs out (improper lists included).
% -spec xal_list_tail(any(), integer()) -> any().
xal_list_tail(X, N) ->
    case (not (is_list(X) andalso X =/= [])) of
        true -> nil;
        false -> case (N =< 0) of
            true -> X;
            false -> xal_list_tail(al_cdr(X), al_wrap((N - 1)))
        end
    end.

%% Element `n` of `x`, or nil when `x` is shorter or improper.
% -spec xal_list_nth(any(), integer()) -> any().
xal_list_nth(X, N) ->
    Tl = xal_list_tail(X, N),
    case (is_list(Tl) andalso Tl =/= []) of
        true -> al_car(Tl);
        false -> nil
    end.

%% Adds the lowercase names a `let`-style binding list binds to `bnd`, typed binders `((name T) init)` included.
% -spec xal_bind_names(any(), xal_strset()) -> xal_strset().
xal_bind_names(Bs, Bnd) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Bnd;
        false -> xal_bind_names(al_cdr(Bs), xal_bind_one(xal_bind_name(al_car(Bs)), Bnd))
    end.

%% The name one binding pair binds, plain `(name init)` or typed `((name T) init)`, or nil.
% -spec xal_bind_name(any()) -> any().
xal_bind_name(B) ->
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
% -spec xal_bind_one(any(), xal_strset()) -> xal_strset().
xal_bind_one(Nm, Bnd) ->
    case (Nm =:= nil orelse Nm =:= []) of
        true -> Bnd;
        false -> al_put(Bnd, string:lowercase(al_str(Nm)), true)
    end.

%% Pushes each element of `xs` onto the call-head work stack under binder set `bnd`.
% -spec xal_uses_push(any(), xal_strset(), list(any())) -> list(any()).
xal_uses_push(Xs, Bnd, Stk) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Stk;
        false -> xal_uses_push(al_cdr(Xs), Bnd, al_cons(al_cons(al_car(Xs), Bnd), Stk))
    end.

%% Pushes each clause body of a `match` (`patp`: under the pattern's variables, never its constructor head) or of a
%% `case` (its keys are data, and bind nothing).
% -spec xal_uses_clauses(any(), xal_strset(), boolean(), list(any())) -> list(any()).
xal_uses_clauses(Cs, Bnd, Patp, Stk) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> Stk;
        false ->
            xal_uses_clauses(
                al_cdr(Cs),
                Bnd,
                Patp,
                begin
                    C = al_car(Cs),
                    case (not (is_list(C) andalso C =/= [])) of
                        true -> Stk;
                        false ->
                            xal_uses_push(
                                xal_list_tail(C, 1),
                                case al_truthy(Patp) of
                                    true -> xal_sym_set_loop(xal_pat_vars(al_car(C)), Bnd);
                                    false -> Bnd
                                end,
                                Stk
                            )
                    end
                end
            )
    end.

%% The variable positions of a match pattern: every element but a constructor head, which names a data variant.
% -spec xal_pat_vars(any()) -> any().
xal_pat_vars(P) ->
    case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
        true -> xal_list_tail(P, 1);
        false -> [P]
    end.

%% Lowercase names called in head position, as the compiler's `xa-mod-uses-loop` collects them: lexically bound names
%% (parameters, `let` / `bind` / `lambda` / `match` binders) and quoted data never count, while threading steps and
%% the unquoted parts of a quasiquote template do.
% -spec xal_uses_loop(list(any()), xal_strset()) -> xal_strset().
xal_uses_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            It = al_car(Stk),
            X = al_car(It),
            Bnd = al_cdr(It),
            Rem = al_cdr(Stk),
            Hn = case (is_list(X) andalso X =/= []) of
                true -> xal_form_head(X);
                false -> ""
            end,
            case (not (is_list(X) andalso X =/= [])) of
                true -> xal_uses_loop(Rem, Acc);
                false -> case al_truthy(xal_head2_p(Hn, "quote", "__xa_vec_lit")) of
                    true -> xal_uses_loop(Rem, Acc);
                    false -> case (Hn =:= "quasiquote") of
                        true -> xal_uses_loop(xal_uses_unquotes([al_cons(xal_list_nth(X, 1), 0)], Bnd, Rem), Acc);
                        false -> case (al_truthy(xal_head2_p(Hn, "let", "let*")) orelse (Hn =:= "par-let")) of
                            true -> xal_uses_loop(xal_uses_let(X, Hn, Bnd, Rem), Acc);
                            false -> case (al_truthy(xal_head2_p(Hn, "lambda", "bind")) orelse (Hn =:= "mv-let")) of
                                true -> xal_uses_loop(
                                    xal_uses_push(
                                        xal_list_tail(
                                            X,
                                            case (Hn =:= "lambda") of
                                                true -> 2;
                                                false -> 3
                                            end
                                        ),
                                        xal_sym_set_loop([xal_list_nth(X, 1)], Bnd),
                                        case (Hn =:= "lambda") of
                                            true -> Rem;
                                            false -> xal_uses_push([xal_list_nth(X, 2)], Bnd, Rem)
                                        end
                                    ),
                                    Acc
                                );
                                false -> case al_truthy(xal_head2_p(Hn, "match", "recv-match")) of
                                    true -> xal_uses_loop(
                                        xal_uses_clauses(xal_list_tail(X, 2), Bnd, true, xal_uses_push([xal_list_nth(X, 1)], Bnd, Rem)),
                                        Acc
                                    );
                                    false -> case (Hn =:= "case") of
                                        true -> xal_uses_loop(
                                            xal_uses_clauses(xal_list_tail(X, 2), Bnd, nil, xal_uses_push([xal_list_nth(X, 1)], Bnd, Rem)),
                                            Acc
                                        );
                                        false -> case (Hn =:= "cond") of
                                            true -> xal_uses_loop(xal_uses_cond_clauses(xal_list_tail(X, 1), Bnd, Rem), Acc);
                                            false -> case al_truthy(xal_head2_p(Hn, "->>", "->")) of
                                                true -> xal_uses_loop(xal_uses_steps(xal_list_tail(X, 1), Bnd, Rem), Acc);
                                                false -> H = al_car(X),
                                                Nm = case (is_atom(H) andalso (not (H =:= nil orelse H =:= []))) of
                                                    true -> string:lowercase(al_str(H));
                                                    false -> nil
                                                end,
                                                Acc2 = case ((Nm =:= nil orelse Nm =:= []) orelse maps:is_key(Nm, Bnd)) of
                                                    true -> Acc;
                                                    false -> al_put(Acc, Nm, true)
                                                end,
                                                xal_uses_loop(
                                                    xal_uses_push(
                                                        case (is_list(H) andalso H =/= []) of
                                                            true -> X;
                                                            false -> xal_list_tail(X, 1)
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
% -spec xal_uses_let(any(), string(), xal_strset(), list(any())) -> list(any()).
xal_uses_let(X, Hn, Bnd, Rem) ->
    Bs = xal_list_nth(X, 1),
    Nb = xal_bind_names(Bs, Bnd),
    xal_uses_let_inits(Bs, (Hn =:= "let*"), Bnd, xal_uses_push(xal_list_tail(X, 2), Nb, Rem)).

%% Pushes each initializer of a binding list under the binders in scope for it.
% -spec xal_uses_let_inits(any(), boolean(), xal_strset(), list(any())) -> list(any()).
xal_uses_let_inits(Bs, Seq, Bnd, Stk) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Stk;
        false ->
            xal_uses_let_inits(
                al_cdr(Bs),
                Seq,
                case al_truthy(Seq) of
                    true -> xal_bind_one(xal_bind_name(al_car(Bs)), Bnd);
                    false -> Bnd
                end,
                xal_uses_push(xal_list_tail(al_car(Bs), 1), Bnd, Stk)
            )
    end.

%% Pushes vector template elements at the current quote depth rather than interpreting their list spine as syntax.
% -spec xal_uses_qq_elems(any(), integer(), list(any())) -> list(any()).
xal_uses_qq_elems(Xs, Depth, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xal_uses_qq_elems(al_cdr(Xs), Depth, al_cons(al_cons(al_car(Xs), Depth), Stk));
            false -> al_cons(al_cons(Xs, Depth), Stk)
        end
    end.

%% Pushes only live, depth-zero unquotes onto the call-head stack under the surrounding lexical bindings.
% -spec xal_uses_unquotes(list(any()), xal_strset(), list(any())) -> list(any()).
xal_uses_unquotes(Stk, Bnd, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            It = al_car(Stk),
            X = al_car(It),
            Depth = al_cdr(It),
            Rem = al_cdr(Stk),
            case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                true -> xal_uses_unquotes(
                    xal_uses_qq_elems(xal_vec_onto(X, al_wrap((al_len(X) - 1)), nil), Depth, Rem),
                    Bnd,
                    Acc
                );
                false -> case (not (is_list(X) andalso X =/= [])) of
                    true -> xal_uses_unquotes(Rem, Bnd, Acc);
                    false -> Hn = xal_form_head(X),
                    Args = al_cdr(X),
                    Unary = ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))),
                    case (Hn =:= "__xa_vec_lit") of
                        true -> xal_uses_unquotes(xal_uses_qq_elems(Args, Depth, Rem), Bnd, Acc);
                        false -> case (al_truthy(Unary) andalso (Hn =:= "quasiquote")) of
                            true -> xal_uses_unquotes(al_cons(al_cons(al_car(Args), al_wrap((Depth + 1))), Rem), Bnd, Acc);
                            false -> case (al_truthy(Unary) andalso al_truthy(xal_head2_p(Hn, "unquote", "unquote-splicing"))) of
                                true -> case (Depth =:= 0) of
                                    true -> xal_uses_unquotes(Rem, Bnd, al_cons(al_cons(al_car(Args), Bnd), Acc));
                                    false -> xal_uses_unquotes(al_cons(al_cons(al_car(Args), al_wrap((Depth - 1))), Rem), Bnd, Acc)
                                end;
                                false -> xal_uses_unquotes([al_cons(al_car(X), Depth) | al_cons(al_cons(Args, Depth), Rem)], Bnd, Acc)
                            end
                        end
                    end
                end
            end
    end.

%% Pushes the steps of a `->>` / `->` chain: a bare symbol step names the function the chain calls.
% -spec xal_uses_steps(any(), xal_strset(), list(any())) -> list(any()).
xal_uses_steps(Xs, Bnd, Stk) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Stk;
        false ->
            xal_uses_steps(
                al_cdr(Xs),
                Bnd,
                case (is_atom(al_car(Xs)) andalso (not al_null(al_car(Xs)))) of
                    true -> al_cons(al_cons([al_car(Xs)], Bnd), Stk);
                    false -> al_cons(al_cons(al_car(Xs), Bnd), Stk)
                end
            )
    end.

%% Pushes every element of each `cond` clause: a clause is a test plus body forms, never a call.
% -spec xal_uses_cond_clauses(any(), xal_strset(), list(any())) -> list(any()).
xal_uses_cond_clauses(Cs, Bnd, Stk) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> Stk;
        false ->
            xal_uses_cond_clauses(
                al_cdr(Cs),
                Bnd,
                case al_pairp(al_car(Cs)) of
                    true -> xal_uses_push(al_car(Cs), Bnd, Stk);
                    false -> Stk
                end
            )
    end.

%% Body forms of a definition: the `-> <type>` return annotation and the effect tags after it name types and effects,
%% not calls, so the scanner starts after them.
% -spec xal_def_body(any()) -> any().
xal_def_body(Rest) ->
    case (not (is_list(Rest) andalso Rest =/= [])) of
        true -> nil;
        false -> case (is_atom(al_car(Rest)) andalso (al_str(al_car(Rest)) =:= "->")) of
            true -> xal_def_body(xal_list_tail(Rest, 2));
            false -> case al_truthy(xal_eff_form_p(al_car(Rest))) of
                true -> xal_def_body(al_cdr(Rest));
                false -> Rest
            end
        end
    end.

%% Whether a form is an effect tag (`!io`) or a list of them.
% -spec xal_eff_form_p(any()) -> boolean().
xal_eff_form_p(X) ->
    case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
        true -> xal_bang_name_p(al_str(X));
        false -> case ((is_list(X) andalso X =/= []) andalso is_atom(al_car(X)) andalso (not al_null(al_car(X)))) of
            true -> xal_bang_name_p(al_str(al_car(X)));
            false -> nil
        end
    end.

%% Whether a symbol name starts with `!`.
% -spec xal_bang_name_p(string()) -> boolean().
xal_bang_name_p(S) ->
    ((al_len(S) > 1) andalso (al_sub(S, 0, 1) =:= "!")).

%% Adds the lowercase parameter names of a definition header's parameter list to `bnd`.
% -spec xal_param_names(any(), xal_strset()) -> xal_strset().
xal_param_names(Ps, Bnd) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Bnd;
        false ->
            xal_param_names(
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

%% Call heads of one module-body form (see the compiler's `xa-mod-form-uses`): a definition's body under its
%% parameter names, an impl block's methods, a `defmacro` body raw, or a top-level expression.
% -spec xal_form_uses(any(), xal_strset()) -> xal_strset().
xal_form_uses(F, Acc) ->
    Hn = xal_form_head(F),
    case (al_truthy(xal_head2_p(Hn, "import", "export")) orelse (Hn =:= "type")) of
        true -> Acc;
        false -> case al_truthy(xal_head2_p(Hn, "struct", "defstruct")) of
            true -> xal_uses_loop(xal_uses_specs(xal_list_tail(F, 2), #{}, nil), Acc);
            false -> case (Hn =:= "data") of
                true -> xal_uses_loop(xal_uses_variant_specs(xal_list_tail(F, 2), nil), Acc);
                false -> case (Hn =:= "trait") of
                    true -> xal_trait_uses(xal_list_tail(F, 2), Acc);
                    false -> case ((Hn =:= "defmacro") andalso al_pairp(al_cdr(F))) of
                        true -> xal_sym_set_loop([xal_list_tail(F, 2)], Acc);
                        false -> case ((al_truthy(xal_head2_p(Hn, "def", "def-")) orelse
                                al_truthy(xal_head2_p(Hn, "defun", "defun-local"))) andalso
                            al_pairp(al_cdr(F))) of
                            true -> Bnd = xal_param_names(xal_list_nth(F, 2), #{}),
                            xal_uses_loop(
                                xal_uses_push(xal_def_body(xal_list_tail(F, 3)), Bnd, xal_uses_specs(xal_list_nth(F, 2), Bnd, nil)),
                                Acc
                            );
                            false -> case ((Hn =:= "impl") andalso al_pairp(al_cdr(F))) of
                                true -> xal_impl_uses(xal_list_tail(F, 2), Acc);
                                false -> xal_uses_loop([al_cons(F, #{})], Acc)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Pushes the refinement predicate of each `(name type pred ...)` spec: a predicate is code, a type is not.
% -spec xal_uses_specs(any(), xal_strset(), list(any())) -> list(any()).
xal_uses_specs(Ps, Bnd, Stk) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Stk;
        false ->
            xal_uses_specs(
                al_cdr(Ps),
                Bnd,
                case al_pairp(al_car(Ps)) of
                    true -> xal_uses_push(xal_list_tail(al_car(Ps), 2), Bnd, Stk);
                    false -> Stk
                end
            )
    end.

%% Pushes the refinement predicates of every variant's fields in a `data` declaration.
% -spec xal_uses_variant_specs(any(), list(any())) -> list(any()).
xal_uses_variant_specs(Vs, Stk) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Stk;
        false ->
            xal_uses_variant_specs(
                al_cdr(Vs),
                case al_pairp(al_car(Vs)) of
                    true -> xal_uses_specs(xal_list_tail(al_car(Vs), 1), #{}, Stk);
                    false -> Stk
                end
            )
    end.

%% Call heads of the default method bodies a trait declaration carries; its signatures declare no calls.
% -spec xal_trait_uses(any(), xal_strset()) -> xal_strset().
xal_trait_uses(Ms, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> Acc;
        false ->
            xal_trait_uses(
                al_cdr(Ms),
                case (al_pairp(al_car(Ms)) andalso
                    is_atom(al_car(al_car(Ms))) andalso
                    al_truthy(begin
                        H = string:lowercase(al_str(al_car(al_car(Ms)))),
                        case xal_head2_p(H, "def", "def-") of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xal_head2_p(H, "defun", "defun-local")
                        end
                    end)) of
                    true -> xal_form_uses(al_car(Ms), Acc);
                    false -> Acc
                end
            )
    end.

%% Call heads of an impl block's method definitions.
% -spec xal_impl_uses(any(), xal_strset()) -> xal_strset().
xal_impl_uses(Ms, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> Acc;
        false ->
            xal_impl_uses(
                al_cdr(Ms),
                case al_pairp(al_car(Ms)) of
                    true -> xal_form_uses(al_car(Ms), Acc);
                    false -> Acc
                end
            )
    end.

%% Call heads of a whole module body.
% -spec xal_mod_body_uses(any(), xal_strset()) -> xal_strset().
xal_mod_body_uses(Body, Acc) ->
    case (not (is_list(Body) andalso Body =/= [])) of
        true -> Acc;
        false -> xal_mod_body_uses(al_cdr(Body), xal_form_uses(al_car(Body), Acc))
    end.

%% Lowercase method names of the `(trait ...)` forms of a module body.
% -spec xal_mod_own_methods(any(), xal_strset()) -> xal_strset().
xal_mod_own_methods(Body, Acc) ->
    case (not (is_list(Body) andalso Body =/= [])) of
        true -> Acc;
        false ->
            xal_mod_own_methods(
                al_cdr(Body),
                case (xal_form_head(al_car(Body)) =:= "trait") of
                    true -> xal_sym_set_loop(xal_spec_heads(xal_list_tail(al_car(Body), 2), nil, nil), Acc);
                    false -> Acc
                end
            )
    end.

%% Method names a trait body declares: a signature names itself by its head, a default method by the name after
%% `def`, while a `:super` keyword and the supertrait spec that follows it name no method at all.
% -spec xal_spec_heads(any(), boolean(), list(any())) -> list(any()).
xal_spec_heads(Ms, Skip, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> Acc;
        false ->
            X = al_car(Ms),
            Kw = case is_atom(X) of
                true ->
                    case (not (X =:= nil orelse X =:= [])) of true -> xal_kw_name_p(al_str(X)); false -> nil end;
                false -> nil
            end,
            Nm = case (al_truthy(Skip) orelse al_truthy(Kw)) of
                true -> nil;
                false -> xal_trait_elem_name(X)
            end,
            xal_spec_heads(
                al_cdr(Ms),
                Kw,
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> Acc;
                    false -> al_cons(Nm, Acc)
                end
            )
    end.

%% Method name of one trait body element, or nil when it declares none.
% -spec xal_trait_elem_name(any()) -> any().
xal_trait_elem_name(X) ->
    case (not (is_list(X) andalso X =/= [])) of
        true -> nil;
        false -> case (not is_atom(al_car(X))) of
            true -> nil;
            false -> case al_truthy(begin
                H = string:lowercase(al_str(al_car(X))),
                case xal_head2_p(H, "def", "def-") of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xal_head2_p(H, "defun", "defun-local")
                end
            end) of
                true -> Hdr = xal_list_nth(X, 1),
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
% -spec xal_kw_name_p(string()) -> boolean().
xal_kw_name_p(S) ->
    ((al_len(S) > 1) andalso (al_sub(S, 0, 1) =:= ":")).

%% `(name . description)` of each definition, macro, struct, data or type a module body declares, generated struct
%% and ADT helpers included (`make-<s>`, `<s>-p`, `<s>-<field>`, `<s>-with-<field>`, variant constructors and their
%% accessors), matching the compiler's `xa-mod-scan-body` names.
% -spec xal_mod_local_names(any(), list(any())) -> list(any()).
xal_mod_local_names(Body, Acc) ->
    case (not (is_list(Body) andalso Body =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Body),
            Hn = xal_form_head(F),
            xal_mod_local_names(
                al_cdr(Body),
                case ((al_truthy(xal_head2_p(Hn, "def", "def-")) orelse
                        al_truthy(xal_head2_p(Hn, "defun", "defun-local")) orelse
                        (Hn =:= "defmacro")) andalso
                    al_pairp(al_cdr(F))) of
                    true -> xal_named_def(
                        case al_pairp(al_car(al_cdr(F))) of
                            true -> al_car(al_car(al_cdr(F)));
                            false -> al_car(al_cdr(F))
                        end,
                        Acc
                    );
                    false -> case (al_truthy(xal_head2_p(Hn, "struct", "defstruct")) andalso al_pairp(al_cdr(F))) of
                        true -> xal_struct_names(xal_decl_name(al_car(al_cdr(F))), xal_list_tail(F, 2), Acc);
                        false -> case ((Hn =:= "data") andalso al_pairp(al_cdr(F))) of
                            true -> xal_data_names(xal_decl_name(al_car(al_cdr(F))), xal_list_tail(F, 2), Acc);
                            false -> case ((Hn =:= "type") andalso al_pairp(al_cdr(F))) of
                                true -> xal_named_def(xal_decl_sym(al_car(al_cdr(F))), Acc);
                                false -> Acc
                            end
                        end
                    end
                end
            )
    end.

%% Lowercase name of a `struct` / `data` / `type` header, which may carry type parameters.
% -spec xal_decl_name(any()) -> string().
xal_decl_name(Hdr) ->
    S = xal_decl_sym(Hdr),
    case is_atom(S) of
        true -> string:lowercase(al_str(S));
        false -> ""
    end.

%% Head symbol of a declaration header, plain or parameterized.
xal_decl_sym(Hdr) ->
    case ((is_list(Hdr) andalso Hdr =/= []) andalso is_atom(al_car(Hdr))) of
        true -> al_car(Hdr);
        false -> Hdr
    end.

%% Records one declared name with its description, skipping anything that is not a symbol.
% -spec xal_named_def(any(), list(any())) -> list(any()).
xal_named_def(S, Acc) ->
    case ((not is_atom(S)) orelse (S =:= nil orelse S =:= [])) of
        true -> Acc;
        false ->
            Nm = string:lowercase(al_str(S)),
            al_cons(al_cons(Nm, ("the definition of " ++ Nm)), Acc)
    end.

%% Records a struct's own name plus every helper its expansion generates.
% -spec xal_struct_names(string(), any(), list(any())) -> list(any()).
xal_struct_names(Nm, Fields, Acc) ->
    case (al_len(Nm) =:= 0) of
        true -> Acc;
        false ->
            xal_field_names(
                Nm,
                Fields,
                [al_cons(Nm, ("the definition of " ++ Nm)) | [al_cons(("make-" ++ Nm), ("the definition of make-" ++ Nm)) | al_cons(al_cons((Nm ++ "-p"), ("the definition of " ++ (Nm ++ "-p"))), Acc)]]
            )
    end.

%% Records the accessor and updater of each struct field.
% -spec xal_field_names(string(), any(), list(any())) -> list(any()).
xal_field_names(Nm, Fields, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> Acc;
        false ->
            xal_field_names(
                Nm,
                al_cdr(Fields),
                begin
                    Fn = xal_decl_name(al_car(Fields)),
                    case (al_len(Fn) =:= 0) of
                        true -> Acc;
                        false -> [al_cons((Nm ++ ("-" ++ Fn)), ("the definition of " ++ (Nm ++ ("-" ++ Fn)))) | al_cons(al_cons((Nm ++ ("-with-" ++ Fn)), ("the definition of " ++ (Nm ++ ("-with-" ++ Fn)))), Acc)]
                    end
                end
            )
    end.

%% Records an ADT's own name, its predicate and every variant constructor, predicate and field accessor.
% -spec xal_data_names(string(), any(), list(any())) -> list(any()).
xal_data_names(Nm, Vars, Acc) ->
    case (al_len(Nm) =:= 0) of
        true -> Acc;
        false ->
            xal_variant_names(
                Vars,
                [al_cons(Nm, ("the definition of " ++ Nm)) | al_cons(al_cons((Nm ++ "-p"), ("the definition of " ++ (Nm ++ "-p"))), Acc)]
            )
    end.

%% Records one ADT variant's constructor, predicate and field accessors.
% -spec xal_variant_names(any(), list(any())) -> list(any()).
xal_variant_names(Vars, Acc) ->
    case (not (is_list(Vars) andalso Vars =/= [])) of
        true -> Acc;
        false ->
            xal_variant_names(
                al_cdr(Vars),
                begin
                    Vn = case al_pairp(al_car(Vars)) of
                        true -> xal_decl_name(al_car(al_car(Vars)));
                        false -> xal_decl_name(al_car(Vars))
                    end,
                    case (al_len(Vn) =:= 0) of
                        true -> Acc;
                        false ->
                            xal_variant_fields(
                                Vn,
                                xal_list_tail(al_car(Vars), 1),
                                [al_cons(Vn, ("the definition of " ++ Vn)) | al_cons(al_cons((Vn ++ "-p"), ("the definition of " ++ (Vn ++ "-p"))), Acc)]
                            )
                    end
                end
            )
    end.

%% Records the accessor of each ADT variant field; a variant has no `-with-` updater, unlike a struct field.
% -spec xal_variant_fields(string(), any(), list(any())) -> list(any()).
xal_variant_fields(Nm, Fields, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> Acc;
        false ->
            xal_variant_fields(
                Nm,
                al_cdr(Fields),
                begin
                    Fn = xal_decl_name(al_car(Fields)),
                    case (al_len(Fn) =:= 0) of
                        true -> Acc;
                        false -> al_cons(al_cons((Nm ++ ("-" ++ Fn)), ("the definition of " ++ (Nm ++ ("-" ++ Fn)))), Acc)
                    end
                end
            )
    end.

%% Owner map of module-scope captures across all unit sources: each name a `(module ...)` body binds unqualified (an
%% import, a definition or a macro, not its own trait methods) and also uses, as `name -> (unit . description)`, so a
%% top-level trait method of any unit named like it is rejected as the compiler's `xa-mod-chk-scope-traits` rejects it
%% within one unit. Read only when some unit declares a trait.
% !caps: !fs-ro
% -spec xal_scope_owner_map(xal_strlist(), #{string() => xal_strlist()}, integer(), #{string() => any()}) -> any().
xal_scope_owner_map(Paths, ModExps, I, Acc) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> Acc;
        false ->
            Src = read_file(al_car(Paths)),
            N = case is_list(Src) of
                true -> al_len(Src);
                false -> 0
            end,
            R = case ((N > 0) andalso (string_find(string:lowercase(Src), "module", 0) >= 0)) of
                true -> al_try_parse_lisp(al_sub(Src, xal_skip_shebang(Src, N), N));
                false -> nil
            end,
            xal_scope_owner_map(
                al_cdr(Paths),
                ModExps,
                al_wrap((I + 1)),
                case ((not (R =:= nil orelse R =:= [])) andalso (al_at(R, 0) =:= ok)) of
                    true -> xal_unit_scope_owners(al_at(R, 1), ModExps, I, Acc);
                    false -> Acc
                end
            )
    end.

%% Adds the module-scope bindings of each `(module ...)` form of one parsed unit to `acc` (see `xal-scope-owner-map`).
% -spec xal_unit_scope_owners(list(any()), #{string() => xal_strlist()}, integer(), #{string() => any()}) -> #{string() => any()}.
xal_unit_scope_owners(Forms, ModExps, I, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            xal_unit_scope_owners(
                al_cdr(Forms),
                ModExps,
                I,
                case ((xal_form_head(F) =:= "module") andalso
                    al_pairp(al_cdr(F)) andalso
                    is_atom(al_car(al_cdr(F))) andalso
                    (not al_null(al_car(al_cdr(F))))) of
                    true ->
                        Body = al_cdr(al_cdr(F)),
                        xal_put_scope_owners(
                            xal_mod_import_names(Body, ModExps, xal_mod_local_names(Body, nil)),
                            xal_mod_body_uses(Body, #{}),
                            xal_mod_own_methods(Body, #{}),
                            string:lowercase(al_str(al_car(al_cdr(F)))),
                            I,
                            Acc
                        );
                    false -> Acc
                end
            )
    end.

%% Records `name -> (unit . "<description> in module <m>")` for every binding of `binds` the module body uses and
%% that is not one of its own trait methods.
% -spec xal_put_scope_owners(list(any()), xal_strset(), xal_strset(), string(), integer(), #{string() => any()}) -> #{string() => any()}.
xal_put_scope_owners(Binds, Uses, Own, Mname, I, Acc) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> Acc;
        false ->
            xal_put_scope_owners(
                al_cdr(Binds),
                Uses,
                Own,
                Mname,
                I,
                begin
                    Nm = al_car(al_car(Binds)),
                    case (maps:is_key(Nm, Uses) andalso (not maps:is_key(Nm, Own))) of
                        true -> al_put(Acc, Nm, al_cons(I, (al_cdr(al_car(Binds)) ++ " in module " ++ Mname)));
                        false -> Acc
                    end
                end
            )
    end.

%% Collects unqualified names bound by top-level `(import ...)` forms using `mod-exps`.
% -spec xal_import_names_loop(list(any()), #{string() => xal_strlist()}, xal_strlist()) -> xal_strlist().
xal_import_names_loop(Forms, ModExps, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (not al_null(al_car(F))) andalso
                (string:lowercase(al_str(al_car(F))) =:= "import") andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(al_cdr(F))) andalso
                (not al_null(al_car(al_cdr(F))))) of
                true ->
                    Tname = string:lowercase(al_str(al_car(al_cdr(F)))),
                    Op = xal_import_opts(al_cdr(al_cdr(F)), nil, nil, nil),
                    HasAs = al_car(Op),
                    HasOnly = al_car(al_cdr(Op)),
                    OnlySyms = al_cdr(al_cdr(Op)),
                    case al_truthy(HasAs) of
                        true -> xal_import_names_loop(al_cdr(Forms), ModExps, Acc);
                        false -> case al_truthy(HasOnly) of
                            true -> xal_import_names_loop(al_cdr(Forms), ModExps, xal_sym_names_lower(OnlySyms, Acc));
                            false -> xal_import_names_loop(
                                al_cdr(Forms),
                                ModExps,
                                xal_str_prepend(al_map_get_or(ModExps, Tname, nil), Acc)
                            )
                        end
                    end;
                false -> xal_import_names_loop(al_cdr(Forms), ModExps, Acc)
            end
    end.

%% Unqualified imported names of one unit source (handles uppercase `IMPORT` and `|...|`-escaped spellings).
% -spec xal_src_unqual_import_names(string(), #{string() => xal_strlist()}) -> xal_strlist().
xal_src_unqual_import_names(Src, ModExps) ->
    case (not ((bytes_find_byte(Src, 0, 124) >= 0) orelse
        (string_find(string:lowercase(Src), "import", 0) >= 0))) of
        true -> nil;
        false ->
            N = al_len(Src),
            R = al_try_parse_lisp(al_sub(Src, xal_skip_shebang(Src, N), N)),
            case (al_at(R, 0) =:= ok) of
                true -> xal_import_names_loop(al_at(R, 1), ModExps, nil);
                false -> nil
            end
    end.

%% Owner map of unqualified top-level imported names across all unit sources. Read only when some unit declares a trait.
% !caps: !fs-ro
% -spec xal_import_owner_map(xal_strlist(), #{string() => xal_strlist()}, integer(), #{string() => integer()}) -> any().
xal_import_owner_map(Paths, ModExps, I, Acc) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> Acc;
        false ->
            Src = read_file(al_car(Paths)),
            xal_import_owner_map(
                al_cdr(Paths),
                ModExps,
                al_wrap((I + 1)),
                case is_list(Src) of
                    true -> xal_put_owner(xal_src_unqual_import_names(Src, ModExps), I, Acc);
                    false -> Acc
                end
            )
    end.

%% Records unit `i` as the owner of every name in `names`.
% -spec xal_put_owner(xal_strlist(), integer(), #{string() => integer()}) -> #{string() => integer()}.
xal_put_owner(Names, I, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> xal_put_owner(al_cdr(Names), I, al_put(Acc, al_car(Names), I))
    end.

%% Whether a unit's effective source is an authenticated `.xme` macro expansion rather than a user source file: only
%% those carry the compiler's module privacy record, and only their compile and interface entry points read one.
% -spec xal_xme_source_p(string()) -> boolean().
xal_xme_source_p(Path) ->
    N = al_len(Path),
    case (N > 4) of true -> string_eq_at(Path, al_wrap((N - 4)), ".xme"); false -> nil end.

%% The `-xme` entry name for an authenticated macro expansion, or `fn` unchanged for a user source file.
% -spec xal_xme_call_fn(string(), string()) -> string().
xal_xme_call_fn(Fn, Path) ->
    case al_truthy(xal_xme_source_p(Path)) of
        true -> (Fn ++ "-xme");
        false -> Fn
    end.

%% Copies `(name -> unit-idx)` entries for `ks` from `src` into `dst`.
% -spec xal_merge_owner_keys(xal_strlist(), #{string() => integer()}, #{string() => integer()}) -> #{string() => integer()}.
xal_merge_owner_keys(Ks, Src, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false -> xal_merge_owner_keys(al_cdr(Ks), Src, al_put(Dst, al_car(Ks), maps:get(al_car(Ks), Src, nil)))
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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

al_try_parse_lisp(S) when is_list(S) -> alien_rt:try_parse_lisp(S);
al_try_parse_lisp(_) -> erlang:error(badarg).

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

