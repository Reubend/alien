% [Alien pure view (erlang) | 140 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_o2_lin_push_seq/5, xa_o2_lin_push_all_nontail/4, xa_o2_lin_push_cond/5, xa_o2_lin_push_case/5, xa_o2_lin_find_cdr_alias/4, xa_o2_lin_other_rhss/4, xa_o2_lin_let/5, xa_o2_lin_letstar/5, xa_o2_lin_self_arg_k/3, xa_o2_lin_push_other_args/6, xa_o2_lin_loop/5, xa_o2_lin_if/9, xa_o2_lin_safe_read_p/4, xa_o2_check_linear_body/6, xa_o2_lin_reads_unshadowed_p/1, xa_o2_lin_init_flags/11, xa_o2_body_mentions_spine/3, xa_o2_body_mentions_tbl_loop/2, xa_o2_fbip_body_mask_loop/3, xa_o2_fresh_spine_p/3, xa_o2_lin_merge_ext/5, xa_o2_lin_record_call/6, xa_o2_lin_scan_loop/4, xa_o2_lin_scan_defuns/3, xa_o2_lin_ops_shadowed_p/1, xa_o2_lin_collect_names/3, xa_o2_lin_finalize/4, xa_o2_fresh_vec_p/3, xa_o2_vlin_push_seq/5, xa_o2_vlin_push_nontail/4, xa_o2_vlin_push_other_args/6, xa_o2_vlin_push_cond/5, xa_o2_vlin_push_case/5, xa_o2_vlin_let_bnds_ok_p/1, xa_o2_vlin_letstar_step/6, xa_o2_vlin_safe_read_push/6, xa_o2_vlin_self_arg_k/4, xa_o2_vlin_loop/6, xa_o2_check_vlin_body/7, xa_o2_vlin_init_flags/11, xa_o2_vlin_merge_ext/5, xa_o2_vlin_merge_self/7, xa_o2_vlin_record_call/7, xa_o2_vlin_scan_loop/4, xa_o2_vlin_scan_defuns/3, xa_lintbl_cons/1, xa_lintbl_vec/1, xa_lintbl_map/1, xa_lintbl_rev/1, xa_lintbl_noalloc/1, xa_lintbl_total/1, xa_lintbl_bce/1, xa_o2_vlin_finalize/4, xa_o2_fresh_map_p/3, xa_o2_mlin_push_seq/6, xa_o2_mlin_push_nontail/5, xa_o2_mlin_push_values/5, xa_o2_mlin_push_other_args/6, xa_o2_mlin_push_cond/6, xa_o2_mlin_push_case/6, xa_o2_mlin_letstar_step/7, xa_o2_mlin_safe_read_push/7, xa_o2_join_arg_walk/6, xa_o2_join_form_step/6, xa_o2_join_cond/5, xa_o2_join_case/4, xa_o2_join_let/3, xa_o2_join_bnds_ok_p/2, xa_o2_join_last/1, xa_o2_join_butlast/2, xa_o2_mlin_self_arg_k/4, xa_o2_mlin_loop/6, xa_o2_check_mlin_body/7, xa_o2_mlin_init_flags/11, xa_o2_mlin_merge_ext/5, xa_o2_mlin_merge_self/7, xa_o2_mlin_record_call/7, xa_o2_mlin_scan_loop/4, xa_o2_mlin_scan_defuns/3, xa_o2_mlin_finalize/4, xa_o2_rlin_ops_shadowed_p/1, xa_o2_rlin_push_seq/5, xa_o2_rlin_push_nontail/4, xa_o2_rlin_other_args/4, xa_o2_rlin_push_cond/5, xa_o2_rlin_push_case/5, xa_o2_rlin_letstar_step/6, xa_o2_rlin_rev_of_p/3, xa_o2_rlin_values_split/5, xa_o2_rlin_safe_pred_p/4, xa_o2_rlin_loop/5, xa_o2_check_rlin_body/6, xa_o2_rlin_count_sym/3, xa_o2_rlin_init_flags/10, xa_o2_rlin_push3/4, xa_o2_rlin_push_rhss3/4, xa_o2_rlin_push_cond3/4, xa_o2_rlin_push_case3/4, xa_o2_rlin_scan_letstar/4, xa_o2_rlin_self_pass_p/3, xa_o2_rlin_self_checks/4, xa_o2_rlin_merge_self/7, xa_o2_rlin_record_call/7, xa_o2_rlin_scan_loop/4, xa_o2_rlin_scan_defuns/3, xa_o2_has_raw_struct_loop/1, xa_air_r1_uses_blks/4, xa_air_r1_pure_sink_op_p/1, xa_air_r1_no_val_args_p/2, xa_air_r1_pinned_inst_p/1, xa_air_r1_pinned_uses_var_p/4, xa_air_r1_blk_pinned_uses_p/3, xa_air_r1_prepend_list/2, xa_air_r1_prepend_vec/5, xa_air_r1_sink_apply/7, xa_air_opt_r1_sink_cold_fn/1, xa_air_r1_dom_set/6, xa_air_opt_r1_bce_win_fn/1, xa_air_r1_st_cs_pin_ok_p/0, xa_air_r1_st_uiv2_pin_ok_p/0, xa_air_r1_st_pwf_pin_ok_p/0]).

%% Pushes a sequence onto the FBIP linear-spine verifier stack, passing `tail` only to the final expression.
xa_o2_lin_push_seq(Xs, Tail, Active, Shad, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case al_null(al_cdr(Xs)) of
            true -> al_cons([al_car(Xs), Tail, Active, Shad], Stk);
            false -> xa_o2_lin_push_seq(al_cdr(Xs), Tail, Active, Shad, al_cons([al_car(Xs), nil, Active, Shad], Stk))
        end
    end.

%% Pushes non-tail expressions onto the FBIP linear-spine verifier stack.
xa_o2_lin_push_all_nontail(Xs, Active, Shad, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> xa_o2_lin_push_all_nontail(al_cdr(Xs), Active, Shad, al_cons([al_car(Xs), nil, Active, Shad], Stk))
    end.

%% Validates and pushes `cond` tests (non-tail) and clause bodies onto the FBIP linear-spine verifier stack.
xa_o2_lin_push_cond(Cls, Tail, Active, Shad, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, Stk);
        false ->
            Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> nil;
                false -> case al_null(al_cdr(Cl)) of
                    true -> xa_o2_lin_push_cond(al_cdr(Cls), Tail, Active, Shad, al_cons([al_car(Cl), nil, Active, Shad], Stk));
                    false -> xa_o2_lin_push_cond(
                        al_cdr(Cls),
                        Tail,
                        Active,
                        Shad,
                        al_cons([al_car(Cl), nil, Active, Shad], xa_o2_lin_push_seq(al_cdr(Cl), Tail, Active, Shad, Stk))
                    )
                end
            end
    end.

%% Validates and pushes `case` clause bodies onto the FBIP linear-spine verifier stack.
xa_o2_lin_push_case(Cls, Tail, Active, Shad, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, Stk);
        false ->
            Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> nil;
                false ->
                    xa_o2_lin_push_case(
                        al_cdr(Cls),
                        Tail,
                        Active,
                        Shad,
                        xa_o2_lin_push_seq(al_cdr(Cl), Tail, Active, Shad, Stk)
                    )
            end
    end.

%% Finds a `let` binding `(tl (cdr active))` that transfers linear-spine ownership from `active` to `tl`.
xa_o2_lin_find_cdr_alias(Bnds, Active, Shad, Idx) ->
    case ((Bnds =:= nil orelse Bnds =:= []) orelse (not al_null(xa_sb_has_p("cdr", Shad)))) of
        true -> nil;
        false ->
            B = al_car(Bnds),
            case al_truthy(xa_o2_is_cdr_of_p(al_nth(1, B), Active)) of
                true -> al_cons(Idx, al_str(xa_mac_bnd_var(B)));
                false -> xa_o2_lin_find_cdr_alias(al_cdr(Bnds), Active, Shad, (Idx + 1))
            end
    end.

%% Collects all `let` RHSs other than the `cdr`-transfer binding for non-tail linearity checking.
xa_o2_lin_other_rhss(Bnds, Skip, Idx, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> lists:reverse(Acc);
        false -> case (Idx =:= Skip) of
            true -> xa_o2_lin_other_rhss(al_cdr(Bnds), Skip, (Idx + 1), Acc);
            false -> xa_o2_lin_other_rhss(al_cdr(Bnds), Skip, (Idx + 1), al_cons(al_nth(1, al_car(Bnds)), Acc))
        end
    end.

%% FBIP linear-spine step for `let`: handles ownership transfer via `(tl (cdr active))` when `active` is dead afterward.
xa_o2_lin_let(Args, Tail, Active, Shad, Rem) ->
    case (al_null((is_list(Args) andalso Args =/= [])) orelse
        al_null(al_pairp(al_cdr(Args))) orelse
        al_null(xa_o2_sc_let_bnds_ok_p(al_car(Args)))) of
        true -> nil;
        false ->
            Bnds = al_car(Args),
            Lbody = al_cdr(Args),
            Nshad = xa_sym_set_add_list(xa_o2_let_bnd_names(Bnds, nil), Shad),
            Ahit = case al_truthy(Active) of
                true -> xa_o2_lin_find_cdr_alias(Bnds, Active, Shad, 0);
                false -> nil
            end,
            case (Ahit =:= nil orelse Ahit =:= []) of
                true ->
                    Isshad = case al_truthy(Active) of
                        true -> xa_o2_bnd_names_has_p(Bnds, Active);
                        false -> nil
                    end,
                    Nact = case al_truthy(Isshad) of
                        true -> nil;
                        false -> Active
                    end,
                    S1 = xa_o2_lin_push_seq(Lbody, Tail, Nact, Nshad, Rem),
                    al_cons(true, xa_o2_lin_push_all_nontail(xa_o2_collect_rhss(Bnds, nil), Active, Shad, S1));
                false ->
                    Aidx = al_car(Ahit),
                    Aname = al_cdr(Ahit),
                    case al_truthy(xa_o2_let_other_binds_p(Bnds, Aidx, 0, Aname)) of
                        true -> nil;
                        false -> case ((not (Aname =:= Active)) andalso al_truthy(xa_exprs_use_var_p(Lbody, Active))) of
                            true -> nil;
                            false -> Orhs = xa_o2_lin_other_rhss(Bnds, Aidx, 0, nil),
                            S1_1 = xa_o2_lin_push_seq(Lbody, Tail, Aname, Nshad, Rem),
                            al_cons(true, xa_o2_lin_push_all_nontail(Orhs, Active, Shad, S1_1))
                        end
                    end
            end
    end.

%% FBIP linear-spine step for `let*`: tracks sequential `cdr` ownership transfer and variable shadowing.
xa_o2_lin_letstar(Args, Tail, Active, Shad, Rem) ->
    case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
        true -> nil;
        false ->
            Bnds = al_car(Args),
            Lbody = al_cdr(Args),
            case (Bnds =:= nil orelse Bnds =:= []) of
                true -> al_cons(true, xa_o2_lin_push_seq(Lbody, Tail, Active, Shad, Rem));
                false ->
                    B0 = al_car(Bnds),
                    case (al_null((is_list(B0) andalso B0 =/= [])) orelse
                        al_null(al_pairp(al_cdr(B0))) orelse
                        al_null(is_atom(xa_mac_bnd_var(B0)))) of
                        true -> nil;
                        false ->
                            V0 = al_str(xa_mac_bnd_var(B0)),
                            Rhs0 = al_nth(1, B0),
                            Rest = al_cdr(Bnds),
                            Rscope = case (Rest =:= nil orelse Rest =:= []) of
                                true -> Lbody;
                                false -> [['let*' | al_cons(Rest, Lbody)]]
                            end,
                            Nshad = xa_avl_put(V0, true, Shad),
                            case (al_truthy(Active) andalso
                                al_null(xa_sb_has_p("cdr", Shad)) andalso
                                al_truthy(xa_o2_is_cdr_of_p(Rhs0, Active))) of
                                true ->
                                    case ((not (V0 =:= Active)) andalso al_truthy(xa_exprs_use_var_p(Rscope, Active))) of
                                        true -> nil;
                                        false -> al_cons(true, xa_o2_lin_push_seq(Rscope, Tail, V0, Nshad, Rem))
                                    end;
                                false ->
                                    Nact = case (al_truthy(Active) andalso (V0 =:= Active)) of
                                        true -> nil;
                                        false -> Active
                                    end,
                                    S1 = xa_o2_lin_push_seq(Rscope, Tail, Nact, Nshad, Rem),
                                    [true | al_cons([Rhs0, nil, Active, Shad], S1)]
                            end
                    end
            end
    end.

%% Classifies parameter `k` in a self-TCO call as pass-through (`0`), `(cons e active)` (`1`), or reusable
%% `(cons e (cdr active))` (`2`).
xa_o2_lin_self_arg_k(Ak, Active, Shad) ->
    case al_truthy(xa_o2_is_var_p(Ak, Active)) of
        true -> [0];
        false -> case (al_null(xa_sb_has_p("cdr", Shad)) andalso al_truthy(xa_o2_is_cdr_of_p(Ak, Active))) of
            true -> [0];
            false -> case ((is_list(Ak) andalso Ak =/= []) andalso
                is_atom(al_car(Ak)) andalso
                (al_str(al_car(Ak)) =:= "cons") andalso
                al_null(xa_sb_has_p("cons", Shad)) andalso
                (xa_list_len(al_cdr(Ak)) =:= 2)) of
                true -> E = al_nth(1, Ak),
                Tl = al_nth(2, Ak),
                case al_truthy(xa_o2_is_var_p(Tl, Active)) of
                    true -> al_cons(1, E);
                    false -> case (al_null(xa_sb_has_p("cdr", Shad)) andalso al_truthy(xa_o2_is_cdr_of_p(Tl, Active))) of
                        true -> al_cons(2, E);
                        false -> nil
                    end
                end;
                false -> nil
            end
        end
    end.

%% Pushes all self-TCO call arguments other than linear parameter `k` as non-tail escape checks.
xa_o2_lin_push_other_args(Args, Idx, K, Active, Shad, Stk) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Stk;
        false -> case (Idx =:= K) of
            true -> xa_o2_lin_push_other_args(al_cdr(Args), (Idx + 1), K, Active, Shad, Stk);
            false -> xa_o2_lin_push_other_args(
                al_cdr(Args),
                (Idx + 1),
                K,
                Active,
                Shad,
                al_cons([al_car(Args), nil, Active, Shad], Stk)
            )
        end
    end.

%% Explicit-stack FBIP linear-spine checker proving a list parameter never escapes and has at least one
%% reusable `(cons e (cdr xs))` self-TCO.
xa_o2_lin_loop(Stk, Fname, Arity, K, HasReuse) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> HasReuse;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_nth(0, It),
            Tail = al_nth(1, It),
            Active = al_nth(2, It),
            Shad = al_nth(3, It),
            case is_atom(Expr) of
                true -> case (al_truthy(Active) andalso (al_str(Expr) =:= Active)) of
                    true -> nil;
                    false -> xa_o2_lin_loop(Rem, Fname, Arity, K, HasReuse)
                end;
                false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                    true -> xa_o2_lin_loop(Rem, Fname, Arity, K, HasReuse);
                    false -> Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> xa_o2_lin_loop(xa_o2_lin_push_all_nontail(Expr, Active, Shad, Rem), Fname, Arity, K, HasReuse);
                        false ->
                            Hn = al_str(Hd),
                            case (al_truthy(Active) andalso (Hn =:= Active)) of
                                true -> nil;
                                false -> case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                    true -> xa_o2_lin_loop(Rem, Fname, Arity, K, HasReuse);
                                    false -> case (Hn =:= "with-arena") of
                                        true -> case (al_truthy(Active) andalso al_truthy(xa_exprs_use_var_p(Args, Active))) of
                                            true -> nil;
                                            false -> xa_o2_lin_loop(xa_o2_lin_push_all_nontail(Args, nil, Shad, Rem), Fname, Arity, K, HasReuse)
                                        end;
                                        false -> case (Hn =:= "__xa_uniq") of
                                            true -> xa_o2_lin_loop(
                                                case al_pairp(al_cdr(Args)) of
                                                    true -> al_cons([al_nth(1, Args), Tail, Active, Shad], Rem);
                                                    false -> Rem
                                                end,
                                                Fname,
                                                Arity,
                                                K,
                                                HasReuse
                                            );
                                            false -> case (Hn =:= "if") of
                                                true -> xa_o2_lin_if(Args, Tail, Active, Shad, Rem, Fname, Arity, K, HasReuse);
                                                false -> case ((Hn =:= "and") orelse (Hn =:= "or") orelse (Hn =:= "progn")) of
                                                    true -> xa_o2_lin_loop(xa_o2_lin_push_seq(Args, Tail, Active, Shad, Rem), Fname, Arity, K, HasReuse);
                                                    false -> case (Hn =:= "cond") of
                                                        true -> Cr = xa_o2_lin_push_cond(Args, Tail, Active, Shad, Rem),
                                                        case (Cr =:= nil orelse Cr =:= []) of
                                                            true -> nil;
                                                            false -> xa_o2_lin_loop(al_cdr(Cr), Fname, Arity, K, HasReuse)
                                                        end;
                                                        false -> case (Hn =:= "case") of
                                                            true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                                true -> nil;
                                                                false ->
                                                                    Cr_1 = xa_o2_lin_push_case(
                                                                        al_cdr(Args),
                                                                        Tail,
                                                                        Active,
                                                                        Shad,
                                                                        al_cons([al_car(Args), nil, Active, Shad], Rem)
                                                                    ),
                                                                    case (Cr_1 =:= nil orelse Cr_1 =:= []) of
                                                                        true -> nil;
                                                                        false -> xa_o2_lin_loop(al_cdr(Cr_1), Fname, Arity, K, HasReuse)
                                                                    end
                                                            end;
                                                            false -> case (Hn =:= "let") of
                                                                true -> Lr = xa_o2_lin_let(Args, Tail, Active, Shad, Rem),
                                                                case (Lr =:= nil orelse Lr =:= []) of
                                                                    true -> nil;
                                                                    false -> xa_o2_lin_loop(al_cdr(Lr), Fname, Arity, K, HasReuse)
                                                                end;
                                                                false -> case (Hn =:= "let*") of
                                                                    true -> Lr_1 = xa_o2_lin_letstar(Args, Tail, Active, Shad, Rem),
                                                                    case (Lr_1 =:= nil orelse Lr_1 =:= []) of
                                                                        true -> nil;
                                                                        false -> xa_o2_lin_loop(al_cdr(Lr_1), Fname, Arity, K, HasReuse)
                                                                    end;
                                                                    false -> case (Hn =:= "mv-let") of
                                                                        true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                                            al_null(al_pairp(al_cdr(Args))) orelse
                                                                            al_null(al_pairp(al_cdr(al_cdr(Args)))) orelse
                                                                            al_null(xa_o2_sc_all_syms_p(al_car(Args)))) of
                                                                            true -> nil;
                                                                            false ->
                                                                                Vars = al_car(Args),
                                                                                Nact = case (al_truthy(Active) andalso al_truthy(xa_euv_sym_in_list_p(Vars, Active))) of
                                                                                    true -> nil;
                                                                                    false -> Active
                                                                                end,
                                                                                Nshad = xa_sym_set_add_list(Vars, Shad),
                                                                                S1 = xa_o2_lin_push_seq(al_cdr(al_cdr(Args)), Tail, Nact, Nshad, Rem),
                                                                                xa_o2_lin_loop(al_cons([al_nth(1, Args), nil, Active, Shad], S1), Fname, Arity, K, HasReuse)
                                                                        end;
                                                                        false -> case (Hn =:= "lambda") of
                                                                            true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(xa_o2_sc_all_syms_p(al_car(Args)))) of
                                                                                true -> nil;
                                                                                false -> case (al_truthy(Active) andalso
                                                                                    (not al_truthy(xa_euv_sym_in_list_p(al_car(Args), Active))) andalso
                                                                                    al_truthy(xa_exprs_use_var_p(al_cdr(Args), Active))) of
                                                                                    true -> nil;
                                                                                    false -> Nshad_1 = xa_sym_set_add_list(al_car(Args), Shad),
                                                                                    xa_o2_lin_loop(
                                                                                        xa_o2_lin_push_all_nontail(al_cdr(Args), nil, Nshad_1, Rem),
                                                                                        Fname,
                                                                                        Arity,
                                                                                        K,
                                                                                        HasReuse
                                                                                    )
                                                                                end
                                                                            end;
                                                                            false -> case (Hn =:= "__xa_setq") of
                                                                                true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                                                    al_null(is_atom(al_car(Args))) orelse
                                                                                    al_null(al_pairp(al_cdr(Args)))) of
                                                                                    true -> nil;
                                                                                    false -> case (al_truthy(Active) andalso (al_str(al_car(Args)) =:= Active)) of
                                                                                        true -> nil;
                                                                                        false -> xa_o2_lin_loop(al_cons([al_nth(1, Args), nil, Active, Shad], Rem), Fname, Arity, K, HasReuse)
                                                                                    end
                                                                                end;
                                                                                false -> case (al_truthy(Active) andalso al_truthy(xa_o2_lin_safe_read_p(Hn, Args, Active, Shad))) of
                                                                                    true -> xa_o2_lin_loop(Rem, Fname, Arity, K, HasReuse);
                                                                                    false -> case ((Hn =:= Fname) andalso al_null(xa_sb_has_p(Hn, Shad))) of
                                                                                        true -> case ((Tail =:= nil orelse Tail =:= []) orelse
                                                                                            (Active =:= nil orelse Active =:= []) orelse
                                                                                            (not (xa_list_len(Args) =:= Arity))) of
                                                                                            true -> nil;
                                                                                            false ->
                                                                                                Akres = xa_o2_lin_self_arg_k(al_nth(K, Args), Active, Shad),
                                                                                                case (Akres =:= nil orelse Akres =:= []) of
                                                                                                    true -> nil;
                                                                                                    false ->
                                                                                                        Kind = al_car(Akres),
                                                                                                        Nreuse = case (Kind =:= 2) of
                                                                                                            true -> true;
                                                                                                            false -> HasReuse
                                                                                                        end,
                                                                                                        S1_1 = xa_o2_lin_push_other_args(Args, 0, K, Active, Shad, Rem),
                                                                                                        S2 = case (Kind =:= 0) of
                                                                                                            true -> S1_1;
                                                                                                            false -> al_cons([al_cdr(Akres), nil, Active, Shad], S1_1)
                                                                                                        end,
                                                                                                        xa_o2_lin_loop(S2, Fname, Arity, K, Nreuse)
                                                                                                end
                                                                                        end;
                                                                                        false -> xa_o2_lin_loop(xa_o2_lin_push_all_nontail(Args, Active, Shad, Rem), Fname, Arity, K, HasReuse)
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

%% FBIP linear-spine step for 2- and 3-arg `if`, keeping condition non-tail and propagating `tail` to branches.
xa_o2_lin_if(Args, Tail, Active, Shad, Rem, Fname, Arity, K, HasReuse) ->
    Argc = xa_list_len(Args),
    case (Argc =:= 2) of
        true -> S1 = al_cons([al_nth(1, Args), Tail, Active, Shad], Rem),
        xa_o2_lin_loop(al_cons([al_car(Args), nil, Active, Shad], S1), Fname, Arity, K, HasReuse);
        false -> case (Argc =:= 3) of
            true -> S1_1 = al_cons([al_nth(2, Args), Tail, Active, Shad], Rem),
            S2 = al_cons([al_nth(1, Args), Tail, Active, Shad], S1_1),
            xa_o2_lin_loop(al_cons([al_car(Args), nil, Active, Shad], S2), Fname, Arity, K, HasReuse);
            false -> xa_o2_lin_loop(xa_o2_lin_push_all_nontail(Args, Active, Shad, Rem), Fname, Arity, K, HasReuse)
        end
    end.

%% Whitelist of non-escaping reads (`car`, `null`, `pairp`) permitted on an active FBIP linear-spine variable.
xa_o2_lin_safe_read_p(Hn, Args, Active, Shad) ->
    case ((not al_null(xa_sb_has_p(Hn, Shad))) orelse (not (xa_list_len(Args) =:= 1))) of
        true -> nil;
        false ->
            A0 = al_car(Args),
            case (Hn =:= "car") of
                true -> xa_o2_is_var_p(A0, Active);
                false -> case ((Hn =:= "null") orelse (Hn =:= "pairp")) of
                    true -> case xa_o2_is_var_p(A0, Active) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_null(xa_sb_has_p("cdr", Shad)) of
                                true ->
                                    xa_o2_is_cdr_of_p(A0, Active);
                                false -> nil
                            end
                    end;
                    false -> nil
                end
            end
    end.

%% Verifies whether parameter `k` of a function satisfies FBIP linear-spine ownership across its body.
xa_o2_check_linear_body(Fname, Arity, K, Pname, Params, Body) ->
    Shad0 = xa_sym_set_add_list(Params, nil),
    xa_o2_lin_loop(xa_o2_lin_push_seq(Body, true, Pname, Shad0, nil), Fname, Arity, K, nil).

%% Ensures `car`, `cdr`, `null`, and `pairp` are unshadowed before certifying a function for FBIP linear-spine reuse.
xa_o2_lin_reads_unshadowed_p(Bs) ->
    (al_null(xa_o2_shadowed_p("car", Bs)) andalso
        al_null(xa_o2_shadowed_p("cdr", Bs)) andalso
        al_null(xa_o2_shadowed_p("null", Bs)) andalso
        al_null(xa_o2_shadowed_p("pairp", Bs))).

%% Computes initial per-parameter FBIP linear-spine candidate flags for unmutated, uncaptured parameters.
xa_o2_lin_init_flags(Fname, Arity, Params, Idx, Allparams, Body, Mset, Cset, Has1, Acc, Bs) ->
    case (Params =:= nil orelse Params =:= []) of
        true ->
            case al_truthy(Has1) of
                true -> al_cons(true, lists:reverse(Acc));
                false -> nil
            end;
        false ->
            Pn = al_str(al_car(Params)),
            Ok = case al_null(xa_sb_has_p(Pn, Mset)) of
                true ->
                    case al_null(xa_sb_has_p(Pn, Cset)) of
                        true ->
                            case al_truthy(xa_o2_lin_reads_unshadowed_p(Bs)) of
                                true ->
                                    xa_o2_check_linear_body(Fname, Arity, Idx, Pn, Allparams, Body);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Flg = case al_truthy(Ok) of
                true -> 1;
                false -> 0
            end,
            Nh = case al_truthy(Ok) of
                true -> true;
                false -> Has1
            end,
            xa_o2_lin_init_flags(
                Fname,
                Arity,
                al_cdr(Params),
                (Idx + 1),
                Allparams,
                Body,
                Mset,
                Cset,
                Nh,
                al_cons(Flg, Acc),
                Bs
            )
    end.

%% Spine-walking step for `xa-o2-body-mentions-tbl-loop` pushing only nested compound subforms onto `stk`.
xa_o2_body_mentions_spine(E, Stk, Tbl) ->
    case (is_list(E) andalso E =/= []) of
        true -> Hd = al_car(E),
        case is_atom(Hd) of
            true -> case al_truthy(xa_sb_has_p(al_str(Hd), Tbl)) of
                true -> true;
                false -> xa_o2_body_mentions_spine(al_cdr(E), Stk, Tbl)
            end;
            false -> case (is_list(Hd) andalso Hd =/= []) of
                true -> xa_o2_body_mentions_spine(al_cdr(E), al_cons(Hd, Stk), Tbl);
                false -> xa_o2_body_mentions_spine(al_cdr(E), Stk, Tbl)
            end
        end;
        false -> case (is_atom(E) andalso al_truthy(xa_sb_has_p(al_str(E), Tbl))) of
            true -> true;
            false -> xa_o2_body_mentions_tbl_loop(Stk, Tbl)
        end
    end.

%% Fast O(AST) membership scan returning true if any symbol in `stk` appears as a key in `tbl`.
xa_o2_body_mentions_tbl_loop(Stk, Tbl) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_list(E) andalso E =/= []) of
                true -> xa_o2_body_mentions_spine(E, Rem, Tbl);
                false -> case is_atom(E) of
                    true -> case al_truthy(xa_sb_has_p(al_str(E), Tbl)) of
                        true -> true;
                        false -> xa_o2_body_mentions_tbl_loop(Rem, Tbl)
                    end;
                    false -> xa_o2_body_mentions_tbl_loop(Rem, Tbl)
                end
            end
    end.

%% Explicit-stack single-pass bitmask scan of a function body for FBIP eligibility:
%% bit 0 = self-call `fname`, bit 1 = `cons`, bit 2 = vector-set/`put`/`axpy`, bit 3 = `map-put`/`put`, bit 4 = `reverse`.
%% Walks all sub-forms without skipping `quote`/`__xa_vec_lit` heads so executable `(case k (quote ...))` /
%% `(let ((quote ...)))` forms are never missed; exact FBIP verifiers run next on matching candidates.
xa_o2_fbip_body_mask_loop(Stk, Fname, Mask) ->
    case ((Stk =:= nil orelse Stk =:= []) orelse (Mask =:= 31)) of
        true -> Mask;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_null((is_list(E) andalso E =/= [])) of
                true -> xa_o2_fbip_body_mask_loop(Rem, Fname, Mask);
                false ->
                    Hd = al_car(E),
                    case is_atom(Hd) of
                        true ->
                            Hn = al_str(Hd),
                            M1 = case (Hn =:= Fname) of
                                true -> (Mask bor 1);
                                false -> Mask
                            end,
                            M2 = case (Hn =:= "cons") of
                                true -> (M1 bor 2);
                                false -> case (Hn =:= "put") of
                                    true -> (M1 bor 12);
                                    false -> case (Hn =:= "map-put") of
                                        true -> (M1 bor 8);
                                        false -> case (Hn =:= "reverse") of
                                            true -> (M1 bor 16);
                                            false -> case ((Hn =:= "i64-vec-set") orelse
                                                (Hn =:= "vec-set") orelse
                                                (Hn =:= "f64-vec-set") orelse
                                                (Hn =:= "f32-vec-set") orelse
                                                (Hn =:= "i32-vec-set") orelse
                                                (Hn =:= "u8-vec-set") orelse
                                                (Hn =:= "u8-vec-set-u16") orelse
                                                (Hn =:= "u8-vec-set-u32") orelse
                                                (Hn =:= "u8-vec-set-u56") orelse
                                                (Hn =:= "f64-vec-axpy")) of
                                                true -> (M1 bor 4);
                                                false -> M1
                                            end
                                        end
                                    end
                                end
                            end,
                            xa_o2_fbip_body_mask_loop(al_cons(al_cdr(E), Rem), Fname, M2);
                        false -> xa_o2_fbip_body_mask_loop([Hd | al_cons(al_cdr(E), Rem)], Fname, Mask)
                    end
            end
    end.

%% Verifies an external call-site argument builds a freshly owned list spine (`nil`, `list`, or nested
%% `cons` ending in fresh spine).
xa_o2_fresh_spine_p(Expr, Shad, Mod) ->
    case (Expr =:= nil orelse Expr =:= []) of
        true -> true;
        false -> case is_atom(Expr) of
            true -> ((al_str(Expr) =:= "nil") andalso al_null(xa_sb_has_p("nil", Shad)));
            false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                true -> nil;
                false -> Hd = al_car(Expr),
                case al_null(is_atom(Hd)) of
                    true -> nil;
                    false ->
                        Hn = al_str(Hd),
                        case (Hn =:= "list") of
                            true -> (al_null(xa_sb_has_p("list", Shad)) andalso al_null(xa_sb_get("list", xa_cmod_xcmfuns(Mod))));
                            false -> case (Hn =:= "cons") of
                                true -> case (al_null(xa_sb_has_p("cons", Shad)) andalso
                                    al_null(xa_sb_get("cons", xa_cmod_xcmfuns(Mod))) andalso
                                    al_pairp(al_cdr(Expr)) andalso
                                    al_pairp(al_cdr(al_cdr(Expr))) andalso
                                    al_null(al_cdr(al_cdr(al_cdr(Expr))))) of
                                    true -> xa_o2_fresh_spine_p(al_nth(2, Expr), Shad, Mod);
                                    false -> nil
                                end;
                                false -> case (Hn =:= "quote") of
                                    true -> (al_pairp(al_cdr(Expr)) andalso al_null(al_nth(1, Expr)) andalso al_null(al_cdr(al_cdr(Expr))));
                                    false -> nil
                                end
                            end
                        end
                end
            end
        end
    end.

%% Intersects an external call site's fresh-spine proofs against a callee's FBIP linear-spine parameter flags.
xa_o2_lin_merge_ext(Args, Flags, Shad, Mod, Acc) ->
    case (Flags =:= nil orelse Flags =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Flg = al_car(Flags),
            case (Flg =:= 0) of
                true -> xa_o2_lin_merge_ext(al_cdr(Args), al_cdr(Flags), Shad, Mod, al_cons(0, Acc));
                false -> case al_truthy(xa_o2_fresh_spine_p(al_car(Args), Shad, Mod)) of
                    true -> xa_o2_lin_merge_ext(al_cdr(Args), al_cdr(Flags), Shad, Mod, al_cons(1, Acc));
                    false -> xa_o2_lin_merge_ext(al_cdr(Args), al_cdr(Flags), Shad, Mod, al_cons(0, Acc))
                end
            end
    end.

%% Records a direct call site against the FBIP linear-spine table, marking escape on arity mismatch and
%% skipping self-calls.
xa_o2_lin_record_call(Hname, Args, Curfn, Shad, Mod, Tbl) ->
    Hit = xa_sb_get(Hname, Tbl),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> Tbl;
        false ->
            Ent = al_cdr(Hit),
            case (al_nth(1, Ent) =:= 1) of
                true -> Tbl;
                false ->
                    Frec = al_cdr(xa_sb_get(Hname, xa_cmod_xcmfuns(Mod))),
                    case (not (xa_list_len(Args) =:= al_nth(1, Frec))) of
                        true -> xa_fp_mark_escape(Hname, Tbl);
                        false -> case (Hname =:= Curfn) of
                            true -> Tbl;
                            false -> Nflags = xa_o2_lin_merge_ext(Args, al_nth(2, Ent), Shad, Mod, nil),
                            xa_sb_put(Hname, [1, 0, Nflags], Tbl)
                        end
                    end
            end
    end.

%% Explicit-stack call-site and escape scanner verifying all external callers pass fresh spines to FBIP
%% linear-spine callees.
xa_o2_lin_scan_loop(Stk, Curfn, Mod, Tbl) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Tbl;
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_car(Top),
            Shad = al_cdr(Top),
            case is_atom(Expr) of
                true -> Nm = al_str(Expr),
                case al_null(xa_sb_has_p(Nm, Shad)) of
                    true -> xa_o2_lin_scan_loop(Rem, Curfn, Mod, xa_fp_mark_escape(Nm, Tbl));
                    false -> xa_o2_lin_scan_loop(Rem, Curfn, Mod, Tbl)
                end;
                false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                    true -> xa_o2_lin_scan_loop(Rem, Curfn, Mod, Tbl);
                    false -> Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> xa_o2_lin_scan_loop(xa_push_exprs_with(Shad, Rem, Expr), Curfn, Mod, Tbl);
                        false ->
                            Hn = al_str(Hd),
                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                true -> xa_o2_lin_scan_loop(Rem, Curfn, Mod, Tbl);
                                false -> case (Hn =:= "case") of
                                    true -> xa_o2_lin_scan_loop(
                                        al_cons(al_cons(al_car(Args), Shad), xa_push_case_clauses(al_cdr(Args), Shad, Rem)),
                                        Curfn,
                                        Mod,
                                        Tbl
                                    );
                                    false -> case (Hn =:= "let") of
                                        true -> Bnds = al_car(Args),
                                        S1 = xa_push_let_rhss(Bnds, Shad, Rem),
                                        Nshad = xa_sym_set_add_list(xa_o2_let_bnd_names(Bnds, nil), Shad),
                                        xa_o2_lin_scan_loop(xa_push_exprs_with(Nshad, S1, al_cdr(Args)), Curfn, Mod, Tbl);
                                        false -> case (Hn =:= "let*") of
                                            true -> Res = xa_o2_ord_push_letstar(al_car(Args), Shad, Rem),
                                            xa_o2_lin_scan_loop(xa_push_exprs_with(al_car(Res), al_cdr(Res), al_cdr(Args)), Curfn, Mod, Tbl);
                                            false -> case (Hn =:= "mv-let") of
                                                true -> S1_1 = al_cons(al_cons(al_nth(1, Args), Shad), Rem),
                                                Nshad_1 = xa_sym_set_add_list(al_car(Args), Shad),
                                                xa_o2_lin_scan_loop(xa_push_exprs_with(Nshad_1, S1_1, al_cdr(al_cdr(Args))), Curfn, Mod, Tbl);
                                                false -> case (Hn =:= "lambda") of
                                                    true -> Nshad_2 = xa_sym_set_add_list(al_car(Args), Shad),
                                                    xa_o2_lin_scan_loop(xa_push_exprs_with(Nshad_2, Rem, al_cdr(Args)), Curfn, Mod, Tbl);
                                                    false -> case (Hn =:= "cond") of
                                                        true -> xa_o2_lin_scan_loop(xa_push_cond_clauses(Args, Shad, Rem), Curfn, Mod, Tbl);
                                                        false -> case (Hn =:= "__xa_setq") of
                                                            true -> xa_o2_lin_scan_loop(al_cons(al_cons(al_nth(1, Args), Shad), Rem), Curfn, Mod, Tbl);
                                                            false -> Tbl2 = case al_null(xa_sb_has_p(Hn, Shad)) of
                                                                true -> xa_o2_lin_record_call(Hn, Args, Curfn, Shad, Mod, Tbl);
                                                                false -> Tbl
                                                            end,
                                                            xa_o2_lin_scan_loop(xa_push_exprs_with(Shad, Rem, Args), Curfn, Mod, Tbl2)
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

%% Scans every function body in the module to validate external callers of FBIP linear-spine candidates.
xa_o2_lin_scan_defuns(Names, Mod, Tbl) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Tbl;
        false ->
            Fn = al_car(Names),
            Frec = al_cdr(xa_sb_get(Fn, xa_cmod_xcmfuns(Mod))),
            Body = al_nth(3, Frec),
            case al_null(xa_o2_body_mentions_tbl_loop(Body, Tbl)) of
                true -> xa_o2_lin_scan_defuns(al_cdr(Names), Mod, Tbl);
                false ->
                    Shad0 = xa_sym_set_add_list(al_nth(2, Frec), nil),
                    Stk0 = xa_push_exprs_with(Shad0, nil, Body),
                    Tbl2 = xa_o2_lin_scan_loop(Stk0, Fn, Mod, Tbl),
                    xa_o2_lin_scan_defuns(al_cdr(Names), Mod, Tbl2)
            end
    end.

%% Rejects FBIP linear-spine analysis module-wide if any user function redefines `car`, `cdr`, `cons`,
%% `null`, or `pairp`.
xa_o2_lin_ops_shadowed_p(Funs) ->
    ((not al_null(xa_sb_get("car", Funs))) orelse
        (not al_null(xa_sb_get("cdr", Funs))) orelse
        (not al_null(xa_sb_get("cons", Funs))) orelse
        (not al_null(xa_sb_get("null", Funs))) orelse
        (not al_null(xa_sb_get("pairp", Funs)))).

%% Collects parameter names whose finalized FBIP linear-ownership flag remained `1`.
xa_o2_lin_collect_names(Params, Flags, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Flags) =:= 1) of
            true -> xa_o2_lin_collect_names(al_cdr(Params), al_cdr(Flags), al_cons(al_str(al_car(Params)), Acc));
            false -> xa_o2_lin_collect_names(al_cdr(Params), al_cdr(Flags), Acc)
        end
    end.

%% Extracts proven linear-spine parameter name lists for called, non-escaped functions into the FBIP table.
xa_o2_lin_finalize(Names, Funs, Rawtbl, Out) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Out;
        false ->
            Fn = al_car(Names),
            Hit = xa_sb_get(Fn, Rawtbl),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_o2_lin_finalize(al_cdr(Names), Funs, Rawtbl, Out);
                false ->
                    Ent = al_cdr(Hit),
                    case ((al_nth(0, Ent) =:= 1) andalso (al_nth(1, Ent) =:= 0)) of
                        true ->
                            Params = al_nth(2, al_cdr(xa_sb_get(Fn, Funs))),
                            Pnames = xa_o2_lin_collect_names(Params, al_nth(2, Ent), nil),
                            case (Pnames =:= nil orelse Pnames =:= []) of
                                true -> xa_o2_lin_finalize(al_cdr(Names), Funs, Rawtbl, Out);
                                false -> xa_o2_lin_finalize(al_cdr(Names), Funs, Rawtbl, xa_sb_put(Fn, Pnames, Out))
                            end;
                        false -> xa_o2_lin_finalize(al_cdr(Names), Funs, Rawtbl, Out)
                    end
            end
    end.

%% Verifies an external argument expression allocates a fresh, unaliased vector (`vec`, `vec-make`, `(apply vec ...)`,
%% `*-vec-make`/`from-list`/`set`/`add`/`scale`/`axpy`).
xa_o2_fresh_vec_p(Expr, Shad, Mod) ->
    Uexpr = case ((is_list(Expr) andalso Expr =/= []) andalso
        is_atom(al_car(Expr)) andalso
        (al_str(al_car(Expr)) =:= "__xa_uniq") andalso
        al_pairp(al_cdr(al_cdr(Expr)))) of
        true -> al_nth(2, Expr);
        false -> Expr
    end,
    case (al_null((is_list(Uexpr) andalso Uexpr =/= [])) orelse al_null(is_atom(al_car(Uexpr)))) of
        true -> nil;
        false ->
            Hn = al_str(al_car(Uexpr)),
            Funs = xa_cmod_xcmfuns(Mod),
            case ((not al_null(xa_sb_has_p(Hn, Shad))) orelse (not al_null(xa_sb_get(Hn, Funs)))) of
                true -> nil;
                false ->
                    Argc = xa_list_len(al_cdr(Uexpr)),
                    case (Hn =:= "vec") of
                        true -> true;
                        false -> case ((Hn =:= "apply") andalso (Argc >= 2) andalso is_atom(al_nth(1, Uexpr))) of
                            true -> Fnm = al_str(al_nth(1, Uexpr)),
                            ((Fnm =:= "__xa_b_vec") orelse
                                ((Fnm =:= "vec") andalso al_null(xa_sb_has_p(Fnm, Shad)) andalso al_null(xa_sb_get(Fnm, Funs))));
                            false -> case (Argc =:= 1) of
                                true -> xa_str_in(
                                    Hn,
                                    "i64-vec-from-list",
                                    "f64-vec-from-list",
                                    "f32-vec-from-list",
                                    "i32-vec-from-list",
                                    "u8-vec-from-list"
                                );
                                false -> case (Argc =:= 2) of
                                    true -> xa_str_in(
                                        Hn,
                                        "vec-make",
                                        "i64-vec-make",
                                        "f64-vec-make",
                                        "f64-vec-add",
                                        "f64-vec-mul",
                                        "f64-vec-scale",
                                        "f32-vec-make",
                                        "f32-vec-add",
                                        "f32-vec-scale",
                                        "i32-vec-make",
                                        "i32-vec-add",
                                        "u8-vec-make"
                                    );
                                    false -> case (Argc =:= 3) of
                                        true -> xa_str_in(
                                            Hn,
                                            "i64-vec-set",
                                            "vec-set",
                                            "f64-vec-set",
                                            "f64-vec-axpy",
                                            "f32-vec-set",
                                            "i32-vec-set",
                                            "u8-vec-set",
                                            "u8-vec-set-u16",
                                            "u8-vec-set-u32",
                                            "u8-vec-set-u56"
                                        );
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Pushes a sequence onto the FBIP flat-vector linear-ownership stack, forwarding `tail` only to the last form.
xa_o2_vlin_push_seq(Xs, Tail, Active, Shad, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case al_null(al_cdr(Xs)) of
            true -> al_cons([al_car(Xs), Tail, Active, Shad], Stk);
            false -> xa_o2_vlin_push_seq(al_cdr(Xs), Tail, Active, Shad, al_cons([al_car(Xs), nil, Active, Shad], Stk))
        end
    end.

%% Pushes non-tail expressions onto the FBIP flat-vector linear-ownership stack.
xa_o2_vlin_push_nontail(Xs, Active, Shad, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> xa_o2_vlin_push_nontail(al_cdr(Xs), Active, Shad, al_cons([al_car(Xs), nil, Active, Shad], Stk))
    end.

%% Pushes all self-TCO arguments except flat-vector parameter `k` as non-tail non-escape checks.
xa_o2_vlin_push_other_args(Args, Idx, K, Active, Shad, Stk) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Stk;
        false -> case (Idx =:= K) of
            true -> xa_o2_vlin_push_other_args(al_cdr(Args), (Idx + 1), K, Active, Shad, Stk);
            false -> xa_o2_vlin_push_other_args(
                al_cdr(Args),
                (Idx + 1),
                K,
                Active,
                Shad,
                al_cons([al_car(Args), nil, Active, Shad], Stk)
            )
        end
    end.

%% Validates and pushes `cond` tests (non-tail) and clause bodies onto the FBIP flat-vector linearity stack.
xa_o2_vlin_push_cond(Cls, Tail, Active, Shad, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, Stk);
        false ->
            Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> nil;
                false ->
                    S1 = case al_pairp(al_cdr(Cl)) of
                        true -> xa_o2_vlin_push_seq(al_cdr(Cl), Tail, Active, Shad, Stk);
                        false -> Stk
                    end,
                    xa_o2_vlin_push_cond(al_cdr(Cls), Tail, Active, Shad, al_cons([al_car(Cl), nil, Active, Shad], S1))
            end
    end.

%% Validates and pushes `case` clause bodies onto the FBIP flat-vector linearity stack.
xa_o2_vlin_push_case(Cls, Tail, Active, Shad, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, Stk);
        false ->
            Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> nil;
                false ->
                    xa_o2_vlin_push_case(
                        al_cdr(Cls),
                        Tail,
                        Active,
                        Shad,
                        xa_o2_vlin_push_seq(al_cdr(Cl), Tail, Active, Shad, Stk)
                    )
            end
    end.

%% Verifies `let` bindings have bare symbol binders before FBIP flat-vector linearity analysis.
xa_o2_vlin_let_bnds_ok_p(Bnds) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> true;
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso is_atom(al_car(B)) andalso al_pairp(al_cdr(B))) of
                true -> xa_o2_vlin_let_bnds_ok_p(al_cdr(Bnds));
                false -> nil
            end
    end.

%% Sequentially queues `let*` RHSs and tracks shadowing of the active FBIP flat-vector variable.
xa_o2_vlin_letstar_step(Bnds, Lbody, Tail, Active, Shad, Rem) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> al_cons(true, xa_o2_vlin_push_seq(Lbody, Tail, Active, Shad, Rem));
        false ->
            B0 = al_car(Bnds),
            case (al_null((is_list(B0) andalso B0 =/= [])) orelse
                al_null(is_atom(al_car(B0))) orelse
                al_null(al_pairp(al_cdr(B0)))) of
                true -> nil;
                false ->
                    V0 = al_str(al_car(B0)),
                    Nact = case (al_truthy(Active) andalso (V0 =:= Active)) of
                        true -> nil;
                        false -> Active
                    end,
                    Nshad = xa_avl_put(V0, true, Shad),
                    xa_o2_vlin_letstar_step(
                        al_cdr(Bnds),
                        Lbody,
                        Tail,
                        Nact,
                        Nshad,
                        al_cons([al_nth(1, B0), nil, Active, Shad], Rem)
                    )
            end
    end.

%% Whitelist of non-escaping vector reads (`*-vec-len`/`sum`/`ref`/`dot`/`find`/`p`, `at`, `len`) allowed on
%% an active FBIP vector.
xa_o2_vlin_safe_read_push(Hn, Args, Active, Shad, Funs, Rem) ->
    case ((not al_null(xa_sb_has_p(Hn, Shad))) orelse (not al_null(xa_sb_get(Hn, Funs)))) of
        true -> nil;
        false ->
            Argc = xa_list_len(Args),
            case (Argc =:= 1) of
                true -> case (al_truthy(xa_str_in(
                        Hn,
                        "i64-vec-len",
                        "i64-vec-sum",
                        "vec-len",
                        "f64-vec-len",
                        "f64-vec-sum",
                        "f64-vecp",
                        "f32-vec-len",
                        "f32-vec-sum",
                        "f32-vecp",
                        "i32-vec-len",
                        "i32-vec-sum",
                        "i32-vecp",
                        "u8-vec-len",
                        "u8-vec-sum",
                        "u8-vecp",
                        "len",
                        "vecp",
                        "i64-vecp"
                    )) andalso
                    al_truthy(xa_o2_is_var_p(al_car(Args), Active))) of
                    true -> al_cons(true, Rem);
                    false -> nil
                end;
                false -> case (Argc =:= 2) of
                    true -> case al_truthy(xa_str_in(
                        Hn,
                        "i64-vec-ref",
                        "vec-ref",
                        "f64-vec-ref",
                        "f32-vec-ref",
                        "i32-vec-ref",
                        "u8-vec-ref",
                        "u8-vec-u16-at",
                        "u8-vec-u32-at",
                        "u8-vec-u56-at",
                        "at"
                    )) of
                        true -> case al_truthy(xa_o2_is_var_p(al_car(Args), Active)) of
                            true -> [true | al_cons([al_nth(1, Args), nil, Active, Shad], Rem)];
                            false -> nil
                        end;
                        false -> case al_truthy(xa_str_in(Hn, "f64-vec-dot", "f32-vec-dot", "i32-vec-dot")) of
                            true -> A0 = al_car(Args),
                            A1 = al_nth(1, Args),
                            case al_truthy(xa_o2_is_var_p(A0, Active)) of
                                true -> case al_truthy(xa_o2_is_var_p(A1, Active)) of
                                    true -> al_cons(true, Rem);
                                    false -> [true | al_cons([A1, nil, Active, Shad], Rem)]
                                end;
                                false -> case al_truthy(xa_o2_is_var_p(A1, Active)) of
                                    true -> [true | al_cons([A0, nil, Active, Shad], Rem)];
                                    false -> nil
                                end
                            end;
                            false -> nil
                        end
                    end;
                    false -> case ((Argc =:= 3) andalso
                        (Hn =:= "u8-vec-find") andalso
                        al_truthy(xa_o2_is_var_p(al_car(Args), Active))) of
                        true -> [true | [[al_nth(1, Args), nil, Active, Shad] | al_cons([al_nth(2, Args), nil, Active, Shad], Rem)]];
                        false -> case ((Argc =:= 5) andalso (Hn =:= "u8-vec-eq-range")) of
                            true -> A0_1 = al_car(Args),
                            A2 = al_nth(2, Args),
                            O1 = [al_nth(1, Args), nil, Active, Shad],
                            O3 = [al_nth(3, Args), nil, Active, Shad],
                            O4 = [al_nth(4, Args), nil, Active, Shad],
                            Base = [O1 | [O3 | al_cons(O4, Rem)]],
                            case al_truthy(xa_o2_is_var_p(A0_1, Active)) of
                                true -> case al_truthy(xa_o2_is_var_p(A2, Active)) of
                                    true -> al_cons(true, Base);
                                    false -> [true | al_cons([A2, nil, Active, Shad], Base)]
                                end;
                                false -> case al_truthy(xa_o2_is_var_p(A2, Active)) of
                                    true -> [true | al_cons([A0_1, nil, Active, Shad], Base)];
                                    false -> nil
                                end
                            end;
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Recognizes pass-through (`0`) or in-place updatable (`1`: `*-vec-set`, `put`, `f64-vec-axpy`) self-TCO
%% arguments for flat-vector FBIP.
xa_o2_vlin_self_arg_k(Ak, Active, Shad, Funs) ->
    case al_truthy(xa_o2_is_var_p(Ak, Active)) of
        true -> [0];
        false -> case (al_null((is_list(Ak) andalso Ak =/= [])) orelse al_null(is_atom(al_car(Ak)))) of
            true -> nil;
            false -> Op = al_str(al_car(Ak)),
            Args = al_cdr(Ak),
            case ((not al_null(xa_sb_has_p(Op, Shad))) orelse (not al_null(xa_sb_get(Op, Funs)))) of
                true -> nil;
                false -> case (not (xa_list_len(Args) =:= 3)) of
                    true -> nil;
                    false -> case ((Op =:= "i64-vec-set") orelse
                        (Op =:= "vec-set") orelse
                        (Op =:= "f64-vec-set") orelse
                        (Op =:= "put") orelse
                        (Op =:= "f32-vec-set") orelse
                        (Op =:= "i32-vec-set") orelse
                        (Op =:= "u8-vec-set") orelse
                        (Op =:= "u8-vec-set-u16") orelse
                        (Op =:= "u8-vec-set-u32") orelse
                        (Op =:= "u8-vec-set-u56")) of
                        true -> case al_truthy(xa_o2_is_var_p(al_car(Args), Active)) of
                            true -> [1 | [al_nth(1, Args), al_nth(2, Args)]];
                            false -> nil
                        end;
                        false -> case ((Op =:= "f64-vec-axpy") andalso al_truthy(xa_o2_is_var_p(al_nth(2, Args), Active))) of
                            true -> [1 | [al_car(Args), al_nth(1, Args)]];
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Explicit-stack FBIP flat-vector linearity checker proving a vector parameter never escapes and has an
%% in-place self-TCO update.
xa_o2_vlin_loop(Stk, Fname, Arity, K, Funs, HasReuse) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> HasReuse;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_nth(0, It),
            Tail = al_nth(1, It),
            Active = al_nth(2, It),
            Shad = al_nth(3, It),
            case is_atom(Expr) of
                true -> case (al_truthy(Active) andalso (al_str(Expr) =:= Active)) of
                    true ->
                        case al_truthy(Tail) of
                            true -> xa_o2_vlin_loop(Rem, Fname, Arity, K, Funs, HasReuse);
                            false -> nil
                        end;
                    false -> xa_o2_vlin_loop(Rem, Fname, Arity, K, Funs, HasReuse)
                end;
                false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                    true -> xa_o2_vlin_loop(Rem, Fname, Arity, K, Funs, HasReuse);
                    false -> Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> xa_o2_vlin_loop(xa_o2_vlin_push_nontail(Expr, Active, Shad, Rem), Fname, Arity, K, Funs, HasReuse);
                        false ->
                            Hn = al_str(Hd),
                            case (al_truthy(Active) andalso (Hn =:= Active)) of
                                true -> nil;
                                false -> case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                    true -> xa_o2_vlin_loop(Rem, Fname, Arity, K, Funs, HasReuse);
                                    false -> case (Hn =:= "with-arena") of
                                        true -> case (al_truthy(Active) andalso al_truthy(xa_exprs_use_var_p(Args, Active))) of
                                            true -> nil;
                                            false -> xa_o2_vlin_loop(xa_o2_vlin_push_nontail(Args, nil, Shad, Rem), Fname, Arity, K, Funs, HasReuse)
                                        end;
                                        false -> case (Hn =:= "__xa_uniq") of
                                            true -> xa_o2_vlin_loop(
                                                case al_pairp(al_cdr(Args)) of
                                                    true -> al_cons([al_nth(1, Args), Tail, Active, Shad], Rem);
                                                    false -> Rem
                                                end,
                                                Fname,
                                                Arity,
                                                K,
                                                Funs,
                                                HasReuse
                                            );
                                            false -> case (Hn =:= "if") of
                                                true -> Argc = xa_list_len(Args),
                                                case (Argc =:= 2) of
                                                    true -> S1 = al_cons([al_nth(1, Args), Tail, Active, Shad], Rem),
                                                    xa_o2_vlin_loop(al_cons([al_car(Args), nil, Active, Shad], S1), Fname, Arity, K, Funs, HasReuse);
                                                    false -> case (Argc =:= 3) of
                                                        true -> S1_1 = al_cons([al_nth(2, Args), Tail, Active, Shad], Rem),
                                                        S2 = al_cons([al_nth(1, Args), Tail, Active, Shad], S1_1),
                                                        xa_o2_vlin_loop(al_cons([al_car(Args), nil, Active, Shad], S2), Fname, Arity, K, Funs, HasReuse);
                                                        false -> xa_o2_vlin_loop(xa_o2_vlin_push_nontail(Args, Active, Shad, Rem), Fname, Arity, K, Funs, HasReuse)
                                                    end
                                                end;
                                                false -> case ((Hn =:= "and") orelse (Hn =:= "or") orelse (Hn =:= "progn")) of
                                                    true -> xa_o2_vlin_loop(xa_o2_vlin_push_seq(Args, Tail, Active, Shad, Rem), Fname, Arity, K, Funs, HasReuse);
                                                    false -> case (Hn =:= "cond") of
                                                        true -> Cr = xa_o2_vlin_push_cond(Args, Tail, Active, Shad, Rem),
                                                        case (Cr =:= nil orelse Cr =:= []) of
                                                            true -> nil;
                                                            false -> xa_o2_vlin_loop(al_cdr(Cr), Fname, Arity, K, Funs, HasReuse)
                                                        end;
                                                        false -> case (Hn =:= "case") of
                                                            true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                                true -> nil;
                                                                false ->
                                                                    Cr_1 = xa_o2_vlin_push_case(
                                                                        al_cdr(Args),
                                                                        Tail,
                                                                        Active,
                                                                        Shad,
                                                                        al_cons([al_car(Args), nil, Active, Shad], Rem)
                                                                    ),
                                                                    case (Cr_1 =:= nil orelse Cr_1 =:= []) of
                                                                        true -> nil;
                                                                        false -> xa_o2_vlin_loop(al_cdr(Cr_1), Fname, Arity, K, Funs, HasReuse)
                                                                    end
                                                            end;
                                                            false -> case (Hn =:= "let") of
                                                                true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                                    al_null(al_pairp(al_cdr(Args))) orelse
                                                                    al_null(xa_o2_vlin_let_bnds_ok_p(al_car(Args)))) of
                                                                    true -> nil;
                                                                    false ->
                                                                        Bnds = al_car(Args),
                                                                        Nact = case (al_truthy(Active) andalso al_truthy(xa_euv_bnds_has_p(Bnds, Active))) of
                                                                            true -> nil;
                                                                            false -> Active
                                                                        end,
                                                                        Nshad = xa_sym_set_add_list(xa_let_bind_names(Bnds, nil), Shad),
                                                                        S1_2 = xa_o2_vlin_push_seq(al_cdr(Args), Tail, Nact, Nshad, Rem),
                                                                        xa_o2_vlin_loop(
                                                                            xa_o2_vlin_push_nontail(xa_o2_collect_rhss(Bnds, nil), Active, Shad, S1_2),
                                                                            Fname,
                                                                            Arity,
                                                                            K,
                                                                            Funs,
                                                                            HasReuse
                                                                        )
                                                                end;
                                                                false -> case (Hn =:= "let*") of
                                                                    true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                                        true -> nil;
                                                                        false ->
                                                                            Lr = xa_o2_vlin_letstar_step(al_car(Args), al_cdr(Args), Tail, Active, Shad, Rem),
                                                                            case (Lr =:= nil orelse Lr =:= []) of
                                                                                true -> nil;
                                                                                false -> xa_o2_vlin_loop(al_cdr(Lr), Fname, Arity, K, Funs, HasReuse)
                                                                            end
                                                                    end;
                                                                    false -> case (Hn =:= "mv-let") of
                                                                        true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                                            al_null(al_pairp(al_cdr(Args))) orelse
                                                                            al_null(al_pairp(al_cdr(al_cdr(Args))))) of
                                                                            true -> nil;
                                                                            false ->
                                                                                Nact_1 = case (al_truthy(Active) andalso al_truthy(xa_euv_sym_in_list_p(al_car(Args), Active))) of
                                                                                    true -> nil;
                                                                                    false -> Active
                                                                                end,
                                                                                Nshad_1 = xa_sym_set_add_list(al_car(Args), Shad),
                                                                                S1_3 = xa_o2_vlin_push_seq(al_cdr(al_cdr(Args)), Tail, Nact_1, Nshad_1, Rem),
                                                                                xa_o2_vlin_loop(
                                                                                    al_cons([al_nth(1, Args), nil, Active, Shad], S1_3),
                                                                                    Fname,
                                                                                    Arity,
                                                                                    K,
                                                                                    Funs,
                                                                                    HasReuse
                                                                                )
                                                                        end;
                                                                        false -> case (Hn =:= "lambda") of
                                                                            true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                                                (al_truthy(Active) andalso
                                                                                    (not al_truthy(xa_euv_sym_in_list_p(al_car(Args), Active))) andalso
                                                                                    al_truthy(xa_exprs_use_var_p(al_cdr(Args), Active)))) of
                                                                                true -> nil;
                                                                                false ->
                                                                                    Nshad_2 = xa_sym_set_add_list(al_car(Args), Shad),
                                                                                    xa_o2_vlin_loop(
                                                                                        xa_o2_vlin_push_nontail(al_cdr(Args), nil, Nshad_2, Rem),
                                                                                        Fname,
                                                                                        Arity,
                                                                                        K,
                                                                                        Funs,
                                                                                        HasReuse
                                                                                    )
                                                                            end;
                                                                            false -> case (Hn =:= "__xa_setq") of
                                                                                true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                                                    al_null(is_atom(al_car(Args))) orelse
                                                                                    al_null(al_pairp(al_cdr(Args)))) of
                                                                                    true -> nil;
                                                                                    false -> case (al_truthy(Active) andalso (al_str(al_car(Args)) =:= Active)) of
                                                                                        true -> nil;
                                                                                        false -> xa_o2_vlin_loop(al_cons([al_nth(1, Args), nil, Active, Shad], Rem), Fname, Arity, K, Funs, HasReuse)
                                                                                    end
                                                                                end;
                                                                                false -> Sr = case al_truthy(Active) of
                                                                                    true -> xa_o2_vlin_safe_read_push(Hn, Args, Active, Shad, Funs, Rem);
                                                                                    false -> nil
                                                                                end,
                                                                                case al_null((Sr =:= nil orelse Sr =:= [])) of
                                                                                    true -> xa_o2_vlin_loop(al_cdr(Sr), Fname, Arity, K, Funs, HasReuse);
                                                                                    false -> case ((Hn =:= Fname) andalso al_null(xa_sb_has_p(Hn, Shad))) of
                                                                                        true -> case ((Tail =:= nil orelse Tail =:= []) orelse
                                                                                            (Active =:= nil orelse Active =:= []) orelse
                                                                                            (not (xa_list_len(Args) =:= Arity))) of
                                                                                            true -> nil;
                                                                                            false ->
                                                                                                Akres = xa_o2_vlin_self_arg_k(al_nth(K, Args), Active, Shad, Funs),
                                                                                                case (Akres =:= nil orelse Akres =:= []) of
                                                                                                    true -> nil;
                                                                                                    false ->
                                                                                                        Kind = al_car(Akres),
                                                                                                        Nreuse = case (Kind =:= 1) of
                                                                                                            true -> true;
                                                                                                            false -> HasReuse
                                                                                                        end,
                                                                                                        S1_4 = xa_o2_vlin_push_other_args(Args, 0, K, Active, Shad, Rem),
                                                                                                        S2_1 = case (Kind =:= 0) of
                                                                                                            true -> S1_4;
                                                                                                            false -> xa_o2_vlin_push_nontail(al_cdr(Akres), Active, Shad, S1_4)
                                                                                                        end,
                                                                                                        xa_o2_vlin_loop(S2_1, Fname, Arity, K, Funs, Nreuse)
                                                                                                end
                                                                                        end;
                                                                                        false -> xa_o2_vlin_loop(xa_o2_vlin_push_nontail(Args, Active, Shad, Rem), Fname, Arity, K, Funs, HasReuse)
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

%% Verifies whether parameter `k` of a function satisfies FBIP flat-vector linear ownership across its body.
xa_o2_check_vlin_body(Fname, Arity, K, Pname, Params, Body, Funs) ->
    Shad0 = xa_sym_set_add_list(Params, nil),
    xa_o2_vlin_loop(xa_o2_vlin_push_seq(Body, true, Pname, Shad0, nil), Fname, Arity, K, Funs, nil).

%% Computes initial per-parameter FBIP flat-vector candidate flags for unmutated, uncaptured parameters.
xa_o2_vlin_init_flags(Fname, Arity, Params, Idx, Allparams, Body, Mset, Cset, Has1, Funs, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true ->
            case al_truthy(Has1) of
                true -> al_cons(true, lists:reverse(Acc));
                false -> nil
            end;
        false ->
            Pn = al_str(al_car(Params)),
            Ok = case al_null(xa_sb_has_p(Pn, Mset)) of
                true ->
                    case al_null(xa_sb_has_p(Pn, Cset)) of
                        true ->
                            xa_o2_check_vlin_body(Fname, Arity, Idx, Pn, Allparams, Body, Funs);
                        false -> nil
                    end;
                false -> nil
            end,
            Flg = case al_truthy(Ok) of
                true -> 1;
                false -> 0
            end,
            Nh = case al_truthy(Ok) of
                true -> true;
                false -> Has1
            end,
            xa_o2_vlin_init_flags(
                Fname,
                Arity,
                al_cdr(Params),
                (Idx + 1),
                Allparams,
                Body,
                Mset,
                Cset,
                Nh,
                Funs,
                al_cons(Flg, Acc)
            )
    end.

%% Intersects an external call site's fresh-vector proofs against a callee's flat-vector FBIP parameter flags.
xa_o2_vlin_merge_ext(Args, Flags, Shad, Mod, Acc) ->
    case (Flags =:= nil orelse Flags =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Flg = al_car(Flags),
            case (Flg =:= 0) of
                true -> xa_o2_vlin_merge_ext(al_cdr(Args), al_cdr(Flags), Shad, Mod, al_cons(0, Acc));
                false -> case al_truthy(xa_o2_fresh_vec_p(al_car(Args), Shad, Mod)) of
                    true -> xa_o2_vlin_merge_ext(al_cdr(Args), al_cdr(Flags), Shad, Mod, al_cons(1, Acc));
                    false -> xa_o2_vlin_merge_ext(al_cdr(Args), al_cdr(Flags), Shad, Mod, al_cons(0, Acc))
                end
            end
    end.

%% Intersects self-call arguments against flat-vector FBIP flags, accepting fresh vectors or unshadowed
%% parameter pass-through/in-place updates.
xa_o2_vlin_merge_self(Args, Params, Flags, Shad, Lshad, Mod, Acc) ->
    case (Flags =:= nil orelse Flags =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Flg = al_car(Flags),
            A0 = al_car(Args),
            Pn = al_str(al_car(Params)),
            case (Flg =:= 0) of
                true -> xa_o2_vlin_merge_self(
                    al_cdr(Args),
                    al_cdr(Params),
                    al_cdr(Flags),
                    Shad,
                    Lshad,
                    Mod,
                    al_cons(0, Acc)
                );
                false -> case (al_truthy(xa_o2_fresh_vec_p(A0, Shad, Mod)) orelse
                    (al_null(xa_sb_has_p(Pn, Lshad)) andalso
                        (not al_null(xa_o2_vlin_self_arg_k(A0, Pn, Shad, xa_cmod_xcmfuns(Mod)))))) of
                    true -> xa_o2_vlin_merge_self(
                        al_cdr(Args),
                        al_cdr(Params),
                        al_cdr(Flags),
                        Shad,
                        Lshad,
                        Mod,
                        al_cons(1, Acc)
                    );
                    false -> xa_o2_vlin_merge_self(
                        al_cdr(Args),
                        al_cdr(Params),
                        al_cdr(Flags),
                        Shad,
                        Lshad,
                        Mod,
                        al_cons(0, Acc)
                    )
                end
            end
    end.

%% Records a direct call site against the flat-vector FBIP table, marking escape on arity mismatch and
%% validating both external and self-calls.
xa_o2_vlin_record_call(Hname, Args, Curfn, Shad, Lshad, Mod, Tbl) ->
    Hit = xa_sb_get(Hname, Tbl),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> Tbl;
        false ->
            Ent = al_cdr(Hit),
            case (al_nth(1, Ent) =:= 1) of
                true -> Tbl;
                false ->
                    Frec = al_cdr(xa_sb_get(Hname, xa_cmod_xcmfuns(Mod))),
                    case (not (xa_list_len(Args) =:= al_nth(1, Frec))) of
                        true -> xa_fp_mark_escape(Hname, Tbl);
                        false -> case (Hname =:= Curfn) of
                            true -> Nflags = xa_o2_vlin_merge_self(Args, al_nth(2, Frec), al_nth(2, Ent), Shad, Lshad, Mod, nil),
                            xa_sb_put(Hname, [al_nth(0, Ent), 0, Nflags], Tbl);
                            false -> Nflags_1 = xa_o2_vlin_merge_ext(Args, al_nth(2, Ent), Shad, Mod, nil),
                            xa_sb_put(Hname, [1, 0, Nflags_1], Tbl)
                        end
                    end
            end
    end.

%% Explicit-stack call-site and escape scanner verifying all callers pass fresh or linear vectors to
%% flat-vector FBIP callees.
xa_o2_vlin_scan_loop(Stk, Curfn, Mod, Tbl) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Tbl;
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_nth(0, Top),
            Shad = al_nth(1, Top),
            Lshad = al_nth(2, Top),
            case is_atom(Expr) of
                true -> Nm = al_str(Expr),
                case al_null(xa_sb_has_p(Nm, Shad)) of
                    true -> xa_o2_vlin_scan_loop(Rem, Curfn, Mod, xa_fp_mark_escape(Nm, Tbl));
                    false -> xa_o2_vlin_scan_loop(Rem, Curfn, Mod, Tbl)
                end;
                false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                    true -> xa_o2_vlin_scan_loop(Rem, Curfn, Mod, Tbl);
                    false -> Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> xa_o2_vlin_scan_loop(xa_o2_rlin_push3(Expr, Shad, Lshad, Rem), Curfn, Mod, Tbl);
                        false ->
                            case Hd of
                                quote -> xa_o2_vlin_scan_loop(Rem, Curfn, Mod, Tbl);
                                'case' -> xa_o2_vlin_scan_loop(
                                    al_cons([al_car(Args), Shad, Lshad], xa_o2_rlin_push_case3(al_cdr(Args), Shad, Lshad, Rem)),
                                    Curfn,
                                    Mod,
                                    Tbl
                                );
                                'let' -> Bnds = al_car(Args),
                                S1 = xa_o2_rlin_push_rhss3(Bnds, Shad, Lshad, Rem),
                                Bnames = xa_o2_let_bnd_names(Bnds, nil),
                                Nshad = xa_sym_set_add_list(Bnames, Shad),
                                Nlshad = xa_sym_set_add_list(Bnames, Lshad),
                                xa_o2_vlin_scan_loop(xa_o2_rlin_push3(al_cdr(Args), Nshad, Nlshad, S1), Curfn, Mod, Tbl);
                                'let*' -> Res = xa_o2_rlin_scan_letstar(al_car(Args), Shad, Lshad, Rem),
                                xa_o2_vlin_scan_loop(
                                    xa_o2_rlin_push3(al_cdr(Args), al_nth(0, Res), al_nth(1, Res), al_nth(2, Res)),
                                    Curfn,
                                    Mod,
                                    Tbl
                                );
                                'mv-let' -> S1_1 = al_cons([al_nth(1, Args), Shad, Lshad], Rem),
                                Nshad_1 = xa_sym_set_add_list(al_car(Args), Shad),
                                Nlshad_1 = xa_sym_set_add_list(al_car(Args), Lshad),
                                xa_o2_vlin_scan_loop(
                                    xa_o2_rlin_push3(al_cdr(al_cdr(Args)), Nshad_1, Nlshad_1, S1_1),
                                    Curfn,
                                    Mod,
                                    Tbl
                                );
                                lambda -> Nshad_2 = xa_sym_set_add_list(al_car(Args), Shad),
                                Nlshad_2 = xa_sym_set_add_list(al_car(Args), Lshad),
                                xa_o2_vlin_scan_loop(xa_o2_rlin_push3(al_cdr(Args), Nshad_2, Nlshad_2, Rem), Curfn, Mod, Tbl);
                                'cond' -> xa_o2_vlin_scan_loop(xa_o2_rlin_push_cond3(Args, Shad, Lshad, Rem), Curfn, Mod, Tbl);
                                _ -> Hn = al_str(Hd),
                                case ((al_len(Hn) > 0) andalso (al_at(Hn, 0) =:= 95)) of
                                    true ->
                                        case (Hn =:= "__xa_vec_lit") of
                                            true -> xa_o2_vlin_scan_loop(Rem, Curfn, Mod, Tbl);
                                            false -> case (Hn =:= "__xa_setq") of
                                                true -> xa_o2_vlin_scan_loop(al_cons([al_nth(1, Args), Shad, Lshad], Rem), Curfn, Mod, Tbl);
                                                false -> Tbl2 = case al_null(xa_sb_has_p(Hn, Shad)) of
                                                    true -> xa_o2_vlin_record_call(Hn, Args, Curfn, Shad, Lshad, Mod, Tbl);
                                                    false -> Tbl
                                                end,
                                                xa_o2_vlin_scan_loop(xa_o2_rlin_push3(Args, Shad, Lshad, Rem), Curfn, Mod, Tbl2)
                                            end
                                        end;
                                    false ->
                                        Tbl2_1 = case al_null(xa_sb_has_p(Hn, Shad)) of
                                            true -> xa_o2_vlin_record_call(Hn, Args, Curfn, Shad, Lshad, Mod, Tbl);
                                            false -> Tbl
                                        end,
                                        xa_o2_vlin_scan_loop(xa_o2_rlin_push3(Args, Shad, Lshad, Rem), Curfn, Mod, Tbl2_1)
                                end
                            end
                    end
                end
            end
    end.

%% Scans every function body in the module to validate callers of flat-vector FBIP candidates.
xa_o2_vlin_scan_defuns(Names, Mod, Tbl) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Tbl;
        false ->
            Fn = al_car(Names),
            Frec = al_cdr(xa_sb_get(Fn, xa_cmod_xcmfuns(Mod))),
            Body = al_nth(3, Frec),
            case al_null(xa_o2_body_mentions_tbl_loop(Body, Tbl)) of
                true -> xa_o2_vlin_scan_defuns(al_cdr(Names), Mod, Tbl);
                false ->
                    Shad0 = xa_sym_set_add_list(al_nth(2, Frec), nil),
                    Stk0 = xa_o2_rlin_push3(Body, Shad0, nil, nil),
                    Tbl2 = xa_o2_vlin_scan_loop(Stk0, Fn, Mod, Tbl),
                    xa_o2_vlin_scan_defuns(al_cdr(Names), Mod, Tbl2)
            end
    end.

%% Extracts the FBIP linear-spine (cons-list) ownership map from slot 0 of `lintbl`.
xa_lintbl_cons(Ltbl) ->
    case (is_list(Ltbl) andalso Ltbl =/= []) of
        true -> al_car(Ltbl);
        false -> nil
    end.

%% Extracts the FBIP flat-vector ownership map from slot 1 of `lintbl`.
xa_lintbl_vec(Ltbl) ->
    case ((is_list(Ltbl) andalso Ltbl =/= []) andalso al_pairp(al_cdr(Ltbl))) of
        true -> al_car(al_cdr(Ltbl));
        false -> nil
    end.

%% Extracts the FBIP HAMT map ownership map from slot 2 of `lintbl`.
xa_lintbl_map(Ltbl) ->
    case ((is_list(Ltbl) andalso Ltbl =/= []) andalso
        al_pairp(al_cdr(Ltbl)) andalso
        al_pairp(al_cdr(al_cdr(Ltbl)))) of
        true -> al_car(al_cdr(al_cdr(Ltbl)));
        false -> nil
    end.

%% Extracts the FBIP in-place `reverse` ownership map (`rlin`) from slot 3 of `lintbl`.
xa_lintbl_rev(Ltbl) ->
    case ((is_list(Ltbl) andalso Ltbl =/= []) andalso
        al_pairp(al_cdr(Ltbl)) andalso
        al_pairp(al_cdr(al_cdr(Ltbl))) andalso
        al_pairp(al_cdr(al_cdr(al_cdr(Ltbl))))) of
        true -> al_car(al_cdr(al_cdr(al_cdr(Ltbl))));
        false -> nil
    end.

%% Extracts the non-allocating function set (`noalloc`) from slot 4 of `lintbl`.
xa_lintbl_noalloc(Ltbl) ->
    case ((is_list(Ltbl) andalso Ltbl =/= []) andalso
        al_pairp(al_cdr(Ltbl)) andalso
        al_pairp(al_cdr(al_cdr(Ltbl))) andalso
        al_pairp(al_cdr(al_cdr(al_cdr(Ltbl)))) andalso
        al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(Ltbl)))))) of
        true -> al_car(al_cdr(al_cdr(al_cdr(al_cdr(Ltbl)))));
        false -> nil
    end.

%% Extracts the total/trap-free pure function set (`totaltbl`) from slot 5 of `lintbl`.
xa_lintbl_total(Lt) ->
    xa_nth_safe(5, Lt).

%% Extracts the inter-procedural bounds-check-elimination table (`bcetbl`) from slot 6 of `lintbl`.
xa_lintbl_bce(Lt) ->
    xa_nth_safe(6, Lt).

%% Extracts proven linear-ownership parameter name lists for called, non-escaped functions (shared by `vlin`
%% and `rlin`).
xa_o2_vlin_finalize(Names, Funs, Rawtbl, Out) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Out;
        false ->
            Fn = al_car(Names),
            Hit = xa_sb_get(Fn, Rawtbl),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_o2_vlin_finalize(al_cdr(Names), Funs, Rawtbl, Out);
                false ->
                    Ent = al_cdr(Hit),
                    case ((al_nth(0, Ent) =:= 1) andalso (al_nth(1, Ent) =:= 0)) of
                        true ->
                            Params = al_nth(2, al_cdr(xa_sb_get(Fn, Funs))),
                            Pnames = xa_o2_lin_collect_names(Params, al_nth(2, Ent), nil),
                            case (Pnames =:= nil orelse Pnames =:= []) of
                                true -> xa_o2_vlin_finalize(al_cdr(Names), Funs, Rawtbl, Out);
                                false -> xa_o2_vlin_finalize(al_cdr(Names), Funs, Rawtbl, xa_sb_put(Fn, Pnames, Out))
                            end;
                        false -> xa_o2_vlin_finalize(al_cdr(Names), Funs, Rawtbl, Out)
                    end
            end
    end.

%% Verifies an external call-site argument allocates a fresh empty map (`make-map` or `map`).
xa_o2_fresh_map_p(Expr, Shad, Mod) ->
    Uexpr = case ((is_list(Expr) andalso Expr =/= []) andalso
        is_atom(al_car(Expr)) andalso
        (al_str(al_car(Expr)) =:= "__xa_uniq") andalso
        al_pairp(al_cdr(al_cdr(Expr)))) of
        true -> al_nth(2, Expr);
        false -> Expr
    end,
    case (al_null((is_list(Uexpr) andalso Uexpr =/= [])) orelse
        al_null(is_atom(al_car(Uexpr))) orelse
        (not al_null(al_cdr(Uexpr)))) of
        true -> nil;
        false ->
            Hn = al_str(al_car(Uexpr)),
            Funs = xa_cmod_xcmfuns(Mod),
            case ((not al_null(xa_sb_has_p(Hn, Shad))) orelse (not al_null(xa_sb_get(Hn, Funs)))) of
                true -> nil;
                false -> ((Hn =:= "make-map") orelse (Hn =:= "map"))
            end
    end.

%% Pushes a sequence onto the FBIP HAMT map linearity stack, forwarding `tail` only to the final expression.
xa_o2_mlin_push_seq(Xs, Tail, Active, Shad, Canread, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case al_null(al_cdr(Xs)) of
            true -> al_cons([al_car(Xs), Tail, Active, Shad, Canread], Stk);
            false -> xa_o2_mlin_push_seq(
                al_cdr(Xs),
                Tail,
                Active,
                Shad,
                Canread,
                al_cons([al_car(Xs), nil, Active, Shad, Canread], Stk)
            )
        end
    end.

%% Pushes non-tail expressions onto the FBIP HAMT map linearity stack.
xa_o2_mlin_push_nontail(Xs, Active, Shad, Canread, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false ->
            xa_o2_mlin_push_nontail(
                al_cdr(Xs),
                Active,
                Shad,
                Canread,
                al_cons([al_car(Xs), nil, Active, Shad, Canread], Stk)
            )
    end.

%% Allows returning the active HAMT map at most once inside a tail `(values ...)` form without aliasing.
xa_o2_mlin_push_values(Args, Active, Shad, Stk, Seen) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Stk;
        false ->
            A = al_car(Args),
            case ((Seen =:= nil orelse Seen =:= []) andalso al_truthy(xa_o2_is_var_p(A, Active))) of
                true ->
                    xa_o2_mlin_push_values(
                        al_cdr(Args),
                        Active,
                        Shad,
                        al_cons([A, true, Active, Shad, true], Stk),
                        true
                    );
                false -> xa_o2_mlin_push_values(al_cdr(Args), Active, Shad, al_cons([A, nil, Active, Shad, true], Stk), Seen)
            end
    end.

%% Pushes non-linear self-TCO arguments with `canread=nil` so the map cannot be read or leaked in sibling args.
xa_o2_mlin_push_other_args(Args, Idx, K, Active, Shad, Stk) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Stk;
        false -> case (Idx =:= K) of
            true -> xa_o2_mlin_push_other_args(al_cdr(Args), (Idx + 1), K, Active, Shad, Stk);
            false -> xa_o2_mlin_push_other_args(
                al_cdr(Args),
                (Idx + 1),
                K,
                Active,
                Shad,
                al_cons([al_car(Args), nil, Active, Shad, nil], Stk)
            )
        end
    end.

%% Validates and pushes `cond` tests (non-tail) and clause bodies onto the FBIP HAMT map linearity stack.
xa_o2_mlin_push_cond(Cls, Tail, Active, Shad, Canread, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, Stk);
        false ->
            Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> nil;
                false ->
                    S1 = case al_pairp(al_cdr(Cl)) of
                        true -> xa_o2_mlin_push_seq(al_cdr(Cl), Tail, Active, Shad, Canread, Stk);
                        false -> Stk
                    end,
                    xa_o2_mlin_push_cond(
                        al_cdr(Cls),
                        Tail,
                        Active,
                        Shad,
                        Canread,
                        al_cons([al_car(Cl), nil, Active, Shad, Canread], S1)
                    )
            end
    end.

%% Validates and pushes `case` clause bodies onto the FBIP HAMT map linearity stack.
xa_o2_mlin_push_case(Cls, Tail, Active, Shad, Canread, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, Stk);
        false ->
            Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> nil;
                false ->
                    xa_o2_mlin_push_case(
                        al_cdr(Cls),
                        Tail,
                        Active,
                        Shad,
                        Canread,
                        xa_o2_mlin_push_seq(al_cdr(Cl), Tail, Active, Shad, Canread, Stk)
                    )
            end
    end.

%% Sequentially queues `let*` RHSs and tracks shadowing of the active FBIP HAMT map parameter.
xa_o2_mlin_letstar_step(Bnds, Lbody, Tail, Active, Shad, Canread, Rem) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> al_cons(true, xa_o2_mlin_push_seq(Lbody, Tail, Active, Shad, Canread, Rem));
        false ->
            B0 = al_car(Bnds),
            case (al_null((is_list(B0) andalso B0 =/= [])) orelse
                al_null(is_atom(al_car(B0))) orelse
                al_null(al_pairp(al_cdr(B0)))) of
                true -> nil;
                false ->
                    V0 = al_str(al_car(B0)),
                    Nact = case (al_truthy(Active) andalso (V0 =:= Active)) of
                        true -> nil;
                        false -> Active
                    end,
                    Nshad = xa_avl_put(V0, true, Shad),
                    xa_o2_mlin_letstar_step(
                        al_cdr(Bnds),
                        Lbody,
                        Tail,
                        Nact,
                        Nshad,
                        Canread,
                        al_cons([al_nth(1, B0), nil, Active, Shad, Canread], Rem)
                    )
            end
    end.

%% Whitelist of non-escaping map reads (`map-len`, `len`, `map-get`, `get`, `map-has`, `has`) allowed when
%% `canread` is true.
xa_o2_mlin_safe_read_push(Hn, Args, Active, Shad, Funs, Canread, Rem) ->
    case ((Canread =:= nil orelse Canread =:= []) orelse
        (not al_null(xa_sb_has_p(Hn, Shad))) orelse
        (not al_null(xa_sb_get(Hn, Funs)))) of
        true -> nil;
        false ->
            Argc = xa_list_len(Args),
            case (Argc =:= 1) of
                true -> case (((Hn =:= "map-len") orelse (Hn =:= "len")) andalso
                    al_truthy(xa_o2_is_var_p(al_car(Args), Active))) of
                    true -> al_cons(true, Rem);
                    false -> nil
                end;
                false -> case ((Argc =:= 2) andalso
                    ((Hn =:= "map-get") orelse (Hn =:= "get") orelse (Hn =:= "map-has") orelse (Hn =:= "has")) andalso
                    al_truthy(xa_o2_is_var_p(al_car(Args), Active))) of
                    true -> [true | al_cons([al_nth(1, Args), nil, Active, Shad, nil], Rem)];
                    false -> nil
                end
            end
    end.

%% Explicit-stack walk of a self-call argument of an `-O2` linear candidate `active` over `(expr . shad)` items:
%% accepts the parameter itself, an update chain on it (`mode` `'m`: `put`/`map-put` target slot 0; `'r`: the `cons`
%% tail) and joins of those (`if`, catch-all `cond`/`case`, `let`/`let*`, `progn`, diverging arms). Returns
%% `(kind . checks)`, kind 1 when some arm updates and 0 when every arm passes the parameter through, `checks` every
%% other subexpression (tests, keys, values, binder right-hand sides, diverging arms) the caller's linearity scan
%% proves never mentions `active`; nil when the argument has any other shape.
xa_o2_join_arg_walk(Stk, Mode, Active, Funs, Upd, Checks) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true ->
            al_cons(case al_truthy(Upd) of
    true -> 1;
    false -> 0
end, Checks);
        false ->
            E = al_car(al_car(Stk)),
            Sh = al_cdr(al_car(Stk)),
            case is_atom(E) of
                true -> case al_truthy(xa_o2_is_var_p(E, Active)) of
                    true -> xa_o2_join_arg_walk(al_cdr(Stk), Mode, Active, Funs, Upd, Checks);
                    false -> nil
                end;
                false -> case (not ((is_list(E) andalso E =/= []) andalso
                    is_atom(al_car(E)) andalso
                    (not al_null(al_car(E))) andalso
                    al_truthy(xa_proper_list_p(E)))) of
                    true -> nil;
                    false -> R = xa_o2_join_form_step(al_str(al_car(E)), al_cdr(E), Sh, Mode, Active, Funs),
                    case (R =:= nil orelse R =:= []) of
                        true -> nil;
                        false ->
                            xa_o2_join_arg_walk(
                                xa_append_fast(al_car(R), al_cdr(Stk)),
                                Mode,
                                Active,
                                Funs,
                                case Upd of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(1, R) end,
                                xa_append_fast(al_nth(2, R), Checks)
                            )
                    end
                end
            end
    end.

%% One xa-o2-join-arg-walk step for the form `(hn . args)`: `(arms upd-p checks)`, or nil for a shape it rejects (a
%% two-armed `if` or a `cond`/`case` without a catch-all falls through to nil, which is no linear value). `funs` is the
%% module function table, or `'none` when unknown, in which case a shadowable `error` never counts as diverging.
xa_o2_join_form_step(Hn, Args, Sh, Mode, Active, Funs) ->
    Argc = xa_list_len(Args),
    case (Hn =:= "if") of
        true -> case (Argc =:= 3) of
            true -> [[al_cons(al_nth(1, Args), Sh), al_cons(al_nth(2, Args), Sh)], nil, [al_car(Args)]];
            false -> nil
        end;
        false -> case (Hn =:= "progn") of
            true -> case (Argc > 0) of
                true -> [[al_cons(xa_o2_join_last(Args), Sh)], nil, xa_o2_join_butlast(Args, nil)];
                false -> nil
            end;
            false -> case (Hn =:= "cond") of
                true -> xa_o2_join_cond(Args, Sh, Funs, nil, nil);
                false -> case (Hn =:= "case") of
                    true -> case (Argc > 1) of
                        true -> xa_o2_join_case(al_cdr(Args), Sh, nil, [al_car(Args)]);
                        false -> nil
                    end;
                    false -> case ((Hn =:= "let") orelse (Hn =:= "let*")) of
                        true -> xa_o2_join_let(Args, Sh, Active);
                        false -> case ((Hn =:= "return-val") orelse (Hn =:= "__xa_b_error")) of
                            true -> [nil, nil, Args];
                            false -> case (al_truthy(xa_sb_has_p(Hn, Sh)) orelse
                                (Funs =:= none) orelse
                                (not al_null(xa_sb_get(Hn, Funs)))) of
                                true -> case ((Mode =:= r) andalso (Hn =:= "cons") andalso (Argc =:= 2) andalso al_null(xa_sb_has_p(Hn, Sh))) of
                                    true -> [[al_cons(al_nth(1, Args), Sh)], true, [al_car(Args)]];
                                    false -> nil
                                end;
                                false -> case ((Hn =:= "error") orelse (Hn =:= "__xa_contract_fail")) of
                                    true -> [nil, nil, Args];
                                    false -> case ((Mode =:= m) andalso (Argc =:= 3) andalso ((Hn =:= "put") orelse (Hn =:= "map-put"))) of
                                        true -> [[al_cons(al_car(Args), Sh)], true, al_cdr(Args)];
                                        false -> case ((Mode =:= r) andalso (Argc =:= 2) andalso (Hn =:= "cons")) of
                                            true -> [[al_cons(al_nth(1, Args), Sh)], true, [al_car(Args)]];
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

%% `cond` step: every clause needs a body and the last test must be a catch-all, else nil. Returns the last body forms
%% as arms and the tests plus the other body forms as checks.
xa_o2_join_cond(Cls, Sh, Funs, Arms, Checks) ->
    case (not ((is_list(Cls) andalso Cls =/= []) andalso
        al_pairp(al_car(Cls)) andalso
        al_truthy(xa_proper_list_p(al_car(Cls))) andalso
        al_pairp(al_cdr(al_car(Cls))))) of
        true -> nil;
        false -> case al_pairp(al_cdr(Cls)) of
            true -> xa_o2_join_cond(
                al_cdr(Cls),
                Sh,
                Funs,
                al_cons(al_cons(xa_o2_join_last(al_cdr(al_car(Cls))), Sh), Arms),
                al_cons(al_car(al_car(Cls)), xa_o2_join_butlast(al_cdr(al_car(Cls)), Checks))
            );
            false -> case al_truthy(xa_typ_cond_catch_all_p(
                al_car(al_car(Cls)),
                Sh,
                case (Funs =:= none) of
                    true -> nil;
                    false -> Funs
                end
            )) of
                true -> [
                    al_cons(al_cons(xa_o2_join_last(al_cdr(al_car(Cls))), Sh), Arms),
                    nil,
                    xa_o2_join_butlast(al_cdr(al_car(Cls)), Checks)
                ];
                false -> nil
            end
        end
    end.

%% `case` step: every clause needs a body and the last head must be a `t`/`else` default, else nil. Clause keys are
%% data, so only the key expression (already in `checks`) and the non-final body forms are checks.
xa_o2_join_case(Cls, Sh, Arms, Checks) ->
    case (not ((is_list(Cls) andalso Cls =/= []) andalso
        al_pairp(al_car(Cls)) andalso
        al_truthy(xa_proper_list_p(al_car(Cls))) andalso
        al_pairp(al_cdr(al_car(Cls))))) of
        true -> nil;
        false -> case al_pairp(al_cdr(Cls)) of
            true -> xa_o2_join_case(
                al_cdr(Cls),
                Sh,
                al_cons(al_cons(xa_o2_join_last(al_cdr(al_car(Cls))), Sh), Arms),
                xa_o2_join_butlast(al_cdr(al_car(Cls)), Checks)
            );
            false -> case al_truthy(xa_case_is_def_head_p(al_car(al_car(Cls)))) of
                true -> [
                    al_cons(al_cons(xa_o2_join_last(al_cdr(al_car(Cls))), Sh), Arms),
                    nil,
                    xa_o2_join_butlast(al_cdr(al_car(Cls)), Checks)
                ];
                false -> nil
            end
        end
    end.

%% `let`/`let*` step: the body's last form is the arm (its binders shadow operator names), the right-hand sides and
%% the other body forms are checks; nil for a malformed binding or one that rebinds `active`.
xa_o2_join_let(Args, Sh, Active) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_truthy(xa_proper_list_p(al_car(Args))) andalso
        al_truthy(xa_o2_join_bnds_ok_p(al_car(Args), Active))) of
        true ->
            Nsh = xa_sym_set_add_list(xa_o2_let_bnd_names(al_car(Args), nil), Sh),
            [
                [al_cons(xa_o2_join_last(al_cdr(Args)), Nsh)],
                nil,
                xa_o2_collect_rhss(al_car(Args), xa_o2_join_butlast(al_cdr(Args), nil))
            ];
        false -> nil
    end.

%% True when every binding of a walked `let` is `(name rhs)` with a symbol name other than `active`.
xa_o2_join_bnds_ok_p(Bnds, Active) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> true;
        false -> case (al_pairp(al_car(Bnds)) andalso
            is_atom(al_car(al_car(Bnds))) andalso
            (not al_null(al_car(al_car(Bnds)))) andalso
            al_pairp(al_cdr(al_car(Bnds))) andalso
            al_null(al_cdr(al_cdr(al_car(Bnds)))) andalso
            (not al_truthy(xa_o2_is_var_p(al_car(al_car(Bnds)), Active)))) of
            true -> xa_o2_join_bnds_ok_p(al_cdr(Bnds), Active);
            false -> nil
        end
    end.

%% Last element of a non-empty proper list.
xa_o2_join_last(Xs) ->
    case al_pairp(al_cdr(Xs)) of
        true -> xa_o2_join_last(al_cdr(Xs));
        false -> al_car(Xs)
    end.

%% Every element but the last of a non-empty proper list, prepended in reverse onto `acc`.
xa_o2_join_butlast(Xs, Acc) ->
    case al_pairp(al_cdr(Xs)) of
        true -> xa_o2_join_butlast(al_cdr(Xs), al_cons(al_car(Xs), Acc));
        false -> Acc
    end.

%% Recognizes a pass-through (`0`) or in-place updating (`1`: a `map-put`/`put` chain) self-TCO argument for HAMT map
%% FBIP, also through joins (xa-o2-join-arg-walk): `(kind . checks)`, `checks` being the expressions that may not
%% mention the map, or nil.
xa_o2_mlin_self_arg_k(Ak, Active, Shad, Funs) ->
    xa_o2_join_arg_walk([al_cons(Ak, Shad)], m, Active, Funs, nil, nil).

%% Explicit-stack FBIP HAMT map linearity checker proving a map parameter never aliases and has an in-place
%% `map-put` self-TCO.
xa_o2_mlin_loop(Stk, Fname, Arity, K, Funs, HasReuse) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> HasReuse;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_nth(0, It),
            Tail = al_nth(1, It),
            Active = al_nth(2, It),
            Shad = al_nth(3, It),
            Canread = al_nth(4, It),
            case is_atom(Expr) of
                true -> case (al_truthy(Active) andalso (al_str(Expr) =:= Active)) of
                    true ->
                        case (al_truthy(Tail) andalso al_truthy(Canread)) of
                            true -> xa_o2_mlin_loop(Rem, Fname, Arity, K, Funs, HasReuse);
                            false -> nil
                        end;
                    false -> xa_o2_mlin_loop(Rem, Fname, Arity, K, Funs, HasReuse)
                end;
                false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                    true -> xa_o2_mlin_loop(Rem, Fname, Arity, K, Funs, HasReuse);
                    false -> Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true ->
                            xa_o2_mlin_loop(
                                xa_o2_mlin_push_nontail(Expr, Active, Shad, Canread, Rem),
                                Fname,
                                Arity,
                                K,
                                Funs,
                                HasReuse
                            );
                        false ->
                            Hn = al_str(Hd),
                            case (al_truthy(Active) andalso (Hn =:= Active)) of
                                true -> nil;
                                false -> case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                    true -> xa_o2_mlin_loop(Rem, Fname, Arity, K, Funs, HasReuse);
                                    false -> case (Hn =:= "with-arena") of
                                        true -> case (al_truthy(Active) andalso al_truthy(xa_exprs_use_var_p(Args, Active))) of
                                            true -> nil;
                                            false ->
                                                xa_o2_mlin_loop(
                                                    xa_o2_mlin_push_nontail(Args, nil, Shad, Canread, Rem),
                                                    Fname,
                                                    Arity,
                                                    K,
                                                    Funs,
                                                    HasReuse
                                                )
                                        end;
                                        false -> case (Hn =:= "__xa_uniq") of
                                            true -> xa_o2_mlin_loop(
                                                case al_pairp(al_cdr(Args)) of
                                                    true -> al_cons([al_nth(1, Args), Tail, Active, Shad, Canread], Rem);
                                                    false -> Rem
                                                end,
                                                Fname,
                                                Arity,
                                                K,
                                                Funs,
                                                HasReuse
                                            );
                                            false -> case (Hn =:= "if") of
                                                true -> Argc = xa_list_len(Args),
                                                case (Argc =:= 2) of
                                                    true -> S1 = al_cons([al_nth(1, Args), Tail, Active, Shad, Canread], Rem),
                                                    xa_o2_mlin_loop(
                                                        al_cons([al_car(Args), nil, Active, Shad, Canread], S1),
                                                        Fname,
                                                        Arity,
                                                        K,
                                                        Funs,
                                                        HasReuse
                                                    );
                                                    false -> case (Argc =:= 3) of
                                                        true -> S1_1 = al_cons([al_nth(2, Args), Tail, Active, Shad, Canread], Rem),
                                                        S2 = al_cons([al_nth(1, Args), Tail, Active, Shad, Canread], S1_1),
                                                        xa_o2_mlin_loop(
                                                            al_cons([al_car(Args), nil, Active, Shad, Canread], S2),
                                                            Fname,
                                                            Arity,
                                                            K,
                                                            Funs,
                                                            HasReuse
                                                        );
                                                        false -> xa_o2_mlin_loop(
                                                            xa_o2_mlin_push_nontail(Args, Active, Shad, Canread, Rem),
                                                            Fname,
                                                            Arity,
                                                            K,
                                                            Funs,
                                                            HasReuse
                                                        )
                                                    end
                                                end;
                                                false -> case ((Hn =:= "and") orelse (Hn =:= "or") orelse (Hn =:= "progn")) of
                                                    true -> xa_o2_mlin_loop(
                                                        xa_o2_mlin_push_seq(Args, Tail, Active, Shad, Canread, Rem),
                                                        Fname,
                                                        Arity,
                                                        K,
                                                        Funs,
                                                        HasReuse
                                                    );
                                                    false -> case (Hn =:= "values") of
                                                        true -> case (al_truthy(Tail) andalso al_truthy(Active) andalso al_truthy(Canread)) of
                                                            true ->
                                                                xa_o2_mlin_loop(
                                                                    xa_o2_mlin_push_values(Args, Active, Shad, Rem, nil),
                                                                    Fname,
                                                                    Arity,
                                                                    K,
                                                                    Funs,
                                                                    HasReuse
                                                                );
                                                            false ->
                                                                xa_o2_mlin_loop(
                                                                    xa_o2_mlin_push_nontail(Args, Active, Shad, Canread, Rem),
                                                                    Fname,
                                                                    Arity,
                                                                    K,
                                                                    Funs,
                                                                    HasReuse
                                                                )
                                                        end;
                                                        false -> case (Hn =:= "cond") of
                                                            true -> Cr = xa_o2_mlin_push_cond(Args, Tail, Active, Shad, Canread, Rem),
                                                            case (Cr =:= nil orelse Cr =:= []) of
                                                                true -> nil;
                                                                false -> xa_o2_mlin_loop(al_cdr(Cr), Fname, Arity, K, Funs, HasReuse)
                                                            end;
                                                            false -> case (Hn =:= "case") of
                                                                true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                                    true -> nil;
                                                                    false ->
                                                                        Cr_1 = xa_o2_mlin_push_case(
                                                                            al_cdr(Args),
                                                                            Tail,
                                                                            Active,
                                                                            Shad,
                                                                            Canread,
                                                                            al_cons([al_car(Args), nil, Active, Shad, Canread], Rem)
                                                                        ),
                                                                        case (Cr_1 =:= nil orelse Cr_1 =:= []) of
                                                                            true -> nil;
                                                                            false -> xa_o2_mlin_loop(al_cdr(Cr_1), Fname, Arity, K, Funs, HasReuse)
                                                                        end
                                                                end;
                                                                false -> case (Hn =:= "let") of
                                                                    true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                                        al_null(al_pairp(al_cdr(Args))) orelse
                                                                        al_null(xa_o2_vlin_let_bnds_ok_p(al_car(Args)))) of
                                                                        true -> nil;
                                                                        false ->
                                                                            Bnds = al_car(Args),
                                                                            Nact = case (al_truthy(Active) andalso al_truthy(xa_euv_bnds_has_p(Bnds, Active))) of
                                                                                true -> nil;
                                                                                false -> Active
                                                                            end,
                                                                            Nshad = xa_sym_set_add_list(xa_let_bind_names(Bnds, nil), Shad),
                                                                            S1_2 = xa_o2_mlin_push_seq(al_cdr(Args), Tail, Nact, Nshad, Canread, Rem),
                                                                            xa_o2_mlin_loop(
                                                                                xa_o2_mlin_push_nontail(xa_o2_collect_rhss(Bnds, nil), Active, Shad, Canread, S1_2),
                                                                                Fname,
                                                                                Arity,
                                                                                K,
                                                                                Funs,
                                                                                HasReuse
                                                                            )
                                                                    end;
                                                                    false -> case (Hn =:= "let*") of
                                                                        true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                                            true -> nil;
                                                                            false ->
                                                                                Lr = xa_o2_mlin_letstar_step(al_car(Args), al_cdr(Args), Tail, Active, Shad, Canread, Rem),
                                                                                case (Lr =:= nil orelse Lr =:= []) of
                                                                                    true -> nil;
                                                                                    false -> xa_o2_mlin_loop(al_cdr(Lr), Fname, Arity, K, Funs, HasReuse)
                                                                                end
                                                                        end;
                                                                        false -> case (Hn =:= "mv-let") of
                                                                            true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                                                al_null(al_pairp(al_cdr(Args))) orelse
                                                                                al_null(al_pairp(al_cdr(al_cdr(Args))))) of
                                                                                true -> nil;
                                                                                false ->
                                                                                    Nact_1 = case (al_truthy(Active) andalso al_truthy(xa_euv_sym_in_list_p(al_car(Args), Active))) of
                                                                                        true -> nil;
                                                                                        false -> Active
                                                                                    end,
                                                                                    Nshad_1 = xa_sym_set_add_list(al_car(Args), Shad),
                                                                                    S1_3 = xa_o2_mlin_push_seq(al_cdr(al_cdr(Args)), Tail, Nact_1, Nshad_1, Canread, Rem),
                                                                                    xa_o2_mlin_loop(
                                                                                        al_cons([al_nth(1, Args), nil, Active, Shad, Canread], S1_3),
                                                                                        Fname,
                                                                                        Arity,
                                                                                        K,
                                                                                        Funs,
                                                                                        HasReuse
                                                                                    )
                                                                            end;
                                                                            false -> case (Hn =:= "lambda") of
                                                                                true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                                                    (al_truthy(Active) andalso
                                                                                        (not al_truthy(xa_euv_sym_in_list_p(al_car(Args), Active))) andalso
                                                                                        al_truthy(xa_exprs_use_var_p(al_cdr(Args), Active)))) of
                                                                                    true -> nil;
                                                                                    false ->
                                                                                        Nshad_2 = xa_sym_set_add_list(al_car(Args), Shad),
                                                                                        xa_o2_mlin_loop(
                                                                                            xa_o2_mlin_push_nontail(al_cdr(Args), nil, Nshad_2, Canread, Rem),
                                                                                            Fname,
                                                                                            Arity,
                                                                                            K,
                                                                                            Funs,
                                                                                            HasReuse
                                                                                        )
                                                                                end;
                                                                                false -> case (Hn =:= "__xa_setq") of
                                                                                    true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                                                        al_null(is_atom(al_car(Args))) orelse
                                                                                        al_null(al_pairp(al_cdr(Args)))) of
                                                                                        true -> nil;
                                                                                        false -> case (al_truthy(Active) andalso (al_str(al_car(Args)) =:= Active)) of
                                                                                            true -> nil;
                                                                                            false -> xa_o2_mlin_loop(
                                                                                                al_cons([al_nth(1, Args), nil, Active, Shad, Canread], Rem),
                                                                                                Fname,
                                                                                                Arity,
                                                                                                K,
                                                                                                Funs,
                                                                                                HasReuse
                                                                                            )
                                                                                        end
                                                                                    end;
                                                                                    false -> Sr = case al_truthy(Active) of
                                                                                        true -> xa_o2_mlin_safe_read_push(Hn, Args, Active, Shad, Funs, Canread, Rem);
                                                                                        false -> nil
                                                                                    end,
                                                                                    case al_null((Sr =:= nil orelse Sr =:= [])) of
                                                                                        true -> xa_o2_mlin_loop(al_cdr(Sr), Fname, Arity, K, Funs, HasReuse);
                                                                                        false -> case ((Hn =:= Fname) andalso al_null(xa_sb_has_p(Hn, Shad))) of
                                                                                            true -> case ((Tail =:= nil orelse Tail =:= []) orelse
                                                                                                (Active =:= nil orelse Active =:= []) orelse
                                                                                                (Canread =:= nil orelse Canread =:= []) orelse
                                                                                                (not (xa_list_len(Args) =:= Arity))) of
                                                                                                true -> nil;
                                                                                                false ->
                                                                                                    Akres = xa_o2_mlin_self_arg_k(al_nth(K, Args), Active, Shad, Funs),
                                                                                                    case (Akres =:= nil orelse Akres =:= []) of
                                                                                                        true -> nil;
                                                                                                        false ->
                                                                                                            Kind = al_car(Akres),
                                                                                                            Nreuse = case (Kind =:= 1) of
                                                                                                                true -> true;
                                                                                                                false -> HasReuse
                                                                                                            end,
                                                                                                            S1_4 = xa_o2_mlin_push_other_args(Args, 0, K, Active, Shad, Rem),
                                                                                                            S2_1 = xa_o2_mlin_push_nontail(al_cdr(Akres), Active, Shad, nil, S1_4),
                                                                                                            xa_o2_mlin_loop(S2_1, Fname, Arity, K, Funs, Nreuse)
                                                                                                    end
                                                                                            end;
                                                                                            false -> xa_o2_mlin_loop(
                                                                                                xa_o2_mlin_push_nontail(Args, Active, Shad, Canread, Rem),
                                                                                                Fname,
                                                                                                Arity,
                                                                                                K,
                                                                                                Funs,
                                                                                                HasReuse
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
                    end
                end
            end
    end.

%% Verifies whether parameter `k` of a function satisfies FBIP HAMT map linear ownership across its body.
xa_o2_check_mlin_body(Fname, Arity, K, Pname, Params, Body, Funs) ->
    Shad0 = xa_sym_set_add_list(Params, nil),
    xa_o2_mlin_loop(
        xa_o2_mlin_push_seq(Body, true, Pname, Shad0, true, nil),
        Fname,
        Arity,
        K,
        Funs,
        nil
    ).

%% Computes initial per-parameter FBIP HAMT map candidate flags for unmutated, uncaptured parameters.
xa_o2_mlin_init_flags(Fname, Arity, Params, Idx, Allparams, Body, Mset, Cset, Has1, Funs, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true ->
            case al_truthy(Has1) of
                true -> al_cons(true, lists:reverse(Acc));
                false -> nil
            end;
        false ->
            Pn = al_str(al_car(Params)),
            Ok = case al_null(xa_sb_has_p(Pn, Mset)) of
                true ->
                    case al_null(xa_sb_has_p(Pn, Cset)) of
                        true ->
                            xa_o2_check_mlin_body(Fname, Arity, Idx, Pn, Allparams, Body, Funs);
                        false -> nil
                    end;
                false -> nil
            end,
            Flg = case al_truthy(Ok) of
                true -> 1;
                false -> 0
            end,
            Nh = case al_truthy(Ok) of
                true -> true;
                false -> Has1
            end,
            xa_o2_mlin_init_flags(
                Fname,
                Arity,
                al_cdr(Params),
                (Idx + 1),
                Allparams,
                Body,
                Mset,
                Cset,
                Nh,
                Funs,
                al_cons(Flg, Acc)
            )
    end.

%% Intersects an external call site's fresh-map proofs against a callee's HAMT map FBIP parameter flags.
xa_o2_mlin_merge_ext(Args, Flags, Shad, Mod, Acc) ->
    case (Flags =:= nil orelse Flags =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Flg = al_car(Flags),
            case (Flg =:= 0) of
                true -> xa_o2_mlin_merge_ext(al_cdr(Args), al_cdr(Flags), Shad, Mod, al_cons(0, Acc));
                false -> case al_truthy(xa_o2_fresh_map_p(al_car(Args), Shad, Mod)) of
                    true -> xa_o2_mlin_merge_ext(al_cdr(Args), al_cdr(Flags), Shad, Mod, al_cons(1, Acc));
                    false -> xa_o2_mlin_merge_ext(al_cdr(Args), al_cdr(Flags), Shad, Mod, al_cons(0, Acc))
                end
            end
    end.

%% Intersects self-call arguments against HAMT map FBIP flags, accepting fresh maps or unshadowed
%% parameter pass-through/`map-put`/`put` updates.
xa_o2_mlin_merge_self(Args, Params, Flags, Shad, Lshad, Mod, Acc) ->
    case (Flags =:= nil orelse Flags =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Flg = al_car(Flags),
            A0 = al_car(Args),
            Pn = al_str(al_car(Params)),
            case (Flg =:= 0) of
                true -> xa_o2_mlin_merge_self(
                    al_cdr(Args),
                    al_cdr(Params),
                    al_cdr(Flags),
                    Shad,
                    Lshad,
                    Mod,
                    al_cons(0, Acc)
                );
                false -> case (al_truthy(xa_o2_fresh_map_p(A0, Shad, Mod)) orelse
                    (al_null(xa_sb_has_p(Pn, Lshad)) andalso
                        (not al_null(xa_o2_mlin_self_arg_k(A0, Pn, Shad, xa_cmod_xcmfuns(Mod)))))) of
                    true -> xa_o2_mlin_merge_self(
                        al_cdr(Args),
                        al_cdr(Params),
                        al_cdr(Flags),
                        Shad,
                        Lshad,
                        Mod,
                        al_cons(1, Acc)
                    );
                    false -> xa_o2_mlin_merge_self(
                        al_cdr(Args),
                        al_cdr(Params),
                        al_cdr(Flags),
                        Shad,
                        Lshad,
                        Mod,
                        al_cons(0, Acc)
                    )
                end
            end
    end.

%% Records a direct call site against the HAMT map FBIP table, marking escape on arity mismatch and
%% validating both external and self-calls.
xa_o2_mlin_record_call(Hname, Args, Curfn, Shad, Lshad, Mod, Tbl) ->
    Hit = xa_sb_get(Hname, Tbl),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> Tbl;
        false ->
            Ent = al_cdr(Hit),
            case (al_nth(1, Ent) =:= 1) of
                true -> Tbl;
                false ->
                    Frec = al_cdr(xa_sb_get(Hname, xa_cmod_xcmfuns(Mod))),
                    case (not (xa_list_len(Args) =:= al_nth(1, Frec))) of
                        true -> xa_fp_mark_escape(Hname, Tbl);
                        false -> case (Hname =:= Curfn) of
                            true -> Nflags = xa_o2_mlin_merge_self(Args, al_nth(2, Frec), al_nth(2, Ent), Shad, Lshad, Mod, nil),
                            xa_sb_put(Hname, [al_nth(0, Ent), 0, Nflags], Tbl);
                            false -> Nflags_1 = xa_o2_mlin_merge_ext(Args, al_nth(2, Ent), Shad, Mod, nil),
                            xa_sb_put(Hname, [1, 0, Nflags_1], Tbl)
                        end
                    end
            end
    end.

%% Explicit-stack call-site and escape scanner verifying all callers pass fresh or linear maps to HAMT map FBIP callees.
xa_o2_mlin_scan_loop(Stk, Curfn, Mod, Tbl) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Tbl;
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_nth(0, Top),
            Shad = al_nth(1, Top),
            Lshad = al_nth(2, Top),
            case is_atom(Expr) of
                true -> Nm = al_str(Expr),
                case al_null(xa_sb_has_p(Nm, Shad)) of
                    true -> xa_o2_mlin_scan_loop(Rem, Curfn, Mod, xa_fp_mark_escape(Nm, Tbl));
                    false -> xa_o2_mlin_scan_loop(Rem, Curfn, Mod, Tbl)
                end;
                false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                    true -> xa_o2_mlin_scan_loop(Rem, Curfn, Mod, Tbl);
                    false -> Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> xa_o2_mlin_scan_loop(xa_o2_rlin_push3(Expr, Shad, Lshad, Rem), Curfn, Mod, Tbl);
                        false ->
                            Hn = al_str(Hd),
                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                true -> xa_o2_mlin_scan_loop(Rem, Curfn, Mod, Tbl);
                                false -> case (Hn =:= "case") of
                                    true -> xa_o2_mlin_scan_loop(
                                        al_cons([al_car(Args), Shad, Lshad], xa_o2_rlin_push_case3(al_cdr(Args), Shad, Lshad, Rem)),
                                        Curfn,
                                        Mod,
                                        Tbl
                                    );
                                    false -> case (Hn =:= "let") of
                                        true -> Bnds = al_car(Args),
                                        S1 = xa_o2_rlin_push_rhss3(Bnds, Shad, Lshad, Rem),
                                        Bnames = xa_o2_let_bnd_names(Bnds, nil),
                                        Nshad = xa_sym_set_add_list(Bnames, Shad),
                                        Nlshad = xa_sym_set_add_list(Bnames, Lshad),
                                        xa_o2_mlin_scan_loop(xa_o2_rlin_push3(al_cdr(Args), Nshad, Nlshad, S1), Curfn, Mod, Tbl);
                                        false -> case (Hn =:= "let*") of
                                            true -> Res = xa_o2_rlin_scan_letstar(al_car(Args), Shad, Lshad, Rem),
                                            xa_o2_mlin_scan_loop(
                                                xa_o2_rlin_push3(al_cdr(Args), al_nth(0, Res), al_nth(1, Res), al_nth(2, Res)),
                                                Curfn,
                                                Mod,
                                                Tbl
                                            );
                                            false -> case (Hn =:= "mv-let") of
                                                true -> S1_1 = al_cons([al_nth(1, Args), Shad, Lshad], Rem),
                                                Nshad_1 = xa_sym_set_add_list(al_car(Args), Shad),
                                                Nlshad_1 = xa_sym_set_add_list(al_car(Args), Lshad),
                                                xa_o2_mlin_scan_loop(
                                                    xa_o2_rlin_push3(al_cdr(al_cdr(Args)), Nshad_1, Nlshad_1, S1_1),
                                                    Curfn,
                                                    Mod,
                                                    Tbl
                                                );
                                                false -> case (Hn =:= "lambda") of
                                                    true -> Nshad_2 = xa_sym_set_add_list(al_car(Args), Shad),
                                                    Nlshad_2 = xa_sym_set_add_list(al_car(Args), Lshad),
                                                    xa_o2_mlin_scan_loop(xa_o2_rlin_push3(al_cdr(Args), Nshad_2, Nlshad_2, Rem), Curfn, Mod, Tbl);
                                                    false -> case (Hn =:= "cond") of
                                                        true -> xa_o2_mlin_scan_loop(xa_o2_rlin_push_cond3(Args, Shad, Lshad, Rem), Curfn, Mod, Tbl);
                                                        false -> case (Hn =:= "__xa_setq") of
                                                            true -> xa_o2_mlin_scan_loop(al_cons([al_nth(1, Args), Shad, Lshad], Rem), Curfn, Mod, Tbl);
                                                            false -> Tbl2 = case al_null(xa_sb_has_p(Hn, Shad)) of
                                                                true -> xa_o2_mlin_record_call(Hn, Args, Curfn, Shad, Lshad, Mod, Tbl);
                                                                false -> Tbl
                                                            end,
                                                            xa_o2_mlin_scan_loop(xa_o2_rlin_push3(Args, Shad, Lshad, Rem), Curfn, Mod, Tbl2)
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

%% Scans every function body in the module to validate callers of HAMT map FBIP candidates.
xa_o2_mlin_scan_defuns(Names, Mod, Tbl) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Tbl;
        false ->
            Fn = al_car(Names),
            Frec = al_cdr(xa_sb_get(Fn, xa_cmod_xcmfuns(Mod))),
            Body = al_nth(3, Frec),
            case al_null(xa_o2_body_mentions_tbl_loop(Body, Tbl)) of
                true -> xa_o2_mlin_scan_defuns(al_cdr(Names), Mod, Tbl);
                false ->
                    Shad0 = xa_sym_set_add_list(al_nth(2, Frec), nil),
                    Stk0 = xa_o2_rlin_push3(Body, Shad0, nil, nil),
                    Tbl2 = xa_o2_mlin_scan_loop(Stk0, Fn, Mod, Tbl),
                    xa_o2_mlin_scan_defuns(al_cdr(Names), Mod, Tbl2)
            end
    end.

%% Extracts proven HAMT map linear-ownership parameter lists for called, non-escaped functions.
xa_o2_mlin_finalize(Names, Funs, Rawtbl, Out) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Out;
        false ->
            Fn = al_car(Names),
            Hit = xa_sb_get(Fn, Rawtbl),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_o2_mlin_finalize(al_cdr(Names), Funs, Rawtbl, Out);
                false ->
                    Ent = al_cdr(Hit),
                    case ((al_nth(0, Ent) =:= 1) andalso (al_nth(1, Ent) =:= 0)) of
                        true ->
                            Params = al_nth(2, al_cdr(xa_sb_get(Fn, Funs))),
                            Pnames = xa_o2_lin_collect_names(Params, al_nth(2, Ent), nil),
                            case (Pnames =:= nil orelse Pnames =:= []) of
                                true -> xa_o2_mlin_finalize(al_cdr(Names), Funs, Rawtbl, Out);
                                false -> xa_o2_mlin_finalize(al_cdr(Names), Funs, Rawtbl, xa_sb_put(Fn, Pnames, Out))
                            end;
                        false -> xa_o2_mlin_finalize(al_cdr(Names), Funs, Rawtbl, Out)
                    end
            end
    end.

%% Disables FBIP in-place `reverse` analysis module-wide if any user function shadows `cons`, `reverse`,
%% `null`, `pairp`, `list`, or `values`.
xa_o2_rlin_ops_shadowed_p(Funs) ->
    ((not al_null(xa_sb_get("cons", Funs))) orelse
        (not al_null(xa_sb_get("reverse", Funs))) orelse
        (not al_null(xa_sb_get("null", Funs))) orelse
        (not al_null(xa_sb_get("pairp", Funs))) orelse
        (not al_null(xa_sb_get("list", Funs))) orelse
        (not al_null(xa_sb_get("values", Funs)))).

%% Pushes a sequence onto the FBIP `rlin` stack, passing `tail` only to the last expression.
xa_o2_rlin_push_seq(Xs, Tail, Active, Shad, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case al_null(al_cdr(Xs)) of
            true -> al_cons([al_car(Xs), Tail, Active, Shad], Stk);
            false -> xa_o2_rlin_push_seq(al_cdr(Xs), Tail, Active, Shad, al_cons([al_car(Xs), nil, Active, Shad], Stk))
        end
    end.

%% Pushes non-tail expressions onto the FBIP `rlin` stack.
xa_o2_rlin_push_nontail(Xs, Active, Shad, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> xa_o2_rlin_push_nontail(al_cdr(Xs), Active, Shad, al_cons([al_car(Xs), nil, Active, Shad], Stk))
    end.

%% Collects all arguments of a self-TCO call except the accumulator at parameter index `k`.
xa_o2_rlin_other_args(Args, Idx, K, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false -> case (Idx =:= K) of
            true -> xa_o2_rlin_other_args(al_cdr(Args), (Idx + 1), K, Acc);
            false -> xa_o2_rlin_other_args(al_cdr(Args), (Idx + 1), K, al_cons(al_car(Args), Acc))
        end
    end.

%% Validates and pushes `cond` tests (non-tail) and clause bodies onto the FBIP `rlin` stack.
xa_o2_rlin_push_cond(Cls, Tail, Active, Shad, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, Stk);
        false ->
            Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> nil;
                false ->
                    S1 = case al_pairp(al_cdr(Cl)) of
                        true -> xa_o2_rlin_push_seq(al_cdr(Cl), Tail, Active, Shad, Stk);
                        false -> Stk
                    end,
                    xa_o2_rlin_push_cond(al_cdr(Cls), Tail, Active, Shad, al_cons([al_car(Cl), nil, Active, Shad], S1))
            end
    end.

%% Validates and pushes `case` clause bodies onto the FBIP `rlin` stack.
xa_o2_rlin_push_case(Cls, Tail, Active, Shad, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, Stk);
        false ->
            Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> nil;
                false ->
                    xa_o2_rlin_push_case(
                        al_cdr(Cls),
                        Tail,
                        Active,
                        Shad,
                        xa_o2_rlin_push_seq(al_cdr(Cl), Tail, Active, Shad, Stk)
                    )
            end
    end.

%% Sequentially queues `let*` RHSs and tracks shadowing of the active FBIP `rlin` accumulator.
xa_o2_rlin_letstar_step(Bnds, Lbody, Tail, Active, Shad, Rem) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> al_cons(true, xa_o2_rlin_push_seq(Lbody, Tail, Active, Shad, Rem));
        false ->
            B0 = al_car(Bnds),
            case (al_null((is_list(B0) andalso B0 =/= [])) orelse
                al_null(is_atom(al_car(B0))) orelse
                al_null(al_pairp(al_cdr(B0)))) of
                true -> nil;
                false ->
                    V0 = al_str(al_car(B0)),
                    Nact = case (al_truthy(Active) andalso (V0 =:= Active)) of
                        true -> nil;
                        false -> Active
                    end,
                    Nshad = xa_avl_put(V0, true, Shad),
                    xa_o2_rlin_letstar_step(
                        al_cdr(Bnds),
                        Lbody,
                        Tail,
                        Nact,
                        Nshad,
                        al_cons([al_nth(1, B0), nil, Active, Shad], Rem)
                    )
            end
    end.

%% Recognizes `(reverse active)` in tail position for in-place destructive list reversal.
xa_o2_rlin_rev_of_p(Expr, Active, Shad) ->
    case (is_list(Expr) andalso Expr =/= []) of
        true ->
            case is_atom(al_car(Expr)) of
                true ->
                    case (al_str(al_car(Expr)) =:= "reverse") of
                        true ->
                            case al_null(xa_sb_has_p("reverse", Shad)) of
                                true ->
                                    case (xa_list_len(al_cdr(Expr)) =:= 1) of
                                        true ->
                                            xa_o2_is_var_p(al_nth(1, Expr), Active);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Splits a tail `(values ...)` arg list to verify `(reverse active)` occurs at most once alongside
%% non-aliasing siblings.
xa_o2_rlin_values_split(Args, Active, Shad, Revseen, Others) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(Revseen, lists:reverse(Others));
        false ->
            A = al_car(Args),
            case ((Revseen =:= nil orelse Revseen =:= []) andalso
                al_truthy(xa_o2_rlin_rev_of_p(A, Active, Shad))) of
                true -> xa_o2_rlin_values_split(al_cdr(Args), Active, Shad, true, Others);
                false -> xa_o2_rlin_values_split(al_cdr(Args), Active, Shad, Revseen, al_cons(A, Others))
            end
    end.

%% Whitelist of non-escaping predicates (`null`, `pairp`) permitted on an active `rlin` accumulator.
xa_o2_rlin_safe_pred_p(Hn, Args, Active, Shad) ->
    case al_null(xa_sb_has_p(Hn, Shad)) of
        true ->
            case (xa_list_len(Args) =:= 1) of
                true ->
                    case ((Hn =:= "null") orelse (Hn =:= "pairp")) of
                        true ->
                            xa_o2_is_var_p(al_car(Args), Active);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Explicit-stack FBIP `rlin` verifier proving an accumulator is only extended via `cons`, never escapes,
%% and ends in tail `reverse`.
xa_o2_rlin_loop(Stk, Fname, Arity, K, HasRev) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> HasRev;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_nth(0, It),
            Tail = al_nth(1, It),
            Active = al_nth(2, It),
            Shad = al_nth(3, It),
            case (Active =:= nil orelse Active =:= []) of
                true -> xa_o2_rlin_loop(Rem, Fname, Arity, K, HasRev);
                false -> case is_atom(Expr) of
                    true -> case (al_str(Expr) =:= Active) of
                        true -> nil;
                        false -> xa_o2_rlin_loop(Rem, Fname, Arity, K, HasRev)
                    end;
                    false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                        true -> xa_o2_rlin_loop(Rem, Fname, Arity, K, HasRev);
                        false -> Hd = al_car(Expr),
                        Args = al_cdr(Expr),
                        case al_null(is_atom(Hd)) of
                            true -> xa_o2_rlin_loop(xa_o2_rlin_push_nontail(Expr, Active, Shad, Rem), Fname, Arity, K, HasRev);
                            false ->
                                Hn = al_str(Hd),
                                case (Hn =:= Active) of
                                    true -> nil;
                                    false -> case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                        true -> xa_o2_rlin_loop(Rem, Fname, Arity, K, HasRev);
                                        false -> case (Hn =:= "with-arena") of
                                            true -> case al_truthy(xa_exprs_use_var_p(Args, Active)) of
                                                true -> nil;
                                                false -> xa_o2_rlin_loop(Rem, Fname, Arity, K, HasRev)
                                            end;
                                            false -> case (Hn =:= "__xa_uniq") of
                                                true -> xa_o2_rlin_loop(
                                                    case al_pairp(al_cdr(Args)) of
                                                        true -> al_cons([al_nth(1, Args), Tail, Active, Shad], Rem);
                                                        false -> Rem
                                                    end,
                                                    Fname,
                                                    Arity,
                                                    K,
                                                    HasRev
                                                );
                                                false -> case (Hn =:= "if") of
                                                    true -> Argc = xa_list_len(Args),
                                                    case (Argc =:= 2) of
                                                        true -> S1 = al_cons([al_nth(1, Args), Tail, Active, Shad], Rem),
                                                        xa_o2_rlin_loop(al_cons([al_car(Args), nil, Active, Shad], S1), Fname, Arity, K, HasRev);
                                                        false -> case (Argc =:= 3) of
                                                            true -> S1_1 = al_cons([al_nth(2, Args), Tail, Active, Shad], Rem),
                                                            S2 = al_cons([al_nth(1, Args), Tail, Active, Shad], S1_1),
                                                            xa_o2_rlin_loop(al_cons([al_car(Args), nil, Active, Shad], S2), Fname, Arity, K, HasRev);
                                                            false -> nil
                                                        end
                                                    end;
                                                    false -> case (Hn =:= "progn") of
                                                        true -> xa_o2_rlin_loop(xa_o2_rlin_push_seq(Args, Tail, Active, Shad, Rem), Fname, Arity, K, HasRev);
                                                        false -> case (Hn =:= "cond") of
                                                            true -> Cr = xa_o2_rlin_push_cond(Args, Tail, Active, Shad, Rem),
                                                            case (Cr =:= nil orelse Cr =:= []) of
                                                                true -> nil;
                                                                false -> xa_o2_rlin_loop(al_cdr(Cr), Fname, Arity, K, HasRev)
                                                            end;
                                                            false -> case (Hn =:= "case") of
                                                                true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                                    true -> nil;
                                                                    false ->
                                                                        Cr_1 = xa_o2_rlin_push_case(
                                                                            al_cdr(Args),
                                                                            Tail,
                                                                            Active,
                                                                            Shad,
                                                                            al_cons([al_car(Args), nil, Active, Shad], Rem)
                                                                        ),
                                                                        case (Cr_1 =:= nil orelse Cr_1 =:= []) of
                                                                            true -> nil;
                                                                            false -> xa_o2_rlin_loop(al_cdr(Cr_1), Fname, Arity, K, HasRev)
                                                                        end
                                                                end;
                                                                false -> case (Hn =:= "let") of
                                                                    true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                                        al_null(al_pairp(al_cdr(Args))) orelse
                                                                        al_null(xa_o2_vlin_let_bnds_ok_p(al_car(Args)))) of
                                                                        true -> nil;
                                                                        false ->
                                                                            Bnds = al_car(Args),
                                                                            Bnames = xa_o2_let_bnd_names(Bnds, nil),
                                                                            Nact = case al_truthy(xa_euv_sym_in_list_p(Bnames, Active)) of
                                                                                true -> nil;
                                                                                false -> Active
                                                                            end,
                                                                            Nshad = xa_sym_set_add_list(Bnames, Shad),
                                                                            S1_2 = xa_o2_rlin_push_seq(al_cdr(Args), Tail, Nact, Nshad, Rem),
                                                                            xa_o2_rlin_loop(
                                                                                xa_o2_rlin_push_nontail(xa_o2_collect_rhss(Bnds, nil), Active, Shad, S1_2),
                                                                                Fname,
                                                                                Arity,
                                                                                K,
                                                                                HasRev
                                                                            )
                                                                    end;
                                                                    false -> case (Hn =:= "let*") of
                                                                        true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                                            true -> nil;
                                                                            false ->
                                                                                Lr = xa_o2_rlin_letstar_step(al_car(Args), al_cdr(Args), Tail, Active, Shad, Rem),
                                                                                case (Lr =:= nil orelse Lr =:= []) of
                                                                                    true -> nil;
                                                                                    false -> xa_o2_rlin_loop(al_cdr(Lr), Fname, Arity, K, HasRev)
                                                                                end
                                                                        end;
                                                                        false -> case (Hn =:= "mv-let") of
                                                                            true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                                                al_null(al_pairp(al_cdr(Args))) orelse
                                                                                al_null(al_pairp(al_cdr(al_cdr(Args)))) orelse
                                                                                al_null(xa_o2_sc_all_syms_p(al_car(Args)))) of
                                                                                true -> nil;
                                                                                false ->
                                                                                    Vars = al_car(Args),
                                                                                    Nact_1 = case al_truthy(xa_euv_sym_in_list_p(Vars, Active)) of
                                                                                        true -> nil;
                                                                                        false -> Active
                                                                                    end,
                                                                                    Nshad_1 = xa_sym_set_add_list(Vars, Shad),
                                                                                    S1_3 = xa_o2_rlin_push_seq(al_cdr(al_cdr(Args)), Tail, Nact_1, Nshad_1, Rem),
                                                                                    xa_o2_rlin_loop(al_cons([al_nth(1, Args), nil, Active, Shad], S1_3), Fname, Arity, K, HasRev)
                                                                            end;
                                                                            false -> case (Hn =:= "lambda") of
                                                                                true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(xa_o2_sc_all_syms_p(al_car(Args)))) of
                                                                                    true -> nil;
                                                                                    false -> case ((not al_truthy(xa_euv_sym_in_list_p(al_car(Args), Active))) andalso
                                                                                        al_truthy(xa_exprs_use_var_p(al_cdr(Args), Active))) of
                                                                                        true -> nil;
                                                                                        false -> xa_o2_rlin_loop(Rem, Fname, Arity, K, HasRev)
                                                                                    end
                                                                                end;
                                                                                false -> case (Hn =:= "__xa_setq") of
                                                                                    true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                                                        al_null(is_atom(al_car(Args))) orelse
                                                                                        al_null(al_pairp(al_cdr(Args)))) of
                                                                                        true -> nil;
                                                                                        false -> case (al_str(al_car(Args)) =:= Active) of
                                                                                            true -> nil;
                                                                                            false -> xa_o2_rlin_loop(al_cons([al_nth(1, Args), nil, Active, Shad], Rem), Fname, Arity, K, HasRev)
                                                                                        end
                                                                                    end;
                                                                                    false -> case (Hn =:= "__xa_while") of
                                                                                        true -> case al_truthy(xa_exprs_use_var_p(Args, Active)) of
                                                                                            true -> nil;
                                                                                            false -> xa_o2_rlin_loop(Rem, Fname, Arity, K, HasRev)
                                                                                        end;
                                                                                        false -> case al_truthy(xa_o2_rlin_safe_pred_p(Hn, Args, Active, Shad)) of
                                                                                            true -> xa_o2_rlin_loop(Rem, Fname, Arity, K, HasRev);
                                                                                            false -> case al_truthy(xa_o2_rlin_rev_of_p(Expr, Active, Shad)) of
                                                                                                true -> case (Tail =:= nil orelse Tail =:= []) of
                                                                                                    true -> nil;
                                                                                                    false -> xa_o2_rlin_loop(Rem, Fname, Arity, K, true)
                                                                                                end;
                                                                                                false -> case ((Hn =:= "values") andalso al_truthy(Tail) andalso al_null(xa_sb_has_p("values", Shad))) of
                                                                                                    true -> Vr = xa_o2_rlin_values_split(Args, Active, Shad, nil, nil),
                                                                                                    case al_truthy(al_car(Vr)) of
                                                                                                        true ->
                                                                                                            case al_truthy(xa_exprs_use_var_p(al_cdr(Vr), Active)) of
                                                                                                                true -> nil;
                                                                                                                false -> xa_o2_rlin_loop(xa_o2_rlin_push_nontail(al_cdr(Vr), Active, Shad, Rem), Fname, Arity, K, true)
                                                                                                            end;
                                                                                                        false -> xa_o2_rlin_loop(xa_o2_rlin_push_nontail(Args, Active, Shad, Rem), Fname, Arity, K, HasRev)
                                                                                                    end;
                                                                                                    false -> case ((Hn =:= Fname) andalso al_null(xa_sb_has_p(Hn, Shad))) of
                                                                                                        true -> case ((Tail =:= nil orelse Tail =:= []) orelse (not (xa_list_len(Args) =:= Arity))) of
                                                                                                            true -> nil;
                                                                                                            false ->
                                                                                                                Chk = xa_o2_rlin_self_checks(al_nth(K, Args), xa_o2_rlin_other_args(Args, 0, K, nil), Active, Shad),
                                                                                                                case (Chk =:= bad) of
                                                                                                                    true -> nil;
                                                                                                                    false -> xa_o2_rlin_loop(xa_o2_rlin_push_nontail(Chk, Active, Shad, Rem), Fname, Arity, K, HasRev)
                                                                                                                end
                                                                                                        end;
                                                                                                        false -> xa_o2_rlin_loop(xa_o2_rlin_push_nontail(Args, Active, Shad, Rem), Fname, Arity, K, HasRev)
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

%% Verifies whether parameter `k` qualifies for FBIP in-place `reverse` across its function body.
xa_o2_check_rlin_body(Fname, Arity, K, Pname, Params, Body) ->
    Shad0 = xa_sym_set_add_list(Params, nil),
    xa_o2_rlin_loop(xa_o2_rlin_push_seq(Body, true, Pname, Shad0, nil), Fname, Arity, K, nil).

%% Counts occurrences of a parameter name to reject duplicate parameter names in `rlin` candidates.
xa_o2_rlin_count_sym(Pn, Params, Cnt) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Cnt;
        false -> case (al_str(al_car(Params)) =:= Pn) of
            true -> xa_o2_rlin_count_sym(Pn, al_cdr(Params), (Cnt + 1));
            false -> xa_o2_rlin_count_sym(Pn, al_cdr(Params), Cnt)
        end
    end.

%% Computes initial per-parameter `rlin` candidate flags for unique, unmutated, uncaptured parameters.
xa_o2_rlin_init_flags(Fname, Arity, Params, Idx, Allparams, Body, Mset, Cset, Has1, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true ->
            case al_truthy(Has1) of
                true -> al_cons(true, lists:reverse(Acc));
                false -> nil
            end;
        false ->
            Pn = al_str(al_car(Params)),
            Ok = case (not (Pn =:= "nil")) of
                true ->
                    case (not (Pn =:= "t")) of
                        true ->
                            case al_null(xa_sb_has_p(Pn, Mset)) of
                                true ->
                                    case al_null(xa_sb_has_p(Pn, Cset)) of
                                        true ->
                                            case (xa_o2_rlin_count_sym(Pn, Allparams, 0) =:= 1) of
                                                true ->
                                                    xa_o2_check_rlin_body(Fname, Arity, Idx, Pn, Allparams, Body);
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
            Flg = case al_truthy(Ok) of
                true -> 1;
                false -> 0
            end,
            Nh = case al_truthy(Ok) of
                true -> true;
                false -> Has1
            end,
            xa_o2_rlin_init_flags(
                Fname,
                Arity,
                al_cdr(Params),
                (Idx + 1),
                Allparams,
                Body,
                Mset,
                Cset,
                Nh,
                al_cons(Flg, Acc)
            )
    end.

%% Pushes expressions paired with `(shad lshad)` onto the `rlin` call-site scanner stack.
xa_o2_rlin_push3(Xs, Shad, Lshad, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> xa_o2_rlin_push3(al_cdr(Xs), Shad, Lshad, al_cons([al_car(Xs), Shad, Lshad], Stk))
    end.

%% Pushes `let` initializer RHSs paired with `(shad lshad)` onto the `rlin` call-site scanner stack.
xa_o2_rlin_push_rhss3(Bnds, Shad, Lshad, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> Stk;
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> xa_o2_rlin_push_rhss3(al_cdr(Bnds), Shad, Lshad, al_cons([al_nth(1, B), Shad, Lshad], Stk));
                false -> xa_o2_rlin_push_rhss3(al_cdr(Bnds), Shad, Lshad, Stk)
            end
    end.

%% Pushes all `cond` clause expressions paired with `(shad lshad)` onto the `rlin` call-site scanner stack.
xa_o2_rlin_push_cond3(Cls, Shad, Lshad, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true -> xa_o2_rlin_push_cond3(al_cdr(Cls), Shad, Lshad, xa_o2_rlin_push3(Cl, Shad, Lshad, Stk));
                false -> xa_o2_rlin_push_cond3(al_cdr(Cls), Shad, Lshad, Stk)
            end
    end.

%% Pushes all `case` clause bodies paired with `(shad lshad)` onto the `rlin` call-site scanner stack.
xa_o2_rlin_push_case3(Cls, Shad, Lshad, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true -> xa_o2_rlin_push_case3(al_cdr(Cls), Shad, Lshad, xa_o2_rlin_push3(al_cdr(Cl), Shad, Lshad, Stk));
                false -> xa_o2_rlin_push_case3(al_cdr(Cls), Shad, Lshad, Stk)
            end
    end.

%% Queues `let*` RHSs while extending both `shad` and local-shadow `lshad` for `rlin` call-site scanning.
xa_o2_rlin_scan_letstar(Bnds, Shad, Lshad, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> [Shad, Lshad, Stk];
        false ->
            B = al_car(Bnds),
            case (al_null((is_list(B) andalso B =/= [])) orelse al_null(al_pairp(al_cdr(B)))) of
                true -> xa_o2_rlin_scan_letstar(al_cdr(Bnds), Shad, Lshad, Stk);
                false ->
                    S1 = al_cons([al_nth(1, B), Shad, Lshad], Stk),
                    Vn = al_str(xa_mac_bnd_var(B)),
                    xa_o2_rlin_scan_letstar(al_cdr(Bnds), xa_avl_put(Vn, true, Shad), xa_avl_put(Vn, true, Lshad), S1)
            end
    end.

%% Tests whether a self-call passes accumulator `pn` directly, via `(cons _ pn)` or through a join of those
%% (xa-o2-join-arg-walk).
xa_o2_rlin_self_pass_p(Arg, Pn, Shad) ->
    (not al_null(xa_o2_join_arg_walk([al_cons(Arg, Shad)], r, Pn, none, nil, nil))).

%% Expressions of an `rlin` self-call that may not mention the accumulator `active` (the other arguments and the
%% accumulator argument's join checks), or `'bad` when the accumulator argument has another shape or one mentions it.
xa_o2_rlin_self_checks(Ak, Others, Active, Shad) ->
    Jr = xa_o2_join_arg_walk([al_cons(Ak, Shad)], r, Active, none, nil, nil),
    case (Jr =:= nil orelse Jr =:= []) of
        true -> bad;
        false ->
            Chk = xa_append_fast(al_cdr(Jr), Others),
            case al_truthy(xa_exprs_use_var_p(Chk, Active)) of
                true -> bad;
                false -> Chk
            end
    end.

%% Intersects self-call arguments against `rlin` flags, accepting fresh spines or unshadowed `pn`/`(cons _
%% pn)` pass-through.
xa_o2_rlin_merge_self(Args, Params, Flags, Shad, Lshad, Mod, Acc) ->
    case (Flags =:= nil orelse Flags =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Flg = al_car(Flags),
            A0 = al_car(Args),
            Pn = al_str(al_car(Params)),
            case (Flg =:= 0) of
                true -> xa_o2_rlin_merge_self(
                    al_cdr(Args),
                    al_cdr(Params),
                    al_cdr(Flags),
                    Shad,
                    Lshad,
                    Mod,
                    al_cons(0, Acc)
                );
                false -> case (al_truthy(xa_o2_fresh_spine_p(A0, Shad, Mod)) orelse
                    (al_null(xa_sb_has_p(Pn, Lshad)) andalso al_truthy(xa_o2_rlin_self_pass_p(A0, Pn, Shad)))) of
                    true -> xa_o2_rlin_merge_self(
                        al_cdr(Args),
                        al_cdr(Params),
                        al_cdr(Flags),
                        Shad,
                        Lshad,
                        Mod,
                        al_cons(1, Acc)
                    );
                    false -> xa_o2_rlin_merge_self(
                        al_cdr(Args),
                        al_cdr(Params),
                        al_cdr(Flags),
                        Shad,
                        Lshad,
                        Mod,
                        al_cons(0, Acc)
                    )
                end
            end
    end.

%% Records a direct call site against the `rlin` table, verifying fresh spines on external calls and
%% pass-through on self-calls.
xa_o2_rlin_record_call(Hname, Args, Curfn, Shad, Lshad, Mod, Tbl) ->
    Hit = xa_sb_get(Hname, Tbl),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> Tbl;
        false ->
            Ent = al_cdr(Hit),
            case (al_nth(1, Ent) =:= 1) of
                true -> Tbl;
                false ->
                    Frec = al_cdr(xa_sb_get(Hname, xa_cmod_xcmfuns(Mod))),
                    case (not (xa_list_len(Args) =:= al_nth(1, Frec))) of
                        true -> xa_fp_mark_escape(Hname, Tbl);
                        false -> case (Hname =:= Curfn) of
                            true -> Nflags = xa_o2_rlin_merge_self(Args, al_nth(2, Frec), al_nth(2, Ent), Shad, Lshad, Mod, nil),
                            xa_sb_put(Hname, [al_nth(0, Ent), 0, Nflags], Tbl);
                            false -> Nflags_1 = xa_o2_lin_merge_ext(Args, al_nth(2, Ent), Shad, Mod, nil),
                            xa_sb_put(Hname, [1, 0, Nflags_1], Tbl)
                        end
                    end
            end
    end.

%% Explicit-stack call-site and escape scanner verifying all callers supply freshly owned spines to `rlin` callees.
xa_o2_rlin_scan_loop(Stk, Curfn, Mod, Tbl) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Tbl;
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_nth(0, Top),
            Shad = al_nth(1, Top),
            Lshad = al_nth(2, Top),
            case is_atom(Expr) of
                true -> Nm = al_str(Expr),
                case al_null(xa_sb_has_p(Nm, Shad)) of
                    true -> xa_o2_rlin_scan_loop(Rem, Curfn, Mod, xa_fp_mark_escape(Nm, Tbl));
                    false -> xa_o2_rlin_scan_loop(Rem, Curfn, Mod, Tbl)
                end;
                false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                    true -> xa_o2_rlin_scan_loop(Rem, Curfn, Mod, Tbl);
                    false -> Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> xa_o2_rlin_scan_loop(xa_o2_rlin_push3(Expr, Shad, Lshad, Rem), Curfn, Mod, Tbl);
                        false ->
                            Hn = al_str(Hd),
                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                true -> xa_o2_rlin_scan_loop(Rem, Curfn, Mod, Tbl);
                                false -> case (Hn =:= "case") of
                                    true -> xa_o2_rlin_scan_loop(
                                        al_cons([al_car(Args), Shad, Lshad], xa_o2_rlin_push_case3(al_cdr(Args), Shad, Lshad, Rem)),
                                        Curfn,
                                        Mod,
                                        Tbl
                                    );
                                    false -> case (Hn =:= "let") of
                                        true -> Bnds = al_car(Args),
                                        S1 = xa_o2_rlin_push_rhss3(Bnds, Shad, Lshad, Rem),
                                        Bnames = xa_o2_let_bnd_names(Bnds, nil),
                                        Nshad = xa_sym_set_add_list(Bnames, Shad),
                                        Nlshad = xa_sym_set_add_list(Bnames, Lshad),
                                        xa_o2_rlin_scan_loop(xa_o2_rlin_push3(al_cdr(Args), Nshad, Nlshad, S1), Curfn, Mod, Tbl);
                                        false -> case (Hn =:= "let*") of
                                            true -> Res = xa_o2_rlin_scan_letstar(al_car(Args), Shad, Lshad, Rem),
                                            xa_o2_rlin_scan_loop(
                                                xa_o2_rlin_push3(al_cdr(Args), al_nth(0, Res), al_nth(1, Res), al_nth(2, Res)),
                                                Curfn,
                                                Mod,
                                                Tbl
                                            );
                                            false -> case (Hn =:= "mv-let") of
                                                true -> S1_1 = al_cons([al_nth(1, Args), Shad, Lshad], Rem),
                                                Nshad_1 = xa_sym_set_add_list(al_car(Args), Shad),
                                                Nlshad_1 = xa_sym_set_add_list(al_car(Args), Lshad),
                                                xa_o2_rlin_scan_loop(
                                                    xa_o2_rlin_push3(al_cdr(al_cdr(Args)), Nshad_1, Nlshad_1, S1_1),
                                                    Curfn,
                                                    Mod,
                                                    Tbl
                                                );
                                                false -> case (Hn =:= "lambda") of
                                                    true -> Nshad_2 = xa_sym_set_add_list(al_car(Args), Shad),
                                                    Nlshad_2 = xa_sym_set_add_list(al_car(Args), Lshad),
                                                    xa_o2_rlin_scan_loop(xa_o2_rlin_push3(al_cdr(Args), Nshad_2, Nlshad_2, Rem), Curfn, Mod, Tbl);
                                                    false -> case (Hn =:= "cond") of
                                                        true -> xa_o2_rlin_scan_loop(xa_o2_rlin_push_cond3(Args, Shad, Lshad, Rem), Curfn, Mod, Tbl);
                                                        false -> case (Hn =:= "__xa_setq") of
                                                            true -> xa_o2_rlin_scan_loop(al_cons([al_nth(1, Args), Shad, Lshad], Rem), Curfn, Mod, Tbl);
                                                            false -> Tbl2 = case al_null(xa_sb_has_p(Hn, Shad)) of
                                                                true -> xa_o2_rlin_record_call(Hn, Args, Curfn, Shad, Lshad, Mod, Tbl);
                                                                false -> Tbl
                                                            end,
                                                            xa_o2_rlin_scan_loop(xa_o2_rlin_push3(Args, Shad, Lshad, Rem), Curfn, Mod, Tbl2)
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

%% Scans every function body in the module to validate callers of FBIP `rlin` candidates.
xa_o2_rlin_scan_defuns(Names, Mod, Tbl) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Tbl;
        false ->
            Fn = al_car(Names),
            Frec = al_cdr(xa_sb_get(Fn, xa_cmod_xcmfuns(Mod))),
            Body = al_nth(3, Frec),
            case al_null(xa_o2_body_mentions_tbl_loop(Body, Tbl)) of
                true -> xa_o2_rlin_scan_defuns(al_cdr(Names), Mod, Tbl);
                false ->
                    Shad0 = xa_sym_set_add_list(al_nth(2, Frec), nil),
                    Stk0 = xa_o2_rlin_push3(Body, Shad0, nil, nil),
                    Tbl2 = xa_o2_rlin_scan_loop(Stk0, Fn, Mod, Tbl),
                    xa_o2_rlin_scan_defuns(al_cdr(Names), Mod, Tbl2)
            end
    end.

%% Explicit-stack scan checking whether an AST constructs any unboxed `__xa_raw_f64_struct` or `__xa_raw_i64_struct`.
xa_o2_has_raw_struct_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(E) of
                true -> Nm = al_str(E),
                case ((Nm =:= "__xa_raw_f64_struct") orelse (Nm =:= "__xa_raw_i64_struct")) of
                    true -> true;
                    false -> xa_o2_has_raw_struct_loop(Rem)
                end;
                false -> case (is_list(E) andalso E =/= []) of
                    true -> case (is_atom(al_car(E)) andalso
                        ((al_str(al_car(E)) =:= "quote") orelse (al_str(al_car(E)) =:= "__xa_vec_lit"))) of
                        true -> xa_o2_has_raw_struct_loop(Rem);
                        false -> xa_o2_has_raw_struct_loop([al_car(E) | al_cons(al_cdr(E), Rem)])
                    end;
                    false -> xa_o2_has_raw_struct_loop(Rem)
                end
            end
    end.

%% Track up to 2 distinct using blocks per var: `(list b0)` or `(list b0 b1)` or `'many`.
% local
% -spec xa_air_r1_mark_use(any(), integer(), any()) -> any().
xa_air_r1_mark_use(V, B, Um) ->
    Cur = maps:get(V, Um, nil),
    case (Cur =:= nil orelse Cur =:= []) of
        true -> al_put(Um, V, [B]);
        false -> case (Cur =:= many) of
            true -> Um;
            false -> case (al_car(Cur) =:= B) of
                true -> Um;
                false -> case al_null(al_cdr(Cur)) of
                    true -> al_put(Um, V, [al_car(Cur), B]);
                    false -> case (al_car(al_cdr(Cur)) =:= B) of
                        true -> Um;
                        false -> al_put(Um, V, many)
                    end
                end
            end
        end
    end.

% local
% -spec xa_air_r1_mark_bargs(any(), integer(), any()) -> any().
xa_air_r1_mark_bargs(As, B, Um) ->
    case (As =:= nil orelse As =:= []) of
        true -> Um;
        false ->
            A = al_car(As),
            xa_air_r1_mark_bargs(
                al_cdr(As),
                B,
                case (xa_air_v_op_tag(A) =:= var) of
                    true -> xa_air_r1_mark_use(xa_air_v_op_arg1(A), B, Um);
                    false -> Um
                end
            )
    end.

% local
% -spec xa_air_r1_mark_ops(any(), integer(), any()) -> any().
xa_air_r1_mark_ops(As, B, Um) ->
    case (As =:= nil orelse As =:= []) of
        true -> Um;
        false ->
            A = al_car(As),
            Tg = xa_air_v_op_tag(A),
            case (Tg =:= var) of
                true -> xa_air_r1_mark_ops(al_cdr(As), B, xa_air_r1_mark_use(xa_air_v_op_arg1(A), B, Um));
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_r1_mark_ops(al_cdr(As), B, xa_air_r1_mark_bargs(xa_air_v_op_arg2(A), B, Um));
                    false -> case (Tg =:= 'sw-arm') of
                        true -> Br = xa_air_v_op_arg2(A),
                        xa_air_r1_mark_ops(
                            al_cdr(As),
                            B,
                            case (xa_air_v_op_tag(Br) =:= 'blk-ref') of
                                true -> xa_air_r1_mark_bargs(xa_air_v_op_arg2(Br), B, Um);
                                false -> Um
                            end
                        );
                        false -> xa_air_r1_mark_ops(al_cdr(As), B, Um)
                    end
                end
            end
    end.

% local
% -spec xa_air_r1_uses_insts(list(), integer(), integer(), integer(), any()) -> any().
xa_air_r1_uses_insts(Insts, I, N, B, Um) ->
    case (I >= N) of
        true -> Um;
        false ->
            xa_air_r1_uses_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                xa_air_r1_mark_ops(xa_air_inst_args(al_at(Insts, I)), B, Um)
            )
    end.

% -spec xa_air_r1_uses_blks(list(), integer(), integer(), any()) -> any().
xa_air_r1_uses_blks(Blocks, B, Nb, Um) ->
    case (B >= Nb) of
        true -> Um;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Um1 = xa_air_r1_uses_insts(Insts, 0, al_len(Insts), B, Um),
            Um2 = case (Tm =:= nil orelse Tm =:= []) of
                true -> Um1;
                false -> xa_air_r1_mark_ops(xa_air_term_args(Tm), B, Um1)
            end,
            xa_air_r1_uses_blks(Blocks, al_wrap((B + 1)), Nb, Um2)
    end.

%% Never sink `l.sext`/`l.zext` away from their producing `l.load`/`l.loadx` (preserves fused `movslq`/`movzbl`).
xa_air_r1_pure_sink_op_p(Op) ->
    ((Op =:= "l.add") orelse
        (Op =:= "l.sub") orelse
        (Op =:= "l.and") orelse
        (Op =:= "l.or") orelse
        (Op =:= "l.xor") orelse
        (Op =:= "l.shl") orelse
        (Op =:= "l.sar") orelse
        (Op =:= "l.shr") orelse
        (Op =:= "l.trunc") orelse
        (Op =:= "l.fix.word") orelse
        (Op =:= "h.const")).

%% True when no var operand of `as` has GC-managed `val` type (safe to sink across any block without extending GC roots).
xa_air_r1_no_val_args_p(As, Vt) ->
    case (As =:= nil orelse As =:= []) of
        true -> true;
        false -> case ((xa_air_v_op_tag(al_car(As)) =:= var) andalso
            (al_str(xa_air_v_val_type(xa_air_v_op_arg1(al_car(As)), Vt)) =:= "val")) of
            true -> nil;
            false -> xa_air_r1_no_val_args_p(al_cdr(As), Vt)
        end
    end.

%% True when instruction `ins` is a pinned op (such as `h.refine`) that must stay in the leading prefix of its block.
xa_air_r1_pinned_inst_p(Ins) ->
    Op = xa_air_inst_op(Ins),
    Opstr = case is_list(Op) of
        true -> Op;
        false -> al_str(Op)
    end,
    case (Opstr =:= "h.refine") of
        true -> true;
        false ->
            Info = xa_air_op_info(Opstr),
            ((not (Info =:= nil orelse Info =:= [])) andalso (not ((al_nth(5, Info) band 4) =:= 0)))
    end.

%% Strictly tail-recursive check whether variable name `dn` appears in fact S-expression worklist `wl`.
% local
xa_air_r1_sexp_has_var_wl(Wl, Dn) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> nil;
        false -> case al_pairp(al_car(Wl)) of
            true -> xa_air_r1_sexp_has_var_wl([al_car(al_car(Wl)) | al_cons(al_cdr(al_car(Wl)), al_cdr(Wl))], Dn);
            false -> case ((is_list(al_car(Wl)) orelse is_atom(al_car(Wl))) andalso (al_str(al_car(Wl)) =:= Dn)) of
                true -> true;
                false -> xa_air_r1_sexp_has_var_wl(al_cdr(Wl), Dn)
            end
        end
    end.

%% True when any leading pinned instruction in `v` references `dn` in its operands or facts.
% -spec xa_air_r1_pinned_uses_var_p(list(), integer(), integer(), any()) -> any().
xa_air_r1_pinned_uses_var_p(V, I, N, Dn) ->
    case ((I >= N) orelse (not al_truthy(xa_air_r1_pinned_inst_p(al_at(V, I))))) of
        true -> nil;
        false ->
            Ins = al_at(V, I),
            Hit = case xa_air_sbb_ops_uses_any_p(xa_air_inst_args(Ins), al_put(#{}, Dn, true)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_r1_sexp_has_var_wl(xa_air_inst_facts(Ins), Dn)
            end,
            case al_truthy(Hit) of
                true -> true;
                false -> xa_air_r1_pinned_uses_var_p(V, al_wrap((I + 1)), N, Dn)
            end
    end.

%% True when block `tid`'s leading pinned-op prefix references variable `dn`.
% -spec xa_air_r1_blk_pinned_uses_p(list(), integer(), any()) -> any().
xa_air_r1_blk_pinned_uses_p(Blocks, Tid, Dn) ->
    Insts = xa_air_blk_insts(al_at(Blocks, Tid)),
    xa_air_r1_pinned_uses_var_p(Insts, 0, al_len(Insts), Dn).

%% Append remaining instructions `v[i..n)` onto reverse accumulator `acc` and return a forward vector.
% local
% -spec xa_air_r1_copy_tail(list(), integer(), integer(), any()) -> any().
xa_air_r1_copy_tail(V, I, N, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> xa_air_r1_copy_tail(V, al_wrap((I + 1)), N, al_cons(al_at(V, I), Acc))
    end.

%% Push leading pinned instructions `v[i..p)` in reverse onto `acc`, returning `(cons p acc)`.
% local
% -spec xa_air_r1_push_pinned(list(), integer(), integer(), any()) -> any().
xa_air_r1_push_pinned(V, I, N, Acc) ->
    case ((I >= N) orelse (not al_truthy(xa_air_r1_pinned_inst_p(al_at(V, I))))) of
        true -> al_cons(I, Acc);
        false -> xa_air_r1_push_pinned(V, al_wrap((I + 1)), N, al_cons(al_at(V, I), Acc))
    end.

% local
% -spec xa_air_r1_sink_scan_blk(list(), list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r1_sink_scan_blk(Blocks, Insts, I, B, ColdM, Um, Vt, Taken, SinkM, CsubM, SunkFrom, Kept, Chg) ->
    case (I < 0) of
        true -> [xa_air_list_to_vec(Kept), Taken, SinkM, CsubM, Chg];
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            Op = al_str(xa_air_inst_op(Ins)),
            Dn = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            Tgts = case (Dn =:= nil orelse Dn =:= []) of
                true -> nil;
                false -> maps:get(Dn, Um, nil)
            end,
            Can = case (is_list(Tgts) andalso Tgts =/= []) of
                true ->
                    case (not (Tgts =:= many)) of
                        true ->
                            case (not maps:is_key(B, CsubM)) of
                                true ->
                                    case al_truthy(xa_air_r1_pure_sink_op_p(Op)) of
                                        true ->
                                            xa_air_r1_no_val_args_p(xa_air_inst_args(Ins), Vt);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            case (al_truthy(Can) andalso
                al_null(al_cdr(Tgts)) andalso
                (not (al_car(Tgts) =:= B)) andalso
                maps:is_key(al_car(Tgts), ColdM) andalso
                (not maps:is_key(al_car(Tgts), CsubM)) andalso
                (not al_truthy(xa_air_r1_blk_pinned_uses_p(Blocks, al_car(Tgts), Dn)))) of
                true -> T0 = al_car(Tgts),
                xa_air_r1_sink_scan_blk(
                    Blocks,
                    Insts,
                    al_wrap((I - 1)),
                    B,
                    ColdM,
                    Um,
                    Vt,
                    Taken,
                    al_put(SinkM, T0, al_cons(Ins, maps:get(T0, SinkM, nil))),
                    CsubM,
                    SunkFrom,
                    Kept,
                    true
                );
                false -> case (al_truthy(Can) andalso
                    al_pairp(al_cdr(Tgts)) andalso
                    al_null(al_cdr(al_cdr(Tgts))) andalso
                    (not (al_car(Tgts) =:= B)) andalso
                    (not (al_car(al_cdr(Tgts)) =:= B)) andalso
                    maps:is_key(al_car(Tgts), ColdM) andalso
                    maps:is_key(al_car(al_cdr(Tgts)), ColdM) andalso
                    (not maps:is_key(al_car(Tgts), SunkFrom)) andalso
                    (not maps:is_key(al_car(al_cdr(Tgts)), SunkFrom)) andalso
                    (not maps:is_key(al_car(Tgts), SinkM)) andalso
                    (not maps:is_key(al_car(al_cdr(Tgts)), SinkM)) andalso
                    (not maps:is_key(al_car(Tgts), CsubM)) andalso
                    (not maps:is_key(al_car(al_cdr(Tgts)), CsubM)) andalso
                    (not al_truthy(xa_air_r1_blk_pinned_uses_p(Blocks, al_car(Tgts), Dn))) andalso
                    (not al_truthy(xa_air_r1_blk_pinned_uses_p(Blocks, al_car(al_cdr(Tgts)), Dn)))) of
                    true -> T0_1 = al_car(Tgts),
                    T1 = al_car(al_cdr(Tgts)),
                    Dn2 = xa_air_opt_loop_fresh_blk(("_r1c_" ++ Dn ++ "_"), "", T1, Vt, Taken),
                    D0 = al_car(Ds),
                    Ins2 = xa_air_mk_inst(
                        [[Dn2, xa_air_v_dst_type(D0)]],
                        Op,
                        xa_air_inst_args(Ins),
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    ),
                    Sm1 = al_put(SinkM, T0_1, al_cons(Ins, maps:get(T0_1, SinkM, nil))),
                    Sm2 = al_put(Sm1, T1, al_cons(Ins2, maps:get(T1, Sm1, nil))),
                    Cs1 = al_put(CsubM, T1, al_put(case maps:is_key(T1, CsubM) of
    true -> maps:get(T1, CsubM, nil);
    false -> #{}
end, Dn, [var, Dn2])),
                    xa_air_r1_sink_scan_blk(
                        Blocks,
                        Insts,
                        al_wrap((I - 1)),
                        B,
                        ColdM,
                        Um,
                        Vt,
                        al_put(Taken, Dn2, true),
                        Sm2,
                        Cs1,
                        SunkFrom,
                        Kept,
                        true
                    );
                    false -> xa_air_r1_sink_scan_blk(
                        Blocks,
                        Insts,
                        al_wrap((I - 1)),
                        B,
                        ColdM,
                        Um,
                        Vt,
                        Taken,
                        SinkM,
                        CsubM,
                        SunkFrom,
                        al_cons(Ins, Kept),
                        Chg
                    )
                end
            end
    end.

% local
% -spec xa_air_r1_cold_set(list(), integer(), integer(), any()) -> any().
xa_air_r1_cold_set(Blocks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            IsC = xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_at(Blocks, B)), "cold"),
            xa_air_r1_cold_set(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                case al_truthy(IsC) of
                    true -> al_put(M, B, true);
                    false -> M
                end
            )
    end.

% local
% -spec xa_air_r1_sink_blks(list(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r1_sink_blks(Blocks, Rrpo, ColdM, Um, Vt, Taken, SinkM, CsubM, SunkFrom, Edits, Chg) ->
    case (Rrpo =:= nil orelse Rrpo =:= []) of
        true -> [Edits, SinkM, CsubM, Chg];
        false -> case maps:is_key(al_car(Rrpo), ColdM) of
            true -> xa_air_r1_sink_blks(Blocks, al_cdr(Rrpo), ColdM, Um, Vt, Taken, SinkM, CsubM, SunkFrom, Edits, Chg);
            false -> B = al_car(Rrpo),
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            R = xa_air_r1_sink_scan_blk(
                Blocks,
                Insts,
                al_wrap((al_len(Insts) - 1)),
                B,
                ColdM,
                Um,
                Vt,
                Taken,
                SinkM,
                CsubM,
                SunkFrom,
                nil,
                nil
            ),
            Bchg = al_nth(4, R),
            Ed1 = case al_truthy(Bchg) of
                true ->
                    al_put(Edits, B, xa_air_mk_blk(
    B,
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    al_nth(0, R),
    xa_air_blk_term(Blk),
    xa_air_blk_attrs(Blk)
));
                false -> Edits
            end,
            xa_air_r1_sink_blks(
                Blocks,
                al_cdr(Rrpo),
                ColdM,
                Um,
                Vt,
                al_nth(1, R),
                al_nth(2, R),
                al_nth(3, R),
                case al_truthy(Bchg) of
                    true -> al_put(SunkFrom, B, true);
                    false -> SunkFrom
                end,
                Ed1,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Bchg end
            )
        end
    end.

%% Tail-recursively split leading pinned instructions of list `ys` and insert forward-ordered `xs` after them.
% local
xa_air_r1_prepend_list_loop(Xs, Ys, Acc) ->
    case ((is_list(Ys) andalso Ys =/= []) andalso al_truthy(xa_air_r1_pinned_inst_p(al_car(Ys)))) of
        true -> xa_air_r1_prepend_list_loop(Xs, al_cdr(Ys), al_cons(al_car(Ys), Acc));
        false -> xa_rev_prepend(xa_rev_prepend(Xs, Acc), Ys)
    end.

%% Insert forward-ordered instructions `xs` immediately after the leading pinned-op prefix of list `ys`.
xa_air_r1_prepend_list(Xs, Ys) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Ys;
        false -> xa_air_r1_prepend_list_loop(Xs, Ys, nil)
    end.

%% Insert forward-ordered instructions `xs` immediately after the leading pinned-op prefix of `v`.
% -spec xa_air_r1_prepend_vec(any(), list(), integer(), integer(), any()) -> any().
xa_air_r1_prepend_vec(Xs, V, I, N, Acc) ->
    Pr = xa_air_r1_push_pinned(V, I, N, nil),
    P = al_car(Pr),
    A1 = xa_rev_prepend(Xs, al_cdr(Pr)),
    xa_air_r1_copy_tail(V, P, N, A1).

% local
% -spec xa_air_r1_subst_insts(list(), integer(), integer(), any(), any()) -> any().
xa_air_r1_subst_insts(Insts, I, N, Sm, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Insts, I),
            Nas = xa_air_opt_subst_ops(xa_air_inst_args(Ins), Sm, nil),
            xa_air_r1_subst_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Sm,
                al_cons(xa_air_mk_inst(
                    xa_air_inst_dsts(Ins),
                    xa_air_inst_op(Ins),
                    Nas,
                    xa_air_inst_facts(Ins),
                    xa_air_inst_src(Ins),
                    xa_air_inst_attrs(Ins)
                ), Acc)
            )
    end.

% -spec xa_air_r1_sink_apply(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r1_sink_apply(Blocks, B, Nb, Edits, SinkM, CsubM, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            B0 = case maps:is_key(B, Edits) of
                true -> maps:get(B, Edits, nil);
                false -> al_at(Blocks, B)
            end,
            Snk = maps:get(B, SinkM, nil),
            Csm = maps:get(B, CsubM, nil),
            I0 = xa_air_blk_insts(B0),
            I1 = case (Csm =:= nil orelse Csm =:= []) of
                true -> I0;
                false -> xa_air_r1_subst_insts(I0, 0, al_len(I0), Csm, nil)
            end,
            T0 = xa_air_blk_term(B0),
            T1 = case ((Csm =:= nil orelse Csm =:= []) orelse (T0 =:= nil orelse T0 =:= [])) of
                true -> T0;
                false ->
                    xa_air_mk_term(
                        xa_air_term_op(T0),
                        xa_air_opt_subst_ops(xa_air_term_args(T0), Csm, nil),
                        xa_air_term_src(T0),
                        xa_air_term_attrs(T0)
                    )
            end,
            I2 = case (Snk =:= nil orelse Snk =:= []) of
                true -> I1;
                false -> xa_air_r1_prepend_vec(Snk, I1, 0, al_len(I1), lists:reverse(Snk))
            end,
            B1 = case ((Snk =:= nil orelse Snk =:= []) andalso (Csm =:= nil orelse Csm =:= [])) of
                true -> B0;
                false -> xa_air_mk_blk(B, xa_air_blk_name(B0), xa_air_blk_params(B0), I2, T1, xa_air_blk_attrs(B0))
            end,
            xa_air_r1_sink_apply(Blocks, al_wrap((B + 1)), Nb, Edits, SinkM, CsubM, al_cons(B1, Acc))
    end.

%% Public entry R1-B: Sink pure non-val-operand instructions used solely in 1-2 cold blocks (3 rounds for chains).
% local
xa_air_opt_r1_sink_once(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Vt = xa_air_fn_valtbl(Fn),
    ColdM = xa_air_r1_cold_set(Blocks, 0, Nb, #{}),
    case (al_len(ColdM) =:= 0) of
        true -> Fn;
        false ->
            Pri = xa_air_opt_blks_pri(Blocks, xa_air_fn_blkidx(Fn)),
            Rpo = al_nth(1, Pri),
            case (not (xa_list_len(Rpo) =:= Nb)) of
                true -> Fn;
                false ->
                    Um = xa_air_r1_uses_blks(Blocks, 0, Nb, #{}),
                    R = xa_air_r1_sink_blks(Blocks, lists:reverse(Rpo), ColdM, Um, Vt, #{}, #{}, #{}, #{}, #{}, nil),
                    case (not al_truthy(al_nth(3, R))) of
                        true -> Fn;
                        false ->
                            xa_air_opt_rebuild_fn(
                                Fn,
                                xa_air_r1_sink_apply(Blocks, 0, Nb, al_nth(0, R), al_nth(1, R), al_nth(2, R), nil)
                            )
                    end
            end
    end.

xa_air_opt_r1_sink_cold_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            F1 = xa_air_opt_r1_sink_once(Fn),
            case (F1 =:= Fn) of
                true -> Fn;
                false ->
                    F2 = xa_air_opt_r1_sink_once(F1),
                    case (F2 =:= F1) of
                        true -> F1;
                        false -> xa_air_opt_r1_sink_once(F2)
                    end
            end
    end.

%% Match single-pred `B2` with 0 params and 1 inst `(c2 = l.ult (i K2) ln; br c2 B3 Trap)` where `K2 >= k1`.
% local
% -spec xa_air_r1_match_c2(any(), integer(), any(), any()) -> any().
xa_air_r1_match_c2(Blk, K1, Ln, Trap) ->
    Ps = xa_air_blk_params(Blk),
    Insts = xa_air_blk_insts(Blk),
    Tm = xa_air_blk_term(Blk),
    case ((is_list(Ps) andalso Ps =/= []) orelse
        (not (al_len(Insts) =:= 1)) orelse
        (Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br"))) of
        true -> nil;
        false ->
            I0 = al_at(Insts, 0),
            D0 = xa_air_inst_dsts(I0),
            A0 = xa_air_inst_args(I0),
            Tas = xa_air_term_args(Tm),
            case ((al_str(xa_air_inst_op(I0)) =:= "l.ult") andalso
                (is_list(D0) andalso D0 =/= []) andalso
                al_null(al_cdr(D0)) andalso
                (xa_list_len(A0) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A0)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(0, A0)))) andalso
                (xa_air_v_op_arg1(al_nth(0, A0)) >= K1) andalso
                (xa_air_v_op_arg1(al_nth(0, A0)) =< 1073741823) andalso
                (xa_air_v_op_tag(al_nth(1, A0)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, A0)) =:= Ln) andalso
                (xa_list_len(Tas) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Tas)) =:= xa_air_v_dst_name(al_car(D0))) andalso
                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref') andalso
                al_null(xa_air_v_op_arg2(al_nth(2, Tas))) andalso
                (xa_air_v_op_arg1(al_nth(2, Tas)) =:= Trap)) of
                true -> [xa_air_v_op_arg1(al_nth(0, A0)), xa_air_v_dst_name(al_car(D0)), al_nth(1, Tas)];
                false -> nil
            end
    end.

%% Match single-pred `B2` with 0 params and 2 insts `(v2 = l.add base (i K2); c2 = l.ult v2 ln; br c2 B3 F2)`
%% where `base` is either `x` (so `d = K2`) or `x`'s base `bx` (`x = l.add bx K1`, so `d = K2 - K1`), `1 <= d <= 16`.
% local
% -spec xa_air_r1_match_bw2(any(), any(), any(), any(), integer()) -> any().
xa_air_r1_match_bw2(Blk, X, Ln, Bx, K1) ->
    Ps = xa_air_blk_params(Blk),
    Insts = xa_air_blk_insts(Blk),
    Tm = xa_air_blk_term(Blk),
    case ((is_list(Ps) andalso Ps =/= []) orelse
        (not (al_len(Insts) =:= 2)) orelse
        (Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br"))) of
        true -> nil;
        false ->
            I0 = al_at(Insts, 0),
            I1 = al_at(Insts, 1),
            D0 = xa_air_inst_dsts(I0),
            D1 = xa_air_inst_dsts(I1),
            A0 = xa_air_inst_args(I0),
            A1 = xa_air_inst_args(I1),
            Tas = xa_air_term_args(Tm),
            IsAdd = case (al_str(xa_air_inst_op(I0)) =:= "l.add") of
                true ->
                    case (is_list(D0) andalso D0 =/= []) of
                        true ->
                            case al_null(al_cdr(D0)) of
                                true ->
                                    case (xa_list_len(A0) =:= 2) of
                                        true ->
                                            case (xa_air_v_op_tag(al_nth(0, A0)) =:= var) of
                                                true ->
                                                    case (xa_air_v_op_tag(al_nth(1, A0)) =:= 'imm-i') of
                                                        true ->
                                                            xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, A0)));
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
            B0 = case al_truthy(IsAdd) of
                true -> xa_air_v_op_arg1(al_nth(0, A0));
                false -> nil
            end,
            K2 = case al_truthy(IsAdd) of
                true -> xa_air_v_op_arg1(al_nth(1, A0));
                false -> -1
            end,
            Dk = case (al_truthy(IsAdd) andalso (B0 =:= X)) of
                true -> K2;
                false -> case (al_truthy(IsAdd) andalso (not (Bx =:= nil orelse Bx =:= [])) andalso (B0 =:= Bx)) of
                    true -> al_wrap((K2 - K1));
                    false -> -1
                end
            end,
            case ((Dk >= 1) andalso
                (Dk =< 16) andalso
                (al_str(xa_air_inst_op(I1)) =:= "l.ult") andalso
                (is_list(D1) andalso D1 =/= []) andalso
                al_null(al_cdr(D1)) andalso
                (xa_list_len(A1) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A1)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, A1)) =:= xa_air_v_dst_name(al_car(D0))) andalso
                (xa_air_v_op_tag(al_nth(1, A1)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, A1)) =:= Ln) andalso
                (xa_list_len(Tas) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Tas)) =:= xa_air_v_dst_name(al_car(D1))) andalso
                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                al_null(xa_air_v_op_arg2(al_nth(1, Tas))) andalso
                (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref')) of
                true ->
                    [
                        Dk,
                        xa_air_v_dst_name(al_car(D0)),
                        xa_air_v_dst_name(al_car(D1)),
                        xa_air_v_op_arg1(al_nth(1, Tas)),
                        al_nth(2, Tas),
                        I0
                    ];
                false -> nil
            end
    end.

%% Unwrap `x = (l.add bx (i K1))` (`1 <= K1 <= 16`) in `def-m`, returning `(cons bx K1)` or `(cons nil 0)`.
% local
xa_air_r1_addk_of(X, DefM) ->
    Ins = maps:get(X, DefM, nil),
    case ((Ins =:= nil orelse Ins =:= []) orelse (not (al_str(xa_air_inst_op(Ins)) =:= "l.add"))) of
        true -> al_cons(nil, 0);
        false ->
            As = xa_air_inst_args(Ins),
            case ((xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) >= 1) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =< 16)) of
                true -> al_cons(xa_air_v_op_arg1(al_nth(0, As)), xa_air_v_op_arg1(al_nth(1, As)));
                false -> al_cons(nil, 0)
            end
    end.

%% Compute map of all blocks dominated by `root` under `idom` (for SSA-dominance checks).
% -spec xa_air_r1_dom_set(list(), integer(), integer(), integer(), any(), any()) -> any().
xa_air_r1_dom_set(Blocks, B, Nb, Root, Idom, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            xa_air_r1_dom_set(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Root,
                Idom,
                case al_truthy(xa_air_r1_dom_p(Root, B, Idom, Nb)) of
                    true -> al_put(M, B, true);
                    false -> M
                end
            )
    end.

%% Scan blocks for C1 (const-const same-trap `l.ult`) and C2 (different-fallback `x <u ln` + `x+d <u ln`).
%% Tracks bypassed inner blocks in `skip-m` so a bypassed `B2` can never be chained as a new outer block.
% local
% -spec xa_air_r1_bce_scan(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r1_bce_scan(Blocks, B, Nb, Blkidx, Idom, PredCnt, LenM, DefM, Vt, Taken, LimM, InsM, PreM, SkipM, Edits, Extra, Chg) ->
    case (B >= Nb) of
        true -> [Edits, InsM, PreM, Extra, Chg];
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            N = al_len(Insts),
            Tm = xa_air_blk_term(Blk),
            case ((N < 1) orelse
                (Tm =:= nil orelse Tm =:= []) orelse
                (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
                maps:is_key(B, Edits) orelse
                maps:is_key(B, SkipM)) of
                true ->
                    xa_air_r1_bce_scan(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Blkidx,
                        Idom,
                        PredCnt,
                        LenM,
                        DefM,
                        Vt,
                        Taken,
                        LimM,
                        InsM,
                        PreM,
                        SkipM,
                        Edits,
                        Extra,
                        Chg
                    );
                false ->
                    Last = al_at(Insts, al_wrap((N - 1))),
                    Ld = xa_air_inst_dsts(Last),
                    La = xa_air_inst_args(Last),
                    Tas = xa_air_term_args(Tm),
                    OkUlt = ((al_str(xa_air_inst_op(Last)) =:= "l.ult") andalso
                        (is_list(Ld) andalso Ld =/= []) andalso
                        al_null(al_cdr(Ld)) andalso
                        (xa_list_len(La) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(1, La)) =:= var) andalso
                        (xa_list_len(Tas) =:= 3) andalso
                        (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, Tas)) =:= xa_air_v_dst_name(al_car(Ld))) andalso
                        (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                        al_null(xa_air_v_op_arg2(al_nth(1, Tas))) andalso
                        (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref')),
                    B2id = case al_truthy(OkUlt) of
                        true -> maps:get(xa_air_v_op_arg1(al_nth(1, Tas)), Blkidx, nil);
                        false -> nil
                    end,
                    B2Ok = ((not (B2id =:= nil orelse B2id =:= [])) andalso
                        (not (B2id =:= B)) andalso
                        (maps:get(B2id, PredCnt, nil) =:= 1) andalso
                        (not maps:is_key(B2id, Edits)) andalso
                        (not maps:is_key(B2id, SkipM)) andalso
                        (not maps:is_key(B2id, PreM))),
                    Ln = case al_truthy(OkUlt) of
                        true -> xa_air_v_op_arg1(al_nth(1, La));
                        false -> nil
                    end,
                    C1nm = case al_truthy(OkUlt) of
                        true -> xa_air_v_dst_name(al_car(Ld));
                        false -> nil
                    end,
                    case (al_truthy(B2Ok) andalso
                        (xa_air_v_op_tag(al_nth(0, La)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(0, La)))) andalso
                        (xa_air_v_op_arg1(al_nth(0, La)) >= 0) andalso
                        al_null(xa_air_v_op_arg2(al_nth(2, Tas))) andalso
                        al_truthy(begin
                            Mc = xa_air_r1_match_c2(
                                al_at(Blocks, B2id),
                                xa_air_v_op_arg1(al_nth(0, La)),
                                Ln,
                                xa_air_v_op_arg1(al_nth(2, Tas))
                            ),
                            case (not (Mc =:= nil orelse Mc =:= [])) of
                                true ->
                                    case (not al_truthy(xa_air_sbb_bref_uses_any_p(
                                        xa_air_v_op_arg2(al_nth(2, Mc)),
                                        al_put(al_put(#{}, C1nm, true), al_nth(1, Mc), true)
                                    ))) of
                                        true ->
                                            xa_air_sbb_no_escape_p(
                                                Blocks,
                                                0,
                                                Nb,
                                                al_put(al_put(#{}, B, true), B2id, true),
                                                al_put(al_put(#{}, C1nm, true), al_nth(1, Mc), true)
                                            );
                                        false -> nil
                                    end;
                                false -> nil
                            end
                        end)) of
                        true -> Mc_1 = xa_air_r1_match_c2(
                            al_at(Blocks, B2id),
                            xa_air_v_op_arg1(al_nth(0, La)),
                            Ln,
                            xa_air_v_op_arg1(al_nth(2, Tas))
                        ),
                        Nlast = xa_air_mk_inst(
                            Ld,
                            "l.ult",
                            [['imm-i', al_nth(0, Mc_1)], al_nth(1, La)],
                            xa_air_inst_facts(Last),
                            xa_air_inst_src(Last),
                            xa_air_inst_attrs(Last)
                        ),
                        Ninsts = xa_air_list_to_vec(lists:reverse(al_cons(Nlast, xa_air_opt_gvn_prefix(Insts, 0, al_wrap((N - 1)), nil)))),
                        Ntm = xa_air_mk_term(
                            "br",
                            [al_nth(0, Tas), al_nth(2, Mc_1), al_nth(2, Tas)],
                            xa_air_term_src(Tm),
                            xa_air_term_attrs(Tm)
                        ),
                        Nblk = xa_air_mk_blk(B, xa_air_blk_name(Blk), xa_air_blk_params(Blk), Ninsts, Ntm, xa_air_blk_attrs(Blk)),
                        xa_air_r1_bce_scan(
                            Blocks,
                            al_wrap((B + 1)),
                            Nb,
                            Blkidx,
                            Idom,
                            PredCnt,
                            LenM,
                            DefM,
                            Vt,
                            Taken,
                            LimM,
                            InsM,
                            PreM,
                            al_put(SkipM, B2id, true),
                            al_put(Edits, B, Nblk),
                            Extra,
                            true
                        );
                        false -> case (al_truthy(B2Ok) andalso
                            (xa_air_v_op_tag(al_nth(0, La)) =:= var) andalso
                            maps:is_key(Ln, LenM) andalso
                            (not al_truthy(xa_air_sbb_bref_uses_any_p(xa_air_v_op_arg2(al_nth(2, Tas)), al_put(#{}, C1nm, true)))) andalso
                            al_truthy(begin
                                X = xa_air_v_op_arg1(al_nth(0, La)),
                                Ak = xa_air_r1_addk_of(X, DefM),
                                Mb = xa_air_r1_match_bw2(al_at(Blocks, B2id), X, Ln, al_car(Ak), al_cdr(Ak)),
                                case (Mb =:= nil orelse Mb =:= []) of
                                    true -> nil;
                                    false ->
                                        B3id = maps:get(al_nth(3, Mb), Blkidx, nil),
                                        V2nm = al_nth(1, Mb),
                                        C2nm = al_nth(2, Mb),
                                        F2r = al_nth(4, Mb),
                                        F2Clean = (not al_truthy(xa_air_sbb_bref_uses_any_p(
                                xa_air_v_op_arg2(F2r),
                                al_put(al_put(al_put(#{}, V2nm, true), C2nm, true), C1nm, true)
                            ))),
                                        V2Dead = xa_air_sbb_no_escape_p(Blocks, 0, Nb, al_put(#{}, B2id, true), al_put(#{}, V2nm, true)),
                                        B3Ok = case (not (B3id =:= nil orelse B3id =:= [])) of
                                            true ->
                                                case (not (B3id =:= B)) of
                                                    true ->
                                                        case (not (B3id =:= B2id)) of
                                                            true ->
                                                                case (maps:get(B3id, PredCnt, nil) =:= 1) of
                                                                    true ->
                                                                        case al_null(xa_air_blk_params(al_at(Blocks, B3id))) of
                                                                            true ->
                                                                                case (not maps:is_key(B3id, PreM)) of
                                                                                    true ->
                                                                                        case (not maps:is_key(B3id, SkipM)) of
                                                                                            true ->
                                                                                                case (not al_truthy(xa_air_r1_blk_pinned_uses_p(Blocks, B3id, V2nm))) of
                                                                                                    true ->
                                                                                                        xa_air_sbb_no_escape_p(
                                                                                                            Blocks,
                                                                                                            0,
                                                                                                            Nb,
                                                                                                            al_put(xa_air_r1_dom_set(Blocks, 0, Nb, B3id, Idom, #{}), B2id, true),
                                                                                                            al_put(#{}, V2nm, true)
                                                                                                        );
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
                                                end;
                                            false -> nil
                                        end,
                                        case al_truthy(F2Clean) of
                                            true ->
                                                case (al_truthy(V2Dead) orelse al_truthy(B3Ok)) of
                                                    true ->
                                                        xa_air_sbb_no_escape_p(
                                                            Blocks,
                                                            0,
                                                            Nb,
                                                            al_put(al_put(#{}, B, true), B2id, true),
                                                            al_put(al_put(#{}, C1nm, true), C2nm, true)
                                                        );
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end
                                end
                            end)) of
                            true -> X_1 = xa_air_v_op_arg1(al_nth(0, La)),
                            Ak_1 = xa_air_r1_addk_of(X_1, DefM),
                            Mb_1 = xa_air_r1_match_bw2(al_at(Blocks, B2id), X_1, Ln, al_car(Ak_1), al_cdr(Ak_1)),
                            K = al_nth(0, Mb_1),
                            V2nm_1 = al_nth(1, Mb_1),
                            B3nm = al_nth(3, Mb_1),
                            B3id_1 = maps:get(B3nm, Blkidx, nil),
                            F2ref = al_nth(4, Mb_1),
                            I0 = al_nth(5, Mb_1),
                            V2Dead_1 = xa_air_sbb_no_escape_p(Blocks, 0, Nb, al_put(#{}, B2id, true), al_put(#{}, V2nm_1, true)),
                            Lkey = (Ln ++ ":" ++ al_str(K)),
                            Hit = maps:get(Lkey, LimM, nil),
                            LmNm = case (not (Hit =:= nil orelse Hit =:= [])) of
                                true -> Hit;
                                false -> xa_air_opt_loop_fresh_blk(("_r1l_" ++ Ln ++ "_"), "", K, Vt, Taken)
                            end,
                            GeNm = case (not (Hit =:= nil orelse Hit =:= [])) of
                                true -> nil;
                                false -> xa_air_opt_loop_fresh_blk(("_r1g_" ++ Ln ++ "_"), "", K, Vt, al_put(Taken, LmNm, true))
                            end,
                            DmNm = case (not (Hit =:= nil orelse Hit =:= [])) of
                                true -> nil;
                                false ->
                                    xa_air_opt_loop_fresh_blk(
                                        ("_r1d_" ++ Ln ++ "_"),
                                        "",
                                        K,
                                        Vt,
                                        al_put(al_put(Taken, LmNm, true), GeNm, true)
                                    )
                            end,
                            Tk0 = case (not (Hit =:= nil orelse Hit =:= [])) of
                                true -> Taken;
                                false -> al_put(al_put(al_put(Taken, LmNm, true), GeNm, true), DmNm, true)
                            end,
                            CfNm = xa_air_opt_loop_fresh_blk(("_r1f_" ++ al_str(B) ++ "_"), "", K, Vt, Tk0),
                            CsNm = xa_air_opt_loop_fresh_blk(("_r1s_" ++ al_str(B) ++ "_"), "", K, Vt, al_put(Tk0, CfNm, true)),
                            BsNm = xa_air_opt_loop_fresh_blk(
                                ("r1bw_sl_" ++ al_str(B) ++ "_"),
                                "",
                                K,
                                Blkidx,
                                al_put(al_put(Tk0, CfNm, true), CsNm, true)
                            ),
                            Tk1 = al_put(al_put(al_put(Tk0, CfNm, true), CsNm, true), BsNm, true),
                            Ex = case (not (Hit =:= nil orelse Hit =:= [])) of
                                true -> nil;
                                false ->
                                    [
                                        xa_air_mk_inst([[GeNm, "b1"]], "l.uge", [[var, Ln], ['imm-i', K]], nil, nil, nil),
                                        xa_air_mk_inst([[DmNm, "i64"]], "l.sub", [[var, Ln], ['imm-i', K]], nil, nil, nil),
                                        xa_air_mk_inst([[LmNm, "i64"]], "l.select", [[var, GeNm], [var, DmNm], ['imm-i', 0]], nil, nil, nil)
                                    ]
                            end,
                            Db = maps:get(Ln, LenM, nil),
                            InsM1 = case (Ex =:= nil orelse Ex =:= []) of
                                true -> InsM;
                                false -> al_put(InsM, Db, al_cons(al_cons(Ln, Ex), maps:get(Db, InsM, nil)))
                            end,
                            Nlast_1 = xa_air_mk_inst(
                                [[CfNm, "b1"]],
                                "l.ult",
                                [[var, X_1], [var, LmNm]],
                                xa_air_inst_facts(Last),
                                xa_air_inst_src(Last),
                                xa_air_inst_attrs(Last)
                            ),
                            Ninsts_1 = xa_air_list_to_vec(lists:reverse(al_cons(Nlast_1, xa_air_opt_gvn_prefix(Insts, 0, al_wrap((N - 1)), nil)))),
                            Ntm_1 = xa_air_mk_term(
                                "br",
                                [[var, CfNm], ['blk-ref', B3nm, nil], ['blk-ref', BsNm, nil]],
                                xa_air_term_src(Tm),
                                xa_air_term_attrs(Tm)
                            ),
                            Nblk_1 = xa_air_mk_blk(
                                B,
                                xa_air_blk_name(Blk),
                                xa_air_blk_params(Blk),
                                Ninsts_1,
                                Ntm_1,
                                xa_air_blk_attrs(Blk)
                            ),
                            Sins = xa_air_mk_inst([[CsNm, "b1"]], "l.ult", [[var, X_1], [var, Ln]], nil, nil, nil),
                            Stm = xa_air_mk_term(
                                "br",
                                [[var, CsNm], F2ref, al_nth(2, Tas)],
                                xa_air_term_src(Tm),
                                xa_air_term_attrs(Tm)
                            ),
                            Sblk = xa_air_mk_blk(-1, BsNm, nil, xa_air_list_to_vec([Sins]), Stm, ["cold"]),
                            PreM1 = case al_truthy(V2Dead_1) of
                                true -> PreM;
                                false -> al_put(PreM, B3id_1, [I0])
                            end,
                            xa_air_r1_bce_scan(
                                Blocks,
                                al_wrap((B + 1)),
                                Nb,
                                Blkidx,
                                Idom,
                                PredCnt,
                                LenM,
                                DefM,
                                Vt,
                                Tk1,
                                case (Hit =:= nil orelse Hit =:= []) of
                                    true -> al_put(LimM, Lkey, LmNm);
                                    false -> LimM
                                end,
                                InsM1,
                                PreM1,
                                al_put(SkipM, B2id, true),
                                al_put(Edits, B, Nblk_1),
                                al_cons(Sblk, Extra),
                                true
                            );
                            false -> xa_air_r1_bce_scan(
                                Blocks,
                                al_wrap((B + 1)),
                                Nb,
                                Blkidx,
                                Idom,
                                PredCnt,
                                LenM,
                                DefM,
                                Vt,
                                Taken,
                                LimM,
                                InsM,
                                PreM,
                                SkipM,
                                Edits,
                                Extra,
                                Chg
                            )
                        end
                    end
            end
    end.

% local
% -spec xa_air_r1_bce_merge(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r1_bce_merge(Blocks, B, Nb, Edits, InsM, PreM, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            B0 = case maps:is_key(B, Edits) of
                true -> maps:get(B, Edits, nil);
                false -> al_at(Blocks, B)
            end,
            Ps = maps:get(B, InsM, nil),
            Pr = maps:get(B, PreM, nil),
            I0 = case (Ps =:= nil orelse Ps =:= []) of
                true -> xa_air_blk_insts(B0);
                false -> xa_air_bp_apply_ins(xa_air_blk_insts(B0), Ps)
            end,
            I1 = case (Pr =:= nil orelse Pr =:= []) of
                true -> I0;
                false -> xa_air_r1_prepend_vec(Pr, I0, 0, al_len(I0), lists:reverse(Pr))
            end,
            B1 = case ((Ps =:= nil orelse Ps =:= []) andalso (Pr =:= nil orelse Pr =:= [])) of
                true -> B0;
                false ->
                    xa_air_mk_blk(
                        xa_air_blk_id(B0),
                        xa_air_blk_name(B0),
                        xa_air_blk_params(B0),
                        I1,
                        xa_air_blk_term(B0),
                        xa_air_blk_attrs(B0)
                    )
            end,
            xa_air_r1_bce_merge(Blocks, al_wrap((B + 1)), Nb, Edits, InsM, PreM, al_cons(B1, Acc))
    end.

%% Public entry R1-C: Consecutive const-ult + different-fallback `(x <u len) && (x+d <u len)` BCE window merge.
xa_air_opt_r1_bce_win_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            case (Nb < 3) of
                true -> Fn;
                false ->
                    Blkidx = xa_air_fn_blkidx(Fn),
                    Vt = xa_air_fn_valtbl(Fn),
                    Idom = al_nth(2, xa_air_opt_blks_pri(Blocks, Blkidx)),
                    LenM = xa_air_bp_objlen_def_blk(Blocks, 0, Nb, Vt, #{}),
                    Sc = xa_air_r1_scan_blks(Blocks, 0, Nb, #{}, #{}, #{}, #{}),
                    PredCnt = xa_air_opt_l_dp_pred_counts(Blocks, 0, Nb, Blkidx, #{}),
                    R = xa_air_r1_bce_scan(
                        Blocks,
                        0,
                        Nb,
                        Blkidx,
                        Idom,
                        PredCnt,
                        LenM,
                        al_nth(0, Sc),
                        Vt,
                        #{},
                        #{},
                        #{},
                        #{},
                        #{},
                        #{},
                        nil,
                        nil
                    ),
                    case (not al_truthy(al_nth(4, R))) of
                        true -> Fn;
                        false ->
                            Mblks = xa_air_r1_bce_merge(Blocks, 0, Nb, al_nth(0, R), al_nth(1, R), al_nth(2, R), nil),
                            Ex = lists:reverse(al_nth(3, R)),
                            Fblks = case (Ex =:= nil orelse Ex =:= []) of
                                true -> Mblks;
                                false -> xa_air_opt_l_append_blks(Mblks, 0, Nb, Ex, nil)
                            end,
                            xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, Fblks))
                    end
            end
    end.

%% Verify a single-function AIR text passes `xa-air-verify-mod` both before and after the selected pass (`'cs` or `'u2`).
% local
xa_air_r1_st_pass_ok_p(Src, ModName, Kind) ->
    P = xa_air_parse_str(Src),
    M0 = case al_truthy(xa_air_err_p(P)) of
        true -> nil;
        false -> al_cdr(P)
    end,
    V0 = case (M0 =:= nil orelse M0 =:= []) of
        true -> nil;
        false -> xa_air_verify_mod(M0)
    end,
    F0 = case (M0 =:= nil orelse M0 =:= []) of
        true -> nil;
        false -> al_car(xa_air_mod_funcs(M0))
    end,
    F1 = case (F0 =:= nil orelse F0 =:= []) of
        true -> nil;
        false -> case (Kind =:= cs) of
            true -> xa_air_opt_l_cold_sink_fn(F0);
            false -> al_car(xa_air_opt_uiv2_fn_ex(F0))
        end
    end,
    V1 = case (F1 =:= nil orelse F1 =:= []) of
        true -> nil;
        false -> xa_air_verify_mod(xa_air_mk_mod(ModName, nil, [F1], nil))
    end,
    ((not (V0 =:= nil orelse V0 =:= [])) andalso
        (not al_null(al_car(V0))) andalso
        (not (V1 =:= nil orelse V1 =:= [])) andalso
        (not al_null(al_car(V1)))).

%% Check `xa-air-opt-l-cold-sink-fn` preserves leading `h.refine` prefixes and skips defs consumed by pinned ops.
xa_air_r1_st_cs_pin_ok_p() ->
    S1 = ("(air-module r2_cs_pin1\n" ++ "  (func f_cs1 ((v val) (n i64) (c0 b1)) -> (i64)\n" ++ "    (attrs (effects read trap div noreturn) loop-opt)\n" ++ "    (block entry ((v val) (n i64) (c0 b1)) (jump (hdr (i 0))))\n" ++ "    (block hdr ((i i64)) (attrs loop-header)\n" ++ "      (= (k i64) (l.add i (i 12345))) (= (cc b1) (l.lt i n)) (br cc body ex_chk))\n" ++ "    (block body () (= (i1 i64) (l.add i (i 1))) (jump (hdr i1)))\n" ++ "    (block ex_chk () (br c0 ex_ref ex_alt))\n" ++ "    (block ex_ref () (= (vr val) (h.refine v (fact (kind vec))))\n" ++ "      (= (ln i64) (l.load (type i64) vr (i 3))) (= (r i64) (l.add k ln)) (ret r))\n" ++ "    (block ex_alt () (ret (i 0)))))\n"),
    S2 = ("(air-module r2_cs_pin2\n" ++ "  (func f_cs2 ((n i64) (c0 b1)) -> (i64)\n" ++ "    (attrs (effects read trap div noreturn) loop-opt)\n" ++ "    (block entry ((n i64) (c0 b1)) (jump (hdr (i 0))))\n" ++ "    (block hdr ((i i64)) (attrs loop-header)\n" ++ "      (= (k i64) (l.shl i (i 3))) (= (kv val) (l.fix.word k) (attr tag0 t))\n" ++ "      (= (cc b1) (l.lt i n)) (br cc body ex_chk))\n" ++ "    (block body () (= (i1 i64) (l.add i (i 1))) (jump (hdr i1)))\n" ++ "    (block ex_chk () (br c0 ex_ref ex_alt))\n" ++ "    (block ex_ref () (= (kr val) (h.refine kv (fact fix)))\n" ++ "      (= (kb i64) (l.val.bits kr)) (ret kb))\n" ++ "    (block ex_alt () (ret (i 0)))))\n"),
    case al_truthy(xa_air_r1_st_pass_ok_p(S1, "r2_cs_pin1", cs)) of
        true ->
            xa_air_r1_st_pass_ok_p(S2, "r2_cs_pin2", cs);
        false -> nil
    end.

%% Check `xa-air-opt-uiv2-fn-ex` preserves leading `h.refine` on exits/headers and rejects pinned uses of unboxed params.
xa_air_r1_st_uiv2_pin_ok_p() ->
    S1 = ("(air-module r2_u2_pin1\n" ++ "  (func f_u21 ((v val) (n val (fix)) (c0 b1)) -> (val)\n" ++ "    (attrs (effects read trap div noreturn) loop-opt)\n" ++ "    (block entry ((v val) (n val (fix)) (c0 b1)) (= (z val) (h.const (i 0)) (facts fix)) (jump (hdr z)))\n" ++ "    (block hdr ((bi val (fix))) (attrs loop-header)\n" ++ "      (= (ib i64) (l.val.bits bi)) (= (nb i64) (l.val.bits n)) (= (cc b1) (l.lt ib nb)) (br cc body ex_chk))\n" ++ "    (block body () (= (i8 i64) (l.add ib (i 8))) (= (ni val) (l.fix.word i8) (attr tag0 t)) (jump (hdr ni)))\n" ++ "    (block ex_chk () (br c0 ex_ref ex_alt))\n" ++ "    (block ex_ref () (= (vr val) (h.refine v (fact (kind vec)))) (= (ln i64) (l.load (type i64) vr (i 3))) (ret bi))\n" ++ "    (block ex_alt () (ret n))))\n"),
    S2 = ("(air-module r2_u2_pin2\n" ++ "  (func f_u22 ((v val) (n val (fix))) -> (val)\n" ++ "    (attrs (effects read trap div noreturn) loop-opt)\n" ++ "    (block entry ((v val) (n val (fix))) (= (z val) (h.const (i 0)) (facts fix)) (jump (hdr z)))\n" ++ "    (block hdr ((bi val (fix))) (attrs loop-header)\n" ++ "      (= (vr val) (h.refine v (fact (kind vec))))\n" ++ "      (= (ib i64) (l.val.bits bi)) (= (nb i64) (l.val.bits n)) (= (cc b1) (l.lt ib nb)) (br cc body done))\n" ++ "    (block body () (= (i8 i64) (l.add ib (i 8))) (= (ni val) (l.fix.word i8) (attr tag0 t)) (jump (hdr ni)))\n" ++ "    (block done () (ret n))))\n"),
    S3 = ("(air-module r2_u2_pin3\n" ++ "  (func f_u23 ((n val (fix)) (c0 b1)) -> (val)\n" ++ "    (attrs (effects read trap div noreturn) loop-opt)\n" ++ "    (block entry ((n val (fix)) (c0 b1)) (= (z val) (h.const (i 0)) (facts fix)) (jump (hdr z)))\n" ++ "    (block hdr ((bi val (fix))) (attrs loop-header)\n" ++ "      (= (ib i64) (l.val.bits bi)) (= (nb i64) (l.val.bits n)) (= (cc b1) (l.lt ib nb)) (br cc body ex_chk))\n" ++ "    (block body () (= (i8 i64) (l.add ib (i 8))) (= (ni val) (l.fix.word i8) (attr tag0 t)) (jump (hdr ni)))\n" ++ "    (block ex_chk () (br c0 ex_ref ex_alt))\n" ++ "    (block ex_ref () (= (br1 val) (h.refine bi (fact fix))) (ret br1))\n" ++ "    (block ex_alt () (ret n))))\n"),
    case al_truthy(xa_air_r1_st_pass_ok_p(S1, "r2_u2_pin1", u2)) of
        true ->
            case al_truthy(xa_air_r1_st_pass_ok_p(S2, "r2_u2_pin2", u2)) of
                true ->
                    xa_air_r1_st_pass_ok_p(S3, "r2_u2_pin3", u2);
                false -> nil
            end;
        false -> nil
    end.

%% Check `xa-air-pwf-chain-inst-p` rejects pinned `h.refine` ops from straight-line PWF store-chain cloning.
xa_air_r1_st_pwf_pin_ok_p() ->
    RefIns = xa_air_mk_inst([["r", "val"]], "h.refine", [[var, "v"], ['imm-fact', "fix"]], nil, nil, nil),
    (not al_truthy(xa_air_pwf_chain_inst_p(RefIns))).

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

