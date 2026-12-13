% [Alien pure view (erlang) | 108 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xar_compact_rename_builtin/1, xar_compact_bind_sym/2, xar_compact_bind_lhs/2, xar_compact_bind_params/2, xar_compact_params_list_ctx/5, xar_compact_bind_var_list/2, xar_compact_pat_bind_list/2, xar_compact_pat_bind/2, xar_compact_expr_list_ctx/5, xar_compact_let_bnds_ctx/6, xar_compact_letstar_bnds_ctx/5, xar_compact_cond_clauses_ctx/5, xar_compact_case_clauses_ctx/5, xar_compact_match_clauses_ctx/5, xar_compact_recv_clauses_ctx/5, xar_compact_ret_rest_tp_ev/6, xar_compact_ret_rest_tp/5, xar_compact_ret_rest_ctx/4, xar_compact_qq_ctx/5, xar_compact_expr_ctx/4, xar_compact_top_form_ctx_b/4, xar_compact_top_form_ctx/3, xar_compact_forms_ctx_loop/5, xar_compact_forms_ctx/4, xar_fmt_collect_list/2, xar_fmt_push_rev_elems/2, xar_fmt_compact_flat_loop/2, xar_fmt_compact_flat/1, xar_fmt_compact_has_empty_bindlist_p/1, xar_fmt_compact_params/1, xar_fmt_compact_items/4, xar_fmt_compact_binding/2, xar_fmt_compact_bindings/4, xar_fmt_compact_clause/2, xar_fmt_compact_clauses/4, xar_fmt_compact_defun/3, xar_fmt_compact_let/3, xar_fmt_compact_bind/3, xar_fmt_compact_if/2, xar_fmt_compact_trait_impl/2, xar_fmt_compact_node/2, xar_fmt_compact_top_loop/4, xar_render_compact/3, xar_cs_rename_builtin/1, xar_cs_add_struct_fields/3, xar_cs_add_data_fields/3, xar_cs_add_data_variants/2, xar_cs_add_sym_list/2, xar_cs_add_trait_methods/2, xar_cs_add_impl_members/2, xar_cs_collect_topfns_loop/2, xar_cs_collect_topfns/1, xar_cs_skip_str_esc/3, xar_cs_skip_str/3, xar_cs_bar_name_loop/4, xar_cs_bar_tok_p/3, xar_cs_decode_sym/3, xar_cs_bindable_sym/3, xar_cs_apply_pending_loop/3, xar_cs_apply_pending/3, xar_cs_bump/1, xar_cs_close_frame/1, xar_cs_push_open/2, xar_cs_emit/5, xar_cs_handle_atom/9, xar_cs_loop_ann/10, xar_compact_src_rewrite_opts/3, xar_compact_src_rewrite/2, xar_render_compact_src/3, xar_mnorm_variants/2, xar_mnorm_variant_names/2, xar_mnorm_alt_vars/3, xar_mnorm_alt_vars_list/3, xar_mnorm_check_pat/2, xar_mnorm_check_pats/2, xar_mnorm_check_alts/3, xar_mnorm_ctor/2, xar_mnorm_disjoint_p/3, xar_mnorm_seq_kind_p/2, xar_mnorm_disjoint_list_p/3, xar_mnorm_alts_disjoint_p/2, xar_mnorm_disjoint_all_p/3, xar_mnorm_bad_or_p/4, xar_mnorm_bad_or_list_p/4, xar_mnorm_clauses/4, xar_mnorm_match_form/3, xar_mnorm_forms/2, xar_py_ident_span_p/3, xar_py_has_param_ann_loop/3, xar_py_needs_future_ann_p/2, xar_render_program_with_cases/5, xar_render_program_dispatch/5, xar_render_program_src/4, xar_render_program/3]).

%% Return true when symbol `x` equals any of the listed quoted symbols (evaluating `x` once).
% @macro
xar_cs_m_sym_in(X, Syms) ->
    Go = fun(Self, V, Xs, Acc) -> case (Xs =:= nil orelse Xs =:= []) of
            true -> lists:reverse(Acc);
            false -> Self(Self, V, al_cdr(Xs), al_cons([eq, V, [quote, al_car(Xs)]], Acc))
        end end,
    ['let', [['x#', X]], (['or'] ++ Go(Go, 'x#', Syms, nil))].

%% Only aliases whose behaviour is identical for EVERY input (including ill-typed ones and
%% error messages) may be canonicalized: verified against the compiler.  The polymorphic
%% 1-token forms len/at/put/str/sym/int are NOT equivalent to the typed builtins
%% (string-length, vec-ref, vec-set, number-to-string, string-to-number, ...): the typed
%% ones raise on wrong types or differ on valid input (f64->str 5 = "5.0"), the polymorphic
%% ones silently accept, so rewriting one into the other would change behaviour.
xar_compact_rename_builtin(Hn) ->
    xar_pjtr_m_str_case(
        Hn,
        ("string-append")(cat),
        ("substring")(sub),
        ("map-get")(get),
        ("map-get-or")('get-or'),
        ("map-has")(has),
        ("map-del")(del),
        else_(nil)
    ).

%% Record a non-wildcard bound symbol in the compact rewriter's lexical shadow set.
xar_compact_bind_sym(Sym, Bound) ->
    case is_atom(Sym) of
        true ->
            Nm = al_str(Sym),
            case (Nm =:= "_") of
                true -> Bound;
                false -> al_put(Bound, Nm, true)
            end;
        false -> Bound
    end.

%% Extract the variable symbol from a possibly typed `let` binder and add it to the lexical shadow
%% set.
xar_compact_bind_lhs(Lhs, Bound) ->
    {values, Sym, _Ht, _Ty} = xar_split_let_lhs(Lhs),
    xar_compact_bind_sym(Sym, Bound).

%% Add all parameter symbols (including rest parameters) of a `def`/`lambda` to the compact rewriter's
%% shadow set.
xar_compact_bind_params(Ps, Bound) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Bound;
        false -> case (is_list(Ps) andalso Ps =/= []) of
            true -> {values, Sym, _Ht, _Ty} = xar_split_typed_item(al_car(Ps)),
            xar_compact_bind_params(al_cdr(Ps), xar_compact_bind_sym(Sym, Bound));
            false -> case is_atom(Ps) of
                true -> xar_compact_bind_sym(Ps, Bound);
                false -> Bound
            end
        end
    end.

%% Recursively compact refinement predicates inside typed parameter declarations while leaving plain
%% parameters untouched.
xar_compact_params_list_ctx(Ps, Bound, Stbl, ModCtx, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> case (is_list(Ps) andalso Ps =/= []) of
            true -> {values, Sym, HasTy, Ty, HasPred, Pred} = xar_split_typed_param(al_car(Ps)),
            case al_truthy(HasPred) of
                true ->
                    xar_compact_params_list_ctx(
                        al_cdr(Ps),
                        Bound,
                        Stbl,
                        ModCtx,
                        al_cons([Sym, Ty, xar_compact_expr_ctx(Pred, Bound, Stbl, ModCtx)], Acc)
                    );
                false -> xar_compact_params_list_ctx(al_cdr(Ps), Bound, Stbl, ModCtx, al_cons(al_car(Ps), Acc))
            end;
            false -> xar_rev_append(Acc, Ps)
        end
    end.

%% Add all destructured binder variables of an `mv-let`/`bind` form to the compact rewriter's shadow
%% set.
xar_compact_bind_var_list(Vars, Bound) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> Bound;
        false -> case (is_list(Vars) andalso Vars =/= []) of
            true -> xar_compact_bind_var_list(al_cdr(Vars), xar_compact_bind_lhs(al_car(Vars), Bound));
            false -> case is_atom(Vars) of
                true -> xar_compact_bind_sym(Vars, Bound);
                false -> Bound
            end
        end
    end.

%% Collect lexical binders introduced by a list of match sub-patterns for the compact rewriter.
xar_compact_pat_bind_list(Pats, Bound) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true -> Bound;
        false -> case (is_list(Pats) andalso Pats =/= []) of
            true -> xar_compact_pat_bind_list(al_cdr(Pats), xar_compact_pat_bind(al_car(Pats), Bound));
            false -> xar_compact_pat_bind(Pats, Bound)
        end
    end.

%% Record bindings introduced by `(record (:k) (:k pat) (:k :opt pat [dflt]) (:k :default e) &open rest)` field specs.
% local
xar_compact_rec_pat_bind(Fs, Bound) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> Bound;
        false ->
            F = al_car(Fs),
            xar_compact_rec_pat_bind(
                al_cdr(Fs),
                case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F)))) of
                    true -> Ks = al_str(al_car(F)),
                    IsKw = ((al_len(Ks) > 1) andalso (al_at(Ks, 0) =:= 58)),
                    Tail = al_cdr(F),
                    T0Low = case ((is_list(Tail) andalso Tail =/= []) andalso
                        is_atom(al_car(Tail)) andalso
                        (not al_null(al_car(Tail)))) of
                        true -> string:lowercase(al_str(al_car(Tail)));
                        false -> ""
                    end,
                    case (al_truthy(IsKw) andalso ((Tail =:= nil orelse Tail =:= []) orelse (T0Low =:= ":default"))) of
                        true -> Pun = string:lowercase(al_sub(Ks, 1, al_len(Ks))),
                        case ((Pun =:= "_") orelse (Pun =:= "t") orelse (Pun =:= "nil")) of
                            true -> Bound;
                            false -> al_put(Bound, Pun, true)
                        end;
                        false -> case ((T0Low =:= ":opt") andalso al_pairp(al_cdr(Tail))) of
                            true -> xar_compact_pat_bind(al_car(al_cdr(Tail)), Bound);
                            false -> case (is_list(Tail) andalso Tail =/= []) of
                                true -> xar_compact_pat_bind(al_car(Tail), Bound);
                                false -> Bound
                            end
                        end
                    end;
                    false -> case (is_atom(F) andalso
                        (not (F =:= nil orelse F =:= [])) andalso
                        (not (string:lowercase(al_str(F)) =:= "&open"))) of
                        true -> xar_compact_pat_bind(F, Bound);
                        false -> Bound
                    end
                end
            )
    end.

%% Record variable symbols bound by a `match` pattern (skipping literals, quotes, `_`, `nil`, `t`) so
%% body rewrites respect shadowing.
xar_compact_pat_bind(Pat, Bound) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_float(Pat) orelse
        is_list(Pat)) of
        true -> Bound;
        false -> case is_atom(Pat) of
            true -> Nm = al_str(Pat),
            case ((Nm =:= "_") orelse (Nm =:= "nil") orelse (Nm =:= "t")) of
                true -> Bound;
                false -> al_put(Bound, Nm, true)
            end;
            false -> case (not (is_list(Pat) andalso Pat =/= [])) of
                true -> Bound;
                false -> case (is_atom(al_car(Pat)) andalso ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit'))) of
                    true -> Bound;
                    false -> case (is_atom(al_car(Pat)) andalso (al_car(Pat) =:= record)) of
                        true -> xar_compact_rec_pat_bind(al_cdr(Pat), Bound);
                        false -> case is_atom(al_car(Pat)) of
                            true -> xar_compact_pat_bind_list(al_cdr(Pat), Bound);
                            false -> Bound
                        end
                    end
                end
            end
        end
    end.

%% Apply semantics-preserving compact canonicalization to every expression in a list.
xar_compact_expr_list_ctx(Xs, Bound, Stbl, ModCtx, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xar_compact_expr_list_ctx(
                al_cdr(Xs),
                Bound,
                Stbl,
                ModCtx,
                al_cons(xar_compact_expr_ctx(al_car(Xs), Bound, Stbl, ModCtx), Acc)
            )
    end.

%% Compact parallel `let`/`par-let` binding RHS expressions under the outer shadow set while
%% accumulating newly bound names.
xar_compact_let_bnds_ctx(Bnds, OuterBound, CurBound, Stbl, ModCtx, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, lists:reverse(Acc), CurBound};
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true ->
                    Lhs = al_car(B),
                    Rhs2 = xar_compact_expr_ctx(al_car(al_cdr(B)), OuterBound, Stbl, ModCtx),
                    Nb = [Lhs | al_cons(Rhs2, al_cdr(al_cdr(B)))],
                    Nbound = xar_compact_bind_lhs(Lhs, CurBound),
                    xar_compact_let_bnds_ctx(al_cdr(Bnds), OuterBound, Nbound, Stbl, ModCtx, al_cons(Nb, Acc));
                false ->
                    xar_compact_let_bnds_ctx(
                        al_cdr(Bnds),
                        OuterBound,
                        xar_compact_bind_lhs(B, CurBound),
                        Stbl,
                        ModCtx,
                        al_cons(B, Acc)
                    )
            end
    end.

%% Compact sequential `let*` bindings, extending the lexical shadow set after each binding.
xar_compact_letstar_bnds_ctx(Bnds, Bound, Stbl, ModCtx, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, lists:reverse(Acc), Bound};
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true ->
                    Lhs = al_car(B),
                    Rhs2 = xar_compact_expr_ctx(al_car(al_cdr(B)), Bound, Stbl, ModCtx),
                    Nb = [Lhs | al_cons(Rhs2, al_cdr(al_cdr(B)))],
                    Nbound = xar_compact_bind_lhs(Lhs, Bound),
                    xar_compact_letstar_bnds_ctx(al_cdr(Bnds), Nbound, Stbl, ModCtx, al_cons(Nb, Acc));
                false ->
                    xar_compact_letstar_bnds_ctx(
                        al_cdr(Bnds),
                        xar_compact_bind_lhs(B, Bound),
                        Stbl,
                        ModCtx,
                        al_cons(B, Acc)
                    )
            end
    end.

%% Compact every test and body expression across all `(cond ...)` clauses.
xar_compact_cond_clauses_ctx(Clauses, Bound, Stbl, ModCtx, Acc) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Cl = al_car(Clauses),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xar_proper_list_p(Cl))) of
                true ->
                    xar_compact_cond_clauses_ctx(
                        al_cdr(Clauses),
                        Bound,
                        Stbl,
                        ModCtx,
                        al_cons(xar_compact_expr_list_ctx(Cl, Bound, Stbl, ModCtx, nil), Acc)
                    );
                false -> xar_compact_cond_clauses_ctx(al_cdr(Clauses), Bound, Stbl, ModCtx, al_cons(Cl, Acc))
            end
    end.

%% Compact `case` clause bodies while leaving the literal key patterns in clause heads untouched.
xar_compact_case_clauses_ctx(Clauses, Bound, Stbl, ModCtx, Acc) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Cl = al_car(Clauses),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xar_proper_list_p(Cl))) of
                true ->
                    Ncl = al_cons(al_car(Cl), xar_compact_expr_list_ctx(al_cdr(Cl), Bound, Stbl, ModCtx, nil)),
                    xar_compact_case_clauses_ctx(al_cdr(Clauses), Bound, Stbl, ModCtx, al_cons(Ncl, Acc));
                false -> xar_compact_case_clauses_ctx(al_cdr(Clauses), Bound, Stbl, ModCtx, al_cons(Cl, Acc))
            end
    end.

%% Compact `match` clause `:when` guards and bodies under each clause's pattern-extended shadow set.
xar_compact_match_clauses_ctx(Clauses, Bound, Stbl, ModCtx, Acc) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Cl = al_car(Clauses),
            case ((is_list(Cl) andalso Cl =/= []) andalso
                al_truthy(xar_proper_list_p(Cl)) andalso
                al_pairp(al_cdr(Cl))) of
                true ->
                    {values, Pat, HasG, Guard, Body} = xar_split_match_clause(Cl),
                    Cbound = xar_compact_pat_bind(Pat, Bound),
                    Body2 = xar_compact_expr_list_ctx(Body, Cbound, Stbl, ModCtx, nil),
                    Ncl = case al_truthy(HasG) of
                        true -> [Pat | [al_car(al_cdr(Cl)) | al_cons(xar_compact_expr_ctx(Guard, Cbound, Stbl, ModCtx), Body2)]];
                        false -> al_cons(Pat, Body2)
                    end,
                    xar_compact_match_clauses_ctx(al_cdr(Clauses), Bound, Stbl, ModCtx, al_cons(Ncl, Acc));
                false -> xar_compact_match_clauses_ctx(al_cdr(Clauses), Bound, Stbl, ModCtx, al_cons(Cl, Acc))
            end
    end.

%% Compact `recv-match` `:after` timeout clauses and pattern-guarded message clauses.
xar_compact_recv_clauses_ctx(Clauses, Bound, Stbl, ModCtx, Acc) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Cl = al_car(Clauses),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xar_proper_list_p(Cl))) of
                true ->
                    case (al_pairp(al_car(Cl)) andalso
                        is_atom(al_car(al_car(Cl))) andalso
                        (string:lowercase(al_str(al_car(al_car(Cl)))) =:= ":after")) of
                        true ->
                            A0 = al_car(Cl),
                            Na0 = case al_pairp(al_cdr(A0)) of
                                true -> [al_car(A0) | al_cons(xar_compact_expr_ctx(al_car(al_cdr(A0)), Bound, Stbl, ModCtx), al_cdr(al_cdr(A0)))];
                                false -> A0
                            end,
                            Ncl = al_cons(Na0, xar_compact_expr_list_ctx(al_cdr(Cl), Bound, Stbl, ModCtx, nil)),
                            xar_compact_recv_clauses_ctx(al_cdr(Clauses), Bound, Stbl, ModCtx, al_cons(Ncl, Acc));
                        false ->
                            {values, Pat, HasG, Guard, Body} = xar_split_match_clause(Cl),
                            Cbound = xar_compact_pat_bind(Pat, Bound),
                            Body2 = xar_compact_expr_list_ctx(Body, Cbound, Stbl, ModCtx, nil),
                            Ncl_1 = case al_truthy(HasG) of
                                true -> [Pat | [al_car(al_cdr(Cl)) | al_cons(xar_compact_expr_ctx(Guard, Cbound, Stbl, ModCtx), Body2)]];
                                false -> al_cons(Pat, Body2)
                            end,
                            xar_compact_recv_clauses_ctx(al_cdr(Clauses), Bound, Stbl, ModCtx, al_cons(Ncl_1, Acc))
                    end;
                false -> xar_compact_recv_clauses_ctx(al_cdr(Clauses), Bound, Stbl, ModCtx, al_cons(Cl, Acc))
            end
    end.

%% Compact a function/lambda's optional return refinement predicate (with `result` bound and local
%% type parameters), capability/effect header, and body forms.
xar_compact_ret_rest_tp_ev(Rest, Bound, Stbl, Tpset, Evset, ModCtx) ->
    {values, HasRet, RawRet, HasCap, CapSpec, Reqs, Ens, Decs, Body} = xar_split_defun_parts_ev(Rest, Evset),
    AfterRetList = case al_truthy(HasRet) of
        true -> R2 = al_cdr(al_cdr(Rest)),
        case al_truthy(HasCap) of
            true -> al_cdr(R2);
            false -> R2
        end;
        false -> case al_truthy(HasCap) of
            true -> al_cdr(Rest);
            false -> Rest
        end
    end,
    CompRest = case ((HasRet =:= nil orelse HasRet =:= []) andalso
        (HasCap =:= nil orelse HasCap =:= []) andalso
        (Reqs =:= nil orelse Reqs =:= []) andalso
        (Ens =:= nil orelse Ens =:= []) andalso
        (Decs =:= nil orelse Decs =:= [])) of
        true -> xar_compact_expr_list_ctx(Rest, Bound, Stbl, ModCtx, nil);
        false -> xar_compact_expr_list_ctx(AfterRetList, Bound, Stbl, ModCtx, nil)
    end,
    WithCap = case al_truthy(HasCap) of
        true -> al_cons(CapSpec, CompRest);
        false -> CompRest
    end,
    case (not al_truthy(HasRet)) of
        true -> WithCap;
        false ->
            {values, Rbase, HasRp, Rpred} = xar_split_ret_refinement_tp(RawRet, Stbl, Tpset, ModCtx),
            Nret = case al_truthy(HasRp) of
                true -> [Rbase, xar_compact_expr_ctx(Rpred, al_put(Bound, "result", true), Stbl, ModCtx)];
                false -> RawRet
            end,
            ['->' | al_cons(Nret, WithCap)]
    end.

%% Compact a function/lambda's optional return refinement predicate (with `result` bound and local
%% type parameters), static capability header, and body forms.
xar_compact_ret_rest_tp(Rest, Bound, Stbl, Tpset, ModCtx) ->
    xar_compact_ret_rest_tp_ev(Rest, Bound, Stbl, Tpset, nil, ModCtx).

%% Compact a function/lambda's optional return refinement predicate (with `result` bound), capability
%% header, and body forms.
xar_compact_ret_rest_ctx(Rest, Bound, Stbl, ModCtx) ->
    xar_compact_ret_rest_tp(Rest, Bound, Stbl, nil, ModCtx).

%% Quasiquote depth-aware walker for AST compact rewriting (Sol-5):
%% never rewrites heads or keywords inside quasiquoted data; only rewrites active unquoted code at depth 1.
xar_compact_qq_ctx(Expr, Depth, Bound, Stbl, ModCtx) ->
    case (not (is_list(Expr) andalso Expr =/= [])) of
        true -> Expr;
        false -> case (is_atom(al_car(Expr)) andalso
            al_truthy(xar_proper_list_p(Expr)) andalso
            (xar_proper_list_len(Expr) =:= 2)) of
            true -> Hn = al_str(al_car(Expr)),
            case (Hn =:= "quasiquote") of
                true -> [al_car(Expr), xar_compact_qq_ctx(al_car(al_cdr(Expr)), al_wrap((Depth + 1)), Bound, Stbl, ModCtx)];
                false -> case ((Hn =:= "unquote") orelse (Hn =:= "unquote-splicing")) of
                    true -> case (Depth =:= 1) of
                        true -> [al_car(Expr), xar_compact_expr_ctx(al_car(al_cdr(Expr)), Bound, Stbl, ModCtx)];
                        false -> [al_car(Expr), xar_compact_qq_ctx(al_car(al_cdr(Expr)), al_wrap((Depth - 1)), Bound, Stbl, ModCtx)]
                    end;
                    false -> al_cons(xar_compact_qq_ctx(al_car(Expr), Depth, Bound, Stbl, ModCtx), xar_compact_qq_ctx(al_cdr(Expr), Depth, Bound, Stbl, ModCtx))
                end
            end;
            false -> al_cons(xar_compact_qq_ctx(al_car(Expr), Depth, Bound, Stbl, ModCtx), xar_compact_qq_ctx(al_cdr(Expr), Depth, Bound, Stbl, ModCtx))
        end
    end.

%% AST-level compact canonicalizer rewriting exact aliases (`mv-let`->`bind`, 0-arg `make-map`->`map`,
%% Strip any leading `mod/` prefix from a symbol name so qualified `lib/macros.aln` binders are recognized.
% local
% -spec xar_compact_base_name(string()) -> string().
xar_compact_base_name(S) ->
    N = al_len(S),
    xar_compact_base_name_loop(S, al_wrap((N - 1)), N).

%% Tail-recursive backward scan for `/` in `xar-compact-base-name`.
% local
% -spec xar_compact_base_name_loop(string(), integer(), integer()) -> string().
xar_compact_base_name_loop(S, I, N) ->
    case (I < 0) of
        true -> S;
        false -> case (al_at(S, I) =:= 47) of
            true -> al_sub(S, al_wrap((I + 1)), N);
            false -> xar_compact_base_name_loop(S, al_wrap((I - 1)), N)
        end
    end.

%% Rewrite `let-some` / `let-result` (both standard and 2-ctor forms) with sequential `let*` scoping.
% local
xar_compact_let_adt_ctx(Hd, Args, Bound, Stbl, ModCtx) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_car(Args)) andalso
        al_pairp(al_car(al_car(Args))) andalso
        al_truthy(xar_proper_list_p(al_car(Args)))) of
        true -> {values, Bnds2, Bound2} = xar_compact_letstar_bnds_ctx(al_car(Args), Bound, Stbl, ModCtx, nil),
        [Hd | al_cons(Bnds2, xar_compact_expr_list_ctx(al_cdr(Args), Bound2, Stbl, ModCtx, nil))];
        false -> case ((is_list(Args) andalso Args =/= []) andalso
            al_pairp(al_cdr(Args)) andalso
            al_truthy(xar_proper_list_p(al_car(al_cdr(Args))))) of
            true -> {values, Bnds2_1, Bound2_1} = xar_compact_letstar_bnds_ctx(al_car(al_cdr(Args)), Bound, Stbl, ModCtx, nil),
            [Hd | [al_car(Args) | al_cons(Bnds2_1, xar_compact_expr_list_ctx(al_cdr(al_cdr(Args)), Bound2_1, Stbl, ModCtx, nil))]];
            false -> al_cons(Hd, xar_compact_expr_list_ctx(Args, Bound, Stbl, ModCtx, nil))
        end
    end.

%% Compact single-binding `(x e)` or multi-binding `((x e) ((y T) e2) ...)` `if-some`/`when-some`/`if-let`/`when-let`.
% local
xar_compact_some_form_ctx(Hd, Bhn, Args, Bound, Stbl, ModCtx) ->
    Bnds = al_car(Args),
    Rest = al_cdr(Args),
    IsIf = ((Bhn =:= "if-some") orelse (Bhn =:= "if-let")),
    {values, Nbnds, Bound2} = case (is_atom(al_car(Bnds)) andalso al_pairp(al_cdr(Bnds))) of
        true ->
            Rhs2 = xar_compact_expr_ctx(al_car(al_cdr(Bnds)), Bound, Stbl, ModCtx),
            {values, [al_car(Bnds) | al_cons(Rhs2, al_cdr(al_cdr(Bnds)))], xar_compact_bind_lhs(al_car(Bnds), Bound)};
        false -> xar_compact_letstar_bnds_ctx(Bnds, Bound, Stbl, ModCtx, nil)
    end,
    case (al_truthy(IsIf) andalso (is_list(Rest) andalso Rest =/= []) andalso al_pairp(al_cdr(Rest))) of
        true -> [Hd | [Nbnds | [xar_compact_expr_ctx(al_car(Rest), Bound2, Stbl, ModCtx) | al_cons(xar_compact_expr_ctx(al_car(al_cdr(Rest)), Bound, Stbl, ModCtx), xar_compact_expr_list_ctx(al_cdr(al_cdr(Rest)), Bound, Stbl, ModCtx, nil))]]];
        false -> [Hd | al_cons(Nbnds, xar_compact_expr_list_ctx(Rest, Bound2, Stbl, ModCtx, nil))]
    end.

%% Canonicalize an expression AST by rewriting long-form builtins (`defun`->`def`, `mv-let`->`bind`,
%% `string-append`->`cat`, etc.) while respecting lexical shadowing.
xar_compact_expr_ctx(Expr, Bound, Stbl, ModCtx) ->
    case ((not (is_list(Expr) andalso Expr =/= [])) orelse (not al_truthy(xar_proper_list_p(Expr)))) of
        true -> Expr;
        false ->
            Hd = al_car(Expr),
            Args = al_cdr(Expr),
            case (not is_atom(Hd)) of
                true -> al_cons(xar_compact_expr_ctx(Hd, Bound, Stbl, ModCtx), xar_compact_expr_list_ctx(Args, Bound, Stbl, ModCtx, nil));
                false ->
                    Hn = al_str(Hd),
                    Bhn = xar_compact_base_name(Hn),
                    case al_truthy(xar_str_eq2(Hn, "quote", "__xa_vec_lit")) of
                        true -> Expr;
                        false -> case ((Hn =:= "quasiquote") andalso (xar_proper_list_len(Args) =:= 1)) of
                            true -> [Hd, xar_compact_qq_ctx(al_car(Args), 1, Bound, Stbl, ModCtx)];
                            false -> case (al_truthy(xar_str_eq2(Hn, "mv-let", "bind")) andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                al_pairp(al_cdr(Args))) of
                                true -> Vars = al_car(Args),
                                Prod2 = xar_compact_expr_ctx(al_car(al_cdr(Args)), Bound, Stbl, ModCtx),
                                Bound2 = xar_compact_bind_var_list(Vars, Bound),
                                Body2 = xar_compact_expr_list_ctx(al_cdr(al_cdr(Args)), Bound2, Stbl, ModCtx, nil),
                                [bind | [Vars | al_cons(Prod2, Body2)]];
                                false -> case (al_truthy(xar_str_eq2(Hn, "let", "par-let")) andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    al_truthy(xar_proper_list_p(al_car(Args)))) of
                                    true -> {values, Bnds2, Bound2_1} = xar_compact_let_bnds_ctx(al_car(Args), Bound, Bound, Stbl, ModCtx, nil),
                                    [case (Hn =:= "par-let") of
    true -> 'par-let';
    false -> 'let'
end | al_cons(Bnds2, xar_compact_expr_list_ctx(al_cdr(Args), Bound2_1, Stbl, ModCtx, nil))];
                                    false -> case (((Hn =:= "let*") orelse (Bhn =:= "let-ok") orelse (Bhn =:= "and-let*")) andalso
                                        (is_list(Args) andalso Args =/= []) andalso
                                        al_truthy(xar_proper_list_p(al_car(Args)))) of
                                        true -> {values, Bnds2_1, Bound2_2} = xar_compact_letstar_bnds_ctx(al_car(Args), Bound, Stbl, ModCtx, nil),
                                        [Hd | al_cons(Bnds2_1, xar_compact_expr_list_ctx(al_cdr(Args), Bound2_2, Stbl, ModCtx, nil))];
                                        false -> case ((Bhn =:= "let-some") orelse (Bhn =:= "let-result")) of
                                            true -> xar_compact_let_adt_ctx(Hd, Args, Bound, Stbl, ModCtx);
                                            false -> case ((Bhn =:= "do-with") andalso
                                                (is_list(Args) andalso Args =/= []) andalso
                                                al_pairp(al_cdr(Args)) andalso
                                                al_truthy(xar_proper_list_p(al_car(al_cdr(Args))))) of
                                                true -> Bf2 = xar_compact_expr_ctx(al_car(Args), Bound, Stbl, ModCtx),
                                                {values, Bnds2_2, Bound2_3} = xar_compact_letstar_bnds_ctx(al_car(al_cdr(Args)), Bound, Stbl, ModCtx, nil),
                                                [Hd | [Bf2 | al_cons(Bnds2_2, xar_compact_expr_list_ctx(al_cdr(al_cdr(Args)), Bound2_3, Stbl, ModCtx, nil))]];
                                                false -> case ((Bhn =:= "as->") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                    true -> E2 = xar_compact_expr_ctx(al_car(Args), Bound, Stbl, ModCtx),
                                                    Nm = al_car(al_cdr(Args)),
                                                    Bound2_4 = xar_compact_bind_lhs(Nm, Bound),
                                                    [Hd | [E2 | al_cons(Nm, xar_compact_expr_list_ctx(al_cdr(al_cdr(Args)), Bound2_4, Stbl, ModCtx, nil))]];
                                                    false -> case ((Hn =:= "lambda") andalso (is_list(Args) andalso Args =/= [])) of
                                                        true -> Params = al_car(Args),
                                                        Bound2_5 = xar_compact_bind_params(Params, Bound),
                                                        Params2 = xar_compact_params_list_ctx(Params, Bound2_5, Stbl, ModCtx, nil),
                                                        Rest2 = xar_compact_ret_rest_ctx(al_cdr(Args), Bound2_5, Stbl, ModCtx),
                                                        [lambda | al_cons(Params2, Rest2)];
                                                        false -> case (Hn =:= "cond") of
                                                            true -> al_cons('cond', xar_compact_cond_clauses_ctx(Args, Bound, Stbl, ModCtx, nil));
                                                            false -> case ((Hn =:= "case") andalso (is_list(Args) andalso Args =/= [])) of
                                                                true -> ['case' | al_cons(xar_compact_expr_ctx(al_car(Args), Bound, Stbl, ModCtx), xar_compact_case_clauses_ctx(al_cdr(Args), Bound, Stbl, ModCtx, nil))];
                                                                false -> case ((Hn =:= "match") andalso (is_list(Args) andalso Args =/= [])) of
                                                                    true -> [match | al_cons(xar_compact_expr_ctx(al_car(Args), Bound, Stbl, ModCtx), xar_compact_match_clauses_ctx(al_cdr(Args), Bound, Stbl, ModCtx, nil))];
                                                                    false -> case ((Hn =:= "recv-match") andalso (is_list(Args) andalso Args =/= [])) of
                                                                        true -> al_cons('recv-match', xar_compact_recv_clauses_ctx(Args, Bound, Stbl, ModCtx, nil));
                                                                        false -> case (((Bhn =:= "if-some") orelse
                                                                                (Bhn =:= "when-some") orelse
                                                                                (Bhn =:= "if-let") orelse
                                                                                (Bhn =:= "when-let")) andalso
                                                                            (is_list(Args) andalso Args =/= []) andalso
                                                                            al_pairp(al_car(Args)) andalso
                                                                            al_truthy(xar_proper_list_p(al_car(Args)))) of
                                                                            true -> xar_compact_some_form_ctx(Hd, Bhn, Args, Bound, Stbl, ModCtx);
                                                                            false -> case (((Hn =:= "if-match") orelse (Hn =:= "when-match")) andalso
                                                                                (is_list(Args) andalso Args =/= []) andalso
                                                                                al_pairp(al_cdr(Args))) of
                                                                                true -> Pat = al_car(Args),
                                                                                Scrut2 = xar_compact_expr_ctx(al_car(al_cdr(Args)), Bound, Stbl, ModCtx),
                                                                                Bound2_6 = xar_compact_pat_bind(Pat, Bound),
                                                                                Rest = al_cdr(al_cdr(Args)),
                                                                                case ((Hn =:= "if-match") andalso (is_list(Rest) andalso Rest =/= []) andalso al_pairp(al_cdr(Rest))) of
                                                                                    true -> [Hd | [Pat | [Scrut2 | [xar_compact_expr_ctx(al_car(Rest), Bound2_6, Stbl, ModCtx) | al_cons(xar_compact_expr_ctx(al_car(al_cdr(Rest)), Bound, Stbl, ModCtx), xar_compact_expr_list_ctx(al_cdr(al_cdr(Rest)), Bound, Stbl, ModCtx, nil))]]]];
                                                                                    false -> [Hd | [Pat | al_cons(Scrut2, xar_compact_expr_list_ctx(Rest, Bound2_6, Stbl, ModCtx, nil))]]
                                                                                end;
                                                                                false -> case ((Hn =:= "pack-dyn") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                                                    true -> [Hd | al_cons(al_car(Args), xar_compact_expr_list_ctx(al_cdr(Args), Bound, Stbl, ModCtx, nil))];
                                                                                    false -> case al_truthy(xar_str_eq2(Hn, "with-arena", "->>")) of
                                                                                        true -> al_cons(Hd, xar_compact_expr_list_ctx(Args, Bound, Stbl, ModCtx, nil));
                                                                                        false -> case ((Hn =:= "make-map") andalso (Args =:= nil orelse Args =:= [])) of
                                                                                            true -> case (maps:is_key("make-map", Bound) orelse maps:is_key("map", Bound)) of
                                                                                                true -> Expr;
                                                                                                false -> [map]
                                                                                            end;
                                                                                            false -> Ren = case maps:is_key(Hn, Bound) of
                                                                                                true -> nil;
                                                                                                false -> xar_compact_rename_builtin(Hn)
                                                                                            end,
                                                                                            Nhd = case ((not (Ren =:= nil orelse Ren =:= [])) andalso (not maps:is_key(al_str(Ren), Bound))) of
                                                                                                true -> Ren;
                                                                                                false -> Hd
                                                                                            end,
                                                                                            al_cons(Nhd, xar_compact_expr_list_ctx(Args, Bound, Stbl, ModCtx, nil))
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

%% Canonicalize top-level declarations (`defun`->`def`, `defun-local`->`def-`, `defstruct`->`struct`)
%% with top-level shadow bindings seeded in `top-bound`.
xar_compact_top_form_ctx_b(F, TopBound, Stbl, ModCtx) ->
    case (not ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        al_truthy(xar_proper_list_p(F)))) of
        true -> xar_compact_expr_ctx(F, TopBound, Stbl, ModCtx);
        false ->
            Hn = al_str(al_car(F)),
            Flen = xar_proper_list_len(F),
            case (((Hn =:= "defun") orelse (Hn =:= "defun-local") orelse (Hn =:= "def") orelse (Hn =:= "def-")) andalso
                (Flen >= 3) andalso
                al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) of
                true -> {values, _Fsym, _Fraw, Tps0} = xar_split_fn_hdr(al_car(al_cdr(F))),
                {values, Tps, Evs} = xar_partition_tparams(Tps0),
                Nhd = case al_truthy(xar_str_eq2(Hn, "defun", "def")) of
                    true -> def;
                    false -> 'def-'
                end,
                Fname = al_car(al_cdr(F)),
                Tpset = case (Tps =:= nil orelse Tps =:= []) of
                    true -> nil;
                    false -> xar_tparam_strs_to_set(Tps, #{})
                end,
                Evset = case (Evs =:= nil orelse Evs =:= []) of
                    true -> nil;
                    false -> xar_tparam_strs_to_set(Evs, #{})
                end,
                Params = al_car(al_cdr(al_cdr(F))),
                Rest = al_cdr(al_cdr(al_cdr(F))),
                Bound = xar_compact_bind_params(Params, TopBound),
                Params2 = xar_compact_params_list_ctx(Params, Bound, Stbl, ModCtx, nil),
                Rest2 = xar_compact_ret_rest_tp_ev(Rest, Bound, Stbl, Tpset, Evset, ModCtx),
                [Nhd | [Fname | al_cons(Params2, Rest2)]];
                false -> case al_truthy(xar_trait_form_p(F)) of
                    true -> F;
                    false -> case al_truthy(xar_t15_assoc_p(F)) of
                        true -> F;
                        false -> case (al_truthy(xar_impl_form_p(F)) andalso al_truthy(xar_impl_param_p(F))) of
                            true -> [al_car(F) | [al_car(al_cdr(F)) | al_cons(al_car(al_cdr(al_cdr(F))), xar_map_list(
    al_cdr(al_cdr(al_cdr(F))),
    fun(D) -> xar_compact_top_form_ctx_b(D, TopBound, Stbl, ModCtx) end
))]];
                            false -> case al_truthy(xar_impl_form_p(F)) of
                                true -> [al_car(F) | al_cons(al_car(al_cdr(F)), xar_map_list(
    al_cdr(al_cdr(F)),
    fun(D_1) -> xar_compact_top_form_ctx_b(D_1, TopBound, Stbl, ModCtx) end
))];
                                false -> case ((Hn =:= "defmacro") andalso (Flen >= 4) andalso is_atom(al_car(al_cdr(F)))) of
                                    true -> Params_1 = al_car(al_cdr(al_cdr(F))),
                                    Body = al_cdr(al_cdr(al_cdr(F))),
                                    Bound_1 = xar_compact_bind_params(Params_1, TopBound),
                                    [al_car(F) | [al_car(al_cdr(F)) | al_cons(Params_1, xar_compact_expr_list_ctx(Body, Bound_1, Stbl, ModCtx, nil))]];
                                    false -> case (al_truthy(xar_str_eq2(Hn, "defstruct", "struct")) andalso
                                        (Flen >= 2) andalso
                                        (is_atom(al_car(al_cdr(F))) orelse
                                            (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                                        true -> al_cons(struct, al_cdr(F));
                                        false -> case ((Hn =:= "data") andalso
                                            (Flen >= 2) andalso
                                            (is_atom(al_car(al_cdr(F))) orelse
                                                (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                                            true -> F;
                                            false -> case ((Hn =:= "type") andalso
                                                (Flen >= 3) andalso
                                                (is_atom(al_car(al_cdr(F))) orelse
                                                    (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                                                true -> F;
                                                false -> case al_truthy(xar_t21a_newtype_form_p(F)) of
                                                    true -> F;
                                                    false -> case al_truthy(xar_str_eq2(Hn, "export", "import")) of
                                                        true -> F;
                                                        false -> case ((Hn =:= "module") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                                                            true -> Mpfx = string:lowercase(al_str(al_car(al_cdr(F)))),
                                                            [module | al_cons(al_car(al_cdr(F)), xar_compact_forms_ctx_loop(al_cdr(al_cdr(F)), TopBound, Stbl, xar_mod_ctx_empty(Mpfx), nil))];
                                                            false -> xar_compact_expr_ctx(F, TopBound, Stbl, ModCtx)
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

%% Canonicalize a top-level declaration without pre-seeded top-level shadow bindings.
xar_compact_top_form_ctx(F, Stbl, ModCtx) ->
    xar_compact_top_form_ctx_b(F, #{}, Stbl, ModCtx).

%% Inner loop for `xar-compact-forms-ctx` carrying top-level shadow bindings across forms.
xar_compact_forms_ctx_loop(Forms, TopBound, Stbl, ModCtx, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            Mctx2 = case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (al_str(al_car(F)) =:= "import")) of
                true -> xar_mod_ctx_apply_import(ModCtx, F, Stbl);
                false -> ModCtx
            end,
            xar_compact_forms_ctx_loop(
                al_cdr(Forms),
                TopBound,
                Stbl,
                Mctx2,
                al_cons(xar_compact_top_form_ctx_b(F, TopBound, Stbl, ModCtx), Acc)
            )
    end.

%% Canonicalize a sequence of top-level forms while propagating `(import ...)` context and
%% top-level user definitions (`def`/`defmacro`/`data`/`struct`) for shadow-safe renaming.
xar_compact_forms_ctx(Forms, Stbl, ModCtx, Acc) ->
    xar_compact_forms_ctx_loop(Forms, xar_cs_collect_topfns(Forms), Stbl, ModCtx, Acc).

%% Tail-recursive flat formatter (handles strings with escapes, 'quote, #(vec), dotted pairs)
%% Split a cons chain into its reversed proper elements and dotted tail, stopping before
%% `__xa_vec_lit` tails.
xar_fmt_collect_list(Cur, Acc) ->
    case ((is_list(Cur) andalso Cur =/= []) andalso
        (not (is_atom(al_car(Cur)) andalso (al_car(Cur) =:= '__xa_vec_lit')))) of
        true -> xar_fmt_collect_list(al_cdr(Cur), al_cons(al_car(Cur), Acc));
        false -> al_cons(Acc, Cur)
    end.

%% Push reversed list elements separated by spaces onto the flat formatter's explicit work stack.
xar_fmt_push_rev_elems(Relems, Stk) ->
    case (Relems =:= nil orelse Relems =:= []) of
        true -> Stk;
        false ->
            Nxt = al_cdr(Relems),
            S1 = al_cons(al_cons(1, al_car(Relems)), Stk),
            S2 = case (Nxt =:= nil orelse Nxt =:= []) of
                true -> S1;
                false -> al_cons(al_cons(0, " "), S1)
            end,
            xar_fmt_push_rev_elems(Nxt, S2)
    end.

%% Tail-recursive stack machine serializing an S-expression onto a single line with escaped strings,
%% `'quote`, `#(vec)`, and dotted pairs.
xar_fmt_compact_flat_loop(Stk, Out) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> bytes_concat(lists:reverse(Out));
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            Tag = al_car(Top),
            Item = al_cdr(Top),
            case (Tag =:= 0) of
                true -> xar_fmt_compact_flat_loop(Rem, al_cons(Item, Out));
                false -> case (Item =:= nil orelse Item =:= []) of
                    true -> xar_fmt_compact_flat_loop(Rem, al_cons("nil", Out));
                    false -> case (Item =:= true) of
                        true -> xar_fmt_compact_flat_loop(Rem, al_cons("t", Out));
                        false -> case is_atom(Item) of
                            true -> xar_fmt_compact_flat_loop(Rem, al_cons(format_sexp(Item), Out));
                            false -> case is_number(Item) of
                                true -> xar_fmt_compact_flat_loop(Rem, al_cons(al_str(Item), Out));
                                false -> case is_float(Item) of
                                    true -> xar_fmt_compact_flat_loop(Rem, al_cons(al_str(Item), Out));
                                    false -> case is_list(Item) of
                                        true -> xar_fmt_compact_flat_loop(Rem, al_cons(format_sexp(Item), Out));
                                        false -> case (is_tuple(Item) andalso element(1, Item) =:= al_vec) of
                                            true -> Relems = lists:reverse(xar_vec_to_list(Item)),
                                            S1 = al_cons(al_cons(0, ")"), Rem),
                                            S2 = xar_fmt_push_rev_elems(Relems, S1),
                                            xar_fmt_compact_flat_loop(S2, al_cons("#(", Out));
                                            false -> case (is_list(Item) andalso Item =/= []) of
                                                true -> case (is_atom(al_car(Item)) andalso
                                                    (al_car(Item) =:= quote) andalso
                                                    al_pairp(al_cdr(Item)) andalso
                                                    al_null(al_cdr(al_cdr(Item)))) of
                                                    true -> xar_fmt_compact_flat_loop(al_cons(al_cons(1, al_car(al_cdr(Item))), Rem), al_cons("'", Out));
                                                    false -> case (is_atom(al_car(Item)) andalso
                                                        (al_car(Item) =:= '__xa_vec_lit') andalso
                                                        al_truthy(xar_proper_list_p(al_cdr(Item)))) of
                                                        true -> Relems_1 = lists:reverse(al_cdr(Item)),
                                                        S1_1 = al_cons(al_cons(0, ")"), Rem),
                                                        S2_1 = xar_fmt_push_rev_elems(Relems_1, S1_1),
                                                        xar_fmt_compact_flat_loop(S2_1, al_cons("#(", Out));
                                                        false -> case (is_atom(al_car(Item)) andalso
                                                            ((al_car(Item) =:= fn) orelse (al_car(Item) =:= function)) andalso
                                                            al_pairp(al_cdr(Item)) andalso
                                                            al_null(al_car(al_cdr(Item))) andalso
                                                            al_pairp(al_cdr(al_cdr(Item))) andalso
                                                            al_null(al_cdr(al_cdr(al_cdr(Item))))) of
                                                            true -> xar_fmt_compact_flat_loop(
                                                                [al_cons(0, ("(" ++ al_str(al_car(Item)) ++ " () ")) | [al_cons(1, al_car(al_cdr(al_cdr(Item)))) | al_cons(al_cons(0, ")"), Rem)]],
                                                                Out
                                                            );
                                                            false -> case (is_atom(al_car(Item)) andalso
                                                                ((al_car(Item) =:= fn) orelse (al_car(Item) =:= function)) andalso
                                                                (xar_proper_list_len(Item) =:= 4) andalso
                                                                al_truthy(xar_eff_spec_valid_p(al_nth(3, Item))) andalso
                                                                (al_null(al_car(al_cdr(Item))) orelse al_null(al_nth(3, Item)))) of
                                                                true -> Pitem = al_car(al_cdr(Item)),
                                                                Ritem = al_nth(2, Item),
                                                                Eitem = al_nth(3, Item),
                                                                SEnd = case (Eitem =:= nil orelse Eitem =:= []) of
                                                                    true -> al_cons(al_cons(0, " ())"), Rem);
                                                                    false -> [al_cons(0, " ") | [al_cons(1, Eitem) | al_cons(al_cons(0, ")"), Rem)]]
                                                                end,
                                                                SRet = [al_cons(0, " ") | al_cons(al_cons(1, Ritem), SEnd)],
                                                                SPar = case (Pitem =:= nil orelse Pitem =:= []) of
                                                                    true -> al_cons(al_cons(0, ("(" ++ al_str(al_car(Item)) ++ " ()")), SRet);
                                                                    false -> [al_cons(0, ("(" ++ al_str(al_car(Item)) ++ " ")) | al_cons(al_cons(1, Pitem), SRet)]
                                                                end,
                                                                xar_fmt_compact_flat_loop(SPar, Out);
                                                                false -> Col = xar_fmt_collect_list(Item, nil),
                                                                Relems_2 = al_car(Col),
                                                                Tail = al_cdr(Col),
                                                                S1_2 = al_cons(al_cons(0, ")"), Rem),
                                                                S2_2 = case (Tail =:= nil orelse Tail =:= []) of
                                                                    true -> S1_2;
                                                                    false -> [al_cons(0, " . ") | al_cons(al_cons(1, Tail), S1_2)]
                                                                end,
                                                                S3 = xar_fmt_push_rev_elems(Relems_2, S2_2),
                                                                xar_fmt_compact_flat_loop(S3, al_cons("(", Out))
                                                            end
                                                        end
                                                    end
                                                end;
                                                false -> xar_fmt_compact_flat_loop(Rem, al_cons(format_sexp(Item), Out))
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

%% Format an S-expression as a single flat canonical line.
xar_fmt_compact_flat(Val) ->
    xar_fmt_compact_flat_loop([al_cons(1, Val)], nil).

%% Prevent single-line collapsing when an empty parameter/binding list (`nil`) must print as `()` via
%% multi-line formatting.
xar_fmt_compact_has_empty_bindlist_p(Node) ->
    case ((is_list(Node) andalso Node =/= []) andalso is_atom(al_car(Node))) of
        true ->
            Hn = al_str(al_car(Node)),
            case ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) of
                true -> (al_pairp(al_cdr(Node)) andalso
                    al_pairp(al_cdr(al_cdr(Node))) andalso
                    al_null(al_car(al_cdr(al_cdr(Node)))));
                false -> case ((Hn =:= "lambda") orelse
                    (Hn =:= "let") orelse
                    (Hn =:= "par-let") orelse
                    (Hn =:= "let*") orelse
                    (Hn =:= "bind") orelse
                    (Hn =:= "mv-let")) of
                    true -> (al_pairp(al_cdr(Node)) andalso al_null(al_car(al_cdr(Node))));
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Format a parameter or binder list, printing empty `nil` as `()` instead of `nil`.
xar_fmt_compact_params(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> "()";
        false -> xar_fmt_compact_flat(Ps)
    end.

%% Format a sequence of indented child forms separated by a precomputed newline-and-padding string.
xar_fmt_compact_items(Items, Col, Sep, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            S = xar_fmt_compact_node(al_car(Items), Col),
            xar_fmt_compact_items(al_cdr(Items), Col, Sep, [S | al_cons(Sep, Acc)])
    end.

%% Pretty-print a `let`/`let*` binding pair on one line if it fits within column limits, or break
%% before its RHS.
xar_fmt_compact_binding(B, Bcol) ->
    Bflat = xar_fmt_compact_flat(B),
    case ((al_len(Bflat) =< 72) andalso (al_wrap((Bcol + al_len(Bflat))) =< 96)) of
        true -> Bflat;
        false -> case ((is_list(B) andalso B =/= []) andalso
            al_truthy(xar_proper_list_p(B)) andalso
            (xar_proper_list_len(B) =:= 2)) of
            true -> LhsS = xar_fmt_compact_flat(al_car(B)),
            Rhs = al_car(al_cdr(B)),
            RhsCol = al_wrap((Bcol + al_wrap((al_len(LhsS) + 2)))),
            case (RhsCol =< 60) of
                true -> ("(" ++ LhsS ++ " " ++ xar_fmt_compact_node(Rhs, RhsCol) ++ ")");
                false -> ("(" ++ LhsS ++ "\n" ++ xar_spaces_loop(al_wrap((Bcol + 2)), nil) ++ xar_fmt_compact_node(Rhs, al_wrap((Bcol + 2))) ++ ")")
            end;
            false -> Bflat
        end
    end.

%% Pretty-print a `let`/`let*` binding list with each binding aligned at the opening binding column.
xar_fmt_compact_bindings(Bnds, Bcol, First, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Bs = xar_fmt_compact_binding(al_car(Bnds), Bcol),
            Pfx = case al_truthy(First) of
                true -> "";
                false -> ("\n" ++ xar_spaces_loop(Bcol, nil))
            end,
            xar_fmt_compact_bindings(al_cdr(Bnds), Bcol, nil, [Bs | al_cons(Pfx, Acc)])
    end.

%% Pretty-print a `cond`/`case`/`match` clause flat when short, or with indented body lines when long.
xar_fmt_compact_clause(Cl, Col) ->
    Cflat = xar_fmt_compact_flat(Cl),
    case ((al_len(Cflat) =< 72) andalso (al_wrap((Col + al_len(Cflat))) =< 96)) of
        true -> Cflat;
        false -> case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xar_proper_list_p(Cl))) of
            true -> HeadS = xar_fmt_compact_node(al_car(Cl), al_wrap((Col + 1))),
            Sep = ("\n" ++ xar_spaces_loop(al_wrap((Col + 2)), nil)),
            BodyS = xar_fmt_compact_items(al_cdr(Cl), al_wrap((Col + 2)), Sep, nil),
            ("(" ++ HeadS ++ BodyS ++ ")");
            false -> Cflat
        end
    end.

%% Pretty-print a sequence of `cond`/`case`/`match` clauses separated by a newline and indentation.
xar_fmt_compact_clauses(Clauses, Col, Sep, Acc) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Cs = xar_fmt_compact_clause(al_car(Clauses), Col),
            xar_fmt_compact_clauses(al_cdr(Clauses), Col, Sep, [Cs | al_cons(Sep, Acc)])
    end.

%% Pretty-print `def`/`def-`/`defun`/`lambda` keeping name, params, optional `-> RetType`, and
%% capability/effect spec on the header line.
xar_fmt_compact_defun(Hn, Node, Col) ->
    IsLam = (Hn =:= "lambda"),
    Evset = case ((not al_truthy(IsLam)) andalso al_truthy(xar_fn_hdr_p(al_car(al_cdr(Node))))) of
        true ->
            {values, _Fs, _Fr, Tps0} = xar_split_fn_hdr(al_car(al_cdr(Node))),
            {values, _Vt, Evs} = xar_partition_tparams(Tps0),
            case (Evs =:= nil orelse Evs =:= []) of
                true -> nil;
                false -> xar_tparam_strs_to_set(Evs, #{})
            end;
        false -> nil
    end,
    Params = case al_truthy(IsLam) of
        true -> al_car(al_cdr(Node));
        false -> al_car(al_cdr(al_cdr(Node)))
    end,
    Pstr = xar_fmt_compact_params(Params),
    Hdr0 = case al_truthy(IsLam) of
        true -> ("(lambda " ++ Pstr);
        false -> ("(" ++ Hn ++ " " ++ xar_fmt_compact_flat(al_car(al_cdr(Node))) ++ " " ++ Pstr)
    end,
    Rest = case al_truthy(IsLam) of
        true -> al_cdr(al_cdr(Node));
        false -> al_cdr(al_cdr(al_cdr(Node)))
    end,
    HasRet = ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (al_car(Rest) =:= '->') andalso
        al_pairp(al_cdr(Rest)) andalso
        al_pairp(al_cdr(al_cdr(Rest)))),
    Hdr1 = case al_truthy(HasRet) of
        true -> (Hdr0 ++ " -> " ++ xar_fmt_compact_flat(al_car(al_cdr(Rest))));
        false -> Hdr0
    end,
    Rest1 = case al_truthy(HasRet) of
        true -> al_cdr(al_cdr(Rest));
        false -> Rest
    end,
    HasCap = case (is_list(Rest1) andalso Rest1 =/= []) of
        true ->
            case (al_truthy(xar_cap_spec_valid_ev_p(al_car(Rest1), Evset)) orelse
                al_truthy(xar_t18b_eff_arg_p(al_car(Rest1)))) of
                true ->
                    al_pairp(al_cdr(Rest1));
                false -> nil
            end;
        false -> nil
    end,
    Hdr = case al_truthy(HasCap) of
        true -> (Hdr1 ++ " " ++ xar_fmt_compact_flat(al_car(Rest1)));
        false -> Hdr1
    end,
    Body = case al_truthy(HasCap) of
        true -> al_cdr(Rest1);
        false -> Rest1
    end,
    Bcol = al_wrap((Col + 2)),
    Sep = ("\n" ++ xar_spaces_loop(Bcol, nil)),
    (Hdr ++ xar_fmt_compact_items(Body, Bcol, Sep, nil) ++ ")").

%% Pretty-print `let`/`par-let`/`let*` with column-aligned bindings and 2-space indented body forms.
xar_fmt_compact_let(Hn, Node, Col) ->
    Bnds = al_car(al_cdr(Node)),
    Body = al_cdr(al_cdr(Node)),
    Bcol = al_wrap((Col + case (Hn =:= "let") of
    true -> 6;
    false -> case (Hn =:= "let*") of
        true -> 7;
        false -> 10
    end
end)),
    BndsS = case (Bnds =:= nil orelse Bnds =:= []) of
        true -> "()";
        false -> ("(" ++ xar_fmt_compact_bindings(Bnds, Bcol, true, nil) ++ ")")
    end,
    BodyCol = al_wrap((Col + 2)),
    Sep = ("\n" ++ xar_spaces_loop(BodyCol, nil)),
    ("(" ++ Hn ++ " " ++ BndsS ++ xar_fmt_compact_items(Body, BodyCol, Sep, nil) ++ ")").

%% Pretty-print `bind`/`mv-let`, keeping short producer expressions on the header line and wrapping
%% long ones.
xar_fmt_compact_bind(Hn, Node, Col) ->
    VarsS = xar_fmt_compact_params(al_car(al_cdr(Node))),
    Prod = al_car(al_cdr(al_cdr(Node))),
    Body = al_cdr(al_cdr(al_cdr(Node))),
    Pflat = xar_fmt_compact_flat(Prod),
    Bcol = al_wrap((Col + 2)),
    Sep = ("\n" ++ xar_spaces_loop(Bcol, nil)),
    PfxLen = al_wrap((al_len(Hn) + al_wrap((al_len(VarsS) + 3)))),
    ProdS = case ((al_len(Pflat) =< 64) andalso (al_wrap((Col + al_wrap((PfxLen + al_len(Pflat))))) =< 96)) of
        true -> (" " ++ Pflat);
        false -> (Sep ++ xar_fmt_compact_node(Prod, Bcol))
    end,
    ("(" ++ Hn ++ " " ++ VarsS ++ ProdS ++ xar_fmt_compact_items(Body, Bcol, Sep, nil) ++ ")").

%% Pretty-print `(if test then else)` with the test on the header line and branches indented by 2
%% spaces.
xar_fmt_compact_if(Node, Col) ->
    Tst = al_car(al_cdr(Node)),
    Thn = al_car(al_cdr(al_cdr(Node))),
    ElsRest = al_cdr(al_cdr(al_cdr(Node))),
    Tflat = xar_fmt_compact_flat(Tst),
    TstS = case (al_wrap((Col + al_wrap((4 + al_len(Tflat))))) =< 88) of
        true -> Tflat;
        false -> xar_fmt_compact_node(Tst, al_wrap((Col + 4)))
    end,
    Bcol = al_wrap((Col + 2)),
    Sep = ("\n" ++ xar_spaces_loop(Bcol, nil)),
    ThnS = (Sep ++ xar_fmt_compact_node(Thn, Bcol)),
    ElsS = case (ElsRest =:= nil orelse ElsRest =:= []) of
        true -> "";
        false -> (Sep ++ xar_fmt_compact_node(al_car(ElsRest), Bcol))
    end,
    ("(if " ++ TstS ++ ThnS ++ ElsS ++ ")").

%% Break a `trait` or `impl` across lines while keeping its header flat on the first line: the trait
%% header with any `:super` operand, or the impl header with a parameterized impl's constraint list.
% -spec xar_fmt_compact_trait_impl(any(), any()) -> string().
xar_fmt_compact_trait_impl(Node, Col) ->
    IsTrait = (al_str(al_car(Node)) =:= "trait"),
    Nhead = case (al_truthy(IsTrait) andalso
        al_pairp(al_cdr(al_cdr(Node))) andalso
        is_atom(al_car(al_cdr(al_cdr(Node)))) andalso
        (string:lowercase(al_str(al_car(al_cdr(al_cdr(Node))))) =:= ":super") andalso
        al_pairp(al_cdr(al_cdr(al_cdr(Node))))) of
        true -> 4;
        false -> case ((not al_truthy(IsTrait)) andalso al_truthy(xar_impl_param_p(Node))) of
            true -> 3;
            false -> 2
        end
    end,
    Bcol = al_wrap((Col + 2)),
    Sep = ("\n" ++ xar_spaces_loop(Bcol, nil)),
    ("(" ++ string_join(xar_map_list(xar_take_n(Node, Nhead, nil), fun(X) -> xar_fmt_compact_flat(X) end), " ") ++ xar_fmt_compact_items(xar_drop_n(Node, Nhead), Bcol, Sep, nil) ++ ")").

%% List remaining after dropping the first `n` elements.
% local
% -spec xar_drop_n(any(), integer()) -> any().
xar_drop_n(Xs, N) ->
    case ((N =< 0) orelse (not (is_list(Xs) andalso Xs =/= []))) of
        true -> Xs;
        false -> xar_drop_n(al_cdr(Xs), al_wrap((N - 1)))
    end.

%% First `n` elements of a list, in order.
% local
% -spec xar_take_n(any(), integer(), any()) -> any().
xar_take_n(Xs, N, Acc) ->
    case ((N =< 0) orelse (not (is_list(Xs) andalso Xs =/= []))) of
        true -> lists:reverse(Acc);
        false -> xar_take_n(al_cdr(Xs), al_wrap((N - 1)), al_cons(al_car(Xs), Acc))
    end.

%% Pretty-print any compact S-expression node, keeping forms under 72 chars (and column 96) flat and
%% breaking special forms idiomatically.
xar_fmt_compact_node(Node, Col) ->
    case ((not (is_list(Node) andalso Node =/= [])) orelse (not al_truthy(xar_proper_list_p(Node)))) of
        true -> xar_fmt_compact_flat(Node);
        false ->
            Hd = al_car(Node),
            case (is_atom(Hd) andalso
                (((Hd =:= quote) andalso al_pairp(al_cdr(Node)) andalso al_null(al_cdr(al_cdr(Node)))) orelse
                    (Hd =:= '__xa_vec_lit'))) of
                true -> xar_fmt_compact_flat(Node);
                false ->
                    Flat = xar_fmt_compact_flat(Node),
                    Flen = al_len(Flat),
                    ShortOk = ((Flen =< 72) andalso
                        (al_wrap((Col + Flen)) =< 96) andalso
                        (not al_truthy(xar_fmt_compact_has_empty_bindlist_p(Node)))),
                    case al_truthy(ShortOk) of
                        true -> Flat;
                        false -> case is_atom(Hd) of
                            true -> Hn = al_str(Hd),
                            Len = xar_proper_list_len(Node),
                            case (((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) andalso
                                (Len >= 3)) of
                                true -> xar_fmt_compact_defun(Hn, Node, Col);
                                false -> case ((Hn =:= "lambda") andalso (Len >= 2)) of
                                    true -> xar_fmt_compact_defun(Hn, Node, Col);
                                    false -> case (((Hn =:= "struct") orelse (Hn =:= "defstruct") orelse (Hn =:= "data") orelse (Hn =:= "type")) andalso
                                        (Len >= 2)) of
                                        true -> Bcol = al_wrap((Col + 2)),
                                        Sep = ("\n" ++ xar_spaces_loop(Bcol, nil)),
                                        ("(" ++ Hn ++ " " ++ xar_fmt_compact_flat(al_car(al_cdr(Node))) ++ xar_fmt_compact_items(al_cdr(al_cdr(Node)), Bcol, Sep, nil) ++ ")");
                                        false -> case (((Hn =:= "trait") andalso al_truthy(xar_trait_form_p(Node))) orelse
                                            ((Hn =:= "impl") andalso al_truthy(xar_impl_form_p(Node)))) of
                                            true -> xar_fmt_compact_trait_impl(Node, Col);
                                            false -> case al_truthy(xar_t15_record_p(Node)) of
                                                true -> Bcol_1 = al_wrap((Col + 2)),
                                                Sep_1 = ("\n" ++ xar_spaces_loop(Bcol_1, nil)),
                                                ("(" ++ Hn ++ xar_t15_compact_record_items(al_cdr(Node), Bcol_1, Sep_1, nil) ++ ")");
                                                false -> case (al_truthy(xar_str_eq2(Hn, "fn", "function")) andalso
                                                    (((Len =:= 3) andalso al_null(al_car(al_cdr(Node)))) orelse
                                                        ((Len =:= 4) andalso
                                                            al_truthy(xar_eff_spec_valid_p(al_nth(3, Node))) andalso
                                                            (al_null(al_car(al_cdr(Node))) orelse al_null(al_nth(3, Node)))))) of
                                                    true -> Bcol_2 = al_wrap((Col + 2)),
                                                    Sep_2 = ("\n" ++ xar_spaces_loop(Bcol_2, nil)),
                                                    PS = case al_null(al_car(al_cdr(Node))) of
                                                        true -> " ()";
                                                        false -> (Sep_2 ++ xar_fmt_compact_node(al_car(al_cdr(Node)), Bcol_2))
                                                    end,
                                                    RS = xar_fmt_compact_node(al_nth(2, Node), Bcol_2),
                                                    ES = case (Len =:= 4) of
                                                        true ->
                                                            (Sep_2 ++ case al_null(al_nth(3, Node)) of
    true -> "()";
    false -> xar_fmt_compact_node(al_nth(3, Node), Bcol_2)
end);
                                                        false -> ""
                                                    end,
                                                    ("(" ++ Hn ++ PS ++ Sep_2 ++ RS ++ ES ++ ")");
                                                    false -> case (((Hn =:= "let") orelse (Hn =:= "par-let") orelse (Hn =:= "let*")) andalso
                                                        (Len >= 2) andalso
                                                        al_truthy(xar_proper_list_p(al_car(al_cdr(Node))))) of
                                                        true -> xar_fmt_compact_let(Hn, Node, Col);
                                                        false -> case (al_truthy(xar_str_eq2(Hn, "bind", "mv-let")) andalso (Len >= 3)) of
                                                            true -> xar_fmt_compact_bind(Hn, Node, Col);
                                                            false -> case ((Hn =:= "if") andalso ((Len =:= 3) orelse (Len =:= 4))) of
                                                                true -> xar_fmt_compact_if(Node, Col);
                                                                false -> case (Hn =:= "cond") of
                                                                    true -> Bcol_3 = al_wrap((Col + 2)),
                                                                    Sep_3 = ("\n" ++ xar_spaces_loop(Bcol_3, nil)),
                                                                    ("(cond" ++ xar_fmt_compact_clauses(al_cdr(Node), Bcol_3, Sep_3, nil) ++ ")");
                                                                    false -> case (al_truthy(xar_str_eq2(Hn, "case", "match")) andalso (Len >= 2)) of
                                                                        true -> Scrut = al_car(al_cdr(Node)),
                                                                        Sflat = xar_fmt_compact_flat(Scrut),
                                                                        Scol = al_wrap((Col + al_wrap((al_len(Hn) + 2)))),
                                                                        ScrutS = case (al_wrap((Scol + al_len(Sflat))) =< 88) of
                                                                            true -> Sflat;
                                                                            false -> xar_fmt_compact_node(Scrut, Scol)
                                                                        end,
                                                                        Bcol_4 = al_wrap((Col + 2)),
                                                                        Sep_4 = ("\n" ++ xar_spaces_loop(Bcol_4, nil)),
                                                                        ("(" ++ Hn ++ " " ++ ScrutS ++ xar_fmt_compact_clauses(al_cdr(al_cdr(Node)), Bcol_4, Sep_4, nil) ++ ")");
                                                                        false -> case (Hn =:= "progn") of
                                                                            true -> Bcol_5 = al_wrap((Col + 2)),
                                                                            Sep_5 = ("\n" ++ xar_spaces_loop(Bcol_5, nil)),
                                                                            ("(progn" ++ xar_fmt_compact_items(al_cdr(Node), Bcol_5, Sep_5, nil) ++ ")");
                                                                            false -> case (Hn =:= "with-arena") of
                                                                                true -> Bcol_6 = al_wrap((Col + 2)),
                                                                                Sep_6 = ("\n" ++ xar_spaces_loop(Bcol_6, nil)),
                                                                                ("(with-arena" ++ xar_fmt_compact_items(al_cdr(Node), Bcol_6, Sep_6, nil) ++ ")");
                                                                                false -> case ((Hn =:= "recv-match") andalso (Len >= 1)) of
                                                                                    true -> Bcol_7 = al_wrap((Col + 2)),
                                                                                    Sep_7 = ("\n" ++ xar_spaces_loop(Bcol_7, nil)),
                                                                                    ("(recv-match" ++ xar_fmt_compact_clauses(al_cdr(Node), Bcol_7, Sep_7, nil) ++ ")");
                                                                                    false -> case ((Hn =:= "module") andalso (Len >= 2)) of
                                                                                        true -> Bcol_8 = al_wrap((Col + 2)),
                                                                                        Sep_8 = ("\n" ++ xar_spaces_loop(Bcol_8, nil)),
                                                                                        ("(module " ++ xar_fmt_compact_flat(al_car(al_cdr(Node))) ++ xar_fmt_compact_items(al_cdr(al_cdr(Node)), Bcol_8, Sep_8, nil) ++ ")");
                                                                                        false -> Args = al_cdr(Node),
                                                                                        Bcol_9 = al_wrap((Col + 2)),
                                                                                        Sep_9 = ("\n" ++ xar_spaces_loop(Bcol_9, nil)),
                                                                                        case (Args =:= nil orelse Args =:= []) of
                                                                                            true -> ("(" ++ Hn ++ ")");
                                                                                            false ->
                                                                                                A0flat = xar_fmt_compact_flat(al_car(Args)),
                                                                                                case (al_pairp(al_cdr(Args)) andalso
                                                                                                    (al_len(A0flat) =< 44) andalso
                                                                                                    (al_wrap((Col + al_wrap((al_len(Hn) + al_wrap((2 + al_len(A0flat))))))) =< 76)) of
                                                                                                    true -> ("(" ++ Hn ++ " " ++ A0flat ++ xar_fmt_compact_items(al_cdr(Args), Bcol_9, Sep_9, nil) ++ ")");
                                                                                                    false -> ("(" ++ Hn ++ xar_fmt_compact_items(Args, Bcol_9, Sep_9, nil) ++ ")")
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
                            false -> HdS = xar_fmt_compact_node(Hd, al_wrap((Col + 1))),
                            Bcol_10 = al_wrap((Col + 2)),
                            Sep_10 = ("\n" ++ xar_spaces_loop(Bcol_10, nil)),
                            ("(" ++ HdS ++ xar_fmt_compact_items(al_cdr(Node), Bcol_10, Sep_10, nil) ++ ")")
                        end
                    end
            end
    end.

%% Pretty-print all compacted top-level forms separated by blank lines with optional `; Alien:` source
%% annotations.
xar_fmt_compact_top_loop(RawForms, CmpForms, Annotate, Acc) ->
    case (CmpForms =:= nil orelse CmpForms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Rf = al_car(RawForms),
            Cf = al_car(CmpForms),
            Ann = case al_truthy(Annotate) of
                true -> xar_annotate_line(Rf, "compact");
                false -> ""
            end,
            Code = xar_fmt_compact_node(Cf, 0),
            Tail = case al_null(al_cdr(CmpForms)) of
                true -> "\n";
                false -> "\n\n"
            end,
            xar_fmt_compact_top_loop(
                al_cdr(RawForms),
                al_cdr(CmpForms),
                Annotate,
                [Tail | [Code | al_cons(Ann, Acc)]]
            )
    end.

%% Run AST-based compact canonicalization and pretty-printing (used when comments/layout do not need
%% to be preserved).
xar_render_compact(Forms, _Path, Opts) ->
    Stats = xar_prescan(Forms),
    Df = al_at(Stats, 0),
    St = al_at(Stats, 1),
    Ef = al_at(Stats, 2),
    Annotate = case (Opts =:= nil orelse Opts =:= []) of
        true -> nil;
        false -> maps:get("annotate", Opts, nil)
    end,
    Cforms = xar_compact_forms_ctx(Forms, al_at(Stats, 7), #{}, nil),
    Out = xar_fmt_compact_top_loop(Forms, Cforms, Annotate, nil),
    Lines = xar_count_lines(Out),
    {values, Out, Df, St, Ef, Lines}.

%% Source-preserving, comment-preserving, indentation-preserving lexical-scope-aware rewriter
%% Map exact 1:1 long builtin names to their short Alien aliases as strings for in-place source
%% rewriting.
xar_cs_rename_builtin(Hn) ->
    case (Hn =:= "string-append") of
        true -> "cat";
        false -> case (Hn =:= "substring") of
            true -> "sub";
            false -> case (Hn =:= "map-get") of
                true -> "get";
                false -> case (Hn =:= "map-get-or") of
                    true -> "get-or";
                    false -> case (Hn =:= "map-has") of
                        true -> "has";
                        false -> case (Hn =:= "map-del") of
                            true -> "del";
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Collect top-level and inline-module user function names so the source rewriter never renames
%% shadowed builtins.
%% Record generated struct accessor (`S-field`) and updater (`S-with-field`) names in the top-level shadow map.
xar_cs_add_struct_fields(Sn, Fnames, Acc) ->
    case (Fnames =:= nil orelse Fnames =:= []) of
        true -> Acc;
        false ->
            Fn = string:lowercase(al_str(al_car(Fnames))),
            xar_cs_add_struct_fields(
                Sn,
                al_cdr(Fnames),
                al_put(al_put(Acc, (Sn ++ "-" ++ Fn), true), (Sn ++ "-with-" ++ Fn), true)
            )
    end.

%% Record generated data variant field accessor (`V-field`) names in the top-level shadow map.
xar_cs_add_data_fields(Vn, Fnames, Acc) ->
    case (Fnames =:= nil orelse Fnames =:= []) of
        true -> Acc;
        false ->
            Fn = string:lowercase(al_str(al_car(Fnames))),
            xar_cs_add_data_fields(Vn, al_cdr(Fnames), al_put(Acc, (Vn ++ "-" ++ Fn), true))
    end.

%% Record generated data constructor, predicate (`V-p`), and field accessor names in the top-level shadow map.
xar_cs_add_data_variants(Vs, Acc) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Acc;
        false ->
            V = al_car(Vs),
            case is_atom(V) of
                true -> Vn = string:lowercase(al_str(V)),
                xar_cs_add_data_variants(al_cdr(Vs), al_put(al_put(Acc, Vn, true), (Vn ++ "-p"), true));
                false -> case ((is_list(V) andalso V =/= []) andalso is_atom(al_car(V))) of
                    true -> Vn_1 = string:lowercase(al_str(al_car(V))),
                    _Th1 = true,
                    _Th2 = al_put(al_put(Acc, Vn_1, true), (Vn_1 ++ "-p"), _Th1),
                    _Th3 = xar_cs_add_data_fields(Vn_1, xar_field_names_loop(al_cdr(V), nil), _Th2),
                    xar_cs_add_data_variants(al_cdr(Vs), _Th3);
                    false -> xar_cs_add_data_variants(al_cdr(Vs), Acc)
                end
            end
    end.

%% Record a list of imported symbol names in the top-level shadow map.
xar_cs_add_sym_list(Syms, Acc) ->
    case (not (is_list(Syms) andalso Syms =/= [])) of
        true -> Acc;
        false ->
            S = al_car(Syms),
            xar_cs_add_sym_list(
                al_cdr(Syms),
                case is_atom(S) of
                    true -> al_put(Acc, string:lowercase(al_str(S)), true);
                    false -> Acc
                end
            )
    end.

%% Record a trait's method names as user definitions, so the compact rewriter never canonicalizes a
%% trait method that happens to share a name with a builtin alias.
xar_cs_add_trait_methods(Ms, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Acc;
        false ->
            xar_cs_add_trait_methods(
                al_cdr(Ms),
                al_put(Acc, string:lowercase(al_str(al_car(al_car(Ms)))), true)
            )
    end.

%% Record an impl's member names as user definitions for the same reason.
xar_cs_add_impl_members(Ds, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Acc;
        false ->
            xar_cs_add_impl_members(
                al_cdr(Ds),
                al_put(Acc, string:lowercase(xar_impl_member_name(al_car(Ds))), true)
            )
    end.

%% Collect all top-level and module-nested definition, macro, struct, data, and `:only`-imported names that shadow builtin aliases.
xar_cs_collect_topfns_loop(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    case (((al_car(F) =:= defun) orelse
                            (al_car(F) =:= def) orelse
                            (al_car(F) =:= 'defun-local') orelse
                            (al_car(F) =:= 'def-')) andalso
                        al_pairp(al_cdr(F)) andalso
                        al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) of
                        true -> {values, _Fsym, Fraw, _Tps} = xar_split_fn_hdr(al_car(al_cdr(F))),
                        xar_cs_collect_topfns_loop(Rem, al_put(Acc, string:lowercase(Fraw), true));
                        false -> case ((al_car(F) =:= defmacro) andalso al_pairp(al_cdr(F)) andalso is_atom(al_car(al_cdr(F)))) of
                            true -> xar_cs_collect_topfns_loop(Rem, al_put(Acc, string:lowercase(al_str(al_car(al_cdr(F)))), true));
                            false -> case (((al_car(F) =:= struct) orelse (al_car(F) =:= defstruct)) andalso al_pairp(al_cdr(F))) of
                                true -> {values, _Ssym, Sraw, _Tps_1} = xar_split_type_hdr(al_car(al_cdr(F))),
                                case (al_len(Sraw) =:= 0) of
                                    true -> xar_cs_collect_topfns_loop(Rem, Acc);
                                    false ->
                                        Sn = string:lowercase(Sraw),
                                        A1 = al_put(al_put(al_put(Acc, ("make-" ++ Sn), true), (Sn ++ "-p"), true), (Sn ++ "?"), true),
                                        Fnames = xar_field_names_loop(xar_struct_fields(F, nil), nil),
                                        A2 = xar_cs_add_struct_fields(Sn, Fnames, A1),
                                        xar_cs_collect_topfns_loop(Rem, A2)
                                end;
                                false -> case al_truthy(xar_t21a_newtype_form_p(F)) of
                                    true -> xar_cs_collect_topfns_loop(Rem, xar_t21a_compact_add_topfns(F, Acc));
                                    false -> case ((al_car(F) =:= data) andalso al_pairp(al_cdr(F))) of
                                        true -> {values, _Dsym, Draw, _Tps_2} = xar_split_type_hdr(al_car(al_cdr(F))),
                                        case (al_len(Draw) =:= 0) of
                                            true -> xar_cs_collect_topfns_loop(Rem, Acc);
                                            false ->
                                                Dn = string:lowercase(Draw),
                                                _Th1 = true,
                                                _Th2 = al_put(Acc, (Dn ++ "-p"), _Th1),
                                                _Th3 = xar_cs_add_data_variants(al_cdr(al_cdr(F)), _Th2),
                                                xar_cs_collect_topfns_loop(Rem, _Th3)
                                        end;
                                        false -> case ((al_car(F) =:= import) andalso al_pairp(al_cdr(F))) of
                                            true -> {values, HasAl, _Alias, HasOn, Onlys} = xar_parse_import_opts(al_cdr(al_cdr(F)), nil, nil, nil, nil),
                                            A1_1 = case ((not al_truthy(HasAl)) andalso al_truthy(HasOn) andalso (is_list(Onlys) andalso Onlys =/= [])) of
                                                true -> xar_cs_add_sym_list(Onlys, Acc);
                                                false -> Acc
                                            end,
                                            xar_cs_collect_topfns_loop(Rem, A1_1);
                                            false -> case ((al_car(F) =:= module) andalso al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F)))) of
                                                true -> xar_cs_collect_topfns_loop(Rem, xar_cs_collect_topfns_loop(al_cdr(al_cdr(F)), Acc));
                                                false -> case al_truthy(xar_trait_form_p(F)) of
                                                    true -> xar_cs_collect_topfns_loop(Rem, xar_cs_add_trait_methods(xar_trait_methods(F), Acc));
                                                    false -> case al_truthy(xar_impl_form_p(F)) of
                                                        true -> xar_cs_collect_topfns_loop(
                                                            Rem,
                                                            xar_cs_collect_topfns_loop(xar_impl_members(F), xar_cs_add_impl_members(xar_impl_members(F), Acc))
                                                        );
                                                        false -> xar_cs_collect_topfns_loop(Rem, Acc)
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end;
                false -> xar_cs_collect_topfns_loop(Rem, Acc)
            end
    end.

%% Build the set of user-defined top-level function names for shadowing checks in the
%% source-preserving compact rewriter.
xar_cs_collect_topfns(Forms) ->
    xar_cs_collect_topfns_loop(Forms, #{}).

%% Advance past a backslash-escaped string literal during raw-source compact rewriting.
xar_cs_skip_str_esc(S, Idx, N) ->
    case (Idx >= N) of
        true -> N;
        false ->
            Cc = al_at(S, Idx),
            case (Cc =:= 34) of
                true -> al_wrap((Idx + 1));
                false -> case ((Cc =:= 92) andalso (al_wrap((Idx + 1)) < N)) of
                    true -> xar_cs_skip_str_esc(S, al_wrap((Idx + 2)), N);
                    false -> xar_cs_skip_str_esc(S, al_wrap((Idx + 1)), N)
                end
            end
    end.

%% Skip over a string literal verbatim so comments and text inside strings are never rewritten.
xar_cs_skip_str(S, Start, N) ->
    Q = bytes_find_byte(S, Start, 34),
    case (Q < 0) of
        true -> N;
        false ->
            Bs = xar_find_bs_before(S, Start, Q),
            case (Bs < 0) of
                true -> al_wrap((Q + 1));
                false -> xar_cs_skip_str_esc(S, Bs, N)
            end
    end.

%% Decode a |...| pipe-escaped symbol token using Alien's One Reader rules (\n, \t, \r, \x -> x)
xar_cs_bar_name_loop(S, I, End, Acc) ->
    case (I >= End) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> case ((al_at(S, I) =:= 92) andalso (al_wrap((I + 1)) < End)) of
            true -> E = al_at(S, al_wrap((I + 1))),
            xar_cs_bar_name_loop(
                S,
                al_wrap((I + 2)),
                End,
                al_cons(case (E =:= 110) of
                    true -> "\n";
                    false -> case (E =:= 116) of
                        true -> "\t";
                        false -> case (E =:= 114) of
                            true -> "\r";
                            false -> al_sub(S, al_wrap((I + 1)), al_wrap((I + 2)))
                        end
                    end
                end, Acc)
            );
            false -> xar_cs_bar_name_loop(S, al_wrap((I + 1)), End, al_cons(al_sub(S, I, al_wrap((I + 1))), Acc))
        end
    end.

xar_cs_bar_tok_p(S, I, End) ->
    ((al_wrap((End - I)) >= 2) andalso
        (al_at(S, I) =:= 124) andalso
        (al_at(S, al_wrap((End - 1))) =:= 124)).

xar_cs_decode_sym(S, I, End) ->
    case al_truthy(xar_cs_bar_tok_p(S, I, End)) of
        true -> string:lowercase(xar_cs_bar_name_loop(S, al_wrap((I + 1)), al_wrap((End - 1)), nil));
        false -> string:lowercase(al_sub(S, I, End))
    end.

%% Return the lowercased identifier name if a raw token can introduce a lexical binding (rejecting
%% numbers, `#`, `.`, `_`, `nil`, `t`).
xar_cs_bindable_sym(S, I, End) ->
    Len = al_wrap((End - I)),
    case (Len =< 0) of
        true -> nil;
        false -> case al_truthy(xar_cs_bar_tok_p(S, I, End)) of
            true -> Low = string:lowercase(xar_cs_bar_name_loop(S, al_wrap((I + 1)), al_wrap((End - 1)), nil)),
            case (Low =:= "_") of
                true -> nil;
                false -> case (Low =:= "nil") of
                    true -> "|nil";
                    false -> Low
                end
            end;
            false -> C0 = al_at(S, I),
            case ((C0 >= 48) andalso (C0 =< 57)) of
                true -> nil;
                false -> case (C0 =:= 35) of
                    true -> nil;
                    false -> case ((C0 =:= 45) andalso
                        (Len > 1) andalso
                        al_truthy(begin
                            C1 = al_at(S, al_wrap((I + 1))),
                            ((C1 >= 48) andalso (C1 =< 57))
                        end)) of
                        true -> nil;
                        false -> case ((Len =:= 1) andalso ((C0 =:= 46) orelse (C0 =:= 95))) of
                            true -> nil;
                            false -> Low_1 = string:lowercase(al_sub(S, I, End)),
                            case al_truthy(xar_str_eq2(Low_1, "nil", "t")) of
                                true -> nil;
                                false -> Low_1
                            end
                        end
                    end
                end
            end
        end
    end.

%% Apply pending reader prefixes ('q, 'qq, 'uq) in source order to parent (fq, qq) -> (values nfq nqq)
xar_cs_apply_pending_loop(Ops, Fq, Qq) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> {values, Fq, Qq};
        false ->
            Op = al_car(Ops),
            case (Fq > 0) of
                true -> {values, 1, Qq};
                false -> case (Op =:= q) of
                    true -> {values, 1, Qq};
                    false -> case (Op =:= qq) of
                        true -> xar_cs_apply_pending_loop(al_cdr(Ops), 0, al_wrap((Qq + 1)));
                        false -> case (Op =:= uq) of
                            true -> xar_cs_apply_pending_loop(
                                al_cdr(Ops),
                                0,
                                case (Qq > 0) of
                                    true -> al_wrap((Qq - 1));
                                    false -> 0
                                end
                            );
                            false -> xar_cs_apply_pending_loop(al_cdr(Ops), Fq, Qq)
                        end
                    end
                end
            end
    end.

xar_cs_apply_pending(Pending, Fq, Qq) ->
    case (Pending =:= nil orelse Pending =:= []) of
        true -> {values, Fq, Qq};
        false -> xar_cs_apply_pending_loop(lists:reverse(Pending), Fq, Qq)
    end.

%% Increment a parser-stack frame's element index and clear transient `ret-ty` state after consuming
%% one form, reusing the frame untouched once `expr` argument index >= 1 or in `raw` mode.
xar_cs_bump(Fr) ->
    Fk = al_at(Fr, 0),
    Fidx = al_at(Fr, 1),
    Ctx = al_at(Fr, 5),
    case ((Ctx =:= nil orelse Ctx =:= []) andalso
        ((Fk =:= raw) orelse ((Fk =:= expr) andalso (Fidx >= 1)))) of
        true -> Fr;
        false ->
            al_vec([
                Fk,
                al_wrap((Fidx + 1)),
                al_at(Fr, 2),
                al_at(Fr, 3),
                al_at(Fr, 4),
                case (Ctx =:= 'ret-ty') of
                    true -> nil;
                    false -> Ctx
                end,
                al_at(Fr, 6)
            ])
    end.

%% Pop a completed S-expression frame in the source rewriter and propagate bound variables (`params`,
%% `bnds`, `pat`) into its parent.
xar_cs_close_frame(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Fr = al_car(Stk),
            Rem = al_cdr(Stk),
            case (Rem =:= nil orelse Rem =:= []) of
                true -> nil;
                false ->
                    Fk = al_at(Fr, 0),
                    Par = al_car(Rem),
                    Pk = al_at(Par, 0),
                    case ((Pk =:= expr) andalso
                        (al_at(Par, 1) >= 1) andalso
                        al_null(al_at(Par, 5)) andalso
                        (not al_truthy(xar_cs_m_sym_in(
                            Fk,
                            [params, 'param-pair', bnd, bnds, 'bnds-star', 'some-bnds', pat, 'rec-field', 'rec-def']
                        )))) of
                        true -> Rem;
                        false ->
                            Fextra0 = al_at(Fr, 4),
                            Fextra = case ((Fk =:= 'rec-field') andalso is_list(al_at(Fr, 5))) of
                                true -> al_put(Fextra0, al_at(Fr, 5), true);
                                false -> Fextra0
                            end,
                            Pidx = al_wrap((al_at(Par, 1) + 1)),
                            Pq = al_at(Par, 2),
                            Pbound = al_at(Par, 3),
                            Pextra = al_at(Par, 4),
                            Pctx = case (al_at(Par, 5) =:= 'ret-ty') of
                                true -> nil;
                                false -> case ((Pk =:= 'rec-field') andalso (Fk =:= pat)) of
                                    true -> nil;
                                    false -> case ((Pk =:= 'let-adt') andalso (Fk =:= 'bnds-star') andalso (al_at(Fr, 5) =:= 'atom-pair')) of
                                        true -> 'need-bnds';
                                        false -> case ((Pk =:= 'let-adt') andalso (Fk =:= 'bnds-star')) of
                                            true -> nil;
                                            false -> al_at(Par, 5)
                                        end
                                    end
                                end
                            end,
                            Pqq = al_at(Par, 6),
                            Nb = case ((Fk =:= params) andalso (not (Pk =:= bind))) of
                                true -> Fextra;
                                false -> case ((Fk =:= bnd) andalso al_truthy(xar_cs_m_sym_in(Pk, ['bnds-star', 'some-bnds']))) of
                                    true -> Fextra;
                                    false -> case ((Fk =:= 'bnds-star') andalso (Pk =:= 'let-adt') andalso (al_at(Fr, 5) =:= 'atom-pair')) of
                                        true -> Pbound;
                                        false -> case (al_truthy(xar_cs_m_sym_in(Fk, [bnds, 'bnds-star'])) andalso
                                            al_truthy(xar_cs_m_sym_in(Pk, ['let', 'par-let', 'let*', 'let-adt', 'do-with']))) of
                                            true -> Fextra;
                                            false -> case ((Fk =:= pat) andalso (Pk =:= 'match-cl')) of
                                                true -> Fextra;
                                                false -> Pbound
                                            end
                                        end
                                    end
                                end
                            end,
                            Ne = case ((Fk =:= params) andalso (Pk =:= bind)) of
                                true -> Fextra;
                                false -> case ((Fk =:= 'param-pair') andalso al_truthy(xar_cs_m_sym_in(Pk, [params, bnd]))) of
                                    true -> Fextra;
                                    false -> case ((Fk =:= bnd) andalso al_truthy(xar_cs_m_sym_in(Pk, [bnds, 'bnds-star', 'some-bnds']))) of
                                        true -> Fextra;
                                        false -> case ((Fk =:= 'some-bnds') andalso al_truthy(xar_cs_m_sym_in(Pk, ['if-some', 'when-some']))) of
                                            true -> Fextra;
                                            false -> case ((Fk =:= pat) andalso
                                                al_truthy(xar_cs_m_sym_in(Pk, [pat, 'rec-field', 'if-match', 'when-match']))) of
                                                true -> Fextra;
                                                false -> case (((Fk =:= 'rec-field') orelse (Fk =:= 'rec-def')) andalso (Pk =:= pat)) of
                                                    true -> Fextra;
                                                    false -> Pextra
                                                end
                                            end
                                        end
                                    end
                                end
                            end,
                            al_cons(al_vec([Pk, Pidx, Pq, Nb, Ne, Pctx, Pqq]), al_cdr(Rem))
                    end
            end
    end.

%% Push a context-typed frame (`expr`, `params`, `bnds`, `pat`, `raw`, etc.) on `(` to track lexical
%% scope and quote nesting.
xar_cs_push_open(Stk, Pending) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true ->
            {values, Nfq, Nqq} = xar_cs_apply_pending(Pending, 0, 0),
            [al_vec([
    case (Nfq > 0) of
        true -> raw;
        false -> expr
    end,
    0,
    Nfq,
    #{},
    nil,
    nil,
    Nqq
])];
        false ->
            Fr = al_car(Stk),
            Fk = al_at(Fr, 0),
            Fidx = al_at(Fr, 1),
            Fq = al_at(Fr, 2),
            Fbound = al_at(Fr, 3),
            Fextra = al_at(Fr, 4),
            Fctx = al_at(Fr, 5),
            Fqq = al_at(Fr, 6),
            {values, Nfq_1, Nqq_1} = xar_cs_apply_pending(Pending, Fq, Fqq),
            Child = case ((not (Pending =:= nil orelse Pending =:= [])) andalso (Nfq_1 > 0)) of
                true -> al_vec([raw, 0, 1, Fbound, nil, nil, 0]);
                false -> case ((Pending =:= nil orelse Pending =:= []) andalso (Fk =:= params)) of
                    true -> al_vec(['param-pair', 0, 1, Fbound, Fextra, nil, 0]);
                    false -> case ((Pending =:= nil orelse Pending =:= []) andalso ((Fk =:= bnds) orelse (Fk =:= 'bnds-star'))) of
                        true -> al_vec([bnd, 0, 0, Fbound, Fextra, nil, 0]);
                        false -> case ((Pending =:= nil orelse Pending =:= []) andalso
                            (Fk =:= 'some-bnds') andalso
                            (not (Fctx =:= single))) of
                            true -> al_vec([bnd, 0, 0, Fbound, Fextra, nil, 0]);
                            false -> case ((Pending =:= nil orelse Pending =:= []) andalso (Fk =:= bnd) andalso (Fidx =:= 0)) of
                                true -> al_vec(['param-pair', 0, 1, Fbound, Fextra, nil, 0]);
                                false -> case ((Pending =:= nil orelse Pending =:= []) andalso
                                    (Fk =:= pat) andalso
                                    (Fctx =:= 'rec-pat') andalso
                                    (Fidx >= 1)) of
                                    true -> al_vec(['rec-field', 0, 1, Fbound, Fextra, nil, 0]);
                                    false -> case ((Pending =:= nil orelse Pending =:= []) andalso
                                        (Fk =:= 'rec-field') andalso
                                        ((Fidx =:= 1) orelse ((Fidx =:= 2) andalso (Fctx =:= opt)))) of
                                        true -> al_vec([pat, 0, 1, Fbound, Fextra, nil, 0]);
                                        false -> case ((Pending =:= nil orelse Pending =:= []) andalso
                                            (Fk =:= pat) andalso
                                            (not (Fctx =:= 'no-bind')) andalso
                                            (Fidx >= 1)) of
                                            true -> al_vec([pat, 0, 1, Fbound, Fextra, nil, 0]);
                                            false -> case (Nfq_1 > 0) of
                                                true -> al_vec([raw, 0, 1, Fbound, nil, nil, 0]);
                                                false -> case (Nqq_1 > 0) of
                                                    true -> al_vec([expr, 0, 0, Fbound, nil, nil, Nqq_1]);
                                                    false -> case ((Fk =:= defun) andalso (Fidx =:= 1)) of
                                                        true -> al_vec([raw, 0, 1, Fbound, nil, nil, 0]);
                                                        false -> case ((Fk =:= 'pack-dyn') andalso (Fidx =:= 1)) of
                                                            true -> al_vec([raw, 0, 1, Fbound, nil, nil, 0]);
                                                            false -> case (((Fk =:= defun) andalso (Fidx =:= 2)) orelse
                                                                ((Fk =:= lambda) andalso (Fidx =:= 1)) orelse
                                                                ((Fk =:= bind) andalso (Fidx =:= 1))) of
                                                                true -> al_vec([params, 0, 1, Fbound, Fbound, nil, 0]);
                                                                false -> case (((Fk =:= defun) orelse (Fk =:= lambda)) andalso (Fctx =:= 'ret-ty')) of
                                                                    true -> al_vec([raw, 0, 1, Fbound, nil, nil, 0]);
                                                                    false -> case (((Fk =:= 'let') orelse (Fk =:= 'par-let')) andalso (Fidx =:= 1)) of
                                                                        true -> al_vec([bnds, 0, 1, Fbound, Fbound, nil, 0]);
                                                                        false -> case ((Fk =:= 'let*') andalso (Fidx =:= 1)) of
                                                                            true -> al_vec(['bnds-star', 0, 1, Fbound, Fbound, nil, 0]);
                                                                            false -> case ((Fk =:= 'let-adt') andalso ((Fidx =:= 1) orelse (Fctx =:= 'need-bnds'))) of
                                                                                true -> al_vec(['bnds-star', 0, 1, Fbound, Fbound, nil, 0]);
                                                                                false -> case ((Fk =:= 'do-with') andalso (Fidx =:= 2)) of
                                                                                    true -> al_vec(['bnds-star', 0, 1, Fbound, Fbound, nil, 0]);
                                                                                    false -> case (((Fk =:= 'if-some') orelse (Fk =:= 'when-some')) andalso (Fidx =:= 1)) of
                                                                                        true -> al_vec(['some-bnds', 0, 0, Fbound, Fbound, nil, 0]);
                                                                                        false -> case (((Fk =:= 'if-match') orelse (Fk =:= 'when-match')) andalso (Fidx =:= 1)) of
                                                                                            true -> al_vec([pat, 0, 1, Fbound, Fbound, nil, 0]);
                                                                                            false -> case ((Fk =:= 'case') andalso (Fidx >= 2)) of
                                                                                                true -> al_vec(['case-cl', 0, 0, Fbound, nil, nil, 0]);
                                                                                                false -> case ((Fk =:= 'case-cl') andalso (Fidx =:= 0)) of
                                                                                                    true -> al_vec([raw, 0, 1, Fbound, nil, nil, 0]);
                                                                                                    false -> case ((Fk =:= match) andalso (Fidx >= 2)) of
                                                                                                        true -> al_vec(['match-cl', 0, 0, Fbound, nil, nil, 0]);
                                                                                                        false -> case ((Fk =:= 'recv-match') andalso (Fidx >= 1)) of
                                                                                                            true -> al_vec(['match-cl', 0, 0, Fbound, nil, nil, 0]);
                                                                                                            false -> case ((Fk =:= 'match-cl') andalso (Fidx =:= 0)) of
                                                                                                                true -> al_vec([pat, 0, 1, Fbound, Fbound, nil, 0]);
                                                                                                                false -> Ebound = case (((Fk =:= bind) andalso (Fidx >= 3)) orelse
                                                                                                                    ((Fk =:= 'if-some') andalso (Fidx =:= 2)) orelse
                                                                                                                    ((Fk =:= 'when-some') andalso (Fidx >= 2)) orelse
                                                                                                                    ((Fk =:= 'if-match') andalso (Fidx =:= 3)) orelse
                                                                                                                    ((Fk =:= 'when-match') andalso (Fidx >= 3))) of
                                                                                                                    true -> Fextra;
                                                                                                                    false -> Fbound
                                                                                                                end,
                                                                                                                al_vec([expr, 0, 0, Ebound, nil, nil, 0])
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
            end,
            al_cons(Child, Stk)
    end.

%% Update a `pat` or `rec-field` frame on one raw atom token (handling `:opt`, `:default`, and record field puns).
% local
xar_cs_step_pat_frame(Src, I, End, Fr) ->
    Fk = al_at(Fr, 0),
    Fidx = al_at(Fr, 1),
    Fq = al_at(Fr, 2),
    Fbound = al_at(Fr, 3),
    Fextra = al_at(Fr, 4),
    Fctx = al_at(Fr, 5),
    Fqq = al_at(Fr, 6),
    case (Fk =:= 'rec-field') of
        true -> case (Fidx =:= 0) of
            true -> Hn = xar_cs_decode_sym(Src, I, End),
            Pun0 = case ((al_len(Hn) > 1) andalso
                (al_at(Hn, 0) =:= 58) andalso
                (not (Hn =:= ":default")) andalso
                (not (Hn =:= ":opt"))) of
                true -> al_sub(Hn, 1, al_len(Hn));
                false -> nil
            end,
            Pun = case ((Pun0 =:= nil orelse Pun0 =:= []) orelse
                (Pun0 =:= "_") orelse
                (Pun0 =:= "t") orelse
                (Pun0 =:= "nil")) of
                true -> nil;
                false -> Pun0
            end,
            al_vec([Fk, 1, Fq, Fbound, Fextra, Pun, Fqq]);
            false -> case ((Fidx =:= 1) andalso (xar_cs_decode_sym(Src, I, End) =:= ":default")) of
                true -> al_vec([
                    'rec-def',
                    2,
                    0,
                    Fbound,
                    case is_list(Fctx) of
                        true -> al_put(Fextra, Fctx, true);
                        false -> Fextra
                    end,
                    nil,
                    0
                ]);
                false -> case ((Fidx =:= 1) andalso (xar_cs_decode_sym(Src, I, End) =:= ":opt")) of
                    true -> al_vec([Fk, 2, Fq, Fbound, Fextra, opt, Fqq]);
                    false -> case (Fidx =:= 1) of
                        true -> Nm = xar_cs_bindable_sym(Src, I, End),
                        al_vec([
                            Fk,
                            2,
                            Fq,
                            Fbound,
                            case (Nm =:= nil orelse Nm =:= []) of
                                true -> Fextra;
                                false -> al_put(Fextra, Nm, true)
                            end,
                            nil,
                            Fqq
                        ]);
                        false -> case ((Fidx =:= 2) andalso (Fctx =:= opt)) of
                            true -> Nm_1 = xar_cs_bindable_sym(Src, I, End),
                            al_vec([
                                'rec-def',
                                3,
                                0,
                                Fbound,
                                case (Nm_1 =:= nil orelse Nm_1 =:= []) of
                                    true -> Fextra;
                                    false -> al_put(Fextra, Nm_1, true)
                                end,
                                nil,
                                0
                            ]);
                            false -> case ((Fidx =:= 2) andalso (xar_cs_decode_sym(Src, I, End) =:= ":default")) of
                                true -> al_vec(['rec-def', 3, 0, Fbound, Fextra, nil, 0]);
                                false -> xar_cs_bump(Fr)
                            end
                        end
                    end
                end
            end
        end;
        false -> case (Fidx =:= 0) of
            true -> Hn_1 = xar_cs_decode_sym(Src, I, End),
            Nctx = case ((Hn_1 =:= "quote") orelse (Hn_1 =:= "__xa_vec_lit") orelse (Hn_1 =:= ":after")) of
                true -> 'no-bind';
                false -> case (Hn_1 =:= "record") of
                    true -> 'rec-pat';
                    false -> Fctx
                end
            end,
            al_vec([Fk, 1, Fq, Fbound, Fextra, Nctx, Fqq]);
            false -> case (not (Fctx =:= 'no-bind')) of
                true -> Nm_2 = xar_cs_bindable_sym(Src, I, End),
                case ((Nm_2 =:= nil orelse Nm_2 =:= []) orelse ((Fctx =:= 'rec-pat') andalso (Nm_2 =:= "&open"))) of
                    true -> xar_cs_bump(Fr);
                    false -> al_vec([Fk, al_wrap((Fidx + 1)), Fq, Fbound, al_put(Fextra, Nm_2, true), Fctx, Fqq])
                end;
                false -> xar_cs_bump(Fr)
            end
        end
    end.

%% Flush the unmodified raw-source slice up to the current token and append its canonical replacement.
xar_cs_emit(Src, SpanStart, I, Rep, Out) ->
    Out1 = case (SpanStart < I) of
        true -> al_cons(al_sub(Src, SpanStart, I), Out);
        false -> Out
    end,
    al_cons(Rep, Out1).

%% Process one raw atom token: update binding frames, track `->` return types, and rewrite unshadowed
%% aliases (`defun`, `mv-let`, `string-append`, etc.).
xar_cs_handle_atom(Src, I, End, N, Topfns, Stk, Pending, SpanStart, Out) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> {values, nil, SpanStart, Out};
        false ->
            Fr = al_car(Stk),
            Fk = al_at(Fr, 0),
            Fidx = al_at(Fr, 1),
            Fq = al_at(Fr, 2),
            Fqq = al_at(Fr, 6),
            case ((Pending =:= nil orelse Pending =:= []) andalso
                (Fk =:= expr) andalso
                (Fidx >= 1) andalso
                (Fq =:= 0) andalso
                (Fqq =:= 0)) of
                true -> {values, Stk, SpanStart, Out};
                false ->
                    Rem = al_cdr(Stk),
                    Fbound = al_at(Fr, 3),
                    Fextra = al_at(Fr, 4),
                    Fctx = al_at(Fr, 5),
                    {values, Afq, Aqq} = xar_cs_apply_pending(Pending, Fq, Fqq),
                    case (not (Pending =:= nil orelse Pending =:= [])) of
                        true -> {values, al_cons(xar_cs_bump(Fr), Rem), SpanStart, Out};
                        false -> case (Afq > 0) of
                            true -> case ((Fk =:= params) orelse ((Fk =:= 'param-pair') andalso (Fidx =:= 0))) of
                                true -> Nm = xar_cs_bindable_sym(Src, I, End),
                                case (Nm =:= nil orelse Nm =:= []) of
                                    true -> {values, al_cons(xar_cs_bump(Fr), Rem), SpanStart, Out};
                                    false -> {values, al_cons(al_vec([Fk, al_wrap((Fidx + 1)), Fq, Fbound, al_put(Fextra, Nm, true), Fctx, Fqq]), Rem), SpanStart, Out}
                                end;
                                false -> case ((Fk =:= bnds) orelse (Fk =:= 'bnds-star')) of
                                    true -> Nm_1 = xar_cs_bindable_sym(Src, I, End),
                                    case (Nm_1 =:= nil orelse Nm_1 =:= []) of
                                        true -> {values, al_cons(xar_cs_bump(Fr), Rem), SpanStart, Out};
                                        false ->
                                            Nextra = al_put(Fextra, Nm_1, true),
                                            Nbound = case (Fk =:= 'bnds-star') of
                                                true -> Nextra;
                                                false -> Fbound
                                            end,
                                            {values, al_cons(al_vec([Fk, al_wrap((Fidx + 1)), Fq, Nbound, Nextra, 'atom-pair', Fqq]), Rem), SpanStart, Out}
                                    end;
                                    false -> case ((Fk =:= pat) orelse (Fk =:= 'rec-field')) of
                                        true -> {values, al_cons(xar_cs_step_pat_frame(Src, I, End, Fr), Rem), SpanStart, Out};
                                        false -> {values, al_cons(xar_cs_bump(Fr), Rem), SpanStart, Out}
                                    end
                                end
                            end;
                            false -> case (Aqq > 0) of
                                true -> case ((Fk =:= expr) andalso (Fidx =:= 0)) of
                                    true ->
                                        Hn = xar_cs_decode_sym(Src, I, End),
                                        case (Hn =:= "quasiquote") of
                                            true -> {values, al_cons(al_vec([qq, 1, 0, Fbound, Fextra, nil, al_wrap((Fqq + 1))]), Rem), SpanStart, Out};
                                            false -> case ((Hn =:= "unquote") orelse (Hn =:= "unquote-splicing")) of
                                                true -> {values, al_cons(al_vec([uq, 1, 0, Fbound, Fextra, nil, al_wrap((Fqq - 1))]), Rem), SpanStart, Out};
                                                false -> {values, al_cons(xar_cs_bump(Fr), Rem), SpanStart, Out}
                                            end
                                        end;
                                    false -> {values, al_cons(xar_cs_bump(Fr), Rem), SpanStart, Out}
                                end;
                                false -> case (((Fk =:= bnd) orelse (Fk =:= 'some-bnds')) andalso (Fidx =:= 0)) of
                                    true -> Nm_2 = xar_cs_bindable_sym(Src, I, End),
                                    Nctx = case (Fk =:= 'some-bnds') of
                                        true -> single;
                                        false -> Fctx
                                    end,
                                    case (Nm_2 =:= nil orelse Nm_2 =:= []) of
                                        true -> {values, al_cons(al_vec([Fk, 1, 0, Fbound, Fextra, Nctx, 0]), Rem), SpanStart, Out};
                                        false -> {values, al_cons(al_vec([Fk, 1, 0, Fbound, al_put(Fextra, Nm_2, true), Nctx, 0]), Rem), SpanStart, Out}
                                    end;
                                    false -> case (((Fk =:= 'if-match') orelse (Fk =:= 'when-match')) andalso (Fidx =:= 1)) of
                                        true -> Nm_3 = xar_cs_bindable_sym(Src, I, End),
                                        case (Nm_3 =:= nil orelse Nm_3 =:= []) of
                                            true -> {values, al_cons(xar_cs_bump(Fr), Rem), SpanStart, Out};
                                            false -> {values, al_cons(al_vec([Fk, 2, 0, Fbound, al_put(Fextra, Nm_3, true), Fctx, 0]), Rem), SpanStart, Out}
                                        end;
                                        false -> case ((Fk =:= 'match-cl') andalso (Fidx =:= 0)) of
                                            true -> Nm_4 = xar_cs_bindable_sym(Src, I, End),
                                            case (Nm_4 =:= nil orelse Nm_4 =:= []) of
                                                true -> {values, al_cons(xar_cs_bump(Fr), Rem), SpanStart, Out};
                                                false -> {values, al_cons(al_vec([Fk, 1, 0, al_put(Fbound, Nm_4, true), Fextra, Fctx, 0]), Rem), SpanStart, Out}
                                            end;
                                            false -> case ((Fk =:= 'as-arrow') andalso (Fidx =:= 2)) of
                                                true -> Nm_5 = xar_cs_bindable_sym(Src, I, End),
                                                case (Nm_5 =:= nil orelse Nm_5 =:= []) of
                                                    true -> {values, al_cons(xar_cs_bump(Fr), Rem), SpanStart, Out};
                                                    false -> {values, al_cons(al_vec([Fk, 3, 0, al_put(Fbound, Nm_5, true), Fextra, Fctx, 0]), Rem), SpanStart, Out}
                                                end;
                                                false -> case ((Fk =:= 'case-cl') andalso (Fidx =:= 0)) of
                                                    true -> {values, al_cons(xar_cs_bump(Fr), Rem), SpanStart, Out};
                                                    false -> case (((Fk =:= defun) orelse (Fk =:= lambda)) andalso (Fctx =:= 'ret-ty')) of
                                                        true -> {values, al_cons(al_vec([Fk, al_wrap((Fidx + 1)), 0, Fbound, Fextra, nil, 0]), Rem), SpanStart, Out};
                                                        false -> case (((Fk =:= defun) orelse (Fk =:= lambda)) andalso
                                                            (Fidx =:= case (Fk =:= defun) of
                                                                true -> 3;
                                                                false -> 2
                                                            end)) of
                                                            true -> case (xar_cs_decode_sym(Src, I, End) =:= "->") of
                                                                true -> {values, al_cons(al_vec([Fk, al_wrap((Fidx + 1)), 0, Fbound, Fextra, 'ret-ty', 0]), Rem), SpanStart, Out};
                                                                false -> {values, al_cons(xar_cs_bump(Fr), Rem), SpanStart, Out}
                                                            end;
                                                            false -> case ((Fk =:= expr) andalso (Fidx =:= 0)) of
                                                                true -> Hn_1 = xar_cs_decode_sym(Src, I, End),
                                                                Bhn = xar_compact_base_name(Hn_1),
                                                                IsBar = xar_cs_bar_tok_p(Src, I, End),
                                                                case al_truthy(xar_pjtr_m_str_in(Hn_1, "quote", "export", "import", ":type")) of
                                                                    true -> {values, al_cons(al_vec([Fk, 1, 1, Fbound, Fextra, nil, 0]), Rem), SpanStart, Out};
                                                                    false -> case (Hn_1 =:= "pack-dyn") of
                                                                        true -> {values, al_cons(al_vec(['pack-dyn', 1, 0, Fbound, Fextra, nil, 0]), Rem), SpanStart, Out};
                                                                        false -> case (Hn_1 =:= "quasiquote") of
                                                                            true -> {values, al_cons(al_vec([qq, 1, 0, Fbound, Fextra, nil, 1]), Rem), SpanStart, Out};
                                                                            false -> case (Hn_1 =:= "make-map") of
                                                                                true -> Nfr = al_vec([expr, 1, 0, Fbound, Fextra, nil, 0]),
                                                                                case ((not al_truthy(IsBar)) andalso
                                                                                    (not maps:is_key("make-map", Fbound)) andalso
                                                                                    (not maps:is_key("make-map", Topfns)) andalso
                                                                                    (not maps:is_key("map", Fbound)) andalso
                                                                                    (not maps:is_key("map", Topfns)) andalso
                                                                                    al_truthy(begin
                                                                                        Nxt = xar_skip_ws(Src, End, N),
                                                                                        ((Nxt < N) andalso (al_at(Src, Nxt) =:= 41))
                                                                                    end)) of
                                                                                    true -> {values, al_cons(Nfr, Rem), End, xar_cs_emit(Src, SpanStart, I, "map", Out)};
                                                                                    false -> {values, al_cons(Nfr, Rem), SpanStart, Out}
                                                                                end;
                                                                                false -> case (al_truthy(xar_pjtr_m_str_in(
                                                                                        Hn_1,
                                                                                        "defun",
                                                                                        "def",
                                                                                        "defun-local",
                                                                                        "def-",
                                                                                        "defmacro",
                                                                                        "lambda",
                                                                                        "let",
                                                                                        "par-let",
                                                                                        "let*",
                                                                                        "mv-let",
                                                                                        "bind",
                                                                                        "if-some",
                                                                                        "when-some",
                                                                                        "if-match",
                                                                                        "when-match",
                                                                                        "case",
                                                                                        "match",
                                                                                        "recv-match",
                                                                                        "defstruct",
                                                                                        "struct",
                                                                                        "data",
                                                                                        "type"
                                                                                    )) orelse
                                                                                    al_truthy(xar_pjtr_m_str_in(
                                                                                        Bhn,
                                                                                        "if-let",
                                                                                        "when-let",
                                                                                        "let-ok",
                                                                                        "and-let*",
                                                                                        "let-some",
                                                                                        "let-result",
                                                                                        "do-with",
                                                                                        "as->"
                                                                                    ))) of
                                                                                    true -> Nfr_1 = xar_pjtr_m_str_case(
                                                                                        Bhn,
                                                                                        (("if-let")("if-some"))(al_vec(['if-some', 1, 0, Fbound, Fbound, nil, 0])),
                                                                                        (("when-let")("when-some"))(al_vec(['when-some', 1, 0, Fbound, Fbound, nil, 0])),
                                                                                        (("let*")("let-ok", "and-let*"))(al_vec(['let*', 1, 0, Fbound, Fextra, nil, 0])),
                                                                                        (("let-some")("let-result"))(al_vec(['let-adt', 1, 0, Fbound, Fextra, nil, 0])),
                                                                                        ("do-with")(al_vec(['do-with', 1, 0, Fbound, Fextra, nil, 0])),
                                                                                        ("as->")(al_vec(['as-arrow', 1, 0, Fbound, Fextra, nil, 0])),
                                                                                        else_(
                                                                                            xar_pjtr_m_str_case(
                                                                                                Hn_1,
                                                                                                (("defun")("def", "defun-local", "def-", "defmacro"))(al_vec([defun, 1, 0, Fbound, Fextra, nil, 0])),
                                                                                                ("lambda")(al_vec([lambda, 1, 0, Fbound, Fextra, nil, 0])),
                                                                                                ("let")(al_vec(['let', 1, 0, Fbound, Fextra, nil, 0])),
                                                                                                ("par-let")(al_vec(['par-let', 1, 0, Fbound, Fextra, nil, 0])),
                                                                                                (("mv-let")("bind"))(al_vec([bind, 1, 0, Fbound, Fbound, nil, 0])),
                                                                                                ("if-match")(al_vec(['if-match', 1, 0, Fbound, Fbound, nil, 0])),
                                                                                                ("when-match")(al_vec(['when-match', 1, 0, Fbound, Fbound, nil, 0])),
                                                                                                ("case")(al_vec(['case', 1, 0, Fbound, Fextra, nil, 0])),
                                                                                                ("match")(al_vec([match, 1, 0, Fbound, Fextra, nil, 0])),
                                                                                                ("recv-match")(al_vec(['recv-match', 1, 0, Fbound, Fextra, nil, 0])),
                                                                                                else_(al_vec([struct, 1, 1, Fbound, Fextra, nil, 0]))
                                                                                            )
                                                                                        )
                                                                                    ),
                                                                                    Rep = case al_truthy(IsBar) of
                                                                                        true -> nil;
                                                                                        false ->
                                                                                            xar_pjtr_m_str_case(
                                                                                                Hn_1,
                                                                                                ("defun")("def"),
                                                                                                ("defun-local")("def-"),
                                                                                                ("mv-let")("bind"),
                                                                                                ("defstruct")("struct"),
                                                                                                else_(nil)
                                                                                            )
                                                                                    end,
                                                                                    case (Rep =:= nil orelse Rep =:= []) of
                                                                                        true -> {values, al_cons(Nfr_1, Rem), SpanStart, Out};
                                                                                        false -> {values, al_cons(Nfr_1, Rem), End, xar_cs_emit(Src, SpanStart, I, Rep, Out)}
                                                                                    end;
                                                                                    false -> Nfr_2 = al_vec([expr, 1, 0, Fbound, Fextra, nil, 0]),
                                                                                    Rep_1 = case al_truthy(IsBar) of
                                                                                        true -> nil;
                                                                                        false -> xar_cs_rename_builtin(Hn_1)
                                                                                    end,
                                                                                    case ((not (Rep_1 =:= nil orelse Rep_1 =:= [])) andalso
                                                                                        (not maps:is_key(Hn_1, Fbound)) andalso
                                                                                        (not maps:is_key(Hn_1, Topfns)) andalso
                                                                                        (not maps:is_key(Rep_1, Fbound)) andalso
                                                                                        (not maps:is_key(Rep_1, Topfns))) of
                                                                                        true -> {values, al_cons(Nfr_2, Rem), End, xar_cs_emit(Src, SpanStart, I, Rep_1, Out)};
                                                                                        false -> {values, al_cons(Nfr_2, Rem), SpanStart, Out}
                                                                                    end
                                                                                end
                                                                            end
                                                                        end
                                                                    end
                                                                end;
                                                                false -> {values, al_cons(xar_cs_bump(Fr), Rem), SpanStart, Out}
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

%% Single-pass streaming source rewriter preserving comments, whitespace, and indentation while
%% canonicalizing exact aliases and optionally emitting `; Alien:` annotations before top-level forms.
xar_cs_loop_ann(Src, Idx, N, Topfns, Stk, Pending, SpanStart, Out, Annotate, RemForms) ->
    I = xar_skip_ws(Src, Idx, N),
    case (I >= N) of
        true ->
            FinalOut = case (SpanStart < N) of
                true -> al_cons(al_sub(Src, SpanStart, N), Out);
                false -> Out
            end,
            bytes_concat(lists:reverse(FinalOut));
        false ->
            Cc = al_at(Src, I),
            NeedAnn = case al_truthy(Annotate) of
                true ->
                    ((Stk =:= nil orelse Stk =:= []) andalso
                        (Pending =:= nil orelse Pending =:= []) andalso
                        (is_list(RemForms) andalso RemForms =/= []) andalso
                        (not (Cc =:= 41)));
                false -> nil
            end,
            Out0 = case al_truthy(NeedAnn) of
                true -> xar_cs_emit(Src, SpanStart, I, xar_annotate_line(al_car(RemForms), "compact"), Out);
                false -> Out
            end,
            Span0 = case al_truthy(NeedAnn) of
                true -> I;
                false -> SpanStart
            end,
            Rem0 = case al_truthy(NeedAnn) of
                true -> al_cdr(RemForms);
                false -> RemForms
            end,
            case (Cc =:= 39) of
                true -> xar_cs_loop_ann(
                    Src,
                    al_wrap((I + 1)),
                    N,
                    Topfns,
                    Stk,
                    al_cons(q, Pending),
                    Span0,
                    Out0,
                    Annotate,
                    Rem0
                );
                false -> case (Cc =:= 96) of
                    true -> xar_cs_loop_ann(
                        Src,
                        al_wrap((I + 1)),
                        N,
                        Topfns,
                        Stk,
                        al_cons(qq, Pending),
                        Span0,
                        Out0,
                        Annotate,
                        Rem0
                    );
                    false -> case (Cc =:= 44) of
                        true -> Nxt = case ((al_wrap((I + 1)) < N) andalso (al_at(Src, al_wrap((I + 1))) =:= 64)) of
                            true -> al_wrap((I + 2));
                            false -> al_wrap((I + 1))
                        end,
                        xar_cs_loop_ann(Src, Nxt, N, Topfns, Stk, al_cons(uq, Pending), Span0, Out0, Annotate, Rem0);
                        false -> case (Cc =:= 40) of
                            true -> xar_cs_loop_ann(
                                Src,
                                al_wrap((I + 1)),
                                N,
                                Topfns,
                                xar_cs_push_open(Stk, Pending),
                                nil,
                                Span0,
                                Out0,
                                Annotate,
                                Rem0
                            );
                            false -> case ((Cc =:= 35) andalso (al_wrap((I + 1)) < N) andalso (al_at(Src, al_wrap((I + 1))) =:= 40)) of
                                true -> B = case (Stk =:= nil orelse Stk =:= []) of
                                    true -> #{};
                                    false -> al_at(al_car(Stk), 3)
                                end,
                                xar_cs_loop_ann(
                                    Src,
                                    al_wrap((I + 2)),
                                    N,
                                    Topfns,
                                    al_cons(al_vec([raw, 0, 1, B, nil, nil, 0]), Stk),
                                    nil,
                                    Span0,
                                    Out0,
                                    Annotate,
                                    Rem0
                                );
                                false -> case (Cc =:= 41) of
                                    true -> xar_cs_loop_ann(
                                        Src,
                                        al_wrap((I + 1)),
                                        N,
                                        Topfns,
                                        xar_cs_close_frame(Stk),
                                        nil,
                                        Span0,
                                        Out0,
                                        Annotate,
                                        Rem0
                                    );
                                    false -> case (Cc =:= 34) of
                                        true -> Nidx = xar_cs_skip_str(Src, al_wrap((I + 1)), N),
                                        Nstk = case (Stk =:= nil orelse Stk =:= []) of
                                            true -> nil;
                                            false -> al_cons(xar_cs_bump(al_car(Stk)), al_cdr(Stk))
                                        end,
                                        xar_cs_loop_ann(Src, Nidx, N, Topfns, Nstk, nil, Span0, Out0, Annotate, Rem0);
                                        false -> End = xar_atom_end(Src, I, N, al_wrap((I + 1))),
                                        {values, Nstk_1, Nspan, Nout} = xar_cs_handle_atom(Src, I, End, N, Topfns, Stk, Pending, Span0, Out0),
                                        xar_cs_loop_ann(Src, End, N, Topfns, Nstk_1, nil, Nspan, Nout, Annotate, Rem0)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Entry point rewriting raw Alien source text in place with lexical-scope-aware compact alias
%% canonicalization and optional `; Alien:` top-level form annotations.
xar_compact_src_rewrite_opts(Src, Forms, Annotate) ->
    N = al_len(Src),
    xar_cs_loop_ann(
        Src,
        xar_skip_shebang(Src, N),
        N,
        xar_cs_collect_topfns(Forms),
        nil,
        nil,
        0,
        nil,
        Annotate,
        Forms
    ).

%% Entry point rewriting raw Alien source text in place with lexical-scope-aware compact alias
%% canonicalization.
xar_compact_src_rewrite(Src, Forms) ->
    xar_compact_src_rewrite_opts(Src, Forms, nil).

%% Render compact Alien by preserving original layout/comments via `xar-compact-src-rewrite-opts`
%% inside a temporary arena, honoring `--annotate`.
xar_render_compact_src(Src, Forms, Opts) ->
    Annotate = case (not (Opts =:= nil orelse Opts =:= [])) of
        true ->
            maps:get("annotate", Opts, nil);
        false -> nil
    end,
    R = begin
        % with-arena
        Stats = xar_prescan(Forms),
        Out = xar_compact_src_rewrite_opts(Src, Forms, Annotate),
        al_vec([Out, al_at(Stats, 0), al_at(Stats, 1), al_at(Stats, 2), xar_count_lines(Out)])
    end,
    {values, al_at(R, 0), al_at(R, 1), al_at(R, 2), al_at(R, 3), al_at(R, 4)}.

%% Collects every declared ADT variant name (lowercased), descending into module bodies.
xar_mnorm_variants(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false -> case (al_pairp(al_car(Forms)) andalso
            is_atom(al_car(al_car(Forms))) andalso
            al_truthy(xar_proper_list_p(al_car(Forms)))) of
            true -> F = al_car(Forms),
            Hn = string:lowercase(al_str(al_car(F))),
            xar_mnorm_variants(
                al_cdr(Forms),
                case ((Hn =:= "data") andalso al_pairp(al_cdr(F))) of
                    true -> xar_mnorm_variant_names(al_cdr(al_cdr(F)), Acc);
                    false -> case ((Hn =:= "module") andalso al_pairp(al_cdr(F))) of
                        true -> xar_mnorm_variants(al_cdr(al_cdr(F)), Acc);
                        false -> Acc
                    end
                end
            );
            false -> xar_mnorm_variants(al_cdr(Forms), Acc)
        end
    end.

%% Adds the names of a `data` form's variant specs (bare symbols or `(Name fields...)`).
xar_mnorm_variant_names(Vs, Acc) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Acc;
        false -> case (is_atom(al_car(Vs)) andalso (not al_null(al_car(Vs)))) of
            true -> xar_mnorm_variant_names(al_cdr(Vs), al_put(Acc, string:lowercase(al_str(al_car(Vs))), true));
            false -> case (al_pairp(al_car(Vs)) andalso
                is_atom(al_car(al_car(Vs))) andalso
                (not al_null(al_car(al_car(Vs))))) of
                true -> xar_mnorm_variant_names(al_cdr(Vs), al_put(Acc, string:lowercase(al_str(al_car(al_car(Vs)))), true));
                false -> xar_mnorm_variant_names(al_cdr(Vs), Acc)
            end
        end
    end.

%% Collects the variables one `or` alternative binds (a nested `or` contributes its first alternative).
xar_mnorm_alt_vars(Pat, Vars, Acc) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_float(Pat) orelse
        is_list(Pat)) of
        true -> Acc;
        false -> case is_atom(Pat) of
            true -> Nm = string:lowercase(al_str(Pat)),
            case ((Nm =:= "_") orelse
                (Nm =:= "nil") orelse
                (Nm =:= "t") orelse
                maps:is_key(Nm, Vars) orelse
                (string_find(Nm, "/", 0) >= 0)) of
                true -> Acc;
                false -> al_put(Acc, Nm, true)
            end;
            false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                al_truthy(xar_proper_list_p(Pat)) andalso
                is_atom(al_car(Pat))) of
                true -> case ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit')) of
                    true -> Acc;
                    false -> case (al_car(Pat) =:= 'or') of
                        true -> case al_pairp(al_cdr(Pat)) of
                            true -> xar_mnorm_alt_vars(al_car(al_cdr(Pat)), Vars, Acc);
                            false -> Acc
                        end;
                        false -> xar_mnorm_alt_vars_list(al_cdr(Pat), Vars, Acc)
                    end
                end;
                false -> Acc
            end
        end
    end.

%% Folds `xar-mnorm-alt-vars` over the sub-patterns of a compound pattern.
xar_mnorm_alt_vars_list(Pats, Vars, Acc) ->
    case (is_list(Pats) andalso Pats =/= []) of
        true -> xar_mnorm_alt_vars_list(al_cdr(Pats), Vars, xar_mnorm_alt_vars(al_car(Pats), Vars, Acc));
        false -> Acc
    end.

%% Raises the compiler's error for an empty `or` or for `or` alternatives binding different variables, at any depth.
xar_mnorm_check_pat(Pat, Vars) ->
    case (not ((is_list(Pat) andalso Pat =/= []) andalso
        al_truthy(xar_proper_list_p(Pat)) andalso
        is_atom(al_car(Pat)))) of
        true -> true;
        false -> case ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit')) of
            true -> true;
            false -> case (al_car(Pat) =:= 'or') of
                true -> case al_null(al_cdr(Pat)) of
                    true -> error("Match error: invalid or-pattern");
                    false ->
                        Ref = xar_mnorm_alt_vars(al_car(al_cdr(Pat)), Vars, #{}),
                        xar_mnorm_check_alts(al_cdr(al_cdr(Pat)), Vars, Ref),
                        xar_mnorm_check_pats(al_cdr(Pat), Vars)
                end;
                false -> xar_mnorm_check_pats(al_cdr(Pat), Vars)
            end
        end
    end.

%% Checks every sub-pattern of a compound pattern.
xar_mnorm_check_pats(Pats, Vars) ->
    case (is_list(Pats) andalso Pats =/= []) of
        true ->
            xar_mnorm_check_pat(al_car(Pats), Vars),
            xar_mnorm_check_pats(al_cdr(Pats), Vars);
        false -> true
    end.

%% Compares each remaining `or` alternative's bound-variable set with the first alternative's.
xar_mnorm_check_alts(Alts, Vars, Ref) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> true;
        false ->
            Vs = xar_mnorm_alt_vars(al_car(Alts), Vars, #{}),
            case ((al_len(Vs) =:= al_len(Ref)) andalso al_truthy(xar_map_same_keys_loop(maps:keys(Vs), Ref))) of
                true -> xar_mnorm_check_alts(al_cdr(Alts), Vars, Ref);
                false -> error("Match error: or-pattern alternatives must bind identical variables")
            end
    end.

%% Returns the ADT constructor an alternative requires (a declared variant name), or nil.
xar_mnorm_ctor(Pat, Vars) ->
    case (is_atom(Pat) andalso
        (not (Pat =:= nil orelse Pat =:= [])) andalso
        maps:is_key(string:lowercase(al_str(Pat)), Vars)) of
        true -> string:lowercase(al_str(Pat));
        false -> case ((is_list(Pat) andalso Pat =/= []) andalso
            is_atom(al_car(Pat)) andalso
            (not al_null(al_car(Pat))) andalso
            maps:is_key(string:lowercase(al_str(al_car(Pat))), Vars)) of
            true -> string:lowercase(al_str(al_car(Pat)));
            false -> nil
        end
    end.

%% Proves two patterns can never match the same value (different constructors, literals or vector arities at some
%% common position); nil means they may overlap.
xar_mnorm_disjoint_p(P1, P2, Vars) ->
    C1 = xar_mnorm_ctor(P1, Vars),
    C2 = xar_mnorm_ctor(P2, Vars),
    case ((not (C1 =:= nil orelse C1 =:= [])) andalso (not (C2 =:= nil orelse C2 =:= []))) of
        true -> case (C1 =:= C2) of
            true ->
                case (is_list(P1) andalso P1 =/= []) of
                    true ->
                        case (is_list(P2) andalso P2 =/= []) of
                            true ->
                                xar_mnorm_disjoint_list_p(al_cdr(P1), al_cdr(P2), Vars);
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> true
        end;
        false -> case (is_number(P1) andalso is_number(P2)) of
            true -> (not (P1 =:= P2));
            false -> case (is_list(P1) andalso is_list(P2)) of
                true -> (not (P1 =:= P2));
                false -> case (((P1 =:= nil orelse P1 =:= []) andalso (P2 =:= true)) orelse
                    ((P1 =:= true) andalso (P2 =:= nil orelse P2 =:= []))) of
                    true -> true;
                    false -> case ((is_list(P1) andalso P1 =/= []) andalso
                        (is_list(P2) andalso P2 =/= []) andalso
                        (al_car(P1) =:= cons) andalso
                        (al_car(P2) =:= cons) andalso
                        (xar_proper_list_len(P1) =:= 3) andalso
                        (xar_proper_list_len(P2) =:= 3)) of
                        true -> xar_mnorm_disjoint_list_p(al_cdr(P1), al_cdr(P2), Vars);
                        false -> case ((is_list(P1) andalso P1 =/= []) andalso
                            (is_list(P2) andalso P2 =/= []) andalso
                            (al_car(P1) =:= vec) andalso
                            (al_car(P2) =:= vec) andalso
                            al_truthy(xar_proper_list_p(P1)) andalso
                            al_truthy(xar_proper_list_p(P2))) of
                            true -> case (xar_proper_list_len(P1) =:= xar_proper_list_len(P2)) of
                                true -> xar_mnorm_disjoint_list_p(al_cdr(P1), al_cdr(P2), Vars);
                                false -> true
                            end;
                            false -> case ((is_list(P1) andalso P1 =/= []) andalso
                                (is_list(P2) andalso P2 =/= []) andalso
                                (al_car(P1) =:= list) andalso
                                (al_car(P2) =:= list) andalso
                                al_truthy(xar_proper_list_p(P1)) andalso
                                al_truthy(xar_proper_list_p(P2))) of
                                true -> case (xar_proper_list_len(P1) =:= xar_proper_list_len(P2)) of
                                    true -> xar_mnorm_disjoint_list_p(al_cdr(P1), al_cdr(P2), Vars);
                                    false -> true
                                end;
                                false -> case ((al_truthy(xar_mnorm_seq_kind_p(P1, list)) andalso al_truthy(xar_mnorm_seq_kind_p(P2, vec))) orelse
                                    (al_truthy(xar_mnorm_seq_kind_p(P1, vec)) andalso al_truthy(xar_mnorm_seq_kind_p(P2, list)))) of
                                    true -> true;
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Classifies a pattern as matching only lists (`cons`/`list`) or only vectors (`vec`), so the two never overlap.
xar_mnorm_seq_kind_p(P, Kind) ->
    case (is_list(P) andalso P =/= []) of
        true ->
            case is_atom(al_car(P)) of
                true ->
                    case (Kind =:= vec) of
                        true -> (al_car(P) =:= vec);
                        false -> ((al_car(P) =:= cons) orelse (al_car(P) =:= list))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Tests whether some pair of corresponding sub-patterns is disjoint.
xar_mnorm_disjoint_list_p(Ps1, Ps2, Vars) ->
    case ((not (is_list(Ps1) andalso Ps1 =/= [])) orelse (not (is_list(Ps2) andalso Ps2 =/= []))) of
        true -> nil;
        false -> case al_truthy(xar_mnorm_disjoint_p(al_car(Ps1), al_car(Ps2), Vars)) of
            true -> true;
            false -> xar_mnorm_disjoint_list_p(al_cdr(Ps1), al_cdr(Ps2), Vars)
        end
    end.

%% Tests whether the alternatives of an `or` pattern are pairwise disjoint.
xar_mnorm_alts_disjoint_p(Alts, Vars) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> true;
        false -> case al_truthy(xar_mnorm_disjoint_all_p(al_car(Alts), al_cdr(Alts), Vars)) of
            true -> xar_mnorm_alts_disjoint_p(al_cdr(Alts), Vars);
            false -> nil
        end
    end.

%% Tests whether an alternative is disjoint from every alternative in a list.
xar_mnorm_disjoint_all_p(P, Ps, Vars) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_truthy(xar_mnorm_disjoint_p(P, al_car(Ps), Vars)) of
            true -> xar_mnorm_disjoint_all_p(P, al_cdr(Ps), Vars);
            false -> nil
        end
    end.

%% Finds a variable-binding `or` the target cannot render faithfully: a guarded overlapping one in
%% Rust/Erlang (they re-run the guard per alternative, while Alien runs it only on the first match).
xar_mnorm_bad_or_p(Pat, Vars, Lang, Hasg) ->
    case (not ((is_list(Pat) andalso Pat =/= []) andalso
        al_truthy(xar_proper_list_p(Pat)) andalso
        is_atom(al_car(Pat)))) of
        true -> nil;
        false -> case ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit')) of
            true -> nil;
            false -> case ((al_car(Pat) =:= 'or') andalso
                (al_len(xar_mnorm_alt_vars(Pat, Vars, #{})) > 0) andalso
                al_truthy(Hasg) andalso
                ((Lang =:= "rust") orelse (Lang =:= "erl")) andalso
                (not al_truthy(xar_mnorm_alts_disjoint_p(al_cdr(Pat), Vars)))) of
                true -> true;
                false -> xar_mnorm_bad_or_list_p(al_cdr(Pat), Vars, Lang, Hasg)
            end
        end
    end.

%% Tests whether any sub-pattern contains an unsupported binding `or`.
xar_mnorm_bad_or_list_p(Pats, Vars, Lang, Hasg) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> nil;
        false -> case al_truthy(xar_mnorm_bad_or_p(al_car(Pats), Vars, Lang, Hasg)) of
            true -> true;
            false -> xar_mnorm_bad_or_list_p(al_cdr(Pats), Vars, Lang, Hasg)
        end
    end.

%% Normalizes and validates the clause patterns of a `match`/`recv-match` clause list (`:after` arms kept).
xar_mnorm_clauses(Cls, Vars, Lang, Racc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> lists:reverse(Racc);
        false -> case (not (is_list(Cls) andalso Cls =/= [])) of
            true -> xar_rev_append(Racc, Cls);
            false -> case (not al_pairp(al_car(Cls))) of
                true -> xar_mnorm_clauses(al_cdr(Cls), Vars, Lang, al_cons(al_car(Cls), Racc));
                false -> Cl = al_car(Cls),
                Pat = al_car(Cl),
                Hasg = (al_pairp(al_cdr(Cl)) andalso
                    is_atom(al_car(al_cdr(Cl))) andalso
                    (not al_null(al_car(al_cdr(Cl)))) andalso
                    (string:lowercase(al_str(al_car(al_cdr(Cl)))) =:= ":when")),
                case ((is_list(Pat) andalso Pat =/= []) andalso
                    is_atom(al_car(Pat)) andalso
                    (string:lowercase(al_str(al_car(Pat))) =:= ":after")) of
                    true -> xar_mnorm_clauses(al_cdr(Cls), Vars, Lang, al_cons(Cl, Racc));
                    false -> case (is_atom(Pat) andalso
                        (not (Pat =:= nil orelse Pat =:= [])) andalso
                        (string:lowercase(al_str(Pat)) =:= "else")) of
                        true -> xar_mnorm_clauses(al_cdr(Cls), Vars, Lang, al_cons(al_cons('_', al_cdr(Cl)), Racc));
                        false -> xar_mnorm_check_pat(Pat, Vars),
                        case al_truthy(xar_mnorm_bad_or_p(Pat, Vars, Lang, Hasg)) of
                            true -> error(("Match error: " ++ Lang ++ " rendering does not support a guarded variable-binding or-pattern" ++ " with overlapping alternatives"));
                            false -> nil
                        end,
                        xar_mnorm_clauses(al_cdr(Cls), Vars, Lang, al_cons(Cl, Racc))
                    end
                end
            end
        end
    end.

%% Normalizes the clause patterns of one `match`/`recv-match` form.
xar_mnorm_match_form(E, Vars, Lang) ->
    case (al_car(E) =:= 'recv-match') of
        true -> al_cons(al_car(E), xar_mnorm_clauses(al_cdr(E), Vars, Lang, nil));
        false -> case al_pairp(al_cdr(E)) of
            true -> [al_car(E) | al_cons(al_car(al_cdr(E)), xar_mnorm_clauses(al_cdr(al_cdr(E)), Vars, Lang, nil))];
            false -> E
        end
    end.

%% Walk proper lists in depth-first order, retaining the original spine unless a descendant changed.
% local
% -spec xar_mnorm_eval(any(), map(), string(), list(list())) -> any().
xar_mnorm_eval(E, Vars, Lang, Kstk) ->
    case ((not (is_list(E) andalso E =/= [])) orelse
        (not al_truthy(xar_proper_list_p(E))) orelse
        (al_car(E) =:= quote) orelse
        (al_car(E) =:= '__xa_vec_lit') orelse
        (al_car(E) =:= quasiquote)) of
        true -> xar_mnorm_cont(E, Vars, Lang, Kstk);
        false ->
            Forms = case ((al_car(E) =:= match) orelse (al_car(E) =:= 'recv-match')) of
                true -> xar_mnorm_match_form(E, Vars, Lang);
                false -> E
            end,
            xar_mnorm_items(Forms, Forms, nil, Vars, Lang, Kstk)
    end.

%% Visit only compound children; atoms never need match normalization or a continuation frame.
% local
% -spec xar_mnorm_items(any(), any(), list({any(), any()}), map(), string(), list(list())) -> any().
xar_mnorm_items(Forms, Rest, Edits, Vars, Lang, Kstk) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> xar_mnorm_cont(
            case (Edits =:= nil orelse Edits =:= []) of
                true -> Forms;
                false -> xar_mnorm_patch(Forms, lists:reverse(Edits), nil)
            end,
            Vars,
            Lang,
            Kstk
        );
        false -> case al_pairp(al_car(Rest)) of
            true -> xar_mnorm_eval(al_car(Rest), Vars, Lang, al_cons(al_vec([Forms, Rest, Edits]), Kstk));
            false -> xar_mnorm_items(Forms, al_cdr(Rest), Edits, Vars, Lang, Kstk)
        end
    end.

%% Record just the changed child and the identity of its original list cell.
% local
% -spec xar_mnorm_cont(any(), map(), string(), list(list())) -> any().
xar_mnorm_cont(Val, Vars, Lang, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Cell = al_at(Fr, 1),
            Edits = al_at(Fr, 2),
            Next = case (Val =:= al_car(Cell)) of
                true -> Edits;
                false -> al_cons(al_cons(Cell, Val), Edits)
            end,
            xar_mnorm_items(al_at(Fr, 0), al_cdr(Cell), Next, Vars, Lang, al_cdr(Kstk))
    end.

%% Rebuild through the last edited cell, sharing the untouched suffix with the input.
% local
% -spec xar_mnorm_patch(any(), list({any(), any()}), list(any())) -> any().
xar_mnorm_patch(Forms, Edits, Acc) ->
    case (Edits =:= nil orelse Edits =:= []) of
        true -> xar_rev_append(Acc, Forms);
        false -> case (Forms =:= caar(Edits)) of
            true -> xar_mnorm_patch(al_cdr(Forms), al_cdr(Edits), al_cons(cdar(Edits), Acc));
            false -> xar_mnorm_patch(al_cdr(Forms), Edits, al_cons(al_car(Forms), Acc))
        end
    end.

%% Zero-allocation check whether an AST subtree contains any unquoted `match` or `recv-match` form.
% local
% -spec xar_mnorm_has_match_p(any()) -> boolean().
xar_mnorm_has_match_p(X) ->
    case (not (is_list(X) andalso X =/= [])) of
        true -> nil;
        false ->
            A = al_car(X),
            case ((A =:= quote) orelse (A =:= '__xa_vec_lit') orelse (A =:= quasiquote)) of
                true -> nil;
                false -> case ((A =:= match) orelse (A =:= 'recv-match')) of
                    true -> true;
                    false -> case ((is_list(A) andalso A =/= []) andalso al_truthy(xar_mnorm_has_match_p(A))) of
                        true -> true;
                        false -> xar_mnorm_has_match_p(al_cdr(X))
                    end
                end
            end
    end.

%% Normalize top-level forms, running the continuation-passing rewriter only on forms containing `match`/`recv-match`.
% local
xar_mnorm_top_loop(Forms, Vars, Lang, Acc, Chg) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true ->
            case al_truthy(Chg) of
                true -> lists:reverse(Acc);
                false -> nil
            end;
        false ->
            F = al_car(Forms),
            Nf = case al_truthy(xar_mnorm_has_match_p(F)) of
                true -> xar_mnorm_eval(F, Vars, Lang, nil);
                false -> F
            end,
            xar_mnorm_top_loop(
                al_cdr(Forms),
                Vars,
                Lang,
                al_cons(Nf, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (Nf =:= F)) end
            )
    end.

%% Normalizes every match clause pattern of a program before rendering it in `lang`.
xar_mnorm_forms(Forms, Lang) ->
    case (not al_truthy(xar_mnorm_has_match_p(Forms))) of
        true -> Forms;
        false ->
            Vars = xar_mnorm_variants(Forms, #{}),
            Res = xar_mnorm_top_loop(Forms, Vars, Lang, nil, nil),
            case (Res =:= nil orelse Res =:= []) of
                true -> Forms;
                false -> Res
            end
    end.

%% Return true when every byte in `s[i..end)` is a Python ASCII identifier character (`[A-Za-z0-9_]`).
xar_py_ident_span_p(S, I, End) ->
    case (I >= End) of
        true -> true;
        false ->
            B = al_at(S, I),
            case (((B >= 97) andalso (B =< 122)) orelse
                ((B >= 65) andalso (B =< 90)) orelse
                ((B >= 48) andalso (B =< 57)) orelse
                (B =:= 95)) of
                true -> xar_py_ident_span_p(S, al_wrap((I + 1)), End);
                false -> nil
            end
    end.

%% Scan rendered Python lines for function parameter annotations (`def ...(...: ...):`) or top-level
%% annotated assignments (`ident: Type = ...`) that require `from __future__ import annotations`.
xar_py_has_param_ann_loop(Body, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Nl = bytes_find_byte(Body, I, 10),
            Eol = case (Nl < 0) of
                true -> N;
                false -> Nl
            end,
            Llen = al_wrap((Eol - I)),
            case ((Llen >= 6) andalso al_truthy(string_eq_at(Body, I, "def "))) of
                true -> Lp = bytes_find_byte(Body, al_wrap((I + 4)), 40),
                case ((Lp >= 0) andalso (Lp < Eol)) of
                    true ->
                        Col = string_find(Body, ": ", al_wrap((Lp + 1))),
                        case ((Col >= 0) andalso (Col < Eol)) of
                            true -> true;
                            false -> xar_py_has_param_ann_loop(Body, al_wrap((Eol + 1)), N)
                        end;
                    false -> xar_py_has_param_ann_loop(Body, al_wrap((Eol + 1)), N)
                end;
                false -> case ((Llen >= 6) andalso
                    al_truthy(begin
                        C0 = al_at(Body, I),
                        (((C0 >= 97) andalso (C0 =< 122)) orelse ((C0 >= 65) andalso (C0 =< 90)) orelse (C0 =:= 95))
                    end)) of
                    true -> Col_1 = string_find(Body, ": ", I),
                    case ((Col_1 > I) andalso
                        (Col_1 < Eol) andalso
                        al_truthy(xar_py_ident_span_p(Body, I, Col_1)) andalso
                        al_truthy(begin
                            Eqp = string_find(Body, " = ", al_wrap((Col_1 + 2))),
                            ((Eqp >= 0) andalso (Eqp < Eol))
                        end)) of
                        true -> true;
                        false -> xar_py_has_param_ann_loop(Body, al_wrap((Eol + 1)), N)
                    end;
                    false -> xar_py_has_param_ann_loop(Body, al_wrap((Eol + 1)), N)
                end
            end
    end.

%% Detect whether rendered Python code references postponed annotations (`Any`, `Pid`, `Callable`,
%% type aliases, parameter/return annotations, or top-level annotated bindings) requiring
%% `from __future__ import annotations`.
xar_py_needs_future_ann_p(Body, Stbl) ->
    case maps:is_key("__has_type_alias", Stbl) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xar_str_contains_p(Body, "Callable[") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xar_str_contains_p(Body, "Future[") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xar_str_contains_p(Body, ": Any") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xar_str_contains_p(Body, "-> Any") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case xar_str_contains_p(Body, "[Any") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case xar_str_contains_p(Body, ", Any") of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case xar_str_contains_p(Body, "Any |") of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case xar_str_contains_p(Body, ": Pid") of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case xar_str_contains_p(Body, "-> Pid") of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case xar_str_contains_p(Body, "[Pid") of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case xar_str_contains_p(Body, ", Pid") of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case xar_str_contains_p(Body, ") -> ") of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            xar_py_has_param_ann_loop(Body, 0, al_len(Body))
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

%% Full rendering pipeline: match normalization, then per target the Wave-T11 preparation, pre-scan,
%% injective mangling, PascalCase collision fix, TS import disambiguation, banner, body, minimal
%% `al_*` prelude, and UTF-8 byte escaping.
xar_render_program_with_cases(Forms0, Lang, Annotate, Cases, Docmap) ->
    Forms = case (Lang =:= "compact") of
        true -> Forms0;
        false -> xar_mnorm_forms(xar_ffi_cb_norm_forms(xar_t18_forms(Forms0, Lang)), Lang)
    end,
    xar_render_program_dispatch(Forms, Lang, Annotate, Cases, Docmap).

%% Dispatches a (normalized) program to the compact, Go, Erlang, C++20, Swift, Kotlin, or shared py/js/ts/rust renderer.
xar_render_program_dispatch(Forms, Lang, Annotate, Cases, Docmap) ->
    case (Lang =:= "compact") of
        true -> xar_render_compact(
            Forms,
            "",
            case al_truthy(Annotate) of
                true -> al_put(#{}, "annotate", true);
                false -> #{}
            end
        );
        false -> case (Lang =:= "go") of
            true -> xar_render_go_program_full(Forms, Annotate, Cases, Docmap);
            false -> case (Lang =:= "erl") of
                true -> xar_render_erl_program_docs(Forms, Annotate, Cases, Docmap);
                false -> case (Lang =:= "cpp") of
                    true -> xar_render_cpp_program_full(Forms, Annotate, Cases, Docmap);
                    false -> case (Lang =:= "swift") of
                        true -> xar_render_swift_program_full(Forms, Annotate, Cases, Docmap);
                        false -> case (Lang =:= "kotlin") of
                            true -> xar_render_kotlin_program_full(Forms, Annotate, Cases, Docmap);
                            false -> R = begin
                                % with-arena
                                {values, Forms_1, Info} = xar_t11_prepare(Forms, Lang),
                                Stats = xar_prescan_with_cases(Forms_1, Cases),
                                Stbl00 = xar_fix_pascal_collisions(al_put(al_at(Stats, 7), ("__kw_" ++ Lang), xar_build_mangle(Forms_1, Lang, al_at(Stats, 7)))),
                                Stbl0 = xar_t11_stbl(Stbl00, Info, Lang),
                                Stbl1 = case (Lang =:= "ts") of
                                    true -> xar_ts_prescan_imports(Forms_1, Stbl0);
                                    false -> Stbl0
                                end,
                                Stbl = case (Lang =:= "rust") of
                                    true -> xar_t21_prescan_borfns(Forms_1, Stbl1, nil);
                                    false -> Stbl1
                                end,
                                Banner0 = xar_render_banner(Stats, Lang),
                                Body = xar_render_top_loop_env(
                                    Forms_1,
                                    Stbl,
                                    Lang,
                                    Annotate,
                                    xar_env_seed_top_defs_in(Forms_1, xar_env_empty_s(Lang, Stbl), Stbl, Lang),
                                    Docmap,
                                    "t:",
                                    0,
                                    nil
                                ),
                                Banner1 = case ((Lang =:= "py") andalso
                                    (not al_truthy(xar_str_contains_p(Banner0, "from __future__ import annotations"))) andalso
                                    al_truthy(xar_py_needs_future_ann_p(Body, Stbl))) of
                                    true -> (Banner0 ++ "from __future__ import annotations\n");
                                    false -> Banner0
                                end,
                                Banner = case (Lang =:= "py") of
                                    true -> (Banner1 ++ xar_t21_py_bor_imports(Body));
                                    false -> Banner1
                                end,
                                Prelude = (xar_t11_num_prelude(Lang, Stbl) ++ xar_render_prelude(Body, Lang)),
                                Out = xar_fix_bytes(
                                    case (al_len(Body) =:= 0) of
                                        true -> Banner;
                                        false -> (Banner ++ Prelude ++ "\n" ++ Body)
                                    end,
                                    Lang
                                ),
                                al_vec([Out, al_at(Stats, 0), al_at(Stats, 1), al_at(Stats, 2), xar_count_lines(Out)])
                            end,
                            {values, al_at(R, 0), al_at(R, 1), al_at(R, 2), al_at(R, 3), al_at(R, 4)}
                        end
                    end
                end
            end
        end
    end.

%% Render a parsed program while scanning raw source text first to preserve original type/variant
%% casing and positional docblocks across all rendered target languages.
xar_render_program_src(Src, Forms, Lang, Annotate) ->
    Docmap = case (Lang =:= "compact") of
        true -> #{};
        false -> xar_scan_docblocks(Src)
    end,
    xar_render_program_with_cases(Forms, Lang, Annotate, xar_scan_decl_cases(Src), Docmap).

%% Render a parsed program without raw source casing metadata.
xar_render_program(Forms, Lang, Annotate) ->
    xar_render_program_with_cases(Forms, Lang, Annotate, #{}, #{}).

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

