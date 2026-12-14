% [Alien pure view (erlang) | 158 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_euv_sym_in_list_p/2, xa_euv_bnds_has_p/2, xa_euv_push_letstar/4, xa_euv_loop/2, xa_exprs_use_var_p/2, xa_o2_ord_push_letstar/3, xa_o2_collect_rhss/2, xa_o2_inline_banned_head_p/1, xa_o2_inline_ast_loop/6, xa_o2_inline_shadow_idx/3, xa_o2_inline_ast_shadow/8, xa_o2_cc_inc/2, xa_o2_cc_get/2, xa_o2_cc_scan/4, xa_o2_cc_defuns/3, xa_o2_is_var_p/2, xa_o2_slice_call_p/1, xa_o2_simple_imm_p/5, xa_o2_imm_name/1, xa_o2_any_shad_p/4, xa_o2_sc_add_one/2, xa_o2_sc_add_list/2, xa_o2_sc_all_syms_p/1, xa_o2_sc_let_bnds_ok_p/1, xa_o2_sc_seq_comb/2, xa_o2_sc_br_comb/2, xa_o2_sc_seq/11, xa_o2_sc_cond/8, xa_o2_sc_case_cls/10, xa_o2_sc_letstar/10, xa_o2_sc_consumer_p/5, xa_o2_sc_consumer/9, xa_o2_sc_eval/8, xa_o2_sc_form/9, xa_o2_sc_cont/6, xa_o2_srw_list/7, xa_o2_srw_clauses/7, xa_o2_srw_letstar/8, xa_o2_srw_eval/7, xa_o2_srw_consumer/8, xa_o2_srw_form/9, xa_o2_srw_cont/6, xa_o2_is_false_lit_p/1, xa_o2_pure_atom_p/1, xa_o2_pure_atom_lex_p/2, xa_o2_all_pure_lex_p/2, xa_o2_fixnum_lit_p/1, xa_o2_not_call_arg/2, xa_o2_is_true_lit_p/2, xa_o2_simplify_if/4, xa_o2_simplify_fx2/5, xa_o2_simplify_sra/5, xa_o2_const_atom_p/1, xa_o2_shadowed_p/2, xa_o2_bshad_put/2, xa_o2_bshad_names/2, xa_o2_bshad_bnds/2, xa_o2_bshad_fns/2, xa_o2_bshad_loop/2, xa_o2_slice_call_sh/3, xa_o2_simplify_slice_call/5, xa_o2_eq_sym_q/1, xa_o2_const_eq_key/2, xa_o2_simplify_eq/4, xa_o2_simplify_and_loop/3, xa_o2_simplify_and/2, xa_o2_simplify_or_loop/3, xa_o2_simplify_or/2, xa_o2_case_datum_key/1, xa_o2_case_datums_match/2, xa_o2_case_find_loop/2, xa_o2_simplify_case/4, xa_o2_simplify_call/3, xa_o2_simplify_call_core/3, xa_o2_simplify_mvlet/3, xa_o2_let_other_binds_p/4, xa_o2_trapfree_op_p/2, xa_o2_trapfree_pure_p/2, xa_o2_funs_pure_raw_p/5, xa_o2_tf_typ_match_p/4, xa_o2_raw_i64_struct_p/2, xa_o2_raw_i64_ctor_body_p/3, xa_o2_sfenv_init_params/5, xa_o2_sfenv_shadow/2, xa_o2_sf_len_op_p/1, xa_o2_sf_fx_op_p/2, xa_o2_sf_small_int_bi_p/2, xa_o2_sf_cond_exprs/5, xa_o2_sf_eval/6, xa_o2_sf_cont/3, xa_o2_strict_fixnum_p/7, xa_o2_tf_args_match_p/8, xa_o2_tf_fx_op_p/2, xa_o2_tf_len_typ_p/2, xa_o2_tf_safe_bi_p/9, xa_o2_tf_all_fixnum_p/7, xa_o2_tf_cond_kw_p/4, xa_o2_tf_push_xs/5, xa_o2_tf_push_cond/7, xa_o2_tf_push_case/5, xa_o2_tf_bind_let/13, xa_o2_tf_push_letstar/10, xa_o2_tf_loop/8, xa_o2_tf_pure_in_p/6, xa_o2_cse_raw_struct_p/2, xa_o2_cse_boxed_struct_or_adt_p/2, xa_o2_ctx_hasraw_p/1, xa_o2_cse_bi1_p/1, xa_o2_cse_bi2_p/5, xa_o2_cse_op_ok_p/7, xa_o2_cse_args_info/7, xa_o2_cse_other_binds_p/4, xa_o2_cse_any_shad_p/2, xa_o2_cse_push_letstar/5, xa_o2_cse_occurs_loop/3, xa_o2_cse_rw_list/6, xa_o2_cse_rw_clauses/6, xa_o2_cse_rw_letstar/7, xa_o2_cse_rw_eval/6, xa_o2_cse_rw_form/8, xa_o2_cse_rw_cont/5, xa_o2_try_cse_in/11, xa_o2_copy_prop_rhs_p/6, xa_o2_special_head_p/1, xa_o2_copy_prop_sym_name/1, xa_o2_fn_uniq_names/4, xa_o2_uniq_param_names/3, xa_uq_wrap_p/1, xa_o2_uniq_bnds_add/2, xa_o2_uniq_binders_loop/2, xa_o2_uniq_sym_p/2, xa_o2_var_not_bound_loop/2, xa_o2_var_not_bound_in_p/2, xa_o2_subst_list/5, xa_o2_subst_clauses/5, xa_o2_subst_letstar/6, xa_o2_subst_eval/5, xa_o2_noncall_head_p/1, xa_o2_subst_form/7, xa_o2_subst_cont/4, xa_o2_subst_exprs/3, xa_o2_bnd_names_has_p/2, xa_o2_try_copy_prop_let/9, xa_o2_try_copy_prop_letstar/7, xa_o2_all_trapfree_pure_rhss_p/2, xa_o2_try_sink_slice/7, xa_tr_bimpl_chead/1, xa_tr_impl_any_meta/2, xa_typ_scalar_pred_fact/2, xa_typ_pred_refine_fact/2, xa_gtyp_narrow_pred_num/4, xa_gtyp_narrow_canon/2, xa_gtyp_f64p_kind/2]).

%% Checks whether a variable name appears in a binder symbol list (`mv-let`/`lambda`) so shadowing stops search.
xa_euv_sym_in_list_p(Syms, Vname) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> nil;
        false -> case (al_str(al_car(Syms)) =:= Vname) of
            true -> true;
            false -> xa_euv_sym_in_list_p(al_cdr(Syms), Vname)
        end
    end.

%% Checks whether a `let` binding list shadows `vname` in its body.
xa_euv_bnds_has_p(Bnds, Vname) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> nil;
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso (al_str(xa_mac_bnd_var(B)) =:= Vname)) of
                true -> true;
                false -> xa_euv_bnds_has_p(al_cdr(Bnds), Vname)
            end
    end.

%% Queues `let*` initializer RHSs and body onto the variable-use stack, stopping once a binding shadows `vname`.
xa_euv_push_letstar(Bnds, Body, Stk, Vname) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> xa_rev_prepend(Body, Stk);
        false ->
            B = al_car(Bnds),
            S1 = al_cons(al_nth(1, B), Stk),
            case ((is_list(B) andalso B =/= []) andalso (al_str(xa_mac_bnd_var(B)) =:= Vname)) of
                true -> S1;
                false -> xa_euv_push_letstar(al_cdr(Bnds), Body, S1, Vname)
            end
    end.

%% Lexical-scope-aware explicit-stack scan testing whether `vname` occurs free in any queued expression.
xa_euv_loop(Stk, Vname) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Expr = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(Expr) of
                true -> case (al_str(Expr) =:= Vname) of
                    true -> true;
                    false -> xa_euv_loop(Rem, Vname)
                end;
                false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                    true -> xa_euv_loop(Rem, Vname);
                    false -> Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> xa_euv_loop(xa_rev_prepend(Expr, Rem), Vname);
                        false ->
                            Hn = al_str(Hd),
                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                true -> xa_euv_loop(Rem, Vname);
                                false -> case (Hn =:= "let") of
                                    true -> Bnds = al_car(Args),
                                    S1 = xa_push_mc_rhss(Bnds, Rem),
                                    case al_truthy(xa_euv_bnds_has_p(Bnds, Vname)) of
                                        true -> xa_euv_loop(S1, Vname);
                                        false -> xa_euv_loop(xa_rev_prepend(al_cdr(Args), S1), Vname)
                                    end;
                                    false -> case (Hn =:= "let*") of
                                        true -> xa_euv_loop(xa_euv_push_letstar(al_car(Args), al_cdr(Args), Rem, Vname), Vname);
                                        false -> case (Hn =:= "mv-let") of
                                            true -> S1_1 = al_cons(al_nth(1, Args), Rem),
                                            case al_truthy(xa_euv_sym_in_list_p(al_car(Args), Vname)) of
                                                true -> xa_euv_loop(S1_1, Vname);
                                                false -> xa_euv_loop(xa_rev_prepend(al_cdr(al_cdr(Args)), S1_1), Vname)
                                            end;
                                            false -> case (Hn =:= "lambda") of
                                                true -> case al_truthy(xa_euv_sym_in_list_p(al_car(Args), Vname)) of
                                                    true -> xa_euv_loop(Rem, Vname);
                                                    false -> xa_euv_loop(xa_rev_prepend(al_cdr(Args), Rem), Vname)
                                                end;
                                                false -> case (Hn =:= "case") of
                                                    true -> xa_euv_loop(al_cons(al_car(Args), xa_ref_scan_push_case(al_cdr(Args), Rem)), Vname);
                                                    false -> case (Hn =:= "cond") of
                                                        true -> xa_euv_loop(xa_leaf_cond_push(Args, Rem), Vname);
                                                        false -> case (Hn =:= "__xa_setq") of
                                                            true -> case (al_str(al_car(Args)) =:= Vname) of
                                                                true -> true;
                                                                false -> xa_euv_loop(al_cons(al_nth(1, Args), Rem), Vname)
                                                            end;
                                                            false -> case (Hn =:= "__xa_uniq") of
                                                                true -> xa_euv_loop(
                                                                    case al_pairp(al_cdr(Args)) of
                                                                        true -> al_cons(al_nth(1, Args), Rem);
                                                                        false -> Rem
                                                                    end,
                                                                    Vname
                                                                );
                                                                false -> case ((Hn =:= "if") orelse
                                                                    (Hn =:= "and") orelse
                                                                    (Hn =:= "or") orelse
                                                                    (Hn =:= "progn") orelse
                                                                    (Hn =:= "__xa_while") orelse
                                                                    (Hn =:= "catch-return") orelse
                                                                    (Hn =:= "return-val") orelse
                                                                    (Hn =:= "values") orelse
                                                                    (Hn =:= "with-arena")) of
                                                                    true -> xa_euv_loop(xa_rev_prepend(Args, Rem), Vname);
                                                                    false -> case (Hn =:= Vname) of
                                                                        true -> true;
                                                                        false -> xa_euv_loop(xa_rev_prepend(Args, Rem), Vname)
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

%% Entry point testing whether `vname` is referenced free anywhere in an expression list (respecting shadowing).
xa_exprs_use_var_p(Exprs, Vname) ->
    xa_euv_loop(Exprs, Vname).

%% Queues `let*` initializers with incrementally extended shadowing sets during parameter-use counting.
xa_o2_ord_push_letstar(Bnds, Shad, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> al_cons(Shad, Stk);
        false ->
            B = al_car(Bnds),
            S1 = al_cons(al_cons(al_nth(1, B), Shad), Stk),
            Nshad = case (is_list(B) andalso B =/= []) of
                true -> xa_avl_put(al_str(xa_mac_bnd_var(B)), true, Shad);
                false -> Shad
            end,
            xa_o2_ord_push_letstar(al_cdr(Bnds), Nshad, S1)
    end.

%% Extracts the ordered list of initializer RHS expressions from a `let` binding list.
xa_o2_collect_rhss(Bnds, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_o2_collect_rhss(al_cdr(Bnds), al_cons(al_nth(1, al_car(Bnds)), Acc))
    end.

%% Control-flow and dynamic-call heads (`lambda`, `__xa_setq`, `__xa_while`, `with-arena`, `catch-return`,
%% `funcall`) barred from `-O2` inlining.
xa_o2_inline_banned_head_p(Hname) ->
    case ((Hname =:= "lambda") orelse
        (Hname =:= "__xa_setq") orelse
        (Hname =:= "__xa_while") orelse
        (Hname =:= "with-arena")) of
        true -> true;
        false -> ((Hname =:= "catch-return") orelse (Hname =:= "return-val") orelse (Hname =:= "funcall"))
    end.

%% Bounded explicit-stack analyzer counting AST nodes (<=95), self-calls, and user calls for `-O2` inline heuristics.
xa_o2_inline_ast_loop(Stk, Fname, Funs, Nodes, Selfcnt, Ucnt) ->
    case (Nodes > 95) of
        true -> nil;
        false -> case (Stk =:= nil orelse Stk =:= []) of
            true -> [Nodes, Selfcnt, Ucnt];
            false -> Expr = al_car(Stk),
            Rem = al_cdr(Stk),
            Nn = (Nodes + 1),
            case (Nn > 95) of
                true -> nil;
                false -> case is_atom(Expr) of
                    true -> case (al_truthy(Fname) andalso (al_str(Expr) =:= Fname)) of
                        true -> nil;
                        false -> xa_o2_inline_ast_loop(Rem, Fname, Funs, Nn, Selfcnt, Ucnt)
                    end;
                    false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                        true -> xa_o2_inline_ast_loop(Rem, Fname, Funs, Nn, Selfcnt, Ucnt);
                        false -> Hd = al_car(Expr),
                        Args = al_cdr(Expr),
                        case al_null(is_atom(Hd)) of
                            true -> xa_o2_inline_ast_loop(xa_rev_prepend(Expr, Rem), Fname, Funs, Nn, Selfcnt, Ucnt);
                            false ->
                                Hname = al_str(Hd),
                                case (al_truthy(Fname) andalso (Hname =:= Fname)) of
                                    true -> xa_o2_inline_ast_loop(xa_rev_prepend(Args, Rem), Fname, Funs, Nn, (Selfcnt + 1), Ucnt);
                                    false -> case (Hname =:= "__xa_vec_lit") of
                                        true -> nil;
                                        false -> case (Hname =:= "quote") of
                                            true -> case al_truthy(xa_inline_compound_quote_p(Args)) of
                                                true -> nil;
                                                false -> xa_o2_inline_ast_loop(Rem, Fname, Funs, Nn, Selfcnt, Ucnt)
                                            end;
                                            false -> case al_truthy(xa_o2_inline_banned_head_p(Hname)) of
                                                true -> nil;
                                                false -> case (((Hname =:= "let") orelse (Hname =:= "let*")) andalso
                                                    (xa_o2_inline_shadow_idx(al_car(Args), Fname, 0) >= 0)) of
                                                    true -> xa_o2_inline_ast_shadow((Hname =:= "let*"), Args, Rem, Fname, Funs, Nn, Selfcnt, Ucnt);
                                                    false -> case ((Hname =:= "let") orelse (Hname =:= "let*")) of
                                                        true -> S1 = xa_push_mc_rhss(al_car(Args), Rem),
                                                        xa_o2_inline_ast_loop(xa_rev_prepend(al_cdr(Args), S1), Fname, Funs, Nn, Selfcnt, Ucnt);
                                                        false -> case (Hname =:= "case") of
                                                            true -> xa_o2_inline_ast_loop(
                                                                al_cons(al_car(Args), xa_ref_scan_push_case(al_cdr(Args), Rem)),
                                                                Fname,
                                                                Funs,
                                                                Nn,
                                                                Selfcnt,
                                                                Ucnt
                                                            );
                                                            false -> case (Hname =:= "mv-let") of
                                                                true -> xa_o2_inline_ast_loop(xa_rev_prepend(al_cdr(Args), Rem), Fname, Funs, Nn, Selfcnt, Ucnt);
                                                                false -> case (Hname =:= "cond") of
                                                                    true -> xa_o2_inline_ast_loop(xa_leaf_cond_push(Args, Rem), Fname, Funs, Nn, Selfcnt, Ucnt);
                                                                    false -> Nuc = case al_null(xa_sb_get(Hname, Funs)) of
                                                                        true -> Ucnt;
                                                                        false -> (Ucnt + 1)
                                                                    end,
                                                                    xa_o2_inline_ast_loop(xa_rev_prepend(Args, Rem), Fname, Funs, Nn, Selfcnt, Nuc)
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

%% Index of the first `let`/`let*` binding of `bnds` from `i` whose variable is `fname`, or -1: a local that lexically
%% shadows the inlinee's own name, so references to it in its scope are neither self-calls nor self-references.
% -spec xa_o2_inline_shadow_idx(any(), any(), integer()) -> any().
xa_o2_inline_shadow_idx(Bnds, Fname, I) ->
    case (not (is_list(Bnds) andalso Bnds =/= [])) of
        true -> -1;
        false -> case (al_truthy(Fname) andalso
            al_pairp(al_car(Bnds)) andalso
            is_atom(xa_mac_bnd_var(al_car(Bnds))) andalso
            (al_str(xa_mac_bnd_var(al_car(Bnds))) =:= Fname)) of
            true -> I;
            false -> xa_o2_inline_shadow_idx(al_cdr(Bnds), Fname, al_wrap((I + 1)))
        end
    end.

%% xa-o2-inline-ast-loop step for a `let` (`seq` nil) or `let*` binding `fname` at xa-o2-inline-shadow-idx `k`: the
%% initializers outside the shadow's scope (all of a `let`'s, a `let*`'s up to its shadowing binding) are scanned
%% against `fname` with the rest of the stack, while the body and the later `let*` initializers are scanned first
%% with a nil name (matching no symbol, not even `||`), keeping the node, self-call and user-call budgets exact.
xa_o2_inline_ast_shadow(Seq, Args, Rem, Fname, Funs, Nn, Selfcnt, Ucnt) ->
    Bnds = al_car(Args),
    Sp = case al_truthy(Seq) of
        true -> xa_be_a64_par_take_drop(Bnds, al_wrap((xa_o2_inline_shadow_idx(Bnds, Fname, 0) + 1)), nil);
        false -> [Bnds]
    end,
    R = xa_o2_inline_ast_loop(xa_push_mc_rhss(al_cdr(Sp), al_cdr(Args)), nil, Funs, Nn, Selfcnt, Ucnt),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false ->
            xa_o2_inline_ast_loop(
                xa_push_mc_rhss(al_car(Sp), Rem),
                Fname,
                Funs,
                al_nth(0, R),
                al_nth(1, R),
                al_nth(2, R)
            )
    end.

%% Increments a function's external (non-self) call-site count in the `-O2` inline cost table.
xa_o2_cc_inc(Nm, Cnts) ->
    Hit = xa_sb_get_val(Nm, Cnts),
    xa_sb_put(
        Nm,
        case (Hit =:= nil orelse Hit =:= []) of
            true -> 1;
            false -> (Hit + 1)
        end,
        Cnts
    ).

%% Reads a function's tallied external call-site count (defaulting to 0).
xa_o2_cc_get(Nm, Cnts) ->
    Hit = xa_sb_get_val(Nm, Cnts),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> 0;
        false -> Hit
    end.

%% Explicit-stack call-site counter tallying non-self direct calls to every user function for `-O2` inline budgeting.
xa_o2_cc_scan(Stk, Curfn, Funs, Cnts) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Cnts;
        false ->
            Expr = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_null((is_list(Expr) andalso Expr =/= [])) of
                true -> xa_o2_cc_scan(Rem, Curfn, Funs, Cnts);
                false ->
                    Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> xa_o2_cc_scan(xa_rev_prepend(Expr, Rem), Curfn, Funs, Cnts);
                        false ->
                            Hn = al_str(Hd),
                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                true -> xa_o2_cc_scan(Rem, Curfn, Funs, Cnts);
                                false -> case ((Hn =:= "let") orelse (Hn =:= "let*")) of
                                    true -> S1 = xa_push_mc_rhss(al_car(Args), Rem),
                                    xa_o2_cc_scan(xa_rev_prepend(al_cdr(Args), S1), Curfn, Funs, Cnts);
                                    false -> case (Hn =:= "case") of
                                        true -> xa_o2_cc_scan(al_cons(al_car(Args), xa_ref_scan_push_case(al_cdr(Args), Rem)), Curfn, Funs, Cnts);
                                        false -> case (Hn =:= "mv-let") of
                                            true -> xa_o2_cc_scan(xa_rev_prepend(al_cdr(Args), Rem), Curfn, Funs, Cnts);
                                            false -> case (Hn =:= "cond") of
                                                true -> xa_o2_cc_scan(xa_leaf_cond_push(Args, Rem), Curfn, Funs, Cnts);
                                                false -> case (Hn =:= "lambda") of
                                                    true -> xa_o2_cc_scan(xa_rev_prepend(al_cdr(Args), Rem), Curfn, Funs, Cnts);
                                                    false -> Ncnts = case ((not (Hn =:= Curfn)) andalso al_truthy(xa_sb_has_p(Hn, Funs))) of
                                                        true -> xa_o2_cc_inc(Hn, Cnts);
                                                        false -> Cnts
                                                    end,
                                                    xa_o2_cc_scan(xa_rev_prepend(Args, Rem), Curfn, Funs, Ncnts)
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                    end
            end
    end.

%% Aggregates external call-site counts across all functions in the module.
xa_o2_cc_defuns(Names, Funs, Cnts) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Cnts;
        false ->
            Fn = al_car(Names),
            Frec = xa_sb_get_val(Fn, Funs),
            Ncnts = xa_o2_cc_scan(al_nth(3, Frec), Fn, Funs, Cnts),
            xa_o2_cc_defuns(al_cdr(Names), Funs, Ncnts)
    end.

%% Predicate checking whether an AST node is a symbol matching `vname`.
xa_o2_is_var_p(Expr, Vname) ->
    (is_atom(Expr) andalso (al_str(Expr) =:= Vname)).

%% Recognizes a 3-argument `(slice s i j)` call and returns its argument list for slice deforestation analysis.
xa_o2_slice_call_p(Expr) ->
    case al_null((is_list(Expr) andalso Expr =/= [])) of
        true -> nil;
        false ->
            Hd = al_car(Expr),
            case (is_atom(Hd) andalso (al_str(Hd) =:= "slice") andalso (xa_list_len(al_cdr(Expr)) =:= 3)) of
                true -> al_cdr(Expr);
                false -> nil
            end
    end.

%% Verifies a slice operand is a number or an unmutated, non-global lexical variable safe to sink across code.
xa_o2_simple_imm_p(X, Slname, Mset, Globs, Lex) ->
    case is_number(X) of
        true -> true;
        false -> case is_atom(X) of
            true -> Nm = al_str(X),
            case ((Nm =:= Slname) orelse (Nm =:= "t") orelse (Nm =:= "nil")) of
                true -> nil;
                false ->
                    (al_null(al_null(xa_sb_has_p(Nm, Lex))) andalso
                        al_null(xa_sb_has_p(Nm, Mset)) andalso
                        al_null(xa_sb_has_p(string:lowercase(Nm), Globs)))
            end;
            false -> nil
        end
    end.

%% Extracts the string name of a symbol operand (or nil for numeric immediates) for shadowing checks.
xa_o2_imm_name(X) ->
    case is_atom(X) of
        true -> al_str(X);
        false -> nil
    end.

%% Tests whether any of the slice's base string or index variables `(sn in jn)` has been shadowed in `shad`.
xa_o2_any_shad_p(Shad, Sn, In, Jn) ->
    case (al_truthy(Sn) andalso (not al_null(xa_sb_has_p(Sn, Shad)))) of
        true -> true;
        false -> case (al_truthy(In) andalso (not al_null(xa_sb_has_p(In, Shad)))) of
            true -> true;
            false -> case al_truthy(Jn) of true -> (not al_null(xa_sb_has_p(Jn, Shad))); false -> nil end
        end
    end.

%% Adds one newly bound variable name to both the immediate-shadow and op-shadow sets of slice escape analysis.
xa_o2_sc_add_one(Nm, Shads) ->
    al_cons(xa_avl_put(Nm, true, al_car(Shads)), xa_avl_put(Nm, true, al_cdr(Shads))).

%% Adds a list of bound variable symbols to both shadow sets of slice escape analysis.
xa_o2_sc_add_list(Syms, Shads) ->
    al_cons(xa_sym_set_add_list(Syms, al_car(Shads)), xa_sym_set_add_list(Syms, al_cdr(Shads))).

%% Verifies all elements of a binder list are bare symbols before slice escape traversal.
xa_o2_sc_all_syms_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case is_atom(al_car(Xs)) of
            true -> xa_o2_sc_all_syms_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Verifies every `let` binding pair is well-formed with a symbol binder during slice escape analysis.
xa_o2_sc_let_bnds_ok_p(Bnds) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> true;
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)) andalso is_atom(xa_mac_bnd_var(B))) of
                true -> xa_o2_sc_let_bnds_ok_p(al_cdr(Bnds));
                false -> nil
            end
    end.

%% Sequentially combines two `(escape-count . must-check-mode)` results, rejecting if escaping uses exceed 1.
xa_o2_sc_seq_comb(R1, R2) ->
    case ((R1 =:= nil orelse R1 =:= []) orelse (R2 =:= nil orelse R2 =:= [])) of
        true -> nil;
        false ->
            Cnt = (al_car(R1) + al_car(R2)),
            case (Cnt > 1) of
                true -> nil;
                false ->
                    M1 = al_cdr(R1),
                    al_cons(Cnt, case (M1 =:= 2) of
    true -> 2;
    false -> case (M1 =:= 1) of
        true -> al_cdr(R2);
        false -> 0
    end
end)
            end
    end.

%% Branch-joins two slice escape results taking max escape count and min must-check guarantee (`0`=may-skip,
%% `1`=not-checked, `2`=must-check).
xa_o2_sc_br_comb(R1, R2) ->
    case ((R1 =:= nil orelse R1 =:= []) orelse (R2 =:= nil orelse R2 =:= [])) of
        true -> nil;
        false ->
            C1 = al_car(R1),
            C2 = al_car(R2),
            M1 = al_cdr(R1),
            M2 = al_cdr(R2),
            al_cons(case (C1 > C2) of
    true -> C1;
    false -> C2
end, case (M1 < M2) of
    true -> M1;
    false -> M2
end)
    end.

%% Evaluates a sequence of subexpressions in slice escape analysis, downgrading must-check mode on non-trap-free calls.
xa_o2_sc_seq(Xs, Acc, Shads, InLam, IsCall, IsTf, Kstk, Slname, Sn, In, Jn) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            Res = case al_truthy(IsCall) of
                true ->
                    al_cons(al_car(Acc), case (al_cdr(Acc) =:= 2) of
    true -> 2;
    false -> case ((al_cdr(Acc) =:= 1) andalso al_truthy(IsTf)) of
        true -> 1;
        false -> 0
    end
end);
                false -> Acc
            end,
            xa_o2_sc_cont(Res, Kstk, Slname, Sn, In, Jn);
        false ->
            xa_o2_sc_eval(
                al_car(Xs),
                Shads,
                InLam,
                al_cons([0, Acc, al_cdr(Xs), Shads, InLam, IsCall, IsTf], Kstk),
                Slname,
                Sn,
                In,
                Jn
            )
    end.

%% Slice escape analysis dispatcher for `cond`, tracking default-clause presence to preserve must-check soundness.
xa_o2_sc_cond(Cls, Shads, InLam, Kstk, Slname, Sn, In, Jn) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xa_o2_sc_cont(al_cons(0, 1), Kstk, Slname, Sn, In, Jn);
        false ->
            Cl0 = al_car(Cls),
            case al_null((is_list(Cl0) andalso Cl0 =/= [])) of
                true -> nil;
                false ->
                    Isdef = case al_null(al_cdr(Cls)) of
                        true ->
                            xa_cond_is_default_p(al_car(Cl0), xa_avl_get("t", al_cdr(Shads)));
                        false -> nil
                    end,
                    xa_o2_sc_eval(
                        al_car(Cl0),
                        Shads,
                        InLam,
                        al_cons([7, al_cdr(Cl0), al_cdr(Cls), Isdef, Shads, InLam], Kstk),
                        Slname,
                        Sn,
                        In,
                        Jn
                    )
            end
    end.

%% Joins slice escape results across `case` arms, combining with `(0 . 1)` when no default arm guarantees coverage.
xa_o2_sc_case_cls(Cls, Acc, Hasdef, Shads, InLam, Kstk, Slname, Sn, In, Jn) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true ->
            Res = case (Acc =:= nil orelse Acc =:= []) of
                true -> al_cons(0, 1);
                false -> case al_truthy(Hasdef) of
                    true -> Acc;
                    false -> xa_o2_sc_br_comb(Acc, al_cons(0, 1))
                end
            end,
            xa_o2_sc_cont(Res, Kstk, Slname, Sn, In, Jn);
        false ->
            Cl0 = al_car(Cls),
            case (al_null((is_list(Cl0) andalso Cl0 =/= [])) orelse al_null(al_pairp(al_cdr(Cl0)))) of
                true -> nil;
                false ->
                    Nd = case Hasdef of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_case_is_def_head_p(al_car(Cl0))
                    end,
                    xa_o2_sc_seq(
                        al_cdr(Cl0),
                        al_cons(0, 1),
                        Shads,
                        InLam,
                        nil,
                        nil,
                        al_cons([10, Acc, al_cdr(Cls), Nd, Shads, InLam], Kstk),
                        Slname,
                        Sn,
                        In,
                        Jn
                    )
            end
    end.

%% Threads sequential binding shadowing and escape counts across `let*` bindings and body during slice analysis.
xa_o2_sc_letstar(Acc, Bnds, Body, Shads, InLam, Kstk, Slname, Sn, In, Jn) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true ->
            xa_o2_sc_seq(
                Body,
                al_cons(0, 1),
                Shads,
                InLam,
                nil,
                nil,
                al_cons([4, Acc], Kstk),
                Slname,
                Sn,
                In,
                Jn
            );
        false ->
            B0 = al_car(Bnds),
            case (al_null((is_list(B0) andalso B0 =/= [])) orelse
                al_null(al_pairp(al_cdr(B0))) orelse
                al_null(is_atom(xa_mac_bnd_var(B0)))) of
                true -> nil;
                false ->
                    Nshads = xa_o2_sc_add_one(al_str(xa_mac_bnd_var(B0)), Shads),
                    xa_o2_sc_eval(
                        al_nth(1, B0),
                        Shads,
                        InLam,
                        al_cons([11, Acc, al_cdr(Bnds), Body, Nshads, InLam], Kstk),
                        Slname,
                        Sn,
                        In,
                        Jn
                    )
            end
    end.

%% Recognizes deforestable slice consumers (`slice-to-symbol`, `slice-to-string`, `sym`, `str`,
%% `map-get`/`get` key, `slice-eq`).
xa_o2_sc_consumer_p(Hn, Args, Slname, ImmShad, OpShad) ->
    case ((not al_null(xa_o2_shadowed_p(Hn, OpShad))) orelse (not al_null(xa_sb_has_p(Slname, ImmShad)))) of
        true -> nil;
        false ->
            Argc = xa_list_len(Args),
            case ((Argc =:= 1) andalso
                ((Hn =:= "slice-to-symbol") orelse
                    (Hn =:= "slice-to-string") orelse
                    (Hn =:= "sym") orelse
                    (Hn =:= "str"))) of
                true -> xa_o2_is_var_p(al_car(Args), Slname);
                false -> case ((Argc =:= 2) andalso ((Hn =:= "map-get") orelse (Hn =:= "get"))) of
                    true -> xa_o2_is_var_p(al_nth(1, Args), Slname);
                    false -> case ((Argc =:= 2) andalso (Hn =:= "slice-eq")) of
                        true -> case xa_o2_is_var_p(al_car(Args), Slname) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xa_o2_is_var_p(al_nth(1, Args), Slname)
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% Analyzes a deforestable slice consumer, ensuring `sn`/`in`/`jn` are unshadowed and marking guaranteed
%% bounds-check (`mode=2`).
xa_o2_sc_consumer(Hn, Args, Shads, InLam, Kstk, Slname, Sn, In, Jn) ->
    ImmShad = al_car(Shads),
    case (al_truthy(InLam) orelse al_truthy(xa_o2_any_shad_p(ImmShad, Sn, In, Jn))) of
        true -> nil;
        false -> case ((Hn =:= "slice-to-symbol") orelse
            (Hn =:= "slice-to-string") orelse
            (Hn =:= "sym") orelse
            (Hn =:= "str")) of
            true -> xa_o2_sc_cont(al_cons(0, 2), Kstk, Slname, Sn, In, Jn);
            false -> case ((Hn =:= "map-get") orelse (Hn =:= "get")) of
                true -> xa_o2_sc_eval(al_car(Args), Shads, InLam, al_cons([12], Kstk), Slname, Sn, In, Jn);
                false -> case al_truthy(xa_o2_is_var_p(al_car(Args), Slname)) of
                    true -> xa_o2_sc_eval(al_nth(1, Args), Shads, InLam, al_cons([12], Kstk), Slname, Sn, In, Jn);
                    false -> xa_o2_sc_eval(al_car(Args), Shads, InLam, al_cons([12], Kstk), Slname, Sn, In, Jn)
                end
            end
        end
    end.

%% Explicit-stack slice escape analyzer determining whether a `(slice s i j)` binding can be deforested or
%% sunk to <=1 escaping use.
xa_o2_sc_eval(Expr, Shads, InLam, Kstk, Slname, Sn, In, Jn) ->
    ImmShad = al_car(Shads),
    OpShad = al_cdr(Shads),
    case is_atom(Expr) of
        true -> case ((al_str(Expr) =:= Slname) andalso al_null(xa_sb_has_p(Slname, ImmShad))) of
            true ->
                case (al_truthy(InLam) orelse
                    al_truthy(xa_o2_any_shad_p(ImmShad, Sn, In, Jn)) orelse
                    (not al_null(xa_o2_shadowed_p("slice", OpShad)))) of
                    true -> nil;
                    false -> xa_o2_sc_cont(al_cons(1, 2), Kstk, Slname, Sn, In, Jn)
                end;
            false -> xa_o2_sc_cont(al_cons(0, 1), Kstk, Slname, Sn, In, Jn)
        end;
        false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
            true -> xa_o2_sc_cont(al_cons(0, 1), Kstk, Slname, Sn, In, Jn);
            false -> Hd = al_car(Expr),
            Args = al_cdr(Expr),
            case al_null(is_atom(Hd)) of
                true -> xa_o2_sc_seq(Expr, al_cons(0, 1), Shads, InLam, true, nil, Kstk, Slname, Sn, In, Jn);
                false ->
                    Hn = al_str(Hd),
                    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                        true -> xa_o2_sc_cont(al_cons(0, 1), Kstk, Slname, Sn, In, Jn);
                        false -> case ((Hn =:= Slname) andalso al_null(xa_sb_has_p(Slname, ImmShad))) of
                            true -> nil;
                            false -> case al_truthy(xa_o2_sc_consumer_p(Hn, Args, Slname, ImmShad, OpShad)) of
                                true -> xa_o2_sc_consumer(Hn, Args, Shads, InLam, Kstk, Slname, Sn, In, Jn);
                                false -> xa_o2_sc_form(Hn, Args, Shads, InLam, Kstk, Slname, Sn, In, Jn)
                            end
                        end
                    end
            end
        end
    end.

%% Special-form dispatcher for `-O2` slice escape analysis across branches, `let*`, `mv-let`, `lambda`, and calls.
xa_o2_sc_form(Hn, Args, Shads, InLam, Kstk, Slname, Sn, In, Jn) ->
    ImmShad = al_car(Shads),
    OpShad = al_cdr(Shads),
    case (Hn =:= "if") of
        true -> Argc = xa_list_len(Args),
        case (Argc =:= 2) of
            true -> xa_o2_sc_eval(
                al_car(Args),
                Shads,
                InLam,
                al_cons([1, al_nth(1, Args), nil, nil, Shads, InLam], Kstk),
                Slname,
                Sn,
                In,
                Jn
            );
            false -> case (Argc =:= 3) of
                true -> xa_o2_sc_eval(
                    al_car(Args),
                    Shads,
                    InLam,
                    al_cons([1, al_nth(1, Args), al_nth(2, Args), true, Shads, InLam], Kstk),
                    Slname,
                    Sn,
                    In,
                    Jn
                );
                false -> nil
            end
        end;
        false -> case (Hn =:= "progn") of
            true -> xa_o2_sc_seq(Args, al_cons(0, 1), Shads, InLam, nil, nil, Kstk, Slname, Sn, In, Jn);
            false -> case ((Hn =:= "and") orelse (Hn =:= "or")) of
                true -> case (Args =:= nil orelse Args =:= []) of
                    true -> xa_o2_sc_cont(al_cons(0, 1), Kstk, Slname, Sn, In, Jn);
                    false -> case al_null(al_cdr(Args)) of
                        true -> xa_o2_sc_eval(al_car(Args), Shads, InLam, Kstk, Slname, Sn, In, Jn);
                        false -> xa_o2_sc_eval(
                            al_car(Args),
                            Shads,
                            InLam,
                            al_cons([6, al_cons(al_sym(Hn), al_cdr(Args)), Shads, InLam], Kstk),
                            Slname,
                            Sn,
                            In,
                            Jn
                        )
                    end
                end;
                false -> case (Hn =:= "cond") of
                    true -> xa_o2_sc_cond(Args, Shads, InLam, Kstk, Slname, Sn, In, Jn);
                    false -> case (Hn =:= "case") of
                        true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                            true -> nil;
                            false ->
                                xa_o2_sc_eval(
                                    al_car(Args),
                                    Shads,
                                    InLam,
                                    al_cons([9, al_cdr(Args), Shads, InLam], Kstk),
                                    Slname,
                                    Sn,
                                    In,
                                    Jn
                                )
                        end;
                        false -> case (Hn =:= "let") of
                            true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                al_null(al_pairp(al_cdr(Args))) orelse
                                al_null(xa_o2_sc_let_bnds_ok_p(al_car(Args)))) of
                                true -> nil;
                                false ->
                                    Bnds = al_car(Args),
                                    Nshads = xa_o2_sc_add_list(xa_cap_let_names(Bnds, nil), Shads),
                                    xa_o2_sc_seq(
                                        xa_o2_collect_rhss(Bnds, nil),
                                        al_cons(0, 1),
                                        Shads,
                                        InLam,
                                        nil,
                                        nil,
                                        al_cons([5, al_cdr(Args), Nshads, InLam], Kstk),
                                        Slname,
                                        Sn,
                                        In,
                                        Jn
                                    )
                            end;
                            false -> case (Hn =:= "let*") of
                                true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                    true -> nil;
                                    false -> xa_o2_sc_letstar(al_cons(0, 1), al_car(Args), al_cdr(Args), Shads, InLam, Kstk, Slname, Sn, In, Jn)
                                end;
                                false -> case (Hn =:= "mv-let") of
                                    true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                        al_null(al_pairp(al_cdr(Args))) orelse
                                        al_null(al_pairp(al_cdr(al_cdr(Args)))) orelse
                                        al_null(xa_o2_sc_all_syms_p(al_car(Args)))) of
                                        true -> nil;
                                        false ->
                                            Nshads_1 = xa_o2_sc_add_list(al_car(Args), Shads),
                                            xa_o2_sc_eval(
                                                al_nth(1, Args),
                                                Shads,
                                                InLam,
                                                al_cons([5, al_cdr(al_cdr(Args)), Nshads_1, InLam], Kstk),
                                                Slname,
                                                Sn,
                                                In,
                                                Jn
                                            )
                                    end;
                                    false -> case (Hn =:= "lambda") of
                                        true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(xa_o2_sc_all_syms_p(al_car(Args)))) of
                                            true -> nil;
                                            false ->
                                                Nshads_2 = xa_o2_sc_add_list(al_car(Args), Shads),
                                                xa_o2_sc_seq(
                                                    al_cdr(Args),
                                                    al_cons(0, 1),
                                                    Nshads_2,
                                                    true,
                                                    nil,
                                                    nil,
                                                    al_cons([13], Kstk),
                                                    Slname,
                                                    Sn,
                                                    In,
                                                    Jn
                                                )
                                        end;
                                        false -> case ((Hn =:= "__xa_while") orelse (Hn =:= "with-arena")) of
                                            true -> nil;
                                            false -> case (Hn =:= "__xa_uniq") of
                                                true -> case al_pairp(al_cdr(Args)) of
                                                    true -> xa_o2_sc_eval(al_nth(1, Args), Shads, InLam, Kstk, Slname, Sn, In, Jn);
                                                    false -> nil
                                                end;
                                                false -> case ((Hn =:= "catch-return") orelse (Hn =:= "return-val")) of
                                                    true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                                        true -> nil;
                                                        false ->
                                                            xa_o2_sc_seq(
                                                                al_cdr(Args),
                                                                al_cons(0, 1),
                                                                Shads,
                                                                true,
                                                                nil,
                                                                nil,
                                                                al_cons([14], Kstk),
                                                                Slname,
                                                                Sn,
                                                                In,
                                                                Jn
                                                            )
                                                    end;
                                                    false -> case (Hn =:= "__xa_setq") of
                                                        true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                            al_null(is_atom(al_car(Args))) orelse
                                                            al_null(al_pairp(al_cdr(Args)))) of
                                                            true -> nil;
                                                            false -> case ((al_str(al_car(Args)) =:= Slname) andalso al_null(xa_sb_has_p(Slname, ImmShad))) of
                                                                true -> nil;
                                                                false -> xa_o2_sc_seq(al_cdr(Args), al_cons(0, 1), Shads, InLam, true, nil, Kstk, Slname, Sn, In, Jn)
                                                            end
                                                        end;
                                                        false -> case (Hn =:= "values") of
                                                            true -> xa_o2_sc_seq(Args, al_cons(0, 1), Shads, InLam, true, true, Kstk, Slname, Sn, In, Jn);
                                                            false -> Istf = case al_null(xa_o2_shadowed_p(Hn, OpShad)) of
                                                                true ->
                                                                    xa_o2_trapfree_op_p(Hn, xa_list_len(Args));
                                                                false -> nil
                                                            end,
                                                            xa_o2_sc_seq(Args, al_cons(0, 1), Shads, InLam, true, Istf, Kstk, Slname, Sn, In, Jn)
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

%% Continuation machine for `xa-o2-sc-eval` combining sequential and branch `(escape-count . must-check)` summaries.
xa_o2_sc_cont(Val, Kstk, Slname, Sn, In, Jn) ->
    case (Val =:= nil orelse Val =:= []) of
        true -> nil;
        false -> case (Kstk =:= nil orelse Kstk =:= []) of
            true -> Val;
            false -> Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 0) of
                true -> Nacc = xa_o2_sc_seq_comb(al_nth(1, Fr), Val),
                case (Nacc =:= nil orelse Nacc =:= []) of
                    true -> nil;
                    false ->
                        Todo = al_nth(2, Fr),
                        case (Todo =:= nil orelse Todo =:= []) of
                            true ->
                                Res = case al_truthy(al_nth(5, Fr)) of
                                    true ->
                                        al_cons(al_car(Nacc), case (al_cdr(Nacc) =:= 2) of
    true -> 2;
    false -> case ((al_cdr(Nacc) =:= 1) andalso al_truthy(al_nth(6, Fr))) of
        true -> 1;
        false -> 0
    end
end);
                                    false -> Nacc
                                end,
                                xa_o2_sc_cont(Res, Rem, Slname, Sn, In, Jn);
                            false ->
                                xa_o2_sc_eval(
                                    al_car(Todo),
                                    al_nth(3, Fr),
                                    al_nth(4, Fr),
                                    al_cons([0, Nacc, al_cdr(Todo), al_nth(3, Fr), al_nth(4, Fr), al_nth(5, Fr), al_nth(6, Fr)], Rem),
                                    Slname,
                                    Sn,
                                    In,
                                    Jn
                                )
                        end
                end;
                false -> case (Kind =:= 1) of
                    true -> case al_null(al_nth(3, Fr)) of
                        true ->
                            xa_o2_sc_eval(
                                al_nth(1, Fr),
                                al_nth(4, Fr),
                                al_nth(5, Fr),
                                al_cons([15, Val], Rem),
                                Slname,
                                Sn,
                                In,
                                Jn
                            );
                        false ->
                            xa_o2_sc_eval(
                                al_nth(1, Fr),
                                al_nth(4, Fr),
                                al_nth(5, Fr),
                                al_cons([2, Val, al_nth(2, Fr), al_nth(4, Fr), al_nth(5, Fr)], Rem),
                                Slname,
                                Sn,
                                In,
                                Jn
                            )
                    end;
                    false -> case (Kind =:= 2) of
                        true -> xa_o2_sc_eval(
                            al_nth(2, Fr),
                            al_nth(3, Fr),
                            al_nth(4, Fr),
                            al_cons([3, al_nth(1, Fr), Val], Rem),
                            Slname,
                            Sn,
                            In,
                            Jn
                        );
                        false -> case (Kind =:= 3) of
                            true -> xa_o2_sc_cont(
                                xa_o2_sc_seq_comb(al_nth(1, Fr), xa_o2_sc_br_comb(al_nth(2, Fr), Val)),
                                Rem,
                                Slname,
                                Sn,
                                In,
                                Jn
                            );
                            false -> case (Kind =:= 4) of
                                true -> xa_o2_sc_cont(xa_o2_sc_seq_comb(al_nth(1, Fr), Val), Rem, Slname, Sn, In, Jn);
                                false -> case (Kind =:= 5) of
                                    true -> xa_o2_sc_seq(
                                        al_nth(1, Fr),
                                        al_cons(0, 1),
                                        al_nth(2, Fr),
                                        al_nth(3, Fr),
                                        nil,
                                        nil,
                                        al_cons([4, Val], Rem),
                                        Slname,
                                        Sn,
                                        In,
                                        Jn
                                    );
                                    false -> case (Kind =:= 6) of
                                        true -> xa_o2_sc_eval(
                                            al_nth(1, Fr),
                                            al_nth(2, Fr),
                                            al_nth(3, Fr),
                                            al_cons([15, Val], Rem),
                                            Slname,
                                            Sn,
                                            In,
                                            Jn
                                        );
                                        false -> case (Kind =:= 7) of
                                            true -> case al_truthy(al_nth(3, Fr)) of
                                                true ->
                                                    xa_o2_sc_seq(
                                                        al_nth(1, Fr),
                                                        al_cons(0, 1),
                                                        al_nth(4, Fr),
                                                        al_nth(5, Fr),
                                                        nil,
                                                        nil,
                                                        al_cons([4, Val], Rem),
                                                        Slname,
                                                        Sn,
                                                        In,
                                                        Jn
                                                    );
                                                false ->
                                                    xa_o2_sc_seq(
                                                        al_nth(1, Fr),
                                                        al_cons(0, 1),
                                                        al_nth(4, Fr),
                                                        al_nth(5, Fr),
                                                        nil,
                                                        nil,
                                                        al_cons([8, Val, al_nth(2, Fr), al_nth(4, Fr), al_nth(5, Fr)], Rem),
                                                        Slname,
                                                        Sn,
                                                        In,
                                                        Jn
                                                    )
                                            end;
                                            false -> case (Kind =:= 8) of
                                                true -> xa_o2_sc_cond(
                                                    al_nth(2, Fr),
                                                    al_nth(3, Fr),
                                                    al_nth(4, Fr),
                                                    al_cons([3, al_nth(1, Fr), Val], Rem),
                                                    Slname,
                                                    Sn,
                                                    In,
                                                    Jn
                                                );
                                                false -> case (Kind =:= 9) of
                                                    true -> xa_o2_sc_case_cls(
                                                        al_nth(1, Fr),
                                                        nil,
                                                        nil,
                                                        al_nth(2, Fr),
                                                        al_nth(3, Fr),
                                                        al_cons([4, Val], Rem),
                                                        Slname,
                                                        Sn,
                                                        In,
                                                        Jn
                                                    );
                                                    false -> case (Kind =:= 10) of
                                                        true -> Nacc_1 = case al_null(al_nth(1, Fr)) of
                                                            true -> Val;
                                                            false -> xa_o2_sc_br_comb(al_nth(1, Fr), Val)
                                                        end,
                                                        case (Nacc_1 =:= nil orelse Nacc_1 =:= []) of
                                                            true -> nil;
                                                            false ->
                                                                xa_o2_sc_case_cls(
                                                                    al_nth(2, Fr),
                                                                    Nacc_1,
                                                                    al_nth(3, Fr),
                                                                    al_nth(4, Fr),
                                                                    al_nth(5, Fr),
                                                                    Rem,
                                                                    Slname,
                                                                    Sn,
                                                                    In,
                                                                    Jn
                                                                )
                                                        end;
                                                        false -> case (Kind =:= 11) of
                                                            true -> Nacc_2 = xa_o2_sc_seq_comb(al_nth(1, Fr), Val),
                                                            case (Nacc_2 =:= nil orelse Nacc_2 =:= []) of
                                                                true -> nil;
                                                                false ->
                                                                    xa_o2_sc_letstar(
                                                                        Nacc_2,
                                                                        al_nth(2, Fr),
                                                                        al_nth(3, Fr),
                                                                        al_nth(4, Fr),
                                                                        al_nth(5, Fr),
                                                                        Rem,
                                                                        Slname,
                                                                        Sn,
                                                                        In,
                                                                        Jn
                                                                    )
                                                            end;
                                                            false -> case (Kind =:= 12) of
                                                                true -> xa_o2_sc_cont(xa_o2_sc_seq_comb(Val, al_cons(0, 2)), Rem, Slname, Sn, In, Jn);
                                                                false -> case (Kind =:= 13) of
                                                                    true -> xa_o2_sc_cont(al_cons(al_car(Val), 1), Rem, Slname, Sn, In, Jn);
                                                                    false -> case (Kind =:= 14) of
                                                                        true -> xa_o2_sc_cont(al_cons(al_car(Val), 0), Rem, Slname, Sn, In, Jn);
                                                                        false -> xa_o2_sc_cont(
                                                                            xa_o2_sc_seq_comb(al_nth(1, Fr), xa_o2_sc_br_comb(Val, al_cons(0, 1))),
                                                                            Rem,
                                                                            Slname,
                                                                            Sn,
                                                                            In,
                                                                            Jn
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
                end
            end
        end
    end.

%% Explicit-stack list rewriter used during `-O2` slice deforestation and slice sinking.
xa_o2_srw_list(Xs, Shads, Kstk, Slname, S, I, J) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_o2_srw_cont(nil, Kstk, Slname, S, I, J);
        false -> xa_o2_srw_eval(al_car(Xs), Shads, al_cons([0, nil, al_cdr(Xs), Shads], Kstk), Slname, S, I, J)
    end.

%% Explicit-stack rewriter substituting slice consumers across `case` clause bodies.
xa_o2_srw_clauses(Cls, Shads, Kstk, Slname, S, I, J) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xa_o2_srw_cont(nil, Kstk, Slname, S, I, J);
        false ->
            Cl0 = al_car(Cls),
            xa_o2_srw_list(
                al_cdr(Cl0),
                Shads,
                al_cons([4, nil, al_cdr(Cls), al_car(Cl0), Shads], Kstk),
                Slname,
                S,
                I,
                J
            )
    end.

%% Explicit-stack slice rewriter for `let*` threading sequential shadowing across bindings and body.
xa_o2_srw_letstar(Bnds, Body, Shads, Kstk, Slname, S, I, J) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> xa_o2_srw_list(Body, Shads, al_cons([1, ['let*', nil]], Kstk), Slname, S, I, J);
        false ->
            B0 = al_car(Bnds),
            xa_o2_srw_eval(
                al_nth(1, B0),
                Shads,
                al_cons([2, 'let*', nil, al_cdr(Bnds), Body, al_car(B0), Shads, true], Kstk),
                Slname,
                S,
                I,
                J
            )
    end.

%% Explicit-stack `-O2` slice rewriter replacing escaping refs with `(slice s i j)` and consumers with
%% zero-alloc range ops.
xa_o2_srw_eval(Expr, Shads, Kstk, Slname, S, I, J) ->
    ImmShad = al_car(Shads),
    OpShad = al_cdr(Shads),
    case is_atom(Expr) of
        true -> case ((al_str(Expr) =:= Slname) andalso al_null(xa_sb_has_p(Slname, ImmShad))) of
            true -> xa_o2_srw_cont([slice, S, I, J], Kstk, Slname, S, I, J);
            false -> xa_o2_srw_cont(Expr, Kstk, Slname, S, I, J)
        end;
        false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
            true -> xa_o2_srw_cont(Expr, Kstk, Slname, S, I, J);
            false -> Hd = al_car(Expr),
            Args = al_cdr(Expr),
            case al_null(is_atom(Hd)) of
                true -> xa_o2_srw_list(Expr, Shads, Kstk, Slname, S, I, J);
                false ->
                    Hn = al_str(Hd),
                    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                        true -> xa_o2_srw_cont(Expr, Kstk, Slname, S, I, J);
                        false -> case al_truthy(xa_o2_sc_consumer_p(Hn, Args, Slname, ImmShad, OpShad)) of
                            true -> xa_o2_srw_consumer(Hn, Args, Shads, Kstk, Slname, S, I, J);
                            false -> xa_o2_srw_form(Hd, Hn, Args, Shads, Kstk, Slname, S, I, J)
                        end
                    end
            end
        end
    end.

%% Rewrites a deforestable slice consumer into `__xa_str_range_to_sym`, `__xa_str_range_to_str`,
%% `__xa_map_get_str_range`, or `__xa_str_range_eq`.
xa_o2_srw_consumer(Hn, Args, Shads, Kstk, Slname, S, I, J) ->
    case ((Hn =:= "slice-to-symbol") orelse (Hn =:= "sym")) of
        true -> xa_o2_srw_cont(['__xa_str_range_to_sym', S, I, J], Kstk, Slname, S, I, J);
        false -> case ((Hn =:= "slice-to-string") orelse (Hn =:= "str")) of
            true -> xa_o2_srw_cont(['__xa_str_range_to_str', S, I, J], Kstk, Slname, S, I, J);
            false -> case ((Hn =:= "map-get") orelse (Hn =:= "get")) of
                true -> xa_o2_srw_eval(al_car(Args), Shads, al_cons([6, S, I, J], Kstk), Slname, S, I, J);
                false -> case al_truthy(xa_o2_is_var_p(al_car(Args), Slname)) of
                    true -> xa_o2_srw_eval(al_nth(1, Args), Shads, al_cons([7, S, I, J], Kstk), Slname, S, I, J);
                    false -> xa_o2_srw_eval(al_car(Args), Shads, al_cons([7, S, I, J], Kstk), Slname, S, I, J)
                end
            end
        end
    end.

%% Special-form dispatcher for `-O2` slice sinking/deforestation preserving lexical shadowing across `let*`,
%% `mv-let`, and `lambda`.
xa_o2_srw_form(Hd, Hn, Args, Shads, Kstk, Slname, S, I, J) ->
    case (Hn =:= "let") of
        true -> Bnds = al_car(Args),
        case (Bnds =:= nil orelse Bnds =:= []) of
            true -> xa_o2_srw_list(al_cdr(Args), Shads, al_cons([1, [Hd, nil]], Kstk), Slname, S, I, J);
            false ->
                B0 = al_car(Bnds),
                xa_o2_srw_eval(
                    al_nth(1, B0),
                    Shads,
                    al_cons([2, Hd, nil, al_cdr(Bnds), al_cdr(Args), al_car(B0), Shads, nil], Kstk),
                    Slname,
                    S,
                    I,
                    J
                )
        end;
        false -> case (Hn =:= "let*") of
            true -> xa_o2_srw_letstar(al_car(Args), al_cdr(Args), Shads, Kstk, Slname, S, I, J);
            false -> case (Hn =:= "cond") of
                true -> case (Args =:= nil orelse Args =:= []) of
                    true -> xa_o2_srw_cont([Hd], Kstk, Slname, S, I, J);
                    false ->
                        xa_o2_srw_list(
                            al_car(Args),
                            Shads,
                            [[3, nil, al_cdr(Args), Shads] | al_cons([1, [Hd]], Kstk)],
                            Slname,
                            S,
                            I,
                            J
                        )
                end;
                false -> case (Hn =:= "case") of
                    true -> xa_o2_srw_eval(al_car(Args), Shads, al_cons([5, Hd, al_cdr(Args), Shads], Kstk), Slname, S, I, J);
                    false -> case (Hn =:= "mv-let") of
                        true -> Vars = al_car(Args),
                        Nshads = xa_o2_sc_add_list(Vars, Shads),
                        xa_o2_srw_eval(
                            al_nth(1, Args),
                            Shads,
                            al_cons([8, Vars, al_cdr(al_cdr(Args)), Nshads], Kstk),
                            Slname,
                            S,
                            I,
                            J
                        );
                        false -> case (Hn =:= "lambda") of
                            true -> Nshads_1 = xa_o2_sc_add_list(al_car(Args), Shads),
                            xa_o2_srw_list(al_cdr(Args), Nshads_1, al_cons([1, [Hd, al_car(Args)]], Kstk), Slname, S, I, J);
                            false -> case ((Hn =:= "__xa_setq") orelse (Hn =:= "__xa_uniq")) of
                                true -> xa_o2_srw_list(al_cdr(Args), Shads, al_cons([1, [Hd, al_car(Args)]], Kstk), Slname, S, I, J);
                                false -> xa_o2_srw_list(Args, Shads, al_cons([1, [Hd]], Kstk), Slname, S, I, J)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Continuation handler for `xa-o2-srw-eval` rebuilding rewritten forms and range-specialized
%% `map-get`/`slice-eq` calls.
xa_o2_srw_cont(Val, Kstk, Slname, S, I, J) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 0) of
                true -> Ndone = al_cons(Val, al_nth(1, Fr)),
                Todo = al_nth(2, Fr),
                case (Todo =:= nil orelse Todo =:= []) of
                    true -> xa_o2_srw_cont(lists:reverse(Ndone), Rem, Slname, S, I, J);
                    false ->
                        xa_o2_srw_eval(
                            al_car(Todo),
                            al_nth(3, Fr),
                            al_cons([0, Ndone, al_cdr(Todo), al_nth(3, Fr)], Rem),
                            Slname,
                            S,
                            I,
                            J
                        )
                end;
                false -> case (Kind =:= 1) of
                    true -> xa_o2_srw_cont(xa_append_fast(al_nth(1, Fr), Val), Rem, Slname, S, I, J);
                    false -> case (Kind =:= 2) of
                        true -> Hd = al_nth(1, Fr),
                        Vsym = al_nth(5, Fr),
                        Ndone_1 = al_cons([Vsym, Val], al_nth(2, Fr)),
                        Btodo = al_nth(3, Fr),
                        Body = al_nth(4, Fr),
                        Cshads = al_nth(6, Fr),
                        Isstar = al_nth(7, Fr),
                        Bname = al_str(xa_mac_bnd_var([Vsym, nil])),
                        Nshads = case al_truthy(Isstar) of
                            true -> xa_o2_sc_add_one(Bname, Cshads);
                            false -> Cshads
                        end,
                        case (Btodo =:= nil orelse Btodo =:= []) of
                            true ->
                                Rbnds = lists:reverse(Ndone_1),
                                Fshads = case al_truthy(Isstar) of
                                    true -> Nshads;
                                    false -> xa_o2_sc_add_list(xa_cap_let_names(Rbnds, nil), Cshads)
                                end,
                                xa_o2_srw_list(Body, Fshads, al_cons([1, [Hd, Rbnds]], Rem), Slname, S, I, J);
                            false ->
                                Bn = al_car(Btodo),
                                xa_o2_srw_eval(
                                    al_nth(1, Bn),
                                    Nshads,
                                    al_cons([2, Hd, Ndone_1, al_cdr(Btodo), Body, al_car(Bn), Nshads, Isstar], Rem),
                                    Slname,
                                    S,
                                    I,
                                    J
                                )
                        end;
                        false -> case (Kind =:= 3) of
                            true -> Ndone_2 = al_cons(Val, al_nth(1, Fr)),
                            Todo_1 = al_nth(2, Fr),
                            case (Todo_1 =:= nil orelse Todo_1 =:= []) of
                                true -> xa_o2_srw_cont(lists:reverse(Ndone_2), Rem, Slname, S, I, J);
                                false ->
                                    xa_o2_srw_list(
                                        al_car(Todo_1),
                                        al_nth(3, Fr),
                                        al_cons([3, Ndone_2, al_cdr(Todo_1), al_nth(3, Fr)], Rem),
                                        Slname,
                                        S,
                                        I,
                                        J
                                    )
                            end;
                            false -> case (Kind =:= 4) of
                                true -> Ncl = al_cons(al_nth(3, Fr), Val),
                                Ndone_3 = al_cons(Ncl, al_nth(1, Fr)),
                                Todo_2 = al_nth(2, Fr),
                                case (Todo_2 =:= nil orelse Todo_2 =:= []) of
                                    true -> xa_o2_srw_cont(lists:reverse(Ndone_3), Rem, Slname, S, I, J);
                                    false ->
                                        Nxt = al_car(Todo_2),
                                        xa_o2_srw_list(
                                            al_cdr(Nxt),
                                            al_nth(4, Fr),
                                            al_cons([4, Ndone_3, al_cdr(Todo_2), al_car(Nxt), al_nth(4, Fr)], Rem),
                                            Slname,
                                            S,
                                            I,
                                            J
                                        )
                                end;
                                false -> case (Kind =:= 5) of
                                    true -> xa_o2_srw_clauses(
                                        al_nth(2, Fr),
                                        al_nth(3, Fr),
                                        al_cons([1, [al_nth(1, Fr), Val]], Rem),
                                        Slname,
                                        S,
                                        I,
                                        J
                                    );
                                    false -> case (Kind =:= 6) of
                                        true -> xa_o2_srw_cont(
                                            ['__xa_map_get_str_range', Val, al_nth(1, Fr), al_nth(2, Fr), al_nth(3, Fr)],
                                            Rem,
                                            Slname,
                                            S,
                                            I,
                                            J
                                        );
                                        false -> case (Kind =:= 7) of
                                            true -> xa_o2_srw_cont(
                                                ['__xa_str_range_eq', al_nth(1, Fr), al_nth(2, Fr), al_nth(3, Fr), Val],
                                                Rem,
                                                Slname,
                                                S,
                                                I,
                                                J
                                            );
                                            false -> xa_o2_srw_list(
                                                al_nth(2, Fr),
                                                al_nth(3, Fr),
                                                al_cons([1, ['mv-let', al_nth(1, Fr), Val]], Rem),
                                                Slname,
                                                S,
                                                I,
                                                J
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

%% Tests whether an AST expression is statically falsy (`nil` or `'nil`).
xa_o2_is_false_lit_p(X) ->
    case (X =:= nil orelse X =:= []) of
        true -> true;
        false ->
            ((is_list(X) andalso X =/= []) andalso
                is_atom(al_car(X)) andalso
                (al_str(al_car(X)) =:= "quote") andalso
                al_null(al_nth(1, X)))
    end.

%% Recognizes syntactically pure atomic expressions (literals, symbols, `quote`, and `__xa_vec_lit`).
xa_o2_pure_atom_p(E) ->
    ((E =:= nil orelse E =:= []) orelse
        is_number(E) orelse
        is_list(E) orelse
        is_atom(E) orelse
        ((is_list(E) andalso E =/= []) andalso
            is_atom(al_car(E)) andalso
            ((al_str(al_car(E)) =:= "quote") orelse (al_str(al_car(E)) =:= "__xa_vec_lit")))).

%% Verifies an atomic expression is pure and (if a symbol) lexically bound or `t`, avoiding unbound-variable traps.
xa_o2_pure_atom_lex_p(E, Lex) ->
    case is_atom(E) of
        true ->
            Nm = al_str(E),
            ((Nm =:= "t") orelse (not al_null(xa_sb_has_p(Nm, Lex))));
        false -> xa_o2_pure_atom_p(E)
    end.

%% Checks that every element in an argument list satisfies `xa-o2-pure-atom-lex-p`.
xa_o2_all_pure_lex_p(Xs, Lex) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(xa_o2_pure_atom_lex_p(al_car(Xs), Lex)) of
            true -> xa_o2_all_pure_lex_p(al_cdr(Xs), Lex);
            false -> nil
        end
    end.

%% Tests whether an AST literal is an integer fitting in Alien's 61-bit tagged fixnum range.
xa_o2_fixnum_lit_p(X) ->
    case is_number(X) of true -> xa_fixnum_fits(X); false -> nil end.

%% Extracts the inner operand of an unshadowed 1-arg `(not x)` or `(null x)` call for `if` branch inversion.
xa_o2_not_call_arg(C, Shad) ->
    case ((is_list(C) andalso C =/= []) andalso
        is_atom(al_car(C)) andalso
        al_pairp(al_cdr(C)) andalso
        al_null(al_cdr(al_cdr(C)))) of
        true ->
            Hn = al_str(al_car(C)),
            case (((Hn =:= "not") orelse (Hn =:= "null")) andalso al_null(xa_o2_shadowed_p(Hn, Shad))) of
                true -> al_cdr(C);
                false -> nil
            end;
        false -> nil
    end.

%% Tests whether an AST expression is statically truthy (unshadowed `t`, number, string, vector lit, or non-nil quote).
xa_o2_is_true_lit_p(X, Shad) ->
    case ((al_null(xa_sb_has_p("t", Shad)) andalso (X =:= true)) orelse is_number(X) orelse is_list(X)) of
        true -> true;
        false ->
            ((is_list(X) andalso X =/= []) andalso
                is_atom(al_car(X)) andalso
                ((al_str(al_car(X)) =:= "__xa_vec_lit") orelse
                    ((al_str(al_car(X)) =:= "quote") andalso (not al_null(al_nth(1, X))))))
    end.

%% Bottom-up `-O2` `if` simplifier folding constant conditions and eliminating `(not ...)`/`(null ...)` by
%% swapping branches.
xa_o2_simplify_if(Hd, Args, Argc, Shad) ->
    case (Argc =:= 2) of
        true -> Tst = al_car(Args),
        Thn = al_nth(1, Args),
        case al_truthy(xa_o2_is_true_lit_p(Tst, Shad)) of
            true -> Thn;
            false -> case al_truthy(xa_o2_is_false_lit_p(Tst)) of
                true -> nil;
                false -> Na = xa_o2_not_call_arg(Tst, Shad),
                case (Na =:= nil orelse Na =:= []) of
                    true -> al_cons(Hd, Args);
                    false ->
                        X = al_car(Na),
                        case al_truthy(xa_o2_is_true_lit_p(X, Shad)) of
                            true -> nil;
                            false -> case al_truthy(xa_o2_is_false_lit_p(X)) of
                                true -> Thn;
                                false -> ['if', X, nil, Thn]
                            end
                        end
                end
            end
        end;
        false -> case (Argc =:= 3) of
            true -> Tst_1 = al_car(Args),
            Thn_1 = al_nth(1, Args),
            Els = al_nth(2, Args),
            case al_truthy(xa_o2_is_true_lit_p(Tst_1, Shad)) of
                true -> Thn_1;
                false -> case al_truthy(xa_o2_is_false_lit_p(Tst_1)) of
                    true -> Els;
                    false -> Na_1 = xa_o2_not_call_arg(Tst_1, Shad),
                    case (Na_1 =:= nil orelse Na_1 =:= []) of
                        true -> al_cons(Hd, Args);
                        false ->
                            X_1 = al_car(Na_1),
                            case al_truthy(xa_o2_is_true_lit_p(X_1, Shad)) of
                                true -> Els;
                                false -> case al_truthy(xa_o2_is_false_lit_p(X_1)) of
                                    true -> Thn_1;
                                    false -> ['if', X_1, Els, Thn_1]
                                end
                            end
                    end
                end
            end;
            false -> al_cons(Hd, Args)
        end
    end.

%% Bottom-up `-O2` constant folder for 2-arg `fx*` arithmetic, comparisons, bitwise ops, and overflow-checked shifts.
xa_o2_simplify_fx2(Hd, Hn, A, B, Shad) ->
    case ((Hn =:= "fx+") orelse (Hn =:= "fx-") orelse (Hn =:= "fx*")) of
        true -> case (al_truthy(xa_o2_fixnum_lit_p(A)) andalso al_truthy(xa_o2_fixnum_lit_p(B))) of
            true ->
                R = case (Hn =:= "fx+") of
                    true -> (A + B);
                    false -> case (Hn =:= "fx-") of
                        true -> (A - B);
                        false -> (A * B)
                    end
                end,
                case al_truthy(xa_fixnum_fits(R)) of
                    true -> R;
                    false -> [Hd, A, B]
                end;
            false -> [Hd, A, B]
        end;
        false -> case ((Hn =:= "fx<") orelse
            (Hn =:= "fx>") orelse
            (Hn =:= "fx<=") orelse
            (Hn =:= "fx>=") orelse
            (Hn =:= "fx=")) of
            true -> case (al_truthy(xa_o2_fixnum_lit_p(A)) andalso al_truthy(xa_o2_fixnum_lit_p(B))) of
                true ->
                    case (Hn =:= "fx<") of
                        true -> case (A < B) of
                            true -> [quote, true];
                            false -> nil
                        end;
                        false -> case (Hn =:= "fx>") of
                            true -> case (A > B) of
                                true -> [quote, true];
                                false -> nil
                            end;
                            false -> case (Hn =:= "fx<=") of
                                true -> case (A =< B) of
                                    true -> [quote, true];
                                    false -> nil
                                end;
                                false -> case (Hn =:= "fx>=") of
                                    true -> case (A >= B) of
                                        true -> [quote, true];
                                        false -> nil
                                    end;
                                    false -> case (A == B) of
                                        true -> [quote, true];
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end;
                false -> [Hd, A, B]
            end;
            false -> case ((Hn =:= "fxand") orelse (Hn =:= "fxor") orelse (Hn =:= "fxxor")) of
                true -> case (al_truthy(xa_o2_fixnum_lit_p(A)) andalso al_truthy(xa_o2_fixnum_lit_p(B))) of
                    true ->
                        R_1 = case (Hn =:= "fxand") of
                            true -> (A band B);
                            false -> case (Hn =:= "fxor") of
                                true -> (A bor B);
                                false -> (A bxor B)
                            end
                        end,
                        case al_truthy(xa_fixnum_fits(R_1)) of
                            true -> R_1;
                            false -> [Hd, A, B]
                        end;
                    false -> [Hd, A, B]
                end;
                false -> case ((Hn =:= "fxshl") orelse (Hn =:= "fxshr")) of
                    true -> case (al_truthy(xa_o2_fixnum_lit_p(A)) andalso
                        al_truthy(xa_o2_fixnum_lit_p(B)) andalso
                        (B >= 0) andalso
                        (B =< 60)) of
                        true ->
                            case (Hn =:= "fxshl") of
                                true ->
                                    R_2 = al_wrap((A bsl (B band 63))),
                                    case (al_truthy(xa_fixnum_fits(R_2)) andalso ((R_2 bsr (B band 63)) =:= A)) of
                                        true -> R_2;
                                        false -> [Hd, A, B]
                                    end;
                                false ->
                                    R_3 = (A bsr (B band 63)),
                                    case al_truthy(xa_fixnum_fits(R_3)) of
                                        true -> R_3;
                                        false -> [Hd, A, B]
                                    end
                            end;
                        false -> [Hd, A, B]
                    end;
                    false -> [Hd, A, B]
                end
            end
        end
    end.

%% Bottom-up `-O2` scalar replacement (SRA): folds `car`/`cdr` of `cons`, `vec-ref`/`at`/raw-ref of
%% constructors, and `vec-len`/`len` when discarded args are pure.
xa_o2_simplify_sra(Hd, Hn, Args, Argc, Shad) ->
    case ((Argc =:= 1) andalso ((Hn =:= "car") orelse (Hn =:= "cdr"))) of
        true -> Inner = al_car(Args),
        case ((is_list(Inner) andalso Inner =/= []) andalso
            is_atom(al_car(Inner)) andalso
            al_null(xa_o2_shadowed_p(al_str(al_car(Inner)), Shad)) andalso
            (al_str(al_car(Inner)) =:= "cons") andalso
            (xa_list_len(al_cdr(Inner)) =:= 2)) of
            true ->
                A = al_nth(1, Inner),
                B = al_nth(2, Inner),
                case (Hn =:= "car") of
                    true -> case al_truthy(xa_o2_pure_atom_lex_p(B, Shad)) of
                        true -> A;
                        false -> al_cons(Hd, Args)
                    end;
                    false -> case al_truthy(xa_o2_pure_atom_lex_p(A, Shad)) of
                        true -> B;
                        false -> al_cons(Hd, Args)
                    end
                end;
            false -> al_cons(Hd, Args)
        end;
        false -> case ((Argc =:= 2) andalso
            ((Hn =:= "vec-ref") orelse
                (Hn =:= "at") orelse
                (Hn =:= "__xa_raw_f64_ref") orelse
                (Hn =:= "__xa_raw_i64_ref"))) of
            true -> Varg = al_car(Args),
            Idx = al_nth(1, Args),
            case ((is_list(Varg) andalso Varg =/= []) andalso
                is_atom(al_car(Varg)) andalso
                al_null(xa_o2_shadowed_p(al_str(al_car(Varg)), Shad)) andalso
                al_truthy(case (Hn =:= "__xa_raw_f64_ref") of
                    true -> (al_str(al_car(Varg)) =:= "__xa_raw_f64_struct");
                    false -> case (Hn =:= "__xa_raw_i64_ref") of
                        true -> (al_str(al_car(Varg)) =:= "__xa_raw_i64_struct");
                        false -> (al_str(al_car(Varg)) =:= "vec")
                    end
                end)) of
                true ->
                    Vargs = al_cdr(Varg),
                    Minidx = case ((Hn =:= "__xa_raw_f64_ref") orelse (Hn =:= "__xa_raw_i64_ref")) of
                        true -> 1;
                        false -> 0
                    end,
                    case (is_number(Idx) andalso
                        (Idx >= Minidx) andalso
                        (Idx < xa_list_len(Vargs)) andalso
                        al_truthy(xa_o2_all_pure_lex_p(Vargs, Shad))) of
                        true -> al_nth(Idx, Vargs);
                        false -> al_cons(Hd, Args)
                    end;
                false -> al_cons(Hd, Args)
            end;
            false -> case ((Argc =:= 1) andalso ((Hn =:= "vec-len") orelse (Hn =:= "len"))) of
                true -> Varg_1 = al_car(Args),
                case ((is_list(Varg_1) andalso Varg_1 =/= []) andalso
                    is_atom(al_car(Varg_1)) andalso
                    al_null(xa_o2_shadowed_p(al_str(al_car(Varg_1)), Shad)) andalso
                    ((al_str(al_car(Varg_1)) =:= "vec") orelse
                        (al_str(al_car(Varg_1)) =:= "__xa_raw_f64_struct") orelse
                        (al_str(al_car(Varg_1)) =:= "__xa_raw_i64_struct"))) of
                    true ->
                        Vargs_1 = al_cdr(Varg_1),
                        case al_truthy(xa_o2_all_pure_lex_p(Vargs_1, Shad)) of
                            true -> xa_list_len(Vargs_1);
                            false -> al_cons(Hd, Args)
                        end;
                    false -> al_cons(Hd, Args)
                end;
                false -> al_cons(Hd, Args)
            end
        end
    end.

%% Recognizes compile-time constant atomic expressions (nil, numbers, strings, `quote`, `__xa_vec_lit`).
xa_o2_const_atom_p(E) ->
    ((E =:= nil orelse E =:= []) orelse
        is_number(E) orelse
        is_list(E) orelse
        ((is_list(E) andalso E =/= []) andalso
            is_atom(al_car(E)) andalso
            ((al_str(al_car(E)) =:= "quote") orelse (al_str(al_car(E)) =:= "__xa_vec_lit")))).

%% Checks whether a builtin/special name is shadowed either lexically (`hn`) or flow-insensitively (`" b:<hn>"`).
xa_o2_shadowed_p(Hn, Shad) ->
    ((not al_null(xa_sb_has_p(Hn, Shad))) orelse (not al_null(xa_sb_has_p((" b:" ++ Hn), Shad)))).

%% Builtin-name shadowing, flow-insensitive per function: every parameter / let / let* / mv-let / lambda binder
%% named like a builtin and every user function named like a builtin is recorded under " b:<name>", so no
%% -O2 rewrite or analysis keyed on a builtin name fires where a local or user definition wins (Lisp-1).
%% Marks a builtin name under `" b:<name>"` in the flow-insensitive shadow set if it matches an entry in
%% `xa-builtin-info`.
xa_o2_bshad_put(Nm, Acc) ->
    case al_null(xa_builtin_info(Nm)) of
        true -> Acc;
        false -> xa_avl_put((" b:" ++ Nm), true, Acc)
    end.

%% Records any parameter or binder names that shadow builtins into the `" b:"` shadow set.
xa_o2_bshad_names(Nms, Acc) ->
    case (Nms =:= nil orelse Nms =:= []) of
        true -> Acc;
        false ->
            P = al_car(Nms),
            xa_o2_bshad_names(
                al_cdr(Nms),
                xa_o2_bshad_put(
                    al_str(case (is_list(P) andalso P =/= []) of
                        true -> al_car(P);
                        false -> P
                    end),
                    Acc
                )
            )
    end.

%% Records any `let`/`let*` binding variable names that shadow builtins into the `" b:"` shadow set.
xa_o2_bshad_bnds(Bnds, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> Acc;
        false -> xa_o2_bshad_bnds(al_cdr(Bnds), xa_o2_bshad_put(al_str(xa_mac_bnd_var(al_car(Bnds))), Acc))
    end.

%% Records all top-level user function names that shadow builtins into the `" b:"` shadow set.
xa_o2_bshad_fns(Fnames, Acc) ->
    case (Fnames =:= nil orelse Fnames =:= []) of
        true -> Acc;
        false -> xa_o2_bshad_fns(al_cdr(Fnames), xa_o2_bshad_put(al_str(al_car(Fnames)), Acc))
    end.

%% Explicit-stack scan collecting every local binder in a function body that shadows a builtin name (Lisp-1 hygiene).
xa_o2_bshad_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            Expr = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_null((is_list(Expr) andalso Expr =/= [])) of
                true -> xa_o2_bshad_loop(Rem, Acc);
                false ->
                    Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> xa_o2_bshad_loop(xa_rev_prepend(Expr, Rem), Acc);
                        false ->
                            Hn = al_str(Hd),
                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                true -> xa_o2_bshad_loop(Rem, Acc);
                                false -> case ((Hn =:= "let") orelse (Hn =:= "let*")) of
                                    true -> xa_o2_bshad_loop(
                                        xa_rev_prepend(al_cdr(Args), xa_push_mc_rhss(al_car(Args), Rem)),
                                        xa_o2_bshad_bnds(al_car(Args), Acc)
                                    );
                                    false -> case (Hn =:= "mv-let") of
                                        true -> xa_o2_bshad_loop(
                                            al_cons(al_nth(1, Args), xa_rev_prepend(al_cdr(al_cdr(Args)), Rem)),
                                            xa_o2_bshad_names(al_car(Args), Acc)
                                        );
                                        false -> case (Hn =:= "lambda") of
                                            true -> xa_o2_bshad_loop(xa_rev_prepend(al_cdr(Args), Rem), xa_o2_bshad_names(al_car(Args), Acc));
                                            false -> case (Hn =:= "cond") of
                                                true -> xa_o2_bshad_loop(xa_leaf_cond_push(Args, Rem), Acc);
                                                false -> case (Hn =:= "case") of
                                                    true -> xa_o2_bshad_loop(al_cons(al_car(Args), xa_ref_scan_push_case(al_cdr(Args), Rem)), Acc);
                                                    false -> xa_o2_bshad_loop(xa_rev_prepend(Args, Rem), Acc)
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                    end
            end
    end.

%% Matches a 3-arg `(slice s i j)` subexpression only when neither the consumer op nor `slice` is shadowed.
xa_o2_slice_call_sh(Expr, Hn, Shad) ->
    case (al_truthy(xa_o2_shadowed_p(Hn, Shad)) orelse al_truthy(xa_o2_shadowed_p("slice", Shad))) of
        true -> nil;
        false -> xa_o2_slice_call_p(Expr)
    end.

%% Fuses immediate `(consumer (slice s i j))` calls directly into zero-allocation `__xa_str_range_*` /
%% `__xa_map_get_str_range` ops.
xa_o2_simplify_slice_call(Hd, Hn, Args, Argc, Shad) ->
    case ((Argc =:= 1) andalso ((Hn =:= "slice-to-symbol") orelse (Hn =:= "sym"))) of
        true -> Sl = xa_o2_slice_call_sh(al_car(Args), Hn, Shad),
        case (Sl =:= nil orelse Sl =:= []) of
            true -> al_cons(Hd, Args);
            false -> al_cons('__xa_str_range_to_sym', Sl)
        end;
        false -> case ((Argc =:= 1) andalso ((Hn =:= "slice-to-string") orelse (Hn =:= "str"))) of
            true -> Sl_1 = xa_o2_slice_call_sh(al_car(Args), Hn, Shad),
            case (Sl_1 =:= nil orelse Sl_1 =:= []) of
                true -> al_cons(Hd, Args);
                false -> al_cons('__xa_str_range_to_str', Sl_1)
            end;
            false -> case ((Argc =:= 2) andalso ((Hn =:= "map-get") orelse (Hn =:= "get"))) of
                true -> Sl_2 = xa_o2_slice_call_sh(al_nth(1, Args), Hn, Shad),
                case (Sl_2 =:= nil orelse Sl_2 =:= []) of
                    true -> al_cons(Hd, Args);
                    false -> ['__xa_map_get_str_range' | al_cons(al_car(Args), Sl_2)]
                end;
                false -> case ((Argc =:= 2) andalso (Hn =:= "slice-eq")) of
                    true -> Sl1 = xa_o2_slice_call_sh(al_car(Args), Hn, Shad),
                    case (al_null((Sl1 =:= nil orelse Sl1 =:= [])) andalso
                        al_truthy(xa_o2_trapfree_pure_p(al_nth(1, Args), Shad))) of
                        true -> xa_append_fast(al_cons('__xa_str_range_eq', Sl1), [al_nth(1, Args)]);
                        false ->
                            Sl2 = xa_o2_slice_call_sh(al_nth(1, Args), Hn, Shad),
                            case (al_null((Sl2 =:= nil orelse Sl2 =:= [])) andalso al_truthy(xa_o2_const_atom_p(al_car(Args)))) of
                                true -> xa_append_fast(al_cons('__xa_str_range_eq', Sl2), [al_car(Args)]);
                                false -> al_cons(Hd, Args)
                            end
                    end;
                    false -> al_cons(Hd, Args)
                end
            end
        end
    end.

%% Extracts the quoted symbol from a 1-arg `(quote sym)` expression, or nil otherwise.
xa_o2_eq_sym_q(E) ->
    case ((is_list(E) andalso E =/= []) andalso
        is_atom(al_car(E)) andalso
        (al_str(al_car(E)) =:= "quote") andalso
        al_pairp(al_cdr(E)) andalso
        al_null(al_cdr(al_cdr(E))) andalso
        is_atom(al_nth(1, E))) of
        true -> al_nth(1, E);
        false -> nil
    end.

%% Normalizes an `eq`-comparable constant (`nil`, unshadowed `t`, fixnum, or quoted nil/symbol/fixnum) into
%% a tagged key.
xa_o2_const_eq_key(E, Shad) ->
    case (E =:= nil orelse E =:= []) of
        true -> al_cons(nil, 0);
        false -> case ((E =:= true) andalso al_null(xa_sb_has_p("t", Shad))) of
            true -> al_cons(sym, "t");
            false -> case (is_number(E) andalso al_truthy(xa_fixnum_fits(E))) of
                true -> al_cons(fix, E);
                false -> case ((is_list(E) andalso E =/= []) andalso
                    is_atom(al_car(E)) andalso
                    (al_str(al_car(E)) =:= "quote") andalso
                    al_pairp(al_cdr(E)) andalso
                    al_null(al_cdr(al_cdr(E)))) of
                    true -> Qv = al_nth(1, E),
                    case (Qv =:= nil orelse Qv =:= []) of
                        true -> al_cons(nil, 0);
                        false -> case is_atom(Qv) of
                            true -> al_cons(sym, string:lowercase(al_str(Qv)));
                            false -> case (is_number(Qv) andalso al_truthy(xa_fixnum_fits(Qv))) of
                                true -> al_cons(fix, Qv);
                                false -> nil
                            end
                        end
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Constant-folds `(eq k1 k2)` when both operands normalize to constant `eq` keys.
xa_o2_simplify_eq(Hd, Args, Argc, Shad) ->
    case (not (Argc =:= 2)) of
        true -> al_cons(Hd, Args);
        false ->
            K1 = xa_o2_const_eq_key(al_car(Args), Shad),
            case (K1 =:= nil orelse K1 =:= []) of
                true -> al_cons(Hd, Args);
                false ->
                    K2 = xa_o2_const_eq_key(al_nth(1, Args), Shad),
                    case (K2 =:= nil orelse K2 =:= []) of
                        true -> al_cons(Hd, Args);
                        false -> case (K1 =:= K2) of
                            true -> [quote, true];
                            false -> nil
                        end
                    end
            end
    end.

%% Simplifies `and` operands by dropping constant truthy prefixes and truncating at the first constant `nil`.
xa_o2_simplify_and_loop(Xs, Acc, Shad) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [quote, true];
        false ->
            X = al_car(Xs),
            case al_null(al_cdr(Xs)) of
                true -> case (Acc =:= nil orelse Acc =:= []) of
                    true -> X;
                    false -> al_cons('and', lists:reverse(al_cons(X, Acc)))
                end;
                false -> case al_truthy(xa_o2_is_true_lit_p(X, Shad)) of
                    true -> xa_o2_simplify_and_loop(al_cdr(Xs), Acc, Shad);
                    false -> case al_truthy(xa_o2_is_false_lit_p(X)) of
                        true -> case (Acc =:= nil orelse Acc =:= []) of
                            true -> nil;
                            false -> al_cons('and', lists:reverse(al_cons(nil, Acc)))
                        end;
                        false -> xa_o2_simplify_and_loop(al_cdr(Xs), al_cons(X, Acc), Shad)
                    end
                end
            end
    end.

%% Bottom-up `-O2` short-circuit simplifier for `(and ...)`.
xa_o2_simplify_and(Args, Shad) ->
    xa_o2_simplify_and_loop(Args, nil, Shad).

%% Simplifies `or` operands by dropping constant `nil` prefixes and truncating at the first constant truthy literal.
xa_o2_simplify_or_loop(Xs, Acc, Shad) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            X = al_car(Xs),
            case al_null(al_cdr(Xs)) of
                true -> case (Acc =:= nil orelse Acc =:= []) of
                    true -> X;
                    false -> al_cons('or', lists:reverse(al_cons(X, Acc)))
                end;
                false -> case al_truthy(xa_o2_is_false_lit_p(X)) of
                    true -> xa_o2_simplify_or_loop(al_cdr(Xs), Acc, Shad);
                    false -> case al_truthy(xa_o2_is_true_lit_p(X, Shad)) of
                        true -> case (Acc =:= nil orelse Acc =:= []) of
                            true -> X;
                            false -> al_cons('or', lists:reverse(al_cons(X, Acc)))
                        end;
                        false -> xa_o2_simplify_or_loop(al_cdr(Xs), al_cons(X, Acc), Shad)
                    end
                end
            end
    end.

%% Bottom-up `-O2` short-circuit simplifier for `(or ...)`.
xa_o2_simplify_or(Args, Shad) ->
    xa_o2_simplify_or_loop(Args, nil, Shad).

%% Encodes a `case` clause key datum (nil, fixnum, symbol) into the same tagged key space as `xa-o2-const-eq-key`.
xa_o2_case_datum_key(D) ->
    case (D =:= nil orelse D =:= []) of
        true -> al_cons(nil, 0);
        false -> case (is_number(D) andalso al_truthy(xa_fixnum_fits(D))) of
            true -> al_cons(fix, D);
            false -> case is_atom(D) of
                true -> al_cons(sym, string:lowercase(al_str(D)));
                false -> nil
            end
        end
    end.

%% Checks whether a constant scrutinee key matches any datum in a `case` arm's key list (bailing on unanalyzable keys).
xa_o2_case_datums_match(K, Ds) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> [true];
        false ->
            Dk = xa_o2_case_datum_key(al_car(Ds)),
            case (Dk =:= nil orelse Dk =:= []) of
                true -> nil;
                false -> case (K =:= Dk) of
                    true -> al_cons(true, true);
                    false -> xa_o2_case_datums_match(K, al_cdr(Ds))
                end
            end
    end.

%% Resolves a constant `case` scrutinee against clauses in order to select the matching arm or `else`/`t` default.
xa_o2_case_find_loop(K, Cls) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> [true | [nil]];
        false ->
            Cl = al_car(Cls),
            case (al_null((is_list(Cl) andalso Cl =/= [])) orelse al_null(al_pairp(al_cdr(Cl)))) of
                true -> nil;
                false ->
                    Hd = al_car(Cl),
                    Body = al_cdr(Cl),
                    case (is_atom(Hd) andalso ((al_str(Hd) =:= "else") orelse (al_str(Hd) =:= "t"))) of
                        true -> al_cons(true, Body);
                        false ->
                            Ds = case (Hd =:= nil orelse Hd =:= []) of
                                true -> nil;
                                false -> case (is_list(Hd) andalso Hd =/= []) of
                                    true -> Hd;
                                    false -> [Hd]
                                end
                            end,
                            Mr = xa_o2_case_datums_match(K, Ds),
                            case (Mr =:= nil orelse Mr =:= []) of
                                true -> nil;
                                false -> case al_truthy(al_cdr(Mr)) of
                                    true -> al_cons(true, Body);
                                    false -> xa_o2_case_find_loop(K, al_cdr(Cls))
                                end
                            end
                    end
            end
    end.

%% Constant-folds `(case const-key ...)` into the selected clause body when `case` is unshadowed and keys
%% are analyzable.
xa_o2_simplify_case(Hd, Keye, Cls, Shad) ->
    case ((Cls =:= nil orelse Cls =:= []) orelse (not al_null(xa_o2_shadowed_p("case", Shad)))) of
        true -> [Hd | al_cons(Keye, Cls)];
        false ->
            K = xa_o2_const_eq_key(Keye, Shad),
            case (K =:= nil orelse K =:= []) of
                true -> [Hd | al_cons(Keye, Cls)];
                false ->
                    Hit = xa_o2_case_find_loop(K, Cls),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> [Hd | al_cons(Keye, Cls)];
                        false -> xa_mac_mk_progn(al_cdr(Hit))
                    end
            end
    end.

%% Entry point for `-O2` bottom-up call simplification, bypassing non-special calls when the head is shadowed.
xa_o2_simplify_call(Hd, Args, Shad) ->
    Hn = al_str(Hd),
    case (al_null((Hn =:= "if")) andalso
        al_null((Hn =:= "and")) andalso
        al_null((Hn =:= "or")) andalso
        al_truthy(xa_o2_shadowed_p(Hn, Shad))) of
        true -> al_cons(Hd, Args);
        false -> xa_o2_simplify_call_core(Hd, Args, Shad)
    end.

%% Dispatches bottom-up `-O2` simplifications across `if`, `and`, `or`, `eq`, `fx*` folding, SRA, and slice fusion.
xa_o2_simplify_call_core(Hd, Args, Shad) ->
    Hn = al_str(Hd),
    Argc = xa_list_len(Args),
    case (Hn =:= "if") of
        true -> xa_o2_simplify_if(Hd, Args, Argc, Shad);
        false -> case (Hn =:= "and") of
            true -> xa_o2_simplify_and(Args, Shad);
            false -> case (Hn =:= "or") of
                true -> xa_o2_simplify_or(Args, Shad);
                false -> case al_truthy(xa_avl_get(Hn, Shad)) of
                    true -> al_cons(Hd, Args);
                    false -> case (Hn =:= "eq") of
                        true -> xa_o2_simplify_eq(Hd, Args, Argc, Shad);
                        false -> case ((Argc =:= 2) andalso
                            ((Hn =:= "fx+") orelse
                                (Hn =:= "fx-") orelse
                                (Hn =:= "fx*") orelse
                                (Hn =:= "fx<") orelse
                                (Hn =:= "fx>") orelse
                                (Hn =:= "fx<=") orelse
                                (Hn =:= "fx>=") orelse
                                (Hn =:= "fx=") orelse
                                (Hn =:= "fxand") orelse
                                (Hn =:= "fxor") orelse
                                (Hn =:= "fxxor") orelse
                                (Hn =:= "fxshl") orelse
                                (Hn =:= "fxshr"))) of
                            true -> xa_o2_simplify_fx2(Hd, Hn, al_car(Args), al_nth(1, Args), Shad);
                            false -> case ((Hn =:= "car") orelse
                                (Hn =:= "cdr") orelse
                                (Hn =:= "vec-ref") orelse
                                (Hn =:= "at") orelse
                                (Hn =:= "vec-len") orelse
                                (Hn =:= "len") orelse
                                (Hn =:= "__xa_raw_f64_ref") orelse
                                (Hn =:= "__xa_raw_i64_ref")) of
                                true -> xa_o2_simplify_sra(Hd, Hn, Args, Argc, Shad);
                                false -> xa_o2_simplify_slice_call(Hd, Hn, Args, Argc, Shad)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Lowers `(mv-let (v1 ... vn) (values e1 ... en) body...)` with matching arity directly into a plain `let`.
xa_o2_simplify_mvlet(Vars, Prod, Body) ->
    case ((is_list(Prod) andalso Prod =/= []) andalso
        is_atom(al_car(Prod)) andalso
        (al_str(al_car(Prod)) =:= "values")) of
        true ->
            case (xa_list_len(Vars) =:= xa_list_len(al_cdr(Prod))) of
                true -> ['let' | al_cons(xa_air_l_ap_binds(Vars, al_cdr(Prod), nil), Body)];
                false -> ['mv-let' | [Vars | al_cons(Prod, Body)]]
            end;
        false -> ['mv-let' | [Vars | al_cons(Prod, Body)]]
    end.

%% Checks whether any sibling `let` binding other than index `idx` binds `nm` (guarding against
%% duplicate-binder hazards).
xa_o2_let_other_binds_p(Bnds, Idx, Cur, Nm) ->
    case (Nm =:= nil orelse Nm =:= []) of
        true -> nil;
        false -> case (Bnds =:= nil orelse Bnds =:= []) of
            true -> nil;
            false -> case (Cur =:= Idx) of
                true -> xa_o2_let_other_binds_p(al_cdr(Bnds), Idx, (Cur + 1), Nm);
                false -> case (al_str(xa_mac_bnd_var(al_car(Bnds))) =:= Nm) of
                    true -> true;
                    false -> xa_o2_let_other_binds_p(al_cdr(Bnds), Idx, (Cur + 1), Nm)
                end
            end
        end
    end.

%% Builtins (`list`, `vec`, `cons`, `eq`, type predicates) guaranteed never to raise a runtime error
%% regardless of operand values.
xa_o2_trapfree_op_p(Hn, Argc) ->
    case al_truthy(xa_str_in(Hn, "list", "vec")) of
        true -> true;
        false -> case (Argc =:= 1) of
            true -> xa_str_in(
                Hn,
                "null",
                "not",
                "pairp",
                "symbolp",
                "stringp",
                "numberp",
                "vecp",
                "__xa_plain_vec_p",
                "mapp",
                "f64p",
                "slicep",
                "pidp",
                "futurep"
            );
            false -> case (Argc =:= 3) of
                true -> xa_str_in(Hn, "__xa_raw_f64_struct_p", "__xa_raw_i64_struct_p");
                false -> case (Argc =:= 2) of true -> xa_str_in(Hn, "cons", "eq"); false -> nil end
            end
        end
    end.

%% Checks whether an expression is a trap-free pure atom or single-level trap-free builtin call over pure lexical atoms.
xa_o2_trapfree_pure_p(Expr, Lex) ->
    case al_truthy(xa_o2_pure_atom_lex_p(Expr, Lex)) of
        true -> true;
        false -> case ((is_list(Expr) andalso Expr =/= []) andalso is_atom(al_car(Expr))) of
            true -> Hn = al_str(al_car(Expr)),
            Args = al_cdr(Expr),
            case al_null(xa_o2_shadowed_p(Hn, Lex)) of
                true ->
                    case al_truthy(xa_o2_trapfree_op_p(Hn, xa_list_len(Args))) of
                        true ->
                            xa_o2_all_pure_lex_p(Args, Lex);
                        false -> nil
                    end;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Shared user-function purity check (fid > 0, non-nil body, untraced, cmask = 0, no fncaps, not !dyn).
xa_o2_funs_pure_raw_p(Fname, Funs, Fncaps, Globs, Tfn) ->
    case ((Fname =:= nil orelse Fname =:= []) orelse (al_len(Fname) =:= 0)) of
        true -> nil;
        false -> case al_truthy(xa_trace_matches_p(Tfn, Fname)) of
            true -> nil;
            false -> Frec = xa_sb_get_val(Fname, Funs),
            case (Frec =:= nil orelse Frec =:= []) of
                true -> nil;
                false -> case ((al_car(Frec) =< 0) orelse al_null(al_nth(3, Frec))) of
                    true -> nil;
                    false -> Chit = xa_sb_get(Fname, Fncaps),
                    Cspec = case ((Chit =:= nil orelse Chit =:= []) orelse al_null(al_cdr(Chit))) of
                        true -> nil;
                        false -> al_cdr(Chit)
                    end,
                    Dcaps = case (Cspec =:= nil orelse Cspec =:= []) of
                        true -> nil;
                        false -> al_car(Cspec)
                    end,
                    case (not (Dcaps =:= nil orelse Dcaps =:= [])) of
                        true -> nil;
                        false ->
                            Xhit = case (Globs =:= nil orelse Globs =:= []) of
                                true -> nil;
                                false -> xa_sb_get((" ?xf " ++ string:lowercase(Fname)), Globs)
                            end,
                            case (Xhit =:= nil orelse Xhit =:= []) of
                                true -> true;
                                false -> (is_number(al_cdr(Xhit)) andalso (al_cdr(Xhit) =:= 0))
                            end
                    end
                end
            end
        end
    end.

%% Verifies an inferred argument type satisfies a callee parameter type without risking a runtime type trap.
xa_o2_tf_typ_match_p(Arg, Atyp, Pt, Stypes) ->
    case ((Pt =:= nil orelse Pt =:= []) orelse (Pt =:= 0) orelse (Pt =:= "bool")) of
        true -> true;
        false -> case (Atyp =:= Pt) of
            true -> true;
            false -> case ((Pt =:= "vec") andalso
                al_truthy(xa_typ_is_struct_p(Atyp)) andalso
                (not al_null(xa_typ_stypes_rec(Atyp, Stypes)))) of
                true -> true;
                false -> ((Pt =:= "list") andalso ((Atyp =:= "pair") orelse (Arg =:= nil orelse Arg =:= [])))
            end
        end
    end.

%% Checks whether a type denotes a non-generic 1–6 field all-`i64` raw struct (whose fields can hold full
%% 64-bit ints, not just 61-bit fixnums).
xa_o2_raw_i64_struct_p(Tp, Stypes) ->
    case (al_null(is_list(Tp)) orelse
        (Stypes =:= nil orelse Stypes =:= []) orelse
        al_truthy(xa_typ_stypes_generic_p(Tp, Stypes))) of
        true -> nil;
        false ->
            Rec = xa_typ_stypes_rec(Tp, Stypes),
            case ((Rec =:= nil orelse Rec =:= []) orelse (al_car(Rec) < 0)) of
                true -> nil;
                false ->
                    Nf = al_car(Rec),
                    case (Nf >= 1) of
                        true ->
                            case (Nf =< 6) of true -> xa_typ_all_i64_fields_p(al_cdr(Rec)); false -> nil end;
                        false -> nil
                    end
            end
    end.

%% Detects pre-`-O2` generated constructors/updaters of raw-i64 structs whose `i64` parameters may legitimately
%% receive full 64-bit bigints.
xa_o2_raw_i64_ctor_body_p(Fname, Body, Typtbl) ->
    case ((Typtbl =:= nil orelse Typtbl =:= []) orelse (al_len(Fname) =:= 0)) of
        true -> nil;
        false ->
            Ftypes = al_car(Typtbl),
            Stypes = al_car(al_cdr(Typtbl)),
            Fhit = xa_sb_get_val(Fname, Ftypes),
            Rt = case (Fhit =:= nil orelse Fhit =:= []) of
                true -> 0;
                false -> al_cdr(Fhit)
            end,
            case (not al_null(xa_o2_raw_i64_struct_p(Rt, Stypes))) of
                true ->
                    xa_typ_stypes_has_ri64_ctor_p(Fname, Body, Stypes);
                false -> nil
            end
    end.

%% Seeds the strict-61-bit-fixnum environment (`sfenv`) from unmutated `i64` parameters (disabled for
%% raw-i64 struct ctors).
xa_o2_sfenv_init_params(Params, Ptypes, Allowbig, Mset, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            Pn = al_str(al_car(Params)),
            Pt = case (Ptypes =:= nil orelse Ptypes =:= []) of
                true -> 0;
                false -> al_car(Ptypes)
            end,
            Rpt = case (Ptypes =:= nil orelse Ptypes =:= []) of
                true -> nil;
                false -> al_cdr(Ptypes)
            end,
            Ok = ((Allowbig =:= nil orelse Allowbig =:= []) andalso
                al_null(xa_sb_has_p(Pn, Mset)) andalso
                (Pt =:= 1)),
            xa_o2_sfenv_init_params(
                al_cdr(Params),
                Rpt,
                Allowbig,
                Mset,
                xa_avl_put(
                    Pn,
                    case al_truthy(Ok) of
                        true -> true;
                        false -> nil
                    end,
                    Acc
                )
            )
    end.

%% Clears strict-fixnum knowledge for newly bound local variables (`mv-let`) in `sfenv`.
xa_o2_sfenv_shadow(Syms, Sfenv) ->
    case ((Syms =:= nil orelse Syms =:= []) orelse al_null((is_list(Syms) andalso Syms =/= []))) of
        true -> Sfenv;
        false ->
            S = al_car(Syms),
            Nsf = case is_atom(S) of
                true -> xa_avl_put(al_str(S), nil, Sfenv);
                false -> case is_list(S) of
                    true -> xa_avl_put(S, nil, Sfenv);
                    false -> Sfenv
                end
            end,
            xa_o2_sfenv_shadow(al_cdr(Syms), Nsf)
    end.

%% Length builtins guaranteed to return a non-negative 61-bit fixnum whenever their argument has the
%% matching container type.
xa_o2_sf_len_op_p(Hn) ->
    xa_str_in(
        Hn,
        "len",
        "string-length",
        "vec-len",
        "map-len",
        "slice-len",
        "i64-vec-len",
        "f64-vec-len",
        "f32-vec-len",
        "i32-vec-len",
        "u8-vec-len"
    ).

%% Fixnum arithmetic/bitwise ops whose outputs remain strict 61-bit fixnums when all operands are strict fixnums.
xa_o2_sf_fx_op_p(Hn, Argc) ->
    case (Hn =:= "fx-") of
        true -> ((Argc =:= 1) orelse (Argc =:= 2));
        false ->
            case (Argc =:= 2) of
                true ->
                    xa_str_in(Hn, "fx+", "fx*", "fxand", "fxor", "fxxor", "fxshl", "fxshr", "fxmulhi");
                false -> nil
            end
    end.

%% Small-integer element/char-code builtins whose results always fit in a 61-bit tagged fixnum.
xa_o2_sf_small_int_bi_p(Hn, Argc) ->
    case ((Argc =:= 1) andalso (Hn =:= "char-code")) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Argc =:= 2) of
                true ->
                    case xa_word_pure2_p(Hn) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xa_str_in(Hn, "i32-vec-ref", "u8-vec-ref", "char-code-at", "byte")
                    end;
                false -> nil
            end
    end.

%% Collects `cond` branch tails up to an unconditional default (`t`/`else`/`otherwise`) for strict-fixnum proof.
xa_o2_sf_cond_exprs(Cls, Lex, Funs, Globs, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> nil;
        false ->
            Cl = al_car(Cls),
            case (al_null((is_list(Cl) andalso Cl =/= [])) orelse
                al_null(xa_asm_proper_list_p(Cl)) orelse
                al_null(al_pairp(al_cdr(Cl)))) of
                true -> nil;
                false ->
                    Tst = al_car(Cl),
                    Nacc = al_cons(xa_typ_last_expr(al_cdr(Cl)), Acc),
                    case (al_truthy(xa_cond_is_default_p(Tst, xa_avl_get("t", Lex))) orelse
                        al_truthy(xa_o2_tf_cond_kw_p(Tst, Lex, Funs, Globs))) of
                        true -> lists:reverse(Nacc);
                        false -> xa_o2_sf_cond_exprs(al_cdr(Cls), Lex, Funs, Globs, Nacc)
                    end
            end
    end.

%% Explicit-stack analyzer proving an expression is strictly a 61-bit fixnum (never a heap bigint), ensuring
%% `fx*` ops cannot trap.
xa_o2_sf_eval(Expr, Sfenv, Lex, Tenv, Kstk, Sfctx) ->
    case is_number(Expr) of
        true -> xa_o2_sf_cont(xa_fixnum_fits(Expr), Kstk, Sfctx);
        false -> case ((Expr =:= nil orelse Expr =:= []) orelse is_list(Expr) orelse (Expr =:= true)) of
            true -> xa_o2_sf_cont(nil, Kstk, Sfctx);
            false -> case is_atom(Expr) of
                true -> Nm = al_str(Expr),
                Mset = al_nth(3, al_nth(1, Sfctx)),
                xa_o2_sf_cont(
                    case al_null(xa_sb_has_p(Nm, Mset)) of true -> xa_o2_bce_avl_true(Nm, Sfenv); false -> nil end,
                    Kstk,
                    Sfctx
                );
                false -> case (al_null((is_list(Expr) andalso Expr =/= [])) orelse
                    al_null(xa_asm_proper_list_p(Expr)) orelse
                    al_null(is_atom(al_car(Expr)))) of
                    true -> xa_o2_sf_cont(nil, Kstk, Sfctx);
                    false -> Hn = al_str(al_car(Expr)),
                    Args = al_cdr(Expr),
                    Argc = xa_list_len(Args),
                    case (Hn =:= "quote") of
                        true -> xa_o2_sf_cont(
                            case (Argc =:= 1) of
                                true ->
                                    case is_number(al_car(Args)) of true -> xa_fixnum_fits(al_car(Args)); false -> nil end;
                                false -> nil
                            end,
                            Kstk,
                            Sfctx
                        );
                        false -> case ((Hn =:= "progn") orelse (Hn =:= "with-arena")) of
                            true -> case (Args =:= nil orelse Args =:= []) of
                                true -> xa_o2_sf_cont(nil, Kstk, Sfctx);
                                false -> xa_o2_sf_eval(xa_typ_last_expr(Args), Sfenv, Lex, Tenv, Kstk, Sfctx)
                            end;
                            false -> case (Hn =:= "__xa_uniq") of
                                true -> case al_pairp(al_cdr(Args)) of
                                    true -> xa_o2_sf_eval(al_nth(1, Args), Sfenv, Lex, Tenv, Kstk, Sfctx);
                                    false -> xa_o2_sf_cont(nil, Kstk, Sfctx)
                                end;
                                false -> case (Hn =:= "if") of
                                    true -> case (Argc =:= 3) of
                                        true ->
                                            xa_o2_sf_eval(
                                                al_nth(1, Args),
                                                Sfenv,
                                                Lex,
                                                Tenv,
                                                al_cons([0, [al_nth(2, Args)], Sfenv, Lex, Tenv], Kstk),
                                                Sfctx
                                            );
                                        false -> xa_o2_sf_cont(nil, Kstk, Sfctx)
                                    end;
                                    false -> case (Hn =:= "cond") of
                                        true -> Tstate = al_nth(1, Sfctx),
                                        Es = xa_o2_sf_cond_exprs(Args, Lex, al_nth(5, Tstate), al_nth(2, Sfctx), nil),
                                        case (Es =:= nil orelse Es =:= []) of
                                            true -> xa_o2_sf_cont(nil, Kstk, Sfctx);
                                            false -> xa_o2_sf_eval(al_car(Es), Sfenv, Lex, Tenv, al_cons([0, al_cdr(Es), Sfenv, Lex, Tenv], Kstk), Sfctx)
                                        end;
                                        false -> case (Hn =:= "case") of
                                            true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                true -> xa_o2_sf_cont(nil, Kstk, Sfctx);
                                                false ->
                                                    Es_1 = xa_typ_case_exprs(al_cdr(Args), nil, nil),
                                                    case (Es_1 =:= nil orelse Es_1 =:= []) of
                                                        true -> xa_o2_sf_cont(nil, Kstk, Sfctx);
                                                        false ->
                                                            xa_o2_sf_eval(
                                                                al_car(Es_1),
                                                                Sfenv,
                                                                Lex,
                                                                Tenv,
                                                                al_cons([0, al_cdr(Es_1), Sfenv, Lex, Tenv], Kstk),
                                                                Sfctx
                                                            )
                                                    end
                                            end;
                                            false -> case (Hn =:= "let") of
                                                true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                    al_null(al_pairp(al_cdr(Args))) orelse
                                                    al_null(xa_o2_sc_let_bnds_ok_p(al_car(Args)))) of
                                                    true -> xa_o2_sf_cont(nil, Kstk, Sfctx);
                                                    false ->
                                                        Bnds = al_car(Args),
                                                        Lastb = xa_typ_last_expr(al_cdr(Args)),
                                                        case (Bnds =:= nil orelse Bnds =:= []) of
                                                            true -> xa_o2_sf_eval(Lastb, Sfenv, Lex, Tenv, Kstk, Sfctx);
                                                            false ->
                                                                B0 = al_car(Bnds),
                                                                V0 = al_str(xa_mac_bnd_var(B0)),
                                                                Rhs0 = al_nth(1, B0),
                                                                xa_o2_sf_eval(
                                                                    Rhs0,
                                                                    Sfenv,
                                                                    Lex,
                                                                    Tenv,
                                                                    al_cons([1, V0, Rhs0, al_cdr(Bnds), Bnds, Lastb, Sfenv, Lex, Tenv, Sfenv, Lex, Tenv], Kstk),
                                                                    Sfctx
                                                                )
                                                        end
                                                end;
                                                false -> case (Hn =:= "let*") of
                                                    true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                        al_null(al_pairp(al_cdr(Args))) orelse
                                                        al_null(xa_o2_sc_let_bnds_ok_p(al_car(Args)))) of
                                                        true -> xa_o2_sf_cont(nil, Kstk, Sfctx);
                                                        false ->
                                                            Bnds_1 = al_car(Args),
                                                            Lastb_1 = xa_typ_last_expr(al_cdr(Args)),
                                                            case (Bnds_1 =:= nil orelse Bnds_1 =:= []) of
                                                                true -> xa_o2_sf_eval(Lastb_1, Sfenv, Lex, Tenv, Kstk, Sfctx);
                                                                false ->
                                                                    B0_1 = al_car(Bnds_1),
                                                                    V0_1 = al_str(xa_mac_bnd_var(B0_1)),
                                                                    Rhs0_1 = al_nth(1, B0_1),
                                                                    xa_o2_sf_eval(
                                                                        Rhs0_1,
                                                                        Sfenv,
                                                                        Lex,
                                                                        Tenv,
                                                                        al_cons([2, V0_1, Rhs0_1, al_cdr(Bnds_1), Lastb_1, Sfenv, Lex, Tenv], Kstk),
                                                                        Sfctx
                                                                    )
                                                            end
                                                    end;
                                                    false -> case (Hn =:= "mv-let") of
                                                        true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                            al_null(al_pairp(al_cdr(Args))) orelse
                                                            al_null(al_pairp(al_cdr(al_cdr(Args)))) orelse
                                                            al_null(xa_asm_proper_list_p(al_car(Args))) orelse
                                                            al_null(xa_o2_sc_all_syms_p(al_car(Args)))) of
                                                            true -> xa_o2_sf_cont(nil, Kstk, Sfctx);
                                                            false ->
                                                                Vars = al_car(Args),
                                                                Nsf = xa_o2_sfenv_shadow(Vars, Sfenv),
                                                                Nlex = xa_sym_set_add_list(Vars, Lex),
                                                                Ntenv = xa_typ_env_shadow(Vars, Tenv),
                                                                xa_o2_sf_eval(xa_typ_last_expr(al_cdr(al_cdr(Args))), Nsf, Nlex, Ntenv, Kstk, Sfctx)
                                                        end;
                                                        false -> case ((Hn =:= "or") orelse
                                                            (al_truthy(xa_o2_sf_fx_op_p(Hn, Argc)) andalso
                                                                al_null(xa_sb_has_p(Hn, Lex)) andalso
                                                                al_null(xa_sb_has_p(Hn, al_nth(5, al_nth(1, Sfctx)))))) of
                                                            true -> case (Args =:= nil orelse Args =:= []) of
                                                                true -> xa_o2_sf_cont(nil, Kstk, Sfctx);
                                                                false ->
                                                                    xa_o2_sf_eval(
                                                                        al_car(Args),
                                                                        Sfenv,
                                                                        Lex,
                                                                        Tenv,
                                                                        al_cons([0, al_cdr(Args), Sfenv, Lex, Tenv], Kstk),
                                                                        Sfctx
                                                                    )
                                                            end;
                                                            false -> case (al_truthy(xa_o2_special_head_p(Hn)) orelse (not al_null(xa_sb_has_p(Hn, Lex)))) of
                                                                true -> xa_o2_sf_cont(nil, Kstk, Sfctx);
                                                                false -> Totalset = al_nth(0, Sfctx),
                                                                Tstate_1 = al_nth(1, Sfctx),
                                                                Funs = al_nth(5, Tstate_1),
                                                                Frec = xa_sb_get_val(Hn, Funs),
                                                                case (not (Frec =:= nil orelse Frec =:= [])) of
                                                                    true -> Ftypes = al_nth(1, Tstate_1),
                                                                    Fthit = xa_sb_get_val(Hn, Ftypes),
                                                                    Okfn = case (not (Totalset =:= nil orelse Totalset =:= [])) of
                                                                        true ->
                                                                            case (not (Hn =:= al_car(Tstate_1))) of
                                                                                true ->
                                                                                    case al_truthy(xa_sb_has_p(Hn, Totalset)) of
                                                                                        true ->
                                                                                            ((Argc =:= al_nth(1, Frec)) andalso
                                                                                                (not (Fthit =:= nil orelse Fthit =:= [])) andalso
                                                                                                (al_cdr(Fthit) =:= 1));
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end,
                                                                    xa_o2_sf_cont(Okfn, Kstk, Sfctx);
                                                                    false -> case al_truthy(xa_o2_shadowed_p(Hn, Lex)) of
                                                                        true -> xa_o2_sf_cont(nil, Kstk, Sfctx);
                                                                        false -> case ((Argc =:= 1) andalso al_truthy(xa_o2_sf_len_op_p(Hn))) of
                                                                            true -> xa_o2_sf_cont(xa_o2_tf_len_typ_p(Hn, xa_typ_infer_val(al_car(Args), Tenv, Tstate_1)), Kstk, Sfctx);
                                                                            false -> xa_o2_sf_cont(xa_o2_sf_small_int_bi_p(Hn, Argc), Kstk, Sfctx)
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

%% Continuation handler for `xa-o2-sf-eval` conjoining branch fixnum proofs and tracking `let`/`let*` bindings.
xa_o2_sf_cont(Val, Kstk, Sfctx) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 0) of
                true ->
                    case (Val =:= nil orelse Val =:= []) of
                        true -> xa_o2_sf_cont(nil, Rem, Sfctx);
                        false ->
                            Todo = al_nth(1, Fr),
                            case (Todo =:= nil orelse Todo =:= []) of
                                true -> xa_o2_sf_cont(true, Rem, Sfctx);
                                false ->
                                    xa_o2_sf_eval(
                                        al_car(Todo),
                                        al_nth(2, Fr),
                                        al_nth(3, Fr),
                                        al_nth(4, Fr),
                                        al_cons([0, al_cdr(Todo), al_nth(2, Fr), al_nth(3, Fr), al_nth(4, Fr)], Rem),
                                        Sfctx
                                    )
                            end
                    end;
                false ->
                    Tstate = al_nth(1, Sfctx),
                    Mset = al_nth(3, Tstate),
                    case (Kind =:= 1) of
                        true ->
                            Vn = al_nth(1, Fr),
                            Rhs = al_nth(2, Fr),
                            Btodo = al_nth(3, Fr),
                            Allb = al_nth(4, Fr),
                            Lastb = al_nth(5, Fr),
                            Osf = al_nth(6, Fr),
                            Olex = al_nth(7, Fr),
                            Otenv = al_nth(8, Fr),
                            Dupp = (xa_o2_bce_count_bnd(Allb, Vn, 0) > 1),
                            Ismut = (not al_null(xa_sb_has_p(Vn, Mset))),
                            Nsf = xa_avl_put(
                                Vn,
                                case ((Dupp =:= nil orelse Dupp =:= []) andalso
                                    (Ismut =:= nil orelse Ismut =:= []) andalso
                                    al_truthy(Val)) of
                                    true -> true;
                                    false -> nil
                                end,
                                al_nth(9, Fr)
                            ),
                            Nlex = xa_avl_put(Vn, true, al_nth(10, Fr)),
                            Ntenv = xa_avl_put(
                                Vn,
                                case al_truthy(Ismut) of
                                    true -> 0;
                                    false -> xa_typ_infer_val(Rhs, Otenv, Tstate)
                                end,
                                al_nth(11, Fr)
                            ),
                            case (Btodo =:= nil orelse Btodo =:= []) of
                                true -> xa_o2_sf_eval(Lastb, Nsf, Nlex, Ntenv, Rem, Sfctx);
                                false ->
                                    Bn = al_car(Btodo),
                                    Nvn = al_str(xa_mac_bnd_var(Bn)),
                                    Nrhs = al_nth(1, Bn),
                                    xa_o2_sf_eval(
                                        Nrhs,
                                        Osf,
                                        Olex,
                                        Otenv,
                                        al_cons([1, Nvn, Nrhs, al_cdr(Btodo), Allb, Lastb, Osf, Olex, Otenv, Nsf, Nlex, Ntenv], Rem),
                                        Sfctx
                                    )
                            end;
                        false ->
                            Vn_1 = al_nth(1, Fr),
                            Rhs_1 = al_nth(2, Fr),
                            Btodo_1 = al_nth(3, Fr),
                            Lastb_1 = al_nth(4, Fr),
                            Ismut_1 = (not al_null(xa_sb_has_p(Vn_1, Mset))),
                            Nsf_1 = xa_avl_put(
                                Vn_1,
                                case ((Ismut_1 =:= nil orelse Ismut_1 =:= []) andalso al_truthy(Val)) of
                                    true -> true;
                                    false -> nil
                                end,
                                al_nth(5, Fr)
                            ),
                            Nlex_1 = xa_avl_put(Vn_1, true, al_nth(6, Fr)),
                            Ntenv_1 = xa_avl_put(
                                Vn_1,
                                case al_truthy(Ismut_1) of
                                    true -> 0;
                                    false -> xa_typ_infer_val(Rhs_1, al_nth(7, Fr), Tstate)
                                end,
                                al_nth(7, Fr)
                            ),
                            case (Btodo_1 =:= nil orelse Btodo_1 =:= []) of
                                true -> xa_o2_sf_eval(Lastb_1, Nsf_1, Nlex_1, Ntenv_1, Rem, Sfctx);
                                false ->
                                    Bn_1 = al_car(Btodo_1),
                                    Nvn_1 = al_str(xa_mac_bnd_var(Bn_1)),
                                    Nrhs_1 = al_nth(1, Bn_1),
                                    xa_o2_sf_eval(
                                        Nrhs_1,
                                        Nsf_1,
                                        Nlex_1,
                                        Ntenv_1,
                                        al_cons([2, Nvn_1, Nrhs_1, al_cdr(Btodo_1), Lastb_1, Nsf_1, Nlex_1, Ntenv_1], Rem),
                                        Sfctx
                                    )
                            end
                    end
            end
    end.

%% Entry point proving an expression evaluates to a strict 61-bit tagged fixnum under `sfenv`/`tenv`/`totalset`.
xa_o2_strict_fixnum_p(Expr, Sfenv, Lex, Tenv, Tstate, Totalset, Globs) ->
    xa_o2_sf_eval(Expr, Sfenv, Lex, Tenv, nil, [Totalset, Tstate, Globs]).

%% Verifies every call argument satisfies a total callee's parameter types (requiring strict 61-bit fixnum
%% for `i64` params).
xa_o2_tf_args_match_p(Args, Ptypes, Sfenv, Lex, Tenv, Tstate, Totalset, Globs) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false ->
            Pt = case (Ptypes =:= nil orelse Ptypes =:= []) of
                true -> 0;
                false -> al_car(Ptypes)
            end,
            Rpt = case (Ptypes =:= nil orelse Ptypes =:= []) of
                true -> nil;
                false -> al_cdr(Ptypes)
            end,
            A0 = al_car(Args),
            Ok = case ((Pt =:= nil orelse Pt =:= []) orelse (Pt =:= 0) orelse (Pt =:= "bool")) of
                true -> true;
                false -> case (Pt =:= 1) of
                    true -> xa_o2_strict_fixnum_p(A0, Sfenv, Lex, Tenv, Tstate, Totalset, Globs);
                    false -> xa_o2_tf_typ_match_p(A0, xa_typ_infer_val(A0, Tenv, Tstate), Pt, al_nth(2, Tstate))
                end
            end,
            case al_truthy(Ok) of
                true -> xa_o2_tf_args_match_p(al_cdr(Args), Rpt, Sfenv, Lex, Tenv, Tstate, Totalset, Globs);
                false -> nil
            end
    end.

%% Fixnum arithmetic, comparison, and bitwise ops that are trap-free when every operand is proven a strict
%% 61-bit fixnum.
xa_o2_tf_fx_op_p(Hn, Argc) ->
    case (Hn =:= "fx-") of
        true -> ((Argc =:= 1) orelse (Argc =:= 2));
        false ->
            case (Argc =:= 2) of
                true ->
                    xa_str_in(
                        Hn,
                        "fx+",
                        "fx*",
                        "fx<",
                        "fx>",
                        "fx<=",
                        "fx>=",
                        "fx=",
                        "fxand",
                        "fxor",
                        "fxxor",
                        "fxshl",
                        "fxshr",
                        "fxmulhi"
                    );
                false -> nil
            end
    end.

%% Matches each `*-len`/`len` builtin to the container types for which it is guaranteed never to raise a type error.
xa_o2_tf_len_typ_p(Hn, Ty) ->
    xa_str_case(
        Hn,
        ("len")(xa_str_in(Ty, "str", "vec", "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec", "map", "slice")),
        ("string-length")((Ty =:= "str")),
        ("vec-len")((Ty =:= "vec")),
        ("map-len")((Ty =:= "map")),
        ("slice-len")((Ty =:= "slice")),
        ("i64-vec-len")((Ty =:= "i64-vec")),
        ("f64-vec-len")((Ty =:= "f64-vec")),
        ("f32-vec-len")((Ty =:= "f32-vec")),
        ("i32-vec-len")((Ty =:= "i32-vec")),
        t(((Hn =:= "u8-vec-len") andalso (Ty =:= "u8-vec")))
    ).

%% Structural equal may raise when it exceeds the comparison depth limit.
%% Checks whether a builtin call is statically trap-free given its argument types and strict-fixnum proofs
%% (excluding `equal`).
xa_o2_tf_safe_bi_p(Hn, Args, Argc, Sfenv, Lex, Tenv, Tstate, Totalset, Globs) ->
    case al_truthy(xa_o2_trapfree_op_p(Hn, Argc)) of
        true -> true;
        false -> case ((Argc =:= 1) andalso
            al_truthy(xa_str_in(Hn, "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp", "functionp"))) of
            true -> true;
            false -> case ((Argc =:= 1) andalso
                al_truthy(xa_o2_tf_len_typ_p(Hn, xa_typ_infer_val(al_car(Args), Tenv, Tstate)))) of
                true -> true;
                false -> case al_truthy(xa_o2_tf_fx_op_p(Hn, Argc)) of
                    true -> xa_o2_tf_all_fixnum_p(Args, Sfenv, Lex, Tenv, Tstate, Totalset, Globs);
                    false -> nil
                end
            end
        end
    end.

%% Verifies every argument in a list is proven a strict 61-bit fixnum via `xa-o2-strict-fixnum-p`.
xa_o2_tf_all_fixnum_p(Args, Sfenv, Lex, Tenv, Tstate, Totalset, Globs) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false -> case al_truthy(xa_o2_strict_fixnum_p(al_car(Args), Sfenv, Lex, Tenv, Tstate, Totalset, Globs)) of
            true -> xa_o2_tf_all_fixnum_p(al_cdr(Args), Sfenv, Lex, Tenv, Tstate, Totalset, Globs);
            false -> nil
        end
    end.

%% Recognizes unshadowed `else`/`otherwise` default-clause keywords in `cond` during totality analysis.
xa_o2_tf_cond_kw_p(Tst, Lex, Funs, Globs) ->
    case is_atom(Tst) of
        true ->
            begin
                Nm = al_str(Tst),
                (((Nm =:= "else") orelse (Nm =:= "otherwise")) andalso
                    al_null(xa_sb_has_p(Nm, Lex)) andalso
                    al_null(xa_sb_has_p(Nm, Funs)) andalso
                    al_null(xa_sb_has_p(string:lowercase(Nm), Globs)))
            end;
        false -> nil
    end.

%% Pushes expressions paired with `(lex tenv sfenv)` onto the trap-free/totality analysis stack.
xa_o2_tf_push_xs(Xs, Lex, Tenv, Sfenv, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> xa_o2_tf_push_xs(al_cdr(Xs), Lex, Tenv, Sfenv, al_cons([al_car(Xs), Lex, Tenv, Sfenv], Stk))
    end.

%% Validates and pushes all `cond` test and body expressions onto the trap-free analysis stack.
xa_o2_tf_push_cond(Cls, Lex, Tenv, Sfenv, Funs, Globs, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, Stk);
        false ->
            Cl = al_car(Cls),
            case (al_null((is_list(Cl) andalso Cl =/= [])) orelse al_null(xa_asm_proper_list_p(Cl))) of
                true -> nil;
                false ->
                    S1 = case al_truthy(xa_o2_tf_cond_kw_p(al_car(Cl), Lex, Funs, Globs)) of
                        true -> xa_o2_tf_push_xs(al_cdr(Cl), Lex, Tenv, Sfenv, Stk);
                        false -> xa_o2_tf_push_xs(Cl, Lex, Tenv, Sfenv, Stk)
                    end,
                    xa_o2_tf_push_cond(al_cdr(Cls), Lex, Tenv, Sfenv, Funs, Globs, S1)
            end
    end.

%% Validates and pushes all `case` clause bodies onto the trap-free analysis stack.
xa_o2_tf_push_case(Cls, Lex, Tenv, Sfenv, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, Stk);
        false ->
            Cl = al_car(Cls),
            case (al_null((is_list(Cl) andalso Cl =/= [])) orelse al_null(xa_asm_proper_list_p(Cl))) of
                true -> nil;
                false ->
                    xa_o2_tf_push_case(
                        al_cdr(Cls),
                        Lex,
                        Tenv,
                        Sfenv,
                        xa_o2_tf_push_xs(al_cdr(Cl), Lex, Tenv, Sfenv, Stk)
                    )
            end
    end.

%% Extends `(lex tenv sfenv)` across `let` bindings and queues initializers for trap-free verification.
xa_o2_tf_bind_let(Bnds, Allb, Olex, Otenv, Osf, Nlex, Ntenv, Nsf, Tstate, Mset, Totalset, Globs, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> [true, Nlex, Ntenv, Nsf, Stk];
        false ->
            B0 = al_car(Bnds),
            case (al_null((is_list(B0) andalso B0 =/= [])) orelse
                al_null(xa_asm_proper_list_p(B0)) orelse
                al_null(al_pairp(al_cdr(B0))) orelse
                (not al_null(al_cdr(al_cdr(B0)))) orelse
                al_null(is_atom(xa_mac_bnd_var(B0)))) of
                true -> nil;
                false ->
                    Vn = al_str(xa_mac_bnd_var(B0)),
                    Rhs = al_nth(1, B0),
                    Ismut = (not al_null(xa_sb_has_p(Vn, Mset))),
                    Isdup = (xa_o2_bce_count_bnd(Allb, Vn, 0) > 1),
                    Vt = case al_truthy(Ismut) of
                        true -> 0;
                        false -> xa_typ_infer_val(Rhs, Otenv, Tstate)
                    end,
                    Vsf = case (al_truthy(Ismut) orelse al_truthy(Isdup)) of
                        true -> nil;
                        false -> xa_o2_strict_fixnum_p(Rhs, Osf, Olex, Otenv, Tstate, Totalset, Globs)
                    end,
                    xa_o2_tf_bind_let(
                        al_cdr(Bnds),
                        Allb,
                        Olex,
                        Otenv,
                        Osf,
                        xa_avl_put(Vn, true, Nlex),
                        xa_avl_put(Vn, Vt, Ntenv),
                        xa_avl_put(
                            Vn,
                            case al_truthy(Vsf) of
                                true -> true;
                                false -> nil
                            end,
                            Nsf
                        ),
                        Tstate,
                        Mset,
                        Totalset,
                        Globs,
                        al_cons([Rhs, Olex, Otenv, Osf], Stk)
                    )
            end
    end.

%% Sequentially extends `(lex tenv sfenv)` across `let*` bindings and queues initializers and body for
%% trap-free verification.
xa_o2_tf_push_letstar(Bnds, Body, Lex, Tenv, Sfenv, Tstate, Mset, Totalset, Globs, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> al_cons(true, xa_o2_tf_push_xs(Body, Lex, Tenv, Sfenv, Stk));
        false ->
            B0 = al_car(Bnds),
            case (al_null((is_list(B0) andalso B0 =/= [])) orelse
                al_null(xa_asm_proper_list_p(B0)) orelse
                al_null(al_pairp(al_cdr(B0))) orelse
                (not al_null(al_cdr(al_cdr(B0)))) orelse
                al_null(is_atom(xa_mac_bnd_var(B0)))) of
                true -> nil;
                false ->
                    Vn = al_str(xa_mac_bnd_var(B0)),
                    Rhs = al_nth(1, B0),
                    Ismut = (not al_null(xa_sb_has_p(Vn, Mset))),
                    Vt = case al_truthy(Ismut) of
                        true -> 0;
                        false -> xa_typ_infer_val(Rhs, Tenv, Tstate)
                    end,
                    Vsf = case al_truthy(Ismut) of
                        true -> nil;
                        false -> xa_o2_strict_fixnum_p(Rhs, Sfenv, Lex, Tenv, Tstate, Totalset, Globs)
                    end,
                    xa_o2_tf_push_letstar(
                        al_cdr(Bnds),
                        Body,
                        xa_avl_put(Vn, true, Lex),
                        xa_avl_put(Vn, Vt, Tenv),
                        xa_avl_put(
                            Vn,
                            case al_truthy(Vsf) of
                                true -> true;
                                false -> nil
                            end,
                            Sfenv
                        ),
                        Tstate,
                        Mset,
                        Totalset,
                        Globs,
                        al_cons([Rhs, Lex, Tenv, Sfenv], Stk)
                    )
            end
    end.

%% Explicit-stack totality/trap-free verifier proving an expression cannot raise runtime errors or perform side effects.
xa_o2_tf_loop(Stk, Totalset, Tstate, Funs, Ftypes, Stypes, Globs, Mset) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_nth(0, Top),
            Lex = al_nth(1, Top),
            Tenv = al_nth(2, Top),
            Sfenv = al_nth(3, Top),
            case ((Expr =:= nil orelse Expr =:= []) orelse
                is_number(Expr) orelse
                is_list(Expr) orelse
                (Expr =:= true)) of
                true -> xa_o2_tf_loop(Rem, Totalset, Tstate, Funs, Ftypes, Stypes, Globs, Mset);
                false -> case is_atom(Expr) of
                    true -> Nm = al_str(Expr),
                    case ((Nm =:= "t") orelse (Nm =:= "nil") orelse (not al_null(xa_sb_has_p(Nm, Lex)))) of
                        true -> xa_o2_tf_loop(Rem, Totalset, Tstate, Funs, Ftypes, Stypes, Globs, Mset);
                        false -> nil
                    end;
                    false -> case (al_null((is_list(Expr) andalso Expr =/= [])) orelse
                        al_null(xa_asm_proper_list_p(Expr)) orelse
                        al_null(is_atom(al_car(Expr)))) of
                        true -> nil;
                        false -> Hn = al_str(al_car(Expr)),
                        Args = al_cdr(Expr),
                        case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                            true -> case ((Hn =:= "quote") andalso
                                (al_null((is_list(Args) andalso Args =/= [])) orelse (not al_null(al_cdr(Args))))) of
                                true -> nil;
                                false -> xa_o2_tf_loop(Rem, Totalset, Tstate, Funs, Ftypes, Stypes, Globs, Mset)
                            end;
                            false -> case ((Hn =:= "progn") orelse (Hn =:= "and") orelse (Hn =:= "or") orelse (Hn =:= "values")) of
                                true -> xa_o2_tf_loop(
                                    xa_o2_tf_push_xs(Args, Lex, Tenv, Sfenv, Rem),
                                    Totalset,
                                    Tstate,
                                    Funs,
                                    Ftypes,
                                    Stypes,
                                    Globs,
                                    Mset
                                );
                                false -> case (Hn =:= "if") of
                                    true -> Argc = xa_list_len(Args),
                                    case ((Argc < 2) orelse (Argc > 3)) of
                                        true -> nil;
                                        false ->
                                            xa_o2_tf_loop(
                                                xa_o2_tf_push_xs(Args, Lex, Tenv, Sfenv, Rem),
                                                Totalset,
                                                Tstate,
                                                Funs,
                                                Ftypes,
                                                Stypes,
                                                Globs,
                                                Mset
                                            )
                                    end;
                                    false -> case (Hn =:= "cond") of
                                        true -> Cr = xa_o2_tf_push_cond(Args, Lex, Tenv, Sfenv, Funs, Globs, Rem),
                                        case (Cr =:= nil orelse Cr =:= []) of
                                            true -> nil;
                                            false -> xa_o2_tf_loop(al_cdr(Cr), Totalset, Tstate, Funs, Ftypes, Stypes, Globs, Mset)
                                        end;
                                        false -> case (Hn =:= "case") of
                                            true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                                true -> nil;
                                                false ->
                                                    Cr_1 = xa_o2_tf_push_case(al_cdr(Args), Lex, Tenv, Sfenv, al_cons([al_car(Args), Lex, Tenv, Sfenv], Rem)),
                                                    case (Cr_1 =:= nil orelse Cr_1 =:= []) of
                                                        true -> nil;
                                                        false -> xa_o2_tf_loop(al_cdr(Cr_1), Totalset, Tstate, Funs, Ftypes, Stypes, Globs, Mset)
                                                    end
                                            end;
                                            false -> case (Hn =:= "let") of
                                                true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                    al_null(xa_asm_proper_list_p(al_car(Args)))) of
                                                    true -> nil;
                                                    false ->
                                                        Lr = xa_o2_tf_bind_let(
                                                            al_car(Args),
                                                            al_car(Args),
                                                            Lex,
                                                            Tenv,
                                                            Sfenv,
                                                            Lex,
                                                            Tenv,
                                                            Sfenv,
                                                            Tstate,
                                                            Mset,
                                                            Totalset,
                                                            Globs,
                                                            Rem
                                                        ),
                                                        case (Lr =:= nil orelse Lr =:= []) of
                                                            true -> nil;
                                                            false ->
                                                                xa_o2_tf_loop(
                                                                    xa_o2_tf_push_xs(al_cdr(Args), al_nth(1, Lr), al_nth(2, Lr), al_nth(3, Lr), al_nth(4, Lr)),
                                                                    Totalset,
                                                                    Tstate,
                                                                    Funs,
                                                                    Ftypes,
                                                                    Stypes,
                                                                    Globs,
                                                                    Mset
                                                                )
                                                        end
                                                end;
                                                false -> case (Hn =:= "let*") of
                                                    true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                        al_null(xa_asm_proper_list_p(al_car(Args)))) of
                                                        true -> nil;
                                                        false ->
                                                            Lr_1 = xa_o2_tf_push_letstar(
                                                                al_car(Args),
                                                                al_cdr(Args),
                                                                Lex,
                                                                Tenv,
                                                                Sfenv,
                                                                Tstate,
                                                                Mset,
                                                                Totalset,
                                                                Globs,
                                                                Rem
                                                            ),
                                                            case (Lr_1 =:= nil orelse Lr_1 =:= []) of
                                                                true -> nil;
                                                                false -> xa_o2_tf_loop(al_cdr(Lr_1), Totalset, Tstate, Funs, Ftypes, Stypes, Globs, Mset)
                                                            end
                                                    end;
                                                    false -> case (Hn =:= "mv-let") of
                                                        true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                            al_null(al_pairp(al_cdr(Args))) orelse
                                                            al_null(xa_asm_proper_list_p(al_car(Args))) orelse
                                                            al_null(xa_o2_sc_all_syms_p(al_car(Args)))) of
                                                            true -> nil;
                                                            false ->
                                                                Vars = al_car(Args),
                                                                Nlex = xa_sym_set_add_list(Vars, Lex),
                                                                Ntenv = xa_typ_env_shadow(Vars, Tenv),
                                                                Nsf = xa_o2_sfenv_shadow(Vars, Sfenv),
                                                                xa_o2_tf_loop(
                                                                    al_cons([al_nth(1, Args), Lex, Tenv, Sfenv], xa_o2_tf_push_xs(al_cdr(al_cdr(Args)), Nlex, Ntenv, Nsf, Rem)),
                                                                    Totalset,
                                                                    Tstate,
                                                                    Funs,
                                                                    Ftypes,
                                                                    Stypes,
                                                                    Globs,
                                                                    Mset
                                                                )
                                                        end;
                                                        false -> case ((Hn =:= "lambda") orelse
                                                            (Hn =:= "funcall") orelse
                                                            (Hn =:= "apply") orelse
                                                            (Hn =:= "catch-return") orelse
                                                            (Hn =:= "return-val") orelse
                                                            (Hn =:= "with-arena") orelse
                                                            (Hn =:= "__xa_while") orelse
                                                            (Hn =:= "__xa_setq") orelse
                                                            (Hn =:= "__xa_uniq") orelse
                                                            al_truthy(xa_internal_op_name_p(Hn))) of
                                                            true -> nil;
                                                            false -> case (not al_null(xa_sb_has_p(Hn, Lex))) of
                                                                true -> nil;
                                                                false -> Frec = xa_sb_get_val(Hn, Funs),
                                                                Argc_1 = xa_list_len(Args),
                                                                case (not (Frec =:= nil orelse Frec =:= [])) of
                                                                    true -> case ((Totalset =:= nil orelse Totalset =:= []) orelse
                                                                        (Hn =:= al_car(Tstate)) orelse
                                                                        al_null(xa_sb_has_p(Hn, Totalset)) orelse
                                                                        (not (Argc_1 =:= al_nth(1, Frec)))) of
                                                                        true -> nil;
                                                                        false ->
                                                                            Fthit = xa_sb_get_val(Hn, Ftypes),
                                                                            Ptypes = case (Fthit =:= nil orelse Fthit =:= []) of
                                                                                true -> nil;
                                                                                false -> al_car(Fthit)
                                                                            end,
                                                                            case al_truthy(xa_o2_tf_args_match_p(Args, Ptypes, Sfenv, Lex, Tenv, Tstate, Totalset, Globs)) of
                                                                                true ->
                                                                                    xa_o2_tf_loop(
                                                                                        xa_o2_tf_push_xs(Args, Lex, Tenv, Sfenv, Rem),
                                                                                        Totalset,
                                                                                        Tstate,
                                                                                        Funs,
                                                                                        Ftypes,
                                                                                        Stypes,
                                                                                        Globs,
                                                                                        Mset
                                                                                    );
                                                                                false -> nil
                                                                            end
                                                                    end;
                                                                    false -> case (al_null(xa_o2_shadowed_p(Hn, Lex)) andalso
                                                                        al_truthy(xa_o2_tf_safe_bi_p(Hn, Args, Argc_1, Sfenv, Lex, Tenv, Tstate, Totalset, Globs))) of
                                                                        true -> xa_o2_tf_loop(
                                                                            xa_o2_tf_push_xs(Args, Lex, Tenv, Sfenv, Rem),
                                                                            Totalset,
                                                                            Tstate,
                                                                            Funs,
                                                                            Ftypes,
                                                                            Stypes,
                                                                            Globs,
                                                                            Mset
                                                                        );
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

%% Entry point testing whether an expression is provably pure and trap-free (enabling DCE and CSE/LICM hoisting).
xa_o2_tf_pure_in_p(Expr, Lex, Tenv, Sfenv, Mset, Ctxinfo) ->
    case (Ctxinfo =:= nil orelse Ctxinfo =:= []) of
        true -> xa_o2_trapfree_pure_p(Expr, Lex);
        false ->
            Curfn = al_nth(0, Ctxinfo),
            Funs = al_nth(1, Ctxinfo),
            Typtbl = al_nth(3, Ctxinfo),
            Totalset = xa_nth_safe(4, Ctxinfo),
            Globs = xa_nth_safe(7, Ctxinfo),
            Ftypes = case (Typtbl =:= nil orelse Typtbl =:= []) of
                true -> nil;
                false -> al_car(Typtbl)
            end,
            Stypes = case (Typtbl =:= nil orelse Typtbl =:= []) of
                true -> nil;
                false -> al_car(al_cdr(Typtbl))
            end,
            Tstate = [Curfn, Ftypes, Stypes, Mset, sound, Funs],
            xa_o2_tf_loop([[Expr, Lex, Tenv, Sfenv]], Totalset, Tstate, Funs, Ftypes, Stypes, Globs, Mset)
    end.

%% Dominating Pure-Call & Pure-Read Common Subexpression Elimination (-O2 CSE)
%% Checks whether a type is a non-generic unboxed raw-f64 or raw-i64 struct (which cannot be read via
%% generic `vec-ref` CSE).
xa_o2_cse_raw_struct_p(Tp, Typtbl) ->
    case (al_null(is_list(Tp)) orelse (Typtbl =:= nil orelse Typtbl =:= [])) of
        true -> nil;
        false ->
            Stypes = al_car(al_cdr(Typtbl)),
            case ((Stypes =:= nil orelse Stypes =:= []) orelse al_truthy(xa_typ_stypes_generic_p(Tp, Stypes))) of
                true -> nil;
                false ->
                    Rec = xa_typ_stypes_rec(Tp, Stypes),
                    case ((Rec =:= nil orelse Rec =:= []) orelse (al_car(Rec) < 0)) of
                        true -> nil;
                        false ->
                            case xa_typ_all_f64_fields_p(al_cdr(Rec)) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_typ_all_i64_fields_p(al_cdr(Rec))
                            end
                    end
            end
    end.

%% Checks whether a type is a boxed struct or ADT whose `vec-ref`/`at` reads are pure and safe for `-O2` CSE.
xa_o2_cse_boxed_struct_or_adt_p(Tp, Typtbl) ->
    case (al_null(is_list(Tp)) orelse (Typtbl =:= nil orelse Typtbl =:= [])) of
        true -> nil;
        false ->
            Stypes = al_car(al_cdr(Typtbl)),
            case (Stypes =:= nil orelse Stypes =:= []) of
                true -> nil;
                false ->
                    Rec = xa_typ_stypes_rec(Tp, Stypes),
                    case (not (Rec =:= nil orelse Rec =:= [])) of
                        true ->
                            case (al_car(Rec) < 0) of
                                true -> true;
                                false -> al_null(xa_o2_cse_raw_struct_p(Tp, Typtbl))
                            end;
                        false ->
                            Low = string:lowercase(Tp),
                            Dkey = case ((al_len(Low) >= 5) andalso (al_sub(Low, 0, 5) =:= "data:")) of
                                true -> Low;
                                false -> case ((al_len(Low) >= 7) andalso (al_sub(Low, 0, 7) =:= "struct:")) of
                                    true -> ("data:" ++ al_sub(Low, 7, al_len(Low)));
                                    false -> ("data:" ++ Low)
                                end
                            end,
                            xa_sb_has_p(Dkey, Stypes)
                    end
            end
    end.

%% Queries slot 8 of `ctxinfo` for whether the module defines any raw unboxed structs (conservative `t` if absent).
xa_o2_ctx_hasraw_p(Ctxinfo) ->
    case (xa_list_len(Ctxinfo) < 9) of
        true -> true;
        false -> (not al_null(xa_nth_safe(8, Ctxinfo)))
    end.

%% Unary pure builtins (`*-len`, `car`/`cdr`, predicates, `fx-`) eligible for dominating `-O2` CSE.
xa_o2_cse_bi1_p(Hn) ->
    xa_str_in(
        Hn,
        "len",
        "string-length",
        "vec-len",
        "i64-vec-len",
        "f64-vec-len",
        "f32-vec-len",
        "i32-vec-len",
        "u8-vec-len",
        "slice-len",
        "map-len",
        "car",
        "cdr",
        "cadr",
        "cddr",
        "caar",
        "cdar",
        "null",
        "not",
        "pairp",
        "symbolp",
        "stringp",
        "numberp",
        "vecp",
        "__xa_plain_vec_p",
        "mapp",
        "f64p",
        "slicep",
        "pidp",
        "fx-",
        "i64-vecp",
        "f64-vecp",
        "f32-vecp",
        "i32-vecp",
        "u8-vecp",
        "functionp",
        "futurep"
    ).

%% Binary pure builtins and container reads (`at`/`vec-ref` on boxed types, `map-get`, `fx*`, comparisons)
%% eligible for `-O2` CSE.
xa_o2_cse_bi2_p(Hn, Args, Rtenv, Mset, Ctxinfo) ->
    case (Hn =:= "at") of
        true -> T0 = xa_o2_rw_infer_typ(al_car(Args), Rtenv, Mset, Ctxinfo),
        Hasraw = xa_o2_ctx_hasraw_p(Ctxinfo),
        case xa_str_in(T0, "str", "slice", "i32-vec", "u8-vec", "map") of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case ((T0 =:= "vec") andalso (Hasraw =:= nil orelse Hasraw =:= [])) of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        xa_o2_cse_boxed_struct_or_adt_p(T0, al_nth(3, Ctxinfo))
                end
        end;
        false -> case (Hn =:= "vec-ref") of
            true -> T0_1 = xa_o2_rw_infer_typ(al_car(Args), Rtenv, Mset, Ctxinfo),
            Hasraw_1 = xa_o2_ctx_hasraw_p(Ctxinfo),
            case ((T0_1 =:= "vec") andalso (Hasraw_1 =:= nil orelse Hasraw_1 =:= [])) of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    xa_o2_cse_boxed_struct_or_adt_p(T0_1, al_nth(3, Ctxinfo))
            end;
            false -> case xa_word_pure2_p(Hn) of
                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                _ ->
                    xa_str_in(
                        Hn,
                        "char-code-at",
                        "byte",
                        "i32-vec-ref",
                        "u8-vec-ref",
                        "map-get",
                        "get",
                        "map-has",
                        "has",
                        "fx+",
                        "fx-",
                        "fx*",
                        "fx/",
                        "fxmod",
                        "fx<",
                        "fx>",
                        "fx<=",
                        "fx>=",
                        "fx=",
                        "fxand",
                        "fxor",
                        "fxxor",
                        "fxshl",
                        "fxshr",
                        "eq",
                        "equal",
                        "<",
                        ">",
                        "<=",
                        ">=",
                        "=",
                        "bytes-skip-ws",
                        "bytes-scan-atom",
                        "bytes-u32-at",
                        "bytes-crc32c",
                        "bytes-find-html-special"
                    )
            end
        end
    end.

%% Limits `-O2` CSE to scalar, pure non-allocating calls so a temporary cannot drop secondary values.
xa_o2_cse_op_ok_p(Opname, Args, Argc, Oshad, Rtenv, Mset, Ctxinfo) ->
    case ((Ctxinfo =:= nil orelse Ctxinfo =:= []) orelse
        al_truthy(xa_o2_special_head_p(Opname)) orelse
        al_truthy(xa_o2_noncall_head_p(Opname)) orelse
        (not al_null(xa_sb_has_p(Opname, Oshad)))) of
        true -> nil;
        false ->
            Funs = al_nth(1, Ctxinfo),
            Frec = xa_sb_get_val(Opname, Funs),
            case (not (Frec =:= nil orelse Frec =:= [])) of
                true -> case (not (Argc =:= al_nth(1, Frec))) of
                    true -> nil;
                    false -> case al_null(xa_o2_funs_pure_raw_p(
                        Opname,
                        Funs,
                        xa_nth_safe(6, Ctxinfo),
                        xa_nth_safe(7, Ctxinfo),
                        al_nth(2, Ctxinfo)
                    )) of
                        true -> nil;
                        false -> Noalloc0 = xa_nth_safe(5, Ctxinfo),
                        case al_truthy(xa_sb_has_p(Opname, Noalloc0)) of
                            true ->
                                xa_o2_function_single_ret_p(Opname, Funs, al_nth(7, Ctxinfo), xa_nth_safe(9, Ctxinfo));
                            false -> nil
                        end
                    end
                end;
                false -> case al_truthy(xa_o2_shadowed_p(Opname, Oshad)) of
                    true -> nil;
                    false -> Binfo = xa_builtin_info(Opname),
                    case (Binfo =:= nil orelse Binfo =:= []) of
                        true -> nil;
                        false ->
                            Rng = xa_builtin_arity_range(Opname, al_car(Binfo)),
                            case ((Argc < al_car(Rng)) orelse ((al_cdr(Rng) >= 0) andalso (Argc > al_cdr(Rng)))) of
                                true -> nil;
                                false -> case (Argc =:= 1) of
                                    true -> xa_o2_cse_bi1_p(Opname);
                                    false -> case (Argc =:= 2) of
                                        true -> xa_o2_cse_bi2_p(Opname, Args, Rtenv, Mset, Ctxinfo);
                                        false -> ((Argc =:= 3) andalso (Opname =:= "bytes-find-byte"))
                                    end
                                end
                            end
                    end
                end
            end
    end.

%% Validates that all arguments to a CSE candidate are unmutated lexical vars or simple literals and
%% collects watched names.
xa_o2_cse_args_info(Args, Vname, Rtenv, Oshad, Mset, Globs, Watched) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(true, Watched);
        false ->
            A = al_car(Args),
            case ((A =:= nil orelse A =:= []) orelse is_list(A) orelse al_truthy(xa_o2_fixnum_lit_p(A))) of
                true -> Nw = case (A =:= nil orelse A =:= []) of
                    true ->
                        case al_null(xa_sb_has_p("nil", Oshad)) of
                            true -> al_cons("nil", Watched);
                            false -> nil
                        end;
                    false -> Watched
                end,
                case ((A =:= nil orelse A =:= []) andalso (not al_null(xa_sb_has_p("nil", Oshad)))) of
                    true -> nil;
                    false -> xa_o2_cse_args_info(al_cdr(Args), Vname, Rtenv, Oshad, Mset, Globs, Nw)
                end;
                false -> case is_atom(A) of
                    true -> Nm = al_str(A),
                    case (Nm =:= "t") of
                        true -> case (not al_null(xa_sb_has_p("t", Oshad))) of
                            true -> nil;
                            false -> xa_o2_cse_args_info(al_cdr(Args), Vname, Rtenv, Oshad, Mset, Globs, al_cons("t", Watched))
                        end;
                        false -> case (Nm =:= "nil") of
                            true -> case (not al_null(xa_sb_has_p("nil", Oshad))) of
                                true -> nil;
                                false -> xa_o2_cse_args_info(al_cdr(Args), Vname, Rtenv, Oshad, Mset, Globs, al_cons("nil", Watched))
                            end;
                            false -> case ((Nm =:= Vname) orelse
                                al_truthy(xa_o2_special_head_p(Nm)) orelse
                                al_truthy(xa_o2_noncall_head_p(Nm)) orelse
                                (not al_null(xa_sb_has_p(Nm, Mset)))) of
                                true -> nil;
                                false -> case (al_null(xa_sb_has_p(Nm, Rtenv)) orelse (not al_null(xa_sb_get(string:lowercase(Nm), Globs)))) of
                                    true -> nil;
                                    false -> xa_o2_cse_args_info(al_cdr(Args), Vname, Rtenv, Oshad, Mset, Globs, al_cons(Nm, Watched))
                                end
                            end
                        end
                    end;
                    false -> case ((is_list(A) andalso A =/= []) andalso
                        is_atom(al_car(A)) andalso
                        (al_str(al_car(A)) =:= "quote") andalso
                        al_pairp(al_cdr(A)) andalso
                        al_null(al_cdr(al_cdr(A)))) of
                        true -> Qv = al_nth(1, A),
                        case ((Qv =:= nil orelse Qv =:= []) orelse
                            is_atom(Qv) orelse
                            is_list(Qv) orelse
                            al_truthy(xa_o2_fixnum_lit_p(Qv))) of
                            true -> xa_o2_cse_args_info(al_cdr(Args), Vname, Rtenv, Oshad, Mset, Globs, Watched);
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% Checks whether any sibling parallel `let` binding shadows one of a CSE candidate's watched names.
xa_o2_cse_other_binds_p(Watched, Allb, Idx, Cur) ->
    case (Watched =:= nil orelse Watched =:= []) of
        true -> nil;
        false -> case al_truthy(xa_o2_let_other_binds_p(Allb, Idx, Cur, al_car(Watched))) of
            true -> true;
            false -> xa_o2_cse_other_binds_p(al_cdr(Watched), Allb, Idx, Cur)
        end
    end.

%% Tests whether any variable or operator name in a CSE candidate's watched list is shadowed in `shad`.
xa_o2_cse_any_shad_p(Watched, Shad) ->
    case (Watched =:= nil orelse Watched =:= []) of
        true -> nil;
        false -> case (not al_null(xa_sb_has_p(al_car(Watched), Shad))) of
            true -> true;
            false -> xa_o2_cse_any_shad_p(al_cdr(Watched), Shad)
        end
    end.

%% Queues `let*` RHSs and body for CSE occurrence search, stopping once a sequential binding shadows a watched name.
xa_o2_cse_push_letstar(Bnds, Body, Shad, Stk, Watched) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> xa_push_exprs_with(Shad, Stk, Body);
        false ->
            B0 = al_car(Bnds),
            S1 = al_cons(al_cons(al_nth(1, B0), Shad), Stk),
            Nshad = xa_avl_put(al_str(xa_mac_bnd_var(B0)), true, Shad),
            case al_truthy(xa_o2_cse_any_shad_p(Watched, Nshad)) of
                true -> S1;
                false -> xa_o2_cse_push_letstar(al_cdr(Bnds), Body, Nshad, S1, Watched)
            end
    end.

%% Explicit-stack scan checking whether a dominating CSE RHS expression recurs unshadowed in its scope.
xa_o2_cse_occurs_loop(Stk, Rhs, Watched) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_car(Top),
            Shad = al_cdr(Top),
            case (al_null((is_list(Expr) andalso Expr =/= [])) orelse
                al_truthy(xa_o2_cse_any_shad_p(Watched, Shad))) of
                true -> xa_o2_cse_occurs_loop(Rem, Rhs, Watched);
                false -> case al_truthy(xa_ast_equal_p(Expr, Rhs)) of
                    true -> true;
                    false -> Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> xa_o2_cse_occurs_loop(xa_push_exprs_with(Shad, Rem, Expr), Rhs, Watched);
                        false ->
                            Hn = al_str(Hd),
                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                true -> xa_o2_cse_occurs_loop(Rem, Rhs, Watched);
                                false -> case (Hn =:= "let") of
                                    true -> Bnds = al_car(Args),
                                    Nshad = xa_sym_set_add_list(xa_cap_let_names(Bnds, nil), Shad),
                                    S1 = xa_push_let_rhss(Bnds, Shad, Rem),
                                    S2 = case al_truthy(xa_o2_cse_any_shad_p(Watched, Nshad)) of
                                        true -> S1;
                                        false -> xa_push_exprs_with(Nshad, S1, al_cdr(Args))
                                    end,
                                    xa_o2_cse_occurs_loop(S2, Rhs, Watched);
                                    false -> case (Hn =:= "let*") of
                                        true -> xa_o2_cse_occurs_loop(
                                            xa_o2_cse_push_letstar(al_car(Args), al_cdr(Args), Shad, Rem, Watched),
                                            Rhs,
                                            Watched
                                        );
                                        false -> case (Hn =:= "mv-let") of
                                            true -> Nshad_1 = xa_sym_set_add_list(al_car(Args), Shad),
                                            S1_1 = al_cons(al_cons(al_nth(1, Args), Shad), Rem),
                                            S2_1 = case al_truthy(xa_o2_cse_any_shad_p(Watched, Nshad_1)) of
                                                true -> S1_1;
                                                false -> xa_push_exprs_with(Nshad_1, S1_1, al_cdr(al_cdr(Args)))
                                            end,
                                            xa_o2_cse_occurs_loop(S2_1, Rhs, Watched);
                                            false -> case (Hn =:= "lambda") of
                                                true -> Nshad_2 = xa_sym_set_add_list(al_car(Args), Shad),
                                                S1_2 = case al_truthy(xa_o2_cse_any_shad_p(Watched, Nshad_2)) of
                                                    true -> Rem;
                                                    false -> xa_push_exprs_with(Nshad_2, Rem, al_cdr(Args))
                                                end,
                                                xa_o2_cse_occurs_loop(S1_2, Rhs, Watched);
                                                false -> case (Hn =:= "cond") of
                                                    true -> xa_o2_cse_occurs_loop(xa_push_cond_clauses(Args, Shad, Rem), Rhs, Watched);
                                                    false -> case (Hn =:= "case") of
                                                        true -> xa_o2_cse_occurs_loop(
                                                            al_cons(al_cons(al_car(Args), Shad), xa_push_case_clauses(al_cdr(Args), Shad, Rem)),
                                                            Rhs,
                                                            Watched
                                                        );
                                                        false -> case (Hn =:= "__xa_setq") of
                                                            true -> xa_o2_cse_occurs_loop(
                                                                case al_pairp(al_cdr(Args)) of
                                                                    true -> al_cons(al_cons(al_nth(1, Args), Shad), Rem);
                                                                    false -> Rem
                                                                end,
                                                                Rhs,
                                                                Watched
                                                            );
                                                            false -> xa_o2_cse_occurs_loop(xa_push_exprs_with(Shad, Rem, Args), Rhs, Watched)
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

%% Explicit-stack CSE list rewriter replacing repeated pure expressions with their dominating binding variable.
xa_o2_cse_rw_list(Xs, Shad, Kstk, Rhs, Repl, Watched) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_o2_cse_rw_cont(nil, Kstk, Rhs, Repl, Watched);
        false -> xa_o2_cse_rw_eval(al_car(Xs), Shad, al_cons([0, nil, al_cdr(Xs), Shad], Kstk), Rhs, Repl, Watched)
    end.

%% Explicit-stack CSE rewriter processing `case` clause bodies while skipping datum keys.
xa_o2_cse_rw_clauses(Cls, Shad, Kstk, Rhs, Repl, Watched) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xa_o2_cse_rw_cont(nil, Kstk, Rhs, Repl, Watched);
        false ->
            Cl0 = al_car(Cls),
            xa_o2_cse_rw_list(
                al_cdr(Cl0),
                Shad,
                al_cons([4, nil, al_cdr(Cls), al_car(Cl0), Shad], Kstk),
                Rhs,
                Repl,
                Watched
            )
    end.

%% Explicit-stack CSE rewriter for `let*` stopping substitution once any watched name is shadowed.
xa_o2_cse_rw_letstar(Bnds, Body, Shad, Kstk, Rhs, Repl, Watched) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true ->
            case al_truthy(xa_o2_cse_any_shad_p(Watched, Shad)) of
                true -> xa_o2_cse_rw_cont(['let*' | al_cons(nil, Body)], Kstk, Rhs, Repl, Watched);
                false -> xa_o2_cse_rw_list(Body, Shad, al_cons([1, ['let*', nil]], Kstk), Rhs, Repl, Watched)
            end;
        false ->
            B0 = al_car(Bnds),
            xa_o2_cse_rw_eval(
                al_nth(1, B0),
                Shad,
                al_cons([2, 'let*', nil, al_cdr(Bnds), Body, al_car(B0), Shad, true], Kstk),
                Rhs,
                Repl,
                Watched
            )
    end.

%% Explicit-stack `-O2` CSE rewriter substituting matching unshadowed subexpressions with the dominating
%% variable `repl`.
xa_o2_cse_rw_eval(Expr, Shad, Kstk, Rhs, Repl, Watched) ->
    case (al_null((is_list(Expr) andalso Expr =/= [])) orelse
        al_truthy(xa_o2_cse_any_shad_p(Watched, Shad))) of
        true -> xa_o2_cse_rw_cont(Expr, Kstk, Rhs, Repl, Watched);
        false -> case al_truthy(xa_ast_equal_p(Expr, Rhs)) of
            true -> xa_o2_cse_rw_cont(Repl, Kstk, Rhs, Repl, Watched);
            false -> Hd = al_car(Expr),
            Args = al_cdr(Expr),
            case al_null(is_atom(Hd)) of
                true -> xa_o2_cse_rw_list(Expr, Shad, Kstk, Rhs, Repl, Watched);
                false ->
                    Hn = al_str(Hd),
                    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                        true -> xa_o2_cse_rw_cont(Expr, Kstk, Rhs, Repl, Watched);
                        false -> xa_o2_cse_rw_form(Hd, Hn, Args, Shad, Kstk, Rhs, Repl, Watched)
                    end
            end
        end
    end.

%% Special-form dispatcher for `-O2` CSE rewriting maintaining shadow sets across `let*`, `mv-let`,
%% `lambda`, and `case`.
xa_o2_cse_rw_form(Hd, Hn, Args, Shad, Kstk, Rhs, Repl, Watched) ->
    case (Hn =:= "let") of
        true -> Bnds = al_car(Args),
        case (Bnds =:= nil orelse Bnds =:= []) of
            true -> xa_o2_cse_rw_list(al_cdr(Args), Shad, al_cons([1, [Hd, nil]], Kstk), Rhs, Repl, Watched);
            false ->
                B0 = al_car(Bnds),
                xa_o2_cse_rw_eval(
                    al_nth(1, B0),
                    Shad,
                    al_cons([2, Hd, nil, al_cdr(Bnds), al_cdr(Args), al_car(B0), Shad, nil], Kstk),
                    Rhs,
                    Repl,
                    Watched
                )
        end;
        false -> case (Hn =:= "let*") of
            true -> xa_o2_cse_rw_letstar(al_car(Args), al_cdr(Args), Shad, Kstk, Rhs, Repl, Watched);
            false -> case (Hn =:= "cond") of
                true -> case (Args =:= nil orelse Args =:= []) of
                    true -> xa_o2_cse_rw_cont([Hd], Kstk, Rhs, Repl, Watched);
                    false ->
                        xa_o2_cse_rw_list(
                            al_car(Args),
                            Shad,
                            [[3, nil, al_cdr(Args), Shad] | al_cons([1, [Hd]], Kstk)],
                            Rhs,
                            Repl,
                            Watched
                        )
                end;
                false -> case (Hn =:= "case") of
                    true -> xa_o2_cse_rw_eval(
                        al_car(Args),
                        Shad,
                        al_cons([5, Hd, al_cdr(Args), Shad], Kstk),
                        Rhs,
                        Repl,
                        Watched
                    );
                    false -> case (Hn =:= "mv-let") of
                        true -> Vars = al_car(Args),
                        Nshad = xa_sym_set_add_list(Vars, Shad),
                        xa_o2_cse_rw_eval(
                            al_nth(1, Args),
                            Shad,
                            al_cons([8, Vars, al_cdr(al_cdr(Args)), Nshad], Kstk),
                            Rhs,
                            Repl,
                            Watched
                        );
                        false -> case (Hn =:= "lambda") of
                            true -> Nshad_1 = xa_sym_set_add_list(al_car(Args), Shad),
                            case al_truthy(xa_o2_cse_any_shad_p(Watched, Nshad_1)) of
                                true -> xa_o2_cse_rw_cont(al_cons(Hd, Args), Kstk, Rhs, Repl, Watched);
                                false -> xa_o2_cse_rw_list(al_cdr(Args), Nshad_1, al_cons([1, [Hd, al_car(Args)]], Kstk), Rhs, Repl, Watched)
                            end;
                            false -> case (Hn =:= "__xa_setq") of
                                true -> xa_o2_cse_rw_list(al_cdr(Args), Shad, al_cons([1, [Hd, al_car(Args)]], Kstk), Rhs, Repl, Watched);
                                false -> xa_o2_cse_rw_list(Args, Shad, al_cons([1, [Hd]], Kstk), Rhs, Repl, Watched)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Continuation machine for `xa-o2-cse-rw-eval` rebuilding rewritten ASTs after CSE substitution.
xa_o2_cse_rw_cont(Val, Kstk, Rhs, Repl, Watched) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 0) of
                true -> Ndone = al_cons(Val, al_nth(1, Fr)),
                Todo = al_nth(2, Fr),
                case (Todo =:= nil orelse Todo =:= []) of
                    true -> xa_o2_cse_rw_cont(lists:reverse(Ndone), Rem, Rhs, Repl, Watched);
                    false ->
                        xa_o2_cse_rw_eval(
                            al_car(Todo),
                            al_nth(3, Fr),
                            al_cons([0, Ndone, al_cdr(Todo), al_nth(3, Fr)], Rem),
                            Rhs,
                            Repl,
                            Watched
                        )
                end;
                false -> case (Kind =:= 1) of
                    true -> xa_o2_cse_rw_cont(xa_append_fast(al_nth(1, Fr), Val), Rem, Rhs, Repl, Watched);
                    false -> case (Kind =:= 2) of
                        true -> Hd = al_nth(1, Fr),
                        Vsym = al_nth(5, Fr),
                        Ndone_1 = al_cons([Vsym, Val], al_nth(2, Fr)),
                        Btodo = al_nth(3, Fr),
                        Body = al_nth(4, Fr),
                        Cshad = al_nth(6, Fr),
                        Isstar = al_nth(7, Fr),
                        Nshad = case al_truthy(Isstar) of
                            true -> xa_avl_put(al_str(xa_mac_bnd_var([Vsym, nil])), true, Cshad);
                            false -> Cshad
                        end,
                        case (Btodo =:= nil orelse Btodo =:= []) of
                            true ->
                                Rbnds = lists:reverse(Ndone_1),
                                Fshad = case al_truthy(Isstar) of
                                    true -> Nshad;
                                    false -> xa_sym_set_add_list(xa_cap_let_names(Rbnds, nil), Cshad)
                                end,
                                case al_truthy(xa_o2_cse_any_shad_p(Watched, Fshad)) of
                                    true -> xa_o2_cse_rw_cont([Hd | al_cons(Rbnds, Body)], Rem, Rhs, Repl, Watched);
                                    false -> xa_o2_cse_rw_list(Body, Fshad, al_cons([1, [Hd, Rbnds]], Rem), Rhs, Repl, Watched)
                                end;
                            false ->
                                Bn = al_car(Btodo),
                                xa_o2_cse_rw_eval(
                                    al_nth(1, Bn),
                                    Nshad,
                                    al_cons([2, Hd, Ndone_1, al_cdr(Btodo), Body, al_car(Bn), Nshad, Isstar], Rem),
                                    Rhs,
                                    Repl,
                                    Watched
                                )
                        end;
                        false -> case (Kind =:= 3) of
                            true -> Ndone_2 = al_cons(Val, al_nth(1, Fr)),
                            Todo_1 = al_nth(2, Fr),
                            case (Todo_1 =:= nil orelse Todo_1 =:= []) of
                                true -> xa_o2_cse_rw_cont(lists:reverse(Ndone_2), Rem, Rhs, Repl, Watched);
                                false ->
                                    xa_o2_cse_rw_list(
                                        al_car(Todo_1),
                                        al_nth(3, Fr),
                                        al_cons([3, Ndone_2, al_cdr(Todo_1), al_nth(3, Fr)], Rem),
                                        Rhs,
                                        Repl,
                                        Watched
                                    )
                            end;
                            false -> case (Kind =:= 4) of
                                true -> Ncl = al_cons(al_nth(3, Fr), Val),
                                Ndone_3 = al_cons(Ncl, al_nth(1, Fr)),
                                Todo_2 = al_nth(2, Fr),
                                case (Todo_2 =:= nil orelse Todo_2 =:= []) of
                                    true -> xa_o2_cse_rw_cont(lists:reverse(Ndone_3), Rem, Rhs, Repl, Watched);
                                    false ->
                                        Nxt = al_car(Todo_2),
                                        xa_o2_cse_rw_list(
                                            al_cdr(Nxt),
                                            al_nth(4, Fr),
                                            al_cons([4, Ndone_3, al_cdr(Todo_2), al_car(Nxt), al_nth(4, Fr)], Rem),
                                            Rhs,
                                            Repl,
                                            Watched
                                        )
                                end;
                                false -> case (Kind =:= 5) of
                                    true -> xa_o2_cse_rw_clauses(
                                        al_nth(2, Fr),
                                        al_nth(3, Fr),
                                        al_cons([1, [al_nth(1, Fr), Val]], Rem),
                                        Rhs,
                                        Repl,
                                        Watched
                                    );
                                    false -> Vars = al_nth(1, Fr),
                                    Body_1 = al_nth(2, Fr),
                                    Nshad_1 = al_nth(3, Fr),
                                    case al_truthy(xa_o2_cse_any_shad_p(Watched, Nshad_1)) of
                                        true -> xa_o2_cse_rw_cont(['mv-let' | [Vars | al_cons(Val, Body_1)]], Rem, Rhs, Repl, Watched);
                                        false -> xa_o2_cse_rw_list(Body_1, Nshad_1, al_cons([1, ['mv-let', Vars, Val]], Rem), Rhs, Repl, Watched)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Collect RHS expressions of binding list `bnds` (each `(var rhs)` or `((var : T) rhs)`), prepending onto `acc`.
% local
xa_o2_cse_bnd_rhses(Bnds, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> Acc;
        false ->
            B = al_car(Bnds),
            xa_o2_cse_bnd_rhses(
                al_cdr(Bnds),
                case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                    true -> al_cons(al_nth(1, B), Acc);
                    false -> Acc
                end
            )
    end.

%% Collect RHS expressions of parallel-`let` sibling bindings evaluated strictly after index `idx`.
% local
xa_o2_cse_later_rhses(Allb, Idx, Cur, Acc) ->
    case (Allb =:= nil orelse Allb =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Allb),
            xa_o2_cse_later_rhses(
                al_cdr(Allb),
                Idx,
                al_wrap((Cur + 1)),
                case ((Cur > Idx) andalso (is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                    true -> al_cons(al_nth(1, B), Acc);
                    false -> Acc
                end
            )
    end.

%% Collect expression lists from `cond` clauses onto `acc` without treating clause heads as call symbols.
% local
xa_o2_cse_cond_exprs(Clauses, Acc) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> Acc;
        false ->
            Cl = al_car(Clauses),
            xa_o2_cse_cond_exprs(
                al_cdr(Clauses),
                case (is_list(Cl) andalso Cl =/= []) of
                    true -> xa_rev_prepend(Cl, Acc);
                    false -> Acc
                end
            )
    end.

%% Collect body expressions from `case` clauses onto `acc` without treating datum lists as calls.
% local
xa_o2_cse_case_exprs(Clauses, Acc) ->
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> Acc;
        false ->
            Cl = al_car(Clauses),
            xa_o2_cse_case_exprs(
                al_cdr(Clauses),
                case ((is_list(Cl) andalso Cl =/= []) andalso al_pairp(al_cdr(Cl))) of
                    true -> xa_rev_prepend(al_cdr(Cl), Acc);
                    false -> Acc
                end
            )
    end.

%% Explicit-stack check returning `t` when `stk` contains any `!ffi`, `extern-c`, indirect, or impure user call that
%% could alter external host state (such as revoking an `ext-bytes` mapping), invalidating pure user-fn CSE.
% local
xa_o2_cse_scope_has_ffi_p(Stk, Funs, Ctxinfo) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_null((is_list(X) andalso X =/= [])) of
                true -> xa_o2_cse_scope_has_ffi_p(Rem, Funs, Ctxinfo);
                false -> case (is_atom(al_car(X)) andalso
                    ((al_str(al_car(X)) =:= "quote") orelse (al_str(al_car(X)) =:= "__xa_vec_lit"))) of
                    true -> xa_o2_cse_scope_has_ffi_p(Rem, Funs, Ctxinfo);
                    false -> case is_atom(al_car(X)) of
                        true -> Hn = al_str(al_car(X)),
                        Cap = xa_op_required_cap(Hn),
                        Frec = xa_sb_get_val(Hn, Funs),
                        case ((Hn =:= "let") orelse (Hn =:= "let*")) of
                            true -> Bnds = case al_pairp(al_cdr(X)) of
                                true -> al_nth(1, X);
                                false -> nil
                            end,
                            Body = case al_pairp(al_cdr(X)) of
                                true -> al_cdr(al_cdr(X));
                                false -> nil
                            end,
                            xa_o2_cse_scope_has_ffi_p(xa_o2_cse_bnd_rhses(Bnds, xa_rev_prepend(Body, Rem)), Funs, Ctxinfo);
                            false -> case (Hn =:= "mv-let") of
                                true -> Rhs = case (al_pairp(al_cdr(X)) andalso al_pairp(al_cdr(al_cdr(X)))) of
                                    true -> al_nth(2, X);
                                    false -> nil
                                end,
                                Body_1 = case (al_pairp(al_cdr(X)) andalso al_pairp(al_cdr(al_cdr(X)))) of
                                    true -> al_cdr(al_cdr(al_cdr(X)));
                                    false -> nil
                                end,
                                xa_o2_cse_scope_has_ffi_p(al_cons(Rhs, xa_rev_prepend(Body_1, Rem)), Funs, Ctxinfo);
                                false -> case (Hn =:= "cond") of
                                    true -> xa_o2_cse_scope_has_ffi_p(xa_o2_cse_cond_exprs(al_cdr(X), Rem), Funs, Ctxinfo);
                                    false -> case (Hn =:= "case") of
                                        true -> Scr = case al_pairp(al_cdr(X)) of
                                            true -> al_nth(1, X);
                                            false -> nil
                                        end,
                                        Cls = case al_pairp(al_cdr(X)) of
                                            true -> al_cdr(al_cdr(X));
                                            false -> nil
                                        end,
                                        xa_o2_cse_scope_has_ffi_p(al_cons(Scr, xa_o2_cse_case_exprs(Cls, Rem)), Funs, Ctxinfo);
                                        false -> case ((Hn =:= "lambda") orelse (Hn =:= "fn")) of
                                            true -> Body_2 = case al_pairp(al_cdr(X)) of
                                                true -> al_cdr(al_cdr(X));
                                                false -> nil
                                            end,
                                            xa_o2_cse_scope_has_ffi_p(xa_rev_prepend(Body_2, Rem), Funs, Ctxinfo);
                                            false -> case (Hn =:= "set!") of
                                                true -> Val = case (al_pairp(al_cdr(X)) andalso al_pairp(al_cdr(al_cdr(X)))) of
                                                    true -> al_nth(2, X);
                                                    false -> nil
                                                end,
                                                xa_o2_cse_scope_has_ffi_p(al_cons(Val, Rem), Funs, Ctxinfo);
                                                false -> case ((Hn =:= "funcall") orelse (Hn =:= "apply")) of
                                                    true -> true;
                                                    false -> case ((Cap =:= "ffi") orelse (Cap =:= "io+ffi")) of
                                                        true -> true;
                                                        false -> case ((not (Frec =:= nil orelse Frec =:= [])) andalso
                                                            al_null(xa_o2_funs_pure_raw_p(
                                                                Hn,
                                                                Funs,
                                                                xa_nth_safe(6, Ctxinfo),
                                                                xa_nth_safe(7, Ctxinfo),
                                                                al_nth(2, Ctxinfo)
                                                            ))) of
                                                            true -> true;
                                                            false -> case ((Frec =:= nil orelse Frec =:= []) andalso
                                                                al_null(xa_o2_special_head_p(Hn)) andalso
                                                                al_null(xa_o2_noncall_head_p(Hn)) andalso
                                                                al_null(xa_builtin_info(Hn))) of
                                                                true -> true;
                                                                false -> xa_o2_cse_scope_has_ffi_p(xa_rev_prepend(al_cdr(X), Rem), Funs, Ctxinfo)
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
                        false -> xa_o2_cse_scope_has_ffi_p(xa_rev_prepend(X, Rem), Funs, Ctxinfo)
                    end
                end
            end
    end.

%% Attempts dominating CSE for one `let`/`let*` binding: checks eligibility, verifies recurrence, and
%% rewrites the scope.
xa_o2_try_cse_in(Vname, Rhs, Scope, Allb, Idx, Isstar, Oshad, Rtenv, Mset, Globs, Ctxinfo) ->
    case ((Vname =:= "nil") orelse
        (Vname =:= "t") orelse
        (not al_null(xa_sb_has_p(Vname, Mset))) orelse
        (not al_null(xa_sb_get(string:lowercase(Vname), Globs)))) of
        true -> nil;
        false -> case (al_null((is_list(Rhs) andalso Rhs =/= [])) orelse al_null(is_atom(al_car(Rhs)))) of
            true -> nil;
            false -> Opname = al_str(al_car(Rhs)),
            Args = al_cdr(Rhs),
            Argc = xa_list_len(Args),
            case ((Opname =:= Vname) orelse
                al_null(xa_o2_cse_op_ok_p(Opname, Args, Argc, Oshad, Rtenv, Mset, Ctxinfo))) of
                true -> nil;
                false ->
                    Ai = xa_o2_cse_args_info(Args, Vname, Rtenv, Oshad, Mset, Globs, [Vname, Opname]),
                    case (Ai =:= nil orelse Ai =:= []) of
                        true -> nil;
                        false ->
                            Watched = al_cdr(Ai),
                            case ((Isstar =:= nil orelse Isstar =:= []) andalso
                                al_truthy(xa_o2_cse_other_binds_p(Watched, Allb, Idx, 0))) of
                                true -> nil;
                                false -> case ((not (Ctxinfo =:= nil orelse Ctxinfo =:= [])) andalso
                                    (not al_null(xa_sb_get_val(Opname, al_nth(1, Ctxinfo)))) andalso
                                    al_truthy(begin
                                        Chk = case (Isstar =:= nil orelse Isstar =:= []) of
                                            true -> xa_append_fast(xa_o2_cse_later_rhses(Allb, Idx, 0, nil), Scope);
                                            false -> Scope
                                        end,
                                        xa_o2_cse_scope_has_ffi_p(Chk, al_nth(1, Ctxinfo), Ctxinfo)
                                    end)) of
                                    true -> nil;
                                    false -> case al_truthy(xa_o2_cse_occurs_loop(xa_push_exprs_with(nil, nil, Scope), Rhs, Watched)) of
                                        true -> xa_o2_cse_rw_list(Scope, nil, nil, Rhs, al_sym(Vname), Watched);
                                        false -> nil
                                    end
                                end
                            end
                    end
            end
        end
    end.

%% Tests whether a binding RHS is a cheap constant (nil, fixnum, quoted sym) or unmutated lexical var safe
%% for copy propagation.
xa_o2_copy_prop_rhs_p(Rhs, Vname, Mset, Globs, Tshad, Lex) ->
    case (Rhs =:= nil orelse Rhs =:= []) of
        true -> true;
        false -> case al_truthy(xa_o2_fixnum_lit_p(Rhs)) of
            true -> true;
            false -> case ((is_list(Rhs) andalso Rhs =/= []) andalso
                is_atom(al_car(Rhs)) andalso
                (al_str(al_car(Rhs)) =:= "quote") andalso
                al_pairp(al_cdr(Rhs)) andalso
                al_null(al_cdr(al_cdr(Rhs))) andalso
                is_atom(al_nth(1, Rhs))) of
                true -> true;
                false -> case is_atom(Rhs) of
                    true -> Yn = al_str(Rhs),
                    case ((Yn =:= "nil") orelse ((Yn =:= "t") andalso (Tshad =:= nil orelse Tshad =:= []))) of
                        true -> true;
                        false -> case ((Yn =:= Vname) orelse al_truthy(xa_o2_special_head_p(Yn))) of
                            true -> nil;
                            false -> (al_null(xa_sb_has_p(Yn, Mset)) andalso
                                al_null(xa_sb_get(string:lowercase(Yn), Globs)) andalso
                                (not al_null(xa_sb_has_p(Yn, Lex))))
                        end
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Recognizes core special-form heads that cannot be treated as ordinary variables or call targets in `-O2` rewrites.
xa_o2_special_head_p(Hn) ->
    xa_str_in(
        Hn,
        "if",
        "and",
        "or",
        "progn",
        "__xa_while",
        "catch-return",
        "return-val",
        "values",
        "with-arena",
        "let",
        "let*",
        "cond",
        "case",
        "mv-let",
        "lambda",
        "__xa_setq",
        "quote",
        "__xa_vec_lit",
        "__xa_uniq"
    ).

%% Extracts the variable name of a symbol copy-prop RHS (returning nil for `nil` or non-symbols) for capture checking.
xa_o2_copy_prop_sym_name(Rhs) ->
    case is_atom(Rhs) of
        true ->
            Yn = al_str(Rhs),
            case (Yn =:= "nil") of
                true -> nil;
                false -> Yn
            end;
        false -> nil
    end.

%% Names the `-O2` rewriter must never copy-propagate (ctxinfo slot 10): the function's `!T` parameters (from `utbl`)
%% and every `let`/`let*` binder initialized by a `(__xa_uniq base ...)` cast anywhere in its body (by name).
xa_o2_fn_uniq_names(Fn, Params, Body, Utbl) ->
    Uhit = case (Utbl =:= nil orelse Utbl =:= []) of
        true -> nil;
        false -> xa_uq_utbl_get(Fn, Utbl)
    end,
    Pu = case ((Uhit =:= nil orelse Uhit =:= []) orelse al_null(al_cdr(Uhit))) of
        true -> nil;
        false -> al_car(al_cdr(Uhit))
    end,
    xa_o2_uniq_binders_loop([Body], xa_o2_uniq_param_names(Params, Pu, nil)).

%% Adds every parameter whose `utbl` uniqueness slot is non-nil to the unique-name set.
xa_o2_uniq_param_names(Params, Pu, Acc) ->
    case ((Params =:= nil orelse Params =:= []) orelse (Pu =:= nil orelse Pu =:= [])) of
        true -> Acc;
        false ->
            xa_o2_uniq_param_names(
                al_cdr(Params),
                al_cdr(Pu),
                case al_null(al_car(Pu)) of
                    true -> Acc;
                    false -> xa_avl_put(al_str(al_car(Params)), true, Acc)
                end
            )
    end.

%% Recognize a compiler-internal `(__xa_uniq ...)` wrapper marking a uniquely owned FBIP value.
xa_uq_wrap_p(Expr) ->
    ((is_list(Expr) andalso Expr =/= []) andalso
        is_atom(al_car(Expr)) andalso
        (al_str(al_car(Expr)) =:= "__xa_uniq") andalso
        al_pairp(al_cdr(Expr)) andalso
        al_pairp(al_cdr(al_cdr(Expr)))).

%% Adds the binders of a `let`/`let*` binding list whose initializer is a `(__xa_uniq <base> ...)` cast.
xa_o2_uniq_bnds_add(Bnds, Acc) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> Acc;
        false ->
            B = al_car(Bnds),
            xa_o2_uniq_bnds_add(
                al_cdr(Bnds),
                case ((is_list(B) andalso B =/= []) andalso
                    al_pairp(al_cdr(B)) andalso
                    al_truthy(xa_uq_wrap_p(al_nth(1, B))) andalso
                    (not al_null(al_nth(1, al_nth(1, B))))) of
                    true -> xa_avl_put(al_str(xa_mac_bnd_var(B)), true, Acc);
                    false -> Acc
                end
            )
    end.

%% Explicit-stack walk collecting every unique (`__xa_uniq`-initialized) `let`/`let*` binder in a function body.
xa_o2_uniq_binders_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_null((is_list(X) andalso X =/= [])) of
                true -> xa_o2_uniq_binders_loop(Rem, Acc);
                false -> case (is_atom(al_car(X)) andalso
                    ((al_str(al_car(X)) =:= "quote") orelse (al_str(al_car(X)) =:= "__xa_vec_lit"))) of
                    true -> xa_o2_uniq_binders_loop(Rem, Acc);
                    false -> case (is_atom(al_car(X)) andalso
                        ((al_str(al_car(X)) =:= "let") orelse (al_str(al_car(X)) =:= "let*")) andalso
                        al_pairp(al_cdr(X))) of
                        true -> xa_o2_uniq_binders_loop(
                            [al_car(al_cdr(X)) | al_cons(al_cdr(al_cdr(X)), Rem)],
                            xa_o2_uniq_bnds_add(al_car(al_cdr(X)), Acc)
                        );
                        false -> xa_o2_uniq_binders_loop([al_car(X) | al_cons(al_cdr(X), Rem)], Acc)
                    end
                end
            end
    end.

%% Copy-propagating a unique variable would let every later use of its shared alias reach the consumed `!T`
%% value, which codegen still updates in place (`rt_fbip_*`), so such bindings are kept as real copies.
xa_o2_uniq_sym_p(Rhs, Ctxinfo) ->
    case is_atom(Rhs) of
        true ->
            begin
                Uset = xa_nth_safe(10, Ctxinfo),
                ((not (Uset =:= nil orelse Uset =:= [])) andalso (not al_null(xa_sb_has_p(al_str(Rhs), Uset))))
            end;
        false -> nil
    end.

%% Explicit-stack check ensuring a copy-propagated symbol `yn` is never shadowed or mutated inside the target scope.
xa_o2_var_not_bound_loop(Stk, Yn) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            Expr = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_null((is_list(Expr) andalso Expr =/= [])) of
                true -> xa_o2_var_not_bound_loop(Rem, Yn);
                false ->
                    Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> xa_o2_var_not_bound_loop(xa_rev_prepend(Expr, Rem), Yn);
                        false ->
                            Hn = al_str(Hd),
                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                true -> xa_o2_var_not_bound_loop(Rem, Yn);
                                false -> case ((Hn =:= "let") orelse (Hn =:= "let*")) of
                                    true -> case al_truthy(xa_euv_bnds_has_p(al_car(Args), Yn)) of
                                        true -> nil;
                                        false -> xa_o2_var_not_bound_loop(xa_rev_prepend(al_cdr(Args), xa_push_mc_rhss(al_car(Args), Rem)), Yn)
                                    end;
                                    false -> case (Hn =:= "mv-let") of
                                        true -> case al_truthy(xa_euv_sym_in_list_p(al_car(Args), Yn)) of
                                            true -> nil;
                                            false -> xa_o2_var_not_bound_loop(al_cons(al_nth(1, Args), xa_rev_prepend(al_cdr(al_cdr(Args)), Rem)), Yn)
                                        end;
                                        false -> case (Hn =:= "lambda") of
                                            true -> case al_truthy(xa_euv_sym_in_list_p(al_car(Args), Yn)) of
                                                true -> nil;
                                                false -> xa_o2_var_not_bound_loop(xa_rev_prepend(al_cdr(Args), Rem), Yn)
                                            end;
                                            false -> case (Hn =:= "cond") of
                                                true -> xa_o2_var_not_bound_loop(xa_leaf_cond_push(Args, Rem), Yn);
                                                false -> case (Hn =:= "case") of
                                                    true -> xa_o2_var_not_bound_loop(al_cons(al_car(Args), xa_ref_scan_push_case(al_cdr(Args), Rem)), Yn);
                                                    false -> case (Hn =:= "__xa_setq") of
                                                        true -> case ((is_list(Args) andalso Args =/= []) andalso
                                                            is_atom(al_car(Args)) andalso
                                                            (al_str(al_car(Args)) =:= Yn)) of
                                                            true -> nil;
                                                            false ->
                                                                xa_o2_var_not_bound_loop(
                                                                    case al_pairp(al_cdr(Args)) of
                                                                        true -> al_cons(al_nth(1, Args), Rem);
                                                                        false -> Rem
                                                                    end,
                                                                    Yn
                                                                )
                                                        end;
                                                        false -> xa_o2_var_not_bound_loop(xa_rev_prepend(Args, Rem), Yn)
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

%% Capture-avoidance guard verifying `yn` is neither rebound nor assigned anywhere in `exprs`.
xa_o2_var_not_bound_in_p(Exprs, Yn) ->
    xa_o2_var_not_bound_loop(Exprs, Yn).

%% Explicit-stack list substitution helper for `-O2` copy propagation.
xa_o2_subst_list(Xs, Shad, Kstk, Vname, Repl) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_o2_subst_cont(nil, Kstk, Vname, Repl);
        false -> xa_o2_subst_eval(al_car(Xs), Shad, al_cons([0, nil, al_cdr(Xs), Shad], Kstk), Vname, Repl)
    end.

%% Explicit-stack substitution helper rewriting `case` clause bodies during `-O2` copy propagation.
xa_o2_subst_clauses(Cls, Shad, Kstk, Vname, Repl) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xa_o2_subst_cont(nil, Kstk, Vname, Repl);
        false ->
            Cl0 = al_car(Cls),
            xa_o2_subst_list(
                al_cdr(Cl0),
                Shad,
                al_cons([4, nil, al_cdr(Cls), al_car(Cl0), Shad], Kstk),
                Vname,
                Repl
            )
    end.

%% Explicit-stack `let*` substitution helper tracking sequential shadowing during `-O2` copy propagation.
xa_o2_subst_letstar(Bnds, Body, Shad, Kstk, Vname, Repl) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> xa_o2_subst_list(Body, Shad, al_cons([1, ['let*', nil]], Kstk), Vname, Repl);
        false ->
            B0 = al_car(Bnds),
            xa_o2_subst_eval(
                al_nth(1, B0),
                Shad,
                al_cons([2, 'let*', nil, al_cdr(Bnds), Body, al_car(B0), Shad, true], Kstk),
                Vname,
                Repl
            )
    end.

%% Explicit-stack capture-avoiding variable substitution engine replacing unshadowed `vname` with `repl`.
xa_o2_subst_eval(Expr, Shad, Kstk, Vname, Repl) ->
    case is_atom(Expr) of
        true -> case ((al_str(Expr) =:= Vname) andalso al_null(xa_sb_has_p(Vname, Shad))) of
            true -> xa_o2_subst_cont(Repl, Kstk, Vname, Repl);
            false -> xa_o2_subst_cont(Expr, Kstk, Vname, Repl)
        end;
        false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
            true -> xa_o2_subst_cont(Expr, Kstk, Vname, Repl);
            false -> Hd = al_car(Expr),
            Args = al_cdr(Expr),
            case al_null(is_atom(Hd)) of
                true -> xa_o2_subst_list(Expr, Shad, Kstk, Vname, Repl);
                false ->
                    Hn = al_str(Hd),
                    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                        true -> xa_o2_subst_cont(Expr, Kstk, Vname, Repl);
                        false -> xa_o2_subst_form(Hd, Hn, Args, Shad, Kstk, Vname, Repl)
                    end
            end
        end
    end.

%% Identifies control/internal heads (`if`, `progn`, `and`, `or`, `__xa_*`) that are never substituted as
%% call-position variables.
xa_o2_noncall_head_p(Hn) ->
    case xa_str_in(
        Hn,
        "if",
        "progn",
        "and",
        "or",
        "__xa_while",
        "values",
        "with-arena",
        "catch-return",
        "return-val"
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_internal_op_name_p(Hn)
    end.

%% Special-form dispatcher for `-O2` substitution; wraps call-head variable replacements in `(progn repl)`
%% to preserve call syntax.
xa_o2_subst_form(Hd, Hn, Args, Shad, Kstk, Vname, Repl) ->
    case (Hn =:= "let") of
        true -> Bnds = al_car(Args),
        case (Bnds =:= nil orelse Bnds =:= []) of
            true -> xa_o2_subst_list(al_cdr(Args), Shad, al_cons([1, [Hd, nil]], Kstk), Vname, Repl);
            false ->
                B0 = al_car(Bnds),
                xa_o2_subst_eval(
                    al_nth(1, B0),
                    Shad,
                    al_cons([2, Hd, nil, al_cdr(Bnds), al_cdr(Args), al_car(B0), Shad, nil], Kstk),
                    Vname,
                    Repl
                )
        end;
        false -> case (Hn =:= "let*") of
            true -> xa_o2_subst_letstar(al_car(Args), al_cdr(Args), Shad, Kstk, Vname, Repl);
            false -> case (Hn =:= "cond") of
                true -> case (Args =:= nil orelse Args =:= []) of
                    true -> xa_o2_subst_cont([Hd], Kstk, Vname, Repl);
                    false ->
                        xa_o2_subst_list(
                            al_car(Args),
                            Shad,
                            [[3, nil, al_cdr(Args), Shad] | al_cons([1, [Hd]], Kstk)],
                            Vname,
                            Repl
                        )
                end;
                false -> case (Hn =:= "case") of
                    true -> xa_o2_subst_eval(al_car(Args), Shad, al_cons([5, Hd, al_cdr(Args), Shad], Kstk), Vname, Repl);
                    false -> case (Hn =:= "mv-let") of
                        true -> Vars = al_car(Args),
                        Nshad = xa_sym_set_add_list(Vars, Shad),
                        xa_o2_subst_eval(
                            al_nth(1, Args),
                            Shad,
                            al_cons([8, Vars, al_cdr(al_cdr(Args)), Nshad], Kstk),
                            Vname,
                            Repl
                        );
                        false -> case (Hn =:= "lambda") of
                            true -> Nshad_1 = xa_sym_set_add_list(al_car(Args), Shad),
                            xa_o2_subst_list(al_cdr(Args), Nshad_1, al_cons([1, [Hd, al_car(Args)]], Kstk), Vname, Repl);
                            false -> case (Hn =:= "__xa_setq") of
                                true -> xa_o2_subst_list(al_cdr(Args), Shad, al_cons([1, [Hd, al_car(Args)]], Kstk), Vname, Repl);
                                false -> Operator = case ((Hn =:= Vname) andalso
                                    al_null(xa_sb_has_p(Hn, Shad)) andalso
                                    al_null(xa_o2_special_head_p(Hn)) andalso
                                    al_null(xa_o2_noncall_head_p(Hn))) of
                                    true -> [progn, Repl];
                                    false -> Hd
                                end,
                                xa_o2_subst_list(Args, Shad, al_cons([1, [Operator]], Kstk), Vname, Repl)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Continuation handler for `xa-o2-subst-eval` rebuilding substituted lists, bindings, and clauses.
xa_o2_subst_cont(Val, Kstk, Vname, Repl) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 0) of
                true -> Ndone = al_cons(Val, al_nth(1, Fr)),
                Todo = al_nth(2, Fr),
                case (Todo =:= nil orelse Todo =:= []) of
                    true -> xa_o2_subst_cont(lists:reverse(Ndone), Rem, Vname, Repl);
                    false ->
                        xa_o2_subst_eval(
                            al_car(Todo),
                            al_nth(3, Fr),
                            al_cons([0, Ndone, al_cdr(Todo), al_nth(3, Fr)], Rem),
                            Vname,
                            Repl
                        )
                end;
                false -> case (Kind =:= 1) of
                    true -> xa_o2_subst_cont(xa_append_fast(al_nth(1, Fr), Val), Rem, Vname, Repl);
                    false -> case (Kind =:= 2) of
                        true -> Hd = al_nth(1, Fr),
                        Vsym = al_nth(5, Fr),
                        Ndone_1 = al_cons([Vsym, Val], al_nth(2, Fr)),
                        Btodo = al_nth(3, Fr),
                        Body = al_nth(4, Fr),
                        Cshad = al_nth(6, Fr),
                        Isstar = al_nth(7, Fr),
                        Nshad = case al_truthy(Isstar) of
                            true -> xa_avl_put(al_str(Vsym), true, Cshad);
                            false -> Cshad
                        end,
                        case (Btodo =:= nil orelse Btodo =:= []) of
                            true ->
                                Rbnds = lists:reverse(Ndone_1),
                                Fshad = case al_truthy(Isstar) of
                                    true -> Nshad;
                                    false -> xa_sym_set_add_list(xa_let_bind_names(Rbnds, nil), Cshad)
                                end,
                                xa_o2_subst_list(Body, Fshad, al_cons([1, [Hd, Rbnds]], Rem), Vname, Repl);
                            false ->
                                Bn = al_car(Btodo),
                                xa_o2_subst_eval(
                                    al_nth(1, Bn),
                                    Nshad,
                                    al_cons([2, Hd, Ndone_1, al_cdr(Btodo), Body, al_car(Bn), Nshad, Isstar], Rem),
                                    Vname,
                                    Repl
                                )
                        end;
                        false -> case (Kind =:= 3) of
                            true -> Ndone_2 = al_cons(Val, al_nth(1, Fr)),
                            Todo_1 = al_nth(2, Fr),
                            case (Todo_1 =:= nil orelse Todo_1 =:= []) of
                                true -> xa_o2_subst_cont(lists:reverse(Ndone_2), Rem, Vname, Repl);
                                false ->
                                    xa_o2_subst_list(
                                        al_car(Todo_1),
                                        al_nth(3, Fr),
                                        al_cons([3, Ndone_2, al_cdr(Todo_1), al_nth(3, Fr)], Rem),
                                        Vname,
                                        Repl
                                    )
                            end;
                            false -> case (Kind =:= 4) of
                                true -> Ncl = al_cons(al_nth(3, Fr), Val),
                                Ndone_3 = al_cons(Ncl, al_nth(1, Fr)),
                                Todo_2 = al_nth(2, Fr),
                                case (Todo_2 =:= nil orelse Todo_2 =:= []) of
                                    true -> xa_o2_subst_cont(lists:reverse(Ndone_3), Rem, Vname, Repl);
                                    false ->
                                        Nxt = al_car(Todo_2),
                                        xa_o2_subst_list(
                                            al_cdr(Nxt),
                                            al_nth(4, Fr),
                                            al_cons([4, Ndone_3, al_cdr(Todo_2), al_car(Nxt), al_nth(4, Fr)], Rem),
                                            Vname,
                                            Repl
                                        )
                                end;
                                false -> case (Kind =:= 5) of
                                    true -> xa_o2_subst_clauses(
                                        al_nth(2, Fr),
                                        al_nth(3, Fr),
                                        al_cons([1, [al_nth(1, Fr), Val]], Rem),
                                        Vname,
                                        Repl
                                    );
                                    false -> xa_o2_subst_list(
                                        al_nth(2, Fr),
                                        al_nth(3, Fr),
                                        al_cons([1, ['mv-let', al_nth(1, Fr), Val]], Rem),
                                        Vname,
                                        Repl
                                    )
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Top-level entry point substituting `vname -> repl` across a list of expressions.
xa_o2_subst_exprs(Exprs, Vname, Repl) ->
    xa_o2_subst_list(Exprs, nil, nil, Vname, Repl).

%% Tests whether a binding list introduces a binding for `nm`.
xa_o2_bnd_names_has_p(Bnds, Nm) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> nil;
        false -> case (al_str(xa_mac_bnd_var(al_car(Bnds))) =:= Nm) of
            true -> true;
            false -> xa_o2_bnd_names_has_p(al_cdr(Bnds), Nm)
        end
    end.

%% Attempts `-O2` copy/constant propagation for a single parallel `let` binding, respecting shadowing and mutation.
xa_o2_try_copy_prop_let(Vname, Rhs, Allb, Idx, Body, Mset, Globs, Tshad, Lex) ->
    case ((not al_null(xa_sb_has_p(Vname, Mset))) orelse
        al_truthy(xa_o2_let_other_binds_p(Allb, Idx, 0, Vname))) of
        true -> nil;
        false -> case al_null(xa_o2_copy_prop_rhs_p(Rhs, Vname, Mset, Globs, Tshad, Lex)) of
            true -> nil;
            false -> Yn = xa_o2_copy_prop_sym_name(Rhs),
            case ((Yn =:= nil orelse Yn =:= []) orelse
                (al_null(xa_o2_let_other_binds_p(Allb, Idx, 0, Yn)) andalso
                    al_truthy(xa_o2_var_not_bound_in_p(Body, Yn)))) of
                true -> al_cons(true, xa_o2_subst_exprs(Body, Vname, Rhs));
                false -> nil
            end
        end
    end.

%% Attempts `-O2` copy/constant propagation for a `let*` binding into its remaining bindings and body.
xa_o2_try_copy_prop_letstar(Vname, Rhs, Scope, Mset, Globs, Tshad, Lex) ->
    case (not al_null(xa_sb_has_p(Vname, Mset))) of
        true -> nil;
        false -> case al_null(xa_o2_copy_prop_rhs_p(Rhs, Vname, Mset, Globs, Tshad, Lex)) of
            true -> nil;
            false -> Yn = xa_o2_copy_prop_sym_name(Rhs),
            case ((Yn =:= nil orelse Yn =:= []) orelse al_truthy(xa_o2_var_not_bound_in_p(Scope, Yn))) of
                true -> al_cons(true, xa_o2_subst_exprs(Scope, Vname, Rhs));
                false -> nil
            end
        end
    end.

%% Verifies every binding RHS in a list satisfies `xa-o2-trapfree-pure-p`.
xa_o2_all_trapfree_pure_rhss_p(Bnds, Shad) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> true;
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso
                al_pairp(al_cdr(B)) andalso
                al_truthy(xa_o2_trapfree_pure_p(al_nth(1, B), Shad))) of
                true -> xa_o2_all_trapfree_pure_rhss_p(al_cdr(Bnds), Shad);
                false -> nil
            end
    end.

%% Attempts `-O2` slice deforestation/sinking for `(v (slice s i j))`, prepending `__xa_slice_chk` unless
%% all paths check bounds.
xa_o2_try_sink_slice(Vname, Rhs, Scope, Mset, Globs, RhsShad, BodyShad) ->
    case (not al_null(xa_o2_shadowed_p("slice", RhsShad))) of
        true -> nil;
        false ->
            Sl = xa_o2_slice_call_p(Rhs),
            case (Sl =:= nil orelse Sl =:= []) of
                true -> nil;
                false ->
                    S = al_nth(0, Sl),
                    I = al_nth(1, Sl),
                    J = al_nth(2, Sl),
                    case (al_truthy(xa_o2_simple_imm_p(S, Vname, Mset, Globs, RhsShad)) andalso
                        al_truthy(xa_o2_simple_imm_p(I, Vname, Mset, Globs, RhsShad)) andalso
                        al_truthy(xa_o2_simple_imm_p(J, Vname, Mset, Globs, RhsShad))) of
                        true ->
                            Sn = xa_o2_imm_name(S),
                            In = xa_o2_imm_name(I),
                            Jn = xa_o2_imm_name(J),
                            Shads = al_cons(nil, xa_avl_put(Vname, true, BodyShad)),
                            Sc = xa_o2_sc_seq(Scope, al_cons(0, 1), Shads, nil, nil, nil, nil, Vname, Sn, In, Jn),
                            case ((not (Sc =:= nil orelse Sc =:= [])) andalso (al_car(Sc) =< 1)) of
                                true ->
                                    Rw = xa_o2_srw_list(Scope, Shads, nil, Vname, S, I, J),
                                    case (al_cdr(Sc) =:= 2) of
                                        true -> Rw;
                                        false -> al_cons(['__xa_slice_chk', S, I, J], Rw)
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% Lowercase constructor name of a parameterized impl's target `(C a ...)`, or nil when the target is not one.
xa_tr_bimpl_chead(Ty) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xa_asm_proper_list_p(Ty)) andalso
        is_atom(al_car(Ty)) andalso
        (not al_null(al_car(Ty)))) of
        true -> string:lowercase(al_str(al_car(Ty)));
        false -> nil
    end.

%% Metadata record of one `(impl ...)` form for the unit's XIF1 interface: a concrete impl keys its record by the
%% target type, a parameterized one by the target constructor plus its own constraint slot, which is what lets the
%% linker reject two units implementing one trait for one whole constructor.
xa_tr_impl_any_meta(F, Hdr) ->
    case al_truthy(xa_tr_pimpl_form_p(F)) of
        true -> Th = al_nth(2, F),
        xa_tr_impl_meta(
            F,
            string:lowercase(al_str(al_car(Th))),
            xa_tr_bimpl_chead(
                case al_pairp(al_cdr(Th)) of
                    true -> al_nth(1, Th);
                    false -> nil
                end
            ),
            al_nth(1, F)
        );
        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
            is_atom(al_car(Hdr)) andalso
            (not al_null(al_car(Hdr))) andalso
            al_pairp(al_cdr(Hdr))) of
            true -> xa_tr_impl_meta(F, string:lowercase(al_str(al_car(Hdr))), xa_tr_tyname(al_nth(1, Hdr)), nil);
            false -> nil
        end
    end.

%% Pass A fact a 1-argument numeric predicate yields about its argument along one branch: the proved scalar when it
%% holds (`numberp` proves `int` for a `num` local only), else `"!f64"` / `"!int"` for a failed `f64p` / `integerp`
%% or `numberp`, which split a `num` local exactly as they split `(or int f64)`; nil for every other builtin.
xa_typ_scalar_pred_fact(Name, Truth) ->
    case al_truthy(Truth) of
        true -> case (Name =:= "numberp") of
            true -> "#int";
            false -> xa_typ_scalar_pred_target(Name)
        end;
        false -> case (Name =:= "f64p") of
            true -> "!f64";
            false -> case ((Name =:= "integerp") orelse (Name =:= "numberp")) of
                true -> "!int";
                false -> nil
            end
        end
    end.

%% Refined Pass A descriptor of a local under one predicate fact. The `num` facts of `xa-typ-scalar-pred-fact` only
%% ever narrow a `num` / `(? num)` local and leave any other type unchanged (never dead); the rest are proved scalars.
xa_typ_pred_refine_fact(Tp, Tgt) ->
    case (Tgt =:= "!f64") of
        true -> case (Tp =:= "num") of
            true -> "int";
            false -> case (Tp =:= "opt:num") of
                true -> "opt:int";
                false -> Tp
            end
        end;
        false -> case (Tgt =:= "!int") of
            true -> case (Tp =:= "num") of
                true -> "f64";
                false -> case (Tp =:= "opt:num") of
                    true -> "opt:f64";
                    false -> Tp
                end
            end;
            false -> case (Tgt =:= "#int") of
                true -> case ((Tp =:= "num") orelse (Tp =:= "opt:num")) of
                    true -> "int";
                    false -> Tp
                end;
                false -> xa_typ_pred_refine_one(Tp, Tgt)
            end
        end
    end.

%% Generic-pass predicate narrowing that partitions a `num` (or `(? num)`) local like the union `(or int f64)` it
%% denotes: a failed `f64p` leaves `int`, a failed `numberp` / `integerp` leaves `f64`, and a held `numberp` proves the
%% exact `int`, as `integerp` already does. Every other type, closed unions included (`xa-gtyp-or-refine-mem` refines
%% their `num` members the same way), goes to `xa-gtyp-narrow-pred-type` in its `xa-gtyp-narrow-canon` form.
xa_gtyp_narrow_pred_num(Bn, Cur0, Truth, St0) ->
    Cur = xa_gtyp_narrow_canon(Cur0, nil),
    Isopt = ((is_list(Cur) andalso Cur =/= []) andalso (al_car(Cur) =:= "?")),
    Inner = case al_truthy(Isopt) of
        true -> al_nth(1, Cur);
        false -> Cur
    end,
    case ((not (Inner =:= "num")) orelse al_null(xa_gtyp_narrow_pred_bn_p(Bn))) of
        true -> xa_gtyp_narrow_pred_type(Bn, Cur, Truth, St0);
        false -> case (Truth =:= nil orelse Truth =:= []) of
            true -> xa_gtyp_narrow_or_pred(Bn, ["int", "f64"], Isopt, nil, St0);
            false -> case (Bn =:= "numberp") of
                true -> al_cons(true, "int");
                false -> xa_gtyp_narrow_pred_type(Bn, Cur, Truth, St0)
            end
        end
    end.

%% Canonical form of a local's type before predicate narrowing: a gradual `0` / `any` is the unknown `nil`, and nested
%% nullable wrappers collapse through `xa-gtyp-mk-opt`, so every spelling of a type narrows like its canonical form.
xa_gtyp_narrow_canon(Cur, Opt) ->
    case ((is_list(Cur) andalso Cur =/= []) andalso (al_car(Cur) =:= "?") andalso al_pairp(al_cdr(Cur))) of
        true -> xa_gtyp_narrow_canon(al_nth(1, Cur), true);
        false -> case ((Cur =:= 0) orelse (Cur =:= "any")) of
            true -> nil;
            false -> case al_truthy(Opt) of
                true -> xa_gtyp_mk_opt(Cur);
                false -> Cur
            end
        end
    end.

%% Classifies a held `f64p` on a local of generic type `tp0` for `xa-gtyp-f64-refine`: `'f64` refines it to `f64`,
%% `'keep` leaves it to `xa-gtyp-narrow-pred-num` (type parameters, unresolved variables, unions, newtypes, which it
%% reads through their erased base), and `'dead` prunes the branch, only for a type with no f64 value. `nil` is never
%% an f64, so a nullable `(? T)` is dead exactly when `T` is.
xa_gtyp_f64p_kind(Tp0, Subst) ->
    Tp = xa_gtyp_deref(Tp0, Subst),
    Isopt = ((is_list(Tp) andalso Tp =/= []) andalso (al_car(Tp) =:= "?")),
    In = case al_truthy(Isopt) of
        true -> xa_gtyp_deref(al_nth(1, Tp), Subst);
        false -> Tp
    end,
    case (al_truthy(Isopt) andalso (is_list(In) andalso In =/= []) andalso (al_car(In) =:= "?")) of
        true -> xa_gtyp_f64p_kind(In, Subst);
        false -> case al_truthy(xa_mty_nt_member_p(In, xa_sb_get_val(" ?st0", Subst))) of
            true -> keep;
            false -> case ((In =:= nil orelse In =:= []) orelse
                (In =:= 0) orelse
                al_truthy(xa_str_in(In, "f64", "float", "any", "__err__", "__unk__", "num"))) of
                true -> f64;
                false -> case ((is_list(In) andalso In =/= []) andalso (al_car(In) =:= "uv")) of
                    true -> case al_truthy(Isopt) of
                        true -> f64;
                        false -> keep
                    end;
                    false -> case (is_list(In) andalso In =/= []) of
                        true -> case al_truthy(xa_str_in(al_car(In), "g", "fn", "h", "values")) of
                            true -> dead;
                            false -> keep
                        end;
                        false -> dead
                    end
                end
            end
        end
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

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

