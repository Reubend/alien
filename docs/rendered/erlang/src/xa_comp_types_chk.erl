% [Alien pure view (erlang) | 103 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_gtyp_eval/5, xa_gtyp_cont/5, xa_gtyp_cont_at/5, xa_gtyp_chk_ret/5, xa_gtyp_chk_push_seq/4, xa_gtyp_chk_let_bnds/6, xa_gtyp_chk_test_only/4, xa_gtyp_chk_cond_cls/7, xa_gtyp_chk_push_tuple_elems/4, xa_gtyp_chk_case_cls/8, xa_gtyp_chk_push_any_list/3, xa_gtyp_chk_loop/3, xa_gtyp_fn_exp_p/2, xa_gtyp_chk_push_all/4, xa_gtyp_widened_p/1, xa_gtyp_alpha_eq_loop/3, xa_gtyp_stale_p/3, xa_gtyp_infer_round/16, xa_gtyp_infer_one/12, xa_gtyp_name_sym_set/3, xa_gtyp_name_set/2, xa_gtyp_infer_names/5, xa_gtyp_infer_names_idx/4, xa_gtyp_call_graph/6, xa_gtyp_add_callers/3, xa_gtyp_rdeps_loop/3, xa_gtyp_name_set_exact/2, xa_gtyp_topo_loop/6, xa_gtyp_widen_deps/4, xa_gtyp_infer_fix/18, xa_gtyp_list_has_pair_p/1, xa_gtyp_chk_defuns/9, xa_gtyp_chk_defuns_idx/14, xa_gtyp_index_all/7, xa_gtyp_build_mono/7, xa_gtyp_build_ft2_norm/6, xa_gtyp_index_raws/3, xa_gtyp_check_mod_lim/7, xa_gtyp_infer_mod/9, xa_typ_chk_chunk_worker/1, xa_typ_chk_mk_tasks/6, xa_typ_chk_all_ok_p/3, xa_typ_chk_defuns_par/6, xa_typ_chk_defuns/5, xa_typ_st_has_only_ho_p/1, xa_typ_table_empty_p/1, xa_inline_type_guard_base/3, xa_inline_type_guard_core/3, xa_inline_or_guard/4, xa_inline_norm_lam_type/3, xa_inline_type_guard_stmt/5, xa_wrap_lam_param_guards/4, xa_wrap_lam_mv_ret_loop/6, xa_lam_rt_tail_guard_kind/1, xa_wrap_lam_single_ret_guard/4, xa_wrap_lam_ret_guard/5, xa_strip_la_list/4, xa_strip_la_clauses/4, xa_strip_la_eval/4, xa_strip_la_cont/4, xa_rw_need_loop/4, xa_rw_need_push/3, xa_rw_need_step/5, xa_strip_la_need_expr/4, xa_strip_la_defuns/3, xa_strip_let_ann_mod/1, xa_strict_check_raw_type_loop/4, xa_strict_push_let_bnds/2, xa_strict_push_case_cls/2, xa_strict_push_cond_cls/2, xa_strict_check_body_loop/3, xa_strict_check_typed_binders/4, xa_strict_check_fn_params/4, xa_strict_check_fields/3, xa_strict_check_data_vars/3, xa_strict_check_user_types/2, xa_strict_check_user_taliases/2, xa_strict_check_defuns/3, xa_strict_check_mod/1, xa_infer_types_mod_chk_subset/2, xa_infer_types_mod_opts/3, xa_typ_gtyp_run_or_defer/8, xa_infer_types_mod_core/4, xa_infer_types_mod/1, xa_xif_merge_extft_loop/2, xa_xif_merge_extft/2, xa_gtyp_check_mod_lim_sub/8]).

%% Explicit-stack generic type evaluator implementing bidirectional HM inference, flow-sensitive narrowing,
%% `let*` generalization, `mv-let`/`values` destructuring, `case`/`cond` joins, and lambda inference.
xa_gtyp_eval(Expr, Env, Kstk, State, Dyn) ->
    case (Expr =:= nil orelse Expr =:= []) of
        true -> xa_gtyp_cont("nil", Env, Kstk, State, Dyn);
        false -> case is_float(Expr) of
            true -> xa_gtyp_cont("f64", Env, Kstk, State, Dyn);
            false -> case is_number(Expr) of
                true -> xa_gtyp_cont(xa_gtyp_int_lit_type(Expr), Env, Kstk, State, Dyn);
                false -> case is_list(Expr) of
                    true -> xa_gtyp_cont("str", Env, Kstk, State, Dyn);
                    false -> case is_atom(Expr) of
                        true -> Sr = xa_gtyp_eval_sym(Expr, Env, State, Dyn),
                        xa_gtyp_cont(al_car(Sr), Env, Kstk, State, al_cdr(Sr));
                        false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                            true -> xa_gtyp_cont(nil, Env, Kstk, State, Dyn);
                            false -> Hd = al_car(Expr),
                            Args = al_cdr(Expr),
                            case al_null(is_atom(Hd)) of
                                true -> xa_gtyp_eval(Hd, Env, al_cons(al_vec([0, "", Expr, nil, Args, Env]), Kstk), State, Dyn);
                                false ->
                                    case Hd of
                                        quote -> Qr = xa_gtyp_quote_eval(al_car(Args), nil, Dyn),
                                        xa_gtyp_cont(al_car(Qr), Env, Kstk, State, al_cdr(Qr));
                                        AlCase_1 when AlCase_1 =:= progn; AlCase_1 =:= 'with-arena' -> case (Args =:= nil orelse Args =:= []) of
                                            true -> xa_gtyp_cont(nil, Env, Kstk, State, Dyn);
                                            false -> case al_null(al_cdr(Args)) of
                                                true -> xa_gtyp_eval(al_car(Args), Env, Kstk, State, Dyn);
                                                false -> xa_gtyp_eval(
                                                    al_car(Args),
                                                    Env,
                                                    al_cons(al_vec([4, xa_gtyp_push_pairs_env(al_cdr(Args), Env), true, nil]), Kstk),
                                                    State,
                                                    Dyn
                                                )
                                            end
                                        end;
                                        AlCase_2 when AlCase_2 =:= 'let'; AlCase_2 =:= 'let*' -> Bnds = al_car(Args),
                                        Body = al_cdr(Args),
                                        case (Body =:= nil orelse Body =:= []) of
                                            true -> xa_gtyp_cont(nil, Env, Kstk, State, Dyn);
                                            false ->
                                                Bprog = xa_mac_mk_progn(Body),
                                                case (Bnds =:= nil orelse Bnds =:= []) of
                                                    true -> xa_gtyp_eval(Bprog, Env, Kstk, State, Dyn);
                                                    false ->
                                                        B0 = al_car(Bnds),
                                                        V0 = al_str(xa_mac_bnd_var(B0)),
                                                        R0 = al_nth(1, B0),
                                                        Bgid = al_cdr(Dyn),
                                                        Fr = case (Hd =:= 'let*') of
                                                            true -> al_vec([3, V0, al_cdr(Bnds), Bprog, Env, Bgid, R0]);
                                                            false -> al_vec([2, V0, al_cdr(Bnds), Bprog, Env, Env, Bgid, R0])
                                                        end,
                                                        xa_gtyp_eval(R0, Env, al_cons(Fr, Kstk), State, Dyn)
                                                end
                                        end;
                                        'mv-let' -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                            true -> xa_gtyp_cont(nil, Env, Kstk, State, Dyn);
                                            false ->
                                                xa_gtyp_eval(
                                                    al_nth(1, Args),
                                                    Env,
                                                    al_cons(al_vec([14, al_car(Args), al_cdr(al_cdr(Args)), Env]), Kstk),
                                                    State,
                                                    Dyn
                                                )
                                        end;
                                        lambda -> xa_gtyp_eval_lambda_arm(Args, Env, Kstk, State, Dyn);
                                        values -> case (Args =:= nil orelse Args =:= []) of
                                            true -> xa_gtyp_cont(["values", nil], Env, Kstk, State, Dyn);
                                            false -> case al_null(al_cdr(Args)) of
                                                true -> xa_gtyp_eval(al_car(Args), Env, Kstk, State, Dyn);
                                                false -> xa_gtyp_eval(al_car(Args), Env, al_cons(al_vec([13, nil, al_cdr(Args), Env]), Kstk), State, Dyn)
                                            end
                                        end;
                                        future -> case (is_list(Args) andalso Args =/= []) of
                                            true ->
                                                _Wp = xa_gtyp_chk_worker_eff(
                                                    "future",
                                                    xa_gtyp_lam_eff_body([al_car(Args)], Env, State, al_car(Dyn)),
                                                    State
                                                ),
                                                xa_gtyp_eval(al_car(Args), Env, al_cons(al_vec([15, Env]), Kstk), State, Dyn);
                                            false -> xa_gtyp_cont("future", Env, Kstk, State, Dyn)
                                        end;
                                        'if' -> case (Args =:= nil orelse Args =:= []) of
                                            true -> xa_gtyp_cont(nil, Env, Kstk, State, Dyn);
                                            false -> case (not al_pairp(al_cdr(Args))) of
                                                true -> xa_gtyp_eval(
                                                    al_car(Args),
                                                    Env,
                                                    al_cons(al_vec([4, xa_gtyp_push_pairs_env(al_cdr(Args), Env), nil, nil]), Kstk),
                                                    State,
                                                    Dyn
                                                );
                                                false -> case al_null(al_cdr(al_cdr(Args))) of
                                                    true -> xa_gtyp_eval(
                                                        al_car(Args),
                                                        Env,
                                                        al_cons(al_vec([5, [al_car(Args), al_car(al_cdr(Args)), nil], Env, true]), Kstk),
                                                        State,
                                                        Dyn
                                                    );
                                                    false -> case (al_pairp(al_cdr(al_cdr(Args))) andalso al_null(al_cdr(al_cdr(al_cdr(Args))))) of
                                                        true -> xa_gtyp_eval(al_car(Args), Env, al_cons(al_vec([5, Args, Env, nil]), Kstk), State, Dyn);
                                                        false -> xa_gtyp_eval(
                                                            al_car(Args),
                                                            Env,
                                                            al_cons(al_vec([4, xa_gtyp_push_pairs_env(al_cdr(Args), Env), nil, nil]), Kstk),
                                                            State,
                                                            Dyn
                                                        )
                                                    end
                                                end
                                            end
                                        end;
                                        'cond' -> xa_gtyp_eval_cond(Args, Env, nil, "__err__", Kstk, State, Dyn, nil);
                                        'case' -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                            true -> xa_gtyp_cont(nil, Env, Kstk, State, Dyn);
                                            false ->
                                                Scrut = al_car(Args),
                                                _Lchk = case ((is_list(Scrut) andalso Scrut =/= []) andalso (al_car(Scrut) =:= 'if')) of
                                                    true -> xa_mty_chk_legacy_case(Scrut, al_cdr(Args), Env, State, Dyn);
                                                    false -> true
                                                end,
                                                Hasdef = xa_gtyp_case_has_def_p(al_cdr(Args), nil),
                                                xa_gtyp_eval(Scrut, Env, al_cons(al_vec([8, Scrut, al_cdr(Args), Hasdef, Env]), Kstk), State, Dyn)
                                        end;
                                        'and' -> case (Args =:= nil orelse Args =:= []) of
                                            true -> xa_gtyp_cont("bool", Env, Kstk, State, Dyn);
                                            false -> case al_null(al_cdr(Args)) of
                                                true -> xa_gtyp_eval(al_car(Args), Env, al_cons(al_vec([9, Env, nil]), Kstk), State, Dyn);
                                                false -> _Lchk_1 = case (al_pairp(al_car(Args)) andalso
                                                    is_atom(al_car(al_car(Args))) andalso
                                                    (al_str(al_car(al_car(Args))) =:= "__xa_plain_vec_p")) of
                                                    true -> xa_mty_chk_legacy_and(Expr, Env, State, Dyn);
                                                    false -> true
                                                end,
                                                Items = xa_gtyp_short_circuit_items(Args, true, Env, State, Dyn, nil),
                                                xa_gtyp_eval(
                                                    al_car(Args),
                                                    Env,
                                                    al_cons(al_vec([4, al_cdr(Items), true, al_vec([9, Env, true])]), Kstk),
                                                    State,
                                                    Dyn
                                                )
                                            end
                                        end;
                                        'or' -> case (Args =:= nil orelse Args =:= []) of
                                            true -> xa_gtyp_cont("nil", Env, Kstk, State, Dyn);
                                            false ->
                                                Items_1 = xa_gtyp_short_circuit_items(Args, nil, Env, State, Dyn, nil),
                                                xa_gtyp_eval(
                                                    al_car(Args),
                                                    Env,
                                                    al_cons(al_vec([1, "__err__", al_cdr(Items_1), 'or']), Kstk),
                                                    State,
                                                    Dyn
                                                )
                                        end;
                                        AlCase_3 when AlCase_3 =:= 'catch-return'; AlCase_3 =:= 'return-val' -> xa_gtyp_eval_escape(al_str(Hd), Args, Env, Kstk, State, Dyn);
                                        _ -> xa_gtyp_eval_else_arm(Hd, Args, Expr, Env, Kstk, State, Dyn)
                                    end
                            end
                        end
                    end
                end
            end
        end
    end.

%% `xa-gtyp-eval` symbol case helper: resolves a variable reference against the lexical env (instantiating a bound
%% generic type), returns `bool` for `t`, and otherwise looks up a function reference.
% local
xa_gtyp_eval_sym(Expr, Env, State, Dyn) ->
    Nm = al_str(Expr),
    Bh = xa_avl_get(Nm, al_car(Env)),
    case (not (Bh =:= nil orelse Bh =:= [])) of
        true -> Typ = al_cdr(Bh),
        case (Typ =:= nil orelse Typ =:= []) of
            true -> al_cons(nil, Dyn);
            false -> xa_gtyp_env_lookup_inst(Typ, Dyn)
        end;
        false -> case (Expr =:= true) of
            true -> al_cons("bool", Dyn);
            false -> _N = xa_nt_chk_pred_value(Nm, al_at(State, 3)),
            xa_gtyp_fn_ref_type(Nm, State, Dyn)
        end
    end.

%% `xa-gtyp-eval` `lambda` arm helper: allocates fresh param uvars, computes the body effect, and directly tail-calls
%% `xa-gtyp-cont` with the computed `(fn ...)` value when the lambda has a declared return, else tail-calls
%% `xa-gtyp-eval` on the body under a vec-6 continuation frame that mints the function type on exit.
% local
xa_gtyp_eval_lambda_arm(Args, Env, Kstk, State, Dyn) ->
    Lh = xa_parse_lambda_hdr(Args),
    Rawps = al_nth(0, Lh),
    Hasret = al_nth(2, Lh),
    Rawret = al_nth(3, Lh),
    Lbody = al_nth(4, Lh),
    case (Lbody =:= nil orelse Lbody =:= []) of
        true -> xa_gtyp_cont(["fn", xa_gtyp_mk_nils(xa_list_len(Rawps), nil), nil], Env, Kstk, State, Dyn);
        false ->
            IsCallArg = ((is_list(Kstk) andalso Kstk =/= []) andalso
                (al_at(al_car(Kstk), 0) =:= 0) andalso
                ((not (al_at(al_car(Kstk), 1) =:= "")) orelse al_pairp(al_at(al_car(Kstk), 3)))),
            Al = xa_gtyp_alloc_lam_params(Rawps, Env, al_cdr(Dyn), nil, State, (not al_truthy(IsCallArg))),
            Nenv = al_nth(0, Al),
            Puvs = al_nth(1, Al),
            Dyn1 = al_cons(al_car(Dyn), al_nth(2, Al)),
            Leff = xa_gtyp_lam_eff_body(Lbody, Nenv, State, al_car(Dyn1)),
            case al_truthy(Hasret) of
                true ->
                    _Rv = xa_gtyp_validate_body_type(Rawret, State),
                    Declret = xa_gtyp_raw_eval(Rawret, al_at(State, 7), al_at(State, 3), nil),
                    Dyn2 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(Lbody, Nenv, Declret, nil), State, Dyn1),
                    Subst2 = al_car(Dyn2),
                    Rparams = xa_gtyp_resolve_list(Puvs, Subst2, nil),
                    Rret = xa_gtyp_resolve_eval(Declret, Subst2, nil),
                    Cparams = xa_gtyp_clean_orphan_uvs(Puvs, Rparams, al_cons(Rret, Rparams), Subst2, nil),
                    xa_gtyp_cont(xa_gtyp_mk_fn(Cparams, Rret, Leff), Env, Kstk, State, Dyn2);
                false -> xa_gtyp_eval(xa_mac_mk_progn(Lbody), Nenv, al_cons(al_vec([6, Env, Puvs, Leff]), Kstk), State, Dyn1)
            end
    end.

%% `xa-gtyp-eval` `(else)` arm helper: handles `__xa_vec_lit`, `__xa_uniq`/`__xa_while`/`__xa_setq`, bare `xa-try`
%% (0-arg thunk), nullary calls, and then folds up to three atom arguments into the call site, directly tail-calling
%% `xa-gtyp-cont` / `xa-gtyp-eval` / `xa-gtyp-apply-call` / `xa-gtyp-eval-uniq` / `xa-gtyp-eval-discard-args` to
%% keep the explicit-stack CEK evaluator in O(1) native stack space (zero wrapper cons/vec allocations).
% local
xa_gtyp_eval_else_arm(Hd, Args, Expr, Env, Kstk, State, Dyn) ->
    Hn = al_str(Hd),
    case (Hn =:= "__xa_vec_lit") of
        true -> Qr = case al_truthy(xa_typ_nullary_adt_literal(Args, al_at(State, 0), al_at(State, 3))) of
            true -> xa_gtyp_eval_vec("vec", Args, ["i64"], State, Dyn);
            false -> xa_gtyp_quote_eval(Expr, nil, Dyn)
        end,
        xa_gtyp_cont(al_car(Qr), Env, Kstk, State, al_cdr(Qr));
        false -> case (Hn =:= "__xa_uniq") of
            true -> xa_gtyp_eval_uniq(Args, Env, Kstk, State, Dyn);
            false -> case (Hn =:= "__xa_while") of
                true -> xa_gtyp_eval_discard_args(Args, Env, Kstk, State, Dyn);
                false -> case (Hn =:= "__xa_setq") of
                    true -> case al_pairp(al_cdr(Args)) of
                        true -> xa_gtyp_eval(al_nth(1, Args), Env, Kstk, State, Dyn);
                        false -> xa_gtyp_cont(nil, Env, Kstk, State, Dyn)
                    end;
                    false -> case (((Hn =:= "xa-try") orelse (Hn =:= "__xa_b_xa-try")) andalso
                        al_null(xa_sb_has_p(Hn, al_car(Env))) andalso
                        al_null(xa_sb_has_p(Hn, al_at(State, 1))) andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        al_null(al_cdr(Args)) andalso
                        al_pairp(al_car(Args)) andalso
                        is_atom(al_car(al_car(Args))) andalso
                        (al_str(al_car(al_car(Args))) =:= "lambda")) of
                        true -> Lps = case al_pairp(al_cdr(al_car(Args))) of
                            true -> al_nth(1, al_car(Args));
                            false -> nil
                        end,
                        case (is_list(Lps) andalso Lps =/= []) of
                            true -> error(("Type error in " ++ (al_at(State, 0) ++ (": xa-try expects a 0-argument thunk, got " ++ (al_str(xa_list_len(Lps)) ++ "-arg lambda")))));
                            false -> xa_gtyp_eval(al_car(Args), Env, al_cons(al_vec([12, "vec", Env, "xa-try"]), Kstk), State, Dyn)
                        end;
                        false -> case (Args =:= nil orelse Args =:= []) of
                            true -> xa_gtyp_apply_call(Hn, nil, nil, Env, Kstk, State, Dyn);
                            false -> case al_null(al_at(State, 8)) of
                                true -> xa_gtyp_eval_fold_atoms(Hn, Args, Env, Kstk, State, Dyn);
                                false -> xa_gtyp_eval(
                                    al_car(Args),
                                    Env,
                                    al_cons(al_vec([0, Hn, Args, nil, al_cdr(Args), Env]), Kstk),
                                    State,
                                    Dyn
                                )
                            end
                        end
                    end
                end
            end
        end
    end.

%% Peels off up to three leading atom arguments, folding their types directly into the call site to short-circuit the
%% continuation stack; the first non-atom argument becomes the next eval target (tail-call `xa-gtyp-eval`), else the
%% fully folded call fires (tail-call `xa-gtyp-apply-call`) so the explicit-stack CEK evaluator stays O(1) native stack.
% local
xa_gtyp_eval_fold_atoms(Hn, Args, Env, Kstk, State, Dyn) ->
    Lex = al_car(Env),
    A0 = al_car(Args),
    R1 = al_cdr(Args),
    V0 = xa_gtyp_try_atom_val(A0, Lex),
    case (V0 =:= nil orelse V0 =:= []) of
        true -> xa_gtyp_eval(A0, Env, al_cons(al_vec([0, Hn, Args, nil, R1, Env]), Kstk), State, Dyn);
        false -> case (R1 =:= nil orelse R1 =:= []) of
            true -> xa_gtyp_apply_call(Hn, Args, [al_cdr(V0)], Env, Kstk, State, Dyn);
            false -> A1 = al_car(R1),
            R2 = al_cdr(R1),
            V1 = xa_gtyp_try_atom_val(A1, Lex),
            case (V1 =:= nil orelse V1 =:= []) of
                true -> xa_gtyp_eval(A1, Env, al_cons(al_vec([0, Hn, Args, [al_cdr(V0)], R2, Env]), Kstk), State, Dyn);
                false -> case (R2 =:= nil orelse R2 =:= []) of
                    true -> xa_gtyp_apply_call(Hn, Args, [al_cdr(V0), al_cdr(V1)], Env, Kstk, State, Dyn);
                    false -> A2 = al_car(R2),
                    R3 = al_cdr(R2),
                    V2 = xa_gtyp_try_atom_val(A2, Lex),
                    case (V2 =:= nil orelse V2 =:= []) of
                        true -> xa_gtyp_eval(
                            A2,
                            Env,
                            al_cons(al_vec([0, Hn, Args, [al_cdr(V1), al_cdr(V0)], R3, Env]), Kstk),
                            State,
                            Dyn
                        );
                        false -> case (R3 =:= nil orelse R3 =:= []) of
                            true -> xa_gtyp_apply_call(Hn, Args, [al_cdr(V0), al_cdr(V1), al_cdr(V2)], Env, Kstk, State, Dyn);
                            false -> xa_gtyp_eval(
                                al_car(R3),
                                Env,
                                al_cons(al_vec([0, Hn, Args, [al_cdr(V2), al_cdr(V1), al_cdr(V0)], al_cdr(R3), Env]), Kstk),
                                State,
                                Dyn
                            )
                        end
                    end
                end
            end
        end
    end.

%% Continuation machine for `xa-gtyp-eval` managing call args, branch joins, `let*` scoping, `case`/`cond`
%% arms, and `setq` checks; each result type is first charged to the sandbox work clock (`xa-gtyp-charge`).
xa_gtyp_cont(Val, Env, Kstk, State, Dyn) ->
    Wlim = al_at(State, 8),
    xa_gtyp_cont_at(
        Val,
        Env,
        Kstk,
        State,
        case (Wlim =:= nil orelse Wlim =:= []) of
            true -> Dyn;
            false -> xa_gtyp_charge(Val, Wlim, Dyn)
        end
    ).

%% Continuation dispatcher of `xa-gtyp-cont` once the sub-expression result has been charged to the work clock. A
%% kind-12 frame `(vec 12 type env hn)` takes a value that escapes into `any` (an `xa-try` thunk, the value a
%% `catch-return` or `return-val` hands over), checks it as an `any` argument of `hn` and continues with `type`.
xa_gtyp_cont_at(Val, Env, Kstk, State, Dyn) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> al_cons(Val, Dyn);
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_at(Fr, 0),
            case Kind of
                0 -> Done = al_at(Fr, 3),
                Todo = al_at(Fr, 4),
                Oenv = al_at(Fr, 5),
                Hn = al_at(Fr, 1),
                ArgsOrig = al_at(Fr, 2),
                case (Todo =:= nil orelse Todo =:= []) of
                    true ->
                        Vals = case (Done =:= nil orelse Done =:= []) of
                            true -> [Val];
                            false -> case al_null(al_cdr(Done)) of
                                true -> [al_car(Done), Val];
                                false -> xa_rev_prepend(Done, [Val])
                            end
                        end,
                        xa_gtyp_apply_call(Hn, ArgsOrig, Vals, Oenv, Rem, State, Dyn);
                    false ->
                        xa_gtyp_eval(
                            al_car(Todo),
                            Oenv,
                            al_cons(al_vec([0, Hn, ArgsOrig, al_cons(Val, Done), al_cdr(Todo), Oenv]), Rem),
                            State,
                            Dyn
                        )
                end;
                1 -> xa_gtyp_cont_at_1(Val, Env, Fr, Rem, State, Dyn);
                2 -> xa_gtyp_cont_at_2(Val, Fr, Rem, State, Dyn);
                3 -> xa_gtyp_cont_at_3(Val, Fr, Rem, State, Dyn);
                4 -> Todo_1 = al_at(Fr, 1),
                Keep = al_at(Fr, 2),
                After = al_at(Fr, 3),
                case (Todo_1 =:= nil orelse Todo_1 =:= []) of
                    true ->
                        case (not (After =:= nil orelse After =:= [])) of
                            true -> xa_gtyp_cont(Val, Env, al_cons(After, Rem), State, Dyn);
                            false ->
                                xa_gtyp_cont(
                                    case al_truthy(Keep) of
                                        true -> Val;
                                        false -> nil
                                    end,
                                    Env,
                                    Rem,
                                    State,
                                    Dyn
                                )
                        end;
                    false ->
                        Nx = al_car(Todo_1),
                        case (al_null(al_cdr(Todo_1)) andalso al_truthy(Keep) andalso (After =:= nil orelse After =:= [])) of
                            true -> xa_gtyp_eval(al_car(Nx), al_cdr(Nx), Rem, State, Dyn);
                            false ->
                                xa_gtyp_eval(
                                    al_car(Nx),
                                    al_cdr(Nx),
                                    al_cons(al_vec([4, al_cdr(Todo_1), Keep, After]), Rem),
                                    State,
                                    Dyn
                                )
                        end
                end;
                5 -> Args = al_at(Fr, 1),
                Oenv_1 = al_at(Fr, 2),
                Snil = al_at(Fr, 3),
                C0 = al_car(Args),
                E1 = al_nth(1, Args),
                E2 = al_nth(2, Args),
                Yes = xa_gtyp_f64_test_env(C0, true, Oenv_1, State, al_car(Dyn)),
                No = xa_gtyp_f64_test_env(C0, nil, Oenv_1, State, al_car(Dyn)),
                Tenv = case al_truthy(Yes) of
                    true -> xa_gtyp_if_then_env(C0, al_cdr(Yes), State, Dyn);
                    false -> nil
                end,
                Eenv = case al_truthy(No) of
                    true -> xa_gtyp_if_else_env(C0, al_cdr(No), State, Dyn);
                    false -> nil
                end,
                case (Yes =:= nil orelse Yes =:= []) of
                    true -> case al_truthy(No) of
                        true -> xa_gtyp_eval(E2, Eenv, Rem, State, Dyn);
                        false -> xa_gtyp_cont("__err__", Env, Rem, State, Dyn)
                    end;
                    false -> case (No =:= nil orelse No =:= []) of
                        true -> xa_gtyp_eval(E1, Tenv, Rem, State, Dyn);
                        false -> xa_gtyp_eval(
                            E1,
                            Tenv,
                            al_cons(al_vec([
                                1,
                                "__err__",
                                [al_cons(E2, Eenv)],
                                case al_truthy(Snil) of
                                    true -> if2;
                                    false -> true
                                end
                            ]), Rem),
                            State,
                            Dyn
                        )
                    end
                end;
                6 -> Oenv_2 = al_at(Fr, 1),
                Puvs = al_at(Fr, 2),
                Leff = al_at(Fr, 3),
                Subst = al_car(Dyn),
                Rparams = xa_gtyp_resolve_list(Puvs, Subst, nil),
                Rret = case (Val =:= "__err__") of
                    true -> nil;
                    false -> xa_gtyp_resolve_eval(Val, Subst, nil)
                end,
                Cparams = xa_gtyp_clean_orphan_uvs(Puvs, Rparams, al_cons(Rret, Rparams), Subst, nil),
                xa_gtyp_cont(xa_gtyp_mk_fn(Cparams, Rret, Leff), Oenv_2, Rem, State, Dyn);
                7 -> xa_gtyp_cont_at_7(Val, Fr, Rem, State, Dyn);
                8 -> Scrut = al_at(Fr, 1),
                Cls = al_at(Fr, 2),
                Hasdef = xa_sym_case_chk_eval(Scrut, xa_gtyp_deref(Val, al_car(Dyn)), Cls, al_at(Fr, 3), al_at(State, 6)),
                Oenv_3 = al_at(Fr, 4),
                Arms = xa_gtyp_push_case_items(Scrut, Cls, Oenv_3, State, Dyn, nil),
                case (Arms =:= nil orelse Arms =:= []) of
                    true -> xa_gtyp_cont(nil, Oenv_3, Rem, State, Dyn);
                    false ->
                        A0 = al_car(Arms),
                        xa_gtyp_eval(
                            al_car(A0),
                            al_cdr(A0),
                            al_cons(al_vec([1, "__err__", al_cdr(Arms), Hasdef]), Rem),
                            State,
                            Dyn
                        )
                end;
                10 -> Vnm = al_at(Fr, 1),
                Vexp = al_at(Fr, 2),
                Oenv_4 = al_at(Fr, 3),
                _Bc = case (Val =:= "__err__") of
                    true -> true;
                    false -> xa_gtrec_chk_binder_cast(Val, Vexp, al_car(Dyn), "setq")
                end,
                case ((Val =:= "__err__") orelse
                    ((Val =:= nil orelse Val =:= []) andalso al_null(xa_gtyp_eff_cast_bad_p(Vexp, al_car(Dyn))))) of
                    true -> xa_gtyp_cont(Val, Oenv_4, Rem, State, Dyn);
                    false ->
                        Ur = xa_gtyp_compat_one(Val, Vexp, Dyn),
                        case al_truthy(al_car(Ur)) of
                            true -> xa_gtyp_cont(Val, Oenv_4, Rem, State, al_cdr(Ur));
                            false -> error(("Type error in " ++ (al_at(State, 0) ++ (": setq " ++ (Vnm ++ (" expected " ++ (xa_gtyp_fmt_eval(Vexp, al_car(Dyn), nil) ++ (", got " ++ xa_gtyp_fmt_eval(Val, al_car(Dyn), nil)))))))))
                        end
                end;
                11 -> xa_gtyp_cont_at_11(Val, Fr, Rem, State, Dyn);
                12 -> xa_gtyp_cont_at_12(Val, Fr, Rem, State, Dyn);
                13 -> Ndone = al_cons(xa_gtyp_primary_type(Val, al_car(Dyn)), al_at(Fr, 1)),
                Todo_2 = al_at(Fr, 2),
                Oenv_5 = al_at(Fr, 3),
                case (Todo_2 =:= nil orelse Todo_2 =:= []) of
                    true -> xa_gtyp_cont(["values", lists:reverse(Ndone)], Oenv_5, Rem, State, Dyn);
                    false ->
                        xa_gtyp_eval(
                            al_car(Todo_2),
                            Oenv_5,
                            al_cons(al_vec([13, Ndone, al_cdr(Todo_2), Oenv_5]), Rem),
                            State,
                            Dyn
                        )
                end;
                14 -> Vars = al_at(Fr, 1),
                Body = al_at(Fr, 2),
                Oenv_6 = al_at(Fr, 3),
                Br = xa_gtyp_bind_mvlet(Vars, Val, Oenv_6, State, Dyn),
                Nenv = al_car(Br),
                Dyn1 = al_cdr(Br),
                case (Body =:= nil orelse Body =:= []) of
                    true -> xa_gtyp_cont(nil, Oenv_6, Rem, State, Dyn1);
                    false -> xa_gtyp_eval(xa_mac_mk_progn(Body), Nenv, Rem, State, Dyn1)
                end;
                15 -> xa_gtyp_cont(
                    ["g", "future", [xa_gtyp_primary_type(Val, al_car(Dyn))]],
                    al_at(Fr, 1),
                    Rem,
                    State,
                    Dyn
                );
                _ -> Dval = xa_gtyp_deref_raw(Val, al_car(Dyn)),
                Multi = al_at(Fr, 2),
                case ((Dval =:= "bool") orelse (Dval =:= "nil")) of
                    true -> xa_gtyp_cont("bool", al_at(Fr, 1), Rem, State, Dyn);
                    false -> case (al_truthy(Multi) andalso al_truthy(xa_gtyp_ea_p(Dval))) of
                        true -> xa_gtyp_cont(["ea"], al_at(Fr, 1), Rem, State, Dyn);
                        false -> case (al_truthy(Multi) andalso al_truthy(xa_gtyp_ja_p(Dval))) of
                            true -> xa_gtyp_cont(xa_gtyp_mk_ja([Dval, "nil"]), al_at(Fr, 1), Rem, State, Dyn);
                            false -> case (al_truthy(Multi) andalso
                                (not (Dval =:= nil orelse Dval =:= [])) andalso
                                (not (Dval =:= "__err__"))) of
                                true -> xa_gtyp_cont(xa_gtyp_mk_opt_k(Dval, true), al_at(Fr, 1), Rem, State, Dyn);
                                false -> xa_gtyp_cont(
                                    case al_truthy(Multi) of
                                        true -> nil;
                                        false -> Val
                                    end,
                                    al_at(Fr, 1),
                                    Rem,
                                    State,
                                    Dyn
                                )
                            end
                        end
                    end
                end
            end
    end.

%% `cont-at` kind-1 frame (branch join): widens `or` operands, joins the per-branch value into `nacc` with the current
%% strictness mode, and either finalizes (last branch, preserving non-exhaustive obligations/provenance via
%% `xa-gtyp-join-nonexh`) or evaluates the next queued branch.
% local
xa_gtyp_cont_at_1(Val, Env, Fr, Rem, State, Dyn) ->
    Todo = al_at(Fr, 2),
    Keep = al_at(Fr, 3),
    Jval = case ((Keep =:= 'or') andalso (not (Todo =:= nil orelse Todo =:= []))) of
        true ->
            Dv = xa_gtyp_deref_raw(Val, al_car(Dyn)),
            case (Dv =:= "nil") of
                true -> "__err__";
                false -> case al_truthy(xa_gtyp_ja_p(Dv)) of
                    true -> xa_gtyp_ja_strip_nil(Dv);
                    false -> case ((is_list(Dv) andalso Dv =/= []) andalso (al_car(Dv) =:= "?")) of
                        true -> al_nth(1, Dv);
                        false -> Val
                    end
                end
            end;
        false -> Val
    end,
    StrictP = case al_at(State, 10) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Keep =:= if2) orelse ((Keep =:= 'or') andalso (Todo =:= nil orelse Todo =:= [])))
    end,
    Jr = xa_gtyp_join2_strict(al_at(Fr, 1), Jval, Dyn, StrictP),
    Nacc = al_car(Jr),
    Dyn1 = al_cdr(Jr),
    case (Todo =:= nil orelse Todo =:= []) of
        true ->
            xa_gtyp_cont(
                case al_truthy(Keep) of
                    true ->
                        case (Nacc =:= nil orelse Nacc =:= []) of
                            true -> nil;
                            false -> Nacc
                        end;
                    false -> xa_gtyp_join_nonexh(Nacc, al_car(Dyn1))
                end,
                Env,
                Rem,
                State,
                Dyn1
            );
        false ->
            Nx = al_car(Todo),
            xa_gtyp_eval(
                al_car(Nx),
                al_cdr(Nx),
                al_cons(al_vec([1, Nacc, al_cdr(Todo), Keep]), Rem),
                State,
                Dyn1
            )
    end.

%% `cont-at` kind-2 frame (`let` binding): computes the binding's type from the just-evaluated rhs, extends `cenv`
%% via `xa-gtyp-env-put-alias`, and either evaluates the body or steps to the next binding under `oenv`.
% local
xa_gtyp_cont_at_2(Val, Fr, Rem, State, Dyn) ->
    Vn = al_at(Fr, 1),
    Btodo = al_at(Fr, 2),
    Bprog = al_at(Fr, 3),
    Oenv = al_at(Fr, 4),
    Cenv = al_at(Fr, 5),
    Bgid = al_at(Fr, 6),
    Rhs0 = al_at(Fr, 7),
    Mset = al_at(State, 4),
    Pval = xa_gtyp_primary_type(Val, al_car(Dyn)),
    Btyp = xa_gtyp_bind_val_type(Vn, Pval, Bgid, Mset, al_car(Dyn), State),
    Nenv = xa_vlu_env_bind_len(
        Vn,
        Rhs0,
        Oenv,
        Mset,
        State,
        al_car(Dyn),
        xa_gtyp_env_put_alias(Vn, Btyp, Rhs0, Oenv, Mset, Cenv)
    ),
    case (Btodo =:= nil orelse Btodo =:= []) of
        true -> xa_gtyp_eval(Bprog, Nenv, Rem, State, Dyn);
        false ->
            Bn = al_car(Btodo),
            Nvn = al_str(xa_mac_bnd_var(Bn)),
            Nrhs = al_nth(1, Bn),
            xa_gtyp_eval(
                Nrhs,
                Oenv,
                al_cons(al_vec([2, Nvn, al_cdr(Btodo), Bprog, Oenv, Nenv, al_cdr(Dyn), Nrhs]), Rem),
                State,
                Dyn
            )
    end.

%% `cont-at` kind-3 frame (`let*` binding): like kind 2 but each next rhs is evaluated under the extended `nenv`.
% local
xa_gtyp_cont_at_3(Val, Fr, Rem, State, Dyn) ->
    Vn = al_at(Fr, 1),
    Btodo = al_at(Fr, 2),
    Bprog = al_at(Fr, 3),
    Cenv = al_at(Fr, 4),
    Bgid = al_at(Fr, 5),
    Rhs0 = al_at(Fr, 6),
    Mset = al_at(State, 4),
    Pval = xa_gtyp_primary_type(Val, al_car(Dyn)),
    Btyp = xa_gtyp_bind_val_type(Vn, Pval, Bgid, Mset, al_car(Dyn), State),
    Nenv = xa_vlu_env_bind_len(
        Vn,
        Rhs0,
        Cenv,
        Mset,
        State,
        al_car(Dyn),
        xa_gtyp_env_put_alias(Vn, Btyp, Rhs0, Cenv, Mset, Cenv)
    ),
    case (Btodo =:= nil orelse Btodo =:= []) of
        true -> xa_gtyp_eval(Bprog, Nenv, Rem, State, Dyn);
        false ->
            Bn = al_car(Btodo),
            Nvn = al_str(xa_mac_bnd_var(Bn)),
            Nrhs = al_nth(1, Bn),
            xa_gtyp_eval(
                Nrhs,
                Nenv,
                al_cons(al_vec([3, Nvn, al_cdr(Btodo), Bprog, Nenv, al_cdr(Dyn), Nrhs]), Rem),
                State,
                Dyn
            )
    end.

%% `cont-at` kind-7 frame (`cond` arm continuation): joins the just-finished test's result into `tacc` (preserving
%% join-synthesized `"ja"` provenance), decides whether the fallthrough is closed, and either runs the next clause or
%% finalizes via `xa-gtyp-join-cond-arms`.
% local
xa_gtyp_cont_at_7(Val, Fr, Rem, State, Dyn) ->
    Cls = al_at(Fr, 1),
    Oenv = al_at(Fr, 2),
    Arms = al_at(Fr, 3),
    Oexh = al_at(Fr, 4),
    Tacc = al_at(Fr, 5),
    Cl = al_car(Cls),
    Test = al_car(Cl),
    Isdef = xa_typ_cond_catch_all_p(Test, al_car(Oenv), al_at(State, 1)),
    Branch = xa_gtyp_f64_test_env(Test, true, Oenv, State, al_car(Dyn)),
    Next = xa_gtyp_f64_test_env(Test, nil, Oenv, State, al_car(Dyn)),
    Tenv = case al_truthy(Branch) of
        true -> xa_gtyp_if_then_env(Test, al_cdr(Branch), State, Dyn);
        false -> nil
    end,
    Eenv = case al_truthy(Next) of
        true -> xa_gtyp_if_else_env(Test, al_cdr(Next), State, Dyn);
        false -> nil
    end,
    Tonly = case al_truthy(Branch) of true -> al_null(al_cdr(Cl)); false -> nil end,
    Narms = case (al_truthy(Branch) andalso (not al_truthy(Tonly))) of
        true -> al_cons(al_cons(xa_mac_mk_progn(al_cdr(Cl)), Tenv), Arms);
        false -> Arms
    end,
    StrictP = al_at(State, 10),
    Dt = xa_gtyp_deref_raw(xa_gtyp_primary_type(Val, al_car(Dyn)), al_car(Dyn)),
    Vt0 = case al_truthy(Isdef) of
        true -> "bool";
        false -> case al_truthy(xa_gtyp_ja_p(Dt)) of
            true -> xa_gtyp_ja_strip_nil(Dt);
            false -> case ((is_list(Dt) andalso Dt =/= []) andalso (al_car(Dt) =:= "?") andalso al_pairp(al_cdr(Dt))) of
                true -> xa_gtyp_deref_raw(al_nth(1, Dt), al_car(Dyn));
                false -> Dt
            end
        end
    end,
    Jr = case ((Tonly =:= nil orelse Tonly =:= []) orelse ((not al_truthy(Isdef)) andalso (Vt0 =:= "nil"))) of
        true -> al_cons(Tacc, Dyn);
        false -> xa_gtyp_join2_strict(Tacc, Vt0, Dyn, StrictP)
    end,
    Ntacc = al_car(Jr),
    Dyn1 = al_cdr(Jr),
    Closed = case (Next =:= nil orelse Next =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            Isdef
    end,
    Exh = case Oexh of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            xa_gtyp_cond_local_never_nil_p(Test, Oenv, State, al_car(Dyn1))
    end,
    case (al_truthy(Closed) orelse al_null(al_cdr(Cls))) of
        true ->
            xa_gtyp_join_cond_arms(
                Narms,
                Ntacc,
                case Closed of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> Exh end,
                Oenv,
                Rem,
                State,
                Dyn1
            );
        false -> xa_gtyp_eval_cond(al_cdr(Cls), Eenv, Narms, Ntacc, Rem, State, Dyn1, Exh)
    end.

%% `cont-at` kind-11 frame (typed `let` binder): checks the rhs type against the declared type `declt`, trying literal
%% fit on mismatch; mismatches raise either a capability (`!e` subtyping) or a type error.
% local
xa_gtyp_cont_at_11(Val, Fr, Rem, State, Dyn) ->
    Declt = al_at(Fr, 1),
    Oenv = al_at(Fr, 2),
    Cval = xa_gtyp_primary_type(Val, al_car(Dyn)),
    case ((Declt =:= nil orelse Declt =:= []) orelse al_truthy(xa_gtyp_ea_p(Declt))) of
        true -> xa_gtyp_cont(
            case (al_truthy(xa_gtyp_ea_p(Declt)) andalso al_null(xa_gtyp_deref_raw(Cval, al_car(Dyn)))) of
                true -> Declt;
                false -> Cval
            end,
            Oenv,
            Rem,
            State,
            Dyn
        );
        false -> case (Cval =:= "__err__") of
            true -> xa_gtyp_cont(Declt, Oenv, Rem, State, Dyn);
            false -> _Bc = xa_gtrec_chk_binder_cast(Cval, Declt, al_car(Dyn), "let binder"),
            _Nt = xa_nt_gchk_refined(Cval, Declt, State, Dyn),
            Ur0 = xa_gtyp_compat_one(Cval, Declt, Dyn),
            Ur = case al_truthy(al_car(Ur0)) of
                true -> Ur0;
                false -> xa_gtyp_lit_fit(al_at(Fr, 3), Cval, Declt, Oenv, State, Dyn)
            end,
            case al_truthy(al_car(Ur)) of
                true ->
                    Dyn1 = al_cdr(Ur),
                    xa_gtyp_cont(
                        case (is_list(Declt) andalso al_truthy(xa_gtyp_eff_erase_bad_p(Cval, al_car(Dyn1)))) of
                            true -> xa_gtyp_resolve_eval(Cval, al_car(Dyn1), nil);
                            false -> xa_gtyp_resolve_eval(Declt, al_car(Dyn1), nil)
                        end,
                        Oenv,
                        Rem,
                        State,
                        Dyn1
                    );
                false ->
                    Da = xa_gtyp_deref(Cval, al_car(Dyn)),
                    Dk = xa_gtyp_deref(Declt, al_car(Dyn)),
                    case ((is_list(Da) andalso Da =/= []) andalso
                        (al_car(Da) =:= "fn") andalso
                        (is_list(Dk) andalso Dk =/= []) andalso
                        (al_car(Dk) =:= "fn") andalso
                        (xa_list_len(al_nth(1, Da)) =:= xa_list_len(al_nth(1, Dk))) andalso
                        (not al_truthy(xa_gtyp_eff_sub_p(xa_gtyp_fn_eff(Da), xa_gtyp_fn_eff(Dk))))) of
                        true -> error(("Capability error in " ++ (al_at(State, 0) ++ (": function effect " ++ (xa_gtyp_fmt_eff(xa_gtyp_fn_eff(Da)) ++ (" exceeds expected " ++ xa_gtyp_fmt_eff(xa_gtyp_fn_eff(Dk))))))));
                        false ->
                            _W = xa_gtrec_raise_why(State, Cval, Declt, al_car(Dyn)),
                            error(("Type error in " ++ (al_at(State, 0) ++ (": let binding expected " ++ (xa_gtyp_fmt_eval(Declt, al_car(Dyn), nil) ++ (", got " ++ xa_gtyp_fmt_eval(Cval, al_car(Dyn), nil)))))))
                    end
            end
        end
    end.

%% Evaluates a tail expression in the generic typechecker and checks its result against the declared return type `exp`,
%% supporting `(values ...)`, `(? T)` subtyping, `(tuple ...)`, and `(fn ... eff)` sub-effecting.
xa_gtyp_chk_ret(Expr, Env, Exp, State, Dyn) ->
    Er = xa_gtyp_eval(Expr, Env, nil, State, Dyn),
    Tr = al_car(Er),
    Dyn1 = al_cdr(Er),
    _Nt = xa_nt_gchk_refined(Tr, Exp, State, Dyn1),
    case (((Exp =:= nil orelse Exp =:= []) orelse al_truthy(xa_gtyp_ea_p(Exp))) andalso
        al_null(xa_gtyp_eff_claim_neg_p(Tr, al_car(Dyn1)))) of
        true -> Dyn1;
        false ->
            Dtr = xa_gtyp_deref(Tr, al_car(Dyn1)),
            Dexp = xa_gtyp_deref(Exp, al_car(Dyn1)),
            StrictP = al_at(State, 10),
            ChkTr = case ((StrictP =:= nil orelse StrictP =:= []) andalso
                (is_list(Dtr) andalso Dtr =/= []) andalso
                (al_car(Dtr) =:= "values") andalso
                al_null(xa_nth_safe(2, Dtr)) andalso
                (not ((is_list(Dexp) andalso Dexp =/= []) andalso (al_car(Dexp) =:= "values")))) of
                true ->
                    case al_pairp(al_nth(1, Dtr)) of
                        true -> al_car(al_nth(1, Dtr));
                        false -> "nil"
                    end;
                false -> Tr
            end,
            Ur0 = xa_gtyp_compat_one(ChkTr, Exp, Dyn1),
            Ur = case al_truthy(al_car(Ur0)) of
                true -> Ur0;
                false -> xa_gtyp_lit_fit(Expr, ChkTr, Exp, Env, State, Dyn1)
            end,
            case al_truthy(al_car(Ur)) of
                true -> al_cdr(Ur);
                false -> case ((is_list(Dtr) andalso Dtr =/= []) andalso
                    (al_car(Dtr) =:= "fn") andalso
                    (is_list(Dexp) andalso Dexp =/= []) andalso
                    (al_car(Dexp) =:= "fn") andalso
                    (xa_list_len(al_nth(1, Dtr)) =:= xa_list_len(al_nth(1, Dexp))) andalso
                    (not al_truthy(xa_gtyp_eff_sub_p(xa_gtyp_fn_eff(Dtr), xa_gtyp_fn_eff(Dexp))))) of
                    true -> error(("Capability error in " ++ (al_at(State, 0) ++ (": function effect " ++ (xa_gtyp_fmt_eff(xa_gtyp_fn_eff(Dtr)) ++ (" exceeds expected " ++ xa_gtyp_fmt_eff(xa_gtyp_fn_eff(Dexp))))))));
                    false -> _W = xa_gtrec_raise_why(State, Tr, Exp, al_car(Dyn1)),
                    error(("Type error in " ++ (al_at(State, 0) ++ (": return expected " ++ (xa_gtyp_fmt_eval(Exp, al_car(Dyn1), nil) ++ (", got " ++ xa_gtyp_fmt_eval(Tr, al_car(Dyn1), nil)))))))
                end
            end
    end.

%% Pushes body expressions onto the generic typecheck stack, forwarding `exp` only to the final tail expression; a
%% variable alone as a statement has no effect to check, so only a tail variable is typed (`xa-gtyp-chk-loop`).
xa_gtyp_chk_push_seq(Exprs, Env, Exp, Stk) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> Stk;
        false -> case al_null(al_cdr(Exprs)) of
            true -> al_cons([al_car(Exprs), Env, Exp], Stk);
            false -> case is_atom(al_car(Exprs)) of
                true -> xa_gtyp_chk_push_seq(al_cdr(Exprs), Env, Exp, Stk);
                false -> xa_gtyp_chk_push_seq(al_cdr(Exprs), Env, Exp, al_cons([al_car(Exprs), Env, nil], Stk))
            end
        end
    end.

%% Evaluates `let`/`let*` initializers in the generic typechecker and extends `cenv` with inferred/generalized types.
xa_gtyp_chk_let_bnds(Bnds, Isstar, Oenv, Cenv, State, Dyn) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> al_cons(Cenv, Dyn);
        false ->
            B = al_car(Bnds),
            Vn = al_str(xa_mac_bnd_var(B)),
            Evalenv = case al_truthy(Isstar) of
                true -> Cenv;
                false -> Oenv
            end,
            Bgid = al_cdr(Dyn),
            Er = xa_gtyp_eval(al_nth(1, B), Evalenv, nil, State, Dyn),
            Tb = xa_gtyp_primary_type(al_car(Er), al_car(al_cdr(Er))),
            Dyn1 = al_cdr(Er),
            Tbind = xa_gtyp_bind_val_type(Vn, Tb, Bgid, al_at(State, 4), al_car(Dyn1), State),
            Nenv = xa_vlu_env_bind_len(
                Vn,
                al_nth(1, B),
                Evalenv,
                al_at(State, 4),
                State,
                al_car(Dyn1),
                xa_gtyp_env_put_alias(Vn, Tbind, al_nth(1, B), Evalenv, al_at(State, 4), Cenv)
            ),
            xa_gtyp_chk_let_bnds(al_cdr(Bnds), Isstar, Oenv, Nenv, State, Dyn1)
    end.

%% Checks the value of a reachable test-only `cond` clause, which is its truthy test (`t` for a catch-all keyword): the
%% test's generic type `tt` without a `(? T)` wrapper must fit `exp` (message 18 included, so an `any` test never
%% returns as a refined newtype); a `nil`-typed test never takes the clause.
xa_gtyp_chk_test_only(Tt, Exp, State, Dyn) ->
    Dt = xa_gtyp_deref(xa_gtyp_primary_type(Tt, al_car(Dyn)), al_car(Dyn)),
    case ((Exp =:= nil orelse Exp =:= []) orelse (Dt =:= "nil") orelse (Dt =:= "__err__")) of
        true -> Dyn;
        false ->
            Vt = case ((is_list(Dt) andalso Dt =/= []) andalso (al_car(Dt) =:= "?") andalso al_pairp(al_cdr(Dt))) of
                true -> xa_gtyp_deref(al_nth(1, Dt), al_car(Dyn));
                false -> Dt
            end,
            _Nt = case (Vt =:= "nil") of
                true -> true;
                false -> xa_nt_gchk_refined(Vt, Exp, State, Dyn)
            end,
            Ur = case (Vt =:= "nil") of
                true -> al_cons(true, Dyn);
                false -> xa_gtyp_compat_one(Vt, Exp, Dyn)
            end,
            case al_truthy(al_car(Ur)) of
                true -> al_cdr(Ur);
                false -> error(("Type error in " ++ (al_at(State, 0) ++ (": return expected " ++ (xa_gtyp_fmt_eval(Exp, al_car(Dyn), nil) ++ (", got " ++ xa_gtyp_fmt_eval(Vt, al_car(Dyn), nil)))))))
            end
    end.

%% Checks reachable `cond` tests and queues bodies with flow-sensitive `then` and `else` refinements, stopping after a
%% catch-all and checking the implicit `nil` fallthrough against `exp` unless a never-`nil` local test (`exh`) closed it.
xa_gtyp_chk_cond_cls(Cls, Env, Exp, State, Dyn, Stk, Exh) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true ->
            al_cons(Dyn, case (al_truthy(Exh) orelse (Exp =:= nil orelse Exp =:= [])) of
    true -> Stk;
    false -> al_cons([nil, Env, Exp], Stk)
end);
        false ->
            Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> xa_gtyp_chk_cond_cls(al_cdr(Cls), Env, Exp, State, Dyn, Stk, Exh);
                false ->
                    Test = al_car(Cl),
                    Er = xa_gtyp_eval(Test, Env, nil, State, Dyn),
                    Dyn0 = al_cdr(Er),
                    Isdef = xa_typ_cond_catch_all_p(Test, al_car(Env), al_at(State, 1)),
                    Branch = xa_gtyp_f64_test_env(Test, true, Env, State, al_car(Dyn0)),
                    Next = xa_gtyp_f64_test_env(Test, nil, Env, State, al_car(Dyn0)),
                    Tenv = case al_truthy(Branch) of
                        true -> xa_gtyp_if_then_env(Test, al_cdr(Branch), State, Dyn0);
                        false -> nil
                    end,
                    Eenv = case al_truthy(Next) of
                        true -> xa_gtyp_if_else_env(Test, al_cdr(Next), State, Dyn0);
                        false -> nil
                    end,
                    Tonly = case al_truthy(Branch) of true -> al_null(al_cdr(Cl)); false -> nil end,
                    Dyn1 = case al_truthy(Tonly) of
                        true ->
                            xa_gtyp_chk_test_only(
                                case al_truthy(Isdef) of
                                    true -> "bool";
                                    false -> al_car(Er)
                                end,
                                Exp,
                                State,
                                Dyn0
                            );
                        false -> Dyn0
                    end,
                    S1 = case (al_truthy(Branch) andalso (not al_truthy(Tonly))) of
                        true -> xa_gtyp_chk_push_seq(al_cdr(Cl), Tenv, Exp, Stk);
                        false -> Stk
                    end,
                    case ((Next =:= nil orelse Next =:= []) orelse al_truthy(Isdef)) of
                        true -> al_cons(Dyn1, S1);
                        false ->
                            xa_gtyp_chk_cond_cls(
                                al_cdr(Cls),
                                Eenv,
                                Exp,
                                State,
                                Dyn1,
                                S1,
                                case Exh of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        xa_gtyp_cond_local_never_nil_p(Test, Env, State, al_car(Dyn1))
                                end
                            )
                    end
            end
    end.

%% Pushes element-wise `(expr env expected_slot)` items onto the check stack for bidirectional `(vec ...)` vs `(tuple ...)` checks.
xa_gtyp_chk_push_tuple_elems(Args, Es, Env, Stk) ->
    case ((Args =:= nil orelse Args =:= []) orelse (Es =:= nil orelse Es =:= [])) of
        true -> Stk;
        false ->
            xa_gtyp_chk_push_tuple_elems(
                al_cdr(Args),
                al_cdr(Es),
                Env,
                al_cons([al_car(Args), Env, al_car(Es)], Stk)
            )
    end.

%% Queues `case` clause bodies onto the generic typecheck stack under each arm's ADT-refined environment,
%% checking implicit `nil` fallthrough against `exp` when no `else`/`t` default arm is present.
xa_gtyp_chk_case_cls(Scrut, Cls, Hasdef, Env, Exp, State, Dyn, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true ->
            case (al_truthy(Hasdef) orelse (Exp =:= nil orelse Exp =:= [])) of
                true -> Stk;
                false -> al_cons([nil, Env, Exp], Stk)
            end;
        false ->
            Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> xa_gtyp_chk_case_cls(Scrut, al_cdr(Cls), Hasdef, Env, Exp, State, Dyn, Stk);
                false ->
                    Nd = case Hasdef of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_pairp(al_cdr(Cl)) of true -> xa_case_is_def_head_p(al_car(Cl)); false -> nil end
                    end,
                    Aenv = xa_gtyp_case_arm_env(Scrut, Cl, Env, State, Dyn),
                    S1 = case al_null(al_cdr(Cl)) of
                        true ->
                            case (Exp =:= nil orelse Exp =:= []) of
                                true -> Stk;
                                false -> al_cons([nil, Aenv, Exp], Stk)
                            end;
                        false -> xa_gtyp_chk_push_seq(al_cdr(Cl), Aenv, Exp, Stk)
                    end,
                    xa_gtyp_chk_case_cls(Scrut, al_cdr(Cls), Nd, Env, Exp, State, Dyn, S1)
            end
    end.

%% Pushes every expression in `xs` onto the generic typecheck stack with expected type `nil` (`any`).
xa_gtyp_chk_push_any_list(Xs, Env, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> xa_gtyp_chk_push_any_list(al_cdr(Xs), Env, al_cons([al_car(Xs), Env, nil], Stk))
    end.

%% Explicit-stack bidirectional generic typechecker enforcing polymorphic argument, `let*`, `mv-let`, `lambda`,
%% `(tuple ...)`, `case`, `cond`, `if`, and return constraints.
xa_gtyp_chk_loop(Stk, State, Dyn) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Dyn;
        false ->
            Item = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_car(Item),
            Env = al_nth(1, Item),
            Exp = al_nth(2, Item),
            case al_null((is_list(Expr) andalso Expr =/= [])) of
                true ->
                    case ((Exp =:= nil orelse Exp =:= []) andalso
                        al_null(al_at(State, 8)) andalso
                        al_null(is_atom(Expr))) of
                        true -> xa_gtyp_chk_loop(Rem, State, Dyn);
                        false -> xa_gtyp_chk_loop(Rem, State, xa_gtyp_chk_ret(Expr, Env, Exp, State, Dyn))
                    end;
                false ->
                    Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> xa_gtyp_chk_loop(Rem, State, xa_gtyp_chk_ret(Expr, Env, Exp, State, Dyn));
                        false ->
                            case Hd of
                                quote -> case ((Exp =:= nil orelse Exp =:= []) andalso al_null(al_at(State, 8))) of
                                    true -> xa_gtyp_chk_loop(Rem, State, Dyn);
                                    false -> xa_gtyp_chk_loop(Rem, State, xa_gtyp_chk_ret(Expr, Env, Exp, State, Dyn))
                                end;
                                lambda -> Cl = xa_gtyp_chk_lambda_arm(Args, Expr, Env, Exp, Rem, State, Dyn),
                                xa_gtyp_chk_loop(al_car(Cl), State, al_cdr(Cl));
                                vec -> Cv = xa_gtyp_chk_vec_arm(Args, Expr, Env, Exp, Rem, State, Dyn),
                                xa_gtyp_chk_loop(al_car(Cv), State, al_cdr(Cv));
                                list -> case ((Exp =:= nil orelse Exp =:= []) andalso
                                    al_null(al_at(State, 8)) andalso
                                    al_null(al_at(State, 10)) andalso
                                    al_null(xa_avl_get("list", al_car(Env))) andalso
                                    al_null(xa_sb_get("list", al_at(State, 1)))) of
                                    true -> xa_gtyp_chk_loop(xa_gtyp_chk_push_any_list(Args, Env, Rem), State, Dyn);
                                    false -> xa_gtyp_chk_loop(Rem, State, xa_gtyp_chk_ret(Expr, Env, Exp, State, Dyn))
                                end;
                                cons -> case ((Exp =:= nil orelse Exp =:= []) andalso
                                    al_null(al_at(State, 8)) andalso
                                    al_null(al_at(State, 10)) andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    al_pairp(al_cdr(Args)) andalso
                                    al_null(al_cdr(al_cdr(Args))) andalso
                                    al_null(xa_avl_get("cons", al_car(Env))) andalso
                                    al_null(xa_sb_get("cons", al_at(State, 1)))) of
                                    true -> xa_gtyp_chk_loop([[al_car(Args), Env, nil] | al_cons([al_nth(1, Args), Env, nil], Rem)], State, Dyn);
                                    false -> xa_gtyp_chk_loop(Rem, State, xa_gtyp_chk_ret(Expr, Env, Exp, State, Dyn))
                                end;
                                values -> case ((Exp =:= nil orelse Exp =:= []) andalso
                                    al_null(al_at(State, 8)) andalso
                                    al_null(al_at(State, 10))) of
                                    true -> xa_gtyp_chk_loop(xa_gtyp_chk_push_any_list(Args, Env, Rem), State, Dyn);
                                    false -> Dexp = case (Exp =:= nil orelse Exp =:= []) of
                                        true -> nil;
                                        false -> xa_gtyp_deref(Exp, al_car(Dyn))
                                    end,
                                    case ((is_list(Dexp) andalso Dexp =/= []) andalso
                                        (al_car(Dexp) =:= "values") andalso
                                        (xa_list_len(Args) =:= xa_list_len(al_nth(1, Dexp)))) of
                                        true -> xa_gtyp_chk_loop(xa_gtyp_chk_push_tuple_elems(Args, al_nth(1, Dexp), Env, Rem), State, Dyn);
                                        false -> xa_gtyp_chk_loop(Rem, State, xa_gtyp_chk_ret(Expr, Env, Exp, State, Dyn))
                                    end
                                end;
                                error -> case (al_null(xa_sb_has_p("error", al_car(Env))) andalso
                                    al_null(xa_sb_get("error", al_at(State, 1)))) of
                                    true -> xa_gtyp_chk_loop(Rem, State, al_cdr(xa_gtyp_eval(Expr, Env, nil, State, Dyn)));
                                    false -> xa_gtyp_chk_loop(Rem, State, xa_gtyp_chk_ret(Expr, Env, Exp, State, Dyn))
                                end;
                                AlCase_1 when AlCase_1 =:= progn; AlCase_1 =:= 'with-arena' -> xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(Args, Env, Exp, Rem), State, Dyn);
                                AlCase_2 when AlCase_2 =:= 'let'; AlCase_2 =:= 'let*' -> Lr = xa_gtyp_chk_let_bnds(al_car(Args), (Hd =:= 'let*'), Env, Env, State, Dyn),
                                xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(al_cdr(Args), al_car(Lr), Exp, Rem), State, al_cdr(Lr));
                                'mv-let' -> Pr = xa_gtyp_eval(al_nth(1, Args), Env, nil, State, Dyn),
                                Br = xa_gtyp_bind_mvlet(al_car(Args), al_car(Pr), Env, State, al_cdr(Pr)),
                                xa_gtyp_chk_loop(
                                    xa_gtyp_chk_push_seq(al_cdr(al_cdr(Args)), al_car(Br), Exp, Rem),
                                    State,
                                    al_cdr(Br)
                                );
                                'if' -> Ci = xa_gtyp_chk_if_arm(Args, Env, Exp, Rem, State, Dyn),
                                xa_gtyp_chk_loop(al_car(Ci), State, al_cdr(Ci));
                                'cond' -> Cr = xa_gtyp_chk_cond_cls(Args, Env, Exp, State, Dyn, Rem, nil),
                                xa_gtyp_chk_loop(al_cdr(Cr), State, al_car(Cr));
                                'case' -> _Lchk = case ((is_list(Args) andalso Args =/= []) andalso
                                    al_pairp(al_cdr(Args)) andalso
                                    al_pairp(al_car(Args)) andalso
                                    (al_car(al_car(Args)) =:= 'if')) of
                                    true -> xa_mty_chk_legacy_case(al_car(Args), al_cdr(Args), Env, State, Dyn);
                                    false -> true
                                end,
                                Sr = case (is_list(Args) andalso Args =/= []) of
                                    true -> xa_gtyp_eval(al_car(Args), Env, nil, State, Dyn);
                                    false -> al_cons(nil, Dyn)
                                end,
                                Dyn1 = al_cdr(Sr),
                                S1 = case al_pairp(al_cdr(Args)) of
                                    true -> xa_gtyp_chk_case_cls(
                                        al_car(Args),
                                        al_cdr(Args),
                                        xa_sym_case_chk_gen(al_car(Args), xa_gtyp_deref(al_car(Sr), al_car(Dyn1)), al_cdr(Args), nil),
                                        Env,
                                        Exp,
                                        State,
                                        Dyn1,
                                        Rem
                                    );
                                    false -> case (Exp =:= nil orelse Exp =:= []) of
                                        true -> Rem;
                                        false -> al_cons([nil, Env, Exp], Rem)
                                    end
                                end,
                                xa_gtyp_chk_loop(S1, State, Dyn1);
                                AlCase_3 when AlCase_3 =:= 'or'; AlCase_3 =:= 'and' -> case ((is_list(Args) andalso Args =/= []) andalso
                                    ((Hd =:= 'or') orelse al_null(al_cdr(Args))) andalso
                                    al_truthy(xa_gtyp_fn_exp_p(Exp, Dyn))) of
                                    true ->
                                        case (Hd =:= 'or') of
                                            true -> xa_gtyp_chk_loop(xa_gtyp_chk_push_all(Args, Env, Exp, Rem), State, Dyn);
                                            false -> xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(Args, Env, Exp, Rem), State, Dyn)
                                        end;
                                    false -> xa_gtyp_chk_loop(Rem, State, xa_gtyp_chk_ret(Expr, Env, Exp, State, Dyn))
                                end;
                                _ -> Ce = xa_gtyp_chk_else_arm(Hd, Args, Expr, Env, Exp, Rem, State, Dyn),
                                xa_gtyp_chk_loop(al_car(Ce), State, al_cdr(Ce))
                            end
                    end
            end
    end.

%% `chk-loop` `lambda` arm: binds the lambda's parameters against the expected function type `(fn ...)`, validates its
%% declared return and effect (`!e <= expected`), and queues the body under the expected return type.
% local
xa_gtyp_chk_lambda_arm(Args, Expr, Env, Exp, Rem, State, Dyn) ->
    Dexp = xa_gtyp_unwrap_opt(Exp, al_car(Dyn)),
    case ((is_list(Dexp) andalso Dexp =/= []) andalso
        (al_car(Dexp) =:= "fn") andalso
        (is_list(Args) andalso Args =/= [])) of
        true ->
            Lh = xa_parse_lambda_hdr(Args),
            Rawps = al_nth(0, Lh),
            Hasret = al_nth(2, Lh),
            Rawret = al_nth(3, Lh),
            Lbody = al_nth(4, Lh),
            Fps = al_nth(1, Dexp),
            Fret = al_nth(2, Dexp),
            Deff = xa_gtyp_fn_eff(Dexp),
            case (not (xa_list_len(Rawps) =:= xa_list_len(Fps))) of
                true -> error(("Type error in " ++ (al_at(State, 0) ++ (": return expected " ++ (xa_gtyp_fmt_eval(Dexp, al_car(Dyn), nil) ++ (", got " ++ (al_str(xa_list_len(Rawps)) ++ "-arg lambda")))))));
                false ->
                    Br = xa_gtyp_bind_lam_expected(Rawps, Fps, Env, State, Dyn),
                    Nenv = al_car(Br),
                    Dyn0 = al_cdr(Br),
                    Leff = xa_gtyp_lam_eff_body(Lbody, Nenv, State, al_car(Dyn0)),
                    _Efchk = case ((not (Deff =:= nil orelse Deff =:= [])) andalso (not al_truthy(xa_gtyp_eff_sub_p(Leff, Deff)))) of
                        true -> error(("Capability error in " ++ (al_at(State, 0) ++ (": function effect " ++ (xa_gtyp_fmt_eff(Leff) ++ (" exceeds expected " ++ xa_gtyp_fmt_eff(Deff)))))));
                        false -> true
                    end,
                    case al_truthy(Hasret) of
                        true ->
                            _Rv = xa_gtyp_validate_body_type(Rawret, State),
                            Dret = xa_gtyp_raw_eval(Rawret, al_at(State, 7), al_at(State, 3), nil),
                            Ur = case (Fret =:= nil orelse Fret =:= []) of
                                true -> al_cons(true, Dyn0);
                                false -> xa_gtyp_unify_one(Dret, Fret, Dyn0)
                            end,
                            case al_truthy(al_car(Ur)) of
                                true -> al_cons(xa_gtyp_chk_push_seq(Lbody, Nenv, Dret, Rem), al_cdr(Ur));
                                false -> error(("Type error in " ++ (al_at(State, 0) ++ (": return expected " ++ (xa_gtyp_fmt_eval(Fret, al_car(Dyn0), nil) ++ (", got " ++ xa_gtyp_fmt_eval(Dret, al_car(Dyn0), nil)))))))
                            end;
                        false -> al_cons(xa_gtyp_chk_push_seq(Lbody, Nenv, Fret, Rem), Dyn0)
                    end
            end;
        false -> al_cons(Rem, xa_gtyp_chk_ret(Expr, Env, Exp, State, Dyn))
    end.

%% `chk-loop` `vec` arm: under an unrestricted `vec` builtin, queues each element unconstrained in untyped positions
%% and against each slot of a `(tuple ...)` expectation, otherwise falls back to a normal return check.
% local
xa_gtyp_chk_vec_arm(Args, Expr, Env, Exp, Rem, State, Dyn) ->
    case ((Exp =:= nil orelse Exp =:= []) andalso
        al_null(al_at(State, 8)) andalso
        al_null(al_at(State, 10)) andalso
        al_null(xa_avl_get("vec", al_car(Env))) andalso
        al_null(xa_sb_get("vec", al_at(State, 1)))) of
        true -> al_cons(xa_gtyp_chk_push_any_list(Args, Env, Rem), Dyn);
        false -> case ((not (Exp =:= nil orelse Exp =:= [])) andalso
            al_null(xa_avl_get("vec", al_car(Env))) andalso
            al_null(xa_sb_get("vec", al_at(State, 1))) andalso
            al_truthy(begin
                Dexp = xa_gtyp_unwrap_opt(Exp, al_car(Dyn)),
                ((is_list(Dexp) andalso Dexp =/= []) andalso
                    (al_car(Dexp) =:= "g") andalso
                    (al_nth(1, Dexp) =:= "tuple"))
            end)) of
            true -> Dexp_1 = xa_gtyp_unwrap_opt(Exp, al_car(Dyn)),
            Es = al_nth(2, Dexp_1),
            case (xa_list_len(Args) =:= xa_list_len(Es)) of
                true -> al_cons(xa_gtyp_chk_push_tuple_elems(Args, Es, Env, Rem), Dyn);
                false -> error(("Type error in " ++ (al_at(State, 0) ++ (": return expected " ++ (xa_gtyp_fmt_eval(Dexp_1, al_car(Dyn), nil) ++ (", got " ++ (al_str(xa_list_len(Args)) ++ "-element vec")))))))
            end;
            false -> al_cons(Rem, xa_gtyp_chk_ret(Expr, Env, Exp, State, Dyn))
        end
    end.

%% `chk-loop` `if` arm: evaluates the test to update `dyn`, then queues each live branch under the test's flow-sensitive
%% `then`/`else` refinement.
% local
xa_gtyp_chk_if_arm(Args, Env, Exp, Rem, State, Dyn) ->
    Dyn1 = case (is_list(Args) andalso Args =/= []) of
        true -> al_cdr(xa_gtyp_eval(al_car(Args), Env, nil, State, Dyn));
        false -> Dyn
    end,
    Yes = case (is_list(Args) andalso Args =/= []) of
        true -> xa_gtyp_f64_test_env(al_car(Args), true, Env, State, al_car(Dyn1));
        false -> al_cons(true, Env)
    end,
    No = case (is_list(Args) andalso Args =/= []) of
        true -> xa_gtyp_f64_test_env(al_car(Args), nil, Env, State, al_car(Dyn1));
        false -> al_cons(true, Env)
    end,
    Tenv = case (al_truthy(Yes) andalso (is_list(Args) andalso Args =/= [])) of
        true -> xa_gtyp_if_then_env(al_car(Args), al_cdr(Yes), State, Dyn1);
        false -> case al_truthy(Yes) of
            true -> al_cdr(Yes);
            false -> Env
        end
    end,
    Eenv = case (al_truthy(No) andalso (is_list(Args) andalso Args =/= [])) of
        true -> xa_gtyp_if_else_env(al_car(Args), al_cdr(No), State, Dyn1);
        false -> case al_truthy(No) of
            true -> al_cdr(No);
            false -> Env
        end
    end,
    S1 = case al_truthy(No) of
        true ->
            al_cons([
    case al_pairp(al_cdr(al_cdr(Args))) of
        true -> al_nth(2, Args);
        false -> nil
    end,
    Eenv,
    Exp
], Rem);
        false -> Rem
    end,
    S2 = case (al_truthy(Yes) andalso al_pairp(al_cdr(Args))) of
        true -> al_cons([al_nth(1, Args), Tenv, Exp], S1);
        false -> S1
    end,
    al_cons(S2, Dyn1).

%% `chk-loop` `(else)` arm: treats privileged `__xa_*` builtins (`__xa_vec_lit`, `__xa_contract_fail`, `__xa_b_error`,
%% `__xa_uniq`) specially and otherwise falls back to a normal return check.
% local
xa_gtyp_chk_else_arm(Hd, Args, Expr, Env, Exp, Rem, State, Dyn) ->
    Hn = al_str(Hd),
    case ((al_len(Hn) > 0) andalso (al_at(Hn, 0) =:= 95)) of
        true ->
            case (Hn =:= "__xa_vec_lit") of
                true -> case ((Exp =:= nil orelse Exp =:= []) andalso al_null(al_at(State, 8))) of
                    true -> al_cons(Rem, Dyn);
                    false -> al_cons(Rem, xa_gtyp_chk_ret(Expr, Env, Exp, State, Dyn))
                end;
                false -> case ((Hn =:= "__xa_contract_fail") orelse (Hn =:= "__xa_b_error")) of
                    true -> al_cons(Rem, al_cdr(xa_gtyp_eval(Expr, Env, nil, State, Dyn)));
                    false -> case (Hn =:= "__xa_uniq") of
                        true -> Mspec = xa_mty_marker_spec(Args),
                        case ((is_list(Mspec) andalso Mspec =/= []) andalso
                            (al_str(al_car(Mspec)) =:= "__xa_mexh") andalso
                            al_pairp(al_cdr(Args))) of
                            true -> R = xa_mty_sync(al_nth(1, Mspec), Env, State, Dyn),
                            _A = xa_mty_analyze(al_car(R), al_nth(2, Mspec), al_nth(3, Mspec), xa_mty_cx(State, al_cdr(R))),
                            al_cons(al_cons([al_nth(1, Args), Env, Exp], Rem), al_cdr(R));
                            false -> case (al_pairp(al_cdr(Args)) andalso al_pairp(al_cdr(al_cdr(Args)))) of
                                true -> al_cons(Rem, xa_gtyp_chk_ret(Expr, Env, Exp, State, Dyn));
                                false -> al_cons(case al_pairp(al_cdr(Args)) of
    true -> al_cons([al_nth(1, Args), Env, Exp], Rem);
    false -> Rem
end, Dyn)
                            end
                        end;
                        false -> al_cons(Rem, xa_gtyp_chk_ret(Expr, Env, Exp, State, Dyn))
                    end
                end
            end;
        false -> al_cons(Rem, xa_gtyp_chk_ret(Expr, Env, Exp, State, Dyn))
    end.

%% Tests whether the expectation is a function type for bidirectional checking of short-circuit operands.
xa_gtyp_fn_exp_p(Exp, Dyn) ->
    D = xa_gtyp_deref(Exp, al_car(Dyn)),
    ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "fn")).

%% Pushes `or` operands onto the check stack when expecting a function type `exp`: non-last operands may
%% produce `nil` (checked against `(? exp)`), while the final operand must satisfy `exp` directly.
xa_gtyp_chk_push_all(Xs, Env, Exp, Rem) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> Rem;
        false -> case al_null(al_cdr(Xs)) of
            true -> al_cons([al_car(Xs), Env, Exp], Rem);
            false -> case al_null(al_car(Xs)) of
                true -> xa_gtyp_chk_push_all(al_cdr(Xs), Env, Exp, Rem);
                false -> xa_gtyp_chk_push_all(al_cdr(Xs), Env, Exp, al_cons([al_car(Xs), Env, xa_gtyp_mk_opt(Exp)], Rem))
            end
        end
    end.

%% Sentinel `grtbl` entry for a function whose inferred return type a later round contradicted: it reads as `any`
%% everywhere and is sticky, so polymorphic recursion can neither keep the stale round-1 type nor oscillate back to it.
xa_gtyp_widened_p(Gr) ->
    (Gr =:= "__any__").

%% Explicit-stack structural equality of two inferred types up to a consistent bijective renaming of `"uv"` variables
%% (fresh ids differ between inference rounds), used to detect the fixed point of `xa-gtyp-infer-fix`.
xa_gtyp_alpha_eq_loop(Stk, M1, M2) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            Pr = al_car(Stk),
            A = al_car(Pr),
            B = al_cdr(Pr),
            Rem = al_cdr(Stk),
            case ((is_list(A) andalso A =/= []) andalso
                (is_list(B) andalso B =/= []) andalso
                (al_car(A) =:= "uv") andalso
                (al_car(B) =:= "uv") andalso
                al_pairp(al_cdr(A)) andalso
                al_pairp(al_cdr(B))) of
                true -> Ka = al_str(al_nth(1, A)),
                Kb = al_str(al_nth(1, B)),
                Ha = xa_avl_get(Ka, M1),
                Hb = xa_avl_get(Kb, M2),
                case ((Ha =:= nil orelse Ha =:= []) andalso (Hb =:= nil orelse Hb =:= [])) of
                    true -> xa_gtyp_alpha_eq_loop(Rem, xa_avl_put(Ka, Kb, M1), xa_avl_put(Kb, Ka, M2));
                    false -> case ((not (Ha =:= nil orelse Ha =:= [])) andalso
                        (not (Hb =:= nil orelse Hb =:= [])) andalso
                        (al_cdr(Ha) =:= Kb) andalso
                        (al_cdr(Hb) =:= Ka)) of
                        true -> xa_gtyp_alpha_eq_loop(Rem, M1, M2);
                        false -> nil
                    end
                end;
                false -> case ((is_list(A) andalso A =/= []) andalso (is_list(B) andalso B =/= [])) of
                    true -> xa_gtyp_alpha_eq_loop(
                        [al_cons(al_car(A), al_car(B)) | al_cons(al_cons(al_cdr(A), al_cdr(B)), Rem)],
                        M1,
                        M2
                    );
                    false -> case ((is_list(A) andalso A =/= []) orelse (is_list(B) andalso B =/= [])) of
                        true -> nil;
                        false -> case (A =:= B) of
                            true -> xa_gtyp_alpha_eq_loop(Rem, M1, M2);
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Tests whether a function last inferred at stamp `s` (`nil`: never) read a callee entry that changed after it: some
%% callee in `cs` has a change stamp in `ctm` later than `s`.
xa_gtyp_stale_p(Cs, Ctm, S) ->
    case (S =:= nil orelse S =:= []) of
        true -> true;
        false -> case (Cs =:= nil orelse Cs =:= []) of
            true -> nil;
            false -> C = maps:get(al_car(Cs), Ctm, nil),
            case ((not (C =:= nil orelse C =:= [])) andalso (C > S)) of
                true -> true;
                false -> xa_gtyp_stale_p(al_cdr(Cs), Ctm, S)
            end
        end
    end.

%% Runs one inter-procedural generic return-type inference pass over functions without explicit return annotations,
%% returning `(grtbl w changed clk itm ctm)`: an entry contradicted by this round (now `any`/bottom), or a self-recursive
%% function whose new type is not a fixed point of its own body (polymorphic recursion), is widened to the sticky
%% `"__any__"` sentinel; `changed` lists the names whose entry was added, altered (modulo uv renaming), or widened.
%% With a work budget `wlim` (Tier-1 sandbox) the work clock `w` carries over between functions. Each inference is
%% stamped from clock `clk` in `itm` and each entry change in `ctm`; unless `full`, a function none of whose `deps`
%% callees changed after its last stamp is skipped, since re-inferring it from identical inputs yields an alpha-equal
%% type (its own entry is settled by the self-recursion re-check), so `grtbl` and `changed` match a full round.
xa_gtyp_infer_round(Names, Funs, Ft2, St0, HasGen, Msets, Selfs, Grtbl, Wlim, W, Chg, Full, Deps, Clk, Itm, Ctm) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> [Grtbl, W, Chg, Clk, Itm, Ctm];
        false ->
            Fn = al_car(Names),
            Old = xa_sb_get_val(Fn, Grtbl),
            case (al_truthy(xa_gtyp_widened_p(Old)) orelse
                ((Full =:= nil orelse Full =:= []) andalso
                    al_null(xa_gtyp_stale_p(maps:get(Fn, Deps, nil), Ctm, maps:get(Fn, Itm, nil))))) of
                true ->
                    xa_gtyp_infer_round(
                        al_cdr(Names),
                        Funs,
                        Ft2,
                        St0,
                        HasGen,
                        Msets,
                        Selfs,
                        Grtbl,
                        Wlim,
                        W,
                        Chg,
                        Full,
                        Deps,
                        Clk,
                        Itm,
                        Ctm
                    );
                false ->
                    Frec = maps:get(Fn, Funs, nil),
                    Params = al_nth(2, Frec),
                    Body = al_nth(3, Frec),
                    Midx = case al_truthy(HasGen) of
                        true -> xa_sb_get_val(" ?gfn-mono", St0);
                        false -> nil
                    end,
                    Mono = case (Midx =:= nil orelse Midx =:= []) of
                        true -> nil;
                        false -> maps:get(Fn, Midx, nil)
                    end,
                    Fnidx = case (Mono =:= nil orelse Mono =:= []) of
                        true -> xa_sb_get_val(" ?ft2-norm", St0);
                        false -> nil
                    end,
                    Fnent = case (Fnidx =:= nil orelse Fnidx =:= []) of
                        true -> nil;
                        false -> maps:get(Fn, Fnidx, nil)
                    end,
                    Sktmap = case (not (Mono =:= nil orelse Mono =:= [])) of
                        true -> nil;
                        false -> case (HasGen =:= nil orelse HasGen =:= []) of
                            true -> nil;
                            false -> Tpidx = xa_sb_get_val(" ?gfntp-index", St0),
                            Fntps = case (Tpidx =:= nil orelse Tpidx =:= []) of
                                true -> nil;
                                false -> maps:get(Fn, Tpidx, nil)
                            end,
                            case (Fntps =:= nil orelse Fntps =:= []) of
                                true -> nil;
                                false -> xa_gtyp_skolem_tmap(Fntps, nil)
                            end
                        end
                    end,
                    Ptypes0 = case (not (Mono =:= nil orelse Mono =:= [])) of
                        true -> al_at(Mono, 1);
                        false -> case (not (Fnent =:= nil orelse Fnent =:= [])) of
                            true -> al_at(Fnent, 1);
                            false -> Gidx = case al_truthy(HasGen) of
                                true -> xa_sb_get_val(" ?gfn-index", St0);
                                false -> nil
                            end,
                            Ghit = case (Gidx =:= nil orelse Gidx =:= []) of
                                true -> nil;
                                false -> maps:get(Fn, Gidx, nil)
                            end,
                            case (Ghit =:= nil orelse Ghit =:= []) of
                                true ->
                                    Fhit = xa_sb_get_val(Fn, Ft2),
                                    case (Fhit =:= nil orelse Fhit =:= []) of
                                        true -> nil;
                                        false -> xa_gtyp_norm_list(al_car(Fhit), nil)
                                    end;
                                false -> xa_gtyp_raw_list(al_car(Ghit), Sktmap, St0, nil)
                            end
                        end
                    end,
                    Ptypes = xa_rest_fix_ptypes(Fn, St0, Ptypes0),
                    Mset = maps:get(Fn, Msets, nil),
                    R1 = xa_gtyp_infer_one(Fn, Params, Body, Ptypes, Sktmap, Funs, Ft2, St0, Mset, Grtbl, Wlim, W),
                    Inf1 = al_car(R1),
                    Good = ((not (Inf1 =:= nil orelse Inf1 =:= [])) andalso (not (Inf1 =:= "__err__"))),
                    Fresh = case al_truthy(Good) of
                        true ->
                            ((Old =:= nil orelse Old =:= []) orelse
                                al_null(xa_gtyp_alpha_eq_loop([al_cons(Old, Inf1)], nil, nil)));
                        false -> nil
                    end,
                    Selfr = case al_truthy(Fresh) of true -> xa_sb_has_p(Fn, Selfs); false -> nil end,
                    R2 = case al_truthy(Selfr) of
                        true ->
                            xa_gtyp_infer_one(
                                Fn,
                                Params,
                                Body,
                                Ptypes,
                                Sktmap,
                                Funs,
                                Ft2,
                                St0,
                                Mset,
                                xa_sb_put(Fn, Inf1, Grtbl),
                                Wlim,
                                al_cdr(R1)
                            );
                        false -> R1
                    end,
                    W1 = al_cdr(R2),
                    Inf = case (al_truthy(Selfr) andalso al_null(xa_gtyp_alpha_eq_loop([al_cons(Inf1, al_car(R2))], nil, nil))) of
                        true -> "__any__";
                        false -> Inf1
                    end,
                    Itm1 = al_put(Itm, Fn, Clk),
                    Clk1 = al_wrap((Clk + 1)),
                    case (Good =:= nil orelse Good =:= []) of
                        true -> case (Old =:= nil orelse Old =:= []) of
                            true ->
                                xa_gtyp_infer_round(
                                    al_cdr(Names),
                                    Funs,
                                    Ft2,
                                    St0,
                                    HasGen,
                                    Msets,
                                    Selfs,
                                    Grtbl,
                                    Wlim,
                                    W1,
                                    Chg,
                                    Full,
                                    Deps,
                                    Clk1,
                                    Itm1,
                                    Ctm
                                );
                            false ->
                                xa_gtyp_infer_round(
                                    al_cdr(Names),
                                    Funs,
                                    Ft2,
                                    St0,
                                    HasGen,
                                    Msets,
                                    Selfs,
                                    xa_sb_put(Fn, "__any__", Grtbl),
                                    Wlim,
                                    W1,
                                    al_cons(Fn, Chg),
                                    Full,
                                    Deps,
                                    Clk1,
                                    Itm1,
                                    al_put(Ctm, Fn, Clk)
                                )
                        end;
                        false -> case (Fresh =:= nil orelse Fresh =:= []) of
                            true -> xa_gtyp_infer_round(
                                al_cdr(Names),
                                Funs,
                                Ft2,
                                St0,
                                HasGen,
                                Msets,
                                Selfs,
                                Grtbl,
                                Wlim,
                                W1,
                                Chg,
                                Full,
                                Deps,
                                Clk1,
                                Itm1,
                                Ctm
                            );
                            false -> xa_gtyp_infer_round(
                                al_cdr(Names),
                                Funs,
                                Ft2,
                                St0,
                                HasGen,
                                Msets,
                                Selfs,
                                xa_sb_put(Fn, Inf, Grtbl),
                                Wlim,
                                W1,
                                al_cons(Fn, Chg),
                                Full,
                                Deps,
                                Clk1,
                                Itm1,
                                al_put(Ctm, Fn, Clk)
                            )
                        end
                    end
            end
    end.

%% Evaluates one function body for return-type inference against `grtbl`, returning `(inferred-type . w)`
%% (an inferred `fn` type with no concrete part collapses to bare `"fn"`).
xa_gtyp_infer_one(Fn, Params, Body, Ptypes, Sktmap, Funs, Ft2, St0, Mset, Grtbl, Wlim, W) ->
    Env0 = xa_gtyp_env_bind_params(Params, Ptypes, [nil]),
    State = xa_gtyp_make_state(Fn, Funs, Ft2, St0, Mset, Grtbl, true, Sktmap, Wlim),
    Er = xa_gtyp_eval(
        xa_typ_last_expr(Body),
        Env0,
        nil,
        State,
        xa_vlu_with_facts(xa_gtyp_with_fn(Fn, xa_gtyp_init_dyn(St0, Wlim, W)), Ptypes, nil)
    ),
    W1 = case (Wlim =:= nil orelse Wlim =:= []) of
        true -> W;
        false -> al_cdr(al_cdr(Er))
    end,
    Inf0 = xa_gtyp_resolve_eval(al_car(Er), al_car(al_cdr(Er)), nil),
    Inf = case ((is_list(Inf0) andalso Inf0 =/= []) andalso
        (al_car(Inf0) =:= "fn") andalso
        al_null(xa_gtyp_fn_has_concrete_p(Inf0, al_car(al_cdr(Er))))) of
        true -> "fn";
        false -> case ((Inf0 =:= "nil") orelse ((is_list(Inf0) andalso Inf0 =/= []) andalso (al_car(Inf0) =:= "?"))) of
            true -> nil;
            false -> xa_gtyp_widen_inf_opt(Inf0)
        end
    end,
    al_cons(Inf, W1).

%% Builds a symbol-keyed copy of `nset` mapping exact and lowercased symbols to canonical function names via `!map`.
% !unique: Acc: !map, -> !map
% -spec xa_gtyp_name_sym_set(any(), any(), map()) -> map().
xa_gtyp_name_sym_set(Names, Nset, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Names),
            Low = string:lowercase(al_str(Fn)),
            Canon = maps:get(Low, Nset, nil),
            A1 = al_put(Acc, al_sym(Fn), Canon),
            xa_gtyp_name_sym_set(
                al_cdr(Names),
                Nset,
                case (Low =:= Fn) of
                    true -> A1;
                    false -> al_put(A1, al_sym(Low), Canon)
                end
            )
    end.

%% Keeps the original case-insensitive vertex mapping, including collisions with declared functions.
% !unique: Acc: !map, -> !map
% -spec xa_gtyp_name_set(any(), map()) -> map().
xa_gtyp_name_set(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> xa_gtyp_name_set(al_cdr(Names), al_put(Acc, string:lowercase(al_str(al_car(Names))), al_car(Names)))
    end.

%% Indexes bodies that participate in inference; declared returns and empty bodies have no inference step.
xa_gtyp_infer_names(Names, Funs, St0, HasGen, Acc) ->
    xa_gtyp_infer_names_idx(
        Names,
        Funs,
        case al_truthy(HasGen) of
            true -> xa_sb_get_val(" ?gfn-index", St0);
            false -> nil
        end,
        Acc
    ).

%% Indexed worker for `xa-gtyp-infer-names` reading raw return annotations from `" ?gfn-index"`.
xa_gtyp_infer_names_idx(Names, Funs, Gidx, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Names),
            Body = al_nth(3, maps:get(Fn, Funs, nil)),
            Rawret = case (Gidx =:= nil orelse Gidx =:= []) of
                true -> nil;
                false -> al_cdr(maps:get(Fn, Gidx, nil))
            end,
            xa_gtyp_infer_names_idx(
                al_cdr(Names),
                Funs,
                Gidx,
                case (al_truthy(Body) andalso (Rawret =:= nil orelse Rawret =:= [])) of
                    true -> al_cons(Fn, Acc);
                    false -> Acc
                end
            )
    end.

%% Advance fused call-graph builder to the next non-empty function body in `ns`.
% local
% !unique: Nsym: !map, Seen: !map, Deps: !map, Selfs: !map
% -spec xa_gtyp_cg_next(any(), any(), any(), integer(), map(), map(), map(), map()) -> any().
xa_gtyp_cg_next(Ns, Nset, Funs, Fid, Nsym, Seen, Deps, Selfs) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> al_cons(Deps, Selfs);
        false ->
            Fn = al_car(Ns),
            Body = al_nth(3, maps:get(Fn, Funs, nil)),
            case (Body =:= nil orelse Body =:= []) of
                true -> xa_gtyp_cg_next(al_cdr(Ns), Nset, Funs, Fid, Nsym, Seen, Deps, Selfs);
                false ->
                    Low = string:lowercase(Fn),
                    xa_gtyp_cg_walk(
                        Body,
                        nil,
                        al_vec([al_cdr(Ns), Nset, Funs, Fn, Low, al_sym(Fn), al_sym(Low)]),
                        Fid,
                        nil,
                        nil,
                        Nsym,
                        Seen,
                        Deps,
                        Selfs
                    )
            end
    end.

%% Fused body-callee walker across all functions: caches non-function symbol misses as `0` in `!map` `nsym` across the
%% module (eliminating repeated `str`/`xa-str-has-upper-p` scans) and reuses one epoch-stamped `!map` `seen`.
% local
% !unique: Nsym: !map, Seen: !map, Deps: !map, Selfs: !map
% -spec xa_gtyp_cg_walk(any(), any(), any(), integer(), any(), any(), map(), map(), map(), map()) -> any().
xa_gtyp_cg_walk(X, Stk, Info, Fid, Acc, Selfr, Nsym, Seen, Deps, Selfs) ->
    HasTail = (is_list(X) andalso X =/= []),
    Hd = case al_truthy(HasTail) of
        true -> al_car(X);
        false -> X
    end,
    Tl = case al_truthy(HasTail) of
        true -> al_cdr(X);
        false -> nil
    end,
    case (al_truthy(HasTail) andalso (is_list(Hd) andalso Hd =/= [])) of
        true -> xa_gtyp_cg_walk(
            Hd,
            case (Tl =:= nil orelse Tl =:= []) of
                true -> Stk;
                false -> al_cons(Tl, Stk)
            end,
            Info,
            Fid,
            Acc,
            Selfr,
            Nsym,
            Seen,
            Deps,
            Selfs
        );
        false -> case (is_atom(Hd) andalso (not (Hd =:= nil orelse Hd =:= []))) of
            true -> case ((Hd =:= al_at(Info, 5)) orelse (Hd =:= al_at(Info, 6))) of
                true -> case al_truthy(Tl) of
                    true -> xa_gtyp_cg_walk(Tl, Stk, Info, Fid, Acc, true, Nsym, Seen, Deps, Selfs);
                    false -> case (Stk =:= nil orelse Stk =:= []) of
                        true -> Fn = al_at(Info, 3),
                        xa_gtyp_cg_next(
                            al_at(Info, 0),
                            al_at(Info, 1),
                            al_at(Info, 2),
                            al_wrap((Fid + 1)),
                            Nsym,
                            Seen,
                            case al_truthy(Acc) of
                                true -> al_put(Deps, Fn, Acc);
                                false -> Deps
                            end,
                            al_put(Selfs, Fn, true)
                        );
                        false -> xa_gtyp_cg_walk(al_car(Stk), al_cdr(Stk), Info, Fid, Acc, true, Nsym, Seen, Deps, Selfs)
                    end
                end;
                false -> R0 = maps:get(Hd, Nsym, nil),
                case (R0 =:= 0) of
                    true -> case al_truthy(Tl) of
                        true -> xa_gtyp_cg_walk(Tl, Stk, Info, Fid, Acc, Selfr, Nsym, Seen, Deps, Selfs);
                        false -> case (Stk =:= nil orelse Stk =:= []) of
                            true -> Fn_1 = al_at(Info, 3),
                            xa_gtyp_cg_next(
                                al_at(Info, 0),
                                al_at(Info, 1),
                                al_at(Info, 2),
                                al_wrap((Fid + 1)),
                                Nsym,
                                Seen,
                                case al_truthy(Acc) of
                                    true -> al_put(Deps, Fn_1, Acc);
                                    false -> Deps
                                end,
                                case al_truthy(Selfr) of
                                    true -> al_put(Selfs, Fn_1, true);
                                    false -> Selfs
                                end
                            );
                            false -> xa_gtyp_cg_walk(al_car(Stk), al_cdr(Stk), Info, Fid, Acc, Selfr, Nsym, Seen, Deps, Selfs)
                        end
                    end;
                    false -> case (not (R0 =:= nil orelse R0 =:= [])) of
                        true -> Add = (not (maps:get(R0, Seen, nil) =:= Fid)),
                        A1 = case al_truthy(Add) of
                            true -> al_cons(R0, Acc);
                            false -> Acc
                        end,
                        case al_truthy(Tl) of
                            true -> xa_gtyp_cg_walk(
                                Tl,
                                Stk,
                                Info,
                                Fid,
                                A1,
                                Selfr,
                                Nsym,
                                case al_truthy(Add) of
                                    true -> al_put(Seen, R0, Fid);
                                    false -> Seen
                                end,
                                Deps,
                                Selfs
                            );
                            false -> case (Stk =:= nil orelse Stk =:= []) of
                                true -> Fn_2 = al_at(Info, 3),
                                xa_gtyp_cg_next(
                                    al_at(Info, 0),
                                    al_at(Info, 1),
                                    al_at(Info, 2),
                                    al_wrap((Fid + 1)),
                                    Nsym,
                                    case al_truthy(Add) of
                                        true -> al_put(Seen, R0, Fid);
                                        false -> Seen
                                    end,
                                    case al_truthy(A1) of
                                        true -> al_put(Deps, Fn_2, A1);
                                        false -> Deps
                                    end,
                                    case al_truthy(Selfr) of
                                        true -> al_put(Selfs, Fn_2, true);
                                        false -> Selfs
                                    end
                                );
                                false -> xa_gtyp_cg_walk(
                                    al_car(Stk),
                                    al_cdr(Stk),
                                    Info,
                                    Fid,
                                    A1,
                                    Selfr,
                                    Nsym,
                                    case al_truthy(Add) of
                                        true -> al_put(Seen, R0, Fid);
                                        false -> Seen
                                    end,
                                    Deps,
                                    Selfs
                                )
                            end
                        end;
                        false -> S = al_str(Hd),
                        Slen = al_len(S),
                        case al_truthy(xa_str_has_upper_p(S, 0, Slen)) of
                            true -> K = string:lowercase(S),
                            IsSelf = (K =:= al_at(Info, 4)),
                            R = case (not al_truthy(IsSelf)) of true -> maps:get(K, al_at(Info, 1), nil); false -> nil end,
                            Add_1 = case al_truthy(R) of true -> (not (maps:get(R, Seen, nil) =:= Fid)); false -> nil end,
                            A1_1 = case al_truthy(Add_1) of
                                true -> al_cons(R, Acc);
                                false -> Acc
                            end,
                            S1 = case Selfr of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> IsSelf end,
                            case al_truthy(Tl) of
                                true -> xa_gtyp_cg_walk(
                                    Tl,
                                    Stk,
                                    Info,
                                    Fid,
                                    A1_1,
                                    S1,
                                    case (al_truthy(IsSelf) orelse al_truthy(R)) of
                                        true -> Nsym;
                                        false -> al_put(Nsym, Hd, 0)
                                    end,
                                    case al_truthy(Add_1) of
                                        true -> al_put(Seen, R, Fid);
                                        false -> Seen
                                    end,
                                    Deps,
                                    Selfs
                                );
                                false -> case (Stk =:= nil orelse Stk =:= []) of
                                    true -> Fn_3 = al_at(Info, 3),
                                    xa_gtyp_cg_next(
                                        al_at(Info, 0),
                                        al_at(Info, 1),
                                        al_at(Info, 2),
                                        al_wrap((Fid + 1)),
                                        case (al_truthy(IsSelf) orelse al_truthy(R)) of
                                            true -> Nsym;
                                            false -> al_put(Nsym, Hd, 0)
                                        end,
                                        case al_truthy(Add_1) of
                                            true -> al_put(Seen, R, Fid);
                                            false -> Seen
                                        end,
                                        case al_truthy(A1_1) of
                                            true -> al_put(Deps, Fn_3, A1_1);
                                            false -> Deps
                                        end,
                                        case al_truthy(S1) of
                                            true -> al_put(Selfs, Fn_3, true);
                                            false -> Selfs
                                        end
                                    );
                                    false -> xa_gtyp_cg_walk(
                                        al_car(Stk),
                                        al_cdr(Stk),
                                        Info,
                                        Fid,
                                        A1_1,
                                        S1,
                                        case (al_truthy(IsSelf) orelse al_truthy(R)) of
                                            true -> Nsym;
                                            false -> al_put(Nsym, Hd, 0)
                                        end,
                                        case al_truthy(Add_1) of
                                            true -> al_put(Seen, R, Fid);
                                            false -> Seen
                                        end,
                                        Deps,
                                        Selfs
                                    )
                                end
                            end;
                            false -> case al_truthy(Tl) of
                                true -> xa_gtyp_cg_walk(Tl, Stk, Info, Fid, Acc, Selfr, al_put(Nsym, Hd, 0), Seen, Deps, Selfs);
                                false -> case (Stk =:= nil orelse Stk =:= []) of
                                    true -> Fn_4 = al_at(Info, 3),
                                    xa_gtyp_cg_next(
                                        al_at(Info, 0),
                                        al_at(Info, 1),
                                        al_at(Info, 2),
                                        al_wrap((Fid + 1)),
                                        al_put(Nsym, Hd, 0),
                                        Seen,
                                        case al_truthy(Acc) of
                                            true -> al_put(Deps, Fn_4, Acc);
                                            false -> Deps
                                        end,
                                        case al_truthy(Selfr) of
                                            true -> al_put(Selfs, Fn_4, true);
                                            false -> Selfs
                                        end
                                    );
                                    false -> xa_gtyp_cg_walk(
                                        al_car(Stk),
                                        al_cdr(Stk),
                                        Info,
                                        Fid,
                                        Acc,
                                        Selfr,
                                        al_put(Nsym, Hd, 0),
                                        Seen,
                                        Deps,
                                        Selfs
                                    )
                                end
                            end
                        end
                    end
                end
            end;
            false -> case al_truthy(Tl) of
                true -> xa_gtyp_cg_walk(Tl, Stk, Info, Fid, Acc, Selfr, Nsym, Seen, Deps, Selfs);
                false -> case (Stk =:= nil orelse Stk =:= []) of
                    true -> Fn_5 = al_at(Info, 3),
                    xa_gtyp_cg_next(
                        al_at(Info, 0),
                        al_at(Info, 1),
                        al_at(Info, 2),
                        al_wrap((Fid + 1)),
                        Nsym,
                        Seen,
                        case al_truthy(Acc) of
                            true -> al_put(Deps, Fn_5, Acc);
                            false -> Deps
                        end,
                        case al_truthy(Selfr) of
                            true -> al_put(Selfs, Fn_5, true);
                            false -> Selfs
                        end
                    );
                    false -> xa_gtyp_cg_walk(al_car(Stk), al_cdr(Stk), Info, Fid, Acc, Selfr, Nsym, Seen, Deps, Selfs)
                end
            end
        end
    end.

%% Builds the forward dependency map and the self-mention set, retaining all vertices that can affect the old postorder.
%% A dependency on a declared function can still order inferred functions through its body; the reverse map is
%% rebuilt from `deps` by `xa-gtyp-rdeps-loop` only when a non-converged fixpoint needs it.
% !unique: Nsym: !map, Deps: !map, Selfs: !map
% -spec xa_gtyp_call_graph(any(), any(), map(), any(), map(), map()) -> any().
xa_gtyp_call_graph(Ns, Nset, Nsym, Funs, Deps, Selfs) ->
    xa_gtyp_cg_next(Ns, Nset, Funs, 1, Nsym, #{}, Deps, Selfs).

%% Records `fn` as a caller of every callee in `cs` in the reverse call map.
% !unique: Rdeps: !map, -> !map
% -spec xa_gtyp_add_callers(any(), any(), map()) -> map().
xa_gtyp_add_callers(Cs, Fn, Rdeps) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Rdeps;
        false ->
            xa_gtyp_add_callers(
                al_cdr(Cs),
                Fn,
                al_put(Rdeps, al_car(Cs), al_cons(Fn, maps:get(al_car(Cs), Rdeps, nil)))
            )
    end.

%% Rebuilds the reverse call map from the forward `deps` of `xa-gtyp-call-graph`, visiting vertices `ns` in the same
%% order so every callee's caller list matches an eager build.
% !unique: Rdeps: !map, -> !map
% -spec xa_gtyp_rdeps_loop(any(), any(), map()) -> map().
xa_gtyp_rdeps_loop(Ns, Deps, Rdeps) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Rdeps;
        false ->
            xa_gtyp_rdeps_loop(
                al_cdr(Ns),
                Deps,
                xa_gtyp_add_callers(maps:get(al_car(Ns), Deps, nil), al_car(Ns), Rdeps)
            )
    end.

%% Marks the exact names to retain after touring the full dependency graph.
% !unique: Acc: !map, -> !map
% -spec xa_gtyp_name_set_exact(any(), map()) -> map().
xa_gtyp_name_set_exact(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> xa_gtyp_name_set_exact(al_cdr(Names), al_put(Acc, al_car(Names), true))
    end.

%% Explicit-stack DFS in the original edge order, yielding only vertices with an inference step.
% !unique: Seen: !map
% -spec xa_gtyp_topo_loop(any(), any(), any(), map(), any(), any()) -> any().
xa_gtyp_topo_loop(Todo, Stk, Deps, Seen, Active, Acc) ->
    case (is_list(Stk) andalso Stk =/= []) of
        true -> Fr = al_car(Stk),
        Fn = al_car(Fr),
        Rem = al_cdr(Fr),
        Rest = al_cdr(Stk),
        case (Rem =:= nil orelse Rem =:= []) of
            true -> xa_gtyp_topo_loop(
                Todo,
                Rest,
                Deps,
                Seen,
                Active,
                case ((Active =:= nil orelse Active =:= []) orelse maps:is_key(Fn, Active)) of
                    true -> al_cons(Fn, Acc);
                    false -> Acc
                end
            );
            false -> case maps:is_key(al_car(Rem), Seen) of
                true -> xa_gtyp_topo_loop(Todo, al_cons(al_cons(Fn, al_cdr(Rem)), Rest), Deps, Seen, Active, Acc);
                false -> C = al_car(Rem),
                xa_gtyp_topo_loop(
                    Todo,
                    [al_cons(C, maps:get(C, Deps, nil)) | al_cons(al_cons(Fn, al_cdr(Rem)), Rest)],
                    Deps,
                    al_put(Seen, C, true),
                    Active,
                    Acc
                )
            end
        end;
        false -> case (Todo =:= nil orelse Todo =:= []) of
            true -> lists:reverse(Acc);
            false -> case maps:is_key(al_car(Todo), Seen) of
                true -> xa_gtyp_topo_loop(al_cdr(Todo), Stk, Deps, Seen, Active, Acc);
                false -> xa_gtyp_topo_loop(
                    al_cdr(Todo),
                    [al_cons(al_car(Todo), maps:get(al_car(Todo), Deps, nil))],
                    Deps,
                    al_put(Seen, al_car(Todo), true),
                    Active,
                    Acc
                )
            end
        end
    end.

%% Widens the entries changed in a non-converged last round and every inferred entry that transitively depends on
%% them (it may have been computed from their stale values) to `"__any__"`; unrelated entries keep their types.
xa_gtyp_widen_deps(Work, Rdeps, Grtbl, Seen) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> Grtbl;
        false -> case al_truthy(xa_sb_has_p(al_car(Work), Seen)) of
            true -> xa_gtyp_widen_deps(al_cdr(Work), Rdeps, Grtbl, Seen);
            false -> Fn = al_car(Work),
            G2 = case al_null(xa_sb_get_val(Fn, Grtbl)) of
                true -> Grtbl;
                false -> xa_sb_put(Fn, "__any__", Grtbl)
            end,
            xa_gtyp_widen_deps(
                xa_rev_prepend(xa_sb_get_val(Fn, Rdeps), al_cdr(Work)),
                Rdeps,
                G2,
                xa_sb_put(Fn, true, Seen)
            )
        end
    end.

%% Re-runs inference rounds (in call-graph postorder) from `grtbl` until a round changes nothing (a consistent fixed
%% point, so no stale round-1 type survives a later widening); after `left` more rounds without convergence the last
%% round's changes and their transitive dependents (through the reverse map of `deps` over `cgnames`) are widened.
%% Rounds re-infer only stale functions unless `full`. Returns `(grtbl . w)`.
xa_gtyp_infer_fix(Names, Funs, Ft2, St0, HasGen, Msets, Selfs, Grtbl, Wlim, W, Left, Cgnames, Deps, Chg, Full, Clk, Itm, Ctm) ->
    case (Left =< 0) of
        true -> al_cons(xa_gtyp_widen_deps(Chg, xa_gtyp_rdeps_loop(Cgnames, Deps, #{}), Grtbl, nil), W);
        false ->
            R = xa_gtyp_infer_round(
                Names,
                Funs,
                Ft2,
                St0,
                HasGen,
                Msets,
                Selfs,
                Grtbl,
                Wlim,
                W,
                nil,
                Full,
                Deps,
                Clk,
                Itm,
                Ctm
            ),
            case al_null(al_nth(2, R)) of
                true -> al_cons(al_nth(0, R), al_nth(1, R));
                false ->
                    xa_gtyp_infer_fix(
                        Names,
                        Funs,
                        Ft2,
                        St0,
                        HasGen,
                        Msets,
                        Selfs,
                        al_nth(0, R),
                        Wlim,
                        al_nth(1, R),
                        (Left - 1),
                        Cgnames,
                        Deps,
                        al_nth(2, R),
                        Full,
                        al_nth(3, R),
                        al_nth(4, R),
                        al_nth(5, R)
                    )
            end
    end.

%% True when any element in type list `ts` is a compound pair (`(g ...)`, `(fn ...)`, `(or ...)`, etc.), ignoring `("ea")`.
xa_gtyp_list_has_pair_p(Ts) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ts)) andalso (not al_truthy(xa_gtyp_ea_p(al_car(Ts))))) of
            true -> true;
            false -> xa_gtyp_list_has_pair_p(al_cdr(Ts))
        end
    end.

%% Predicate returning `t` when every element in an evaluated parameter type list is `nil` or explicit `("ea")`.
% local
xa_gtyp_all_any_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((not al_null(al_car(Xs))) andalso (not al_truthy(xa_gtyp_ea_p(al_car(Xs))))) of
            true -> nil;
            false -> xa_gtyp_all_any_p(al_cdr(Xs))
        end
    end.

%% Runs generic bidirectional typechecking across every function in the module using inferred `grtbl` return types,
%% carrying the sandbox work clock `w` across functions when `wlim` is set; returns the final clock.
xa_gtyp_chk_defuns(Names, Funs, Ft2, St0, HasGen, Msets, Grtbl, Wlim, W) ->
    xa_gtyp_chk_defuns_idx(
        Names,
        Funs,
        Ft2,
        St0,
        HasGen,
        case al_truthy(HasGen) of
            true -> xa_sb_get_val(" ?gfn-index", St0);
            false -> nil
        end,
        case al_truthy(HasGen) of
            true -> xa_sb_get_val(" ?gfn-mono", St0);
            false -> nil
        end,
        case al_truthy(HasGen) of
            true -> xa_sb_get_val(" ?gfntp-index", St0);
            false -> nil
        end,
        case al_truthy(HasGen) of
            true -> xa_sb_get_val(" ?gfneff-index", St0);
            false -> nil
        end,
        xa_sb_get_val(" ?ft2-norm", St0),
        Msets,
        Grtbl,
        Wlim,
        W
    ).

%% Indexed worker for `xa-gtyp-chk-defuns` reusing precomputed monomorphic and normalized signature tables.
xa_gtyp_chk_defuns_idx(Names, Funs, Ft2, St0, HasGen, Gidx, Midx, Tpidx, Efidx, Fnidx, Msets, Grtbl, Wlim, W) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> W;
        false ->
            Fn = al_car(Names),
            Frec = maps:get(Fn, Funs, nil),
            Params = al_nth(2, Frec),
            Body = al_nth(3, Frec),
            case (Body =:= nil orelse Body =:= []) of
                true ->
                    xa_gtyp_chk_defuns_idx(
                        al_cdr(Names),
                        Funs,
                        Ft2,
                        St0,
                        HasGen,
                        Gidx,
                        Midx,
                        Tpidx,
                        Efidx,
                        Fnidx,
                        Msets,
                        Grtbl,
                        Wlim,
                        W
                    );
                false ->
                    Mono = case (Midx =:= nil orelse Midx =:= []) of
                        true -> nil;
                        false -> maps:get(Fn, Midx, nil)
                    end,
                    Fnent = case ((Mono =:= nil orelse Mono =:= []) andalso (not (Fnidx =:= nil orelse Fnidx =:= []))) of
                        true -> maps:get(Fn, Fnidx, nil);
                        false -> nil
                    end,
                    Ghit = case ((not (Mono =:= nil orelse Mono =:= [])) orelse (Gidx =:= nil orelse Gidx =:= [])) of
                        true -> nil;
                        false -> maps:get(Fn, Gidx, nil)
                    end,
                    Rawps = case (Ghit =:= nil orelse Ghit =:= []) of
                        true -> nil;
                        false -> al_car(Ghit)
                    end,
                    Rawret = case (Ghit =:= nil orelse Ghit =:= []) of
                        true -> nil;
                        false -> al_cdr(Ghit)
                    end,
                    Fntps = case ((not (Mono =:= nil orelse Mono =:= [])) orelse (Tpidx =:= nil orelse Tpidx =:= [])) of
                        true -> nil;
                        false -> maps:get(Fn, Tpidx, nil)
                    end,
                    Sktmap0 = case (Fntps =:= nil orelse Fntps =:= []) of
                        true -> nil;
                        false -> xa_gtyp_skolem_tmap(Fntps, nil)
                    end,
                    Sktmap = case ((Mono =:= nil orelse Mono =:= []) andalso
                        (not (Efidx =:= nil orelse Efidx =:= [])) andalso
                        maps:is_key(Fn, Efidx)) of
                        true -> xa_gtyp_ret_only_tmap(Fn, Rawps, St0, Sktmap0);
                        false -> Sktmap0
                    end,
                    Fhit = case ((not (Mono =:= nil orelse Mono =:= [])) orelse (not (Fnent =:= nil orelse Fnent =:= []))) of
                        true -> nil;
                        false -> xa_sb_get_val(Fn, Ft2)
                    end,
                    Ptypes0 = case (not (Mono =:= nil orelse Mono =:= [])) of
                        true -> al_at(Mono, 1);
                        false -> case (not (Fnent =:= nil orelse Fnent =:= [])) of
                            true -> al_at(Fnent, 1);
                            false -> case (Ghit =:= nil orelse Ghit =:= []) of
                                true -> case (Fhit =:= nil orelse Fhit =:= []) of
                                    true -> nil;
                                    false -> xa_gtyp_norm_list(al_car(Fhit), nil)
                                end;
                                false -> xa_gtyp_raw_list(Rawps, Sktmap, St0, nil)
                            end
                        end
                    end,
                    Ptypes = xa_rest_fix_ptypes(Fn, St0, Ptypes0),
                    Ret = case (not (Mono =:= nil orelse Mono =:= [])) of
                        true -> case al_truthy(al_at(Mono, 2)) of
                            true -> al_at(Mono, 3);
                            false ->
                                Fh = xa_sb_get_val(Fn, Ft2),
                                Rb = case (Fh =:= nil orelse Fh =:= []) of
                                    true -> nil;
                                    false -> xa_gtyp_norm_base(al_cdr(Fh))
                                end,
                                case (al_truthy(HasGen) andalso al_truthy(xa_typ_stypes_generic_p(Rb, St0))) of
                                    true -> nil;
                                    false -> Rb
                                end
                        end;
                        false -> case (not (Fnent =:= nil orelse Fnent =:= [])) of
                            true -> al_at(Fnent, 2);
                            false -> case (not (Rawret =:= nil orelse Rawret =:= [])) of
                                true -> xa_gtyp_raw_eval(Rawret, Sktmap, St0, nil);
                                false -> Rbase = case (Fhit =:= nil orelse Fhit =:= []) of
                                    true -> nil;
                                    false -> xa_gtyp_norm_base(al_cdr(Fhit))
                                end,
                                case (al_truthy(HasGen) andalso al_truthy(xa_typ_stypes_generic_p(Rbase, St0))) of
                                    true -> nil;
                                    false -> Rbase
                                end
                            end
                        end
                    end,
                    Mset = maps:get(Fn, Msets, nil),
                    Env0 = xa_gtyp_env_bind_params(Params, Ptypes, [nil]),
                    State = xa_gtyp_make_state(Fn, Funs, Ft2, St0, Mset, Grtbl, nil, Sktmap, Wlim),
                    Dyn0 = xa_gtyp_chk_loop(
                        xa_gtyp_chk_push_seq(Body, Env0, Ret, nil),
                        State,
                        xa_vlu_with_facts(xa_gtyp_with_fn(Fn, xa_gtyp_init_dyn(St0, Wlim, W)), Ptypes, Ret)
                    ),
                    Dyn = xa_gtyp_eff_tp_drain(State, Dyn0),
                    xa_gtyp_chk_defuns_idx(
                        al_cdr(Names),
                        Funs,
                        Ft2,
                        St0,
                        HasGen,
                        Gidx,
                        Midx,
                        Tpidx,
                        Efidx,
                        Fnidx,
                        Msets,
                        Grtbl,
                        Wlim,
                        case (Wlim =:= nil orelse Wlim =:= []) of
                            true -> W;
                            false -> al_cdr(Dyn)
                        end
                    )
            end
    end.

%% Single-pass index builder over `st0` keys collecting raw signatures, function type/effect params, `" ?user_std:"`,
%% and whether any `struct:`/`data:` entries exist.
xa_gtyp_index_all(Keys, St0, Gidx, Tpidx, Efidx, HasUstd, HasSd) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> [Gidx, Tpidx, Efidx, HasUstd, HasSd];
        false ->
            K = al_car(Keys),
            N = al_len(K),
            case ((N >= 6) andalso al_truthy(string_eq_at(K, 0, " ?gfn:"))) of
                true -> xa_gtyp_index_all(
                    al_cdr(Keys),
                    St0,
                    al_put(Gidx, al_sub(K, 6, N), maps:get(K, St0, nil)),
                    Tpidx,
                    Efidx,
                    HasUstd,
                    HasSd
                );
                false -> case ((N >= 8) andalso al_truthy(string_eq_at(K, 0, " ?gfntp:"))) of
                    true -> xa_gtyp_index_all(
                        al_cdr(Keys),
                        St0,
                        Gidx,
                        al_put(Tpidx, al_sub(K, 8, N), maps:get(K, St0, nil)),
                        Efidx,
                        HasUstd,
                        HasSd
                    );
                    false -> case ((N >= 9) andalso al_truthy(string_eq_at(K, 0, " ?gfneff:"))) of
                        true -> xa_gtyp_index_all(
                            al_cdr(Keys),
                            St0,
                            Gidx,
                            Tpidx,
                            al_put(Efidx, al_sub(K, 9, N), maps:get(K, St0, nil)),
                            HasUstd,
                            HasSd
                        );
                        false -> case ((HasUstd =:= nil orelse HasUstd =:= []) andalso
                            (N >= 11) andalso
                            al_truthy(string_eq_at(K, 0, " ?user_std:"))) of
                            true -> xa_gtyp_index_all(al_cdr(Keys), St0, Gidx, Tpidx, Efidx, true, HasSd);
                            false -> case ((HasSd =:= nil orelse HasSd =:= []) andalso
                                (((N >= 7) andalso al_truthy(string_eq_at(K, 0, "struct:"))) orelse
                                    ((N >= 5) andalso al_truthy(string_eq_at(K, 0, "data:"))))) of
                                true -> xa_gtyp_index_all(al_cdr(Keys), St0, Gidx, Tpidx, Efidx, HasUstd, true);
                                false -> xa_gtyp_index_all(al_cdr(Keys), St0, Gidx, Tpidx, Efidx, HasUstd, HasSd)
                            end
                        end
                    end
                end
            end
    end.

%% Precomputes evaluated monomorphic signatures `#(argc iptypes has-rawret iret has-compound all-nil-p)` for every
%% non-generic, non-effect-poly function in `gidx` so call sites and body checks skip raw-type re-evaluation.
xa_gtyp_build_mono(Ks, Gidx, Tpidx, Efidx, Alltp, St0, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Ks),
            Ghit = maps:get(Fn, Gidx, nil),
            Rawps = al_car(Ghit),
            Rawret = al_cdr(Ghit),
            case ((al_truthy(Tpidx) andalso maps:is_key(Fn, Tpidx)) orelse
                (al_truthy(Efidx) andalso maps:is_key(Fn, Efidx))) of
                true -> xa_gtyp_build_mono(al_cdr(Ks), Gidx, Tpidx, Efidx, Alltp, St0, Acc);
                false -> case ((Rawret =:= nil orelse Rawret =:= []) andalso al_truthy(xa_gtyp_all_nil_p(Rawps))) of
                    true -> xa_gtyp_build_mono(
                        al_cdr(Ks),
                        Gidx,
                        Tpidx,
                        Efidx,
                        Alltp,
                        St0,
                        al_put(Acc, Fn, al_vec([xa_list_len(Rawps), Rawps, nil, nil, nil, true]))
                    );
                    false -> case ((not (Alltp =:= nil orelse Alltp =:= [])) andalso
                        (not al_null(al_car(xa_gtyp_fresh_tmap_loop([Rawps, Rawret], Alltp, nil, 0, St0))))) of
                        true -> xa_gtyp_build_mono(al_cdr(Ks), Gidx, Tpidx, Efidx, Alltp, St0, Acc);
                        false -> Iptypes = xa_gtyp_raw_list(Rawps, nil, St0, nil),
                        Hasret = (not (Rawret =:= nil orelse Rawret =:= [])),
                        Iret = case al_truthy(Hasret) of
                            true -> xa_gtyp_raw_eval(Rawret, nil, St0, nil);
                            false -> nil
                        end,
                        Bigret = case al_truthy(Hasret) of
                            true ->
                                ((is_list(Iret) andalso Iret =/= []) andalso
                                    (xa_gtyp_size_n([Iret], nil, 0, xa_gtyp_size_lim()) > xa_gtyp_size_lim()));
                            false -> nil
                        end,
                        case al_truthy(Bigret) of
                            true -> xa_gtyp_build_mono(al_cdr(Ks), Gidx, Tpidx, Efidx, Alltp, St0, Acc);
                            false ->
                                Hasc = xa_gtyp_list_has_pair_p(Iptypes),
                                Allnil = xa_gtyp_all_any_p(Iptypes),
                                xa_gtyp_build_mono(
                                    al_cdr(Ks),
                                    Gidx,
                                    Tpidx,
                                    Efidx,
                                    Alltp,
                                    St0,
                                    al_put(Acc, Fn, al_vec([xa_list_len(Rawps), Iptypes, Hasret, Iret, Hasc, Allnil]))
                                )
                        end
                    end
                end
            end
    end.

%% Pre-normalizes `ft2` signatures not covered by `gidx` into `#(argc ptypes ret has-compound all-nil-p)`.
xa_gtyp_build_ft2_norm(Ks, Ft2, Gidx, HasGen, St0, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Ks),
            case (al_truthy(Gidx) andalso maps:is_key(Fn, Gidx)) of
                true -> xa_gtyp_build_ft2_norm(al_cdr(Ks), Ft2, Gidx, HasGen, St0, Acc);
                false ->
                    Fhit = maps:get(Fn, Ft2, nil),
                    Ptypes = xa_gtyp_norm_list(al_car(Fhit), nil),
                    Rbase = xa_gtyp_norm_base(al_cdr(Fhit)),
                    Rt = case (al_truthy(HasGen) andalso al_truthy(xa_typ_stypes_generic_p(Rbase, St0))) of
                        true -> nil;
                        false -> Rbase
                    end,
                    Hasc = xa_gtyp_list_has_pair_p(Ptypes),
                    Allnil = xa_gtyp_all_any_p(Ptypes),
                    xa_gtyp_build_ft2_norm(
                        al_cdr(Ks),
                        Ft2,
                        Gidx,
                        HasGen,
                        St0,
                        al_put(Acc, Fn, al_vec([xa_list_len(Ptypes), Ptypes, Rt, Hasc, Allnil]))
                    )
            end
    end.

%% Pre-indexes raw signatures once for this checker invocation, including cross-module signatures.
xa_gtyp_index_raws(Keys, St0, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            K = al_car(Keys),
            N = al_len(K),
            A1 = case ((N >= 6) andalso al_truthy(string_eq_at(K, 0, " ?gfn:"))) of
                true -> xa_sb_put(al_sub(K, 6, N), maps:get(K, St0, nil), Acc);
                false -> Acc
            end,
            xa_gtyp_index_raws(al_cdr(Keys), St0, A1)
    end.

%% Runs postorder return inference and bottom-flag discovery before checking each definition.
%% The sandbox keeps the original order of every charged inference, probe, and body check. A module with generics
%% also records its mutation sets (for generic re-checks) and its nominal effect-claim table in `st0`.
xa_gtyp_check_mod_lim(Names, Funs, Tops, Ft2, St0, Msets, Wlim) ->
    HasGen = xa_sb_has_p(" ?has_gen", St0),
    St1 = case (St0 =:= nil orelse St0 =:= []) of
        true -> #{};
        false -> St0
    end,
    Keys = maps:keys(St1),
    Ix = xa_gtyp_index_all(Keys, St1, #{}, #{}, #{}, nil, nil),
    Gidx0 = al_nth(0, Ix),
    Tpidx0 = al_nth(1, Ix),
    Efidx0 = al_nth(2, Ix),
    HasUstd = al_nth(3, Ix),
    HasSd = al_nth(4, Ix),
    Gidx = case (al_truthy(HasGen) andalso (al_len(Gidx0) > 0)) of
        true -> Gidx0;
        false -> nil
    end,
    Tpidx = case (al_truthy(HasGen) andalso (al_len(Tpidx0) > 0)) of
        true -> Tpidx0;
        false -> nil
    end,
    Efidx = case (al_truthy(HasGen) andalso (al_len(Efidx0) > 0)) of
        true -> Efidx0;
        false -> nil
    end,
    Alltp = case (Gidx =:= nil orelse Gidx =:= []) of
        true -> nil;
        false -> xa_sb_get_val(" ?all_tparams", St1)
    end,
    Midx = case (Gidx =:= nil orelse Gidx =:= []) of
        true -> nil;
        false -> xa_gtyp_build_mono(maps:keys(Gidx), Gidx, Tpidx, Efidx, Alltp, St1, #{})
    end,
    Fnidx = case (Ft2 =:= nil orelse Ft2 =:= []) of
        true -> nil;
        false -> xa_gtyp_build_ft2_norm(maps:keys(Ft2), Ft2, Gidx, HasGen, St1, #{})
    end,
    St0a = al_put(al_put(al_put(al_put(al_put(al_put(al_put(St1, " ?gfn-index", Gidx), " ?gfntp-index", Tpidx), " ?gfneff-index", Efidx), " ?gfn-mono", Midx), " ?ft2-norm", Fnidx), " ?has-user-std", HasUstd), " ?has-struct-data", HasSd),
    St0b = xa_gtyp_with_nt_noms(
        Keys,
        case al_truthy(HasGen) of
            true ->
                xa_gtyp_with_fn_noms(
                    Keys,
                    xa_gtyp_with_pid_noms(
                        Keys,
                        xa_gtyp_with_claim_noms(Keys, xa_gtyp_with_tvar_noms(Keys, al_put(St0a, " ?gtyp-msets", Msets)))
                    )
                );
            false -> St0a
        end
    ),
    Evtbl = case al_truthy(HasGen) of
        true -> xa_gtyp_effvar_tbl(Keys, St0b);
        false -> nil
    end,
    St0_1 = case (Evtbl =:= nil orelse Evtbl =:= []) of
        true -> St0b;
        false -> al_put(St0b, " ?effcov", Evtbl)
    end,
    Eligible = xa_gtyp_infer_names(Names, Funs, St0_1, HasGen, nil),
    C1 = case al_truthy(HasGen) of
        true -> xa_gtyp_flag_cands(Names, Funs, St0_1, nil, true, nil);
        false -> nil
    end,
    F1 = case (C1 =:= nil orelse C1 =:= []) of
        true -> al_cons(nil, 1);
        false -> xa_gtyp_flags_fix(C1, Funs, Ft2, St0_1, Msets, xa_gtyp_flags_seed(C1, nil), 0, Wlim, 1)
    end,
    R3 = case (Eligible =:= nil orelse Eligible =:= []) of
        true -> F1;
        false -> xa_gtyp_infer_mod(Names, Eligible, Funs, Ft2, St0_1, HasGen, Msets, Wlim, F1)
    end,
    Gr3 = al_car(R3),
    W3 = xa_gtyp_chk_defuns(Names, Funs, Ft2, St0_1, HasGen, Msets, Gr3, Wlim, al_cdr(R3)),
    case (Tops =:= nil orelse Tops =:= []) of
        true -> true;
        false ->
            Tmset = xa_typ_scan_mset_loop(Tops, nil),
            Tstate = xa_gtyp_make_state("<top>", Funs, Ft2, St0_1, Tmset, Gr3, nil, nil, Wlim),
            Tdyn = xa_gtyp_chk_loop(
                xa_gtyp_chk_push_seq(Tops, [nil], nil, nil),
                Tstate,
                xa_gtyp_with_fn("<top>", xa_gtyp_init_dyn(St0_1, Wlim, W3))
            ),
            _Dr = xa_gtyp_eff_tp_drain(Tstate, Tdyn),
            true
    end.

%% Inference keeps the postorder of the full dependency graph, even through non-inferred definitions. Fixpoint rounds
%% re-infer only stale functions (see `xa-gtyp-infer-round`) except under a sandbox work budget, whose clock must
%% charge every body, or when two definitions share a case-folded name (the case-insensitive edges could then miss a
%% read entry).
xa_gtyp_infer_mod(Names, Eligible, Funs, Ft2, St0, HasGen, Msets, Wlim, F1) ->
    Nset = xa_gtyp_name_set(Names, #{}),
    Nsym = xa_gtyp_name_sym_set(Names, Nset, #{}),
    Nn = al_len(Names),
    Cg = xa_gtyp_call_graph(Names, Nset, Nsym, Funs, #{}, #{}),
    Deps = al_car(Cg),
    Selfs = al_cdr(Cg),
    Full = ((not (Wlim =:= nil orelse Wlim =:= [])) orelse (not (al_len(Nset) =:= Nn))),
    Active = case (al_len(Eligible) =:= Nn) of
        true -> nil;
        false -> xa_gtyp_name_set_exact(Eligible, #{})
    end,
    Inames = xa_gtyp_topo_loop(Names, nil, Deps, #{}, Active, nil),
    R1 = xa_gtyp_infer_round(
        Inames,
        Funs,
        Ft2,
        St0,
        HasGen,
        Msets,
        Selfs,
        al_car(F1),
        Wlim,
        al_cdr(F1),
        nil,
        true,
        Deps,
        0,
        #{},
        #{}
    ),
    Gr1 = al_nth(0, R1),
    Ch1 = al_nth(2, R1),
    R2 = case ((Gr1 =:= nil orelse Gr1 =:= []) orelse
        ((Wlim =:= nil orelse Wlim =:= []) andalso (Ch1 =:= nil orelse Ch1 =:= []))) of
        true -> al_cons(Gr1, al_nth(1, R1));
        false ->
            xa_gtyp_infer_fix(
                Inames,
                Funs,
                Ft2,
                St0,
                HasGen,
                Msets,
                Selfs,
                Gr1,
                Wlim,
                al_nth(1, R1),
                4,
                Names,
                Deps,
                Ch1,
                Full,
                al_nth(3, R1),
                al_nth(4, R1),
                al_nth(5, R1)
            )
    end,
    Gr2 = al_car(R2),
    C2 = case (al_truthy(HasGen) andalso al_truthy(Gr2)) of
        true -> xa_gtyp_flag_cands(Eligible, Funs, St0, Gr2, nil, nil);
        false -> nil
    end,
    case (C2 =:= nil orelse C2 =:= []) of
        true -> R2;
        false ->
            F2 = xa_gtyp_flags_fix(C2, Funs, Ft2, St0, Msets, xa_gtyp_flags_seed(C2, Gr2), 0, Wlim, al_cdr(R2)),
            R3a = xa_gtyp_infer_round(
                Inames,
                Funs,
                Ft2,
                St0,
                HasGen,
                Msets,
                Selfs,
                al_car(F2),
                Wlim,
                al_cdr(F2),
                nil,
                true,
                Deps,
                0,
                #{},
                #{}
            ),
            case al_null(al_nth(2, R3a)) of
                true -> al_cons(al_nth(0, R3a), al_nth(1, R3a));
                false ->
                    xa_gtyp_infer_fix(
                        Inames,
                        Funs,
                        Ft2,
                        St0,
                        HasGen,
                        Msets,
                        Selfs,
                        al_nth(0, R3a),
                        Wlim,
                        al_nth(1, R3a),
                        4,
                        Names,
                        Deps,
                        al_nth(2, R3a),
                        Full,
                        al_nth(3, R3a),
                        al_nth(4, R3a),
                        al_nth(5, R3a)
                    )
            end
    end.

%% `pmap-vec` worker entry checking gradual types on one slice of functions (`t` or `nil`, trapping on first error).
xa_typ_chk_chunk_worker(Task) ->
    xa_typ_chk_defuns(al_at(Task, 0), al_at(Task, 1), al_at(Task, 2), al_at(Task, 3), al_at(Task, 4)).

%% Builds chunk task vector for parallel `xa-typ-chk-defuns-par`.
xa_typ_chk_mk_tasks(Chunks, Funs, Ftypes, Stypes, Msets, Acc) ->
    case (Chunks =:= nil orelse Chunks =:= []) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_typ_chk_mk_tasks(
                al_cdr(Chunks),
                Funs,
                Ftypes,
                Stypes,
                Msets,
                al_cons(al_vec([al_car(Chunks), Funs, Ftypes, Stypes, Msets]), Acc)
            )
    end.

%% Verifies every worker chunk in `res-vec` returned non-nil.
xa_typ_chk_all_ok_p(Rv, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_null(al_at(Rv, I)) of
            true -> nil;
            false -> xa_typ_chk_all_ok_p(Rv, al_wrap((I + 1)), N)
        end
    end.

%% Runs gradual typechecking over `names`, parallelizing via `pmap-vec` only for large non-sandbox modules (>=1024 defs).
xa_typ_chk_defuns_par(Names, Funs, Ftypes, Stypes, Msets, Sb) ->
    N = xa_list_len(Names),
    case ((Sb =:= nil orelse Sb =:= []) andalso (N >= 1024)) of
        true ->
            Nw = 8,
            Chunks = xa_o2_split_names_loop(Names, Nw, al_wrap(al_div(N, Nw)), al_mod(N, Nw), nil),
            Tasks = xa_typ_chk_mk_tasks(Chunks, Funs, Ftypes, Stypes, Msets, nil),
            Rv = pmap_vec(fun xa_typ_chk_chunk_worker/1, Tasks),
            xa_typ_chk_all_ok_p(Rv, 0, al_len(Rv));
        false -> xa_typ_chk_defuns(Names, Funs, Ftypes, Stypes, Msets)
    end.

%% Runs non-generic gradual bidirectional typechecking over all module functions against their declared signatures.
xa_typ_chk_defuns(Names, Funs, Ftypes, Stypes, Msets) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> true;
        false ->
            Fn = al_car(Names),
            Frec = xa_sb_get_val(Fn, Funs),
            Params = al_nth(2, Frec),
            Body = al_nth(3, Frec),
            case (Body =:= nil orelse Body =:= []) of
                true -> xa_typ_chk_defuns(al_cdr(Names), Funs, Ftypes, Stypes, Msets);
                false ->
                    Fhit = xa_sb_get_val(Fn, Ftypes),
                    Ptypes = case (Fhit =:= nil orelse Fhit =:= []) of
                        true -> nil;
                        false -> al_car(Fhit)
                    end,
                    Ret = case (Fhit =:= nil orelse Fhit =:= []) of
                        true -> 0;
                        false -> al_cdr(Fhit)
                    end,
                    Mset = maps:get(Fn, Msets, nil),
                    Env0 = xa_typ_env_bind_params(Params, Ptypes, nil),
                    State = [Fn, Ftypes, Stypes, Mset, nil, Funs],
                    case al_truthy(xa_typ_chk_loop(xa_typ_chk_push_seq(Body, Env0, Ret, nil), State)) of
                        true -> xa_typ_chk_defuns(al_cdr(Names), Funs, Ftypes, Stypes, Msets);
                        false -> nil
                    end
            end
    end.

%% Tests whether `stypes` holds no real type/generic/struct/data metadata, ignoring the soft `" ?has_ho"` /
%% `" ?has_ho_strong"` pre-scan flags and the `" ?rest_none"` marker `xa-rstl-lower-cmod` leaves on a module
%% without `&rest`.
xa_typ_st_has_only_ho_p(St) ->
    ((St =:= nil orelse St =:= []) orelse
        (is_map(St) andalso
            (al_len(St) =:= (case maps:is_key(" ?has_ho", St) of
                true -> 1;
                false -> 0
            end + (case maps:is_key(" ?has_ho_strong", St) of
                true -> 1;
                false -> 0
            end + case maps:is_key(" ?rest_none", St) of
                true -> 1;
                false -> 0
            end))))).

%% Fast-path check testing whether both `ftypes` and `stypes` have no type/generic metadata (ignoring HO pre-scan flags).
xa_typ_table_empty_p(Tt) ->
    case (Tt =:= nil orelse Tt =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_null(al_car(Tt)) of
                true ->
                    xa_typ_st_has_only_ho_p(al_car(al_cdr(Tt)));
                false -> nil
            end
    end.

%% Builds a shadow-proof `__xa_b_*` boolean predicate AST validating non-nullable runtime value `vsym` against `pt`
%% (matching `defun` guards on 61-bit fixnum `i64`, `pvec` invariants, plain subtag-104 tuples/boxed structs/ADTs, and raw `f64`/`i64` structs).
xa_inline_type_guard_base(Vsym, Pt, St0) ->
    case ((Pt =:= nil orelse Pt =:= []) orelse (Pt =:= 0) orelse (Pt =:= "bool")) of
        true -> nil;
        false -> case al_truthy(xa_norm_or_desc_p(Pt)) of
            true -> xa_inline_or_guard(al_cdr(Pt), Vsym, St0, nil);
            false -> case (Pt =:= 1) of
                true -> [
                    'and',
                    ['__xa_b_numberp', Vsym],
                    ['__xa_b_not', ['__xa_b_f64p', Vsym]],
                    ['__xa_b_>=', Vsym, -1152921504606846976],
                    ['__xa_b_<=', Vsym, 1152921504606846975]
                ];
                false -> case (Pt =:= "f64") of
                    true -> ['__xa_b_f64p', Vsym];
                    false -> case (Pt =:= "int") of
                        true -> ['and', ['__xa_b_numberp', Vsym], ['__xa_b_not', ['__xa_b_f64p', Vsym]]];
                        false -> case (Pt =:= "num") of
                            true -> ['or', ['__xa_b_numberp', Vsym], ['__xa_b_f64p', Vsym]];
                            false -> case (Pt =:= "str") of
                                true -> ['__xa_b_stringp', Vsym];
                                false -> case (Pt =:= "sym") of
                                    true -> ['__xa_b_symbolp', Vsym];
                                    false -> case al_truthy(xa_sym_lit_p(Pt)) of
                                        true -> xa_sym_guard_ast(Vsym, xa_sym_lit_name(Pt));
                                        false -> case (Pt =:= "pair") of
                                            true -> ['__xa_b_pairp', Vsym];
                                            false -> case (Pt =:= "fn") of
                                                true -> ['__xa_b_functionp', Vsym];
                                                false -> case (Pt =:= "list") of
                                                    true -> ['or', ['__xa_b_null', Vsym], ['__xa_b_pairp', Vsym]];
                                                    false -> case (Pt =:= "vec") of
                                                        true -> ['__xa_b_vecp', Vsym];
                                                        false -> case (Pt =:= "map") of
                                                            true -> ['__xa_b_mapp', Vsym];
                                                            false -> case al_truthy(xa_typ_rec_code_p(Pt)) of
                                                                true -> xa_rec_guard_ast(Vsym, Pt, inline, St0);
                                                                false -> case (Pt =:= "slice") of
                                                                    true -> ['__xa_b_slicep', Vsym];
                                                                    false -> case (Pt =:= "strbuf") of
                                                                        true -> ['__xa_b_strbufp', Vsym];
                                                                        false -> case (Pt =:= "ext-bytes") of
                                                                            true -> ['__xa_b_ext-bytes-p', Vsym];
                                                                            false -> case (Pt =:= "mut-bytes") of
                                                                                true -> ['__xa_b_mut-bytes-p', Vsym];
                                                                                false -> case (Pt =:= "pid") of
                                                                                    true -> ['__xa_b_pidp', Vsym];
                                                                                    false -> case (Pt =:= "future") of
                                                                                        true -> ['__xa_b_futurep', Vsym];
                                                                                        false -> case (Pt =:= "i64-vec") of
                                                                                            true -> ['__xa_b_i64-vecp', Vsym];
                                                                                            false -> case (Pt =:= "f64-vec") of
                                                                                                true -> ['__xa_b_f64-vecp', Vsym];
                                                                                                false -> case (Pt =:= "f32-vec") of
                                                                                                    true -> ['__xa_b_f32-vecp', Vsym];
                                                                                                    false -> case (Pt =:= "i32-vec") of
                                                                                                        true -> ['__xa_b_i32-vecp', Vsym];
                                                                                                        false -> case (Pt =:= "u8-vec") of
                                                                                                            true -> ['__xa_b_u8-vecp', Vsym];
                                                                                                            false -> case (Pt =:= "pvec") of
                                                                                                                true -> [
                                                                                                                    'and',
                                                                                                                    ['__xa_plain_vec_p', Vsym],
                                                                                                                    ['__xa_b_fx=', ['__xa_b_vec-len', Vsym], 5],
                                                                                                                    ['__xa_b_symbolp', ['__xa_b_vec-ref', Vsym, 0]],
                                                                                                                    ['__xa_b_equal', ['__xa_b_str', ['__xa_b_vec-ref', Vsym, 0]], "__pvec"],
                                                                                                                    [
                                                                                                                        'let',
                                                                                                                        [
                                                                                                                            ['__xa_pv_c', ['__xa_b_vec-ref', Vsym, 1]],
                                                                                                                            ['__xa_pv_s', ['__xa_b_vec-ref', Vsym, 2]],
                                                                                                                            ['__xa_pv_r', ['__xa_b_vec-ref', Vsym, 3]],
                                                                                                                            ['__xa_pv_t', ['__xa_b_vec-ref', Vsym, 4]]
                                                                                                                        ],
                                                                                                                        [
                                                                                                                            'and',
                                                                                                                            ['__xa_b_numberp', '__xa_pv_c'],
                                                                                                                            ['__xa_b_not', ['__xa_b_f64p', '__xa_pv_c']],
                                                                                                                            ['__xa_b_>=', '__xa_pv_c', 0],
                                                                                                                            ['__xa_b_<=', '__xa_pv_c', 1152921504606846975],
                                                                                                                            ['__xa_b_numberp', '__xa_pv_s'],
                                                                                                                            ['__xa_b_not', ['__xa_b_f64p', '__xa_pv_s']],
                                                                                                                            ['__xa_b_>=', '__xa_pv_s', 5],
                                                                                                                            ['__xa_b_<=', '__xa_pv_s', 60],
                                                                                                                            ['__xa_b_fx=', ['__xa_b_fxmod', '__xa_pv_s', 5], 0],
                                                                                                                            ['__xa_plain_vec_p', '__xa_pv_t'],
                                                                                                                            ['__xa_b_fx=', ['__xa_b_vec-len', '__xa_pv_t'], 32],
                                                                                                                            [
                                                                                                                                'or',
                                                                                                                                ['__xa_b_null', '__xa_pv_r'],
                                                                                                                                ['and', ['__xa_plain_vec_p', '__xa_pv_r'], ['__xa_b_fx=', ['__xa_b_vec-len', '__xa_pv_r'], 32]]
                                                                                                                            ]
                                                                                                                        ]
                                                                                                                    ]
                                                                                                                ];
                                                                                                                false -> case al_truthy(xa_typ_is_vecn_p(Pt)) of
                                                                                                                    true -> K = xa_typ_vecn_kind(Pt),
                                                                                                                    N = xa_typ_vecn_len(Pt),
                                                                                                                    case (K =:= "vec") of
                                                                                                                        true -> xa_vecn_guard_and_len(['__xa_plain_vec_p', Vsym], ['__xa_b_vec-len', Vsym], N);
                                                                                                                        false -> case (K =:= "f64-vec") of
                                                                                                                            true -> xa_vecn_guard_and_len(['__xa_b_f64-vecp', Vsym], ['__xa_b_f64-vec-len', Vsym], N);
                                                                                                                            false -> case (K =:= "i64-vec") of
                                                                                                                                true -> xa_vecn_guard_and_len(['__xa_b_i64-vecp', Vsym], ['__xa_b_i64-vec-len', Vsym], N);
                                                                                                                                false -> case (K =:= "f32-vec") of
                                                                                                                                    true -> xa_vecn_guard_and_len(['__xa_b_f32-vecp', Vsym], ['__xa_b_f32-vec-len', Vsym], N);
                                                                                                                                    false -> case (K =:= "i32-vec") of
                                                                                                                                        true -> xa_vecn_guard_and_len(['__xa_b_i32-vecp', Vsym], ['__xa_b_i32-vec-len', Vsym], N);
                                                                                                                                        false -> xa_vecn_guard_and_len(['__xa_b_u8-vecp', Vsym], ['__xa_b_u8-vec-len', Vsym], N)
                                                                                                                                    end
                                                                                                                                end
                                                                                                                            end
                                                                                                                        end
                                                                                                                    end;
                                                                                                                    false -> case al_truthy(xa_typ_is_tup_p(Pt)) of
                                                                                                                        true -> N_1 = xa_parse_uint_str(al_sub(Pt, 4, al_len(Pt)), 0, 0),
                                                                                                                        ['and', ['__xa_plain_vec_p', Vsym], ['__xa_b_fx=', ['__xa_b_vec-len', Vsym], N_1]];
                                                                                                                        false -> case (is_list(Pt) andalso
                                                                                                                            al_truthy(xa_typ_is_struct_p(Pt)) andalso
                                                                                                                            (not (St0 =:= nil orelse St0 =:= []))) of
                                                                                                                            true -> Srec = xa_sb_get_val(Pt, St0),
                                                                                                                            case (Srec =:= nil orelse Srec =:= []) of
                                                                                                                                true -> nil;
                                                                                                                                false -> case (is_number(al_car(Srec)) andalso (al_car(Srec) >= 0)) of
                                                                                                                                    true -> Sn = al_sub(Pt, 7, al_len(Pt)),
                                                                                                                                    Tsym = al_sym(("__struct_" ++ Sn)),
                                                                                                                                    Tm = xa_sb_get_val((" ?typmeta:" ++ Sn), St0),
                                                                                                                                    Ntp = case (Tm =:= nil orelse Tm =:= []) of
                                                                                                                                        true -> 0;
                                                                                                                                        false -> al_nth(0, Tm)
                                                                                                                                    end,
                                                                                                                                    Isf64 = case (Ntp =:= 0) of true -> xa_typ_all_f64_fields_p(al_cdr(Srec)); false -> nil end,
                                                                                                                                    Isi64 = case al_truthy(Isf64) of
                                                                                                                                        true -> nil;
                                                                                                                                        false -> case (Ntp =:= 0) of true -> xa_typ_all_i64_fields_p(al_cdr(Srec)); false -> nil end
                                                                                                                                    end,
                                                                                                                                    case al_truthy(Isf64) of
                                                                                                                                        true -> ['__xa_raw_f64_struct_p', Vsym, al_car(Srec), [quote, Tsym]];
                                                                                                                                        false -> case al_truthy(Isi64) of
                                                                                                                                            true -> ['__xa_raw_i64_struct_p', Vsym, al_car(Srec), [quote, Tsym]];
                                                                                                                                            false -> [
                                                                                                                                                'and',
                                                                                                                                                ['__xa_plain_vec_p', Vsym],
                                                                                                                                                ['__xa_b_fx=', ['__xa_b_vec-len', Vsym], (al_car(Srec) + 1)],
                                                                                                                                                ['__xa_b_eq', ['__xa_b_vec-ref', Vsym, 0], [quote, Tsym]]
                                                                                                                                            ]
                                                                                                                                        end
                                                                                                                                    end;
                                                                                                                                    false -> case (is_number(al_car(Srec)) andalso (al_car(Srec) =:= -1) andalso al_pairp(al_cdr(Srec))) of
                                                                                                                                        true -> Drec = al_cdr(Srec),
                                                                                                                                        Base = al_car(Drec),
                                                                                                                                        Nvars = xa_list_len(al_nth(1, Drec)),
                                                                                                                                        [
                                                                                                                                            'and',
                                                                                                                                            ['__xa_plain_vec_p', Vsym],
                                                                                                                                            ['__xa_b_>=', ['__xa_b_vec-len', Vsym], 1],
                                                                                                                                            [
                                                                                                                                                'let',
                                                                                                                                                [['__xa_adt_t', ['__xa_b_vec-ref', Vsym, 0]]],
                                                                                                                                                [
                                                                                                                                                    'and',
                                                                                                                                                    ['__xa_b_numberp', '__xa_adt_t'],
                                                                                                                                                    ['__xa_b_not', ['__xa_b_f64p', '__xa_adt_t']],
                                                                                                                                                    ['__xa_b_>=', '__xa_adt_t', Base],
                                                                                                                                                    ['__xa_b_<', '__xa_adt_t', (Base + Nvars)]
                                                                                                                                                ]
                                                                                                                                            ]
                                                                                                                                        ];
                                                                                                                                        false -> nil
                                                                                                                                    end
                                                                                                                                end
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

%% Builds a shadow-proof `__xa_b_*` boolean predicate AST validating runtime value `vsym` against normalized type `pt`
%% (including nullable `"opt:..."` / `(opt . union)` wrappers and closed unions without direct self-recursion).
xa_inline_type_guard_core(Vsym, Pt, St0) ->
    case (is_list(Pt) andalso al_truthy(xa_typ_is_opt_p(Pt))) of
        true -> Ig = xa_inline_type_guard_base(Vsym, xa_typ_opt_inner(Pt), St0),
        case (Ig =:= nil orelse Ig =:= []) of
            true -> nil;
            false -> ['or', ['__xa_b_null', Vsym], Ig]
        end;
        false -> case ((is_list(Pt) andalso Pt =/= []) andalso (al_car(Pt) =:= opt)) of
            true -> Ig_1 = xa_inline_type_guard_base(Vsym, al_cdr(Pt), St0),
            case (Ig_1 =:= nil orelse Ig_1 =:= []) of
                true -> nil;
                false -> ['or', ['__xa_b_null', Vsym], Ig_1]
            end;
            false -> xa_inline_type_guard_base(Vsym, Pt, St0)
        end
    end.

%% Builds the `(or <m1-guard> <m2-guard> ...)` runtime check of a closed union, or `nil` when any member
%% is unguardable (an unguardable member makes the whole union unconstrained).
xa_inline_or_guard(Ms, Vsym, St0, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> nil;
                false -> al_cons('or', lists:reverse(Acc))
            end;
        false ->
            G = xa_inline_type_guard_core(Vsym, al_car(Ms), St0),
            case (G =:= nil orelse G =:= []) of
                true -> nil;
                false -> xa_inline_or_guard(al_cdr(Ms), Vsym, St0, al_cons(G, Acc))
            end
    end.

%% Normalizes a raw surface type inside a `lambda` parameter or return annotation for runtime guard emission
%% (passing `isstypes = t` for `st0` and treating function type parameters in `tpset` as erased `0`).
xa_inline_norm_lam_type(Rawt, St0, Tpset) ->
    xa_norm_type_in(Rawt, St0, true, Tpset, true).

%% Builds a guard statement `(if <pred> nil (__xa_b_error msg))` for `vsym` against `rawt`, or `nil` if unconstrained.
xa_inline_type_guard_stmt(Vsym, Rawt, Msg, St0, Tpset) ->
    Pt = xa_inline_norm_lam_type(Rawt, St0, Tpset),
    Pred = xa_inline_type_guard_core(Vsym, Pt, St0),
    case (Pred =:= nil orelse Pred =:= []) of
        true -> nil;
        false -> ['if', Pred, nil, ['__xa_b_error', Msg]]
    end.

%% Collects inline runtime parameter guard statements for all typed parameters `(x T)` of a `lambda`.
xa_wrap_lam_param_guards(Rawps, St0, Tpset, Acc) ->
    case (Rawps =:= nil orelse Rawps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Rawps),
            case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                true ->
                    Psym = al_car(P),
                    Rawt = al_nth(1, P),
                    G = xa_inline_type_guard_stmt(
                        Psym,
                        Rawt,
                        ("Type error: lambda parameter " ++ (al_str(Psym) ++ " failed runtime type check")),
                        St0,
                        Tpset
                    ),
                    xa_wrap_lam_param_guards(
                        al_cdr(Rawps),
                        St0,
                        Tpset,
                        case (G =:= nil orelse G =:= []) of
                            true -> Acc;
                            false -> al_cons(G, Acc)
                        end
                    );
                false -> xa_wrap_lam_param_guards(al_cdr(Rawps), St0, Tpset, Acc)
            end
    end.

%% Collects temporary symbols and inline runtime return guard statements for `(values T1 ... TN)` lambda return types.
xa_wrap_lam_mv_ret_loop(Ts, Idx, St0, Tpset, Syms, Guards) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> al_cons(lists:reverse(Syms), lists:reverse(Guards));
        false ->
            Vs = al_sym(("__xa_lr" ++ al_str(Idx))),
            G = xa_inline_type_guard_stmt(
                Vs,
                al_car(Ts),
                ("Type error: lambda return slot " ++ (al_str(Idx) ++ " failed runtime type check")),
                St0,
                Tpset
            ),
            xa_wrap_lam_mv_ret_loop(
                al_cdr(Ts),
                (Idx + 1),
                St0,
                Tpset,
                al_cons(Vs, Syms),
                case (G =:= nil orelse G =:= []) of
                    true -> Guards;
                    false -> al_cons(G, Guards)
                end
            )
    end.

%% Maps a normalized single-value lambda return type `pt` to its O(1)-stack `rt_tail_guard` AIR kind
%% (`"any"` for unconstrained/bool/type-param, scalar/built-in kind string, or `nil` for composite guards).
xa_lam_rt_tail_guard_kind(Pt) ->
    case ((Pt =:= nil orelse Pt =:= []) orelse (Pt =:= 0) orelse (Pt =:= "bool")) of
        true -> "any";
        false -> case (Pt =:= 1) of
            true -> "fix";
            false -> case (Pt =:= "str") of
                true -> "string";
                false -> case (Pt =:= "sym") of
                    true -> "symbol";
                    false -> case (Pt =:= "fn") of
                        true -> "closure";
                        false -> case (is_list(Pt) andalso
                            al_truthy(xa_str_in(
                                Pt,
                                "f64",
                                "pair",
                                "list",
                                "vec",
                                "map",
                                "slice",
                                "ext-bytes",
                                "mut-bytes",
                                "pid",
                                "future",
                                "i64-vec",
                                "f64-vec",
                                "f32-vec",
                                "i32-vec",
                                "u8-vec"
                            ))) of
                            true -> Pt;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Wraps a single-value (or 1-slot `(values T)`) lambda return, selecting O(1)-stack AIR `rt_tail_guard`
%% via `(cons gk body)` for `any`/bool/type-param/scalar/built-in types and an inline guard for composite types.
xa_wrap_lam_single_ret_guard(Body, Rawt, St0, Tpset) ->
    Pt = xa_inline_norm_lam_type(Rawt, St0, Tpset),
    Tgk = xa_lam_rt_tail_guard_kind(Pt),
    case (not (Tgk =:= nil orelse Tgk =:= [])) of
        true -> al_cons(Tgk, Body);
        false ->
            Pred = xa_inline_type_guard_core('__xa_lr', Pt, St0),
            case (Pred =:= nil orelse Pred =:= []) of
                true -> al_cons("any", Body);
                false ->
                    [nil | [
    [
        'let',
        [['__xa_lr', xa_mac_mk_progn(Body)]],
        ['if', Pred, '__xa_lr', ['__xa_b_error', "Runtime type error\n"]]
    ]
]]
            end
    end.

%% Wraps a stripped `lambda` body with return-guard metadata (`(cons tail-gk body)`): single-value and
%% 1-slot `(values T)` scalar/any/bool returns use O(1)-stack `rt_tail_guard`; composite single returns and
%% guarded 2+-slot `(values ...)` use inline guards; unguarded 2+-slot `(values ...)` stays unwrapped for TCO.
xa_wrap_lam_ret_guard(Body, Hasret, Rawret, St0, Tpset) ->
    case ((Hasret =:= nil orelse Hasret =:= []) orelse (Body =:= nil orelse Body =:= [])) of
        true -> al_cons(nil, Body);
        false -> case ((is_list(Rawret) andalso Rawret =/= []) andalso
            is_atom(al_car(Rawret)) andalso
            (string:lowercase(al_str(al_car(Rawret))) =:= "values") andalso
            al_pairp(al_cdr(Rawret))) of
            true -> Slots = al_cdr(Rawret),
            case al_null(al_cdr(Slots)) of
                true -> xa_wrap_lam_single_ret_guard(Body, al_car(Slots), St0, Tpset);
                false ->
                    Mvr = xa_wrap_lam_mv_ret_loop(Slots, 0, St0, Tpset, nil, nil),
                    Syms = al_car(Mvr),
                    Guards = al_cdr(Mvr),
                    case (Guards =:= nil orelse Guards =:= []) of
                        true -> al_cons(nil, Body);
                        false -> [nil | [['mv-let' | [Syms | al_cons(xa_mac_mk_progn(Body), xa_append_fast(Guards, [al_cons(values, Syms)]))]]]]
                    end
            end;
            false -> xa_wrap_lam_single_ret_guard(Body, Rawret, St0, Tpset)
        end
    end.

%% Explicit-stack list walker helper for `xa-strip-la-eval` removing post-typecheck let/bind/lambda annotations.
xa_strip_la_list(Xs, Kstk, St0, Tpset) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_strip_la_cont(nil, Kstk, St0, Tpset);
        false -> xa_strip_la_eval(al_car(Xs), al_cons([0, nil, al_cdr(Xs)], Kstk), St0, Tpset)
    end.

%% Explicit-stack `case` clause walker helper for `xa-strip-la-eval`.
xa_strip_la_clauses(Cls, Kstk, St0, Tpset) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xa_strip_la_cont(nil, Kstk, St0, Tpset);
        false ->
            Cl0 = al_car(Cls),
            xa_strip_la_list(al_cdr(Cl0), al_cons([4, nil, al_cdr(Cls), al_car(Cl0)], Kstk), St0, Tpset)
    end.

%% Strips 3-arg `(__xa_uniq ...)` wrappers, typed `mv-let` binders, and typed `lambda` headers after type checking,
%% injecting shadow-proof `__xa_b_*` runtime parameter/return guards on typed lambdas. A contract's non-copying `!T`
%% rebind of a `cc-borrow` read (xa-cc-borrow-read-p) loses its cast too, so AIR lowering grants the rebound name no
%% in-place ownership of the parameter an `ensures` reads after the body.
xa_strip_la_eval(Expr, Kstk, St0, Tpset) ->
    case al_null((is_list(Expr) andalso Expr =/= [])) of
        true -> xa_strip_la_cont(Expr, Kstk, St0, Tpset);
        false ->
            Hd = al_car(Expr),
            Args = al_cdr(Expr),
            case al_null(is_atom(Hd)) of
                true -> xa_strip_la_list(Expr, Kstk, St0, Tpset);
                false ->
                    Hn = al_str(Hd),
                    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                        true -> xa_strip_la_cont(Expr, Kstk, St0, Tpset);
                        false -> case (Hn =:= "__xa_uniq") of
                            true -> case al_null(al_pairp(al_cdr(Args))) of
                                true -> xa_strip_la_cont(Expr, Kstk, St0, Tpset);
                                false -> case (al_null(al_car(Args)) orelse al_truthy(xa_cc_borrow_read_p(al_nth(1, Args)))) of
                                    true -> xa_strip_la_eval(al_nth(1, Args), Kstk, St0, Tpset);
                                    false -> xa_strip_la_eval(al_nth(1, Args), al_cons([5, Hd, al_car(Args)], Kstk), St0, Tpset)
                                end
                            end;
                            false -> case ((Hn =:= "let") orelse (Hn =:= "let*")) of
                                true -> Bnds = al_car(Args),
                                Body = al_cdr(Args),
                                case (Bnds =:= nil orelse Bnds =:= []) of
                                    true -> xa_strip_la_list(Body, al_cons([1, [Hd, nil]], Kstk), St0, Tpset);
                                    false ->
                                        B0 = al_car(Bnds),
                                        xa_strip_la_eval(
                                            al_nth(1, B0),
                                            al_cons([2, Hd, nil, al_cdr(Bnds), Body, al_car(B0)], Kstk),
                                            St0,
                                            Tpset
                                        )
                                end;
                                false -> case (Hn =:= "cond") of
                                    true -> case (Args =:= nil orelse Args =:= []) of
                                        true -> xa_strip_la_cont(Expr, Kstk, St0, Tpset);
                                        false -> xa_strip_la_list(al_car(Args), [[3, nil, al_cdr(Args)] | al_cons([1, [Hd]], Kstk)], St0, Tpset)
                                    end;
                                    false -> case (Hn =:= "case") of
                                        true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                            true -> xa_strip_la_cont(Expr, Kstk, St0, Tpset);
                                            false -> xa_strip_la_eval(al_car(Args), al_cons([6, Hd, al_cdr(Args)], Kstk), St0, Tpset)
                                        end;
                                        false -> case (Hn =:= "mv-let") of
                                            true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                true -> xa_strip_la_cont(Expr, Kstk, St0, Tpset);
                                                false ->
                                                    Vnames = xa_pure_param_names(al_car(Args), nil),
                                                    xa_strip_la_eval(al_nth(1, Args), al_cons([7, Hd, Vnames, al_cdr(al_cdr(Args))], Kstk), St0, Tpset)
                                            end;
                                            false -> case (Hn =:= "lambda") of
                                                true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                                    true -> xa_strip_la_cont(Expr, Kstk, St0, Tpset);
                                                    false ->
                                                        Lh = xa_parse_lambda_hdr(Args),
                                                        Rawps = al_nth(0, Lh),
                                                        Pnames = al_nth(1, Lh),
                                                        Hasret = al_nth(2, Lh),
                                                        Rawret = al_nth(3, Lh),
                                                        Lbody = al_nth(4, Lh),
                                                        xa_strip_la_list(Lbody, al_cons([8, Hd, Rawps, Pnames, Hasret, Rawret], Kstk), St0, Tpset)
                                                end;
                                                false -> case (Hn =:= "__xa_setq") of
                                                    true -> case al_null(al_pairp(al_cdr(Args))) of
                                                        true -> xa_strip_la_cont(Expr, Kstk, St0, Tpset);
                                                        false -> xa_strip_la_eval(al_nth(1, Args), al_cons([5, Hd, al_car(Args)], Kstk), St0, Tpset)
                                                    end;
                                                    false -> xa_strip_la_list(Args, al_cons([1, [Hd]], Kstk), St0, Tpset)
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

%% Continuation step rebuilding rewritten AST forms (including guarded stripped lambdas) for `xa-strip-la-eval`.
xa_strip_la_cont(Val, Kstk, St0, Tpset) ->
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
                    true -> xa_strip_la_cont(lists:reverse(Ndone), Rem, St0, Tpset);
                    false -> xa_strip_la_eval(al_car(Todo), al_cons([0, Ndone, al_cdr(Todo)], Rem), St0, Tpset)
                end;
                false -> case (Kind =:= 1) of
                    true -> xa_strip_la_cont(xa_append_fast(al_nth(1, Fr), Val), Rem, St0, Tpset);
                    false -> case (Kind =:= 2) of
                        true -> Hd = al_nth(1, Fr),
                        Ndone_1 = al_cons([al_nth(5, Fr), Val], al_nth(2, Fr)),
                        Btodo = al_nth(3, Fr),
                        Body = al_nth(4, Fr),
                        case (Btodo =:= nil orelse Btodo =:= []) of
                            true -> xa_strip_la_list(Body, al_cons([1, [Hd, lists:reverse(Ndone_1)]], Rem), St0, Tpset);
                            false ->
                                Bn = al_car(Btodo),
                                xa_strip_la_eval(
                                    al_nth(1, Bn),
                                    al_cons([2, Hd, Ndone_1, al_cdr(Btodo), Body, al_car(Bn)], Rem),
                                    St0,
                                    Tpset
                                )
                        end;
                        false -> case (Kind =:= 3) of
                            true -> Ndone_2 = al_cons(Val, al_nth(1, Fr)),
                            Todo_1 = al_nth(2, Fr),
                            case (Todo_1 =:= nil orelse Todo_1 =:= []) of
                                true -> xa_strip_la_cont(lists:reverse(Ndone_2), Rem, St0, Tpset);
                                false -> xa_strip_la_list(al_car(Todo_1), al_cons([3, Ndone_2, al_cdr(Todo_1)], Rem), St0, Tpset)
                            end;
                            false -> case (Kind =:= 4) of
                                true -> Ncl = al_cons(al_nth(3, Fr), Val),
                                Ndone_3 = al_cons(Ncl, al_nth(1, Fr)),
                                Todo_2 = al_nth(2, Fr),
                                case (Todo_2 =:= nil orelse Todo_2 =:= []) of
                                    true -> xa_strip_la_cont(lists:reverse(Ndone_3), Rem, St0, Tpset);
                                    false ->
                                        Nxt = al_car(Todo_2),
                                        xa_strip_la_list(al_cdr(Nxt), al_cons([4, Ndone_3, al_cdr(Todo_2), al_car(Nxt)], Rem), St0, Tpset)
                                end;
                                false -> case (Kind =:= 5) of
                                    true -> xa_strip_la_cont([al_nth(1, Fr), al_nth(2, Fr), Val], Rem, St0, Tpset);
                                    false -> case (Kind =:= 6) of
                                        true -> xa_strip_la_clauses(al_nth(2, Fr), al_cons([1, [al_nth(1, Fr), Val]], Rem), St0, Tpset);
                                        false -> case (Kind =:= 7) of
                                            true -> xa_strip_la_list(al_nth(3, Fr), al_cons([1, [al_nth(1, Fr), al_nth(2, Fr), Val]], Rem), St0, Tpset);
                                            false -> Hd_1 = al_nth(1, Fr),
                                            Rawps = al_nth(2, Fr),
                                            Pnames = al_nth(3, Fr),
                                            Hasret = al_nth(4, Fr),
                                            Rawret = al_nth(5, Fr),
                                            Rg = xa_wrap_lam_ret_guard(Val, Hasret, Rawret, St0, Tpset),
                                            Retgk = al_car(Rg),
                                            B1 = al_cdr(Rg),
                                            Pgs = xa_wrap_lam_param_guards(Rawps, St0, Tpset, nil),
                                            B2 = case (Pgs =:= nil orelse Pgs =:= []) of
                                                true -> B1;
                                                false -> xa_append_fast(Pgs, B1)
                                            end,
                                            B3 = case (Retgk =:= nil orelse Retgk =:= []) of
                                                true -> B2;
                                                false -> al_cons(['__xa_lam_ret', Retgk], B2)
                                            end,
                                            xa_strip_la_cont([Hd_1 | al_cons(Pnames, B3)], Rem, St0, Tpset)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Read-only mirror of an AST rewriter's traversal: walks the current item list `xs` of `kind` (0: expressions,
%% 1: checked `let` bindings, 2: `cond` clauses, 3: `case` clauses, 4: a `case` scrutinee then its clauses) and the
%% suspended `(kind . items)` frames in `stk`, dispatching heads as `xa-strip-la-eval` (mode 0) or
%% `xa-ta-rw-expr-eval` (mode 1) does: returns t when the rewrite could rebuild a node differently (a form it rewrites,
%% a shape it normalizes, or a malformed list it rejects).
xa_rw_need_loop(Kind, Xs, Stk, Mode) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> case (Stk =:= nil orelse Stk =:= []) of
            true -> nil;
            false ->
                Fr = al_car(Stk),
                xa_rw_need_loop(al_car(Fr), al_cdr(Fr), al_cdr(Stk), Mode)
        end;
        false -> case al_null((is_list(Xs) andalso Xs =/= [])) of
            true -> true;
            false -> X = al_car(Xs),
            Rest = al_cdr(Xs),
            case (Kind =:= 1) of
                true -> xa_rw_need_step(al_car(al_cdr(X)), 1, Rest, Stk, Mode);
                false -> case (Kind =:= 2) of
                    true -> case (X =:= nil orelse X =:= []) of
                        true -> xa_rw_need_loop(2, Rest, Stk, Mode);
                        false -> case (is_list(X) andalso X =/= []) of
                            true -> xa_rw_need_loop(0, X, xa_rw_need_push(2, Rest, Stk), Mode);
                            false -> true
                        end
                    end;
                    false -> case (Kind =:= 3) of
                        true -> case ((is_list(X) andalso X =/= []) andalso al_null(xa_mpat_rich_p(al_car(X)))) of
                            true -> xa_rw_need_loop(0, al_cdr(X), xa_rw_need_push(3, Rest, Stk), Mode);
                            false -> true
                        end;
                        false -> case (Kind =:= 4) of
                            true -> xa_rw_need_step(X, 3, Rest, Stk, Mode);
                            false -> xa_rw_need_step(X, 0, Rest, Stk, Mode)
                        end
                    end
                end
            end
        end
    end.

%% Suspends the remaining items `rest` of `kind` on `stk` (an exhausted list needs no frame).
xa_rw_need_push(Kind, Rest, Stk) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> Stk;
        false -> al_cons(al_cons(Kind, Rest), Stk)
    end.

%% Examines one expression `x` for `xa-rw-need-loop`, then resumes with the remaining items `rest` of `kind`.
xa_rw_need_step(X, Kind, Rest, Stk, Mode) ->
    case al_null((is_list(X) andalso X =/= [])) of
        true -> xa_rw_need_loop(Kind, Rest, Stk, Mode);
        false -> case (Mode =:= 0) of
            true -> xa_strip_la_need_expr(X, Kind, Rest, Stk);
            false -> xa_ta_rw_need_expr(X, Kind, Rest, Stk)
        end
    end.

%% Compound-expression step of `xa-rw-need-loop` mode 0, dispatching on the head exactly as `xa-strip-la-eval` does
%% (symbols are interned case-folded, so `case` keys match its name comparisons).
xa_strip_la_need_expr(X, Kind, Rest, Stk) ->
    Hd = al_car(X),
    Args = al_cdr(X),
    case al_null(is_atom(Hd)) of
        true -> xa_rw_need_loop(0, X, xa_rw_need_push(Kind, Rest, Stk), 0);
        false ->
            case Hd of
                quote -> xa_rw_need_loop(Kind, Rest, Stk, 0);
                AlCase_1 when AlCase_1 =:= 'let'; AlCase_1 =:= 'let*' -> case ((is_list(Args) andalso Args =/= []) andalso al_truthy(xa_mod_bnds_pair_list_p(al_car(Args)))) of
                    true ->
                        xa_rw_need_loop(
                            1,
                            al_car(Args),
                            xa_rw_need_push(0, al_cdr(Args), xa_rw_need_push(Kind, Rest, Stk)),
                            0
                        );
                    false -> true
                end;
                'cond' -> case (Args =:= nil orelse Args =:= []) of
                    true -> xa_rw_need_loop(Kind, Rest, Stk, 0);
                    false -> xa_rw_need_loop(2, Args, xa_rw_need_push(Kind, Rest, Stk), 0)
                end;
                'case' -> case (is_list(Args) andalso Args =/= []) of
                    true -> xa_rw_need_loop(4, Args, xa_rw_need_push(Kind, Rest, Stk), 0);
                    false -> xa_rw_need_loop(Kind, Rest, Stk, 0)
                end;
                'mv-let' -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                    true -> true;
                    false -> xa_rw_need_loop(Kind, Rest, Stk, 0)
                end;
                lambda -> case (is_list(Args) andalso Args =/= []) of
                    true -> true;
                    false -> xa_rw_need_loop(Kind, Rest, Stk, 0)
                end;
                _ -> Hn = al_str(Hd),
                case (Hn =:= "__xa_vec_lit") of
                    true -> xa_rw_need_loop(Kind, Rest, Stk, 0);
                    false -> case ((Hn =:= "__xa_uniq") orelse (Hn =:= "__xa_setq")) of
                        true -> case al_pairp(al_cdr(Args)) of
                            true -> true;
                            false -> xa_rw_need_loop(Kind, Rest, Stk, 0)
                        end;
                        false -> xa_rw_need_loop(0, Args, xa_rw_need_push(Kind, Rest, Stk), 0)
                    end
                end
            end
    end.

%% Applies `xa-strip-la-list` across all module `defun` bodies so downstream `-O2` and codegen see clean guarded ASTs;
%% a 4-slot record whose body stripping would rebuild unchanged (`xa-rw-need-loop` mode 0) is kept as is.
xa_strip_la_defuns(Names, Funs, St0) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Funs;
        false ->
            Fn = al_car(Names),
            Frec = xa_sb_get_val(Fn, Funs),
            case ((Frec =:= nil orelse Frec =:= []) orelse
                al_null(al_nth(3, Frec)) orelse
                (al_null(al_cdr(al_cdr(al_cdr(al_cdr(Frec))))) andalso
                    al_null(xa_rw_need_loop(0, al_nth(3, Frec), nil, 0)))) of
                true -> xa_strip_la_defuns(al_cdr(Names), Funs, St0);
                false ->
                    Fntps = case (St0 =:= nil orelse St0 =:= []) of
                        true -> nil;
                        false -> xa_sb_get_val((" ?gfntp:" ++ Fn), St0)
                    end,
                    Tpset = case (Fntps =:= nil orelse Fntps =:= []) of
                        true -> nil;
                        false -> xa_str_list_to_avl(Fntps, nil)
                    end,
                    Nbody = xa_strip_la_list(al_nth(3, Frec), nil, St0, Tpset),
                    Nrec = [al_nth(0, Frec), al_nth(1, Frec), al_nth(2, Frec), Nbody],
                    xa_strip_la_defuns(al_cdr(Names), xa_sb_put(Fn, Nrec, Funs), St0)
            end
    end.

%% Strips typed-let/bind/lambda annotation wrappers from `mod` when `" ?has_let_ann"` is set, emitting lambda runtime guards.
xa_strip_let_ann_mod(Mod) ->
    Tt = xa_cmod_typtbl(Mod),
    St = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    case ((St =:= nil orelse St =:= []) orelse al_null(xa_sb_get_val(" ?has_let_ann", St))) of
        true -> Mod;
        false ->
            Names = case al_truthy(xa_sb_has_p(" ?let_ann_fns", St)) of
                true -> xa_sb_get_val(" ?let_ann_fns", St);
                false -> xa_cmod_xcmfunord(Mod)
            end,
            Nfuns = xa_strip_la_defuns(Names, xa_cmod_xcmfuns(Mod), St),
            Ntops = begin
                Ts = xa_cmod_xcmtops(Mod),
                case ((Ts =:= nil orelse Ts =:= []) orelse al_null(xa_rw_need_loop(0, Ts, nil, 0))) of
                    true -> Ts;
                    false -> xa_strip_la_list(Ts, nil, St, nil)
                end
            end,
            V = al_cdr(al_cdr(al_cdr(Mod))),
            Mod1 = xa_cmod_with_v(Mod, al_put(al_put(V, 0, Nfuns), 4, Ntops)),
            Nst = xa_sb_put(
                " ?has_let_ann",
                nil,
                case al_truthy(xa_sb_has_p(" ?let_ann_fns", St)) of
                    true -> maps:remove(" ?let_ann_fns", St);
                    false -> St
                end
            ),
            xa_cmod_set_typtbl(Mod1, [al_car(Tt), Nst])
    end.

%% Explicit-stack validator enforcing `--strict-types` on one raw type expression: rejects explicit `any` and
%% bare unparameterized containers (`vec`, `list`, `map`, `pair`, `pvec`, `fn`, `future`, `tuple`, generic user types).
xa_strict_check_raw_type_loop(Stk, St0, Ctx, What) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            T0 = al_car(Stk),
            Rem = al_cdr(Stk),
            case (T0 =:= nil orelse T0 =:= []) of
                true -> xa_strict_check_raw_type_loop(Rem, St0, Ctx, What);
                false -> case al_truthy(xa_bor_type_p(T0)) of
                    true -> xa_strict_check_raw_type_loop(al_cons(xa_bor_erase(T0), Rem), St0, Ctx, What);
                    false -> case (not al_null(xa_eff_token_name(T0))) of
                        true -> xa_strict_check_raw_type_loop(Rem, St0, Ctx, What);
                        false -> case is_atom(T0) of
                            true -> Raws = string:lowercase(al_str(T0)),
                            Low = case al_truthy(xa_type_is_unique_p(T0)) of
                                true -> xa_type_unique_base(T0);
                                false -> Raws
                            end,
                            case ((Low =:= "any") orelse (Low =:= "t")) of
                                true -> error(("Strict type error in " ++ (Ctx ++ (": explicit '" ++ (Low ++ ("' is forbidden in " ++ What))))));
                                false -> case (Low =:= "pid") of
                                    true -> error(("Strict type error in " ++ (Ctx ++ (": bare pid requires a message type argument (pid M) in " ++ What))));
                                    false -> case al_truthy(xa_str_in(Low, "vec", "vector", "list", "map", "pair", "pvec", "fn", "function", "future", "tuple")) of
                                        true -> error(("Strict type error in " ++ (Ctx ++ (": unparameterized container '" ++ (Low ++ ("' is forbidden in " ++ What))))));
                                        false -> case al_truthy(begin
                                            Tm = case (St0 =:= nil orelse St0 =:= []) of
                                                true -> nil;
                                                false -> xa_sb_get_val((" ?typmeta:" ++ Low), St0)
                                            end,
                                            ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_nth(0, Tm) > 0))
                                        end) of
                                            true -> error(("Strict type error in " ++ (Ctx ++ (": unparameterized generic type '" ++ (Low ++ ("' is forbidden in " ++ What))))));
                                            false -> xa_strict_check_raw_type_loop(Rem, St0, Ctx, What)
                                        end
                                    end
                                end
                            end;
                            false -> case ((is_list(T0) andalso T0 =/= []) andalso is_atom(al_car(T0))) of
                                true -> Hs = string:lowercase(al_str(al_car(T0))),
                                case (Hs =:= "quote") of
                                    true -> xa_strict_check_raw_type_loop(Rem, St0, Ctx, What);
                                    false -> case (Hs =:= "fn") of
                                        true -> Args = al_cdr(T0),
                                        Fps = case (is_list(Args) andalso Args =/= []) of
                                            true -> al_car(Args);
                                            false -> nil
                                        end,
                                        Fret = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                            true -> al_nth(1, Args);
                                            false -> nil
                                        end,
                                        S1 = case al_truthy(xa_proper_list_p(Fps)) of
                                            true -> xa_rev_prepend(Fps, Rem);
                                            false -> Rem
                                        end,
                                        xa_strict_check_raw_type_loop(al_cons(Fret, S1), St0, Ctx, What);
                                        false -> xa_strict_check_raw_type_loop(
                                            case al_truthy(xa_proper_list_p(al_cdr(T0))) of
                                                true -> xa_rev_prepend(al_cdr(T0), Rem);
                                                false -> al_cons(al_cdr(T0), Rem)
                                            end,
                                            St0,
                                            Ctx,
                                            What
                                        )
                                    end
                                end;
                                false -> case (is_list(T0) andalso T0 =/= []) of
                                    true -> xa_strict_check_raw_type_loop([al_car(T0) | al_cons(al_cdr(T0), Rem)], St0, Ctx, What);
                                    false -> xa_strict_check_raw_type_loop(Rem, St0, Ctx, What)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Pushes post-expansion `let`/`let*` initializer expressions onto the `--strict-types` body walk stack without
%% rejecting compiler-synthesized `__xa_*` bindings.
xa_strict_push_let_bnds(Bnds, Rem) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> Rem;
        false ->
            B = al_car(Bnds),
            xa_strict_push_let_bnds(
                al_cdr(Bnds),
                case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                    true -> al_cons(al_nth(1, B), Rem);
                    false -> Rem
                end
            )
    end.

%% Pushes `case` clause bodies (skipping key datums like `quote`) onto the `--strict-types` body walk stack.
xa_strict_push_case_cls(Cls, Rem) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Rem;
        false ->
            Cl = al_car(Cls),
            xa_strict_push_case_cls(
                al_cdr(Cls),
                case (is_list(Cl) andalso Cl =/= []) of
                    true -> xa_rev_prepend(al_cdr(Cl), Rem);
                    false -> Rem
                end
            )
    end.

%% Pushes all `cond` clause test and body expressions onto the `--strict-types` body walk stack.
xa_strict_push_cond_cls(Cls, Rem) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Rem;
        false ->
            Cl = al_car(Cls),
            xa_strict_push_cond_cls(
                al_cdr(Cls),
                case (is_list(Cl) andalso Cl =/= []) of
                    true -> xa_rev_prepend(Cl, Rem);
                    false -> Rem
                end
            )
    end.

%% Validates all inline surface type annotations inside `exprs` (`let`, `lambda`, `mv-let`/`bind`) under `--strict-types`.
xa_strict_check_body_loop(Stk, St0, Fn) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_null((is_list(E) andalso E =/= [])) of
                true -> xa_strict_check_body_loop(Rem, St0, Fn);
                false ->
                    Hd = al_car(E),
                    Args = al_cdr(E),
                    case al_null(is_atom(Hd)) of
                        true -> xa_strict_check_body_loop(xa_rev_prepend(E, Rem), St0, Fn);
                        false ->
                            Hn = al_str(Hd),
                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                true -> xa_strict_check_body_loop(Rem, St0, Fn);
                                false -> case ((Hn =:= "__xa_uniq") andalso
                                    al_pairp(al_cdr(Args)) andalso
                                    al_pairp(al_cdr(al_cdr(Args))) andalso
                                    al_pairp(al_nth(2, Args)) andalso
                                    (al_car(al_nth(2, Args)) =:= quote) andalso
                                    al_pairp(al_cdr(al_nth(2, Args)))) of
                                    true -> _Ok = xa_strict_check_raw_type_loop([al_nth(1, al_nth(2, Args))], St0, Fn, "let binding"),
                                    xa_strict_check_body_loop(al_cons(al_nth(1, Args), Rem), St0, Fn);
                                    false -> case ((Hn =:= "lambda") andalso (is_list(Args) andalso Args =/= [])) of
                                        true -> Lh = xa_parse_lambda_hdr(Args),
                                        _Pk = xa_strict_check_typed_binders(al_nth(0, Lh), St0, Fn, "lambda parameter"),
                                        _Rk = case al_truthy(al_nth(2, Lh)) of
                                            true -> xa_strict_check_raw_type_loop([al_nth(3, Lh)], St0, Fn, "lambda return type");
                                            false -> true
                                        end,
                                        xa_strict_check_body_loop(xa_rev_prepend(al_nth(4, Lh), Rem), St0, Fn);
                                        false -> case ((Hn =:= "mv-let") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                            true -> _Bk = xa_strict_check_typed_binders(al_car(Args), St0, Fn, "bind variable"),
                                            xa_strict_check_body_loop(
                                                al_cons(al_nth(1, Args), xa_rev_prepend(al_cdr(al_cdr(Args)), Rem)),
                                                St0,
                                                Fn
                                            );
                                            false -> case (((Hn =:= "let") orelse (Hn =:= "let*")) andalso (is_list(Args) andalso Args =/= [])) of
                                                true -> xa_strict_check_body_loop(
                                                    xa_rev_prepend(al_cdr(Args), xa_strict_push_let_bnds(al_car(Args), Rem)),
                                                    St0,
                                                    Fn
                                                );
                                                false -> case ((Hn =:= "case") andalso (is_list(Args) andalso Args =/= [])) of
                                                    true -> xa_strict_check_body_loop(
                                                        al_cons(al_car(Args), xa_strict_push_case_cls(al_cdr(Args), Rem)),
                                                        St0,
                                                        Fn
                                                    );
                                                    false -> case (Hn =:= "cond") of
                                                        true -> xa_strict_check_body_loop(xa_strict_push_cond_cls(Args, Rem), St0, Fn);
                                                        false -> xa_strict_check_body_loop(xa_rev_prepend(Args, Rem), St0, Fn)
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

%% Checks every explicitly typed binder `(x T)` in a `lambda` or `mv-let` binder list under `--strict-types`; the
%% reserved element binder `__xa_re` of a generated element-refinement check is exempt (user code cannot bind it).
xa_strict_check_typed_binders(Bs, St0, Fn, What) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> true;
        false ->
            B = al_car(Bs),
            case ((is_list(B) andalso B =/= []) andalso
                al_pairp(al_cdr(B)) andalso
                (not (al_car(B) =:= '__xa_re'))) of
                true ->
                    _Ok = xa_strict_check_raw_type_loop([al_nth(1, B)], St0, Fn, (What ++ (" " ++ al_str(al_car(B))))),
                    xa_strict_check_typed_binders(al_cdr(Bs), St0, Fn, What);
                false -> xa_strict_check_typed_binders(al_cdr(Bs), St0, Fn, What)
            end
    end.

%% Checks all parameter annotations of user function `fn` under `--strict-types`.
xa_strict_check_fn_params(Fn, Params, Rawps, St0) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> true;
        false ->
            P = al_car(Params),
            Rt = case (is_list(Rawps) andalso Rawps =/= []) of
                true -> al_car(Rawps);
                false -> nil
            end,
            case al_truthy(xa_rest_marker_p(P)) of
                true -> xa_strict_check_fn_params(
                    Fn,
                    al_cdr(Params),
                    case (is_list(Rawps) andalso Rawps =/= []) of
                        true -> al_cdr(Rawps);
                        false -> nil
                    end,
                    St0
                );
                false -> case (Rt =:= nil orelse Rt =:= []) of
                    true -> error(("Strict type error in " ++ (Fn ++ (": missing type annotation for parameter " ++ al_str(P)))));
                    false -> _Ok = xa_strict_check_raw_type_loop([Rt], St0, Fn, ("parameter " ++ al_str(P))),
                    xa_strict_check_fn_params(
                        Fn,
                        al_cdr(Params),
                        case (is_list(Rawps) andalso Rawps =/= []) of
                            true -> al_cdr(Rawps);
                            false -> nil
                        end,
                        St0
                    )
                end
            end
    end.

%% Checks all field type annotations of a user `struct` or `data` variant list under `--strict-types`.
xa_strict_check_fields(Fts, St0, Ctx) ->
    case (Fts =:= nil orelse Fts =:= []) of
        true -> true;
        false -> case (al_null(al_car(Fts)) orelse (al_car(Fts) =:= 0)) of
            true -> error(("Strict type error in " ++ (Ctx ++ ": missing field type annotation")));
            false -> _Ok = xa_strict_check_raw_type_loop([al_car(Fts)], St0, Ctx, "field"),
            xa_strict_check_fields(al_cdr(Fts), St0, Ctx)
        end
    end.

%% Checks every variant of a user `data` declaration under `--strict-types`.
xa_strict_check_data_vars(Vars, St0, Ctx) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> true;
        false ->
            V = al_car(Vars),
            _Ok = case (is_list(V) andalso V =/= []) of
                true -> xa_strict_check_fields(al_cdr(V), St0, Ctx);
                false -> true
            end,
            xa_strict_check_data_vars(al_cdr(Vars), St0, Ctx)
    end.

%% Checks all user `struct` and `data` definitions recorded under `" ?user_types"` for `--strict-types` (the
%% compiler's metadata-only dyn structs, whose internal receiver slot is unnameable, are exempt).
xa_strict_check_user_types(Names, St0) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> true;
        false ->
            Nm = al_car(Names),
            Tm = xa_sb_get_val((" ?typmeta:" ++ Nm), St0),
            case ((Tm =:= nil orelse Tm =:= []) orelse al_truthy(xa_trdyn_name_p(Nm))) of
                true -> xa_strict_check_user_types(al_cdr(Names), St0);
                false ->
                    _Ok = case al_truthy(al_nth(3, Tm)) of
                        true -> xa_strict_check_data_vars(al_nth(2, Tm), St0, ("data " ++ Nm));
                        false -> xa_strict_check_fields(al_nth(2, Tm), St0, ("struct " ++ Nm))
                    end,
                    xa_strict_check_user_types(al_cdr(Names), St0)
            end
    end.

%% Checks all user `(type Name ...)` alias targets recorded under `" ?user_taliases"` for `--strict-types`.
xa_strict_check_user_taliases(Aliases, St0) ->
    case (Aliases =:= nil orelse Aliases =:= []) of
        true -> true;
        false ->
            Al = al_car(Aliases),
            _Ok = xa_strict_check_raw_type_loop([al_cdr(Al)], St0, ("type " ++ al_car(Al)), "alias target"),
            xa_strict_check_user_taliases(al_cdr(Aliases), St0)
    end.

%% Checks all non-stdlib, non-generated user `def`/`def-` declarations in `mod` under `--strict-types`.
xa_strict_check_defuns(Names, Funs, St0) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> true;
        false ->
            Fn = al_car(Names),
            Frec = xa_sb_get_val(Fn, Funs),
            Skip = ((Frec =:= nil orelse Frec =:= []) orelse
                al_null(al_nth(3, Frec)) orelse
                ((al_len(Fn) >= 5) andalso (al_sub(Fn, 0, 5) =:= "__xa_")) orelse
                (not al_null(xa_sb_get_val((" ?std_fn:" ++ Fn), St0))) orelse
                (not al_null(xa_sb_get_val((" ?genfn:" ++ Fn), St0)))),
            case al_truthy(Skip) of
                true -> xa_strict_check_defuns(al_cdr(Names), Funs, St0);
                false ->
                    Params = al_nth(2, Frec),
                    Body = al_nth(3, Frec),
                    Ghit = xa_sb_get_val((" ?gfn:" ++ Fn), St0),
                    Rawps = case (Ghit =:= nil orelse Ghit =:= []) of
                        true -> nil;
                        false -> al_car(Ghit)
                    end,
                    Rawret = case (Ghit =:= nil orelse Ghit =:= []) of
                        true -> nil;
                        false -> al_cdr(Ghit)
                    end,
                    _Pk = xa_strict_check_fn_params(Fn, Params, Rawps, St0),
                    _Rk = case (Rawret =:= nil orelse Rawret =:= []) of
                        true -> error(("Strict type error in " ++ (Fn ++ ": missing return type annotation")));
                        false -> xa_strict_check_raw_type_loop([Rawret], St0, Fn, "return type")
                    end,
                    _Bk = xa_strict_check_body_loop(Body, St0, Fn),
                    xa_strict_check_defuns(al_cdr(Names), Funs, St0)
            end
    end.

%% Top-level `--strict-types` structural verifier enforcing explicit parameter/return/field types and forbidding
%% `any` and bare unparameterized container types across user declarations and bodies.
xa_strict_check_mod(Mod) ->
    Tt = xa_cmod_typtbl(Mod),
    St0 = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    _Ut = xa_strict_check_user_types(
        case (St0 =:= nil orelse St0 =:= []) of
            true -> nil;
            false -> xa_sb_get_val(" ?user_types", St0)
        end,
        St0
    ),
    _Ua = xa_strict_check_user_taliases(
        case (St0 =:= nil orelse St0 =:= []) of
            true -> nil;
            false -> xa_sb_get_val(" ?user_taliases", St0)
        end,
        St0
    ),
    _Ud = xa_strict_check_defuns(xa_cmod_xcmfunord(Mod), xa_cmod_xcmfuns(Mod), St0),
    Tops = xa_cmod_xcmtops(Mod),
    case (Tops =:= nil orelse Tops =:= []) of
        true -> true;
        false -> xa_strict_check_body_loop(Tops, St0, "<top-level>")
    end.

%% Validation-only gradual/generic check for dropped dead functions: infers return types across `mod`'s reachable
%% closure (`names`), then checks only `chk-names` (`dead`), skipping unused AST annotation-strip/f64abi materialization.
xa_infer_types_mod_chk_subset(Mod, ChkNames) ->
    _Cf = xa_check_strict_notc_conflict(Mod),
    StrictP = xa_cmod_strict_types_p(Mod),
    Tt0 = xa_cmod_typtbl(Mod),
    Hasexp = case StrictP of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (not al_truthy(xa_typ_table_empty_p(Tt0)))
    end,
    St0pre = case (Tt0 =:= nil orelse Tt0 =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt0))
    end,
    UntypedHo = case (Hasexp =:= nil orelse Hasexp =:= []) of
        true ->
            case (not (St0pre =:= nil orelse St0pre =:= [])) of
                true ->
                    case al_truthy(xa_sb_has_p(" ?has_ho_strong", St0pre)) of
                        true ->
                            (al_null(xa_cmod_sandbox_p(Mod)) andalso al_null(xa_sb_has_p(" ?o2_transformed", St0pre)));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    case ((Hasexp =:= nil orelse Hasexp =:= []) andalso
        (UntypedHo =:= nil orelse UntypedHo =:= []) andalso
        al_null(xa_cmod_o2_p(Mod)) andalso
        al_null(xa_nte_needed_p(St0pre))) of
        true -> true;
        false ->
            Ft0 = case (Tt0 =:= nil orelse Tt0 =:= []) of
                true -> nil;
                false -> al_car(Tt0)
            end,
            St0 = case (Tt0 =:= nil orelse Tt0 =:= []) of
                true -> nil;
                false -> al_car(al_cdr(Tt0))
            end,
            Names = xa_cmod_xcmfunord(Mod),
            Funs = xa_cmod_xcmfuns(Mod),
            Synced = xa_typ_sync_fix_loop(Names, Funs, Ft0, xa_cmod_xcmfixparams(Mod)),
            Ft0s = al_car(Synced),
            Notc = (not al_null(xa_nth_safe(6, xa_cmod_cflags(Mod)))),
            _Sck = case (al_truthy(StrictP) andalso
                (Notc =:= nil orelse Notc =:= []) andalso
                ((St0 =:= nil orelse St0 =:= []) orelse al_null(xa_sb_has_p(" ?o2_transformed", St0)))) of
                true -> xa_strict_check_mod(Mod);
                false -> true
            end,
            RunGtyp = case (Notc =:= nil orelse Notc =:= []) of
                true ->
                    case UntypedHo of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case al_truthy(Hasexp) of
                                true ->
                                    case (al_truthy(StrictP) orelse
                                        al_truthy(xa_sb_has_p(" ?has_gen", St0)) orelse
                                        al_truthy(xa_sb_has_p(" ?has_ho", St0)) orelse
                                        al_truthy(xa_sb_has_p(" ?has_ho_strong", St0)) orelse
                                        (al_truthy(xa_nte_needed_p(St0)) andalso al_null(xa_sb_has_p(" ?nt_erased", St0)))) of
                                        true ->
                                            ((St0 =:= nil orelse St0 =:= []) orelse al_null(xa_sb_has_p(" ?o2_transformed", St0)));
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end;
                false -> nil
            end,
            Ut0 = xa_cmod_utbl(Mod),
            Msets = case al_truthy(Notc) of
                true -> #{};
                false -> case ((not (Ut0 =:= nil orelse Ut0 =:= [])) andalso al_truthy(xa_sb_has_p(" ?saw_setq_scan", Ut0))) of
                    true -> Sfns = xa_sb_get_val(" ?setq_fns", Ut0),
                    case (Sfns =:= nil orelse Sfns =:= []) of
                        true -> #{};
                        false -> xa_typ_build_msets(Sfns, Funs, #{})
                    end;
                    false -> xa_typ_build_msets(Names, Funs, #{})
                end
            end,
            Ft1 = case al_truthy(Notc) of
                true -> Ft0s;
                false -> xa_typ_infer_round(Names, Funs, Ft0s, St0, Msets)
            end,
            Ft2 = case (al_truthy(Notc) orelse (Ft1 =:= Ft0s)) of
                true -> Ft1;
                false -> xa_typ_infer_round(Names, Funs, Ft1, St0, Msets)
            end,
            Ftc0 = case (al_truthy(Notc) orelse (Ft0s =:= Ft0)) of
                true -> Ft2;
                false ->
                    Fc1 = xa_typ_infer_round(Names, Funs, Ft0, St0, Msets),
                    case (Fc1 =:= Ft0) of
                        true -> Fc1;
                        false -> xa_typ_infer_round(Names, Funs, Fc1, St0, Msets)
                    end
            end,
            Ftc = case al_truthy(Notc) of
                true -> Ft2;
                false -> xa_xif_merge_extft(Ftc0, St0)
            end,
            Stg0 = case al_truthy(RunGtyp) of
                true ->
                    S1 = xa_sb_put(" ?xfglobs", xa_cmod_xcmglobs(Mod), St0),
                    case al_truthy(StrictP) of
                        true -> xa_sb_put(" ?strict_tc", true, S1);
                        false -> S1
                    end;
                false -> St0
            end,
            case (al_truthy(Hasexp) andalso (Notc =:= nil orelse Notc =:= [])) of
                true -> case al_truthy(xa_typ_chk_defuns_par(ChkNames, Funs, Ftc, St0, Msets, xa_cmod_sandbox_p(Mod))) of
                    true ->
                        case al_truthy(RunGtyp) of
                            true -> xa_gtyp_check_mod_lim_sub(Names, ChkNames, Funs, nil, Ftc, Stg0, Msets, xa_gtyp_work_lim(Mod));
                            false -> true
                        end;
                    false -> nil
                end;
                false -> case al_truthy(RunGtyp) of
                    true -> xa_gtyp_check_mod_lim_sub(Names, ChkNames, Funs, nil, Ftc, Stg0, Msets, xa_gtyp_work_lim(Mod));
                    false -> true
                end
            end
    end.

%% Core gradual/generic type inference and checking pass with optional type-check and `$f64` ABI gates,
%% enforcing `--strict-types`, syncing fixparams, stripping let/bind/lambda annotations, and honoring `--no-typecheck`.
xa_infer_types_mod_opts(Mod, DoChk, DoF64abi) ->
    al_car(xa_infer_types_mod_core(Mod, DoChk, DoF64abi, nil)).

%% Runs the generic checker now, or with `defer` returns it as a deferred `(gtyp names funs tops ft2 st0 msets wlim)`
%% check: the checker only validates (it returns `t` or raises), so its verdict never changes the typed module. The
%% check keeps the pre-strip `funs`/`tops`, so `xa-strip-let-ann-mod` never changes what it sees. A sandbox work budget
%% (`wlim`) always checks inline.
xa_typ_gtyp_run_or_defer(Defer, Names, Funs, Tops, Ft2, St0, Msets, Wlim) ->
    case (al_truthy(Defer) andalso (Wlim =:= nil orelse Wlim =:= [])) of
        true -> [true | [gtyp, Names, Funs, Tops, Ft2, St0, Msets, Wlim]];
        false -> [xa_gtyp_check_mod_lim(Names, Funs, Tops, Ft2, St0, Msets, Wlim)]
    end.

%% `xa-infer-types-mod-opts` returning `(module . deferred-check)`: with `defer`, the generic checker is handed back as
%% a `(gtyp ...)` check (see `xa-typ-gtyp-run-or-defer`) for the caller to run, else the check slot is `nil`. A deferred
%% check has not run when the annotation strip raises, so a deferring caller must fall back to the canonical order.
xa_infer_types_mod_core(Mod, DoChk, DoF64abi, Defer) ->
    _Cf = xa_check_strict_notc_conflict(Mod),
    StrictP = xa_cmod_strict_types_p(Mod),
    Tt0 = xa_cmod_typtbl(Mod),
    Hasexp = case StrictP of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (not al_truthy(xa_typ_table_empty_p(Tt0)))
    end,
    St0pre = case (Tt0 =:= nil orelse Tt0 =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt0))
    end,
    UntypedHo = case (Hasexp =:= nil orelse Hasexp =:= []) of
        true ->
            case (not (St0pre =:= nil orelse St0pre =:= [])) of
                true ->
                    case al_truthy(xa_sb_has_p(" ?has_ho_strong", St0pre)) of
                        true ->
                            (al_null(xa_cmod_sandbox_p(Mod)) andalso al_null(xa_sb_has_p(" ?o2_transformed", St0pre)));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Fixp0 = xa_cmod_xcmfixparams(Mod),
    case ((Hasexp =:= nil orelse Hasexp =:= []) andalso
        (UntypedHo =:= nil orelse UntypedHo =:= []) andalso
        al_null(xa_cmod_o2_p(Mod)) andalso
        al_null(xa_nte_needed_p(St0pre))) of
        true ->
            case (Fixp0 =:= nil orelse Fixp0 =:= []) of
                true -> [Mod];
                false ->
                    Names = xa_cmod_xcmfunord(Mod),
                    Funs = xa_cmod_xcmfuns(Mod),
                    Synced = xa_typ_sync_fix_loop(Names, Funs, nil, Fixp0),
                    V = al_cdr(al_cdr(al_cdr(Mod))),
                    Mod1 = xa_cmod_with_v(Mod, al_put(V, 17, al_cdr(Synced))),
                    [xa_cmod_set_typtbl(Mod1, [al_car(Synced), nil])]
            end;
        false ->
            Ft0 = case (Tt0 =:= nil orelse Tt0 =:= []) of
                true -> nil;
                false -> al_car(Tt0)
            end,
            St0 = case (Tt0 =:= nil orelse Tt0 =:= []) of
                true -> nil;
                false -> al_car(al_cdr(Tt0))
            end,
            Names_1 = xa_cmod_xcmfunord(Mod),
            Funs_1 = xa_cmod_xcmfuns(Mod),
            Synced_1 = xa_typ_sync_fix_loop(Names_1, Funs_1, Ft0, Fixp0),
            Ft0s = al_car(Synced_1),
            Notc = (not al_null(xa_nth_safe(6, xa_cmod_cflags(Mod)))),
            _Sck = case (al_truthy(DoChk) andalso
                al_truthy(StrictP) andalso
                (Notc =:= nil orelse Notc =:= []) andalso
                ((St0 =:= nil orelse St0 =:= []) orelse al_null(xa_sb_has_p(" ?o2_transformed", St0)))) of
                true -> xa_strict_check_mod(Mod);
                false -> true
            end,
            RunGtyp = case al_truthy(DoChk) of
                true ->
                    case (Notc =:= nil orelse Notc =:= []) of
                        true ->
                            case UntypedHo of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case al_truthy(Hasexp) of
                                        true ->
                                            case (al_truthy(StrictP) orelse
                                                al_truthy(xa_sb_has_p(" ?has_gen", St0)) orelse
                                                al_truthy(xa_sb_has_p(" ?has_ho", St0)) orelse
                                                al_truthy(xa_sb_has_p(" ?has_ho_strong", St0)) orelse
                                                (al_truthy(xa_nte_needed_p(St0)) andalso al_null(xa_sb_has_p(" ?nt_erased", St0)))) of
                                                true ->
                                                    ((St0 =:= nil orelse St0 =:= []) orelse al_null(xa_sb_has_p(" ?o2_transformed", St0)));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Ut0 = xa_cmod_utbl(Mod),
            Msets = case al_truthy(Notc) of
                true -> #{};
                false -> case ((not (Ut0 =:= nil orelse Ut0 =:= [])) andalso al_truthy(xa_sb_has_p(" ?saw_setq_scan", Ut0))) of
                    true -> Sfns = xa_sb_get_val(" ?setq_fns", Ut0),
                    case (Sfns =:= nil orelse Sfns =:= []) of
                        true -> #{};
                        false -> xa_typ_build_msets(Sfns, Funs_1, #{})
                    end;
                    false -> xa_typ_build_msets(Names_1, Funs_1, #{})
                end
            end,
            Ft1 = case al_truthy(Notc) of
                true -> Ft0s;
                false -> xa_typ_infer_round(Names_1, Funs_1, Ft0s, St0, Msets)
            end,
            Ft2 = case (al_truthy(Notc) orelse (Ft1 =:= Ft0s)) of
                true -> Ft1;
                false -> xa_typ_infer_round(Names_1, Funs_1, Ft1, St0, Msets)
            end,
            Ftc0 = case (al_truthy(Notc) orelse (DoChk =:= nil orelse DoChk =:= []) orelse (Ft0s =:= Ft0)) of
                true -> Ft2;
                false ->
                    Fc1 = xa_typ_infer_round(Names_1, Funs_1, Ft0, St0, Msets),
                    case (Fc1 =:= Ft0) of
                        true -> Fc1;
                        false -> xa_typ_infer_round(Names_1, Funs_1, Fc1, St0, Msets)
                    end
            end,
            Ftc = case (al_truthy(Notc) orelse (DoChk =:= nil orelse DoChk =:= [])) of
                true -> Ft2;
                false -> xa_xif_merge_extft(Ftc0, St0)
            end,
            Stg0 = case al_truthy(RunGtyp) of
                true ->
                    S1 = xa_sb_put(" ?xfglobs", xa_cmod_xcmglobs(Mod), St0),
                    case al_truthy(StrictP) of
                        true -> xa_sb_put(" ?strict_tc", true, S1);
                        false -> S1
                    end;
                false -> St0
            end,
            Okc = case (al_truthy(DoChk) andalso al_truthy(Hasexp) andalso (Notc =:= nil orelse Notc =:= [])) of
                true -> case al_truthy(xa_typ_chk_defuns_par(Names_1, Funs_1, Ftc, St0, Msets, xa_cmod_sandbox_p(Mod))) of
                    true ->
                        Tops = xa_cmod_xcmtops(Mod),
                        Oktop = case (Tops =:= nil orelse Tops =:= []) of
                            true -> true;
                            false ->
                                Tmset = xa_typ_scan_mset_loop(Tops, nil),
                                xa_typ_chk_loop(xa_typ_chk_push_all0(Tops, nil, nil), ["<top>", Ftc, St0, Tmset, nil, Funs_1])
                        end,
                        case (al_truthy(Oktop) andalso al_truthy(RunGtyp)) of
                            true -> xa_typ_gtyp_run_or_defer(Defer, Names_1, Funs_1, Tops, Ftc, Stg0, Msets, xa_gtyp_work_lim(Mod));
                            false -> [Oktop]
                        end;
                    false -> [nil]
                end;
                false -> case al_truthy(RunGtyp) of
                    true -> xa_typ_gtyp_run_or_defer(
                        Defer,
                        Names_1,
                        Funs_1,
                        xa_cmod_xcmtops(Mod),
                        Ftc,
                        Stg0,
                        Msets,
                        xa_gtyp_work_lim(Mod)
                    );
                    false -> [true]
                end
            end,
            case al_truthy(al_car(Okc)) of
                true ->
                    V_1 = al_cdr(al_cdr(al_cdr(Mod))),
                    Mod1_1 = xa_cmod_with_v(Mod, al_put(V_1, 17, al_cdr(Synced_1))),
                    Mod2 = case (al_truthy(xa_nte_needed_p(St0)) andalso al_null(xa_sb_has_p(" ?nt_erased", St0))) of
                        true -> xa_nte_finish(xa_nte_cmod_with(Mod1_1, Ft2, St0));
                        false -> xa_cmod_set_typtbl(Mod1_1, [Ft2, St0])
                    end,
                    Mod3 = xa_strip_let_ann_mod(Mod2),
                    al_cons(xa_nte_assert_done(
    case (al_truthy(DoF64abi) andalso (Notc =:= nil orelse Notc =:= [])) of
        true -> xa_o2_attach_f64abi(Mod3);
        false -> Mod3
    end
), al_cdr(Okc));
                false -> [Mod]
            end
    end.

%% Top-level gradual/generic type inference and checking pass syncing fixparams, running 2 infer rounds,
%% checking, and attaching `$f64` ABI.
xa_infer_types_mod(Mod) ->
    xa_infer_types_mod_opts(Mod, true, true).

%% Extern (sibling-module) function types recorded by the linker interface live
%% under " ?extft" in the struct table. They only feed the static type check (so
%% cross-module calls are checked like whole-program builds); they never enter
%% the fn-type table that drives code generation / calling conventions.
%% Merges sibling-module `" ?extft"` function signatures into a temporary checker `ft` map without
%% overwriting local defs.
xa_xif_merge_extft_loop(Es, Ft) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Ft;
        false ->
            E = al_car(Es),
            xa_xif_merge_extft_loop(
                al_cdr(Es),
                case al_null(xa_sb_get(al_car(E), Ft)) of
                    true -> xa_sb_put(al_car(E), al_cdr(E), Ft);
                    false -> Ft
                end
            )
    end.

%% Augments the static checker's `ft` map with cross-module extern signatures from `" ?extft"` while keeping
%% codegen `ftypes` clean.
xa_xif_merge_extft(Ft, St) ->
    H = xa_sb_get(" ?extft", St),
    case (H =:= nil orelse H =:= []) of
        true -> Ft;
        false -> xa_xif_merge_extft_loop(al_cdr(H), Ft)
    end.

%% Runs postorder return inference and bottom-flag discovery across `names`, then body-checks `chk-names` (subset or all).
xa_gtyp_check_mod_lim_sub(Names, ChkNames, Funs, Tops, Ft2, St0, Msets, Wlim) ->
    HasGen = xa_sb_has_p(" ?has_gen", St0),
    St1 = case (St0 =:= nil orelse St0 =:= []) of
        true -> #{};
        false -> St0
    end,
    Keys = maps:keys(St1),
    Ix = xa_gtyp_index_all(Keys, St1, #{}, #{}, #{}, nil, nil),
    Gidx0 = al_nth(0, Ix),
    Tpidx0 = al_nth(1, Ix),
    Efidx0 = al_nth(2, Ix),
    HasUstd = al_nth(3, Ix),
    HasSd = al_nth(4, Ix),
    Gidx = case (al_truthy(HasGen) andalso (al_len(Gidx0) > 0)) of
        true -> Gidx0;
        false -> nil
    end,
    Tpidx = case (al_truthy(HasGen) andalso (al_len(Tpidx0) > 0)) of
        true -> Tpidx0;
        false -> nil
    end,
    Efidx = case (al_truthy(HasGen) andalso (al_len(Efidx0) > 0)) of
        true -> Efidx0;
        false -> nil
    end,
    Alltp = case (Gidx =:= nil orelse Gidx =:= []) of
        true -> nil;
        false -> xa_sb_get_val(" ?all_tparams", St1)
    end,
    Midx = case (Gidx =:= nil orelse Gidx =:= []) of
        true -> nil;
        false -> xa_gtyp_build_mono(maps:keys(Gidx), Gidx, Tpidx, Efidx, Alltp, St1, #{})
    end,
    Fnidx = case (Ft2 =:= nil orelse Ft2 =:= []) of
        true -> nil;
        false -> xa_gtyp_build_ft2_norm(maps:keys(Ft2), Ft2, Gidx, HasGen, St1, #{})
    end,
    St0a = al_put(al_put(al_put(al_put(al_put(al_put(al_put(St1, " ?gfn-index", Gidx), " ?gfntp-index", Tpidx), " ?gfneff-index", Efidx), " ?gfn-mono", Midx), " ?ft2-norm", Fnidx), " ?has-user-std", HasUstd), " ?has-struct-data", HasSd),
    St0b = xa_gtyp_with_nt_noms(
        Keys,
        case al_truthy(HasGen) of
            true ->
                xa_gtyp_with_fn_noms(
                    Keys,
                    xa_gtyp_with_pid_noms(
                        Keys,
                        xa_gtyp_with_claim_noms(Keys, xa_gtyp_with_tvar_noms(Keys, al_put(St0a, " ?gtyp-msets", Msets)))
                    )
                );
            false -> St0a
        end
    ),
    Evtbl = case al_truthy(HasGen) of
        true -> xa_gtyp_effvar_tbl(Keys, St0b);
        false -> nil
    end,
    St0_1 = case (Evtbl =:= nil orelse Evtbl =:= []) of
        true -> St0b;
        false -> al_put(St0b, " ?effcov", Evtbl)
    end,
    Eligible = xa_gtyp_infer_names(Names, Funs, St0_1, HasGen, nil),
    C1 = case al_truthy(HasGen) of
        true -> xa_gtyp_flag_cands(Names, Funs, St0_1, nil, true, nil);
        false -> nil
    end,
    F1 = case (C1 =:= nil orelse C1 =:= []) of
        true -> al_cons(nil, 1);
        false -> xa_gtyp_flags_fix(C1, Funs, Ft2, St0_1, Msets, xa_gtyp_flags_seed(C1, nil), 0, Wlim, 1)
    end,
    R3 = case (Eligible =:= nil orelse Eligible =:= []) of
        true -> F1;
        false -> xa_gtyp_infer_mod(Names, Eligible, Funs, Ft2, St0_1, HasGen, Msets, Wlim, F1)
    end,
    Gr3 = al_car(R3),
    W3 = xa_gtyp_chk_defuns(ChkNames, Funs, Ft2, St0_1, HasGen, Msets, Gr3, Wlim, al_cdr(R3)),
    case (Tops =:= nil orelse Tops =:= []) of
        true -> true;
        false ->
            Tmset = xa_typ_scan_mset_loop(Tops, nil),
            Tstate = xa_gtyp_make_state("<top>", Funs, Ft2, St0_1, Tmset, Gr3, nil, nil, Wlim),
            Tdyn = xa_gtyp_chk_loop(
                xa_gtyp_chk_push_seq(Tops, [nil], nil, nil),
                Tstate,
                xa_gtyp_with_fn("<top>", xa_gtyp_init_dyn(St0_1, Wlim, W3))
            ),
            _Dr = xa_gtyp_eff_tp_drain(Tstate, Tdyn),
            true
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

