% [Alien pure view (erlang) | 168 fns, 0 structs | 0 effectful]
% effects: pmap=2
-module(alien_mod).
-export([xa_fncap_init_cands/7, xa_fncap_s_push/4, xa_fncap_s_push_let_rhss/4, xa_fncap_s_push_letstar/4, xa_fncap_s_push_cond/4, xa_fncap_s_push_case/4, xa_fncap_pure_ho_arg_p/12, xa_fncap_cand_args_ok_p/12, xa_fncap_verify_sites_loop/9, xa_fncap_verify_all_fns/7, xa_fncap_safe_ind_info/7, xa_fncap_pass2_loop/7, xa_fncap_mark_targs_clo_ok/4, xa_fncap_mark_all_clo_ok/4, xa_fncap_mark_safe/3, xa_check_fn_caps_mod/2, xa_uq_dead_has_p/2, xa_uq_dead_mark/2, xa_uq_dead_join/3, xa_uq_env_vars/1, xa_uq_env_ldepth/1, xa_uq_env_adepth/1, xa_uq_env_lamfloor/1, xa_uq_env_set_vars/2, xa_uq_bind_shared_list/5, xa_uq_bind_params/4, xa_uq_consume_any/4, xa_uq_vecx_base_p/1, xa_uq_vecx_res_base/2, xa_uq_consume_to_uniq/5, xa_uq_join_vals/2, xa_uq_ro_1arg_p/1, xa_uq_ro_2arg_p/1, xa_uq_fresh_prod_type/2, xa_uq_fresh_ro_p/2, xa_uq_ro_upd_idx/2, xa_uq_drop_nth/4, xa_uq_drop_borrow_nm/3, xa_uq_ro_upd_borrows/4, xa_uq_eval_ro_upd/8, xa_uq_upd_result_base/2, xa_uq_upd_target_idx/2, xa_uq_sym_readable_ent/4, xa_uq_any_nonnull_p/1, xa_uq_utbl_get/2, xa_uq_has_uniq_param_p/2, xa_uq_chk_fn_val/3, xa_uq_chk_quote_fn/3, xa_uq_eval_seq/6, xa_uq_eval/7, xa_uq_par_ref_form_p/1, xa_uq_eval_form/8, xa_uq_eval_let/7, xa_uq_eval_letstar/7, xa_uq_eval_if/6, xa_uq_eval_cond/9, xa_uq_eval_case/6, xa_uq_eval_case_cls/9, xa_uq_eval_andor/8, xa_uq_eval_setq/6, xa_uq_eval_fn_args/9, xa_uq_collect_ro_borrows/3, xa_uq_check_borrows/2, xa_uq_eval_ro_args_loop/6, xa_uq_eval_ro_args/6, xa_uq_eval_vec_push/7, xa_uq_eval_call/8, xa_uq_apply_vec_p/4, xa_uq_plain_fresh_call_p/3, xa_uq_cont_vmk/7, xa_uq_eval_upd/9, xa_uq_cont/5, xa_uq_cont2/7, xa_uq_cont3/7, xa_uq_cont4/7, xa_uq_bind_let_list/5, xa_uq_fn_has_uparam_p/2, xa_uq_upset_add/3, xa_uq_upset_from_list/4, xa_uq_upset_from_keys/4, xa_uq_build_upset/1, xa_uq_sym_in_upset_p/3, xa_uq_mentions_spine/4, xa_uq_mentions_loop/3, xa_uq_check_funs_fast/8, xa_uq_check_chunk_worker/1, xa_uq_mk_check_tasks/9, xa_uq_check_funs_par/6, xa_uq_check_funs_loop/5, xa_uq_check_tops_loop/7, xa_uq_mask_to_pu/4, xa_uq_build_tbl_loop/4, xa_uq_build_tbl/3, xa_uq_utbl_any_nonnil_p/2, xa_uq_utbl_nonempty_p/1, xa_uq_ps_has_uniq_p/1, xa_uq_scan_exprs_p/1, xa_uq_scan_funs_uses_p/2, xa_check_unique_mod/1, xa_rstl_get/2, xa_rstl_k/1, xa_rstl_mask/2, xa_rstl_mask_binder/2, xa_rstl_mask_binders/2, xa_rstl_strip_loop/2, xa_rstl_strip_params/1, xa_rstl_lam_ridx/1, xa_rstl_pack/1, xa_rstl_split/3, xa_rstl_rebuild/2, xa_rstl_tail_proper_p/2, xa_rstl_apply_raise/0, xa_rstl_apply_guard/2, xa_rstl_apply_wide/4, xa_rstl_tmp_sym/1, xa_rstl_apply_bnds/3, xa_rstl_apply_names/3, xa_rstl_tail_sym/1, xa_rstl_step_cars/3, xa_rstl_apply_err_n/3, xa_rstl_apply_short_loop/5, xa_rstl_apply_narrow/5, xa_rstl_mk_apply/4, xa_rstl_mk_call/3, xa_rstl_escape_err/0, xa_rstl_list/3, xa_rstl_callee/3, xa_rstl_lambda/3, xa_nth_cdr_safe/2, xa_rstl_let/7, xa_rstl_uniq_inner/1, xa_rstl_init_ridx/1, xa_rstl_init/3, xa_rstl_bind_var/3, xa_rstl_case_cls/5, xa_rstl_cond_cls/5, xa_rstl_callee_k/2, xa_rstl_callee_shape/3, xa_rstl_thread_chk/2, xa_rstl_expr/3, xa_rstl_shadowed_p/2, xa_rstl_form/5, xa_rstl_cont/2, xa_rstl_body/2, xa_rstl_collect/3, xa_rstl_has_rest_loop/1, xa_rstl_has_rest_qq/3, xa_rstl_has_rest_case/2, xa_rstl_push_forms/2, xa_rstl_has_rest_spine/2, xa_rstl_datum_form_p/1, xa_rstl_any_lam_rest_p/3, xa_rstl_fn_loop/3, xa_rstl_mask_user_name/4, xa_rstl_mask_user_builtins/3, xa_rstl_lower_cmod/1, xa_chk_trait_args/2, xa_gtyp_ev_neff/2, xa_gtyp_ev_nparams/2, xa_num_exact_join/2, xa_num_exact_err/2, xa_gtyp_num_fold/3, xa_gtyp_chk_num_ops/4, xa_typ_num_fold/4, xa_typ_bi_argk/6, xa_tr_lows/2, xa_tr_bimpl_cons/2, xa_tr_valid_impl_cons_p/1]).

%% Seeds candidate non-`!dyn` indirect-calling functions whose only dynamic calls target unshadowed parameters
%% (a function passing an unchecked `'dyn` value to an effect-typed callback parameter never qualifies).
xa_fncap_init_cands(Names, Fncaps, Funs, Info, Globs, Stypes, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Names),
            Rec = xa_sb_get_val(Fn, Info),
            case ((Rec =:= nil orelse Rec =:= []) orelse
                al_null(al_nth(1, Rec)) orelse
                al_truthy(xa_fncap_targs_has_dyn_p(al_nth(10, Rec)))) of
                true -> xa_fncap_init_cands(al_cdr(Names), Fncaps, Funs, Info, Globs, Stypes, Acc);
                false ->
                    Chit = xa_sb_get(Fn, Fncaps),
                    Cspec = case ((Chit =:= nil orelse Chit =:= []) orelse al_null(al_cdr(Chit))) of
                        true -> nil;
                        false -> al_cdr(Chit)
                    end,
                    Dcaps = case (Cspec =:= nil orelse Cspec =:= []) of
                        true -> nil;
                        false -> al_car(Cspec)
                    end,
                    Hasdyn = xa_str_in_list_p("dyn", Dcaps),
                    case al_truthy(Hasdyn) of
                        true -> xa_fncap_init_cands(al_cdr(Names), Fncaps, Funs, Info, Globs, Stypes, Acc);
                        false ->
                            Frec = xa_sb_get_val(Fn, Funs),
                            case ((Frec =:= nil orelse Frec =:= []) orelse al_null(al_nth(3, Frec))) of
                                true -> xa_fncap_init_cands(al_cdr(Names), Fncaps, Funs, Info, Globs, Stypes, Acc);
                                false ->
                                    Pnames = xa_pure_param_names(al_nth(2, Frec), nil),
                                    Pmap = xa_fncap_param_idx_map(Pnames, 0, nil),
                                    Pidxs = xa_fncap_param_ind_loop(
                                        xa_push_exprs_with(nil, nil, al_nth(3, Frec)),
                                        Pmap,
                                        Pnames,
                                        Funs,
                                        Info,
                                        Globs,
                                        Stypes,
                                        nil
                                    ),
                                    case ((Pidxs =:= bad) orelse (Pidxs =:= nil orelse Pidxs =:= [])) of
                                        true -> xa_fncap_init_cands(al_cdr(Names), Fncaps, Funs, Info, Globs, Stypes, Acc);
                                        false ->
                                            xa_fncap_init_cands(
                                                al_cdr(Names),
                                                Fncaps,
                                                Funs,
                                                Info,
                                                Globs,
                                                Stypes,
                                                xa_sb_put(Fn, al_cons(true, Pidxs), Acc)
                                            )
                                    end
                            end
                    end
            end
    end.

%% Pushes a list of expressions tagged with `(sh . all-lex)` onto the call-site verification stack.
xa_fncap_s_push(Exprs, Sh, AllLex, Stk) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> Stk;
        false -> xa_fncap_s_push(al_cdr(Exprs), Sh, AllLex, al_cons([al_car(Exprs), Sh, AllLex], Stk))
    end.

%% Pushes `let` RHS expressions onto the call-site verification stack.
xa_fncap_s_push_let_rhss(Bnds, Sh, AllLex, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> Stk;
        false ->
            B = al_car(Bnds),
            S1 = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_cons([al_nth(1, B), Sh, AllLex], Stk);
                false -> Stk
            end,
            xa_fncap_s_push_let_rhss(al_cdr(Bnds), Sh, AllLex, S1)
    end.

%% Pushes sequential `let*` RHS expressions onto the call-site verification stack, returning `(final-sh final-lex . stk)`.
xa_fncap_s_push_letstar(Bnds, Sh, AllLex, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> al_cons(al_cons(Sh, AllLex), Stk);
        false ->
            B = al_car(Bnds),
            S1 = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_cons([al_nth(1, B), Sh, AllLex], Stk);
                false -> Stk
            end,
            Bns = xa_o2_let_bnd_names([B], nil),
            Nsh = xa_sym_set_add_list(Bns, Sh),
            Nlex = xa_sym_set_add_list(Bns, AllLex),
            xa_fncap_s_push_letstar(al_cdr(Bnds), Nsh, Nlex, S1)
    end.

%% Pushes `cond` clause expressions onto the call-site verification stack.
xa_fncap_s_push_cond(Cls, Sh, AllLex, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            S1 = case (is_list(Cl) andalso Cl =/= []) of
                true -> xa_fncap_s_push(Cl, Sh, AllLex, Stk);
                false -> Stk
            end,
            xa_fncap_s_push_cond(al_cdr(Cls), Sh, AllLex, S1)
    end.

%% Pushes `case` arm bodies onto the call-site verification stack.
xa_fncap_s_push_case(Cls, Sh, AllLex, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            S1 = case (is_list(Cl) andalso Cl =/= []) of
                true -> xa_fncap_s_push(al_cdr(Cl), Sh, AllLex, Stk);
                false -> Stk
            end,
            xa_fncap_s_push_case(al_cdr(Cls), Sh, AllLex, S1)
    end.

%% Tests whether one argument passed to a candidate pure HO function is statically pure and indirection-free (a function
%% with effect-typed callback parameters never is: the candidate calls it with unchecked arguments).
xa_fncap_pure_ho_arg_p(Arg, Sh, AllLex, CurFn, CurPmap, TargetFn, TargetIdx, Funs, Info, Globs, Fncaps, Stypes) ->
    case ((not (CurFn =:= nil orelse CurFn =:= [])) andalso
        (CurFn =:= TargetFn) andalso
        is_atom(Arg) andalso
        al_null(xa_sb_has_p(al_str(Arg), Sh))) of
        true -> Ph = xa_avl_get(al_str(Arg), CurPmap),
        ((not (Ph =:= nil orelse Ph =:= [])) andalso (al_cdr(Ph) =:= TargetIdx));
        false -> case al_truthy(xa_fncap_is_inline_lam_p(Arg)) of
            true -> Lh = xa_parse_lambda_hdr(al_cdr(Arg)),
            Nbnd = xa_sym_set_add_list(al_nth(1, Lh), AllLex),
            Lr = xa_fncap_analyze_lam_work(
                [[Nbnd, al_nth(4, Lh)]],
                Funs,
                0,
                nil,
                nil,
                nil,
                nil,
                nil,
                nil,
                nil,
                0,
                nil,
                nil,
                nil,
                [
                    Stypes,
                    case (CurFn =:= nil orelse CurFn =:= []) of
                        true -> "<top-level>";
                        false -> CurFn
                    end,
                    nil
                ]
            ),
            (al_null(al_nth(1, Lr)) andalso
                al_null(xa_fncap_lam_eff_p(Lr, Funs, Info, Globs, Fncaps, Stypes)) andalso
                al_null(xa_fncap_has_unknown_ext_p(al_nth(3, Lr), Funs, Globs)));
            false -> case (is_atom(Arg) andalso al_null(xa_sb_has_p(al_str(Arg), AllLex))) of
                true -> Anm = al_str(Arg),
                case al_truthy(xa_sb_has_p(Anm, Funs)) of
                    true ->
                        Arec = xa_sb_get_val(Anm, Info),
                        ((xa_fncap_fn_mask(Anm, Info, Globs) =:= 0) andalso
                            al_null(xa_fncap_unknown_ext_p(Anm, Funs, Info, Globs)) andalso
                            al_null(xa_fncap_fn_hasdyn_p(Anm, Fncaps, Info, Globs)) andalso
                            ((Stypes =:= nil orelse Stypes =:= []) orelse
                                al_null(xa_sb_get_val((" ?fneffdecl:" ++ Anm), Stypes))) andalso
                            (not (Arec =:= nil orelse Arec =:= [])) andalso
                            al_null(al_nth(1, Arec)) andalso
                            al_null(xa_fncap_callee_eff_params(Anm, Stypes)));
                    false ->
                        ((not al_null(xa_builtin_info(xa_bi_name(Anm)))) andalso
                            al_null(xa_extern_c_p(Anm, Stypes)) andalso
                            al_null(xa_op_required_cap(Anm)) andalso
                            al_null(xa_fncap_ho_kind(Anm)))
                end;
                false -> nil
            end
        end
    end.

%% Verifies every dynamically-called parameter index of `target-fn` receives a statically pure argument at one call site.
xa_fncap_cand_args_ok_p(Pidxs, Args, Sh, AllLex, CurFn, CurPmap, TargetFn, Funs, Info, Globs, Fncaps, Stypes) ->
    case (Pidxs =:= nil orelse Pidxs =:= []) of
        true -> true;
        false -> case al_truthy(xa_fncap_pure_ho_arg_p(
            al_nth(al_car(Pidxs), Args),
            Sh,
            AllLex,
            CurFn,
            CurPmap,
            TargetFn,
            al_car(Pidxs),
            Funs,
            Info,
            Globs,
            Fncaps,
            Stypes
        )) of
            true -> xa_fncap_cand_args_ok_p(
                al_cdr(Pidxs),
                Args,
                Sh,
                AllLex,
                CurFn,
                CurPmap,
                TargetFn,
                Funs,
                Info,
                Globs,
                Fncaps,
                Stypes
            );
            false -> nil
        end
    end.

%% Walks expressions to disqualify any candidate HO function that escapes as a value or receives a non-pure arg.
xa_fncap_verify_sites_loop(Stk, CurFn, CurPmap, Funs, Info, Globs, Fncaps, Stypes, Cands) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (Cands =:= nil orelse Cands =:= [])) of
        true -> Cands;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_nth(0, It),
            Sh = al_nth(1, It),
            AllLex = al_nth(2, It),
            case is_atom(Expr) of
                true -> Nm = al_str(Expr),
                case (al_null(xa_sb_has_p(Nm, AllLex)) andalso (not al_null(xa_sb_get_val(Nm, Cands)))) of
                    true ->
                        xa_fncap_verify_sites_loop(
                            Rem,
                            CurFn,
                            CurPmap,
                            Funs,
                            Info,
                            Globs,
                            Fncaps,
                            Stypes,
                            xa_sb_put(Nm, nil, Cands)
                        );
                    false -> xa_fncap_verify_sites_loop(Rem, CurFn, CurPmap, Funs, Info, Globs, Fncaps, Stypes, Cands)
                end;
                false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                    true -> xa_fncap_verify_sites_loop(Rem, CurFn, CurPmap, Funs, Info, Globs, Fncaps, Stypes, Cands);
                    false -> Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true ->
                            xa_fncap_verify_sites_loop(
                                xa_fncap_s_push(Expr, Sh, AllLex, Rem),
                                CurFn,
                                CurPmap,
                                Funs,
                                Info,
                                Globs,
                                Fncaps,
                                Stypes,
                                Cands
                            );
                        false ->
                            case Hd of
                                quote -> xa_fncap_verify_sites_loop(Rem, CurFn, CurPmap, Funs, Info, Globs, Fncaps, Stypes, Cands);
                                'let' -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                    true -> xa_fncap_verify_sites_loop(Rem, CurFn, CurPmap, Funs, Info, Globs, Fncaps, Stypes, Cands);
                                    false ->
                                        Bnds = al_car(Args),
                                        S1 = xa_fncap_s_push_let_rhss(Bnds, Sh, AllLex, Rem),
                                        Bns = xa_o2_let_bnd_names(Bnds, nil),
                                        Nsh = xa_sym_set_add_list(Bns, Sh),
                                        Nlex = xa_sym_set_add_list(Bns, AllLex),
                                        xa_fncap_verify_sites_loop(
                                            xa_fncap_s_push(al_cdr(Args), Nsh, Nlex, S1),
                                            CurFn,
                                            CurPmap,
                                            Funs,
                                            Info,
                                            Globs,
                                            Fncaps,
                                            Stypes,
                                            Cands
                                        )
                                end;
                                'let*' -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                    true -> xa_fncap_verify_sites_loop(Rem, CurFn, CurPmap, Funs, Info, Globs, Fncaps, Stypes, Cands);
                                    false ->
                                        Lr = xa_fncap_s_push_letstar(al_car(Args), Sh, AllLex, Rem),
                                        Nsh_1 = al_car(al_car(Lr)),
                                        Nlex_1 = al_cdr(al_car(Lr)),
                                        xa_fncap_verify_sites_loop(
                                            xa_fncap_s_push(al_cdr(Args), Nsh_1, Nlex_1, al_cdr(Lr)),
                                            CurFn,
                                            CurPmap,
                                            Funs,
                                            Info,
                                            Globs,
                                            Fncaps,
                                            Stypes,
                                            Cands
                                        )
                                end;
                                AlCase_1 when AlCase_1 =:= 'mv-let'; AlCase_1 =:= bind -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                    al_null(al_pairp(al_cdr(Args))) orelse
                                    al_null(al_pairp(al_cdr(al_cdr(Args))))) of
                                    true -> xa_fncap_verify_sites_loop(Rem, CurFn, CurPmap, Funs, Info, Globs, Fncaps, Stypes, Cands);
                                    false ->
                                        Pns = xa_pure_param_names(al_car(Args), nil),
                                        Nsh_2 = xa_sym_set_add_list(Pns, Sh),
                                        Nlex_2 = xa_sym_set_add_list(Pns, AllLex),
                                        S1_1 = al_cons([al_nth(1, Args), Sh, AllLex], xa_fncap_s_push(al_cdr(al_cdr(Args)), Nsh_2, Nlex_2, Rem)),
                                        xa_fncap_verify_sites_loop(S1_1, CurFn, CurPmap, Funs, Info, Globs, Fncaps, Stypes, Cands)
                                end;
                                lambda -> case al_null((is_list(Args) andalso Args =/= [])) of
                                    true -> xa_fncap_verify_sites_loop(Rem, CurFn, CurPmap, Funs, Info, Globs, Fncaps, Stypes, Cands);
                                    false ->
                                        Lh = xa_parse_lambda_hdr(Args),
                                        Pns_1 = al_nth(1, Lh),
                                        Nsh_3 = xa_sym_set_add_list(Pns_1, Sh),
                                        Nlex_3 = xa_sym_set_add_list(Pns_1, AllLex),
                                        xa_fncap_verify_sites_loop(
                                            xa_fncap_s_push(al_nth(4, Lh), Nsh_3, Nlex_3, Rem),
                                            CurFn,
                                            CurPmap,
                                            Funs,
                                            Info,
                                            Globs,
                                            Fncaps,
                                            Stypes,
                                            Cands
                                        )
                                end;
                                'cond' -> xa_fncap_verify_sites_loop(
                                    xa_fncap_s_push_cond(Args, Sh, AllLex, Rem),
                                    CurFn,
                                    CurPmap,
                                    Funs,
                                    Info,
                                    Globs,
                                    Fncaps,
                                    Stypes,
                                    Cands
                                );
                                'case' -> case al_null((is_list(Args) andalso Args =/= [])) of
                                    true -> xa_fncap_verify_sites_loop(Rem, CurFn, CurPmap, Funs, Info, Globs, Fncaps, Stypes, Cands);
                                    false ->
                                        xa_fncap_verify_sites_loop(
                                            al_cons([al_car(Args), Sh, AllLex], xa_fncap_s_push_case(al_cdr(Args), Sh, AllLex, Rem)),
                                            CurFn,
                                            CurPmap,
                                            Funs,
                                            Info,
                                            Globs,
                                            Fncaps,
                                            Stypes,
                                            Cands
                                        )
                                end;
                                AlCase_2 when AlCase_2 =:= 'if'; AlCase_2 =:= 'and'; AlCase_2 =:= 'or'; AlCase_2 =:= progn; AlCase_2 =:= 'catch-return'; AlCase_2 =:= 'return-val'; AlCase_2 =:= values; AlCase_2 =:= 'with-arena' -> xa_fncap_verify_sites_loop(
                                    xa_fncap_s_push(Args, Sh, AllLex, Rem),
                                    CurFn,
                                    CurPmap,
                                    Funs,
                                    Info,
                                    Globs,
                                    Fncaps,
                                    Stypes,
                                    Cands
                                );
                                _ -> Hn = al_str(Hd),
                                case (Hn =:= "__xa_vec_lit") of
                                    true -> xa_fncap_verify_sites_loop(Rem, CurFn, CurPmap, Funs, Info, Globs, Fncaps, Stypes, Cands);
                                    false -> case ((Hn =:= "__xa_setq") orelse (Hn =:= "__xa_uniq")) of
                                        true -> S1_2 = case al_pairp(al_cdr(Args)) of
                                            true -> al_cons([al_nth(1, Args), Sh, AllLex], Rem);
                                            false -> Rem
                                        end,
                                        xa_fncap_verify_sites_loop(S1_2, CurFn, CurPmap, Funs, Info, Globs, Fncaps, Stypes, Cands);
                                        false -> case (Hn =:= "__xa_while") of
                                            true -> xa_fncap_verify_sites_loop(
                                                xa_fncap_s_push(Args, Sh, AllLex, Rem),
                                                CurFn,
                                                CurPmap,
                                                Funs,
                                                Info,
                                                Globs,
                                                Fncaps,
                                                Stypes,
                                                Cands
                                            );
                                            false -> case (al_null(xa_sb_has_p(Hn, AllLex)) andalso (not al_null(xa_sb_get_val(Hn, Cands)))) of
                                                true -> Ce = xa_sb_get_val(Hn, Cands),
                                                Frec = xa_sb_get_val(Hn, Funs),
                                                Ok = case (not (Frec =:= nil orelse Frec =:= [])) of
                                                    true ->
                                                        case (xa_list_len(Args) =:= al_nth(1, Frec)) of
                                                            true ->
                                                                xa_fncap_cand_args_ok_p(
                                                                    al_cdr(Ce),
                                                                    Args,
                                                                    Sh,
                                                                    AllLex,
                                                                    CurFn,
                                                                    CurPmap,
                                                                    Hn,
                                                                    Funs,
                                                                    Info,
                                                                    Globs,
                                                                    Fncaps,
                                                                    Stypes
                                                                );
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end,
                                                Cands1 = case al_truthy(Ok) of
                                                    true -> Cands;
                                                    false -> xa_sb_put(Hn, nil, Cands)
                                                end,
                                                xa_fncap_verify_sites_loop(
                                                    xa_fncap_s_push(Args, Sh, AllLex, Rem),
                                                    CurFn,
                                                    CurPmap,
                                                    Funs,
                                                    Info,
                                                    Globs,
                                                    Fncaps,
                                                    Stypes,
                                                    Cands1
                                                );
                                                false -> xa_fncap_verify_sites_loop(
                                                    xa_fncap_s_push(Args, Sh, AllLex, Rem),
                                                    CurFn,
                                                    CurPmap,
                                                    Funs,
                                                    Info,
                                                    Globs,
                                                    Fncaps,
                                                    Stypes,
                                                    Cands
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

%% Runs call-site and escape verification for candidate pure HO functions across all module function bodies.
xa_fncap_verify_all_fns(Names, Funs, Info, Globs, Fncaps, Stypes, Cands) ->
    case ((Names =:= nil orelse Names =:= []) orelse (Cands =:= nil orelse Cands =:= [])) of
        true -> Cands;
        false ->
            Fn = al_car(Names),
            Frec = xa_sb_get_val(Fn, Funs),
            case ((Frec =:= nil orelse Frec =:= []) orelse al_null(al_nth(3, Frec))) of
                true -> xa_fncap_verify_all_fns(al_cdr(Names), Funs, Info, Globs, Fncaps, Stypes, Cands);
                false ->
                    Pnames = xa_pure_param_names(al_nth(2, Frec), nil),
                    Pmap = xa_fncap_param_idx_map(Pnames, 0, nil),
                    Plex = xa_sym_set_add_list(Pnames, nil),
                    Cands1 = xa_fncap_verify_sites_loop(
                        xa_fncap_s_push(al_nth(3, Frec), nil, Plex, nil),
                        Fn,
                        Pmap,
                        Funs,
                        Info,
                        Globs,
                        Fncaps,
                        Stypes,
                        Cands
                    ),
                    xa_fncap_verify_all_fns(al_cdr(Names), Funs, Info, Globs, Fncaps, Stypes, Cands1)
            end
    end.

%% Computes verified pure-HO candidates for whole-program `has-ee` builds (functions whose only dynamic calls
%% target unshadowed parameters, never escape as values, and receive only statically pure indirection-free args).
xa_fncap_safe_ind_info(Names, Funs, Info, Globs, Fncaps, Stypes, Xcmtops) ->
    _Th1 = nil,
    _Th2 = xa_fncap_init_cands(Names, Fncaps, Funs, Info, Globs, Stypes, _Th1),
    _Th3 = xa_fncap_verify_all_fns(Names, Funs, Info, Globs, Fncaps, Stypes, _Th2),
    xa_fncap_verify_sites_loop(
        xa_fncap_s_push(Xcmtops, nil, nil, nil),
        nil,
        nil,
        Funs,
        Info,
        Globs,
        Fncaps,
        Stypes,
        _Th3
    ).

%% Pass 2 of capability enforcement: requires `!dyn` on any function making an UNACCOUNTED dynamic closure
%% call when `has-ee` is set. A call whose target the effect checker already charges (`'tracked`, a callback
%% read out of an effect-parameterized container or struct field) is exempt, and never counts as the
%% `PURE_IND_CALL` an escaping effectful closure may not be linked against.
xa_fncap_pass2_loop(Names, Fncaps, Info, Stypes, HasEe, HasPi, SafeInfo) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> HasPi;
        false ->
            Fn = al_car(Names),
            Rec = xa_sb_get_val(Fn, Info),
            case (Rec =:= nil orelse Rec =:= []) of
                true -> xa_fncap_pass2_loop(al_cdr(Names), Fncaps, Info, Stypes, HasEe, HasPi, SafeInfo);
                false ->
                    Pi0 = xa_fncap_check_pmap_ind(Fn, al_nth(6, Rec), al_nth(7, Rec), Info, Stypes, HasEe, HasPi),
                    case al_null(al_nth(1, Rec)) of
                        true -> xa_fncap_pass2_loop(al_cdr(Names), Fncaps, Info, Stypes, HasEe, Pi0, SafeInfo);
                        false ->
                            Chit = xa_sb_get(Fn, Fncaps),
                            Cspec = case ((Chit =:= nil orelse Chit =:= []) orelse al_null(al_cdr(Chit))) of
                                true -> nil;
                                false -> al_cdr(Chit)
                            end,
                            Dcaps = case (Cspec =:= nil orelse Cspec =:= []) of
                                true -> nil;
                                false -> al_car(Cspec)
                            end,
                            Trkd = (al_nth(1, Rec) =:= tracked),
                            Hasdyn = xa_str_in_list_p("dyn", Dcaps),
                            case al_truthy(HasEe) of
                                true ->
                                    case (al_truthy(Hasdyn) orelse
                                        al_truthy(Trkd) orelse
                                        ((not (SafeInfo =:= nil orelse SafeInfo =:= [])) andalso
                                            (not al_null(xa_sb_get_val(Fn, SafeInfo))))) of
                                        true -> xa_fncap_pass2_loop(al_cdr(Names), Fncaps, Info, Stypes, HasEe, Pi0, SafeInfo);
                                        false -> error(("Capability error in " ++ (Fn ++ ": dynamic closure call requires !dyn when module has escaping effectful closures")))
                                    end;
                                false ->
                                    xa_fncap_pass2_loop(
                                        al_cdr(Names),
                                        Fncaps,
                                        Info,
                                        Stypes,
                                        HasEe,
                                        case Pi0 of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                ((Hasdyn =:= nil orelse Hasdyn =:= []) andalso (Trkd =:= nil orelse Trkd =:= []))
                                        end,
                                        SafeInfo
                                    )
                            end
                    end
            end
    end.

%% Collects verified non-escaping `'fn` target names from `targs` (recursing into `'lamrec`) into `globs` as `" ?xcok <name>" -> mask`.
xa_fncap_mark_targs_clo_ok(Stk, Info, Globs, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            Ta = al_car(Stk),
            Rem = al_cdr(Stk),
            Kind = al_nth(3, Ta),
            Aval = al_nth(4, Ta),
            case (Kind =:= fn) of
                true -> M = xa_fncap_fn_mask(Aval, Info, Globs),
                xa_fncap_mark_targs_clo_ok(
                    Rem,
                    Info,
                    Globs,
                    case (not (M =:= 0)) of
                        true -> xa_sb_put((" ?xcok " ++ string:lowercase(Aval)), M, Acc);
                        false -> Acc
                    end
                );
                false -> case (Kind =:= lamrec) of
                    true -> xa_fncap_mark_targs_clo_ok(xa_append_fast(al_nth(9, Aval), Rem), Info, Globs, Acc);
                    false -> xa_fncap_mark_targs_clo_ok(Rem, Info, Globs, Acc)
                end
            end
    end.

%% Records `" ?xcok <name>"` for every verified effect-typed/effect-poly `'fn` argument across all functions in `info`.
xa_fncap_mark_all_clo_ok(Names, Info, Globs, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Rec = xa_sb_get_val(al_car(Names), Info),
            xa_fncap_mark_all_clo_ok(
                al_cdr(Names),
                Info,
                Globs,
                case ((Rec =:= nil orelse Rec =:= []) orelse al_null(al_nth(10, Rec))) of
                    true -> Acc;
                    false -> xa_fncap_mark_targs_clo_ok(al_nth(10, Rec), Info, Globs, Acc)
                end
            )
    end.

%% Records `" ?xsafe <fn>" -> pidxs` in `globs` for every verified pure higher-order candidate in `safe-info` (its
%% dynamically called parameter indices), so `xa-gtyp-chk-pure-ho-args` checks each argument passed there against the
%% types the checker inferred, including the parameters of an unannotated lambda, which this pass cannot see.
xa_fncap_mark_safe(Names, SafeInfo, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Ce = xa_sb_get_val(al_car(Names), SafeInfo),
            xa_fncap_mark_safe(
                al_cdr(Names),
                SafeInfo,
                case ((is_list(Ce) andalso Ce =/= []) andalso al_pairp(al_cdr(Ce))) of
                    true -> xa_sb_put((" ?xsafe " ++ string:lowercase(al_car(Names))), al_cdr(Ce), Acc);
                    false -> Acc
                end
            )
    end.

%% Top-level per-function capability verifier enforcing pure-by-default, effect-annotated/polymorphic function
%% bounds, `!dyn` isolation, worker purity, and `.xao2` ` ?xf`/` ?xe`/` ?xi` metadata.
xa_check_fn_caps_mod(Mod, CheckModP) ->
    "Enforce pure-by-default functions, effect-checked closures, !dyn, and cross-XAO2 caps across module.",
    _Cbv = xa_ffi_check_callbacks_early(Mod),
    Names = xa_cmod_xcmfunord(Mod),
    Funs = xa_cmod_xcmfuns(Mod),
    Globs0 = xa_cmod_xcmglobs(Mod),
    Fncaps = xa_cmod_fncaps(Mod),
    Tt0 = xa_cmod_typtbl(Mod),
    Stypes = case (Tt0 =:= nil orelse Tt0 =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt0))
    end,
    Modcaps = xa_cmod_caps(Mod),
    Hasmc = (not (Modcaps =:= nil orelse Modcaps =:= [])),
    Allowed = case al_truthy(Hasmc) of
        true -> al_cdr(Modcaps);
        false -> nil
    end,
    Notc = (not al_null(xa_nth_safe(6, xa_cmod_cflags(Mod)))),
    UtPre = xa_uq_build_tbl(Funs, xa_cmod_utbl(Mod), Globs0),
    Upstr = xa_fncap_build_upstr(UtPre),
    Fidx = xa_fncap_build_idx(Stypes, Upstr),
    Ir = xa_fncap_init_info_par(Names, Fncaps, Funs, Globs0, Stypes, Notc, Fidx, xa_cmod_sandbox_p(Mod)),
    Info0 = al_nth(0, Ir),
    Depnames = al_nth(1, Ir),
    Hasu0 = al_nth(2, Ir),
    Uqfns = al_nth(3, Ir),
    Lafns = al_nth(4, Ir),
    Sqfns = al_nth(5, Ir),
    Info1 = xa_fncap_fp_loop(Depnames, Fncaps, Info0, Globs0, Stypes),
    Trec = xa_fncap_scan_exprs(
        xa_cmod_xcmtops(Mod),
        nil,
        Funs,
        Globs0,
        [Stypes, "<top-level>", nil, Notc, nil, nil, Fidx]
    ),
    Hasu = (Hasu0 bor al_nth(9, Trec)),
    P1 = xa_fncap_pass1_loop(Names, Fncaps, Funs, Info1, Globs0, Stypes, CheckModP, Allowed, Hasmc, nil),
    Ee1 = al_car(P1),
    Globs1 = al_cdr(P1),
    _Ttg = xa_fncap_check_targs_loop("<top-level>", nil, al_nth(10, Trec), Funs, Fncaps, Info1, Globs0, Stypes),
    _Tpf = xa_fncap_check_pmapfns("<top-level>", al_nth(6, Trec), Funs, Info1, Globs0),
    _Tpl = xa_fncap_check_pelams("<top-level>", al_nth(7, Trec), Funs, Info1, Globs0, Fncaps, Stypes),
    Ee2 = xa_fncap_check_escbis("<top-level>", nil, true, al_nth(8, Trec), Ee1),
    Ee3 = xa_fncap_check_escfns("<top-level>", nil, true, al_nth(4, Trec), Funs, Info1, Globs0, Ee2),
    Ee4 = xa_fncap_check_elams(
        "<top-level>",
        nil,
        true,
        al_nth(5, Trec),
        Funs,
        Info1,
        Globs0,
        Fncaps,
        Stypes,
        Ee3
    ),
    HasEe = case Ee4 of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_fncap_targs_dyn_ee_p(al_nth(10, Trec), Funs, Fncaps, Info1, Globs0, Stypes) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_fncap_deps_ext_dyneff_p(al_nth(2, Trec), Info1, Globs0) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xa_fncap_targs_cont_ee_p(al_nth(10, Trec), nil, Funs, Info1, Globs0, Stypes) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xa_fncap_any_cont_ee_p(Names, Funs, Info1, Globs0, Stypes)
                            end
                    end
            end
    end,
    Pi0 = xa_fncap_check_pmap_ind("<top-level>", al_nth(6, Trec), al_nth(7, Trec), Info1, Stypes, HasEe, nil),
    _Tind = case ((al_nth(1, Trec) =:= true) andalso al_truthy(HasEe)) of
        true -> error("Capability error: top-level dynamic closure call not allowed when module has escaping effectful closures");
        false ->
            Tmask0 = xa_fncap_merge_deps(al_nth(2, Trec), Info1, Globs0, al_nth(0, Trec)),
            Tmask = xa_fncap_merge_targs(al_nth(10, Trec), Fncaps, Info1, Globs0, Stypes, Tmask0),
            case (not ((Tmask band 256) =:= 0)) of
                true -> error("Capability error in <top-level>: requires !dyn (top-level has no !dyn declaration)");
                false -> true
            end
    end,
    SafeInfo = case (al_truthy(HasEe) andalso (xa_cmod_xcmobjpfx(Mod) =:= "")) of
        true -> xa_fncap_safe_ind_info(Names, Funs, Info1, Globs0, Fncaps, Stypes, xa_cmod_xcmtops(Mod));
        false -> nil
    end,
    Pi1 = xa_fncap_pass2_loop(Names, Fncaps, Info1, Stypes, HasEe, Pi0, SafeInfo),
    HasPi = case Pi1 of
        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
        _ ->
            (al_nth(1, Trec) =:= true)
    end,
    Globs1b = xa_fncap_mark_targs_clo_ok(
        al_nth(10, Trec),
        Info1,
        Globs0,
        xa_fncap_mark_all_clo_ok(Names, Info1, Globs0, Globs1)
    ),
    Globs1c = case (SafeInfo =:= nil orelse SafeInfo =:= []) of
        true -> Globs1b;
        false -> xa_fncap_mark_safe(maps:keys(SafeInfo), SafeInfo, Globs1b)
    end,
    Globs2 = xa_sb_put(
        " ?xi ",
        case al_truthy(HasPi) of
            true -> 1;
            false -> 0
        end,
        xa_sb_put(
            " ?xe ",
            case al_truthy(HasEe) of
                true -> 1;
                false -> 0
            end,
            Globs1c
        )
    ),
    Mod1 = xa_cmod_with_v(Mod, al_put(al_cdr(al_cdr(al_cdr(Mod))), 2, Globs2)),
    HasRealU = (not ((Hasu band 1) =:= 0)),
    HasLetAnn = (not ((Hasu band 2) =:= 0)),
    Ut0 = xa_cmod_utbl(Mod1),
    Ut1 = case al_truthy(xa_sb_has_p(" ?saw_uq_scan", Ut0)) of
        true -> Ut0;
        false -> xa_sb_put(" ?saw_uq_scan", true, Ut0)
    end,
    Ut2 = case (al_truthy(HasRealU) andalso al_null(xa_sb_has_p(" ?has_uniq_use", Ut1))) of
        true -> xa_sb_put(" ?has_uniq_use", true, Ut1);
        false -> Ut1
    end,
    Ut3 = case ((Globs0 =:= nil orelse Globs0 =:= []) andalso al_null(xa_sb_has_p(" ?no_xu", Ut2))) of
        true -> xa_sb_put(" ?no_xu", true, Ut2);
        false -> Ut2
    end,
    Ut4 = xa_sb_put(
        " ?saw_uq_mentions",
        true,
        xa_sb_put(
            " ?uq_hasu_funs",
            case (al_len(Uqfns) =:= 0) of
                true -> nil;
                false -> Uqfns
            end,
            xa_sb_put(
                " ?saw_uq_hasu",
                true,
                xa_sb_put(" ?setq_fns", Sqfns, xa_sb_put(" ?saw_setq_scan", true, Ut3))
            )
        )
    ),
    Mod2 = xa_cmod_set_utbl(Mod1, Ut4),
    case al_truthy(HasLetAnn) of
        true ->
            Tt = xa_cmod_typtbl(Mod2),
            Ft = case (Tt =:= nil orelse Tt =:= []) of
                true -> nil;
                false -> al_car(Tt)
            end,
            _Th1 = case (Tt =:= nil orelse Tt =:= []) of
                true -> nil;
                false -> al_car(al_cdr(Tt))
            end,
            _Th2 = xa_sb_put(" ?has_gen", true, _Th1),
            _Th3 = xa_sb_put(" ?has_let_ann", true, _Th2),
            _Th4 = xa_sb_put(" ?let_ann_fns", Lafns, _Th3),
            _Th5 = [Ft, _Th4],
            xa_cmod_set_typtbl(Mod2, _Th5);
        false -> Mod2
    end.

%% Tests whether unique variable id `uid` has already been consumed in the `dead` state `(map . uid-list)`.
xa_uq_dead_has_p(Uid, Dead) ->
    xa_sb_has_p(Uid, al_car(Dead)).

%% Marks unique variable id `uid` as consumed in `dead` (idempotently recording it in both map and branch log).
xa_uq_dead_mark(Uid, Dead) ->
    case al_truthy(xa_uq_dead_has_p(Uid, Dead)) of
        true -> Dead;
        false -> [xa_sb_put(Uid, true, al_car(Dead)) | al_cons(Uid, al_cdr(Dead))]
    end.

%% Joins consumed uids produced inside a branch (stopping at pre-branch tail) into acc.
xa_uq_dead_join(BrUids, StopUids, Acc) ->
    case ((BrUids =:= nil orelse BrUids =:= []) orelse (BrUids =:= StopUids)) of
        true -> Acc;
        false -> xa_uq_dead_join(al_cdr(BrUids), StopUids, xa_uq_dead_mark(al_car(BrUids), Acc))
    end.

%% Extracts the lexical variable ownership AVL map from slot 0 of a uniqueness environment.
xa_uq_env_vars(Env) ->
    al_nth(0, Env).

%% Extracts the enclosing `__xa_while` loop nesting depth from slot 1 of a uniqueness environment.
xa_uq_env_ldepth(Env) ->
    al_nth(1, Env).

%% Extracts the enclosing `with-arena` nesting depth from slot 2 of a uniqueness environment.
xa_uq_env_adepth(Env) ->
    al_nth(2, Env).

%% Extracts the closure-entry `uid` floor from slot 3 of a uniqueness environment: the first uid the innermost closure
%% binds, so only an outer `!T` variable (uid below it) counts as captured.
xa_uq_env_lamfloor(Env) ->
    al_nth(3, Env).

%% Replaces slot 0 (`vars`) in a uniqueness environment while preserving loop/arena/lambda depths.
xa_uq_env_set_vars(Env, Nvars) ->
    [Nvars, xa_uq_env_ldepth(Env), xa_uq_env_adepth(Env), xa_uq_env_lamfloor(Env)].

%% Binds a list of non-unique (shared) variables into `vars` with monotonically increasing uids.
xa_uq_bind_shared_list(Syms, Vars, Ld, Ad, Uid) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> al_cons(Vars, Uid);
        false ->
            Nm = al_str(al_car(Syms)),
            xa_uq_bind_shared_list(al_cdr(Syms), xa_avl_put(Nm, [nil, Ld, Ad, Uid], Vars), Ld, Ad, (Uid + 1))
    end.

%% Binds a function's formal parameters with their optional `!T` unique container base types at depth 0.
xa_uq_bind_params(Params, Puniques, Vars, Uid) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> al_cons(Vars, Uid);
        false ->
            Nm = al_str(al_car(Params)),
            Ub = case (Puniques =:= nil orelse Puniques =:= []) of
                true -> nil;
                false -> al_car(Puniques)
            end,
            Rpu = case (Puniques =:= nil orelse Puniques =:= []) of
                true -> nil;
                false -> al_cdr(Puniques)
            end,
            Ent = [Ub, 0, 0, Uid],
            xa_uq_bind_params(al_cdr(Params), Rpu, xa_avl_put(Nm, Ent, Vars), (Uid + 1))
    end.

%% Consumes a `'uvar` ownership token into `'ufresh` (rejecting double-use or consuming outer unique vars inside loops).
xa_uq_consume_any(Val, Env, Dead, Fn) ->
    case ((is_list(Val) andalso Val =/= []) andalso (al_car(Val) =:= uvar)) of
        true ->
            Ubase = al_nth(1, Val),
            Vuid = al_nth(2, Val),
            Vnm = al_nth(3, Val),
            Vbld = al_nth(4, Val),
            case al_truthy(xa_uq_dead_has_p(Vuid, Dead)) of
                true -> error(("Uniqueness error: aliased/double use of unique variable " ++ Vnm));
                false -> case (Vbld < xa_uq_env_ldepth(Env)) of
                    true -> error(("Uniqueness error: cannot consume outer unique variable " ++ (Vnm ++ " inside loop")));
                    false -> al_cons([ufresh, Ubase], xa_uq_dead_mark(Vuid, Dead))
                end
            end;
        false -> al_cons(Val, Dead)
    end.

%% True when `base` is one of the six vector container bases produced by the family-polymorphic `vec-*` builtins.
xa_uq_vecx_base_p(Base) ->
    xa_str_in(Base, "vec", "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec").

%% Exact vector family base of a polymorphic `vec-*` call's first argument when it is a `!T`/`&T` variable, else `"!vecx"`.
xa_uq_vecx_res_base(Args, Env) ->
    case ((is_list(Args) andalso Args =/= []) andalso is_atom(al_car(Args))) of
        true ->
            Hit = xa_avl_get(al_str(al_car(Args)), xa_uq_env_vars(Env)),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> "!vecx";
                false ->
                    Slot = al_nth(0, al_cdr(Hit)),
                    B = case is_list(Slot) of
                        true -> Slot;
                        false -> case al_truthy(xa_bor_slot_p(Slot)) of
                            true -> al_nth(1, Slot);
                            false -> nil
                        end
                    end,
                    case (is_list(B) andalso al_truthy(xa_uq_vecx_base_p(B))) of
                        true -> B;
                        false -> "!vecx"
                    end
            end;
        false -> "!vecx"
    end.

%% Requires a value to be an unconsumed unique handle matching `want` (or `"!any"`), consuming `'uvar` and
%% verifying container base type.
xa_uq_consume_to_uniq(Val, Want, Msg, Env, Dead) ->
    case (Val =:= err) of
        true -> al_cons(case (Want =:= "!any") of
    true -> err;
    false -> [ufresh, Want]
end, Dead);
        false -> case ((is_list(Val) andalso Val =/= []) andalso (al_car(Val) =:= uvar)) of
            true -> Ubase = al_nth(1, Val),
            Vuid = al_nth(2, Val),
            Vnm = al_nth(3, Val),
            Vbld = al_nth(4, Val),
            case (not ((Want =:= "!any") orelse (Ubase =:= Want))) of
                true -> error((Msg ++ (" (expected !" ++ (Want ++ (", got !" ++ (Ubase ++ ")"))))));
                false -> case al_truthy(xa_uq_dead_has_p(Vuid, Dead)) of
                    true -> error(("Uniqueness error: aliased/double use of unique variable " ++ Vnm));
                    false -> case (Vbld < xa_uq_env_ldepth(Env)) of
                        true -> error(("Uniqueness error: cannot consume outer unique variable " ++ (Vnm ++ " inside loop")));
                        false -> al_cons([ufresh, Ubase], xa_uq_dead_mark(Vuid, Dead))
                    end
                end
            end;
            false -> case ((is_list(Val) andalso Val =/= []) andalso (al_car(Val) =:= ufresh)) of
                true -> Ubase_1 = al_nth(1, Val),
                case ((Want =:= "!any") orelse (Ubase_1 =:= Want)) of
                    true -> al_cons(Val, Dead);
                    false -> case ((Ubase_1 =:= "!vecx") andalso al_truthy(xa_uq_vecx_base_p(Want))) of
                        true -> al_cons([ufresh, Want], Dead);
                        false -> error((Msg ++ (" (expected !" ++ (Want ++ (", got !" ++ (Ubase_1 ++ ")"))))))
                    end
                end;
                false -> error(Msg)
            end
        end
    end.

%% Joins uniqueness ownership results across control-flow branches: preserves `'ufresh` only when both
%% reachable branches yield the same `!T`; a borrowed (`ubor`) arm makes the whole join borrowed.
xa_uq_join_vals(V1, V2) ->
    case al_truthy(xa_bor_val_p(V1)) of
        true -> V1;
        false -> case al_truthy(xa_bor_val_p(V2)) of
            true -> V2;
            false -> case (V1 =:= err) of
                true -> V2;
                false -> case (V2 =:= err) of
                    true -> V1;
                    false -> case ((is_list(V1) andalso V1 =/= []) andalso
                        (is_list(V2) andalso V2 =/= []) andalso
                        (al_car(V1) =:= ufresh) andalso
                        (al_car(V2) =:= ufresh)) of
                        true -> B1 = al_nth(1, V1),
                        B2 = al_nth(1, V2),
                        case (B1 =:= B2) of
                            true -> V1;
                            false -> case ((B1 =:= "!vecx") andalso al_truthy(xa_uq_vecx_base_p(B2))) of
                                true -> V2;
                                false -> case ((B2 =:= "!vecx") andalso al_truthy(xa_uq_vecx_base_p(B1))) of
                                    true -> V1;
                                    false -> shared
                                end
                            end
                        end;
                        false -> shared
                    end
                end
            end
        end
    end.

%% Unary read-only builtins (predicates, lengths, sums) that borrow a `!T` argument without consuming ownership.
xa_uq_ro_1arg_p(Hn) ->
    xa_str_in(
        Hn,
        "null",
        "not",
        "pairp",
        "symbolp",
        "stringp",
        "numberp",
        "functionp",
        "futurep",
        "vecp",
        "pvecp",
        "__xa_plain_vec_p",
        "mapp",
        "pidp",
        "slicep",
        "f64p",
        "i64-vecp",
        "f64-vecp",
        "f32-vecp",
        "i32-vecp",
        "u8-vecp",
        "len",
        "length",
        "vec-len",
        "i64-vec-len",
        "f64-vec-len",
        "f32-vec-len",
        "i32-vec-len",
        "u8-vec-len",
        "map-len",
        "map-keys",
        "strbuf-len",
        "strbuf-to-str",
        "strbufp",
        "i64-vec-sum",
        "f64-vec-sum",
        "f32-vec-sum",
        "i32-vec-sum",
        "u8-vec-sum"
    ).

%% Binary read-only builtins (indexing, map lookups, equality, dot products) that borrow `!T` arguments
%% without consuming ownership.
xa_uq_ro_2arg_p(Hn) ->
    xa_str_in(
        Hn,
        "vec-ref",
        "__xa_par_ref",
        "i64-vec-ref",
        "f64-vec-ref",
        "f32-vec-ref",
        "i32-vec-ref",
        "u8-vec-ref",
        "u8-vec-u16-at",
        "u8-vec-u32-at",
        "u8-vec-u56-at",
        "at",
        "get",
        "has",
        "map-get",
        "map-has",
        "eq",
        "equal",
        "f64-vec-dot",
        "f32-vec-dot",
        "i32-vec-dot",
        "__xa_raw_f64_ref",
        "__xa_raw_i64_ref"
    ).

%% Maps fresh-allocating container constructors (`vec`, `make-map`, non-empty `map` literals,
%% `*-vec-make`/`from-list`/`add`/`scale`) to their `!T` base type.
xa_uq_fresh_prod_type(Hn, Argc) ->
    case ((Argc =:= 1) andalso (Hn =:= "strbuf-new")) of
        true -> "strbuf";
        false -> case al_truthy(xa_str_in(Hn, "vec", "__xa_par_vec")) of
            true -> "vec";
            false -> case ((Hn =:= "make-map") andalso (Argc =:= 0)) of
                true -> "map";
                false -> case ((Hn =:= "map") andalso (al_mod(Argc, 2) =:= 0)) of
                    true -> "map";
                    false -> case (((Argc =:= 2) andalso al_truthy(xa_str_in(Hn, "i64-vec-make", "ffi-read-i64-vec"))) orelse
                        ((Argc =:= 1) andalso (Hn =:= "i64-vec-from-list"))) of
                        true -> "i64-vec";
                        false -> case (((Argc =:= 1) andalso (Hn =:= "f64-vec-from-list")) orelse
                            ((Argc =:= 2) andalso
                                al_truthy(xa_str_in(Hn, "f64-vec-make", "f64-vec-add", "f64-vec-mul", "f64-vec-scale", "ffi-read-f64-vec")))) of
                            true -> "f64-vec";
                            false -> case (((Argc =:= 1) andalso (Hn =:= "f32-vec-from-list")) orelse
                                ((Argc =:= 2) andalso al_truthy(xa_str_in(Hn, "f32-vec-make", "f32-vec-add", "f32-vec-scale")))) of
                                true -> "f32-vec";
                                false -> case (((Argc =:= 1) andalso (Hn =:= "i32-vec-from-list")) orelse
                                    ((Argc =:= 2) andalso al_truthy(xa_str_in(Hn, "i32-vec-make", "i32-vec-add")))) of
                                    true -> "i32-vec";
                                    false -> case (((Argc =:= 1) andalso (Hn =:= "u8-vec-from-list")) orelse
                                        ((Argc =:= 2) andalso
                                            al_truthy(xa_str_in(Hn, "u8-vec-make", "ffi-read-bytes", "sys-fd-read-bytes")))) of
                                        true -> "u8-vec";
                                        false -> case (((Argc =:= 2) andalso
                                                al_truthy(xa_str_in(Hn, "vec-append", "vec-push", "vec-take", "vec-drop"))) orelse
                                            ((Argc =:= 3) andalso (Hn =:= "vec-sub")) orelse
                                            ((Argc =:= 1) andalso (Hn =:= "vec-tail"))) of
                                            true -> "!vecx";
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
    end.

%% Recognizes fresh-allocating vector/SIMD builtins that only borrow all their input arguments read-only.
xa_uq_fresh_ro_p(Hn, Argc) ->
    case case (Argc =:= 2) of
        true ->
            xa_str_in(
                Hn,
                "f64-vec-add",
                "f64-vec-mul",
                "f64-vec-scale",
                "f32-vec-add",
                "f32-vec-scale",
                "i32-vec-add",
                "vec-append",
                "vec-take",
                "vec-drop"
            );
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (((Argc =:= 3) andalso (Hn =:= "vec-sub")) orelse ((Argc =:= 1) andalso (Hn =:= "vec-tail")))
    end.

%% Index of the packed vector an in-place SIMD builtin updates while only borrowing its other arguments (the f32
%% gather-dot builtins update their trailing out f64-vec, the f64 beam builtins and beam step their leading f64-vec,
%% the diversity selection its leading i32-vec and `u8-vec-blit-2d` its destination u8-vec), else -1.
xa_uq_ro_upd_idx(Hn, Argc) ->
    case ((Argc =:= 8) andalso (Hn =:= "f32-vec-dot-batch")) of
        true -> 7;
        false -> case ((Argc =:= 9) andalso (Hn =:= "ext-bytes-f32-dot-batch")) of
            true -> 8;
            false -> case ((Argc =:= 4) andalso (Hn =:= "ext-bytes-f32-beam-search")) of
                true -> 3;
                false -> case ((Argc =:= 9) andalso (Hn =:= "u8-vec-png-unfilter-row")) of
                    true -> 2;
                    false -> case (((Argc =:= 8) andalso (Hn =:= "u8-vec-byte-op")) orelse
                        ((Argc =:= 6) andalso al_truthy(xa_str_in(Hn, "i32-vec-vp8l-xform", "u8-vec-vp8-lpf")))) of
                        true -> 1;
                        false -> case (((Argc =:= 8) andalso
                                al_truthy(xa_str_in(Hn, "u8-vec-blit-2d", "u8-vec-macc-u8", "u8-vec-resample-h", "u8-vec-resample-v16"))) orelse
                            ((Argc =:= 7) andalso
                                al_truthy(xa_str_in(
                                    Hn,
                                    "u8-vec-deinterleave",
                                    "u8-vec-interleave",
                                    "secret-slot-aead-seal-into",
                                    "secret-slot-aead-open-into",
                                    "i32-vec-argon2-fill-block",
                                    "i64-vec-jpeg-fdct8x8"
                                ))) orelse
                            ((Argc =:= 6) andalso al_truthy(xa_str_in(Hn, "u8-vec-lut256", "u8-vec-swizzle4"))) orelse
                            ((Argc =:= 5) andalso al_truthy(xa_str_in(Hn, "u8-vec-copy", "i32-vec-jpeg-idct8x8")))) of
                            true -> 0;
                            false -> case ((Argc =:= 7) andalso (Hn =:= "f32-vec-dot-rows")) of
                                true -> 6;
                                false -> case ((Argc =:= 6) andalso al_truthy(xa_str_in(Hn, "u8-vec-hamming-rows", "u8-vec-adc-rows"))) of
                                    true -> 5;
                                    false -> case (((Argc =:= 4) andalso (Hn =:= "f64-beam-reset")) orelse
                                        ((Argc =:= 7) andalso (Hn =:= "f64-beam-merge")) orelse
                                        ((Argc =:= 2) andalso (Hn =:= "f64-beam-pop")) orelse
                                        ((Argc =:= 3) andalso (Hn =:= "f64-beam-sort")) orelse
                                        ((Argc =:= 10) andalso (Hn =:= "f32-vec-rng-select")) orelse
                                        ((Argc =:= 10) andalso (Hn =:= "f32-beam-step")) orelse
                                        ((Argc =:= 10) andalso (Hn =:= "f32-beam-search")) orelse
                                        ((Argc =:= 4) andalso al_truthy(xa_str_in(Hn, "i64-vec-ntt", "i64-vec-pqmul", "i64-vec-ecc")))) of
                                        true -> 0;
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

%% Arguments of a call except the one at index tidx, in order.
xa_uq_drop_nth(Args, Tidx, I, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false -> case (I =:= Tidx) of
            true -> xa_uq_drop_nth(al_cdr(Args), Tidx, (I + 1), Acc);
            false -> xa_uq_drop_nth(al_cdr(Args), Tidx, (I + 1), al_cons(al_car(Args), Acc))
        end
    end.

%% Borrow pairs `bs` without those naming variable `nm`, in order.
xa_uq_drop_borrow_nm(Bs, Nm, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_cdr(al_car(Bs)) =:= Nm) of
            true -> xa_uq_drop_borrow_nm(al_cdr(Bs), Nm, Acc);
            false -> xa_uq_drop_borrow_nm(al_cdr(Bs), Nm, al_cons(al_car(Bs), Acc))
        end
    end.

%% Borrows the sibling arguments `ro` of an xa-uq-ro-upd-idx updater must keep alive. `u8-vec-blit-2d` and
%% `u8-vec-copy` may also read their own bare-symbol destination as the source (an in-place move/scroll): the runtime
%% reads every source byte before the call's writes reach it, so that borrow is exempt from the consumed-in-sibling check.
xa_uq_ro_upd_borrows(Hn, Ro, Targ, Env) ->
    Bs = xa_uq_collect_ro_borrows(Ro, Env, nil),
    case (al_truthy(xa_str_in(
            Hn,
            "u8-vec-blit-2d",
            "u8-vec-copy",
            "u8-vec-byte-op",
            "u8-vec-lut256",
            "u8-vec-swizzle4",
            "u8-vec-deinterleave",
            "u8-vec-interleave",
            "u8-vec-macc-u8",
            "u8-vec-png-unfilter-row",
            "i32-vec-vp8l-xform",
            "i64-vec-jpeg-fdct8x8",
            "secret-slot-aead-seal-into",
            "secret-slot-aead-open-into",
            "i32-vec-argon2-fill-block"
        )) andalso
        is_atom(Targ) andalso
        (not (Targ =:= nil orelse Targ =:= []))) of
        true -> xa_uq_drop_borrow_nm(Bs, al_str(Targ), nil);
        false -> Bs
    end.

%% Evaluates an xa-uq-ro-upd-idx updater: borrow the other arguments read-only, then consume the updated packed vector
%% (uniqueness flows to the result, as for `f64-vec-axpy`) and reject a borrowed `!T` consumed by that target.
xa_uq_eval_ro_upd(Hn, Args, Tidx, Env, Dead, Uid, Kstk, State) ->
    Ro = xa_uq_drop_nth(Args, Tidx, 0, nil),
    Targ = al_nth(Tidx, Args),
    Bs = xa_uq_ro_upd_borrows(Hn, Ro, Targ, Env),
    K3 = case (Bs =:= nil orelse Bs =:= []) of
        true -> Kstk;
        false -> al_cons(['chk-borrows', Bs], Kstk)
    end,
    K2 = al_cons(['ro-upd-done', Env, xa_air_l_ro_upd_base(Hn), Hn], K3),
    xa_uq_eval_ro_args_loop(Ro, Env, Dead, Uid, al_cons(['ro-upd-target', Targ, Env], K2), State).

%% Maps an in-place container updater (`*-vec-set`, `f64-vec-axpy`, `map-put`, `map-del`, `put`) to the `!T`
%% base type it returns.
xa_uq_upd_result_base(Hn, Vbase) ->
    case (Hn =:= "i64-vec-set") of
        true -> "i64-vec";
        false -> case ((Hn =:= "f64-vec-set") orelse (Hn =:= "f64-vec-axpy") orelse (Hn =:= "ffi-read-f64-vec-into!")) of
            true -> "f64-vec";
            false -> case (Hn =:= "f32-vec-set") of
                true -> "f32-vec";
                false -> case (Hn =:= "i32-vec-set") of
                    true -> "i32-vec";
                    false -> case al_truthy(xa_str_in(
                        Hn,
                        "u8-vec-set",
                        "u8-vec-set-u16",
                        "u8-vec-set-u32",
                        "u8-vec-set-u56",
                        "u8-vec-copy-str",
                        "u8-vec-copy-str-2d",
                        "u8-vec-fill"
                    )) of
                        true -> "u8-vec";
                        false -> case (Hn =:= "vec-set") of
                            true -> "vec";
                            false -> case ((Hn =:= "map-put") orelse (Hn =:= "map-del") orelse (Hn =:= "del")) of
                                true -> "map";
                                false -> Vbase
                            end
                        end
                    end
                end
            end
        end
    end.

%% Returns the argument index of the consumed container target for an in-place updater (`2` for
%% `f64-vec-axpy`, `0` for `*-set`/`put`/`del`, else `-1`).
xa_uq_upd_target_idx(Hn, Argc) ->
    case (al_truthy(xa_strbuf_update_p(Hn, Argc)) orelse ((Argc =:= 1) andalso (Hn =:= "strbuf-clear!"))) of
        true -> 0;
        false -> case ((Argc =:= 3) andalso (Hn =:= "f64-vec-axpy")) of
            true -> 2;
            false -> case (((Argc =:= 3) andalso
                    ((Hn =:= "put") orelse
                        (Hn =:= "vec-set") orelse
                        (Hn =:= "i64-vec-set") orelse
                        (Hn =:= "f64-vec-set") orelse
                        (Hn =:= "f32-vec-set") orelse
                        (Hn =:= "i32-vec-set") orelse
                        (Hn =:= "u8-vec-set") orelse
                        (Hn =:= "u8-vec-set-u16") orelse
                        (Hn =:= "u8-vec-set-u32") orelse
                        (Hn =:= "u8-vec-set-u56") orelse
                        (Hn =:= "u8-vec-copy-str") orelse
                        (Hn =:= "map-put") orelse
                        (Hn =:= "ffi-read-f64-vec-into!"))) orelse
                ((Argc =:= 4) andalso (Hn =:= "u8-vec-fill")) orelse
                ((Argc =:= 5) andalso (Hn =:= "u8-vec-copy-str-2d")) orelse
                ((Argc =:= 2) andalso ((Hn =:= "map-del") orelse (Hn =:= "del")))) of
                true -> 0;
                false -> -1
            end
        end
    end.

%% Looks up a variable in the uniqueness env, rejecting use-after-consume and closure capture, returning
%% `'shared` on borrow or `'uvar` on move.
xa_uq_sym_readable_ent(Nm, BorrowP, Env, Dead) ->
    Hit = xa_avl_get(Nm, xa_uq_env_vars(Env)),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> shared;
        false ->
            Ent = al_cdr(Hit),
            Ubase = al_nth(0, Ent),
            case ((Ubase =:= nil orelse Ubase =:= []) orelse al_truthy(xa_bor_slot_p(Ubase))) of
                true ->
                    case (Ubase =:= nil orelse Ubase =:= []) of
                        true -> shared;
                        false -> xa_bor_read(Nm, Ubase, al_nth(3, Ent), BorrowP, Env)
                    end;
                false ->
                    Vbld = al_nth(1, Ent),
                    Vbad = al_nth(2, Ent),
                    Vuid = al_nth(3, Ent),
                    case al_truthy(xa_uq_dead_has_p(Vuid, Dead)) of
                        true -> error((case al_truthy(BorrowP) of
    true -> "Uniqueness error: use after consume of ";
    false -> "Uniqueness error: aliased/double use of unique variable "
end ++ Nm));
                        false -> case (Vuid < xa_uq_env_lamfloor(Env)) of
                            true -> error(("Uniqueness error: cannot capture unique variable in closure: " ++ Nm));
                            false -> case al_truthy(BorrowP) of
                                true -> shared;
                                false -> [uvar, Ubase, Vuid, Nm, Vbld, Vbad]
                            end
                        end
                    end
            end
    end.

%% Tests whether a function's parameter-uniqueness list contains at least one `!T` parameter (a base string; a
%% `(bor . base)` borrow slot never counts, so a borrowing function stays first-class and host-callable).
xa_uq_any_nonnull_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case is_list(al_car(Xs)) of
            true -> true;
            false -> xa_uq_any_nonnull_p(al_cdr(Xs))
        end
    end.

%% Looks up a function's uniqueness signature in `utbl` (trying exact name then lowercased name).
xa_uq_utbl_get(Fname, Utbl) ->
    H = xa_sb_get(Fname, Utbl),
    case (H =:= nil orelse H =:= []) of
        true -> xa_sb_get(string:lowercase(Fname), Utbl);
        false -> H
    end.

%% Checks whether a named function requires any `!unique` parameter in `utbl`.
xa_uq_has_uniq_param_p(Fname, State) ->
    Uhit = xa_uq_utbl_get(Fname, al_nth(1, State)),
    case (not (Uhit =:= nil orelse Uhit =:= [])) of
        true ->
            case (not al_null(al_cdr(Uhit))) of
                true ->
                    xa_uq_any_nonnull_p(al_car(al_cdr(Uhit)));
                false -> nil
            end;
        false -> nil
    end.

%% Rejects first-class value references to functions with `!unique` parameters (which cannot be checked
%% across `funcall`/`apply`).
xa_uq_chk_fn_val(Sym, Env, State) ->
    Nm = al_str(Sym),
    case (al_null(xa_sb_has_p(Nm, xa_uq_env_vars(Env))) andalso
        al_truthy(xa_uq_has_uniq_param_p(Nm, State))) of
        true -> error(("Uniqueness error: function with !unique parameter cannot escape as a first-class value or be called via funcall/apply: " ++ Nm));
        false -> true
    end.

%% Rejects `(function 'fn)` references to functions with `!unique` parameters.
xa_uq_chk_quote_fn(Arg, Env, State) ->
    case ((is_list(Arg) andalso Arg =/= []) andalso
        is_atom(al_car(Arg)) andalso
        (al_str(al_car(Arg)) =:= "quote") andalso
        al_pairp(al_cdr(Arg)) andalso
        is_atom(al_nth(1, Arg))) of
        true ->
            Qnm = al_str(al_nth(1, Arg)),
            case al_truthy(xa_uq_has_uniq_param_p(Qnm, State)) of
                true -> error(("Uniqueness error: function with !unique parameter cannot escape as a first-class value or be called via funcall/apply: " ++ Qnm));
                false -> true
            end;
        false -> true
    end.

%% Evaluates a sequence of forms in the uniqueness checker, forwarding only the final form's ownership result.
xa_uq_eval_seq(Forms, Env, Dead, Uid, Kstk, State) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> xa_uq_cont(shared, Dead, Uid, Kstk, State);
        false -> case al_null(al_cdr(Forms)) of
            true -> xa_uq_eval(al_car(Forms), nil, Env, Dead, Uid, Kstk, State);
            false -> xa_uq_eval(al_car(Forms), nil, Env, Dead, Uid, al_cons([seq, al_cdr(Forms), Env], Kstk), State)
        end
    end.

%% Core explicit-stack affine/linear uniqueness checker evaluating literals, variable borrows/moves, and
%% special/call forms.
xa_uq_eval(Expr, BorrowP, Env, Dead, Uid, Kstk, State) ->
    case ((Expr =:= nil orelse Expr =:= []) orelse
        is_number(Expr) orelse
        is_list(Expr) orelse
        (Expr =:= true)) of
        true -> xa_uq_cont(shared, Dead, Uid, Kstk, State);
        false -> case is_atom(Expr) of
            true -> _Fchk = xa_uq_chk_fn_val(Expr, Env, State),
            xa_uq_cont(xa_uq_sym_readable_ent(al_str(Expr), BorrowP, Env, Dead), Dead, Uid, Kstk, State);
            false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                true -> xa_uq_cont(shared, Dead, Uid, Kstk, State);
                false -> Hd = al_car(Expr),
                Args = al_cdr(Expr),
                case al_null(is_atom(Hd)) of
                    true -> xa_uq_eval_fn_args(Expr, 0, nil, nil, Env, Dead, Uid, Kstk, State);
                    false ->
                        Hn = al_str(Hd),
                        case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                            true -> xa_uq_cont(shared, Dead, Uid, Kstk, State);
                            false -> xa_uq_eval_form(Hn, Args, BorrowP, Env, Dead, Uid, Kstk, State)
                        end
                end
            end
        end
    end.

%% Recognizes compiler-generated `(__xa_par_ref gsym idx)` extraction forms inside `par-let` to restore `!T`
%% fresh ownership.
xa_uq_par_ref_form_p(Rhs) ->
    ((is_list(Rhs) andalso Rhs =/= []) andalso
        is_atom(al_car(Rhs)) andalso
        (al_str(al_car(Rhs)) =:= "__xa_par_ref") andalso
        al_pairp(al_cdr(Rhs)) andalso
        is_atom(al_car(al_cdr(Rhs))) andalso
        al_pairp(al_cdr(al_cdr(Rhs))) andalso
        is_number(al_car(al_cdr(al_cdr(Rhs)))) andalso
        al_null(al_cdr(al_cdr(al_cdr(Rhs))))).

%% Special-form dispatcher for the uniqueness checker handling `__xa_uniq`, `with-arena`, `let*`, `mv-let`,
%% `lambda`, loops, branches, and calls.
xa_uq_eval_form(Hn, Args, BorrowP, Env, Dead, Uid, Kstk, State) ->
    case (Hn =:= "__xa_uniq") of
        true -> Ubase = case (is_list(Args) andalso Args =/= []) of
            true -> al_car(Args);
            false -> nil
        end,
        Rhs = case al_pairp(al_cdr(Args)) of
            true -> al_nth(1, Args);
            false -> nil
        end,
        case al_truthy(xa_cc_copy_tag_p(xa_nth_safe(2, Args))) of
            true -> xa_uq_eval(Rhs, nil, Env, Dead, Uid, al_cons(['ret-fresh', Ubase], Kstk), State);
            false -> case ((Ubase =:= nil orelse Ubase =:= []) andalso (xa_nth_safe(2, Args) =:= 'cc-borrow')) of
                true -> xa_uq_eval(Rhs, true, Env, Dead, Uid, al_cons(['ret-shared'], Kstk), State);
                false -> case (Ubase =:= nil orelse Ubase =:= []) of
                    true -> case al_pairp(al_cdr(Args)) of
                        true -> xa_uq_eval(Rhs, BorrowP, Env, Dead, Uid, Kstk, State);
                        false -> xa_uq_cont(shared, Dead, Uid, Kstk, State)
                    end;
                    false -> case (al_pairp(al_cdr(Args)) andalso al_truthy(xa_uq_par_ref_form_p(Rhs))) of
                        true -> xa_uq_eval_ro_args(al_cdr(Rhs), Env, Dead, Uid, al_cons(['ret-fresh', Ubase], Kstk), State);
                        false -> xa_uq_eval(Rhs, nil, Env, Dead, Uid, al_cons(['uniq-cast', Ubase, Env], Kstk), State)
                    end
                end
            end
        end;
        false -> case (Hn =:= "progn") of
            true -> xa_uq_eval_seq(Args, Env, Dead, Uid, Kstk, State);
            false -> case (Hn =:= "with-arena") of
                true -> Aenv = [xa_uq_env_vars(Env), xa_uq_env_ldepth(Env), (xa_uq_env_adepth(Env) + 1), xa_uq_env_lamfloor(Env)],
                xa_uq_eval_seq(Args, Aenv, Dead, Uid, Kstk, State);
                false -> case (Hn =:= "let") of
                    true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                        true -> xa_uq_cont(shared, Dead, Uid, Kstk, State);
                        false -> xa_uq_eval_let(al_car(Args), al_cdr(Args), Env, Dead, Uid, Kstk, State)
                    end;
                    false -> case (Hn =:= "let*") of
                        true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                            true -> xa_uq_cont(shared, Dead, Uid, Kstk, State);
                            false -> xa_uq_eval_letstar(al_car(Args), al_cdr(Args), Env, Dead, Uid, Kstk, State)
                        end;
                        false -> case (Hn =:= "mv-let") of
                            true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                al_null(al_pairp(al_cdr(Args))) orelse
                                al_null(al_pairp(al_cdr(al_cdr(Args))))) of
                                true -> xa_uq_cont(shared, Dead, Uid, Kstk, State);
                                false ->
                                    xa_uq_eval(
                                        al_nth(1, Args),
                                        nil,
                                        Env,
                                        Dead,
                                        Uid,
                                        al_cons([mvlet, al_car(Args), al_cdr(al_cdr(Args)), Env], Kstk),
                                        State
                                    )
                            end;
                            false -> case (Hn =:= "lambda") of
                                true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                    true -> xa_uq_cont(shared, Dead, Uid, Kstk, State);
                                    false ->
                                        Lh = xa_parse_lambda_hdr(Args),
                                        Ps = al_nth(0, Lh),
                                        _Lchk = case al_truthy(al_cdr(xa_parse_param_uniques(Ps, nil, nil))) of
                                            true -> error("Uniqueness error: lambda cannot have !unique parameters");
                                            false -> true
                                        end,
                                        Pnames = al_nth(1, Lh),
                                        Pr = xa_uq_bind_shared_list(
                                            Pnames,
                                            xa_uq_env_vars(Env),
                                            xa_uq_env_ldepth(Env),
                                            xa_uq_env_adepth(Env),
                                            Uid
                                        ),
                                        Lenv = [al_car(Pr), xa_uq_env_ldepth(Env), xa_uq_env_adepth(Env), Uid],
                                        xa_uq_eval_seq(al_nth(4, Lh), Lenv, Dead, al_cdr(Pr), al_cons(['lambda-done'], Kstk), State)
                                end;
                                false -> case (Hn =:= "__xa_while") of
                                    true -> Wenv = [xa_uq_env_vars(Env), (xa_uq_env_ldepth(Env) + 1), xa_uq_env_adepth(Env), xa_uq_env_lamfloor(Env)],
                                    case al_null((is_list(Args) andalso Args =/= [])) of
                                        true -> xa_uq_cont(shared, Dead, Uid, Kstk, State);
                                        false ->
                                            Tst = al_car(Args),
                                            xa_uq_eval(
                                                Tst,
                                                is_atom(Tst),
                                                Wenv,
                                                Dead,
                                                Uid,
                                                al_cons(['while-body', al_cdr(Args), Wenv], Kstk),
                                                State
                                            )
                                    end;
                                    false -> case (Hn =:= "if") of
                                        true -> xa_uq_eval_if(Args, Env, Dead, Uid, Kstk, State);
                                        false -> case (Hn =:= "cond") of
                                            true -> xa_uq_eval_cond(Args, Env, Dead, al_cdr(Dead), nil, err, Uid, Kstk, State);
                                            false -> case (Hn =:= "case") of
                                                true -> xa_uq_eval_case(Args, Env, Dead, Uid, Kstk, State);
                                                false -> case (Hn =:= "and") of
                                                    true -> xa_uq_eval_andor(true, Args, BorrowP, Env, Dead, Uid, Kstk, State);
                                                    false -> case (Hn =:= "or") of
                                                        true -> xa_uq_eval_andor(nil, Args, nil, Env, Dead, Uid, Kstk, State);
                                                        false -> case (Hn =:= "__xa_setq") of
                                                            true -> xa_uq_eval_setq(Args, Env, Dead, Uid, Kstk, State);
                                                            false -> case (Hn =:= "function") of
                                                                true -> _Fnchk = case (is_list(Args) andalso Args =/= []) of
                                                                    true ->
                                                                        case is_atom(al_car(Args)) of
                                                                            true -> xa_uq_chk_fn_val(al_car(Args), Env, State);
                                                                            false -> xa_uq_chk_quote_fn(al_car(Args), Env, State)
                                                                        end;
                                                                    false -> true
                                                                end,
                                                                xa_uq_cont(shared, Dead, Uid, Kstk, State);
                                                                false -> case ((Hn =:= "catch-return") orelse (Hn =:= "return-val") orelse (Hn =:= "values")) of
                                                                    true -> case (Hn =:= "return-val") of
                                                                        true -> xa_uq_eval_fn_args(Args, 0, nil, Hn, Env, Dead, Uid, al_cons(['ret-err'], Kstk), State);
                                                                        false -> xa_uq_eval_fn_args(Args, 0, nil, Hn, Env, Dead, Uid, al_cons(['drop-shared', Env], Kstk), State)
                                                                    end;
                                                                    false -> xa_uq_eval_call(Hn, Args, BorrowP, Env, Dead, Uid, Kstk, State)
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

%% Initiates parallel `let` uniqueness checking by evaluating initializers sequentially under outer `env`
%% before binding all vars.
xa_uq_eval_let(Bnds, Body, Env, Dead, Uid, Kstk, State) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> xa_uq_eval_seq(Body, Env, Dead, Uid, Kstk, State);
        false ->
            B0 = al_car(Bnds),
            case (al_null((is_list(B0) andalso B0 =/= [])) orelse al_null(al_pairp(al_cdr(B0)))) of
                true -> xa_uq_eval_let(al_cdr(Bnds), Body, Env, Dead, Uid, Kstk, State);
                false ->
                    xa_uq_eval(
                        al_nth(1, B0),
                        nil,
                        Env,
                        Dead,
                        Uid,
                        al_cons(['let-bnd', B0, nil, al_cdr(Bnds), Body, Env], Kstk),
                        State
                    )
            end
    end.

%% Initiates sequential `let*` uniqueness checking binding each initializer's ownership before evaluating the next.
xa_uq_eval_letstar(Bnds, Body, Env, Dead, Uid, Kstk, State) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> xa_uq_eval_seq(Body, Env, Dead, Uid, Kstk, State);
        false ->
            B0 = al_car(Bnds),
            case (al_null((is_list(B0) andalso B0 =/= [])) orelse al_null(al_pairp(al_cdr(B0)))) of
                true -> xa_uq_eval_letstar(al_cdr(Bnds), Body, Env, Dead, Uid, Kstk, State);
                false ->
                    xa_uq_eval(
                        al_nth(1, B0),
                        nil,
                        Env,
                        Dead,
                        Uid,
                        al_cons(['letstar-bnd', B0, al_cdr(Bnds), Body, Env], Kstk),
                        State
                    )
            end
    end.

%% Uniqueness checker step for `if`: borrows bare-symbol conditions and branches on the pre-branch `dead` state.
xa_uq_eval_if(Args, Env, Dead, Uid, Kstk, State) ->
    Argc = xa_list_len(Args),
    case ((Argc < 2) orelse (Argc > 3)) of
        true -> xa_uq_eval_fn_args(Args, 0, nil, nil, Env, Dead, Uid, al_cons(['drop-shared', Env], Kstk), State);
        false ->
            Tst = al_car(Args),
            Els = case (Argc =:= 3) of
                true -> al_nth(2, Args);
                false -> nil
            end,
            xa_uq_eval(
                Tst,
                is_atom(Tst),
                Env,
                Dead,
                Uid,
                al_cons(['if-thn', al_nth(1, Args), Els, (Argc =:= 3), Env], Kstk),
                State
            )
    end.

%% Uniqueness checker driver for `cond` threading test-consumed `dead` states and joining consumed uids across arms.
xa_uq_eval_cond(Cls, Env, Tdead, Rootuids, Accdead, Accval, Uid, Kstk, State) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true ->
            Fdead = case (Accdead =:= nil orelse Accdead =:= []) of
                true -> Tdead;
                false -> xa_uq_dead_join(al_cdr(Tdead), Rootuids, Accdead)
            end,
            xa_uq_cont(
                case (Accdead =:= nil orelse Accdead =:= []) of
                    true -> shared;
                    false -> xa_uq_join_vals(Accval, shared)
                end,
                Fdead,
                Uid,
                Kstk,
                State
            );
        false ->
            Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> xa_uq_eval_cond(al_cdr(Cls), Env, Tdead, Rootuids, Accdead, Accval, Uid, Kstk, State);
                false ->
                    Tst = al_car(Cl),
                    Hasb = al_pairp(al_cdr(Cl)),
                    Isdef = case al_truthy(Hasb) of
                        true ->
                            case al_null(al_cdr(Cls)) of
                                true ->
                                    xa_typ_cond_catch_all_p(Tst, xa_uq_env_vars(Env), al_nth(0, State));
                                false -> nil
                            end;
                        false -> nil
                    end,
                    xa_uq_eval(
                        Tst,
                        case al_truthy(Hasb) of
                            true -> is_atom(Tst);
                            false -> nil
                        end,
                        Env,
                        Tdead,
                        Uid,
                        al_cons(['cond-tst', Cl, al_cdr(Cls), Isdef, Env, Rootuids, Accdead, Accval], Kstk),
                        State
                    )
            end
    end.

%% Uniqueness checker entry for `case`: borrows bare-symbol keys before branching across arms via `xa-uq-eval-case-cls`.
xa_uq_eval_case(Args, Env, Dead, Uid, Kstk, State) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> xa_uq_cont(shared, Dead, Uid, Kstk, State);
        false ->
            Keye = al_car(Args),
            xa_uq_eval(
                Keye,
                is_atom(Keye),
                Env,
                Dead,
                Uid,
                al_cons(['case-key', al_cdr(Args), Env], Kstk),
                State
            )
    end.

%% Evaluates every `case` clause against the pre-branch `dead` state and joins their consumed sets and ownership values.
xa_uq_eval_case_cls(Cls, Hasdef, Predead, Accdead, Accval, Env, Uid, Kstk, State) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true ->
            Fdead = case (Accdead =:= nil orelse Accdead =:= []) of
                true -> Predead;
                false -> case al_truthy(Hasdef) of
                    true -> Accdead;
                    false -> xa_uq_dead_join(al_cdr(Predead), al_cdr(Predead), Accdead)
                end
            end,
            Fval = case (Accdead =:= nil orelse Accdead =:= []) of
                true -> shared;
                false -> case al_truthy(Hasdef) of
                    true -> Accval;
                    false -> xa_uq_join_vals(Accval, shared)
                end
            end,
            xa_uq_cont(Fval, Fdead, Uid, Kstk, State);
        false ->
            Cl = al_car(Cls),
            case (al_null((is_list(Cl) andalso Cl =/= [])) orelse al_null(al_pairp(al_cdr(Cl)))) of
                true -> xa_uq_eval_case_cls(al_cdr(Cls), Hasdef, Predead, Accdead, Accval, Env, Uid, Kstk, State);
                false ->
                    Nd = case Hasdef of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_case_is_def_head_p(al_car(Cl))
                    end,
                    xa_uq_eval_seq(
                        al_cdr(Cl),
                        Env,
                        Predead,
                        Uid,
                        al_cons(['case-cl', al_cdr(Cls), Nd, Predead, Accdead, Accval, Env], Kstk),
                        State
                    )
            end
    end.

%% Uniqueness checker step for short-circuiting `and`/`or` (borrowing prefix symbol tests in `and` and
%% joining consumed sets).
xa_uq_eval_andor(Isand, Args, BorrowP, Env, Dead, Uid, Kstk, State) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> xa_uq_cont(shared, Dead, Uid, Kstk, State);
        false -> case al_null(al_cdr(Args)) of
            true -> xa_uq_eval(
                al_car(Args),
                case al_truthy(Isand) of
                    true -> BorrowP;
                    false -> nil
                end,
                Env,
                Dead,
                Uid,
                Kstk,
                State
            );
            false -> E0 = al_car(Args),
            xa_uq_eval(
                E0,
                case al_truthy(Isand) of
                    true -> is_atom(E0);
                    false -> nil
                end,
                Env,
                Dead,
                Uid,
                al_cons([
                    andor,
                    Isand,
                    al_cdr(Args),
                    case al_truthy(Isand) of
                        true -> BorrowP;
                        false -> nil
                    end,
                    Env
                ], Kstk),
                State
            )
        end
    end.

%% Enforces `with-arena` outer-mutation bans and rejects assigning to `!unique` variables in `__xa_setq`.
xa_uq_eval_setq(Args, Env, Dead, Uid, Kstk, State) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> xa_uq_cont(shared, Dead, Uid, Kstk, State);
        false ->
            V = al_car(Args),
            case is_atom(V) of
                true -> Vn = al_str(V),
                Hit = xa_avl_get(Vn, xa_uq_env_vars(Env)),
                _Pchk = xa_borp_chk_setq(Vn, Hit, Kstk),
                case ((xa_uq_env_adepth(Env) > 0) andalso
                    ((Hit =:= nil orelse Hit =:= []) orelse (al_nth(2, al_cdr(Hit)) < xa_uq_env_adepth(Env)))) of
                    true -> error("with-arena forbids mutating outer/global state");
                    false -> case ((not (Hit =:= nil orelse Hit =:= [])) andalso al_truthy(xa_bor_slot_p(al_nth(0, al_cdr(Hit))))) of
                        true -> xa_bor_err_slot(Vn, al_nth(0, al_cdr(Hit)), "be assigned");
                        false -> case ((not (Hit =:= nil orelse Hit =:= [])) andalso (not al_null(al_nth(0, al_cdr(Hit))))) of
                            true -> error(("Uniqueness error: cannot assign to unique variable " ++ Vn));
                            false -> case al_pairp(al_cdr(Args)) of
                                true -> xa_uq_eval(al_nth(1, Args), nil, Env, Dead, Uid, al_cons(['drop-shared', Env, setq], Kstk), State);
                                false -> xa_uq_cont(shared, Dead, Uid, Kstk, State)
                            end
                        end
                    end
                end;
                false -> case al_pairp(al_cdr(Args)) of
                    true -> xa_uq_eval(al_nth(1, Args), nil, Env, Dead, Uid, al_cons(['drop-shared', Env, setq], Kstk), State);
                    false -> xa_uq_cont(shared, Dead, Uid, Kstk, State)
                end
            end
    end.

%% Evaluates call arguments left-to-right in the uniqueness checker, validating each `!T` parameter slot via `call-arg`;
%% a bare symbol lent to a `&` borrow slot is read in borrow mode, so a lent `!T` variable stays owned.
xa_uq_eval_fn_args(Args, Idx, Pu, Fname, Env, Dead, Uid, Kstk, State) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> xa_uq_cont(shared, Dead, Uid, Kstk, State);
        false ->
            Pt = case (Pu =:= nil orelse Pu =:= []) of
                true -> nil;
                false -> al_car(Pu)
            end,
            Rpu = case (Pu =:= nil orelse Pu =:= []) of
                true -> nil;
                false -> al_cdr(Pu)
            end,
            A0 = case al_truthy(xa_bor_slot_p(Pt)) of
                true -> al_car(xa_nt_unproj_args([al_car(Args)], xa_nth_safe(4, State), xa_uq_env_vars(Env), nil));
                false -> al_car(Args)
            end,
            xa_uq_eval(
                A0,
                case al_truthy(xa_bor_slot_p(Pt)) of true -> is_atom(A0); false -> nil end,
                Env,
                Dead,
                Uid,
                al_cons(['call-arg', Pt, al_cdr(Args), (Idx + 1), Rpu, Fname, Env], Kstk),
                State
            )
    end.

%% Collects `(vuid . var-name)` pairs for every bare-symbol `!T` argument borrowed by a call so sibling args cannot consume them.
xa_uq_collect_ro_borrows(Args, Env, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Acc;
        false ->
            A0 = al_car(Args),
            case is_atom(A0) of
                true ->
                    Nm = al_str(A0),
                    Hit = xa_avl_get(Nm, xa_uq_env_vars(Env)),
                    case ((not (Hit =:= nil orelse Hit =:= [])) andalso (not al_null(al_nth(0, al_cdr(Hit))))) of
                        true -> xa_uq_collect_ro_borrows(al_cdr(Args), Env, al_cons(al_cons(al_nth(3, al_cdr(Hit)), Nm), Acc));
                        false -> xa_uq_collect_ro_borrows(al_cdr(Args), Env, Acc)
                    end;
                false -> xa_uq_collect_ro_borrows(al_cdr(Args), Env, Acc)
            end
    end.

%% Verifies that no `!T` variable borrowed by an earlier argument of a call was consumed by a later sibling argument.
xa_uq_check_borrows(Borrows, Dead) ->
    case (Borrows =:= nil orelse Borrows =:= []) of
        true -> true;
        false ->
            B = al_car(Borrows),
            case al_truthy(xa_uq_dead_has_p(al_car(B), Dead)) of
                true -> error(("Uniqueness error: cannot consume borrowed unique variable " ++ (al_cdr(B) ++ " in sibling argument")));
                false -> xa_uq_check_borrows(al_cdr(Borrows), Dead)
            end
    end.

%% Evaluates read-only builtin arguments, borrowing bare-symbol `!T` variables while rejecting consumption in sibling args.
xa_uq_eval_ro_args_loop(Args, Env, Dead, Uid, Kstk, State) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> xa_uq_cont(shared, Dead, Uid, Kstk, State);
        false ->
            A0 = al_car(Args),
            xa_uq_eval(A0, is_atom(A0), Env, Dead, Uid, al_cons(['ro-arg', al_cdr(Args), Env], Kstk), State)
    end.

%% Entry point for read-only builtin argument evaluation that guards all borrowed `!T` symbols against sibling consumption.
xa_uq_eval_ro_args(Args0, Env, Dead, Uid, Kstk, State) ->
    Args = xa_nt_unproj_args(Args0, xa_nth_safe(4, State), xa_uq_env_vars(Env), nil),
    Bs = xa_uq_collect_ro_borrows(Args, Env, nil),
    xa_uq_eval_ro_args_loop(
        Args,
        Env,
        Dead,
        Uid,
        case (Bs =:= nil orelse Bs =:= []) of
            true -> Kstk;
            false -> al_cons(['chk-borrows', Bs], Kstk)
        end,
        State
    ).

%% Evaluates `(vec-push v x)`: borrows only the receiver `v` read-only (a newtype field projection `(buf-val b)`
%% borrows its owner `b`), treats the pushed element `x` as a storing position (rejecting `&T` borrows and consuming
%% `!T` owners), guards `v` against sibling consumption, and returns fresh.
xa_uq_eval_vec_push(Bhn, Args, Env, Dead, Uid, Kstk, State) ->
    RoArg = xa_nt_unproj_args([al_nth(0, Args)], xa_nth_safe(4, State), xa_uq_env_vars(Env), nil),
    Bs = xa_uq_collect_ro_borrows(RoArg, Env, nil),
    Rbase = xa_uq_vecx_res_base(Args, Env),
    K1 = al_cons(['ret-fresh', Rbase], Kstk),
    K2 = case (Bs =:= nil orelse Bs =:= []) of
        true -> K1;
        false -> al_cons(['chk-borrows', Bs], K1)
    end,
    xa_uq_eval_ro_args_loop(
        RoArg,
        Env,
        Dead,
        Uid,
        al_cons(['call-arg', nil, [al_nth(1, Args)], 1, nil, Bhn, Env], K2),
        State
    ).

%% Call dispatcher for the uniqueness checker handling parallel ops, user fns with `!T` params/returns,
%% read-only borrows, updaters, and fresh constructors.
xa_uq_eval_call(Hn, Args, BorrowP, Env, Dead, Uid, Kstk, State) ->
    case (al_truthy(xa_nt_cast_head_p(Hn)) andalso al_pairp(al_cdr(Args))) of
        true -> xa_uq_eval(al_nth(1, Args), BorrowP, Env, Dead, Uid, Kstk, State);
        false -> case (Hn =:= "__xa_par_vec") of
            true -> xa_uq_eval_fn_args(Args, 0, nil, Hn, Env, Dead, Uid, al_cons(['ret-fresh', "vec"], Kstk), State);
            false -> case (Hn =:= "__xa_par_ref") of
                true -> case (xa_list_len(Args) =:= 2) of
                    true -> xa_uq_eval_ro_args(Args, Env, Dead, Uid, Kstk, State);
                    false -> xa_uq_eval_fn_args(Args, 0, nil, Hn, Env, Dead, Uid, al_cons(['ret-shared'], Kstk), State)
                end;
                false -> case ((Hn =:= "__xa_par_run") andalso al_truthy(xa_borp_shape_p(Args))) of
                    true -> xa_borp_eval(Args, Env, Dead, Uid, Kstk, State);
                    false -> case ((Hn =:= "__xa_par_run") orelse (Hn =:= "__xa_future")) of
                        true -> xa_uq_eval_fn_args(Args, 0, nil, Hn, Env, Dead, Uid, al_cons(['ret-shared'], Kstk), State);
                        false -> IsBi = xa_bi_alias_p(Hn),
                        Bhn = case al_truthy(IsBi) of
                            true -> xa_bi_name(Hn);
                            false -> Hn
                        end,
                        Vars = xa_uq_env_vars(Env),
                        Funs = al_nth(0, State),
                        case ((IsBi =:= nil orelse IsBi =:= []) andalso (not al_null(xa_sb_has_p(Hn, Vars)))) of
                            true ->
                                _Chk = xa_uq_sym_readable_ent(Hn, nil, Env, Dead),
                                xa_uq_eval_fn_args(Args, 0, nil, Bhn, Env, Dead, Uid, al_cons(['ret-shared'], Kstk), State);
                            false ->
                                Stypes = xa_nth_safe(4, State),
                                case (((Bhn =:= "map-get-or") orelse (Bhn =:= "get-or") orelse (Bhn =:= "vec-get-or")) andalso
                                    (xa_list_len(Args) =:= 3) andalso
                                    (al_truthy(IsBi) orelse
                                        (Stypes =:= nil orelse Stypes =:= []) orelse
                                        al_null(xa_sb_get_val((" ?user_std:" ++ Bhn), Stypes)))) of
                                    true ->
                                        RoPair = [al_car(xa_nt_unproj_args([al_nth(0, Args)], Stypes, Vars, nil)) | [al_nth(1, Args)]],
                                        Bs = xa_uq_collect_ro_borrows(RoPair, Env, nil),
                                        K1 = al_cons(['ret-shared'], Kstk),
                                        K2 = case (Bs =:= nil orelse Bs =:= []) of
                                            true -> K1;
                                            false -> al_cons(['chk-borrows', Bs], K1)
                                        end,
                                        xa_uq_eval_ro_args_loop(
                                            RoPair,
                                            Env,
                                            Dead,
                                            Uid,
                                            al_cons(['call-arg', nil, [al_nth(2, Args)], 2, nil, Bhn, Env], K2),
                                            State
                                        );
                                    false ->
                                        Frec = case al_truthy(IsBi) of
                                            true -> nil;
                                            false ->
                                                Fh0 = xa_sb_get_val(Hn, Funs),
                                                case (Fh0 =:= nil orelse Fh0 =:= []) of
                                                    true -> xa_sb_get_val(string:lowercase(Hn), Funs);
                                                    false -> Fh0
                                                end
                                        end,
                                        case (not (Frec =:= nil orelse Frec =:= [])) of
                                            true ->
                                                Utbl = al_nth(1, State),
                                                Uhit = xa_uq_utbl_get(Hn, Utbl),
                                                Pu = case ((Uhit =:= nil orelse Uhit =:= []) orelse al_null(al_cdr(Uhit))) of
                                                    true -> nil;
                                                    false -> al_car(al_cdr(Uhit))
                                                end,
                                                Ru = case ((Uhit =:= nil orelse Uhit =:= []) orelse al_null(al_cdr(Uhit))) of
                                                    true -> nil;
                                                    false -> al_cdr(al_cdr(Uhit))
                                                end,
                                                Bs_1 = xa_bor_collect_lent(xa_nt_unproj_args(Args, xa_nth_safe(4, State), Vars, nil), Pu, Env, nil),
                                                K1_1 = al_cons(['ret-fn', Ru], Kstk),
                                                xa_uq_eval_fn_args(
                                                    Args,
                                                    0,
                                                    Pu,
                                                    Hn,
                                                    Env,
                                                    Dead,
                                                    Uid,
                                                    case (Bs_1 =:= nil orelse Bs_1 =:= []) of
                                                        true -> K1_1;
                                                        false -> al_cons(['chk-borrows', Bs_1], K1_1)
                                                    end,
                                                    State
                                                );
                                            false ->
                                                Argc = xa_list_len(Args),
                                                case ((Bhn =:= "error") orelse (Bhn =:= "__xa_contract_fail")) of
                                                    true -> xa_uq_eval_fn_args(Args, 0, nil, Bhn, Env, Dead, Uid, al_cons(['ret-err'], Kstk), State);
                                                    false -> case ((Argc =:= 2) andalso (Bhn =:= "vec-make")) of
                                                        true -> xa_uq_eval_fn_args(
                                                            [al_car(Args)],
                                                            0,
                                                            nil,
                                                            Bhn,
                                                            Env,
                                                            Dead,
                                                            Uid,
                                                            al_cons(['vmk-init', al_nth(1, Args), Env], Kstk),
                                                            State
                                                        );
                                                        false -> case ((Argc =:= 2) andalso (Bhn =:= "vec-push")) of
                                                            true -> xa_uq_eval_vec_push(Bhn, Args, Env, Dead, Uid, Kstk, State);
                                                            false -> case al_truthy(xa_uq_apply_vec_p(Bhn, Args, Env, State)) of
                                                                true -> xa_uq_eval_fn_args(Args, 0, nil, Bhn, Env, Dead, Uid, al_cons(['ret-fresh', "vec"], Kstk), State);
                                                                false -> case (((Argc =:= 1) andalso al_truthy(xa_uq_ro_1arg_p(Bhn))) orelse
                                                                    ((Argc =:= 2) andalso al_truthy(xa_uq_ro_2arg_p(Bhn))) orelse
                                                                    ((Argc =:= 3) andalso
                                                                        al_truthy(xa_str_in(Bhn, "u8-vec-find", "__xa_raw_f64_struct_p", "__xa_raw_i64_struct_p"))) orelse
                                                                    ((Argc =:= 4) andalso
                                                                        al_truthy(xa_str_in(
                                                                            Bhn,
                                                                            "crc32c-u8-vec",
                                                                            "crc32-ieee-u8-vec",
                                                                            "adler32-update",
                                                                            "ext-bytes-f32-dot-at",
                                                                            "ext-bytes-f32-l2-at"
                                                                        ))) orelse
                                                                    ((Argc =:= 5) andalso
                                                                        al_truthy(xa_str_in(Bhn, "fd-pwrite-u8", "fd-pwrite-u8-slice", "f32-vec-dot-at", "u8-vec-eq-range")))) of
                                                                    true -> xa_uq_eval_ro_args(Args, Env, Dead, Uid, Kstk, State);
                                                                    false -> case (xa_uq_ro_upd_idx(Bhn, Argc) >= 0) of
                                                                        true -> xa_uq_eval_ro_upd(Bhn, Args, xa_uq_ro_upd_idx(Bhn, Argc), Env, Dead, Uid, Kstk, State);
                                                                        false -> Tidx = xa_uq_upd_target_idx(Bhn, Argc),
                                                                        case (Tidx >= 0) of
                                                                            true -> xa_uq_eval_upd(Bhn, Args, Argc, Tidx, Env, Dead, Uid, Kstk, State);
                                                                            false ->
                                                                                Fprod = xa_uq_fresh_prod_type(Bhn, Argc),
                                                                                case (not (Fprod =:= nil orelse Fprod =:= [])) of
                                                                                    true ->
                                                                                        Rbase = case (Fprod =:= "!vecx") of
                                                                                            true -> xa_uq_vecx_res_base(Args, Env);
                                                                                            false -> Fprod
                                                                                        end,
                                                                                        case al_truthy(xa_uq_fresh_ro_p(Bhn, Argc)) of
                                                                                            true -> xa_uq_eval_ro_args(Args, Env, Dead, Uid, al_cons(['ret-fresh', Rbase], Kstk), State);
                                                                                            false -> xa_uq_eval_fn_args(Args, 0, nil, Bhn, Env, Dead, Uid, al_cons(['ret-fresh', Rbase], Kstk), State)
                                                                                        end;
                                                                                    false ->
                                                                                        _Qchk = case (((Bhn =:= "funcall") orelse (Bhn =:= "apply")) andalso (is_list(Args) andalso Args =/= [])) of
                                                                                            true -> xa_uq_chk_quote_fn(al_car(Args), Env, State);
                                                                                            false -> true
                                                                                        end,
                                                                                        xa_uq_eval_fn_args(Args, 0, nil, Bhn, Env, Dead, Uid, al_cons(['ret-shared'], Kstk), State)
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

%% `(apply vec ...)` whose callee is the builtin `vec` (the `__xa_b_vec` alias, or a bare `vec` no local, user
%% function or global shadows): rt_b_apply always returns a freshly allocated vector, an empty one included, and the
%% spread list's elements are shared values (a list never holds a live `!T` handle), so the result is a fresh `!vec`.
xa_uq_apply_vec_p(Bhn, Args, Env, State) ->
    case (Bhn =:= "apply") of
        true ->
            case (is_list(Args) andalso Args =/= []) of
                true ->
                    case al_pairp(al_cdr(Args)) of
                        true ->
                            case is_atom(al_car(Args)) of
                                true ->
                                    begin
                                        Fnm = al_str(al_car(Args)),
                                        ((Fnm =:= "__xa_b_vec") orelse
                                            ((Fnm =:= "vec") andalso
                                                al_null(xa_sb_has_p(Fnm, xa_uq_env_vars(Env))) andalso
                                                al_null(xa_sb_get_val(Fnm, al_nth(0, State))) andalso
                                                al_null(xa_sb_has_p(Fnm, al_nth(2, State)))))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when `e` is a direct call of a builtin fresh constructor (`vec`, `vec-make`, `(apply vec ...)`, `make-map`,
%% `*-vec-make` ...) no local or user function shadows: a plain-typed fresh value nobody else names, which a
%% vec-make fill may share across its slots (each slot then holds a shared, never `!T`, reference).
xa_uq_plain_fresh_call_p(E, Env, State) ->
    case (is_list(E) andalso E =/= []) of
        true ->
            case is_atom(al_car(E)) of
                true ->
                    case (not al_null(al_car(E))) of
                        true ->
                            begin
                                Hn = al_str(al_car(E)),
                                Bhn = xa_bi_name(Hn),
                                Args = al_cdr(E),
                                Argc = xa_list_len(Args),
                                case (al_truthy(xa_bi_alias_p(Hn)) orelse
                                    (al_null(xa_sb_has_p(Hn, xa_uq_env_vars(Env))) andalso
                                        al_null(xa_sb_get_val(Hn, al_nth(0, State))))) of
                                    true ->
                                        case (not al_null(xa_uq_fresh_prod_type(Bhn, Argc))) of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                case ((Argc =:= 2) andalso (Bhn =:= "vec-make")) of
                                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                    _ ->
                                                        xa_uq_apply_vec_p(Bhn, Args, Env, State)
                                                end
                                        end;
                                    false -> nil
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% `vec-make` continuations: after the count, evaluate the fill (`vmk-init`), then reject a fill of `!T` type (a
%% unique variable, an update of one or a `-> !T` call), since every one of the n slots would alias that unique
%% handle, and return a fresh `!vec` (`vmk-chk`). A direct builtin fresh-constructor fill stays allowed.
xa_uq_cont_vmk(Kind, Fr, Val, Dead, Uid, Rem, State) ->
    case (Kind =:= 'vmk-init') of
        true -> C = xa_uq_consume_any(Val, al_nth(2, Fr), Dead, al_nth(3, State)),
        Plain = xa_uq_plain_fresh_call_p(al_nth(1, Fr), al_nth(2, Fr), State),
        xa_uq_eval(
            al_nth(1, Fr),
            nil,
            al_nth(2, Fr),
            al_cdr(C),
            Uid,
            al_cons(['vmk-chk', al_nth(2, Fr), Plain], Rem),
            State
        );
        false -> case al_truthy(xa_bor_val_p(Val)) of
            true -> xa_bor_err(Val, "be stored in vec-make");
            false -> case ((is_list(Val) andalso Val =/= []) andalso
                ((al_car(Val) =:= uvar) orelse ((al_car(Val) =:= ufresh) andalso al_null(al_nth(2, Fr))))) of
                true -> error(("Uniqueness error: vec-make cannot replicate unique value !" ++ (al_str(al_nth(1, Val)) ++ " into every slot")));
                false -> C_1 = xa_uq_consume_any(Val, al_nth(1, Fr), Dead, al_nth(3, State)),
                xa_uq_cont([ufresh, "vec"], al_cdr(C_1), Uid, Rem, State)
            end
        end
    end.

%% Evaluates in-place container updaters (`*-vec-set`, `f64-vec-axpy`, `map-put`, `map-del`, `put`),
%% consuming the target and propagating `'ufresh`.
xa_uq_eval_upd(Hn, Args, Argc, Tidx, Env, Dead, Uid, Kstk, State) ->
    Targ = al_nth(Tidx, Args),
    case is_atom(Targ) of
        true -> _Fchk = xa_uq_chk_fn_val(Targ, Env, State),
        _Alive = xa_uq_sym_readable_ent(al_str(Targ), nil, Env, Dead),
        _Bchk = case al_truthy(xa_bor_val_p(_Alive)) of
            true -> xa_bor_err(_Alive, ("be updated by " ++ Hn));
            false -> true
        end,
        case (Hn =:= "f64-vec-axpy") of
            true ->
                xa_uq_eval(
                    al_nth(0, Args),
                    nil,
                    Env,
                    Dead,
                    Uid,
                    al_cons(['upd-sym-axpy', Targ, al_nth(1, Args), Env], Kstk),
                    State
                );
            false ->
                xa_uq_eval_fn_args(
                    al_cdr(Args),
                    0,
                    nil,
                    Hn,
                    Env,
                    Dead,
                    Uid,
                    al_cons(['upd-sym-finish', Hn, Targ, Env], Kstk),
                    State
                )
        end;
        false -> case (Hn =:= "f64-vec-axpy") of
            true -> xa_uq_eval(
                al_nth(0, Args),
                nil,
                Env,
                Dead,
                Uid,
                al_cons(['upd-cmpd-axpy', al_nth(1, Args), al_nth(2, Args), Env], Kstk),
                State
            );
            false -> xa_uq_eval(
                al_car(Args),
                nil,
                Env,
                Dead,
                Uid,
                al_cons(['upd-cmpd-target', Hn, al_cdr(Args), Env], Kstk),
                State
            )
        end
    end.

%% Primary continuation handler for `xa-uq-eval` managing sequences, `__xa_uniq` casts, `let`/`let*`,
%% `mv-let`, `lambda`, and loops.
xa_uq_cont(Val, Dead, Uid, Kstk, State) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> [Val, Dead, Uid];
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= seq) of
                true -> C = xa_uq_consume_any(Val, al_nth(2, Fr), Dead, al_nth(3, State)),
                xa_uq_eval_seq(al_nth(1, Fr), al_nth(2, Fr), al_cdr(C), Uid, Rem, State);
                false -> case (Kind =:= 'uniq-cast') of
                    true -> Ubase = al_nth(1, Fr),
                    Msg = ("Uniqueness error: non-unique value bound to !" ++ Ubase),
                    _Bchk = case al_truthy(xa_bor_val_p(Val)) of
                        true -> xa_bor_err(Val, ("be bound to the unique binder " ++ xa_bor_cast_binder(Rem)));
                        false -> true
                    end,
                    C_1 = xa_uq_consume_to_uniq(Val, Ubase, Msg, al_nth(2, Fr), Dead),
                    xa_uq_cont(al_car(C_1), al_cdr(C_1), Uid, Rem, State);
                    false -> case (Kind =:= 'let-bnd') of
                        true -> B0 = al_nth(1, Fr),
                        Done = al_nth(2, Fr),
                        Btodo = al_nth(3, Fr),
                        Body = al_nth(4, Fr),
                        Env = al_nth(5, Fr),
                        C_2 = xa_uq_consume_any(Val, Env, Dead, al_nth(3, State)),
                        Vn = al_str(xa_mac_bnd_var(B0)),
                        Rhs = al_nth(1, B0),
                        Isuniq = ((is_list(Rhs) andalso Rhs =/= []) andalso
                            is_atom(al_car(Rhs)) andalso
                            (al_str(al_car(Rhs)) =:= "__xa_uniq")),
                        Ubase_1 = case al_truthy(Isuniq) of
                            true -> al_car(al_cdr(Rhs));
                            false -> nil
                        end,
                        Ndone = al_cons([
    Vn,
    case al_truthy(xa_bor_val_p(Val)) of
        true -> xa_bor_alias_slot(Val);
        false -> Ubase_1
    end
], Done),
                        case (Btodo =:= nil orelse Btodo =:= []) of
                            true ->
                                Pr = xa_uq_bind_let_list(
                                    lists:reverse(Ndone),
                                    xa_uq_env_vars(Env),
                                    xa_uq_env_ldepth(Env),
                                    xa_uq_env_adepth(Env),
                                    Uid
                                ),
                                xa_uq_eval_seq(Body, xa_uq_env_set_vars(Env, al_car(Pr)), al_cdr(C_2), al_cdr(Pr), Rem, State);
                            false ->
                                Bn = al_car(Btodo),
                                xa_uq_eval(
                                    al_nth(1, Bn),
                                    nil,
                                    Env,
                                    al_cdr(C_2),
                                    Uid,
                                    al_cons(['let-bnd', Bn, Ndone, al_cdr(Btodo), Body, Env], Rem),
                                    State
                                )
                        end;
                        false -> case (Kind =:= 'letstar-bnd') of
                            true -> B0_1 = al_nth(1, Fr),
                            Btodo_1 = al_nth(2, Fr),
                            Body_1 = al_nth(3, Fr),
                            Env_1 = al_nth(4, Fr),
                            C_3 = xa_uq_consume_any(Val, Env_1, Dead, al_nth(3, State)),
                            Vn_1 = al_str(xa_mac_bnd_var(B0_1)),
                            Rhs_1 = al_nth(1, B0_1),
                            Ubase_2 = case ((is_list(Rhs_1) andalso Rhs_1 =/= []) andalso
                                is_atom(al_car(Rhs_1)) andalso
                                (al_str(al_car(Rhs_1)) =:= "__xa_uniq")) of
                                true -> al_car(al_cdr(Rhs_1));
                                false -> nil
                            end,
                            Ent = [
                                case al_truthy(xa_bor_val_p(Val)) of
                                    true -> xa_bor_alias_slot(Val);
                                    false -> Ubase_2
                                end,
                                xa_uq_env_ldepth(Env_1),
                                xa_uq_env_adepth(Env_1),
                                Uid
                            ],
                            Nenv = xa_uq_env_set_vars(Env_1, xa_avl_put(Vn_1, Ent, xa_uq_env_vars(Env_1))),
                            xa_uq_eval_letstar(Btodo_1, Body_1, Nenv, al_cdr(C_3), (Uid + 1), Rem, State);
                            false -> case (Kind =:= mvlet) of
                                true -> Env_2 = al_nth(3, Fr),
                                C_4 = xa_uq_consume_any(Val, Env_2, Dead, al_nth(3, State)),
                                Pnames = xa_pure_param_names(al_nth(1, Fr), nil),
                                Pr_1 = case al_truthy(xa_bor_val_p(Val)) of
                                    true ->
                                        xa_bor_bind_alias_list(
                                            Pnames,
                                            xa_uq_env_vars(Env_2),
                                            xa_uq_env_ldepth(Env_2),
                                            xa_uq_env_adepth(Env_2),
                                            Uid,
                                            xa_bor_alias_slot(Val)
                                        );
                                    false ->
                                        xa_uq_bind_shared_list(
                                            Pnames,
                                            xa_uq_env_vars(Env_2),
                                            xa_uq_env_ldepth(Env_2),
                                            xa_uq_env_adepth(Env_2),
                                            Uid
                                        )
                                end,
                                xa_uq_eval_seq(
                                    al_nth(2, Fr),
                                    xa_uq_env_set_vars(Env_2, al_car(Pr_1)),
                                    al_cdr(C_4),
                                    al_cdr(Pr_1),
                                    Rem,
                                    State
                                );
                                false -> case (Kind =:= 'lambda-done') of
                                    true -> xa_uq_cont(shared, Dead, Uid, Rem, State);
                                    false -> case (Kind =:= 'while-body') of
                                        true -> Wenv = al_nth(2, Fr),
                                        C_5 = xa_uq_consume_any(Val, Wenv, Dead, al_nth(3, State)),
                                        xa_uq_eval_seq(al_nth(1, Fr), Wenv, al_cdr(C_5), Uid, al_cons(['drop-shared', Wenv], Rem), State);
                                        false -> case (Kind =:= 'par-branch') of
                                            true -> xa_borp_cont(Fr, Val, Dead, Uid, Rem, State);
                                            false -> case (Kind =:= 'drop-shared') of
                                                true -> C_6 = xa_uq_consume_any(Val, al_nth(1, Fr), Dead, al_nth(3, State)),
                                                xa_uq_cont(xa_bor_drop(Val, xa_nth_safe(2, Fr)), al_cdr(C_6), Uid, Rem, State);
                                                false -> xa_uq_cont2(Kind, Fr, Val, Dead, Uid, Rem, State)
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

%% Branch continuation handler for `xa-uq-eval` joining consumed uid sets and ownership tokens across `if`,
%% `cond`, and `case` arms.
xa_uq_cont2(Kind, Fr, Val, Dead, Uid, Rem, State) ->
    case (Kind =:= 'if-thn') of
        true -> Env = al_nth(4, Fr),
        C = xa_uq_consume_any(Val, Env, Dead, al_nth(3, State)),
        Predead = al_cdr(C),
        xa_uq_eval(
            al_nth(1, Fr),
            nil,
            Env,
            Predead,
            Uid,
            al_cons(['if-els', al_nth(2, Fr), al_nth(3, Fr), Predead, Env], Rem),
            State
        );
        false -> case (Kind =:= 'if-els') of
            true -> Env_1 = al_nth(4, Fr),
            C_1 = xa_uq_consume_any(Val, Env_1, Dead, al_nth(3, State)),
            Predead_1 = al_nth(3, Fr),
            case al_truthy(al_nth(2, Fr)) of
                true ->
                    xa_uq_eval(
                        al_nth(1, Fr),
                        nil,
                        Env_1,
                        Predead_1,
                        Uid,
                        al_cons(['if-done', al_car(C_1), al_cdr(C_1), Predead_1, Env_1], Rem),
                        State
                    );
                false -> xa_uq_cont(xa_uq_join_vals(al_car(C_1), shared), al_cdr(C_1), Uid, Rem, State)
            end;
            false -> case (Kind =:= 'if-done') of
                true -> Env_2 = al_nth(4, Fr),
                C_2 = xa_uq_consume_any(Val, Env_2, Dead, al_nth(3, State)),
                Predead_2 = al_nth(3, Fr),
                Jdead = xa_uq_dead_join(al_cdr(al_cdr(C_2)), al_cdr(Predead_2), al_nth(2, Fr)),
                xa_uq_cont(xa_uq_join_vals(al_nth(1, Fr), al_car(C_2)), Jdead, Uid, Rem, State);
                false -> case (Kind =:= 'cond-tst') of
                    true -> Cl = al_nth(1, Fr),
                    Rest = al_nth(2, Fr),
                    Isdef = al_nth(3, Fr),
                    Env_3 = al_nth(4, Fr),
                    Rootuids = al_nth(5, Fr),
                    Accdead = al_nth(6, Fr),
                    Accval = al_nth(7, Fr),
                    Hasb = al_pairp(al_cdr(Cl)),
                    Ctst = case al_truthy(Hasb) of
                        true -> al_cons(Val, Dead);
                        false -> xa_uq_consume_any(Val, Env_3, Dead, al_nth(3, State))
                    end,
                    Ntdead = al_cdr(Ctst),
                    case al_truthy(Hasb) of
                        true ->
                            xa_uq_eval_seq(
                                al_cdr(Cl),
                                Env_3,
                                Ntdead,
                                Uid,
                                al_cons(['cond-arm', Rest, Isdef, Ntdead, Rootuids, Accdead, Accval, Env_3], Rem),
                                State
                            );
                        false ->
                            Naccdead = case (Accdead =:= nil orelse Accdead =:= []) of
                                true -> Ntdead;
                                false -> xa_uq_dead_join(al_cdr(Ntdead), Rootuids, Accdead)
                            end,
                            Naccval = case (Accdead =:= nil orelse Accdead =:= []) of
                                true -> xa_bor_tv(Val);
                                false -> xa_uq_join_vals(Accval, xa_bor_tv(Val))
                            end,
                            xa_uq_eval_cond(Rest, Env_3, Ntdead, Rootuids, Naccdead, Naccval, Uid, Rem, State)
                    end;
                    false -> case (Kind =:= 'cond-arm') of
                        true -> Rest_1 = al_nth(1, Fr),
                        Isdef_1 = al_nth(2, Fr),
                        Ntdead_1 = al_nth(3, Fr),
                        Rootuids_1 = al_nth(4, Fr),
                        Accdead_1 = al_nth(5, Fr),
                        Accval_1 = al_nth(6, Fr),
                        Env_4 = al_nth(7, Fr),
                        C_3 = xa_uq_consume_any(Val, Env_4, Dead, al_nth(3, State)),
                        Naccdead_1 = case (Accdead_1 =:= nil orelse Accdead_1 =:= []) of
                            true -> al_cdr(C_3);
                            false -> xa_uq_dead_join(al_cdr(al_cdr(C_3)), Rootuids_1, Accdead_1)
                        end,
                        Naccval_1 = case (Accdead_1 =:= nil orelse Accdead_1 =:= []) of
                            true -> al_car(C_3);
                            false -> xa_uq_join_vals(Accval_1, al_car(C_3))
                        end,
                        case al_truthy(Isdef_1) of
                            true ->
                                Fdead = xa_uq_dead_join(al_cdr(Ntdead_1), Rootuids_1, Naccdead_1),
                                xa_uq_cont(Naccval_1, Fdead, Uid, Rem, State);
                            false -> xa_uq_eval_cond(Rest_1, Env_4, Ntdead_1, Rootuids_1, Naccdead_1, Naccval_1, Uid, Rem, State)
                        end;
                        false -> case (Kind =:= 'case-key') of
                            true -> Env_5 = al_nth(2, Fr),
                            C_4 = xa_uq_consume_any(Val, Env_5, Dead, al_nth(3, State)),
                            xa_uq_eval_case_cls(al_nth(1, Fr), nil, al_cdr(C_4), nil, err, Env_5, Uid, Rem, State);
                            false -> case (Kind =:= 'case-cl') of
                                true -> Env_6 = al_nth(6, Fr),
                                C_5 = xa_uq_consume_any(Val, Env_6, Dead, al_nth(3, State)),
                                Predead_3 = al_nth(3, Fr),
                                Accdead_2 = al_nth(4, Fr),
                                Accval_2 = al_nth(5, Fr),
                                Naccdead_2 = case (Accdead_2 =:= nil orelse Accdead_2 =:= []) of
                                    true -> al_cdr(C_5);
                                    false -> xa_uq_dead_join(al_cdr(al_cdr(C_5)), al_cdr(Predead_3), Accdead_2)
                                end,
                                Naccval_2 = case (Accdead_2 =:= nil orelse Accdead_2 =:= []) of
                                    true -> al_car(C_5);
                                    false -> xa_uq_join_vals(Accval_2, al_car(C_5))
                                end,
                                xa_uq_eval_case_cls(
                                    al_nth(1, Fr),
                                    al_nth(2, Fr),
                                    Predead_3,
                                    Naccdead_2,
                                    Naccval_2,
                                    Env_6,
                                    Uid,
                                    Rem,
                                    State
                                );
                                false -> xa_uq_cont3(Kind, Fr, Val, Dead, Uid, Rem, State)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Call/short-circuit continuation handler for `xa-uq-eval` managing `and`/`or`, `!T` call arguments,
%% borrows, and return-ownership frames.
xa_uq_cont3(Kind, Fr, Val, Dead, Uid, Rem, State) ->
    case (Kind =:= andor) of
        true -> Isand = al_nth(1, Fr),
        Rest = al_nth(2, Fr),
        BorrowP = al_nth(3, Fr),
        Env = al_nth(4, Fr),
        C = case al_truthy(Isand) of
            true -> al_cons(Val, Dead);
            false -> xa_uq_consume_any(Val, Env, Dead, al_nth(3, State))
        end,
        Rem2 = case ((Isand =:= nil orelse Isand =:= []) andalso al_truthy(xa_bor_val_p(Val))) of
            true -> al_cons(['bor-join', Val], Rem);
            false -> Rem
        end,
        case al_null(al_cdr(Rest)) of
            true ->
                xa_uq_eval(
                    al_car(Rest),
                    BorrowP,
                    Env,
                    al_cdr(C),
                    Uid,
                    case al_truthy(BorrowP) of
                        true -> Rem2;
                        false -> al_cons(['drop-shared', Env, andor], Rem2)
                    end,
                    State
                );
            false -> xa_uq_eval_andor(Isand, Rest, BorrowP, Env, al_cdr(C), Uid, Rem2, State)
        end;
        false -> case (Kind =:= 'call-arg') of
            true -> Pt = al_nth(1, Fr),
            Rest_1 = al_nth(2, Fr),
            Idx = al_nth(3, Fr),
            Rpu = al_nth(4, Fr),
            Fname = al_nth(5, Fr),
            Env_1 = al_nth(6, Fr),
            _Bchk = case al_truthy(xa_bor_val_p(Val)) of
                true -> xa_bor_call_arg(Val, Pt, Idx, Fname);
                false -> true
            end,
            C_1 = case ((Pt =:= nil orelse Pt =:= []) orelse al_truthy(xa_bor_slot_p(Pt))) of
                true -> xa_uq_consume_any(Val, Env_1, Dead, al_nth(3, State));
                false ->
                    Emsg = case (Pt =:= "!any") of
                        true -> ("Uniqueness error: non-unique value passed to !T param of " ++ Fname);
                        false -> ("Uniqueness error: non-unique value passed to !param of " ++ (Fname ++ (" (expected !" ++ (Pt ++ ")"))))
                    end,
                    xa_uq_consume_to_uniq(Val, Pt, Emsg, Env_1, Dead)
            end,
            xa_uq_eval_fn_args(Rest_1, Idx, Rpu, Fname, Env_1, al_cdr(C_1), Uid, Rem, State);
            false -> case (Kind =:= 'ro-arg') of
                true -> Rest_2 = al_nth(1, Fr),
                Env_2 = al_nth(2, Fr),
                C_2 = xa_uq_consume_any(Val, Env_2, Dead, al_nth(3, State)),
                xa_uq_eval_ro_args_loop(Rest_2, Env_2, al_cdr(C_2), Uid, Rem, State);
                false -> case (Kind =:= 'chk-borrows') of
                    true -> _Ok = xa_uq_check_borrows(al_nth(1, Fr), Dead),
                    xa_uq_cont(Val, Dead, Uid, Rem, State);
                    false -> case (Kind =:= 'ro-upd-target') of
                        true -> xa_uq_eval(al_nth(1, Fr), nil, al_nth(2, Fr), Dead, Uid, Rem, State);
                        false -> case (Kind =:= 'ro-upd-done') of
                            true -> _Bchk_1 = case al_truthy(xa_bor_val_p(Val)) of
                                true -> xa_bor_err(Val, ("be updated by " ++ al_nth(3, Fr)));
                                false -> true
                            end,
                            C_3 = xa_uq_consume_any(Val, al_nth(1, Fr), Dead, al_nth(3, State)),
                            Wasu = (al_pairp(al_car(C_3)) andalso (al_car(al_car(C_3)) =:= ufresh)),
                            xa_uq_cont(
                                case al_truthy(Wasu) of
                                    true -> [ufresh, al_nth(2, Fr)];
                                    false -> shared
                                end,
                                al_cdr(C_3),
                                Uid,
                                Rem,
                                State
                            );
                            false -> case (Kind =:= 'ret-shared') of
                                true -> xa_uq_cont(shared, Dead, Uid, Rem, State);
                                false -> case (Kind =:= 'bor-join') of
                                    true -> xa_uq_cont(xa_uq_join_vals(al_nth(1, Fr), Val), Dead, Uid, Rem, State);
                                    false -> case (Kind =:= 'ret-err') of
                                        true -> xa_uq_cont(err, Dead, Uid, Rem, State);
                                        false -> case (Kind =:= 'ret-fresh') of
                                            true -> xa_uq_cont([ufresh, al_nth(1, Fr)], Dead, Uid, Rem, State);
                                            false -> case (Kind =:= 'ret-fn') of
                                                true -> Ru = al_nth(1, Fr),
                                                xa_uq_cont(
                                                    case (Ru =:= nil orelse Ru =:= []) of
                                                        true -> shared;
                                                        false -> [ufresh, Ru]
                                                    end,
                                                    Dead,
                                                    Uid,
                                                    Rem,
                                                    State
                                                );
                                                false -> xa_uq_cont4(Kind, Fr, Val, Dead, Uid, Rem, State)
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

%% Updater continuation handler for `xa-uq-eval` completing symbol and compound-target `f64-vec-axpy` and
%% `*-set`/`put` ownership transfers. An `f64-vec-axpy` result is always unique: a consumed unique `y` is updated in
%% place (`rt_fbip_f64_vec_axpy`), and a shared one is never written, since `rt_b_f64_vec_axpy` (the FBIP routine's
%% own fallback too) always returns a freshly allocated vector, an empty one included.
xa_uq_cont4(Kind, Fr, Val, Dead, Uid, Rem, State) ->
    case (Kind =:= 'upd-sym-axpy') of
        true -> Targ = al_nth(1, Fr),
        A1 = al_nth(2, Fr),
        Env = al_nth(3, Fr),
        C = xa_uq_consume_any(Val, Env, Dead, al_nth(3, State)),
        xa_uq_eval(
            A1,
            is_atom(A1),
            Env,
            al_cdr(C),
            Uid,
            al_cons(['upd-sym-finish', "f64-vec-axpy", Targ, Env], Rem),
            State
        );
        false -> case (Kind =:= 'upd-sym-finish') of
            true -> Hn = al_nth(1, Fr),
            Targ_1 = al_nth(2, Fr),
            Env_1 = al_nth(3, Fr),
            Cs = case (Hn =:= "f64-vec-axpy") of
                true -> al_cons(Val, Dead);
                false -> xa_uq_consume_any(Val, Env_1, Dead, al_nth(3, State))
            end,
            C1 = xa_uq_sym_readable_ent(al_str(Targ_1), nil, Env_1, al_cdr(Cs)),
            case ((is_list(C1) andalso C1 =/= []) andalso (al_car(C1) =:= uvar)) of
                true -> Cu = xa_uq_consume_any(C1, Env_1, al_cdr(Cs), al_nth(3, State)),
                xa_uq_cont([ufresh, xa_uq_upd_result_base(Hn, al_nth(1, C1))], al_cdr(Cu), Uid, Rem, State);
                false -> case (Hn =:= "f64-vec-axpy") of
                    true -> xa_uq_cont([ufresh, "f64-vec"], al_cdr(Cs), Uid, Rem, State);
                    false -> xa_uq_cont(shared, al_cdr(Cs), Uid, Rem, State)
                end
            end;
            false -> case (Kind =:= 'upd-cmpd-axpy') of
                true -> A1_1 = al_nth(1, Fr),
                A2 = al_nth(2, Fr),
                Env_2 = al_nth(3, Fr),
                C_1 = xa_uq_consume_any(Val, Env_2, Dead, al_nth(3, State)),
                Bs = xa_uq_collect_ro_borrows([A1_1], Env_2, nil),
                xa_uq_eval(
                    A1_1,
                    is_atom(A1_1),
                    Env_2,
                    al_cdr(C_1),
                    Uid,
                    al_cons(['upd-cmpd-axpy2', A2, Env_2, Bs], Rem),
                    State
                );
                false -> case (Kind =:= 'upd-cmpd-axpy2') of
                    true -> Env_3 = al_nth(2, Fr),
                    Bs_1 = al_nth(3, Fr),
                    C_2 = xa_uq_consume_any(Val, Env_3, Dead, al_nth(3, State)),
                    K3 = al_cons(['upd-cmpd-axpy3', Env_3], Rem),
                    xa_uq_eval(
                        al_nth(1, Fr),
                        nil,
                        Env_3,
                        al_cdr(C_2),
                        Uid,
                        case (Bs_1 =:= nil orelse Bs_1 =:= []) of
                            true -> K3;
                            false -> al_cons(['chk-borrows', Bs_1], K3)
                        end,
                        State
                    );
                    false -> case (Kind =:= 'upd-cmpd-axpy3') of
                        true -> C_3 = xa_uq_consume_any(Val, al_nth(1, Fr), Dead, al_nth(3, State)),
                        _Bchk = case al_truthy(xa_bor_val_p(Val)) of
                            true -> xa_bor_err(Val, "be updated by f64-vec-axpy");
                            false -> true
                        end,
                        xa_uq_cont([ufresh, "f64-vec"], al_cdr(C_3), Uid, Rem, State);
                        false -> case (Kind =:= 'upd-cmpd-target') of
                            true -> Hn_1 = al_nth(1, Fr),
                            Rest = al_nth(2, Fr),
                            Env_4 = al_nth(3, Fr),
                            _Bchk_1 = case al_truthy(xa_bor_val_p(Val)) of
                                true -> xa_bor_err(Val, ("be updated by " ++ Hn_1));
                                false -> true
                            end,
                            C_4 = xa_uq_consume_any(Val, Env_4, Dead, al_nth(3, State)),
                            V0 = al_car(C_4),
                            Resbase = case ((is_list(V0) andalso V0 =/= []) andalso (al_car(V0) =:= ufresh)) of
                                true -> xa_uq_upd_result_base(Hn_1, al_nth(1, V0));
                                false -> nil
                            end,
                            xa_uq_eval_fn_args(
                                Rest,
                                0,
                                nil,
                                Hn_1,
                                Env_4,
                                al_cdr(C_4),
                                Uid,
                                al_cons(['upd-cmpd-done', Resbase], Rem),
                                State
                            );
                            false -> case ((Kind =:= 'vmk-init') orelse (Kind =:= 'vmk-chk')) of
                                true -> xa_uq_cont_vmk(Kind, Fr, Val, Dead, Uid, Rem, State);
                                false -> Resbase_1 = al_nth(1, Fr),
                                xa_uq_cont(
                                    case (Resbase_1 =:= nil orelse Resbase_1 =:= []) of
                                        true -> shared;
                                        false -> [ufresh, Resbase_1]
                                    end,
                                    Dead,
                                    Uid,
                                    Rem,
                                    State
                                )
                            end
                        end
                    end
                end
            end
        end
    end.

%% Binds all parallel `let` variables (shared or `!T`) into `vars` with fresh monotonic uids.
xa_uq_bind_let_list(Pairs, Vars, Ld, Ad, Uid) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> al_cons(Vars, Uid);
        false ->
            P = al_car(Pairs),
            Vn = al_nth(0, P),
            Ub = al_nth(1, P),
            Ent = [Ub, Ld, Ad, Uid],
            xa_uq_bind_let_list(al_cdr(Pairs), xa_avl_put(Vn, Ent, Vars), Ld, Ad, (Uid + 1))
    end.

%% Checks whether a function name in `utbl` declares at least one `!unique` parameter.
xa_uq_fn_has_uparam_p(Nm, Utbl) ->
    Uhit = xa_uq_utbl_get(Nm, Utbl),
    case (not (Uhit =:= nil orelse Uhit =:= [])) of
        true ->
            case (not al_null(al_cdr(Uhit))) of
                true ->
                    xa_uq_any_nonnull_p(al_car(al_cdr(Uhit)));
                false -> nil
            end;
        false -> nil
    end.

%% Inserts `nm` and its lowercased spelling into the `(sym-map . low-map)` lookup pair for `!unique`-param functions.
xa_uq_upset_add(Nm, Sm, Lm) ->
    Low = string:lowercase(Nm),
    Sm1 = al_put(Sm, al_sym(Nm), true),
    Sm2 = case (Low =:= Nm) of
        true -> Sm1;
        false -> al_put(Sm1, al_sym(Low), true)
    end,
    al_cons(Sm2, al_put(Lm, Low, true)).

%% Builds the `(sym-map . low-map)` pair from an explicit list of candidate `!unique`-param function names.
xa_uq_upset_from_list(Fns, Utbl, Sm, Lm) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true ->
            case (al_len(Sm) =:= 0) of
                true -> nil;
                false -> al_cons(Sm, Lm)
            end;
        false ->
            Fn = al_car(Fns),
            case al_truthy(xa_uq_fn_has_uparam_p(Fn, Utbl)) of
                true ->
                    Pr = xa_uq_upset_add(Fn, Sm, Lm),
                    xa_uq_upset_from_list(al_cdr(Fns), Utbl, al_car(Pr), al_cdr(Pr));
                false -> xa_uq_upset_from_list(al_cdr(Fns), Utbl, Sm, Lm)
            end
    end.

%% Fallback builder scanning all non-metadata keys of `utbl` for `!unique`-param functions.
xa_uq_upset_from_keys(Ks, Utbl, Sm, Lm) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true ->
            case (al_len(Sm) =:= 0) of
                true -> nil;
                false -> al_cons(Sm, Lm)
            end;
        false ->
            K = al_car(Ks),
            case (is_list(K) andalso
                (not ((al_len(K) >= 2) andalso al_truthy(string_eq_at(K, 0, " ?")))) andalso
                al_truthy(xa_uq_fn_has_uparam_p(K, Utbl))) of
                true ->
                    Pr = xa_uq_upset_add(K, Sm, Lm),
                    xa_uq_upset_from_keys(al_cdr(Ks), Utbl, al_car(Pr), al_cdr(Pr));
                false -> xa_uq_upset_from_keys(al_cdr(Ks), Utbl, Sm, Lm)
            end
    end.

%% Builds the module's `(sym-map . low-map)` of `!unique`-param functions (or `nil` when none exist).
xa_uq_build_upset(Utbl) ->
    case (Utbl =:= nil orelse Utbl =:= []) of
        true -> nil;
        false -> case al_truthy(xa_sb_has_p(" ?saw_fnmeta", Utbl)) of
            true -> xa_uq_upset_from_list(xa_sb_get_val(" ?uq_pfns", Utbl), Utbl, #{}, #{});
            false -> xa_uq_upset_from_keys(maps:keys(Utbl), Utbl, #{}, #{})
        end
    end.

%% Tests whether symbol `a` matches any `!unique`-param function name (exact or case-folded).
xa_uq_sym_in_upset_p(A, Sm, Lm) ->
    case maps:is_key(A, Sm) of
        true -> true;
        false ->
            S = al_str(A),
            N = al_len(S),
            case al_truthy(xa_str_has_upper_p(S, 0, N)) of
                true ->
                    maps:is_key(string:lowercase(S), Lm);
                false -> nil
            end
    end.

%% Spine-walking step testing whether any symbol in a non-datum expression list mentions a `!unique`-param function.
xa_uq_mentions_spine(E, Stk, Sm, Lm) ->
    case (is_list(E) andalso E =/= []) of
        true -> A = al_car(E),
        case (is_list(A) andalso A =/= []) of
            true -> xa_uq_mentions_spine(al_cdr(E), al_cons(A, Stk), Sm, Lm);
            false -> case is_atom(A) of
                true -> case al_truthy(xa_uq_sym_in_upset_p(A, Sm, Lm)) of
                    true -> true;
                    false -> xa_uq_mentions_spine(al_cdr(E), Stk, Sm, Lm)
                end;
                false -> xa_uq_mentions_spine(al_cdr(E), Stk, Sm, Lm)
            end
        end;
        false -> case (is_atom(E) andalso al_truthy(xa_uq_sym_in_upset_p(E, Sm, Lm))) of
            true -> true;
            false -> xa_uq_mentions_loop(Stk, Sm, Lm)
        end
    end.

%% Explicit-stack scan testing whether an expression list mentions any `!unique`-param function (including `(quote f)`).
xa_uq_mentions_loop(Stk, Sm, Lm) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            case al_null((is_list(E) andalso E =/= [])) of
                true -> case (is_atom(E) andalso al_truthy(xa_uq_sym_in_upset_p(E, Sm, Lm))) of
                    true -> true;
                    false -> xa_uq_mentions_loop(al_cdr(Stk), Sm, Lm)
                end;
                false -> case (al_car(E) =:= quote) of
                    true -> case (al_pairp(al_cdr(E)) andalso
                        is_atom(al_car(al_cdr(E))) andalso
                        al_truthy(xa_uq_sym_in_upset_p(al_car(al_cdr(E)), Sm, Lm))) of
                        true -> true;
                        false -> xa_uq_mentions_loop(al_cdr(Stk), Sm, Lm)
                    end;
                    false -> case (al_car(E) =:= '__xa_vec_lit') of
                        true -> xa_uq_mentions_loop(al_cdr(Stk), Sm, Lm);
                        false -> xa_uq_mentions_spine(E, al_cdr(Stk), Sm, Lm)
                    end
                end
            end
    end.

%% Runs affine/linear uniqueness and `with-arena` purity checking on a slice of function names, skipping functions
%% proven free of `!unique` signatures, `with-arena`/`__xa_uniq`/unique lambdas, and `!unique`-param references.
xa_uq_check_funs_fast(Names, Funs, Utbl, Globs, Stypes, SawHasu, HasuMap, Upset) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> true;
        false ->
            Fn = al_car(Names),
            Frec = xa_sb_get_val(Fn, Funs),
            case ((Frec =:= nil orelse Frec =:= []) orelse al_null(al_nth(3, Frec))) of
                true -> xa_uq_check_funs_fast(al_cdr(Names), Funs, Utbl, Globs, Stypes, SawHasu, HasuMap, Upset);
                false ->
                    Params = al_nth(2, Frec),
                    Body = al_nth(3, Frec),
                    Uhit = xa_uq_utbl_get(Fn, Utbl),
                    Pu = case ((Uhit =:= nil orelse Uhit =:= []) orelse al_null(al_cdr(Uhit))) of
                        true -> nil;
                        false -> al_car(al_cdr(Uhit))
                    end,
                    Ru = case ((Uhit =:= nil orelse Uhit =:= []) orelse al_null(al_cdr(Uhit))) of
                        true -> nil;
                        false -> al_cdr(al_cdr(Uhit))
                    end,
                    Need = case (not (Pu =:= nil orelse Pu =:= [])) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (not (Ru =:= nil orelse Ru =:= [])) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case case al_truthy(SawHasu) of
                                        true -> ((not (HasuMap =:= nil orelse HasuMap =:= [])) andalso maps:is_key(Fn, HasuMap));
                                        false -> xa_uq_scan_exprs_p(Body)
                                    end of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            case (not (Upset =:= nil orelse Upset =:= [])) of
                                                true ->
                                                    xa_uq_mentions_loop(Body, al_car(Upset), al_cdr(Upset));
                                                false -> nil
                                            end
                                    end
                            end
                    end,
                    case (Need =:= nil orelse Need =:= []) of
                        true -> xa_uq_check_funs_fast(al_cdr(Names), Funs, Utbl, Globs, Stypes, SawHasu, HasuMap, Upset);
                        false ->
                            Bp = xa_uq_bind_params(Params, xa_bor_env_pu(Pu, Fn, nil), nil, 1),
                            Env0 = [al_car(Bp), 0, 0, 0],
                            Res = xa_uq_eval_seq(Body, Env0, [nil], al_cdr(Bp), nil, [Funs, Utbl, Globs, Fn, Stypes]),
                            _Bret = case al_truthy(xa_bor_val_p(al_nth(0, Res))) of
                                true -> xa_bor_err(al_nth(0, Res), "be returned");
                                false -> true
                            end,
                            _Rchk = case (Ru =:= nil orelse Ru =:= []) of
                                true -> true;
                                false ->
                                    xa_uq_consume_to_uniq(
                                        al_nth(0, Res),
                                        Ru,
                                        ("Uniqueness error in " ++ (Fn ++ (": return must be unique !" ++ Ru))),
                                        Env0,
                                        al_nth(1, Res)
                                    )
                            end,
                            xa_uq_check_funs_fast(al_cdr(Names), Funs, Utbl, Globs, Stypes, SawHasu, HasuMap, Upset)
                    end
            end
    end.

%% `pmap-vec` worker entry checking uniqueness over one slice of functions (returns `t` or raises on first error).
xa_uq_check_chunk_worker(Task) ->
    xa_uq_check_funs_fast(
        al_at(Task, 0),
        al_at(Task, 1),
        al_at(Task, 2),
        al_at(Task, 3),
        al_at(Task, 4),
        al_at(Task, 5),
        al_at(Task, 6),
        al_at(Task, 7)
    ).

%% Builds the vector of chunk tasks for parallel `xa-uq-check-funs-par`.
xa_uq_mk_check_tasks(Chunks, Funs, Utbl, Globs, Stypes, SawHasu, HasuMap, Upset, Acc) ->
    case (Chunks =:= nil orelse Chunks =:= []) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_uq_mk_check_tasks(
                al_cdr(Chunks),
                Funs,
                Utbl,
                Globs,
                Stypes,
                SawHasu,
                HasuMap,
                Upset,
                al_cons(al_vec([al_car(Chunks), Funs, Utbl, Globs, Stypes, SawHasu, HasuMap, Upset]), Acc)
            )
    end.

%% Runs uniqueness checking across `names`, parallelizing via `pmap-vec` only for large modules (>=1024 non-sandbox
%% functions) so smaller compiles never pay an early multicore promotion barrier.
xa_uq_check_funs_par(Names, Funs, Utbl, Globs, Stypes, Sb) ->
    SawHasu = xa_sb_has_p(" ?saw_uq_hasu", Utbl),
    SawMent = xa_sb_has_p(" ?saw_uq_mentions", Utbl),
    HasuMap = case al_truthy(SawHasu) of
        true -> xa_sb_get_val(" ?uq_hasu_funs", Utbl);
        false -> nil
    end,
    Upset = case al_truthy(SawMent) of
        true -> nil;
        false -> xa_uq_build_upset(Utbl)
    end,
    N = xa_list_len(Names),
    case ((Sb =:= nil orelse Sb =:= []) andalso
        (not (Upset =:= nil orelse Upset =:= [])) andalso
        (N >= 1024)) of
        true ->
            Nw = 8,
            Chunks = xa_o2_split_names_loop(Names, Nw, al_wrap(al_div(N, Nw)), al_mod(N, Nw), nil),
            Tasks = xa_uq_mk_check_tasks(Chunks, Funs, Utbl, Globs, Stypes, SawHasu, HasuMap, Upset, nil),
            _Rv = pmap_vec(fun xa_uq_check_chunk_worker/1, Tasks),
            true;
        false -> xa_uq_check_funs_fast(Names, Funs, Utbl, Globs, Stypes, SawHasu, HasuMap, Upset)
    end.

%% Runs affine/linear uniqueness and `with-arena` purity checking on every function body, verifying `!T`
%% return annotations.
xa_uq_check_funs_loop(Names, Funs, Utbl, Globs, Stypes) ->
    xa_uq_check_funs_par(Names, Funs, Utbl, Globs, Stypes, true).

%% Runs affine/linear uniqueness and `with-arena` purity checking across top-level expressions.
xa_uq_check_tops_loop(Tops, Funs, Utbl, Globs, Stypes, Dead, Uid) ->
    case (Tops =:= nil orelse Tops =:= []) of
        true -> true;
        false ->
            E = al_car(Tops),
            Res = xa_uq_eval(E, nil, [nil, 0, 0, 0], Dead, Uid, nil, [Funs, Utbl, Globs, "<top-level>", Stypes]),
            C = xa_uq_consume_any(al_nth(0, Res), [nil, 0, 0, 0], al_nth(1, Res), "<top-level>"),
            xa_uq_check_tops_loop(al_cdr(Tops), Funs, Utbl, Globs, Stypes, al_cdr(C), al_nth(2, Res))
    end.

%% Decodes an external `.xao2` ` ?xu <fn>` bitmask into a parameter-uniqueness list (`"!any"` for set bits).
xa_uq_mask_to_pu(Umask, Idx, Ar, Acc) ->
    case (Idx >= Ar) of
        true -> lists:reverse(Acc);
        false ->
            IsU = case (Idx < 60) of
                true -> (not ((Umask band al_wrap((1 bsl (Idx band 63)))) =:= 0));
                false -> nil
            end,
            xa_uq_mask_to_pu(
                Umask,
                (Idx + 1),
                Ar,
                al_cons(case al_truthy(IsU) of
                    true -> "!any";
                    false -> nil
                end, Acc)
            )
    end.

%% Populates `utbl` with external `.xao2` ` ?xu <fn>` uniqueness parameter masks so cross-module calls
%% enforce `!T` ownership.
xa_uq_build_tbl_loop(Ks, Globs, Funs, Utbl) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Utbl;
        false ->
            K = al_car(Ks),
            case ((al_len(K) >= 6) andalso al_truthy(string_eq_at(K, 0, " ?xu "))) of
                true ->
                    Nm = al_sub(K, 5, al_len(K)),
                    Vhit = xa_sb_get(K, Globs),
                    Umask = case (Vhit =:= nil orelse Vhit =:= []) of
                        true -> 0;
                        false -> al_cdr(Vhit)
                    end,
                    case (is_number(Umask) andalso (Umask > 0)) of
                        true ->
                            Fhit = xa_sb_get(Nm, Funs),
                            case ((not (Fhit =:= nil orelse Fhit =:= [])) andalso al_null(xa_sb_has_p(Nm, Utbl))) of
                                true ->
                                    Ar = al_nth(1, al_cdr(Fhit)),
                                    case (Ar > 0) of
                                        true ->
                                            Pu = xa_uq_mask_to_pu(Umask, 0, Ar, nil),
                                            Ut1 = xa_sb_put(" ?has_uniq", true, xa_sb_put(Nm, [Pu], Utbl)),
                                            Ut2 = case al_truthy(xa_sb_has_p(" ?saw_fnmeta", Ut1)) of
                                                true -> xa_sb_put(" ?uq_pfns", al_cons(Nm, xa_sb_get_val(" ?uq_pfns", Ut1)), Ut1);
                                                false -> Ut1
                                            end,
                                            xa_uq_build_tbl_loop(al_cdr(Ks), Globs, Funs, Ut2);
                                        false -> xa_uq_build_tbl_loop(al_cdr(Ks), Globs, Funs, Utbl)
                                    end;
                                false -> xa_uq_build_tbl_loop(al_cdr(Ks), Globs, Funs, Utbl)
                            end;
                        false -> xa_uq_build_tbl_loop(al_cdr(Ks), Globs, Funs, Utbl)
                    end;
                false -> xa_uq_build_tbl_loop(al_cdr(Ks), Globs, Funs, Utbl)
            end
    end.

%% Augments the module's uniqueness table with external `.xao2` uniqueness metadata from `globs`.
xa_uq_build_tbl(Funs, Utbl, Globs) ->
    case ((Globs =:= nil orelse Globs =:= []) orelse al_truthy(xa_sb_has_p(" ?no_xu", Utbl))) of
        true -> Utbl;
        false ->
            Ks = maps:keys(Globs),
            xa_bor_build_ext(Ks, Globs, Funs, Utbl, xa_uq_build_tbl_loop(Ks, Globs, Funs, Utbl))
    end.

%% Fallback scan checking whether any entry in `utbl` holds a non-nil uniqueness signature.
xa_uq_utbl_any_nonnil_p(Ks, Utbl) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case (not al_null(xa_sb_get_val(al_car(Ks), Utbl))) of
            true -> true;
            false -> xa_uq_utbl_any_nonnil_p(al_cdr(Ks), Utbl)
        end
    end.

%% Fast-path check testing whether the module has any `!T`-annotated function signatures.
xa_uq_utbl_nonempty_p(Utbl) ->
    case (Utbl =:= nil orelse Utbl =:= []) of
        true -> nil;
        false -> case (al_truthy(xa_sb_has_p(" ?saw_fnmeta", Utbl)) orelse
            al_truthy(xa_sb_has_p(" ?saw_uq_scan", Utbl))) of
            true -> xa_sb_has_p(" ?has_uniq", Utbl);
            false -> xa_uq_utbl_any_nonnil_p(maps:keys(Utbl), Utbl)
        end
    end.

%% Checks whether a `lambda` parameter list contains any `!T` uniqueness annotation (which triggers
%% uniqueness checking to reject it).
xa_uq_ps_has_uniq_p(Ps) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false ->
            P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso
                al_pairp(al_cdr(P)) andalso
                al_truthy(xa_type_is_unique_p(al_nth(1, P)))) of
                true -> true;
                false -> xa_uq_ps_has_uniq_p(al_cdr(Ps))
            end
    end.

%% Fast-path scan detecting whether an expression tree uses `__xa_uniq`, `with-arena`, or `!T` lambda params.
xa_uq_scan_exprs_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_null((is_list(E) andalso E =/= [])) of
                true -> xa_uq_scan_exprs_p(Rem);
                false ->
                    Hd = al_car(E),
                    Args = al_cdr(E),
                    case is_atom(Hd) of
                        true ->
                            Hn = al_str(Hd),
                            case ((Hn =:= "with-arena") orelse (Hn =:= "vec-make") orelse (Hn =:= "__xa_b_vec-make")) of
                                true -> true;
                                false -> case (Hn =:= "__xa_uniq") of
                                    true -> case ((is_list(Args) andalso Args =/= []) andalso (not al_null(al_car(Args)))) of
                                        true -> true;
                                        false ->
                                            xa_uq_scan_exprs_p(
                                                case al_pairp(al_cdr(Args)) of
                                                    true -> al_cons(al_nth(1, Args), Rem);
                                                    false -> Rem
                                                end
                                            )
                                    end;
                                    false -> case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                        true -> xa_uq_scan_exprs_p(Rem);
                                        false -> case (Hn =:= "lambda") of
                                            true -> case ((is_list(Args) andalso Args =/= []) andalso al_truthy(xa_uq_ps_has_uniq_p(al_car(Args)))) of
                                                true -> true;
                                                false ->
                                                    Lbody = case (is_list(Args) andalso Args =/= []) of
                                                        true -> al_nth(4, xa_parse_lambda_hdr(Args));
                                                        false -> nil
                                                    end,
                                                    xa_uq_scan_exprs_p(
                                                        case (is_list(Lbody) andalso Lbody =/= []) of
                                                            true -> al_cons(Lbody, Rem);
                                                            false -> Rem
                                                        end
                                                    )
                                            end;
                                            false -> xa_uq_scan_exprs_p(
                                                case (is_list(Args) andalso Args =/= []) of
                                                    true -> al_cons(Args, Rem);
                                                    false -> Rem
                                                end
                                            )
                                        end
                                    end
                                end
                            end;
                        false ->
                            S1 = case (is_list(Args) andalso Args =/= []) of
                                true -> al_cons(Args, Rem);
                                false -> Rem
                            end,
                            S2 = case (is_list(Hd) andalso Hd =/= []) of
                                true -> al_cons(Hd, S1);
                                false -> S1
                            end,
                            xa_uq_scan_exprs_p(S2)
                    end
            end
    end.

%% Fast-path scan checking whether any function body in the module requires running the uniqueness/arena checker.
xa_uq_scan_funs_uses_p(Names, Funs) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false ->
            Frec = xa_sb_get_val(al_car(Names), Funs),
            case ((not (Frec =:= nil orelse Frec =:= [])) andalso
                (not al_null(al_nth(3, Frec))) andalso
                al_truthy(xa_uq_scan_exprs_p(al_nth(3, Frec)))) of
                true -> true;
                false -> xa_uq_scan_funs_uses_p(al_cdr(Names), Funs)
            end
    end.

%% Top-level uniqueness (`!vec`/`!map`/`!*-vec`) and `with-arena` purity verifier, fast-skipping modules
%% with no unique or arena constructs.
xa_check_unique_mod(Mod) ->
    "Enforce linear uniqueness (!vec/!map/!*-vec) and with-arena purity across module.",
    Names = xa_cmod_xcmfunord(Mod),
    Funs = xa_cmod_xcmfuns(Mod),
    Globs = xa_cmod_xcmglobs(Mod),
    Utbl = xa_uq_build_tbl(Funs, xa_cmod_utbl(Mod), Globs),
    Tops = xa_cmod_xcmtops(Mod),
    case (al_null(xa_uq_utbl_nonempty_p(Utbl)) andalso
        al_truthy(case al_truthy(xa_sb_has_p(" ?saw_uq_scan", Utbl)) of
            true -> al_null(xa_sb_has_p(" ?has_uniq_use", Utbl));
            false -> (al_null(xa_uq_scan_funs_uses_p(Names, Funs)) andalso al_null(xa_uq_scan_exprs_p(Tops)))
        end)) of
        true -> Mod;
        false ->
            Tt = xa_cmod_typtbl(Mod),
            Stypes = case (Tt =:= nil orelse Tt =:= []) of
                true -> nil;
                false -> al_car(al_cdr(Tt))
            end,
            _Ok1 = xa_uq_check_funs_par(Names, Funs, Utbl, Globs, Stypes, xa_cmod_sandbox_p(Mod)),
            _Ok2 = xa_uq_check_tops_loop(Tops, Funs, Utbl, Globs, Stypes, [nil], 1),
            Mod
    end.

%% Rest-map entry of a name: `(fixed-count . lambda-p)`, or `nil` when the name is not a variadic callee.
xa_rstl_get(Nm, Rmap) ->
    Hit = xa_sb_get(Nm, Rmap),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> nil;
        false -> al_cdr(Hit)
    end.

%% Fixed-parameter count of a rest-map entry, or `-1` for a plain or shadowed name.
xa_rstl_k(Ent) ->
    case (Ent =:= nil orelse Ent =:= []) of
        true -> -1;
        false -> al_car(Ent)
    end.

%% Shadows a binder name so a local binding of a variadic function name never packs its call sites.
xa_rstl_mask(Nm, Rmap) ->
    xa_sb_put(Nm, [-1], Rmap).

%% Shadows one binder spec (bare `x` or typed `(x T)`) in the rest map.
xa_rstl_mask_binder(B, Rmap) ->
    Nm = xa_chk_binder_name(B),
    case (Nm =:= nil orelse Nm =:= []) of
        true -> Rmap;
        false -> xa_rstl_mask(al_str(Nm), Rmap)
    end.

%% Shadows every binder of a `lambda`, `bind`, or `mv-let` parameter list.
xa_rstl_mask_binders(Bs, Rmap) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> Rmap;
        false -> xa_rstl_mask_binders(al_cdr(Bs), xa_rstl_mask_binder(al_car(Bs), Rmap))
    end.

%% Drops the `&rest` marker from a parameter list, leaving the rest binder as the final fixed parameter.
xa_rstl_strip_loop(Ps, Acc) ->
    case al_null((is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_rest_marker_p(al_car(Ps))) of
            true -> xa_rstl_strip_loop(al_cdr(Ps), Acc);
            false -> xa_rstl_strip_loop(al_cdr(Ps), al_cons(al_car(Ps), Acc))
        end
    end.

%% Compiled parameter list of a variadic function or lambda: the `&rest` marker names no slot of its own.
xa_rstl_strip_params(Ps) ->
    case (xa_rest_marker_idx(Ps, 0) < 0) of
        true -> Ps;
        false -> xa_rstl_strip_loop(Ps, nil)
    end.

%% Fixed-parameter count a `(lambda ...)` literal declares before `&rest`, or `-1` when it is not variadic.
xa_rstl_lam_ridx(E) ->
    case ((is_list(E) andalso E =/= []) andalso
        al_truthy(xa_proper_list_p(E)) andalso
        is_atom(al_car(E)) andalso
        (string:lowercase(al_str(al_car(E))) =:= "lambda") andalso
        al_pairp(al_cdr(E)) andalso
        al_truthy(xa_proper_list_p(al_nth(1, E)))) of
        true -> xa_rest_marker_idx(al_nth(1, E), 0);
        false -> -1
    end.

%% Builds the rest list of one call site: `nil` for no extra arguments, else a shadow-proof `list` call.
xa_rstl_pack(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> al_cons('__xa_b_list', Xs)
    end.

%% Splits a call's argument list after the `k` fixed arguments, returning `(fixed . extra)`.
xa_rstl_split(Args, K, Acc) ->
    case ((K =< 0) orelse al_null((is_list(Args) andalso Args =/= []))) of
        true -> al_cons(lists:reverse(Acc), Args);
        false -> xa_rstl_split(al_cdr(Args), (K - 1), al_cons(al_car(Args), Acc))
    end.

%% Rebuilds a variadic call from its final argument list: `("d" . hd)` is a direct call and
%% `("f" hd . callee)` a `funcall`/`apply` head whose callee expression is already rewritten.
xa_rstl_rebuild(Shape, Args) ->
    case (al_car(Shape) =:= "d") of
        true -> al_cons(al_cdr(Shape), Args);
        false -> [al_car(al_cdr(Shape)) | al_cons(al_cdr(al_cdr(Shape)), Args)]
    end.

%% True when a rewritten `apply` tail is syntactically a proper list, so the lowering can skip the runtime
%% check: the shadow-proof `__xa_b_list` the packer emits, a literal `nil`, a `list` call naming the builtin
%% (no local binder and no module function or global called `list`, see `xa-rstl-mask-user-builtins`), and
%% a quoted proper list are the only shapes proven here.
xa_rstl_tail_proper_p(E, Rmap) ->
    case (E =:= nil orelse E =:= []) of
        true -> true;
        false -> case al_null((is_list(E) andalso E =/= [])) of
            true -> nil;
            false -> case al_null(xa_proper_list_p(E)) of
                true -> nil;
                false -> case al_null(is_atom(al_car(E))) of
                    true -> nil;
                    false -> Hn = string:lowercase(al_str(al_car(E))),
                    case (Hn =:= "__xa_b_list") of
                        true -> true;
                        false -> case (Hn =:= "quote") of
                            true -> case al_pairp(al_cdr(E)) of true -> xa_proper_list_p(al_nth(1, E)); false -> nil end;
                            false -> case (Hn =:= "list") of
                                true -> al_null(xa_rstl_get("list", Rmap));
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Re-raises `apply`'s own diagnostic for a tail the guard has just proved is not a proper list. The packed
%% call shape has no runtime `apply` op left to raise it, so the runtime one is called on a tail that is
%% certain to fail, which words the error exactly as the evaluator does. `error` and `str` never run: they
%% only give this branch the diverging type the call's result type needs.
xa_rstl_apply_raise() ->
    ['__xa_b_error', ['__xa_b_str', ['__xa_b_apply', '__xa_b_list', '__xa_rest_apply_tail']]].

%% Wraps a lowered `apply` body in the proper-list guard, leaving a statically proven tail untouched.
xa_rstl_apply_guard(Body, Proper) ->
    case al_truthy(Proper) of
        true -> Body;
        false -> ['if', ['xa-std-proper-list-p', '__xa_rest_apply_tail'], Body, xa_rstl_apply_raise()]
    end.

%% Rewrites `(apply f a1 ... an L)` when every fixed argument is supplied syntactically: the surplus
%% leading arguments are appended in front of `L` to form the packed rest list.
xa_rstl_apply_wide(Shape, Lead, K, Tail) ->
    Sp = xa_rstl_split(Lead, K, nil),
    Extra = al_cdr(Sp),
    Rst = case (Extra =:= nil orelse Extra =:= []) of
        true -> Tail;
        false -> ['__xa_b_append', xa_rstl_pack(Extra), Tail]
    end,
    xa_rstl_rebuild(Shape, xa_append_fast(al_car(Sp), [Rst])).

%% Temporary name holding the i-th leading argument of a narrow `apply` rewrite.
xa_rstl_tmp_sym(I) ->
    al_sym(("__xa_rest_apply_a" ++ al_str(I))).

%% Binds each leading `apply` argument to its own temporary, in source order, so hoisting the rest list
%% out in front of them cannot reorder their side effects.
xa_rstl_apply_bnds(Lead, I, Acc) ->
    case al_null((is_list(Lead) andalso Lead =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_rstl_apply_bnds(al_cdr(Lead), (I + 1), al_cons([xa_rstl_tmp_sym(I), al_car(Lead)], Acc))
    end.

%% The temporaries standing in for the leading `apply` arguments, in order.
xa_rstl_apply_names(Lead, I, Acc) ->
    case al_null((is_list(Lead) andalso Lead =/= [])) of
        true -> lists:reverse(Acc);
        false -> xa_rstl_apply_names(al_cdr(Lead), (I + 1), al_cons(xa_rstl_tmp_sym(I), Acc))
    end.

%% Temporary symbol holding the i-th tail cursor (`__xa_rest_apply_tail` for 0, `__xa_rest_apply_t<i>` for i > 0).
xa_rstl_tail_sym(I) ->
    case (I == 0) of
        true -> '__xa_rest_apply_tail';
        false -> al_sym(("__xa_rest_apply_t" ++ al_str(I)))
    end.

%% Builds the fixed-argument extractions `(__xa_b_car t_0) ... (__xa_b_car t_{n-1})` from the narrowed tail cursors.
xa_rstl_step_cars(I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> xa_rstl_step_cars((I + 1), N, al_cons(['__xa_b_car', xa_rstl_tail_sym(I)], Acc))
    end.

%% Diagnostic for an `apply` whose rest list is too short to cover the callee's fixed parameters, worded
%% exactly as the evaluator and the runtime's own arity errors word it, trailing newline included, so an
%% `xa-try` sees the same message in every mode. Using the constant count `got` avoids emitting a `len` call
%% on an un-narrowed non-list tail inside dead branches.
xa_rstl_apply_err_n(Shape, K, Got) ->
    [
        '__xa_b_error',
        ("Arity mismatch: " ++ (case (al_car(Shape) =:= "d") of
            true -> al_str(al_cdr(Shape));
            false -> "function"
        end ++ (" expects at least " ++ (al_str(K) ++ (case (K =:= 1) of
            true -> " argument, got ";
            false -> " arguments, got "
        end ++ (al_str(Got) ++ "\n"))))))
    ].

%% Tail-recursively builds the nested `let` + `pairp` ladder from `i = need - 1` down to `0` so each cursor
%% variable is narrowed to `pair` before its `car`/`cdr` and short proper lists report exact constant count `nlead + i`.
xa_rstl_apply_short_loop(Shape, K, Nlead, I, Acc) ->
    case (I < 0) of
        true -> Acc;
        false ->
            Ti = xa_rstl_tail_sym(I),
            Chk = ['if', ['__xa_b_pairp', Ti], Acc, xa_rstl_apply_err_n(Shape, K, (Nlead + I))],
            Step = case (I > 0) of
                true -> ['let', [[Ti, ['__xa_b_cdr', xa_rstl_tail_sym((I - 1))]]], Chk];
                false -> Chk
            end,
            xa_rstl_apply_short_loop(Shape, K, Nlead, (I - 1), Step)
    end.

%% Rewrites `(apply f a1 ... an L)` when `L` still has to supply `need` fixed arguments: temporaries bind
%% the leading arguments and then `L`, the proper-list guard rejects a tail `apply` would reject, a nested
%% `pairp` ladder narrows each cursor and rejects a short list, and each cursor supplies one fixed argument
%% plus the final packed rest list.
xa_rstl_apply_narrow(Shape, Lead, Need, Tail, Proper) ->
    Nlead = xa_list_len(Lead),
    Bnds = xa_append_fast(xa_rstl_apply_bnds(Lead, 0, nil), [['__xa_rest_apply_tail', Tail]]),
    Call = xa_rstl_rebuild(
        Shape,
        xa_append_fast(
            xa_rstl_apply_names(Lead, 0, nil),
            xa_append_fast(xa_rstl_step_cars(0, Need, nil), [['__xa_b_cdr', xa_rstl_tail_sym((Need - 1))]])
        )
    ),
    Short = xa_rstl_apply_short_loop(Shape, (Nlead + Need), Nlead, (Need - 1), Call),
    ['let*', Bnds, xa_rstl_apply_guard(Short, Proper)].

%% Rewrites one `apply` argument list `(a1 ... an L)` against a variadic callee with `k` fixed parameters.
%% A tail that is not statically a proper list is bound to a temporary and checked once before it is
%% sliced or forwarded: the packed call shape replaces the runtime `apply` op, so without that check a
%% non-list or dotted tail would silently land in the rest slot instead of raising.
xa_rstl_mk_apply(Shape, Args, K, Rmap) ->
    N = (xa_list_len(Args) - 1),
    Sp = xa_rstl_split(Args, N, nil),
    Lead = al_car(Sp),
    Tl = al_car(al_cdr(Sp)),
    Proper = xa_rstl_tail_proper_p(Tl, Rmap),
    case (al_truthy(Proper) andalso
        (is_list(Tl) andalso Tl =/= []) andalso
        is_atom(al_car(Tl)) andalso
        (not (string:lowercase(al_str(al_car(Tl))) =:= "quote")) andalso
        ((N + xa_list_len(al_cdr(Tl))) >= K)) of
        true -> xa_rstl_mk_call(Shape, xa_append_fast(Lead, al_cdr(Tl)), K);
        false -> case (N < K) of
            true -> xa_rstl_apply_narrow(Shape, Lead, (K - N), Tl, Proper);
            false -> case al_truthy(Proper) of
                true -> xa_rstl_apply_wide(Shape, Lead, K, Tl);
                false -> [
                    'let*',
                    xa_append_fast(xa_rstl_apply_bnds(Lead, 0, nil), [['__xa_rest_apply_tail', Tl]]),
                    xa_rstl_apply_guard(
                        xa_rstl_apply_wide(Shape, xa_rstl_apply_names(Lead, 0, nil), K, '__xa_rest_apply_tail'),
                        nil
                    )
                ]
            end
        end
    end.

%% Packs a direct or `funcall` variadic call site from its rewritten argument list.
xa_rstl_mk_call(Shape, Args, K) ->
    Sp = xa_rstl_split(Args, K, nil),
    xa_rstl_rebuild(Shape, xa_append_fast(al_car(Sp), [xa_rstl_pack(al_cdr(Sp))])).

%% Raises the diagnostic for a `&rest` function or lambda value that leaves the statically packable call
%% positions. Its compiled signature is the packed `fixed + 1` one, so letting the reference escape would
%% call it against the un-packed source shape.
xa_rstl_escape_err() ->
    error(("Type error: a &rest function or lambda must be called directly, through funcall/apply, " ++ "or bound by let/let*; it cannot escape as a value")).

%% Rewrites a list of expressions, then hands the rebuilt list to the frame on top of the stack.
xa_rstl_list(Xs, Rmap, Kstk) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> xa_rstl_cont(nil, Kstk);
        false -> xa_rstl_expr(al_car(Xs), Rmap, al_cons([0, nil, al_cdr(Xs), Rmap], Kstk))
    end.

%% Rewrites the callee of a `funcall`/`apply`, where a `&rest` lambda name or literal is a legal operand.
xa_rstl_callee(E, Rmap, Kstk) ->
    case is_atom(E) of
        true -> xa_rstl_cont(E, Kstk);
        false -> case (xa_rstl_lam_ridx(E) >= 0) of
            true -> xa_rstl_lambda(E, Rmap, Kstk);
            false -> xa_rstl_expr(E, Rmap, Kstk)
        end
    end.

%% Rewrites a `(lambda params . body)` literal, dropping its `&rest` marker and masking its parameters.
%% The marker is validated here because stripping it runs before the typechecker sees the lambda. The
%% `-> RetType` and capability prefixes are spliced back untouched: a type expression is not an expression,
%% so walking it would pack or reject a type whose head happens to name a variadic function.
xa_rstl_lambda(E, Rmap, Kstk) ->
    Ps = al_nth(1, E),
    Ridx = xa_rest_marker_idx(Ps, 0),
    _Sh = case (Ridx < 0) of
        true -> true;
        false -> xa_chk_rest_tail(xa_nth_cdr_safe((Ridx + 1), Ps))
    end,
    _Ty = case (Ridx < 0) of
        true -> true;
        false -> xa_chk_rest_tail_type(xa_nth_cdr_safe((Ridx + 1), Ps))
    end,
    Sig = xa_split_defun_sig(al_cdr(al_cdr(E))),
    Pre0 = [al_car(E), xa_rstl_strip_params(Ps)],
    Pre1 = case al_truthy(al_car(Sig)) of
        true -> xa_append_fast(Pre0, ['->', al_nth(1, Sig)]);
        false -> Pre0
    end,
    Pre = case al_truthy(al_nth(2, Sig)) of
        true -> xa_append_fast(Pre1, [al_nth(3, Sig)]);
        false -> Pre1
    end,
    xa_rstl_list(al_nth(4, Sig), xa_rstl_mask_binders(Ps, Rmap), al_cons([1, Pre], Kstk)).

%% The `n`-th tail of a list, or `nil` when the list is shorter (used to reach a `&rest` tail).
xa_nth_cdr_safe(N, Xs) ->
    case (N =< 0) of
        true -> Xs;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xa_nth_cdr_safe((N - 1), al_cdr(Xs));
            false -> nil
        end
    end.

%% Rewrites `let`/`let*` bindings left to right, threading `&rest` lambda bindings into the body scope.
xa_rstl_let(Hd, Bnds, Body, RmapInit, RmapBody, Star, Kstk) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> xa_rstl_list(Body, RmapBody, al_cons([1, [Hd, nil]], Kstk));
        false ->
            B0 = al_car(Bnds),
            xa_rstl_init(
                al_nth(1, B0),
                RmapInit,
                al_cons([
                    2,
                    Hd,
                    nil,
                    al_cdr(Bnds),
                    Body,
                    RmapInit,
                    RmapBody,
                    Star,
                    al_car(B0),
                    xa_rstl_init_ridx(al_nth(1, B0))
                ], Kstk)
            )
    end.

%% Unwraps the `__xa_uniq` tag the macro rewriter puts around a typed `let`/`let*` initializer, returning
%% the initializer it wraps or `nil` when the expression is not such a wrapper.
xa_rstl_uniq_inner(E) ->
    case ((is_list(E) andalso E =/= []) andalso
        al_truthy(xa_proper_list_p(E)) andalso
        is_atom(al_car(E)) andalso
        (al_str(al_car(E)) =:= "__xa_uniq") andalso
        (xa_list_len(E) =:= 4)) of
        true -> al_nth(2, E);
        false -> nil
    end.

%% Fixed-parameter count a `let`/`let*` initializer declares, seen through the `__xa_uniq` tag a typed
%% binder adds, or `-1` when the initializer is not a `&rest` lambda.
xa_rstl_init_ridx(E) ->
    K = xa_rstl_lam_ridx(E),
    case (K >= 0) of
        true -> K;
        false -> xa_rstl_lam_ridx(xa_rstl_uniq_inner(E))
    end.

%% Rewrites a `let` binding initializer, where a `&rest` lambda literal is a legal right-hand side, both
%% bare and inside the `__xa_uniq` tag a typed binder wraps it in.
xa_rstl_init(E, Rmap, Kstk) ->
    Inner = xa_rstl_uniq_inner(E),
    case (xa_rstl_lam_ridx(E) >= 0) of
        true -> xa_rstl_lambda(E, Rmap, Kstk);
        false -> case (xa_rstl_lam_ridx(Inner) >= 0) of
            true -> xa_rstl_lambda(Inner, Rmap, al_cons([9, [al_car(E), al_nth(1, E)], [al_nth(3, E)]], Kstk));
            false -> xa_rstl_expr(E, Rmap, Kstk)
        end
    end.

%% Binds one `let`/`let*` variable in the body scope: a `&rest` lambda initializer records its fixed
%% count so its call sites pack, every other initializer only shadows the name.
xa_rstl_bind_var(Bvar, K, Rmap) ->
    Nm = xa_chk_binder_name(Bvar),
    case (Nm =:= nil orelse Nm =:= []) of
        true -> Rmap;
        false -> case (K >= 0) of
            true -> xa_sb_put(al_str(Nm), al_cons(K, true), Rmap);
            false -> xa_rstl_mask(al_str(Nm), Rmap)
        end
    end.

%% Rewrites `case` clause bodies, keeping each clause's datum head intact.
xa_rstl_case_cls(Pfx, Done, Todo, Rmap, Kstk) ->
    case al_null((is_list(Todo) andalso Todo =/= [])) of
        true -> xa_rstl_cont(xa_append_fast(Pfx, lists:reverse(Done)), Kstk);
        false ->
            Cl = al_car(Todo),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> xa_rstl_case_cls(Pfx, al_cons(Cl, Done), al_cdr(Todo), Rmap, Kstk);
                false -> xa_rstl_list(al_cdr(Cl), Rmap, al_cons([5, Pfx, Done, al_cdr(Todo), Rmap, al_car(Cl)], Kstk))
            end
    end.

%% Rewrites `cond` clauses, where the test and every body form is an ordinary expression.
xa_rstl_cond_cls(Pfx, Done, Todo, Rmap, Kstk) ->
    case al_null((is_list(Todo) andalso Todo =/= [])) of
        true -> xa_rstl_cont(xa_append_fast(Pfx, lists:reverse(Done)), Kstk);
        false ->
            Cl = al_car(Todo),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> xa_rstl_cond_cls(Pfx, al_cons(Cl, Done), al_cdr(Todo), Rmap, Kstk);
                false -> xa_rstl_list(Cl, Rmap, al_cons([7, Pfx, Done, al_cdr(Todo), Rmap], Kstk))
            end
    end.

%% Fixed-parameter count of a `funcall`/`apply` callee expression, or `-1` when it is not variadic.
xa_rstl_callee_k(E, Rmap) ->
    case is_atom(E) of
        true -> xa_rstl_k(xa_rstl_get(al_str(E), Rmap));
        false -> case (is_list(E) andalso E =/= []) of
            true -> xa_rstl_lam_ridx(E);
            false -> -1
        end
    end.

%% Call shape a rewritten variadic callee rebuilds into: a direct call for a module function named by a
%% symbol, otherwise a shadow-proof `funcall` on the closure value.
xa_rstl_callee_shape(Orig, Rewritten, Rmap) ->
    Ent = case is_atom(Orig) of
        true -> xa_rstl_get(al_str(Orig), Rmap);
        false -> nil
    end,
    case (is_atom(Orig) andalso (not (Ent =:= nil orelse Ent =:= [])) andalso al_null(al_cdr(Ent))) of
        true -> al_cons("d", Orig);
        false -> ["f" | al_cons('__xa_b_funcall', Rewritten)]
    end.

%% Rejects a `&rest` function used as a `->>` pipeline step, where the threaded value would silently
%% become one more fixed argument instead of a packed rest element.
xa_rstl_thread_chk(Steps, Rmap) ->
    case al_null((is_list(Steps) andalso Steps =/= [])) of
        true -> true;
        false ->
            S = al_car(Steps),
            Nm = case is_atom(S) of
                true -> al_str(S);
                false -> case ((is_list(S) andalso S =/= []) andalso is_atom(al_car(S))) of
                    true -> al_str(al_car(S));
                    false -> nil
                end
            end,
            case ((not (Nm =:= nil orelse Nm =:= [])) andalso (xa_rstl_k(xa_rstl_get(Nm, Rmap)) >= 0)) of
                true -> error(("Type error: &rest function " ++ (Nm ++ " cannot be a ->> pipeline step")));
                false -> xa_rstl_thread_chk(al_cdr(Steps), Rmap)
            end
    end.

%% Rewrites one expression, packing every statically known variadic call site it contains. A `&rest`
%% lambda literal in head position is an immediate application, so it packs like a `funcall` instead of
%% being walked as an escaping operand.
xa_rstl_expr(E, Rmap, Kstk) ->
    case is_atom(E) of
        true -> case (xa_rstl_k(xa_rstl_get(al_str(E), Rmap)) >= 0) of
            true -> xa_rstl_escape_err();
            false -> xa_rstl_cont(E, Kstk)
        end;
        false -> case al_null((is_list(E) andalso E =/= [])) of
            true -> xa_rstl_cont(E, Kstk);
            false -> case al_null(xa_proper_list_p(E)) of
                true -> xa_rstl_cont(E, Kstk);
                false -> case (xa_rstl_lam_ridx(al_car(E)) >= 0) of
                    true -> xa_rstl_callee(
                        al_car(E),
                        Rmap,
                        al_cons([8, al_cdr(E), Rmap, xa_rstl_lam_ridx(al_car(E)), nil, al_car(E)], Kstk)
                    );
                    false -> case al_null(is_atom(al_car(E))) of
                        true -> xa_rstl_list(E, Rmap, Kstk);
                        false -> xa_rstl_form(al_car(E), al_str(al_car(E)), al_cdr(E), Rmap, Kstk)
                    end
                end
            end
        end
    end.

%% True when a name is bound by an enclosing binder or masked as a module definition, so a head spelled
%% `funcall` or `apply` names that value instead of the builtin.
xa_rstl_shadowed_p(Nm, Rmap) ->
    (not al_null(xa_sb_get(Nm, Rmap))).

%% Dispatches one compound form: `quote` and `#(...)` literals are data and stay untouched, binding forms
%% rescope the rest map, an unshadowed `funcall`/`apply` resolves its callee first, and every other head
%% falls through to a plain argument rewrite. A shadowed `funcall`/`apply` (a local binder, or a module
%% function masked by `xa-rstl-mask-user-builtins`) names that value, not the builtin: the call is an
%% ordinary call whose operands are all ordinary arguments, so a `&rest` name among them escapes exactly
%% as it would into any other function.
xa_rstl_form(Hd, Hn, Args, Rmap, Kstk) ->
    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
        true -> xa_rstl_cont(al_cons(Hd, Args), Kstk);
        false -> case (Hn =:= "lambda") of
            true -> case (xa_rest_marker_idx(
                case (is_list(Args) andalso Args =/= []) of
                    true -> al_car(Args);
                    false -> nil
                end,
                0
            ) >= 0) of
                true -> xa_rstl_escape_err();
                false -> xa_rstl_lambda(al_cons(Hd, Args), Rmap, Kstk)
            end;
            false -> case (((Hn =:= "let") orelse (Hn =:= "let*")) andalso (is_list(Args) andalso Args =/= [])) of
                true -> xa_rstl_let(Hd, al_car(Args), al_cdr(Args), Rmap, Rmap, (Hn =:= "let*"), Kstk);
                false -> case (((Hn =:= "bind") orelse (Hn =:= "mv-let")) andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    al_pairp(al_cdr(Args))) of
                    true -> xa_rstl_expr(
                        al_nth(1, Args),
                        Rmap,
                        al_cons([6, Hd, al_car(Args), al_cdr(al_cdr(Args)), Rmap], Kstk)
                    );
                    false -> case ((Hn =:= "case") andalso (is_list(Args) andalso Args =/= [])) of
                        true -> xa_rstl_expr(al_car(Args), Rmap, al_cons([4, Hd, al_cdr(Args), Rmap], Kstk));
                        false -> case (Hn =:= "cond") of
                            true -> xa_rstl_cond_cls([Hd], nil, Args, Rmap, Kstk);
                            false -> case (Hn =:= "->>") of
                                true -> _Ok = xa_rstl_thread_chk(
                                    case (is_list(Args) andalso Args =/= []) of
                                        true -> al_cdr(Args);
                                        false -> nil
                                    end,
                                    Rmap
                                ),
                                xa_rstl_list(Args, Rmap, al_cons([1, [Hd]], Kstk));
                                false -> case (((Hn =:= "funcall") orelse (Hn =:= "apply")) andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    al_null(xa_rstl_shadowed_p(Hn, Rmap)) andalso
                                    (xa_rstl_callee_k(al_car(Args), Rmap) >= 0) andalso
                                    ((Hn =:= "funcall") orelse al_pairp(al_cdr(Args)))) of
                                    true -> xa_rstl_callee(
                                        al_car(Args),
                                        Rmap,
                                        al_cons([8, al_cdr(Args), Rmap, xa_rstl_callee_k(al_car(Args), Rmap), (Hn =:= "apply"), al_car(Args)], Kstk)
                                    );
                                    false -> K = xa_rstl_k(xa_rstl_get(Hn, Rmap)),
                                    case (K < 0) of
                                        true -> xa_rstl_list(Args, Rmap, al_cons([1, [Hd]], Kstk));
                                        false -> xa_rstl_list(Args, Rmap, al_cons([3, al_cons("d", Hd), K, nil, Rmap], Kstk))
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Continuation handler rebuilding each rewritten form and packing the variadic call sites.
xa_rstl_cont(Val, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 0) of
                true -> Ndone = al_cons(Val, al_nth(1, Fr)),
                Todo = al_nth(2, Fr),
                case al_null((is_list(Todo) andalso Todo =/= [])) of
                    true -> xa_rstl_cont(lists:reverse(Ndone), Rem);
                    false -> xa_rstl_expr(al_car(Todo), al_nth(3, Fr), al_cons([0, Ndone, al_cdr(Todo), al_nth(3, Fr)], Rem))
                end;
                false -> case (Kind =:= 1) of
                    true -> xa_rstl_cont(xa_append_fast(al_nth(1, Fr), Val), Rem);
                    false -> case (Kind =:= 2) of
                        true -> Hd = al_nth(1, Fr),
                        Bvar = al_nth(8, Fr),
                        Ndone_1 = al_cons([Bvar, Val], al_nth(2, Fr)),
                        Btodo = al_nth(3, Fr),
                        Body = al_nth(4, Fr),
                        Star = al_nth(7, Fr),
                        NbodyMap = xa_rstl_bind_var(Bvar, al_nth(9, Fr), al_nth(6, Fr)),
                        NinitMap = case al_truthy(Star) of
                            true -> NbodyMap;
                            false -> al_nth(5, Fr)
                        end,
                        case al_null((is_list(Btodo) andalso Btodo =/= [])) of
                            true -> xa_rstl_list(Body, NbodyMap, al_cons([1, [Hd, lists:reverse(Ndone_1)]], Rem));
                            false ->
                                xa_rstl_init(
                                    al_nth(1, al_car(Btodo)),
                                    NinitMap,
                                    al_cons([
                                        2,
                                        Hd,
                                        Ndone_1,
                                        al_cdr(Btodo),
                                        Body,
                                        NinitMap,
                                        NbodyMap,
                                        Star,
                                        al_car(al_car(Btodo)),
                                        xa_rstl_init_ridx(al_nth(1, al_car(Btodo)))
                                    ], Rem)
                                )
                        end;
                        false -> case (Kind =:= 3) of
                            true -> xa_rstl_cont(
                                case al_null(al_nth(3, Fr)) of
                                    true -> xa_rstl_mk_call(al_nth(1, Fr), Val, al_nth(2, Fr));
                                    false -> xa_rstl_mk_apply(al_nth(1, Fr), Val, al_nth(2, Fr), al_nth(4, Fr))
                                end,
                                Rem
                            );
                            false -> case (Kind =:= 4) of
                                true -> xa_rstl_case_cls([al_nth(1, Fr), Val], nil, al_nth(2, Fr), al_nth(3, Fr), Rem);
                                false -> case (Kind =:= 5) of
                                    true -> xa_rstl_case_cls(
                                        al_nth(1, Fr),
                                        al_cons(al_cons(al_nth(5, Fr), Val), al_nth(2, Fr)),
                                        al_nth(3, Fr),
                                        al_nth(4, Fr),
                                        Rem
                                    );
                                    false -> case (Kind =:= 6) of
                                        true -> xa_rstl_list(
                                            al_nth(3, Fr),
                                            xa_rstl_mask_binders(al_nth(2, Fr), al_nth(4, Fr)),
                                            al_cons([1, [al_nth(1, Fr), al_nth(2, Fr), Val]], Rem)
                                        );
                                        false -> case (Kind =:= 7) of
                                            true -> xa_rstl_cond_cls(al_nth(1, Fr), al_cons(Val, al_nth(2, Fr)), al_nth(3, Fr), al_nth(4, Fr), Rem);
                                            false -> case (Kind =:= 8) of
                                                true -> xa_rstl_list(
                                                    al_nth(1, Fr),
                                                    al_nth(2, Fr),
                                                    al_cons([
                                                        3,
                                                        xa_rstl_callee_shape(al_nth(5, Fr), Val, al_nth(2, Fr)),
                                                        al_nth(3, Fr),
                                                        al_nth(4, Fr),
                                                        al_nth(2, Fr)
                                                    ], Rem)
                                                );
                                                false -> xa_rstl_cont(xa_append_fast(al_nth(1, Fr), al_cons(Val, al_nth(2, Fr))), Rem)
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

%% Rewrites one top-level expression or function body form list.
xa_rstl_body(Body, Rmap) ->
    xa_rstl_list(Body, Rmap, nil).

%% Collects variadic functions as rest-map entries keyed by function name, reading the fixed-parameter
%% counts `xa-scan-record-rest` (own definitions) and `xa-xif-apply-sig-if` (imported sibling signatures)
%% stored under `" ?rest:<name>"`. A name already in `acc` that carries no entry is masked, so a local
%% non-variadic definition shadows a same-named imported variadic one instead of packing its call sites.
xa_rstl_collect(Names, St0, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Names),
            Rhit = xa_sb_get((" ?rest:" ++ Fn), St0),
            xa_rstl_collect(
                al_cdr(Names),
                St0,
                case (not (Rhit =:= nil orelse Rhit =:= [])) of
                    true -> xa_sb_put(Fn, [al_cdr(Rhit)], Acc);
                    false -> case al_null(xa_rstl_get(Fn, Acc)) of
                        true -> Acc;
                        false -> xa_rstl_mask(Fn, Acc)
                    end
                end
            )
    end.

%% Cheap structural pre-check for a `&rest` marker anywhere in code, so a module with no variadic function
%% and no `&rest` lambda skips the rewrite entirely. `quote` and `#(...)` data are skipped: a datum is never a
%% parameter list, and `quote` / `__xa_vec_lit` are rejected as binder names, so no parameter list starts
%% with them. A `quasiquote` template is not data (its unquoted operands are code), so `xa-rstl-has-rest-qq`
%% searches it whole. Atoms are tested in place by the spine walker below (the inline `eq` is
%% `xa-rest-marker-p`), so the scan allocates one stack cell per nested list rather than two per cons.
xa_rstl_has_rest_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            case al_null((is_list(E) andalso E =/= [])) of
                true -> case (E =:= '&rest') of
                    true -> true;
                    false -> xa_rstl_has_rest_loop(al_cdr(Stk))
                end;
                false -> case al_truthy(xa_rstl_datum_form_p(E)) of
                    true -> xa_rstl_has_rest_loop(al_cdr(Stk));
                    false -> case (al_car(E) =:= quasiquote) of
                        true -> xa_rstl_has_rest_qq(al_cdr(E), nil, al_cdr(Stk));
                        false -> case ((al_car(E) =:= 'case') andalso al_pairp(al_cdr(E))) of
                            true -> xa_rstl_has_rest_case(al_cdr(al_cdr(E)), al_cons(al_car(al_cdr(E)), al_cdr(Stk)));
                            false -> xa_rstl_has_rest_spine(E, al_cdr(Stk))
                        end
                    end
                end
            end
    end.

%% Searches an unexpanded `quasiquote` template for `xa-rstl-has-rest-loop`, then resumes its stack `stk`.
%% The pre-check of `xa-air-rest-apply-plp-p` runs before quasiquote expansion, and a `,`/`,@` operand is code
%% even inside a `quote` or `#(...)` sub-template (`` `#(,x) `` and `` `(quote ,x) `` both evaluate `x`), so
%% nothing in the template is skipped as a datum: every atom is tested, and nested lists and raw vectors wait on
%% the template's own worklist `qs`. A `&rest` symbol that is only template data is a harmless false positive.
xa_rstl_has_rest_qq(E, Qs, Stk) ->
    case (is_list(E) andalso E =/= []) of
        true -> A = al_car(E),
        case ((is_list(A) andalso A =/= []) orelse (is_tuple(A) andalso element(1, A) =:= al_vec)) of
            true -> xa_rstl_has_rest_qq(al_cdr(E), al_cons(A, Qs), Stk);
            false -> case (A =:= '&rest') of
                true -> true;
                false -> xa_rstl_has_rest_qq(al_cdr(E), Qs, Stk)
            end
        end;
        false -> case (is_tuple(E) andalso element(1, E) =:= al_vec) of
            true -> xa_rstl_has_rest_qq(xa_qq_vec_to_list(E, (al_len(E) - 1), nil), Qs, Stk);
            false -> case (E =:= '&rest') of
                true -> true;
                false -> case (is_list(Qs) andalso Qs =/= []) of
                    true -> xa_rstl_has_rest_qq(al_car(Qs), al_cdr(Qs), Stk);
                    false -> xa_rstl_has_rest_loop(Stk)
                end
            end
        end
    end.

%% Walks the clauses of a `case` form for `xa-rstl-has-rest-loop`, mirroring `xa-rstl-case-cls`: a clause head
%% is a datum, possibly the symbol `quote` (a clause written `'(...)` matches the symbol `quote`), so only that
%% head is skipped and every body form is pushed as code instead of the clause being skipped as a quoted list.
xa_rstl_has_rest_case(Cls, Stk) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> case (Cls =:= '&rest') of
            true -> true;
            false -> xa_rstl_has_rest_loop(Stk)
        end;
        false -> case al_pairp(al_car(Cls)) of
            true -> xa_rstl_has_rest_case(al_cdr(Cls), xa_rstl_push_forms(al_cdr(al_car(Cls)), Stk));
            false -> case (al_car(Cls) =:= '&rest') of
                true -> true;
                false -> xa_rstl_has_rest_case(al_cdr(Cls), Stk)
            end
        end
    end.

%% Pushes every form of a body list (and a dotted tail atom) onto the `xa-rstl-has-rest-loop` stack.
xa_rstl_push_forms(Xs, Stk) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_rstl_push_forms(al_cdr(Xs), al_cons(al_car(Xs), Stk));
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> Stk;
            false -> al_cons(Xs, Stk)
        end
    end.

%% Walks one list spine for `xa-rstl-has-rest-loop`: an atom element or dotted tail is tested on the spot and
%% every nested list is pushed for the outer loop.
xa_rstl_has_rest_spine(E, Stk) ->
    case (is_list(E) andalso E =/= []) of
        true -> A = al_car(E),
        case (is_list(A) andalso A =/= []) of
            true -> xa_rstl_has_rest_spine(al_cdr(E), al_cons(A, Stk));
            false -> case (A =:= '&rest') of
                true -> true;
                false -> xa_rstl_has_rest_spine(al_cdr(E), Stk)
            end
        end;
        false -> case (E =:= '&rest') of
            true -> true;
            false -> xa_rstl_has_rest_loop(Stk)
        end
    end.

%% True for a `(quote ...)` or `(__xa_vec_lit ...)` literal, whose contents are data rather than code.
xa_rstl_datum_form_p(E) ->
    H = al_car(E),
    ((H =:= quote) orelse (H =:= '__xa_vec_lit')).

%% True when any function body or top-level form still contains a `&rest` lambda.
xa_rstl_any_lam_rest_p(Names, Funs, Tops) ->
    case al_truthy(xa_rstl_has_rest_loop(Tops)) of
        true -> true;
        false -> case (Names =:= nil orelse Names =:= []) of
            true -> nil;
            false -> Frec = xa_sb_get_val(al_car(Names), Funs),
            case ((not (Frec =:= nil orelse Frec =:= [])) andalso
                al_truthy(xa_rstl_has_rest_loop(al_nth(3, Frec)))) of
                true -> true;
                false -> xa_rstl_any_lam_rest_p(al_cdr(Names), Funs, Tops)
            end
        end
    end.

%% Lowers one function record: compiled parameters lose the `&rest` marker, the recorded arity becomes
%% `fixed + 1`, and the body's variadic call sites pack their extra arguments.
xa_rstl_fn_loop(Names, Funs, Rmap) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Funs;
        false ->
            Fn = al_car(Names),
            Frec = xa_sb_get_val(Fn, Funs),
            case (Frec =:= nil orelse Frec =:= []) of
                true -> xa_rstl_fn_loop(al_cdr(Names), Funs, Rmap);
                false ->
                    Ps = xa_rstl_strip_params(al_nth(2, Frec)),
                    Nbody = xa_rstl_body(al_nth(3, Frec), xa_rstl_mask_binders(al_nth(2, Frec), Rmap)),
                    Nrec = [al_nth(0, Frec), xa_list_len(Ps), Ps, Nbody],
                    xa_rstl_fn_loop(al_cdr(Names), xa_sb_put(Fn, Nrec, Funs), Rmap)
            end
    end.

%% Masks one builtin name the module redefines as a function or global (a variadic user definition keeps its
%% own rest-map entry).
xa_rstl_mask_user_name(Nm, Funs, Globs, Rmap) ->
    case ((al_truthy(xa_sb_has_p(Nm, Funs)) orelse al_truthy(xa_sb_has_p(Nm, Globs))) andalso
        al_null(xa_rstl_get(Nm, Rmap))) of
        true -> xa_rstl_mask(Nm, Rmap);
        false -> Rmap
    end.

%% Rest map the rewrite runs with: a module function or global named `list`, `apply` or `funcall` shadows
%% the builtin, so the name is masked. `xa-rstl-tail-proper-p` then stops taking a `(list ...)` tail of
%% `apply` as a proven proper list, and a call through a user `apply`/`funcall` is an ordinary call.
xa_rstl_mask_user_builtins(Funs, Globs, Rmap) ->
    xa_rstl_mask_user_name(
        "funcall",
        Funs,
        Globs,
        xa_rstl_mask_user_name("apply", Funs, Globs, xa_rstl_mask_user_name("list", Funs, Globs, Rmap))
    ).

%% Lowers every `&rest` function, lambda and call site of a scanned module to fixed arity, leaving the
%% module unchanged when it declares no variadic function, imports none, and contains no `&rest` lambda.
%% Imported variadic siblings (` ?rest_ext`, filled from their XIF1 stubs) are collected first so a
%% cross-unit call packs exactly like a same-file one; the module's own definitions override them. The
%% pass runs once per module: `" ?rest_lowered"` records that its variadic call sites are packed, so the
%% safety-net call in `xa-air-l-scan-cmod` never packs a second rest list around the first, and the soft
%% `" ?rest_none"` (which `xa-typ-st-has-only-ho-p` ignores, so no typing decision changes) records that the
%% scan found nothing, so that call does not rescan the module either.
xa_rstl_lower_cmod(Cmod) ->
    Tt = xa_cmod_typtbl(Cmod),
    Ft = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(Tt)
    end,
    St0 = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    case (al_truthy(xa_sb_has_p(" ?rest_lowered", St0)) orelse
        al_truthy(xa_sb_has_p(" ?rest_none", St0))) of
        true -> Cmod;
        false ->
            Names = xa_cmod_xcmfunord(Cmod),
            Funs = xa_cmod_xcmfuns(Cmod),
            Tops = xa_cmod_xcmtops(Cmod),
            Rmap = case al_truthy(xa_rest_any_p(St0)) of
                true -> xa_rstl_collect(Names, St0, xa_rstl_collect(xa_sb_get_val(" ?rest_ext", St0), St0, nil));
                false -> nil
            end,
            case ((not (Rmap =:= nil orelse Rmap =:= [])) orelse
                al_truthy(xa_rstl_any_lam_rest_p(Names, Funs, Tops))) of
                true -> Rmap1 = xa_rstl_mask_user_builtins(Funs, xa_cmod_xcmglobs(Cmod), Rmap),
                xa_cmod_upd(
                    xa_cmod_set_typtbl(Cmod, [Ft, xa_sb_put(" ?rest_lowered", true, St0)]),
                    ':funs',
                    xa_rstl_fn_loop(Names, Funs, Rmap1),
                    ':tops',
                    xa_rstl_body(Tops, Rmap1)
                );
                false -> case (St0 =:= nil orelse St0 =:= []) of
                    true -> Cmod;
                    false -> xa_cmod_set_typtbl(Cmod, [Ft, xa_sb_put(" ?rest_none", true, St0)])
                end
            end
    end.

%% Splits a `(trait ...)` form's arguments for `xa-check-internal-loop`: validates the header, `:super` clauses
%% and body-less method headers with `xa-chk-decl-loop`, while pushing default `(def ...)` / `(defun ...)`
%% members onto `rem` as top-level forms so quoted literals (`'ok`) and expressions in their bodies are checked
%% as code rather than rejected as declaration binders.
xa_chk_trait_args(Args, Rem) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> Rem;
        false ->
            It = al_car(Args),
            case ((is_list(It) andalso It =/= []) andalso
                is_atom(al_car(It)) andalso
                al_truthy(begin
                    H = string:lowercase(al_str(al_car(It))),
                    ((H =:= "def") orelse (H =:= "defun"))
                end)) of
                true -> xa_chk_trait_args(al_cdr(Args), al_cons(al_cons(It, true), Rem));
                false ->
                    _Dok = xa_chk_decl_loop([It]),
                    xa_chk_trait_args(al_cdr(Args), Rem)
            end
    end.

%% Counts the `!`-prefixed effect parameters of one declaration's type-parameter list.
xa_gtyp_ev_neff(Tps, N) ->
    case al_null((is_list(Tps) andalso Tps =/= [])) of
        true -> N;
        false ->
            xa_gtyp_ev_neff(
                al_cdr(Tps),
                case (is_list(al_car(Tps)) andalso (al_len(al_car(Tps)) > 1) andalso (al_at(al_car(Tps), 0) =:= 33)) of
                    true -> (N + 1);
                    false -> N
                end
            )
    end.

%% Total effect parameters across every variance declaration: each changing fixpoint pass demotes at least one of
%% them, so this count plus one bounds `xa-gtyp-ev-fix` without ever truncating a converging iteration.
xa_gtyp_ev_nparams(Decls, N) ->
    case (Decls =:= nil orelse Decls =:= []) of
        true -> N;
        false -> xa_gtyp_ev_nparams(al_cdr(Decls), xa_gtyp_ev_neff(al_nth(1, al_car(Decls)), N))
    end.

%% Folds one normalized operand base into the exactness class of an arithmetic or comparison call: `exact` while
%% every known operand is `i64`/`int`, `f64` while every one is `f64`, nil while none is known, and `bad` on a
%% `num` operand or an exact-with-float mix, both of which the runtime, `alien-verify` and Lean 4 reject.
xa_num_exact_join(Acc, T0) ->
    case (Acc =:= bad) of
        true -> bad;
        false -> case (T0 =:= "num") of
            true -> bad;
            false -> case al_truthy(xa_str_in(T0, "i64", "i64b", "int")) of
                true -> case ((Acc =:= nil orelse Acc =:= []) orelse (Acc =:= exact)) of
                    true -> exact;
                    false -> bad
                end;
                false -> case (T0 =:= "f64") of
                    true -> case ((Acc =:= nil orelse Acc =:= []) orelse (Acc =:= f64)) of
                        true -> f64;
                        false -> bad
                    end;
                    false -> Acc
                end
            end
        end
    end.

%% The one diagnostic both passes raise when an arithmetic or comparison call mixes exactness.
xa_num_exact_err(Fname, Hn) ->
    error(("Type error in " ++ (Fname ++ (": operands of " ++ (Hn ++ " must be all exact integers or all f64"))))).

%% Exactness class of a generic-pass builtin call's already-inferred argument types (a flow-refined rigid
%% parameter `("tp" a kind)` counts as its refined kind, so a `numberp`-refined `int` never mixes with `f64`).
xa_gtyp_num_fold(Args, Subst, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Acc;
        false ->
            T0 = xa_gtyp_deref(al_car(Args), Subst),
            xa_gtyp_num_fold(
                al_cdr(Args),
                Subst,
                xa_num_exact_join(
                    Acc,
                    case xa_gtyp_tp_ref_kind(T0) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            T0
                    end
                )
            )
    end.

%% Argument gate of the generic arithmetic and comparison builtins: the exactness rule, then the known-non-numeric
%% check (`=` keeps its gradual argument contract and is held only to exactness).
xa_gtyp_chk_num_ops(Hn, Args, State, Dyn) ->
    _X = case (xa_gtyp_num_fold(Args, al_car(Dyn), nil) =:= bad) of
        true -> xa_num_exact_err(al_at(State, 0), Hn);
        false -> true
    end,
    case (Hn =:= "=") of
        true -> Dyn;
        false -> xa_gtyp_chk_num_args(Hn, Args, State, Dyn)
    end.

%% Exactness class of a Pass A builtin call's operands, read through the generic checker's base normalization.
xa_typ_num_fold(Args, Env, State, Acc) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> Acc;
        false ->
            xa_typ_num_fold(
                al_cdr(Args),
                Env,
                State,
                xa_num_exact_join(Acc, xa_gtyp_norm_base(xa_typ_infer_val(al_car(Args), Env, State)))
            )
    end.

%% Expected argument type at position `idx` of a builtin call, gated by the all-operand exactness rule of the
%% arithmetic and comparison builtins: at position 0 a `num` operand or an exact-with-float mix is rejected
%% before any single position is checked, because the runtime traps on both.
xa_typ_bi_argk(Hn, Argc, Args, Idx, Env, State) ->
    _X = case ((Idx =:= 0) andalso
        al_truthy(xa_str_in(Hn, "+", "-", "*", "/", "<", "<=", ">", ">=", "=")) andalso
        (xa_typ_num_fold(Args, Env, State, nil) =:= bad)) of
        true -> xa_num_exact_err(al_car(State), Hn);
        false -> true
    end,
    xa_typ_builtin_arg_type(Hn, Argc, Idx).

%% Lowercase names of a symbol list, dropping every element that is not a symbol.
xa_tr_lows(Xs, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_tr_lows(
                al_cdr(Xs),
                case is_atom(al_car(Xs)) of
                    true -> al_cons(string:lowercase(al_str(al_car(Xs))), Acc);
                    false -> Acc
                end
            )
    end.

%% Constraint slot of a blanket-impl coherence record: one `("<tparam>" "<trait>" ...)` entry per constrained type
%% parameter, the shape `xal-xif-impl-constraints-p` validates (an unconstrained parameter contributes none). The walk
%% stops at `:where`: a constraint there names its trait first, and the impl's transported templates carry it.
xa_tr_bimpl_cons(Xs, Acc) ->
    case (al_null((is_list(Xs) andalso Xs =/= [])) orelse al_truthy(xa_tref_where_kw_p(al_car(Xs)))) of
        true -> lists:reverse(Acc);
        false ->
            E = case (al_pairp(al_car(Xs)) andalso al_truthy(xa_proper_list_p(al_car(Xs)))) of
                true -> xa_tr_lows(al_car(Xs), nil);
                false -> nil
            end,
            xa_tr_bimpl_cons(
                al_cdr(Xs),
                case (xa_list_len(E) >= 2) of
                    true -> al_cons(E, Acc);
                    false -> Acc
                end
            )
    end.

%% Validates the optional constraint slot of a seeded `__xa_impl_meta` record, mirroring
%% `xal-xif-impl-constraints-p` in `tools/xa_xao_linker.aln` so both ends accept the same records.
xa_tr_valid_impl_cons_p(Cs) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> true;
        false -> case al_null((is_list(Cs) andalso Cs =/= [])) of
            true -> nil;
            false -> case (al_pairp(al_car(Cs)) andalso
                al_truthy(xa_proper_list_p(al_car(Cs))) andalso
                (xa_list_len(al_car(Cs)) >= 2) andalso
                al_truthy(xa_tr_valid_supers_p(al_car(Cs)))) of
                true -> xa_tr_valid_impl_cons_p(al_cdr(Cs));
                false -> nil
            end
        end
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_div(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    Q = A div B,
    case (A rem B =/= 0) andalso ((A < 0) =/= (B < 0)) of
        true -> Q - 1;
        false -> Q
    end;
al_div(A, B) when is_float(A), is_float(B) ->
    A / B.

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

al_vec_push({al_vec, V}, X) when is_list(V) ->
    case length(V) < 33554432 of true -> {al_vec, V ++ [X]}; false -> erlang:error(badarg) end;
al_vec_push(_, _) -> erlang:error(badarg).

