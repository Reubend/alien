% [Alien pure view (erlang) | 158 fns, 0 structs | 17 effectful]
-module(alien_mod).
-export([xa_mod_own_trait_methods/2, xa_mod_spec_heads/3, xa_mod_trait_elem_name/1, xa_mod_kw_name_p/1, xa_list_tail_safe/2, xa_list_nth_safe/2, xa_mod_uses_bind_names/2, xa_mod_uses_bind_name/1, xa_mod_uses_bind_one/2, xa_mod_uses_pat_names/2, xa_mod_pat_rec_fields/3, xa_mod_pat_bind_loop/2, xa_mod_clause_pat_bind_avl/2, xa_mod_uses_push/3, xa_mod_uses_clauses/5, xa_mod_uses_some/4, xa_mod_uses_ifmatch/4, xa_mod_uses_loop/2, xa_mod_uses_let/4, xa_mod_uses_let_inits/4, xa_mod_uses_steps/3, xa_mod_uses_cond_clauses/3, xa_mod_def_body/1, xa_mod_eff_form_p/1, xa_mod_bang_name_p/1, xa_mod_uses_param_names/2, xa_mod_form_uses/2, xa_mod_uses_specs/3, xa_mod_uses_variant_specs/2, xa_mod_trait_uses/2, xa_mod_impl_uses/2, xa_mod_body_uses/2, xa_mod_scope_binds/6, xa_mod_import_binds/5, xa_mod_scope_binds_all/3, xa_mod_scope_bind_map/2, xa_mod_chk_scope_traits/3, xa_umac_chk_scope_traits/2, xa_mod_trait_forms/2, xa_mod_unit_privmap/3, xa_mod_priv_union/3, xa_mod_privmeta_src_ex/3, xa_mod_priv_alist/3, xa_mod_has_privmeta_p/1, xa_mod_xao_xme_meta/1, xa_mod_xao_privmeta/1, xa_mod_xao_privmeta_loop/5, xa_mod_priv_from_src/2, xa_mod_priv_put_alist/2, xa_mpp_split/2, xa_mpp_no_mods_p/1, xa_mpp_keep_defs/4, xa_mpp_hdrs/3, xa_mpp_drop_syms/3, xa_mpp_expand_body/1, xa_mpp_module/2, xa_mpp_modules/3, xa_mpp_imports/2, xa_mpp_drop/2, xa_mpp_source/2, xa_mod_priv_hit/2, xa_xif_pub_trait_metas/4, xa_expand_program_source/1, xa_expand_program_source_cacheable/1, xa_expand_program_source_mode/2, xa_mod_flat_drops_privacy_p/2, xa_mod_priv_owners/3, xa_mod_flat_decl_p/2, xa_mod_decl_owner_p/2, xa_mod_nocache_marker/0, xa_mod_priv_fail/3, xa_expand_program_pm/2, xa_expand_program_if/2, xa_umac_chk_trait_names/2, xa_compile_xao_a64_xme/3, xa_compile_xao7_a64_xme/3, xa_compile_xao_air_x64_xme/3, xa_compile_xao7_air_x64_xme/3, xa_xao_iface_with_xme/2, xa_xao_iface_xme/1, xa_xme_vec_aliases/1, xa_xme_vec_p/1, xa_xme_vec_elems/1, xa_xme_raw_elems/3, xa_xme_alias_find/3, xa_xme_alias_scan/4, xa_xme_alias_index/3, xa_xme_restore_aliases/2, xa_xme_restore_kids/2, xa_xme_restore_loop/5, xa_xao_expand_unit_xme/3, xa_esq_find/3, xa_esq_plen/2, xa_esq_key/1, xa_esq_vec_p/1, xa_esq_note/2, xa_esq_loop/2, xa_mod_chk_priv_uniq/5, xa_obj_emit_x64_freestanding/10, xa_obj_build_a64_freestanding_ir/9]).

%% Lowercase method names of the `(trait ...)` forms in a module body, as an AVL set.
xa_mod_own_trait_methods(Body, Acc) ->
    case al_null((is_list(Body) andalso Body =/= [])) of
        true -> Acc;
        false ->
            xa_mod_own_trait_methods(
                al_cdr(Body),
                case (xa_mpm_head(al_car(Body)) =:= "trait") of
                    true -> xa_mpm_put_syms(xa_mod_spec_heads(xa_list_tail_safe(al_car(Body), 2), nil, nil), Acc);
                    false -> Acc
                end
            )
    end.

%% Method names a trait body declares: a signature names itself by its head, a default method by the name after
%% `def`, while a `:super` keyword and the supertrait spec that follows it name no method at all.
xa_mod_spec_heads(Ms, Skip, Acc) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> Acc;
        false ->
            X = al_car(Ms),
            Kw = case is_atom(X) of
                true ->
                    case (not (X =:= nil orelse X =:= [])) of true -> xa_mod_kw_name_p(al_str(X)); false -> nil end;
                false -> nil
            end,
            Nm = case (al_truthy(Skip) orelse al_truthy(Kw)) of
                true -> nil;
                false -> xa_mod_trait_elem_name(X)
            end,
            xa_mod_spec_heads(
                al_cdr(Ms),
                Kw,
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> Acc;
                    false -> al_cons(Nm, Acc)
                end
            )
    end.

%% Method name of one trait body element, or nil when it declares none.
xa_mod_trait_elem_name(X) ->
    case al_null((is_list(X) andalso X =/= [])) of
        true -> nil;
        false -> case al_null(is_atom(al_car(X))) of
            true -> nil;
            false -> case al_truthy(xa_str_in(string:lowercase(al_str(al_car(X))), "def", "def-", "defun", "defun-local")) of
                true -> xa_def_hdr_name(xa_list_nth_safe(X, 1));
                false -> case (string_find(al_str(al_car(X)), "/", 0) >= 0) of
                    true -> nil;
                    false -> al_car(X)
                end
            end
        end
    end.

%% Whether a symbol name is a keyword (`:super`).
xa_mod_kw_name_p(S) ->
    ((al_len(S) > 1) andalso (al_sub(S, 0, 1) =:= ":")).

%% Tail of `x` after `n` elements, or nil when the structure runs out (improper lists included).
xa_list_tail_safe(X, N) ->
    case al_null((is_list(X) andalso X =/= [])) of
        true -> nil;
        false -> case (N =< 0) of
            true -> X;
            false -> xa_list_tail_safe(al_cdr(X), (N - 1))
        end
    end.

%% Element `n` of `x`, or nil when `x` is shorter or improper.
xa_list_nth_safe(X, N) ->
    Tl = xa_list_tail_safe(X, N),
    case (is_list(Tl) andalso Tl =/= []) of
        true -> al_car(Tl);
        false -> nil
    end.

%% Adds the lowercase names a `let`-style binding list binds to `bnd`, typed binders `((name T) init)` included.
xa_mod_uses_bind_names(Bs, Bnd) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> Bnd;
        false -> xa_mod_uses_bind_names(al_cdr(Bs), xa_mod_uses_bind_one(xa_mod_uses_bind_name(al_car(Bs)), Bnd))
    end.

%% The name one binding pair binds, plain `(name init)` or typed `((name T) init)`, or nil.
xa_mod_uses_bind_name(B) ->
    case al_null((is_list(B) andalso B =/= [])) of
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
xa_mod_uses_bind_one(Nm, Bnd) ->
    case (Nm =:= nil orelse Nm =:= []) of
        true -> Bnd;
        false -> xa_avl_put(string:lowercase(al_str(Nm)), true, Bnd)
    end.

%% Adds every lowercase symbol of a parameter list to `bnd`.
xa_mod_uses_pat_names(Stk, Bnd) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Bnd;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
                true -> xa_mod_uses_pat_names(Rem, xa_avl_put(string:lowercase(al_str(X)), true, Bnd));
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_mod_uses_pat_names([al_car(X) | al_cons(al_cdr(X), Rem)], Bnd);
                    false -> xa_mod_uses_pat_names(Rem, Bnd)
                end
            end
    end.

%% Queues sub-patterns and adds record pun binders from record pattern field items `fs` without throwing on malformed input.
xa_mod_pat_rec_fields(Fs, Stk, Bnd) ->
    case al_null((is_list(Fs) andalso Fs =/= [])) of
        true -> al_cons(Stk, Bnd);
        false ->
            It = al_car(Fs),
            N = case ((is_list(It) andalso It =/= []) andalso al_truthy(xa_proper_list_p(It))) of
                true -> xa_list_len(It);
                false -> 0
            end,
            case (N =:= 1) of
                true -> Ks = xa_rec_kw_name(al_car(It)),
                case (Ks =:= nil orelse Ks =:= []) of
                    true -> xa_mod_pat_rec_fields(al_cdr(Fs), Stk, Bnd);
                    false ->
                        Nm = string:lowercase(al_sub(Ks, 1, al_len(Ks))),
                        xa_mod_pat_rec_fields(
                            al_cdr(Fs),
                            Stk,
                            case al_truthy(xa_str_in(Nm, "_", "nil", "t")) of
                                true -> Bnd;
                                false -> xa_avl_put(Nm, true, Bnd)
                            end
                        )
                end;
                false -> case (N =:= 2) of
                    true -> xa_mod_pat_rec_fields(al_cdr(Fs), al_cons(al_nth(1, It), Stk), Bnd);
                    false -> case ((N =:= 3) orelse (N =:= 4)) of
                        true -> xa_mod_pat_rec_fields(al_cdr(Fs), al_cons(al_nth(2, It), Stk), Bnd);
                        false -> xa_mod_pat_rec_fields(al_cdr(Fs), Stk, Bnd)
                    end
                end
            end
    end.

%% Explicit-stack walk extracting every lowercase binder name of pattern worklist `stk` into AVL set `bnd`
%% (handling `record` puns/defaults, `(: p T)` type patterns, and skipping `quote`, `__xa_vec_lit`, and `_`/`nil`/`t`).
xa_mod_pat_bind_loop(Stk, Bnd) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Bnd;
        false ->
            P = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((P =:= nil orelse P =:= []) orelse (P =:= true) orelse is_number(P) orelse is_list(P)) of
                true -> xa_mod_pat_bind_loop(Rem, Bnd);
                false -> case is_atom(P) of
                    true -> Sn = string:lowercase(al_str(P)),
                    xa_mod_pat_bind_loop(
                        Rem,
                        case al_truthy(xa_str_in(Sn, "_", "nil", "t")) of
                            true -> Bnd;
                            false -> xa_avl_put(Sn, true, Bnd)
                        end
                    );
                    false -> case (is_list(P) andalso P =/= []) of
                        true -> Hn = case (is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
                            true -> string:lowercase(al_str(al_car(P)));
                            false -> ""
                        end,
                        case al_truthy(xa_str_in(Hn, "quote", "__xa_vec_lit")) of
                            true -> xa_mod_pat_bind_loop(Rem, Bnd);
                            false -> case (Hn =:= ":") of
                                true -> xa_mod_pat_bind_loop(
                                    case al_pairp(al_cdr(P)) of
                                        true -> al_cons(al_nth(1, P), Rem);
                                        false -> Rem
                                    end,
                                    Bnd
                                );
                                false -> case (Hn =:= "record") of
                                    true -> Pr = xa_mod_pat_rec_fields(al_cdr(P), Rem, Bnd),
                                    xa_mod_pat_bind_loop(al_car(Pr), al_cdr(Pr));
                                    false -> xa_mod_pat_bind_loop(xa_mod_push_any(al_cdr(P), Rem), Bnd)
                                end
                            end
                        end;
                        false -> xa_mod_pat_bind_loop(Rem, Bnd)
                    end
                end
            end
    end.

%% Adds the binder names of one match clause pattern `pat` to `bnd` (bare top-level `else` catch-all binds nothing).
xa_mod_clause_pat_bind_avl(Pat, Bnd) ->
    case (is_atom(Pat) andalso
        (not (Pat =:= nil orelse Pat =:= [])) andalso
        (string:lowercase(al_str(Pat)) =:= "else")) of
        true -> Bnd;
        false -> xa_mod_pat_bind_loop([Pat], Bnd)
    end.

%% Pushes each element of `xs` onto the call-head work stack under binder set `bnd`.
xa_mod_uses_push(Xs, Bnd, Stk) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> Stk;
        false -> xa_mod_uses_push(al_cdr(Xs), Bnd, al_cons(al_cons(al_car(Xs), Bnd), Stk))
    end.

%% Pushes each clause body of a `match` / `recv-match` (`patp`: under the pattern's variables, with `(:after ms)`
%% timeouts when `isrecv` and record defaults scanned under outer `bnd`) or of a `case` (keys are data).
xa_mod_uses_clauses(Cs, Bnd, Patp, Isrecv, Stk) ->
    case al_null((is_list(Cs) andalso Cs =/= [])) of
        true -> Stk;
        false ->
            xa_mod_uses_clauses(
                al_cdr(Cs),
                Bnd,
                Patp,
                Isrecv,
                begin
                    C = al_car(Cs),
                    case al_null((is_list(C) andalso C =/= [])) of
                        true -> Stk;
                        false -> case (al_truthy(Isrecv) andalso
                            al_pairp(al_car(C)) andalso
                            is_atom(al_car(al_car(C))) andalso
                            (string:lowercase(al_str(al_car(al_car(C)))) =:= ":after") andalso
                            al_pairp(al_cdr(al_car(C)))) of
                            true -> xa_mod_uses_push(xa_list_tail_safe(C, 1), Bnd, al_cons(al_cons(al_nth(1, al_car(C)), Bnd), Stk));
                            false -> xa_mod_uses_push(
                                xa_list_tail_safe(C, 1),
                                case al_truthy(Patp) of
                                    true -> xa_mod_clause_pat_bind_avl(al_car(C), Bnd);
                                    false -> Bnd
                                end,
                                case al_truthy(Patp) of
                                    true -> xa_mod_uses_push(xa_mpat_dflt_exprs(al_car(C)), Bnd, Stk);
                                    false -> Stk
                                end
                            )
                        end
                    end
                end
            )
    end.

%% Pushes `if-some` / `when-some` sequential initializers, then-branch (under new binders), and optional else (outer `bnd`).
xa_mod_uses_some(X, Hn, Bnd, Rem) ->
    Spec = xa_list_nth_safe(X, 1),
    Bs = case ((is_list(Spec) andalso Spec =/= []) andalso is_atom(al_car(Spec))) of
        true -> [Spec];
        false -> Spec
    end,
    Nb = xa_mod_uses_bind_names(Bs, Bnd),
    Rest = xa_list_tail_safe(X, 2),
    S0 = case (Hn =:= "if-some") of
        true ->
            S1 = case ((is_list(Rest) andalso Rest =/= []) andalso al_pairp(al_cdr(Rest))) of
                true -> al_cons(al_cons(al_nth(1, Rest), Bnd), Rem);
                false -> Rem
            end,
            case (is_list(Rest) andalso Rest =/= []) of
                true -> al_cons(al_cons(al_car(Rest), Nb), S1);
                false -> S1
            end;
        false -> xa_mod_uses_push(Rest, Nb, Rem)
    end,
    xa_mod_uses_let_inits(Bs, true, Bnd, S0).

%% Pushes `if-match` / `when-match` scrutinee, record defaults, then/body (under pattern binders), and optional else (outer `bnd`).
xa_mod_uses_ifmatch(X, Hn, Bnd, Rem) ->
    Pat = xa_list_nth_safe(X, 1),
    Scr = xa_list_nth_safe(X, 2),
    Rest = xa_list_tail_safe(X, 3),
    Nb = xa_mod_pat_bind_loop([Pat], Bnd),
    S0 = case (Hn =:= "if-match") of
        true ->
            S1 = case ((is_list(Rest) andalso Rest =/= []) andalso al_pairp(al_cdr(Rest))) of
                true -> al_cons(al_cons(al_nth(1, Rest), Bnd), Rem);
                false -> Rem
            end,
            case (is_list(Rest) andalso Rest =/= []) of
                true -> al_cons(al_cons(al_car(Rest), Nb), S1);
                false -> S1
            end;
        false -> xa_mod_uses_push(Rest, Nb, Rem)
    end,
    al_cons(al_cons(Scr, Bnd), xa_mod_uses_push(xa_mpat_dflt_exprs(Pat), Bnd, S0)).

%% Lowercase names called in head position by the work stack's expressions, as an AVL set. Lexically bound names
%% (parameters, `let` / `bind` / `lambda` / `match` / `if-some` / `if-match` binders) and quoted data never count:
%% only a call of a free name can be captured by a module-scope binding of that name. Threading steps (`->>`, `->`)
%% name functions in argument position, and `quasiquote` templates are code wherever they unquote, so both are scanned.
xa_mod_uses_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            It = al_car(Stk),
            X = al_car(It),
            Bnd = al_cdr(It),
            Rem = al_cdr(Stk),
            Hn = case (is_list(X) andalso X =/= []) of
                true -> xa_mpm_head(X);
                false -> ""
            end,
            case al_null((is_list(X) andalso X =/= [])) of
                true -> xa_mod_uses_loop(Rem, Acc);
                false -> case al_truthy(xa_str_in(Hn, "quote", "__xa_vec_lit")) of
                    true -> xa_mod_uses_loop(Rem, Acc);
                    false -> case (Hn =:= "quasiquote") of
                        true -> xa_mod_uses_loop(
                            xa_mod_uses_push(xa_chk_push_qq_unq_raw([al_cons(xa_list_nth_safe(X, 1), 0)], nil), Bnd, Rem),
                            Acc
                        );
                        false -> case al_truthy(xa_str_in(Hn, "let", "let*", "par-let")) of
                            true -> xa_mod_uses_loop(xa_mod_uses_let(X, Hn, Bnd, Rem), Acc);
                            false -> case al_truthy(xa_str_in(Hn, "lambda", "bind", "mv-let")) of
                                true -> xa_mod_uses_loop(
                                    xa_mod_uses_push(
                                        xa_list_tail_safe(
                                            X,
                                            case (Hn =:= "lambda") of
                                                true -> 2;
                                                false -> 3
                                            end
                                        ),
                                        xa_mod_uses_pat_names([xa_list_nth_safe(X, 1)], Bnd),
                                        case (Hn =:= "lambda") of
                                            true -> Rem;
                                            false -> xa_mod_uses_push([xa_list_nth_safe(X, 2)], Bnd, Rem)
                                        end
                                    ),
                                    Acc
                                );
                                false -> case (Hn =:= "match") of
                                    true -> xa_mod_uses_loop(
                                        xa_mod_uses_clauses(
                                            xa_list_tail_safe(X, 2),
                                            Bnd,
                                            true,
                                            nil,
                                            xa_mod_uses_push([xa_list_nth_safe(X, 1)], Bnd, Rem)
                                        ),
                                        Acc
                                    );
                                    false -> case (Hn =:= "recv-match") of
                                        true -> xa_mod_uses_loop(xa_mod_uses_clauses(xa_list_tail_safe(X, 1), Bnd, true, true, Rem), Acc);
                                        false -> case al_truthy(xa_str_in(Hn, "if-some", "when-some")) of
                                            true -> xa_mod_uses_loop(xa_mod_uses_some(X, Hn, Bnd, Rem), Acc);
                                            false -> case al_truthy(xa_str_in(Hn, "if-match", "when-match")) of
                                                true -> xa_mod_uses_loop(xa_mod_uses_ifmatch(X, Hn, Bnd, Rem), Acc);
                                                false -> case (Hn =:= "case") of
                                                    true -> xa_mod_uses_loop(
                                                        xa_mod_uses_clauses(
                                                            xa_list_tail_safe(X, 2),
                                                            Bnd,
                                                            nil,
                                                            nil,
                                                            xa_mod_uses_push([xa_list_nth_safe(X, 1)], Bnd, Rem)
                                                        ),
                                                        Acc
                                                    );
                                                    false -> case (Hn =:= "cond") of
                                                        true -> xa_mod_uses_loop(xa_mod_uses_cond_clauses(xa_list_tail_safe(X, 1), Bnd, Rem), Acc);
                                                        false -> case al_truthy(xa_str_in(Hn, "->>", "->")) of
                                                            true -> xa_mod_uses_loop(xa_mod_uses_steps(xa_list_tail_safe(X, 1), Bnd, Rem), Acc);
                                                            false -> H = al_car(X),
                                                            Nm = case (is_atom(H) andalso (not (H =:= nil orelse H =:= []))) of
                                                                true -> string:lowercase(al_str(H));
                                                                false -> nil
                                                            end,
                                                            Acc2 = case ((Nm =:= nil orelse Nm =:= []) orelse (not al_null(xa_sb_has_p(Nm, Bnd)))) of
                                                                true -> Acc;
                                                                false -> xa_avl_put(Nm, true, Acc)
                                                            end,
                                                            xa_mod_uses_loop(
                                                                xa_mod_uses_push(
                                                                    case (is_list(H) andalso H =/= []) of
                                                                        true -> X;
                                                                        false -> xa_list_tail_safe(X, 1)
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
                    end
                end
            end
    end.

%% Pushes a `let` family form: the body sees every binder, while a `let*` initializer sees only the binders before
%% it and a `let` or `par-let` initializer only the outer ones.
xa_mod_uses_let(X, Hn, Bnd, Rem) ->
    Bs = xa_list_nth_safe(X, 1),
    Nb = xa_mod_uses_bind_names(Bs, Bnd),
    xa_mod_uses_let_inits(Bs, (Hn =:= "let*"), Bnd, xa_mod_uses_push(xa_list_tail_safe(X, 2), Nb, Rem)).

%% Pushes each initializer of a binding list under the binders in scope for it.
xa_mod_uses_let_inits(Bs, Seq, Bnd, Stk) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> Stk;
        false ->
            xa_mod_uses_let_inits(
                al_cdr(Bs),
                Seq,
                case al_truthy(Seq) of
                    true -> xa_mod_uses_bind_one(xa_mod_uses_bind_name(al_car(Bs)), Bnd);
                    false -> Bnd
                end,
                xa_mod_uses_push(xa_list_tail_safe(al_car(Bs), 1), Bnd, Stk)
            )
    end.

%% Pushes the steps of a `->>` / `->` chain: a bare symbol step names the function the chain calls.
xa_mod_uses_steps(Xs, Bnd, Stk) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> Stk;
        false ->
            xa_mod_uses_steps(
                al_cdr(Xs),
                Bnd,
                case (is_atom(al_car(Xs)) andalso (not al_null(al_car(Xs)))) of
                    true -> al_cons(al_cons([al_car(Xs)], Bnd), Stk);
                    false -> al_cons(al_cons(al_car(Xs), Bnd), Stk)
                end
            )
    end.

%% Pushes every element of each `cond` clause: a clause is a test plus body forms, never a call.
xa_mod_uses_cond_clauses(Cs, Bnd, Stk) ->
    case al_null((is_list(Cs) andalso Cs =/= [])) of
        true -> Stk;
        false ->
            xa_mod_uses_cond_clauses(
                al_cdr(Cs),
                Bnd,
                case al_pairp(al_car(Cs)) of
                    true -> xa_mod_uses_push(al_car(Cs), Bnd, Stk);
                    false -> Stk
                end
            )
    end.

%% Body forms of a definition: the `-> <type>` return annotation and the effect tags that follow it name types and
%% effects, not calls, so the scanner starts after them.
xa_mod_def_body(Rest) ->
    case al_null((is_list(Rest) andalso Rest =/= [])) of
        true -> nil;
        false -> case (is_atom(al_car(Rest)) andalso (al_str(al_car(Rest)) =:= "->")) of
            true -> xa_mod_def_body(xa_list_tail_safe(Rest, 2));
            false -> case al_truthy(xa_mod_eff_form_p(al_car(Rest))) of
                true -> xa_mod_def_body(al_cdr(Rest));
                false -> Rest
            end
        end
    end.

%% Whether a form is an effect tag (`!io`) or a list of them.
xa_mod_eff_form_p(X) ->
    case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
        true -> xa_mod_bang_name_p(al_str(X));
        false -> case ((is_list(X) andalso X =/= []) andalso is_atom(al_car(X)) andalso (not al_null(al_car(X)))) of
            true -> xa_mod_bang_name_p(al_str(al_car(X)));
            false -> nil
        end
    end.

%% Whether a symbol name starts with `!`.
xa_mod_bang_name_p(S) ->
    ((al_len(S) > 1) andalso (al_sub(S, 0, 1) =:= "!")).

%% Adds the lowercase parameter names of a definition header's parameter list to `bnd`.
xa_mod_uses_param_names(Ps, Bnd) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> Bnd;
        false ->
            xa_mod_uses_param_names(
                al_cdr(Ps),
                begin
                    P = al_car(Ps),
                    case (is_atom(P) andalso (not (P =:= nil orelse P =:= []))) of
                        true -> xa_avl_put(string:lowercase(al_str(P)), true, Bnd);
                        false -> case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
                            true -> xa_avl_put(string:lowercase(al_str(al_car(P))), true, Bnd);
                            false -> Bnd
                        end
                    end
                end
            )
    end.

%% Call heads of one module-body form: a definition's body under its parameter names, an impl block's methods, or a
%% top-level expression. A `defmacro` body is walked raw (every symbol of a template can become a call head), and
%% declarations and `import` / `export` clauses name nothing the body calls.
xa_mod_form_uses(F, Acc) ->
    Hn = xa_mpm_head(F),
    case al_truthy(xa_str_in(Hn, "import", "export", "type")) of
        true -> Acc;
        false -> case al_truthy(xa_str_in(Hn, "struct", "defstruct")) of
            true -> xa_mod_uses_loop(xa_mod_uses_specs(xa_list_tail_safe(F, 2), nil, nil), Acc);
            false -> case (Hn =:= "data") of
                true -> xa_mod_uses_loop(xa_mod_uses_variant_specs(xa_list_tail_safe(F, 2), nil), Acc);
                false -> case (Hn =:= "trait") of
                    true -> xa_mod_trait_uses(xa_list_tail_safe(F, 2), Acc);
                    false -> case ((Hn =:= "defmacro") andalso al_pairp(al_cdr(F))) of
                        true -> xa_mpm_sym_set_loop([xa_list_tail_safe(F, 2)], Acc);
                        false -> case (al_truthy(xa_str_in(Hn, "def", "def-", "defun", "defun-local")) andalso al_pairp(al_cdr(F))) of
                            true -> Bnd = xa_mod_uses_param_names(xa_list_nth_safe(F, 2), nil),
                            xa_mod_uses_loop(
                                xa_mod_uses_push(
                                    xa_mod_def_body(xa_list_tail_safe(F, 3)),
                                    Bnd,
                                    xa_mod_uses_specs(xa_list_nth_safe(F, 2), Bnd, nil)
                                ),
                                Acc
                            );
                            false -> case ((Hn =:= "impl") andalso al_pairp(al_cdr(F))) of
                                true -> xa_mod_impl_uses(xa_list_tail_safe(F, 2), Acc);
                                false -> xa_mod_uses_loop([[F]], Acc)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Pushes the refinement predicate of each `(name type pred ...)` spec: a predicate is code, a type is not.
xa_mod_uses_specs(Ps, Bnd, Stk) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> Stk;
        false ->
            xa_mod_uses_specs(
                al_cdr(Ps),
                Bnd,
                case al_pairp(al_car(Ps)) of
                    true -> xa_mod_uses_push(xa_list_tail_safe(al_car(Ps), 2), Bnd, Stk);
                    false -> Stk
                end
            )
    end.

%% Pushes the refinement predicates of every variant's fields in a `data` declaration.
xa_mod_uses_variant_specs(Vs, Stk) ->
    case al_null((is_list(Vs) andalso Vs =/= [])) of
        true -> Stk;
        false ->
            xa_mod_uses_variant_specs(
                al_cdr(Vs),
                case al_pairp(al_car(Vs)) of
                    true -> xa_mod_uses_specs(xa_list_tail_safe(al_car(Vs), 1), nil, Stk);
                    false -> Stk
                end
            )
    end.

%% Call heads of the default method bodies a trait declaration carries; its signatures declare no calls.
xa_mod_trait_uses(Ms, Acc) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> Acc;
        false ->
            xa_mod_trait_uses(
                al_cdr(Ms),
                case (al_pairp(al_car(Ms)) andalso
                    is_atom(al_car(al_car(Ms))) andalso
                    al_truthy(xa_str_in(string:lowercase(al_str(al_car(al_car(Ms)))), "def", "def-", "defun", "defun-local"))) of
                    true -> xa_mod_form_uses(al_car(Ms), Acc);
                    false -> Acc
                end
            )
    end.

%% Call heads of an impl block's method definitions.
xa_mod_impl_uses(Ms, Acc) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> Acc;
        false ->
            xa_mod_impl_uses(
                al_cdr(Ms),
                case al_pairp(al_car(Ms)) of
                    true -> xa_mod_form_uses(al_car(Ms), Acc);
                    false -> Acc
                end
            )
    end.

%% Call heads of a whole module body.
xa_mod_body_uses(Body, Acc) ->
    case al_null((is_list(Body) andalso Body =/= [])) of
        true -> Acc;
        false -> xa_mod_body_uses(al_cdr(Body), xa_mod_form_uses(al_car(Body), Acc))
    end.

%% Adds each name of `ks` the module body calls to `acc` as `name -> "<what> in module <mname>"`, skipping the
%% methods of its own traits (`own`), which shadow a top-level trait's method of the same name by design; `pfx` is
%% nil for the body's own definitions and macros or the module an unqualified import binds `ks` from.
xa_mod_scope_binds(Ks, Own, Uses, Pfx, Mname, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xa_mod_scope_binds(
                al_cdr(Ks),
                Own,
                Uses,
                Pfx,
                Mname,
                case (al_truthy(xa_sb_has_p(al_car(Ks), Own)) orelse al_null(xa_sb_has_p(al_car(Ks), Uses))) of
                    true -> Acc;
                    false ->
                        xa_avl_put(
                            al_car(Ks),
                            (case (Pfx =:= nil orelse Pfx =:= []) of
                                true -> ("the definition of " ++ al_car(Ks));
                                false -> ("imported " ++ (Pfx ++ ("/" ++ al_car(Ks))))
                            end ++ (" in module " ++ Mname)),
                            Acc
                        )
                end
            )
    end.

%% Adds the names each unqualified `(import ...)` clause of a module body binds and calls (`:only` names, or every
%% export when there is neither `:as` nor `:only`) to `acc` through `xa-mod-scope-binds`.
xa_mod_import_binds(Body, Modmap, Uses, Mname, Acc) ->
    case al_null((is_list(Body) andalso Body =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Body),
            Tname = case ((xa_mpm_head(F) =:= "import") andalso al_pairp(al_cdr(F)) andalso is_atom(al_nth(1, F))) of
                true -> string:lowercase(al_str(al_nth(1, F)));
                false -> nil
            end,
            Mhit = case (Tname =:= nil orelse Tname =:= []) of
                true -> nil;
                false -> xa_avl_get(Tname, Modmap)
            end,
            Expmap = case (Mhit =:= nil orelse Mhit =:= []) of
                true -> nil;
                false -> al_nth(0, al_cdr(Mhit))
            end,
            Opts = case (Mhit =:= nil orelse Mhit =:= []) of
                true -> nil;
                false -> xa_mod_parse_imp_opts(al_cdr(al_cdr(F)), Tname, Expmap, nil, nil, nil)
            end,
            Ks = case ((Opts =:= nil orelse Opts =:= []) orelse (not al_null(al_nth(0, Opts)))) of
                true -> nil;
                false ->
                    xa_avl_keys_stk(
                        [
                            case al_truthy(al_nth(2, Opts)) of
                                true -> al_nth(1, Opts);
                                false -> Expmap
                            end
                        ],
                        nil
                    )
            end,
            xa_mod_import_binds(
                al_cdr(Body),
                Modmap,
                Uses,
                Mname,
                xa_mod_scope_binds(Ks, nil, Uses, Tname, Mname, Acc)
            )
    end.

%% Every unqualified name the `(module ...)` bodies of `forms` bind and call, merged into one map
%% `name -> "<what> in module <m>"` for the trait-method capture checks.
xa_mod_scope_binds_all(Forms, Modmap, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            Mname = case ((xa_mpm_head(F) =:= "module") andalso al_pairp(al_cdr(F)) andalso is_atom(al_nth(1, F))) of
                true -> string:lowercase(al_str(al_nth(1, F)));
                false -> nil
            end,
            Mhit = case (Mname =:= nil orelse Mname =:= []) of
                true -> nil;
                false -> xa_avl_get(Mname, Modmap)
            end,
            Body = case (Mhit =:= nil orelse Mhit =:= []) of
                true -> nil;
                false -> al_cdr(al_cdr(F))
            end,
            Uses = case (Mhit =:= nil orelse Mhit =:= []) of
                true -> nil;
                false -> xa_mod_body_uses(Body, nil)
            end,
            xa_mod_scope_binds_all(
                al_cdr(Forms),
                Modmap,
                case (Uses =:= nil orelse Uses =:= []) of
                    true -> Acc;
                    false ->
                        xa_mod_import_binds(
                            Body,
                            Modmap,
                            Uses,
                            Mname,
                            xa_mod_scope_binds(
                                xa_avl_keys_stk([al_nth(1, al_cdr(Mhit))], nil),
                                xa_mod_own_trait_methods(Body, nil),
                                Uses,
                                nil,
                                Mname,
                                Acc
                            )
                        )
                end
            )
    end.

%% Module-scope bindings of a unit's own modules, collected before macro expansion flattens them so every wave's
%% macro-generated top-level `(trait ...)` is checked against them too (`xa-umac-chk-scope-traits`).
xa_mod_scope_bind_map(Forms, Ifm) ->
    OuterTypes = xa_mod_ifm_types(Ifm, nil),
    SeedMods = xa_mod_ifm_mods(Ifm, nil),
    GlobalTypes = xa_mod_prescan_types(Forms, OuterTypes),
    GlobalDecls = xa_mod_put_tdecls(xa_avl_keys_stk([GlobalTypes], nil), GlobalTypes, nil),
    ModExptyps = xa_mod_prescan_mod_exptyps(
        Forms,
        xa_mod_seed_exptyps(xa_avl_keys_stk([SeedMods], nil), SeedMods, nil)
    ),
    Col = xa_mod_collect_loop(Forms, SeedMods, nil, nil, nil, GlobalDecls, ModExptyps),
    xa_mod_scope_binds_all(Forms, al_nth(0, Col), nil).

%% A trait method visible in a module body (a top-level trait's, or one a sibling interface seeds) may not be called
%% there under a name an unqualified binding of that body takes (a definition, a macro or an unqualified import),
%% exactly as at the top level: the binding would silently capture the call.
xa_mod_chk_scope_traits(Forms, Ifm, Modmap) ->
    Binds = case (Modmap =:= nil orelse Modmap =:= []) of
        true -> nil;
        false -> xa_mod_scope_binds_all(Forms, Modmap, nil)
    end,
    case (Binds =:= nil orelse Binds =:= []) of
        true -> true;
        false ->
            xa_umac_chk_scope_traits(
                case (Ifm =:= nil orelse Ifm =:= []) of
                    true -> Forms;
                    false -> xa_append_fast(Forms, Ifm)
                end,
                Binds
            )
    end.

%% Rejects any top-level trait of `forms`, written or emitted by a macro wave, whose method name a module-scope
%% binding of `binds` takes and calls.
xa_umac_chk_scope_traits(Forms, Binds) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> true;
        false ->
            Hit = xa_tr_macro_hit(xa_mod_trait_forms(Forms, nil), Binds),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> true;
                false -> error(("Trait error: method " ++ (al_car(Hit) ++ (" of trait " ++ (al_cdr(Hit) ++ (" collides with " ++ al_cdr(xa_avl_get(al_car(Hit), Binds))))))))
            end
    end.

%% The top-level `(trait ...)` forms and seeded `__xa_trait_meta` records of `forms`, in order.
xa_mod_trait_forms(Forms, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Hn = xa_mpm_head(al_car(Forms)),
            xa_mod_trait_forms(
                al_cdr(Forms),
                case al_truthy(xa_str_in(Hn, "trait", "__xa_trait_meta", "__xa_trait_meta2")) of
                    true -> al_cons(al_car(Forms), Acc);
                    false -> Acc
                end
            )
    end.

%% Union the unit's written module privacy with its authenticated expansion metadata; written ownership wins.
xa_mod_unit_privmap(Forms, Ifm, Xme) ->
    Own = case al_truthy(xa_mod_has_forms_p(Forms)) of
        true -> al_cdr(xa_mod_unit_iface(Forms, Ifm));
        false -> nil
    end,
    case (Xme =:= nil orelse Xme =:= []) of
        true -> Own;
        false -> xa_mod_priv_union(xa_avl_keys_stk([Xme], nil), Xme, Own)
    end.

%% Adds the entries of `src` that `dst` does not already own.
xa_mod_priv_union(Ks, Src, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false ->
            xa_mod_priv_union(
                al_cdr(Ks),
                Src,
                case al_null(xa_avl_get(al_car(Ks), Dst)) of
                    true -> xa_avl_put(al_car(Ks), al_cdr(xa_avl_get(al_car(Ks), Src)), Dst);
                    false -> Dst
                end
            )
    end.

%% Write privacy, optional vector aliases, and optional module interface metas in the authenticated XME payload.
xa_mod_privmeta_src_ex(Privmap, Aliases, ModMetas) ->
    case ((Privmap =:= nil orelse Privmap =:= []) andalso
        (Aliases =:= nil orelse Aliases =:= []) andalso
        (ModMetas =:= nil orelse ModMetas =:= [])) of
        true -> nil;
        false ->
            Pm = [quote, xa_mod_priv_alist(xa_avl_keys_stk([Privmap], nil), Privmap, nil)],
            case (not (ModMetas =:= nil orelse ModMetas =:= [])) of
                true -> ['__xa_mod_priv_meta', Pm, [quote, Aliases], [quote, xa_xao_mod_metas_to_entries(ModMetas, nil)]];
                false -> case (Aliases =:= nil orelse Aliases =:= []) of
                    true -> ['__xa_mod_priv_meta', Pm];
                    false -> ['__xa_mod_priv_meta', Pm, [quote, Aliases]]
                end
            end
    end.

%% `((name . owner) ...)` of a privacy map, in canonical key order.
xa_mod_priv_alist(Ks, Privmap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_mod_priv_alist(
                al_cdr(Ks),
                Privmap,
                al_cons(al_cons(al_car(Ks), al_cdr(xa_avl_get(al_car(Ks), Privmap))), Acc)
            )
    end.

%% Whether `forms` carry a top-level privacy record.
xa_mod_has_privmeta_p(Forms) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false -> case (xa_mpm_head(al_car(Forms)) =:= "__xa_mod_priv_meta") of
            true -> true;
            false -> xa_mod_has_privmeta_p(al_cdr(Forms))
        end
    end.

%% Decode authenticated XME records into `(list forms privmap mod-metas)` with shared vector identity restored.
xa_mod_xao_xme_meta(Forms) ->
    case al_null(xa_mod_has_privmeta_p(Forms)) of
        true -> [Forms, nil, nil];
        false -> xa_mod_xao_privmeta_loop(Forms, nil, nil, nil, nil)
    end.

%% Decode the authenticated XME records, returning `(forms . privmap)` with shared vector identity restored.
xa_mod_xao_privmeta(Forms) ->
    R = xa_mod_xao_xme_meta(Forms),
    al_cons(al_nth(0, R), al_nth(1, R)).

%% Separate metadata from code before restoring aliases; ordinary compiler entry points reject the record.
xa_mod_xao_privmeta_loop(Forms, Pm, Aliases, Mods, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> [xa_xme_restore_aliases(lists:reverse(Acc), Aliases), Pm, Mods];
        false ->
            F = al_car(Forms),
            case (xa_mpm_head(F) =:= "__xa_mod_priv_meta") of
                true ->
                    A = xa_list_nth_safe(F, 2),
                    M = xa_list_nth_safe(F, 3),
                    Nmods = case ((is_list(M) andalso M =/= []) andalso (al_car(M) =:= quote)) of
                        true -> xa_append_fast(Mods, xa_xao_read_pre_mods(xa_list_nth_safe(M, 1), nil));
                        false -> Mods
                    end,
                    xa_mod_xao_privmeta_loop(
                        al_cdr(Forms),
                        xa_mod_priv_from_src(xa_list_nth_safe(F, 1), Pm),
                        case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= quote)) of
                            true -> xa_list_nth_safe(A, 1);
                            false -> Aliases
                        end,
                        Nmods,
                        Acc
                    );
                false -> xa_mod_xao_privmeta_loop(al_cdr(Forms), Pm, Aliases, Mods, al_cons(F, Acc))
            end
    end.

%% Rebuilds a privacy map from the `((name . owner) ...)` alist a printed record carries; entries of any other shape
%% are ignored, and a hand-written record can only make more names private, never fewer.
xa_mod_priv_from_src(X, Pm) ->
    xa_mod_priv_put_alist(
        case ((xa_mpm_head(X) =:= "quote") andalso al_pairp(al_cdr(X))) of
            true -> xa_list_nth_safe(X, 1);
            false -> X
        end,
        Pm
    ).

%% Accumulating half of `xa-mod-priv-from-src`.
xa_mod_priv_put_alist(Al, Pm) ->
    case al_null((is_list(Al) andalso Al =/= [])) of
        true -> Pm;
        false ->
            xa_mod_priv_put_alist(
                al_cdr(Al),
                begin
                    E = al_car(Al),
                    case ((is_list(E) andalso E =/= []) andalso is_list(al_car(E)) andalso is_list(al_cdr(E))) of
                        true -> xa_avl_put(al_car(E), al_cdr(E), Pm);
                        false -> error("Module error: malformed module privacy record")
                    end
                end
            )
    end.

%% Leading `(module ...)` forms of `forms` and the forms after them: `(mods . rest)`.
xa_mpp_split(Forms, Acc) ->
    case ((is_list(Forms) andalso Forms =/= []) andalso (xa_mpm_head(al_car(Forms)) =:= "module")) of
        true -> xa_mpp_split(al_cdr(Forms), al_cons(al_car(Forms), Acc));
        false -> al_cons(lists:reverse(Acc), Forms)
    end.

%% True when no form of `forms` is a `(module ...)` declaration.
xa_mpp_no_mods_p(Forms) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> true;
        false -> case (xa_mpm_head(al_car(Forms)) =:= "module") of
            true -> nil;
            false -> xa_mpp_no_mods_p(al_cdr(Forms))
        end
    end.

%% Body forms of module `mname` without the definitions the reference expansion pruned (`mname/name` absent from
%% `rdefs`, e.g. helpers only its macros called).
xa_mpp_keep_defs(Body, Mname, Rdefs, Acc) ->
    case al_null((is_list(Body) andalso Body =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            Nm = xa_umac_any_def_name(al_car(Body)),
            xa_mpp_keep_defs(
                al_cdr(Body),
                Mname,
                Rdefs,
                case ((not (Nm =:= nil orelse Nm =:= [])) andalso al_null(xa_avl_get((Mname ++ ("/" ++ Nm)), Rdefs))) of
                    true -> Acc;
                    false -> al_cons(al_car(Body), Acc)
                end
            )
    end.

%% Header clauses with the macro names of `mset` dropped from every `(export ...)`: the expansion consumed the macros.
xa_mpp_hdrs(Hdrs, Mset, Acc) ->
    case (Hdrs =:= nil orelse Hdrs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Hdrs),
            xa_mpp_hdrs(
                al_cdr(Hdrs),
                Mset,
                al_cons(case (xa_mpm_head(F) =:= "export") of
                    true -> al_cons(al_car(F), xa_mpp_drop_syms(al_cdr(F), Mset, nil));
                    false -> F
                end, Acc)
            )
    end.

%% Elements of `syms` other than symbols naming a key of `mset`.
xa_mpp_drop_syms(Syms, Mset, Acc) ->
    case al_null((is_list(Syms) andalso Syms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_mpp_drop_syms(
                al_cdr(Syms),
                Mset,
                case (is_atom(al_car(Syms)) andalso
                    (not al_null(al_car(Syms))) andalso
                    (not al_null(xa_avl_get(string:lowercase(al_str(al_car(Syms))), Mset)))) of
                    true -> Acc;
                    false -> al_cons(al_car(Syms), Acc)
                end
            )
    end.

%% Expands a module body's own macros in isolation, as Tier 1 does (`xa-mpm-body-prep`, the waves, `xa-mpm-body-post`),
%% returning `(t . expanded-body)`, or nil when any step rejects the body.
% !caps: (!try !jit)
xa_mpp_expand_body(Body) ->
    Pr = al_try(fun() -> xa_mpm_body_prep(Body) end),
    case (not (al_at(Pr, 0) =:= ok)) of
        true -> nil;
        false ->
            Res = xa_umac_run_pass_try_mpm(
                Body,
                al_at(Pr, 1),
                0,
                nil,
                xa_umac_total_fuel(),
                nil,
                nil,
                xa_mpm_sym_set_loop([Body], nil)
            ),
            case al_null(al_car(Res)) of
                true -> nil;
                false ->
                    Po = al_try(fun() -> xa_mpm_body_post(al_car(al_cdr(Res)), al_cdr(al_cdr(Res))) end),
                    case (al_at(Po, 0) =:= ok) of
                        true -> al_cons(true, al_at(Po, 1));
                        false -> nil
                    end
            end
    end.

%% Module form `mf` with its own macros expanded inside its body and the definitions the reference expansion pruned
%% dropped (`xa-mpp-keep-defs`), or nil when its body cannot be expanded on its own.
% !caps: (!try !jit)
xa_mpp_module(Mf, Rdefs) ->
    Sp = al_try(fun() -> xa_mpm_split_body(al_cdr(al_cdr(Mf)), nil, nil) end),
    case (not (al_at(Sp, 0) =:= ok)) of
        true -> nil;
        false ->
            Hdrs = al_car(al_at(Sp, 1)),
            Body = al_cdr(al_at(Sp, 1)),
            Mset = xa_mpm_macro_names(Body, nil),
            Eb = case (Mset =:= nil orelse Mset =:= []) of
                true -> al_cons(true, Body);
                false -> xa_mpp_expand_body(Body)
            end,
            case (Eb =:= nil orelse Eb =:= []) of
                true -> nil;
                false ->
                    [module | al_cons(al_nth(1, Mf), xa_append_fast(
    xa_mpp_hdrs(Hdrs, Mset, nil),
    xa_mpp_keep_defs(al_cdr(Eb), string:lowercase(al_str(al_nth(1, Mf))), Rdefs, nil)
))]
            end
    end.

%% `xa-mpp-module` of every leading module form, `(t . modules)`, or nil if any of them fails.
% !caps: (!try !jit)
xa_mpp_modules(Mods, Rdefs, Acc) ->
    case (Mods =:= nil orelse Mods =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            M2 = xa_mpp_module(al_car(Mods), Rdefs),
            case (M2 =:= nil orelse M2 =:= []) of
                true -> nil;
                false -> xa_mpp_modules(al_cdr(Mods), Rdefs, al_cons(M2, Acc))
            end
    end.

%% `(import <mod> :only ())` for each module of `mods`: canonical qualified access with no unqualified binding.
xa_mpp_imports(Mods, Acc) ->
    case (Mods =:= nil orelse Mods =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_mpp_imports(al_cdr(Mods), al_cons([import, al_nth(1, al_car(Mods)), ':only', nil], Acc))
    end.

%% `xs` without its first `n` elements.
xa_mpp_drop(Xs, N) ->
    case ((N =< 0) orelse al_null((is_list(Xs) andalso Xs =/= []))) of
        true -> Xs;
        false -> xa_mpp_drop(al_cdr(Xs), (N - 1))
    end.

%% Module-preserving source of `forms0` equal (up to gensym numbering) to its flattened reference expansion `ref`, or
%% nil: the leading modules stay `(module ...)` forms (own macros expanded inside, as in Tier 1), the rest comes from
%% `ref`. Flattened text loses the privacy only `__xa_mod_priv_meta` gives struct/data/trait helpers, so a Tier-2
%% cached build of it would export what the direct build keeps private; macro-free programs print the same way, so a
%% Tier-1 pre-expanded bundle and its uncached original give identical `--expand-macros` text.
% !caps: (!try !jit)
xa_mpp_source(Forms0, Ref) ->
    Forms = xa_norm_vec_lits(Forms0),
    Sp = xa_mpp_split(Forms, nil),
    Mods = al_car(Sp),
    Mr = case ((Mods =:= nil orelse Mods =:= []) orelse al_null(xa_mpp_no_mods_p(al_cdr(Sp)))) of
        true -> nil;
        false -> xa_mpp_modules(Mods, xa_mpm_def_names(Ref, nil), nil)
    end,
    Fr = case (Mr =:= nil orelse Mr =:= []) of
        true -> nil;
        false -> al_try(fun() -> xa_mpm_flatten(al_cdr(Mr)) end)
    end,
    case ((Fr =:= nil orelse Fr =:= []) orelse (not (al_at(Fr, 0) =:= ok))) of
        true -> nil;
        false ->
            Cand = xa_append_fast(
                al_cdr(Mr),
                xa_append_fast(xa_mpp_imports(Mods, nil), xa_mpp_drop(Ref, xa_list_len(al_at(Fr, 1))))
            ),
            Txt = xa_fmt_src_prog_loop(Cand, nil, xa_std_lparen(), xa_std_rparen()),
            Chk = al_try(fun() -> Back = xa_norm_vec_lits(xa_std_parse_lisp(Txt)),
    case al_truthy(xa_umac_has_defmacro_p(Back)) of
        true -> nil;
        false -> xa_expand_program(Back)
    end end),
            case ((al_at(Chk, 0) =:= ok) andalso
                (not al_null(al_at(Chk, 1))) andalso
                al_truthy(xa_mpm_alpha_eq(xa_norm_vec_lits(Ref), xa_norm_vec_lits(al_at(Chk, 1))))) of
                true -> Txt;
                false -> nil
            end
    end.

%% The private `(name . owning-module)` a lowercase name resolves to in `privmap`, or nil. An impl helper
%% `__xat_impl_*` is as private as the trait it implements, and a specialization or check copy
%% `<mod>/<fn>__xat_<suffix>` as its template `<mod>/<fn>`, so a macro synthesizing such a name reaches nothing
%% the module keeps private.
xa_mod_priv_hit(Low, Privmap) ->
    Hit = xa_avl_get(Low, Privmap),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> al_cons(Low, al_cdr(Hit));
        false ->
            Tr = xa_tr_helper_trait(Low),
            Cut = case (Tr =:= nil orelse Tr =:= []) of
                true -> xa_tr_last_xat(Low, 0, -1);
                false -> -1
            end,
            case (not (Tr =:= nil orelse Tr =:= [])) of
                true -> case (string_find(Tr, "/", 0) < 0) of
                    true -> nil;
                    false -> xa_mod_priv_hit(Tr, Privmap)
                end;
                false -> case ((Cut > 0) andalso (string_find(Low, "/", 0) >= 0)) of
                    true -> xa_mod_priv_hit(al_sub(Low, 0, Cut), Privmap);
                    false -> nil
                end
            end
    end.

%% Drops the `__xa_trait_meta` / impl records of traits a module keeps private, so a sibling unit never sees (or can
%% name) a trait its owner does not export. A private trait named in a public signature stays visible so that
%% signature keeps typechecking, matched by its full `<module>/<trait>` name: an unrelated public type of the same
%% base name must not republish it.
xa_xif_pub_trait_metas(Metas, Privmap, SigTypes, Acc) ->
    case (Privmap =:= nil orelse Privmap =:= []) of
        true -> Metas;
        false -> case al_null((is_list(Metas) andalso Metas =/= [])) of
            true -> lists:reverse(Acc);
            false -> M = al_car(Metas),
            Nm = case ((is_list(M) andalso M =/= []) andalso al_pairp(al_cdr(M)) andalso is_list(al_nth(1, M))) of
                true -> string:lowercase(al_nth(1, M));
                false -> nil
            end,
            Keep = ((Nm =:= nil orelse Nm =:= []) orelse
                al_null(xa_mod_priv_hit(Nm, Privmap)) orelse
                (not al_null(xa_sb_has_p(Nm, SigTypes)))),
            xa_xif_pub_trait_metas(
                al_cdr(Metas),
                Privmap,
                SigTypes,
                case al_truthy(Keep) of
                    true -> al_cons(M, Acc);
                    false -> Acc
                end
            )
        end
    end.

%% Print the canonical macro expansion for tooling, preserving module structure when possible.
% !caps: (!try !jit)
xa_expand_program_source(Forms0) ->
    xa_expand_program_source_mode(Forms0, nil).

%% Return only the nocache marker when the expansion cannot be safely read back for compilation.
% !caps: (!try !jit)
xa_expand_program_source_cacheable(Forms0) ->
    xa_expand_program_source_mode(Forms0, true).

%% Share the source printer, but let tooling request text even when flattening loses privacy or vector identity.
% !caps: (!try !jit)
xa_expand_program_source_mode(Forms0, Cacheable) ->
    Fp = xa_expand_program_pm(Forms0, nil),
    Forms = al_car(Fp),
    case (Forms =:= nil orelse Forms =:= []) of
        true -> "";
        false -> case (al_truthy(Cacheable) andalso al_truthy(xa_esq_loop(Forms, #{}))) of
            true -> ";; xa-nocache: shared vector literal\n";
            false -> Mp = xa_mpp_source(Forms0, Forms),
            case is_list(Mp) of
                true -> Mp;
                false ->
                    LosesP = xa_mod_flat_drops_privacy_p(Forms, al_cdr(Fp)),
                    case (al_truthy(Cacheable) andalso al_truthy(LosesP)) of
                        true -> ";; xa-nocache: flattened module privacy\n";
                        false ->
                            (case al_truthy(LosesP) of
    true -> xa_mod_nocache_marker();
    false -> ""
end ++ xa_fmt_src_prog_loop(Forms, nil, xa_std_lparen(), xa_std_rparen()))
                    end
            end
        end
    end.

%% Whether flattening `forms` loses privacy the expansion knew: a definition keeps it as `defun-local`, but a
%% `struct`, `data`, `trait` or `impl` declaration of a module with private names expands into helpers only the
%% privacy map can mark, so text carrying one is not reusable.
xa_mod_flat_drops_privacy_p(Forms, Privmap) ->
    case (Privmap =:= nil orelse Privmap =:= []) of
        true -> nil;
        false -> xa_mod_flat_decl_p(Forms, xa_mod_priv_owners(xa_avl_keys_stk([Privmap], nil), Privmap, nil))
    end.

%% The set of modules that own a private name.
xa_mod_priv_owners(Ks, Privmap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xa_mod_priv_owners(
                al_cdr(Ks),
                Privmap,
                xa_avl_put(al_cdr(xa_avl_get(al_car(Ks), Privmap)), true, Acc)
            )
    end.

%% Whether any flattened declaration belongs to a module of `owners`.
xa_mod_flat_decl_p(Forms, Owners) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_mod_decl_owner_p(al_car(Forms), Owners)) of
            true -> true;
            false -> xa_mod_flat_decl_p(al_cdr(Forms), Owners)
        end
    end.

%% Whether one form declares a `struct`, `data`, `trait` or `impl` owned by a module of `owners`.
xa_mod_decl_owner_p(F, Owners) ->
    Hn = xa_mpm_head(F),
    Hdr = case al_truthy(xa_str_in(Hn, "struct", "defstruct", "data", "trait", "impl")) of
        true -> xa_list_nth_safe(F, 1);
        false -> nil
    end,
    Nm0 = case (is_list(Hdr) andalso Hdr =/= []) of
        true -> al_car(Hdr);
        false -> Hdr
    end,
    Nm = case (is_atom(Nm0) andalso (not (Nm0 =:= nil orelse Nm0 =:= []))) of
        true -> string:lowercase(al_str(Nm0));
        false -> nil
    end,
    Sl = case (Nm =:= nil orelse Nm =:= []) of
        true -> -1;
        false -> xa_mod_last_slash(Nm, 0, -1)
    end,
    ((Sl > 0) andalso (not al_null(xa_sb_has_p(al_sub(Nm, 0, Sl), Owners)))).

%% Leading comment line marking printed source whose module privacy the flattening dropped: the CLI never caches it.
xa_mod_nocache_marker() ->
    ";; xa-mod-flat: module privacy is not preserved in this flattened expansion; not cacheable\n".

%% Checks a symbol against `privmap` (through `xa-mod-priv-hit`) and raises a privacy error if referenced from
%% outside its owning module.
xa_mod_priv_fail(Low, Privmap, Ownmod) ->
    Hit = xa_mod_priv_hit(Low, Privmap),
    case ((Hit =:= nil orelse Hit =:= []) orelse
        ((not (Ownmod =:= nil orelse Ownmod =:= [])) andalso (al_cdr(Hit) =:= Ownmod))) of
        true -> true;
        false ->
            Nm = al_car(Hit),
            Sl = xa_mod_last_slash(Nm, 0, -1),
            Mem = case (Sl < 0) of
                true -> Nm;
                false -> al_sub(Nm, (Sl + 1), al_len(Nm))
            end,
            error(("Module error: symbol " ++ (Mem ++ (" is not exported by module " ++ al_cdr(Hit)))))
    end.

%% Program frontend expansion returning `(forms . privmap)`: the privacy map of this unit's `(module ...)` forms, or
%% the one a cached or cross-unit expansion carried in its `(__xa_mod_priv_meta ...)` record, so the caller can
%% localize the struct, data and trait helpers that `xa-prep-forms-opts` generates after this point.
% !caps: !jit
xa_expand_program_pm(Forms0, Ifm) ->
    case al_truthy(xa_umac_has_defmacro_p(Forms0)) of
        true -> xa_expand_user_macros_pm(Forms0, nil, Ifm);
        false ->
            Forms = xa_norm_vec_lits(Forms0),
            Spm = nil,
            _Chk = xa_check_no_internal_ops(Forms),
            _Chkx = xa_umac_chk_no_xam_defs(Forms),
            _Nchk = xa_mod_chk_nested_modimp(Forms),
            Hasm = xa_mod_has_forms_p(Forms),
            case (Hasm =:= nil orelse Hasm =:= []) of
                true -> al_cons(xa_nt_desugar_forms(Forms), Spm);
                false ->
                    Ex = xa_expand_modules_if(xa_nt_desugar_forms(Forms), Ifm),
                    Pm = al_nth(1, xa_mod_find_privmeta(Ex, nil, nil, nil, nil)),
                    al_cons(xa_mod_enforce_privs(Ex), case (Pm =:= nil orelse Pm =:= []) of
    true -> Spm;
    false -> Pm
end)
            end
    end.

%% Shares the frontend with standalone builds while keeping XIF type names visible during module flattening.
% !caps: !jit
xa_expand_program_if(Forms0, Ifm) ->
    al_car(xa_expand_program_pm(Forms0, Ifm)).

%% Rejects a top-level `(trait (Name ...) ...)` that a macro wave produced (or a module macro left in a `__xa_mod_top`
%% wrapper) whose name an unqualified top-level import binds, exactly as module flattening rejects a written one.
xa_umac_chk_trait_names(Forms, Unqual) ->
    case ((Unqual =:= nil orelse Unqual =:= []) orelse al_null((is_list(Forms) andalso Forms =/= []))) of
        true -> true;
        false ->
            F0 = al_car(Forms),
            F = case ((xa_mpm_head(F0) =:= "__xa_mod_top") andalso
                al_pairp(al_cdr(F0)) andalso
                al_pairp(al_cdr(al_cdr(F0)))) of
                true -> al_nth(2, F0);
                false -> F0
            end,
            Hdr = case ((xa_mpm_head(F) =:= "trait") andalso al_pairp(al_cdr(F))) of
                true -> al_nth(1, F);
                false -> nil
            end,
            Tn = case ((is_list(Hdr) andalso Hdr =/= []) andalso
                is_atom(al_car(Hdr)) andalso
                (not al_null(al_car(Hdr)))) of
                true -> string:lowercase(al_str(al_car(Hdr)));
                false -> nil
            end,
            Hit = case (Tn =:= nil orelse Tn =:= []) of
                true -> nil;
                false -> xa_avl_get(Tn, Unqual)
            end,
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_umac_chk_trait_names(al_cdr(Forms), Unqual);
                false -> error(("Module error: top-level definition of " ++ (Tn ++ (" conflicts with imported " ++ al_cdr(al_cdr(Hit))))))
            end
    end.

%% The `.xme` variant `alien-link` calls for a unit it compiles from the authenticated macro-expansion cache: only
%% here is a `(__xa_mod_priv_meta ...)` record read, carrying the privacy of the modules that expansion flattened.
% !caps: (!jit !io !try)
xa_compile_xao_a64_xme(Forms, Objid, Extforms) ->
    U = xa_xao_unpack_extforms(Extforms),
    xa_compile_xao_a64_core_fmt(Forms, Objid, al_car(U), nil, al_cdr(U), nil, true).

%% `XAO7` sibling of `xa-compile-xao-a64-xme`.
% !caps: (!jit !io !try)
xa_compile_xao7_a64_xme(Forms, Objid, Extforms) ->
    U = xa_xao_unpack_extforms(Extforms),
    xa_compile_xao_a64_core_fmt(Forms, Objid, al_car(U), nil, al_cdr(U), true, true).

%% The `.xme` variant `alien-link` calls for a unit it compiles from the authenticated macro-expansion cache: only
%% here is a `(__xa_mod_priv_meta ...)` record read, carrying the privacy of the modules that expansion flattened.
% !caps: (!jit !io !try)
xa_compile_xao_air_x64_xme(Forms, Objid, Extforms) ->
    U = xa_xao_unpack_extforms(Extforms),
    xa_compile_xao_air_x64_core_fmt(Forms, Objid, al_car(U), nil, al_cdr(U), nil, true).

%% `XAO7` sibling of `xa-compile-xao-air-x64-xme`.
% !caps: (!jit !io !try)
xa_compile_xao7_air_x64_xme(Forms, Objid, Extforms) ->
    U = xa_xao_unpack_extforms(Extforms),
    xa_compile_xao_air_x64_core_fmt(Forms, Objid, al_car(U), nil, al_cdr(U), true, true).

%% The `.xme` variant of `xa-xao-iface-with`: reads the privacy record of an authenticated macro expansion.
% !caps: (!jit !try)
xa_xao_iface_with_xme(Forms0, Extforms) ->
    _Shape = case ((Extforms =:= nil orelse Extforms =:= []) orelse
        ((is_list(Extforms) andalso Extforms =/= []) andalso al_null(al_cdr(Extforms)))) of
        true -> true;
        false -> error("Malformed XAO extforms")
    end,
    Items0 = case (is_list(Extforms) andalso Extforms =/= []) of
        true -> al_car(Extforms);
        false -> nil
    end,
    _Ok = xa_xao_chk_ifitems(Items0),
    Items = xa_nte_items(Items0),
    _T18 = xa_tref_chk_items_t18(Items, nil, nil),
    Ifm = xa_xif_pick_item_metas(Items, nil),
    xa_xao_iface_core(
        Forms0,
        Ifm,
        xa_xif_pick_dbase_pins(Items, nil),
        (Ifm =:= nil orelse Ifm =:= []),
        true
    ).

%% The `.xme` variant of `xa-xao-iface`: reads the privacy record of an authenticated macro expansion.
% !caps: (!jit !try)
xa_xao_iface_xme(Forms0) ->
    xa_xao_iface_core(Forms0, nil, nil, true, true).

%% Expanded source contains every vector in print order, plus a sparse list of `(use prior)` aliases for source
%% objects seen twice. Do not intern equal contents: they only select a bounded identity-lookup bucket.
xa_xme_vec_aliases(Forms) ->
    xa_xme_alias_scan([Forms], #{}, 0, nil).

%% Match the source printer's raw and normalized vector forms, including quoted and nested data.
xa_xme_vec_p(X) ->
    case (is_tuple(X) andalso element(1, X) =:= al_vec) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_fmt_src_is_veclit_p(X)
    end.

%% Return the vector's elements in source order regardless of its representation.
xa_xme_vec_elems(X) ->
    case (is_tuple(X) andalso element(1, X) =:= al_vec) of
        true -> xa_xme_raw_elems(X, al_wrap((al_len(X) - 1)), nil);
        false -> al_cdr(X)
    end.

%% Build the sequence of children without recursion on vector depth.
xa_xme_raw_elems(X, I, Acc) ->
    case (I < 0) of
        true -> Acc;
        false -> xa_xme_raw_elems(X, al_wrap((I - 1)), al_cons(al_at(X, I), Acc))
    end.

%% Search only as far as AIR's identity bucket window, keeping the cost bounded even for identical contents.
xa_xme_alias_find(Entries, X, Fuel) ->
    case ((Entries =:= nil orelse Entries =:= []) orelse (Fuel =:= 0)) of
        true -> nil;
        false -> case (al_car(al_car(Entries)) =:= X) of
            true -> al_cdr(al_car(Entries));
            false -> xa_xme_alias_find(al_cdr(Entries), X, al_wrap((Fuel - 1)))
        end
    end.

%% Walk the syntax in the same preorder as the source printer: vector before its children, then left to right.
xa_xme_alias_scan(Stk, Seen, I, Aliases) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> lists:reverse(Aliases);
        false ->
            X = al_car(Stk),
            Rest = al_cdr(Stk),
            case al_truthy(xa_xme_vec_p(X)) of
                true -> Key = xa_esq_key(X),
                Ents = maps:get(Key, Seen, nil),
                Hit = xa_xme_alias_find(Ents, X, 256),
                Kids = xa_append_fast(xa_xme_vec_elems(X), Rest),
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> xa_xme_alias_scan(Kids, al_put(Seen, Key, al_cons(al_cons(X, I), Ents)), al_wrap((I + 1)), Aliases);
                    false -> xa_xme_alias_scan(Kids, Seen, al_wrap((I + 1)), al_cons([I, Hit], Aliases))
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_xme_alias_scan([al_car(X) | al_cons(al_cdr(X), Rest)], Seen, I, Aliases);
                    false -> xa_xme_alias_scan(Rest, Seen, I, Aliases)
                end
            end
    end.

%% Index the sparse alias records and mark their referenced ordinals as canonical values to retain during re-read.
xa_xme_alias_index(Aliases, Idx, Prev) ->
    case (Aliases =:= nil orelse Aliases =:= []) of
        true -> Idx;
        false ->
            A = case (is_list(Aliases) andalso Aliases =/= []) of
                true -> al_car(Aliases);
                false -> nil
            end,
            case ((is_list(A) andalso A =/= []) andalso
                al_pairp(al_cdr(A)) andalso
                al_null(al_cdr(al_cdr(A))) andalso
                is_number(al_car(A)) andalso
                (not is_float(al_car(A))) andalso
                is_number(al_nth(1, A)) andalso
                (not is_float(al_nth(1, A))) andalso
                (al_car(A) > Prev) andalso
                (al_nth(1, A) >= 0) andalso
                (al_nth(1, A) < al_car(A))) of
                true ->
                    Prior = al_nth(1, A),
                    xa_xme_alias_index(al_cdr(Aliases), al_put(al_put(Idx, Prior, Prior), al_car(A), Prior), al_car(A));
                false -> error("Malformed XME vector identity metadata")
            end
    end.

%% Normalize first: normalizing two shared raw vectors separately would rebuild two distinct literal forms again.
xa_xme_restore_aliases(Forms, Aliases) ->
    case (Aliases =:= nil orelse Aliases =:= []) of
        true -> Forms;
        false ->
            xa_xme_restore_loop(
                [al_cons(0, xa_norm_vec_lits(Forms))],
                nil,
                0,
                xa_xme_alias_index(Aliases, #{}, -1),
                #{}
            )
    end.

%% Schedule vector children from right to left so the explicit worklist visits them in source order.
xa_xme_restore_kids(Rev, Stk) ->
    case (Rev =:= nil orelse Rev =:= []) of
        true -> Stk;
        false -> xa_xme_restore_kids(al_cdr(Rev), al_cons(al_cons(0, al_car(Rev)), Stk))
    end.

%% Rebuild just the paths to aliases, retaining the first vector object for each referenced ordinal.
xa_xme_restore_loop(Stk, Vals, I, Pending, Saved) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true ->
            case (al_len(Pending) =:= 0) of
                true -> al_car(Vals);
                false -> error("Unresolved XME vector identity metadata")
            end;
        false ->
            Fr = al_car(Stk),
            Kind = al_car(Fr),
            X = al_cdr(Fr),
            Rest = al_cdr(Stk),
            case (Kind =:= 1) of
                true -> A = al_nth(1, Vals),
                D = al_car(Vals),
                xa_xme_restore_loop(
                    Rest,
                    al_cons(case ((A =:= al_car(X)) andalso (D =:= al_cdr(X))) of
                        true -> X;
                        false -> al_cons(A, D)
                    end, al_cdr(al_cdr(Vals))),
                    I,
                    Pending,
                    Saved
                );
                false -> case (Kind =:= 2) of
                    true -> Ord = al_nth(0, X),
                    Orig = al_nth(1, X),
                    Kids = al_nth(2, X),
                    P = xa_nvl_pop_n(xa_list_len(Kids), Vals, nil),
                    Elems = al_car(P),
                    Prior = maps:get(Ord, Pending, nil),
                    case ((not (Prior =:= nil orelse Prior =:= [])) andalso (not (Ord =:= Prior))) of
                        true -> V = maps:get(Prior, Saved, nil),
                        case (V =:= nil orelse V =:= []) of
                            true -> error("Missing XME vector identity target");
                            false -> xa_xme_restore_loop(Rest, al_cons(V, al_cdr(P)), I, maps:remove(Ord, Pending), Saved)
                        end;
                        false -> V_1 = case al_truthy(xa_nvl_same_p(Elems, Kids)) of
                            true -> Orig;
                            false -> case (is_tuple(Orig) andalso element(1, Orig) =:= al_vec) of
                                true -> al_apply(vec, Elems);
                                false -> al_cons('__xa_vec_lit', Elems)
                            end
                        end,
                        case (Prior =:= nil orelse Prior =:= []) of
                            true -> xa_xme_restore_loop(Rest, al_cons(V_1, al_cdr(P)), I, Pending, Saved);
                            false ->
                                xa_xme_restore_loop(
                                    Rest,
                                    al_cons(V_1, al_cdr(P)),
                                    I,
                                    maps:remove(Ord, Pending),
                                    al_put(Saved, Ord, V_1)
                                )
                        end
                    end;
                    false -> case al_truthy(xa_xme_vec_p(X)) of
                        true -> Kids_1 = xa_xme_vec_elems(X),
                        Resume = al_cons([2 | [I, X, Kids_1]], Rest),
                        xa_xme_restore_loop(
                            xa_xme_restore_kids(lists:reverse(Kids_1), Resume),
                            Vals,
                            al_wrap((I + 1)),
                            Pending,
                            Saved
                        );
                        false -> case (is_list(X) andalso X =/= []) of
                            true -> xa_xme_restore_loop(
                                [al_cons(0, al_car(X)) | [al_cons(0, al_cdr(X)) | al_cons(al_cons(1, X), Rest)]],
                                Vals,
                                I,
                                Pending,
                                Saved
                            );
                            false -> xa_xme_restore_loop(Rest, al_cons(X, Vals), I, Pending, Saved)
                        end
                    end
                end
            end
    end.

%% Expand one XAO unit. Attach literal aliases alongside privacy metadata, leaving its source readable by the linker.
% !caps: !jit
xa_xao_expand_unit_xme(UnitForms, PreludeItems, UnitIdxStr) ->
    Res = xa_xao_expand_unit_core(UnitForms, PreludeItems, UnitIdxStr),
    Forms = xa_norm_vec_lits(al_nth(0, Res)),
    Hdr = (";; xao-xme-meta: " ++ (xa_std_format_sexp([al_nth(1, Res), al_nth(2, Res)]) ++ "\n")),
    Meta = xa_mod_privmeta_src_ex(al_nth(3, Res), xa_xme_vec_aliases(Forms), al_nth(4, Res)),
    Out = case (Meta =:= nil orelse Meta =:= []) of
        true -> Forms;
        false -> xa_append_fast(Forms, [Meta])
    end,
    Body = case (Out =:= nil orelse Out =:= []) of
        true -> "";
        false -> xa_fmt_src_prog_loop(Out, nil, xa_std_lparen(), xa_std_rparen())
    end,
    (Hdr ++ Body).

%% Find identical vector datum `d` in bucket `ents`, returning `'hit`, `'miss`, or `'full` after `lim` entries.
xa_esq_find(Ents, D, Lim) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> miss;
        false -> case (Lim =< 0) of
            true -> full;
            false -> case (al_car(Ents) =:= D) of
                true -> hit;
                false -> xa_esq_find(al_cdr(Ents), D, al_wrap((Lim - 1)))
            end
        end
    end.

%% Count the pairs on `x`'s spine (improper tails allowed) for large-vector bucket keys.
xa_esq_plen(X, N) ->
    case (is_list(X) andalso X =/= []) of
        true -> xa_esq_plen(al_cdr(X), al_wrap((N + 1)));
        false -> N
    end.

%% Bucket key for a vector datum: compact printed text when <=128 nodes, else element count or spine length.
xa_esq_key(D) ->
    case al_truthy(xa_air_l_small_sexp_p(D, nil, 128)) of
        true -> ("C:" ++ xa_std_format_sexp(D));
        false -> case (is_tuple(D) andalso element(1, D) =:= al_vec) of
            true -> ("V:" ++ al_str(al_len(D)));
            false -> ("L:" ++ al_str(xa_esq_plen(D, 0)))
        end
    end.

%% Check whether `d` is a vector datum (raw vector or `(__xa_vec_lit ...)` form).
xa_esq_vec_p(D) ->
    ((is_tuple(D) andalso element(1, D) =:= al_vec) orelse
        ((is_list(D) andalso D =/= []) andalso
            is_atom(al_car(D)) andalso
            (al_str(al_car(D)) =:= "__xa_vec_lit"))).

%% Record vector datum `d` in `seen`, failing closed (nil) on a duplicate object or a >256-entry equal-content bucket.
xa_esq_note(D, Seen) ->
    K = xa_esq_key(D),
    Ents = maps:get(K, Seen, nil),
    case (xa_esq_find(Ents, D, 256) =:= miss) of
        true -> al_put(Seen, K, al_cons(D, Ents));
        false -> nil
    end.

%% Walk worklist `stk`; t when one quoted or code-position vector datum object is reached from two sites (or hits cap).
xa_esq_loop(Stk, Seen) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rest = al_cdr(Stk),
            case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                true -> S1 = xa_esq_note(X, Seen),
                case (S1 =:= nil orelse S1 =:= []) of
                    true -> true;
                    false -> xa_esq_loop(Rest, S1)
                end;
                false -> case (not (is_list(X) andalso X =/= [])) of
                    true -> xa_esq_loop(Rest, Seen);
                    false -> case (is_atom(al_car(X)) andalso (al_str(al_car(X)) =:= "quote") andalso al_pairp(al_cdr(X))) of
                        true -> D = al_car(al_cdr(X)),
                        case al_truthy(xa_esq_vec_p(D)) of
                            true ->
                                S1_1 = xa_esq_note(D, Seen),
                                case (S1_1 =:= nil orelse S1_1 =:= []) of
                                    true -> true;
                                    false -> xa_esq_loop(Rest, S1_1)
                                end;
                            false -> xa_esq_loop(Rest, Seen)
                        end;
                        false -> case al_truthy(xa_esq_vec_p(X)) of
                            true -> S1_2 = xa_esq_note(X, Seen),
                            case (S1_2 =:= nil orelse S1_2 =:= []) of
                                true -> true;
                                false -> xa_esq_loop(Rest, S1_2)
                            end;
                            false -> xa_esq_loop([al_car(X) | al_cons(al_cdr(X), Rest)], Seen)
                        end
                    end
                end
            end
    end.

%% Enforces module privacy on `(__xa_uniq kind expr (quote T))`, checking the type quote only when `chk-types-p` is set.
xa_mod_chk_priv_uniq(Args, Rem, Privmap, Ownmod, ChkTypesP) ->
    _Tok = case (al_truthy(ChkTypesP) andalso
        (is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_pairp(al_cdr(al_cdr(Args)))) of
        true -> xa_mod_chk_priv_quote([al_nth(2, Args)], Privmap, Ownmod);
        false -> true
    end,
    Next = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
        true -> al_cons(al_nth(1, Args), Rem);
        false -> Rem
    end,
    xa_mod_chk_priv_loop_ex(Next, Privmap, Ownmod, ChkTypesP).

%% True when `insts[i..n-1]` contains only `h.const` instructions.
% local
xa_obj_fs_only_const_p(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case (al_str(xa_air_inst_op(al_at(Insts, I))) =:= "h.const") of
            true -> xa_obj_fs_only_const_p(Insts, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% True when `fn` (optional module init top-fn) is trivial: 1 block with only `h.const` and `ret`.
% local
xa_obj_fs_fn_trivial_p(Fn) ->
    Blks = xa_air_fn_blocks(Fn),
    case (not (al_len(Blks) =:= 1)) of
        true -> nil;
        false ->
            B0 = al_at(Blks, 0),
            Tm = xa_air_blk_term(B0),
            Insts = xa_air_blk_insts(B0),
            case (not (Tm =:= nil orelse Tm =:= [])) of
                true ->
                    case (al_str(xa_air_term_op(Tm)) =:= "ret") of
                        true ->
                            xa_obj_fs_only_const_p(Insts, 0, al_len(Insts));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Find AIR-L function by name in `fns`, or nil.
% local
xa_obj_fs_find_fn(Fns, Nm) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> nil;
        false -> case (al_str(xa_air_fn_name(al_car(Fns))) =:= Nm) of
            true -> al_car(Fns);
            false -> xa_obj_fs_find_fn(al_cdr(Fns), Nm)
        end
    end.

%% Fail-closed pre-check for `--freestanding` native `--lib --out-obj`.
% local
xa_obj_fs_validate(Lmod, Cmod0, TopFn, Exps, Exts, Cbs) ->
    Tf = case is_list(TopFn) of
        true -> xa_obj_fs_find_fn(xa_air_mod_funcs(Lmod), TopFn);
        false -> nil
    end,
    case (Exps =:= nil orelse Exps =:= []) of
        true -> error("--freestanding requires at least one export-c declaration");
        false -> case (is_list(Exts) andalso Exts =/= []) of
            true -> error("--freestanding forbids extern-c host imports");
            false -> case (is_list(Cbs) andalso Cbs =/= []) of
                true -> error("--freestanding forbids callback trampolines");
                false -> case al_pairp(xa_cmod_xcmglobord(Cmod0)) of
                    true -> error("--freestanding forbids mutable/global runtime state");
                    false -> case ((not (Tf =:= nil orelse Tf =:= [])) andalso (not al_truthy(xa_obj_fs_fn_trivial_p(Tf)))) of
                        true -> error("--freestanding forbids non-trivial top-level module initialization");
                        false -> true
                    end
                end
            end
        end
    end.

%% Shared static data IR (`8 B` single atomic guard word + `rt_val_t` + 3 NUL-terminated error strings).
% local
xa_obj_fs_data_x64() ->
    [
        [50],
        [0, "rt_lib_fs_guard"],
        [46, 1],
        [0, "rt_val_t"],
        [46, 11],
        [0, "rt_fs_msg_uninit"],
        [48, "alien: library not initialized"],
        [49, 1],
        [50],
        [0, "rt_fs_msg_ovf"],
        [48, "alien: integer argument out of fixnum range"],
        [49, 1],
        [50],
        [0, "rt_fs_msg_shut"],
        [48, "alien: library already shut down"],
        [49, 1],
        [50]
    ].

%% Emit x86-64 freestanding error return sequence for return type `ret-ty` and sentinel `on-err`.
% local
xa_obj_fs_x64_ret_err(RetTy, OnErr, Acc) ->
    V = case is_number(OnErr) of
        true -> OnErr;
        false -> 0
    end,
    case (RetTy =:= "void") of
        true -> al_cons([21], Acc);
        false -> case ((RetTy =:= "f64") orelse (RetTy =:= "f32")) of
            true -> [[21] | al_cons([168, 0, 0], Acc)];
            false -> case (V == 0) of
                true -> [[21] | al_cons([27, 0, 0], Acc)];
                false -> [[21] | al_cons([4, 0, V], Acc)]
            end
        end
    end.

%% Emit the 5 x86-64 freestanding lifecycle exports using one linearizable 7-state atomic word (`rt_lib_fs_guard`).
% local
xa_obj_fs_x64_lifecycle(LibPfx) ->
    Pfx = case is_list(LibPfx) of
        true -> LibPfx;
        false -> ""
    end,
    [
        [0, (Pfx ++ "alien_abi_version")],
        [4, 0, 1],
        [21],
        [0, (Pfx ++ "alien_lib_thread_detach")],
        [27, 0, 0],
        [21],
        [0, (Pfx ++ "alien_last_error")],
        [16, 11, "rt_lib_fs_guard"],
        [10, 11, 2],
        [5, "e", ".Lfs_le_ovf"],
        [10, 11, 5],
        [5, "e", ".Lfs_le_shut"],
        [10, 11, 4],
        [5, "e", ".Lfs_le_un"],
        [10, 11, 6],
        [5, "e", ".Lfs_le_un"],
        [27, 0, 0],
        [21],
        [0, ".Lfs_le_ovf"],
        [15, 0, "rt_fs_msg_ovf"],
        [21],
        [0, ".Lfs_le_shut"],
        [15, 0, "rt_fs_msg_shut"],
        [21],
        [0, ".Lfs_le_un"],
        [15, 0, "rt_fs_msg_uninit"],
        [21],
        [0, (Pfx ++ "alien_lib_shutdown")],
        [15, 10, "rt_lib_fs_guard"],
        [4, 11, 3],
        [73, 10, 0, 11],
        [27, 0, 0],
        [21],
        [0, (Pfx ++ "alien_lib_init")],
        [15, 10, "rt_lib_fs_guard"],
        [0, ".Lfs_init_lp"],
        [2, 0, 10, 0],
        [10, 0, 1],
        [5, "e", ".Lfs_init_go"],
        [10, 0, 4],
        [5, "e", ".Lfs_init_go"],
        [10, 0, 0],
        [5, "e", ".Lfs_init_ok"],
        [10, 0, 2],
        [5, "e", ".Lfs_init_ok"],
        [4, 11, 5],
        [74, 10, 0, 11],
        [5, "ne", ".Lfs_init_lp"],
        [4, 0, -1],
        [21],
        [0, ".Lfs_init_go"],
        [27, 11, 11],
        [74, 10, 0, 11],
        [5, "ne", ".Lfs_init_lp"],
        [0, ".Lfs_init_ok"],
        [27, 0, 0],
        [21]
    ].

%% True when export param list `ps` has at least one 64-bit integer param whose range check sets ZF on `%r11`.
% local
xa_obj_fs_x64_has_chk64_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Fty = xa_be_x64_param_fty(al_car(Ps)),
            ((Fty =:= "i64") orelse (Fty =:= "int") orelse (Fty =:= "u64") orelse (Fty =:= "c-ptr"))
        end) of
            true -> true;
            false -> xa_obj_fs_x64_has_chk64_p(al_cdr(Ps))
        end
    end.

%% Scan AIR-L instructions `i..n-1` of a freestanding pure-scalar helper; returns `(cons ok callees)`.
% local
xa_obj_fs_air_insts_callees(Insts, I, N, FnLblMap, Acc) ->
    case (I >= N) of
        true -> al_cons(true, Acc);
        false ->
            Ins = al_at(Insts, I),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Args = xa_air_inst_args(Ins),
            case ((Op =:= "call") orelse (Op =:= "call.u")) of
                true -> Cnm = xa_air_v_callee_name(Args),
                Clbl = case is_list(Cnm) of
                    true -> xa_obj_resolve_fn_lbl(Cnm, FnLblMap);
                    false -> nil
                end,
                case is_list(Clbl) of
                    true -> xa_obj_fs_air_insts_callees(Insts, al_wrap((I + 1)), N, FnLblMap, al_cons([Clbl], Acc));
                    false -> [nil]
                end;
                false -> case (not al_truthy(xa_be_x64_leaf_air_op_ok_p(Op))) of
                    true -> [nil];
                    false -> case ((Op =:= "h.const") andalso
                        al_truthy(begin
                            A0 = case (is_list(Args) andalso Args =/= []) of
                                true -> al_car(Args);
                                false -> nil
                            end,
                            (not ((is_list(A0) andalso A0 =/= []) andalso
                            ((al_car(A0) =:= 'imm-i') orelse (al_car(A0) =:= 'imm-nil') orelse (al_car(A0) =:= 'imm-t'))))
                        end)) of
                        true -> [nil];
                        false -> xa_obj_fs_air_insts_callees(Insts, al_wrap((I + 1)), N, FnLblMap, Acc)
                    end
                end
            end
    end.

%% Scan AIR-L blocks `b..nb-1` of a freestanding pure-scalar helper; propagates `req-fix` along tailcall edges.
% local
xa_obj_fs_air_blks_callees(Blks, B, Nb, FnLblMap, Vt, ReqFix, Acc) ->
    case (B >= Nb) of
        true -> al_cons(true, Acc);
        false ->
            Blk = al_at(Blks, B),
            Insts = xa_air_blk_insts(Blk),
            Ir = xa_obj_fs_air_insts_callees(Insts, 0, al_len(Insts), FnLblMap, Acc),
            Tm = xa_air_blk_term(Blk),
            Top0 = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> xa_air_term_op(Tm)
            end,
            Top = case is_list(Top0) of
                true -> Top0;
                false -> al_str(Top0)
            end,
            Targs = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            case al_null(al_car(Ir)) of
                true -> [nil];
                false -> case ((Top =:= "ret") andalso (is_list(Targs) andalso Targs =/= []) andalso al_null(al_cdr(Targs))) of
                    true -> Rv = al_car(Targs),
                    RvOk = case (ReqFix =:= nil orelse ReqFix =:= []) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case case (xa_air_v_op_tag(Rv) =:= 'imm-i') of
                                true ->
                                    xa_air_l_fixnum_fits(xa_air_v_op_arg1(Rv));
                                false -> nil
                            end of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case (xa_air_v_op_tag(Rv) =:= var) of
                                        true ->
                                            xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(Rv), Vt), "fix");
                                        false -> nil
                                    end
                            end
                    end,
                    case al_truthy(RvOk) of
                        true -> xa_obj_fs_air_blks_callees(Blks, al_wrap((B + 1)), Nb, FnLblMap, Vt, ReqFix, al_cdr(Ir));
                        false -> [nil]
                    end;
                    false -> case ((Top =:= "jump") orelse (Top =:= "br")) of
                        true -> xa_obj_fs_air_blks_callees(Blks, al_wrap((B + 1)), Nb, FnLblMap, Vt, ReqFix, al_cdr(Ir));
                        false -> case ((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) of
                            true -> Cnm = xa_air_v_callee_name(Targs),
                            Clbl = case is_list(Cnm) of
                                true -> xa_obj_resolve_fn_lbl(Cnm, FnLblMap);
                                false -> nil
                            end,
                            case is_list(Clbl) of
                                true ->
                                    xa_obj_fs_air_blks_callees(
                                        Blks,
                                        al_wrap((B + 1)),
                                        Nb,
                                        FnLblMap,
                                        Vt,
                                        ReqFix,
                                        al_cons(al_cons(Clbl, ReqFix), al_cdr(Ir))
                                    );
                                false -> [nil]
                            end;
                            false -> [nil]
                        end
                    end
                end
            end
    end.

%% Per-export transitive closure of zero-GC pure-scalar helpers; `todo` holds `(lbl . req-fix)` pairs.
% local
xa_obj_fs_air_closure(Todo, Idx, FnLblMap, Vis) ->
    case (Todo =:= nil orelse Todo =:= []) of
        true -> Vis;
        false ->
            Item = al_car(Todo),
            Lbl = al_car(Item),
            Rfx = al_cdr(Item),
            Prev = maps:get(Lbl, Vis, nil),
            case ((Prev =:= fix) orelse
                ((not (Prev =:= nil orelse Prev =:= [])) andalso (Rfx =:= nil orelse Rfx =:= []))) of
                true -> xa_obj_fs_air_closure(al_cdr(Todo), Idx, FnLblMap, Vis);
                false ->
                    Hit = maps:get(Lbl, Idx, nil),
                    case ((Hit =:= nil orelse Hit =:= []) orelse (not (xa_list_len(xa_air_fn_rets(al_car(Hit))) =:= 1))) of
                        true -> nil;
                        false ->
                            Fn = al_car(Hit),
                            Blks = xa_air_fn_blocks(Fn),
                            R = xa_obj_fs_air_blks_callees(Blks, 0, al_len(Blks), FnLblMap, xa_air_fn_valtbl(Fn), Rfx, nil),
                            case al_null(al_car(R)) of
                                true -> nil;
                                false ->
                                    xa_obj_fs_air_closure(
                                        xa_append_fast(al_cdr(R), al_cdr(Todo)),
                                        Idx,
                                        FnLblMap,
                                        al_put(Vis, Lbl, case al_truthy(Rfx) of
                                            true -> fix;
                                            false -> true
                                        end)
                                    )
                            end
                    end
            end
    end.

% local
xa_obj_fs_merge_keys(Ks, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false -> xa_obj_fs_merge_keys(al_cdr(Ks), al_put(Dst, al_car(Ks), true))
    end.

% local
xa_obj_fs_call_sig_ok_p(Params, RetTy) ->
    case al_truthy(xa_be_x64_leaf_sig_ok_td_p(Params, RetTy, nil, 0, 0)) of
        true ->
            ((not al_truthy(xa_be_leaf_has_f64_p(Params))) andalso
                ((RetTy =:= "i64") orelse (RetTy =:= "int") orelse (RetTy =:= "bool") orelse (RetTy =:= "void")));
        false -> nil
    end.

%% Positive opcode allowlist for x86-64 freestanding helper MIR (no indexed heap loads/stores `40..45/190`, no XMM `220`, no `%gs:`, no syscall, no indirect call/jmp).
% local
xa_obj_fs_x64_op_ok_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 1; AlCase_1 =:= 2; AlCase_1 =:= 3; AlCase_1 =:= 4; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 9; AlCase_1 =:= 10; AlCase_1 =:= 11; AlCase_1 =:= 12; AlCase_1 =:= 13; AlCase_1 =:= 14; AlCase_1 =:= 15; AlCase_1 =:= 16; AlCase_1 =:= 18; AlCase_1 =:= 19; AlCase_1 =:= 20; AlCase_1 =:= 21; AlCase_1 =:= 22; AlCase_1 =:= 23; AlCase_1 =:= 24; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 28; AlCase_1 =:= 29; AlCase_1 =:= 30; AlCase_1 =:= 31; AlCase_1 =:= 32; AlCase_1 =:= 33; AlCase_1 =:= 34; AlCase_1 =:= 35; AlCase_1 =:= 36; AlCase_1 =:= 37; AlCase_1 =:= 38; AlCase_1 =:= 39; AlCase_1 =:= 51; AlCase_1 =:= 52; AlCase_1 =:= 56; AlCase_1 =:= 57; AlCase_1 =:= 58; AlCase_1 =:= 61; AlCase_1 =:= 62; AlCase_1 =:= 63; AlCase_1 =:= 64; AlCase_1 =:= 65; AlCase_1 =:= 66; AlCase_1 =:= 67; AlCase_1 =:= 69; AlCase_1 =:= 76; AlCase_1 =:= 77; AlCase_1 =:= 78; AlCase_1 =:= 137; AlCase_1 =:= 138; AlCase_1 =:= 139; AlCase_1 =:= 140; AlCase_1 =:= 141; AlCase_1 =:= 142; AlCase_1 =:= 143; AlCase_1 =:= 144; AlCase_1 =:= 145; AlCase_1 =:= 148; AlCase_1 =:= 163; AlCase_1 =:= 183; AlCase_1 =:= 189; AlCase_1 =:= 191; AlCase_1 =:= 207; AlCase_1 =:= 261; AlCase_1 =:= 263 -> true;
        otherwise -> nil;
        _ -> nil
    end.

% local
xa_obj_fs_x64_csave_p(R) ->
    (is_number(R) andalso ((R =:= 3) orelse (R =:= 5) orelse ((R >= 12) andalso (R =< 15)))).

% local
xa_obj_fs_x64_local_defs(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            xa_obj_fs_x64_local_defs(
                al_cdr(Xs),
                case ((is_list(Ins) andalso Ins =/= []) andalso (al_car(Ins) =:= 0)) of
                    true -> al_put(M, al_nth(1, Ins), true);
                    false -> M
                end
            )
    end.

%% Split control-transfer vs data targets on x86-64 (prevents jumping to `rt_val_t` or loading code labels).
% local
xa_obj_fs_x64_ctl_target(Ins) ->
    Op = case (is_list(Ins) andalso Ins =/= []) of
        true -> al_car(Ins);
        false -> -1
    end,
    case ((Op =:= 5) orelse (Op =:= 6)) of
        true -> al_nth(2, Ins);
        false -> case ((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 9)) of
            true -> al_nth(1, Ins);
            false -> nil
        end
    end.

% local
xa_obj_fs_x64_data_target(Ins) ->
    Op = case (is_list(Ins) andalso Ins =/= []) of
        true -> al_car(Ins);
        false -> -1
    end,
    case ((Op =:= 15) orelse (Op =:= 16)) of
        true -> al_nth(2, Ins);
        false -> case (Op =:= 17) of
            true -> al_nth(1, Ins);
            false -> nil
        end
    end.

% local
xa_obj_fs_x64_dst_reg(Ins) ->
    Op = case (is_list(Ins) andalso Ins =/= []) of
        true -> al_car(Ins);
        false -> -1
    end,
    case ((Op =:= 1) orelse
        (Op =:= 2) orelse
        (Op =:= 4) orelse
        (Op =:= 11) orelse
        (Op =:= 12) orelse
        (Op =:= 14) orelse
        (Op =:= 15) orelse
        (Op =:= 16) orelse
        (Op =:= 23) orelse
        (Op =:= 24) orelse
        (Op =:= 25) orelse
        (Op =:= 26) orelse
        (Op =:= 27) orelse
        (Op =:= 29) orelse
        (Op =:= 30) orelse
        (Op =:= 31) orelse
        (Op =:= 32) orelse
        (Op =:= 33) orelse
        (Op =:= 34) orelse
        (Op =:= 35) orelse
        (Op =:= 36) orelse
        (Op =:= 37) orelse
        (Op =:= 38) orelse
        (Op =:= 56) orelse
        (Op =:= 57) orelse
        (Op =:= 58) orelse
        (Op =:= 61) orelse
        (Op =:= 62) orelse
        (Op =:= 63) orelse
        (Op =:= 64) orelse
        (Op =:= 67) orelse
        (Op =:= 69) orelse
        (Op =:= 77) orelse
        (Op =:= 78) orelse
        (Op =:= 137) orelse
        (Op =:= 138) orelse
        (Op =:= 139) orelse
        (Op =:= 141) orelse
        (Op =:= 143) orelse
        (Op =:= 148) orelse
        (Op =:= 163) orelse
        (Op =:= 183) orelse
        (Op =:= 189) orelse
        (Op =:= 207) orelse
        (Op =:= 261)) of
        true -> al_nth(1, Ins);
        false -> case ((Op =:= 76) orelse (Op =:= 140) orelse (Op =:= 145)) of
            true -> al_nth(2, Ins);
            false -> -1
        end
    end.

%% Parse contiguous x86-64 canonical prologue starting at `(18 5) (1 5 4)` with NO interior labels.
%% Records exact `[rbp + off]` save slot per callee-saved register; forbids any `push` after `sub rsp, N`
%% and requires every prologue store strictly below saved `rbp` (`off <= -8`) and disjoint from prior slots.
% local
xa_obj_fs_x64_parse_prol_saves(Xs, SlotM, SOffs, PushOff, SubSeen) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [SlotM, SOffs, nil];
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> -1
            end,
            case ((not al_truthy(SubSeen)) andalso
                (Op =:= 20) andalso
                (not al_truthy(xa_obj_fs_off_hits_slot_p(PushOff, SOffs)))) of
                true -> xa_obj_fs_x64_parse_prol_saves(
                    al_cdr(Xs),
                    SlotM,
                    al_cons(PushOff, SOffs),
                    al_wrap((PushOff - 8)),
                    nil
                );
                false -> case ((not al_truthy(SubSeen)) andalso
                    (Op =:= 18) andalso
                    (not al_truthy(xa_obj_fs_off_hits_slot_p(PushOff, SOffs)))) of
                    true -> xa_obj_fs_x64_parse_prol_saves(
                        al_cdr(Xs),
                        al_put(SlotM, al_nth(1, Ins), PushOff),
                        al_cons(PushOff, SOffs),
                        al_wrap((PushOff - 8)),
                        nil
                    );
                    false -> case ((Op =:= 12) andalso (al_nth(1, Ins) =:= 4)) of
                        true -> xa_obj_fs_x64_parse_prol_saves(al_cdr(Xs), SlotM, SOffs, PushOff, true);
                        false -> case ((Op =:= 3) andalso
                            (al_nth(1, Ins) =:= 5) andalso
                            al_truthy(xa_obj_fs_x64_csave_p(al_nth(3, Ins))) andalso
                            is_number(al_nth(2, Ins)) andalso
                            (al_nth(2, Ins) =< -8) andalso
                            (not al_truthy(xa_obj_fs_off_hits_slot_p(al_nth(2, Ins), SOffs)))) of
                            true -> xa_obj_fs_x64_parse_prol_saves(
                                al_cdr(Xs),
                                al_put(SlotM, al_nth(3, Ins), al_nth(2, Ins)),
                                al_cons(al_nth(2, Ins), SOffs),
                                PushOff,
                                SubSeen
                            );
                            false -> [SlotM, SOffs, Xs]
                        end
                    end
                end
            end
    end.

% local
xa_obj_fs_x64_parse_prol(Fr) ->
    case ((is_list(Fr) andalso Fr =/= []) andalso
        al_pairp(al_cdr(Fr)) andalso
        (al_car(Fr) =:= [18, 5]) andalso
        (al_nth(1, Fr) =:= [1, 5, 4])) of
        true -> xa_obj_fs_x64_parse_prol_saves(al_cdr(al_cdr(Fr)), #{}, nil, -8, nil);
        false -> nil
    end.

%% Walk backwards from epilogue teardown; first-seen (last-before-ret) load per register is its final architectural value.
% local
xa_obj_fs_x64_collect_restores(RevPrev, M) ->
    case (RevPrev =:= nil orelse RevPrev =:= []) of
        true -> M;
        false ->
            Ins = al_car(RevPrev),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> -1
            end,
            case ((Op =:= 2) andalso
                (al_nth(2, Ins) =:= 5) andalso
                al_truthy(xa_obj_fs_x64_csave_p(al_nth(1, Ins)))) of
                true ->
                    R = al_nth(1, Ins),
                    xa_obj_fs_x64_collect_restores(
                        al_cdr(RevPrev),
                        case maps:is_key(R, M) of
                            true -> M;
                            false -> al_put(M, R, al_nth(3, Ins))
                        end
                    );
                false -> M
            end
    end.

% local
xa_obj_fs_slots_match_p(Ks, SlotM, RestM) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case (maps:get(al_car(Ks), RestM, nil) =:= maps:get(al_car(Ks), SlotM, nil)) of
            true -> xa_obj_fs_slots_match_p(al_cdr(Ks), SlotM, RestM);
            false -> nil
        end
    end.

%% Check overlap of an 8-byte slot `[off, off+8)` against accumulated saved slot offsets `offs`.
% local
xa_obj_fs_off_hits_slot_p(Off, Offs) ->
    case (Offs =:= nil orelse Offs =:= []) of
        true -> nil;
        false -> case ((Off < al_wrap((al_car(Offs) + 8))) andalso (al_wrap((Off + 8)) > al_car(Offs))) of
            true -> true;
            false -> xa_obj_fs_off_hits_slot_p(Off, al_cdr(Offs))
        end
    end.

%% Truncate an audited block's instructions immediately after its first `ret` or unconditional `jmp`/`b`
%% so zero dead trailing instructions after a terminator can ever enter `.text` unaudited.
% local
xa_obj_fs_trim_block(Xs, IsA64, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            TermP = case al_truthy(IsA64) of
                true -> ((Op =:= ret) orelse (Op =:= b));
                false -> (is_number(Op) andalso ((Op =:= 21) orelse (Op =:= 7) orelse (Op =:= 8)))
            end,
            case al_truthy(TermP) of
                true -> lists:reverse(al_cons(Ins, Acc));
                false -> xa_obj_fs_trim_block(al_cdr(Xs), IsA64, al_cons(Ins, Acc))
            end
    end.

%% Re-emit ONLY CFG-audited reachable blocks (trimmed at their audited terminator) in layout order.
% local
xa_obj_fs_keep_seen_blks(Blks, Seen, IsA64, Acc) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> xa_obj_flatten_irs_rev(lists:reverse(Acc), nil);
        false ->
            B = al_car(Blks),
            Lbl = al_car(B),
            case maps:is_key(Lbl, Seen) of
                true ->
                    Hdr = case al_truthy(IsA64) of
                        true -> [lbl, Lbl];
                        false -> [0, Lbl]
                    end,
                    xa_obj_fs_keep_seen_blks(
                        al_cdr(Blks),
                        Seen,
                        IsA64,
                        al_cons(al_cons(Hdr, xa_obj_fs_trim_block(al_cdr(B), IsA64, nil)), Acc)
                    );
                false -> xa_obj_fs_keep_seen_blks(al_cdr(Blks), Seen, IsA64, Acc)
            end
    end.

%% 2-state CFG frame proof for x86-64 helpers: every reachable block has a unique frame state (`'pre` or `'framed`).
%% Pre-frame blocks may not write callee-saved GPRs or call; entering canonical prologue transitions `'pre -> 'framed`;
%% framed blocks preserve `rbp` and saved `[rbp+off]` slots immutably, allow `call` only to `need`, and restore exact slots on exit.
% local
xa_obj_fs_x64_blk_step(Xs, St, SlotM, SOffs, CodeOk, Need, Prev, Succs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [true, St, SlotM, SOffs, Succs];
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> -1
            end,
            case ((St =:= pre) andalso (Ins =:= [18, 5])) of
                true ->
                    Pr = xa_obj_fs_x64_parse_prol(Xs),
                    case (Pr =:= nil orelse Pr =:= []) of
                        true -> [nil, "non-canonical x86-64 prologue"];
                        false ->
                            xa_obj_fs_x64_blk_step(
                                al_nth(2, Pr),
                                framed,
                                al_nth(0, Pr),
                                al_nth(1, Pr),
                                CodeOk,
                                Need,
                                nil,
                                Succs
                            )
                    end;
                false ->
                    Ctl = xa_obj_fs_x64_ctl_target(Ins),
                    Dat = xa_obj_fs_x64_data_target(Ins),
                    Dst = xa_obj_fs_x64_dst_reg(Ins),
                    IsJcc = ((Op =:= 5) orelse (Op =:= 6)),
                    IsJmp = ((Op =:= 7) orelse (Op =:= 8)),
                    IsCall = (Op =:= 9),
                    IsTail = case al_truthy(IsJmp) of true -> (is_list(Ctl) andalso maps:is_key(Ctl, Need)); false -> nil end,
                    IsExit = case (Op =:= 21) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> IsTail end,
                    IsStore = ((Op =:= 3) orelse (Op =:= 39) orelse (Op =:= 142) orelse (Op =:= 144)),
                    BadStore = case al_truthy(IsStore) of
                        true ->
                            case (not (St =:= framed)) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case (not (al_nth(1, Ins) =:= 5)) of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            case (not is_number(al_nth(2, Ins))) of
                                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                _ ->
                                                    case (al_nth(2, Ins) > -8) of
                                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                        _ ->
                                                            xa_obj_fs_off_hits_slot_p(al_nth(2, Ins), SOffs)
                                                    end
                                            end
                                    end
                            end;
                        false -> nil
                    end,
                    IsEpilMovRsp = ((St =:= framed) andalso
                        (Ins =:= [1, 4, 5]) andalso
                        al_pairp(al_cdr(Xs)) andalso
                        (al_car(al_cdr(Xs)) =:= [19, 5])),
                    IsEpilPop = case (St =:= framed) of
                        true ->
                            case (Ins =:= [19, 5]) of
                                true ->
                                    case al_pairp(al_cdr(Xs)) of
                                        true ->
                                            begin
                                                Nx = al_car(al_cdr(Xs)),
                                                Nop = case (is_list(Nx) andalso Nx =/= []) of
                                                    true -> al_car(Nx);
                                                    false -> -1
                                                end,
                                                ((Nop =:= 21) orelse
                                                    (((Nop =:= 7) orelse (Nop =:= 8)) andalso
                                                        is_list(al_nth(1, Nx)) andalso
                                                        maps:is_key(al_nth(1, Nx), Need)))
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    EpilOk = case ((not (St =:= framed)) orelse (not al_truthy(IsExit))) of
                        true -> true;
                        false ->
                            case (is_list(Prev) andalso Prev =/= []) of
                                true ->
                                    case al_pairp(al_cdr(Prev)) of
                                        true ->
                                            case (al_car(Prev) =:= [19, 5]) of
                                                true ->
                                                    case (al_nth(1, Prev) =:= [1, 4, 5]) of
                                                        true ->
                                                            xa_obj_fs_slots_match_p(
                                                                maps:keys(SlotM),
                                                                SlotM,
                                                                xa_obj_fs_x64_collect_restores(al_cdr(al_cdr(Prev)), #{})
                                                            );
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end,
                    Err = case (not al_truthy(xa_obj_fs_x64_op_ok_p(Op))) of
                        true -> ("disallowed opcode " ++ al_str(Op));
                        false -> case (al_truthy(IsCall) andalso ((not is_list(Ctl)) orelse (not maps:is_key(Ctl, Need)))) of
                            true -> "call target outside audited helpers";
                            false -> case ((not al_truthy(IsCall)) andalso is_list(Ctl) andalso (not maps:is_key(Ctl, CodeOk))) of
                                true -> ("disallowed ctl target " ++ Ctl);
                                false -> case (is_list(Dat) andalso (not ((Op =:= 16) andalso (Dat =:= "rt_val_t")))) of
                                    true -> ("disallowed data target " ++ Dat);
                                    false -> case ((St =:= pre) andalso
                                        ((Op =:= 18) orelse (Op =:= 19) orelse (Op =:= 20) orelse al_truthy(IsCall))) of
                                        true -> "stack/call before prologue";
                                        false -> case ((St =:= pre) andalso (Dst =:= 4)) of
                                            true -> "clobbered rsp before prologue";
                                            false -> case ((St =:= pre) andalso al_truthy(xa_obj_fs_x64_csave_p(Dst))) of
                                                true -> ("pre-frame csave write " ++ al_str(Dst));
                                                false -> case ((St =:= framed) andalso
                                                    ((Op =:= 18) orelse (Op =:= 20) orelse ((Op =:= 19) andalso (not al_truthy(IsEpilPop))))) of
                                                    true -> "unbalanced push/pop";
                                                    false -> case ((St =:= framed) andalso (Dst =:= 5)) of
                                                        true -> "clobbered rbp";
                                                        false -> case ((St =:= framed) andalso (Dst =:= 4) andalso (not al_truthy(IsEpilMovRsp))) of
                                                            true -> "clobbered rsp";
                                                            false -> case al_truthy(BadStore) of
                                                                true -> "store outside framed local spill slots";
                                                                false -> case ((St =:= framed) andalso
                                                                    al_truthy(xa_obj_fs_x64_csave_p(Dst)) andalso
                                                                    (not maps:is_key(Dst, SlotM))) of
                                                                    true -> ("unsaved csave reg " ++ al_str(Dst));
                                                                    false -> case (not al_truthy(EpilOk)) of
                                                                        true -> "missing/mismatched epilogue restore";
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
                    end,
                    case (not (Err =:= nil orelse Err =:= [])) of
                        true -> [nil, (Err ++ " in " ++ al_str(Ins))];
                        false -> case al_truthy(IsExit) of
                            true -> [true, St, SlotM, SOffs, Succs];
                            false -> case (al_truthy(IsJmp) andalso (not (Ctl =:= nil orelse Ctl =:= []))) of
                                true -> [true, St, SlotM, SOffs, al_cons([Ctl, St, SlotM, SOffs], Succs)];
                                false -> case (al_truthy(IsJcc) andalso (not (Ctl =:= nil orelse Ctl =:= []))) of
                                    true -> xa_obj_fs_x64_blk_step(
                                        al_cdr(Xs),
                                        St,
                                        SlotM,
                                        SOffs,
                                        CodeOk,
                                        Need,
                                        al_cons(Ins, Prev),
                                        al_cons([Ctl, St, SlotM, SOffs], Succs)
                                    );
                                    false -> xa_obj_fs_x64_blk_step(al_cdr(Xs), St, SlotM, SOffs, CodeOk, Need, al_cons(Ins, Prev), Succs)
                                end
                            end
                        end
                    end
            end
    end.

% local
xa_obj_fs_x64_cfg_audit(Wl, Bmap, Nmap, CodeOk, Need, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> al_cons(true, Seen);
        false ->
            It = al_car(Wl),
            Lbl = al_nth(0, It),
            St = al_nth(1, It),
            Sm = al_nth(2, It),
            So = al_nth(3, It),
            Prev = maps:get(Lbl, Seen, nil),
            case (not (Prev =:= nil orelse Prev =:= [])) of
                true -> case ((al_nth(0, Prev) =:= St) andalso (al_nth(1, Prev) =:= Sm) andalso (al_nth(2, Prev) =:= So)) of
                    true -> xa_obj_fs_x64_cfg_audit(al_cdr(Wl), Bmap, Nmap, CodeOk, Need, Seen);
                    false -> al_cons(nil, ("frame-state conflict at block " ++ al_str(Lbl)))
                end;
                false -> case (not maps:is_key(Lbl, Bmap)) of
                    true -> al_cons(nil, ("missing local block " ++ al_str(Lbl)));
                    false -> Ins = maps:get(Lbl, Bmap, nil),
                    R = xa_obj_fs_x64_blk_step(Ins, St, Sm, So, CodeOk, Need, nil, nil),
                    case al_null(al_car(R)) of
                        true -> al_cons(nil, al_nth(1, R));
                        false ->
                            FtP = begin
                                Rv = lists:reverse(Ins),
                                case (Rv =:= nil orelse Rv =:= []) of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        begin
                                            Op = case al_pairp(al_car(Rv)) of
                                                true -> al_car(al_car(Rv));
                                                false -> -1
                                            end,
                                            ((not (Op =:= 21)) andalso (not (Op =:= 7)) andalso (not (Op =:= 8)))
                                        end
                                end
                            end,
                            Nxt = case al_truthy(FtP) of
                                true -> maps:get(Lbl, Nmap, nil);
                                false -> nil
                            end,
                            Wl1 = case (Nxt =:= nil orelse Nxt =:= []) of
                                true -> al_cdr(Wl);
                                false -> al_cons([Nxt, al_nth(1, R), al_nth(2, R), al_nth(3, R)], al_cdr(Wl))
                            end,
                            xa_obj_fs_x64_cfg_audit(
                                xa_append_fast(al_nth(4, R), Wl1),
                                Bmap,
                                Nmap,
                                CodeOk,
                                Need,
                                al_put(Seen, Lbl, [St, Sm, So])
                            )
                    end
                end
            end
    end.

% local
xa_obj_fs_x64_strip_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_be_x64_leaf_stack_chk_p(Xs)) of
            true -> xa_obj_fs_x64_strip_loop(al_cdr(al_cdr(al_cdr(Xs))), Acc);
            false -> case (al_car(Xs) =:= [150, 224, 0]) of
                true -> xa_obj_fs_x64_strip_loop(al_cdr(Xs), Acc);
                false -> xa_obj_fs_x64_strip_loop(al_cdr(Xs), al_cons(al_car(Xs), Acc))
            end
        end
    end.

% local
xa_obj_fs_x64_strip_fn(Ir, Need) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse
        (not al_pairp(al_car(Ir))) orelse
        (not (al_car(al_car(Ir)) =:= 0))) of
        true -> al_cons(nil, "missing entry label");
        false ->
            Hdr = al_car(Ir),
            Flbl = al_nth(1, Hdr),
            B0 = xa_be_x64_leaf_strip_dbg(al_cdr(Ir), nil),
            B1 = xa_obj_fs_x64_strip_loop(B0, nil),
            CodeOk = xa_obj_fs_x64_local_defs(Ir, Need),
            Blks = xa_be_x64_leaf_split(B1, Flbl, nil, nil),
            Bmap = xa_be_x64_leaf_blk_map(Blks, #{}),
            Nmap = xa_be_x64_leaf_next_map(Blks, #{}),
            Ar = case (B1 =:= nil orelse B1 =:= []) of
                true -> al_cons(nil, "empty body");
                false -> xa_obj_fs_x64_cfg_audit([[Flbl, pre, #{}, nil]], Bmap, Nmap, CodeOk, Need, #{})
            end,
            case al_truthy(al_car(Ar)) of
                true -> al_cons(true, xa_obj_fs_keep_seen_blks(Blks, al_cdr(Ar), nil, nil));
                false -> Ar
            end
    end.

% local
xa_obj_fs_x64_ext_refs(Insts, DefM, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Insts),
            C = xa_obj_fs_x64_ctl_target(Ins),
            D = xa_obj_fs_x64_data_target(Ins),
            Lbl = case is_list(C) of
                true -> C;
                false -> D
            end,
            xa_obj_fs_x64_ext_refs(
                al_cdr(Insts),
                DefM,
                case (is_list(Lbl) andalso al_null(maps:get(Lbl, DefM, nil))) of
                    true -> al_cons(Lbl, Acc);
                    false -> Acc
                end
            )
    end.

%% Drop trailing `(141 0)` (`movzbl %al, %eax`) before `(21)` (`ret`) in a straight-line body when `%rax` is already 0 on entry
%% and untouched before `(140 cc 0)` (proven by `nn-fast-p` + `nnz-p` where every edge to `l-tag` has `%rax == 0`).
% local
xa_obj_fs_x64_drop_rax0_zext(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Xs)) =:= 140) andalso
            (al_nth(2, al_car(Xs)) =:= 0) andalso
            al_pairp(al_cdr(Xs)) andalso
            (al_car(al_cdr(Xs)) =:= [141, 0]) andalso
            al_pairp(al_cdr(al_cdr(Xs))) andalso
            (al_car(al_cdr(al_cdr(Xs))) =:= [21]) andalso
            al_null(al_cdr(al_cdr(al_cdr(Xs))))) of
            true -> lists:reverse([[21] | al_cons(al_car(Xs), Acc)]);
            false -> case al_truthy(begin
                Op = al_car(al_car(Xs)),
                ((Op =:= 0) orelse
                    (Op =:= 5) orelse
                    (Op =:= 6) orelse
                    (Op =:= 7) orelse
                    (Op =:= 8) orelse
                    (Op =:= 9) orelse
                    (Op =:= 21))
            end) of
                true -> nil;
                false -> M = xa_be_x64_ccw_ins_gpr_mask(al_car(Xs)),
                case ((M >= 0) andalso ((M band 1) =:= 0)) of
                    true -> xa_obj_fs_x64_drop_rax0_zext(al_cdr(Xs), al_cons(al_car(Xs), Acc));
                    false -> nil
                end
            end
        end
    end.

%% Reuse entry-proven `%r11 == 0` in straight-line freestanding leaf body: replace `(163 u u)` + `(76 cc d u)` with `(76 cc d 11)`
%% when `r11` is otherwise unused and `u` is only read by `(76 cc d u)`. Returns rewritten body or original `body`.
% local
xa_obj_fs_x64_r11_ok_p(Xs, U) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (al_car(Xs) =:= [21]) of
            true -> al_null(al_cdr(Xs));
            false -> case al_truthy(begin
                Op = al_car(al_car(Xs)),
                ((Op =:= 0) orelse
                    (Op =:= 5) orelse
                    (Op =:= 6) orelse
                    (Op =:= 7) orelse
                    (Op =:= 8) orelse
                    (Op =:= 9) orelse
                    (Op =:= 21))
            end) of
                true -> nil;
                false -> case ((al_car(al_car(Xs)) =:= 76) andalso
                    (al_nth(3, al_car(Xs)) =:= U) andalso
                    (not (al_nth(2, al_car(Xs)) =:= U)) andalso
                    (not (al_nth(2, al_car(Xs)) =:= 11))) of
                    true -> xa_obj_fs_x64_r11_ok_p(al_cdr(Xs), U);
                    false -> M = xa_be_x64_ccw_ins_gpr_mask(al_car(Xs)),
                    case ((M >= 0) andalso
                        ((M band al_wrap((1 bsl 11))) =:= 0) andalso
                        ((M band al_wrap((1 bsl (U band 63)))) =:= 0)) of
                        true -> xa_obj_fs_x64_r11_ok_p(al_cdr(Xs), U);
                        false -> nil
                    end
                end
            end
        end
    end.

% local
xa_obj_fs_x64_r11_rw(Xs, U, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            xa_obj_fs_x64_r11_rw(
                al_cdr(Xs),
                U,
                al_cons(case ((al_car(Ins) =:= 76) andalso (al_nth(3, Ins) =:= U)) of
                    true -> [76, al_nth(1, Ins), al_nth(2, Ins), 11];
                    false -> Ins
                end, Acc)
            )
    end.

% local
xa_obj_fs_x64_reuse_r11_zero(Xs, Pre) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Xs)) =:= 163) andalso
            (al_nth(1, al_car(Xs)) =:= al_nth(2, al_car(Xs))) andalso
            (not (al_nth(1, al_car(Xs)) =:= 0)) andalso
            (not (al_nth(1, al_car(Xs)) =:= 11)) andalso
            al_truthy(xa_obj_fs_x64_r11_ok_p(al_cdr(Xs), al_nth(1, al_car(Xs))))) of
            true -> xa_rev_prepend(Pre, xa_obj_fs_x64_r11_rw(al_cdr(Xs), al_nth(1, al_car(Xs)), nil));
            false -> case ((al_car(al_car(Xs)) =:= 4) andalso (not (al_nth(1, al_car(Xs)) =:= 11))) of
                true -> xa_obj_fs_x64_reuse_r11_zero(al_cdr(Xs), al_cons(al_car(Xs), Pre));
                false -> nil
            end
        end
    end.

%% Emit one x86-64 freestanding export trampoline: single-load fast path + linearizable single-word atomic CAS slow path.
% local
xa_obj_fs_x64_tramp(D, Flbl, Idx, FnLblMap, Td, Need) ->
    CSym = xa_ffi_exp_c_sym(D),
    Params = xa_ffi_exp_params(D),
    RetTy = al_str(xa_ffi_exp_ret(D)),
    OnErr = xa_ffi_exp_on_error(D),
    UntagR = xa_be_x64_leaf_untag_clone_try_ex(D, Flbl, Idx, Td),
    Untag0 = case (UntagR =:= nil orelse UntagR =:= []) of
        true -> nil;
        false -> al_car(UntagR)
    end,
    NnzP = case (not (UntagR =:= nil orelse UntagR =:= [])) of true -> al_cdr(UntagR); false -> nil end,
    Clone0 = case (Untag0 =:= nil orelse Untag0 =:= []) of
        true -> xa_be_x64_leaf_clone_try(D, Flbl, Idx, Td);
        false -> Untag0
    end,
    UntagP = (not (Untag0 =:= nil orelse Untag0 =:= [])),
    ClRes = case (not (Clone0 =:= nil orelse Clone0 =:= [])) of
        true -> al_cons(Clone0, Need);
        false -> case (not al_truthy(xa_obj_fs_call_sig_ok_p(Params, RetTy))) of
            true -> nil;
            false -> ReqFx = ((RetTy =:= "i64") orelse (RetTy =:= "int")),
            Cl = xa_obj_fs_air_closure([al_cons(Flbl, ReqFx)], Idx, FnLblMap, #{}),
            case (Cl =:= nil orelse Cl =:= []) of
                true -> nil;
                false ->
                    al_cons(xa_append_fast(
    [[18, 5], [9, Flbl], [19, 5]],
    xa_append_fast(xa_be_x64_leaf_ret_conv(RetTy), [[21]])
), xa_obj_fs_merge_keys(maps:keys(Cl), Need))
            end
        end
    end,
    case (ClRes =:= nil orelse ClRes =:= []) of
        true -> error(("--freestanding requires zero-GC pure-scalar exports (failed on " ++ CSym ++ ")"));
        false ->
            Body0 = al_car(ClRes),
            Need1 = al_cdr(ClRes),
            Has64 = xa_obj_fs_x64_has_chk64_p(Params),
            NnFastP = case al_truthy(UntagP) of
                true ->
                    case al_truthy(Has64) of true -> (xa_list_len(Params) =< 5); false -> nil end;
                false -> nil
            end,
            Body1 = case (al_truthy(NnFastP) andalso
                al_truthy(NnzP) andalso
                (is_list(Body0) andalso Body0 =/= []) andalso
                (al_car(al_car(Body0)) =:= 0)) of
                true ->
                    Dz = xa_obj_fs_x64_drop_rax0_zext(al_cdr(Body0), nil),
                    case (Dz =:= nil orelse Dz =:= []) of
                        true -> Body0;
                        false -> al_cons(al_car(Body0), Dz)
                    end;
                false -> Body0
            end,
            Body = case (al_truthy(NnFastP) andalso
                (is_list(Body1) andalso Body1 =/= []) andalso
                (al_car(al_car(Body1)) =:= 0)) of
                true ->
                    Rz = xa_obj_fs_x64_reuse_r11_zero(al_cdr(Body1), nil),
                    case (Rz =:= nil orelse Rz =:= []) of
                        true -> Body1;
                        false -> al_cons(al_car(Body1), Rz)
                    end;
                false -> Body1
            end,
            LSlow = (".Lfs_slow_" ++ CSym),
            LOvf = (".Lfs_ovf_" ++ CSym),
            LTag = (".Lfs_tag_" ++ CSym),
            LOk = case al_truthy(NnzP) of
                true -> (".Lfs_ok_" ++ CSym);
                false -> LTag
            end,
            LUninit = (".Lfs_uninit_" ++ CSym),
            LSh = (".Lfs_sh_" ++ CSym),
            LRetu = (".Lfs_retu_" ++ CSym),
            G0a = [[16, 11, "rt_lib_fs_guard"] | [[0, CSym] | [[51]]]],
            G0 = case al_truthy(Has64) of
                true -> G0a;
                false -> al_cons([10, 11, 0], G0a)
            end,
            G1 = al_cons([5, "ne", LSlow], case al_truthy(NnFastP) of
    true -> xa_be_x64_leaf_chk_nn_args(Params, G0);
    false -> xa_be_x64_leaf_chk_args_td(Params, nil, G0)
end),
            G2 = case al_truthy(UntagP) of
                true -> al_cons([0, LTag], G1);
                false -> xa_be_x64_leaf_tag_args_td(Params, 0, 0, 0, nil, al_cons([0, LTag], G1))
            end,
            S0 = [[27, 11, 11] | [[0, LSlow]]],
            S1 = case al_truthy(Has64) of
                true -> al_cons([5, "ne", LOvf], xa_be_x64_leaf_chk_args_td(Params, nil, S0));
                false -> S0
            end,
            S1b = case al_truthy(NnFastP) of
                true ->
                    _Th1 = S1,
                    _Th2 = al_cons([16, 0, "rt_lib_fs_guard"], _Th1),
                    _Th3 = al_cons([10, 0, 0], _Th2),
                    al_cons([5, "e", LOk], _Th3);
                false -> S1
            end,
            S1c = begin
                _Th1_1 = S1b,
                _Th2_1 = al_cons([15, 10, "rt_lib_fs_guard"], _Th1_1),
                _Th3_1 = al_cons([4, 0, 2], _Th2_1),
                _Th4 = al_cons([27, 11, 11], _Th3_1),
                _Th5 = al_cons([74, 10, 0, 11], _Th4),
                _Th6 = al_cons([5, "e", LOk], _Th5),
                _Th7 = al_cons([10, 0, 0], _Th6),
                _Th8 = al_cons([5, "e", LOk], _Th7),
                al_cons([7, LUninit], _Th8)
            end,
            S1d = case al_truthy(NnzP) of
                true ->
                    _Th1_2 = S1c,
                    _Th2_2 = al_cons([0, LOk], _Th1_2),
                    _Th3_2 = xa_be_x64_leaf_nn_test_rax(Params, 0, nil, _Th2_2),
                    _Th4_1 = al_cons([5, "e", LTag], _Th3_2),
                    _Th5_1 = al_cons([27, 0, 0], _Th4_1),
                    al_cons([21], _Th5_1);
                false -> S1c
            end,
            S2 = begin
                _Th1_3 = S1d,
                _Th2_3 = al_cons([0, LOvf], _Th1_3),
                _Th3_3 = al_cons([15, 10, "rt_lib_fs_guard"], _Th2_3),
                _Th4_2 = al_cons([27, 0, 0], _Th3_3),
                _Th5_2 = al_cons([4, 11, 2], _Th4_2),
                _Th6_1 = al_cons([74, 10, 0, 11], _Th5_2),
                _Th7_1 = al_cons([5, "e", LRetu], _Th6_1),
                _Th8_1 = al_cons([10, 0, 2], _Th7_1),
                _Th9 = al_cons([5, "e", LRetu], _Th8_1),
                _Th10 = al_cons([0, LUninit], _Th9),
                _Th11 = al_cons([10, 0, 1], _Th10),
                _Th12 = al_cons([5, "ne", LSh], _Th11),
                _Th13 = al_cons([4, 11, 4], _Th12),
                _Th14 = al_cons([74, 10, 0, 11], _Th13),
                _Th15 = al_cons([5, "ne", LSlow], _Th14),
                _Th16 = al_cons([7, LRetu], _Th15),
                _Th17 = al_cons([0, LSh], _Th16),
                _Th18 = al_cons([10, 0, 3], _Th17),
                _Th19 = al_cons([5, "e", (LSh ++ "_w")], _Th18),
                _Th20 = al_cons([10, 0, 5], _Th19),
                _Th21 = al_cons([5, "ne", LRetu], _Th20),
                _Th22 = al_cons([0, (LSh ++ "_w")], _Th21),
                _Th23 = al_cons([4, 11, 6], _Th22),
                _Th24 = al_cons([74, 10, 0, 11], _Th23),
                _Th25 = al_cons([5, "ne", LSlow], _Th24),
                _Th26 = al_cons([0, LRetu], _Th25),
                xa_obj_fs_x64_ret_err(RetTy, OnErr, _Th26)
            end,
            al_cons(xa_rev_prepend(G2, xa_append_fast(Body, lists:reverse(S2))), Need1)
    end.

% local
xa_obj_fs_x64_emit_helpers(UIrs, Need, Acc) ->
    case (UIrs =:= nil orelse UIrs =:= []) of
        true -> xa_obj_flatten_irs_rev(lists:reverse(Acc), nil);
        false ->
            Ir = al_car(UIrs),
            Lbl = case ((is_list(Ir) andalso Ir =/= []) andalso
                al_pairp(al_car(Ir)) andalso
                (al_car(al_car(Ir)) =:= 0)) of
                true -> al_nth(1, al_car(Ir));
                false -> nil
            end,
            case (is_list(Lbl) andalso maps:is_key(Lbl, Need)) of
                true ->
                    St = xa_obj_fs_x64_strip_fn(Ir, Need),
                    case al_null(al_car(St)) of
                        true -> error(("--freestanding rejected non-freestanding x86-64 helper " ++ (Lbl ++ (": " ++ al_cdr(St)))));
                        false -> xa_obj_fs_x64_emit_helpers(al_cdr(UIrs), Need, al_cons(al_cdr(St), Acc))
                    end;
                false -> xa_obj_fs_x64_emit_helpers(al_cdr(UIrs), Need, Acc)
            end
    end.

% local
xa_obj_fs_x64_tramps_loop(Exps, FnLblMap, Idx, Td, Need, Acc) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> al_cons(xa_obj_flatten_irs_rev(lists:reverse(Acc), nil), Need);
        false ->
            D = al_car(Exps),
            Flbl = xa_obj_resolve_fn_lbl(xa_ffi_exp_alien_fn(D), FnLblMap),
            R = xa_obj_fs_x64_tramp(D, Flbl, Idx, FnLblMap, Td, Need),
            xa_obj_fs_x64_tramps_loop(al_cdr(Exps), FnLblMap, Idx, Td, al_cdr(R), al_cons(al_car(R), Acc))
    end.

%% Emit a freestanding zero-GC, zero-libc, `0`-undefined-symbol x86-64-linux ELF64 `.o` object.
% !caps: (!fs-ro !try)
xa_obj_emit_x64_freestanding(Lmod1, Cmod0, TopFn, Exps, Exts, Cbs, LibPfx, TgtDesc, FnLblMap, UIrs) ->
    _V = xa_obj_fs_validate(Lmod1, Cmod0, TopFn, Exps, Exts, Cbs),
    Idx = xa_be_x64_leaf_index(xa_air_mod_funcs(Lmod1), UIrs, #{}),
    LifeIr = xa_obj_fs_x64_lifecycle(LibPfx),
    Tr = xa_obj_fs_x64_tramps_loop(Exps, FnLblMap, Idx, TgtDesc, #{}, nil),
    HelpIr = xa_obj_fs_x64_emit_helpers(UIrs, al_cdr(Tr), nil),
    Ncode = xa_norm_insts(xa_append_fast(LifeIr, xa_append_fast(al_car(Tr), HelpIr))),
    Ndata = xa_norm_insts(xa_obj_fs_data_x64()),
    DefM = begin
        _Th1 = #{},
        _Th2 = xa_obj_x64_collect_defs(Ncode, _Th1),
        xa_obj_x64_collect_defs(Ndata, _Th2)
    end,
    ExtSyms = xa_obj_fs_x64_ext_refs(Ncode, DefM, nil),
    _Z = case (ExtSyms =:= nil orelse ExtSyms =:= []) of
        true -> true;
        false -> error(("--freestanding internal error: unresolved external symbols: " ++ al_str(ExtSyms)))
    end,
    Gdefs = xa_append_fast(xa_obj_life_names_opt(LibPfx, nil), xa_obj_export_c_syms(Exps, nil)),
    Bopts = [
        al_cons('lib-p', true),
        al_cons('lib-pfx', case is_list(LibPfx) of
            true -> LibPfx;
            false -> ""
        end),
        ['rt-bss-labels'],
        ['tc-r15'],
        [win64],
        al_cons(target, TgtDesc)
    ],
    Bundle = xa_emit_x64_obj_bundle_opts(Ncode, Ndata, 0, Gdefs, nil, Bopts),
    xa_obj_emit_elf_with_dbg(Bundle, Cmod0, TgtDesc).

%% Emit AArch64 freestanding error return sequence for return type `ret-ty` and sentinel `on-err`.
% local
xa_obj_fs_a64_ret_err(RetTy, OnErr, Acc) ->
    V = case is_number(OnErr) of
        true -> OnErr;
        false -> 0
    end,
    case (RetTy =:= "void") of
        true -> al_cons([ret], Acc);
        false -> case ((RetTy =:= "f64") orelse (RetTy =:= "f32")) of
            true -> [[ret] | [['fmov-dx', 0, 0] | al_cons([movz, 0, 0, 0], Acc)]];
            false -> al_cons([ret], xa_be_a64_emit_imm64_onto(0, V, Acc))
        end
    end.

%% Emit the 5 AArch64 freestanding lifecycle exports using one linearizable 7-state atomic word (`rt_lib_fs_guard`).
% local
xa_obj_fs_a64_lifecycle(LibPfx) ->
    Pfx = case is_list(LibPfx) of
        true -> LibPfx;
        false -> ""
    end,
    [
        [lbl, (Pfx ++ "alien_abi_version")],
        [movz, 0, 1, 0],
        [ret],
        [lbl, (Pfx ++ "alien_lib_thread_detach")],
        [movz, 0, 0, 0],
        [ret],
        [lbl, (Pfx ++ "alien_last_error")],
        ['adr-lbl', 9, "rt_lib_fs_guard"],
        ['ldar-x', 10, 9],
        ['cmp-i', 10, 2],
        [bcond, "eq", ".Lfs_a64_le_ovf"],
        ['cmp-i', 10, 5],
        [bcond, "eq", ".Lfs_a64_le_shut"],
        ['cmp-i', 10, 4],
        [bcond, "eq", ".Lfs_a64_le_un"],
        ['cmp-i', 10, 6],
        [bcond, "eq", ".Lfs_a64_le_un"],
        [movz, 0, 0, 0],
        [ret],
        [lbl, ".Lfs_a64_le_ovf"],
        ['adr-lbl', 0, "rt_fs_msg_ovf"],
        [ret],
        [lbl, ".Lfs_a64_le_shut"],
        ['adr-lbl', 0, "rt_fs_msg_shut"],
        [ret],
        [lbl, ".Lfs_a64_le_un"],
        ['adr-lbl', 0, "rt_fs_msg_uninit"],
        [ret],
        [lbl, (Pfx ++ "alien_lib_shutdown")],
        ['adr-lbl', 9, "rt_lib_fs_guard"],
        [movz, 10, 3, 0],
        ['stlr-x', 10, 9],
        [movz, 0, 0, 0],
        [ret],
        [lbl, (Pfx ++ "alien_lib_init")],
        ['adr-lbl', 9, "rt_lib_fs_guard"],
        [lbl, ".Lfs_a64_init_lp"],
        ['ldaxr-x', 10, 9],
        ['cmp-i', 10, 1],
        [bcond, "eq", ".Lfs_a64_init_go"],
        ['cmp-i', 10, 4],
        [bcond, "eq", ".Lfs_a64_init_go"],
        [cbz, 10, ".Lfs_a64_init_ok"],
        ['cmp-i', 10, 2],
        [bcond, "eq", ".Lfs_a64_init_ok"],
        [movz, 11, 5, 0],
        ['stlxr-x', 12, 11, 9],
        [cbnz, 12, ".Lfs_a64_init_lp"],
        [movn, 0, 0, 0],
        [ret],
        [lbl, ".Lfs_a64_init_go"],
        [movz, 11, 0, 0],
        ['stlxr-x', 12, 11, 9],
        [cbnz, 12, ".Lfs_a64_init_lp"],
        [lbl, ".Lfs_a64_init_ok"],
        [movz, 0, 0, 0],
        [ret]
    ].

%% Positive AArch64 helper MIR audit: opcode allowlist + no `x28` + split code/data target + path/slot-sound frame proof.
% local
xa_obj_fs_a64_inst_ok_p(Ins) ->
    Op = case (is_list(Ins) andalso Ins =/= []) of
        true -> al_car(Ins);
        false -> nil
    end,
    case Op of
        AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= b; AlCase_1 =:= bl; AlCase_1 =:= bcond; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= ret; AlCase_1 =:= nop; AlCase_1 =:= align8; AlCase_1 =:= align16; AlCase_1 =:= align32 -> true;
        AlCase_2 when AlCase_2 =:= movz; AlCase_2 =:= movk; AlCase_2 =:= movn; AlCase_2 =:= 'cmp-i'; AlCase_2 =:= 'cmn-i'; AlCase_2 =:= 'cmp-i12'; AlCase_2 =:= 'cmn-i12'; AlCase_2 =:= 'tst-bm'; AlCase_2 =:= 'tst-bm0'; AlCase_2 =:= cbz; AlCase_2 =:= cbnz; AlCase_2 =:= 'cbz-far'; AlCase_2 =:= 'cbnz-far'; AlCase_2 =:= tbz; AlCase_2 =:= tbnz; AlCase_2 =:= 'tbz-far'; AlCase_2 =:= 'tbnz-far'; AlCase_2 =:= cset; AlCase_2 =:= 'ccmp-i'; AlCase_2 =:= 'adr-lbl'; AlCase_2 =:= 'adr-ldr-x'; AlCase_2 =:= 'adrp-ldr-lbl' -> (not (al_nth(1, Ins) =:= 28));
        AlCase_3 when AlCase_3 =:= 'mov-rr'; AlCase_3 =:= 'mov-sp'; AlCase_3 =:= 'add-sp'; AlCase_3 =:= 'sub-sp'; AlCase_3 =:= 'cmp-r'; AlCase_3 =:= 'cmp-r-asr63'; AlCase_3 =:= 'tst-r'; AlCase_3 =:= 'cmp-r-lsl'; AlCase_3 =:= 'cmp-r-lsr'; AlCase_3 =:= 'cmp-r-asr'; AlCase_3 =:= 'tst-r-lsl'; AlCase_3 =:= 'tst-r-lsr'; AlCase_3 =:= 'tst-r-asr'; AlCase_3 =:= 'add-i'; AlCase_3 =:= 'sub-i'; AlCase_3 =:= 'add-i12'; AlCase_3 =:= 'sub-i12'; AlCase_3 =:= 'adds-i'; AlCase_3 =:= 'subs-i'; AlCase_3 =:= 'adds-i12'; AlCase_3 =:= 'subs-i12'; AlCase_3 =:= 'ror-i32'; AlCase_3 =:= ubfm; AlCase_3 =:= sbfm; AlCase_3 =:= 'and-bm'; AlCase_3 =:= 'orr-bm'; AlCase_3 =:= 'eor-bm'; AlCase_3 =:= 'and-bm0'; AlCase_3 =:= 'orr-bm0'; AlCase_3 =:= 'eor-bm0'; AlCase_3 =:= 'ldr-x'; AlCase_3 =:= 'str-x'; AlCase_3 =:= 'ldur-x'; AlCase_3 =:= 'stur-x'; AlCase_3 =:= 'ldr-w'; AlCase_3 =:= 'str-w'; AlCase_3 =:= 'ldur-w'; AlCase_3 =:= 'stur-w'; AlCase_3 =:= 'ldr-b'; AlCase_3 =:= 'str-b'; AlCase_3 =:= 'ldur-b'; AlCase_3 =:= 'stur-b'; AlCase_3 =:= 'neg-r'; AlCase_3 =:= 'mvn-r'; AlCase_3 =:= clz; AlCase_3 =:= rbit; AlCase_3 =:= rev; AlCase_3 =:= rev32 -> ((not (al_nth(1, Ins) =:= 28)) andalso (not (al_nth(2, Ins) =:= 28)));
        AlCase_4 when AlCase_4 =:= 'add-r'; AlCase_4 =:= 'sub-r'; AlCase_4 =:= 'adds-r'; AlCase_4 =:= 'subs-r'; AlCase_4 =:= 'add-ext'; AlCase_4 =:= 'sub-ext'; AlCase_4 =:= 'add-r-lsl'; AlCase_4 =:= 'add-r-lsr'; AlCase_4 =:= 'add-r-asr'; AlCase_4 =:= 'sub-r-lsl'; AlCase_4 =:= 'sub-r-lsr'; AlCase_4 =:= 'sub-r-asr'; AlCase_4 =:= 'and-r'; AlCase_4 =:= 'bic-r'; AlCase_4 =:= 'orr-r'; AlCase_4 =:= 'orn-r'; AlCase_4 =:= 'eor-r'; AlCase_4 =:= 'and-r-lsl'; AlCase_4 =:= 'and-r-lsr'; AlCase_4 =:= 'and-r-asr'; AlCase_4 =:= 'orr-r-lsl'; AlCase_4 =:= 'orr-r-lsr'; AlCase_4 =:= 'orr-r-asr'; AlCase_4 =:= 'eor-r-lsl'; AlCase_4 =:= 'eor-r-lsr'; AlCase_4 =:= 'eor-r-asr'; AlCase_4 =:= mul; AlCase_4 =:= smulh; AlCase_4 =:= umulh; AlCase_4 =:= lslv; AlCase_4 =:= lsrv; AlCase_4 =:= asrv; AlCase_4 =:= rorv; AlCase_4 =:= rorv32; AlCase_4 =:= csel; AlCase_4 =:= csinc; AlCase_4 =:= csinv; AlCase_4 =:= csneg; AlCase_4 =:= 'stp-pre'; AlCase_4 =:= 'ldp-post'; AlCase_4 =:= 'stp-off'; AlCase_4 =:= 'ldp-off' -> ((not (al_nth(1, Ins) =:= 28)) andalso
            (not (al_nth(2, Ins) =:= 28)) andalso
            (not (al_nth(3, Ins) =:= 28)));
        AlCase_5 when AlCase_5 =:= madd; AlCase_5 =:= msub -> ((not (al_nth(1, Ins) =:= 28)) andalso
            (not (al_nth(2, Ins) =:= 28)) andalso
            (not (al_nth(3, Ins) =:= 28)) andalso
            (not (al_nth(4, Ins) =:= 28)));
        otherwise -> nil;
        _ -> nil
    end.

% local
xa_obj_fs_a64_local_defs(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            xa_obj_fs_a64_local_defs(
                al_cdr(Xs),
                case ((is_list(Ins) andalso Ins =/= []) andalso (al_car(Ins) =:= lbl)) of
                    true -> al_put(M, al_nth(1, Ins), true);
                    false -> M
                end
            )
    end.

% local
xa_obj_fs_a64_ctl_target(Ins) ->
    case (not (is_list(Ins) andalso Ins =/= [])) of
        true -> nil;
        false ->
            case al_car(Ins) of
                AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= bl -> al_nth(1, Ins);
                AlCase_2 when AlCase_2 =:= bcond; AlCase_2 =:= 'bcond-far'; AlCase_2 =:= cbz; AlCase_2 =:= cbnz; AlCase_2 =:= 'cbz-far'; AlCase_2 =:= 'cbnz-far' -> al_nth(2, Ins);
                AlCase_3 when AlCase_3 =:= tbz; AlCase_3 =:= tbnz; AlCase_3 =:= 'tbz-far'; AlCase_3 =:= 'tbnz-far' -> al_nth(3, Ins);
                otherwise -> nil;
                _ -> nil
            end
    end.

% local
xa_obj_fs_a64_data_target(Ins) ->
    case (not (is_list(Ins) andalso Ins =/= [])) of
        true -> nil;
        false ->
            case al_car(Ins) of
                AlCase_1 when AlCase_1 =:= 'adr-lbl'; AlCase_1 =:= 'adr-ldr-x'; AlCase_1 =:= 'adrp-ldr-lbl' -> al_nth(2, Ins);
                otherwise -> nil;
                _ -> nil
            end
    end.

% local
xa_obj_fs_a64_csave_p(R) ->
    (is_number(R) andalso (((R >= 19) andalso (R =< 27)) orelse (R =:= 29) orelse (R =:= 30))).

% local
xa_obj_fs_a64_wr_reg(Ins) ->
    Op = case (is_list(Ins) andalso Ins =/= []) of
        true -> al_car(Ins);
        false -> nil
    end,
    case Op of
        AlCase_1 when AlCase_1 =:= movz; AlCase_1 =:= movk; AlCase_1 =:= movn; AlCase_1 =:= cset; AlCase_1 =:= 'adr-lbl'; AlCase_1 =:= 'adr-ldr-x'; AlCase_1 =:= 'adrp-ldr-lbl'; AlCase_1 =:= 'mov-rr'; AlCase_1 =:= 'mov-sp'; AlCase_1 =:= 'add-sp'; AlCase_1 =:= 'sub-sp'; AlCase_1 =:= 'neg-r'; AlCase_1 =:= 'mvn-r'; AlCase_1 =:= clz; AlCase_1 =:= rbit; AlCase_1 =:= rev; AlCase_1 =:= rev32; AlCase_1 =:= 'add-i'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'add-i12'; AlCase_1 =:= 'sub-i12'; AlCase_1 =:= 'adds-i'; AlCase_1 =:= 'subs-i'; AlCase_1 =:= 'adds-i12'; AlCase_1 =:= 'subs-i12'; AlCase_1 =:= 'ror-i32'; AlCase_1 =:= ubfm; AlCase_1 =:= sbfm; AlCase_1 =:= 'and-bm'; AlCase_1 =:= 'orr-bm'; AlCase_1 =:= 'eor-bm'; AlCase_1 =:= 'and-bm0'; AlCase_1 =:= 'orr-bm0'; AlCase_1 =:= 'eor-bm0'; AlCase_1 =:= 'add-r'; AlCase_1 =:= 'sub-r'; AlCase_1 =:= 'adds-r'; AlCase_1 =:= 'subs-r'; AlCase_1 =:= 'add-ext'; AlCase_1 =:= 'sub-ext'; AlCase_1 =:= 'add-r-lsl'; AlCase_1 =:= 'add-r-lsr'; AlCase_1 =:= 'add-r-asr'; AlCase_1 =:= 'sub-r-lsl'; AlCase_1 =:= 'sub-r-lsr'; AlCase_1 =:= 'sub-r-asr'; AlCase_1 =:= 'and-r'; AlCase_1 =:= 'bic-r'; AlCase_1 =:= 'orr-r'; AlCase_1 =:= 'orn-r'; AlCase_1 =:= 'eor-r'; AlCase_1 =:= 'and-r-lsl'; AlCase_1 =:= 'and-r-lsr'; AlCase_1 =:= 'and-r-asr'; AlCase_1 =:= 'orr-r-lsl'; AlCase_1 =:= 'orr-r-lsr'; AlCase_1 =:= 'orr-r-asr'; AlCase_1 =:= 'eor-r-lsl'; AlCase_1 =:= 'eor-r-lsr'; AlCase_1 =:= 'eor-r-asr'; AlCase_1 =:= mul; AlCase_1 =:= smulh; AlCase_1 =:= umulh; AlCase_1 =:= lslv; AlCase_1 =:= lsrv; AlCase_1 =:= asrv; AlCase_1 =:= rorv; AlCase_1 =:= rorv32; AlCase_1 =:= csel; AlCase_1 =:= csinc; AlCase_1 =:= csinv; AlCase_1 =:= csneg; AlCase_1 =:= madd; AlCase_1 =:= msub; AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldr-w'; AlCase_1 =:= 'ldur-w'; AlCase_1 =:= 'ldr-b'; AlCase_1 =:= 'ldur-b'; AlCase_1 =:= 'ldar-x' -> al_nth(1, Ins);
        otherwise -> -1;
        _ -> nil
    end.

%% Split AArch64 helper body into layout-ordered blocks `(lbl . insts)`.
% local
xa_obj_fs_a64_split_blks(Xs, Cur, Insts, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(al_cons(al_cons(Cur, lists:reverse(Insts)), Acc));
        false -> case (al_pairp(al_car(Xs)) andalso (al_car(al_car(Xs)) =:= lbl)) of
            true -> xa_obj_fs_a64_split_blks(
                al_cdr(Xs),
                al_nth(1, al_car(Xs)),
                nil,
                al_cons(al_cons(Cur, lists:reverse(Insts)), Acc)
            );
            false -> xa_obj_fs_a64_split_blks(al_cdr(Xs), Cur, al_cons(al_car(Xs), Insts), Acc)
        end
    end.

%% Parse contiguous AArch64 canonical prologue starting at `(stp-pre 29 30 31 -2) (mov-rr 29 31)` with NO interior labels.
%% Requires every prologue store strictly below saved `x29`/`x30` (`off <= -8`, `stp-off <= -16`) and disjoint from prior slots.
% local
xa_obj_fs_a64_parse_prol_saves(Xs, SlotM, SOffs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [SlotM, SOffs, nil];
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case (((Op =:= 'sub-i') orelse (Op =:= 'sub-i12') orelse (Op =:= 'sub-ext')) andalso
                (al_nth(1, Ins) =:= 31) andalso
                (al_nth(2, Ins) =:= 31)) of
                true -> xa_obj_fs_a64_parse_prol_saves(al_cdr(Xs), SlotM, SOffs);
                false -> case ((Op =:= 'stp-off') andalso
                    (al_nth(3, Ins) =:= 29) andalso
                    is_number(al_nth(4, Ins)) andalso
                    al_truthy(begin
                        B0 = al_wrap((al_nth(4, Ins) * 8)),
                        ((B0 =< -16) andalso
                            (not al_truthy(xa_obj_fs_off_hits_slot_p(B0, SOffs))) andalso
                            (not al_truthy(xa_obj_fs_off_hits_slot_p(al_wrap((B0 + 8)), SOffs))))
                    end)) of
                    true -> R1 = al_nth(1, Ins),
                    R2 = al_nth(2, Ins),
                    B0_1 = al_wrap((al_nth(4, Ins) * 8)),
                    B1 = al_wrap((B0_1 + 8)),
                    M1 = case ((R1 >= 19) andalso (R1 =< 27)) of
                        true -> al_put(SlotM, R1, B0_1);
                        false -> SlotM
                    end,
                    M2 = case ((R2 >= 19) andalso (R2 =< 27)) of
                        true -> al_put(M1, R2, B1);
                        false -> M1
                    end,
                    xa_obj_fs_a64_parse_prol_saves(al_cdr(Xs), M2, [B1 | al_cons(B0_1, SOffs)]);
                    false -> case (((Op =:= 'stur-x') orelse (Op =:= 'str-x')) andalso
                        (al_nth(2, Ins) =:= 29) andalso
                        is_number(al_nth(3, Ins)) andalso
                        (al_nth(3, Ins) =< -8) andalso
                        (not al_truthy(xa_obj_fs_off_hits_slot_p(al_nth(3, Ins), SOffs)))) of
                        true -> R1_1 = al_nth(1, Ins),
                        Off = al_nth(3, Ins),
                        xa_obj_fs_a64_parse_prol_saves(
                            al_cdr(Xs),
                            case ((R1_1 >= 19) andalso (R1_1 =< 27)) of
                                true -> al_put(SlotM, R1_1, Off);
                                false -> SlotM
                            end,
                            al_cons(Off, SOffs)
                        );
                        false -> case ((Op =:= movz) orelse (Op =:= movk) orelse (Op =:= nop)) of
                            true -> case (al_nth(1, Ins) =:= 16) of
                                true -> xa_obj_fs_a64_parse_prol_saves(al_cdr(Xs), SlotM, SOffs);
                                false -> [SlotM, SOffs, Xs]
                            end;
                            false -> [SlotM, SOffs, Xs]
                        end
                    end
                end
            end
    end.

% local
xa_obj_fs_a64_parse_prol(Fr) ->
    case ((is_list(Fr) andalso Fr =/= []) andalso
        al_pairp(al_cdr(Fr)) andalso
        (al_car(Fr) =:= ['stp-pre', 29, 30, 31, -2]) andalso
        (al_nth(1, Fr) =:= ['mov-rr', 29, 31])) of
        true -> xa_obj_fs_a64_parse_prol_saves(al_cdr(al_cdr(Fr)), #{}, nil);
        false -> nil
    end.

%% Walk backwards from epilogue teardown; first-seen (last-before-ret) restore per reg is its final architectural value.
% local
xa_obj_fs_a64_collect_restores(RevPrev, M) ->
    case (RevPrev =:= nil orelse RevPrev =:= []) of
        true -> M;
        false ->
            Ins = al_car(RevPrev),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case ((Op =:= 'ldp-off') andalso (al_nth(3, Ins) =:= 29)) of
                true -> R1 = al_nth(1, Ins),
                R2 = al_nth(2, Ins),
                B0 = al_wrap((al_nth(4, Ins) * 8)),
                M1 = case ((R1 >= 19) andalso (R1 =< 27) andalso (not maps:is_key(R1, M))) of
                    true -> al_put(M, R1, B0);
                    false -> M
                end,
                M2 = case ((R2 >= 19) andalso (R2 =< 27) andalso (not maps:is_key(R2, M1))) of
                    true -> al_put(M1, R2, al_wrap((B0 + 8)));
                    false -> M1
                end,
                xa_obj_fs_a64_collect_restores(al_cdr(RevPrev), M2);
                false -> case (((Op =:= 'ldur-x') orelse (Op =:= 'ldr-x')) andalso
                    (al_nth(2, Ins) =:= 29) andalso
                    (al_nth(1, Ins) >= 19) andalso
                    (al_nth(1, Ins) =< 27)) of
                    true -> R = al_nth(1, Ins),
                    xa_obj_fs_a64_collect_restores(
                        al_cdr(RevPrev),
                        case maps:is_key(R, M) of
                            true -> M;
                            false -> al_put(M, R, al_nth(3, Ins))
                        end
                    );
                    false -> M
                end
            end
    end.

%% 2-state CFG frame proof for AArch64 helpers (`'pre` vs `'framed`, `bl` restricted to `need`, immutable saved slots, reachable-only emit).
% local
xa_obj_fs_a64_blk_step(Xs, St, SlotM, SOffs, CodeOk, Need, Prev, Succs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [true, St, SlotM, SOffs, Succs];
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case ((St =:= pre) andalso (Ins =:= ['stp-pre', 29, 30, 31, -2])) of
                true ->
                    Pr = xa_obj_fs_a64_parse_prol(Xs),
                    case (Pr =:= nil orelse Pr =:= []) of
                        true -> [nil, nil, nil, nil, nil];
                        false ->
                            xa_obj_fs_a64_blk_step(
                                al_nth(2, Pr),
                                framed,
                                al_nth(0, Pr),
                                al_nth(1, Pr),
                                CodeOk,
                                Need,
                                nil,
                                Succs
                            )
                    end;
                false ->
                    Ctl = xa_obj_fs_a64_ctl_target(Ins),
                    Dat = xa_obj_fs_a64_data_target(Ins),
                    Wr1 = case (Op =:= 'ldp-off') of
                        true -> al_nth(1, Ins);
                        false -> xa_obj_fs_a64_wr_reg(Ins)
                    end,
                    Wr2 = case (Op =:= 'ldp-off') of
                        true -> al_nth(2, Ins);
                        false -> -1
                    end,
                    IsB = (Op =:= b),
                    IsBl = (Op =:= bl),
                    IsTail = case al_truthy(IsB) of true -> (is_list(Ctl) andalso maps:is_key(Ctl, Need)); false -> nil end,
                    IsExit = case (Op =:= ret) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> IsTail end,
                    IsCond = ((Op =:= bcond) orelse
                        (Op =:= 'bcond-far') orelse
                        (Op =:= cbz) orelse
                        (Op =:= cbnz) orelse
                        (Op =:= 'cbz-far') orelse
                        (Op =:= 'cbnz-far') orelse
                        (Op =:= tbz) orelse
                        (Op =:= tbnz) orelse
                        (Op =:= 'tbz-far') orelse
                        (Op =:= 'tbnz-far')),
                    IsStp = (Op =:= 'stp-off'),
                    IsStr = ((Op =:= 'stur-x') orelse
                        (Op =:= 'str-x') orelse
                        (Op =:= 'stur-w') orelse
                        (Op =:= 'str-w') orelse
                        (Op =:= 'stur-b') orelse
                        (Op =:= 'str-b')),
                    BadStore = case case al_truthy(IsStp) of
                        true ->
                            case (not (St =:= framed)) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case (not (al_nth(3, Ins) =:= 29)) of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            case (not is_number(al_nth(4, Ins))) of
                                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                _ ->
                                                    case (al_wrap((al_nth(4, Ins) * 8)) > -16) of
                                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                        _ ->
                                                            case xa_obj_fs_off_hits_slot_p(al_wrap((al_nth(4, Ins) * 8)), SOffs) of
                                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                                _ ->
                                                                    xa_obj_fs_off_hits_slot_p(al_wrap((al_wrap((al_nth(4, Ins) * 8)) + 8)), SOffs)
                                                            end
                                                    end
                                            end
                                    end
                            end;
                        false -> nil
                    end of
                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                        _ ->
                            case al_truthy(IsStr) of
                                true ->
                                    case (not (St =:= framed)) of
                                        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                        _ ->
                                            case (not (al_nth(2, Ins) =:= 29)) of
                                                AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                _ ->
                                                    case (not is_number(al_nth(3, Ins))) of
                                                        AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                        _ ->
                                                            case (al_nth(3, Ins) > -8) of
                                                                AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                _ ->
                                                                    xa_obj_fs_off_hits_slot_p(al_nth(3, Ins), SOffs)
                                                            end
                                                    end
                                            end
                                    end;
                                false -> nil
                            end
                    end,
                    IsEpilMovSp = ((St =:= framed) andalso
                        (Ins =:= ['mov-rr', 31, 29]) andalso
                        al_pairp(al_cdr(Xs)) andalso
                        (al_car(al_cdr(Xs)) =:= ['ldp-post', 29, 30, 31, 2])),
                    IsEpilLdp = case (St =:= framed) of
                        true ->
                            case (Ins =:= ['ldp-post', 29, 30, 31, 2]) of
                                true ->
                                    case al_pairp(al_cdr(Xs)) of
                                        true ->
                                            begin
                                                Nx = al_car(al_cdr(Xs)),
                                                Nop = case (is_list(Nx) andalso Nx =/= []) of
                                                    true -> al_car(Nx);
                                                    false -> nil
                                                end,
                                                ((Nop =:= ret) orelse
                                                    ((Nop =:= b) andalso is_list(al_nth(1, Nx)) andalso maps:is_key(al_nth(1, Nx), Need)))
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    EpilOk = case ((not (St =:= framed)) orelse (not al_truthy(IsExit))) of
                        true -> true;
                        false ->
                            case (is_list(Prev) andalso Prev =/= []) of
                                true ->
                                    case al_pairp(al_cdr(Prev)) of
                                        true ->
                                            case (al_car(Prev) =:= ['ldp-post', 29, 30, 31, 2]) of
                                                true ->
                                                    case (al_nth(1, Prev) =:= ['mov-rr', 31, 29]) of
                                                        true ->
                                                            xa_obj_fs_slots_match_p(
                                                                maps:keys(SlotM),
                                                                SlotM,
                                                                xa_obj_fs_a64_collect_restores(al_cdr(al_cdr(Prev)), #{})
                                                            );
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end,
                    WrOk = case (St =:= pre) of
                        true ->
                            ((not (Wr1 =:= 31)) andalso
                                (not (Wr2 =:= 31)) andalso
                                (not al_truthy(xa_obj_fs_a64_csave_p(Wr1))) andalso
                                (not al_truthy(xa_obj_fs_a64_csave_p(Wr2))));
                        false ->
                            case ((not (Wr1 =:= 31)) orelse al_truthy(IsEpilMovSp)) of
                                true ->
                                    ((not (Wr2 =:= 31)) andalso
                                        (not (Wr1 =:= 29)) andalso
                                        (not (Wr1 =:= 30)) andalso
                                        (not (Wr2 =:= 29)) andalso
                                        (not (Wr2 =:= 30)) andalso
                                        ((not al_truthy(xa_obj_fs_a64_csave_p(Wr1))) orelse maps:is_key(Wr1, SlotM)) andalso
                                        ((not al_truthy(xa_obj_fs_a64_csave_p(Wr2))) orelse maps:is_key(Wr2, SlotM)));
                                false -> nil
                            end
                    end,
                    Ok = case al_truthy(xa_obj_fs_a64_inst_ok_p(Ins)) of
                        true ->
                            case ((not al_truthy(IsBl)) orelse (is_list(Ctl) andalso maps:is_key(Ctl, Need))) of
                                true ->
                                    case (al_truthy(IsBl) orelse
                                        (Ctl =:= nil orelse Ctl =:= []) orelse
                                        (not is_list(Ctl)) orelse
                                        maps:is_key(Ctl, CodeOk)) of
                                        true ->
                                            case ((Dat =:= nil orelse Dat =:= []) orelse ((Op =:= 'adr-ldr-x') andalso (Dat =:= "rt_val_t"))) of
                                                true ->
                                                    case ((St =:= framed) orelse
                                                        ((not al_truthy(IsBl)) andalso (not (Op =:= 'stp-pre')) andalso (not (Op =:= 'ldp-post')))) of
                                                        true ->
                                                            case ((St =:= pre) orelse
                                                                ((not (Op =:= 'stp-pre')) andalso ((not (Op =:= 'ldp-post')) orelse al_truthy(IsEpilLdp)))) of
                                                                true ->
                                                                    case (not al_truthy(BadStore)) of
                                                                        true ->
                                                                            case al_truthy(WrOk) of true -> EpilOk; false -> nil end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    case (not al_truthy(Ok)) of
                        true -> [nil, nil, nil, nil, nil];
                        false -> case al_truthy(IsExit) of
                            true -> [true, St, SlotM, SOffs, Succs];
                            false -> case (al_truthy(IsB) andalso (not (Ctl =:= nil orelse Ctl =:= []))) of
                                true -> [true, St, SlotM, SOffs, al_cons([Ctl, St, SlotM, SOffs], Succs)];
                                false -> case (al_truthy(IsCond) andalso (not (Ctl =:= nil orelse Ctl =:= []))) of
                                    true -> xa_obj_fs_a64_blk_step(
                                        al_cdr(Xs),
                                        St,
                                        SlotM,
                                        SOffs,
                                        CodeOk,
                                        Need,
                                        al_cons(Ins, Prev),
                                        al_cons([Ctl, St, SlotM, SOffs], Succs)
                                    );
                                    false -> xa_obj_fs_a64_blk_step(al_cdr(Xs), St, SlotM, SOffs, CodeOk, Need, al_cons(Ins, Prev), Succs)
                                end
                            end
                        end
                    end
            end
    end.

% local
xa_obj_fs_a64_cfg_audit(Wl, Bmap, Nmap, CodeOk, Need, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Seen;
        false ->
            It = al_car(Wl),
            Lbl = al_nth(0, It),
            St = al_nth(1, It),
            Sm = al_nth(2, It),
            So = al_nth(3, It),
            Prev = maps:get(Lbl, Seen, nil),
            case (not (Prev =:= nil orelse Prev =:= [])) of
                true -> case ((al_nth(0, Prev) =:= St) andalso (al_nth(1, Prev) =:= Sm) andalso (al_nth(2, Prev) =:= So)) of
                    true -> xa_obj_fs_a64_cfg_audit(al_cdr(Wl), Bmap, Nmap, CodeOk, Need, Seen);
                    false -> nil
                end;
                false -> case (not maps:is_key(Lbl, Bmap)) of
                    true -> nil;
                    false -> Ins = maps:get(Lbl, Bmap, nil),
                    R = xa_obj_fs_a64_blk_step(Ins, St, Sm, So, CodeOk, Need, nil, nil),
                    case al_null(al_car(R)) of
                        true -> nil;
                        false ->
                            FtP = begin
                                Rv = lists:reverse(Ins),
                                case (Rv =:= nil orelse Rv =:= []) of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        begin
                                            Op = case al_pairp(al_car(Rv)) of
                                                true -> al_car(al_car(Rv));
                                                false -> nil
                                            end,
                                            ((not (Op =:= ret)) andalso (not (Op =:= b)))
                                        end
                                end
                            end,
                            Nxt = case al_truthy(FtP) of
                                true -> maps:get(Lbl, Nmap, nil);
                                false -> nil
                            end,
                            Wl1 = case (Nxt =:= nil orelse Nxt =:= []) of
                                true -> al_cdr(Wl);
                                false -> al_cons([Nxt, al_nth(1, R), al_nth(2, R), al_nth(3, R)], al_cdr(Wl))
                            end,
                            xa_obj_fs_a64_cfg_audit(
                                xa_append_fast(al_nth(4, R), Wl1),
                                Bmap,
                                Nmap,
                                CodeOk,
                                Need,
                                al_put(Seen, Lbl, [St, Sm, So])
                            )
                    end
                end
            end
    end.

% local
xa_obj_fs_a64_strip_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_cdr(Xs)) andalso
            al_pairp(al_cdr(al_cdr(Xs))) andalso
            (al_car(Xs) =:= ['ldr-x', 16, 28, 504]) andalso
            (al_nth(1, Xs) =:= ['cmp-sp', 31, 16]) andalso
            (al_nth(2, Xs) =:= [bcond, "ls", "rt_sb_stack_err"])) of
            true -> xa_obj_fs_a64_strip_loop(al_cdr(al_cdr(al_cdr(Xs))), Acc);
            false -> case (al_car(Xs) =:= ['str-x', 31, 28, 224]) of
                true -> xa_obj_fs_a64_strip_loop(al_cdr(Xs), Acc);
                false -> xa_obj_fs_a64_strip_loop(al_cdr(Xs), al_cons(al_car(Xs), Acc))
            end
        end
    end.

% local
xa_obj_fs_a64_strip_fn(Ir, Need) ->
    case ((Ir =:= nil orelse Ir =:= []) orelse
        (not al_pairp(al_car(Ir))) orelse
        (not (al_car(al_car(Ir)) =:= lbl))) of
        true -> nil;
        false ->
            Flbl = al_nth(1, al_car(Ir)),
            Body = xa_obj_fs_a64_strip_loop(al_cdr(Ir), nil),
            CodeOk = xa_obj_fs_a64_local_defs(Ir, Need),
            Blks = xa_obj_fs_a64_split_blks(Body, Flbl, nil, nil),
            Bmap = xa_be_x64_leaf_blk_map(Blks, #{}),
            Nmap = xa_be_x64_leaf_next_map(Blks, #{}),
            Seen = case (Body =:= nil orelse Body =:= []) of
                true -> nil;
                false -> xa_obj_fs_a64_cfg_audit([[Flbl, pre, #{}, nil]], Bmap, Nmap, CodeOk, Need, #{})
            end,
            case (Seen =:= nil orelse Seen =:= []) of
                true -> nil;
                false -> xa_obj_fs_keep_seen_blks(Blks, Seen, true, nil)
            end
    end.

%% Emit one AArch64 freestanding export trampoline: single acquire load fast path + linearizable single-word LL/SC CAS slow path.
% local
xa_obj_fs_a64_tramp(D, Flbl, Idx, FnLblMap, Need) ->
    CSym = xa_ffi_exp_c_sym(D),
    Params = xa_ffi_exp_params(D),
    RetTy = al_str(xa_ffi_exp_ret(D)),
    OnErr = xa_ffi_exp_on_error(D),
    Untag0 = xa_be_a64_leaf_untag_clone_try(D, Flbl, Idx),
    Clone0 = case (Untag0 =:= nil orelse Untag0 =:= []) of
        true -> xa_be_a64_leaf_clone_try(D, Flbl, Idx);
        false -> Untag0
    end,
    UntagP = (not (Untag0 =:= nil orelse Untag0 =:= [])),
    ClRes = case (not (Clone0 =:= nil orelse Clone0 =:= [])) of
        true -> al_cons(Clone0, Need);
        false -> case (not al_truthy(xa_obj_fs_call_sig_ok_p(Params, RetTy))) of
            true -> nil;
            false -> ReqFx = ((RetTy =:= "i64") orelse (RetTy =:= "int")),
            Cl = xa_obj_fs_air_closure([al_cons(Flbl, ReqFx)], Idx, FnLblMap, #{}),
            Rc = case ((RetTy =:= "i64") orelse (RetTy =:= "int")) of
                true -> [[sbfm, 0, 0, 3, 63], [ret]];
                false -> case (RetTy =:= "bool") of
                    true -> [['cmp-i', 0, 7], [cset, 0, "ne"], [ret]];
                    false -> [[ret]]
                end
            end,
            case (Cl =:= nil orelse Cl =:= []) of
                true -> nil;
                false -> al_cons(xa_append_fast([['stp-pre', 29, 30, 31, -2], [bl, Flbl], ['ldp-post', 29, 30, 31, 2]], Rc), xa_obj_fs_merge_keys(maps:keys(Cl), Need))
            end
        end
    end,
    case (ClRes =:= nil orelse ClRes =:= []) of
        true -> error(("--freestanding requires zero-GC pure-scalar exports (failed on " ++ CSym ++ ")"));
        false ->
            Body = al_car(ClRes),
            Need1 = al_cdr(ClRes),
            LSlow = (".Lfs_a64_slow_" ++ CSym),
            LCas = (".Lfs_a64_cas_" ++ CSym),
            LTag = (".Lfs_a64_tag_" ++ CSym),
            LOvf = (".Lfs_a64_ovf_" ++ CSym),
            LOcas = (".Lfs_a64_ocas_" ++ CSym),
            LUninit = (".Lfs_a64_un_" ++ CSym),
            LSh = (".Lfs_a64_sh_" ++ CSym),
            LShw = (".Lfs_a64_shw_" ++ CSym),
            LRetu = (".Lfs_a64_ru_" ++ CSym),
            G0 = begin
                _Th1 = [[lbl, CSym]],
                _Th2 = al_cons(['adr-lbl', 9, "rt_lib_fs_guard"], _Th1),
                _Th3 = al_cons(['ldar-x', 9, 9], _Th2),
                al_cons([cbnz, 9, LSlow], _Th3)
            end,
            G1 = xa_be_a64_leaf_check_args(Params, 0, LSlow, G0),
            G2 = case al_truthy(UntagP) of
                true -> al_cons([lbl, LTag], G1);
                false -> xa_be_a64_leaf_tag_args(Params, 0, al_cons([lbl, LTag], G1))
            end,
            S0 = xa_be_a64_leaf_check_args(Params, 0, LOvf, [[lbl, LSlow]]),
            S1 = begin
                _Th1_1 = S0,
                _Th2_1 = al_cons(['adr-lbl', 9, "rt_lib_fs_guard"], _Th1_1),
                _Th3_1 = al_cons([lbl, LCas], _Th2_1),
                _Th4 = al_cons(['ldaxr-x', 10, 9], _Th3_1),
                _Th5 = al_cons([cbz, 10, LTag], _Th4),
                _Th6 = al_cons(['cmp-i', 10, 2], _Th5),
                _Th7 = al_cons([bcond, "ne", LUninit], _Th6),
                _Th8 = al_cons([movz, 11, 0, 0], _Th7),
                _Th9 = al_cons(['stlxr-x', 12, 11, 9], _Th8),
                _Th10 = al_cons([cbnz, 12, LCas], _Th9),
                _Th11 = al_cons([b, LTag], _Th10),
                _Th12 = al_cons([lbl, LOvf], _Th11),
                _Th13 = al_cons(['adr-lbl', 9, "rt_lib_fs_guard"], _Th12),
                _Th14 = al_cons([lbl, LOcas], _Th13),
                _Th15 = al_cons(['ldaxr-x', 10, 9], _Th14),
                _Th16 = al_cons(['cmp-i', 10, 2], _Th15),
                _Th17 = al_cons([bcond, "eq", LRetu], _Th16),
                _Th18 = al_cons([cbnz, 10, LUninit], _Th17),
                _Th19 = al_cons([movz, 11, 2, 0], _Th18),
                _Th20 = al_cons(['stlxr-x', 12, 11, 9], _Th19),
                _Th21 = al_cons([cbnz, 12, LOcas], _Th20),
                _Th22 = al_cons([b, LRetu], _Th21),
                _Th23 = al_cons([lbl, LUninit], _Th22),
                _Th24 = al_cons(['cmp-i', 10, 1], _Th23),
                _Th25 = al_cons([bcond, "ne", LSh], _Th24),
                _Th26 = al_cons([movz, 11, 4, 0], _Th25),
                _Th27 = al_cons(['stlxr-x', 12, 11, 9], _Th26),
                _Th28 = al_cons([cbnz, 12, LSlow], _Th27),
                _Th29 = al_cons([b, LRetu], _Th28),
                _Th30 = al_cons([lbl, LSh], _Th29),
                _Th31 = al_cons(['cmp-i', 10, 3], _Th30),
                _Th32 = al_cons([bcond, "eq", LShw], _Th31),
                _Th33 = al_cons(['cmp-i', 10, 5], _Th32),
                _Th34 = al_cons([bcond, "ne", LRetu], _Th33),
                _Th35 = al_cons([lbl, LShw], _Th34),
                _Th36 = al_cons([movz, 11, 6, 0], _Th35),
                _Th37 = al_cons(['stlxr-x', 12, 11, 9], _Th36),
                _Th38 = al_cons([cbnz, 12, LSlow], _Th37),
                _Th39 = al_cons([lbl, LRetu], _Th38),
                xa_obj_fs_a64_ret_err(RetTy, OnErr, _Th39)
            end,
            al_cons(xa_rev_prepend(G2, xa_append_fast(Body, lists:reverse(S1))), Need1)
    end.

% local
xa_obj_fs_a64_emit_helpers(UIrs, Need, Acc) ->
    case (UIrs =:= nil orelse UIrs =:= []) of
        true -> xa_obj_flatten_irs_rev(lists:reverse(Acc), nil);
        false ->
            Ir = al_car(UIrs),
            Lbl = case ((is_list(Ir) andalso Ir =/= []) andalso
                al_pairp(al_car(Ir)) andalso
                (al_car(al_car(Ir)) =:= lbl)) of
                true -> al_nth(1, al_car(Ir));
                false -> nil
            end,
            case (is_list(Lbl) andalso maps:is_key(Lbl, Need)) of
                true ->
                    St = xa_obj_fs_a64_strip_fn(Ir, Need),
                    case (St =:= nil orelse St =:= []) of
                        true -> error(("--freestanding rejected non-freestanding AArch64 helper " ++ Lbl));
                        false -> xa_obj_fs_a64_emit_helpers(al_cdr(UIrs), Need, al_cons(St, Acc))
                    end;
                false -> xa_obj_fs_a64_emit_helpers(al_cdr(UIrs), Need, Acc)
            end
    end.

% local
xa_obj_fs_a64_tramps_loop(Exps, FnLblMap, Idx, Need, Acc) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> al_cons(xa_obj_flatten_irs_rev(lists:reverse(Acc), nil), Need);
        false ->
            D = al_car(Exps),
            Flbl = xa_obj_resolve_fn_lbl(xa_ffi_exp_alien_fn(D), FnLblMap),
            R = xa_obj_fs_a64_tramp(D, Flbl, Idx, FnLblMap, Need),
            xa_obj_fs_a64_tramps_loop(al_cdr(Exps), FnLblMap, Idx, al_cdr(R), al_cons(al_car(R), Acc))
    end.

%% Collect any control/data label referenced in AArch64 freestanding IR that is missing from `def-m`.
% local
xa_obj_fs_a64_ext_refs(Insts, DefM, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Insts),
            C = xa_obj_fs_a64_ctl_target(Ins),
            D = xa_obj_fs_a64_data_target(Ins),
            Lbl = case is_list(C) of
                true -> C;
                false -> D
            end,
            xa_obj_fs_a64_ext_refs(
                al_cdr(Insts),
                DefM,
                case (is_list(Lbl) andalso al_null(maps:get(Lbl, DefM, nil))) of
                    true -> al_cons(Lbl, Acc);
                    false -> Acc
                end
            )
    end.

%% Build freestanding zero-GC, zero-libc, `0`-undefined-symbol AArch64 IR payload for `xa-obj-a64-build-bundle`.
xa_obj_build_a64_freestanding_ir(Lmod1, Cmod0, TopFn, Exps, Exts, Cbs, LibPfx, FnLblMap, UIrs) ->
    _V = xa_obj_fs_validate(Lmod1, Cmod0, TopFn, Exps, Exts, Cbs),
    Idx = xa_be_a64_leaf_index(xa_air_mod_funcs(Lmod1), UIrs, #{}),
    Tr = xa_obj_fs_a64_tramps_loop(Exps, FnLblMap, Idx, #{}, nil),
    HelpIr = xa_obj_fs_a64_emit_helpers(UIrs, al_cdr(Tr), nil),
    CodeAll = xa_append_fast(xa_obj_fs_a64_lifecycle(LibPfx), xa_append_fast(al_car(Tr), HelpIr)),
    DataAll = xa_be_a64_x86data_to_a64_loop(xa_obj_fs_data_x64(), nil),
    DefM = xa_obj_fs_a64_local_defs(DataAll, xa_obj_fs_a64_local_defs(CodeAll, #{})),
    ExtSyms = xa_obj_fs_a64_ext_refs(CodeAll, DefM, nil),
    _Z = case (ExtSyms =:= nil orelse ExtSyms =:= []) of
        true -> true;
        false -> error(("--freestanding internal error: unresolved AArch64 external symbols: " ++ al_str(ExtSyms)))
    end,
    Gdefs = xa_append_fast(xa_obj_life_names_opt(LibPfx, nil), xa_obj_export_c_syms(Exps, nil)),
    [CodeAll, DataAll, 0, Gdefs, nil, xa_cmod_xcmdbg(Cmod0)].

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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

