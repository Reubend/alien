% [Alien pure view (erlang) | 214 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xae_mfl_consume_p/1, xae_mfl_derive_p/1, xae_mfl_lookup_p/1, xae_mfl_memq/2, xae_mfl_name_in_p/2, xae_mfl_names_in_p/2, xae_mfl_quote_form_p/1, xae_mfl_definer_quote_p/1, xae_mfl_sub/4, xae_mfl_list/4, xae_mfl_call_form_p/1, xae_mfl_any_quote_p/1, xae_mfl_lookup_args_in/5, xae_mfl_lookup_args/4, xae_mfl_list_args/3, xae_mfl_push_vec/4, xae_mfl_qq_loop/4, xae_mfl_clauses/4, xae_mfl_body_clauses/4, xae_mfl_let_bnds/3, xae_mfl_call/7, xae_mfl_expr/4, xae_mfl_body_loop/3, xae_mfl_def_body/1, xae_mfl_specs/2, xae_mfl_has_macro_p/1, xae_mfl_pass/3, xae_mfl_grow/2, xae_mfl_nodes/2, xae_mfl_fix/2, xae_mfl_module/1, xae_mtp_hole_p/1, xae_mtp_hole/3, xae_mtp_opaque/3, xae_mtp_sym/3, xae_mtp_bind/2, xae_mtp_rev_onto/2, xae_mtp_sub/4, xae_mtp_list_loop/5, xae_mtp_list/4, xae_mtp_params_ok/1, xae_mtp_rw_type_list/4, xae_mtp_rw_type/3, xae_mtp_hdr_tps_ok/1, xae_mtp_hdr_ok/1, xae_mtp_hdr_tpset/2, xae_mtp_rw_hdr_list/4, xae_mtp_rw_hdr/3, xae_mtp_rw_ret/4, xae_mtp_pred_call_p/5, xae_mtp_or_type_p/4, xae_mtp_or_args_p/4, xae_mtp_params_scope/2, xae_mtp_params_loop/5, xae_mtp_params/4, xae_mtp_lambda/4, xae_mtp_contracts_body/5, xae_mtp_def/4, xae_mtp_bnds_ok/1, xae_mtp_bnds_loop/7, xae_mtp_let/4, xae_mtp_bind_form/4, xae_mtp_cond_cls/5, xae_mtp_case_cls/5, xae_mtp_pat_has_hole/1, xae_mtp_pat_syms/2, xae_mtp_match_cls/6, xae_mtp_call_head/3, xae_mtp_some_form/5, xae_mtp_ifmatch_form/5, xae_mtp_expr/4, xae_mtp_def_names/2, xae_mod_tpl_root/3, xae_mod_rw_qq_vec/7, xae_mod_rw_qq/4, xae_mod_rw_csym/4, xae_mod_bnds_pair_list_p/1, xae_mod_all_proper_pairs_p/1, xae_mod_rw_expr/3, xae_mod_rw_exprs_loop/4, xae_mod_rw_exprs/3, xae_mod_all_types_map/1, xae_mod_collect_typs_unqual/4, xae_mod_lookup_type_arity/4, xae_mod_type_expr_list_p/5, xae_mod_type_expr_p/5, xae_mod_rw_ret_sig/3, xae_mod_rw_contracts_body/4, xae_mod_env_mt/1, xae_mfl_copyset/3, xae_mod_rw_def_form/2, xae_mod_rw_struct_fields/4, xae_rev_onto/2, xae_mod_promote_fields/4, xae_mod_rw_data_vars/6, xae_mod_rw_top_hdr/2, xae_mod_rw_def_copy/2, xae_mod_rw_trait_ctrs/4, xae_mod_rw_trait_msig/4, xae_mod_rw_trait_method/5, xae_mod_rw_super_spec/2, xae_mod_rw_super_list/3, xae_mod_rw_trait_methods/6, xae_mod_rw_trait_form/2, xae_mod_tp_set/2, xae_mod_rw_impl_method/4, xae_mod_rw_impl_methods/5, xae_mod_rw_impl_form/2, xae_mod_cs_tp_set/2, xae_mod_rw_impl_par_form/2, xae_mod_rw_impl_plain_form/2, xae_mod_rw_hdr_tnames/3, xae_mod_rw_hdr_tcon/2, xae_mod_rw_hdr_tcons/3, xae_mod_rw_def_hdr_cons/2, xae_mod_rw_top_list_u/5, xae_mod_ac_inc/2, xae_mod_ac_consume/2, xae_mod_build_authcounts/2, xae_mod_chk_mtop_inner_def/1, xae_mod_chk_mtop_members/2, xae_mod_decl_names/2, xae_mod_trait_members/2, xae_mod_impl_members/2, xae_mod_chk_names_own/2, xae_mod_ac_decl/2, xae_mod_decl_auth/5, xae_mod_add_privs_for/4, xae_mod_build_privmap_loop/3, xae_mod_chk_priv_stk/3, xae_mod_chk_gen_collisions/2, xae_mod_gen_own_all/3, xae_mod_gen_own_rev/3, xae_mod_gen_head/1, xae_mod_gen_def_head_p/1, xae_mod_gen_decl_head_p/1, xae_mod_gen_units/2, xae_mod_gen_hdr_str/1, xae_mod_gen_scan/5, xae_mod_gen_note_all/7, xae_mod_gen_note/7, xae_mod_gen_scope/1, xae_mod_gen_decl_names/3, xae_mod_gen_sfields/3, xae_mod_gen_sure_type_p/3, xae_mod_gen_builtin_type_p/2, xae_mod_gen_decls/2, xae_mod_chk_decl_members/3, xae_mod_chk_variant_members/2, xae_mod_chk_no_slash_names/1, xae_mod_gen_sure_fields/1, xae_mod_gen_sym_in_p/2, xae_mod_gen_variant_names/2, xae_mod_gen_same_p/3, xae_mod_gen_mg_span/1, xae_mod_gen_digits_end/3, xae_mod_gen_canon/5, xae_mod_gen_pins/3, xae_mod_gen_pin_strs/2, xae_mod_gen_pin_walk/2, xae_mod_gen_pin_rec/3, xae_mod_gen_pin_vec/4, xae_mod_gen_pin_clauses/3, xae_mod_enforce_privs_loop/5, xae_mres_xam_mangled_p/1, xae_mres_split/1, xae_mres_member/1, xae_mres_field_sym/1, xae_mres_field_names/3, xae_mres_vfield_names/3, xae_mres_variant_names/2, xae_mres_form_names/3, xae_mres_put_all/2, xae_mres_index/2, xae_mres_cands/1, xae_mres_def_mod/2, xae_mres_ctx/2, xae_mres_out/3, xae_mres_sym/4, xae_mres_opq_p/1, xae_mres_spf_p/1, xae_mres_ctr_p/1, xae_mres_cap_p/1, xae_mres_len/1, xae_mres_revon/2, xae_mres_xr/3, xae_mres_xs/3, xae_mres_pop/3, xae_mres_pr/3, xae_mres_ps/3, xae_mres_rt/3, xae_mres_cb/4, xae_mres_def/3, xae_mres_lam/3, xae_mres_bn/8, xae_mres_let/4, xae_mres_aft_p/1, xae_mres_cl/4, xae_mres_clr/4, xae_mres_form/4, xae_mres_ex/5, xae_mres_qq/4, xae_mres_run/4, xae_mod_imp_only_set/2, xae_mod_imp_unqual_opts/3, xae_mod_imp_add_types/6, xae_mod_imp_types_step/3, xae_mod_top_decl_defs/4, xae_expand_modules_with_privs_u/1, xae_prescan_collect_loop/5, xae_prescan_validate_aliases/2, xae_prescan_type_decls_soft/2, xae_prescan_type_decls_loop/2]).

%% ---- flow analysis: which quasiquote nodes / quoted symbols of a module's macros (and of the helper functions
%% whose result reaches a macro result) can become part of an expansion ----
%% fl is t when the value of the expression may reach the macro result (the default for anything the analysis does
%% not positively know to be consumed as data). The only constructs that stop the flow are listed in
%% xae-mfl-consume-p (comparisons, predicates, arithmetic, string builders), conditions of if/cond, case keys and
%% the key/probe arguments of lookups (assoc/member/map-get/get). acc collects the nodes (pairs) that are
%% templates and, as strings, the names of variables and functions that were seen in a flowing position (fv, the
%% set of those names from the previous pass, makes let-bound variables and helper results flow: fixpoint).
%% Identifies data-consuming primitives (comparisons, predicates, math, string builders) that halt template flow.
xae_mfl_consume_p(Hn) ->
    ((Hn =:= "equal") orelse
        (Hn =:= "eq") orelse
        (Hn =:= "null") orelse
        (Hn =:= "not") orelse
        (Hn =:= "pairp") orelse
        (Hn =:= "symbolp") orelse
        (Hn =:= "numberp") orelse
        (Hn =:= "stringp") orelse
        (Hn =:= "atom") orelse
        (Hn =:= "length") orelse
        (Hn =:= "len") orelse
        (Hn =:= "has") orelse
        (Hn =:= "map-has") orelse
        (Hn =:= "str") orelse
        (Hn =:= "cat") orelse
        (Hn =:= "format-sexp") orelse
        (Hn =:= "error") orelse
        (Hn =:= "=") orelse
        (Hn =:= "<") orelse
        (Hn =:= ">") orelse
        (Hn =:= "<=") orelse
        (Hn =:= ">=") orelse
        (Hn =:= "+") orelse
        (Hn =:= "-") orelse
        (Hn =:= "*") orelse
        (Hn =:= "/") orelse
        (Hn =:= "mod") orelse
        (Hn =:= "fx=") orelse
        (Hn =:= "fx<") orelse
        (Hn =:= "fx>") orelse
        (Hn =:= "fx<=") orelse
        (Hn =:= "fx>=") orelse
        (Hn =:= "fx+") orelse
        (Hn =:= "fx-")).

%% results are (parts of) their arguments: the arguments flow when the call's value does
xae_mfl_derive_p(Hn) ->
    ((Hn =:= "car") orelse
        (Hn =:= "cdr") orelse
        (Hn =:= "cadr") orelse
        (Hn =:= "cddr") orelse
        (Hn =:= "caar") orelse
        (Hn =:= "nth") orelse
        (Hn =:= "first") orelse
        (Hn =:= "second") orelse
        (Hn =:= "third") orelse
        (Hn =:= "rest") orelse
        (Hn =:= "last")).

%% Recognizes lookup primitives (assoc, member, map-get, get) whose quoted probe keys are data, not templates.
xae_mfl_lookup_p(Hn) ->
    ((Hn =:= "assoc") orelse (Hn =:= "member") orelse (Hn =:= "map-get") orelse (Hn =:= "get")).

%% Pointer-identity membership test used to recognize flow-tagged AST template nodes without structural equality.
% -spec xae_mfl_memq(A, list(A)) -> boolean().
xae_mfl_memq(X, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (X =:= al_car(Xs)) of
            true -> true;
            false -> xae_mfl_memq(X, al_cdr(Xs))
        end
    end.

%% Checks whether a symbol's lowercase name is in the set of flowing variable/helper names.
xae_mfl_name_in_p(V, Fv) ->
    (is_atom(V) andalso
        (not (V =:= nil orelse V =:= [])) andalso
        (not al_null(maps:get(string:lowercase(al_str(V)), Fv, nil)))).

%% Checks whether any variable in a bind/mv-let target list (bare or typed pair) is in the flowing-names set.
xae_mfl_names_in_p(Vs, Fv) ->
    case al_null((is_list(Vs) andalso Vs =/= [])) of
        true -> nil;
        false -> case al_truthy(xae_mfl_name_in_p(
            case al_pairp(al_car(Vs)) of
                true -> al_car(al_car(Vs));
                false -> al_car(Vs)
            end,
            Fv
        )) of
            true -> true;
            false -> xae_mfl_names_in_p(al_cdr(Vs), Fv)
        end
    end.

%% Recognizes (quote ...) AST nodes during macro template flow analysis.
xae_mfl_quote_form_p(X) ->
    ((is_list(X) andalso X =/= []) andalso
        is_atom(al_car(X)) andalso
        (string:lowercase(al_str(al_car(X))) =:= "quote") andalso
        al_pairp(al_cdr(X))).

%% Recognizes quoted def/defun/def-/defun-local/defmacro keywords so emitted definition names stay use-site local.
xae_mfl_definer_quote_p(X) ->
    case al_truthy(xae_mfl_quote_form_p(X)) of
        true ->
            case is_atom(al_nth(1, X)) of
                true ->
                    begin
                        S = string:lowercase(al_str(al_nth(1, X))),
                        ((S =:= "def") orelse
                            (S =:= "defun") orelse
                            (S =:= "def-") orelse
                            (S =:= "defun-local") orelse
                            (S =:= "defmacro"))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Mutual-recursion helper dispatching sub-expression flow analysis to xae-mfl-expr.
xae_mfl_sub(E, Fl, Fv, Acc) ->
    xae_mfl_expr(E, Fl, Fv, Acc).

%% Runs flow analysis across every expression in a list with a uniform flowing flag.
xae_mfl_list(Xs, Fl, Fv, Acc) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xae_mfl_list(al_cdr(Xs), Fl, Fv, xae_mfl_sub(al_car(Xs), Fl, Fv, Acc));
        false -> Acc
    end.

%% lookup arguments: quoted probes are only compared, the other arguments (the table) flow with the call
%% a table that is itself computed (a call) and probed with a quoted key is data: its quoted keys must keep matching the
%% plain probe, so it is not a template and the helpers building it keep their run-time values
%% Recognizes non-quote call expressions when detecting computed lookup tables probed by quoted keys.
xae_mfl_call_form_p(X) ->
    ((is_list(X) andalso X =/= []) andalso
        is_atom(al_car(X)) andalso
        (not al_truthy(xae_mfl_quote_form_p(X)))).

%% Checks whether any argument to a lookup call is a quoted probe literal.
xae_mfl_any_quote_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xae_mfl_quote_form_p(al_car(Xs))) of
            true -> true;
            false -> xae_mfl_any_quote_p(al_cdr(Xs))
        end
    end.

%% Analyzes lookup arguments so quoted probes and computed tables probed by quoted keys do not flow as templates.
xae_mfl_lookup_args_in(Xs, Fl, Qp, Fv, Acc) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true ->
            xae_mfl_lookup_args_in(
                al_cdr(Xs),
                Fl,
                Qp,
                Fv,
                xae_mfl_sub(
                    al_car(Xs),
                    case al_truthy(Fl) of
                        true ->
                            ((not al_truthy(xae_mfl_quote_form_p(al_car(Xs)))) andalso
                                (not (al_truthy(Qp) andalso al_truthy(xae_mfl_call_form_p(al_car(Xs))))));
                        false -> nil
                    end,
                    Fv,
                    Acc
                )
            );
        false -> Acc
    end.

%% Entry wrapper analyzing assoc/member/map-get/get arguments for data-vs-template flow.
xae_mfl_lookup_args(Xs, Fl, Fv, Acc) ->
    xae_mfl_lookup_args_in(Xs, Fl, xae_mfl_any_quote_p(Xs), Fv, Acc).

%% (list 'def 'name ...) builds a definition: the quoted name belongs to the use site
xae_mfl_list_args(Xs, Fv, Acc) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        al_truthy(xae_mfl_definer_quote_p(al_car(Xs))) andalso
        al_pairp(al_cdr(Xs))) of
        true ->
            xae_mfl_list(
                al_cdr(al_cdr(Xs)),
                true,
                Fv,
                xae_mfl_sub(al_nth(1, Xs), (not al_truthy(xae_mfl_quote_form_p(al_nth(1, Xs)))), Fv, Acc)
            );
        false -> xae_mfl_list(Xs, true, Fv, Acc)
    end.

%% Pushes elements of a quasiquoted vector onto the macro-hygiene flow worklist at the same nesting depth.
xae_mfl_push_vec(V, I, Depth, Stk) ->
    case (I < 0) of
        true -> Stk;
        false -> xae_mfl_push_vec(V, al_wrap((I - 1)), Depth, al_cons(al_cons(al_at(V, I), Depth), Stk))
    end.

%% Iterative quasiquote walker that propagates flow into depth-0 unquote holes except under quoted holes ',x.
xae_mfl_qq_loop(Stk, Fl, Fv, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            Top = al_car(Stk),
            Q = al_car(Top),
            Depth = al_cdr(Top),
            Rem = al_cdr(Stk),
            case (is_tuple(Q) andalso element(1, Q) =:= al_vec) of
                true -> xae_mfl_qq_loop(xae_mfl_push_vec(Q, al_wrap((al_len(Q) - 1)), Depth, Rem), Fl, Fv, Acc);
                false -> case al_null((is_list(Q) andalso Q =/= [])) of
                    true -> xae_mfl_qq_loop(Rem, Fl, Fv, Acc);
                    false -> Hd = al_car(Q),
                    Tl = al_cdr(Q),
                    case (is_atom(Hd) andalso
                        ((string:lowercase(al_str(Hd)) =:= "unquote") orelse
                            (string:lowercase(al_str(Hd)) =:= "unquote-splicing")) andalso
                        (is_list(Tl) andalso Tl =/= []) andalso
                        al_null(al_cdr(Tl))) of
                        true -> case (Depth =:= 0) of
                            true -> xae_mfl_qq_loop(Rem, Fl, Fv, xae_mfl_sub(al_car(Tl), Fl, Fv, Acc));
                            false -> xae_mfl_qq_loop(al_cons(al_cons(al_car(Tl), (Depth - 1)), Rem), Fl, Fv, Acc)
                        end;
                        false -> case (is_atom(Hd) andalso
                            (string:lowercase(al_str(Hd)) =:= "quasiquote") andalso
                            (is_list(Tl) andalso Tl =/= []) andalso
                            al_null(al_cdr(Tl))) of
                            true -> xae_mfl_qq_loop(al_cons(al_cons(al_car(Tl), (Depth + 1)), Rem), Fl, Fv, Acc);
                            false -> case (is_atom(Hd) andalso
                                (string:lowercase(al_str(Hd)) =:= "quote") andalso
                                (Depth =:= 0) andalso
                                (is_list(Tl) andalso Tl =/= []) andalso
                                al_null(al_cdr(Tl)) andalso
                                al_truthy(xae_mtp_hole_p(al_car(Tl)))) of
                                true -> xae_mfl_qq_loop(Rem, Fl, Fv, xae_mfl_sub(al_nth(1, al_car(Tl)), nil, Fv, Acc));
                                false -> xae_mfl_qq_loop([al_cons(Hd, Depth) | al_cons(al_cons(Tl, Depth), Rem)], Fl, Fv, Acc)
                            end
                        end
                    end
                end
            end
    end.

%% Analyzes cond clauses treating tests as non-flowing conditions and trailing bodies as flowing with the cond.
xae_mfl_clauses(Cls, Fl, Fv, Acc) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Acc;
        false ->
            Cl = al_car(Cls),
            xae_mfl_clauses(
                al_cdr(Cls),
                Fl,
                Fv,
                case al_null((is_list(Cl) andalso Cl =/= [])) of
                    true -> Acc;
                    false -> case al_null(al_pairp(al_cdr(Cl))) of
                        true -> xae_mfl_sub(al_car(Cl), Fl, Fv, Acc);
                        false -> xae_mfl_list(al_cdr(Cl), Fl, Fv, xae_mfl_sub(al_car(Cl), nil, Fv, Acc))
                    end
                end
            )
    end.

%% Analyzes case/match/recv-match arm bodies while ignoring pattern/key heads.
xae_mfl_body_clauses(Cls, Fl, Fv, Acc) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Acc;
        false ->
            Cl = al_car(Cls),
            xae_mfl_body_clauses(
                al_cdr(Cls),
                Fl,
                Fv,
                case (is_list(Cl) andalso Cl =/= []) of
                    true -> xae_mfl_list(al_cdr(Cl), Fl, Fv, Acc);
                    false -> Acc
                end
            )
    end.

%% Propagates flow to a let binding's initializer only if the bound variable itself is in the flowing-names set.
xae_mfl_let_bnds(Bnds, Fv, Acc) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> Acc;
        false ->
            B = al_car(Bnds),
            xae_mfl_let_bnds(
                al_cdr(Bnds),
                Fv,
                case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                    true ->
                        xae_mfl_sub(
                            al_nth(1, B),
                            xae_mfl_name_in_p(
                                case al_pairp(al_car(B)) of
                                    true -> al_car(al_car(B));
                                    false -> al_car(B)
                                end,
                                Fv
                            ),
                            Fv,
                            Acc
                        );
                    false -> Acc
                end
            )
    end.

%% Records flowing call nodes/callee names and routes argument flow according to consume/derive/lookup/list rules.
xae_mfl_call(E, Hd, Hn, Tl, Fl, Fv, Acc) ->
    Acc1 = case (al_truthy(Fl) andalso (not (Hd =:= nil orelse Hd =:= []))) of
        true -> [E | al_cons(Hn, Acc)];
        false -> Acc
    end,
    case al_truthy(xae_mfl_consume_p(Hn)) of
        true -> xae_mfl_list(Tl, nil, Fv, Acc1);
        false -> case al_truthy(xae_mfl_derive_p(Hn)) of
            true -> xae_mfl_list(Tl, Fl, Fv, Acc1);
            false -> case al_truthy(xae_mfl_lookup_p(Hn)) of
                true -> xae_mfl_lookup_args(Tl, Fl, Fv, Acc1);
                false -> case ((Hn =:= "map-get-or") orelse (Hn =:= "get-or")) of
                    true -> case ((is_list(Tl) andalso Tl =/= []) andalso al_pairp(al_cdr(Tl))) of
                        true ->
                            Acc2 = xae_mfl_lookup_args([al_car(Tl), al_car(al_cdr(Tl))], Fl, Fv, Acc1),
                            xae_mfl_list(al_cdr(al_cdr(Tl)), Fl, Fv, Acc2);
                        false -> xae_mfl_list(Tl, Fl, Fv, Acc1)
                    end;
                    false -> case (Hn =:= "list") of
                        true -> xae_mfl_list_args(Tl, Fv, Acc1);
                        false -> xae_mfl_list(Tl, true, Fv, Acc1)
                    end
                end
            end
        end
    end.

%% Core flow-analysis visitor collecting quasiquote/quoted-symbol template nodes and flowing variable/helper names.
xae_mfl_expr(E, Fl, Fv, Acc) ->
    case is_atom(E) of
        true -> case (al_truthy(Fl) andalso (not (E =:= nil orelse E =:= []))) of
            true -> al_cons(string:lowercase(al_str(E)), Acc);
            false -> Acc
        end;
        false -> case al_null((is_list(E) andalso E =/= [])) of
            true -> Acc;
            false -> Hd = al_car(E),
            Tl = al_cdr(E),
            case al_null(is_atom(Hd)) of
                true -> xae_mfl_list(E, true, Fv, Acc);
                false ->
                    Hn = string:lowercase(al_str(Hd)),
                    case (Hn =:= "__xa_vec_lit") of
                        true -> Acc;
                        false -> case (Hn =:= "quote") of
                            true -> case (al_truthy(Fl) andalso
                                (is_list(Tl) andalso Tl =/= []) andalso
                                is_atom(al_car(Tl)) andalso
                                (not al_null(al_car(Tl)))) of
                                true -> al_cons(E, Acc);
                                false -> Acc
                            end;
                            false -> case (Hn =:= "quasiquote") of
                                true -> case ((is_list(Tl) andalso Tl =/= []) andalso al_null(al_cdr(Tl))) of
                                    true ->
                                        xae_mfl_qq_loop(
                                            [al_cons(al_car(Tl), 0)],
                                            Fl,
                                            Fv,
                                            case al_truthy(Fl) of
                                                true -> al_cons(E, Acc);
                                                false -> Acc
                                            end
                                        );
                                    false -> Acc
                                end;
                                false -> case (Hn =:= "if") of
                                    true -> case (is_list(Tl) andalso Tl =/= []) of
                                        true -> xae_mfl_list(al_cdr(Tl), Fl, Fv, xae_mfl_sub(al_car(Tl), nil, Fv, Acc));
                                        false -> Acc
                                    end;
                                    false -> case (Hn =:= "cond") of
                                        true -> xae_mfl_clauses(Tl, Fl, Fv, Acc);
                                        false -> case ((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) of
                                            true -> case (is_list(Tl) andalso Tl =/= []) of
                                                true -> xae_mfl_list(al_cdr(Tl), Fl, Fv, xae_mfl_let_bnds(al_car(Tl), Fv, Acc));
                                                false -> Acc
                                            end;
                                            false -> case ((Hn =:= "bind") orelse (Hn =:= "mv-let")) of
                                                true -> case ((is_list(Tl) andalso Tl =/= []) andalso al_pairp(al_cdr(Tl))) of
                                                    true ->
                                                        xae_mfl_list(
                                                            al_cdr(al_cdr(Tl)),
                                                            Fl,
                                                            Fv,
                                                            xae_mfl_sub(al_nth(1, Tl), xae_mfl_names_in_p(al_car(Tl), Fv), Fv, Acc)
                                                        );
                                                    false -> Acc
                                                end;
                                                false -> case (Hn =:= "lambda") of
                                                    true -> case (is_list(Tl) andalso Tl =/= []) of
                                                        true ->
                                                            After = al_cdr(Tl),
                                                            Body = case ((is_list(After) andalso After =/= []) andalso
                                                                is_atom(al_car(After)) andalso
                                                                (string:lowercase(al_str(al_car(After))) =:= "->") andalso
                                                                al_pairp(al_cdr(After))) of
                                                                true -> al_cdr(al_cdr(After));
                                                                false -> After
                                                            end,
                                                            xae_mfl_list(Body, Fl, Fv, Acc);
                                                        false -> Acc
                                                    end;
                                                    false -> case (Hn =:= "case") of
                                                        true -> case (is_list(Tl) andalso Tl =/= []) of
                                                            true -> xae_mfl_body_clauses(al_cdr(Tl), Fl, Fv, xae_mfl_sub(al_car(Tl), nil, Fv, Acc));
                                                            false -> Acc
                                                        end;
                                                        false -> case (Hn =:= "match") of
                                                            true -> case (is_list(Tl) andalso Tl =/= []) of
                                                                true -> xae_mfl_body_clauses(al_cdr(Tl), Fl, Fv, xae_mfl_sub(al_car(Tl), true, Fv, Acc));
                                                                false -> Acc
                                                            end;
                                                            false -> case (Hn =:= "recv-match") of
                                                                true -> xae_mfl_body_clauses(Tl, Fl, Fv, Acc);
                                                                false -> case ((Hn =:= "and") orelse
                                                                    (Hn =:= "or") orelse
                                                                    (Hn =:= "progn") orelse
                                                                    (Hn =:= "values") orelse
                                                                    (Hn =:= "catch-return") orelse
                                                                    (Hn =:= "return-val") orelse
                                                                    (Hn =:= "with-arena") orelse
                                                                    (Hn =:= "future") orelse
                                                                    (Hn =:= "->>")) of
                                                                    true -> xae_mfl_list(Tl, Fl, Fv, Acc);
                                                                    false -> xae_mfl_call(E, Hd, Hn, Tl, Fl, Fv, Acc)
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

%% Analyzes a function/macro body so only the final tail expression flows into its return value.
xae_mfl_body_loop(Xs, Fv, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> case al_null(al_pairp(al_cdr(Xs))) of
            true -> xae_mfl_sub(al_car(Xs), true, Fv, Acc);
            false -> xae_mfl_body_loop(al_cdr(Xs), Fv, xae_mfl_sub(al_car(Xs), nil, Fv, Acc))
        end
    end.

%% body forms of a (def name params [-> ret] [!caps] body...) form
xae_mfl_def_body(F) ->
    After = al_cdr(al_cdr(al_cdr(F))),
    Hasret = ((is_list(After) andalso After =/= []) andalso
        is_atom(al_car(After)) andalso
        (string:lowercase(al_str(al_car(After))) =:= "->")),
    After1 = case al_truthy(Hasret) of
        true -> al_cdr(al_cdr(After));
        false -> After
    end,
    Hascap = case (is_list(After1) andalso After1 =/= []) of
        true ->
            case al_pairp(al_cdr(After1)) of
                true ->
                    case xae_sym_bang_p(al_car(After1)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_pairp(al_car(After1)) of
                                true ->
                                    xae_sym_bang_p(al_car(al_car(After1)));
                                false -> nil
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end,
    case al_truthy(Hascap) of
        true -> al_cdr(After1);
        false -> After1
    end.

%% the analysable functions of a module: (macro-p name body-forms); macros always return their body's value,
%% helper functions only when some flowing position names them (name in fv)
xae_mfl_specs(Forms, Acc) ->
    case al_null((is_list(Forms) andalso Forms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            xae_mfl_specs(
                al_cdr(Forms),
                case ((is_list(F) andalso F =/= []) andalso
                    is_atom(al_car(F)) andalso
                    al_pairp(al_cdr(F)) andalso
                    al_pairp(al_cdr(al_cdr(F)))) of
                    true ->
                        Hn = string:lowercase(al_str(al_car(F))),
                        case ((Hn =:= "defmacro") andalso is_atom(al_nth(1, F))) of
                            true -> al_cons([true, "", al_cdr(al_cdr(al_cdr(F)))], Acc);
                            false -> case (((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) andalso
                                (not al_null(xae_def_hdr_name(al_nth(1, F))))) of
                                true -> al_cons([nil, string:lowercase(al_str(xae_def_hdr_name(al_nth(1, F)))), xae_mfl_def_body(F)], Acc);
                                false -> Acc
                            end
                        end;
                    false -> Acc
                end
            )
    end.

%% Checks whether a module defines at least one defmacro so hygiene flow analysis can be skipped otherwise.
xae_mfl_has_macro_p(Specs) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> nil;
        false -> case al_truthy(al_car(al_car(Specs))) of
            true -> true;
            false -> xae_mfl_has_macro_p(al_cdr(Specs))
        end
    end.

%% Runs one flow-analysis pass over all module macros and any helper functions currently marked flowing.
xae_mfl_pass(Specs, Fv, Acc) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> Acc;
        false ->
            Sp = al_car(Specs),
            xae_mfl_pass(
                al_cdr(Specs),
                Fv,
                case (al_truthy(al_nth(0, Sp)) orelse (not al_null(maps:get(al_nth(1, Sp), Fv, nil)))) of
                    true -> xae_mfl_body_loop(al_nth(2, Sp), Fv, Acc);
                    false -> Acc
                end
            )
    end.

%% Adds newly discovered flowing variable and helper names into the fixpoint set fv.
xae_mfl_grow(Acc, Fv) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> Fv;
        false -> case (is_list(al_car(Acc)) andalso al_null(maps:get(al_car(Acc), Fv, nil))) of
            true -> xae_mfl_grow(al_cdr(Acc), al_put(Fv, al_car(Acc), true));
            false -> xae_mfl_grow(al_cdr(Acc), Fv)
        end
    end.

%% Filters collected flow-analysis entries down to the pair AST nodes representing hygienic templates.
xae_mfl_nodes(Acc, Out) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> Out;
        false -> case al_pairp(al_car(Acc)) of
            true -> xae_mfl_nodes(al_cdr(Acc), al_cons(al_car(Acc), Out));
            false -> xae_mfl_nodes(al_cdr(Acc), Out)
        end
    end.

%% Iterates flow-analysis passes until the flowing-names set reaches a fixpoint, returning (fv . template-nodes).
xae_mfl_fix(Specs, Fv) ->
    Acc = xae_mfl_pass(Specs, Fv, nil),
    Nf = xae_mfl_grow(Acc, Fv),
    case (Nf =:= Fv) of
        true -> al_cons(Fv, xae_mfl_nodes(Acc, nil));
        false -> xae_mfl_fix(Specs, Nf)
    end.

%% (flowing-names . template-nodes) of a module body (list of forms)
xae_mfl_module(Forms) ->
    Specs = xae_mfl_specs(Forms, nil),
    case al_truthy(xae_mfl_has_macro_p(Specs)) of
        true -> xae_mfl_fix(Specs, #{});
        false -> [#{}]
    end.

%% ---- scope-aware template walker ----
%% Recognizes unary (unquote ...) and (unquote-splicing ...) holes inside a quasiquote template.
xae_mtp_hole_p(X) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case is_atom(al_car(X)) of
                true ->
                    case al_pairp(al_cdr(X)) of
                        true ->
                            case al_null(al_cdr(al_cdr(X))) of
                                true ->
                                    begin
                                        Hn = string:lowercase(al_str(al_car(X))),
                                        ((Hn =:= "unquote") orelse (Hn =:= "unquote-splicing"))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Rewrites the expression inside an unquote/unquote-splicing hole using the macro's own lexical scope.
xae_mtp_hole(X, Mlex, Env) ->
    [al_car(X), xae_mod_rw_expr(al_nth(1, X), Mlex, Env)].

%% template data / unsupported shapes: nothing is renamed, only unquote holes are processed
xae_mtp_opaque(F, Mlex, Env) ->
    xae_mod_rw_qq(F, 0, Mlex, Env).

%% Qualifies a free template symbol in the defining module, leaving unknown-prefix slash symbols untouched.
xae_mtp_sym(S, Sc, Env) ->
    Nm = string:lowercase(al_str(S)),
    Sl = xae_mod_last_slash(Nm, 0, -1),
    case ((Sl >= 0) andalso ((Sl =< 0) orelse al_null(maps:get(al_sub(Nm, 0, Sl), al_at(Env, 5), nil)))) of
        true -> S;
        false -> xae_mod_rw_sym(S, Sc, nil, Env)
    end.

%% Records a template-introduced binder (skipping &rest and unquote holes) into the template lexical scope.
xae_mtp_bind(X, Sc) ->
    S = case ((is_list(X) andalso X =/= []) andalso al_null(xae_mtp_hole_p(X))) of
        true -> al_car(X);
        false -> X
    end,
    case (is_atom(S) andalso
        (not (S =:= nil orelse S =:= [])) andalso
        (not (string:lowercase(al_str(S)) =:= "&rest"))) of
        true -> al_put(Sc, string:lowercase(al_str(S)), true);
        false -> Sc
    end.

%% Reverses accumulated template elements onto a possibly dotted tail without losing improper-list shape.
xae_mtp_rev_onto(Acc, Tail) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> Tail;
        false -> xae_mtp_rev_onto(al_cdr(Acc), al_cons(al_car(Acc), Tail))
    end.

%% Mutual-recursion helper dispatching template sub-form rewriting to xae-mtp-expr.
xae_mtp_sub(F, Sc, Mlex, Env) ->
    xae_mtp_expr(F, Sc, Mlex, Env).

%% Rewrites a sequence of template expressions while preserving dotted tails and tail unquote holes.
xae_mtp_list_loop(Xs, Sc, Mlex, Env, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> xae_mtp_rev_onto(Acc, Xs);
            false -> case al_truthy(xae_mtp_hole_p(Xs)) of
                true -> xae_mtp_rev_onto(Acc, xae_mtp_hole(Xs, Mlex, Env));
                false -> xae_mtp_list_loop(al_cdr(Xs), Sc, Mlex, Env, al_cons(xae_mtp_sub(al_car(Xs), Sc, Mlex, Env), Acc))
            end
        end
    end.

%% Rewrites a list of template sub-expressions under the current template and macro lexical scopes.
xae_mtp_list(Xs, Sc, Mlex, Env) ->
    xae_mtp_list_loop(Xs, Sc, Mlex, Env, nil).

%% names a (proper) parameter / variable list binds; nil when the shape is not a plain list of symbols,
%% typed pairs (name type [default]) whose name may be an unquote hole, and unquote holes
xae_mtp_params_ok(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> nil;
            false -> case al_truthy(xae_mtp_hole_p(Ps)) of
                true -> true;
                false -> P = al_car(Ps),
                case (is_atom(P) orelse
                    al_truthy(xae_mtp_hole_p(P)) orelse
                    ((is_list(P) andalso P =/= []) andalso
                        (is_atom(al_car(P)) orelse al_truthy(xae_mtp_hole_p(al_car(P)))) andalso
                        al_pairp(al_cdr(P)) andalso
                        al_truthy(xae_proper_list_p(P)) andalso
                        (xae_proper_list_len_loop(P, 0) =< 3))) of
                    true -> xae_mtp_params_ok(al_cdr(Ps));
                    false -> nil
                end
            end
        end
    end.

%% Maps xae-mtp-rw-type across compound type arguments inside a hygienic macro template.
xae_mtp_rw_type_list(Xs, Mlex, Env, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xae_mtp_rw_type_list(al_cdr(Xs), Mlex, Env, al_cons(xae_mtp_rw_type(al_car(Xs), Mlex, Env), Acc))
    end.

%% Rewrites a type expression inside a macro template, honoring unquote holes, active generic tparams, and fn effect clauses.
xae_mtp_rw_type(Texpr, Mlex, Env) ->
    case (Texpr =:= nil orelse Texpr =:= []) of
        true -> nil;
        false -> case al_truthy(xae_mtp_hole_p(Texpr)) of
            true -> xae_mtp_hole(Texpr, Mlex, Env);
            false -> case is_atom(Texpr) of
                true -> xae_mod_rw_type(Texpr, xae_mod_env_tpset(Env), Env);
                false -> case al_truthy(xae_t12_quote_type_p(Texpr)) of
                    true -> xae_mtp_opaque(Texpr, Mlex, Env);
                    false -> case (al_truthy(xae_t12_refine_shape_p(Texpr)) andalso
                        al_truthy(xae_t12_mod_refine_base_p(al_car(Texpr), xae_mod_env_tpset(Env), Env))) of
                        true -> al_cons(xae_mtp_rw_type(al_car(Texpr), Mlex, Env), xae_mtp_opaque(al_cdr(Texpr), Mlex, Env));
                        false -> case ((is_list(Texpr) andalso Texpr =/= []) andalso al_truthy(xae_proper_list_p(Texpr))) of
                            true -> Hd = al_car(Texpr),
                            Args = al_cdr(Texpr),
                            case (is_atom(Hd) andalso
                                (not (Hd =:= nil orelse Hd =:= [])) andalso
                                al_truthy(begin
                                    Hs = string:lowercase(al_str(Hd)),
                                    ((Hs =:= "fn") orelse (Hs =:= "function"))
                                end) andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                al_pairp(al_cdr(Args)) andalso
                                (al_null(al_cdr(al_cdr(Args))) orelse al_null(al_cdr(al_cdr(al_cdr(Args)))))) of
                                true ->
                                    Ps = al_car(Args),
                                    Rps = case al_truthy(xae_mtp_hole_p(Ps)) of
                                        true -> xae_mtp_hole(Ps, Mlex, Env);
                                        false -> case ((is_list(Ps) andalso Ps =/= []) andalso al_truthy(xae_proper_list_p(Ps))) of
                                            true -> xae_mtp_rw_type_list(Ps, Mlex, Env, nil);
                                            false -> xae_mtp_rw_type(Ps, Mlex, Env)
                                        end
                                    end,
                                    Rret = xae_mtp_rw_type(al_car(al_cdr(Args)), Mlex, Env),
                                    case al_null(al_cdr(al_cdr(Args))) of
                                        true -> [Hd, Rps, Rret];
                                        false -> [Hd, Rps, Rret, xae_mtp_opaque(al_nth(2, Args), Mlex, Env)]
                                    end;
                                false -> xae_mtp_rw_type_list(Texpr, Mlex, Env, nil)
                            end;
                            false -> xae_mtp_opaque(Texpr, Mlex, Env)
                        end
                    end
                end
            end
        end
    end.

%% Checks that every type parameter entry in a template generic def header is a non-nil symbol or unquote hole.
xae_mtp_hdr_tps_ok(Tps) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> true;
        false -> case al_null((is_list(Tps) andalso Tps =/= [])) of
            true -> nil;
            false -> case ((is_atom(al_car(Tps)) andalso (not al_null(al_car(Tps)))) orelse
                al_truthy(xae_mtp_hole_p(al_car(Tps)))) of
                true -> xae_mtp_hdr_tps_ok(al_cdr(Tps));
                false -> nil
            end
        end
    end.

%% Checks whether a template def header is a valid plain name, unquote hole, or generic (name tp1 ...) list.
xae_mtp_hdr_ok(Hdr) ->
    case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= []))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xae_mtp_hole_p(Hdr) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (is_list(Hdr) andalso Hdr =/= []) of
                        true ->
                            case al_truthy(xae_proper_list_p(Hdr)) of
                                true ->
                                    case al_pairp(al_cdr(Hdr)) of
                                        true ->
                                            case ((is_atom(al_car(Hdr)) andalso (not al_null(al_car(Hdr)))) orelse
                                                al_truthy(xae_mtp_hole_p(al_car(Hdr)))) of
                                                true ->
                                                    xae_mtp_hdr_tps_ok(al_cdr(Hdr));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% Collects literal value type-parameter names (skipping ! effect params) from a template generic def header into a tpset map.
% -spec xae_mtp_hdr_tpset(any(), xae_str_set()) -> xae_str_set().
xae_mtp_hdr_tpset(Tps, Acc) ->
    case al_null((is_list(Tps) andalso Tps =/= [])) of
        true -> Acc;
        false -> case (is_atom(al_car(Tps)) andalso
            (not al_null(al_car(Tps))) andalso
            (not al_truthy(xae_sym_bang_p(al_car(Tps))))) of
            true -> xae_mtp_hdr_tpset(al_cdr(Tps), al_put(Acc, string:lowercase(al_str(al_car(Tps))), true));
            false -> xae_mtp_hdr_tpset(al_cdr(Tps), Acc)
        end
    end.

%% Rewrites unquote holes inside a generic template def header while leaving literal name and tparams intact.
xae_mtp_rw_hdr_list(Xs, Mlex, Env, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            X = al_car(Xs),
            xae_mtp_rw_hdr_list(
                al_cdr(Xs),
                Mlex,
                Env,
                al_cons(case al_truthy(xae_mtp_hole_p(X)) of
                    true -> xae_mtp_hole(X, Mlex, Env);
                    false -> X
                end, Acc)
            )
    end.

%% Rewrites a plain or generic template def header, processing only unquote holes.
xae_mtp_rw_hdr(Hdr, Mlex, Env) ->
    case al_truthy(xae_mtp_hole_p(Hdr)) of
        true -> xae_mtp_hole(Hdr, Mlex, Env);
        false -> case (is_list(Hdr) andalso Hdr =/= []) of
            true -> xae_mtp_rw_hdr_list(Hdr, Mlex, Env, nil);
            false -> Hdr
        end
    end.

%% Rewrites a template def's -> return type or (T pred) refinement hygienically under the def's tpset and scope. A
%% refinement spec, behind `(? ...)` / `(values ...)` or heading a two-element `(T pred)`, goes through
%% `xae-mtp-rw-rtype` with `result` in scope, as `xae-mod-rw-ret-sig` and the compiler's `xa-mtp-ret` read it: rewritten
%% as a plain type, its module helper stayed bare and called a top-level function of the same name at the use site. A
%% compound head is tested before an unquoted `pred`, so `-> ((i64 p (pos-p p)) ,pred)` qualifies `m/pos-p` too, and it
%% needs a predicate-shaped `pred` (a call form, a hole or `result` that no type parameter or 0-arity type hides, never a
%% quoted datum), as `xae-split-ret-refinement-tp` does. Every predicate sees `result` (`rsc`), also from a `lambda`,
%% whose scope lacks it: a module's `(def- result ...)` turned a lambda's `(Pos (< result 10))` into the private
%% `m/result`. Behind a hole head `(,ty p0)`, a call form `p0` is a predicate only as the compiler's
%% `xa-mtp-ret-refined-p` reads one (`xae-mtp-pred-call-p`), whether or not it mentions `result`, else a type argument
%% read with `xae-mtp-rw-rtype`: rewritten as code, `(Box i64)` met a parameter `Box`, `(list i64)` a private `i64`, and
%% `(Box Result)` or `(i64 result (pos-p result))` crashed. A record is no `(T pred)`. A container return that is no
%% `(T pred)`, including one whose element types reach a spec reading `result` (`xae-t12-mod-ctr-spec-p`), goes through
%% `xae-mtp-rw-rtype` too: read as a plain type, `-> (vec (i64 p (pos-p p)))` left the module helper bare.
xae_mtp_rw_ret(Rawret, Sc, Mlex, Env) ->
    case al_truthy(xae_mtp_hole_p(Rawret)) of
        true -> xae_mtp_hole(Rawret, Mlex, Env);
        false ->
            Typs = xae_mod_all_types_map(Env),
            Aliases = al_at(Env, 5),
            Modmap = al_at(Env, 6),
            Tpset = xae_mod_env_tpset(Env),
            Rsc = al_put(Sc, "result", true),
            case ((is_list(Rawret) andalso Rawret =/= []) andalso (xae_proper_list_len_loop(Rawret, 0) =:= 2)) of
                true ->
                    T0 = al_car(Rawret),
                    P0 = al_car(al_cdr(Rawret)),
                    ResTp = maps:is_key("result", Tpset),
                    ResTy = begin
                        Ar = xae_mod_lookup_type_arity("result", Typs, Aliases, Modmap),
                        ((not (Ar =:= nil orelse Ar =:= [])) andalso (Ar =:= 0))
                    end,
                    T0NonAtomic = case is_atom(T0) of
                        true ->
                            case (not (T0 =:= nil orelse T0 =:= [])) of
                                true ->
                                    begin
                                        Ts = string:lowercase(al_str(T0)),
                                        case (Ts =:= "values") of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                case (Ts =:= "fn") of
                                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                    _ ->
                                                        case (Ts =:= "function") of
                                                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                            _ ->
                                                                case (Ts =:= "struct") of
                                                                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                                    _ ->
                                                                        case (Ts =:= "?") of
                                                                            AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                                            _ ->
                                                                                case (Ts =:= "tuple") of
                                                                                    AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                                                    _ ->
                                                                                        xae_t15_record_head_p(Ts)
                                                                                end
                                                                        end
                                                                end
                                                        end
                                                end
                                        end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    HasRes = case (not al_truthy(ResTp)) of true -> xae_ret_mentions_result_p(P0); false -> nil end,
                    case ((is_list(T0) andalso T0 =/= []) andalso
                        (not al_truthy(xae_mtp_hole_p(T0))) andalso
                        (((is_list(P0) andalso P0 =/= []) andalso (not al_truthy(xae_t12_quote_type_p(P0)))) orelse
                            ((P0 =:= result) andalso (not al_truthy(ResTp)) andalso (not al_truthy(ResTy))))) of
                        true -> [xae_mtp_rw_rtype(T0, Mlex, Env, Rsc), xae_mtp_sub(P0, Rsc, Mlex, Env)];
                        false -> case al_truthy(xae_mtp_hole_p(P0)) of
                            true -> xae_mtp_rw_type(Rawret, Mlex, Env);
                            false -> case ((not al_truthy(ResTp)) andalso
                                (not al_truthy(ResTy)) andalso
                                (not al_truthy(T0NonAtomic)) andalso
                                (P0 =:= result)) of
                                true -> [xae_mtp_rw_type(T0, Mlex, Env), xae_mtp_sub(P0, Rsc, Mlex, Env)];
                                false -> case (not (is_list(P0) andalso P0 =/= [])) of
                                    true -> xae_mtp_rw_type(Rawret, Mlex, Env);
                                    false -> case al_truthy(xae_mtp_hole_p(T0)) of
                                        true -> case al_truthy(xae_mtp_pred_call_p(P0, Typs, Aliases, Modmap, Tpset)) of
                                            true -> [xae_mtp_hole(T0, Mlex, Env), xae_mtp_sub(P0, Rsc, Mlex, Env)];
                                            false -> xae_mtp_rw_rtype(Rawret, Mlex, Env, Rsc)
                                        end;
                                        false -> case (is_atom(T0) andalso (not (T0 =:= nil orelse T0 =:= []))) of
                                            true -> Ts_1 = string:lowercase(al_str(T0)),
                                            case ((Ts_1 =:= "values") orelse (Ts_1 =:= "?") orelse al_truthy(xae_t15_record_head_p(Ts_1))) of
                                                true -> xae_mtp_rw_rtype(Rawret, Mlex, Env, Rsc);
                                                false -> case ((Ts_1 =:= "fn") orelse
                                                    (Ts_1 =:= "function") orelse
                                                    (Ts_1 =:= "struct") orelse
                                                    (Ts_1 =:= "tuple")) of
                                                    true -> xae_mtp_rw_type(Rawret, Mlex, Env);
                                                    false -> case ((Ts_1 =:= "list") orelse
                                                        (Ts_1 =:= "vec") orelse
                                                        (Ts_1 =:= "pvec") orelse
                                                        (Ts_1 =:= "!vec") orelse
                                                        (Ts_1 =:= "map") orelse
                                                        (Ts_1 =:= "!map") orelse
                                                        (Ts_1 =:= "pair") orelse
                                                        (Ts_1 =:= "future")) of
                                                        true -> case ((al_truthy(HasRes) orelse al_truthy(xae_ret_pred_head_p(P0))) andalso
                                                            (not al_truthy(xae_t12_mod_ctr_spec_p(Rawret, Tpset, Env)))) of
                                                            true -> [xae_mtp_rw_type(T0, Mlex, Env), xae_mtp_sub(P0, Rsc, Mlex, Env)];
                                                            false -> xae_mtp_rw_rtype(Rawret, Mlex, Env, Rsc)
                                                        end;
                                                        false -> Ar_1 = xae_mod_lookup_type_arity(Ts_1, Typs, Aliases, Modmap),
                                                        case ((not (Ar_1 =:= nil orelse Ar_1 =:= [])) andalso (Ar_1 > 0)) of
                                                            true -> case ((Ar_1 =:= 1) andalso
                                                                (not al_truthy(HasRes)) andalso
                                                                al_truthy(xae_mod_type_expr_p(P0, Typs, Aliases, Modmap, Tpset))) of
                                                                true -> xae_mtp_rw_type(Rawret, Mlex, Env);
                                                                false -> case al_truthy(HasRes) of
                                                                    true -> [xae_mtp_rw_type(T0, Mlex, Env), xae_mtp_sub(P0, Rsc, Mlex, Env)];
                                                                    false -> xae_mtp_rw_type(Rawret, Mlex, Env)
                                                                end
                                                            end;
                                                            false -> case al_truthy(xae_mod_type_expr_p(Rawret, Typs, Aliases, Modmap, Tpset)) of
                                                                true -> xae_mtp_rw_type(Rawret, Mlex, Env);
                                                                false -> [xae_mtp_rw_type(T0, Mlex, Env), xae_mtp_sub(P0, Rsc, Mlex, Env)]
                                                            end
                                                        end
                                                    end
                                                end
                                            end;
                                            false -> [xae_mtp_rw_type(T0, Mlex, Env), xae_mtp_sub(P0, Rsc, Mlex, Env)]
                                        end
                                    end
                                end
                            end
                        end
                    end;
                false -> xae_mtp_rw_rtype(Rawret, Mlex, Env, Rsc)
            end
    end.

%% True when the call form `p0` behind a hole return head `(,ty p0)` is a predicate rather than a type argument, as the
%% compiler's `xa-mtp-ret-refined-p` reads it: a predicate-head call other than an `(or ...)` union of types
%% (`xae-mtp-or-type-p`), or a call whose head names no type (`xa-mtp-type-call-p`): it is a symbol, no builtin or `!`
%% type, no `record`, no keyword (a `(:k T)` field item), no `quote` / `opt`, no type parameter and no type the module
%% sees.
% -spec xae_mtp_pred_call_p(any(), any(), any(), any(), any()) -> boolean().
xae_mtp_pred_call_p(P0, Typs, Aliases, Modmap, Tpset) ->
    H = al_car(P0),
    S = case (is_atom(H) andalso (not (H =:= nil orelse H =:= []))) of
        true -> string:lowercase(al_str(H));
        false -> ""
    end,
    case al_truthy(xae_ret_pred_head_p(P0)) of
        true -> (not al_truthy(xae_mtp_or_type_p(P0, Typs, Aliases, Modmap)));
        false -> case (S =:= "") of
            true -> nil;
            false -> (not (al_truthy(xae_sym_bang_p(H)) orelse
    al_truthy(xae_known_type_sym_p(H)) orelse
    al_truthy(xae_t15_record_head_p(S)) orelse
    al_truthy(xae_t15_kw_sym_p(S)) orelse
    (S =:= "quote") orelse
    (S =:= "opt") orelse
    (S =:= "or") orelse
    maps:is_key(S, Tpset) orelse
    (not al_null(xae_mod_lookup_type_arity(S, Typs, Aliases, Modmap)))))
        end
    end.

%% True for an `(or T1 T2 ...)` union of types: every member `nil`, a symbol, a quoted singleton, a nested union or an
%% application of a builtin or parameterized module type, never a predicate call. Mirrors `xa-ret-or-type-union-p`.
% -spec xae_mtp_or_type_p(any(), any(), any(), any()) -> boolean().
xae_mtp_or_type_p(P0, Typs, Aliases, Modmap) ->
    case al_truthy(xae_or_head_p(P0)) of
        true ->
            case al_truthy(xae_proper_list_p(P0)) of
                true ->
                    case (xae_proper_list_len_loop(al_cdr(P0), 0) >= 2) of
                        true ->
                            xae_mtp_or_args_p(al_cdr(P0), Typs, Aliases, Modmap);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Member loop of `xae-mtp-or-type-p`.
% -spec xae_mtp_or_args_p(any(), any(), any(), any()) -> boolean().
xae_mtp_or_args_p(Xs, Typs, Aliases, Modmap) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> true;
        false ->
            A = al_car(Xs),
            case ((A =:= nil orelse A =:= []) orelse
                is_atom(A) orelse
                al_truthy(xae_t12_quote_type_p(A)) orelse
                al_truthy(xae_mtp_or_type_p(A, Typs, Aliases, Modmap)) orelse
                ((is_list(A) andalso A =/= []) andalso
                    is_atom(al_car(A)) andalso
                    (not al_null(al_car(A))) andalso
                    (not al_truthy(xae_ret_pred_head_p(A))) andalso
                    (al_truthy(xae_known_type_sym_p(al_car(A))) orelse
                        al_truthy(xae_sym_bang_p(al_car(A))) orelse
                        al_truthy(begin
                            Ar = xae_mod_lookup_type_arity(string:lowercase(al_str(al_car(A))), Typs, Aliases, Modmap),
                            ((not (Ar =:= nil orelse Ar =:= [])) andalso (Ar > 0))
                        end)))) of
                true ->
                    xae_mtp_or_args_p(al_cdr(Xs), Typs, Aliases, Modmap);
                false -> nil
            end
    end.

%% Collects literal parameter names before rewriting refinements, leaving unquote holes opaque.
xae_mtp_params_scope(Ps, Sc) ->
    case (al_null((is_list(Ps) andalso Ps =/= [])) orelse al_truthy(xae_mtp_hole_p(Ps))) of
        true -> Sc;
        false -> xae_mtp_params_scope(al_cdr(Ps), xae_mtp_bind(al_car(Ps), Sc))
    end.

%% Rewrites template parameter types, in-scope refinements, and unquote holes, an unquoted typed name `(,p T)`
%% included (in the macro's lexical environment, as the compiler's `xa-mtp-params-loop` does).
xae_mtp_params_loop(Ps, Sc, Mlex, Env, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Ps) andalso Ps =/= [])) of
            true -> xae_mtp_rev_onto(Acc, Ps);
            false -> case al_truthy(xae_mtp_hole_p(Ps)) of
                true -> xae_mtp_rev_onto(Acc, xae_mtp_hole(Ps, Mlex, Env));
                false -> P = al_car(Ps),
                xae_mtp_params_loop(
                    al_cdr(Ps),
                    Sc,
                    Mlex,
                    Env,
                    al_cons(case al_truthy(xae_mtp_hole_p(P)) of
                        true -> xae_mtp_hole(P, Mlex, Env);
                        false -> case (is_list(P) andalso P =/= []) of
                            true -> Pn = case al_truthy(xae_mtp_hole_p(al_car(P))) of
                                true -> xae_mtp_hole(al_car(P), Mlex, Env);
                                false -> al_car(P)
                            end,
                            case al_pairp(al_cdr(al_cdr(P))) of
                                true -> [Pn, xae_mtp_rw_rtype(al_nth(1, P), Mlex, Env, Sc), xae_mtp_sub(al_nth(2, P), Sc, Mlex, Env)];
                                false -> [Pn, xae_mtp_rw_rtype(al_nth(1, P), Mlex, Env, Sc)]
                            end;
                            false -> P
                        end
                    end, Acc)
                )
            end
        end
    end.

%% Returns rewritten template parameters and their scope for the surrounding body and contracts.
xae_mtp_params(Ps, Sc, Mlex, Env) ->
    Psc = xae_mtp_params_scope(Ps, Sc),
    al_cons(xae_mtp_params_loop(Ps, Psc, Mlex, Env, nil), Psc).

%% Scope-aware template rewriter for (lambda params [-> RetType] body...), falling back to opaque on non-standard shapes.
xae_mtp_lambda(F, Sc, Mlex, Env) ->
    case (al_pairp(al_cdr(F)) andalso al_truthy(xae_mtp_params_ok(al_nth(1, F)))) of
        true ->
            Pr = xae_mtp_params(al_nth(1, F), Sc, Mlex, Env),
            After = al_cdr(al_cdr(F)),
            Hasret = ((is_list(After) andalso After =/= []) andalso
                is_atom(al_car(After)) andalso
                (string:lowercase(al_str(al_car(After))) =:= "->") andalso
                al_pairp(al_cdr(After)) andalso
                al_pairp(al_cdr(al_cdr(After)))),
            case al_truthy(Hasret) of
                true -> [al_car(F) | [al_car(Pr) | [al_car(After) | al_cons(xae_mtp_rw_ret(al_car(al_cdr(After)), al_cdr(Pr), Mlex, Env), xae_mtp_list(al_cdr(al_cdr(After)), al_cdr(Pr), Mlex, Env))]]];
                false -> [al_car(F) | al_cons(al_car(Pr), xae_mtp_list(After, al_cdr(Pr), Mlex, Env))]
            end;
        false -> xae_mtp_opaque(F, Mlex, Env)
    end.

%% Rewrites leading requires/ensures/decreases clauses of a template def body, scoping result only inside ensures.
xae_mtp_contracts_body(Xs, Sc, Mlex, Env, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> xae_mtp_rev_onto(Acc, Xs);
            false -> case al_truthy(xae_mtp_hole_p(Xs)) of
                true -> xae_mtp_rev_onto(Acc, xae_mtp_hole(Xs, Mlex, Env));
                false -> F = al_car(Xs),
                case al_truthy(xae_mtp_hole_p(F)) of
                    true -> xae_mtp_contracts_body(al_cdr(Xs), Sc, Mlex, Env, al_cons(xae_mtp_hole(F, Mlex, Env), Acc));
                    false -> case ((not al_null(al_cdr(Xs))) andalso (is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                        true -> Hn = string:lowercase(al_str(al_car(F))),
                        case (Hn =:= "ensures") of
                            true -> xae_mtp_contracts_body(
                                al_cdr(Xs),
                                Sc,
                                Mlex,
                                Env,
                                al_cons(al_cons(al_car(F), xae_mtp_list(al_cdr(F), al_put(Sc, "result", true), Mlex, Env)), Acc)
                            );
                            false -> case ((Hn =:= "requires") orelse (Hn =:= "decreases")) of
                                true -> xae_mtp_contracts_body(
                                    al_cdr(Xs),
                                    Sc,
                                    Mlex,
                                    Env,
                                    al_cons(al_cons(al_car(F), xae_mtp_list(al_cdr(F), Sc, Mlex, Env)), Acc)
                                );
                                false -> xae_mtp_list_loop(Xs, Sc, Mlex, Env, Acc)
                            end
                        end;
                        false -> xae_mtp_list_loop(Xs, Sc, Mlex, Env, Acc)
                    end
                end
            end
        end
    end.

%% (def name|(name tp1 ...) params [-> ret] [!caps] body...) emitted by a template: name/tparams belong to use site; params scope contracts/body (`result` only in return refinements and `ensures`).
xae_mtp_def(F, Sc, Mlex, Env) ->
    Hdr = case al_pairp(al_cdr(F)) of
        true -> al_nth(1, F);
        false -> nil
    end,
    After = case (al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F)))) of
        true -> al_cdr(al_cdr(al_cdr(F)));
        false -> nil
    end,
    Isdm = (string:lowercase(al_str(al_car(F))) =:= "defmacro"),
    case (al_pairp(al_cdr(F)) andalso
        al_pairp(al_cdr(al_cdr(F))) andalso
        al_truthy(xae_mtp_hdr_ok(Hdr)) andalso
        (is_atom(Hdr) orelse al_truthy(xae_mtp_hole_p(Hdr)) orelse (not al_truthy(Isdm))) andalso
        al_truthy(xae_mtp_params_ok(al_nth(2, F)))) of
        true ->
            Hasret = ((not al_truthy(Isdm)) andalso
                (is_list(After) andalso After =/= []) andalso
                is_atom(al_car(After)) andalso
                (string:lowercase(al_str(al_car(After))) =:= "->")),
            Retok = ((not al_truthy(Hasret)) orelse
                (al_pairp(al_cdr(After)) andalso al_pairp(al_cdr(al_cdr(After))))),
            case (not al_truthy(Retok)) of
                true -> xae_mtp_opaque(F, Mlex, Env);
                false ->
                    Tpset = case ((is_list(Hdr) andalso Hdr =/= []) andalso (not al_truthy(xae_mtp_hole_p(Hdr)))) of
                        true -> xae_mtp_hdr_tpset(al_cdr(Hdr), #{});
                        false -> #{}
                    end,
                    Env1 = xae_mod_env_with_tpset(Env, Tpset),
                    Pr = xae_mtp_params(al_nth(2, F), Sc, Mlex, Env1),
                    Bsc = al_cdr(Pr),
                    Nhdr = xae_mtp_rw_hdr(Hdr, Mlex, Env),
                    Nret = case al_truthy(Hasret) of
                        true -> xae_mtp_rw_ret(al_car(al_cdr(After)), al_put(Bsc, "result", true), Mlex, Env1);
                        false -> nil
                    end,
                    After1 = case al_truthy(Hasret) of
                        true -> al_cdr(al_cdr(After));
                        false -> After
                    end,
                    Hascap = case (not al_truthy(Isdm)) of
                        true ->
                            case (is_list(After1) andalso After1 =/= []) of
                                true ->
                                    case al_pairp(al_cdr(After1)) of
                                        true ->
                                            case xae_sym_bang_p(al_car(After1)) of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    case al_pairp(al_car(After1)) of
                                                        true ->
                                                            xae_sym_bang_p(al_car(al_car(After1)));
                                                        false -> nil
                                                    end
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Rem = case al_truthy(Hascap) of
                        true -> al_cdr(After1);
                        false -> After1
                    end,
                    Nbody = case al_truthy(Isdm) of
                        true -> xae_mtp_list(Rem, Bsc, Mlex, Env1);
                        false -> xae_mtp_contracts_body(Rem, Bsc, Mlex, Env1, nil)
                    end,
                    Wcap = case al_truthy(Hascap) of
                        true -> al_cons(al_car(After1), Nbody);
                        false -> Nbody
                    end,
                    Nrest = case al_truthy(Hasret) of
                        true -> [al_car(After) | al_cons(Nret, Wcap)];
                        false -> Wcap
                    end,
                    [al_car(F) | [Nhdr | al_cons(al_car(Pr), Nrest)]]
            end;
        false -> xae_mtp_opaque(F, Mlex, Env)
    end.

%% Validates that a template let/let* binding list has standard symbol, hole, or (lhs init) entries.
xae_mtp_bnds_ok(Bnds) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> true;
        false -> case al_null((is_list(Bnds) andalso Bnds =/= [])) of
            true -> nil;
            false -> B = al_car(Bnds),
            case ((is_atom(B) andalso (not (B =:= nil orelse B =:= []))) orelse
                al_truthy(xae_mtp_hole_p(B)) orelse
                ((is_list(B) andalso B =/= []) andalso
                    al_truthy(xae_proper_list_p(B)) andalso
                    al_pairp(al_cdr(B)) andalso
                    al_null(al_cdr(al_cdr(B))) andalso
                    (is_atom(al_car(B)) orelse
                        al_truthy(xae_mtp_hole_p(al_car(B))) orelse
                        (al_pairp(al_car(B)) andalso
                            (is_atom(al_car(al_car(B))) orelse al_truthy(xae_mtp_hole_p(al_car(al_car(B))))) andalso
                            al_pairp(al_cdr(al_car(B))) andalso
                            al_null(al_cdr(al_cdr(al_car(B)))))))) of
                true -> xae_mtp_bnds_ok(al_cdr(Bnds));
                false -> nil
            end
        end
    end.

%% rewrite the inits of a let-style binding list; returns (rewritten-bindings . scope-for-body). A typed binder's spec
%% sees the binder itself as well (`xae-mod-rw-bnd-pair`).
xae_mtp_bnds_loop(Bnds, Sc, Isstar, Nsc, Mlex, Env, Acc) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> al_cons(lists:reverse(Acc), Nsc);
        false -> B = al_car(Bnds),
        case al_truthy(xae_mtp_hole_p(B)) of
            true -> xae_mtp_bnds_loop(
                al_cdr(Bnds),
                Sc,
                Isstar,
                Nsc,
                Mlex,
                Env,
                al_cons(xae_mtp_hole(B, Mlex, Env), Acc)
            );
            false -> case (is_list(B) andalso B =/= []) of
                true -> Lhs = al_car(B),
                Init = xae_mtp_sub(
                    al_nth(1, B),
                    case al_truthy(Isstar) of
                        true -> Nsc;
                        false -> Sc
                    end,
                    Mlex,
                    Env
                ),
                Nlhs = case al_truthy(xae_mtp_hole_p(Lhs)) of
                    true -> xae_mtp_hole(Lhs, Mlex, Env);
                    false -> case (is_list(Lhs) andalso Lhs =/= []) of
                        true -> [
                            case al_truthy(xae_mtp_hole_p(al_car(Lhs))) of
                                true -> xae_mtp_hole(al_car(Lhs), Mlex, Env);
                                false -> al_car(Lhs)
                            end,
                            xae_mtp_rw_rtype(
                                al_nth(1, Lhs),
                                Mlex,
                                Env,
                                xae_mtp_bind(
                                    Lhs,
                                    case al_truthy(Isstar) of
                                        true -> Nsc;
                                        false -> Sc
                                    end
                                )
                            )
                        ];
                        false -> Lhs
                    end
                end,
                xae_mtp_bnds_loop(
                    al_cdr(Bnds),
                    Sc,
                    Isstar,
                    xae_mtp_bind(Lhs, Nsc),
                    Mlex,
                    Env,
                    al_cons([Nlhs, Init], Acc)
                );
                false -> xae_mtp_bnds_loop(al_cdr(Bnds), Sc, Isstar, xae_mtp_bind(B, Nsc), Mlex, Env, al_cons(B, Acc))
            end
        end
    end.

%% Scope-aware template rewriter for let/let*/par-let, propagating sequential vs parallel binder scopes.
xae_mtp_let(F, Sc, Mlex, Env) ->
    Bnds = al_nth(1, F),
    case al_null(al_pairp(al_cdr(F))) of
        true -> xae_mtp_opaque(F, Mlex, Env);
        false -> case al_truthy(xae_mtp_hole_p(Bnds)) of
            true -> [al_car(F) | al_cons(xae_mtp_hole(Bnds, Mlex, Env), xae_mtp_list(al_cdr(al_cdr(F)), Sc, Mlex, Env))];
            false -> case al_truthy(xae_mtp_bnds_ok(Bnds)) of
                true -> Isstar = (string:lowercase(al_str(al_car(F))) =:= "let*"),
                Br = xae_mtp_bnds_loop(Bnds, Sc, Isstar, Sc, Mlex, Env, nil),
                [al_car(F) | al_cons(al_car(Br), xae_mtp_list(al_cdr(al_cdr(F)), al_cdr(Br), Mlex, Env))];
                false -> xae_mtp_opaque(F, Mlex, Env)
            end
        end
    end.

%% Scope-aware template rewriter for (bind/mv-let vars producer body...), scoping vars only over body.
xae_mtp_bind_form(F, Sc, Mlex, Env) ->
    case (al_pairp(al_cdr(F)) andalso
        al_pairp(al_cdr(al_cdr(F))) andalso
        al_truthy(xae_mtp_params_ok(al_nth(1, F)))) of
        true ->
            Pr = xae_mtp_params(al_nth(1, F), Sc, Mlex, Env),
            [al_car(F) | [al_car(Pr) | al_cons(xae_mtp_sub(al_nth(2, F), Sc, Mlex, Env), xae_mtp_list(al_cdr(al_cdr(al_cdr(F))), al_cdr(Pr), Mlex, Env))]];
        false -> xae_mtp_opaque(F, Mlex, Env)
    end.

%% Rewrites template cond clauses while preserving unquote holes and dotted tails.
xae_mtp_cond_cls(Cls, Sc, Mlex, Env, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Cls) andalso Cls =/= [])) of
            true -> xae_mtp_rev_onto(Acc, Cls);
            false -> case al_truthy(xae_mtp_hole_p(Cls)) of
                true -> xae_mtp_rev_onto(Acc, xae_mtp_hole(Cls, Mlex, Env));
                false -> Cl = al_car(Cls),
                xae_mtp_cond_cls(
                    al_cdr(Cls),
                    Sc,
                    Mlex,
                    Env,
                    al_cons(case al_truthy(xae_mtp_hole_p(Cl)) of
                        true -> xae_mtp_hole(Cl, Mlex, Env);
                        false -> xae_mtp_list(Cl, Sc, Mlex, Env)
                    end, Acc)
                )
            end
        end
    end.

%% Rewrites template case clauses keeping datum keys opaque (holes only) and rewriting arm bodies.
xae_mtp_case_cls(Cls, Sc, Mlex, Env, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Cls) andalso Cls =/= [])) of
            true -> xae_mtp_rev_onto(Acc, Cls);
            false -> case al_truthy(xae_mtp_hole_p(Cls)) of
                true -> xae_mtp_rev_onto(Acc, xae_mtp_hole(Cls, Mlex, Env));
                false -> Cl = al_car(Cls),
                xae_mtp_case_cls(
                    al_cdr(Cls),
                    Sc,
                    Mlex,
                    Env,
                    al_cons(case al_truthy(xae_mtp_hole_p(Cl)) of
                        true -> xae_mtp_hole(Cl, Mlex, Env);
                        false -> case (is_list(Cl) andalso Cl =/= []) of
                            true -> al_cons(xae_mtp_opaque(al_car(Cl), Mlex, Env), xae_mtp_list(al_cdr(Cl), Sc, Mlex, Env));
                            false -> Cl
                        end
                    end, Acc)
                )
            end
        end
    end.

%% Iteratively detects whether a match pattern contains any unquote/unquote-splicing hole.
xae_mtp_pat_has_hole(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case al_truthy(xae_mtp_hole_p(al_car(Stk))) of
            true -> true;
            false -> case al_pairp(al_car(Stk)) of
                true -> xae_mtp_pat_has_hole([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))]);
                false -> xae_mtp_pat_has_hole(al_cdr(Stk))
            end
        end
    end.

%% Variables an opaque (hole-carrying) pattern may bind: every binder symbol (including record pun `(:k)` and
%% `(: pat T)` / `(:k :opt pat [dflt])`) except list heads, quoted data, `_`, `t`, and `nil`.
xae_mtp_pat_syms(Stk, Sc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Sc;
        false -> case is_atom(al_car(Stk)) of
            true -> S = string:lowercase(al_str(al_car(Stk))),
            case (al_null(al_car(Stk)) orelse (S =:= "_") orelse (S =:= "t")) of
                true -> xae_mtp_pat_syms(al_cdr(Stk), Sc);
                false -> xae_mtp_pat_syms(al_cdr(Stk), al_put(Sc, S, true))
            end;
            false -> case al_pairp(al_car(Stk)) of
                true -> P = al_car(Stk),
                Rem = al_cdr(Stk),
                case (is_atom(al_car(P)) andalso (not al_null(al_car(P)))) of
                    true ->
                        Hs = string:lowercase(al_str(al_car(P))),
                        case ((Hs =:= "quote") orelse (Hs =:= "__xa_vec_lit")) of
                            true -> xae_mtp_pat_syms(Rem, Sc);
                            false -> case ((Hs =:= ":") andalso al_pairp(al_cdr(P))) of
                                true -> xae_mtp_pat_syms(al_cons(al_car(al_cdr(P)), Rem), Sc);
                                false -> case ((al_len(Hs) > 1) andalso (al_at(Hs, 0) =:= 58)) of
                                    true -> case al_null(al_cdr(P)) of
                                        true -> Pun = al_sub(Hs, 1, al_len(Hs)),
                                        case ((Pun =:= "_") orelse (Pun =:= "t") orelse (Pun =:= "nil")) of
                                            true -> xae_mtp_pat_syms(Rem, Sc);
                                            false -> xae_mtp_pat_syms(Rem, al_put(Sc, Pun, true))
                                        end;
                                        false -> case (al_pairp(al_cdr(P)) andalso
                                            is_atom(al_car(al_cdr(P))) andalso
                                            (string:lowercase(al_str(al_car(al_cdr(P)))) =:= ":opt") andalso
                                            al_pairp(al_cdr(al_cdr(P)))) of
                                            true -> xae_mtp_pat_syms(al_cons(al_car(al_cdr(al_cdr(P))), Rem), Sc);
                                            false -> xae_mtp_pat_syms(al_cons(al_cdr(P), Rem), Sc)
                                        end
                                    end;
                                    false -> xae_mtp_pat_syms(al_cons(al_cdr(P), Rem), Sc)
                                end
                            end
                        end;
                    false -> xae_mtp_pat_syms([al_car(P) | al_cons(al_cdr(P), Rem)], Sc)
                end;
                false -> xae_mtp_pat_syms(al_cdr(Stk), Sc)
            end
        end
    end.

%% Rewrites template match/recv-match clauses (including :after and hole-carrying patterns) with per-arm scopes.
xae_mtp_match_cls(Cls, Isrecv, Sc, Mlex, Env, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null((is_list(Cls) andalso Cls =/= [])) of
            true -> xae_mtp_rev_onto(Acc, Cls);
            false -> case al_truthy(xae_mtp_hole_p(Cls)) of
                true -> xae_mtp_rev_onto(Acc, xae_mtp_hole(Cls, Mlex, Env));
                false -> Cl = al_car(Cls),
                xae_mtp_match_cls(
                    al_cdr(Cls),
                    Isrecv,
                    Sc,
                    Mlex,
                    Env,
                    al_cons(case al_truthy(xae_mtp_hole_p(Cl)) of
                        true -> xae_mtp_hole(Cl, Mlex, Env);
                        false -> case al_null((is_list(Cl) andalso Cl =/= [])) of
                            true -> Cl;
                            false -> case (al_truthy(Isrecv) andalso
                                al_pairp(al_car(Cl)) andalso
                                is_atom(al_car(al_car(Cl))) andalso
                                (string:lowercase(al_str(al_car(al_car(Cl)))) =:= ":after") andalso
                                al_pairp(al_cdr(al_car(Cl)))) of
                                true -> al_cons([al_car(al_car(Cl)), xae_mtp_sub(al_nth(1, al_car(Cl)), Sc, Mlex, Env)], xae_mtp_list(al_cdr(Cl), Sc, Mlex, Env));
                                false -> case al_truthy(xae_mtp_pat_has_hole([al_car(Cl)])) of
                                    true -> al_cons(xae_mtp_opaque(al_car(Cl), Mlex, Env), xae_mtp_list(al_cdr(Cl), xae_mtp_pat_syms([al_car(Cl)], Sc), Mlex, Env));
                                    false -> Pr = xae_mod_pat_eval(al_car(Cl), nil, Env, Sc),
                                    al_cons(al_car(Pr), xae_mtp_list(al_cdr(Cl), al_cdr(Pr), Mlex, Env))
                                end
                            end
                        end
                    end, Acc)
                )
            end
        end
    end.

%% Qualifies a macro-template call head, rewriting unshadowed control/effectful builtins to unshadowable __xa_b_* aliases.
xae_mtp_call_head(S, Sc, Env) ->
    R = xae_mtp_sym(S, Sc, Env),
    case (is_atom(R) andalso (R =:= S) andalso (not (S =:= nil orelse S =:= []))) of
        true ->
            Nm = string:lowercase(al_str(S)),
            case (al_null(maps:is_key(Nm, Sc)) andalso al_truthy(xae_mtp_shielded_bi_p(Nm))) of
                true -> al_sym(("__xa_b_" ++ Nm));
                false -> R
            end;
        false -> R
    end.

%% Scope-aware template rewriter for (if-some/when-some bnds body...), scoping binders over then/body only.
xae_mtp_some_form(F, IsIf, Sc, Mlex, Env) ->
    case al_null(al_pairp(al_cdr(F))) of
        true -> xae_mtp_opaque(F, Mlex, Env);
        false ->
            Spec = al_nth(1, F),
            Rest = al_cdr(al_cdr(F)),
            case al_truthy(xae_mtp_hole_p(Spec)) of
                true -> [al_car(F) | al_cons(xae_mtp_hole(Spec, Mlex, Env), xae_mtp_list(Rest, Sc, Mlex, Env))];
                false -> case ((is_list(Spec) andalso Spec =/= []) andalso
                    (is_atom(al_car(Spec)) orelse al_truthy(xae_mtp_hole_p(al_car(Spec)))) andalso
                    al_truthy(xae_proper_list_p(Spec)) andalso
                    (xae_proper_list_len_loop(Spec, 0) =:= 2)) of
                    true -> Br = xae_mtp_bnds_loop([Spec], Sc, true, Sc, Mlex, Env, nil),
                    Nspec = al_car(al_car(Br)),
                    Bsc = al_cdr(Br),
                    case (al_truthy(IsIf) andalso (is_list(Rest) andalso Rest =/= [])) of
                        true -> [al_car(F) | [Nspec | al_cons(xae_mtp_sub(al_car(Rest), Bsc, Mlex, Env), xae_mtp_list(al_cdr(Rest), Sc, Mlex, Env))]];
                        false -> [al_car(F) | al_cons(Nspec, xae_mtp_list(Rest, Bsc, Mlex, Env))]
                    end;
                    false -> case ((is_list(Spec) andalso Spec =/= []) andalso al_truthy(xae_mtp_bnds_ok(Spec))) of
                        true -> Br_1 = xae_mtp_bnds_loop(Spec, Sc, true, Sc, Mlex, Env, nil),
                        Bsc_1 = al_cdr(Br_1),
                        case (al_truthy(IsIf) andalso (is_list(Rest) andalso Rest =/= [])) of
                            true -> [al_car(F) | [al_car(Br_1) | al_cons(xae_mtp_sub(al_car(Rest), Bsc_1, Mlex, Env), xae_mtp_list(al_cdr(Rest), Sc, Mlex, Env))]];
                            false -> [al_car(F) | al_cons(al_car(Br_1), xae_mtp_list(Rest, Bsc_1, Mlex, Env))]
                        end;
                        false -> xae_mtp_opaque(F, Mlex, Env)
                    end
                end
            end
    end.

%% Scope-aware template rewriter for (if-match/when-match pat scrut body...), scoping pattern binders over then/body only.
xae_mtp_ifmatch_form(F, IsIf, Sc, Mlex, Env) ->
    case (al_null(al_pairp(al_cdr(F))) orelse al_null(al_pairp(al_cdr(al_cdr(F))))) of
        true -> xae_mtp_opaque(F, Mlex, Env);
        false ->
            Pat = al_nth(1, F),
            Nscrut = xae_mtp_sub(al_nth(2, F), Sc, Mlex, Env),
            Rest = al_cdr(al_cdr(al_cdr(F))),
            Pr = case al_truthy(xae_mtp_pat_has_hole([Pat])) of
                true -> al_cons(xae_mtp_opaque(Pat, Mlex, Env), xae_mtp_pat_syms([Pat], Sc));
                false -> xae_mod_pat_eval(Pat, nil, Env, Sc)
            end,
            Npat = al_car(Pr),
            Psc = al_cdr(Pr),
            case (al_truthy(IsIf) andalso (is_list(Rest) andalso Rest =/= [])) of
                true -> [al_car(F) | [Npat | [Nscrut | al_cons(xae_mtp_sub(al_car(Rest), Psc, Mlex, Env), xae_mtp_list(al_cdr(Rest), Sc, Mlex, Env))]]];
                false -> [al_car(F) | [Npat | al_cons(Nscrut, xae_mtp_list(Rest, Psc, Mlex, Env))]]
            end
    end.

%% Main scope-aware quasiquote template rewriter qualifying free module symbols without capturing template binders.
xae_mtp_expr(F, Sc, Mlex, Env) ->
    case (is_tuple(F) andalso element(1, F) =:= al_vec) of
        true -> xae_mtp_opaque(F, Mlex, Env);
        false -> case al_null((is_list(F) andalso F =/= [])) of
            true -> case (is_atom(F) andalso (not (F =:= nil orelse F =:= []))) of
                true -> xae_mtp_sym(F, Sc, Env);
                false -> F
            end;
            false -> case al_truthy(xae_mtp_hole_p(F)) of
                true -> xae_mtp_hole(F, Mlex, Env);
                false -> case al_null(xae_proper_list_p(F)) of
                    true -> xae_mtp_opaque(F, Mlex, Env);
                    false -> case al_null(is_atom(al_car(F))) of
                        true -> xae_mtp_list(F, Sc, Mlex, Env);
                        false -> Hn = string:lowercase(al_str(al_car(F))),
                        case ((Hn =:= "quote") orelse
                            (Hn =:= "__xa_vec_lit") orelse
                            (Hn =:= "quasiquote") orelse
                            (Hn =:= "unquote") orelse
                            (Hn =:= "unquote-splicing") orelse
                            (Hn =:= "struct") orelse
                            (Hn =:= "defstruct") orelse
                            (Hn =:= "data") orelse
                            (Hn =:= "type") orelse
                            (Hn =:= "module") orelse
                            (Hn =:= "import") orelse
                            (Hn =:= "export")) of
                            true -> xae_mtp_opaque(F, Mlex, Env);
                            false -> case ((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) of
                                true -> xae_mtp_let(F, Sc, Mlex, Env);
                                false -> case (Hn =:= "lambda") of
                                    true -> xae_mtp_lambda(F, Sc, Mlex, Env);
                                    false -> case ((Hn =:= "bind") orelse (Hn =:= "mv-let")) of
                                        true -> xae_mtp_bind_form(F, Sc, Mlex, Env);
                                        false -> case ((Hn =:= "if-some") orelse (Hn =:= "when-some")) of
                                            true -> xae_mtp_some_form(F, (Hn =:= "if-some"), Sc, Mlex, Env);
                                            false -> case ((Hn =:= "if-match") orelse (Hn =:= "when-match")) of
                                                true -> xae_mtp_ifmatch_form(F, (Hn =:= "if-match"), Sc, Mlex, Env);
                                                false -> case ((Hn =:= "def") orelse
                                                    (Hn =:= "defun") orelse
                                                    (Hn =:= "def-") orelse
                                                    (Hn =:= "defun-local") orelse
                                                    (Hn =:= "defmacro")) of
                                                    true -> xae_mtp_def(F, Sc, Mlex, Env);
                                                    false -> case (Hn =:= "cond") of
                                                        true -> al_cons(al_car(F), xae_mtp_cond_cls(al_cdr(F), Sc, Mlex, Env, nil));
                                                        false -> case (Hn =:= "case") of
                                                            true -> case al_pairp(al_cdr(F)) of
                                                                true -> [al_car(F) | al_cons(xae_mtp_sub(al_nth(1, F), Sc, Mlex, Env), xae_mtp_case_cls(al_cdr(al_cdr(F)), Sc, Mlex, Env, nil))];
                                                                false -> F
                                                            end;
                                                            false -> case (Hn =:= "match") of
                                                                true -> case al_pairp(al_cdr(F)) of
                                                                    true -> [al_car(F) | al_cons(xae_mtp_sub(al_nth(1, F), Sc, Mlex, Env), xae_mtp_match_cls(al_cdr(al_cdr(F)), nil, Sc, Mlex, Env, nil))];
                                                                    false -> F
                                                                end;
                                                                false -> case (Hn =:= "recv-match") of
                                                                    true -> al_cons(al_car(F), xae_mtp_match_cls(al_cdr(F), true, Sc, Mlex, Env, nil));
                                                                    false -> case ((Hn =:= "if") orelse
                                                                        (Hn =:= "and") orelse
                                                                        (Hn =:= "or") orelse
                                                                        (Hn =:= "progn") orelse
                                                                        (Hn =:= "__xa_while") orelse
                                                                        (Hn =:= "catch-return") orelse
                                                                        (Hn =:= "return-val") orelse
                                                                        (Hn =:= "values") orelse
                                                                        (Hn =:= "with-arena") orelse
                                                                        (Hn =:= "future") orelse
                                                                        (Hn =:= "->>")) of
                                                                        true -> al_cons(al_car(F), xae_mtp_list(al_cdr(F), Sc, Mlex, Env));
                                                                        false -> al_cons(xae_mtp_call_head(al_car(F), Sc, Env), xae_mtp_list(al_cdr(F), Sc, Mlex, Env))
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

%% names a template defines itself (def/defun/defmacro heads at any depth): they belong to the use site
xae_mtp_def_names(Stk, Sc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Sc;
        false -> case al_null(al_pairp(al_car(Stk))) of
            true -> xae_mtp_def_names(al_cdr(Stk), Sc);
            false -> X = al_car(Stk),
            Hd = al_car(X),
            Hn = case is_atom(Hd) of
                true -> string:lowercase(al_str(Hd));
                false -> ""
            end,
            Dnm = case (((Hn =:= "def") orelse
                    (Hn =:= "defun") orelse
                    (Hn =:= "def-") orelse
                    (Hn =:= "defun-local") orelse
                    (Hn =:= "defmacro")) andalso
                al_pairp(al_cdr(X))) of
                true -> xae_def_hdr_name(al_nth(1, X));
                false -> nil
            end,
            Sc2 = case (not (Dnm =:= nil orelse Dnm =:= [])) of
                true -> al_put(Sc, string:lowercase(al_str(Dnm)), true);
                false -> Sc
            end,
            xae_mtp_def_names([al_car(X) | al_cons(al_cdr(X), al_cdr(Stk))], Sc2)
        end
    end.

%% Entry point for hygienic module template rewriting, pre-seeding scope with use-site def names in the template.
xae_mod_tpl_root(Form, Mlex, Env) ->
    xae_mtp_expr(Form, xae_mtp_def_names([Form], #{}), Mlex, Env).

%% Rewrites expressions inside unquote holes within a quasiquoted vector literal.
xae_mod_rw_qq_vec(V, I, N, Depth, Lex, Env, Acc) ->
    case (I >= N) of
        true -> al_apply(vec, lists:reverse(Acc));
        false ->
            xae_mod_rw_qq_vec(
                V,
                al_wrap((I + 1)),
                N,
                Depth,
                Lex,
                Env,
                al_cons(xae_mod_rw_qq(al_at(V, I), Depth, Lex, Env), Acc)
            )
    end.

%% Non-template quasiquote rewriter that leaves template data untouched and rewrites only depth-0 unquote holes.
xae_mod_rw_qq(Form, Depth, Lex, Env) ->
    case (is_tuple(Form) andalso element(1, Form) =:= al_vec) of
        true -> xae_mod_rw_qq_vec(Form, 0, al_len(Form), Depth, Lex, Env, nil);
        false -> case (not (is_list(Form) andalso Form =/= [])) of
            true -> Form;
            false -> Hd = al_car(Form),
            Tl = al_cdr(Form),
            case (is_atom(Hd) andalso
                ((string:lowercase(al_str(Hd)) =:= "unquote") orelse
                    (string:lowercase(al_str(Hd)) =:= "unquote-splicing")) andalso
                (is_list(Tl) andalso Tl =/= []) andalso
                al_null(al_cdr(Tl))) of
                true -> case (Depth =:= 0) of
                    true -> [Hd, xae_mod_rw_expr(al_car(Tl), Lex, Env)];
                    false -> [Hd, xae_mod_rw_qq(al_car(Tl), al_wrap((Depth - 1)), Lex, Env)]
                end;
                false -> case (is_atom(Hd) andalso
                    (string:lowercase(al_str(Hd)) =:= "quasiquote") andalso
                    (is_list(Tl) andalso Tl =/= []) andalso
                    al_null(al_cdr(Tl))) of
                    true -> [Hd, xae_mod_rw_qq(al_car(Tl), al_wrap((Depth + 1)), Lex, Env)];
                    false -> al_cons(xae_mod_rw_qq(Hd, Depth, Lex, Env), xae_mod_rw_qq(Tl, Depth, Lex, Env))
                end
            end
        end
    end.

%% macro-time code (a defmacro body, a macro-time helper copy) calls a flowing module helper through its
%% macro-time copy `<mod>/__xa_mh_<name>`; the helper's own run-time definition is never altered
xae_mod_rw_csym(S, Lex, Env, Callp) ->
    R = xae_mod_rw_sym(S, Lex, nil, Env),
    case (al_truthy(Callp) andalso
        (al_len(Env) > 10) andalso
        (not al_null(al_at(Env, 7))) andalso
        (not al_null(al_at(Env, 0))) andalso
        is_atom(S) andalso
        (not (S =:= nil orelse S =:= []))) of
        true ->
            Nm = string:lowercase(al_str(S)),
            case ((not maps:is_key(Nm, Lex)) andalso
                maps:is_key(Nm, al_at(Env, 10)) andalso
                (string:lowercase(al_str(R)) =:= (al_at(Env, 0) ++ "/" ++ Nm))) of
                true -> al_sym((al_at(Env, 0) ++ "/__xa_mh_" ++ Nm));
                false -> R
            end;
        false -> R
    end.

%% A let-shaped datum is rewritten as a binding form only if every entry is (lhs rhs).
xae_mod_bnds_pair_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> B = al_car(Xs),
            case (is_list(B) andalso B =/= []) of
                true ->
                    case al_pairp(al_cdr(B)) of
                        true ->
                            case al_null(al_cdr(al_cdr(B))) of
                                true ->
                                    xae_mod_bnds_pair_list_p(al_cdr(Xs));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% Clause walkers require a proper list of nonempty proper clauses, not raw macro data.
xae_mod_all_proper_pairs_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case (al_pairp(al_car(Xs)) andalso al_truthy(xae_proper_list_p(al_car(Xs)))) of
                true -> xae_mod_all_proper_pairs_p(al_cdr(Xs));
                false -> nil
            end
        end
    end.

%% Rewrites module expressions without applying special-form walkers to opaque macro arguments.
xae_mod_rw_expr(Expr, Lex, Env) ->
    case (not (is_list(Expr) andalso Expr =/= [])) of
        true -> case is_atom(Expr) of
            true -> xae_mod_rw_csym(Expr, Lex, Env, true);
            false -> Expr
        end;
        false -> case (not al_truthy(xae_proper_list_p(al_cdr(Expr)))) of
            true -> Expr;
            false -> Hd = al_car(Expr),
            Args = al_cdr(Expr),
            case (not is_atom(Hd)) of
                true -> xae_mod_rw_exprs(Expr, Lex, Env);
                false ->
                    Hn = string:lowercase(al_str(Hd)),
                    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                        true -> case ((Hn =:= "quote") andalso
                            (al_len(Env) > 7) andalso
                            (not al_null(al_at(Env, 7))) andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            al_truthy(xae_mfl_memq(Expr, al_at(Env, 8)))) of
                            true -> [Hd, xae_mtp_sym(al_car(Args), #{}, Env)];
                            false -> Expr
                        end;
                        false -> case (Hn =:= "quasiquote") of
                            true -> case (not ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args)))) of
                                true -> xae_raise("Malformed quasiquote: expects 1 argument");
                                false ->
                                    [
                                        Hd,
                                        case ((al_len(Env) > 7) andalso
                                            (not al_null(al_at(Env, 7))) andalso
                                            al_truthy(xae_mfl_memq(Expr, al_at(Env, 8)))) of
                                            true -> xae_mod_tpl_root(al_car(Args), Lex, Env);
                                            false -> xae_mod_rw_qq(al_car(Args), 0, Lex, Env)
                                        end
                                    ]
                            end;
                            false -> case (Hn =:= "module") of
                                true -> xae_raise("Module error: module must be at top level");
                                false -> case (Hn =:= "import") of
                                    true -> xae_raise("Module error: (import ...) is only allowed at top level or inside (module ...)");
                                    false -> case (((Hn =:= "let") orelse (Hn =:= "par-let") orelse (Hn =:= "let*")) andalso
                                        (is_list(Args) andalso Args =/= []) andalso
                                        al_truthy(xae_mod_bnds_pair_list_p(al_car(Args)))) of
                                        true -> Br = xae_mod_rw_let_bnds(al_car(Args), Lex, Lex, (Hn =:= "let*"), Env, nil),
                                        Rbnds = al_car(Br),
                                        Blex = al_cdr(Br),
                                        [Hd | al_cons(Rbnds, xae_mod_rw_exprs(al_cdr(Args), Blex, Env))];
                                        false -> case (((Hn =:= "mv-let") orelse (Hn =:= "bind")) andalso
                                            (is_list(Args) andalso Args =/= []) andalso
                                            al_pairp(al_cdr(Args)) andalso
                                            al_truthy(xae_proper_list_p(al_car(Args)))) of
                                            true -> Pr = xae_mod_rw_params(al_car(Args), Lex, Env),
                                            Nbnds = al_car(Pr),
                                            Nlex = al_cdr(Pr),
                                            [Hd | [Nbnds | al_cons(xae_mod_rw_expr(al_car(al_cdr(Args)), Lex, Env), xae_mod_rw_exprs(al_cdr(al_cdr(Args)), Nlex, Env))]];
                                            false -> case ((Hn =:= "lambda") andalso
                                                (is_list(Args) andalso Args =/= []) andalso
                                                al_truthy(xae_proper_list_p(al_car(Args)))) of
                                                true -> Pr_1 = xae_mod_rw_params(al_car(Args), Lex, Env),
                                                Nparams = al_car(Pr_1),
                                                Nlex_1 = al_cdr(Pr_1),
                                                After = al_cdr(Args),
                                                Hasret = ((is_list(After) andalso After =/= []) andalso
                                                    is_atom(al_car(After)) andalso
                                                    (string:lowercase(al_str(al_car(After))) =:= "->") andalso
                                                    al_pairp(al_cdr(After))),
                                                case al_truthy(Hasret) of
                                                    true ->
                                                        Nret = xae_mod_rw_ret_sig(al_car(al_cdr(After)), Nlex_1, Env),
                                                        [Hd | [Nparams | [al_car(After) | al_cons(Nret, xae_mod_rw_exprs(al_cdr(al_cdr(After)), Nlex_1, Env))]]];
                                                    false -> [Hd | al_cons(Nparams, xae_mod_rw_exprs(After, Nlex_1, Env))]
                                                end;
                                                false -> case ((Hn =:= "case") andalso
                                                    (is_list(Args) andalso Args =/= []) andalso
                                                    al_truthy(xae_mod_all_proper_pairs_p(al_cdr(Args)))) of
                                                    true -> [Hd | al_cons(xae_mod_rw_expr(al_car(Args), Lex, Env), xae_mod_rw_case_cls(al_cdr(Args), Lex, Env, nil))];
                                                    false -> case ((Hn =:= "cond") andalso al_truthy(xae_mod_all_proper_pairs_p(Args))) of
                                                        true -> al_cons(Hd, xae_mod_rw_cond_cls(Args, Lex, Env, nil));
                                                        false -> case ((Hn =:= "match") andalso
                                                            (is_list(Args) andalso Args =/= []) andalso
                                                            al_truthy(xae_mod_all_proper_pairs_p(al_cdr(Args)))) of
                                                            true -> [Hd | al_cons(xae_mod_rw_expr(al_car(Args), Lex, Env), xae_mod_rw_match_cls(al_cdr(Args), nil, Lex, Env, nil))];
                                                            false -> case ((Hn =:= "recv-match") andalso al_truthy(xae_mod_all_proper_pairs_p(Args))) of
                                                                true -> al_cons(Hd, xae_mod_rw_match_cls(Args, true, Lex, Env, nil));
                                                                false -> case (((Hn =:= "if-some") orelse (Hn =:= "when-some")) andalso
                                                                    (is_list(Args) andalso Args =/= []) andalso
                                                                    al_pairp(al_cdr(Args))) of
                                                                    true -> xae_t18_mod_rw_some(Hd, Hn, Args, Lex, Env);
                                                                    false -> case (((Hn =:= "if-match") orelse (Hn =:= "when-match")) andalso
                                                                        (is_list(Args) andalso Args =/= []) andalso
                                                                        al_pairp(al_cdr(Args)) andalso
                                                                        al_pairp(al_cdr(al_cdr(Args)))) of
                                                                        true -> xae_t18_mod_rw_ifmatch(Hd, Hn, Args, Lex, Env);
                                                                        false -> case (Hn =:= "pack-dyn") of
                                                                            true -> xae_t18b_mod_rw_pack_dyn(Hd, Args, Lex, Env);
                                                                            false -> case ((Hn =:= "if") orelse
                                                                                (Hn =:= "and") orelse
                                                                                (Hn =:= "or") orelse
                                                                                (Hn =:= "progn") orelse
                                                                                (Hn =:= "catch-return") orelse
                                                                                (Hn =:= "return-val") orelse
                                                                                (Hn =:= "values") orelse
                                                                                (Hn =:= "with-arena") orelse
                                                                                (Hn =:= "future") orelse
                                                                                (Hn =:= "->>") orelse
                                                                                (Hn =:= "let") orelse
                                                                                (Hn =:= "let*") orelse
                                                                                (Hn =:= "par-let") orelse
                                                                                (Hn =:= "mv-let") orelse
                                                                                (Hn =:= "bind") orelse
                                                                                (Hn =:= "lambda") orelse
                                                                                (Hn =:= "case") orelse
                                                                                (Hn =:= "cond") orelse
                                                                                (Hn =:= "match") orelse
                                                                                (Hn =:= "recv-match") orelse
                                                                                (Hn =:= "if-some") orelse
                                                                                (Hn =:= "when-some") orelse
                                                                                (Hn =:= "if-match") orelse
                                                                                (Hn =:= "when-match")) of
                                                                                true -> al_cons(Hd, xae_mod_rw_exprs(Args, Lex, Env));
                                                                                false -> case ((Hn =:= "setq") orelse (Hn =:= "defvar") orelse (Hn =:= "while")) of
                                                                                    true -> xae_raise(("Pure error: Alien is strictly pure; " ++ Hn ++ " is not supported"));
                                                                                    false -> Nhd = xae_mod_rw_csym(Hd, Lex, Env, xae_mfl_memq(Expr, al_at(Env, 8))),
                                                                                    al_cons(Nhd, xae_mod_rw_exprs(Args, Lex, Env))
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

%% Tail-recursively applies xae-mod-rw-expr across a list of expressions.
xae_mod_rw_exprs_loop(Xs, Lex, Env, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xae_mod_rw_exprs_loop(al_cdr(Xs), Lex, Env, al_cons(xae_mod_rw_expr(al_car(Xs), Lex, Env), Acc))
    end.

%% Rewrites a list of module expressions under the current lexical shadowing map.
xae_mod_rw_exprs(Xs, Lex, Env) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> xae_mod_rw_exprs_loop(Xs, Lex, Env, nil)
    end.

%% Merges local module type arities with exported types brought in via unqualified imports.
% -spec xae_mod_all_types_map(list()) -> xae_str_int_map().
xae_mod_all_types_map(Env) ->
    Typmap = al_at(Env, 2),
    Unqual = al_at(Env, 4),
    Modmap = al_at(Env, 6),
    xae_mod_collect_typs_unqual(maps:keys(Unqual), Unqual, Modmap, Typmap).

%% Populates a type-arity map with every unqualified-imported symbol that names an exported struct or data type.
% -spec xae_mod_collect_typs_unqual(xae_str_list(), #{string() => xae_str_pair()}, #{string() => list()}, xae_str_int_map()) -> xae_str_int_map().
xae_mod_collect_typs_unqual(Ks, Unqual, Modmap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            Tmod = al_car(maps:get(K, Unqual, nil)),
            case al_truthy(xae_mod_is_exported_type_p(Tmod, K, Modmap)) of
                true ->
                    Mrec = maps:get(Tmod, Modmap, nil),
                    Ar0 = case (Mrec =:= nil orelse Mrec =:= []) of
                        true -> 0;
                        false -> maps:get(K, al_at(Mrec, 2), nil)
                    end,
                    Ar = case is_number(Ar0) of
                        true -> Ar0;
                        false -> 0
                    end,
                    xae_mod_collect_typs_unqual(al_cdr(Ks), Unqual, Modmap, al_put(Acc, K, Ar));
                false -> xae_mod_collect_typs_unqual(al_cdr(Ks), Unqual, Modmap, Acc)
            end
    end.

%% Resolves the generic parameter arity of a local or alias/module-qualified type name.
xae_mod_lookup_type_arity(Hs, Typs, Aliases, Modmap) ->
    Sl = xae_mod_last_slash(Hs, 0, -1),
    case ((Sl > 0) andalso (al_wrap((Sl + 1)) < al_len(Hs))) of
        true ->
            Pfx = al_sub(Hs, 0, Sl),
            Mem = al_sub(Hs, al_wrap((Sl + 1)), al_len(Hs)),
            Ah = case (Aliases =:= nil orelse Aliases =:= []) of
                true -> nil;
                false -> maps:get(Pfx, Aliases, nil)
            end,
            Tm = case (Ah =:= nil orelse Ah =:= []) of
                true -> Pfx;
                false -> al_at(Ah, 0)
            end,
            Mrec = case (Modmap =:= nil orelse Modmap =:= []) of
                true -> nil;
                false -> maps:get(Tm, Modmap, nil)
            end,
            case (Mrec =:= nil orelse Mrec =:= []) of
                true -> nil;
                false -> maps:get(Mem, al_at(Mrec, 2), nil)
            end;
        false -> maps:get(Hs, Typs, nil)
    end.

%% Checks that every argument in a module-level compound type expression is a valid type expression.
xae_mod_type_expr_list_p(Xs, Typs, Aliases, Modmap, Tpset) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            al_truthy(xae_mod_type_expr_p(al_car(Xs), Typs, Aliases, Modmap, Tpset))) of
            true -> xae_mod_type_expr_list_p(al_cdr(Xs), Typs, Aliases, Modmap, Tpset);
            false -> nil
        end
    end.

%% Module-pass predicate distinguishing valid type expressions from return-type refinement pairs (T pred).
xae_mod_type_expr_p(Expr, Typs, Aliases, Modmap, Tpset) ->
    case is_atom(Expr) of
        true -> Ls = case al_truthy(xae_t21a_sym_amp_p(Expr)) of
            true -> al_sub(string:lowercase(al_str(Expr)), 1, al_len(al_str(Expr)));
            false -> xae_unbang_type_str(Expr)
        end,
        case xae_atomic_type_sym_p(Expr) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case case al_truthy(xae_sym_bang_p(Expr)) of true -> xae_type_fbip_base_p(Ls); false -> nil end of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        case maps:is_key(string:lowercase(al_str(Expr)), Tpset) of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                begin
                                    Ar = xae_mod_lookup_type_arity(Ls, Typs, Aliases, Modmap),
                                    ((not (Ar =:= nil orelse Ar =:= [])) andalso (Ar =:= 0))
                                end
                        end
                end
        end;
        false -> case al_truthy(xae_t12_quote_type_p(Expr)) of
            true -> (not al_null(xae_t12_singleton_name(Expr)));
            false -> case (al_truthy(xae_t12_refine_shape_p(Expr)) andalso
                al_truthy(xae_t12_mod_refine_base_arity_p(al_car(Expr), Typs, Aliases, Modmap, Tpset))) of
                true -> true;
                false -> case ((is_list(Expr) andalso Expr =/= []) andalso
                    (xae_proper_list_len_loop(Expr, 0) >= 0) andalso
                    is_atom(al_car(Expr)) andalso
                    (not al_null(al_car(Expr))) andalso
                    (not (al_car(Expr) =:= true))) of
                    true -> Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    RawS = string:lowercase(al_str(Hd)),
                    IsBang = xae_sym_bang_p(Hd),
                    S = xae_unbang_type_str(Hd),
                    N = xae_proper_list_len_loop(Args, 0),
                    case al_truthy(xae_t15_record_head_p(S)) of
                        true -> true;
                        false -> case (S =:= "dyn") of
                            true -> (N =:= 1);
                            false -> case (al_truthy(IsBang) andalso (S =:= "vec")) of
                                true -> case ((N =:= 1) orelse ((N =:= 2) andalso al_truthy(xae_vec_len_ok_p(al_car(al_cdr(Args)))))) of
                                    true ->
                                        xae_mod_type_expr_p(al_car(Args), Typs, Aliases, Modmap, Tpset);
                                    false -> nil
                                end;
                                false -> case (al_truthy(IsBang) andalso (S =:= "map")) of
                                    true -> case (N =:= 2) of
                                        true ->
                                            xae_mod_type_expr_list_p(Args, Typs, Aliases, Modmap, Tpset);
                                        false -> nil
                                    end;
                                    false -> case (al_truthy(IsBang) andalso al_truthy(xae_typed_vec_head_p(S))) of
                                        true -> case (N =:= 1) of true -> xae_vec_len_ok_p(al_car(Args)); false -> nil end;
                                        false -> case ((al_truthy(IsBang) orelse al_truthy(xae_t21a_sym_amp_p(Hd))) andalso
                                            al_truthy(begin
                                                Ar_1 = xae_mod_lookup_type_arity(al_sub(RawS, 1, al_len(RawS)), Typs, Aliases, Modmap),
                                                ((not (Ar_1 =:= nil orelse Ar_1 =:= [])) andalso (Ar_1 > 0) andalso (N =:= Ar_1))
                                            end)) of
                                            true -> xae_mod_type_expr_list_p(Args, Typs, Aliases, Modmap, Tpset);
                                            false -> case al_truthy(IsBang) of
                                                true -> nil;
                                                false -> case (S =:= "vec") of
                                                    true -> case ((N =:= 1) orelse ((N =:= 2) andalso al_truthy(xae_vec_len_ok_p(al_car(al_cdr(Args)))))) of
                                                        true ->
                                                            xae_mod_type_expr_p(al_car(Args), Typs, Aliases, Modmap, Tpset);
                                                        false -> nil
                                                    end;
                                                    false -> case al_truthy(xae_typed_vec_head_p(S)) of
                                                        true -> case (N =:= 1) of true -> xae_vec_len_ok_p(al_car(Args)); false -> nil end;
                                                        false -> case ((S =:= "list") orelse (S =:= "pvec") orelse (S =:= "?") orelse (S =:= "future")) of
                                                            true -> case (N =:= 1) of
                                                                true ->
                                                                    xae_mod_type_expr_p(al_car(Args), Typs, Aliases, Modmap, Tpset);
                                                                false -> nil
                                                            end;
                                                            false -> case ((S =:= "map") orelse (S =:= "pair")) of
                                                                true -> case (N =:= 2) of
                                                                    true ->
                                                                        xae_mod_type_expr_list_p(Args, Typs, Aliases, Modmap, Tpset);
                                                                    false -> nil
                                                                end;
                                                                false -> case ((S =:= "values") orelse (S =:= "tuple")) of
                                                                    true -> case (N >= 1) of
                                                                        true ->
                                                                            xae_mod_type_expr_list_p(Args, Typs, Aliases, Modmap, Tpset);
                                                                        false -> nil
                                                                    end;
                                                                    false -> case (S =:= "struct") of
                                                                        true -> case (N =:= 1) of
                                                                            true ->
                                                                                xae_mod_type_expr_p(al_car(Args), Typs, Aliases, Modmap, Tpset);
                                                                            false -> nil
                                                                        end;
                                                                        false -> case ((S =:= "fn") orelse (S =:= "function")) of
                                                                            true -> case ((N =:= 2) orelse ((N =:= 3) andalso al_truthy(xae_fn_eff_shape_p(al_nth(2, Args))))) of
                                                                                true ->
                                                                                    case (xae_proper_list_len_loop(al_car(Args), 0) >= 0) of
                                                                                        true ->
                                                                                            case al_truthy(xae_mod_type_expr_list_p(al_car(Args), Typs, Aliases, Modmap, Tpset)) of
                                                                                                true ->
                                                                                                    xae_mod_type_expr_p(al_car(al_cdr(Args)), Typs, Aliases, Modmap, Tpset);
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                            false -> Ar_2 = xae_mod_lookup_type_arity(RawS, Typs, Aliases, Modmap),
                                                                            case (not (Ar_2 =:= nil orelse Ar_2 =:= [])) of
                                                                                true ->
                                                                                    case (Ar_2 > 0) of
                                                                                        true ->
                                                                                            case (N =:= Ar_2) of
                                                                                                true ->
                                                                                                    xae_mod_type_expr_list_p(Args, Typs, Aliases, Modmap, Tpset);
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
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
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Rewrites a function's -> return type and optional refinement predicate (binding result in scope). A compound head
%% (an inline spec, `(? spec)`) heads no type application, so `(T pred)` with one and a predicate-shaped `pred` (a call
%% form, never a quoted datum, or a `result` that no type parameter or 0-arity type hides) is a refinement whose head
%% keeps the parameters and `result` in scope too, as the compiler's `xa-mod-rw-ret-sig` reads it: qualified with an
%% empty scope, a parameter `lim` read by `-> ((i64 p (funcall lim p)) (< result 10))` became the module helper `m/lim`.
%% A record return keeps that scope for its field specs (`xae-mod-rw-type-lex`), and so does a container return, whose
%% element specs read `lim` in `-> (vec (i64 p (funcall lim p)))`; a container whose element types reach a spec
%% (`xae-t12-mod-ctr-spec-p`) is that type even when the spec reads `result`: as a predicate, `(i64 p (> p (len result)))`
%% had its binder `p` qualified like a module helper.
xae_mod_rw_ret_sig(Rawret, Lex, Env) ->
    Typs = xae_mod_all_types_map(Env),
    Aliases = al_at(Env, 5),
    Modmap = al_at(Env, 6),
    Tpset = xae_mod_env_tpset(Env),
    case ((is_list(Rawret) andalso Rawret =/= []) andalso (xae_proper_list_len_loop(Rawret, 0) =:= 2)) of
        true ->
            T0 = al_car(Rawret),
            P0 = al_car(al_cdr(Rawret)),
            ResTp = maps:is_key("result", Tpset),
            ResTy = begin
                Ar = xae_mod_lookup_type_arity("result", Typs, Aliases, Modmap),
                ((not (Ar =:= nil orelse Ar =:= [])) andalso (Ar =:= 0))
            end,
            T0NonAtomic = case is_atom(T0) of
                true ->
                    case (not (T0 =:= nil orelse T0 =:= [])) of
                        true ->
                            begin
                                Ts = string:lowercase(al_str(T0)),
                                case (Ts =:= "values") of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        case (Ts =:= "fn") of
                                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                            _ ->
                                                case (Ts =:= "function") of
                                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                    _ ->
                                                        case (Ts =:= "struct") of
                                                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                            _ ->
                                                                case (Ts =:= "dyn") of
                                                                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                                    _ ->
                                                                        case (Ts =:= "?") of
                                                                            AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                                            _ ->
                                                                                case (Ts =:= "tuple") of
                                                                                    AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                                    _ ->
                                                                                        xae_t15_record_head_p(Ts)
                                                                                end
                                                                        end
                                                                end
                                                        end
                                                end
                                        end
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            HasRes = case (not al_truthy(ResTp)) of true -> xae_ret_mentions_result_p(P0); false -> nil end,
            case ((is_list(T0) andalso T0 =/= []) andalso
                (((is_list(P0) andalso P0 =/= []) andalso (not al_truthy(xae_t12_quote_type_p(P0)))) orelse
                    ((P0 =:= result) andalso (not al_truthy(ResTp)) andalso (not al_truthy(ResTy))))) of
                true -> [
                    xae_mod_rw_type_lex(T0, Tpset, Env, al_put(Lex, "result", true)),
                    xae_mod_rw_expr(P0, al_put(Lex, "result", true), Env)
                ];
                false -> case ((not al_truthy(ResTp)) andalso
                    (not al_truthy(ResTy)) andalso
                    (not al_truthy(T0NonAtomic)) andalso
                    (P0 =:= result)) of
                    true -> [xae_mod_rw_type(T0, Tpset, Env), xae_mod_rw_expr(P0, al_put(Lex, "result", true), Env)];
                    false -> case (not (is_list(P0) andalso P0 =/= [])) of
                        true -> xae_mod_rw_type(Rawret, Tpset, Env);
                        false -> case (is_atom(T0) andalso (not (T0 =:= nil orelse T0 =:= []))) of
                            true -> Ts_1 = string:lowercase(al_str(T0)),
                            case ((Ts_1 =:= "values") orelse (Ts_1 =:= "?") orelse al_truthy(xae_t15_record_head_p(Ts_1))) of
                                true -> xae_mod_rw_type_lex(Rawret, Tpset, Env, al_put(Lex, "result", true));
                                false -> case ((Ts_1 =:= "fn") orelse
                                    (Ts_1 =:= "function") orelse
                                    (Ts_1 =:= "struct") orelse
                                    (Ts_1 =:= "dyn") orelse
                                    (Ts_1 =:= "tuple")) of
                                    true -> xae_mod_rw_type(Rawret, Tpset, Env);
                                    false -> case ((Ts_1 =:= "list") orelse
                                        (Ts_1 =:= "vec") orelse
                                        (Ts_1 =:= "pvec") orelse
                                        (Ts_1 =:= "!vec") orelse
                                        (Ts_1 =:= "map") orelse
                                        (Ts_1 =:= "!map") orelse
                                        (Ts_1 =:= "pair") orelse
                                        (Ts_1 =:= "future")) of
                                        true -> case ((al_truthy(HasRes) orelse al_truthy(xae_ret_pred_head_p(P0))) andalso
                                            (not al_truthy(xae_t12_mod_ctr_spec_p(Rawret, Tpset, Env)))) of
                                            true -> [xae_mod_rw_type(T0, Tpset, Env), xae_mod_rw_expr(P0, al_put(Lex, "result", true), Env)];
                                            false -> xae_mod_rw_type_lex(Rawret, Tpset, Env, al_put(Lex, "result", true))
                                        end;
                                        false -> Ar_1 = xae_mod_lookup_type_arity(Ts_1, Typs, Aliases, Modmap),
                                        case ((not (Ar_1 =:= nil orelse Ar_1 =:= [])) andalso (Ar_1 > 0)) of
                                            true -> case ((Ar_1 =:= 1) andalso
                                                (not al_truthy(HasRes)) andalso
                                                al_truthy(xae_mod_type_expr_p(P0, Typs, Aliases, Modmap, Tpset))) of
                                                true -> xae_mod_rw_type(Rawret, Tpset, Env);
                                                false -> case al_truthy(HasRes) of
                                                    true -> [xae_mod_rw_type(T0, Tpset, Env), xae_mod_rw_expr(P0, al_put(Lex, "result", true), Env)];
                                                    false -> xae_mod_rw_type(Rawret, Tpset, Env)
                                                end
                                            end;
                                            false -> case al_truthy(xae_mod_type_expr_p(Rawret, Typs, Aliases, Modmap, Tpset)) of
                                                true -> xae_mod_rw_type(Rawret, Tpset, Env);
                                                false -> [xae_mod_rw_type(T0, Tpset, Env), xae_mod_rw_expr(P0, al_put(Lex, "result", true), Env)]
                                            end
                                        end
                                    end
                                end
                            end;
                            false -> [xae_mod_rw_type(T0, Tpset, Env), xae_mod_rw_expr(P0, al_put(Lex, "result", true), Env)]
                        end
                    end
                end
            end;
        false -> xae_mod_rw_type_lex(Rawret, Tpset, Env, al_put(Lex, "result", true))
    end.

%% Rewrites leading requires/decreases/ensures contract clauses (binding result in ensures) followed by body forms.
xae_mod_rw_contracts_body(Xs, Lex, Env, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Xs),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "ensures") of
                        true -> xae_mod_rw_contracts_body(
                            al_cdr(Xs),
                            Lex,
                            Env,
                            al_cons(al_cons(al_car(F), xae_mod_rw_exprs(al_cdr(F), al_put(Lex, "result", true), Env)), Acc)
                        );
                        false -> case ((Hn =:= "requires") orelse (Hn =:= "decreases")) of
                            true -> xae_mod_rw_contracts_body(
                                al_cdr(Xs),
                                Lex,
                                Env,
                                al_cons(al_cons(al_car(F), xae_mod_rw_exprs(al_cdr(F), Lex, Env)), Acc)
                            );
                            false -> (lists:reverse(Acc) ++ xae_mod_rw_exprs(Xs, Lex, Env))
                        end
                    end;
                false -> (lists:reverse(Acc) ++ xae_mod_rw_exprs(Xs, Lex, Env))
            end
    end.

%% the same environment in macro-time mode: templates are qualified and flowing helpers are called through their copies
xae_mod_env_mt(Env) ->
    al_vec([
        al_at(Env, 0),
        al_at(Env, 1),
        al_at(Env, 2),
        al_at(Env, 3),
        al_at(Env, 4),
        al_at(Env, 5),
        al_at(Env, 6),
        true,
        al_at(Env, 8),
        al_at(Env, 9),
        al_at(Env, 10),
        xae_mod_env_tpset(Env),
        al_vec_get_or(Env, 12, #{})
    ]).

%% names of the module's function definitions that some flowing position names (they get a macro-time copy)
xae_mfl_copyset(Forms, Fv, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            xae_mfl_copyset(
                al_cdr(Forms),
                Fv,
                begin
                    Dnm = case ((is_list(F) andalso F =/= []) andalso
                        is_atom(al_car(F)) andalso
                        al_pairp(al_cdr(F)) andalso
                        al_pairp(al_cdr(al_cdr(F))) andalso
                        al_truthy(begin
                            Hn = string:lowercase(al_str(al_car(F))),
                            ((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local"))
                        end)) of
                        true -> xae_def_hdr_name(al_car(al_cdr(F)));
                        false -> nil
                    end,
                    case ((not (Dnm =:= nil orelse Dnm =:= [])) andalso maps:is_key(string:lowercase(al_str(Dnm)), Fv)) of
                        true -> al_put(Acc, string:lowercase(al_str(Dnm)), true);
                        false -> Acc
                    end
                end
            )
    end.

%% Rewrites a def/defun/def-/defun-local definition, qualifying its name, params, return sig, contracts, and body.
xae_mod_rw_def_form(F, Env) ->
    Curmod = al_at(Env, 0),
    Hdr = al_car(al_cdr(F)),
    Hinfo = xae_parse_fn_hdr(Hdr),
    Fnm = al_at(Hinfo, 0),
    Tpset = al_at(Hinfo, 2),
    Nfnm = case (Curmod =:= nil orelse Curmod =:= []) of
        true -> Fnm;
        false -> al_sym((Curmod ++ "/" ++ string:lowercase(al_str(Fnm))))
    end,
    Nhdr = case (is_list(Hdr) andalso Hdr =/= []) of
        true -> al_cons(Nfnm, al_cdr(xae_mod_rw_def_hdr_cons(Hdr, Env)));
        false -> Nfnm
    end,
    Env1 = xae_mod_env_with_tpset(Env, Tpset),
    Pr = xae_mod_rw_params(al_nth(2, F), #{}, Env1),
    Nparams = al_car(Pr),
    Lex0 = al_cdr(Pr),
    After = al_cdr(al_cdr(al_cdr(F))),
    Hasret = ((is_list(After) andalso After =/= []) andalso
        is_atom(al_car(After)) andalso
        (string:lowercase(al_str(al_car(After))) =:= "->")),
    Nret = case al_truthy(Hasret) of
        true -> xae_mod_rw_ret_sig(al_car(al_cdr(After)), Lex0, Env1);
        false -> nil
    end,
    After1 = case al_truthy(Hasret) of
        true -> al_cdr(al_cdr(After));
        false -> After
    end,
    Hascap = case (is_list(After1) andalso After1 =/= []) of
        true ->
            case al_pairp(al_cdr(After1)) of
                true ->
                    case xae_sym_bang_p(al_car(After1)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_pairp(al_car(After1)) of
                                true ->
                                    xae_sym_bang_p(al_car(al_car(After1)));
                                false -> nil
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Rawcap = case al_truthy(Hascap) of
        true -> al_car(After1);
        false -> nil
    end,
    Rem = case al_truthy(Hascap) of
        true -> al_cdr(After1);
        false -> After1
    end,
    Nbody = xae_mod_rw_contracts_body(Rem, Lex0, Env1, nil),
    Withcap = case al_truthy(Hascap) of
        true -> al_cons(Rawcap, Nbody);
        false -> Nbody
    end,
    Nrest = case al_truthy(Hasret) of
        true -> ['->' | al_cons(Nret, Withcap)];
        false -> Withcap
    end,
    [al_car(F) | [Nhdr | al_cons(Nparams, Nrest)]].

%% Rewrites field type annotations inside a module struct or ADT variant declaration, keeping extra spec elements and an
%% improper tail verbatim so the expanded declaration is still rejected exactly as it would be at top level.
xae_mod_rw_struct_fields(Fields, Tpset, Env, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Fields) andalso Fields =/= [])) of
            true -> xae_rev_onto(Acc, Fields);
            false -> Sp = al_car(Fields),
            case ((is_list(Sp) andalso Sp =/= []) andalso al_pairp(al_cdr(Sp))) of
                true ->
                    xae_mod_rw_struct_fields(
                        al_cdr(Fields),
                        Tpset,
                        Env,
                        al_cons([al_car(Sp) | al_cons(xae_mod_rw_type_lex(al_car(al_cdr(Sp)), Tpset, Env, xae_t12_field_lex(Sp)), xae_t12_mod_rw_field_tail(Sp, Env))], Acc)
                    );
                false -> xae_mod_rw_struct_fields(al_cdr(Fields), Tpset, Env, al_cons(Sp, Acc))
            end
        end
    end.

%% Prepends the reversed accumulator onto tail (restoring source order before an improper tail).
xae_rev_onto(Acc, Tail) ->
    case (is_list(Acc) andalso Acc =/= []) of
        true -> xae_rev_onto(al_cdr(Acc), al_cons(al_car(Acc), Tail));
        false -> Tail
    end.

%% Auto-promotes bare-symbol field specs naming a 0-arity module/imported/outer type, in-scope value generic
%% type parameter, or nullary builtin value type to `(<low> <Type>)` before module qualification, preserving
%% improper tails verbatim so malformed field lists stay rejected.
xae_mod_promote_fields(Fields, Typs, Tpset, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Fields) andalso Fields =/= [])) of
            true -> xae_rev_onto(Acc, Fields);
            false -> Sp = al_car(Fields),
            Bare = (is_atom(Sp) andalso (not (Sp =:= nil orelse Sp =:= [])) andalso (not (Sp =:= true))),
            case (Bare =:= nil orelse Bare =:= []) of
                true -> xae_mod_promote_fields(al_cdr(Fields), Typs, Tpset, al_cons(Sp, Acc));
                false ->
                    Fnm = string:lowercase(al_str(Sp)),
                    Ar = maps:get(Fnm, Typs, nil),
                    Prom = case is_number(Ar) of
                        true -> (Ar =:= 0);
                        false -> case (maps:is_key(Fnm, Tpset) andalso (al_len(Fnm) > 0) andalso (not (al_at(Fnm, 0) =:= 33))) of
                            true -> true;
                            false -> xae_promotable_builtin_p(Sp)
                        end
                    end,
                    xae_mod_promote_fields(
                        al_cdr(Fields),
                        Typs,
                        Tpset,
                        al_cons(case al_truthy(Prom) of
                            true -> [al_sym(Fnm), Sp];
                            false -> Sp
                        end, Acc)
                    )
            end
        end
    end.

%% Rewrites ADT variant constructors and field types, auto-promoting bare 0-arity type fields before qualifying
%% variant names and field types, and keeping malformed variants and improper tails verbatim.
xae_mod_rw_data_vars(Vars, Curmod, Typs, Tpset, Env, Acc) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Vars) andalso Vars =/= [])) of
            true -> xae_rev_onto(Acc, Vars);
            false -> V = al_car(Vars),
            case is_atom(V) of
                true -> Vn = string:lowercase(al_str(V)),
                Nv = case (Curmod =:= nil orelse Curmod =:= []) of
                    true -> V;
                    false -> al_sym((Curmod ++ "/" ++ Vn))
                end,
                xae_mod_rw_data_vars(al_cdr(Vars), Curmod, Typs, Tpset, Env, al_cons(Nv, Acc));
                false -> case (is_list(V) andalso V =/= []) of
                    true -> Vn_1 = string:lowercase(al_str(al_car(V))),
                    Nv_1 = case (Curmod =:= nil orelse Curmod =:= []) of
                        true -> al_car(V);
                        false -> al_sym((Curmod ++ "/" ++ Vn_1))
                    end,
                    Fspecs = xae_mod_promote_fields(al_cdr(V), Typs, Tpset, nil),
                    Rfs = xae_mod_rw_struct_fields(Fspecs, Tpset, Env, nil),
                    xae_mod_rw_data_vars(al_cdr(Vars), Curmod, Typs, Tpset, Env, al_cons(al_cons(Nv_1, Rfs), Acc));
                    false -> xae_mod_rw_data_vars(al_cdr(Vars), Curmod, Typs, Tpset, Env, al_cons(V, Acc))
                end
            end
        end
    end.

%% Qualifies a bare or generic struct/data header type name with the enclosing module prefix.
xae_mod_rw_top_hdr(Hdr, Curmod) ->
    case (Curmod =:= nil orelse Curmod =:= []) of
        true -> Hdr;
        false -> case is_atom(Hdr) of
            true -> al_sym((Curmod ++ "/" ++ string:lowercase(al_str(Hdr))));
            false -> al_cons(al_sym((Curmod ++ "/" ++ string:lowercase(al_str(al_car(Hdr))))), al_cdr(Hdr))
        end
    end.

%% the macro-time copy of a flowing helper definition: same source, qualified templates, copy-calling, fresh name
xae_mod_rw_def_copy(F, Env) ->
    Curmod = al_at(Env, 0),
    Hdr = al_car(al_cdr(F)),
    Fnm = xae_def_hdr_name(Hdr),
    Lowfn = case (Fnm =:= nil orelse Fnm =:= []) of
        true -> "";
        false -> string:lowercase(al_str(Fnm))
    end,
    case ((not (Curmod =:= nil orelse Curmod =:= [])) andalso
        (not (Fnm =:= nil orelse Fnm =:= [])) andalso
        (al_len(Env) > 10) andalso
        maps:is_key(Lowfn, al_at(Env, 10))) of
        true ->
            Mhsym = al_sym(("__xa_mh_" ++ Lowfn)),
            Mhhdr = case (is_list(Hdr) andalso Hdr =/= []) of
                true -> al_cons(Mhsym, al_cdr(Hdr));
                false -> Mhsym
            end,
            Cf = xae_mod_rw_def_form([al_car(F) | al_cons(Mhhdr, al_cdr(al_cdr(F)))], xae_mod_env_mt(Env)),
            al_cons('defun-local', al_cdr(Cf));
        false -> nil
    end.

%% Qualifies a trait binder or a method of the named trait under the declaring module.
%% Rejects a source slash rather than letting a binder claim another module's name.
% local
% -spec xae_mod_qualify_trait_binder(atom(), any(), any()) -> atom().
xae_mod_qualify_trait_binder(S, Curmod, Tdisp) ->
    Nm = string:lowercase(al_str(S)),
    case (string_find(Nm, "/", 0) >= 0) of
        true -> xae_raise(
            case (Tdisp =:= nil orelse Tdisp =:= []) of
                true -> ("Trait error: invalid trait name " ++ Nm);
                false -> ("Trait error: invalid method name " ++ Nm ++ " in trait " ++ Tdisp)
            end
        );
        false -> case (Curmod =:= nil orelse Curmod =:= []) of
            true -> al_sym(Nm);
            false -> al_sym((Curmod ++ "/" ++ Nm))
        end
    end.

%% Qualifies the `requires` / `ensures` / `decreases` clauses of a trait method signature (no body follows them,
%% so unlike a function's contracts every remaining clause is one).
xae_mod_rw_trait_ctrs(Cs, Lex, Env, Acc) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(Cs),
            case ((is_list(C) andalso C =/= []) andalso
                is_atom(al_car(C)) andalso
                al_truthy(xae_proper_list_p(C))) of
                true ->
                    Elex = case (string:lowercase(al_str(al_car(C))) =:= "ensures") of
                        true -> al_put(Lex, "result", true);
                        false -> Lex
                    end,
                    xae_mod_rw_trait_ctrs(
                        al_cdr(Cs),
                        Lex,
                        Env,
                        al_cons(al_cons(al_car(C), xae_mod_rw_exprs(al_cdr(C), Elex, Env)), Acc)
                    );
                false -> xae_mod_rw_trait_ctrs(al_cdr(Cs), Lex, Env, al_cons(C, Acc))
            end
    end.

%% Qualifies the `-> R [!eff] [contracts ...]` tail of one trait method signature, leaving a malformed tail for
%% the trait validator to report. The return goes through `xae-mod-rw-ret-sig`, as an impl method's does (`tpset` rides
%% on the env): read as a plain type, a `-> (i64 (pos-p result))` return left `pos-p` bare while the impl's became
%% `m/pos-p`, and every impl was rejected for returning a different type.
xae_mod_rw_trait_msig(Rest, Lex, Tpset, Env) ->
    case (not ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (not al_null(al_car(Rest))) andalso
        (string:lowercase(al_str(al_car(Rest))) =:= "->") andalso
        al_pairp(al_cdr(Rest)))) of
        true -> Rest;
        false ->
            Nret = xae_mod_rw_ret_sig(al_car(al_cdr(Rest)), Lex, xae_mod_env_with_tpset(Env, Tpset)),
            Tail = al_cdr(al_cdr(Rest)),
            Has = case (is_list(Tail) andalso Tail =/= []) of
                true ->
                    xae_trait_cap_form_p(al_car(Tail));
                false -> nil
            end,
            Ctrs = xae_mod_rw_trait_ctrs(
                case al_truthy(Has) of
                    true -> al_cdr(Tail);
                    false -> Tail
                end,
                Lex,
                Env,
                nil
            ),
            Wcap = case al_truthy(Has) of
                true -> al_cons(al_car(Tail), Ctrs);
                false -> Ctrs
            end,
            [al_car(Rest) | al_cons(Nret, Wcap)]
    end.

%% Qualifies one `(m ((x a) ...) -> R ...)` trait method declaration: its name becomes a member of the enclosing
%% module and every type and contract expression is resolved in the module's scope. A default `(def m ...)` method
%% is qualified like an impl method, with the trait's type parameter kept unqualified.
% -spec xae_mod_rw_trait_method(any(), any(), any(), any(), string()) -> any().
xae_mod_rw_trait_method(M, Curmod, Tpset, Env, Tdisp) ->
    case al_truthy(xae_t15_assoc_form_p(M)) of
        true -> xae_t15_mod_rw_assoc_decl(M, Curmod, Env, Tdisp);
        false -> case ((is_list(M) andalso M =/= []) andalso al_truthy(xae_impl_def_head_p(al_car(M)))) of
            true -> xae_mod_rw_impl_method(M, Curmod, xae_mod_env_with_tpset(Env, Tpset), Tdisp);
            false -> case (not ((is_list(M) andalso M =/= []) andalso
                is_atom(al_car(M)) andalso
                (not al_null(al_car(M))) andalso
                al_truthy(xae_proper_list_p(M)) andalso
                al_pairp(al_cdr(M)))) of
                true -> M;
                false -> Nm = xae_mod_qualify_trait_binder(al_car(M), Curmod, Tdisp),
                Env1 = xae_mod_env_with_tpset(Env, Tpset),
                Pr = xae_mod_rw_params(al_car(al_cdr(M)), #{}, Env1),
                Nsig = xae_mod_rw_trait_msig(al_cdr(al_cdr(M)), al_cdr(Pr), Tpset, Env1),
                [Nm | al_cons(al_car(Pr), Nsig)]
            end
        end
    end.

%% Resolves the trait names of a `:super` spec (one `(Eq a)` entry or a list of them) in the module's scope.
xae_mod_rw_super_spec(Spec, Env) ->
    case ((is_list(Spec) andalso Spec =/= []) andalso
        is_atom(al_car(Spec)) andalso
        (not al_null(al_car(Spec)))) of
        true -> al_cons(xae_mod_rw_sym(al_car(Spec), #{}, nil, Env), al_cdr(Spec));
        false -> case ((is_list(Spec) andalso Spec =/= []) andalso al_truthy(xae_proper_list_p(Spec))) of
            true -> xae_mod_rw_super_list(Spec, Env, nil);
            false -> Spec
        end
    end.

%% Resolves each entry of a supertrait list.
xae_mod_rw_super_list(Es, Env, Acc) ->
    case (not (is_list(Es) andalso Es =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_mod_rw_super_list(
                al_cdr(Es),
                Env,
                al_cons(case (al_pairp(al_car(Es)) andalso
                    is_atom(al_car(al_car(Es))) andalso
                    (not al_null(al_car(al_car(Es))))) of
                    true -> al_cons(xae_mod_rw_sym(al_car(al_car(Es)), #{}, nil, Env), al_cdr(al_car(Es)));
                    false -> al_car(Es)
                end, Acc)
            )
    end.

%% Qualifies every method declaration of one trait.
% -spec xae_mod_rw_trait_methods(any(), any(), any(), any(), string(), any()) -> any().
xae_mod_rw_trait_methods(Ms, Curmod, Tpset, Env, Tdisp, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_mod_rw_trait_methods(
                al_cdr(Ms),
                Curmod,
                Tpset,
                Env,
                Tdisp,
                al_cons(xae_mod_rw_trait_method(al_car(Ms), Curmod, Tpset, Env, Tdisp), Acc)
            )
    end.

%% Qualifies a `(trait (Name a) ...)` declaration written inside `(module m ...)`: the trait becomes `m/Name`
%% and each method `m/<method>`, the names an importer of `m` reaches them by, so a trait is exported, kept
%% private and aliased exactly as a struct or a function of the same module is.
xae_mod_rw_trait_form(F, Env) ->
    Curmod = al_at(Env, 0),
    Hdr = case al_pairp(al_cdr(F)) of
        true -> al_car(al_cdr(F));
        false -> nil
    end,
    case (not (al_truthy(xae_proper_list_p(F)) andalso
        (is_list(Hdr) andalso Hdr =/= []) andalso
        al_truthy(xae_proper_list_p(Hdr)) andalso
        is_atom(al_car(Hdr)) andalso
        (not al_null(al_car(Hdr))))) of
        true -> xae_raise("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...)");
        false ->
            Tdisp = string:lowercase(al_str(al_car(Hdr))),
            Nname = xae_mod_qualify_trait_binder(al_car(Hdr), Curmod, nil),
            Tpset = xae_mod_tp_set(al_cdr(Hdr), #{}),
            Body = al_cdr(al_cdr(F)),
            Sup = case (is_list(Body) andalso Body =/= []) of
                true ->
                    case al_truthy(xae_super_kw_p(al_car(Body))) of true -> al_pairp(al_cdr(Body)); false -> nil end;
                false -> nil
            end,
            Nsup = case al_truthy(Sup) of
                true -> [al_car(Body), xae_mod_rw_super_spec(al_car(al_cdr(Body)), Env)];
                false -> nil
            end,
            Nms = xae_mod_rw_trait_methods(
                case al_truthy(Sup) of
                    true -> al_cdr(al_cdr(Body));
                    false -> Body
                end,
                Curmod,
                Tpset,
                Env,
                Tdisp,
                nil
            ),
            [al_car(F) | al_cons(al_cons(Nname, al_cdr(Hdr)), (Nsup ++ Nms))]
    end.

%% Collects the type-parameter names of a `(Name a)` trait header, so the trait's own type parameter stays
%% unqualified in every method signature.
% -spec xae_mod_tp_set(any(), xae_str_set()) -> xae_str_set().
xae_mod_tp_set(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false ->
            xae_mod_tp_set(
                al_cdr(Ps),
                case (is_atom(al_car(Ps)) andalso (not al_null(al_car(Ps)))) of
                    true -> al_put(Acc, string:lowercase(al_str(al_car(Ps))), true);
                    false -> Acc
                end
            )
    end.

%% Qualifies one `(def method ((x T) ...) -> R body)` of an impl block: the method name is qualified by the
%% module writing the impl, and its signature, contracts and body are resolved in that module's scope.
% -spec xae_mod_rw_impl_method(any(), any(), any(), string()) -> any().
xae_mod_rw_impl_method(D, Curmod, Env, Tdisp) ->
    case al_truthy(xae_t15_assoc_form_p(D)) of
        true -> xae_t15_mod_rw_assoc_bind(D, Env);
        false -> case (not ((is_list(D) andalso D =/= []) andalso
            is_atom(al_car(D)) andalso
            al_truthy(xae_proper_list_p(D)) andalso
            al_truthy(xae_impl_def_head_p(al_car(D))) andalso
            al_pairp(al_cdr(D)) andalso
            is_atom(al_car(al_cdr(D))) andalso
            (not al_null(al_car(al_cdr(D)))) andalso
            al_pairp(al_cdr(al_cdr(D))))) of
            true -> D;
            false -> Nm = xae_mod_qualify_trait_binder(al_car(al_cdr(D)), Curmod, Tdisp),
            Pr = xae_mod_rw_params(al_nth(2, D), #{}, Env),
            Lex = al_cdr(Pr),
            After = al_cdr(al_cdr(al_cdr(D))),
            Hasret = ((is_list(After) andalso After =/= []) andalso
                is_atom(al_car(After)) andalso
                (not al_null(al_car(After))) andalso
                (string:lowercase(al_str(al_car(After))) =:= "->")),
            Nret = case al_truthy(Hasret) of
                true -> xae_mod_rw_ret_sig(al_car(al_cdr(After)), Lex, Env);
                false -> nil
            end,
            After1 = case al_truthy(Hasret) of
                true -> al_cdr(al_cdr(After));
                false -> After
            end,
            Hascap = case (is_list(After1) andalso After1 =/= []) of
                true ->
                    case al_pairp(al_cdr(After1)) of true -> xae_trait_cap_form_p(al_car(After1)); false -> nil end;
                false -> nil
            end,
            Rawcap = case al_truthy(Hascap) of
                true -> al_car(After1);
                false -> nil
            end,
            Rem = case al_truthy(Hascap) of
                true -> al_cdr(After1);
                false -> After1
            end,
            Nbody = xae_mod_rw_contracts_body(Rem, Lex, Env, nil),
            Withcap = case al_truthy(Hascap) of
                true -> al_cons(Rawcap, Nbody);
                false -> Nbody
            end,
            Nrest = case al_truthy(Hasret) of
                true -> ['->' | al_cons(Nret, Withcap)];
                false -> Withcap
            end,
            [al_car(D) | [Nm | al_cons(al_car(Pr), Nrest)]]
        end
    end.

%% Qualifies every method of one impl block.
% -spec xae_mod_rw_impl_methods(any(), any(), any(), string(), any()) -> any().
xae_mod_rw_impl_methods(Ds, Curmod, Env, Tdisp, Acc) ->
    case (not (is_list(Ds) andalso Ds =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xae_mod_rw_impl_methods(
                al_cdr(Ds),
                Curmod,
                Env,
                Tdisp,
                al_cons(xae_mod_rw_impl_method(al_car(Ds), Curmod, Env, Tdisp), Acc)
            )
    end.

%% Qualifies an `(impl (Trait Type) ...)` declaration: the trait name resolves through the module's own
%% declarations and imports to the one canonical identity `m/Trait` (rejecting a trait module `m` keeps
%% private), and the target type through the same type scope every signature uses, so one `(trait, type)` pair
%% names one impl across the whole program wherever either side was declared.
xae_mod_rw_impl_form(F, Env) ->
    case al_truthy(xae_impl_par_form_p(al_cdr(F))) of
        true -> xae_mod_rw_impl_par_form(F, Env);
        false -> xae_mod_rw_impl_plain_form(F, Env)
    end.

%% Type-parameter names of a parameterized impl's `(a (b Ord) ...)` list.
% -spec xae_mod_cs_tp_set(any(), xae_str_set()) -> xae_str_set().
xae_mod_cs_tp_set(Cs, Acc) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> Acc;
        false -> case (is_atom(al_car(Cs)) andalso
            (not al_null(al_car(Cs))) andalso
            (string:lowercase(al_str(al_car(Cs))) =:= ":where")) of
            true -> Acc;
            false -> xae_mod_cs_tp_set(
                al_cdr(Cs),
                case (is_atom(al_car(Cs)) andalso (not al_null(al_car(Cs)))) of
                    true -> al_put(Acc, string:lowercase(al_str(al_car(Cs))), true);
                    false -> case (al_pairp(al_car(Cs)) andalso
                        is_atom(al_car(al_car(Cs))) andalso
                        (not al_null(al_car(al_car(Cs))))) of
                        true -> al_put(Acc, string:lowercase(al_str(al_car(al_car(Cs)))), true);
                        false -> Acc
                    end
                end
            )
        end
    end.

%% Qualifies a parameterized `(impl ((a Ord) ...) (Trait (Ctor a ...)) defs ...)`: constraint and trait names resolve
%% in the module's scope, the target and method signatures keep the impl's type parameters unqualified.
xae_mod_rw_impl_par_form(F, Env) ->
    Curmod = al_at(Env, 0),
    Cs = al_car(al_cdr(F)),
    H = al_nth(2, F),
    Tdisp = string:lowercase(al_str(al_car(H))),
    Tpset = xae_mod_cs_tp_set(Cs, #{}),
    Env1 = xae_mod_env_with_tpset(Env, Tpset),
    Ncs = xae_mod_rw_hdr_tcons(Cs, Env, nil),
    Ntr = xae_mod_rw_sym(al_car(H), #{}, nil, Env),
    Ntys = xae_mod_rw_type_list(al_cdr(H), Tpset, Env1, nil),
    Nds = xae_mod_rw_impl_methods(al_cdr(al_cdr(al_cdr(F))), Curmod, Env1, Tdisp, nil),
    [al_car(F) | [Ncs | al_cons(al_cons(Ntr, Ntys), Nds)]].

%% Qualifies a plain `(impl (Trait Type ...) defs ...)` (see xae-mod-rw-impl-form).
xae_mod_rw_impl_plain_form(F, Env) ->
    Curmod = al_at(Env, 0),
    Hdr = case al_pairp(al_cdr(F)) of
        true -> al_car(al_cdr(F));
        false -> nil
    end,
    case (not (al_truthy(xae_proper_list_p(F)) andalso
        (is_list(Hdr) andalso Hdr =/= []) andalso
        (xae_proper_list_len_loop(Hdr, 0) >= 2) andalso
        is_atom(al_car(Hdr)) andalso
        (not al_null(al_car(Hdr))))) of
        true -> xae_raise("Impl error: expected (impl (Trait Type) (def method ((x Type) ...) -> R body ...) ...)");
        false ->
            Tdisp = string:lowercase(al_str(al_car(Hdr))),
            Ntr = xae_mod_rw_sym(al_car(Hdr), #{}, nil, Env),
            Ntys = xae_mod_rw_type_list(al_cdr(Hdr), #{}, Env, nil),
            Nds = xae_mod_rw_impl_methods(al_cdr(al_cdr(F)), Curmod, Env, Tdisp, nil),
            [al_car(F) | al_cons(al_cons(Ntr, Ntys), Nds)]
    end.

%% Resolves the trait names of one `(a Ord ...)` constrained type parameter of a def header in the module's
%% scope, so a generic constrained by a module trait names the one canonical trait `m/Ord`.
xae_mod_rw_hdr_tnames(Ts, Env, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Ts) andalso Ts =/= [])) of
            true -> xae_rev_onto(Acc, Ts);
            false -> xae_mod_rw_hdr_tnames(
                al_cdr(Ts),
                Env,
                al_cons(case (is_atom(al_car(Ts)) andalso (not al_null(al_car(Ts)))) of
                    true -> xae_mod_rw_sym(al_car(Ts), #{}, nil, Env);
                    false -> al_car(Ts)
                end, Acc)
            )
        end
    end.

%% Resolves the trait constraints of one header type parameter, leaving a plain or malformed one untouched.
xae_mod_rw_hdr_tcon(P, Env) ->
    case ((is_list(P) andalso P =/= []) andalso
        al_truthy(xae_proper_list_p(P)) andalso
        is_atom(al_car(P)) andalso
        (not al_null(al_car(P))) andalso
        al_pairp(al_cdr(P))) of
        true -> al_cons(al_car(P), xae_mod_rw_hdr_tnames(al_cdr(P), Env, nil));
        false -> P
    end.

%% Resolves every trait constraint of a `(f (a Ord) !e)` generic header; a plain `f` header has none.
xae_mod_rw_hdr_tcons(Ps, Env, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> xae_rev_onto(Acc, Ps);
            false -> case (is_atom(al_car(Ps)) andalso
                (not al_null(al_car(Ps))) andalso
                (string:lowercase(al_str(al_car(Ps))) =:= ":where")) of
                true -> (lists:reverse(Acc) ++ al_cons(al_car(Ps), xae_t15_mod_rw_where_list(al_cdr(Ps), Env, nil)));
                false -> xae_mod_rw_hdr_tcons(al_cdr(Ps), Env, al_cons(xae_mod_rw_hdr_tcon(al_car(Ps), Env), Acc))
            end
        end
    end.

%% Resolves the trait constraints of a definition header before it is qualified.
xae_mod_rw_def_hdr_cons(Hdr, Env) ->
    case ((is_list(Hdr) andalso Hdr =/= []) andalso
        al_truthy(xae_proper_list_p(Hdr)) andalso
        is_atom(al_car(Hdr)) andalso
        (not al_null(al_car(Hdr)))) of
        true -> al_cons(al_car(Hdr), xae_mod_rw_hdr_tcons(al_cdr(Hdr), Env, nil));
        false -> Hdr
    end.

%% Flattens modules and imports into top-level qualified forms, returning `(rewritten-forms . top-unqual)` so trait
%% checks can reject unqualified top-level imports colliding with trait methods (including macro-generated traits).
xae_mod_rw_top_list_u(OuterTypes, Forms, Env, Stk, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true ->
            case (Stk =:= nil orelse Stk =:= []) of
                true -> al_cons(lists:reverse(Acc), al_at(Env, 4));
                false ->
                    Top = al_car(Stk),
                    xae_mod_rw_top_list_u(OuterTypes, al_cdr(Top), al_car(Top), al_cdr(Stk), Acc)
            end;
        false ->
            F = al_car(Forms),
            Curmod = al_at(Env, 0),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "module") of
                        true -> Mname = string:lowercase(al_str(al_car(al_cdr(F)))),
                        Mrec = maps:get(Mname, al_at(Env, 6), nil),
                        Mfl = xae_mfl_module(al_cdr(al_cdr(F))),
                        Menv = al_vec([
                            Mname,
                            al_at(Mrec, 1),
                            al_at(Mrec, 2),
                            al_at(Mrec, 3),
                            #{},
                            #{},
                            al_at(Env, 6),
                            nil,
                            al_cdr(Mfl),
                            al_car(Mfl),
                            case (al_len(al_car(Mfl)) =:= 0) of
                                true -> #{};
                                false -> xae_mfl_copyset(al_cdr(al_cdr(F)), al_car(Mfl), #{})
                            end,
                            #{},
                            OuterTypes
                        ]),
                        xae_mod_rw_top_list_u(
                            OuterTypes,
                            al_cdr(al_cdr(F)),
                            Menv,
                            al_cons(al_cons(Env, al_cdr(Forms)), Stk),
                            Acc
                        );
                        false -> case (Hn =:= "import") of
                            true -> Res = xae_mod_process_import(F, Curmod, al_at(Env, 1), al_at(Env, 4), al_at(Env, 5), al_at(Env, 6)),
                            Nenv = al_vec([
                                Curmod,
                                al_at(Env, 1),
                                al_at(Env, 2),
                                al_at(Env, 3),
                                al_car(Res),
                                al_cdr(Res),
                                al_at(Env, 6),
                                nil,
                                al_at(Env, 8),
                                al_at(Env, 9),
                                al_at(Env, 10),
                                al_vec_get_or(Env, 11, #{}),
                                al_vec_get_or(Env, 12, #{})
                            ]),
                            xae_mod_rw_top_list_u(OuterTypes, al_cdr(Forms), Nenv, Stk, Acc);
                            false -> case (Hn =:= "export") of
                                true -> case (Curmod =:= nil orelse Curmod =:= []) of
                                    true -> xae_mod_rw_top_list_u(OuterTypes, al_cdr(Forms), Env, Stk, al_cons(F, Acc));
                                    false -> xae_mod_rw_top_list_u(OuterTypes, al_cdr(Forms), Env, Stk, Acc)
                                end;
                                false -> case ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) of
                                    true -> Cp = xae_mod_rw_def_copy(F, Env),
                                    xae_mod_rw_top_list_u(
                                        OuterTypes,
                                        al_cdr(Forms),
                                        Env,
                                        Stk,
                                        case (Cp =:= nil orelse Cp =:= []) of
                                            true -> al_cons(xae_mod_rw_def_form(F, Env), Acc);
                                            false -> [Cp | al_cons(xae_mod_rw_def_form(F, Env), Acc)]
                                        end
                                    );
                                    false -> case (Hn =:= "defmacro") of
                                        true -> case ((not al_truthy(xae_proper_list_p(F))) orelse
                                            (xae_proper_list_len_loop(F, 0) < 4) orelse
                                            (not is_atom(al_car(al_cdr(F))))) of
                                            true -> xae_raise("Malformed defmacro");
                                            false ->
                                                Fnm = al_car(al_cdr(F)),
                                                Nfnm = case (Curmod =:= nil orelse Curmod =:= []) of
                                                    true -> Fnm;
                                                    false -> al_sym((Curmod ++ "/" ++ string:lowercase(al_str(Fnm))))
                                                end,
                                                Ps = al_nth(2, F),
                                                Mlex = xae_mac_bind_ps(Ps, #{}),
                                                Menv2 = case ((Curmod =:= nil orelse Curmod =:= []) andalso
                                                    (al_len(al_at(Env, 4)) =:= 0) andalso
                                                    (al_len(al_at(Env, 5)) =:= 0)) of
                                                    true -> Env;
                                                    false -> xae_mod_env_mt(Env)
                                                end,
                                                Nbody = xae_mod_rw_exprs(al_cdr(al_cdr(al_cdr(F))), Mlex, Menv2),
                                                xae_mod_rw_top_list_u(
                                                    OuterTypes,
                                                    al_cdr(Forms),
                                                    Env,
                                                    Stk,
                                                    al_cons([defmacro | [Nfnm | al_cons(Ps, Nbody)]], Acc)
                                                )
                                        end;
                                        false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
                                            true -> Hinfo = xae_parse_type_hdr(al_car(al_cdr(F)), "Struct error"),
                                            _Pchk = case al_truthy(xae_proper_list_p(F)) of
                                                true -> true;
                                                false -> xae_raise("Struct error: malformed struct form")
                                            end,
                                            Tpset = xae_tparam_set(al_at(Hinfo, 2), #{}),
                                            Typs = map_merge(OuterTypes, xae_mod_all_types_map(Env)),
                                            Fields0 = xae_mod_raw_struct_fields(al_cdr(al_cdr(F)), Tpset, Typs),
                                            Fields = xae_mod_promote_fields(Fields0, Typs, Tpset, nil),
                                            Qname = case (Curmod =:= nil orelse Curmod =:= []) of
                                                true -> al_at(Hinfo, 0);
                                                false -> (Curmod ++ "/" ++ al_at(Hinfo, 0))
                                            end,
                                            _Fchk = xae_validate_fields(Fields, "Struct error", Qname, #{}),
                                            Nhdr = xae_mod_rw_top_hdr(al_car(al_cdr(F)), Curmod),
                                            Nfs = xae_mod_rw_struct_fields(Fields, Tpset, Env, nil),
                                            xae_mod_rw_top_list_u(
                                                OuterTypes,
                                                al_cdr(Forms),
                                                Env,
                                                Stk,
                                                al_cons([al_car(F) | al_cons(Nhdr, Nfs)], Acc)
                                            );
                                            false -> case (Hn =:= "data") of
                                                true -> Hinfo_1 = xae_parse_type_hdr(al_car(al_cdr(F)), "Data error"),
                                                Tpset_1 = xae_tparam_set(al_at(Hinfo_1, 2), #{}),
                                                Typs_1 = map_merge(OuterTypes, xae_mod_all_types_map(Env)),
                                                Nhdr_1 = xae_mod_rw_top_hdr(al_car(al_cdr(F)), Curmod),
                                                Nvs = xae_mod_rw_data_vars(al_cdr(al_cdr(F)), Curmod, Typs_1, Tpset_1, Env, nil),
                                                xae_mod_rw_top_list_u(
                                                    OuterTypes,
                                                    al_cdr(Forms),
                                                    Env,
                                                    Stk,
                                                    al_cons([data | al_cons(Nhdr_1, Nvs)], Acc)
                                                );
                                                false -> case (Hn =:= "type") of
                                                    true -> case (not (xae_proper_list_len_loop(F, 0) =:= 3)) of
                                                        true -> xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))");
                                                        false ->
                                                            Hinfo_2 = xae_parse_type_alias_hdr(al_car(al_cdr(F))),
                                                            Tpset_2 = xae_tparam_set(al_at(Hinfo_2, 2), #{}),
                                                            Nhdr_2 = xae_mod_rw_top_hdr(al_car(al_cdr(F)), Curmod),
                                                            Nrhs = xae_mod_rw_type(al_nth(2, F), Tpset_2, Env),
                                                            xae_mod_rw_top_list_u(OuterTypes, al_cdr(Forms), Env, Stk, al_cons([type, Nhdr_2, Nrhs], Acc))
                                                    end;
                                                    false -> case (Hn =:= "defvar") of
                                                        true -> xae_raise("Pure error: Alien is strictly pure; defvar is not supported");
                                                        false -> case (Hn =:= "trait") of
                                                            true -> Rw = xae_mod_rw_trait_form(F, Env),
                                                            Outf = case (Curmod =:= nil orelse Curmod =:= []) of
                                                                true -> Rw;
                                                                false -> ['__xa_mod_top', Curmod, Rw]
                                                            end,
                                                            xae_mod_rw_top_list_u(OuterTypes, al_cdr(Forms), Env, Stk, al_cons(Outf, Acc));
                                                            false -> case (Hn =:= "impl") of
                                                                true -> Rw_1 = xae_mod_rw_impl_form(F, Env),
                                                                Outf_1 = case (Curmod =:= nil orelse Curmod =:= []) of
                                                                    true -> Rw_1;
                                                                    false -> ['__xa_mod_top', Curmod, Rw_1]
                                                                end,
                                                                xae_mod_rw_top_list_u(OuterTypes, al_cdr(Forms), Env, Stk, al_cons(Outf_1, Acc));
                                                                false -> Rw_2 = xae_mod_rw_expr(F, #{}, Env),
                                                                Outf_2 = case (Curmod =:= nil orelse Curmod =:= []) of
                                                                    true -> Rw_2;
                                                                    false -> ['__xa_mod_top', Curmod, Rw_2]
                                                                end,
                                                                xae_mod_rw_top_list_u(OuterTypes, al_cdr(Forms), Env, Stk, al_cons(Outf_2, Acc))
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
                false ->
                    Rw_3 = xae_mod_rw_expr(F, #{}, Env),
                    Outf_3 = case (Curmod =:= nil orelse Curmod =:= []) of
                        true -> Rw_3;
                        false -> ['__xa_mod_top', Curmod, Rw_3]
                    end,
                    xae_mod_rw_top_list_u(OuterTypes, al_cdr(Forms), Env, Stk, al_cons(Outf_3, Acc))
            end
    end.

%% Increments an authorization count for one legitimate module-flattened qualified declaration.
% -spec xae_mod_ac_inc(string(), xae_str_int_map()) -> xae_str_int_map().
xae_mod_ac_inc(K, Acc) ->
    al_put(Acc, K, al_wrap((al_map_get_or(Acc, K, 0) + 1))).

%% Consumes one authorization count for a qualified declaration, returning `(ok . updated-counts)`.
% -spec xae_mod_ac_consume(string(), xae_str_int_map()) -> any().
xae_mod_ac_consume(K, Acc) ->
    N = al_map_get_or(Acc, K, 0),
    case (N > 0) of
        true -> al_cons(true, al_put(Acc, K, al_wrap((N - 1))));
        false -> al_cons(nil, Acc)
    end.

%% Tallies legitimate module-qualified defs, macros, structs, ADTs, type aliases, traits (`trt:<name>`) and impls
%% (`imp:<module>`, one per impl block a module writes, which flattening wraps in `__xa_mod_top`) emitted by module
%% flattening so post-macro enforcement blocks forged `/` declarations.
% -spec xae_mod_build_authcounts(list(any()), xae_str_int_map()) -> xae_str_int_map().
xae_mod_build_authcounts(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "trait") orelse (Hn =:= "impl") orelse (Hn =:= "__xa_mod_top")) of
                        true -> xae_mod_build_authcounts(al_cdr(Forms), xae_mod_ac_decl(xae_unwrap_mod_top(F), Acc));
                        false -> case (((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) andalso
                            (not al_truthy(xae_mh_copy_form_p(F))) andalso
                            (not al_null(xae_def_hdr_name(al_car(al_cdr(F)))))) of
                            true -> Low = string:lowercase(al_str(xae_def_hdr_name(al_car(al_cdr(F))))),
                            xae_mod_build_authcounts(
                                al_cdr(Forms),
                                case (string_find(Low, "/", 0) >= 0) of
                                    true -> xae_mod_ac_inc(("fn:" ++ Low), Acc);
                                    false -> Acc
                                end
                            );
                            false -> case ((Hn =:= "defmacro") andalso
                                is_atom(al_car(al_cdr(F))) andalso
                                (not al_null(al_car(al_cdr(F))))) of
                                true -> Low_1 = string:lowercase(al_str(al_car(al_cdr(F)))),
                                xae_mod_build_authcounts(
                                    al_cdr(Forms),
                                    case (string_find(Low_1, "/", 0) >= 0) of
                                        true -> xae_mod_ac_inc(("mac:" ++ Low_1), Acc);
                                        false -> Acc
                                    end
                                );
                                false -> case (((Hn =:= "struct") orelse (Hn =:= "defstruct") orelse (Hn =:= "data") orelse (Hn =:= "type")) andalso
                                    (not al_null(xae_def_hdr_name(al_car(al_cdr(F)))))) of
                                    true -> Low_2 = string:lowercase(al_str(xae_def_hdr_name(al_car(al_cdr(F))))),
                                    xae_mod_build_authcounts(
                                        al_cdr(Forms),
                                        case (string_find(Low_2, "/", 0) >= 0) of
                                            true -> xae_mod_ac_inc(("typ:" ++ Low_2), Acc);
                                            false -> Acc
                                        end
                                    );
                                    false -> xae_mod_build_authcounts(al_cdr(Forms), Acc)
                                end
                            end
                        end
                    end;
                false -> xae_mod_build_authcounts(al_cdr(Forms), Acc)
            end
    end.

%% Rejects definitions emitted inside `__xa_mod_top` whose names contain `/` (forged cross-module definitions): the
%% definition or type name, the variant and field names a declaration derives definitions from
%% (`xae-mod-chk-mtop-members`) and an `extern-c` binding. Module flattening wraps a module's own trait and impl
%% declarations, so those are authorized by `xae-mod-decl-auth` instead.
% -spec xae_mod_chk_mtop_inner_def(any()) -> boolean().
xae_mod_chk_mtop_inner_def(Inner) ->
    case ((is_list(Inner) andalso Inner =/= []) andalso
        is_atom(al_car(Inner)) andalso
        al_pairp(al_cdr(Inner))) of
        true ->
            Hn = string:lowercase(al_str(al_car(Inner))),
            case ((Hn =:= "def") orelse
                (Hn =:= "defun") orelse
                (Hn =:= "def-") orelse
                (Hn =:= "defun-local") orelse
                (Hn =:= "defmacro") orelse
                (Hn =:= "struct") orelse
                (Hn =:= "defstruct") orelse
                (Hn =:= "data") orelse
                (Hn =:= "type")) of
                true -> Nm0 = xae_def_hdr_name(al_car(al_cdr(Inner))),
                case ((not (Nm0 =:= nil orelse Nm0 =:= [])) andalso
                    (string_find(string:lowercase(al_str(Nm0)), "/", 0) >= 0)) of
                    true -> xae_raise(("Module error: identifier cannot contain '/': " ++ al_str(Nm0)));
                    false -> xae_mod_chk_mtop_members(Hn, Inner)
                end;
                false -> case (Hn =:= "extern-c") of
                    true -> xae_mod_chk_names_own(xae_mod_decl_names(Hn, Inner), nil);
                    false -> true
                end
            end;
        false -> true
    end.

%% The `xae-mod-chk-decl-members` check of a macro-generated declaration `f` (head `hn`, unqualified type) over the
%% member names that are names under every struct reading (`xae-mod-gen-sure-fields`; xa-mod-chk-mtop-members).
% -spec xae_mod_chk_mtop_members(string(), any()) -> boolean().
xae_mod_chk_mtop_members(Hn, F) ->
    case (Hn =:= "data") of
        true -> xae_mod_chk_variant_members(al_cdr(al_cdr(F)), "");
        false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
            true -> xae_mod_chk_no_slash_names(xae_mod_gen_sure_fields(al_cdr(al_cdr(F))));
            false -> true
        end
    end.

%% The lowercase names declaration `f` (head `hn`) binds globally, in order (xa-mod-decl-names): a trait's name (`""`
%% when its header is malformed) and then its members, an impl's methods, or an `extern-c` binding.
% -spec xae_mod_decl_names(string(), any()) -> list(string()).
xae_mod_decl_names(Hn, F) ->
    A1 = case al_pairp(al_cdr(F)) of
        true -> al_car(al_cdr(F));
        false -> nil
    end,
    case (Hn =:= "trait") of
        true -> al_cons(case ((is_list(A1) andalso A1 =/= []) andalso is_atom(al_car(A1)) andalso (not al_null(al_car(A1)))) of
    true -> string:lowercase(al_str(al_car(A1)));
    false -> ""
end, lists:reverse(xae_mod_trait_members(
    case al_pairp(al_cdr(F)) of
        true -> al_cdr(al_cdr(F));
        false -> nil
    end,
    nil
)));
        false -> case (Hn =:= "impl") of
            true -> lists:reverse(xae_mod_impl_members(al_cdr(F), nil));
            false -> case (is_atom(A1) andalso (not (A1 =:= nil orelse A1 =:= []))) of
                true -> [string:lowercase(al_str(A1))];
                false -> nil
            end
        end
    end.

%% The lowercase member names trait body `ms` binds, onto `acc` (reversed): each required method `(m ...)`, default
%% method (`xae-impl-def-head-p`, as module flattening reads it) and associated type `(:type Name ...)`; the `:super`
%% clause names other traits and is skipped (xa-mod-trait-members).
% -spec xae_mod_trait_members(any(), list(string())) -> list(string()).
xae_mod_trait_members(Ms, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> Acc;
        false -> case (al_truthy(xae_super_kw_p(al_car(Ms))) andalso al_pairp(al_cdr(Ms))) of
            true -> xae_mod_trait_members(al_cdr(al_cdr(Ms)), Acc);
            false -> M = al_car(Ms),
            S = case (not (is_list(M) andalso M =/= [])) of
                true -> nil;
                false -> case (al_truthy(xae_t15_assoc_form_p(M)) orelse al_truthy(xae_impl_def_head_p(al_car(M)))) of
                    true -> case al_pairp(al_cdr(M)) of
                        true -> al_car(al_cdr(M));
                        false -> nil
                    end;
                    false -> al_car(M)
                end
            end,
            xae_mod_trait_members(
                al_cdr(Ms),
                case (is_atom(S) andalso (not (S =:= nil orelse S =:= []))) of
                    true -> al_cons(string:lowercase(al_str(S)), Acc);
                    false -> Acc
                end
            )
        end
    end.

%% The lowercase names of the method definitions among impl entries `xs`, onto `acc` (reversed); the first one's module
%% owns the impl (xa-mod-impl-members).
% -spec xae_mod_impl_members(any(), list(string())) -> list(string()).
xae_mod_impl_members(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false ->
            X = al_car(Xs),
            xae_mod_impl_members(
                al_cdr(Xs),
                case ((is_list(X) andalso X =/= []) andalso
                    al_truthy(xae_impl_def_head_p(al_car(X))) andalso
                    al_pairp(al_cdr(X)) andalso
                    is_atom(al_car(al_cdr(X))) andalso
                    (not al_null(al_car(al_cdr(X))))) of
                    true -> al_cons(string:lowercase(al_str(al_car(al_cdr(X)))), Acc);
                    false -> Acc
                end
            )
    end.

%% Rejects the first of `names` (lowercase binder names) that is no member of module `own`: a name carrying `/` must be
%% `own/<member>`, so nil `own` admits `/`-free names only (xa-mod-chk-names-own).
% -spec xae_mod_chk_names_own(any(), any()) -> boolean().
xae_mod_chk_names_own(Names, Own) ->
    case (not (is_list(Names) andalso Names =/= [])) of
        true -> true;
        false -> case ((string_find(al_car(Names), "/", 0) >= 0) andalso
            ((Own =:= nil orelse Own =:= []) orelse (not (xae_name_mod(al_car(Names)) =:= Own)))) of
            true -> xae_raise(("Module error: identifier cannot contain '/': " ++ al_car(Names)));
            false -> xae_mod_chk_names_own(al_cdr(Names), Own)
        end
    end.

%% Counts one module-flattened trait (`trt:<name>`) or impl (`imp:<module>`) form `f` into `acc`.
% -spec xae_mod_ac_decl(any(), xae_str_int_map()) -> xae_str_int_map().
xae_mod_ac_decl(F, Acc) ->
    Hn = xae_mod_gen_head(F),
    Names = case ((Hn =:= "trait") orelse (Hn =:= "impl")) of
        true -> xae_mod_decl_names(Hn, F);
        false -> nil
    end,
    Own = case (is_list(Names) andalso Names =/= []) of
        true -> xae_name_mod(al_car(Names));
        false -> nil
    end,
    case (Own =:= nil orelse Own =:= []) of
        true -> Acc;
        false -> case (Hn =:= "trait") of
            true -> xae_mod_ac_inc(("trt:" ++ al_car(Names)), Acc);
            false -> xae_mod_ac_inc(("imp:" ++ Own), Acc)
        end
    end.

%% Authorizes trait, impl or `extern-c` form `f` (head `hn`) that module `wown` wraps (nil at top level), returning
%% `(ok . counts)`: its names must be members of its owner (the trait's module, or the module of the impl's first
%% method), and a module-owned one must sit in that module's own wrapper and consume the count flattening gave it; an
%% `extern-c` binding is never module-qualified (xa-mod-enforce-loop).
% -spec xae_mod_decl_auth(string(), any(), any(), boolean(), xae_str_int_map()) -> any().
xae_mod_decl_auth(Hn, F, Wown, Hasauth, Ac) ->
    Names = xae_mod_decl_names(Hn, F),
    Own = case ((not (is_list(Names) andalso Names =/= [])) orelse (Hn =:= "extern-c")) of
        true -> nil;
        false -> xae_name_mod(al_car(Names))
    end,
    _M = xae_mod_chk_names_own(Names, Own),
    Cr = case (Own =:= nil orelse Own =:= []) of
        true -> al_cons(true, Ac);
        false -> case (not (Own =:= Wown)) of
            true -> al_cons(nil, Ac);
            false -> case (not al_truthy(Hasauth)) of
                true -> al_cons(true, Ac);
                false -> xae_mod_ac_consume(
                    case (Hn =:= "trait") of
                        true -> ("trt:" ++ al_car(Names));
                        false -> ("imp:" ++ Own)
                    end,
                    Ac
                )
            end
        end
    end,
    case al_truthy(al_car(Cr)) of
        true -> Cr;
        false -> xae_raise(("Module error: identifier cannot contain '/': " ++ al_car(Names)))
    end.

%% Records all non-exported module definitions as qualified private keys mapped to their owning module.
% -spec xae_mod_add_privs_for(string(), xae_str_list(), xae_str_set(), xae_str_map()) -> xae_str_map().
xae_mod_add_privs_for(Mname, Ks, Expmap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            D = al_car(Ks),
            case maps:is_key(D, Expmap) of
                true -> xae_mod_add_privs_for(Mname, al_cdr(Ks), Expmap, Acc);
                false -> xae_mod_add_privs_for(Mname, al_cdr(Ks), Expmap, al_put(Acc, (Mname ++ "/" ++ D), Mname))
            end
    end.

%% Builds the global map of private qualified module symbols used to enforce encapsulation after macro expansion.
% -spec xae_mod_build_privmap_loop(xae_str_list(), #{string() => list()}, xae_str_map()) -> xae_str_map().
xae_mod_build_privmap_loop(Mns, Modmap, Acc) ->
    case (Mns =:= nil orelse Mns =:= []) of
        true -> Acc;
        false ->
            Mn = al_car(Mns),
            Mrec = maps:get(Mn, Modmap, nil),
            Expmap = al_at(Mrec, 0),
            Defmap = al_at(Mrec, 1),
            xae_mod_build_privmap_loop(
                al_cdr(Mns),
                Modmap,
                xae_mod_add_privs_for(Mn, maps:keys(Defmap), Expmap, Acc)
            )
    end.

%% Iteratively scans an AST tree and raises a Module error if any private symbol is referenced outside its owning module.
%% Impl helpers and specializations are checked as the names they are as private as (`xae-mod-priv-hit`).
% -spec xae_mod_chk_priv_stk(list(any()), xae_str_map(), any()) -> boolean().
xae_mod_chk_priv_stk(Stk, Privmap, Ownmod) ->
    case ((al_len(Privmap) =:= 0) orelse (Stk =:= nil orelse Stk =:= [])) of
        true -> true;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> Hit = xae_mod_priv_hit(string:lowercase(al_str(X)), Privmap),
                case ((not (Hit =:= nil orelse Hit =:= [])) andalso
                    ((Ownmod =:= nil orelse Ownmod =:= []) orelse (not (al_cdr(Hit) =:= Ownmod)))) of
                    true ->
                        Low = al_car(Hit),
                        Sl = xae_mod_last_slash(Low, 0, -1),
                        Mem = case (Sl < 0) of
                            true -> Low;
                            false -> al_sub(Low, al_wrap((Sl + 1)), al_len(Low))
                        end,
                        xae_raise(("Module error: symbol " ++ Mem ++ " is not exported by module " ++ al_cdr(Hit)));
                    false -> xae_mod_chk_priv_stk(Rem, Privmap, Ownmod)
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xae_mod_chk_priv_stk([al_car(X) | al_cons(al_cdr(X), Rem)], Privmap, Ownmod);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xae_mod_chk_priv_stk(xae_push_vec_work(X, al_wrap((al_len(X) - 1)), Rem), Privmap, Ownmod);
                        false -> xae_mod_chk_priv_stk(Rem, Privmap, Ownmod)
                    end
                end
            end
    end.

%% Generated-name collision guard (twin of the compiler's xa-mod-chk-gen-collisions). Macro output in a `__xa_mod_top`
%% wrapper defines global names, so a same-named definition with a different form from another scope (a module, or
%% top-level code) would silently rebind the first scope's calls; such a pair is rejected. Tracked: every `/`-free
%% `def`/`def-`/`defun`/`defun-local` name and every helper a `/`-free `struct`/`defstruct`/`data` declaration
%% generates. One scope may repeat a name (last wins) until a second scope binds it; from then on every definition of
%% it, from any scope, must be equivalent. Every declaration's member names are checked for a forged `/` too
%% (`xae-mod-chk-decl-members`).
% -spec xae_mod_chk_gen_collisions(list(any()), #{string() => any()}) -> boolean().
xae_mod_chk_gen_collisions(Forms, Seen) ->
    Units = xae_mod_gen_units(xae_mod_gen_own_all(nil, Forms, nil), nil),
    xae_mod_gen_scan(Units, Units, Seen, nil, xae_mod_gen_decls(Forms, #{})).

%% Prepends `(own . x)` for every form x of `xs` (in order) onto `rest`.
% -spec xae_mod_gen_own_all(any(), any(), list(any())) -> list(any()).
xae_mod_gen_own_all(Own, Xs, Rest) ->
    (xae_mod_gen_own_rev(Own, Xs, nil) ++ Rest).

%% `(own . x)` for each form x of `xs`, preserving order.
% -spec xae_mod_gen_own_rev(any(), any(), list(any())) -> list(any()).
xae_mod_gen_own_rev(Own, Xs, Acc) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xae_mod_gen_own_rev(Own, al_cdr(Xs), al_cons(al_cons(Own, al_car(Xs)), Acc));
        false -> lists:reverse(Acc)
    end.

%% Lowercase head of a top-level form with at least one argument, or "".
% -spec xae_mod_gen_head(any()) -> string().
xae_mod_gen_head(F) ->
    case ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        (not al_null(al_car(F))) andalso
        al_pairp(al_cdr(F))) of
        true -> string:lowercase(al_str(al_car(F)));
        false -> ""
    end.

%% Whether `hn` is a definition head (`def`, `def-`, `defun`, `defun-local`).
% -spec xae_mod_gen_def_head_p(string()) -> boolean().
xae_mod_gen_def_head_p(Hn) ->
    ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")).

%% Whether `hn` is a struct/data declaration head (`struct`, `defstruct`, `data`).
% -spec xae_mod_gen_decl_head_p(string()) -> boolean().
xae_mod_gen_decl_head_p(Hn) ->
    ((Hn =:= "struct") orelse (Hn =:= "defstruct") orelse (Hn =:= "data")).

%% The `(own . form)` units of the work list `stk`, in order: a `progn` body is spliced under its owner and the form of
%% a `(__xa_mod_top mod form)` wrapper belongs to module `mod` (nil owns top-level code).
% -spec xae_mod_gen_units(list(any()), list(any())) -> list(any()).
xae_mod_gen_units(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> lists:reverse(Acc);
        false ->
            U = al_car(Stk),
            F = al_cdr(U),
            Hn = xae_mod_gen_head(F),
            case ((Hn =:= "__xa_mod_top") andalso al_pairp(al_cdr(al_cdr(F)))) of
                true -> xae_mod_gen_units(al_cons(al_cons(al_car(al_cdr(F)), al_nth(2, F)), al_cdr(Stk)), Acc);
                false -> case ((Hn =:= "progn") andalso al_truthy(xae_proper_list_p(F))) of
                    true -> xae_mod_gen_units(xae_mod_gen_own_all(al_car(U), al_cdr(F), al_cdr(Stk)), Acc);
                    false -> xae_mod_gen_units(al_cdr(Stk), al_cons(U, Acc))
                end
            end
    end.

%% Lowercase header name of a definition or type declaration `f`, or "" when it has none.
% -spec xae_mod_gen_hdr_str(any()) -> string().
xae_mod_gen_hdr_str(F) ->
    Nm0 = xae_def_hdr_name(al_car(al_cdr(F))),
    case (Nm0 =:= nil orelse Nm0 =:= []) of
        true -> "";
        false -> string:lowercase(al_str(Nm0))
    end.

%% Folds the guard over `rest`, a suffix of `units`; `seen` and `pins` as in `xae-mod-gen-note`, `decls` the declared
%% types of `xae-mod-gen-decls`.
% -spec xae_mod_gen_scan(list(any()), list(any()), #{string() => any()}, any(), any()) -> boolean().
xae_mod_gen_scan(Rest, Units, Seen, Pins, Decls) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> true;
        false ->
            Own = al_car(al_car(Rest)),
            F = al_cdr(al_car(Rest)),
            Hn = xae_mod_gen_head(F),
            R = case al_truthy(xae_mod_gen_def_head_p(Hn)) of
                true -> Nm = xae_mod_gen_hdr_str(F),
                case ((Nm =:= "") orelse (string_find(Nm, "/", 0) >= 0)) of
                    true -> al_cons(Seen, Pins);
                    false ->
                        xae_mod_gen_note(
                            Nm,
                            Own,
                            al_cons(case ((Hn =:= "def") orelse (Hn =:= "defun")) of
                                true -> def;
                                false -> 'def-'
                            end, al_cdr(F)),
                            Units,
                            Seen,
                            Pins,
                            Decls
                        )
                end;
                false -> case al_truthy(xae_mod_gen_decl_head_p(Hn)) of
                    true -> _M = xae_mod_chk_decl_members(Hn, F, Decls),
                    xae_mod_gen_note_all(
                        xae_mod_gen_decl_names(Hn, F, Decls),
                        Own,
                        [
                            '__xa_gen_decl',
                            al_cons(case (Hn =:= "data") of
                                true -> data;
                                false -> struct
                            end, al_cdr(F))
                        ],
                        Units,
                        Seen,
                        Pins,
                        Decls
                    );
                    false -> al_cons(Seen, Pins)
                end
            end,
            xae_mod_gen_scan(al_cdr(Rest), Units, al_car(R), al_cdr(R), Decls)
    end.

%% `xae-mod-gen-note` for each of `names` with one shared `form`; returns `(seen . pins)`.
% -spec xae_mod_gen_note_all(any(), any(), any(), list(any()), #{string() => any()}, any(), any()) -> any().
xae_mod_gen_note_all(Names, Own, Form, Units, Seen, Pins, Decls) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Seen, Pins);
        false ->
            R = xae_mod_gen_note(al_car(Names), Own, Form, Units, Seen, Pins, Decls),
            xae_mod_gen_note_all(al_cdr(Names), Own, Form, Units, al_car(R), al_cdr(R), Decls)
    end.

%% Records definition `form` of global name `nm` from scope `own` (a module name, nil for top-level code); returns
%% `(seen . pins)`. `seen` maps a name to `(first-own shared other-own form)`: while one scope owns the name it may
%% redefine it (last wins); an equivalent definition from another scope makes the name shared, and from then on every
%% definition from any scope must stay equivalent. Anything else raises, naming a scope other than `own`. `pins` is nil
%% until a comparison first needs `(list (xae-mod-gen-pins units (map) decls))` (xa-mod-gen-note).
% -spec xae_mod_gen_note(string(), any(), any(), list(any()), #{string() => any()}, any(), any()) -> any().
xae_mod_gen_note(Nm, Own, Form, Units, Seen, Pins, Decls) ->
    case (not maps:is_key(Nm, Seen)) of
        true -> al_cons(al_put(Seen, Nm, [Own, nil, nil, Form]), Pins);
        false -> case (al_null(al_nth(1, maps:get(Nm, Seen, nil))) andalso
            (Own =:= al_nth(0, maps:get(Nm, Seen, nil)))) of
            true -> al_cons(al_put(Seen, Nm, [Own, nil, nil, Form]), Pins);
            false -> E = maps:get(Nm, Seen, nil),
            Pins1 = case ((not (Pins =:= nil orelse Pins =:= [])) orelse (al_nth(3, E) =:= Form)) of
                true -> Pins;
                false -> [xae_mod_gen_pins(Units, #{}, Decls)]
            end,
            case al_truthy(xae_mod_gen_same_p(al_nth(3, E), Form, al_car(Pins1))) of
                true ->
                    al_cons(case al_truthy(al_nth(1, E)) of
    true -> Seen;
    false -> al_put(Seen, Nm, [al_nth(0, E), true, Own, al_nth(3, E)])
end, Pins1);
                false ->
                    xae_raise(
                        ("Module error: generated definition `" ++ Nm ++ "` in " ++ xae_mod_gen_scope(Own) ++ " conflicts with the one in " ++ xae_mod_gen_scope(
                            case (al_truthy(al_nth(1, E)) andalso (Own =:= al_nth(0, E))) of
                                true -> al_nth(2, E);
                                false -> al_nth(0, E)
                            end
                        ) ++ " (macro-generated definition names are global; give each expansion a distinct name)")
                    )
            end
        end
    end.

%% Diagnostic name of a definition scope: `module NAME`, or `top-level code` for nil.
% -spec xae_mod_gen_scope(any()) -> string().
xae_mod_gen_scope(Own) ->
    case (Own =:= nil orelse Own =:= []) of
        true -> "top-level code";
        false -> ("module " ++ al_str(Own))
    end.

%% The global helper names (lowercase) a `/`-free struct/defstruct (`hn`) or data declaration `f` generates; nil for a
%% qualified or unnamed one; `decls` as in `xae-mod-gen-sfields` (xa-mod-gen-decl-names).
% -spec xae_mod_gen_decl_names(string(), any(), any()) -> list(string()).
xae_mod_gen_decl_names(Hn, F, Decls) ->
    Nm = xae_mod_gen_hdr_str(F),
    case ((Nm =:= "") orelse (string_find(Nm, "/", 0) >= 0)) of
        true -> nil;
        false -> case (Hn =:= "data") of
            true -> xae_mod_gen_variant_names(al_cdr(al_cdr(F)), [(Nm ++ "-p")]);
            false -> xae_mres_field_names(
                Nm,
                xae_mod_gen_sfields(al_car(al_cdr(F)), al_cdr(al_cdr(F)), Decls),
                [("make-" ++ Nm), (Nm ++ "-p")]
            )
        end
    end.

%% Field specs of struct specs `r2` (header `hdr`), read as `xae-defstruct-raw-fields` does: a lone list spec `(a X)`
%% is the typed field `a` when X is surely a type (`xae-mod-gen-sure-type-p`, with the declared types `decls`);
%% otherwise it may be the old-syntax field list `a X ...`, decided later against the type table, whose names include
%% the typed reading's, so its elements are returned (xa-mod-gen-sfields, which also takes an inline refinement).
xae_mod_gen_sfields(Hdr, R2, Decls) ->
    F0 = case ((is_list(R2) andalso R2 =/= []) andalso al_null(al_cdr(R2))) of
        true -> al_car(R2);
        false -> nil
    end,
    case (not (is_list(F0) andalso F0 =/= [])) of
        true -> R2;
        false -> case (is_atom(al_car(F0)) andalso
            al_pairp(al_cdr(F0)) andalso
            al_null(al_cdr(al_cdr(F0))) andalso
            al_truthy(xae_mod_gen_sure_type_p(al_car(al_cdr(F0)), Hdr, Decls))) of
            true -> R2;
            false -> F0
        end
    end.

%% Whether field type `x` is a type to the struct reader whatever else the program declares: a type application
%% `(C ...)`, a `/`-qualified name, a `!` name (a unique container), a builtin type both readers take bare
%% (`xae-mod-gen-builtin-type-p`), a declared type of `decls` or one of header `hdr`'s type parameters
%% (xa-mod-gen-sure-type-p).
% -spec xae_mod_gen_sure_type_p(any(), any(), any()) -> boolean().
xae_mod_gen_sure_type_p(X, Hdr, Decls) ->
    case al_truthy(xae_t21a_ntbase_p(X)) of
        true -> true;
        false -> case (is_list(X) andalso X =/= []) of
            true -> case is_atom(al_car(X)) of
                true ->
                    case (not al_null(al_car(X))) of true -> xae_proper_list_p(X); false -> nil end;
                false -> nil
            end;
            false -> case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
                true -> S = string:lowercase(al_str(X)),
                case (string_find(S, "/", 0) >= 0) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case ((al_len(S) > 1) andalso (al_at(S, 0) =:= 33)) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case xae_mod_gen_builtin_type_p(X, S) of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        case maps:is_key(S, Decls) of
                                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                            _ ->
                                                case (is_list(Hdr) andalso Hdr =/= []) of
                                                    true ->
                                                        xae_mod_gen_sym_in_p(S, al_cdr(Hdr));
                                                    false -> nil
                                                end
                                        end
                                end
                        end
                end;
                false -> nil
            end
        end
    end.

%% Builtin type names (`s`, lowercase of symbol `x`) both struct readers take as a bare field type: the known type names
%% but the keywords and non-type spellings the compiler's reader refuses (xa-mod-gen-builtin-type-p).
% -spec xae_mod_gen_builtin_type_p(any(), string()) -> boolean().
xae_mod_gen_builtin_type_p(X, S) ->
    case al_truthy(xae_known_type_sym_p(X)) of
        true ->
            (not ((S =:= "values") orelse
    (S =:= "struct") orelse
    (S =:= "data") orelse
    (S =:= "type") orelse
    (S =:= "module") orelse
    (S =:= "import") orelse
    (S =:= "t") orelse
    (S =:= "nil") orelse
    (S =:= "_") orelse
    (S =:= "?") orelse
    (S =:= "tuple")));
        false -> nil
    end.

%% The lowercase names (a set) of the struct, defstruct, data and type declarations written directly at top level or as
%% the form of a `(__xa_mod_top mod form)` wrapper, all registered by the prescan before any struct is read; the
%% compiler's reader leaves a `progn` body's declarations unknown, so neither tool counts them (xa-mod-gen-decls).
% -spec xae_mod_gen_decls(list(any()), #{string() => any()}) -> #{string() => any()}.
xae_mod_gen_decls(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            F0 = al_car(Forms),
            F = case ((xae_mod_gen_head(F0) =:= "__xa_mod_top") andalso
                al_pairp(al_cdr(al_cdr(F0))) andalso
                al_null(al_cdr(al_cdr(al_cdr(F0))))) of
                true -> al_nth(2, F0);
                false -> F0
            end,
            Hn = xae_mod_gen_head(F),
            Hdr = case (Hn =:= "") of
                true -> nil;
                false -> al_car(al_cdr(F))
            end,
            Ok = case (Hn =:= "type") of
                true -> (xae_proper_list_len_loop(F, 0) =:= 3);
                false -> case al_truthy(xae_mod_gen_decl_head_p(Hn)) of
                    true -> (is_atom(Hdr) orelse
                        ((is_list(Hdr) andalso Hdr =/= []) andalso (xae_proper_list_len_loop(al_cdr(Hdr), 0) > 0)));
                    false -> nil
                end
            end,
            Nm = case al_truthy(Ok) of
                true -> xae_mod_gen_hdr_str(F);
                false -> ""
            end,
            xae_mod_gen_decls(
                al_cdr(Forms),
                case (Nm =:= "") of
                    true -> Acc;
                    false -> al_put(Acc, Nm, true)
                end
            )
    end.

%% Rejects a forged `/` in a member name of struct/defstruct/data declaration `f` (head `hn`): every struct field (read
%% with `decls`) and variant field must be `/`-free under any type name, and every variant too under an unqualified type;
%% a module's own flattened `(data m/T m/V ...)` keeps each variant under its type's prefix `m/` (xa-mod-chk-decl-members).
% -spec xae_mod_chk_decl_members(string(), any(), any()) -> boolean().
xae_mod_chk_decl_members(Hn, F, Decls) ->
    Nm = xae_mod_gen_hdr_str(F),
    Sl = xae_mod_last_slash(Nm, 0, -1),
    case (Hn =:= "data") of
        true ->
            xae_mod_chk_variant_members(
                al_cdr(al_cdr(F)),
                case (Sl < 0) of
                    true -> "";
                    false -> al_sub(Nm, 0, al_wrap((Sl + 1)))
                end
            );
        false -> xae_mod_chk_no_slash_names(xae_mod_gen_sfields(al_car(al_cdr(F)), al_cdr(al_cdr(F)), Decls))
    end.

%% Checks data variants `vars` for `xae-mod-chk-decl-members`: a variant name may carry `/` only inside the prefix `pfx`
%% of its qualified type (empty for an unqualified type), and a variant field never.
% -spec xae_mod_chk_variant_members(any(), string()) -> boolean().
xae_mod_chk_variant_members(Vars, Pfx) ->
    case (not (is_list(Vars) andalso Vars =/= [])) of
        true -> true;
        false ->
            V = al_car(Vars),
            Vs = case (is_list(V) andalso V =/= []) of
                true -> al_car(V);
                false -> V
            end,
            Vn = case (is_atom(Vs) andalso (not (Vs =:= nil orelse Vs =:= []))) of
                true -> string:lowercase(al_str(Vs));
                false -> ""
            end,
            OwnP = ((al_len(Pfx) > 0) andalso
                (al_len(Vn) >= al_len(Pfx)) andalso
                (al_sub(Vn, 0, al_len(Pfx)) =:= Pfx)),
            _Vn = case (string_find(
                Vn,
                "/",
                case al_truthy(OwnP) of
                    true -> al_len(Pfx);
                    false -> 0
                end
            ) >= 0) of
                true -> xae_raise(("Module error: identifier cannot contain '/': " ++ al_str(Vs)));
                false -> true
            end,
            _Vf = case (is_list(V) andalso V =/= []) of
                true -> xae_mod_chk_no_slash_names(al_cdr(V));
                false -> true
            end,
            xae_mod_chk_variant_members(al_cdr(Vars), Pfx)
    end.

%% Rejects a `/` in the name of any field spec of `specs` (a bare name or `(name T ...)`).
% -spec xae_mod_chk_no_slash_names(any()) -> boolean().
xae_mod_chk_no_slash_names(Specs) ->
    case (not (is_list(Specs) andalso Specs =/= [])) of
        true -> true;
        false ->
            Fs = xae_mres_field_sym(al_car(Specs)),
            _Ok = case (is_atom(Fs) andalso
                (not (Fs =:= nil orelse Fs =:= [])) andalso
                (string_find(al_str(Fs), "/", 0) >= 0)) of
                true -> xae_raise(("Module error: identifier cannot contain '/': " ++ al_str(Fs)));
                false -> true
            end,
            xae_mod_chk_no_slash_names(al_cdr(Specs))
    end.

%% The field specs of struct specs `r2` that name a field however the reader takes a lone list spec: a lone `(a X)`
%% gives only `a` (X is a field only when it is no type, so then it carries no `/`); every other spec list is all
%% fields (xa-mod-gen-sure-fields).
xae_mod_gen_sure_fields(R2) ->
    F0 = case ((is_list(R2) andalso R2 =/= []) andalso al_null(al_cdr(R2))) of
        true -> al_car(R2);
        false -> nil
    end,
    case (not (is_list(F0) andalso F0 =/= [])) of
        true -> R2;
        false -> case (is_atom(al_car(F0)) andalso al_pairp(al_cdr(F0)) andalso al_null(al_cdr(al_cdr(F0)))) of
            true -> [al_car(F0)];
            false -> F0
        end
    end.

%% Whether some symbol of list `xs` has the lowercase name `s`.
% -spec xae_mod_gen_sym_in_p(string(), any()) -> boolean().
xae_mod_gen_sym_in_p(S, Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (is_atom(al_car(Xs)) andalso
            (not al_null(al_car(Xs))) andalso
            (string:lowercase(al_str(al_car(Xs))) =:= S)) of
            true -> true;
            false -> xae_mod_gen_sym_in_p(S, al_cdr(Xs))
        end
    end.

%% The `/`-free constructor, predicate and field accessor names of data variants `vars`, onto `acc`.
% -spec xae_mod_gen_variant_names(any(), list(string())) -> list(string()).
xae_mod_gen_variant_names(Vars, Acc) ->
    case (not (is_list(Vars) andalso Vars =/= [])) of
        true -> Acc;
        false ->
            V = al_car(Vars),
            Vs = case (is_list(V) andalso V =/= []) of
                true -> al_car(V);
                false -> V
            end,
            Vn = case (is_atom(Vs) andalso (not (Vs =:= nil orelse Vs =:= []))) of
                true -> string:lowercase(al_str(Vs));
                false -> ""
            end,
            xae_mod_gen_variant_names(
                al_cdr(Vars),
                case ((Vn =:= "") orelse (string_find(Vn, "/", 0) >= 0)) of
                    true -> Acc;
                    false -> case (is_list(V) andalso V =/= []) of
                        true -> xae_mres_vfield_names(Vn, al_cdr(V), [Vn | al_cons((Vn ++ "-p"), Acc)]);
                        false -> [Vn | al_cons((Vn ++ "-p"), Acc)]
                    end
                end
            )
    end.

%% True when generated definitions `a` and `b` are equal up to a consistent renaming of the gensym ids (`__mg_<id>_`) of
%% their local names; a gensym in `pins` (it names a global or is used as data) must match exactly (xa-mod-gen-same-p).
% -spec xae_mod_gen_same_p(any(), any(), any()) -> boolean().
xae_mod_gen_same_p(A, B, Pins) ->
    ((A =:= B) orelse
        (xae_mod_gen_canon([A], nil, #{}, 0, Pins) =:= xae_mod_gen_canon([B], nil, #{}, 0, Pins))).

%% Gensym id span of a lowercase symbol name: `(start . end)` of `__mg_<digits>` (end at the `_` after the digits), or
%% nil when the name carries no gensym (the compiler's xa-mpm-mg-span).
% -spec xae_mod_gen_mg_span(string()) -> any().
xae_mod_gen_mg_span(S) ->
    I = string_find(S, "__mg_", 0),
    case (I < 0) of
        true -> nil;
        false ->
            J = xae_mod_gen_digits_end(S, al_wrap((I + 5)), al_len(S)),
            case ((J > al_wrap((I + 5))) andalso (J < al_len(S)) andalso (al_at(S, J) =:= 95)) of
                true -> al_cons(I, J);
                false -> nil
            end
    end.

%% Index of the first non-digit byte of `s` at or after `i`.
% -spec xae_mod_gen_digits_end(string(), integer(), integer()) -> integer().
xae_mod_gen_digits_end(S, I, N) ->
    case ((I < N) andalso (al_at(S, I) >= 48) andalso (al_at(S, I) =< 57)) of
        true -> xae_mod_gen_digits_end(S, al_wrap((I + 1)), N);
        false -> I
    end.

%% Flattens a work list of forms into canonical tokens (reversed), renumbering gensym ids by first occurrence (tag "g")
%% except in the names of `pins`, which stay plain symbols (tag "s", exact case) like every other symbol.
% -spec xae_mod_gen_canon(list(any()), list(any()), any(), integer(), any()) -> list(any()).
xae_mod_gen_canon(Stk, Acc, Idmap, Nid, Pins) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (X =:= nil orelse X =:= []) of
                true -> xae_mod_gen_canon(Rem, al_cons(["n"], Acc), Idmap, Nid, Pins);
                false -> case is_atom(X) of
                    true -> S = al_str(X),
                    Ls = string:lowercase(S),
                    Sp = case ((not (Pins =:= nil orelse Pins =:= [])) andalso maps:is_key(Ls, Pins)) of
                        true -> nil;
                        false -> xae_mod_gen_mg_span(Ls)
                    end,
                    case (Sp =:= nil orelse Sp =:= []) of
                        true -> xae_mod_gen_canon(Rem, al_cons(al_cons("s", S), Acc), Idmap, Nid, Pins);
                        false ->
                            Id = al_sub(S, al_wrap((al_car(Sp) + 5)), al_cdr(Sp)),
                            K = case maps:is_key(Id, Idmap) of
                                true -> maps:get(Id, Idmap, nil);
                                false -> Nid
                            end,
                            xae_mod_gen_canon(
                                Rem,
                                al_cons(al_cons("g", (al_sub(S, 0, al_car(Sp)) ++ "__mg_c" ++ al_str(K) ++ al_sub(S, al_cdr(Sp), al_len(S)))), Acc),
                                case maps:is_key(Id, Idmap) of
                                    true -> Idmap;
                                    false -> al_put(Idmap, Id, K)
                                end,
                                case maps:is_key(Id, Idmap) of
                                    true -> Nid;
                                    false -> al_wrap((Nid + 1))
                                end,
                                Pins
                            )
                    end;
                    false -> case (is_list(X) andalso X =/= []) of
                        true -> xae_mod_gen_canon([al_car(X) | al_cons(al_cdr(X), Rem)], al_cons(["p"], Acc), Idmap, Nid, Pins);
                        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                            true -> xae_mod_gen_canon(
                                xae_push_vec_work(X, al_wrap((al_len(X) - 1)), Rem),
                                al_cons(al_cons("v", al_len(X)), Acc),
                                Idmap,
                                Nid,
                                Pins
                            );
                            false -> xae_mod_gen_canon(Rem, al_cons(al_cons("a", X), Acc), Idmap, Nid, Pins)
                        end
                    end
                end
            end
    end.

%% The gensym-bearing (`__mg_`) names (lowercase set) that `xae-mod-gen-same-p` must compare exactly, over the top-level
%% `units`: global names (definition names, struct/data type and helper names, read with the declared types `decls`)
%% and every gensym used as data (`xae-mod-gen-pin-walk`); in any other top-level form, every gensym (xa-mod-gen-pins).
% -spec xae_mod_gen_pins(list(any()), any(), any()) -> any().
xae_mod_gen_pins(Units, Acc, Decls) ->
    case (Units =:= nil orelse Units =:= []) of
        true -> Acc;
        false ->
            F = al_cdr(al_car(Units)),
            Hn = xae_mod_gen_head(F),
            xae_mod_gen_pins(
                al_cdr(Units),
                case al_truthy(xae_mod_gen_def_head_p(Hn)) of
                    true -> xae_mod_gen_pin_walk([[F]], xae_mod_gen_pin_strs([xae_mod_gen_hdr_str(F)], Acc));
                    false -> case al_truthy(xae_mod_gen_decl_head_p(Hn)) of
                        true -> xae_mod_gen_pin_walk(
                            [[F]],
                            xae_mod_gen_pin_strs(al_cons(xae_mod_gen_hdr_str(F), xae_mod_gen_decl_names(Hn, F, Decls)), Acc)
                        );
                        false -> xae_mod_gen_pin_walk([al_cons(F, true)], Acc)
                    end
                end,
                Decls
            )
    end.

%% Adds each gensym-bearing name of `strs` to the set `acc`.
xae_mod_gen_pin_strs(Strs, Acc) ->
    case (Strs =:= nil orelse Strs =:= []) of
        true -> Acc;
        false -> case (string_find(al_car(Strs), "__mg_", 0) >= 0) of
            true -> xae_mod_gen_pin_strs(al_cdr(Strs), al_put(Acc, al_car(Strs), true));
            false -> xae_mod_gen_pin_strs(al_cdr(Strs), Acc)
        end
    end.

%% Adds to the set `acc` the lowercase name of every gensym-bearing symbol of the work list `stk` of `(x . data)` items
%% that sits in a data position (`data` non-nil): under `quote`, in a vector literal (a raw vector or its `__xa_vec_lit`
%% form), among `case` keys, as the key of a `(record ...)` / `(!record ...)` field (a map key), or inside a `quasiquote`
%% template, whose depth `data` counts so an evaluated `,x` / `,@x` hole stays code (xa-mod-gen-pin-walk).
% -spec xae_mod_gen_pin_walk(list(any()), any()) -> any().
xae_mod_gen_pin_walk(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(al_car(Stk)),
            D = al_cdr(al_car(Stk)),
            Rem = al_cdr(Stk),
            Hn = case ((is_list(X) andalso X =/= []) andalso is_atom(al_car(X)) andalso (not al_null(al_car(X)))) of
                true -> string:lowercase(al_str(al_car(X)));
                false -> ""
            end,
            case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
                true -> xae_mod_gen_pin_walk(
                    Rem,
                    case al_truthy(D) of
                        true -> xae_mod_gen_pin_strs([string:lowercase(al_str(X))], Acc);
                        false -> Acc
                    end
                );
                false -> case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                    true -> xae_mod_gen_pin_walk(al_cons(al_cons(al_cdr(X), true), Rem), Acc);
                    false -> case (Hn =:= "quasiquote") of
                        true -> xae_mod_gen_pin_walk(
                            al_cons(al_cons(al_cdr(X), case (D =:= nil orelse D =:= []) of
                                true -> 1;
                                false -> case (D =:= true) of
                                    true -> true;
                                    false -> al_wrap((D + 1))
                                end
                            end), Rem),
                            Acc
                        );
                        false -> case (((Hn =:= "unquote") orelse (Hn =:= "unquote-splicing")) andalso is_number(D)) of
                            true -> xae_mod_gen_pin_walk(
                                al_cons(al_cons(al_cdr(X), case (D > 1) of
                                    true -> al_wrap((D - 1));
                                    false -> nil
                                end), Rem),
                                Acc
                            );
                            false -> case ((Hn =:= "case") andalso al_pairp(al_cdr(X))) of
                                true -> xae_mod_gen_pin_walk(
                                    al_cons(al_cons(al_car(al_cdr(X)), D), xae_mod_gen_pin_clauses(al_cdr(al_cdr(X)), D, Rem)),
                                    Acc
                                );
                                false -> case ((Hn =:= "record") orelse (Hn =:= "!record")) of
                                    true -> xae_mod_gen_pin_walk(xae_mod_gen_pin_rec(al_cdr(X), D, Rem), Acc);
                                    false -> case (is_list(X) andalso X =/= []) of
                                        true -> xae_mod_gen_pin_walk([al_cons(al_car(X), D) | al_cons(al_cons(al_cdr(X), D), Rem)], Acc);
                                        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                                            true -> xae_mod_gen_pin_walk(xae_mod_gen_pin_vec(X, 0, al_len(X), Rem), Acc);
                                            false -> xae_mod_gen_pin_walk(Rem, Acc)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Pushes the items `its` of a record type onto `rem` for `xae-mod-gen-pin-walk`: each field's key as data, the rest of
%% the field (`:opt` and its type) and every other item (`&open` and a row variable) as `d` (xa-mod-gen-pin-rec).
% -spec xae_mod_gen_pin_rec(any(), any(), list(any())) -> list(any()).
xae_mod_gen_pin_rec(Its, D, Rem) ->
    case (not (is_list(Its) andalso Its =/= [])) of
        true -> al_cons(al_cons(Its, D), Rem);
        false -> case al_pairp(al_car(Its)) of
            true -> xae_mod_gen_pin_rec(
                al_cdr(Its),
                D,
                [al_cons(al_car(al_car(Its)), true) | al_cons(al_cons(al_cdr(al_car(Its)), D), Rem)]
            );
            false -> xae_mod_gen_pin_rec(al_cdr(Its), D, al_cons(al_cons(al_car(Its), D), Rem))
        end
    end.

%% Pushes the elements of vector `v` from index `i` onto `rem` as data items.
% -spec xae_mod_gen_pin_vec(any(), integer(), integer(), list(any())) -> list(any()).
xae_mod_gen_pin_vec(V, I, N, Rem) ->
    case (I >= N) of
        true -> Rem;
        false -> xae_mod_gen_pin_vec(V, al_wrap((I + 1)), N, al_cons(al_cons(al_at(V, I), true), Rem))
    end.

%% Pushes the `case` clauses `cls` onto `rem` for `xae-mod-gen-pin-walk`: each clause's keys as data, its body as `d`.
% -spec xae_mod_gen_pin_clauses(any(), any(), list(any())) -> list(any()).
xae_mod_gen_pin_clauses(Cls, D, Rem) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> al_cons(al_cons(Cls, D), Rem);
        false -> case al_pairp(al_car(Cls)) of
            true -> xae_mod_gen_pin_clauses(
                al_cdr(Cls),
                D,
                [al_cons(al_car(al_car(Cls)), true) | al_cons(al_cons(al_cdr(al_car(Cls)), D), Rem)]
            );
            false -> xae_mod_gen_pin_clauses(al_cdr(Cls), D, al_cons(al_cons(al_car(Cls), D), Rem))
        end
    end.

%% Enforces module privacy and authorized qualified declarations across top-level forms, unwrapping `__xa_mod_top` markers
%% and splicing every proper `progn` body (wrapped bodies stay with their module), whose declarations the evaluator runs
%% as top-level ones.
% -spec xae_mod_enforce_privs_loop(list(any()), xae_str_map(), boolean(), xae_str_int_map(), list(any())) -> list(any()).
xae_mod_enforce_privs_loop(Forms, Privmap, Hasauth, Authcounts, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "progn") andalso al_truthy(xae_proper_list_p(F))) of
                        true -> xae_mod_enforce_privs_loop((al_cdr(F) ++ al_cdr(Forms)), Privmap, Hasauth, Authcounts, Acc);
                        false -> case ((Hn =:= "__xa_mod_top") andalso
                            al_pairp(al_cdr(F)) andalso
                            al_pairp(al_cdr(al_cdr(F))) andalso
                            al_null(al_cdr(al_cdr(al_cdr(F)))) andalso
                            (xae_mod_gen_head(al_nth(2, F)) =:= "progn") andalso
                            al_truthy(xae_proper_list_p(al_nth(2, F)))) of
                            true -> xae_mod_enforce_privs_loop(
                                (lists:reverse(xae_mac_wrap_mtop_onto(al_car(al_cdr(F)), al_cdr(al_nth(2, F)), nil)) ++ al_cdr(Forms)),
                                Privmap,
                                Hasauth,
                                Authcounts,
                                Acc
                            );
                            false -> case ((Hn =:= "__xa_mod_top") andalso
                                al_pairp(al_cdr(F)) andalso
                                al_pairp(al_cdr(al_cdr(F))) andalso
                                al_null(al_cdr(al_cdr(al_cdr(F))))) of
                                true -> Own = al_car(al_cdr(F)),
                                Inn = al_nth(2, F),
                                Ihn = xae_mod_gen_head(Inn),
                                _Ns = xae_mod_chk_mtop_inner_def(Inn),
                                Cr = case ((Ihn =:= "trait") orelse (Ihn =:= "impl")) of
                                    true -> xae_mod_decl_auth(Ihn, Inn, Own, Hasauth, Authcounts);
                                    false -> al_cons(true, Authcounts)
                                end,
                                _Ok = xae_mod_chk_priv_stk([Inn], Privmap, Own),
                                xae_mod_enforce_privs_loop(al_cdr(Forms), Privmap, Hasauth, al_cdr(Cr), al_cons(Inn, Acc));
                                false -> case ((Hn =:= "trait") orelse (Hn =:= "impl") orelse (Hn =:= "extern-c")) of
                                    true -> Cr_1 = xae_mod_decl_auth(Hn, F, nil, Hasauth, Authcounts),
                                    _Ok_1 = xae_mod_chk_priv_stk([F], Privmap, nil),
                                    xae_mod_enforce_privs_loop(al_cdr(Forms), Privmap, Hasauth, al_cdr(Cr_1), al_cons(F, Acc));
                                    false -> case (((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) andalso
                                        al_pairp(al_cdr(F)) andalso
                                        (not al_null(xae_def_hdr_name(al_car(al_cdr(F)))))) of
                                        true -> Fn0 = xae_def_hdr_name(al_car(al_cdr(F))),
                                        Lowfn = string:lowercase(al_str(Fn0)),
                                        Hassl = (string_find(Lowfn, "/", 0) >= 0),
                                        Cr_2 = case (al_truthy(Hassl) andalso al_truthy(Hasauth)) of
                                            true -> xae_mod_ac_consume(("fn:" ++ Lowfn), Authcounts);
                                            false -> al_cons(true, Authcounts)
                                        end,
                                        _Auth = case al_truthy(al_car(Cr_2)) of
                                            true -> true;
                                            false -> xae_raise(("Module error: identifier cannot contain '/': " ++ al_str(Fn0)))
                                        end,
                                        Own_1 = case al_truthy(Hassl) of
                                            true -> xae_mod_priv_of_fn(Lowfn);
                                            false -> nil
                                        end,
                                        Chk = case al_pairp(al_car(al_cdr(F))) of
                                            true -> al_cons(al_cdr(al_car(al_cdr(F))), al_cdr(al_cdr(F)));
                                            false -> al_cdr(al_cdr(F))
                                        end,
                                        _Ok_2 = xae_mod_chk_priv_stk([Chk], Privmap, Own_1),
                                        xae_mod_enforce_privs_loop(al_cdr(Forms), Privmap, Hasauth, al_cdr(Cr_2), al_cons(F, Acc));
                                        false -> case ((Hn =:= "defmacro") andalso
                                            al_pairp(al_cdr(F)) andalso
                                            is_atom(al_car(al_cdr(F))) andalso
                                            (not al_null(al_car(al_cdr(F))))) of
                                            true -> Fn0_1 = al_car(al_cdr(F)),
                                            Lowfn_1 = string:lowercase(al_str(Fn0_1)),
                                            Hassl_1 = (string_find(Lowfn_1, "/", 0) >= 0),
                                            Cr_3 = case (al_truthy(Hassl_1) andalso al_truthy(Hasauth)) of
                                                true -> xae_mod_ac_consume(("mac:" ++ Lowfn_1), Authcounts);
                                                false -> al_cons(true, Authcounts)
                                            end,
                                            _Auth_1 = case al_truthy(al_car(Cr_3)) of
                                                true -> true;
                                                false -> xae_raise(("Module error: identifier cannot contain '/': " ++ al_str(Fn0_1)))
                                            end,
                                            Own_2 = case al_truthy(Hassl_1) of
                                                true -> xae_mod_priv_of_fn(Lowfn_1);
                                                false -> nil
                                            end,
                                            _Ok_3 = xae_mod_chk_priv_stk([al_cdr(al_cdr(F))], Privmap, Own_2),
                                            xae_mod_enforce_privs_loop(al_cdr(Forms), Privmap, Hasauth, al_cdr(Cr_3), al_cons(F, Acc));
                                            false -> case (((Hn =:= "struct") orelse (Hn =:= "defstruct") orelse (Hn =:= "data") orelse (Hn =:= "type")) andalso
                                                al_pairp(al_cdr(F)) andalso
                                                (not al_null(xae_def_hdr_name(al_car(al_cdr(F)))))) of
                                                true -> Tn0 = xae_def_hdr_name(al_car(al_cdr(F))),
                                                Lowt = string:lowercase(al_str(Tn0)),
                                                Hassl_2 = (string_find(Lowt, "/", 0) >= 0),
                                                Cr_4 = case (al_truthy(Hassl_2) andalso al_truthy(Hasauth)) of
                                                    true -> xae_mod_ac_consume(("typ:" ++ Lowt), Authcounts);
                                                    false -> al_cons(true, Authcounts)
                                                end,
                                                _Auth_2 = case al_truthy(al_car(Cr_4)) of
                                                    true -> true;
                                                    false -> xae_raise(("Module error: identifier cannot contain '/': " ++ Lowt))
                                                end,
                                                Own_3 = case al_truthy(Hassl_2) of
                                                    true -> xae_mod_priv_of_fn(Lowt);
                                                    false -> nil
                                                end,
                                                _Ok_4 = xae_mod_chk_priv_stk([al_cdr(al_cdr(F))], Privmap, Own_3),
                                                xae_mod_enforce_privs_loop(al_cdr(Forms), Privmap, Hasauth, al_cdr(Cr_4), al_cons(F, Acc));
                                                false -> case (Hn =:= "export") of
                                                    true -> _Ok_5 = xae_mod_chk_export_priv(al_cdr(F), Privmap),
                                                    xae_mod_enforce_privs_loop(al_cdr(Forms), Privmap, Hasauth, Authcounts, al_cons(F, Acc));
                                                    false -> _Ok_6 = xae_mod_chk_priv_stk([F], Privmap, nil),
                                                    xae_mod_enforce_privs_loop(al_cdr(Forms), Privmap, Hasauth, Authcounts, al_cons(F, Acc))
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end;
                false ->
                    _Ok_7 = xae_mod_chk_priv_stk([F], Privmap, nil),
                    xae_mod_enforce_privs_loop(al_cdr(Forms), Privmap, Hasauth, Authcounts, al_cons(F, Acc))
            end
    end.

%% True for an XAO prelude-mangled name `__xam_p<digit>...` (xa-mod-xam-mangled-p).
xae_mres_xam_mangled_p(Nm) ->
    case (al_len(Nm) >= 8) of
        true ->
            case (al_sub(Nm, 0, 7) =:= "__xam_p") of
                true ->
                    begin
                        C = al_at(Nm, 7),
                        ((C >= 48) andalso (C =< 57))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% `(module . member)` of a lowercase `<mod>/<name>` definition name; nil for an unqualified name, a name with an empty
%% part or an XAO prelude mangling.
xae_mres_split(Nm) ->
    Sl = xae_mod_last_slash(Nm, 0, -1),
    case ((Sl < 1) orelse
        (al_wrap((Sl + 1)) =:= al_len(Nm)) orelse
        al_truthy(xae_mres_xam_mangled_p(Nm))) of
        true -> nil;
        false -> al_cons(al_sub(Nm, 0, Sl), al_sub(Nm, al_wrap((Sl + 1)), al_len(Nm)))
    end.

%% Member part of a lowercase, possibly `<mod>/`-qualified, name.
xae_mres_member(Nm) ->
    Sl = xae_mod_last_slash(Nm, 0, -1),
    case (Sl < 0) of
        true -> Nm;
        false -> al_sub(Nm, al_wrap((Sl + 1)), al_len(Nm))
    end.

%% Name symbol of a struct or variant field spec (a bare symbol or `(name type ...)`).
xae_mres_field_sym(Spec) ->
    case (is_list(Spec) andalso Spec =/= []) of
        true -> al_car(Spec);
        false -> Spec
    end.

%% The accessor and updater names `<s>-<field>` and `<s>-with-<field>` of a struct's fields, onto `acc`.
xae_mres_field_names(S, Fields, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> Acc;
        false ->
            Fs = xae_mres_field_sym(al_car(Fields)),
            xae_mres_field_names(
                S,
                al_cdr(Fields),
                case (is_atom(Fs) andalso (not (Fs =:= nil orelse Fs =:= []))) of
                    true ->
                        Fnm = string:lowercase(al_str(Fs)),
                        [(S ++ "-" ++ Fnm) | al_cons((S ++ "-with-" ++ Fnm), Acc)];
                    false -> Acc
                end
            )
    end.

%% The accessor names `<v>-<field>` of a data variant's fields, onto `acc`.
xae_mres_vfield_names(V, Fields, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> Acc;
        false ->
            Fs = xae_mres_field_sym(al_car(Fields)),
            xae_mres_vfield_names(
                V,
                al_cdr(Fields),
                case (is_atom(Fs) andalso (not (Fs =:= nil orelse Fs =:= []))) of
                    true -> al_cons((V ++ "-" ++ string:lowercase(al_str(Fs))), Acc);
                    false -> Acc
                end
            )
    end.

%% The constructor, predicate and accessor names of data variants, onto `acc`.
xae_mres_variant_names(Vars, Acc) ->
    case (not (is_list(Vars) andalso Vars =/= [])) of
        true -> Acc;
        false ->
            V = al_car(Vars),
            Vs = case (is_list(V) andalso V =/= []) of
                true -> al_car(V);
                false -> V
            end,
            Vn = case (is_atom(Vs) andalso (not (Vs =:= nil orelse Vs =:= []))) of
                true -> xae_mres_member(string:lowercase(al_str(Vs)));
                false -> nil
            end,
            xae_mres_variant_names(
                al_cdr(Vars),
                case (Vn =:= nil orelse Vn =:= []) of
                    true -> Acc;
                    false -> case (is_list(V) andalso V =/= []) of
                        true -> xae_mres_vfield_names(Vn, al_cdr(V), [Vn | al_cons((Vn ++ "-p"), Acc)]);
                        false -> [Vn | al_cons((Vn ++ "-p"), Acc)]
                    end
                end
            )
    end.

%% The function names a module definition form with head `hn` and member name `nm` binds: the name of a definition,
%% or the helpers a struct/defstruct or data declaration generates.
xae_mres_form_names(Hn, F, Nm) ->
    case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
        true -> xae_mres_field_names(Nm, al_cdr(al_cdr(F)), [("make-" ++ Nm), (Nm ++ "-p")]);
        false -> case (Hn =:= "data") of
            true -> xae_mres_variant_names(al_cdr(al_cdr(F)), [(Nm ++ "-p")]);
            false -> [Nm]
        end
    end.

%% Add each of `names` to the set `acc`, skipping macro-time helper copies (`__xa_mh_*`).
xae_mres_put_all(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> case ((al_len(al_car(Names)) >= 8) andalso (al_sub(al_car(Names), 0, 8) =:= "__xa_mh_")) of
            true -> xae_mres_put_all(al_cdr(Names), Acc);
            false -> xae_mres_put_all(al_cdr(Names), al_put(Acc, al_car(Names), true))
        end
    end.

%% Index the module function names of the top-level forms: each module maps to the names its own `<mod>/<name>`
%% definitions and struct/data declarations bind. Macro output in a `__xa_mod_top` wrapper defines global names and
%% belongs to no module (xa-mres-index).
xae_mres_index(Stk, Mods) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Mods;
        false ->
            F = al_car(Stk),
            Rem = al_cdr(Stk),
            Hn = case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (not al_null(al_car(F))) andalso
                al_pairp(al_cdr(F))) of
                true -> string:lowercase(al_str(al_car(F)));
                false -> ""
            end,
            Decl = ((Hn =:= "def") orelse
                (Hn =:= "defun") orelse
                (Hn =:= "def-") orelse
                (Hn =:= "defun-local") orelse
                (Hn =:= "struct") orelse
                (Hn =:= "defstruct") orelse
                (Hn =:= "data")),
            Hd = case al_truthy(Decl) of
                true -> xae_def_hdr_name(al_car(al_cdr(F)));
                false -> nil
            end,
            Sp = case (is_atom(Hd) andalso (not (Hd =:= nil orelse Hd =:= []))) of
                true -> xae_mres_split(string:lowercase(al_str(Hd)));
                false -> nil
            end,
            case ((Hn =:= "progn") andalso al_truthy(xae_proper_list_p(F))) of
                true -> xae_mres_index(xae_mac_push_any(al_cdr(F), Rem), Mods);
                false -> case (Sp =:= nil orelse Sp =:= []) of
                    true -> xae_mres_index(Rem, Mods);
                    false -> M = al_car(Sp),
                    xae_mres_index(
                        Rem,
                        al_put(Mods, M, xae_mres_put_all(xae_mres_form_names(Hn, F, al_cdr(Sp)), al_map_get_or(Mods, M, #{})))
                    )
                end
            end
    end.

%% The candidate map of the program `forms` one macro wave expands: each module with at least one function name -> that
%% name set (xae-mres-index).
xae_mres_cands(Forms) ->
    xae_mres_index(Forms, #{}).

%% Module context of a definition the top-level expander walks: `own` inside a module's top-level form, else the module
%% prefix of the definition's name; nil for a macro-time helper copy or an expander-internal name (__xam_def_ctx).
xae_mres_def_mod(Own, Hdr) ->
    case (not (Own =:= nil orelse Own =:= [])) of
        true -> Own;
        false ->
            S = case (is_list(Hdr) andalso Hdr =/= []) of
                true -> al_car(Hdr);
                false -> Hdr
            end,
            case ((S =:= nil orelse S =:= []) orelse (not is_atom(S))) of
                true -> nil;
                false ->
                    Nm = string:lowercase(al_str(S)),
                    N = al_len(Nm),
                    I = xae_mod_last_slash(Nm, 0, -1),
                    Mb = case (I > 0) of
                        true -> al_sub(Nm, al_wrap((I + 1)), N);
                        false -> ""
                    end,
                    case ((I =< 0) orelse
                        (al_wrap((I + 1)) >= N) orelse
                        ((N >= 6) andalso (al_sub(Nm, 0, 6) =:= "__xam_")) orelse
                        ((al_len(Mb) >= 8) andalso (al_sub(Mb, 0, 8) =:= "__xa_mh_"))) of
                        true -> nil;
                        false -> al_sub(Nm, 0, I)
                    end
            end
    end.

%% Lexical seed of a top-level form expanded in module `m`: a map whose key 0 carries `(m . candidates)` when `m` has
%% resolvable names in `cmap` (the shadowing checks only read string keys), else an empty map.
xae_mres_ctx(M, Cmap) ->
    case (is_list(M) andalso maps:is_key(M, Cmap)) of
        true -> al_put(#{}, 0, al_cons(M, maps:get(M, Cmap, nil)));
        false -> #{}
    end.

%% Output `ex` of the macro `mrec` expanded in lexical scope `lex`, resolved when the macro belongs to the module the
%% expansion site is in (__xam_mres_out).
xae_mres_out(Ex, Mrec, Lex) ->
    Ctx = al_map_get_or(Lex, 0, nil),
    case ((is_list(Ctx) andalso Ctx =/= []) andalso (al_car(Ctx) =:= al_vec_get_or(Mrec, 6, nil))) of
        true -> xae_mres_run([[0, Ex, Lex]], nil, al_car(Ctx), al_cdr(Ctx));
        false -> Ex
    end.

%% A free name naming a candidate of module `m` that scope `sc` does not bind becomes `m/<name>`.
xae_mres_sym(S, Sc, M, Cands) ->
    case (S =:= nil orelse S =:= []) of
        true -> S;
        false ->
            Nm = string:lowercase(al_str(S)),
            case ((not maps:is_key(Nm, Sc)) andalso maps:is_key(Nm, Cands)) of
                true -> al_sym((M ++ "/" ++ Nm));
                false -> S
            end
    end.

%% Heads of quoted data, declarations and metadata records, kept as written with all their subforms.
xae_mres_opq_p(Hn) ->
    ((Hn =:= "quote") orelse
        (Hn =:= "__xa_vec_lit") orelse
        (Hn =:= "unquote") orelse
        (Hn =:= "unquote-splicing") orelse
        (Hn =:= "struct") orelse
        (Hn =:= "defstruct") orelse
        (Hn =:= "data") orelse
        (Hn =:= "type") orelse
        (Hn =:= "trait") orelse
        (Hn =:= "impl") orelse
        (Hn =:= "defmacro") orelse
        (Hn =:= "module") orelse
        (Hn =:= "import") orelse
        (Hn =:= "export") orelse
        (Hn =:= "export-c") orelse
        (Hn =:= "extern-c") orelse
        (Hn =:= "law") orelse
        (Hn =:= "bidi-law") orelse
        (Hn =:= "verify-theorem") orelse
        ((al_len(Hn) > 5) andalso
            (al_sub(Hn, 0, 5) =:= "__xa_") andalso
            (string_find(Hn, "meta", 0) >= 0))).

%% Special forms whose head stays as written (a module function may share the name) while every argument resolves.
xae_mres_spf_p(Hn) ->
    ((Hn =:= "if") orelse
        (Hn =:= "and") orelse
        (Hn =:= "or") orelse
        (Hn =:= "progn") orelse
        (Hn =:= "values") orelse
        (Hn =:= "with-arena") orelse
        (Hn =:= "catch-return") orelse
        (Hn =:= "return-val") orelse
        (Hn =:= "future") orelse
        (Hn =:= "->>") orelse
        (Hn =:= "__xa_while") orelse
        (Hn =:= "__xa_setq")).

%% Contract clause heads recognized at the start of a definition body.
xae_mres_ctr_p(Hn) ->
    ((Hn =:= "requires") orelse (Hn =:= "ensures") orelse (Hn =:= "decreases")).

%% Capability annotation: a `!name` symbol or a list headed by one (__xam_cap_p).
xae_mres_cap_p(X) ->
    S = case (is_list(X) andalso X =/= []) of
        true -> al_car(X);
        false -> X
    end,
    (is_atom(S) andalso
        (not (S =:= nil orelse S =:= [])) andalso
        (al_len(al_str(S)) > 1) andalso
        (al_at(al_str(S), 0) =:= 33)).

%% Proper-list length, or -1 for an improper list.
xae_mres_len(X) ->
    xae_proper_list_len_loop(X, 0).

%% Reverse the work items of `racc` onto `tl`.
xae_mres_revon(Racc, Tl) ->
    case (Racc =:= nil orelse Racc =:= []) of
        true -> Tl;
        false -> xae_mres_revon(al_cdr(Racc), al_cons(al_car(Racc), Tl))
    end.

%% Push a resolve item for each of the reversed expressions `rxs` onto the work list.
xae_mres_xr(Rxs, Sc, Wk) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Wk;
        false -> xae_mres_xr(al_cdr(Rxs), Sc, al_cons([0, al_car(Rxs), Sc], Wk))
    end.

%% Work items resolving each expression of the proper list `xs` in order, on top of `wk`.
xae_mres_xs(Xs, Sc, Wk) ->
    xae_mres_xr(lists:reverse(Xs), Sc, Wk).

%% Pop `n` values into a list ending in `acc`, keeping their push order; returns the new value stack (list . rest).
xae_mres_pop(N, Vs, Acc) ->
    case (N =< 0) of
        true -> al_cons(Acc, Vs);
        false -> xae_mres_pop(al_wrap((N - 1)), al_cdr(Vs), al_cons(al_car(Vs), Acc))
    end.

%% Work items building a parameter list (reversed in `rps`) whose refinement predicates `(x T pred ...)` resolve in the
%% parameter scope `psc`; every other parameter stays as written.
xae_mres_pr(Rps, Psc, Wk) ->
    case (Rps =:= nil orelse Rps =:= []) of
        true -> Wk;
        false ->
            P = al_car(Rps),
            xae_mres_pr(
                al_cdr(Rps),
                Psc,
                case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P)) andalso al_pairp(al_cdr(al_cdr(P)))) of
                    true -> [[1, al_car(P)] | [[1, al_car(al_cdr(P))] | [[0, al_nth(2, P), Psc] | [[1, al_cdr(al_cdr(al_cdr(P)))] | [[4] | [[4] | al_cons([4], Wk)]]]]]];
                    false -> al_cons([1, P], Wk)
                end
            )
    end.

%% Work items building one parameter list value (an improper list stays as written).
xae_mres_ps(Ps, Psc, Wk) ->
    case (xae_mres_len(Ps) < 0) of
        true -> al_cons([1, Ps], Wk);
        false -> xae_mres_pr(lists:reverse(Ps), Psc, al_cons([2, xae_mres_len(Ps), nil], Wk))
    end.

%% Work items for a return type: a refinement `(T pred)` resolves `pred` with `result` in scope.
xae_mres_rt(Rt, Psc, Wk) ->
    case al_truthy(xae_mac_ret_refinement_p(Rt)) of
        true -> [[1, al_car(Rt)] | [[0, al_car(al_cdr(Rt)), al_put(Psc, "result", true)] | al_cons([2, 2, nil], Wk)]];
        false -> al_cons([1, Rt], Wk)
    end.

%% Work items for a definition body: leading `requires`/`ensures`/`decreases` clauses followed by more forms keep their
%% head (`result` in scope for `ensures` only), then every remaining form resolves in the parameter scope.
xae_mres_cb(Xs, Psc, Racc, Wk) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        al_pairp(al_cdr(Xs)) andalso
        al_pairp(al_car(Xs)) andalso
        is_atom(caar(Xs)) andalso
        (xae_mres_len(al_car(Xs)) >= 1) andalso
        al_truthy(xae_mres_ctr_p(string:lowercase(al_str(caar(Xs)))))) of
        true ->
            xae_mres_cb(
                al_cdr(Xs),
                Psc,
                al_cons([
                    6,
                    al_car(Xs),
                    case (string:lowercase(al_str(caar(Xs))) =:= "ensures") of
                        true -> al_put(Psc, "result", true);
                        false -> Psc
                    end
                ], Racc),
                Wk
            );
        false -> xae_mres_revon(Racc, xae_mres_xs(Xs, Psc, Wk))
    end.

%% Work items for a def-family form: its name, a `-> T` return type and capability annotations stay; parameter
%% refinements, a return refinement, contract clauses and the body resolve with the parameters in scope.
xae_mres_def(X, Sc, Wk) ->
    case (xae_mres_len(X) < 3) of
        true -> al_cons([1, X], Wk);
        false ->
            Ps = al_nth(2, X),
            Psc = xae_mac_bind_ps(Ps, Sc),
            Rest = al_cdr(al_cdr(al_cdr(X))),
            Hasr = ((is_list(Rest) andalso Rest =/= []) andalso
                is_atom(al_car(Rest)) andalso
                (al_str(al_car(Rest)) =:= "->") andalso
                al_pairp(al_cdr(Rest)) andalso
                al_pairp(al_cdr(al_cdr(Rest)))),
            Aft = case al_truthy(Hasr) of
                true -> al_cdr(al_cdr(Rest));
                false -> Rest
            end,
            Hasc = case (is_list(Aft) andalso Aft =/= []) of
                true ->
                    case al_truthy(xae_mres_cap_p(al_car(Aft))) of true -> al_pairp(al_cdr(Aft)); false -> nil end;
                false -> nil
            end,
            Tl = xae_mres_cb(
                case al_truthy(Hasc) of
                    true -> al_cdr(Aft);
                    false -> Aft
                end,
                Psc,
                nil,
                al_cons([2, xae_mres_len(X), nil], Wk)
            ),
            Tl2 = case al_truthy(Hasc) of
                true -> al_cons([1, al_car(Aft)], Tl);
                false -> Tl
            end,
            Tl3 = case al_truthy(Hasr) of
                true -> al_cons([1, al_car(Rest)], xae_mres_rt(al_car(al_cdr(Rest)), Psc, Tl2));
                false -> Tl2
            end,
            [[1, al_car(X)] | al_cons([1, al_car(al_cdr(X))], xae_mres_ps(Ps, Psc, Tl3))]
    end.

%% Work items for `(lambda params [-> T] body...)`: the parameters scope the refinements and the body.
xae_mres_lam(X, Sc, Wk) ->
    case (xae_mres_len(X) < 2) of
        true -> al_cons([1, X], Wk);
        false ->
            Ps = al_car(al_cdr(X)),
            Psc = xae_mac_bind_ps(Ps, Sc),
            Aft = al_cdr(al_cdr(X)),
            Hasr = ((is_list(Aft) andalso Aft =/= []) andalso
                is_atom(al_car(Aft)) andalso
                (al_str(al_car(Aft)) =:= "->") andalso
                al_pairp(al_cdr(Aft))),
            Tl = xae_mres_xs(
                case al_truthy(Hasr) of
                    true -> al_cdr(al_cdr(Aft));
                    false -> Aft
                end,
                Psc,
                al_cons([2, xae_mres_len(X), nil], Wk)
            ),
            Tl2 = case al_truthy(Hasr) of
                true -> [[1, al_car(Aft)] | al_cons([1, al_car(al_cdr(Aft))], Tl)];
                false -> Tl
            end,
            al_cons([1, al_car(X)], xae_mres_ps(Ps, Psc, Tl2))
    end.

%% Let-binding loop: a `(name init)` binding resolves `init` in the outer scope `osc` (the growing scope `nsc` for
%% `let*`) and binds `name`; any other shape stays and binds its name. Then the body resolves in the scope of every binder.
xae_mres_bn(Bs, Osc, Isstar, Nsc, Racc, Nb, X, Wk) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true ->
            xae_mres_revon(
                Racc,
                al_cons([2, Nb, nil], xae_mres_xs(al_cdr(al_cdr(X)), Nsc, al_cons([2, xae_mres_len(X), nil], Wk)))
            );
        false ->
            B = al_car(Bs),
            case ((is_list(B) andalso B =/= []) andalso (xae_mres_len(B) =:= 2)) of
                true ->
                    xae_mres_bn(
                        al_cdr(Bs),
                        Osc,
                        Isstar,
                        xae_mac_bind_one(al_car(B), Nsc),
                        [[2, 2, nil] | [[
                            0,
                            al_car(al_cdr(B)),
                            case al_truthy(Isstar) of
                                true -> Nsc;
                                false -> Osc
                            end
                        ] | al_cons([1, al_car(B)], Racc)]],
                        al_wrap((Nb + 1)),
                        X,
                        Wk
                    );
                false ->
                    xae_mres_bn(
                        al_cdr(Bs),
                        Osc,
                        Isstar,
                        xae_mac_bind_one(B, Nsc),
                        al_cons([1, B], Racc),
                        al_wrap((Nb + 1)),
                        X,
                        Wk
                    )
            end
    end.

%% Work items for `let`/`let*`/`par-let` (a malformed form stays as written).
xae_mres_let(X, Isstar, Sc, Wk) ->
    case ((xae_mres_len(X) < 2) orelse (xae_mres_len(al_car(al_cdr(X))) < 0)) of
        true -> al_cons([1, X], Wk);
        false -> xae_mres_bn(al_car(al_cdr(X)), Sc, Isstar, Sc, [[1, al_car(X)]], 0, X, Wk)
    end.

%% True for a `recv-match` timeout pattern `(:after ms ...)`.
xae_mres_aft_p(Pat) ->
    ((is_list(Pat) andalso Pat =/= []) andalso
        is_atom(al_car(Pat)) andalso
        (not al_null(al_car(Pat))) andalso
        (string:lowercase(al_str(al_car(Pat))) =:= ":after") andalso
        al_pairp(al_cdr(Pat))).

%% Work items for one clause (mode 0 `cond`: every element; 1 `case`: keys stay; 2 `match` and 3 `recv-match`: the
%% pattern stays and its names scope the arm, a `(:after ms)` timeout resolves in the outer scope).
xae_mres_cl(Cl, Sc, Mode, Wk) ->
    case (xae_mres_len(Cl) < 1) of
        true -> al_cons([1, Cl], Wk);
        false -> case (Mode =:= 0) of
            true -> al_cons([5, Cl, Sc], Wk);
            false -> case (Mode =:= 1) of
                true -> al_cons([1, al_car(Cl)], xae_mres_xs(al_cdr(Cl), Sc, al_cons([2, xae_mres_len(Cl), nil], Wk)));
                false -> case ((Mode =:= 3) andalso al_truthy(xae_mres_aft_p(al_car(Cl)))) of
                    true -> [[1, caar(Cl)] | [[0, al_car(al_cdr(al_car(Cl))), Sc] | [[1, al_cdr(al_cdr(al_car(Cl)))] | [[4] | al_cons([4], xae_mres_xs(al_cdr(Cl), Sc, al_cons([2, xae_mres_len(Cl), nil], Wk)))]]]];
                    false -> al_cons([1, al_car(Cl)], xae_mres_xs(
    al_cdr(Cl),
    xae_mac_clause_pat_lex(al_car(Cl), Sc),
    al_cons([2, xae_mres_len(Cl), nil], Wk)
))
                end
            end
        end
    end.

%% Work items for the clauses (reversed in `rcls`), one value each, on top of `wk`.
xae_mres_clr(Rcls, Sc, Mode, Wk) ->
    case (Rcls =:= nil orelse Rcls =:= []) of
        true -> Wk;
        false -> xae_mres_clr(al_cdr(Rcls), Sc, Mode, xae_mres_cl(al_car(Rcls), Sc, Mode, Wk))
    end.

%% Work items resolving a proper list headed by the symbol named `hn`.
xae_mres_form(X, Hn, Sc, Wk) ->
    case al_truthy(xae_mres_opq_p(Hn)) of
        true -> al_cons([1, X], Wk);
        false -> case (Hn =:= "quasiquote") of
            true -> case (xae_mres_len(X) =:= 2) of
                true -> [[1, al_car(X)] | [[3, al_car(al_cdr(X)), 0, Sc] | al_cons([2, 2, nil], Wk)]];
                false -> al_cons([1, X], Wk)
            end;
            false -> case ((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) of
                true -> xae_mres_let(X, (Hn =:= "let*"), Sc, Wk);
                false -> case (Hn =:= "lambda") of
                    true -> xae_mres_lam(X, Sc, Wk);
                    false -> case ((Hn =:= "bind") orelse (Hn =:= "mv-let")) of
                        true -> case (xae_mres_len(X) >= 3) of
                            true ->
                                [[1, al_car(X)] | [[1, al_car(al_cdr(X))] | al_cons([0, al_nth(2, X), Sc], xae_mres_xs(
    al_cdr(al_cdr(al_cdr(X))),
    xae_mac_bind_ps(al_car(al_cdr(X)), Sc),
    al_cons([2, xae_mres_len(X), nil], Wk)
))]];
                            false -> al_cons([1, X], Wk)
                        end;
                        false -> case ((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) of
                            true -> xae_mres_def(X, Sc, Wk);
                            false -> case (Hn =:= "cond") of
                                true -> al_cons([1, al_car(X)], xae_mres_clr(lists:reverse(al_cdr(X)), Sc, 0, al_cons([2, xae_mres_len(X), nil], Wk)));
                                false -> case ((Hn =:= "case") orelse (Hn =:= "match")) of
                                    true -> case (xae_mres_len(X) >= 2) of
                                        true ->
                                            [[1, al_car(X)] | al_cons([0, al_car(al_cdr(X)), Sc], xae_mres_clr(
    lists:reverse(al_cdr(al_cdr(X))),
    Sc,
    case (Hn =:= "case") of
        true -> 1;
        false -> 2
    end,
    al_cons([2, xae_mres_len(X), nil], Wk)
))];
                                        false -> al_cons([1, X], Wk)
                                    end;
                                    false -> case (Hn =:= "recv-match") of
                                        true -> al_cons([1, al_car(X)], xae_mres_clr(lists:reverse(al_cdr(X)), Sc, 3, al_cons([2, xae_mres_len(X), nil], Wk)));
                                        false -> case al_truthy(xae_mres_spf_p(Hn)) of
                                            true -> al_cons([6, X, Sc], Wk);
                                            false -> al_cons([5, X, Sc], Wk)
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

%% Work items resolving one expression `x` in scope `sc`.
xae_mres_ex(X, Sc, M, Cands, Wk) ->
    case is_atom(X) of
        true -> al_cons([1, xae_mres_sym(X, Sc, M, Cands)], Wk);
        false -> case ((not (is_list(X) andalso X =/= [])) orelse (xae_mres_len(X) < 0)) of
            true -> al_cons([1, X], Wk);
            false -> case (al_null(al_car(X)) orelse (not is_atom(al_car(X)))) of
                true -> al_cons([5, X, Sc], Wk);
                false -> xae_mres_form(X, string:lowercase(al_str(al_car(X))), Sc, Wk)
            end
        end
    end.

%% Work items walking quasiquote template `q` at nesting depth `d`: only the expressions of depth-0 unquote holes resolve.
xae_mres_qq(Q, D, Sc, Wk) ->
    case (not (is_list(Q) andalso Q =/= [])) of
        true -> al_cons([1, Q], Wk);
        false ->
            Hd = al_car(Q),
            Hn = case (is_atom(Hd) andalso (not (Hd =:= nil orelse Hd =:= []))) of
                true -> string:lowercase(al_str(Hd));
                false -> ""
            end,
            One = (al_pairp(al_cdr(Q)) andalso al_null(al_cdr(al_cdr(Q)))),
            case (al_truthy(One) andalso ((Hn =:= "unquote") orelse (Hn =:= "unquote-splicing"))) of
                true -> [[1, Hd] | [case (D =:= 0) of
    true -> [0, al_car(al_cdr(Q)), Sc];
    false -> [3, al_car(al_cdr(Q)), al_wrap((D - 1)), Sc]
end | al_cons([2, 2, nil], Wk)]];
                false -> case (al_truthy(One) andalso (Hn =:= "quasiquote")) of
                    true -> [[1, Hd] | [[3, al_car(al_cdr(Q)), al_wrap((D + 1)), Sc] | al_cons([2, 2, nil], Wk)]];
                    false -> [[3, Hd, D, Sc] | [[3, al_cdr(Q), D, Sc] | al_cons([4], Wk)]]
                end
            end
    end.

%% Work-stack resolver (no native recursion over the output): item kinds 0 resolve an expression, 1 push a value,
%% 2 build a list from the top n values, 3 walk a quasiquote template, 4 cons the top two values, 5 resolve every
%% element of a list, 6 keep a list's head and resolve the rest. Returns the last value left.
xae_mres_run(Wk, Vs, M, Cands) ->
    case (Wk =:= nil orelse Wk =:= []) of
        true -> al_car(Vs);
        false ->
            It = al_car(Wk),
            Rem = al_cdr(Wk),
            K = al_car(It),
            case (K =:= 0) of
                true -> xae_mres_run(xae_mres_ex(al_car(al_cdr(It)), al_nth(2, It), M, Cands, Rem), Vs, M, Cands);
                false -> case (K =:= 1) of
                    true -> xae_mres_run(Rem, al_cons(al_car(al_cdr(It)), Vs), M, Cands);
                    false -> case (K =:= 2) of
                        true -> xae_mres_run(Rem, xae_mres_pop(al_car(al_cdr(It)), Vs, al_nth(2, It)), M, Cands);
                        false -> case (K =:= 3) of
                            true -> xae_mres_run(xae_mres_qq(al_car(al_cdr(It)), al_nth(2, It), al_nth(3, It), Rem), Vs, M, Cands);
                            false -> case (K =:= 4) of
                                true -> xae_mres_run(Rem, al_cons(al_cons(al_car(al_cdr(Vs)), al_car(Vs)), al_cdr(al_cdr(Vs))), M, Cands);
                                false -> case (K =:= 5) of
                                    true -> xae_mres_run(
                                        xae_mres_xs(
                                            al_car(al_cdr(It)),
                                            al_nth(2, It),
                                            al_cons([2, xae_mres_len(al_car(al_cdr(It))), nil], Rem)
                                        ),
                                        Vs,
                                        M,
                                        Cands
                                    );
                                    false -> xae_mres_run(
                                        al_cons([1, al_car(al_car(al_cdr(It)))], xae_mres_xs(
                                            al_cdr(al_car(al_cdr(It))),
                                            al_nth(2, It),
                                            al_cons([2, xae_mres_len(al_car(al_cdr(It))), nil], Rem)
                                        )),
                                        Vs,
                                        M,
                                        Cands
                                    )
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Collects lowercase symbol names from a top-level import's :only list without raising on malformed input.
xae_mod_imp_only_set(Syms, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> al_cons(true, Acc);
        false -> case ((is_list(Syms) andalso Syms =/= []) andalso
            is_atom(al_car(Syms)) andalso
            (not al_null(al_car(Syms)))) of
            true -> xae_mod_imp_only_set(al_cdr(Syms), al_put(Acc, string:lowercase(al_str(al_car(Syms))), true));
            false -> nil
        end
    end.

%% Parses top-level import options to detect unqualified imports (:as absent) and any :only filter without raising.
xae_mod_imp_unqual_opts(Opts, Hasonly, Onlyset) ->
    case (Opts =:= nil orelse Opts =:= []) of
        true -> al_vec([true, Hasonly, Onlyset]);
        false -> case (not is_atom(al_car(Opts))) of
            true -> nil;
            false -> Ks = string:lowercase(al_str(al_car(Opts))),
            case (Ks =:= ":as") of
                true -> nil;
                false -> case (Ks =:= ":only") of
                    true -> case (al_truthy(Hasonly) orelse
                        (not al_pairp(al_cdr(Opts))) orelse
                        (not al_truthy(xae_proper_list_p(al_car(al_cdr(Opts)))))) of
                        true -> nil;
                        false ->
                            Os = xae_mod_imp_only_set(al_car(al_cdr(Opts)), #{}),
                            case (Os =:= nil orelse Os =:= []) of
                                true -> nil;
                                false -> xae_mod_imp_unqual_opts(al_cdr(al_cdr(Opts)), true, al_cdr(Os))
                            end
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Adds unqualified-imported exported type arities from one module into the top-level type map for struct parsing.
xae_mod_imp_add_types(Ks, Expmap, Typmap, Hasonly, Onlyset, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            case (maps:is_key(K, Expmap) andalso
                ((Hasonly =:= nil orelse Hasonly =:= []) orelse maps:is_key(K, Onlyset))) of
                true ->
                    Ar0 = maps:get(K, Typmap, nil),
                    Ar = case is_number(Ar0) of
                        true -> Ar0;
                        false -> 0
                    end,
                    xae_mod_imp_add_types(al_cdr(Ks), Expmap, Typmap, Hasonly, Onlyset, al_put(Acc, K, Ar));
                false -> xae_mod_imp_add_types(al_cdr(Ks), Expmap, Typmap, Hasonly, Onlyset, Acc)
            end
    end.

%% Extends top-level type arities with exported types brought into scope by an unqualified top-level (import ...).
xae_mod_imp_types_step(Impform, Modmap, Typs) ->
    case ((not al_truthy(xae_proper_list_p(Impform))) orelse
        (not al_pairp(al_cdr(Impform))) orelse
        (not is_atom(al_car(al_cdr(Impform))))) of
        true -> Typs;
        false ->
            Mrec = maps:get(string:lowercase(al_str(al_car(al_cdr(Impform)))), Modmap, nil),
            case (Mrec =:= nil orelse Mrec =:= []) of
                true -> Typs;
                false ->
                    Opts = xae_mod_imp_unqual_opts(al_cdr(al_cdr(Impform)), nil, #{}),
                    case (Opts =:= nil orelse Opts =:= []) of
                        true -> Typs;
                        false ->
                            Typmap = al_at(Mrec, 2),
                            xae_mod_imp_add_types(
                                maps:keys(Typmap),
                                al_at(Mrec, 0),
                                Typmap,
                                al_at(Opts, 1),
                                al_at(Opts, 2),
                                Typs
                            )
                    end
            end
    end.

%% Adds the names a top-level struct/data/type/trait declaration defines (type or trait name, constructor, predicate,
%% accessors, updaters) to the top-level definition set, tracking unqualified imported types in source order so
%% single-field structs referencing imported types parse accurately before collision checks.
xae_mod_top_decl_defs(Forms, Modmap, Toptypes, Defs) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Defs;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "import") of
                        true -> xae_mod_top_decl_defs(al_cdr(Forms), Modmap, xae_mod_imp_types_step(F, Modmap, Toptypes), Defs);
                        false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
                            true -> Hinfo = xae_parse_type_hdr(al_car(al_cdr(F)), "Struct error"),
                            Sname = al_at(Hinfo, 0),
                            D0 = al_put(al_put(al_put(Defs, Sname, true), ("make-" ++ Sname), true), (Sname ++ "-p"), true),
                            D1 = case al_truthy(xae_proper_list_p(F)) of
                                true ->
                                    Fields = xae_mod_raw_struct_fields(al_cdr(al_cdr(F)), xae_tparam_set(al_at(Hinfo, 2), #{}), Toptypes),
                                    case al_truthy(xae_proper_list_p(Fields)) of
                                        true -> xae_mod_add_struct_defs(Sname, Fields, D0);
                                        false -> D0
                                    end;
                                false -> D0
                            end,
                            xae_mod_top_decl_defs(al_cdr(Forms), Modmap, Toptypes, D1);
                            false -> case (Hn =:= "data") of
                                true -> Tname = al_at(xae_parse_type_hdr(al_car(al_cdr(F)), "Data error"), 0),
                                xae_mod_top_decl_defs(
                                    al_cdr(Forms),
                                    Modmap,
                                    Toptypes,
                                    al_put(al_put(Defs, Tname, true), (Tname ++ "-p"), true)
                                );
                                false -> case (Hn =:= "type") of
                                    true -> Aname = al_at(xae_parse_type_alias_hdr(al_car(al_cdr(F))), 0),
                                    xae_mod_top_decl_defs(al_cdr(Forms), Modmap, Toptypes, al_put(Defs, Aname, true));
                                    false -> case ((Hn =:= "trait") andalso
                                        al_pairp(al_car(al_cdr(F))) andalso
                                        is_atom(al_car(al_car(al_cdr(F)))) andalso
                                        (not al_null(al_car(al_car(al_cdr(F)))))) of
                                        true -> xae_mod_top_decl_defs(
                                            al_cdr(Forms),
                                            Modmap,
                                            Toptypes,
                                            al_put(Defs, string:lowercase(al_str(al_car(al_car(al_cdr(F))))), true)
                                        );
                                        false -> xae_mod_top_decl_defs(al_cdr(Forms), Modmap, Toptypes, Defs)
                                    end
                                end
                            end
                        end
                    end;
                false -> xae_mod_top_decl_defs(al_cdr(Forms), Modmap, Toptypes, Defs)
            end
    end.

%% Runs module collection, rewriting, and privacy/auth map construction, returning
%% `#(rewritten-forms privmap top-unqual authcounts modmap)`.
xae_expand_modules_with_privs_u(Forms) ->
    OuterTypes = xae_mod_prescan_types(Forms, #{}),
    ModExptyps = xae_mod_prescan_mod_exptyps(Forms, #{}),
    Col = xae_mod_collect_loop(OuterTypes, ModExptyps, Forms, #{}, #{}, #{}, #{}),
    Modmap = al_at(Col, 0),
    Privmap = xae_mod_build_privmap_loop(maps:keys(Modmap), Modmap, #{}),
    Topdefs = xae_mod_top_decl_defs(Forms, Modmap, al_at(Col, 2), al_at(Col, 1)),
    Topmfl = case (al_len(Modmap) =:= 0) of
        true -> [#{}];
        false -> xae_mfl_module(Forms)
    end,
    Env0 = al_vec([
        nil,
        Topdefs,
        al_at(Col, 2),
        al_at(Col, 3),
        #{},
        #{},
        Modmap,
        nil,
        al_cdr(Topmfl),
        al_car(Topmfl),
        #{},
        #{},
        OuterTypes
    ]),
    Rwp = xae_mod_rw_top_list_u(OuterTypes, Forms, Env0, nil, nil),
    Authcounts = case (al_len(Modmap) =:= 0) of
        true -> #{};
        false -> xae_mod_build_authcounts(al_car(Rwp), #{})
    end,
    al_vec([al_car(Rwp), Privmap, al_cdr(Rwp), Authcounts, Modmap]).

%% Pass 1 of type prescanning: indexes struct, data, and type alias arities/bodies while rejecting alias name collisions.
xae_prescan_collect_loop(Forms, Smap, SdSeen, AlSeen, AlNames) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(Smap, lists:reverse(AlNames));
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "progn") andalso al_truthy(xae_proper_list_p(F))) of
                        true -> xae_prescan_collect_loop((al_cdr(F) ++ al_cdr(Forms)), Smap, SdSeen, AlSeen, AlNames);
                        false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct") orelse (Hn =:= "data")) of
                            true -> Hdr = al_car(al_cdr(F)),
                            case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= []))) of
                                true -> Nm = string:lowercase(al_str(Hdr)),
                                case maps:is_key(Nm, AlSeen) of
                                    true -> xae_raise(("Type error: duplicate type definition " ++ Nm));
                                    false ->
                                        xae_prescan_collect_loop(
                                            al_cdr(Forms),
                                            xae_t21a_prescan_carrier(F, Nm, nil, al_put(Smap, al_sym(("__typ_decl:" ++ Nm)), 0)),
                                            al_put(SdSeen, Nm, true),
                                            AlSeen,
                                            AlNames
                                        )
                                end;
                                false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
                                    is_atom(al_car(Hdr)) andalso
                                    (not al_null(al_car(Hdr))) andalso
                                    (xae_proper_list_len_loop(al_cdr(Hdr), 0) > 0)) of
                                    true -> Nm_1 = string:lowercase(al_str(al_car(Hdr))),
                                    Ar = xae_proper_list_len_loop(al_cdr(Hdr), 0),
                                    Tps = xae_collect_sym_strs(al_cdr(Hdr), nil),
                                    case maps:is_key(Nm_1, AlSeen) of
                                        true -> xae_raise(("Type error: duplicate type definition " ++ Nm_1));
                                        false ->
                                            xae_prescan_collect_loop(
                                                al_cdr(Forms),
                                                xae_t21a_prescan_carrier(
                                                    F,
                                                    Nm_1,
                                                    lists:reverse(Tps),
                                                    xae_smap_add_all_tparams(
                                                        al_put(al_put(Smap, al_sym(("__typ_decl:" ++ Nm_1)), Ar), al_sym(("__typ_params:" ++ Nm_1)), lists:reverse(Tps)),
                                                        Tps
                                                    )
                                                ),
                                                al_put(SdSeen, Nm_1, true),
                                                AlSeen,
                                                AlNames
                                            )
                                    end;
                                    false -> xae_prescan_collect_loop(al_cdr(Forms), Smap, SdSeen, AlSeen, AlNames)
                                end
                            end;
                            false -> case (Hn =:= "type") of
                                true -> case (not (xae_proper_list_len_loop(F, 0) =:= 3)) of
                                    true -> xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))");
                                    false ->
                                        Hinfo = xae_parse_type_alias_hdr(al_car(al_cdr(F))),
                                        Nm_2 = al_at(Hinfo, 0),
                                        Ar_1 = al_at(Hinfo, 1),
                                        Tps_1 = al_at(Hinfo, 2),
                                        Rhs = al_nth(2, F),
                                        case maps:is_key(Nm_2, AlSeen) of
                                            true -> xae_raise(("Type error: duplicate type alias " ++ Nm_2));
                                            false -> case maps:is_key(Nm_2, SdSeen) of
                                                true -> xae_raise(("Type error: duplicate type definition " ++ Nm_2));
                                                false -> Sm1 = al_put(al_put(al_put(al_put(Smap, '__xae_has_alias', true), al_sym(("__typ_decl:" ++ Nm_2)), Ar_1), al_sym(("__typ_params:" ++ Nm_2)), Tps_1), al_sym(("__typ_alias:" ++ Nm_2)), al_vec([Tps_1, Rhs])),
                                                xae_prescan_collect_loop(
                                                    al_cdr(Forms),
                                                    Sm1,
                                                    SdSeen,
                                                    al_put(AlSeen, Nm_2, true),
                                                    al_cons(Nm_2, AlNames)
                                                )
                                            end
                                        end
                                end;
                                false -> xae_prescan_collect_loop(al_cdr(Forms), Smap, SdSeen, AlSeen, AlNames)
                            end
                        end
                    end;
                false -> xae_prescan_collect_loop(al_cdr(Forms), Smap, SdSeen, AlSeen, AlNames)
            end
    end.

%% Pass 2 of type prescanning: validates every collected type alias RHS for boundness, arities, and expanded validity.
xae_prescan_validate_aliases(AlNames, Smap) ->
    case (AlNames =:= nil orelse AlNames =:= []) of
        true -> true;
        false ->
            Arec = xae_lookup_alias(al_car(AlNames), Smap),
            case (not (Arec =:= nil orelse Arec =:= [])) of
                true ->
                    xae_validate_and_expand_ret_type(
                        al_at(Arec, 1),
                        Smap,
                        xae_tparam_set(al_at(Arec, 0), #{}),
                        xae_tparam_set(al_at(Arec, 0), #{})
                    );
                false -> true
            end,
            xae_prescan_validate_aliases(al_cdr(AlNames), Smap)
    end.

%% Lenient type prescan for intermediate macro-expansion waves where macro-emitted types may not yet be expanded.
xae_prescan_type_decls_soft(Forms, Smap) ->
    Res = try
        al_cons('xae-ok-sentinel', al_car(xae_prescan_collect_loop(Forms, Smap, #{}, #{}, nil)))
    catch
        throw:{al_return, AlRv_1} -> AlRv_1
    end,
    case ((is_list(Res) andalso Res =/= []) andalso (al_car(Res) =:= 'xae-ok-sentinel')) of
        true -> al_cdr(Res);
        false -> Smap
    end.

%% Pre-populates struct, data, and type alias declarations into smap and verifies alias acyclicity and well-formedness.
xae_prescan_type_decls_loop(Forms, Smap) ->
    Res = xae_prescan_collect_loop(Forms, Smap, #{}, #{}, nil),
    Sm1 = al_car(Res),
    AlNames = al_cdr(Res),
    case (not (AlNames =:= nil orelse AlNames =:= [])) of
        true ->
            xae_alias_check_all(AlNames, #{}, Sm1),
            xae_prescan_validate_aliases(AlNames, Sm1);
        false -> true
    end,
    xae_t21a_finalize_prescan(lists:reverse(al_map_get_or(Sm1, '__nt_names', nil)), Sm1).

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

