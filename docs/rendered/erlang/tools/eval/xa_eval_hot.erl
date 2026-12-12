% [Alien pure view (erlang) | 91 fns, 0 structs | 43 effectful]
-module(alien_mod).
-export([xae_xat_depth_cap/0, xae_xat_expand_one/4, xae_xat_expand/4, xae_xat_bfs/4, xae_xat_roots/4, xae_xat_put/3, xae_xat_decl_head_p/1, xae_xat_param_preds/2, xae_xat_hdr_tpset_loop/2, xae_xat_prescan_def/2, xae_xat_prescan_defs/2, xae_xat_register_def/11, xae_xat_audit_top_def/2, xae_xat_audit_top_impl/2, xae_xat_audit_top_form/2, xae_xat_audit_program/2, xae_tcon_wrap_body/2, xae_parse_recv_clauses_loop/4, xae_recv_match_adt_p/2, xae_recv_check_pcls/3, xae_recv_reconcile_prefix/4, xae_recv_reconcile/5, xae_recv_match_first_arm_d/10, xae_recv_match_loop_d/11, xae_eval_recv_match_d/4, xae_mtp_shielded_bi_p/1, xae_shielded_bi_alias_name/1, xae_ffi_param_types/2, xae_eval_and_d/4, xae_eval_or_d/4, xae_eval_cond_clauses_d/4, xae_vec_to_list/4, xae_eval_case_clauses_d/5, xae_eval_qq_vec_loop/7, xae_eval_qq_veclit_loop/5, xae_eval_qq/4, xae_proper_list_p/1, xae_thread_bad_head_p/1, xae_thread_validate_step/1, xae_thread_validate_steps/1, xae_thread_build_step/2, xae_eval_thread_steps_d/5, xae_eval_raw/3, xae_eval_top_progn/3, xae_top_decl_head_p/1, xae_eval/2, xae_t18c_bor_head_p/1, xae_t18c_erase_type/1, xae_t18c_erase_params/2, xae_rev_append_tail/2, xae_t18c_erase_form/1, xae_t18c_erase_forms/2, xae_test_t18c/0]).

%% The monomorphization chain cap, shared with xa-tr-depth-cap in src/xa_comp_traits.aln.
xae_xat_depth_cap() ->
    16.

%% Adds the still unseen constrained generics one instance calls to the next breadth-first frontier.
xae_xat_expand_one(Calls, Seen, Smap, Acc) ->
    case (not (is_list(Calls) andalso Calls =/= [])) of
        true -> {values, Acc, Seen};
        false ->
            Nm = al_car(Calls),
            case (maps:is_key(Nm, Seen) orelse al_null(maps:get(al_sym(("__xat_gcons:" ++ Nm)), Smap, nil))) of
                true -> xae_xat_expand_one(al_cdr(Calls), Seen, Smap, Acc);
                false -> xae_xat_expand_one(al_cdr(Calls), al_put(Seen, Nm, true), Smap, al_cons(Nm, Acc))
            end
    end.

%% Expands a whole frontier into the instances it newly requires.
xae_xat_expand(Frontier, Seen, Smap, Acc) ->
    case (not (is_list(Frontier) andalso Frontier =/= [])) of
        true -> {values, Acc, Seen};
        false ->
            {values, A2, S2} = xae_xat_expand_one(
                maps:get(al_sym(("__xat_gcalls:" ++ al_car(Frontier))), Smap, nil),
                Seen,
                Smap,
                Acc
            ),
            xae_xat_expand(al_cdr(Frontier), S2, Smap, A2)
    end.

%% Walks the specialization chain breadth first, failing closed past the depth cap exactly as the compiler's
%% instantiation worklist does (an instance already queued is memoized and never deepens the chain).
% -spec xae_xat_bfs(any(), integer(), any(), any()) -> any().
xae_xat_bfs(Frontier, D, Seen, Smap) ->
    case (not (is_list(Frontier) andalso Frontier =/= [])) of
        true -> true;
        false -> case (D > xae_xat_depth_cap()) of
            true -> xae_raise(("Type error: trait specialization depth exceeded while instantiating " ++ al_car(Frontier)));
            false -> {values, Nf, Ns} = xae_xat_expand(Frontier, Seen, Smap, nil),
            xae_xat_bfs(Nf, al_wrap((D + 1)), Ns, Smap)
        end
    end.

%% Seeds the chain walk with the instances one def requests directly, each at depth 1.
xae_xat_roots(Calls, Seen, Smap, Acc) ->
    case (not (is_list(Calls) andalso Calls =/= [])) of
        true -> xae_xat_bfs(Acc, 1, Seen, Smap);
        false ->
            Nm = al_car(Calls),
            case (maps:is_key(Nm, Seen) orelse al_null(maps:get(al_sym(("__xat_gcons:" ++ Nm)), Smap, nil))) of
                true -> xae_xat_roots(al_cdr(Calls), Seen, Smap, Acc);
                false -> xae_xat_roots(al_cdr(Calls), al_put(Seen, Nm, true), Smap, al_cons(Nm, Acc))
            end
    end.

%% Stores one `__xat_` registry entry in the type metadata map.
% -spec xae_xat_put(any(), string(), any()) -> any().
xae_xat_put(Smap, K, V) ->
    al_put(Smap, al_sym(K), V).

%% Recognizes top-level declaration and progn forms that are audited by their own handlers rather than as bare expressions.
% -spec xae_xat_decl_head_p(any()) -> boolean().
xae_xat_decl_head_p(F) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case is_atom(al_car(F)) of
                true ->
                    begin
                        Hn = string:lowercase(al_str(al_car(F))),
                        ((Hn =:= "defun") orelse
                            (Hn =:= "defun-local") orelse
                            (Hn =:= "def") orelse
                            (Hn =:= "def-") orelse
                            (Hn =:= "struct") orelse
                            (Hn =:= "defstruct") orelse
                            (Hn =:= "data") orelse
                            (Hn =:= "type") orelse
                            (Hn =:= "trait") orelse
                            (Hn =:= "impl") orelse
                            (Hn =:= "export") orelse
                            (Hn =:= "extern-c") orelse
                            (Hn =:= "export-c") orelse
                            (Hn =:= "defmacro") orelse
                            (Hn =:= "progn") orelse
                            (Hn =:= "__xa_mod_priv_meta") orelse
                            (Hn =:= "__xa_type_meta"))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Collects optional refinement predicates from a parameter list so load-time trait audits check them too.
xae_xat_param_preds(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xae_xat_param_preds(
                al_cdr(Ps),
                case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P)) andalso al_pairp(al_cdr(al_cdr(P)))) of
                    true -> al_cons(al_nth(2, P), Acc);
                    false -> Acc
                end
            )
    end.

%% Collects type-parameter names from a raw `(name a (b Trait) !e ...)` def header into a lowercase set.
xae_xat_hdr_tpset_loop(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false ->
            X = al_car(Xs),
            xae_xat_hdr_tpset_loop(
                al_cdr(Xs),
                case (is_atom(X) andalso
                    (not (X =:= nil orelse X =:= [])) andalso
                    (not al_truthy(xae_sym_bang_p(X)))) of
                    true -> al_put(Acc, string:lowercase(al_str(X)), true);
                    false -> case ((is_list(X) andalso X =/= []) andalso
                        is_atom(al_car(X)) andalso
                        (not al_null(al_car(X))) andalso
                        (not al_truthy(xae_sym_bang_p(al_car(X))))) of
                        true -> al_put(Acc, string:lowercase(al_str(al_car(X))), true);
                        false -> Acc
                    end
                end
            )
    end.

%% Prescans one top-level `def`/`def-`/`defun`/`defun-local` signature into `smap` before evaluation,
%% recording every user-defined function under `__xat_fn:<name>` (and `__xat_noret:<name>` when untyped)
%% so user defs shadowing builtins (including forward defs) never fall back to builtin return types.
xae_xat_prescan_def(F, Smap) ->
    case ((not al_pairp(al_cdr(F))) orelse
        (not al_pairp(al_cdr(al_cdr(F)))) orelse
        (not al_pairp(al_cdr(al_cdr(al_cdr(F)))))) of
        true -> Smap;
        false ->
            Hdr = al_car(al_cdr(F)),
            Fname = case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= []))) of
                true -> Hdr;
                false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
                    is_atom(al_car(Hdr)) andalso
                    (not al_null(al_car(Hdr)))) of
                    true -> al_car(Hdr);
                    false -> nil
                end
            end,
            case (Fname =:= nil orelse Fname =:= []) of
                true -> Smap;
                false ->
                    Low = string:lowercase(al_str(Fname)),
                    Tpset = case (is_list(Hdr) andalso Hdr =/= []) of
                        true -> xae_xat_hdr_tpset_loop(al_cdr(Hdr), #{});
                        false -> xae_implicit_tpset(Smap)
                    end,
                    After = al_cdr(al_cdr(al_cdr(F))),
                    HasRet = ((is_list(After) andalso After =/= []) andalso
                        is_atom(al_car(After)) andalso
                        (string:lowercase(al_str(al_car(After))) =:= "->") andalso
                        al_pairp(al_cdr(After)) andalso
                        al_pairp(al_cdr(al_cdr(After)))),
                    Rty = case (al_truthy(HasRet) andalso
                        (is_atom(al_car(al_cdr(After))) orelse al_truthy(xae_proper_list_p(al_car(al_cdr(After)))))) of
                        true ->
                            Rpair = xae_split_ret_refinement(al_car(al_cdr(After)), Smap, Tpset),
                            xae_xat_decl_tyname(al_car(Rpair), Tpset, Smap);
                        false -> ""
                    end,
                    S0 = xae_xat_put(Smap, ("__xat_fn:" ++ Low), Rty),
                    case al_truthy(HasRet) of
                        true -> S0;
                        false -> xae_xat_put(S0, ("__xat_noret:" ++ Low), true)
                    end
            end
    end.

%% Prescans all top-level user definitions (unwrapping `progn` and `__xa_mod_top`) before evaluation,
%% matching the compiler's `xa-tr-collect-sigs` pre-pass.
xae_xat_prescan_defs(Forms, Smap) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Smap;
        false ->
            F = al_car(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true -> xae_xat_prescan_defs(al_cdr(Forms), Smap);
                false ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "defun") orelse (Hn =:= "defun-local") orelse (Hn =:= "def") orelse (Hn =:= "def-")) of
                        true -> xae_xat_prescan_defs(al_cdr(Forms), xae_xat_prescan_def(F, Smap));
                        false -> case ((Hn =:= "extern-c") andalso
                            al_pairp(al_cdr(F)) andalso
                            is_atom(al_car(al_cdr(F))) andalso
                            (not al_null(al_car(al_cdr(F))))) of
                            true -> xae_xat_prescan_defs(
                                al_cdr(Forms),
                                xae_xat_put(Smap, ("__xat_fn:" ++ string:lowercase(al_str(al_car(al_cdr(F))))), "")
                            );
                            false -> case ((Hn =:= "progn") andalso al_truthy(xae_proper_list_p(F))) of
                                true -> xae_xat_prescan_defs(al_cdr(Forms), xae_xat_prescan_defs(al_cdr(F), Smap));
                                false -> case ((Hn =:= "__xa_mod_top") andalso al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F)))) of
                                    true -> xae_xat_prescan_defs(al_cdr(Forms), xae_xat_prescan_defs([al_nth(2, F)], Smap));
                                    false -> xae_xat_prescan_defs(al_cdr(Forms), Smap)
                                end
                            end
                        end
                    end
            end
    end.

%% Records the metadata both audits read (which defs are untyped, concrete return types, and the constraints,
%% parameters and call edges of each constrained generic) and runs static trait/generic audits over the def just added.
% -spec xae_xat_register_def(atom(), any(), any(), any(), boolean(), any(), any(), any(), any(), any(), any()) -> any().
xae_xat_register_def(Fname, Cns, Params, Tpset, HasRet, Rawret, Reqs, Ens, Decs, Body, Genv) ->
    Low = string:lowercase(al_str(Fname)),
    Smap = xae_genv_structs(Genv),
    Gen = (not (Cns =:= nil orelse Cns =:= [])),
    AnyGen = (not al_null(maps:get('__xat_any_gen', Smap, nil))),
    AnyTr = (not al_null(maps:get('__xat_any_trait', Smap, nil))),
    Need = case Gen of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> AnyGen end,
    Rty = case al_truthy(HasRet) of
        true -> xae_xat_decl_tyname(Rawret, Tpset, Smap);
        false -> ""
    end,
    Heads = case al_truthy(Need) of
        true -> xae_xat_heads_all(Body);
        false -> nil
    end,
    _Au = case (al_truthy(AnyGen) orelse al_truthy(AnyTr)) of
        true ->
            xae_xat_audit_def_parts(
                Body,
                Reqs,
                Ens,
                Decs,
                xae_xat_shadow_params(Params, #{}, Tpset, Smap),
                Rty,
                Smap,
                nil
            );
        false -> true
    end,
    _Dc = case al_truthy(Need) of
        true -> xae_xat_roots(Heads, #{}, Smap, nil);
        false -> true
    end,
    S0 = xae_xat_put(Smap, ("__xat_fn:" ++ Low), Rty),
    S1 = case al_truthy(HasRet) of
        true -> maps:remove(al_sym(("__xat_noret:" ++ Low)), S0);
        false -> xae_xat_put(S0, ("__xat_noret:" ++ Low), true)
    end,
    S2 = case (not al_truthy(Gen)) of
        true -> S1;
        false ->
            xae_xat_put(
                xae_xat_put(
                    xae_xat_put(al_put(S1, '__xat_any_gen', true), ("__xat_gcons:" ++ Low), Cns),
                    ("__xat_gparams:" ++ Low),
                    Params
                ),
                ("__xat_gcalls:" ++ Low),
                Heads
            )
    end,
    case (S2 =:= Smap) of
        true -> Genv;
        false -> xae_genv_with_structs(Genv, S2)
    end.

%% Audits one top-level `def`/`defun`/`def-`/`defun-local` form during the post-load whole-program pass.
xae_xat_audit_top_def(F, Smap) ->
    case ((not al_pairp(al_cdr(F))) orelse
        (not al_pairp(al_cdr(al_cdr(F)))) orelse
        (not al_pairp(al_cdr(al_cdr(al_cdr(F)))))) of
        true -> true;
        false ->
            Args = al_cdr(F),
            Hinfo = xae_parse_fn_hdr(al_car(Args)),
            Tpset = case al_pairp(al_car(Args)) of
                true -> al_at(Hinfo, 2);
                false -> xae_implicit_tpset(Smap)
            end,
            Effset = al_at(Hinfo, 4),
            Params = al_car(al_cdr(Args)),
            After = al_cdr(al_cdr(Args)),
            HasRet = ((is_list(After) andalso After =/= []) andalso
                is_atom(al_car(After)) andalso
                (string:lowercase(al_str(al_car(After))) =:= "->") andalso
                al_pairp(al_cdr(After)) andalso
                al_pairp(al_cdr(al_cdr(After)))),
            Rpair = case al_truthy(HasRet) of
                true -> xae_split_ret_refinement(al_car(al_cdr(After)), Smap, Tpset);
                false -> [nil]
            end,
            Rty = case al_truthy(HasRet) of
                true -> xae_xat_decl_tyname(al_car(Rpair), Tpset, Smap);
                false -> ""
            end,
            Rpred = al_cdr(Rpair),
            After1 = case al_truthy(HasRet) of
                true -> al_cdr(al_cdr(After));
                false -> After
            end,
            Rem = xae_split_defun_cap(After1, Effset),
            Cinfo = xae_split_contracts_loop(Rem, nil, nil, nil),
            Reqs = (xae_xat_param_preds(Params, nil) ++ al_at(Cinfo, 0)),
            Ens0 = al_at(Cinfo, 1),
            Ens = case (Rpred =:= nil orelse Rpred =:= []) of
                true -> Ens0;
                false -> al_cons(Rpred, Ens0)
            end,
            Decs = al_at(Cinfo, 2),
            Body = al_at(Cinfo, 3),
            Sh0 = xae_xat_shadow_params(Params, #{}, Tpset, Smap),
            case al_null(al_vec_get_or(Hinfo, 6, nil)) of
                true -> xae_tcall_chk_body(Body, Params, Tpset, al_at(Hinfo, 5), Smap);
                false -> true
            end,
            xae_xat_audit_def_parts(Body, Reqs, Ens, Decs, Sh0, Rty, Smap, true),
            case (not al_null(maps:get('__xat_any_gen', Smap, nil))) of
                true -> xae_xat_roots(xae_xat_heads_all(Body), #{}, Smap, nil);
                false -> true
            end
    end.

%% Audits the method bodies of one top-level `impl` form during the post-load whole-program pass.
xae_xat_audit_top_impl(Dfs, Smap) ->
    case (not (is_list(Dfs) andalso Dfs =/= [])) of
        true -> true;
        false ->
            begin
                D = al_car(Dfs),
                case ((is_list(D) andalso D =/= []) andalso al_truthy(xae_impl_def_head_p(al_car(D)))) of
                    true -> xae_xat_audit_top_def(D, Smap);
                    false -> true
                end
            end,
            xae_xat_audit_top_impl(al_cdr(Dfs), Smap)
    end.

%% Audits one top-level expanded form after all traits, impls, and constrained generics are registered.
xae_xat_audit_top_form(F, Smap) ->
    case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
        true ->
            xae_xat_audit_form(F, #{}, Smap, true),
            true;
        false ->
            Hn = string:lowercase(al_str(al_car(F))),
            case ((Hn =:= "defun") orelse (Hn =:= "defun-local") orelse (Hn =:= "def") orelse (Hn =:= "def-")) of
                true -> xae_xat_audit_top_def(F, Smap);
                false -> case (Hn =:= "impl") of
                    true -> xae_t18b_audit_top_impl(al_cdr(F), Smap);
                    false -> case (Hn =:= "progn") of
                        true -> xae_xat_audit_program(al_cdr(F), Smap);
                        false -> case (Hn =:= "__xa_mod_top") of
                            true -> case (al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F)))) of
                                true -> xae_xat_audit_top_form(al_nth(2, F), Smap);
                                false -> true
                            end;
                            false -> case ((Hn =:= "struct") orelse
                                (Hn =:= "defstruct") orelse
                                (Hn =:= "data") orelse
                                (Hn =:= "type") orelse
                                (Hn =:= "trait") orelse
                                (Hn =:= "export") orelse
                                (Hn =:= "extern-c") orelse
                                (Hn =:= "export-c") orelse
                                (Hn =:= "defmacro") orelse
                                (Hn =:= "__xa_mod_priv_meta") orelse
                                (Hn =:= "__xa_type_meta")) of
                                true -> true;
                                false -> xae_xat_audit_form(F, #{}, Smap, true),
                                true
                            end
                        end
                    end
                end
            end
    end.

%% Post-load static trait/generic audit over all top-level forms once every trait, impl, and generic is registered.
xae_xat_audit_program(Forms, Smap) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> true;
        false ->
            xae_xat_audit_top_form(al_car(Forms), Smap),
            xae_xat_audit_program(al_cdr(Forms), Smap)
    end.

%% Prepends the constraint check to a constrained generic's body so every call verifies its traits first.
xae_tcon_wrap_body(Body, Tspec) ->
    case (Tspec =:= nil orelse Tspec =:= []) of
        true -> Body;
        false -> al_cons(['__xae_b_tcon_chk', [quote, Tspec]], Body)
    end.

%% Parses recv-match clauses and optional trailing ((:after ms) body...) timeout arm.
xae_parse_recv_clauses_loop(Clauses, SeenAfter, Pcls, AfterSpec) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true ->
            case ((Pcls =:= nil orelse Pcls =:= []) andalso (SeenAfter =:= nil orelse SeenAfter =:= [])) of
                true -> xae_raise("recv-match: expected at least one clause");
                false -> al_vec([lists:reverse(Pcls), SeenAfter, AfterSpec])
            end;
        false ->
            Cl = al_car(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xae_raise("recv-match: invalid clause");
                false -> case al_truthy(SeenAfter) of
                    true -> xae_raise("recv-match: :after clause must be last");
                    false -> C0 = al_car(Cl),
                    case (is_atom(C0) andalso (string:lowercase(al_str(C0)) =:= ":after")) of
                        true -> xae_raise("recv-match: :after clause must be ((:after timeout-ms) body...)");
                        false -> case ((is_list(C0) andalso C0 =/= []) andalso
                            is_atom(al_car(C0)) andalso
                            (string:lowercase(al_str(al_car(C0))) =:= ":after")) of
                            true -> case ((not al_pairp(al_cdr(C0))) orelse (not al_null(al_cdr(al_cdr(C0))))) of
                                true -> xae_raise("recv-match: :after expects 1 timeout expression");
                                false -> xae_parse_recv_clauses_loop(al_cdr(Clauses), true, Pcls, al_cons(al_car(al_cdr(C0)), al_cdr(Cl)))
                            end;
                            false -> Sc = xae_split_match_clause(Cl),
                            xae_parse_recv_clauses_loop(al_cdr(Clauses), nil, al_cons(Sc, Pcls), AfterSpec)
                        end
                    end
                end
            end
    end.

%% Detects whether any recv-match arm mentions an ADT variant to apply ADT pattern rules.
xae_recv_match_adt_p(Pcls, Smap) ->
    case (Pcls =:= nil orelse Pcls =:= []) of
        true -> nil;
        false ->
            Pat = al_at(al_car(Pcls), 0),
            case al_truthy(xae_is_adt_match_p([[Pat]], Smap)) of
                true -> true;
                false -> xae_recv_match_adt_p(al_cdr(Pcls), Smap)
            end
    end.

%% Checks all parsed recv-match clauses up front for duplicate pattern binders and asymmetric or-patterns.
xae_recv_check_pcls(Pcls, Genv, IsAdt) ->
    case (Pcls =:= nil orelse Pcls =:= []) of
        true -> true;
        false ->
            Npat = xae_norm_top_pat(al_at(al_car(Pcls), 0), IsAdt),
            xae_pat_check_dups(Npat, Genv, #{}),
            xae_pat_check_ors(Npat, Genv),
            xae_recv_check_pcls(al_cdr(Pcls), Genv, IsAdt)
    end.

%% Walks the post-guard stash `cur` against the pre-guard FIFO envelopes `sf` (which end at the peeked envelope
%% `menv`) by envelope identity, returning `(sk-rev tail stolen)`: survivors of the skipped prefix stay tested.
xae_recv_reconcile_prefix(Sf, Cur, Menv, Nsk) ->
    case ((is_list(Cur) andalso Cur =/= []) andalso (not (al_car(Sf) =:= Menv))) of
        true -> case (al_car(Cur) =:= al_car(Sf)) of
            true -> xae_recv_reconcile_prefix(al_cdr(Sf), al_cdr(Cur), Menv, al_cons(al_car(Cur), Nsk));
            false -> xae_recv_reconcile_prefix(al_cdr(Sf), Cur, Menv, Nsk)
        end;
        false -> case ((is_list(Cur) andalso Cur =/= []) andalso (al_car(Cur) =:= Menv)) of
            true -> {values, Nsk, al_cdr(Cur), nil};
            false -> {values, Nsk, Cur, true}
        end
    end.

%% Reconciles the post-guard host stash against the installed `saved` envelope list (O(1) when untouched), so
%% duplicate `eq`/`equal` messages are never confused across nested receives, rebuilds or unwinds.
xae_recv_reconcile(Post, Saved, Menv, SkRev, Q) ->
    case (Post =:= Saved) of
        true -> {values, SkRev, Q, nil};
        false -> xae_recv_reconcile_prefix(Saved, Post, Menv, nil)
    end.

%% Tries recv-match arms and their :when guards against one message (envelope `menv`) using unboxed depth `d`,
%% preserving the host TLS[65480] FIFO envelope stash across guard unwinds and threading genv updates.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_recv_match_first_arm_d(any(), any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xae_recv_match_first_arm_d(Pcls, Msg, Menv, Lenv, Genv, IsAdt, SkRev, Q, Q0ok, D) ->
    case (Pcls =:= nil orelse Pcls =:= []) of
        true -> {values, nil, Genv, SkRev, Q, nil, Q0ok};
        false ->
            Sc = al_car(Pcls),
            Pat = al_at(Sc, 0),
            Hasg = al_at(Sc, 1),
            Guard = al_at(Sc, 2),
            Body = al_at(Sc, 3),
            Res = xae_match_pat(xae_norm_top_pat(Pat, IsAdt), Msg, Lenv, Genv),
            case (Res =:= nil orelse Res =:= []) of
                true -> xae_recv_match_first_arm_d(al_cdr(Pcls), Msg, Menv, Lenv, Genv, IsAdt, SkRev, Q, Q0ok, D);
                false -> {values, Alenv, Ng0} = xae_t18_finish_arm_d(al_cdr(Res), Lenv, Genv, D),
                Mg = case ((xae_genv_hot_redef(Ng0) =:= 0) andalso al_truthy(xae_lenv_has_hot_bi_p(Alenv, Lenv))) of
                    true -> al_put(Ng0, 16, 1);
                    false -> Ng0
                end,
                case (not al_truthy(Hasg)) of
                    true -> {values, al_cons(Alenv, Body), Mg, SkRev, Q, nil, Q0ok};
                    false ->
                        Saved = xae_rev_append(SkRev, al_cons(Menv, Q)),
                        a___xa_recv_stash_put(Saved),
                        {values, Gv, Ng} = xae_eval_nt_d(Guard, Alenv, Mg, D),
                        Post = a___xa_recv_stash_take(),
                        Nq0ok = case (Post =:= Saved) of
                            true -> Q0ok;
                            false -> nil
                        end,
                        {values, Nsk, Nq, Stolen} = xae_recv_reconcile(Post, Saved, Menv, SkRev, Q),
                        case al_truthy(Gv) of
                            true -> {values, al_cons(Alenv, Body), Ng, Nsk, Nq, Stolen, Nq0ok};
                            false -> case al_truthy(Stolen) of
                                true -> {values, nil, Ng, Nsk, Nq, true, Nq0ok};
                                false -> xae_recv_match_first_arm_d(al_cdr(Pcls), Msg, Menv, Lenv, Ng, IsAdt, Nsk, Nq, Nq0ok, D)
                            end
                        end
                end
            end
    end.

%% Scans host TLS[65480] stashed envelopes, then newly arriving mailbox messages (enveloped on arrival), with depth
%% `d`, reusing the untouched incoming stash list on MPSC matches and keeping FIFO order across guard unwinds.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_recv_match_loop_d(any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xae_recv_match_loop_d(Pcls, IsAdt, Deadline, Q, SkRev, Q0st, HasAfter, Abody, Lenv, Genv, D) ->
    Q0 = al_car(Q0st),
    Q0ok = al_cdr(Q0st),
    case (is_list(Q) andalso Q =/= []) of
        true ->
            Menv = al_car(Q),
            Msg = al_car(Menv),
            Nq = al_cdr(Q),
            {values, Hit, Ng, Nsk, Nq2, Stolen, Nq0ok} = xae_recv_match_first_arm_d(Pcls, Msg, Menv, Lenv, Genv, IsAdt, SkRev, Nq, Q0ok, D),
            case al_truthy(Hit) of
                true ->
                    a___xa_recv_stash_put(xae_rev_append(Nsk, Nq2)),
                    case al_null(al_cdr(Hit)) of
                        true -> {values, nil, Ng};
                        false -> xae_eval_seq_d(al_cdr(Hit), al_car(Hit), Ng, D)
                    end;
                false ->
                    Nq0st = case (Nq0ok =:= Q0ok) of
                        true -> Q0st;
                        false -> al_cons(Q0, Nq0ok)
                    end,
                    xae_recv_match_loop_d(
                        Pcls,
                        IsAdt,
                        Deadline,
                        Nq2,
                        case al_truthy(Stolen) of
                            true -> Nsk;
                            false -> al_cons(Menv, Nsk)
                        end,
                        Nq0st,
                        HasAfter,
                        Abody,
                        Lenv,
                        Ng,
                        D
                    )
            end;
        false ->
            {values, Got, Ng1} = xae_recv_mbox_until(Deadline, Genv),
            case (Got =:= nil orelse Got =:= []) of
                true ->
                    a___xa_recv_stash_put(
                        case al_truthy(Q0ok) of
                            true -> Q0;
                            false -> case (SkRev =:= nil orelse SkRev =:= []) of
                                true -> nil;
                                false -> lists:reverse(SkRev)
                            end
                        end
                    ),
                    case (Abody =:= nil orelse Abody =:= []) of
                        true -> {values, nil, Ng1};
                        false -> xae_eval_seq_d(Abody, Lenv, Ng1, D)
                    end;
                false ->
                    Msg_1 = al_cdr(Got),
                    Menv_1 = [Msg_1],
                    {values, Hit_1, Ng2, Nsk_1, Nq2_1, Stolen_1, Nq0ok_1} = xae_recv_match_first_arm_d(Pcls, Msg_1, Menv_1, Lenv, Ng1, IsAdt, SkRev, nil, Q0ok, D),
                    case al_truthy(Hit_1) of
                        true ->
                            a___xa_recv_stash_put(
                                case al_truthy(Nq0ok_1) of
                                    true -> Q0;
                                    false -> xae_rev_append(Nsk_1, Nq2_1)
                                end
                            ),
                            case al_null(al_cdr(Hit_1)) of
                                true -> {values, nil, Ng2};
                                false -> xae_eval_seq_d(al_cdr(Hit_1), al_car(Hit_1), Ng2, D)
                            end;
                        false ->
                            Nq0st_1 = case (Q0ok =:= nil orelse Q0ok =:= []) of
                                true -> Q0st;
                                false -> [Q0]
                            end,
                            xae_recv_match_loop_d(
                                Pcls,
                                IsAdt,
                                Deadline,
                                Nq2_1,
                                case al_truthy(Stolen_1) of
                                    true -> Nsk_1;
                                    false -> al_cons(Menv_1, Nsk_1)
                                end,
                                Nq0st_1,
                                HasAfter,
                                Abody,
                                Lenv,
                                Ng2,
                                D
                            )
                    end
            end
    end.

%% Evaluates selective actor receive (recv-match ...) with explicit depth `d`, host TLS[65480] stash
%% preservation across unwinds, fixnum :after timeout parity, and TCO for arm bodies.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_recv_match_d(any(), any(), any(), integer()) -> any().
xae_eval_recv_match_d(Clauses, Lenv, Genv, D) ->
    Parsed = xae_parse_recv_clauses_loop(Clauses, nil, nil, nil),
    Pcls = al_at(Parsed, 0),
    HasAfter = al_at(Parsed, 1),
    Aspec = al_at(Parsed, 2),
    IsAdt = xae_recv_match_adt_p(Pcls, xae_genv_structs(Genv)),
    xae_recv_check_pcls(Pcls, Genv, IsAdt),
    {values, Ams, Ng1} = case al_truthy(HasAfter) of
        true ->
            {values, Av, Ng0} = xae_eval_nt_d(al_car(Aspec), Lenv, Genv, D),
            Iv = xae_expect_int(Av, "recv-match :after"),
            case al_truthy(xae_fix61p(Iv)) of
                true -> {values, Iv, Ng0};
                false -> xae_raise("Expected integer")
            end;
        false -> {values, -1, Genv}
    end,
    Deadline = case (not al_truthy(HasAfter)) of
        true -> -1;
        false -> case (Ams =< 0) of
            true -> 0;
            false -> Cms = case (Ams > 1000000000) of
                true -> 1000000000;
                false -> Ams
            end,
            (sys_time_ns() + (Cms * 1000000))
        end
    end,
    Abody = case al_truthy(HasAfter) of
        true -> al_cdr(Aspec);
        false -> nil
    end,
    Q = a___xa_recv_stash_take(),
    xae_recv_match_loop_d(
        Pcls,
        IsAdt,
        Deadline,
        Q,
        nil,
        al_cons(Q, true),
        HasAfter,
        Abody,
        Lenv,
        Ng1,
        D
    ).

%% Recognizes unshadowable control/effectful builtins that module macro templates shield via __xa_b_* aliases.
% -spec xae_mtp_shielded_bi_p(string()) -> boolean().
xae_mtp_shielded_bi_p(Nm) ->
    ((string_find(Nm, "|", 0) < 0) andalso
        (string_find(
            "|error|xa-try|read-file|mmap-file|write-file|append-file|bytes-write-file|sys-exec|proc-spawn|proc-write|proc-read-line|proc-wait|print|print-err|write-stdout|read-line|cli-args|sys-argv|sys-time-ns|sys-wall-seconds|sys-stat|sys-readdir|sys-lstat|sys-readlink|sys-getcwd|sys-mkdir|sys-rename|sys-unlink|make-pid|node-listen|node-connect|unix-listen|unix-accept|unix-connect|unix-read-line|unix-read-line-bounded|unix-write|unix-write-bounded|unix-close|spawn|self|send|recv|recv-timeout|monitor|pmap|xa-write-elf-raw|xa-jit-call|xa-jit-sandbox|xa-jit-sandbox-stats|xa-jit-sandbox-isolated|",
            ("|" ++ (Nm ++ "|")),
            0
        ) >= 0)).

%% Extracts the canonical builtin name from a shielded __xa_b_* alias string, or nil when not a shielded alias.
% -spec xae_shielded_bi_alias_name(string()) -> any().
xae_shielded_bi_alias_name(S) ->
    case ((al_len(S) > 7) andalso (al_at(S, 0) =:= 95) andalso (al_at(S, 1) =:= 95)) of
        true ->
            Low = string:lowercase(S),
            case (al_sub(Low, 0, 7) =:= "__xa_b_") of
                true ->
                    Bn = al_sub(Low, 7, al_len(Low)),
                    case al_truthy(xae_mtp_shielded_bi_p(Bn)) of
                        true -> Bn;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Standard symbol-head function call path (used when a hot builtin is shadowed, redefined, or called with non-fast arity).
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_call_slow(any(), any(), any(), any(), integer()) -> any().
xae_eval_call_slow(Hd, Args, Lenv, Genv, D) ->
    S = al_str(Hd),
    Bn = case ((al_len(S) > 7) andalso (al_at(S, 0) =:= 95) andalso (al_at(S, 1) =:= 95)) of
        true -> xae_shielded_bi_alias_name(S);
        false -> nil
    end,
    case al_truthy(Bn) of
        true ->
            case ((not (Bn =:= "error")) andalso al_truthy(xae_genv_pure_p(Genv))) of
                true -> xae_raise(("Undefined variable: " ++ S));
                false ->
                    {values, ArgVals, Ng1} = xae_eval_args_d(Args, Lenv, Genv, D),
                    xae_dispatch_builtin_d(al_sym(Bn), ArgVals, Ng1, D)
            end;
        false -> xae_call_fn_direct_d(xae_env_lookup(Hd, Lenv, Genv), Args, Lenv, Genv, D)
    end.

%% Inline check that no hot builtin has been globally redefined or lexically shadowed (slot 16 == 0).
% @macro
xae_hot_unshadowed_p(Genv) ->
    ['fx=', [at, Genv, 16], 0].

%% Evaluates a single hot operand once, using the caller's binder only inside the fast expression.
% @macro
xae_hot_unary(Ctx, Arg, Expr) ->
    Args = al_nth(1, Ctx),
    Lenv = al_nth(2, Ctx),
    Genv = al_nth(3, Ctx),
    Depth = al_nth(4, Ctx),
    ['if', ['and', [pairp, Args], [null, [cdr, Args]], ['fx=', [at, Genv, 16], 0]], [bind, [Arg, 'ng#'], ['xae-eval-nt-d', [car, Args], Lenv, Genv, Depth], [values, Expr, 'ng#']], (['xae-eval-call-slow'] ++ Ctx)].

%% Binds two operands after shape validation, preserving operand order and the resulting environment.
% @macro
xae_bind_evaluated_pair(Ctx, Names, Body) ->
    Args = al_nth(1, Ctx),
    Lenv = al_nth(2, Ctx),
    Genv = al_nth(3, Ctx),
    Depth = al_nth(4, Ctx),
    [bind, [al_car(Names), 'ng#'], ['xae-eval-nt-d', [car, Args], Lenv, Genv, Depth], [bind, [al_car(al_cdr(Names)), al_nth(2, Names)], ['xae-eval-nt-d', [cadr, Args], Lenv, 'ng#', Depth], Body]].

%% Chooses direct evaluation only for an unshadowed builtin with exactly two operands.
% @macro
xae_hot_binary(Ctx, Names, Body) ->
    Args = al_nth(1, Ctx),
    Genv = al_nth(3, Ctx),
    ['if', ['and', [pairp, Args], [pairp, [cdr, Args]], [null, [cddr, Args]], ['fx=', [at, Genv, 16], 0]], ['xae-bind-evaluated-pair', Ctx, Names, Body], (['xae-eval-call-slow'] ++ Ctx)].

%% Keeps native numeric fast paths specialized and falls back to the original handler for type errors.
% @macro
xae_hot_binop(Ctx, Op, Kind, Fallback) ->
    A = 'lhs#',
    B = 'rhs#',
    G = 'ng#',
    Guard = case Kind of
        int -> ['and', [numberp, A], [numberp, B]];
        float -> ['and', [f64p, A], [f64p, B]];
        fix -> ['and', [fixnump, A], [fixnump, B]];
        _ -> error("xae-hot-binop: unknown operand kind")
    end,
    ['xae-hot-binary', Ctx, [A, B, G], ['if', Guard, [values, [Op, A, B], G], [values, [Fallback, [list, A, B], G], G]]].

%% Recognizes an explicit return annotation without consuming or normalizing its syntax.
% local
% -spec xae_return_arrow_p(any()) -> boolean().
xae_return_arrow_p(Forms) ->
    ((is_list(Forms) andalso Forms =/= []) andalso
        is_atom(al_car(Forms)) andalso
        (string:lowercase(al_str(al_car(Forms))) =:= "->")).

%% Reads the type after an arrow while preserving the caller's missing-body diagnostic.
% local
% -spec xae_return_type_with_body(any(), string()) -> any().
xae_return_type_with_body(Forms, Who) ->
    case (al_pairp(al_cdr(Forms)) andalso al_pairp(al_cdr(al_cdr(Forms)))) of
        true -> al_car(al_cdr(Forms));
        false -> xae_raise((Who ++ " -> requires return type and body"))
    end.

%% Builds a closure from a lambda, validating its parameter and return annotations in the lexical type scope.
% local
xae_eval_lambda_form(Args, Lenv, Genv) ->
    case ((not (is_list(Args) andalso Args =/= [])) orelse (not al_pairp(al_cdr(Args)))) of
        true -> xae_raise("lambda requires params and body");
        false ->
            Smap = xae_genv_structs(Genv),
            Tsent = xae_lenv_find('__xa_tscope', Lenv),
            Tpset = case (Tsent =:= nil orelse Tsent =:= []) of
                true -> #{};
                false -> al_car(al_cdr(Tsent))
            end,
            Effset = case (Tsent =:= nil orelse Tsent =:= []) of
                true -> #{};
                false -> al_cdr(al_cdr(Tsent))
            end,
            Pinfo = xae_parse_lambda_params_rest(al_car(Args), "lambda", Smap, Tpset, Effset),
            Params = al_car(Pinfo),
            RestIdx = al_cdr(Pinfo),
            After = al_cdr(Args),
            HasRet = xae_return_arrow_p(After),
            Rawret = case al_truthy(HasRet) of
                true -> xae_return_type_with_body(After, "lambda");
                false -> nil
            end,
            Rr = case al_truthy(HasRet) of
                true -> xae_t12e_split_lam_ret(Rawret, Smap, Tpset);
                false -> [nil]
            end,
            _Rchk = case al_truthy(HasRet) of
                true -> xae_validate_ret_type_nobang(al_car(Rr), Smap, Tpset, Effset);
                false -> true
            end,
            _Mvchk = case al_truthy(HasRet) of
                true -> xae_check_ret_values_arity(al_car(Rr), Smap, Tpset);
                false -> true
            end,
            Body0 = case al_truthy(HasRet) of
                true -> al_cdr(al_cdr(After));
                false -> After
            end,
            Body = xae_t12e_wrap_lam_body(al_car(Args), al_cdr(Rr), Body0, Smap, Tpset),
            Ptypes = xae_opt_pts(xae_params_ptypes(al_car(Args), Tpset, Smap)),
            Rt = case al_truthy(HasRet) of
                true -> xae_lam_ret_marker(al_car(Rr), Tpset, Smap);
                false -> nil
            end,
            {values, xae_make_lam_clo(Params, Body, Lenv, Genv, Ptypes, Rt, RestIdx), Genv}
    end.

%% Defines a global function with its validated signature, contracts, and trait constraints.
% local
xae_eval_def_form(Args, Lenv, Genv) ->
    case ((not (is_list(Args) andalso Args =/= [])) orelse
        (not al_pairp(al_cdr(Args))) orelse
        (not al_pairp(al_cdr(al_cdr(Args))))) of
        true -> xae_raise("defun requires name, params, and body");
        false ->
            Hinfo = xae_parse_fn_hdr(al_car(Args)),
            Fname = al_at(Hinfo, 0),
            _Reserved = xae_chk_reserved_name(Fname),
            Smap = xae_genv_structs(Genv),
            _Trm = xae_chk_not_trait_method(Fname, Smap),
            Cns = al_at(Hinfo, 5),
            Wcons = al_vec_get_or(Hinfo, 6, nil),
            _Sh = xae_t18b_chk_hdr_shorthand(al_car(Args), al_str(Fname), Smap),
            _Cns = xae_validate_constraints(Cns, al_str(Fname), Smap),
            _Wcns = xae_t18b_validate_where_cons(Wcons, al_str(Fname), al_at(Hinfo, 2), al_at(Hinfo, 4), Smap),
            Tpset = case al_pairp(al_car(Args)) of
                true -> al_at(Hinfo, 2);
                false -> xae_implicit_tpset(Smap)
            end,
            Effset = al_at(Hinfo, 4),
            Pinfo = xae_parse_params_with_reqs(al_car(al_cdr(Args)), "defun", Smap, Tpset, Effset),
            Params = al_at(Pinfo, 0),
            Preqs = al_at(Pinfo, 1),
            RestIdx = al_at(Pinfo, 2),
            After = al_cdr(al_cdr(Args)),
            HasRet = xae_return_arrow_p(After),
            Rawret = case al_truthy(HasRet) of
                true -> xae_return_type_with_body(After, "defun");
                false -> nil
            end,
            Rpair = case al_truthy(HasRet) of
                true -> xae_split_ret_refinement(Rawret, Smap, Tpset);
                false -> [nil]
            end,
            _Retchk = case al_truthy(HasRet) of
                true -> xae_validate_and_expand_ret_type(al_car(Rpair), Smap, Tpset, Effset);
                false -> true
            end,
            Rpred = al_cdr(Rpair),
            After1 = case al_truthy(HasRet) of
                true -> al_cdr(al_cdr(After));
                false -> After
            end,
            Rem = xae_split_defun_cap(After1, Effset),
            Cinfo = xae_split_contracts_loop(Rem, nil, nil, nil),
            Reqs = (Preqs ++ al_at(Cinfo, 0)),
            Ens0 = al_at(Cinfo, 1),
            Ens = case (Rpred =:= nil orelse Rpred =:= []) of
                true -> Ens0;
                false -> al_cons(Rpred, Ens0)
            end,
            Decs = al_at(Cinfo, 2),
            Body = al_at(Cinfo, 3),
            _Bchk = xae_validate_exprs_types(Body, Smap, Tpset, Effset),
            _Qchk = xae_validate_exprs_types(Reqs, Smap, Tpset, Effset),
            _Echk = xae_validate_exprs_types(Ens, Smap, Tpset, Effset),
            _Dchk = xae_validate_exprs_types(Decs, Smap, Tpset, Effset),
            _Tcall = case (Wcons =:= nil orelse Wcons =:= []) of
                true -> xae_tcall_chk_body(Body, al_car(al_cdr(Args)), Tpset, Cns, Smap);
                false ->
                    xae_t15_chk_def_hdr_and_body(
                        al_str(Fname),
                        al_at(Hinfo, 1),
                        Cns,
                        Wcons,
                        al_car(al_cdr(Args)),
                        HasRet,
                        al_car(Rpair),
                        Body,
                        Smap
                    )
            end,
            Cbody = xae_tcon_wrap_body(Body, xae_tcon_spec(Cns, al_car(al_cdr(Args)), nil)),
            Clenv = case ((not (al_len(Tpset) =:= 0)) orelse (not (al_len(Effset) =:= 0))) of
                true -> al_cons(['__xa_tscope' | al_cons(Tpset, Effset)], Lenv);
                false -> Lenv
            end,
            Ptypes = xae_opt_pts(xae_params_ptypes(al_car(al_cdr(Args)), Tpset, Smap)),
            Rt = case al_truthy(HasRet) of
                true -> xae_ret_marker(al_car(Rpair), Tpset, Smap);
                false -> nil
            end,
            _Vlinchk = xae_t21_chk_sig_anchors(Ptypes, Rt),
            Clo = xae_make_clo_trc(
                Params,
                Cbody,
                Clenv,
                Genv,
                al_str(Fname),
                Reqs,
                Ens,
                Decs,
                Ptypes,
                Rt,
                RestIdx,
                xae_caps_of_def(
                    After1,
                    Effset,
                    al_at(Hinfo, 3),
                    case HasRet of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xae_caps_typed_params_p(al_car(al_cdr(Args)))
                    end,
                    al_car(al_cdr(Args)),
                    Wcons
                )
            ),
            Ng0 = xae_env_define_global(Fname, Clo, Genv),
            Ng = xae_xat_register_def(
                Fname,
                Cns,
                al_car(al_cdr(Args)),
                Tpset,
                HasRet,
                al_car(Rpair),
                Reqs,
                Ens,
                Decs,
                Body,
                Ng0
            ),
            {values, Fname, Ng}
    end.

%% Recognizes a plain untyped let binding with exactly one initializer.
% @macro
xae_simple_let_binding_p(Binding) ->
    ['let', [['b#', Binding]], ['and', [pairp, 'b#'], [symbolp, [car, 'b#']], [pairp, [cdr, 'b#']], [null, [cddr, 'b#']]]].

%% Read a string byte directly when eligible; otherwise keep the builtin diagnostics.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_hot_byte_d(any(), any(), any(), any(), integer()) -> any().
xae_eval_hot_byte_d(Hd, Args, Lenv, Genv, D) ->
    xae_hot_binary(
        Hd(Args, Lenv, Genv, D),
        a(b, ng),
        case (is_list(a) andalso is_number(b) andalso (b >= 0) andalso (b < al_len(a))) of
            true -> {values, al_at(a, b), ng};
            false -> {values, xae_b_byte([a, b], ng), ng}
        end
    ).

%% Evaluate only the selected if branch, preserving its tail position.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_if_d(any(), any(), any(), integer()) -> any().
xae_eval_if_d(Args, Lenv, Genv, D) ->
    case ((not (is_list(Args) andalso Args =/= [])) orelse
        (not al_pairp(al_cdr(Args))) orelse
        (al_pairp(al_cdr(al_cdr(Args))) andalso (not al_null(al_cdr(al_cdr(al_cdr(Args))))))) of
        true -> xae_raise("Malformed if");
        false ->
            {values, Cv, Ng1} = xae_eval_nt_d(al_car(Args), Lenv, Genv, D),
            case al_truthy(Cv) of
                true -> xae_eval_raw_d(al_car(al_cdr(Args)), Lenv, Ng1, D);
                false ->
                    Rest2 = al_cdr(al_cdr(Args)),
                    case (is_list(Rest2) andalso Rest2 =/= []) of
                        true -> xae_eval_raw_d(al_car(Rest2), Lenv, Ng1, D);
                        false -> {values, nil, Ng1}
                    end
            end
    end.

%% Fast-path unshadowed two- and three-argument addition in evaluation order.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_hot_add_d(any(), any(), any(), any(), integer()) -> any().
xae_eval_hot_add_d(Hd, Args, Lenv, Genv, D) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_truthy(xae_hot_unshadowed_p(Genv))) of
        true ->
            R2 = al_cdr(al_cdr(Args)),
            case (R2 =:= nil orelse R2 =:= []) of
                true -> xae_bind_evaluated_pair(
                    Hd(Args, Lenv, Genv, D),
                    a(b, ng),
                    case (is_number(a) andalso is_number(b)) of
                        true -> {values, (a + b), ng};
                        false -> {values, xae_b_add([a, b], ng), ng}
                    end
                );
                false -> case ((is_list(R2) andalso R2 =/= []) andalso al_null(al_cdr(R2))) of
                    true -> xae_bind_evaluated_pair(
                        Hd(Args, Lenv, Genv, D),
                        a(b, ng),
                        begin
                            {values, C, Ng3} = xae_eval_nt_d(al_car(R2), Lenv, ng, D),
                            case (is_number(a) andalso is_number(b) andalso is_number(C)) of
                                true -> {values, ((a + b) + C), Ng3};
                                false -> {values, xae_b_add([a, b, C], Ng3), Ng3}
                            end
                        end
                    );
                    false -> xae_eval_call_slow(Hd, Args, Lenv, Genv, D)
                end
            end;
        false -> xae_eval_call_slow(Hd, Args, Lenv, Genv, D)
    end.

%% Fast-path numeric modulo without bypassing type or zero-divisor errors.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_hot_mod_d(any(), any(), any(), any(), integer()) -> any().
xae_eval_hot_mod_d(Hd, Args, Lenv, Genv, D) ->
    xae_hot_binary(
        Hd(Args, Lenv, Genv, D),
        a(b, ng),
        case (is_number(a) andalso is_number(b) andalso (not (b == 0))) of
            true -> {values, al_mod(a, b), ng};
            false -> {values, xae_b_mod([a, b], ng), ng}
        end
    ).

%% Walk a list directly for eligible fixnum indices, retaining the general fallback.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_hot_nth_d(any(), any(), any(), any(), integer()) -> any().
xae_eval_hot_nth_d(Hd, Args, Lenv, Genv, D) ->
    xae_hot_binary(
        Hd(Args, Lenv, Genv, D),
        idx(lst, ng),
        case (is_number(idx) andalso al_truthy(xae_fix61p(idx))) of
            true ->
                {values, case (idx < 0) of
            true -> nil;
            false -> xae_nth_walk(idx, lst)
        end, ng};
            false -> {values, xae_b_nth([idx, lst], ng), ng}
        end
    ).

%% Compare common scalar values directly and respect the current map representation.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_hot_equal_d(any(), any(), any(), any(), integer()) -> any().
xae_eval_hot_equal_d(Hd, Args, Lenv, Genv, D) ->
    xae_hot_binary(
        Hd(Args, Lenv, Genv, D),
        a(b, ng),
        case (is_number(a) andalso is_number(b)) of
            true -> {values, (a == b), ng};
            false -> case ((a =:= b) andalso ((a =:= nil orelse a =:= []) orelse is_atom(a) orelse is_list(a))) of
                true -> {values, true, ng};
                false -> {values, xae_equal_mode(a, b, xae_genv_plain_maps_p(ng)), ng}
            end
        end
    ).

%% Use the plain-map lookup fast path only for eligible maps and environments.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_hot_map_get_d(any(), any(), any(), any(), integer()) -> any().
xae_eval_hot_map_get_d(Hd, Args, Lenv, Genv, D) ->
    xae_hot_binary(
        Hd(Args, Lenv, Genv, D),
        m(k, ng),
        case (is_map(m) andalso
            (not al_truthy(xae_nan_map_p(m))) andalso
            al_truthy(xae_genv_plain_maps_p(ng))) of
            true -> {values, al_map_get_or(m, k, nil), ng};
            false -> {values, xae_map_get_mode(m, k, ng), ng}
        end
    ).

%% Use the plain-map update fast path without changing operand order or fallback.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_hot_map_put_d(any(), any(), any(), any(), integer()) -> any().
xae_eval_hot_map_put_d(Hd, Args, Lenv, Genv, D) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_pairp(al_cdr(al_cdr(Args))) andalso
        al_null(al_cdr(al_cdr(al_cdr(Args)))) andalso
        al_truthy(xae_hot_unshadowed_p(Genv))) of
        true ->
            {values, M, Ng1} = xae_eval_nt_d(al_car(Args), Lenv, Genv, D),
            {values, K, Ng2} = xae_eval_nt_d(al_car(al_cdr(Args)), Lenv, Ng1, D),
            {values, V, Ng3} = xae_eval_nt_d(al_car(al_cdr(al_cdr(Args))), Lenv, Ng2, D),
            case (is_map(M) andalso
                (not al_truthy(xae_nan_map_p(M))) andalso
                al_truthy(xae_genv_plain_maps_p(Ng3)) andalso
                (is_list(K) orelse is_atom(K) orelse is_number(K)) andalso
                (is_number(V) orelse is_list(V) orelse is_atom(V) orelse (V =:= nil orelse V =:= []))) of
                true -> {values, al_put(M, K, V), Ng3};
                false -> {values, xae_b_map_put([M, K, V], Ng3), Ng3}
            end;
        false -> xae_eval_call_slow(Hd, Args, Lenv, Genv, D)
    end.

%% Tail-call an evaluated callable directly when funcall is unshadowed.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_hot_funcall_d(any(), any(), any(), any(), integer()) -> any().
xae_eval_hot_funcall_d(Hd, Args, Lenv, Genv, D) ->
    case ((is_list(Args) andalso Args =/= []) andalso al_truthy(xae_hot_unshadowed_p(Genv))) of
        true ->
            {values, Fn, Ng1} = xae_eval_nt_d(al_car(Args), Lenv, Genv, D),
            xae_call_fn_direct_d(Fn, al_cdr(Args), Lenv, Ng1, D);
        false -> xae_eval_call_slow(Hd, Args, Lenv, Genv, D)
    end.

%% Tail-apply a callable after validating and flattening the evaluated arguments.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_hot_apply_d(any(), any(), any(), any(), integer()) -> any().
xae_eval_hot_apply_d(Hd, Args, Lenv, Genv, D) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_truthy(xae_hot_unshadowed_p(Genv))) of
        true ->
            {values, Fn, Ng1} = xae_eval_nt_d(al_car(Args), Lenv, Genv, D),
            case al_null(al_cdr(al_cdr(Args))) of
                true ->
                    {values, LastL, Ng2} = xae_eval_nt_d(al_car(al_cdr(Args)), Lenv, Ng1, D),
                    _Tot = xae_walk_apply_tail(LastL, 0, Fn),
                    xae_apply_tail_d(Fn, LastL, Ng2, D);
                false ->
                    {values, RestVals, Ng2_1} = xae_eval_args_d(al_cdr(Args), Lenv, Ng1, D),
                    xae_apply_tail_d(Fn, xae_flatten_apply_args(Fn, RestVals, nil, 0), Ng2_1, D)
            end;
        false -> xae_eval_call_slow(Hd, Args, Lenv, Genv, D)
    end.

%% Reject execution of opaque static C callbacks in the interpreter.
% local
xae_eval_ffi_callback(Args) ->
    xae_raise(
        ("FFI error: cannot execute ffi-callback '" ++ case ((is_list(Args) andalso Args =/= []) andalso is_atom(al_car(Args))) of
            true -> al_str(al_car(Args));
            false -> "?"
        end ++ "' in alien-eval interpreter (static C callbacks are an opaque !ffi effect; compile with --out-obj)")
    ).

%% Fast-path one or two simple parallel bindings, keeping the body in tail position.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_let_d(any(), any(), any(), integer()) -> any().
xae_eval_let_d(Args, Lenv, Genv, D) ->
    case ((not (is_list(Args) andalso Args =/= [])) orelse (not al_pairp(al_cdr(Args)))) of
        true -> xae_raise("Malformed let");
        false ->
            Bnds = al_car(Args),
            case ((is_list(Bnds) andalso Bnds =/= []) andalso
                al_null(al_cdr(Bnds)) andalso
                al_truthy(xae_simple_let_binding_p(al_car(Bnds)))) of
                true -> B = al_car(Bnds),
                V1 = al_car(B),
                {values, Val1, Ng1} = xae_eval_nt_d(al_car(al_cdr(B)), Lenv, Genv, D),
                xae_eval_seq_d(al_cdr(Args), al_cons(al_cons(V1, Val1), Lenv), xae_genv_mark_hot_if(V1, Ng1), D);
                false -> case ((is_list(Bnds) andalso Bnds =/= []) andalso
                    al_pairp(al_cdr(Bnds)) andalso
                    al_null(al_cdr(al_cdr(Bnds))) andalso
                    al_truthy(xae_simple_let_binding_p(al_car(Bnds))) andalso
                    al_truthy(xae_simple_let_binding_p(al_car(al_cdr(Bnds)))) andalso
                    (not (al_car(al_car(Bnds)) =:= al_car(al_car(al_cdr(Bnds))))) andalso
                    (not (string:lowercase(al_str(al_car(al_car(Bnds)))) =:= string:lowercase(al_str(al_car(al_car(al_cdr(Bnds)))))))) of
                    true -> B1 = al_car(Bnds),
                    V1_1 = al_car(B1),
                    B2 = al_car(al_cdr(Bnds)),
                    V2 = al_car(B2),
                    {values, Val1_1, Ng1_1} = xae_eval_nt_d(al_car(al_cdr(B1)), Lenv, Genv, D),
                    {values, Val2, Ng2} = xae_eval_nt_d(al_car(al_cdr(B2)), Lenv, Ng1_1, D),
                    Ng3 = xae_genv_mark_hot_if(V2, xae_genv_mark_hot_if(V1_1, Ng2)),
                    xae_eval_seq_d(al_cdr(Args), [al_cons(V2, Val2) | al_cons(al_cons(V1_1, Val1_1), Lenv)], Ng3, D);
                    false -> {values, BodyEnv, Ng1_2} = xae_eval_let_bnds_d(Bnds, Lenv, Genv, D, Lenv, nil, "let"),
                    xae_eval_seq_d(al_cdr(Args), BodyEnv, Ng1_2, D)
                end
            end
    end.

%% Evaluate the parallel bindings before running their body in tail position.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_par_let_d(any(), any(), any(), integer()) -> any().
xae_eval_par_let_d(Args, Lenv, Genv, D) ->
    case ((not (is_list(Args) andalso Args =/= [])) orelse (not al_pairp(al_cdr(Args)))) of
        true -> xae_raise("Malformed par-let");
        false ->
            {values, BodyEnv, Ng1} = xae_eval_par_let_bnds_d(al_car(Args), Lenv, Genv, D),
            xae_eval_seq_d(al_cdr(Args), BodyEnv, Ng1, D)
    end.

%% Package evaluated arguments as zero, one, or multiple values.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_values_d(any(), any(), any(), integer()) -> any().
xae_eval_values_d(Args, Lenv, Genv, D) ->
    {values, Vals, Ng1} = xae_eval_args_d(Args, Lenv, Genv, D),
    case (Vals =:= nil orelse Vals =:= []) of
        true -> {values, nil, Ng1};
        false -> case al_null(al_cdr(Vals)) of
            true -> {values, al_car(Vals), Ng1};
            false -> {values, al_cons('xae-mv-sentinel', Vals), Ng1}
        end
    end.

%% Unpack the producer values and tail-evaluate the body with typed bindings in scope.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_bind_d(any(), any(), any(), any(), integer()) -> any().
xae_eval_bind_d(Hd, Args, Lenv, Genv, D) ->
    case ((not (is_list(Args) andalso Args =/= [])) orelse
        (not al_pairp(al_cdr(Args))) orelse
        (not al_pairp(al_cdr(al_cdr(Args))))) of
        true -> xae_raise("mv-let requires vars, producer, and body");
        false ->
            Smap = xae_genv_structs(Genv),
            Tsent = xae_lenv_find('__xa_tscope', Lenv),
            Tpset = case (Tsent =:= nil orelse Tsent =:= []) of
                true -> #{};
                false -> al_car(al_cdr(Tsent))
            end,
            Effset = case (Tsent =:= nil orelse Tsent =:= []) of
                true -> #{};
                false -> al_cdr(al_cdr(Tsent))
            end,
            Vars = xae_parse_lambda_bind_params(al_car(Args), string:lowercase(al_str(Hd)), Smap, Tpset, Effset),
            ProdE = al_car(al_cdr(Args)),
            Body = al_cdr(al_cdr(Args)),
            {values, Prod, Ng1} = xae_eval_nt_raw_d(ProdE, Lenv, Genv, D),
            Mvals = case al_truthy(xae_mvp(Prod)) of
                true -> al_cdr(Prod);
                false -> [Prod]
            end,
            Nlenv = xae_bind_mv_vars(Vars, Mvals, Lenv),
            Ng2 = case ((xae_genv_hot_redef(Ng1) =:= 0) andalso al_truthy(xae_any_hot_bi_p(Vars))) of
                true -> al_put(Ng1, 16, 1);
                false -> Ng1
            end,
            {values, _Ok, Ng3} = xae_t12_check_bind_list(al_car(Args), Nlenv, Ng2, string:lowercase(al_str(Hd))),
            xae_eval_seq_d(Body, Nlenv, Ng3, D)
    end.

%% Evaluate the key once, then dispatch to a matching clause in tail position.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_case_d(any(), any(), any(), integer()) -> any().
xae_eval_case_d(Args, Lenv, Genv, D) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> xae_raise("case requires a key expression");
        false ->
            {values, Kv, Ng1} = xae_eval_nt_d(al_car(Args), Lenv, Genv, D),
            xae_eval_case_clauses_d(Kv, al_cdr(Args), Lenv, Ng1, D)
    end.

%% Extend the environment sequentially before tail-evaluating the body.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_letstar_d(any(), any(), any(), integer()) -> any().
xae_eval_letstar_d(Args, Lenv, Genv, D) ->
    case ((not (is_list(Args) andalso Args =/= [])) orelse (not al_pairp(al_cdr(Args)))) of
        true -> xae_raise("let* requires bindings and body");
        false ->
            {values, Nlenv, Ng1} = xae_eval_letstar_bnds_d(al_car(Args), Lenv, Genv, D),
            xae_eval_seq_d(al_cdr(Args), Nlenv, Ng1, D)
    end.

%% Allocate an evaluator cache identity and capture the deferred expression.
% local
xae_eval_future_form(Args, Lenv, Genv) ->
    case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
        true ->
            Fc = xae_genv_fcache(Genv),
            Fid = al_car(Fc),
            Ng = xae_genv_with_fcache(Genv, al_cons(al_wrap((Fid + 1)), al_cdr(Fc))),
            {values, xae_make_future_id(Fid, xae_make_clo(nil, [al_car(Args)], Lenv, Genv, "<future>")), Ng};
        false -> xae_raise("future expects 1 arg")
    end.

%% Expand quasiquote with synchronized depth and restore the threaded depth afterwards.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_quasiquote_d(any(), any(), any(), integer()) -> any().
xae_eval_quasiquote_d(Args, Lenv, Genv, D) ->
    case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
        true ->
            GSync = xae_sync_depth(Genv, D),
            {values, V, Ng1} = xae_eval_qq(al_car(Args), 0, Lenv, GSync),
            {values, V, xae_unsync_depth(Genv, GSync, Ng1)};
        false -> xae_raise("quasiquote expects 1 arg")
    end.

%% Validate pipeline steps before evaluation and keep the final step in tail position.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_thread_d(any(), any(), any(), integer()) -> any().
xae_eval_thread_d(Args, Lenv, Genv, D) ->
    case ((not (is_list(Args) andalso Args =/= [])) orelse (not al_truthy(xae_proper_list_p(Args)))) of
        true -> xae_raise("Syntax error: ->> requires at least 1 argument");
        false -> case al_null(al_cdr(Args)) of
            true -> xae_eval_raw_d(al_car(Args), Lenv, Genv, D);
            false -> _Chk = xae_thread_validate_steps(al_cdr(Args)),
            {values, V0, Ng1} = xae_eval_nt_d(al_car(Args), Lenv, Genv, D),
            xae_eval_thread_steps_d(al_cdr(Args), V0, Lenv, Ng1, D)
        end
    end.

%% Run the evaluator catch boundary with synchronized depth and restore it on return, together with the capability
%% context (a `return-val` may unwind out of a callee that narrowed it).
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_catch_return_d(any(), any(), any(), integer()) -> any().
xae_eval_catch_return_d(Args, Lenv, Genv, D) ->
    GSync = xae_sync_depth(Genv, D),
    {values, V, Ng1} = xae_eval_catch(Args, Lenv, GSync),
    {values, V, xae_genv_with_caps(xae_unsync_depth(Genv, GSync, Ng1), xae_genv_caps(Genv))}.

%% Declare an extern-c binding whose body reports unsupported foreign execution. Every declaration of one binding must
%% name the same C symbol and parameter and return types (the compiler's `xa-ffi-validate-externs-loop` rule), recorded
%% under `__xae_ffi:<name>`, and may not take a generated newtype helper's name.
% local
xae_eval_extern_c(Args, Genv) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso
        is_atom(al_car(Args)) andalso
        al_pairp(al_cdr(Args)) andalso
        is_list(al_car(al_cdr(Args))))) of
        true -> xae_raise("FFI error: malformed extern-c form; expected (extern-c alien-name \"c_sym\" ((p ty) ...) -> ret)");
        false ->
            Aname = al_car(Args),
            Csym = al_car(al_cdr(Args)),
            _Rsv = xae_chk_reserved_name(Aname),
            _Trm = xae_chk_not_trait_method(Aname, xae_genv_structs(Genv)),
            Key = ("__xae_ffi:" ++ string:lowercase(al_str(Aname))),
            Tl = al_cdr(al_cdr(Args)),
            Sig = [
                Csym,
                case ((is_list(Tl) andalso Tl =/= []) andalso
                    al_pairp(al_cdr(Tl)) andalso
                    al_pairp(al_cdr(al_cdr(Tl)))) of
                    true -> al_nth(2, Tl);
                    false -> nil
                end,
                xae_ffi_param_types(
                    case (is_list(Tl) andalso Tl =/= []) of
                        true -> al_car(Tl);
                        false -> nil
                    end,
                    nil
                )
            ],
            Prev = al_map_get_or(xae_genv_structs(Genv), al_sym(Key), nil),
            _Dup = case ((Prev =:= nil orelse Prev =:= []) orelse (Prev =:= Sig)) of
                true -> true;
                false -> xae_raise(("FFI error: duplicate extern-c binding " ++ al_str(Aname) ++ " with a different C symbol or signature"))
            end,
            _Nth = xae_t21a_chk_extern_name(Aname, xae_genv_structs(Genv)),
            Msg = ("FFI error: cannot execute extern-c function '" ++ al_str(Aname) ++ "' (\"" ++ Csym ++ "\") in alien-eval interpreter (compile with --out-obj)"),
            Clo = xae_make_clo_tr(['_ffi_args'], [[error, Msg]], nil, Genv, al_str(Aname), nil, nil, nil, nil, nil, 0),
            Ng = xae_env_define_global(Aname, Clo, Genv),
            {values, Aname, xae_genv_with_structs(Ng, xae_xat_put(xae_genv_structs(Ng), Key, Sig))}
    end.

%% The types of an extern-c parameter list `((p ty) ...)`, in order (names do not take part in a signature).
xae_ffi_param_types(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_ffi_param_types(
                al_cdr(Ps),
                al_cons(case (al_pairp(al_car(Ps)) andalso al_pairp(al_cdr(al_car(Ps)))) of
                    true -> al_car(al_cdr(al_car(Ps)));
                    false -> al_car(Ps)
                end, Acc)
            )
    end.

%% Validate the export-c shape without executing any foreign code.
% local
xae_eval_export_c(Args, Genv) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso
        is_list(al_car(Args)) andalso
        al_pairp(al_cdr(Args)) andalso
        is_atom(al_car(al_cdr(Args))))) of
        true -> xae_raise("FFI error: malformed export-c form; expected (export-c \"c_sym\" alien-fn ((p ty) ...) -> ret)");
        false -> {values, nil, Genv}
    end.

%% Validate the constrained-generic check against the current environment.
% local
xae_eval_trait_check_form(Args, Lenv, Genv) ->
    xae_tcon_check(
        case ((is_list(Args) andalso Args =/= []) andalso
            al_pairp(al_car(Args)) andalso
            al_pairp(al_cdr(al_car(Args)))) of
            true -> al_car(al_cdr(al_car(Args)));
            false -> nil
        end,
        Lenv,
        Genv
    ),
    {values, true, Genv}.

%% Validate match clauses after evaluating the scrutinee and tail-dispatch to the selected arm.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_match_d(any(), any(), any(), integer()) -> any().
xae_eval_match_d(Args, Lenv, Genv, D) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> xae_raise("match requires a scrutinee expression");
        false ->
            {values, Scrut, Ng1} = xae_eval_nt_d(al_car(Args), Lenv, Genv, D),
            Cls = al_cdr(Args),
            Smap = xae_genv_structs(Ng1),
            Mode = case al_truthy(xae_t18_typed_match_p(Cls, Smap)) of
                true -> typed;
                false -> xae_is_adt_match_p(Cls, Smap)
            end,
            xae_validate_match_clauses(Cls, Ng1, Mode, xae_t18_lenv_tpset(Lenv)),
            xae_eval_match_clauses_d(Scrut, Cls, Lenv, Ng1, Mode, D)
    end.

%% Dispatch internal builtin names after evaluating operands in order.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_internal_builtin_d(any(), any(), any(), any(), integer()) -> any().
xae_eval_internal_builtin_d(Hd, Args, Lenv, Genv, D) ->
    {values, ArgVals, Ng1} = xae_eval_args_d(Args, Lenv, Genv, D),
    S = al_str(Hd),
    xae_dispatch_builtin_d(al_sym(al_sub(S, 8, al_len(S))), ArgVals, Ng1, D).

%% True iff `hd` is neither lexically shadowed in `lenv` nor globally redefined away from its builtin descriptor.
% local
% -spec xae_unshadowed_builtin_p(atom(), any(), any()) -> boolean().
xae_unshadowed_builtin_p(Hd, Lenv, Genv) ->
    case al_null(xae_lenv_find(Hd, Lenv)) of
        true ->
            begin
                G = al_map_get_or(xae_genv_bindings(Genv), Hd, nil),
                case al_truthy(functionp(G)) of
                    true ->
                        begin
                            Desc = G(),
                            ((is_tuple(Desc) andalso element(1, Desc) =:= al_vec) andalso
                                (al_len(Desc) >= 2) andalso
                                (al_at(Desc, 0) =:= 'xae-builtin') andalso
                                (al_at(Desc, 1) =:= Hd))
                        end;
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Mask a literal BigInt shift count only when `hd` still resolves to the unshadowed builtin.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_literal_shift_d(any(), any(), any(), any(), integer()) -> any().
xae_eval_literal_shift_d(Hd, Args, Lenv, Genv, D) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_null(al_cdr(al_cdr(Args))) andalso
        is_number(al_car(al_cdr(Args))) andalso
        (not al_truthy(xae_fix61p(al_car(al_cdr(Args))))) andalso
        al_truthy(xae_unshadowed_builtin_p(Hd, Lenv, Genv))) of
        true -> xae_eval_raw_d([Hd, al_car(Args), al_mod(al_car(al_cdr(Args)), 64)], Lenv, Genv, D);
        false -> xae_eval_call_slow(Hd, Args, Lenv, Genv, D)
    end.

%% Dense integer jump-table dispatch (codes 1..65 from `genv` slot 19) for all secondary hot builtins and special forms.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_special_code_d(integer(), any(), any(), any(), any(), integer()) -> any().
xae_eval_special_code_d(Code, Hd, Args, Lenv, Genv, D) ->
    case Code of
        1 -> xae_eval_hot_byte_d(Hd, Args, Lenv, Genv, D);
        2 -> xae_eval_hot_mod_d(Hd, Args, Lenv, Genv, D);
        3 -> xae_hot_binop(Hd(Args, Lenv, Genv, D), '*', int, 'xae-b-mul');
        4 -> xae_hot_binop(Hd(Args, Lenv, Genv, D), '<', int, 'xae-b-lt');
        5 -> xae_hot_binop(Hd(Args, Lenv, Genv, D), '>', int, 'xae-b-gt');
        6 -> xae_hot_binop(Hd(Args, Lenv, Genv, D), '<=', int, 'xae-b-le');
        7 -> xae_hot_binop(Hd(Args, Lenv, Genv, D), '>=', int, 'xae-b-ge');
        8 -> xae_hot_unary(Hd(Args, Lenv, Genv, D), a, xae_safe_car(xae_safe_cdr(a, "cadr"), "cadr"));
        9 -> xae_hot_unary(Hd(Args, Lenv, Genv, D), a, xae_safe_cdr(xae_safe_cdr(a, "cddr"), "cddr"));
        10 -> xae_eval_hot_nth_d(Hd, Args, Lenv, Genv, D);
        11 -> xae_hot_unary(Hd(Args, Lenv, Genv, D), a, is_number(a));
        12 -> xae_hot_unary(Hd(Args, Lenv, Genv, D), a, is_atom(a));
        13 -> xae_hot_unary(Hd(Args, Lenv, Genv, D), a, (is_list(a) andalso a =/= []));
        14 -> xae_hot_unary(Hd(Args, Lenv, Genv, D), a, is_list(a));
        15 -> xae_eval_hot_equal_d(Hd, Args, Lenv, Genv, D);
        16 -> xae_eval_hot_map_get_d(Hd, Args, Lenv, Genv, D);
        17 -> xae_eval_hot_map_put_d(Hd, Args, Lenv, Genv, D);
        18 -> xae_hot_binop(Hd(Args, Lenv, Genv, D), 'fx*', fix, 'xae-b-fx-mul');
        19 -> case al_truthy(xae_hot_unshadowed_p(Genv)) of
            true -> xae_eval_args_d(Args, Lenv, Genv, D);
            false -> xae_eval_call_slow(Hd, Args, Lenv, Genv, D)
        end;
        20 -> xae_hot_unary(Hd(Args, Lenv, Genv, D), a, (a =:= nil orelse a =:= []));
        21 -> xae_hot_binary(Hd(Args, Lenv, Genv, D), a(b, ng2), {values, (a =:= b), ng2});
        22 -> xae_eval_hot_funcall_d(Hd, Args, Lenv, Genv, D);
        23 -> xae_eval_hot_apply_d(Hd, Args, Lenv, Genv, D);
        24 -> xae_hot_binop(Hd(Args, Lenv, Genv, D), 'f64+', float, 'xae-b-f64-add');
        25 -> xae_hot_binop(Hd(Args, Lenv, Genv, D), 'f64-', float, 'xae-b-f64-sub');
        26 -> xae_hot_binop(Hd(Args, Lenv, Genv, D), 'fx>', fix, 'xae-b-fx-gt');
        27 -> xae_hot_binop(Hd(Args, Lenv, Genv, D), 'fx<=', fix, 'xae-b-fx-le');
        28 -> xae_hot_binop(Hd(Args, Lenv, Genv, D), 'fx>=', fix, 'xae-b-fx-ge');
        29 -> case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
            true -> {values, al_car(Args), Genv};
            false -> xae_raise("quote expects 1 arg")
        end;
        30 -> xae_eval_ffi_callback(Args);
        31 -> xae_eval_par_let_d(Args, Lenv, Genv, D);
        32 -> xae_eval_values_d(Args, Lenv, Genv, D);
        33 -> xae_eval_bind_d(Hd, Args, Lenv, Genv, D);
        34 -> xae_eval_seq_d(Args, Lenv, Genv, D);
        35 -> xae_eval_with_arena_d(Args, Lenv, Genv, D);
        36 -> xae_eval_and_d(Args, Lenv, Genv, D);
        37 -> xae_eval_or_d(Args, Lenv, Genv, D);
        38 -> xae_eval_cond_clauses_d(Args, Lenv, Genv, D);
        39 -> xae_eval_case_d(Args, Lenv, Genv, D);
        40 -> xae_eval_lambda_form(Args, Lenv, Genv);
        41 -> xae_eval_letstar_d(Args, Lenv, Genv, D);
        42 -> xae_eval_future_form(Args, Lenv, Genv);
        43 -> xae_eval_quasiquote_d(Args, Lenv, Genv, D);
        44 -> xae_raise("unquote (,) outside quasiquote");
        45 -> xae_raise("unquote-splicing (,@) outside quasiquote");
        46 -> xae_eval_thread_d(Args, Lenv, Genv, D);
        47 -> xae_raise(("Pure error: Alien is strictly pure; " ++ al_str(Hd) ++ " is not supported"));
        48 -> xae_eval_catch_return_d(Args, Lenv, Genv, D);
        49 -> GSync = xae_sync_depth(Genv, D),
        {values, V, Ng1} = case (is_list(Args) andalso Args =/= []) of
            true -> xae_eval_raw(al_car(Args), Lenv, GSync);
            false -> {values, nil, GSync}
        end,
        case al_truthy(xae_genv_barrier(Ng1)) of
            true -> xae_raise("return-val outside catch-return");
            false -> throw({al_return, al_vec(['xae-ret-sentinel', V, Ng1])})
        end;
        50 -> xae_check_sym_list(Args, "export"),
        {values, nil, Genv};
        51 -> xae_eval_nontop_decl_d(Hd, Args, Lenv, Genv, D);
        52 -> xae_t18b_eval_pack_dyn_d(Args, Lenv, Genv, D);
        53 -> xae_eval_trait_check_form(Args, Lenv, Genv);
        54 -> xae_t12e_eval_ref_all_d(Args, Lenv, Genv, D);
        55 -> xae_t21a_eval_nt_ok_p(Args, Lenv, Genv, D);
        56 -> case (al_truthy(xae_lenv_find(Hd, Lenv)) orelse maps:is_key(Hd, al_at(Genv, 0))) of
            true -> xae_eval_call_slow(Hd, Args, Lenv, Genv, D);
            false -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                true -> xae_raise("newtype: a newtype declaration is only allowed at top level or directly inside a module");
                false -> xae_eval_nontop_decl_d(Hd, Args, Lenv, Genv, D)
            end
        end;
        57 -> xae_eval_match_d(Args, Lenv, Genv, D);
        58 -> xae_eval_recv_match_d(
            Args,
            Lenv,
            case (al_at(Genv, 17) =:= 'plain-maps') of
                true -> al_put(Genv, 17, nil);
                false -> Genv
            end,
            D
        );
        59 -> xae_t18_eval_some_d(string:lowercase(al_str(Hd)), Args, Lenv, Genv, D);
        60 -> xae_t18_eval_ifmatch_d(string:lowercase(al_str(Hd)), Args, Lenv, Genv, D);
        61 -> xae_raise("Module error: module must be at top level");
        62 -> xae_raise("Module error: (import ...) is only allowed at top level or inside (module ...)");
        63 -> {values, al_apply(vec, Args), Genv};
        64 -> xae_eval_internal_builtin_d(Hd, Args, Lenv, Genv, D);
        65 -> xae_eval_literal_shift_d(Hd, Args, Lenv, Genv, D);
        _ -> xae_eval_call_slow(Hd, Args, Lenv, Genv, D)
    end.

%% Dispatches the top 12 hottest forms inline and routes all other symbols in O(1) via `genv` slot 19 jump table.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_special_d(any(), any(), any(), any(), integer()) -> any().
xae_eval_special_d(Hd, Args, Lenv, Genv, D) ->
    case Hd of
        'if' -> xae_eval_if_d(Args, Lenv, Genv, D);
        '=' -> xae_hot_binop(Hd(Args, Lenv, Genv, D), '=', int, 'xae-b-num-eq');
        '-' -> xae_hot_binop(Hd(Args, Lenv, Genv, D), '-', int, 'xae-b-sub');
        '+' -> xae_eval_hot_add_d(Hd, Args, Lenv, Genv, D);
        'let' -> xae_eval_let_d(Args, Lenv, Genv, D);
        'fx+' -> xae_hot_binop(Hd(Args, Lenv, Genv, D), 'fx+', fix, 'xae-b-fx-add');
        'fx-' -> xae_hot_binop(Hd(Args, Lenv, Genv, D), 'fx-', fix, 'xae-b-fx-sub');
        'fx=' -> xae_hot_binop(Hd(Args, Lenv, Genv, D), 'fx=', fix, 'xae-b-fx-eq');
        'fx<' -> xae_hot_binop(Hd(Args, Lenv, Genv, D), 'fx<', fix, 'xae-b-fx-lt');
        'fx<=' -> xae_hot_binop(Hd(Args, Lenv, Genv, D), 'fx<=', fix, 'xae-b-fx-le');
        cons -> xae_hot_binary(Hd(Args, Lenv, Genv, D), a(b, ng2), {values, al_cons(a, b), ng2});
        car -> xae_hot_unary(Hd(Args, Lenv, Genv, D), a, xae_safe_car(a, "car"));
        cdr -> xae_hot_unary(Hd(Args, Lenv, Genv, D), a, xae_safe_cdr(a, "cdr"));
        _ -> Code = al_map_get_or(al_at(Genv, 19), Hd, 0),
        case (Code =:= 0) of
            true -> xae_eval_call_slow(Hd, Args, Lenv, Genv, D);
            false -> xae_eval_special_code_d(Code, Hd, Args, Lenv, Genv, D)
        end
    end.

%% Short-circuiting logical conjunction threading unboxed depth `d` and preserving tail position on the final form.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_and_d(any(), any(), any(), integer()) -> any().
xae_eval_and_d(Args, Lenv, Genv, D) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> {values, true, Genv};
        false -> case al_null(al_cdr(Args)) of
            true -> xae_eval_raw_d(al_car(Args), Lenv, Genv, D);
            false -> {values, V, Ng} = xae_eval_nt_d(al_car(Args), Lenv, Genv, D),
            case (V =:= nil orelse V =:= []) of
                true -> {values, nil, Ng};
                false -> xae_eval_and_d(al_cdr(Args), Lenv, Ng, D)
            end
        end
    end.

%% Short-circuiting logical disjunction threading unboxed depth `d` and preserving tail position on the final form.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_or_d(any(), any(), any(), integer()) -> any().
xae_eval_or_d(Args, Lenv, Genv, D) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> {values, nil, Genv};
        false -> case al_null(al_cdr(Args)) of
            true -> xae_eval_raw_d(al_car(Args), Lenv, Genv, D);
            false -> {values, V, Ng} = xae_eval_nt_d(al_car(Args), Lenv, Genv, D),
            case al_truthy(V) of
                true -> {values, V, Ng};
                false -> xae_eval_or_d(al_cdr(Args), Lenv, Ng, D)
            end
        end
    end.

%% Evaluates cond clauses sequentially with explicit unboxed depth `d` and tail-position body evaluation.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_cond_clauses_d(any(), any(), any(), integer()) -> any().
xae_eval_cond_clauses_d(Cls, Lenv, Genv, D) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> {values, nil, Genv};
        false -> case (is_list(Cls) andalso Cls =/= []) of
            true -> Cl = al_car(Cls),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xae_raise("Empty cond clause");
                false ->
                    Tst = al_car(Cl),
                    Body = al_cdr(Cl),
                    case (is_atom(Tst) andalso al_truthy(xae_cond_default_p(Tst, Lenv, Genv))) of
                        true ->
                            case (Body =:= nil orelse Body =:= []) of
                                true -> {values, true, Genv};
                                false -> xae_eval_seq_d(Body, Lenv, Genv, D)
                            end;
                        false ->
                            {values, Cv, Ng} = xae_eval_nt_d(Tst, Lenv, Genv, D),
                            case al_truthy(Cv) of
                                true ->
                                    case (Body =:= nil orelse Body =:= []) of
                                        true -> {values, Cv, Ng};
                                        false -> xae_eval_seq_d(Body, Lenv, Ng, D)
                                    end;
                                false -> xae_eval_cond_clauses_d(al_cdr(Cls), Lenv, Ng, D)
                            end
                    end
            end;
            false -> xae_raise("Malformed cond clauses")
        end
    end.

%% Converts a parsed vector literal #(e0 ...) into a proper list of elements for AOT-parity case datum lists.
% -spec xae_vec_to_list(list(), integer(), integer(), list(any())) -> list(any()).
xae_vec_to_list(V, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> xae_vec_to_list(V, al_wrap((I + 1)), N, al_cons(al_at(V, I), Acc))
    end.

%% Dispatches case clauses in order with explicit unboxed depth `d` and tail-position body evaluation.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_case_clauses_d(any(), any(), any(), any(), integer()) -> any().
xae_eval_case_clauses_d(Key, Cls, Lenv, Genv, D) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> {values, nil, Genv};
        false -> case (is_list(Cls) andalso Cls =/= []) of
            true -> Cl = al_car(Cls),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xae_raise("Empty or malformed case clause");
                false ->
                    Chd0 = al_car(Cl),
                    Chd = case al_truthy(xae_vecp(Chd0)) of
                        true -> al_cons('__xa_vec_lit', xae_vec_to_list(Chd0, 0, al_len(Chd0), nil));
                        false -> Chd0
                    end,
                    Cbody = al_cdr(Cl),
                    Hit = case ((Chd =:= 'else') orelse (Chd =:= true)) of
                        true -> true;
                        false -> case al_truthy(xae_case_float_key_p(Chd)) of
                            true -> xae_raise("Float literal not allowed as a case key (case keys are symbols, integers and strings; compare floats with f64= in an if)");
                            false -> case (is_list(Chd) andalso Chd =/= []) of
                                true -> xae_case_match_list(Key, xae_case_check_datums(Chd));
                                false -> case (Chd =:= nil orelse Chd =:= []) of
                                    true -> nil;
                                    false -> xae_equal(Key, Chd)
                                end
                            end
                        end
                    end,
                    case al_truthy(Hit) of
                        true ->
                            case (Cbody =:= nil orelse Cbody =:= []) of
                                true -> {values, nil, Genv};
                                false -> xae_eval_seq_d(Cbody, Lenv, Genv, D)
                            end;
                        false -> xae_eval_case_clauses_d(Key, al_cdr(Cls), Lenv, Genv, D)
                    end
            end;
            false -> xae_raise("Malformed case clauses")
        end
    end.

%% Evaluates quasiquoted vector elements at nesting depth, handling ,@ splicing at depth 0.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_eval_qq_vec_loop(V, I, N, Depth, Lenv, Genv, Acc) ->
    case (I >= N) of
        true -> {values, al_apply(vec, lists:reverse(Acc)), Genv};
        false ->
            El = al_at(V, I),
            case ((Depth =:= 0) andalso
                (is_list(El) andalso El =/= []) andalso
                (al_car(El) =:= 'unquote-splicing')) of
                true ->
                    case (not (al_pairp(al_cdr(El)) andalso al_null(al_cdr(al_cdr(El))))) of
                        true -> xae_raise("Malformed unquote-splicing: expects 1 argument");
                        false ->
                            {values, Sp, Ng1} = xae_eval_nt(al_car(al_cdr(El)), Lenv, Genv),
                            xae_check_proper_list(Sp, "unquote-splicing"),
                            xae_eval_qq_vec_loop(V, al_wrap((I + 1)), N, Depth, Lenv, Ng1, (lists:reverse(Sp) ++ Acc))
                    end;
                false ->
                    {values, Ev, Ng1_1} = xae_eval_qq(El, Depth, Lenv, Genv),
                    xae_eval_qq_vec_loop(V, al_wrap((I + 1)), N, Depth, Lenv, Ng1_1, al_cons(Ev, Acc))
            end
    end.

%% Evaluates quasiquoted __xa_vec_lit element list at nesting depth, handling ,@ splicing at depth 0.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_eval_qq_veclit_loop(Xs, Depth, Lenv, Genv, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> {values, al_apply(vec, lists:reverse(Acc)), Genv};
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> xae_raise("Malformed vector literal");
            false -> El = al_car(Xs),
            Rest = al_cdr(Xs),
            case ((Depth =:= 0) andalso
                (is_list(El) andalso El =/= []) andalso
                (al_car(El) =:= 'unquote-splicing')) of
                true ->
                    case (not (al_pairp(al_cdr(El)) andalso al_null(al_cdr(al_cdr(El))))) of
                        true -> xae_raise("Malformed unquote-splicing: expects 1 argument");
                        false ->
                            {values, Sp, Ng1} = xae_eval_nt(al_car(al_cdr(El)), Lenv, Genv),
                            xae_check_proper_list(Sp, "unquote-splicing"),
                            xae_eval_qq_veclit_loop(Rest, Depth, Lenv, Ng1, (lists:reverse(Sp) ++ Acc))
                    end;
                false ->
                    {values, Ev, Ng1_1} = xae_eval_qq(El, Depth, Lenv, Genv),
                    xae_eval_qq_veclit_loop(Rest, Depth, Lenv, Ng1_1, al_cons(Ev, Acc))
            end
        end
    end.

%% Evaluates quasiquote templates tracking nesting depth for nested `, ,, and ,@ forms and vector literals.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_eval_qq(Form, Depth, Lenv, Genv) ->
    case (is_tuple(Form) andalso element(1, Form) =:= al_vec) of
        true -> xae_eval_qq_vec_loop(Form, 0, al_len(Form), Depth, Lenv, Genv, nil);
        false -> case (not (is_list(Form) andalso Form =/= [])) of
            true -> {values, Form, Genv};
            false -> Hd = al_car(Form),
            Tl = al_cdr(Form),
            case (Hd =:= '__xa_vec_lit') of
                true -> xae_eval_qq_veclit_loop(Tl, Depth, Lenv, Genv, nil);
                false -> case (Hd =:= unquote) of
                    true -> case (not ((is_list(Tl) andalso Tl =/= []) andalso al_null(al_cdr(Tl)))) of
                        true -> xae_raise("Malformed unquote: expects 1 argument");
                        false -> case (Depth =:= 0) of
                            true -> xae_eval_nt(al_car(Tl), Lenv, Genv);
                            false -> {values, V, Ng} = xae_eval_qq(al_car(Tl), al_wrap((Depth - 1)), Lenv, Genv),
                            {values, [unquote, V], Ng}
                        end
                    end;
                    false -> case (Hd =:= 'unquote-splicing') of
                        true -> case (not ((is_list(Tl) andalso Tl =/= []) andalso al_null(al_cdr(Tl)))) of
                            true -> xae_raise("Malformed unquote-splicing: expects 1 argument");
                            false -> case (Depth =:= 0) of
                                true -> xae_raise("unquote-splicing (,@) only valid inside list quasiquote");
                                false -> {values, V_1, Ng_1} = xae_eval_qq(al_car(Tl), al_wrap((Depth - 1)), Lenv, Genv),
                                {values, ['unquote-splicing', V_1], Ng_1}
                            end
                        end;
                        false -> case (Hd =:= quasiquote) of
                            true -> case (not ((is_list(Tl) andalso Tl =/= []) andalso al_null(al_cdr(Tl)))) of
                                true -> xae_raise("Malformed quasiquote: expects 1 argument");
                                false ->
                                    {values, V_2, Ng_2} = xae_eval_qq(al_car(Tl), al_wrap((Depth + 1)), Lenv, Genv),
                                    {values, [quasiquote, V_2], Ng_2}
                            end;
                            false -> case ((Depth =:= 0) andalso
                                (is_list(Hd) andalso Hd =/= []) andalso
                                (al_car(Hd) =:= 'unquote-splicing')) of
                                true -> case (not (al_pairp(al_cdr(Hd)) andalso al_null(al_cdr(al_cdr(Hd))))) of
                                    true -> xae_raise("Malformed unquote-splicing: expects 1 argument");
                                    false ->
                                        {values, Sp, Ng1} = xae_eval_nt(al_car(al_cdr(Hd)), Lenv, Genv),
                                        xae_check_proper_list(Sp, "unquote-splicing"),
                                        {values, Rest, Ng2} = xae_eval_qq(Tl, 0, Lenv, Ng1),
                                        {values, (Sp ++ Rest), Ng2}
                                end;
                                false -> {values, A, Ng1_1} = xae_eval_qq(Hd, Depth, Lenv, Genv),
                                {values, D, Ng2_1} = xae_eval_qq(Tl, Depth, Lenv, Ng1_1),
                                {values, al_cons(A, D), Ng2_1}
                            end
                        end
                    end
                end
            end
        end
    end.

%% Returns true iff a value is nil or a nil-terminated pair chain.
xae_proper_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xae_proper_list_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Rejects special forms and reserved keywords as ->> thread-last step heads for compiler parity.
xae_thread_bad_head_p(Hn) ->
    ((Hn =:= "quote") orelse
        (Hn =:= "quasiquote") orelse
        (Hn =:= "unquote") orelse
        (Hn =:= "unquote-splicing") orelse
        (Hn =:= "defmacro") orelse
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
        (Hn =:= "data") orelse
        (Hn =:= "newtype") orelse
        (Hn =:= "module") orelse
        (Hn =:= "trait") orelse
        (Hn =:= "impl") orelse
        (Hn =:= "pack-dyn") orelse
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
        (Hn =:= "->>")).

%% Validates that a single ->> pipeline step is a callable symbol or proper list with an allowed head.
xae_thread_validate_step(Step) ->
    case is_atom(Step) of
        true -> case ((Step =:= nil orelse Step =:= []) orelse
            al_truthy(xae_thread_bad_head_p(string:lowercase(al_str(Step))))) of
            true -> xae_raise(("Invalid ->> step: " ++ xae_format_sexp(Step)));
            false -> true
        end;
        false -> case ((is_list(Step) andalso Step =/= []) andalso al_truthy(xae_proper_list_p(Step))) of
            true -> Shd = al_car(Step),
            case ((is_list(Shd) andalso Shd =/= []) orelse
                (is_atom(Shd) andalso
                    (not (Shd =:= nil orelse Shd =:= [])) andalso
                    (not al_truthy(xae_thread_bad_head_p(string:lowercase(al_str(Shd))))))) of
                true -> true;
                false -> xae_raise(("Invalid ->> step: " ++ xae_format_sexp(Step)))
            end;
            false -> xae_raise(("Invalid ->> step: " ++ xae_format_sexp(Step)))
        end
    end.

%% Validates every step in a ->> pipeline before evaluating its seed expression.
xae_thread_validate_steps(Steps) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true -> true;
        false ->
            xae_thread_validate_step(al_car(Steps)),
            xae_thread_validate_steps(al_cdr(Steps))
    end.

%% Rewrites one ->> step by appending the quoted prior result as its final argument.
xae_thread_build_step(Step, Val) ->
    _Chk = xae_thread_validate_step(Step),
    Qval = [quote, Val],
    case is_atom(Step) of
        true -> [Step, Qval];
        false -> (Step ++ [Qval])
    end.

%% Evaluates a ->> pipeline step-by-step with explicit unboxed depth `d`, preserving tail position on the final step.
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_thread_steps_d(any(), any(), any(), any(), integer()) -> any().
xae_eval_thread_steps_d(Steps, Val, Lenv, Genv, D) ->
    case al_null(al_cdr(Steps)) of
        true -> xae_eval_raw_d(xae_thread_build_step(al_car(Steps), Val), Lenv, Genv, D);
        false ->
            {values, Nv, Ng1} = xae_eval_nt_d(xae_thread_build_step(al_car(Steps), Val), Lenv, Genv, D),
            xae_eval_thread_steps_d(al_cdr(Steps), Nv, Lenv, Ng1, D)
    end.

%% Core tail-position expression evaluator threading unboxed depth `d` with inline 2-frame lexical hit fast path.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_raw_d(any(), any(), any(), integer()) -> any().
xae_eval_raw_d(Expr, Lenv, Genv, D) ->
    case is_atom(Expr) of
        true -> case ((is_list(Lenv) andalso Lenv =/= []) andalso (al_car(al_car(Lenv)) =:= Expr)) of
            true -> {values, al_cdr(al_car(Lenv)), Genv};
            false -> case ((is_list(Lenv) andalso Lenv =/= []) andalso
                al_pairp(al_cdr(Lenv)) andalso
                (al_car(al_car(al_cdr(Lenv))) =:= Expr)) of
                true -> {values, al_cdr(al_car(al_cdr(Lenv))), Genv};
                false -> V = xae_env_lookup(Expr, Lenv, Genv),
                {values, case al_truthy(functionp(V)) of
    true -> xae_chk_not_trait_value(Expr, V);
    false -> V
end, Genv}
            end
        end;
        false -> case (not (is_list(Expr) andalso Expr =/= [])) of
            true -> {values, Expr, Genv};
            false -> Hd = al_car(Expr),
            Args = al_cdr(Expr),
            case is_atom(Hd) of
                true -> xae_eval_special_d(Hd, Args, Lenv, Genv, D);
                false ->
                    {values, Fn, Ng1} = xae_eval_nt_d(Hd, Lenv, Genv, D),
                    {values, ArgVals, Ng2} = xae_eval_args_d(Args, Lenv, Ng1, D),
                    xae_apply_tail_d(Fn, ArgVals, Ng2, D)
            end
        end
    end.

%% Core tail-position expression evaluator returning raw values (including multi-value envelopes) and updated genv.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_eval_raw(Expr, Lenv, Genv) ->
    xae_eval_raw_d(Expr, Lenv, Genv, xae_genv_depth(Genv)).

%% Evaluates a top-level progn body sequentially, dispatching nested top-level type declarations via xae-eval.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_eval_top_progn(Forms, Genv, Last) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> {values, Last, Genv};
        false ->
            {values, V, Ng} = xae_eval(al_car(Forms), Genv),
            xae_eval_top_progn(al_cdr(Forms), Ng, V)
    end.

%% Whether `hd` heads a definition, struct, data, trait, impl or FFI declaration, which only top level declares.
% -spec xae_top_decl_head_p(any()) -> boolean().
xae_top_decl_head_p(Hd) ->
    case Hd of
        AlCase_1 when AlCase_1 =:= defun; AlCase_1 =:= 'defun-local'; AlCase_1 =:= def; AlCase_1 =:= 'def-'; AlCase_1 =:= 'extern-c'; AlCase_1 =:= 'export-c'; AlCase_1 =:= defstruct; AlCase_1 =:= struct; AlCase_1 =:= data; AlCase_1 =:= trait; AlCase_1 =:= impl -> true;
        _ -> nil
    end.

%% Runs a top-level declaration (`xae-top-decl-head-p`) with its handler.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_eval_top_decl(Hd, Args, Genv) ->
    case Hd of
        AlCase_1 when AlCase_1 =:= defun; AlCase_1 =:= 'defun-local'; AlCase_1 =:= def; AlCase_1 =:= 'def-' -> xae_eval_def_form(Args, nil, Genv);
        'extern-c' -> xae_eval_extern_c(Args, Genv);
        'export-c' -> xae_eval_export_c(Args, Genv);
        AlCase_2 when AlCase_2 =:= defstruct; AlCase_2 =:= struct -> xae_eval_defstruct(Args, Genv);
        data -> xae_eval_data(Args, Genv);
        trait -> xae_eval_trait(Args, Genv);
        _ -> xae_eval_impl(Args, Genv)
    end.

%% A declaration head below top level declares nothing: the compiler reads the form as a call, so a local or global
%% function of that name is called and an unbound head raises the compiler's own diagnostic.
% local
% !caps: (!io !fs !net !exec !actors !jit !try)
% -spec xae_eval_nontop_decl_d(any(), any(), any(), any(), integer()) -> any().
xae_eval_nontop_decl_d(Hd, Args, Lenv, Genv, D) ->
    case (al_truthy(xae_lenv_find(Hd, Lenv)) orelse maps:is_key(Hd, xae_genv_bindings(Genv))) of
        true -> xae_eval_call_slow(Hd, Args, Lenv, Genv, D);
        false -> xae_raise(("Unbound variable: " ++ al_str(Hd)))
    end.

%% Top-level single-value expression evaluator in an empty lexical environment, dispatching top-level declarations.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_eval(Expr, Genv) ->
    case ((is_list(Expr) andalso Expr =/= []) andalso
        is_atom(al_car(Expr)) andalso
        (al_car(Expr) =:= type)) of
        true -> xae_eval_type(al_cdr(Expr), Genv);
        false -> case ((is_list(Expr) andalso Expr =/= []) andalso
            is_atom(al_car(Expr)) andalso
            (al_car(Expr) =:= progn) andalso
            al_truthy(xae_proper_list_p(Expr))) of
            true -> xae_eval_top_progn(al_cdr(Expr), Genv, nil);
            false -> case ((is_list(Expr) andalso Expr =/= []) andalso
                is_atom(al_car(Expr)) andalso
                al_truthy(xae_top_decl_head_p(al_car(Expr)))) of
                true -> xae_eval_top_decl(al_car(Expr), al_cdr(Expr), Genv);
                false -> Smap = xae_genv_structs(Genv),
                case ((not al_truthy(xae_xat_decl_head_p(Expr))) andalso
                    ((not al_null(maps:get('__xat_any_gen', Smap, nil))) orelse
                        (not al_null(maps:get('__xat_any_trait', Smap, nil))))) of
                    true -> xae_xat_audit_form(Expr, #{}, Smap, nil);
                    false -> ""
                end,
                xae_eval_nt(Expr, nil, Genv)
            end
        end
    end.

%% True for an exact borrow head name (lowercased), never a prefix: `&rest` and `&open` are not borrows.
% -spec xae_t18c_bor_head_p(string()) -> boolean().
xae_t18c_bor_head_p(S) ->
    ((S =:= "&vec") orelse
        (S =:= "&map") orelse
        (S =:= "&record") orelse
        (S =:= "&strbuf") orelse
        (S =:= "&i64-vec") orelse
        (S =:= "&f64-vec") orelse
        (S =:= "&f32-vec") orelse
        (S =:= "&i32-vec") orelse
        (S =:= "&u8-vec")).

%% The base type of a borrow type (`(&vec T)` -> `(vec T)`, `&strbuf` -> `strbuf`); any other type unchanged.
xae_t18c_erase_type(Ty) ->
    case (is_atom(Ty) andalso
        (not (Ty =:= nil orelse Ty =:= [])) andalso
        al_truthy(xae_t18c_bor_head_p(string:lowercase(al_str(Ty))))) of
        true -> al_sym(al_sub(al_str(Ty), 1, al_len(al_str(Ty))));
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso
            is_atom(al_car(Ty)) andalso
            (not al_null(al_car(Ty))) andalso
            al_truthy(xae_t18c_bor_head_p(string:lowercase(al_str(al_car(Ty)))))) of
            true -> al_cons(al_sym(al_sub(al_str(al_car(Ty)), 1, al_len(al_str(al_car(Ty))))), al_cdr(Ty));
            false -> Ty
        end
    end.

%% A parameter list with the top-level type of every `(name Type ...)` parameter erased.
xae_t18c_erase_params(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> xae_rev_append_tail(Acc, Ps);
        false ->
            P = al_car(Ps),
            xae_t18c_erase_params(
                al_cdr(Ps),
                al_cons(case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                    true -> [al_car(P) | al_cons(xae_t18c_erase_type(al_car(al_cdr(P))), al_cdr(al_cdr(P)))];
                    false -> P
                end, Acc)
            )
    end.

%% Reverses `acc` in front of an (improper) tail.
xae_rev_append_tail(Acc, Tail) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> Tail;
        false -> xae_rev_append_tail(al_cdr(Acc), al_cons(al_car(Acc), Tail))
    end.

%% One top-level form with borrow parameter types erased: a `def` / `def-` (or long-form alias) has its parameter list
%% rewritten, a `(module ...)` has its body rewritten, anything else is unchanged.
xae_t18c_erase_form(F) ->
    case (not ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        (not al_null(al_car(F))) andalso
        al_pairp(al_cdr(F)))) of
        true -> F;
        false ->
            H = string:lowercase(al_str(al_car(F))),
            case (((H =:= "def") orelse (H =:= "def-") orelse (H =:= "defun") orelse (H =:= "defun-local")) andalso
                al_pairp(al_cdr(al_cdr(F)))) of
                true -> [al_car(F) | [al_car(al_cdr(F)) | al_cons(xae_t18c_erase_params(al_car(al_cdr(al_cdr(F))), nil), al_cdr(al_cdr(al_cdr(F))))]];
                false -> case (H =:= "module") of
                    true -> [al_car(F) | al_cons(al_car(al_cdr(F)), xae_t18c_erase_forms(al_cdr(al_cdr(F)), nil))];
                    false -> F
                end
            end
    end.

%% Every top-level form with borrow parameter types erased (`xae-eval-program` runs it first).
xae_t18c_erase_forms(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> xae_rev_append_tail(Acc, Forms);
        false -> xae_t18c_erase_forms(al_cdr(Forms), al_cons(xae_t18c_erase_form(al_car(Forms)), Acc))
    end.

%% Wave-T18 evaluator suite ("t18c"): `&` borrow parameters (top level, `def-`, inside a module, `&record`) are
%% validated, erased and evaluated with value semantics, including a lent value read after an update of its owner.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_test_t18c() ->
    xae_assert_run(
        "t18c-borrow-params",
        "(def rd ((v (&vec i64)) (s &strbuf) (m (&map str i64)) (p &i64-vec)) -> i64\n         (+ (len v) (+ (strbuf-len s) (+ (map-get-or m \"k\" 0) (i64-vec-ref p 0)))))\n       (def- two ((a (&vec i64)) (b (&vec i64))) -> i64 (+ (len a) (len b)))\n       (module mb (export run) (def run ((r (&record (:a i64)))) -> i64 (get r ':a)))\n       (import mb :as m)\n       (let* ((v (vec 1 2 3)) (n (rd v (strbuf-push-str! (strbuf-new 4) \"ab\") (map \"k\" 5) (i64-vec-make 2 7)))\n              (w (vec-set v 0 9)))\n         (list n (two v w) (at v 0) (at w 0) (m/run (map ':a 4))))",
        [17, 6, 1, 9, 4],
        xae_make_env()
    ).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    M = A rem B,
    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of
        true -> M + B;
        false -> M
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

al_vec_get_or({al_vec, L}, I, D) when is_integer(I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    case K >= 0 andalso K < Len of
        true -> lists:nth(K + 1, L);
        false -> D
    end;
al_vec_get_or(_, _, _) -> erlang:error(badarg).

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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

