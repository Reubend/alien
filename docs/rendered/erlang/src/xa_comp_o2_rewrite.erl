% [Alien pure view (erlang) | 180 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_o2_sra_used_loop/2, xa_o2_sra_used_init/3, xa_o2_sra_fresh_sym/5, xa_o2_sra_mk_syms/8, xa_o2_rw_infer_typ/4, xa_o2_sra_all_typ_p/5, xa_o2_sra_tag_const_p/1, xa_o2_sra_rhs_spec/5, xa_o2_sra_valid_read_p/7, xa_o2_sra_push_check/5, xa_o2_sra_push_cond_chk/5, xa_o2_sra_push_case_chk/5, xa_o2_sra_letstar_chk/6, xa_o2_sra_check_loop/5, xa_o2_sra_repl_val/5, xa_o2_sra_rw_list/9, xa_o2_sra_rw_clauses/9, xa_o2_sra_rw_letstar/10, xa_o2_sra_rw_eval/9, xa_o2_sra_rw_cont/7, xa_o2_try_sra/11, xa_o2_rw_strict_fixnum_p/6, xa_o2_rw_elem_types_loop/5, xa_o2_rw_vec_elem_types/5, xa_o2_rw_bind_let_cvenv/8, xa_o2_rw_bind_let_tenv/5, xa_o2_rw_bind_let_sfenv/8, xa_o2_simplify_let_loop/12, xa_o2_simplify_letstar_loop/7, xa_o2_simplify_let_with/11, xa_o2_rw_list/9, xa_o2_rw_clauses/9, xa_o2_rw_let/10, xa_o2_rw_cond/10, xa_o2_rw_eval/9, xa_o2_rw_cont/5, xa_o2_ctor_param_idx/3, xa_o2_ctor_subst_eval/4, xa_o2_ctor_subst_list/4, xa_o2_ctor_subst_cont/4, xa_o2_quoted_sym_p/1, xa_o2_var_call1_p/3, xa_o2_vec_ref0_p/2, xa_o2_ctor_direct_elems_p/3, xa_o2_ctor_arg_match_p/8, xa_o2_ctor_args_ok_p/8, xa_o2_ctor_all_syms_unshad_p/2, xa_o2_ctor_syms_unshad_tenv_p/3, xa_o2_ctor_no_param_collide_p/2, xa_o2_ctor_body_hygienic_p/5, xa_o2_pred_tail_match_p/3, xa_o2_adt_acc_body_p/3, xa_o2_pred_body_p/3, xa_o2_ctor_local_immut_sym_p/3, xa_o2_ctor_ret_ok_p/9, xa_o2_ctor_field_proven_p/11, xa_o2_try_expand_ctor_call/7, xa_o2_rw_fixpt_pseed/10, xa_o2_rw_defuns_loop_mres/14, xa_o2_is_cdr_of_p/2, xa_o2_f64abi_bind_params/4, xa_o2_f64abi_st_raw_f64_nf/2, xa_o2_f64abi_raw_acc_fn_info/4, xa_o2_f64abi_expr_typ/6, xa_o2_f64abi_fixexpr_p/7, xa_o2_f64abi_gpr_arg_ok_p/8, xa_o2_f64abi_push_exprs/2, xa_o2_f64abi_all_f64_loop/8, xa_o2_f64abi_all_f64_p/8, xa_o2_f64abi_nonraw_vec_p/3, xa_o2_f64abi_is_f64_expr_p/8, xa_o2_f64abi_gpr_bi_p/10, xa_o2_f64abi_push_all/6, xa_o2_f64abi_push_seq/6, xa_o2_f64abi_push_andor/5, xa_o2_f64abi_push_cond/7, xa_o2_f64abi_bind_let/11, xa_o2_f64abi_bind_letstar/9, xa_o2_f64abi_push_call_args/9, xa_o2_f64abi_step_call_f64/11, xa_o2_f64abi_step_call_gpr/12, xa_o2_f64abi_body_loop/8, xa_o2_f64abi_fn_ok_p/6, xa_o2_f64abi_seed/5, xa_o2_f64abi_fixpt_step/9, xa_o2_f64abi_fixpt/6, xa_o2_attach_f64abi/1, xa_o2_mv_last_expr/1, xa_cond_is_default_p/2, xa_case_is_def_head_p/1, xa_o2_mv_push_cond/5, xa_o2_mv_push_case/6, xa_o2_single_ret_opaque_p/1, xa_o2_single_ret_call_target/6, xa_o2_single_ret_call/5, xa_o2_single_ret_push/4, xa_o2_single_ret_loop/3, xa_o2_function_single_ret_p/4, xa_air_opt_r1_dedup_phi_fn/1, xa_air_opt_r1_unbox_lh_fn/1, xa_air_opt_r1_ult_add_fn/1, xa_air_opt_r1_sink_br_fn/1, xa_air_opt_r1_untag_use_fn/1, xa_air_opt_r1_load2_win_fn/1]).

%% Explicit-stack symbol collector gathering all existing names in scope so SRA temporaries never collide.
xa_o2_sra_used_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> xa_o2_sra_used_loop(Rem, xa_avl_put(al_str(X), true, Acc));
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_o2_sra_used_loop([al_car(X) | al_cons(al_cdr(X), Rem)], Acc);
                    false -> xa_o2_sra_used_loop(Rem, Acc)
                end
            end
    end.

%% Initializes the collision-avoidance symbol set for `-O2` scalar replacement of aggregates (SRA).
xa_o2_sra_used_init(Exprs, Bnds, Kept) ->
    xa_o2_sra_used_loop([Exprs, Bnds, Kept], nil).

%% Allocates a fresh `__sra_<n>` temporary symbol disjoint from local names, functions, and globals.
xa_o2_sra_fresh_sym(Ctr, Used, Eshad, Funs, Globs) ->
    Nm = ("__sra_" ++ al_str(Ctr)),
    case ((not al_null(xa_sb_has_p(Nm, Used))) orelse
        (not al_null(xa_sb_has_p(Nm, Eshad))) orelse
        (not al_null(xa_sb_get(Nm, Funs))) orelse
        (not al_null(xa_sb_get(Nm, Globs))) orelse
        (not al_null(xa_sb_get(string:lowercase(Nm), Globs)))) of
        true -> xa_o2_sra_fresh_sym((Ctr + 1), Used, Eshad, Funs, Globs);
        false -> [al_sym(Nm) | al_cons((Ctr + 1), xa_avl_put(Nm, true, Used))]
    end.

%% Allocates one `__sra_<n>` binding per field of a scalar-replaced `cons`, `vec`, or raw struct constructor.
xa_o2_sra_mk_syms(Elems, Ctr, Used, Eshad, Funs, Globs, SymsAcc, RevBnds) ->
    case (Elems =:= nil orelse Elems =:= []) of
        true -> [lists:reverse(SymsAcc), RevBnds, Ctr, Used];
        false ->
            Fr = xa_o2_sra_fresh_sym(Ctr, Used, Eshad, Funs, Globs),
            S = al_car(Fr),
            Nctr = al_car(al_cdr(Fr)),
            Nused = al_cdr(al_cdr(Fr)),
            xa_o2_sra_mk_syms(
                al_cdr(Elems),
                Nctr,
                Nused,
                Eshad,
                Funs,
                Globs,
                al_cons(S, SymsAcc),
                al_cons([S, al_car(Elems)], RevBnds)
            )
    end.

%% Runs gradual type inference inside the `-O2` AST rewriter using the current `tenv`, `mset`, and `ctxinfo`.
xa_o2_rw_infer_typ(Expr, Tenv, Mset, Ctxinfo) ->
    Typtbl = al_nth(3, Ctxinfo),
    Ftypes = case (Typtbl =:= nil orelse Typtbl =:= []) of
        true -> nil;
        false -> al_car(Typtbl)
    end,
    Stypes = case (Typtbl =:= nil orelse Typtbl =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Typtbl))
    end,
    xa_typ_infer_val(Expr, Tenv, [al_nth(0, Ctxinfo), Ftypes, Stypes, Mset, sound, al_nth(1, Ctxinfo)]).

%% Verifies every field expression of a raw-f64/raw-i64 struct has the exact required element type before
%% SRA eliminates its tag check.
xa_o2_sra_all_typ_p(Es, Want, Tenv, Mset, Ctxinfo) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> true;
        false -> case (xa_o2_rw_infer_typ(al_car(Es), Tenv, Mset, Ctxinfo) =:= Want) of
            true -> xa_o2_sra_all_typ_p(al_cdr(Es), Want, Tenv, Mset, Ctxinfo);
            false -> nil
        end
    end.

%% Verifies slot 0 of a raw struct constructor is a constant quoted symbol or symbol before SRA.
xa_o2_sra_tag_const_p(E) ->
    ((not al_null(xa_o2_eq_sym_q(E))) orelse is_atom(E)).

%% Recognizes an SRA-eligible constructor RHS (`cons`, `vec`, or type-verified raw-f64/raw-i64 struct) and
%% returns its layout spec.
xa_o2_sra_rhs_spec(Rhs, Shad, RhsTenv, Mset, Ctxinfo) ->
    case (al_null((is_list(Rhs) andalso Rhs =/= [])) orelse al_null(is_atom(al_car(Rhs)))) of
        true -> nil;
        false ->
            Hn = al_str(al_car(Rhs)),
            Args = al_cdr(Rhs),
            case (not al_null(xa_o2_shadowed_p(Hn, Shad))) of
                true -> nil;
                false -> case ((Hn =:= "cons") andalso (xa_list_len(Args) =:= 2)) of
                    true -> [cons, 0, 2, Args];
                    false -> case (Hn =:= "vec") of
                        true -> [vec, 0, xa_list_len(Args), Args];
                        false -> case (Hn =:= "__xa_raw_f64_struct") of
                            true -> Nlen = xa_list_len(Args),
                            case ((Nlen >= 2) andalso
                                (Nlen =< 7) andalso
                                al_truthy(xa_o2_sra_tag_const_p(al_car(Args))) andalso
                                al_truthy(xa_o2_sra_all_typ_p(al_cdr(Args), "f64", RhsTenv, Mset, Ctxinfo))) of
                                true -> ['__xa_raw_f64_struct', 0, Nlen, Args];
                                false -> nil
                            end;
                            false -> case (Hn =:= "__xa_raw_i64_struct") of
                                true -> Nlen_1 = xa_list_len(Args),
                                case ((Nlen_1 >= 2) andalso
                                    (Nlen_1 =< 7) andalso
                                    al_truthy(xa_o2_sra_tag_const_p(al_car(Args))) andalso
                                    al_truthy(xa_o2_sra_all_typ_p(al_cdr(Args), 1, RhsTenv, Mset, Ctxinfo))) of
                                    true -> ['__xa_raw_i64_struct', 0, Nlen_1, Args];
                                    false -> nil
                                end;
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Checks whether a consumer call on an SRA candidate is a statically in-bounds field read, length, or type predicate.
xa_o2_sra_valid_read_p(Kind, Minidx, N, ElemsOrCnt, Hn, Args, Argc) ->
    case (Kind =:= cons) of
        true -> ((Argc =:= 1) andalso
            ((Hn =:= "car") orelse
                (Hn =:= "cdr") orelse
                (Hn =:= "pairp") orelse
                (Hn =:= "null") orelse
                (Hn =:= "not")));
        false -> case ((Argc =:= 1) andalso ((Hn =:= "vecp") orelse (Hn =:= "null") orelse (Hn =:= "not"))) of
            true -> true;
            false -> case ((Argc =:= 1) andalso ((Hn =:= "vec-len") orelse (Hn =:= "len"))) of
                true -> true;
                false -> case ((Argc =:= 2) andalso ((Hn =:= "vec-ref") orelse (Hn =:= "at"))) of
                    true -> Ci = al_nth(1, Args),
                    (is_number(Ci) andalso (Ci >= Minidx) andalso (Ci < ElemsOrCnt));
                    false -> case (Argc =:= 2) of
                        true ->
                            case (((Kind =:= '__xa_raw_f64_struct') andalso (Hn =:= "__xa_raw_f64_ref")) orelse
                                ((Kind =:= '__xa_raw_i64_struct') andalso (Hn =:= "__xa_raw_i64_ref"))) of
                                true ->
                                    begin
                                        Ci_1 = al_nth(1, Args),
                                        (is_number(Ci_1) andalso (Ci_1 >= 1) andalso (Ci_1 < ElemsOrCnt))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Pushes expressions with `(imm-shad op-shad in-lam)` onto the `-O2` SRA non-escape verifier stack.
xa_o2_sra_push_check(Es, Imm, Op, InLam, Stk) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Stk;
        false -> xa_o2_sra_push_check(al_cdr(Es), Imm, Op, InLam, al_cons([al_car(Es), Imm, Op, InLam], Stk))
    end.

%% Queues all `cond` test and body expressions onto the SRA non-escape check stack.
xa_o2_sra_push_cond_chk(Cls, Imm, Op, InLam, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true -> xa_o2_sra_push_cond_chk(al_cdr(Cls), Imm, Op, InLam, xa_o2_sra_push_check(Cl, Imm, Op, InLam, Stk));
                false -> xa_o2_sra_push_cond_chk(al_cdr(Cls), Imm, Op, InLam, Stk)
            end
    end.

%% Queues all `case` clause bodies onto the SRA non-escape check stack.
xa_o2_sra_push_case_chk(Cls, Imm, Op, InLam, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true ->
                    xa_o2_sra_push_case_chk(
                        al_cdr(Cls),
                        Imm,
                        Op,
                        InLam,
                        xa_o2_sra_push_check(al_cdr(Cl), Imm, Op, InLam, Stk)
                    );
                false -> xa_o2_sra_push_case_chk(al_cdr(Cls), Imm, Op, InLam, Stk)
            end
    end.

%% Queues `let*` initializers and body with incrementally updated shadow sets for SRA non-escape checking.
xa_o2_sra_letstar_chk(Bnds, Body, Imm, Op, InLam, Stk) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> al_cons(true, xa_o2_sra_push_check(Body, Imm, Op, InLam, Stk));
        false ->
            B0 = al_car(Bnds),
            case (al_null((is_list(B0) andalso B0 =/= [])) orelse
                al_null(is_atom(al_car(B0))) orelse
                al_null(al_pairp(al_cdr(B0)))) of
                true -> nil;
                false ->
                    Bnm = al_str(al_car(B0)),
                    Nimm = xa_avl_put(Bnm, true, Imm),
                    Nop = xa_avl_put(Bnm, true, Op),
                    xa_o2_sra_letstar_chk(
                        al_cdr(Bnds),
                        Body,
                        Nimm,
                        Nop,
                        InLam,
                        al_cons([al_nth(1, B0), Imm, Op, InLam], Stk)
                    )
            end
    end.

%% Explicit-stack non-escape check proving an aggregate binding is only used in valid non-escaping reads,
%% predicates, or `if` truthiness.
xa_o2_sra_check_loop(Stk, Vname, Kind, Minidx, Nlen) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_nth(0, It),
            Imm = al_nth(1, It),
            Op = al_nth(2, It),
            InLam = al_nth(3, It),
            case is_atom(Expr) of
                true -> case ((al_str(Expr) =:= Vname) andalso al_null(xa_sb_has_p(Vname, Imm))) of
                    true -> nil;
                    false -> xa_o2_sra_check_loop(Rem, Vname, Kind, Minidx, Nlen)
                end;
                false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
                    true -> xa_o2_sra_check_loop(Rem, Vname, Kind, Minidx, Nlen);
                    false -> Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> xa_o2_sra_check_loop(xa_o2_sra_push_check(Expr, Imm, Op, InLam, Rem), Vname, Kind, Minidx, Nlen);
                        false ->
                            Hn = al_str(Hd),
                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                true -> xa_o2_sra_check_loop(Rem, Vname, Kind, Minidx, Nlen);
                                false -> case ((Hn =:= Vname) andalso al_null(xa_sb_has_p(Vname, Imm))) of
                                    true -> nil;
                                    false -> case (Hn =:= "lambda") of
                                        true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(xa_o2_sc_all_syms_p(al_car(Args)))) of
                                            true -> nil;
                                            false ->
                                                Nimm = xa_sym_set_add_list(al_car(Args), Imm),
                                                Nop = xa_sym_set_add_list(al_car(Args), Op),
                                                xa_o2_sra_check_loop(
                                                    xa_o2_sra_push_check(al_cdr(Args), Nimm, Nop, true, Rem),
                                                    Vname,
                                                    Kind,
                                                    Minidx,
                                                    Nlen
                                                )
                                        end;
                                        false -> case (Hn =:= "let") of
                                            true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                al_null(al_pairp(al_cdr(Args))) orelse
                                                al_null(xa_o2_sc_let_bnds_ok_p(al_car(Args)))) of
                                                true -> nil;
                                                false ->
                                                    Bnds = al_car(Args),
                                                    Bnames = xa_o2_let_bnd_names(Bnds, nil),
                                                    Nimm_1 = xa_sym_set_add_list(Bnames, Imm),
                                                    Nop_1 = xa_sym_set_add_list(Bnames, Op),
                                                    S1 = xa_o2_sra_push_check(al_cdr(Args), Nimm_1, Nop_1, InLam, Rem),
                                                    xa_o2_sra_check_loop(
                                                        xa_o2_sra_push_check(xa_o2_collect_rhss(Bnds, nil), Imm, Op, InLam, S1),
                                                        Vname,
                                                        Kind,
                                                        Minidx,
                                                        Nlen
                                                    )
                                            end;
                                            false -> case (Hn =:= "let*") of
                                                true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                    true -> nil;
                                                    false ->
                                                        Lr = xa_o2_sra_letstar_chk(al_car(Args), al_cdr(Args), Imm, Op, InLam, Rem),
                                                        case (Lr =:= nil orelse Lr =:= []) of
                                                            true -> nil;
                                                            false -> xa_o2_sra_check_loop(al_cdr(Lr), Vname, Kind, Minidx, Nlen)
                                                        end
                                                end;
                                                false -> case (Hn =:= "mv-let") of
                                                    true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                        al_null(al_pairp(al_cdr(Args))) orelse
                                                        al_null(al_pairp(al_cdr(al_cdr(Args)))) orelse
                                                        al_null(xa_o2_sc_all_syms_p(al_car(Args)))) of
                                                        true -> nil;
                                                        false ->
                                                            Nimm_2 = xa_sym_set_add_list(al_car(Args), Imm),
                                                            Nop_2 = xa_sym_set_add_list(al_car(Args), Op),
                                                            S1_1 = xa_o2_sra_push_check(al_cdr(al_cdr(Args)), Nimm_2, Nop_2, InLam, Rem),
                                                            xa_o2_sra_check_loop(al_cons([al_nth(1, Args), Imm, Op, InLam], S1_1), Vname, Kind, Minidx, Nlen)
                                                    end;
                                                    false -> case (Hn =:= "cond") of
                                                        true -> xa_o2_sra_check_loop(xa_o2_sra_push_cond_chk(Args, Imm, Op, InLam, Rem), Vname, Kind, Minidx, Nlen);
                                                        false -> case (Hn =:= "case") of
                                                            true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                                true -> nil;
                                                                false ->
                                                                    xa_o2_sra_check_loop(
                                                                        al_cons([al_car(Args), Imm, Op, InLam], xa_o2_sra_push_case_chk(al_cdr(Args), Imm, Op, InLam, Rem)),
                                                                        Vname,
                                                                        Kind,
                                                                        Minidx,
                                                                        Nlen
                                                                    )
                                                            end;
                                                            false -> case (Hn =:= "__xa_setq") of
                                                                true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                                    al_null(is_atom(al_car(Args))) orelse
                                                                    al_null(al_pairp(al_cdr(Args)))) of
                                                                    true -> nil;
                                                                    false -> case ((al_str(al_car(Args)) =:= Vname) andalso al_null(xa_sb_has_p(Vname, Imm))) of
                                                                        true -> nil;
                                                                        false -> xa_o2_sra_check_loop(
                                                                            xa_o2_sra_push_check(al_cdr(Args), Imm, Op, InLam, Rem),
                                                                            Vname,
                                                                            Kind,
                                                                            Minidx,
                                                                            Nlen
                                                                        )
                                                                    end
                                                                end;
                                                                false -> Argc = xa_list_len(Args),
                                                                case ((InLam =:= nil orelse InLam =:= []) andalso
                                                                    al_null(xa_sb_has_p(Vname, Imm)) andalso
                                                                    (Hn =:= "if") andalso
                                                                    ((Argc =:= 2) orelse (Argc =:= 3)) andalso
                                                                    al_truthy(xa_o2_is_var_p(al_car(Args), Vname))) of
                                                                    true -> xa_o2_sra_check_loop(
                                                                        xa_o2_sra_push_check(al_cdr(Args), Imm, Op, InLam, Rem),
                                                                        Vname,
                                                                        Kind,
                                                                        Minidx,
                                                                        Nlen
                                                                    );
                                                                    false -> case ((InLam =:= nil orelse InLam =:= []) andalso
                                                                        al_null(xa_sb_has_p(Vname, Imm)) andalso
                                                                        al_null(xa_o2_shadowed_p(Hn, Op)) andalso
                                                                        (is_list(Args) andalso Args =/= []) andalso
                                                                        al_truthy(xa_o2_is_var_p(al_car(Args), Vname)) andalso
                                                                        al_truthy(xa_o2_sra_valid_read_p(Kind, Minidx, Nlen, Nlen, Hn, Args, Argc))) of
                                                                        true -> xa_o2_sra_check_loop(Rem, Vname, Kind, Minidx, Nlen);
                                                                        false -> xa_o2_sra_check_loop(xa_o2_sra_push_check(Args, Imm, Op, InLam, Rem), Vname, Kind, Minidx, Nlen)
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

%% Maps each SRA-eligible read (`car`/`cdr`/`vec-ref`/`len`/`pairp`/`vecp`/`null`) to its replacement scalar
%% temp or constant.
xa_o2_sra_repl_val(Hn, Args, Kind, Nlen, Syms) ->
    case (Kind =:= cons) of
        true -> case (Hn =:= "car") of
            true -> al_nth(0, Syms);
            false -> case (Hn =:= "cdr") of
                true -> al_nth(1, Syms);
                false -> case (Hn =:= "pairp") of
                    true -> [quote, true];
                    false -> nil
                end
            end
        end;
        false -> case (Hn =:= "vecp") of
            true -> [quote, true];
            false -> case ((Hn =:= "null") orelse (Hn =:= "not")) of
                true -> nil;
                false -> case ((Hn =:= "vec-len") orelse (Hn =:= "len")) of
                    true -> Nlen;
                    false -> al_nth(al_nth(1, Args), Syms)
                end
            end
        end
    end.

%% Explicit-stack list rewriter replacing reads of a scalar-replaced aggregate with scalar temps or constants.
xa_o2_sra_rw_list(Xs, Imm, Op, Kstk, Vname, Kind, Minidx, Nlen, Syms) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_o2_sra_rw_cont(nil, Kstk, Vname, Kind, Minidx, Nlen, Syms);
        false ->
            xa_o2_sra_rw_eval(
                al_car(Xs),
                Imm,
                Op,
                al_cons([0, nil, al_cdr(Xs), Imm, Op], Kstk),
                Vname,
                Kind,
                Minidx,
                Nlen,
                Syms
            )
    end.

%% Explicit-stack SRA rewriter processing `case` clause bodies.
xa_o2_sra_rw_clauses(Cls, Imm, Op, Kstk, Vname, Kind, Minidx, Nlen, Syms) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xa_o2_sra_rw_cont(nil, Kstk, Vname, Kind, Minidx, Nlen, Syms);
        false ->
            Cl0 = al_car(Cls),
            xa_o2_sra_rw_list(
                al_cdr(Cl0),
                Imm,
                Op,
                al_cons([4, nil, al_cdr(Cls), al_car(Cl0), Imm, Op], Kstk),
                Vname,
                Kind,
                Minidx,
                Nlen,
                Syms
            )
    end.

%% Explicit-stack SRA rewriter threading shadow sets across `let*` bindings and body.
xa_o2_sra_rw_letstar(Bnds, Body, Imm, Op, Kstk, Vname, Kind, Minidx, Nlen, Syms) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> xa_o2_sra_rw_list(Body, Imm, Op, al_cons([1, ['let*', nil]], Kstk), Vname, Kind, Minidx, Nlen, Syms);
        false ->
            B0 = al_car(Bnds),
            xa_o2_sra_rw_eval(
                al_nth(1, B0),
                Imm,
                Op,
                al_cons([2, 'let*', nil, al_cdr(Bnds), Body, al_car(B0), Imm, Op, true], Kstk),
                Vname,
                Kind,
                Minidx,
                Nlen,
                Syms
            )
    end.

%% Explicit-stack SRA AST rewriter replacing field reads with `__sra_*` temps and `(if v ...)` tests with `(if 't ...)`.
xa_o2_sra_rw_eval(Expr, Imm, Op, Kstk, Vname, Kind, Minidx, Nlen, Syms) ->
    case al_null((is_list(Expr) andalso Expr =/= [])) of
        true -> xa_o2_sra_rw_cont(Expr, Kstk, Vname, Kind, Minidx, Nlen, Syms);
        false ->
            Hd = al_car(Expr),
            Args = al_cdr(Expr),
            case al_null(is_atom(Hd)) of
                true -> xa_o2_sra_rw_list(Expr, Imm, Op, Kstk, Vname, Kind, Minidx, Nlen, Syms);
                false ->
                    Hn = al_str(Hd),
                    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                        true -> xa_o2_sra_rw_cont(Expr, Kstk, Vname, Kind, Minidx, Nlen, Syms);
                        false ->
                            Argc = xa_list_len(Args),
                            case (al_null(xa_sb_has_p(Vname, Imm)) andalso
                                al_null(xa_o2_shadowed_p(Hn, Op)) andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                al_truthy(xa_o2_is_var_p(al_car(Args), Vname)) andalso
                                al_truthy(xa_o2_sra_valid_read_p(Kind, Minidx, Nlen, Nlen, Hn, Args, Argc))) of
                                true -> xa_o2_sra_rw_cont(
                                    xa_o2_sra_repl_val(Hn, Args, Kind, Nlen, Syms),
                                    Kstk,
                                    Vname,
                                    Kind,
                                    Minidx,
                                    Nlen,
                                    Syms
                                );
                                false -> case (al_null(xa_sb_has_p(Vname, Imm)) andalso
                                    (Hn =:= "if") andalso
                                    ((Argc =:= 2) orelse (Argc =:= 3)) andalso
                                    al_truthy(xa_o2_is_var_p(al_car(Args), Vname))) of
                                    true -> xa_o2_sra_rw_list(
                                        al_cdr(Args),
                                        Imm,
                                        Op,
                                        al_cons([1, ['if', [quote, true]]], Kstk),
                                        Vname,
                                        Kind,
                                        Minidx,
                                        Nlen,
                                        Syms
                                    );
                                    false -> case (Hn =:= "let") of
                                        true -> Bnds = al_car(Args),
                                        case (Bnds =:= nil orelse Bnds =:= []) of
                                            true ->
                                                xa_o2_sra_rw_list(
                                                    al_cdr(Args),
                                                    Imm,
                                                    Op,
                                                    al_cons([1, [Hd, nil]], Kstk),
                                                    Vname,
                                                    Kind,
                                                    Minidx,
                                                    Nlen,
                                                    Syms
                                                );
                                            false ->
                                                B0 = al_car(Bnds),
                                                xa_o2_sra_rw_eval(
                                                    al_nth(1, B0),
                                                    Imm,
                                                    Op,
                                                    al_cons([2, Hd, nil, al_cdr(Bnds), al_cdr(Args), al_car(B0), Imm, Op, nil], Kstk),
                                                    Vname,
                                                    Kind,
                                                    Minidx,
                                                    Nlen,
                                                    Syms
                                                )
                                        end;
                                        false -> case (Hn =:= "let*") of
                                            true -> xa_o2_sra_rw_letstar(al_car(Args), al_cdr(Args), Imm, Op, Kstk, Vname, Kind, Minidx, Nlen, Syms);
                                            false -> case (Hn =:= "cond") of
                                                true -> case (Args =:= nil orelse Args =:= []) of
                                                    true -> xa_o2_sra_rw_cont([Hd], Kstk, Vname, Kind, Minidx, Nlen, Syms);
                                                    false ->
                                                        xa_o2_sra_rw_list(
                                                            al_car(Args),
                                                            Imm,
                                                            Op,
                                                            [[3, nil, al_cdr(Args), Imm, Op] | al_cons([1, [Hd]], Kstk)],
                                                            Vname,
                                                            Kind,
                                                            Minidx,
                                                            Nlen,
                                                            Syms
                                                        )
                                                end;
                                                false -> case (Hn =:= "case") of
                                                    true -> xa_o2_sra_rw_eval(
                                                        al_car(Args),
                                                        Imm,
                                                        Op,
                                                        al_cons([5, Hd, al_cdr(Args), Imm, Op], Kstk),
                                                        Vname,
                                                        Kind,
                                                        Minidx,
                                                        Nlen,
                                                        Syms
                                                    );
                                                    false -> case (Hn =:= "mv-let") of
                                                        true -> Vars = al_car(Args),
                                                        Nimm = xa_sym_set_add_list(Vars, Imm),
                                                        Nop = xa_sym_set_add_list(Vars, Op),
                                                        xa_o2_sra_rw_eval(
                                                            al_nth(1, Args),
                                                            Imm,
                                                            Op,
                                                            al_cons([8, Vars, al_cdr(al_cdr(Args)), Nimm, Nop], Kstk),
                                                            Vname,
                                                            Kind,
                                                            Minidx,
                                                            Nlen,
                                                            Syms
                                                        );
                                                        false -> case (Hn =:= "lambda") of
                                                            true -> Nimm_1 = xa_sym_set_add_list(al_car(Args), Imm),
                                                            Nop_1 = xa_sym_set_add_list(al_car(Args), Op),
                                                            xa_o2_sra_rw_list(
                                                                al_cdr(Args),
                                                                Nimm_1,
                                                                Nop_1,
                                                                al_cons([1, [Hd, al_car(Args)]], Kstk),
                                                                Vname,
                                                                Kind,
                                                                Minidx,
                                                                Nlen,
                                                                Syms
                                                            );
                                                            false -> case (Hn =:= "__xa_setq") of
                                                                true -> xa_o2_sra_rw_list(
                                                                    al_cdr(Args),
                                                                    Imm,
                                                                    Op,
                                                                    al_cons([1, [Hd, al_car(Args)]], Kstk),
                                                                    Vname,
                                                                    Kind,
                                                                    Minidx,
                                                                    Nlen,
                                                                    Syms
                                                                );
                                                                false -> xa_o2_sra_rw_list(Args, Imm, Op, al_cons([1, [Hd]], Kstk), Vname, Kind, Minidx, Nlen, Syms)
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

%% Continuation handler for `xa-o2-sra-rw-eval` rebuilding rewritten forms after scalar replacement.
xa_o2_sra_rw_cont(Val, Kstk, Vname, Kind, Minidx, Nlen, Syms) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Fk = al_car(Fr),
            case (Fk =:= 0) of
                true -> Ndone = al_cons(Val, al_nth(1, Fr)),
                Todo = al_nth(2, Fr),
                case (Todo =:= nil orelse Todo =:= []) of
                    true -> xa_o2_sra_rw_cont(lists:reverse(Ndone), Rem, Vname, Kind, Minidx, Nlen, Syms);
                    false ->
                        xa_o2_sra_rw_eval(
                            al_car(Todo),
                            al_nth(3, Fr),
                            al_nth(4, Fr),
                            al_cons([0, Ndone, al_cdr(Todo), al_nth(3, Fr), al_nth(4, Fr)], Rem),
                            Vname,
                            Kind,
                            Minidx,
                            Nlen,
                            Syms
                        )
                end;
                false -> case (Fk =:= 1) of
                    true -> xa_o2_sra_rw_cont(xa_append_fast(al_nth(1, Fr), Val), Rem, Vname, Kind, Minidx, Nlen, Syms);
                    false -> case (Fk =:= 2) of
                        true -> Hd = al_nth(1, Fr),
                        Vsym = al_nth(5, Fr),
                        Ndone_1 = al_cons([Vsym, Val], al_nth(2, Fr)),
                        Btodo = al_nth(3, Fr),
                        Body = al_nth(4, Fr),
                        Cimm = al_nth(6, Fr),
                        Cop = al_nth(7, Fr),
                        Isstar = al_nth(8, Fr),
                        Bnm = al_str(xa_mac_bnd_var([Vsym, nil])),
                        Nimm = case al_truthy(Isstar) of
                            true -> xa_avl_put(Bnm, true, Cimm);
                            false -> Cimm
                        end,
                        Nop = case al_truthy(Isstar) of
                            true -> xa_avl_put(Bnm, true, Cop);
                            false -> Cop
                        end,
                        case (Btodo =:= nil orelse Btodo =:= []) of
                            true ->
                                Rbnds = lists:reverse(Ndone_1),
                                Bnames = xa_o2_let_bnd_names(Rbnds, nil),
                                Fimm = case al_truthy(Isstar) of
                                    true -> Nimm;
                                    false -> xa_sym_set_add_list(Bnames, Cimm)
                                end,
                                Fop = case al_truthy(Isstar) of
                                    true -> Nop;
                                    false -> xa_sym_set_add_list(Bnames, Cop)
                                end,
                                xa_o2_sra_rw_list(Body, Fimm, Fop, al_cons([1, [Hd, Rbnds]], Rem), Vname, Kind, Minidx, Nlen, Syms);
                            false ->
                                Bn = al_car(Btodo),
                                xa_o2_sra_rw_eval(
                                    al_nth(1, Bn),
                                    Nimm,
                                    Nop,
                                    al_cons([2, Hd, Ndone_1, al_cdr(Btodo), Body, al_car(Bn), Nimm, Nop, Isstar], Rem),
                                    Vname,
                                    Kind,
                                    Minidx,
                                    Nlen,
                                    Syms
                                )
                        end;
                        false -> case (Fk =:= 3) of
                            true -> Ndone_2 = al_cons(Val, al_nth(1, Fr)),
                            Todo_1 = al_nth(2, Fr),
                            case (Todo_1 =:= nil orelse Todo_1 =:= []) of
                                true -> xa_o2_sra_rw_cont(lists:reverse(Ndone_2), Rem, Vname, Kind, Minidx, Nlen, Syms);
                                false ->
                                    xa_o2_sra_rw_list(
                                        al_car(Todo_1),
                                        al_nth(3, Fr),
                                        al_nth(4, Fr),
                                        al_cons([3, Ndone_2, al_cdr(Todo_1), al_nth(3, Fr), al_nth(4, Fr)], Rem),
                                        Vname,
                                        Kind,
                                        Minidx,
                                        Nlen,
                                        Syms
                                    )
                            end;
                            false -> case (Fk =:= 4) of
                                true -> Ncl = al_cons(al_nth(3, Fr), Val),
                                Ndone_3 = al_cons(Ncl, al_nth(1, Fr)),
                                Todo_2 = al_nth(2, Fr),
                                case (Todo_2 =:= nil orelse Todo_2 =:= []) of
                                    true -> xa_o2_sra_rw_cont(lists:reverse(Ndone_3), Rem, Vname, Kind, Minidx, Nlen, Syms);
                                    false ->
                                        Nxt = al_car(Todo_2),
                                        xa_o2_sra_rw_list(
                                            al_cdr(Nxt),
                                            al_nth(4, Fr),
                                            al_nth(5, Fr),
                                            al_cons([4, Ndone_3, al_cdr(Todo_2), al_car(Nxt), al_nth(4, Fr), al_nth(5, Fr)], Rem),
                                            Vname,
                                            Kind,
                                            Minidx,
                                            Nlen,
                                            Syms
                                        )
                                end;
                                false -> case (Fk =:= 5) of
                                    true -> xa_o2_sra_rw_clauses(
                                        al_nth(2, Fr),
                                        al_nth(3, Fr),
                                        al_nth(4, Fr),
                                        al_cons([1, [al_nth(1, Fr), Val]], Rem),
                                        Vname,
                                        Kind,
                                        Minidx,
                                        Nlen,
                                        Syms
                                    );
                                    false -> xa_o2_sra_rw_list(
                                        al_nth(2, Fr),
                                        al_nth(3, Fr),
                                        al_nth(4, Fr),
                                        al_cons([1, ['mv-let', al_nth(1, Fr), Val]], Rem),
                                        Vname,
                                        Kind,
                                        Minidx,
                                        Nlen,
                                        Syms
                                    )
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Attempts `-O2` SRA on a `cons`/`vec`/raw-struct binding: checks non-escape, allocates scalar temps, and
%% rewrites all reads.
xa_o2_try_sra(Vname, Rhs, Scope, Allb, Kept, Mset, Globs, RhsShad, BodyShad, RhsTenv, Ctxinfo) ->
    case (not al_null(xa_sb_has_p(Vname, Mset))) of
        true -> nil;
        false ->
            Sp = xa_o2_sra_rhs_spec(Rhs, RhsShad, RhsTenv, Mset, Ctxinfo),
            case (Sp =:= nil orelse Sp =:= []) of
                true -> nil;
                false ->
                    Kind = al_nth(0, Sp),
                    Minidx = al_nth(1, Sp),
                    Nlen = al_nth(2, Sp),
                    Elems = al_nth(3, Sp),
                    case al_null(xa_o2_sra_check_loop(
                        xa_o2_sra_push_check(Scope, nil, BodyShad, nil, nil),
                        Vname,
                        Kind,
                        Minidx,
                        Nlen
                    )) of
                        true -> nil;
                        false ->
                            Used = xa_o2_sra_used_init(Scope, Allb, Kept),
                            Funs = case (Ctxinfo =:= nil orelse Ctxinfo =:= []) of
                                true -> nil;
                                false -> al_nth(1, Ctxinfo)
                            end,
                            Mk = xa_o2_sra_mk_syms(Elems, 0, Used, BodyShad, Funs, Globs, nil, nil),
                            Syms = al_nth(0, Mk),
                            RevBnds = al_nth(1, Mk),
                            Rw = xa_o2_sra_rw_list(Scope, nil, BodyShad, nil, Vname, Kind, Minidx, Nlen, Syms),
                            al_cons(RevBnds, Rw)
                    end
            end
    end.

%% Wrapper invoking `xa-o2-strict-fixnum-p` inside the `-O2` AST rewriter from `ctxinfo`.
xa_o2_rw_strict_fixnum_p(Expr, Sfenv, Shad, Tenv, Mset, Ctxinfo) ->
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
    xa_o2_strict_fixnum_p(Expr, Sfenv, Shad, Tenv, Tstate, Totalset, Globs).

%% Evaluates sound gradual types for each element of a `(vec ...)` constructor expression.
xa_o2_rw_elem_types_loop(Xs, Tenv, Mset, Ctxinfo, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_o2_rw_elem_types_loop(
                al_cdr(Xs),
                Tenv,
                Mset,
                Ctxinfo,
                al_cons(xa_o2_rw_infer_typ(al_car(Xs), Tenv, Mset, Ctxinfo), Acc)
            )
    end.

%% Returns the list of sound element types when `rhs` is an unshadowed `(vec ...)` constructor, else nil.
xa_o2_rw_vec_elem_types(Rhs, Shad, Tenv, Mset, Ctxinfo) ->
    case ((is_list(Rhs) andalso Rhs =/= []) andalso
        is_atom(al_car(Rhs)) andalso
        (al_str(al_car(Rhs)) =:= "vec") andalso
        al_null(xa_o2_shadowed_p("vec", Shad)) andalso
        al_pairp(al_cdr(Rhs))) of
        true -> xa_o2_rw_elem_types_loop(al_cdr(Rhs), Tenv, Mset, Ctxinfo, nil);
        false -> nil
    end.

%% Extends `cvenv` across parallel `let` bindings with sound `(vec ...)` element types for unmutated, non-duplicate bindings.
xa_o2_rw_bind_let_cvenv(Rbnds, Allb, Oshad, Otenv, Ocv, Mset, Ctxinfo, Acc) ->
    case (Rbnds =:= nil orelse Rbnds =:= []) of
        true -> Acc;
        false ->
            B = al_car(Rbnds),
            Bnm = al_str(xa_mac_bnd_var(B)),
            Cv = case ((not al_null(xa_sb_has_p(Bnm, Mset))) orelse (xa_o2_bce_count_bnd(Allb, Bnm, 0) > 1)) of
                true -> nil;
                false -> xa_o2_rw_vec_elem_types(al_nth(1, B), Oshad, Otenv, Mset, Ctxinfo)
            end,
            xa_o2_rw_bind_let_cvenv(
                al_cdr(Rbnds),
                Allb,
                Oshad,
                Otenv,
                Ocv,
                Mset,
                Ctxinfo,
                xa_avl_put(Bnm, Cv, Acc)
            )
    end.

%% Extends `tenv` across parallel `let` bindings with inferred types of unmutated RHSs.
xa_o2_rw_bind_let_tenv(Rbnds, Otenv, Mset, Ctxinfo, Acc) ->
    case (Rbnds =:= nil orelse Rbnds =:= []) of
        true -> Acc;
        false ->
            B = al_car(Rbnds),
            Bnm = al_str(xa_mac_bnd_var(B)),
            Bt = case (not al_null(xa_sb_has_p(Bnm, Mset))) of
                true -> 0;
                false -> xa_o2_rw_infer_typ(al_nth(1, B), Otenv, Mset, Ctxinfo)
            end,
            xa_o2_rw_bind_let_tenv(al_cdr(Rbnds), Otenv, Mset, Ctxinfo, xa_avl_put(Bnm, Bt, Acc))
    end.

%% Extends `sfenv` across parallel `let` bindings with strict-fixnum proofs for unmutated, non-duplicate bindings.
xa_o2_rw_bind_let_sfenv(Rbnds, Allb, Oshad, Otenv, Osf, Mset, Ctxinfo, Acc) ->
    case (Rbnds =:= nil orelse Rbnds =:= []) of
        true -> Acc;
        false ->
            B = al_car(Rbnds),
            Bnm = al_str(xa_mac_bnd_var(B)),
            Ok = case ((not al_null(xa_sb_has_p(Bnm, Mset))) orelse (xa_o2_bce_count_bnd(Allb, Bnm, 0) > 1)) of
                true -> nil;
                false -> xa_o2_rw_strict_fixnum_p(al_nth(1, B), Osf, Oshad, Otenv, Mset, Ctxinfo)
            end,
            xa_o2_rw_bind_let_sfenv(
                al_cdr(Rbnds),
                Allb,
                Oshad,
                Otenv,
                Osf,
                Mset,
                Ctxinfo,
                xa_avl_put(
                    Bnm,
                    case al_truthy(Ok) of
                        true -> true;
                        false -> nil
                    end,
                    Acc
                )
            )
    end.

%% Bottom-up `-O2` optimizer for parallel `let`: tries SRA, slice sinking, copy prop, CSE, and trap-free DCE
%% per binding.
xa_o2_simplify_let_loop(Bnds, Allb, Idx, Body, Mset, Globs, Shad, Bshad, Otenv, Osf, Ctxinfo, Kept) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true ->
            Rk = lists:reverse(Kept),
            case (Rk =:= nil orelse Rk =:= []) of
                true -> xa_o2_wrap_body_exprs(Body);
                false -> ['let' | al_cons(Rk, Body)]
            end;
        false ->
            B = al_car(Bnds),
            Vname = al_str(xa_mac_bnd_var(B)),
            Rhs = al_nth(1, B),
            Keep = case al_pairp(al_car(B)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_o2_let_other_binds_p(Allb, Idx, 0, Vname)
            end,
            Sra = case al_truthy(Keep) of
                true -> nil;
                false -> xa_o2_try_sra(Vname, Rhs, Body, Allb, Kept, Mset, Globs, Shad, Bshad, Otenv, Ctxinfo)
            end,
            case (not (Sra =:= nil orelse Sra =:= [])) of
                true ->
                    xa_o2_simplify_let_loop(
                        al_cdr(Bnds),
                        Allb,
                        (Idx + 1),
                        al_cdr(Sra),
                        Mset,
                        Globs,
                        Shad,
                        Bshad,
                        Otenv,
                        Osf,
                        Ctxinfo,
                        xa_append_fast(al_car(Sra), Kept)
                    );
                false ->
                    Sl = case ((Keep =:= nil orelse Keep =:= []) andalso
                        al_truthy(xa_o2_all_trapfree_pure_rhss_p(al_cdr(Bnds), Shad))) of
                        true -> xa_o2_slice_call_p(Rhs);
                        false -> nil
                    end,
                    Rw = case ((Sl =:= nil orelse Sl =:= []) orelse
                        al_truthy(xa_o2_let_other_binds_p(Allb, Idx, 0, Vname)) orelse
                        al_truthy(xa_o2_let_other_binds_p(Allb, Idx, 0, xa_o2_imm_name(al_nth(0, Sl)))) orelse
                        al_truthy(xa_o2_let_other_binds_p(Allb, Idx, 0, xa_o2_imm_name(al_nth(1, Sl)))) orelse
                        al_truthy(xa_o2_let_other_binds_p(Allb, Idx, 0, xa_o2_imm_name(al_nth(2, Sl))))) of
                        true -> nil;
                        false -> xa_o2_try_sink_slice(Vname, Rhs, Body, Mset, Globs, Shad, Bshad)
                    end,
                    case (not (Rw =:= nil orelse Rw =:= [])) of
                        true ->
                            xa_o2_simplify_let_loop(
                                al_cdr(Bnds),
                                Allb,
                                (Idx + 1),
                                Rw,
                                Mset,
                                Globs,
                                Shad,
                                Bshad,
                                Otenv,
                                Osf,
                                Ctxinfo,
                                Kept
                            );
                        false ->
                            Cp = case (al_truthy(Keep) orelse al_truthy(xa_o2_uniq_sym_p(Rhs, Ctxinfo))) of
                                true -> nil;
                                false -> xa_o2_try_copy_prop_let(Vname, Rhs, Allb, Idx, Body, Mset, Globs, xa_sb_has_p("t", Shad), Shad)
                            end,
                            case (not (Cp =:= nil orelse Cp =:= [])) of
                                true ->
                                    xa_o2_simplify_let_loop(
                                        al_cdr(Bnds),
                                        Allb,
                                        (Idx + 1),
                                        al_cdr(Cp),
                                        Mset,
                                        Globs,
                                        Shad,
                                        Bshad,
                                        Otenv,
                                        Osf,
                                        Ctxinfo,
                                        Kept
                                    );
                                false ->
                                    Cse = case al_truthy(Keep) of
                                        true -> nil;
                                        false -> xa_o2_try_cse_in(Vname, Rhs, Body, Allb, Idx, nil, Shad, Otenv, Mset, Globs, Ctxinfo)
                                    end,
                                    case (not (Cse =:= nil orelse Cse =:= [])) of
                                        true -> xa_o2_simplify_let_loop(
                                            al_cdr(Bnds),
                                            Allb,
                                            (Idx + 1),
                                            Cse,
                                            Mset,
                                            Globs,
                                            Shad,
                                            Bshad,
                                            Otenv,
                                            Osf,
                                            Ctxinfo,
                                            al_cons(B, Kept)
                                        );
                                        false -> case ((Keep =:= nil orelse Keep =:= []) andalso
                                            al_null(xa_sb_has_p(Vname, Mset)) andalso
                                            al_truthy(xa_o2_tf_pure_in_p(Rhs, Shad, Otenv, Osf, Mset, Ctxinfo)) andalso
                                            al_null(xa_exprs_use_var_p(Body, Vname))) of
                                            true -> xa_o2_simplify_let_loop(
                                                al_cdr(Bnds),
                                                Allb,
                                                (Idx + 1),
                                                Body,
                                                Mset,
                                                Globs,
                                                Shad,
                                                Bshad,
                                                Otenv,
                                                Osf,
                                                Ctxinfo,
                                                Kept
                                            );
                                            false -> xa_o2_simplify_let_loop(
                                                al_cdr(Bnds),
                                                Allb,
                                                (Idx + 1),
                                                Body,
                                                Mset,
                                                Globs,
                                                Shad,
                                                Bshad,
                                                Otenv,
                                                Osf,
                                                Ctxinfo,
                                                al_cons(B, Kept)
                                            )
                                        end
                                    end
                            end
                    end
            end
    end.

%% Bottom-up `-O2` optimizer for `let*` (right-to-left): tries SRA, slice sinking, copy prop, CSE, and trap-free DCE.
xa_o2_simplify_letstar_loop(Rbnds, Renvs, Curbody, Kept, Mset, Globs, Ctxinfo) ->
    case (Rbnds =:= nil orelse Rbnds =:= []) of
        true ->
            case (Kept =:= nil orelse Kept =:= []) of
                true -> xa_o2_wrap_body_exprs(Curbody);
                false -> ['let*' | al_cons(Kept, Curbody)]
            end;
        false ->
            B = al_car(Rbnds),
            Env = al_car(Renvs),
            Vname = al_str(xa_mac_bnd_var(B)),
            Rhs = al_nth(1, B),
            Scope = case (Kept =:= nil orelse Kept =:= []) of
                true -> Curbody;
                false -> [['let*' | al_cons(Kept, Curbody)]]
            end,
            Shad = al_nth(0, Env),
            RhsTenv = al_nth(1, Env),
            RhsSfenv = al_nth(2, Env),
            Sra = case al_pairp(al_car(B)) of
                true -> nil;
                false -> xa_o2_try_sra(Vname, Rhs, Scope, Rbnds, Kept, Mset, Globs, Shad, Shad, RhsTenv, Ctxinfo)
            end,
            case (not (Sra =:= nil orelse Sra =:= [])) of
                true ->
                    xa_o2_simplify_letstar_loop(
                        al_cdr(Rbnds),
                        al_cdr(Renvs),
                        al_cdr(Sra),
                        lists:reverse(al_car(Sra)),
                        Mset,
                        Globs,
                        Ctxinfo
                    );
                false ->
                    Rw = case al_pairp(al_car(B)) of
                        true -> nil;
                        false -> xa_o2_try_sink_slice(Vname, Rhs, Scope, Mset, Globs, Shad, Shad)
                    end,
                    case (not (Rw =:= nil orelse Rw =:= [])) of
                        true -> xa_o2_simplify_letstar_loop(al_cdr(Rbnds), al_cdr(Renvs), Rw, nil, Mset, Globs, Ctxinfo);
                        false ->
                            Cp = case (al_pairp(al_car(B)) orelse al_truthy(xa_o2_uniq_sym_p(Rhs, Ctxinfo))) of
                                true -> nil;
                                false -> xa_o2_try_copy_prop_letstar(Vname, Rhs, Scope, Mset, Globs, xa_sb_has_p("t", Shad), Shad)
                            end,
                            case (not (Cp =:= nil orelse Cp =:= [])) of
                                true -> xa_o2_simplify_letstar_loop(al_cdr(Rbnds), al_cdr(Renvs), al_cdr(Cp), nil, Mset, Globs, Ctxinfo);
                                false ->
                                    Cse = case al_pairp(al_car(B)) of
                                        true -> nil;
                                        false -> xa_o2_try_cse_in(Vname, Rhs, Scope, Rbnds, 0, true, Shad, RhsTenv, Mset, Globs, Ctxinfo)
                                    end,
                                    case (not (Cse =:= nil orelse Cse =:= [])) of
                                        true -> case (Kept =:= nil orelse Kept =:= []) of
                                            true -> xa_o2_simplify_letstar_loop(al_cdr(Rbnds), al_cdr(Renvs), Cse, [B], Mset, Globs, Ctxinfo);
                                            false ->
                                                xa_o2_simplify_letstar_loop(
                                                    al_cdr(Rbnds),
                                                    al_cdr(Renvs),
                                                    al_cdr(al_cdr(al_car(Cse))),
                                                    al_cons(B, al_car(al_cdr(al_car(Cse)))),
                                                    Mset,
                                                    Globs,
                                                    Ctxinfo
                                                )
                                        end;
                                        false -> case (al_null(al_pairp(al_car(B))) andalso
                                            al_null(xa_sb_has_p(Vname, Mset)) andalso
                                            al_truthy(xa_o2_tf_pure_in_p(Rhs, Shad, RhsTenv, RhsSfenv, Mset, Ctxinfo)) andalso
                                            al_null(xa_exprs_use_var_p(Scope, Vname))) of
                                            true -> xa_o2_simplify_letstar_loop(al_cdr(Rbnds), al_cdr(Renvs), Curbody, Kept, Mset, Globs, Ctxinfo);
                                            false -> xa_o2_simplify_letstar_loop(
                                                al_cdr(Rbnds),
                                                al_cdr(Renvs),
                                                Curbody,
                                                al_cons(B, Kept),
                                                Mset,
                                                Globs,
                                                Ctxinfo
                                            )
                                        end
                                    end
                            end
                    end
            end
    end.

%% Dispatches `-O2` binding-level simplification for `let` vs `let*`, reusing precomputed reversed `let*` env snapshots.
xa_o2_simplify_let_with(Hd, Bnds, Rbnds, Renvs, Body, Mset, Globs, Shad, Otenv, Osf, Ctxinfo) ->
    case (al_str(Hd) =:= "let*") of
        true -> xa_o2_simplify_letstar_loop(Rbnds, Renvs, Body, nil, Mset, Globs, Ctxinfo);
        false ->
            Bshad = xa_sym_set_add_list(xa_o2_let_bnd_names(Bnds, nil), Shad),
            xa_o2_simplify_let_loop(Bnds, Bnds, 0, Body, Mset, Globs, Shad, Bshad, Otenv, Osf, Ctxinfo, nil)
    end.

%% Explicit-stack list driver for `-O2` bottom-up AST simplification and constructor expansion.
xa_o2_rw_list(Xs, Shad, Tenv, Sfenv, Cvenv, Kstk, Mset, Globs, Ctxinfo) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_o2_rw_cont(nil, Kstk, Mset, Globs, Ctxinfo);
        false ->
            xa_o2_rw_eval(
                al_car(Xs),
                Shad,
                Tenv,
                Sfenv,
                Cvenv,
                al_cons(al_vec([0, nil, al_cdr(Xs), Shad, Tenv, Sfenv, Cvenv]), Kstk),
                Mset,
                Globs,
                Ctxinfo
            )
    end.

%% Explicit-stack rewriter simplifying `case` clause bodies while preserving key datums.
xa_o2_rw_clauses(Cls, Shad, Tenv, Sfenv, Cvenv, Kstk, Mset, Globs, Ctxinfo) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xa_o2_rw_cont(nil, Kstk, Mset, Globs, Ctxinfo);
        false ->
            Cl0 = al_car(Cls),
            xa_o2_rw_list(
                al_cdr(Cl0),
                Shad,
                Tenv,
                Sfenv,
                Cvenv,
                al_cons(al_vec([4, nil, al_cdr(Cls), al_car(Cl0), Shad, Tenv, Sfenv, Cvenv]), Kstk),
                Mset,
                Globs,
                Ctxinfo
            )
    end.

%% Explicit-stack `-O2` rewriter evaluating `let`/`let*` RHSs and threading updated `shad`, `tenv`, `sfenv`, and `cvenv`.
xa_o2_rw_let(Hd, Args, Shad, Tenv, Sfenv, Cvenv, Kstk, Mset, Globs, Ctxinfo) ->
    Bnds = al_car(Args),
    Body = al_cdr(Args),
    case (Bnds =:= nil orelse Bnds =:= []) of
        true ->
            xa_o2_rw_list(
                Body,
                Shad,
                Tenv,
                Sfenv,
                Cvenv,
                al_cons(al_vec([9, Hd, nil, Shad, Tenv, Sfenv, nil, nil]), Kstk),
                Mset,
                Globs,
                Ctxinfo
            );
        false ->
            B0 = al_car(Bnds),
            Isstar = (Hd =:= 'let*'),
            xa_o2_rw_eval(
                al_nth(1, B0),
                Shad,
                Tenv,
                Sfenv,
                Cvenv,
                al_cons(al_vec([
                    2,
                    Hd,
                    nil,
                    al_cdr(Bnds),
                    Body,
                    al_car(B0),
                    Shad,
                    Isstar,
                    Shad,
                    Tenv,
                    Tenv,
                    Sfenv,
                    Sfenv,
                    Cvenv,
                    Cvenv,
                    nil
                ]), Kstk),
                Mset,
                Globs,
                Ctxinfo
            )
    end.

%% Explicit-stack `-O2` rewriter simplifying every test and body expression of a `cond` form.
xa_o2_rw_cond(Hd, Args, Shad, Tenv, Sfenv, Cvenv, Kstk, Mset, Globs, Ctxinfo) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> xa_o2_rw_cont([Hd], Kstk, Mset, Globs, Ctxinfo);
        false ->
            xa_o2_rw_list(
                al_car(Args),
                Shad,
                Tenv,
                Sfenv,
                Cvenv,
                al_cons(al_vec([3, nil, al_cdr(Args), Shad, Tenv, Sfenv, Cvenv]), Kstk),
                Mset,
                Globs,
                Ctxinfo
            )
    end.

%% Core explicit-stack `-O2` bottom-up AST rewriter dispatching special forms, shadowing, and simplification.
xa_o2_rw_eval(Expr, Shad, Tenv, Sfenv, Cvenv, Kstk, Mset, Globs, Ctxinfo) ->
    case al_null((is_list(Expr) andalso Expr =/= [])) of
        true -> xa_o2_rw_cont(Expr, Kstk, Mset, Globs, Ctxinfo);
        false ->
            Hd = al_car(Expr),
            Args = al_cdr(Expr),
            case al_null(is_atom(Hd)) of
                true -> xa_o2_rw_list(Expr, Shad, Tenv, Sfenv, Cvenv, Kstk, Mset, Globs, Ctxinfo);
                false ->
                    case Hd of
                        quote -> xa_o2_rw_cont(Expr, Kstk, Mset, Globs, Ctxinfo);
                        AlCase_1 when AlCase_1 =:= 'let'; AlCase_1 =:= 'let*' -> xa_o2_rw_let(Hd, Args, Shad, Tenv, Sfenv, Cvenv, Kstk, Mset, Globs, Ctxinfo);
                        'cond' -> xa_o2_rw_cond(Hd, Args, Shad, Tenv, Sfenv, Cvenv, Kstk, Mset, Globs, Ctxinfo);
                        'mv-let' -> xa_o2_rw_eval(
                            al_nth(1, Args),
                            Shad,
                            Tenv,
                            Sfenv,
                            Cvenv,
                            al_cons(al_vec([
                                6,
                                al_car(Args),
                                al_cdr(al_cdr(Args)),
                                xa_sym_set_add_list(al_car(Args), Shad),
                                xa_typ_env_shadow(al_car(Args), Tenv),
                                xa_o2_sfenv_shadow(al_car(Args), Sfenv),
                                xa_o2_sfenv_shadow(al_car(Args), Cvenv)
                            ]), Kstk),
                            Mset,
                            Globs,
                            Ctxinfo
                        );
                        lambda -> Nshad = xa_sym_set_add_list(al_car(Args), Shad),
                        Ntenv = xa_typ_env_shadow(al_car(Args), Tenv),
                        Nsf = xa_o2_sfenv_shadow(al_car(Args), Sfenv),
                        Ncv = xa_o2_sfenv_shadow(al_car(Args), Cvenv),
                        xa_o2_rw_list(
                            al_cdr(Args),
                            Nshad,
                            Ntenv,
                            Nsf,
                            Ncv,
                            al_cons(al_vec([1, [Hd, al_car(Args)]]), Kstk),
                            Mset,
                            Globs,
                            Ctxinfo
                        );
                        'case' -> xa_o2_rw_eval(
                            al_car(Args),
                            Shad,
                            Tenv,
                            Sfenv,
                            Cvenv,
                            al_cons(al_vec([5, Hd, al_cdr(Args), Shad, Tenv, Sfenv, Cvenv]), Kstk),
                            Mset,
                            Globs,
                            Ctxinfo
                        );
                        _ -> Hn = al_str(Hd),
                        case ((al_len(Hn) > 0) andalso (al_at(Hn, 0) =:= 95)) of
                            true -> case (Hn =:= "__xa_vec_lit") of
                                true -> xa_o2_rw_cont(Expr, Kstk, Mset, Globs, Ctxinfo);
                                false -> case (Hn =:= "__xa_setq") of
                                    true -> xa_o2_rw_list(
                                        al_cdr(Args),
                                        Shad,
                                        Tenv,
                                        Sfenv,
                                        Cvenv,
                                        al_cons(al_vec([1, [Hd, al_car(Args)]]), Kstk),
                                        Mset,
                                        Globs,
                                        Ctxinfo
                                    );
                                    false -> case ((Args =:= nil orelse Args =:= []) orelse
                                        (al_null(al_pairp(al_car(Args))) andalso
                                            (al_null(al_cdr(Args)) orelse
                                                (al_null(al_pairp(al_nth(1, Args))) andalso al_null(al_cdr(al_cdr(Args))))))) of
                                        true ->
                                            C1 = xa_o2_simplify_call(Hd, Args, Shad),
                                            Exp = case ((is_list(C1) andalso C1 =/= []) andalso (al_car(C1) =:= Hd)) of
                                                true -> xa_o2_try_expand_ctor_call(Hn, Args, Shad, Ctxinfo, Tenv, Cvenv, Mset);
                                                false -> nil
                                            end,
                                            xa_o2_rw_cont(
                                                case (Exp =:= nil orelse Exp =:= []) of
                                                    true -> C1;
                                                    false -> al_cdr(Exp)
                                                end,
                                                Kstk,
                                                Mset,
                                                Globs,
                                                Ctxinfo
                                            );
                                        false ->
                                            xa_o2_rw_list(
                                                Args,
                                                Shad,
                                                Tenv,
                                                Sfenv,
                                                Cvenv,
                                                al_cons(al_vec([8, Hd, Shad, Tenv, Cvenv]), Kstk),
                                                Mset,
                                                Globs,
                                                Ctxinfo
                                            )
                                    end
                                end
                            end;
                            false -> case ((Args =:= nil orelse Args =:= []) orelse
                                (al_null(al_pairp(al_car(Args))) andalso
                                    (al_null(al_cdr(Args)) orelse
                                        (al_null(al_pairp(al_nth(1, Args))) andalso al_null(al_cdr(al_cdr(Args))))))) of
                                true -> C1_1 = xa_o2_simplify_call(Hd, Args, Shad),
                                Exp_1 = case ((is_list(C1_1) andalso C1_1 =/= []) andalso (al_car(C1_1) =:= Hd)) of
                                    true -> xa_o2_try_expand_ctor_call(Hn, Args, Shad, Ctxinfo, Tenv, Cvenv, Mset);
                                    false -> nil
                                end,
                                xa_o2_rw_cont(
                                    case (Exp_1 =:= nil orelse Exp_1 =:= []) of
                                        true -> C1_1;
                                        false -> al_cdr(Exp_1)
                                    end,
                                    Kstk,
                                    Mset,
                                    Globs,
                                    Ctxinfo
                                );
                                false -> xa_o2_rw_list(
                                    Args,
                                    Shad,
                                    Tenv,
                                    Sfenv,
                                    Cvenv,
                                    al_cons(al_vec([8, Hd, Shad, Tenv, Cvenv]), Kstk),
                                    Mset,
                                    Globs,
                                    Ctxinfo
                                )
                            end
                        end
                    end
            end
    end.

%% Continuation handler for `xa-o2-rw-eval` applying call simplification, ctor expansion, `let`/`mv-let`/`case` folding.
xa_o2_rw_cont(Val, Kstk, Mset, Globs, Ctxinfo) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_at(Fr, 0),
            case Kind of
                0 -> Ndone = al_cons(Val, al_at(Fr, 1)),
                Todo = al_at(Fr, 2),
                case (Todo =:= nil orelse Todo =:= []) of
                    true -> xa_o2_rw_cont(lists:reverse(Ndone), Rem, Mset, Globs, Ctxinfo);
                    false ->
                        xa_o2_rw_eval(
                            al_car(Todo),
                            al_at(Fr, 3),
                            al_at(Fr, 4),
                            al_at(Fr, 5),
                            al_at(Fr, 6),
                            al_cons(al_vec([0, Ndone, al_cdr(Todo), al_at(Fr, 3), al_at(Fr, 4), al_at(Fr, 5), al_at(Fr, 6)]), Rem),
                            Mset,
                            Globs,
                            Ctxinfo
                        )
                end;
                1 -> xa_o2_rw_cont(xa_append_fast(al_at(Fr, 1), Val), Rem, Mset, Globs, Ctxinfo);
                2 -> Hd = al_at(Fr, 1),
                Vsym = al_at(Fr, 5),
                Ndone_1 = al_cons([Vsym, Val], al_at(Fr, 2)),
                Btodo = al_at(Fr, 3),
                Body = al_at(Fr, 4),
                Cshad = al_at(Fr, 6),
                Isstar = al_at(Fr, 7),
                Oshad = al_at(Fr, 8),
                Ctenv = al_at(Fr, 9),
                Otenv = al_at(Fr, 10),
                Csf = al_at(Fr, 11),
                Osf = al_at(Fr, 12),
                Ccv = al_at(Fr, 13),
                Ocv = al_at(Fr, 14),
                Renvs = al_at(Fr, 15),
                Nrenvs = case al_truthy(Isstar) of
                    true -> al_cons([Cshad, Ctenv, Csf], Renvs);
                    false -> Renvs
                end,
                Bnm = case al_truthy(Isstar) of
                    true -> al_str(xa_mac_bnd_var([Vsym, nil]));
                    false -> nil
                end,
                Inm = case al_truthy(Isstar) of true -> (not al_null(xa_sb_has_p(Bnm, Mset))); false -> nil end,
                Nshad = case al_truthy(Isstar) of
                    true -> xa_avl_put(Bnm, true, Cshad);
                    false -> Cshad
                end,
                Ntenv = case al_truthy(Isstar) of
                    true ->
                        xa_avl_put(
                            Bnm,
                            case al_truthy(Inm) of
                                true -> 0;
                                false -> xa_o2_rw_infer_typ(Val, Ctenv, Mset, Ctxinfo)
                            end,
                            Ctenv
                        );
                    false -> Ctenv
                end,
                Nsf = case al_truthy(Isstar) of
                    true ->
                        xa_avl_put(
                            Bnm,
                            case ((Inm =:= nil orelse Inm =:= []) andalso
                                al_truthy(xa_o2_rw_strict_fixnum_p(Val, Csf, Cshad, Ctenv, Mset, Ctxinfo))) of
                                true -> true;
                                false -> nil
                            end,
                            Csf
                        );
                    false -> Csf
                end,
                Ncv = case al_truthy(Isstar) of
                    true ->
                        xa_avl_put(
                            Bnm,
                            case al_truthy(Inm) of
                                true -> nil;
                                false -> xa_o2_rw_vec_elem_types(Val, Cshad, Ctenv, Mset, Ctxinfo)
                            end,
                            Ccv
                        );
                    false -> Ccv
                end,
                case (Btodo =:= nil orelse Btodo =:= []) of
                    true ->
                        Rbnds = case al_truthy(Isstar) of
                            true -> nil;
                            false -> lists:reverse(Ndone_1)
                        end,
                        Fshad = case al_truthy(Isstar) of
                            true -> Nshad;
                            false -> xa_sym_set_add_list(xa_o2_let_bnd_names(Rbnds, nil), Cshad)
                        end,
                        Ftenv = case al_truthy(Isstar) of
                            true -> Ntenv;
                            false -> xa_o2_rw_bind_let_tenv(Rbnds, Otenv, Mset, Ctxinfo, Otenv)
                        end,
                        Fsf = case al_truthy(Isstar) of
                            true -> Nsf;
                            false -> xa_o2_rw_bind_let_sfenv(Rbnds, Rbnds, Oshad, Otenv, Osf, Mset, Ctxinfo, Osf)
                        end,
                        Fcv = case al_truthy(Isstar) of
                            true -> Ncv;
                            false -> xa_o2_rw_bind_let_cvenv(Rbnds, Rbnds, Oshad, Otenv, Ocv, Mset, Ctxinfo, Ocv)
                        end,
                        xa_o2_rw_list(
                            Body,
                            Fshad,
                            Ftenv,
                            Fsf,
                            Fcv,
                            al_cons(al_vec([9, Hd, Rbnds, Oshad, Otenv, Osf, Ndone_1, Nrenvs]), Rem),
                            Mset,
                            Globs,
                            Ctxinfo
                        );
                    false ->
                        Bn = al_car(Btodo),
                        xa_o2_rw_eval(
                            al_nth(1, Bn),
                            Nshad,
                            Ntenv,
                            Nsf,
                            Ncv,
                            al_cons(al_vec([
                                2,
                                Hd,
                                Ndone_1,
                                al_cdr(Btodo),
                                Body,
                                al_car(Bn),
                                Nshad,
                                Isstar,
                                Oshad,
                                Ntenv,
                                Otenv,
                                Nsf,
                                Osf,
                                Ncv,
                                Ocv,
                                Nrenvs
                            ]), Rem),
                            Mset,
                            Globs,
                            Ctxinfo
                        )
                end;
                3 -> Ndone_2 = al_cons(Val, al_at(Fr, 1)),
                Todo_1 = al_at(Fr, 2),
                case (Todo_1 =:= nil orelse Todo_1 =:= []) of
                    true -> xa_o2_rw_cont(al_cons('cond', lists:reverse(Ndone_2)), Rem, Mset, Globs, Ctxinfo);
                    false ->
                        xa_o2_rw_list(
                            al_car(Todo_1),
                            al_at(Fr, 3),
                            al_at(Fr, 4),
                            al_at(Fr, 5),
                            al_at(Fr, 6),
                            al_cons(al_vec([3, Ndone_2, al_cdr(Todo_1), al_at(Fr, 3), al_at(Fr, 4), al_at(Fr, 5), al_at(Fr, 6)]), Rem),
                            Mset,
                            Globs,
                            Ctxinfo
                        )
                end;
                4 -> Ncl = al_cons(al_at(Fr, 3), Val),
                Ndone_3 = al_cons(Ncl, al_at(Fr, 1)),
                Todo_2 = al_at(Fr, 2),
                case (Todo_2 =:= nil orelse Todo_2 =:= []) of
                    true -> xa_o2_rw_cont(lists:reverse(Ndone_3), Rem, Mset, Globs, Ctxinfo);
                    false ->
                        Nxt = al_car(Todo_2),
                        xa_o2_rw_list(
                            al_cdr(Nxt),
                            al_at(Fr, 4),
                            al_at(Fr, 5),
                            al_at(Fr, 6),
                            al_at(Fr, 7),
                            al_cons(al_vec([
                                4,
                                Ndone_3,
                                al_cdr(Todo_2),
                                al_car(Nxt),
                                al_at(Fr, 4),
                                al_at(Fr, 5),
                                al_at(Fr, 6),
                                al_at(Fr, 7)
                            ]), Rem),
                            Mset,
                            Globs,
                            Ctxinfo
                        )
                end;
                5 -> xa_o2_rw_clauses(
                    al_at(Fr, 2),
                    al_at(Fr, 3),
                    al_at(Fr, 4),
                    al_at(Fr, 5),
                    al_at(Fr, 6),
                    al_cons(al_vec([10, al_at(Fr, 1), Val, al_at(Fr, 3)]), Rem),
                    Mset,
                    Globs,
                    Ctxinfo
                );
                6 -> xa_o2_rw_list(
                    al_at(Fr, 2),
                    al_at(Fr, 3),
                    al_at(Fr, 4),
                    al_at(Fr, 5),
                    al_at(Fr, 6),
                    al_cons(al_vec([7, al_at(Fr, 1), Val]), Rem),
                    Mset,
                    Globs,
                    Ctxinfo
                );
                7 -> xa_o2_rw_cont(xa_o2_simplify_mvlet(al_at(Fr, 1), al_at(Fr, 2), Val), Rem, Mset, Globs, Ctxinfo);
                8 -> Hd_1 = al_at(Fr, 1),
                Shad = al_at(Fr, 2),
                C1 = xa_o2_simplify_call(Hd_1, Val, Shad),
                Exp = case ((is_list(C1) andalso C1 =/= []) andalso (al_car(C1) =:= Hd_1)) of
                    true -> xa_o2_try_expand_ctor_call(al_str(Hd_1), Val, Shad, Ctxinfo, al_at(Fr, 3), al_at(Fr, 4), Mset);
                    false -> nil
                end,
                xa_o2_rw_cont(
                    case (Exp =:= nil orelse Exp =:= []) of
                        true -> C1;
                        false -> al_cdr(Exp)
                    end,
                    Rem,
                    Mset,
                    Globs,
                    Ctxinfo
                );
                9 -> xa_o2_rw_cont(
                    xa_o2_simplify_let_with(
                        al_at(Fr, 1),
                        al_at(Fr, 2),
                        al_at(Fr, 6),
                        al_at(Fr, 7),
                        Val,
                        Mset,
                        Globs,
                        al_at(Fr, 3),
                        al_at(Fr, 4),
                        al_at(Fr, 5),
                        Ctxinfo
                    ),
                    Rem,
                    Mset,
                    Globs,
                    Ctxinfo
                );
                _ -> xa_o2_rw_cont(
                    xa_o2_simplify_case(al_at(Fr, 1), al_at(Fr, 2), Val, al_at(Fr, 3)),
                    Rem,
                    Mset,
                    Globs,
                    Ctxinfo
                )
            end
    end.

%% Looks up a symbol's 0-based positional index in a constructor/accessor parameter list.
xa_o2_ctor_param_idx(S, Params, Idx) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> nil;
        false -> case (al_str(S) =:= al_str(al_car(Params))) of
            true -> Idx;
            false -> xa_o2_ctor_param_idx(S, al_cdr(Params), (Idx + 1))
        end
    end.

%% Explicit-stack parameter-to-argument substitution used when inlining generated struct/ADT constructors
%% and predicates.
xa_o2_ctor_subst_eval(Expr, Params, Args, Kstk) ->
    case is_atom(Expr) of
        true -> Pi = xa_o2_ctor_param_idx(Expr, Params, 0),
        xa_o2_ctor_subst_cont(
            case (Pi =:= nil orelse Pi =:= []) of
                true -> Expr;
                false -> al_nth(Pi, Args)
            end,
            Kstk,
            Params,
            Args
        );
        false -> case al_null((is_list(Expr) andalso Expr =/= [])) of
            true -> xa_o2_ctor_subst_cont(Expr, Kstk, Params, Args);
            false -> Hd = al_car(Expr),
            case (is_atom(Hd) andalso ((al_str(Hd) =:= "quote") orelse (al_str(Hd) =:= "__xa_vec_lit"))) of
                true -> xa_o2_ctor_subst_cont(Expr, Kstk, Params, Args);
                false -> xa_o2_ctor_subst_list(Expr, Kstk, Params, Args)
            end
        end
    end.

%% Explicit-stack list helper substituting constructor parameters across subexpressions.
xa_o2_ctor_subst_list(Xs, Kstk, Params, Args) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_o2_ctor_subst_cont(nil, Kstk, Params, Args);
        false -> xa_o2_ctor_subst_eval(al_car(Xs), Params, Args, al_cons([nil, al_cdr(Xs)], Kstk))
    end.

%% Continuation step of `xa-o2-ctor-subst-eval` rebuilding substituted lists.
xa_o2_ctor_subst_cont(Val, Kstk, Params, Args) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Ndone = al_cons(Val, al_car(Fr)),
            Todo = al_nth(1, Fr),
            case (Todo =:= nil orelse Todo =:= []) of
                true -> xa_o2_ctor_subst_cont(lists:reverse(Ndone), Rem, Params, Args);
                false -> xa_o2_ctor_subst_eval(al_car(Todo), Params, Args, al_cons([Ndone, al_cdr(Todo)], Rem))
            end
    end.

%% Recognizes a 1-arg `(quote sym)` expression (struct tag marker).
xa_o2_quoted_sym_p(E) ->
    ((is_list(E) andalso E =/= []) andalso
        is_atom(al_car(E)) andalso
        (al_str(al_car(E)) =:= "quote") andalso
        al_pairp(al_cdr(E)) andalso
        al_null(al_cdr(al_cdr(E))) andalso
        is_atom(al_nth(1, E))).

%% Recognizes a unary call `(fnm pname)` inside generated struct/ADT predicate and accessor bodies.
xa_o2_var_call1_p(E, Fnm, Pname) ->
    case (is_list(E) andalso E =/= []) of
        true ->
            case is_atom(al_car(E)) of
                true ->
                    case (al_str(al_car(E)) =:= Fnm) of
                        true ->
                            case al_pairp(al_cdr(E)) of
                                true ->
                                    case al_null(al_cdr(al_cdr(E))) of true -> xa_o2_is_var_p(al_nth(1, E), Pname); false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Recognizes `(vec-ref pname 0)` reading the discriminant tag slot inside generated predicate/accessor bodies.
xa_o2_vec_ref0_p(E, Pname) ->
    case (is_list(E) andalso E =/= []) of
        true ->
            case is_atom(al_car(E)) of
                true ->
                    case (al_str(al_car(E)) =:= "vec-ref") of
                        true ->
                            case (xa_list_len(al_cdr(E)) =:= 2) of
                                true ->
                                    case al_truthy(xa_o2_is_var_p(al_nth(1, E), Pname)) of
                                        true ->
                                            (al_nth(2, E) =:= 0);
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

%% Verifies a struct/ADT constructor body passes tag slot 0 followed by formal parameters in exact order.
xa_o2_ctor_direct_elems_p(Xs, Params, Idx) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> (Params =:= nil orelse Params =:= []);
        false ->
            X = al_car(Xs),
            case ((Idx =:= 0) andalso (is_number(X) orelse al_truthy(xa_o2_quoted_sym_p(X)))) of
                true -> xa_o2_ctor_direct_elems_p(al_cdr(Xs), Params, (Idx + 1));
                false -> case ((is_list(Params) andalso Params =/= []) andalso
                    is_atom(X) andalso
                    (al_str(X) =:= al_str(al_car(Params)))) of
                    true -> xa_o2_ctor_direct_elems_p(al_cdr(Xs), al_cdr(Params), (Idx + 1));
                    false -> nil
                end
            end
    end.

%% Verifies a call-site argument statically matches a constructor/accessor parameter's exact gradual type
%% before inlining.
xa_o2_ctor_arg_match_p(Arg, Pt, Tenv, Mset, Curfn, Ftypes, Stypes, Funs) ->
    case ((Pt =:= nil orelse Pt =:= []) orelse (Pt =:= 0) orelse (Pt =:= "bool")) of
        true -> true;
        false ->
            Atyp = xa_typ_eval(Arg, Tenv, nil, [Curfn, Ftypes, Stypes, Mset, sound, Funs]),
            (Atyp =:= Pt)
    end.

%% Verifies every call argument satisfies `xa-o2-ctor-arg-match-p` so inlining skips no required parameter type check.
xa_o2_ctor_args_ok_p(Args, Ptypes, Tenv, Mset, Curfn, Ftypes, Stypes, Funs) ->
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
            case al_truthy(xa_o2_ctor_arg_match_p(al_car(Args), Pt, Tenv, Mset, Curfn, Ftypes, Stypes, Funs)) of
                true -> xa_o2_ctor_args_ok_p(al_cdr(Args), Rpt, Tenv, Mset, Curfn, Ftypes, Stypes, Funs);
                false -> nil
            end
    end.

%% Checks that every builtin/special name required by an inlined body is unshadowed at the call site.
xa_o2_ctor_all_syms_unshad_p(Names, Shad) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> true;
        false -> case al_truthy(xa_o2_shadowed_p(al_car(Names), Shad)) of
            true -> nil;
            false -> xa_o2_ctor_all_syms_unshad_p(al_cdr(Names), Shad)
        end
    end.

%% Checks that names are unshadowed in both `shad` and `tenv` before hygiene-sensitive constructor/predicate expansion.
xa_o2_ctor_syms_unshad_tenv_p(Names, Shad, Tenv) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> true;
        false -> case (al_truthy(xa_o2_shadowed_p(al_car(Names), Shad)) orelse
            (not al_null(xa_sb_has_p(al_car(Names), Tenv)))) of
            true -> nil;
            false -> xa_o2_ctor_syms_unshad_tenv_p(al_cdr(Names), Shad, Tenv)
        end
    end.

%% Ensures none of the callee's own parameter names shadow the primitive ops used in its body.
xa_o2_ctor_no_param_collide_p(Names, Params) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> true;
        false -> case (not al_null(xa_o2_ctor_param_idx(al_sym(al_car(Names)), Params, 0))) of
            true -> nil;
            false -> xa_o2_ctor_no_param_collide_p(al_cdr(Names), Params)
        end
    end.

%% Verifies all free symbols and required ops in a constructor/accessor/predicate body are unshadowed at the call site.
xa_o2_ctor_body_hygienic_p(B0, Params, Ops, Shad, Tenv) ->
    Bnd = xa_sym_set_add_list(Params, nil),
    Frees = al_cdr(xa_free_vars_loop([al_cons(B0, Bnd)], Shad, nil, nil)),
    case al_truthy(xa_o2_ctor_no_param_collide_p(Ops, Params)) of
        true ->
            case al_truthy(xa_o2_ctor_syms_unshad_tenv_p(Ops, Shad, Tenv)) of
                true ->
                    xa_o2_ctor_syms_unshad_tenv_p(Frees, Shad, Tenv);
                false -> nil
            end;
        false -> nil
    end.

%% Recognizes the `(and (fx= (vec-len x) k) (eq (vec-ref x 0) tag))` shape generated for struct/ADT predicates.
xa_o2_pred_tail_match_p(E, Pname, Numonly) ->
    case (al_null((is_list(E) andalso E =/= [])) orelse
        al_null(is_atom(al_car(E))) orelse
        (not (al_str(al_car(E)) =:= "and"))) of
        true -> nil;
        false ->
            Ea = al_cdr(E),
            case (xa_list_len(Ea) =:= 2) of
                true ->
                    begin
                        C1 = al_nth(0, Ea),
                        C2 = al_nth(1, Ea),
                        case (is_list(C1) andalso C1 =/= []) of
                            true ->
                                case is_atom(al_car(C1)) of
                                    true ->
                                        case (al_str(al_car(C1)) =:= "fx=") of
                                            true ->
                                                case (xa_list_len(al_cdr(C1)) =:= 2) of
                                                    true ->
                                                        case al_truthy(xa_o2_var_call1_p(al_nth(1, C1), "vec-len", Pname)) of
                                                            true ->
                                                                case is_number(al_nth(2, C1)) of
                                                                    true ->
                                                                        case (al_nth(2, C1) >= 1) of
                                                                            true ->
                                                                                case (is_list(C2) andalso C2 =/= []) of
                                                                                    true ->
                                                                                        case is_atom(al_car(C2)) of
                                                                                            true ->
                                                                                                case (al_str(al_car(C2)) =:= "eq") of
                                                                                                    true ->
                                                                                                        case (xa_list_len(al_cdr(C2)) =:= 2) of
                                                                                                            true ->
                                                                                                                case al_truthy(xa_o2_vec_ref0_p(al_nth(1, C2), Pname)) of
                                                                                                                    true ->
                                                                                                                        case al_truthy(Numonly) of
                                                                                                                            true -> is_number(al_nth(2, C2));
                                                                                                                            false -> xa_o2_quoted_sym_p(al_nth(2, C2))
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
                        end
                    end;
                false -> nil
            end
    end.

%% Recognizes the tag-and-length-checked `if` shape generated for ADT variant field accessors.
xa_o2_adt_acc_body_p(B0, Pname, Shad) ->
    case (al_null((is_list(B0) andalso B0 =/= [])) orelse
        al_null(is_atom(al_car(B0))) orelse
        (not (al_str(al_car(B0)) =:= "if"))) of
        true -> nil;
        false ->
            Args = al_cdr(B0),
            case ((not (xa_list_len(Args) =:= 3)) orelse
                al_null(xa_o2_ctor_all_syms_unshad_p(["if", "and", "vecp", "fx=", "vec-len", "eq", "vec-ref"], Shad))) of
                true -> nil;
                false ->
                    Tst = al_nth(0, Args),
                    Thn = al_nth(1, Args),
                    Els = al_nth(2, Args),
                    Eh = case ((is_list(Els) andalso Els =/= []) andalso is_atom(al_car(Els))) of
                        true -> al_str(al_car(Els));
                        false -> ""
                    end,
                    case (is_list(Tst) andalso Tst =/= []) of
                        true ->
                            case is_atom(al_car(Tst)) of
                                true ->
                                    case (al_str(al_car(Tst)) =:= "and") of
                                        true ->
                                            case (xa_list_len(al_cdr(Tst)) =:= 2) of
                                                true ->
                                                    case al_truthy(xa_o2_var_call1_p(al_nth(1, Tst), "vecp", Pname)) of
                                                        true ->
                                                            case al_truthy(xa_o2_pred_tail_match_p(al_nth(2, Tst), Pname, true)) of
                                                                true ->
                                                                    case (is_list(Thn) andalso Thn =/= []) of
                                                                        true ->
                                                                            case is_atom(al_car(Thn)) of
                                                                                true ->
                                                                                    case (al_str(al_car(Thn)) =:= "vec-ref") of
                                                                                        true ->
                                                                                            case (xa_list_len(al_cdr(Thn)) =:= 2) of
                                                                                                true ->
                                                                                                    case al_truthy(xa_o2_is_var_p(al_nth(1, Thn), Pname)) of
                                                                                                        true ->
                                                                                                            (is_number(al_nth(2, Thn)) andalso
                                                                                                                (al_nth(2, Thn) >= 1) andalso
                                                                                                                ((Eh =:= "__xa_b_error") orelse
                                                                                                                    ((Eh =:= "error") andalso al_null(xa_o2_shadowed_p("error", Shad)))) andalso
                                                                                                                (xa_list_len(al_cdr(Els)) =:= 1) andalso
                                                                                                                is_list(al_nth(1, Els)) andalso
                                                                                                                (al_len(al_nth(1, Els)) >= 27) andalso
                                                                                                                (al_sub(al_nth(1, Els), 0, 27) =:= "ADT accessor tag mismatch: "));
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
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% Recognizes generated struct (`__xa_raw_*_struct_p` or `and`) and ADT variant (`if`) predicate bodies eligible for AST-level inlining.
xa_o2_pred_body_p(B0, Pname, Shad) ->
    case (al_null((is_list(B0) andalso B0 =/= [])) orelse al_null(is_atom(al_car(B0)))) of
        true -> nil;
        false ->
            Hn = al_str(al_car(B0)),
            case ((Hn =:= "__xa_raw_f64_struct_p") orelse (Hn =:= "__xa_raw_i64_struct_p")) of
                true -> case (xa_list_len(al_cdr(B0)) =:= 3) of
                    true ->
                        case al_truthy(xa_o2_is_var_p(al_nth(1, B0), Pname)) of
                            true ->
                                case is_number(al_nth(2, B0)) of
                                    true ->
                                        case (al_nth(2, B0) >= 1) of true -> xa_o2_quoted_sym_p(al_nth(3, B0)); false -> nil end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> case al_null(xa_o2_ctor_all_syms_unshad_p(["and", "if", "vecp", "fx=", "vec-len", "eq", "vec-ref"], Shad)) of
                    true -> nil;
                    false -> case (Hn =:= "and") of
                        true -> case (xa_list_len(al_cdr(B0)) =:= 2) of
                            true ->
                                case (al_truthy(xa_o2_var_call1_p(al_nth(1, B0), "__xa_plain_vec_p", Pname)) orelse
                                    al_truthy(xa_o2_var_call1_p(al_nth(1, B0), "vecp", Pname))) of
                                    true ->
                                        xa_o2_pred_tail_match_p(al_nth(2, B0), Pname, nil);
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> case (Hn =:= "if") of
                            true -> case (xa_list_len(al_cdr(B0)) =:= 3) of
                                true ->
                                    case al_truthy(xa_o2_var_call1_p(al_nth(1, B0), "vecp", Pname)) of
                                        true ->
                                            case al_null(al_nth(3, B0)) of
                                                true ->
                                                    begin
                                                        Sub = al_nth(2, B0),
                                                        case (is_list(Sub) andalso Sub =/= []) of
                                                            true ->
                                                                case is_atom(al_car(Sub)) of
                                                                    true ->
                                                                        case (al_str(al_car(Sub)) =:= "if") of
                                                                            true ->
                                                                                case (xa_list_len(al_cdr(Sub)) =:= 3) of
                                                                                    true ->
                                                                                        case al_null(al_nth(3, Sub)) of
                                                                                            true ->
                                                                                                begin
                                                                                                    C1 = al_nth(1, Sub),
                                                                                                    C2 = al_nth(2, Sub),
                                                                                                    case (is_list(C1) andalso C1 =/= []) of
                                                                                                        true ->
                                                                                                            case is_atom(al_car(C1)) of
                                                                                                                true ->
                                                                                                                    case (al_str(al_car(C1)) =:= "fx=") of
                                                                                                                        true ->
                                                                                                                            case (xa_list_len(al_cdr(C1)) =:= 2) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xa_o2_var_call1_p(al_nth(1, C1), "vec-len", Pname)) of
                                                                                                                                        true ->
                                                                                                                                            case is_number(al_nth(2, C1)) of
                                                                                                                                                true ->
                                                                                                                                                    case (al_nth(2, C1) >= 1) of
                                                                                                                                                        true ->
                                                                                                                                                            case (is_list(C2) andalso C2 =/= []) of
                                                                                                                                                                true ->
                                                                                                                                                                    case is_atom(al_car(C2)) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case (al_str(al_car(C2)) =:= "eq") of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case (xa_list_len(al_cdr(C2)) =:= 2) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case al_truthy(xa_o2_vec_ref0_p(al_nth(1, C2), Pname)) of
                                                                                                                                                                                                true ->
                                                                                                                                                                                                    is_number(al_nth(2, C2));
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
                                                                                                                                    end;
                                                                                                                                false -> nil
                                                                                                                            end;
                                                                                                                        false -> nil
                                                                                                                    end;
                                                                                                                false -> nil
                                                                                                            end;
                                                                                                        false -> nil
                                                                                                    end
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
                                                        end
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Checks that an argument is an unmutated local variable so expanding a predicate/accessor evaluates it
%% without side effects.
xa_o2_ctor_local_immut_sym_p(A, Tenv, Mset) ->
    (is_atom(A) andalso
        (not al_null(xa_sb_has_p(al_str(A), Tenv))) andalso
        al_null(xa_sb_has_p(al_str(A), Mset))).

%% Confirms an expanded constructor/accessor expression statically preserves its declared return type
%% under sound type evaluation (never trusting unchecked boxed-struct fields).
xa_o2_ctor_ret_ok_p(Hn, Bh, B0, Params, Ptypes, Rtype, Ftypes, Stypes, Funs) ->
    case ((Rtype =:= nil orelse Rtype =:= []) orelse (Rtype =:= 0) orelse (Rtype =:= "bool")) of
        true -> true;
        false -> case (Bh =:= "vec-ref") of
            true -> nil;
            false -> case ((Bh =:= "__xa_raw_i64_ref") andalso (Rtype =:= 1)) of
                true -> xa_typ_stypes_has_ri64_ref_p(Hn, [B0], Stypes);
                false -> Cenv = xa_typ_env_bind_params(Params, Ptypes, nil),
                (xa_typ_eval(B0, Cenv, nil, [Hn, Ftypes, Stypes, nil, sound, Funs]) =:= Rtype)
            end
        end
    end.

%% Checks whether an accessor's field at `idx` is statically proven to satisfy its declared return type
%% `rtype`, via a trivial return type, an unmutated local constructed via `(vec ...)`, or a direct `(vec ...)`.
xa_o2_ctor_field_proven_p(Arg, Idx, Rtype, Shad, Tenv, Cvenv, Mset, Curfn, Ftypes, Stypes, Funs) ->
    case ((Rtype =:= nil orelse Rtype =:= []) orelse (Rtype =:= 0) orelse (Rtype =:= "bool")) of
        true -> true;
        false -> case is_atom(Arg) of
            true -> case (not al_null(xa_sb_has_p(al_str(Arg), Mset))) of
                true -> nil;
                false ->
                    Ets = xa_sb_get_val(al_str(Arg), Cvenv),
                    ((not (Ets =:= nil orelse Ets =:= [])) andalso
                        (Idx >= 0) andalso
                        (Idx < xa_list_len(Ets)) andalso
                        (al_nth(Idx, Ets) =:= Rtype))
            end;
            false -> case ((is_list(Arg) andalso Arg =/= []) andalso
                is_atom(al_car(Arg)) andalso
                (al_str(al_car(Arg)) =:= "vec") andalso
                al_null(xa_o2_shadowed_p("vec", Shad))) of
                true -> Elems = al_cdr(Arg),
                ((Idx >= 0) andalso
                    (Idx < xa_list_len(Elems)) andalso
                    (xa_typ_eval(al_nth(Idx, Elems), Tenv, nil, [Curfn, Ftypes, Stypes, Mset, sound, Funs]) =:= Rtype));
                false -> nil
            end
        end
    end.

%% Hygienically expands direct calls to generated struct/ADT constructors, accessors, and predicates so
%% `-O2` SRA/CSE can optimize them without dropping required field return guards on forged boxed structs/ADTs.
xa_o2_try_expand_ctor_call(Hn, Args, Shad, Ctxinfo, Tenv, Cvenv, Mset) ->
    Curfn = al_nth(0, Ctxinfo),
    Funs = al_nth(1, Ctxinfo),
    Tfn = al_nth(2, Ctxinfo),
    Typtbl = al_nth(3, Ctxinfo),
    case ((Typtbl =:= nil orelse Typtbl =:= []) orelse
        (Hn =:= Curfn) orelse
        (not al_null(xa_o2_shadowed_p(Hn, Shad))) orelse
        (not al_null(xa_builtin_info(Hn))) orelse
        al_truthy(xa_trace_matches_p(Tfn, Hn))) of
        true -> nil;
        false ->
            Frec = xa_sb_get_val(Hn, Funs),
            case (Frec =:= nil orelse Frec =:= []) of
                true -> nil;
                false ->
                    Arity = al_nth(1, Frec),
                    Params = al_nth(2, Frec),
                    Body = al_nth(3, Frec),
                    case ((Body =:= nil orelse Body =:= []) orelse
                        (not al_null(al_cdr(Body))) orelse
                        (not (xa_list_len(Args) =:= Arity))) of
                        true -> nil;
                        false ->
                            B0 = al_car(Body),
                            case (al_null((is_list(B0) andalso B0 =/= [])) orelse al_null(is_atom(al_car(B0)))) of
                                true -> nil;
                                false ->
                                    Bh = al_str(al_car(B0)),
                                    Ftypes = al_car(Typtbl),
                                    Stypes = al_car(al_cdr(Typtbl)),
                                    Fthit = xa_sb_get_val(Hn, Ftypes),
                                    Ptypes = case (Fthit =:= nil orelse Fthit =:= []) of
                                        true -> nil;
                                        false -> al_car(Fthit)
                                    end,
                                    Rtype = case (Fthit =:= nil orelse Fthit =:= []) of
                                        true -> 0;
                                        false -> al_cdr(Fthit)
                                    end,
                                    case (((Bh =:= "vec") orelse
                                            (Bh =:= "__xa_raw_f64_struct") orelse
                                            ((Bh =:= "__xa_raw_i64_struct") andalso
                                                al_truthy(xa_typ_stypes_has_ri64_ctor_p(Hn, Body, Stypes)))) andalso
                                        (not (Fthit =:= nil orelse Fthit =:= [])) andalso
                                        (xa_list_len(Ptypes) =:= Arity) andalso
                                        al_truthy(xa_o2_ctor_direct_elems_p(al_cdr(B0), Params, 0)) andalso
                                        al_truthy(xa_o2_ctor_body_hygienic_p(B0, Params, [Bh], Shad, Tenv)) andalso
                                        al_truthy(xa_o2_ctor_args_ok_p(Args, Ptypes, Tenv, Mset, Curfn, Ftypes, Stypes, Funs)) andalso
                                        al_truthy(xa_o2_ctor_ret_ok_p(Hn, Bh, B0, Params, Ptypes, Rtype, Ftypes, Stypes, Funs))) of
                                        true -> al_cons(expanded, xa_o2_ctor_subst_eval(B0, Params, Args, nil));
                                        false -> case ((Arity =:= 1) andalso
                                            (not (Fthit =:= nil orelse Fthit =:= [])) andalso
                                            (xa_list_len(Ptypes) =:= 1) andalso
                                            al_truthy(xa_o2_ctor_local_immut_sym_p(al_car(Args), Tenv, Mset)) andalso
                                            al_truthy(xa_o2_adt_acc_body_p(B0, al_str(al_car(Params)), Shad)) andalso
                                            al_truthy(xa_o2_ctor_body_hygienic_p(
                                                B0,
                                                Params,
                                                case (al_str(al_car(al_nth(3, B0))) =:= "__xa_b_error") of
                                                    true -> ["if", "and", "vecp", "fx=", "vec-len", "eq", "vec-ref"];
                                                    false -> ["if", "and", "vecp", "fx=", "vec-len", "eq", "vec-ref", "error"]
                                                end,
                                                Shad,
                                                Tenv
                                            )) andalso
                                            al_truthy(xa_o2_ctor_arg_match_p(al_car(Args), al_car(Ptypes), Tenv, Mset, Curfn, Ftypes, Stypes, Funs)) andalso
                                            al_truthy(xa_o2_ctor_field_proven_p(
                                                al_car(Args),
                                                al_nth(2, al_nth(2, B0)),
                                                Rtype,
                                                Shad,
                                                Tenv,
                                                Cvenv,
                                                Mset,
                                                Curfn,
                                                Ftypes,
                                                Stypes,
                                                Funs
                                            ))) of
                                            true -> al_cons(expanded, xa_o2_ctor_subst_eval(B0, Params, Args, nil));
                                            false -> case ((Arity =:= 1) andalso
                                                (not (Fthit =:= nil orelse Fthit =:= [])) andalso
                                                (xa_list_len(Ptypes) =:= 1) andalso
                                                (xa_list_len(al_cdr(B0)) =:= 2) andalso
                                                ((Bh =:= "vec-ref") orelse (Bh =:= "__xa_raw_f64_ref") orelse (Bh =:= "__xa_raw_i64_ref")) andalso
                                                al_truthy(xa_o2_is_var_p(al_nth(1, B0), al_str(al_car(Params)))) andalso
                                                is_number(al_nth(2, B0)) andalso
                                                (al_nth(2, B0) >= 1) andalso
                                                al_truthy(xa_o2_ctor_body_hygienic_p(B0, Params, [Bh], Shad, Tenv)) andalso
                                                al_truthy(xa_o2_ctor_arg_match_p(al_car(Args), al_car(Ptypes), Tenv, Mset, Curfn, Ftypes, Stypes, Funs)) andalso
                                                (al_truthy(xa_o2_ctor_ret_ok_p(Hn, Bh, B0, Params, Ptypes, Rtype, Ftypes, Stypes, Funs)) orelse
                                                    ((Bh =:= "vec-ref") andalso
                                                        al_truthy(xa_o2_ctor_field_proven_p(
                                                            al_car(Args),
                                                            al_nth(2, B0),
                                                            Rtype,
                                                            Shad,
                                                            Tenv,
                                                            Cvenv,
                                                            Mset,
                                                            Curfn,
                                                            Ftypes,
                                                            Stypes,
                                                            Funs
                                                        ))))) of
                                                true -> [expanded | [al_car(B0), al_car(Args), al_nth(2, B0)]];
                                                false -> case ((Arity =:= 1) andalso
                                                    ((Fthit =:= nil orelse Fthit =:= []) orelse (xa_list_len(Ptypes) =:= 1)) andalso
                                                    al_truthy(xa_o2_ctor_local_immut_sym_p(al_car(Args), Tenv, Mset)) andalso
                                                    al_truthy(xa_o2_pred_body_p(B0, al_str(al_car(Params)), Shad)) andalso
                                                    al_truthy(xa_o2_ctor_body_hygienic_p(
                                                        B0,
                                                        Params,
                                                        [
                                                            "and",
                                                            "if",
                                                            "vecp",
                                                            "__xa_plain_vec_p",
                                                            "__xa_raw_f64_struct_p",
                                                            "__xa_raw_i64_struct_p",
                                                            "fx=",
                                                            "vec-len",
                                                            "eq",
                                                            "vec-ref"
                                                        ],
                                                        Shad,
                                                        Tenv
                                                    )) andalso
                                                    al_truthy(xa_o2_ctor_arg_match_p(
                                                        al_car(Args),
                                                        case (Ptypes =:= nil orelse Ptypes =:= []) of
                                                            true -> 0;
                                                            false -> al_car(Ptypes)
                                                        end,
                                                        Tenv,
                                                        Mset,
                                                        Curfn,
                                                        Ftypes,
                                                        Stypes,
                                                        Funs
                                                    ))) of
                                                    true -> al_cons(expanded, xa_o2_ctor_subst_eval(B0, Params, Args, nil));
                                                    false -> nil
                                                end
                                            end
                                        end
                                    end
                            end
                    end
            end
    end.

%% Iterates `-O2` AST rewriting on one function body up to 5 rounds with precomputed parameter shadow set `pseed`, returning `(body . changed-p)`.
xa_o2_rw_fixpt_pseed(Body, Pseed, Funs, Mset, Globs, Ctxinfo, Tenv0, Sfenv0, Iter, Chg) ->
    Nshad = xa_o2_bshad_loop(Body, Pseed),
    Nbody = xa_o2_rw_list(Body, Nshad, Tenv0, Sfenv0, nil, nil, Mset, Globs, Ctxinfo),
    case al_truthy(xa_ast_equal_p(Nbody, Body)) of
        true -> al_cons(Nbody, Chg);
        false -> case (Iter >= 4) of
            true -> al_cons(Nbody, true);
            false -> xa_o2_rw_fixpt_pseed(Nbody, Pseed, Funs, Mset, Globs, Ctxinfo, Tenv0, Sfenv0, (Iter + 1), true)
        end
    end.

%% Rewrites every module function under `-O2`, reusing and updating cached `mres-tbl` entries, and returns `(list updated-funs changed-p updated-mres-tbl)`.
xa_o2_rw_defuns_loop_mres(Names, Funs, Globs, Fseed, Tfn, Typtbl, Totaltbl0, Noalloc0, Fncaps, Hasraw, Retcnts, MresTbl, Chg, Utbl) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> [Funs, Chg, MresTbl];
        false ->
            Fn = al_car(Names),
            Frec = xa_sb_get_val(Fn, Funs),
            Params = al_nth(2, Frec),
            Body = al_nth(3, Frec),
            Ft0 = case (Typtbl =:= nil orelse Typtbl =:= []) of
                true -> nil;
                false -> al_car(Typtbl)
            end,
            Fhit = xa_sb_get_val(Fn, Ft0),
            Ptypes = case (Fhit =:= nil orelse Fhit =:= []) of
                true -> nil;
                false -> al_car(Fhit)
            end,
            Mhit = xa_sb_get_val(Fn, MresTbl),
            Mres = case (not (Mhit =:= nil orelse Mhit =:= [])) of
                true -> Mhit;
                false -> xa_analyze_fn_body_with(Params, Body)
            end,
            Mset = al_nth(2, Mres),
            Allowbig = xa_o2_raw_i64_ctor_body_p(Fn, Body, Typtbl),
            Tenv0 = xa_typ_env_bind_params(Params, Ptypes, nil),
            Sfenv0 = xa_o2_sfenv_init_params(Params, Ptypes, Allowbig, Mset, nil),
            Ctxinfo = [
                Fn,
                Funs,
                Tfn,
                Typtbl,
                Totaltbl0,
                Noalloc0,
                Fncaps,
                Globs,
                Hasraw,
                Retcnts,
                xa_o2_fn_uniq_names(Fn, Params, Body, Utbl)
            ],
            Pseed = xa_o2_bshad_names(Params, xa_sym_set_add_list(Params, Fseed)),
            Rw = xa_o2_rw_fixpt_pseed(Body, Pseed, Funs, Mset, Globs, Ctxinfo, Tenv0, Sfenv0, 0, nil),
            Nbody = al_car(Rw),
            Fchg = al_cdr(Rw),
            Nfuns = case al_truthy(Fchg) of
                true -> xa_sb_put(Fn, [al_nth(0, Frec), al_nth(1, Frec), Params, Nbody], Funs);
                false -> Funs
            end,
            Nmres = case al_truthy(Fchg) of
                true -> xa_sb_put(Fn, xa_analyze_fn_body_with(Params, Nbody), MresTbl);
                false -> MresTbl
            end,
            xa_o2_rw_defuns_loop_mres(
                al_cdr(Names),
                Nfuns,
                Globs,
                Fseed,
                Tfn,
                Typtbl,
                Totaltbl0,
                Noalloc0,
                Fncaps,
                Hasraw,
                Retcnts,
                Nmres,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Fchg end,
                Utbl
            )
    end.

%% Recognizes `(cdr vname)` when tracking FBIP linear-spine list traversal.
xa_o2_is_cdr_of_p(Expr, Vname) ->
    case (is_list(Expr) andalso Expr =/= []) of
        true ->
            case is_atom(al_car(Expr)) of
                true ->
                    case (al_str(al_car(Expr)) =:= "cdr") of
                        true ->
                            case (xa_list_len(al_cdr(Expr)) =:= 1) of
                                true ->
                                    xa_o2_is_var_p(al_nth(1, Expr), Vname);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Initializes `kenv` (`f64` vs `gpr` register class) and `tenv` from a function's formal parameters.
xa_o2_f64abi_bind_params(Params, Ptypes, Kenv, Tenv) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> al_cons(Kenv, Tenv);
        false ->
            P = al_str(al_car(Params)),
            Pt = case (Ptypes =:= nil orelse Ptypes =:= []) of
                true -> 0;
                false -> al_car(Ptypes)
            end,
            Rpt = case (Ptypes =:= nil orelse Ptypes =:= []) of
                true -> nil;
                false -> al_cdr(Ptypes)
            end,
            xa_o2_f64abi_bind_params(
                al_cdr(Params),
                Rpt,
                xa_avl_put(
                    P,
                    case (Pt =:= "f64") of
                        true -> f64;
                        false -> gpr
                    end,
                    Kenv
                ),
                xa_avl_put(P, Pt, Tenv)
            )
    end.

%% Returns the field count (1-6) if a concrete struct uses unboxed raw-f64 layout, else `0`.
xa_o2_f64abi_st_raw_f64_nf(St, Stypes) ->
    case al_truthy(xa_typ_stypes_generic_p(St, Stypes)) of
        true -> 0;
        false ->
            Rec = xa_typ_stypes_rec(St, Stypes),
            case (Rec =:= nil orelse Rec =:= []) of
                true -> 0;
                false ->
                    Nf = al_car(Rec),
                    case ((Nf >= 1) andalso (Nf =< 6) andalso al_truthy(xa_typ_all_f64_fields_p(al_cdr(Rec)))) of
                        true -> Nf;
                        false -> 0
                    end
            end
    end.

%% Recognizes 1-arg generated `__xa_raw_f64_ref` struct accessors and returns `(struct-type . field-idx)`
%% for inline `$f64` lowering.
xa_o2_f64abi_raw_acc_fn_info(Hn, Funs, Ftypes, Stypes) ->
    Frec = xa_sb_get_val(Hn, Funs),
    case (Frec =:= nil orelse Frec =:= []) of
        true -> nil;
        false ->
            Ps = al_nth(2, Frec),
            Bd = al_nth(3, Frec),
            case ((is_list(Ps) andalso Ps =/= []) andalso
                al_null(al_cdr(Ps)) andalso
                (is_list(Bd) andalso Bd =/= []) andalso
                al_null(al_cdr(Bd))) of
                true ->
                    B0 = al_car(Bd),
                    case ((is_list(B0) andalso B0 =/= []) andalso
                        is_atom(al_car(B0)) andalso
                        (xa_list_len(al_cdr(B0)) =:= 2)) of
                        true ->
                            Bh = al_str(al_car(B0)),
                            Ba0 = al_nth(1, B0),
                            Ci = al_nth(2, B0),
                            case ((Bh =:= "__xa_raw_f64_ref") andalso
                                is_atom(Ba0) andalso
                                (al_str(Ba0) =:= al_str(al_car(Ps))) andalso
                                is_number(Ci) andalso
                                (Ci >= 1) andalso
                                (Ci =< 6)) of
                                true ->
                                    Fthit = xa_sb_get_val(Hn, Ftypes),
                                    Pt = case (Fthit =:= nil orelse Fthit =:= []) of
                                        true -> 0;
                                        false -> al_car(Fthit)
                                    end,
                                    case (is_list(Pt) andalso (xa_o2_f64abi_st_raw_f64_nf(Pt, Stypes) >= Ci)) of
                                        true -> al_cons(Pt, Ci);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Infers an expression's gradual type during `$f64` dual-entry ABI verification.
xa_o2_f64abi_expr_typ(Expr, Tenv, Ftypes, Stypes, Funs, Fn) ->
    xa_typ_eval(Expr, Tenv, nil, [Fn, Ftypes, Stypes, nil, sound, Funs]).

%% Verifies an expression evaluates to a tagged fixnum in a GPR during `$f64` ABI checking.
xa_o2_f64abi_fixexpr_p(Expr, Kenv, Tenv, Ftypes, Stypes, Funs, Fn) ->
    case (is_number(Expr) andalso al_truthy(xa_fixnum_fits(Expr))) of
        true -> true;
        false -> case is_atom(Expr) of
            true -> Nm = al_str(Expr),
            ((al_cdr(xa_avl_get(Nm, Kenv)) =:= gpr) andalso (al_cdr(xa_avl_get(Nm, Tenv)) =:= 1));
            false -> (xa_o2_f64abi_expr_typ(Expr, Tenv, Ftypes, Stypes, Funs, Fn) =:= 1)
        end
    end.

%% Verifies a GPR argument expression matches a `$f64` callee's non-`f64` parameter type.
xa_o2_f64abi_gpr_arg_ok_p(Arg, Pt, Kenv, Tenv, Ftypes, Stypes, Funs, Fn) ->
    case ((Pt =:= nil orelse Pt =:= []) orelse (Pt =:= 0) orelse (Pt =:= "bool")) of
        true -> true;
        false -> case (Pt =:= 1) of
            true -> xa_o2_f64abi_fixexpr_p(Arg, Kenv, Tenv, Ftypes, Stypes, Funs, Fn);
            false -> At = xa_o2_f64abi_expr_typ(Arg, Tenv, Ftypes, Stypes, Funs, Fn),
            case (Pt =:= "vec") of
                true -> case (At =:= "vec") of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case al_truthy(xa_typ_is_struct_p(At)) of
                            true ->
                                (not al_null(xa_typ_stypes_rec(At, Stypes)));
                            false -> nil
                        end
                end;
                false -> case (Pt =:= "list") of
                    true -> ((At =:= "list") orelse
                        (At =:= "pair") orelse
                        (Arg =:= nil orelse Arg =:= []) orelse
                        ((is_list(Arg) andalso Arg =/= []) andalso
                            is_atom(al_car(Arg)) andalso
                            (al_str(al_car(Arg)) =:= "quote") andalso
                            al_null(al_nth(1, Arg))));
                    false -> (At =:= Pt)
                end
            end
        end
    end.

%% Pushes a list of subexpressions onto the `$f64` ABI check worklist without native recursion.
xa_o2_f64abi_push_exprs(Xs, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> xa_o2_f64abi_push_exprs(al_cdr(Xs), al_cons(al_car(Xs), Stk))
    end.

%% Explicit-stack verifier confirming every queued expression evaluates to an unboxed `f64` under `$f64` ABI rules.
xa_o2_f64abi_all_f64_loop(Stk, Kenv, Tenv, Ftypes, Stypes, Funs, Fn, Curset) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            Expr = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(Expr) of
                true -> case (al_cdr(xa_avl_get(al_str(Expr), Kenv)) =:= f64) of
                    true -> xa_o2_f64abi_all_f64_loop(Rem, Kenv, Tenv, Ftypes, Stypes, Funs, Fn, Curset);
                    false -> nil
                end;
                false -> case (al_null((is_list(Expr) andalso Expr =/= [])) orelse al_null(is_atom(al_car(Expr)))) of
                    true -> nil;
                    false -> Hn = al_str(al_car(Expr)),
                    Args = al_cdr(Expr),
                    Argc = xa_list_len(Args),
                    case (not al_null(xa_sb_has_p(Hn, Kenv))) of
                        true -> nil;
                        false -> case ((Hn =:= "progn") orelse (Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "cond")) of
                            true -> case (xa_o2_f64abi_expr_typ(Expr, Tenv, Ftypes, Stypes, Funs, Fn) =:= "f64") of
                                true -> xa_o2_f64abi_all_f64_loop(Rem, Kenv, Tenv, Ftypes, Stypes, Funs, Fn, Curset);
                                false -> nil
                            end;
                            false -> case ((Hn =:= "if") andalso (Argc =:= 3)) of
                                true -> xa_o2_f64abi_all_f64_loop(
                                    xa_o2_f64abi_push_exprs(al_cdr(Args), Rem),
                                    Kenv,
                                    Tenv,
                                    Ftypes,
                                    Stypes,
                                    Funs,
                                    Fn,
                                    Curset
                                );
                                false -> Frec = xa_sb_get_val(Hn, Funs),
                                case (not (Frec =:= nil orelse Frec =:= [])) of
                                    true -> case ((Argc =:= al_nth(1, Frec)) andalso
                                        (al_truthy(xa_sb_has_p(Hn, Curset)) orelse
                                            (not al_null(xa_o2_f64abi_raw_acc_fn_info(Hn, Funs, Ftypes, Stypes))))) of
                                        true -> xa_o2_f64abi_all_f64_loop(Rem, Kenv, Tenv, Ftypes, Stypes, Funs, Fn, Curset);
                                        false -> nil
                                    end;
                                    false -> case ((Argc >= 2) andalso ((Hn =:= "+") orelse (Hn =:= "-") orelse (Hn =:= "*") orelse (Hn =:= "/"))) of
                                        true -> xa_o2_f64abi_all_f64_loop(
                                            xa_o2_f64abi_push_exprs(Args, Rem),
                                            Kenv,
                                            Tenv,
                                            Ftypes,
                                            Stypes,
                                            Funs,
                                            Fn,
                                            Curset
                                        );
                                        false -> case (((Argc =:= 1) andalso
                                                ((Hn =:= "f64") orelse
                                                    (Hn =:= "f64sqrt") orelse
                                                    (Hn =:= "f64-floor") orelse
                                                    (Hn =:= "f64-ceil") orelse
                                                    (Hn =:= "f64-trunc"))) orelse
                                            ((Argc =:= 2) andalso
                                                ((Hn =:= "f64+") orelse (Hn =:= "f64-") orelse (Hn =:= "f64*") orelse (Hn =:= "f64/"))) orelse
                                            ((Argc =:= 2) andalso
                                                (Hn =:= "__xa_raw_f64_ref") andalso
                                                is_number(al_nth(1, Args)) andalso
                                                (al_nth(1, Args) >= 1) andalso
                                                (al_nth(1, Args) =< xa_o2_f64abi_st_raw_f64_nf(
                                                    xa_o2_f64abi_expr_typ(al_car(Args), Tenv, Ftypes, Stypes, Funs, Fn),
                                                    Stypes
                                                ))) orelse
                                            ((Argc =:= 2) andalso
                                                ((Hn =:= "f64-vec-ref") orelse (Hn =:= "at")) andalso
                                                (xa_o2_f64abi_expr_typ(al_car(Args), Tenv, Ftypes, Stypes, Funs, Fn) =:= "f64-vec")) orelse
                                            ((Argc =:= 2) andalso
                                                al_truthy(xa_word_f64load_p(Hn)) andalso
                                                (xa_o2_f64abi_expr_typ(al_car(Args), Tenv, Ftypes, Stypes, Funs, Fn) =:= "str"))) of
                                            true -> xa_o2_f64abi_all_f64_loop(Rem, Kenv, Tenv, Ftypes, Stypes, Funs, Fn, Curset);
                                            false -> nil
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Verifies every expression in an argument list evaluates to an unboxed `f64` under `$f64` ABI rules.
xa_o2_f64abi_all_f64_p(Args, Kenv, Tenv, Ftypes, Stypes, Funs, Fn, Curset) ->
    xa_o2_f64abi_all_f64_loop(Args, Kenv, Tenv, Ftypes, Stypes, Funs, Fn, Curset).

%% Verifies a vector or struct type is boxed (not a raw-f64/raw-i64 struct) so `vec-ref`/`at` stays
%% allocation-free in `$f64` bodies.
xa_o2_f64abi_nonraw_vec_p(At, Stypes, Hasraw) ->
    case (At =:= "vec") of
        true -> (Hasraw =:= nil orelse Hasraw =:= []);
        false -> case (is_list(At) andalso al_truthy(xa_typ_is_struct_p(At))) of
            true -> case al_truthy(xa_typ_stypes_generic_p(At, Stypes)) of
                true -> true;
                false ->
                    Rec = xa_typ_stypes_rec(At, Stypes),
                    case (Rec =:= nil orelse Rec =:= []) of
                        true -> nil;
                        false ->
                            Nf = al_car(Rec),
                            case (Nf < 0) of
                                true -> true;
                                false ->
                                    (not ((Nf >= 1) andalso
    (Nf =< 6) andalso
    (al_truthy(xa_typ_all_f64_fields_p(al_cdr(Rec))) orelse
        al_truthy(xa_typ_all_i64_fields_p(al_cdr(Rec))))))
                            end
                    end
            end;
            false -> nil
        end
    end.

%% Decides whether an expression produces an unboxed `f64` (`xmm`) value under the `$f64` ABI rules.
xa_o2_f64abi_is_f64_expr_p(Expr, Kenv, Tenv, Ftypes, Stypes, Funs, Fn, Curset) ->
    xa_o2_f64abi_all_f64_loop([Expr], Kenv, Tenv, Ftypes, Stypes, Funs, Fn, Curset).

%% Builtins that execute strictly in GPRs without boxing or clobbering `$f64` dual-entry invariants.
xa_o2_f64abi_gpr_bi_p(Hn, Args, Argc, Kenv, Tenv, Ftypes, Stypes, Funs, Fn, Hasraw) ->
    case (Argc =:= 1) of
        true -> xa_str_in(
            Hn,
            "fx-",
            "not",
            "null",
            "car",
            "cdr",
            "pairp",
            "symbolp",
            "stringp",
            "numberp",
            "vecp",
            "__xa_plain_vec_p",
            "mapp",
            "slicep",
            "f64p",
            "i64-vecp",
            "f64-vecp",
            "f32-vecp",
            "i32-vecp",
            "u8-vecp",
            "string-length",
            "vec-len",
            "f64-vec-len",
            "i64-vec-len",
            "f32-vec-len",
            "i32-vec-len",
            "u8-vec-len",
            "u8-vec-sum",
            "slice-len",
            "len"
        );
        false -> case (Argc =:= 2) of
            true -> case xa_word_pure2_p(Hn) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xa_str_in(
                        Hn,
                        "fx+",
                        "fx-",
                        "fx*",
                        "fx/",
                        "fxmod",
                        "fxand",
                        "fxor",
                        "fxxor",
                        "fxshl",
                        "fxshr",
                        "fx<",
                        "fx>",
                        "fx<=",
                        "fx>=",
                        "fx=",
                        "eq",
                        "u8-vec-ref",
                        "i32-vec-ref",
                        "char-code-at",
                        "byte"
                    ) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case case (Hn =:= "vec-ref") of
                                true ->
                                    begin
                                        At = xa_o2_f64abi_expr_typ(al_car(Args), Tenv, Ftypes, Stypes, Funs, Fn),
                                        xa_o2_f64abi_nonraw_vec_p(At, Stypes, Hasraw)
                                    end;
                                false -> nil
                            end of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case (Hn =:= "at") of
                                        true ->
                                            begin
                                                At_1 = xa_o2_f64abi_expr_typ(al_car(Args), Tenv, Ftypes, Stypes, Funs, Fn),
                                                case xa_str_in(At_1, "u8-vec", "i32-vec", "str", "slice", "list", "pair") of
                                                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                    _ ->
                                                        xa_o2_f64abi_nonraw_vec_p(At_1, Stypes, Hasraw)
                                                end
                                            end;
                                        false -> nil
                                    end
                            end
                    end
            end;
            false -> ((Argc =:= 3) andalso (Hn =:= "u8-vec-find"))
        end
    end.

%% Pushes expressions with uniform demand (`f64`/`gpr`/`cond`/`stmt`) onto the `$f64` ABI body checker stack.
xa_o2_f64abi_push_all(Xs, Dem, Tail, Kenv, Tenv, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false ->
            xa_o2_f64abi_push_all(
                al_cdr(Xs),
                Dem,
                Tail,
                Kenv,
                Tenv,
                al_cons([al_car(Xs), Dem, Tail, Kenv, Tenv], Stk)
            )
    end.

%% Pushes a sequence onto the `$f64` ABI stack, demanding `stmt` for intermediate forms and `dem` for the final form.
xa_o2_f64abi_push_seq(Xs, Dem, Tail, Kenv, Tenv, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case al_null(al_cdr(Xs)) of
            true -> al_cons([al_car(Xs), Dem, Tail, Kenv, Tenv], Stk);
            false -> xa_o2_f64abi_push_seq(
                al_cdr(Xs),
                Dem,
                Tail,
                Kenv,
                Tenv,
                al_cons([al_car(Xs), stmt, nil, Kenv, Tenv], Stk)
            )
        end
    end.

%% Pushes `and`/`or` operands onto the `$f64` ABI stack with `cond` demand on prefix tests.
xa_o2_f64abi_push_andor(Xs, Dem, Kenv, Tenv, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case al_null(al_cdr(Xs)) of
            true -> al_cons([al_car(Xs), Dem, nil, Kenv, Tenv], Stk);
            false -> xa_o2_f64abi_push_andor(
                al_cdr(Xs),
                Dem,
                Kenv,
                Tenv,
                al_cons([al_car(Xs), 'cond', nil, Kenv, Tenv], Stk)
            )
        end
    end.

%% Validates `cond` clauses for `$f64` ABI, requiring an unconditional default clause when `dem` is `f64`.
xa_o2_f64abi_push_cond(Cls, Dem, Tail, Kenv, Tenv, Stk, Hasdef) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true ->
            case ((Dem =:= f64) andalso (Hasdef =:= nil orelse Hasdef =:= [])) of
                true -> nil;
                false -> al_cons(true, Stk)
            end;
        false ->
            Cl = al_car(Cls),
            case (al_null((is_list(Cl) andalso Cl =/= [])) orelse al_null(al_pairp(al_cdr(Cl)))) of
                true -> nil;
                false ->
                    Isdef = xa_cond_is_default_p(al_car(Cl), xa_avl_get("t", Kenv)),
                    S1 = xa_o2_f64abi_push_seq(al_cdr(Cl), Dem, Tail, Kenv, Tenv, Stk),
                    S2 = case al_truthy(Isdef) of
                        true -> S1;
                        false -> al_cons([al_car(Cl), 'cond', nil, Kenv, Tenv], S1)
                    end,
                    xa_o2_f64abi_push_cond(
                        al_cdr(Cls),
                        Dem,
                        Tail,
                        Kenv,
                        Tenv,
                        S2,
                        case Hasdef of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case al_truthy(Isdef) of true -> al_null(al_cdr(Cls)); false -> nil end
                        end
                    )
            end
    end.

%% Classifies parallel `let` bindings into `f64` vs `gpr` register classes and queues their RHSs for `$f64`
%% ABI checking.
xa_o2_f64abi_bind_let(Bnds, Okv, Otenv, Ckv, Ctenv, Stk, Ftypes, Stypes, Funs, Fn, Curset) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> [Ckv, Ctenv, Stk];
        false ->
            B = al_car(Bnds),
            case (al_null((is_list(B) andalso B =/= [])) orelse
                al_null(is_atom(al_car(B))) orelse
                al_null(al_pairp(al_cdr(B))) orelse
                (not al_null(al_cdr(al_cdr(B))))) of
                true -> nil;
                false ->
                    Vnm = al_str(al_car(B)),
                    case ((Vnm =:= "nil") orelse (Vnm =:= "t")) of
                        true -> nil;
                        false ->
                            Rhs = al_nth(1, B),
                            Isf = xa_o2_f64abi_is_f64_expr_p(Rhs, Okv, Otenv, Ftypes, Stypes, Funs, Fn, Curset),
                            Rdem = case al_truthy(Isf) of
                                true -> f64;
                                false -> gpr
                            end,
                            Rt = case al_truthy(Isf) of
                                true -> "f64";
                                false -> xa_o2_f64abi_expr_typ(Rhs, Otenv, Ftypes, Stypes, Funs, Fn)
                            end,
                            xa_o2_f64abi_bind_let(
                                al_cdr(Bnds),
                                Okv,
                                Otenv,
                                xa_avl_put(Vnm, Rdem, Ckv),
                                xa_avl_put(Vnm, Rt, Ctenv),
                                al_cons([Rhs, Rdem, nil, Okv, Otenv], Stk),
                                Ftypes,
                                Stypes,
                                Funs,
                                Fn,
                                Curset
                            )
                    end
            end
    end.

%% Sequentially classifies `let*` bindings into `f64` vs `gpr` register classes and queues their RHSs.
xa_o2_f64abi_bind_letstar(Bnds, Ckv, Ctenv, Stk, Ftypes, Stypes, Funs, Fn, Curset) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> [Ckv, Ctenv, Stk];
        false ->
            B = al_car(Bnds),
            case (al_null((is_list(B) andalso B =/= [])) orelse
                al_null(is_atom(al_car(B))) orelse
                al_null(al_pairp(al_cdr(B))) orelse
                (not al_null(al_cdr(al_cdr(B))))) of
                true -> nil;
                false ->
                    Vnm = al_str(al_car(B)),
                    case ((Vnm =:= "nil") orelse (Vnm =:= "t")) of
                        true -> nil;
                        false ->
                            Rhs = al_nth(1, B),
                            Isf = xa_o2_f64abi_is_f64_expr_p(Rhs, Ckv, Ctenv, Ftypes, Stypes, Funs, Fn, Curset),
                            Rdem = case al_truthy(Isf) of
                                true -> f64;
                                false -> gpr
                            end,
                            Rt = case al_truthy(Isf) of
                                true -> "f64";
                                false -> xa_o2_f64abi_expr_typ(Rhs, Ctenv, Ftypes, Stypes, Funs, Fn)
                            end,
                            xa_o2_f64abi_bind_letstar(
                                al_cdr(Bnds),
                                xa_avl_put(Vnm, Rdem, Ckv),
                                xa_avl_put(Vnm, Rt, Ctenv),
                                al_cons([Rhs, Rdem, nil, Ckv, Ctenv], Stk),
                                Ftypes,
                                Stypes,
                                Funs,
                                Fn,
                                Curset
                            )
                    end
            end
    end.

%% Validates and queues arguments to a `$f64` ABI callee, demanding `f64` or type-checked `gpr` per parameter.
xa_o2_f64abi_push_call_args(Args, Ptypes, Kenv, Tenv, Stk, Ftypes, Stypes, Funs, Fn) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(true, Stk);
        false ->
            Pt = case (Ptypes =:= nil orelse Ptypes =:= []) of
                true -> 0;
                false -> al_car(Ptypes)
            end,
            Rpt = case (Ptypes =:= nil orelse Ptypes =:= []) of
                true -> nil;
                false -> al_cdr(Ptypes)
            end,
            case (Pt =:= "f64") of
                true -> xa_o2_f64abi_push_call_args(
                    al_cdr(Args),
                    Rpt,
                    Kenv,
                    Tenv,
                    al_cons([al_car(Args), f64, nil, Kenv, Tenv], Stk),
                    Ftypes,
                    Stypes,
                    Funs,
                    Fn
                );
                false -> case al_truthy(xa_o2_f64abi_gpr_arg_ok_p(al_car(Args), Pt, Kenv, Tenv, Ftypes, Stypes, Funs, Fn)) of
                    true -> xa_o2_f64abi_push_call_args(
                        al_cdr(Args),
                        Rpt,
                        Kenv,
                        Tenv,
                        al_cons([al_car(Args), gpr, nil, Kenv, Tenv], Stk),
                        Ftypes,
                        Stypes,
                        Funs,
                        Fn
                    );
                    false -> nil
                end
            end
    end.

%% Dispatches `-O2` `$f64` ABI call-step handling when the callee demands `f64` (no funs entry): recognizes
%% `f64sqrt`/`f64`/`f64[+-*/]`/polymorphic arith/`__xa_raw_f64_ref`/`f64-vec-ref`/`at` on `f64-vec`. Returns
%% `(_ . nstk)` to continue, or nil to fail.
xa_o2_f64abi_step_call_f64(Hn, Args, Argc, Rem, Kenv, Tenv, Ftypes, Stypes, Funs, Fn, Curset) ->
    case ((Argc =:= 1) andalso
        ((Hn =:= "f64sqrt") orelse
            (Hn =:= "f64-floor") orelse
            (Hn =:= "f64-ceil") orelse
            (Hn =:= "f64-trunc"))) of
        true -> [ok | al_cons([al_car(Args), f64, nil, Kenv, Tenv], Rem)];
        false -> case ((Argc =:= 1) andalso (Hn =:= "f64")) of
            true -> case al_truthy(xa_o2_f64abi_is_f64_expr_p(al_car(Args), Kenv, Tenv, Ftypes, Stypes, Funs, Fn, Curset)) of
                true -> [ok | al_cons([al_car(Args), f64, nil, Kenv, Tenv], Rem)];
                false -> case al_truthy(xa_o2_f64abi_fixexpr_p(al_car(Args), Kenv, Tenv, Ftypes, Stypes, Funs, Fn)) of
                    true -> [ok | al_cons([al_car(Args), gpr, nil, Kenv, Tenv], Rem)];
                    false -> nil
                end
            end;
            false -> case ((Argc =:= 2) andalso
                ((Hn =:= "f64+") orelse (Hn =:= "f64-") orelse (Hn =:= "f64*") orelse (Hn =:= "f64/"))) of
                true -> [ok | [[al_car(Args), f64, nil, Kenv, Tenv] | al_cons([al_nth(1, Args), f64, nil, Kenv, Tenv], Rem)]];
                false -> case ((Argc >= 2) andalso ((Hn =:= "+") orelse (Hn =:= "-") orelse (Hn =:= "*") orelse (Hn =:= "/"))) of
                    true -> case ((Argc =:= 2) orelse (Hn =:= "+") orelse (Hn =:= "*")) of
                        true -> al_cons(ok, xa_o2_f64abi_push_all(Args, f64, nil, Kenv, Tenv, Rem));
                        false -> nil
                    end;
                    false -> case ((Argc =:= 2) andalso (Hn =:= "__xa_raw_f64_ref")) of
                        true -> Ci = al_nth(1, Args),
                        case (is_number(Ci) andalso (Ci >= 1) andalso (Ci =< 6)) of
                            true ->
                                At = xa_o2_f64abi_expr_typ(al_car(Args), Tenv, Ftypes, Stypes, Funs, Fn),
                                case (is_list(At) andalso (xa_o2_f64abi_st_raw_f64_nf(At, Stypes) >= Ci)) of
                                    true -> [ok | al_cons([al_car(Args), gpr, nil, Kenv, Tenv], Rem)];
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> case ((Argc =:= 2) andalso
                            ((Hn =:= "f64-vec-ref") orelse
                                ((Hn =:= "at") andalso
                                    (xa_o2_f64abi_expr_typ(al_car(Args), Tenv, Ftypes, Stypes, Funs, Fn) =:= "f64-vec"))) andalso
                            (xa_o2_f64abi_expr_typ(al_car(Args), Tenv, Ftypes, Stypes, Funs, Fn) =:= "f64-vec") andalso
                            al_truthy(xa_o2_f64abi_fixexpr_p(al_nth(1, Args), Kenv, Tenv, Ftypes, Stypes, Funs, Fn))) of
                            true -> [ok | [[al_car(Args), gpr, nil, Kenv, Tenv] | al_cons([al_nth(1, Args), gpr, nil, Kenv, Tenv], Rem)]];
                            false -> case ((Argc =:= 2) andalso
                                al_truthy(xa_word_f64load_p(Hn)) andalso
                                (xa_o2_f64abi_expr_typ(al_car(Args), Tenv, Ftypes, Stypes, Funs, Fn) =:= "str") andalso
                                al_truthy(xa_o2_f64abi_fixexpr_p(al_nth(1, Args), Kenv, Tenv, Ftypes, Stypes, Funs, Fn))) of
                                true -> [ok | [[al_car(Args), gpr, nil, Kenv, Tenv] | al_cons([al_nth(1, Args), gpr, nil, Kenv, Tenv], Rem)]];
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Dispatches `-O2` `$f64` ABI call-step handling when the callee has no funs entry and the demand is not
%% `f64`: covers polymorphic numeric/boolean comparisons and non-allocating GPR builtins. Returns
%% `(_ . nstk)` to continue, or nil to fail.
xa_o2_f64abi_step_call_gpr(Hn, Args, Argc, Rem, Kenv, Tenv, Ftypes, Stypes, Funs, Fn, Curset, Hasraw) ->
    case ((Argc =:= 2) andalso ((Hn =:= "f64<") orelse (Hn =:= "f64>") orelse (Hn =:= "f64="))) of
        true -> [ok | [[al_car(Args), f64, nil, Kenv, Tenv] | al_cons([al_nth(1, Args), f64, nil, Kenv, Tenv], Rem)]];
        false -> case ((Argc =:= 2) andalso ((Hn =:= "<") orelse (Hn =:= ">") orelse (Hn =:= "="))) of
            true -> case (al_truthy(xa_o2_f64abi_is_f64_expr_p(al_car(Args), Kenv, Tenv, Ftypes, Stypes, Funs, Fn, Curset)) andalso
                al_truthy(xa_o2_f64abi_is_f64_expr_p(al_nth(1, Args), Kenv, Tenv, Ftypes, Stypes, Funs, Fn, Curset))) of
                true -> [ok | [[al_car(Args), f64, nil, Kenv, Tenv] | al_cons([al_nth(1, Args), f64, nil, Kenv, Tenv], Rem)]];
                false -> case (al_truthy(xa_o2_f64abi_fixexpr_p(al_car(Args), Kenv, Tenv, Ftypes, Stypes, Funs, Fn)) andalso
                    al_truthy(xa_o2_f64abi_fixexpr_p(al_nth(1, Args), Kenv, Tenv, Ftypes, Stypes, Funs, Fn))) of
                    true -> [ok | [[al_car(Args), gpr, nil, Kenv, Tenv] | al_cons([al_nth(1, Args), gpr, nil, Kenv, Tenv], Rem)]];
                    false -> nil
                end
            end;
            false -> case ((Argc =:= 2) andalso ((Hn =:= "<=") orelse (Hn =:= ">="))) of
                true -> case (al_truthy(xa_o2_f64abi_fixexpr_p(al_car(Args), Kenv, Tenv, Ftypes, Stypes, Funs, Fn)) andalso
                    al_truthy(xa_o2_f64abi_fixexpr_p(al_nth(1, Args), Kenv, Tenv, Ftypes, Stypes, Funs, Fn))) of
                    true -> [ok | [[al_car(Args), gpr, nil, Kenv, Tenv] | al_cons([al_nth(1, Args), gpr, nil, Kenv, Tenv], Rem)]];
                    false -> nil
                end;
                false -> case al_truthy(xa_o2_f64abi_gpr_bi_p(Hn, Args, Argc, Kenv, Tenv, Ftypes, Stypes, Funs, Fn, Hasraw)) of
                    true -> al_cons(ok, xa_o2_f64abi_push_all(Args, gpr, nil, Kenv, Tenv, Rem));
                    false -> nil
                end
            end
        end
    end.

%% Explicit-stack verifier confirming a function body can execute completely unboxed under the `$f64`
%% dual-entry calling convention.
xa_o2_f64abi_body_loop(Stk, Fn, Arity, Ftypes, Stypes, Funs, Curset, Hasraw) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_nth(0, It),
            Dem = al_nth(1, It),
            Tail = al_nth(2, It),
            Kenv = al_nth(3, It),
            Tenv = al_nth(4, It),
            case ((Expr =:= nil orelse Expr =:= []) orelse (Expr =:= true)) of
                true -> case (Dem =:= f64) of
                    true -> nil;
                    false -> xa_o2_f64abi_body_loop(Rem, Fn, Arity, Ftypes, Stypes, Funs, Curset, Hasraw)
                end;
                false -> case is_number(Expr) of
                    true -> case ((not (Dem =:= f64)) andalso al_truthy(xa_fixnum_fits(Expr))) of
                        true -> xa_o2_f64abi_body_loop(Rem, Fn, Arity, Ftypes, Stypes, Funs, Curset, Hasraw);
                        false -> nil
                    end;
                    false -> case is_atom(Expr) of
                        true -> Nm = al_str(Expr),
                        Khit = xa_avl_get(Nm, Kenv),
                        case (Khit =:= nil orelse Khit =:= []) of
                            true ->
                                case ((not (Dem =:= f64)) andalso ((Nm =:= "t") orelse (Nm =:= "nil"))) of
                                    true -> xa_o2_f64abi_body_loop(Rem, Fn, Arity, Ftypes, Stypes, Funs, Curset, Hasraw);
                                    false -> nil
                                end;
                            false ->
                                Kd = al_cdr(Khit),
                                case (Kd =:= f64) of
                                    true -> case ((Dem =:= f64) orelse (Dem =:= stmt)) of
                                        true -> xa_o2_f64abi_body_loop(Rem, Fn, Arity, Ftypes, Stypes, Funs, Curset, Hasraw);
                                        false -> nil
                                    end;
                                    false -> case (Dem =:= f64) of
                                        true -> nil;
                                        false -> xa_o2_f64abi_body_loop(Rem, Fn, Arity, Ftypes, Stypes, Funs, Curset, Hasraw)
                                    end
                                end
                        end;
                        false -> case (al_null((is_list(Expr) andalso Expr =/= [])) orelse al_null(is_atom(al_car(Expr)))) of
                            true -> nil;
                            false -> Hn = al_str(al_car(Expr)),
                            Args = al_cdr(Expr),
                            Argc = xa_list_len(Args),
                            case (Hn =:= "quote") of
                                true -> case (Dem =:= f64) of
                                    true -> nil;
                                    false ->
                                        Qv = al_car(Args),
                                        case ((Qv =:= nil orelse Qv =:= []) orelse
                                            is_atom(Qv) orelse
                                            (is_number(Qv) andalso al_truthy(xa_fixnum_fits(Qv)))) of
                                            true -> xa_o2_f64abi_body_loop(Rem, Fn, Arity, Ftypes, Stypes, Funs, Curset, Hasraw);
                                            false -> nil
                                        end
                                end;
                                false -> case (Hn =:= "if") of
                                    true -> case ((Dem =:= f64) andalso (not (Argc =:= 3))) of
                                        true -> nil;
                                        false -> case ((Argc < 2) orelse (Argc > 3)) of
                                            true -> nil;
                                            false -> S1 = case (Argc =:= 3) of
                                                true -> al_cons([al_nth(2, Args), Dem, Tail, Kenv, Tenv], Rem);
                                                false -> Rem
                                            end,
                                            S2 = al_cons([al_nth(1, Args), Dem, Tail, Kenv, Tenv], S1),
                                            S3 = al_cons([al_car(Args), 'cond', nil, Kenv, Tenv], S2),
                                            xa_o2_f64abi_body_loop(S3, Fn, Arity, Ftypes, Stypes, Funs, Curset, Hasraw)
                                        end
                                    end;
                                    false -> case (Hn =:= "progn") of
                                        true -> case (Args =:= nil orelse Args =:= []) of
                                            true ->
                                                case (Dem =:= f64) of
                                                    true -> nil;
                                                    false -> xa_o2_f64abi_body_loop(Rem, Fn, Arity, Ftypes, Stypes, Funs, Curset, Hasraw)
                                                end;
                                            false ->
                                                xa_o2_f64abi_body_loop(
                                                    xa_o2_f64abi_push_seq(Args, Dem, Tail, Kenv, Tenv, Rem),
                                                    Fn,
                                                    Arity,
                                                    Ftypes,
                                                    Stypes,
                                                    Funs,
                                                    Curset,
                                                    Hasraw
                                                )
                                        end;
                                        false -> case ((Hn =:= "and") orelse (Hn =:= "or")) of
                                            true -> case (Dem =:= f64) of
                                                true -> nil;
                                                false ->
                                                    Ad = case (Dem =:= stmt) of
                                                        true -> 'cond';
                                                        false -> Dem
                                                    end,
                                                    xa_o2_f64abi_body_loop(
                                                        xa_o2_f64abi_push_andor(Args, Ad, Kenv, Tenv, Rem),
                                                        Fn,
                                                        Arity,
                                                        Ftypes,
                                                        Stypes,
                                                        Funs,
                                                        Curset,
                                                        Hasraw
                                                    )
                                            end;
                                            false -> case (Hn =:= "cond") of
                                                true -> Cr = xa_o2_f64abi_push_cond(Args, Dem, Tail, Kenv, Tenv, Rem, nil),
                                                case (Cr =:= nil orelse Cr =:= []) of
                                                    true -> nil;
                                                    false -> xa_o2_f64abi_body_loop(al_cdr(Cr), Fn, Arity, Ftypes, Stypes, Funs, Curset, Hasraw)
                                                end;
                                                false -> case (Hn =:= "let") of
                                                    true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                        true -> nil;
                                                        false ->
                                                            Lr = xa_o2_f64abi_bind_let(al_car(Args), Kenv, Tenv, Kenv, Tenv, Rem, Ftypes, Stypes, Funs, Fn, Curset),
                                                            case (Lr =:= nil orelse Lr =:= []) of
                                                                true -> nil;
                                                                false ->
                                                                    xa_o2_f64abi_body_loop(
                                                                        xa_o2_f64abi_push_seq(al_cdr(Args), Dem, Tail, al_nth(0, Lr), al_nth(1, Lr), al_nth(2, Lr)),
                                                                        Fn,
                                                                        Arity,
                                                                        Ftypes,
                                                                        Stypes,
                                                                        Funs,
                                                                        Curset,
                                                                        Hasraw
                                                                    )
                                                            end
                                                    end;
                                                    false -> case (Hn =:= "let*") of
                                                        true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                            true -> nil;
                                                            false ->
                                                                Lr_1 = xa_o2_f64abi_bind_letstar(al_car(Args), Kenv, Tenv, Rem, Ftypes, Stypes, Funs, Fn, Curset),
                                                                case (Lr_1 =:= nil orelse Lr_1 =:= []) of
                                                                    true -> nil;
                                                                    false ->
                                                                        xa_o2_f64abi_body_loop(
                                                                            xa_o2_f64abi_push_seq(al_cdr(Args), Dem, Tail, al_nth(0, Lr_1), al_nth(1, Lr_1), al_nth(2, Lr_1)),
                                                                            Fn,
                                                                            Arity,
                                                                            Ftypes,
                                                                            Stypes,
                                                                            Funs,
                                                                            Curset,
                                                                            Hasraw
                                                                        )
                                                                end
                                                        end;
                                                        false -> case (not al_null(xa_sb_has_p(Hn, Kenv))) of
                                                            true -> nil;
                                                            false -> Cfrec = xa_sb_get_val(Hn, Funs),
                                                            case (not (Cfrec =:= nil orelse Cfrec =:= [])) of
                                                                true -> case (not (Argc =:= al_nth(1, Cfrec))) of
                                                                    true -> nil;
                                                                    false -> case (al_truthy(xa_sb_has_p(Hn, Curset)) andalso ((Dem =:= f64) orelse (Dem =:= stmt))) of
                                                                        true -> Cfhit = xa_sb_get_val(Hn, Ftypes),
                                                                        Cpt = case (Cfhit =:= nil orelse Cfhit =:= []) of
                                                                            true -> nil;
                                                                            false -> al_car(Cfhit)
                                                                        end,
                                                                        Pr = xa_o2_f64abi_push_call_args(Args, Cpt, Kenv, Tenv, Rem, Ftypes, Stypes, Funs, Fn),
                                                                        case (Pr =:= nil orelse Pr =:= []) of
                                                                            true -> nil;
                                                                            false -> xa_o2_f64abi_body_loop(al_cdr(Pr), Fn, Arity, Ftypes, Stypes, Funs, Curset, Hasraw)
                                                                        end;
                                                                        false -> Rai = xa_o2_f64abi_raw_acc_fn_info(Hn, Funs, Ftypes, Stypes),
                                                                        case ((Dem =:= f64) andalso
                                                                            (not (Rai =:= nil orelse Rai =:= [])) andalso
                                                                            al_truthy(xa_o2_f64abi_gpr_arg_ok_p(al_car(Args), al_car(Rai), Kenv, Tenv, Ftypes, Stypes, Funs, Fn))) of
                                                                            true ->
                                                                                xa_o2_f64abi_body_loop(
                                                                                    al_cons([al_car(Args), gpr, nil, Kenv, Tenv], Rem),
                                                                                    Fn,
                                                                                    Arity,
                                                                                    Ftypes,
                                                                                    Stypes,
                                                                                    Funs,
                                                                                    Curset,
                                                                                    Hasraw
                                                                                );
                                                                            false -> nil
                                                                        end
                                                                    end
                                                                end;
                                                                false -> case (Dem =:= f64) of
                                                                    true -> Sr = xa_o2_f64abi_step_call_f64(Hn, Args, Argc, Rem, Kenv, Tenv, Ftypes, Stypes, Funs, Fn, Curset),
                                                                    case (Sr =:= nil orelse Sr =:= []) of
                                                                        true -> nil;
                                                                        false -> xa_o2_f64abi_body_loop(al_cdr(Sr), Fn, Arity, Ftypes, Stypes, Funs, Curset, Hasraw)
                                                                    end;
                                                                    false -> Sr_1 = xa_o2_f64abi_step_call_gpr(
                                                                        Hn,
                                                                        Args,
                                                                        Argc,
                                                                        Rem,
                                                                        Kenv,
                                                                        Tenv,
                                                                        Ftypes,
                                                                        Stypes,
                                                                        Funs,
                                                                        Fn,
                                                                        Curset,
                                                                        Hasraw
                                                                    ),
                                                                    case (Sr_1 =:= nil orelse Sr_1 =:= []) of
                                                                        true -> nil;
                                                                        false -> xa_o2_f64abi_body_loop(al_cdr(Sr_1), Fn, Arity, Ftypes, Stypes, Funs, Curset, Hasraw)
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

%% Checks whether a candidate function body satisfies `$f64` dual-entry ABI rules against `curset`.
xa_o2_f64abi_fn_ok_p(Fn, Ftypes, Stypes, Funs, Curset, Hasraw) ->
    Frec = xa_sb_get_val(Fn, Funs),
    Arity = al_nth(1, Frec),
    Params = al_nth(2, Frec),
    Body = al_nth(3, Frec),
    Fhit = xa_sb_get_val(Fn, Ftypes),
    Ptypes = case (Fhit =:= nil orelse Fhit =:= []) of
        true -> nil;
        false -> al_car(Fhit)
    end,
    Ep = xa_o2_f64abi_bind_params(Params, Ptypes, nil, nil),
    xa_o2_f64abi_body_loop(
        xa_o2_f64abi_push_seq(Body, f64, true, al_car(Ep), al_cdr(Ep), nil),
        Fn,
        Arity,
        Ftypes,
        Stypes,
        Funs,
        Curset,
        Hasraw
    ).

%% Optimistically seeds unmutated, uncaptured `f64`-returning functions (1-6 params, 1-4 `f64` params) for
%% `$f64` ABI fixpoint.
xa_o2_f64abi_seed(Names, Funs, Ftypes, Cands, Candlist) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(Cands, Candlist);
        false ->
            Fn = al_car(Names),
            case (al_len(Fn) =:= 0) of
                true -> xa_o2_f64abi_seed(al_cdr(Names), Funs, Ftypes, Cands, Candlist);
                false ->
                    Frec = xa_sb_get_val(Fn, Funs),
                    Arity = al_nth(1, Frec),
                    Params = al_nth(2, Frec),
                    Body = al_nth(3, Frec),
                    Fhit = xa_sb_get_val(Fn, Ftypes),
                    case ((al_car(Frec) =:= 0) orelse
                        (Body =:= nil orelse Body =:= []) orelse
                        (Arity < 1) orelse
                        (Arity > 6) orelse
                        (Fhit =:= nil orelse Fhit =:= []) orelse
                        (not (al_cdr(Fhit) =:= "f64"))) of
                        true -> xa_o2_f64abi_seed(al_cdr(Names), Funs, Ftypes, Cands, Candlist);
                        false -> case al_null(xa_o2_f64abi_count_f64(Params, al_car(Fhit), nil, 0)) of
                            true -> xa_o2_f64abi_seed(al_cdr(Names), Funs, Ftypes, Cands, Candlist);
                            false -> Mres = xa_analyze_fn_body_with(Params, Body),
                            case (al_null(al_car(Mres)) andalso al_null(al_nth(1, Mres)) andalso al_null(al_nth(2, Mres))) of
                                true -> xa_o2_f64abi_seed(al_cdr(Names), Funs, Ftypes, xa_sb_put(Fn, true, Cands), al_cons(Fn, Candlist));
                                false -> xa_o2_f64abi_seed(al_cdr(Names), Funs, Ftypes, Cands, Candlist)
                            end
                        end
                    end
            end
    end.

%% Prunes any `$f64` ABI candidate whose body fails verification under the current surviving set.
xa_o2_f64abi_fixpt_step(Todo, Ftypes, Stypes, Funs, Curset, Hasraw, Nextset, Nextlist, Changed) ->
    case (Todo =:= nil orelse Todo =:= []) of
        true ->
            case al_truthy(Changed) of
                true -> xa_o2_f64abi_fixpt(Nextlist, Ftypes, Stypes, Funs, Nextset, Hasraw);
                false -> Curset
            end;
        false ->
            Fn = al_car(Todo),
            case al_truthy(xa_o2_f64abi_fn_ok_p(Fn, Ftypes, Stypes, Funs, Curset, Hasraw)) of
                true ->
                    xa_o2_f64abi_fixpt_step(
                        al_cdr(Todo),
                        Ftypes,
                        Stypes,
                        Funs,
                        Curset,
                        Hasraw,
                        xa_sb_put(Fn, true, Nextset),
                        al_cons(Fn, Nextlist),
                        Changed
                    );
                false -> xa_o2_f64abi_fixpt_step(al_cdr(Todo), Ftypes, Stypes, Funs, Curset, Hasraw, Nextset, Nextlist, true)
            end
    end.

%% Greatest-fixpoint loop converging on the set of functions eligible for unboxed `$f64` cross-call entry points.
xa_o2_f64abi_fixpt(Candlist, Ftypes, Stypes, Funs, Curset, Hasraw) ->
    case (Candlist =:= nil orelse Candlist =:= []) of
        true -> nil;
        false -> xa_o2_f64abi_fixpt_step(Candlist, Ftypes, Stypes, Funs, Curset, Hasraw, nil, nil, nil)
    end.

%% Computes the `$f64` dual-entry ABI table (when whole-program `-O2`, untraced, non-sandbox, no
%% contracts/retguard) and stores it in `lintbl` slot 7.
xa_o2_attach_f64abi(Mod) ->
    case (al_null(xa_cmod_o2_p(Mod)) orelse
        (not (al_len(xa_cmod_xcmobjpfx(Mod)) =:= 0)) orelse
        (not al_null(xa_cmod_xcmprof(Mod))) orelse
        al_truthy(xa_cmod_sandbox_p(Mod)) orelse
        al_truthy(begin
            Tfn = xa_cmod_trace_fn(Mod),
            case (Tfn =:= nil orelse Tfn =:= []) of
                true -> nil;
                false -> (al_len(Tfn) > 0)
            end
        end) orelse
        al_truthy(xa_cmod_contracts_p(Mod)) orelse
        (not al_null(xa_cmod_retguard(Mod)))) of
        true -> Mod;
        false ->
            Tt = xa_cmod_typtbl(Mod),
            Ft = case (Tt =:= nil orelse Tt =:= []) of
                true -> nil;
                false -> al_car(Tt)
            end,
            St = case (Tt =:= nil orelse Tt =:= []) of
                true -> nil;
                false -> al_car(al_cdr(Tt))
            end,
            Hasraw = xa_o2_mod_has_raw_struct_p(Mod),
            Sr = xa_o2_f64abi_seed(xa_cmod_xcmfunord(Mod), xa_cmod_xcmfuns(Mod), Ft, nil, nil),
            F64t = xa_o2_f64abi_fixpt(al_cdr(Sr), Ft, St, xa_cmod_xcmfuns(Mod), al_car(Sr), Hasraw),
            case (F64t =:= nil orelse F64t =:= []) of
                true -> Mod;
                false ->
                    Lt = xa_cmod_lintbl(Mod),
                    Nlt = [
                        xa_lintbl_cons(Lt),
                        xa_lintbl_vec(Lt),
                        xa_lintbl_map(Lt),
                        xa_lintbl_rev(Lt),
                        xa_lintbl_noalloc(Lt),
                        xa_lintbl_total(Lt),
                        xa_lintbl_bce(Lt),
                        F64t
                    ],
                    xa_cmod_set_lintbl(Mod, Nlt)
            end
    end.

%% --- -O2 Exact Multi-Value Producer Detector ---
%% Returns the tail (result-producing) expression of a non-empty sequence for multi-value return analysis.
xa_o2_mv_last_expr(Xs) ->
    case al_null(al_cdr(Xs)) of
        true -> al_car(Xs);
        false -> xa_o2_mv_last_expr(al_cdr(Xs))
    end.

%% Recognizes an unshadowed `t` catch-all test in a `cond` clause.
xa_cond_is_default_p(Test, ShadowT) ->
    ((Test =:= true) andalso (ShadowT =:= nil orelse ShadowT =:= [])).

%% Recognizes an `else` or `t` default arm head in a `case` form.
xa_case_is_def_head_p(Hd) ->
    case al_null(is_atom(Hd)) of
        true -> nil;
        false ->
            Nm = al_str(Hd),
            ((Nm =:= "else") orelse (Nm =:= "t"))
    end.

%% Queues `cond` clause tail expressions for exact multi-value checking, failing if the final clause lacks `t`.
xa_o2_mv_push_cond(Cls, Curfn, Depth, Shad, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> nil;
        false ->
            Cl = al_car(Cls),
            case (al_null((is_list(Cl) andalso Cl =/= [])) orelse al_null(al_pairp(al_cdr(Cl)))) of
                true -> nil;
                false ->
                    Nstk = al_cons([xa_o2_mv_last_expr(al_cdr(Cl)), Curfn, Depth, Shad], Stk),
                    case al_null(al_cdr(Cls)) of
                        true ->
                            case al_truthy(xa_cond_is_default_p(al_car(Cl), xa_avl_get("t", Shad))) of
                                true -> al_cons(true, Nstk);
                                false -> nil
                            end;
                        false -> xa_o2_mv_push_cond(al_cdr(Cls), Curfn, Depth, Shad, Nstk)
                    end
            end
    end.

%% Queues `case` clause tail expressions for exact multi-value checking, failing if no `else`/`t` default arm exists.
xa_o2_mv_push_case(Cls, Hasdef, Curfn, Depth, Shad, Stk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true ->
            case al_truthy(Hasdef) of
                true -> al_cons(true, Stk);
                false -> nil
            end;
        false ->
            Cl = al_car(Cls),
            case (al_null((is_list(Cl) andalso Cl =/= [])) orelse al_null(al_pairp(al_cdr(Cl)))) of
                true -> nil;
                false ->
                    Isdef = case Hasdef of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_case_is_def_head_p(al_car(Cl))
                    end,
                    Nstk = al_cons([xa_o2_mv_last_expr(al_cdr(Cl)), Curfn, Depth, Shad], Stk),
                    xa_o2_mv_push_case(al_cdr(Cls), Isdef, Curfn, Depth, Shad, Nstk)
            end
    end.

%% Forms (`funcall`, `apply`, `catch-return`, `return-val`) treated as opaque/multi-value in single-return inference.
xa_o2_single_ret_opaque_p(Hn) ->
    Bn = xa_bi_name(Hn),
    ((Bn =:= "funcall") orelse
        (Bn =:= "apply") orelse
        (Bn =:= "catch-return") orelse
        (Bn =:= "return-val")).

%% Checks whether a direct/known-fn tail call provably returns 1 value via declared arity or cycle-guarded body check.
xa_o2_single_ret_call_target(Hn, CheckArity, Argc, Stk, Seen, Tables) ->
    Frec = xa_sb_get_val(Hn, al_car(Tables)),
    Declared = xa_sb_get_val(Hn, al_nth(2, Tables)),
    case (Frec =:= nil orelse Frec =:= []) of
        true -> case (not al_truthy(xa_sb_has_p(string:lowercase(Hn), al_nth(1, Tables)))) of
            true ->
                case al_truthy(xa_builtin_info(xa_bi_name(Hn))) of
                    true ->
                        xa_o2_single_ret_loop(Stk, Seen, Tables);
                    false -> nil
                end;
            false -> nil
        end;
        false -> case (not (Declared =:= nil orelse Declared =:= [])) of
            true -> case (Declared =:= 1) of
                true -> xa_o2_single_ret_loop(Stk, Seen, Tables);
                false -> nil
            end;
            false -> case (not al_null(xa_sb_has_p(Hn, Seen))) of
                true -> xa_o2_single_ret_loop(Stk, Seen, Tables);
                false -> case (((CheckArity =:= nil orelse CheckArity =:= []) orelse (Argc =:= al_nth(1, Frec))) andalso
                    al_pairp(al_nth(3, Frec))) of
                    true -> xa_o2_single_ret_loop(
                        al_cons([xa_o2_mv_last_expr(al_nth(3, Frec)), Hn, 0, xa_sym_set_add_list(al_nth(2, Frec), nil)], Stk),
                        xa_avl_put(Hn, true, Seen),
                        Tables
                    );
                    false -> nil
                end
            end
        end
    end.

%% Checks whether a direct tail call provably returns 1 value via declared arity or transitive body inspection.
xa_o2_single_ret_call(Hn, Args, Stk, Seen, Tables) ->
    xa_o2_single_ret_call_target(Hn, true, xa_list_len(Args), Stk, Seen, Tables).

%% Check every operand that short-circuit evaluation may return.
xa_o2_single_ret_push(Args, Curfn, Shad, Stk) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Stk;
        false -> xa_o2_single_ret_push(al_cdr(Args), Curfn, Shad, al_cons([al_car(Args), Curfn, 0, Shad], Stk))
    end.

%% Explicit-stack verifier proving every tail leaf of an undeclared callee returns 1 value (failing closed on opaque ops).
xa_o2_single_ret_loop(Stk, Seen, Tables) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            Item = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_car(Item),
            Curfn = al_nth(1, Item),
            Shad = al_nth(3, Item),
            case al_null((is_list(Expr) andalso Expr =/= [])) of
                true -> xa_o2_single_ret_loop(Rem, Seen, Tables);
                false -> case al_null(is_atom(al_car(Expr))) of
                    true -> nil;
                    false -> Hn = al_str(al_car(Expr)),
                    Bn = xa_bi_name(Hn),
                    Args = al_cdr(Expr),
                    case (not al_null(xa_sb_has_p(Hn, Shad))) of
                        true -> nil;
                        false -> case ((Hn =:= "quote") orelse (Hn =:= "lambda")) of
                            true -> xa_o2_single_ret_loop(Rem, Seen, Tables);
                            false -> case (Hn =:= "values") of
                                true -> case (xa_list_len(Args) =:= 1) of
                                    true -> xa_o2_single_ret_loop(Rem, Seen, Tables);
                                    false -> nil
                                end;
                                false -> case (Hn =:= "__xa_uniq") of
                                    true -> case al_pairp(al_cdr(Args)) of
                                        true -> xa_o2_single_ret_loop(al_cons([al_nth(1, Args), Curfn, 0, Shad], Rem), Seen, Tables);
                                        false -> nil
                                    end;
                                    false -> case (((Bn =:= "funcall") orelse (Bn =:= "apply")) andalso al_null(xa_sb_has_p(Hn, al_car(Tables)))) of
                                        true -> case ((is_list(Args) andalso Args =/= []) andalso
                                            is_atom(al_car(Args)) andalso
                                            (not al_null(al_car(Args))) andalso
                                            (not (al_car(Args) =:= true))) of
                                            true ->
                                                Tnm = al_str(al_car(Args)),
                                                Ta = xa_bi_alias_p(Tnm),
                                                Tb = case al_truthy(Ta) of
                                                    true -> xa_bi_name(Tnm);
                                                    false -> Tnm
                                                end,
                                                case ((Tb =:= "funcall") orelse (Tb =:= "apply")) of
                                                    true -> nil;
                                                    false -> case ((not al_truthy(Ta)) andalso (not al_null(xa_sb_has_p(Tb, Shad)))) of
                                                        true -> nil;
                                                        false -> case al_truthy(Ta) of
                                                            true -> case (not al_null(xa_builtin_info(Tb))) of
                                                                true -> xa_o2_single_ret_loop(Rem, Seen, Tables);
                                                                false -> nil
                                                            end;
                                                            false -> case al_truthy(xa_sb_has_p(Tb, al_car(Tables))) of
                                                                true -> xa_o2_single_ret_call_target(Tb, nil, 0, Rem, Seen, Tables);
                                                                false -> case ((not al_truthy(xa_sb_has_p(string:lowercase(Tb), al_nth(1, Tables)))) andalso
                                                                    (not al_null(xa_builtin_info(Tb)))) of
                                                                    true -> xa_o2_single_ret_loop(Rem, Seen, Tables);
                                                                    false -> nil
                                                                end
                                                            end
                                                        end
                                                    end
                                                end;
                                            false -> nil
                                        end;
                                        false -> case (al_truthy(xa_o2_single_ret_opaque_p(Hn)) andalso al_null(xa_sb_has_p(Hn, al_car(Tables)))) of
                                            true -> nil;
                                            false -> case (Hn =:= "if") of
                                                true -> case al_null(al_pairp(al_cdr(Args))) of
                                                    true -> nil;
                                                    false ->
                                                        S1 = case al_pairp(al_cdr(al_cdr(Args))) of
                                                            true -> al_cons([al_nth(2, Args), Curfn, 0, Shad], Rem);
                                                            false -> Rem
                                                        end,
                                                        S2 = al_cons([al_nth(1, Args), Curfn, 0, Shad], S1),
                                                        xa_o2_single_ret_loop(S2, Seen, Tables)
                                                end;
                                                false -> case ((Hn =:= "and") orelse (Hn =:= "or")) of
                                                    true -> xa_o2_single_ret_loop(xa_o2_single_ret_push(Args, Curfn, Shad, Rem), Seen, Tables);
                                                    false -> case ((Hn =:= "progn") orelse (Hn =:= "with-arena")) of
                                                        true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                                            true -> xa_o2_single_ret_loop(Rem, Seen, Tables);
                                                            false -> xa_o2_single_ret_loop(al_cons([xa_o2_mv_last_expr(Args), Curfn, 0, Shad], Rem), Seen, Tables)
                                                        end;
                                                        false -> case ((Hn =:= "let") orelse (Hn =:= "let*")) of
                                                            true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                                true -> nil;
                                                                false ->
                                                                    Nshad = xa_sym_set_add_list(xa_o2_let_bnd_names(al_car(Args), nil), Shad),
                                                                    xa_o2_single_ret_loop(
                                                                        al_cons([xa_o2_mv_last_expr(al_cdr(Args)), Curfn, 0, Nshad], Rem),
                                                                        Seen,
                                                                        Tables
                                                                    )
                                                            end;
                                                            false -> case ((Hn =:= "mv-let") orelse (Hn =:= "bind")) of
                                                                true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                                    al_null(al_pairp(al_cdr(Args))) orelse
                                                                    al_null(al_pairp(al_cdr(al_cdr(Args))))) of
                                                                    true -> nil;
                                                                    false ->
                                                                        Nshad_1 = xa_sym_set_add_list(al_car(Args), Shad),
                                                                        xa_o2_single_ret_loop(
                                                                            al_cons([xa_o2_mv_last_expr(al_cdr(al_cdr(Args))), Curfn, 0, Nshad_1], Rem),
                                                                            Seen,
                                                                            Tables
                                                                        )
                                                                end;
                                                                false -> case (Hn =:= "cond") of
                                                                    true -> Res = xa_o2_mv_push_cond(Args, Curfn, 0, Shad, Rem),
                                                                    case (Res =:= nil orelse Res =:= []) of
                                                                        true -> nil;
                                                                        false -> xa_o2_single_ret_loop(al_cdr(Res), Seen, Tables)
                                                                    end;
                                                                    false -> case (Hn =:= "case") of
                                                                        true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                                            true -> nil;
                                                                            false ->
                                                                                Res_1 = xa_o2_mv_push_case(al_cdr(Args), nil, Curfn, 0, Shad, Rem),
                                                                                case (Res_1 =:= nil orelse Res_1 =:= []) of
                                                                                    true -> nil;
                                                                                    false -> xa_o2_single_ret_loop(al_cdr(Res_1), Seen, Tables)
                                                                                end
                                                                        end;
                                                                        false -> case (Hn =:= "->>") of
                                                                            true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                                                                true -> nil;
                                                                                false -> case al_null(al_cdr(Args)) of
                                                                                    true -> xa_o2_single_ret_loop(al_cons([al_car(Args), Curfn, 0, Shad], Rem), Seen, Tables);
                                                                                    false -> Ls = xa_o2_mv_last_expr(al_cdr(Args)),
                                                                                    case is_atom(Ls) of
                                                                                        true -> Lhn = al_str(Ls),
                                                                                        case ((not al_null(xa_sb_has_p(Lhn, Shad))) orelse
                                                                                            (al_truthy(xa_o2_single_ret_opaque_p(Lhn)) andalso al_null(xa_sb_has_p(Lhn, al_car(Tables))))) of
                                                                                            true -> nil;
                                                                                            false -> xa_o2_single_ret_call_target(Lhn, nil, 0, Rem, Seen, Tables)
                                                                                        end;
                                                                                        false -> case ((is_list(Ls) andalso Ls =/= []) andalso is_atom(al_car(Ls))) of
                                                                                            true -> Lhn_1 = al_str(al_car(Ls)),
                                                                                            case ((not al_null(xa_sb_has_p(Lhn_1, Shad))) orelse
                                                                                                (al_truthy(xa_o2_single_ret_opaque_p(Lhn_1)) andalso
                                                                                                    al_null(xa_sb_has_p(Lhn_1, al_car(Tables))))) of
                                                                                                true -> nil;
                                                                                                false -> xa_o2_single_ret_call_target(Lhn_1, nil, 0, Rem, Seen, Tables)
                                                                                            end;
                                                                                            false -> nil
                                                                                        end
                                                                                    end
                                                                                end
                                                                            end;
                                                                            false -> xa_o2_single_ret_call(Hn, Args, Rem, Seen, Tables)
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

%% Proves a direct call can replace its primary value with a scalar temporary without losing secondary values.
xa_o2_function_single_ret_p(Callee, Funs, Globs, Retcnts) ->
    Declared = xa_sb_get_val(Callee, Retcnts),
    Frec = xa_sb_get_val(Callee, Funs),
    case (Declared =:= 1) of
        true -> true;
        false -> case (not (Declared =:= nil orelse Declared =:= [])) of
            true -> nil;
            false -> case ((Frec =:= nil orelse Frec =:= []) orelse al_null(al_pairp(al_nth(3, Frec)))) of
                true -> nil;
                false -> xa_o2_single_ret_loop(
                    [[xa_o2_mv_last_expr(al_nth(3, Frec)), Callee, 0, xa_sym_set_add_list(al_nth(2, Frec), nil)]],
                    xa_avl_put(Callee, true, nil),
                    [Funs, Globs, Retcnts]
                )
            end
        end
    end.

%% === Post-PWF R1-D: Derived block-param elimination (`xa-air-opt-r1-dedup-phi-fn`) & loop-header fixnum unboxing (`xa-air-opt-r1-unbox-lh-fn`) ===
%% Drop element at index `drop-i` from list `xs`.
% local
% -spec xa_air_r1_drop_nth(any(), integer(), integer(), any()) -> any().
xa_air_r1_drop_nth(Xs, I, DropI, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_r1_drop_nth(
                al_cdr(Xs),
                al_wrap((I + 1)),
                DropI,
                case (I =:= DropI) of
                    true -> Acc;
                    false -> al_cons(al_car(Xs), Acc)
                end
            )
    end.

%% Collect single-dst defs across all blocks into `def-m`.
% local
% -spec xa_air_r1_defm_insts(list(), integer(), integer(), any()) -> any().
xa_air_r1_defm_insts(Insts, I, N, DefM) ->
    case (I >= N) of
        true -> DefM;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            xa_air_r1_defm_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                    true -> al_put(DefM, xa_air_v_dst_name(al_car(Ds)), Ins);
                    false -> DefM
                end
            )
    end.

% local
% -spec xa_air_r1_defm_blks(list(), integer(), integer(), any()) -> any().
xa_air_r1_defm_blks(Blocks, B, Nb, DefM) ->
    case (B >= Nb) of
        true -> DefM;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_r1_defm_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_r1_defm_insts(Insts, 0, al_len(Insts), DefM)
            )
    end.

%% Classify `arg-j` as a pure derivation of `arg-k`: `('fixw)`, `('shl K)`, or `('fw-and-shl3 M)`, else nil.
% local
xa_air_r1_derive_kind(Aj, Ak, DefM) ->
    case (not ((xa_air_v_op_tag(Aj) =:= var) andalso (xa_air_v_op_tag(Ak) =:= var))) of
        true -> nil;
        false ->
            Ins = maps:get(xa_air_v_op_arg1(Aj), DefM, nil),
            case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false ->
                    Op = al_str(xa_air_inst_op(Ins)),
                    As = xa_air_inst_args(Ins),
                    Kn = xa_air_v_op_arg1(Ak),
                    case ((Op =:= "l.fix.word") andalso
                        (xa_list_len(As) =:= 1) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var)) of
                        true -> W0 = xa_air_v_op_arg1(al_nth(0, As)),
                        case (W0 =:= Kn) of
                            true -> [fixw];
                            false ->
                                Ai = maps:get(W0, DefM, nil),
                                case ((Ai =:= nil orelse Ai =:= []) orelse (not (al_str(xa_air_inst_op(Ai)) =:= "l.and"))) of
                                    true -> nil;
                                    false ->
                                        Aas = xa_air_inst_args(Ai),
                                        case (not ((xa_list_len(Aas) =:= 2) andalso
                                            (xa_air_v_op_tag(al_nth(0, Aas)) =:= var) andalso
                                            (xa_air_v_op_tag(al_nth(1, Aas)) =:= 'imm-i') andalso
                                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Aas)))))) of
                                            true -> nil;
                                            false ->
                                                Si = maps:get(xa_air_v_op_arg1(al_nth(0, Aas)), DefM, nil),
                                                case ((not (Si =:= nil orelse Si =:= [])) andalso
                                                    (al_str(xa_air_inst_op(Si)) =:= "l.shl") andalso
                                                    (xa_list_len(xa_air_inst_args(Si)) =:= 2) andalso
                                                    (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(Si))) =:= var) andalso
                                                    (xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(Si))) =:= Kn) andalso
                                                    (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Si))) =:= 'imm-i') andalso
                                                    (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Si))) =:= 3)) of
                                                    true -> ['fw-and-shl3', xa_air_v_op_arg1(al_nth(1, Aas))];
                                                    false -> nil
                                                end
                                        end
                                end
                        end;
                        false -> case ((Op =:= "l.shl") andalso
                            (xa_list_len(As) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                            (xa_air_v_op_arg1(al_nth(0, As)) =:= Kn) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                            (xa_air_v_op_arg1(al_nth(1, As)) >= 1) andalso
                            (xa_air_v_op_arg1(al_nth(1, As)) =< 63)) of
                            true -> [shl, xa_air_v_op_arg1(al_nth(1, As))];
                            false -> nil
                        end
                    end
            end
    end.

% local
% -spec xa_air_r1_edges_derive(any(), integer(), integer(), any(), any()) -> any().
xa_air_r1_edges_derive(Edges, J, K, DefM, Spec) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> Spec;
        false ->
            Es = al_car(Edges),
            N = xa_list_len(Es),
            case ((J >= N) orelse (K >= N)) of
                true -> nil;
                false ->
                    D = xa_air_r1_derive_kind(al_nth(J, Es), al_nth(K, Es), DefM),
                    case (D =:= nil orelse D =:= []) of
                        true -> nil;
                        false -> case (Spec =:= nil orelse Spec =:= []) of
                            true -> xa_air_r1_edges_derive(al_cdr(Edges), J, K, DefM, D);
                            false -> case (D =:= Spec) of
                                true -> xa_air_r1_edges_derive(al_cdr(Edges), J, K, DefM, Spec);
                                false -> nil
                            end
                        end
                    end
            end
    end.

% local
% -spec xa_air_r1_find_k(integer(), integer(), integer(), any(), any()) -> any().
xa_air_r1_find_k(K, Np, J, Edges, DefM) ->
    case (K >= Np) of
        true -> nil;
        false -> case (K =:= J) of
            true -> xa_air_r1_find_k(al_wrap((K + 1)), Np, J, Edges, DefM);
            false -> D = xa_air_r1_edges_derive(Edges, J, K, DefM, nil),
            case (not (D =:= nil orelse D =:= [])) of
                true -> al_cons(K, D);
                false -> xa_air_r1_find_k(al_wrap((K + 1)), Np, J, Edges, DefM)
            end
        end
    end.

% local
% -spec xa_air_r1_find_phi_pair(integer(), integer(), any(), list(), any(), any()) -> any().
xa_air_r1_find_phi_pair(J, Np, Ps, Insts, Edges, DefM) ->
    case (J >= Np) of
        true -> nil;
        false ->
            Pjn = xa_air_v_dst_name(al_nth(J, Ps)),
            Hit = case al_truthy(xa_air_r1_pinned_uses_var_p(Insts, 0, al_len(Insts), Pjn)) of
                true -> nil;
                false -> xa_air_r1_find_k(0, Np, J, Edges, DefM)
            end,
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> [J, al_car(Hit), al_cdr(Hit)];
                false -> xa_air_r1_find_phi_pair(al_wrap((J + 1)), Np, Ps, Insts, Edges, DefM)
            end
    end.

% local
% -spec xa_air_r1_dedup_ops(any(), any(), integer(), any()) -> any().
xa_air_r1_dedup_ops(Tas, Tnm, DropJ, Acc) ->
    case (Tas =:= nil orelse Tas =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Tas),
            case ((xa_air_v_op_tag(A) =:= 'blk-ref') andalso (xa_air_v_op_arg1(A) =:= Tnm)) of
                true ->
                    xa_air_r1_dedup_ops(
                        al_cdr(Tas),
                        Tnm,
                        DropJ,
                        al_cons(['blk-ref', Tnm, xa_air_r1_drop_nth(xa_air_v_op_arg2(A), 0, DropJ, nil)], Acc)
                    );
                false -> xa_air_r1_dedup_ops(al_cdr(Tas), Tnm, DropJ, al_cons(A, Acc))
            end
    end.

% local
% -spec xa_air_r1_dedup_apply(list(), integer(), integer(), integer(), any(), integer(), any(), any()) -> any().
xa_air_r1_dedup_apply(Blocks, B, Nb, Tid, Tnm, DropJ, PinsList, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Tm0 = xa_air_blk_term(Blk),
            Tm1 = case (Tm0 =:= nil orelse Tm0 =:= []) of
                true -> nil;
                false ->
                    xa_air_mk_term(
                        xa_air_term_op(Tm0),
                        xa_air_r1_dedup_ops(xa_air_term_args(Tm0), Tnm, DropJ, nil),
                        xa_air_term_src(Tm0),
                        xa_air_term_attrs(Tm0)
                    )
            end,
            Ps1 = case (B =:= Tid) of
                true -> xa_air_r1_drop_nth(xa_air_blk_params(Blk), 0, DropJ, nil);
                false -> xa_air_blk_params(Blk)
            end,
            I0 = xa_air_blk_insts(Blk),
            I1 = case (B =:= Tid) of
                true -> xa_air_r1_prepend_vec(PinsList, I0, 0, al_len(I0), lists:reverse(PinsList));
                false -> I0
            end,
            Nblk = xa_air_mk_blk(B, xa_air_blk_name(Blk), Ps1, I1, Tm1, xa_air_blk_attrs(Blk)),
            xa_air_r1_dedup_apply(Blocks, al_wrap((B + 1)), Nb, Tid, Tnm, DropJ, PinsList, al_cons(Nblk, Acc))
    end.

% local
% -spec xa_air_r1_dedup_scan(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r1_dedup_scan(Blocks, B, Nb, InM, DefM, Vt) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            Ps = xa_air_blk_params(Blk),
            Np = xa_list_len(Ps),
            Es = maps:get(B, InM, nil),
            case ((B =:= 0) orelse
                (Np < 2) orelse
                (Es =:= nil orelse Es =:= []) orelse
                (Es =:= sw) orelse
                al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "loop-header"))) of
                true -> xa_air_r1_dedup_scan(Blocks, al_wrap((B + 1)), Nb, InM, DefM, Vt);
                false ->
                    Hit = xa_air_r1_find_phi_pair(0, Np, Ps, xa_air_blk_insts(Blk), Es, DefM),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> xa_air_r1_dedup_scan(Blocks, al_wrap((B + 1)), Nb, InM, DefM, Vt);
                        false ->
                            J = al_nth(0, Hit),
                            K = al_nth(1, Hit),
                            Spec = al_nth(2, Hit),
                            Pj = al_nth(J, Ps),
                            Pk = al_nth(K, Ps),
                            Pjn = xa_air_v_dst_name(Pj),
                            Pkn = xa_air_v_dst_name(Pk),
                            PinsL = case (al_car(Spec) =:= fixw) of
                                true -> [xa_air_mk_inst([[Pjn, xa_air_v_dst_type(Pj)]], "l.fix.word", [[var, Pkn]], nil, nil, nil)];
                                false -> case (al_car(Spec) =:= 'fw-and-shl3') of
                                    true -> T0 = xa_air_opt_loop_fresh_blk(("_r1ds_" ++ Pjn ++ "_"), "", J, Vt, #{}),
                                    T1 = xa_air_opt_loop_fresh_blk(("_r1da_" ++ Pjn ++ "_"), "", J, Vt, al_put(#{}, T0, true)),
                                    [
                                        xa_air_mk_inst([[T0, "i64"]], "l.shl", [[var, Pkn], ['imm-i', 3]], nil, nil, nil),
                                        xa_air_mk_inst([[T1, "i64"]], "l.and", [[var, T0], ['imm-i', al_nth(1, Spec)]], nil, nil, nil),
                                        xa_air_mk_inst([[Pjn, xa_air_v_dst_type(Pj)]], "l.fix.word", [[var, T1]], nil, nil, nil)
                                    ];
                                    false -> [
                                        xa_air_mk_inst(
                                            [[Pjn, xa_air_v_dst_type(Pj)]],
                                            "l.shl",
                                            [[var, Pkn], ['imm-i', al_nth(1, Spec)]],
                                            nil,
                                            nil,
                                            nil
                                        )
                                    ]
                                end
                            end,
                            [B, xa_air_blk_name(Blk), J, PinsL]
                    end
            end
    end.

% local
% -spec xa_air_r1_dedup_loop(any(), integer()) -> any().
xa_air_r1_dedup_loop(Fn, Rounds) ->
    case (Rounds =< 0) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            Blkidx = xa_air_fn_blkidx(Fn),
            Vt = xa_air_fn_valtbl(Fn),
            InM = xa_air_r1_collect_in(Blocks, 0, Nb, Blkidx, #{}),
            DefM = xa_air_r1_defm_blks(Blocks, 0, Nb, #{}),
            Hit = xa_air_r1_dedup_scan(Blocks, 1, Nb, InM, DefM, Vt),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> Fn;
                false ->
                    Nfn = xa_air_opt_l_cfg_dce(
                        xa_air_opt_rebuild_fn(
                            Fn,
                            xa_air_r1_dedup_apply(
                                Blocks,
                                0,
                                Nb,
                                al_nth(0, Hit),
                                al_nth(1, Hit),
                                al_nth(2, Hit),
                                al_nth(3, Hit),
                                nil
                            )
                        )
                    ),
                    xa_air_r1_dedup_loop(Nfn, al_wrap((Rounds - 1)))
            end
    end.

%% Public entry: Eliminate redundant derived `l.shl` / `l.fix.word` / `fw-and-shl3` block parameters (up to 6 rounds).
xa_air_opt_r1_dedup_phi_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false -> xa_air_r1_dedup_loop(Fn, 6)
    end.

%% --- General non-counted loop-header `val (fix)` -> `i64` raw parameter unboxer ---
%% Check that `pnm` is ONLY used in `l.val.bits pnm` or pass-through into `hnm` at any `fix`-typed slot in `ok-slots`.
% local
xa_air_r1_lh_ops_ok_p(As, Pnm, Hnm, OkSlots) ->
    case (As =:= nil orelse As =:= []) of
        true -> true;
        false -> case ((xa_air_v_op_tag(al_car(As)) =:= var) andalso (xa_air_v_op_arg1(al_car(As)) =:= Pnm)) of
            true -> nil;
            false -> case (xa_air_v_op_tag(al_car(As)) =:= 'blk-ref') of
                true -> Tn = xa_air_v_op_arg1(al_car(As)),
                Bargs = xa_air_v_op_arg2(al_car(As)),
                case al_truthy(xa_air_r1_lh_bargs_ok_p(Bargs, 0, Pnm, (Tn =:= Hnm), OkSlots)) of
                    true ->
                        xa_air_r1_lh_ops_ok_p(al_cdr(As), Pnm, Hnm, OkSlots);
                    false -> nil
                end;
                false -> case (xa_air_v_op_tag(al_car(As)) =:= 'sw-arm') of
                    true -> Br = xa_air_v_op_arg2(al_car(As)),
                    case (xa_air_v_op_tag(Br) =:= 'blk-ref') of
                        true ->
                            case (not al_truthy(xa_air_sbb_bref_uses_any_p(xa_air_v_op_arg2(Br), al_put(#{}, Pnm, true)))) of
                                true ->
                                    xa_air_r1_lh_ops_ok_p(al_cdr(As), Pnm, Hnm, OkSlots);
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> xa_air_r1_lh_ops_ok_p(al_cdr(As), Pnm, Hnm, OkSlots)
                end
            end
        end
    end.

% local
% -spec xa_air_r1_lh_bargs_ok_p(any(), integer(), any(), any(), any()) -> any().
xa_air_r1_lh_bargs_ok_p(Bargs, I, Pnm, SameH, OkSlots) ->
    case (Bargs =:= nil orelse Bargs =:= []) of
        true -> true;
        false -> case ((xa_air_v_op_tag(al_car(Bargs)) =:= var) andalso (xa_air_v_op_arg1(al_car(Bargs)) =:= Pnm)) of
            true -> case al_truthy(SameH) of
                true ->
                    case maps:is_key(I, OkSlots) of
                        true ->
                            xa_air_r1_lh_bargs_ok_p(al_cdr(Bargs), al_wrap((I + 1)), Pnm, SameH, OkSlots);
                        false -> nil
                    end;
                false -> nil
            end;
            false -> xa_air_r1_lh_bargs_ok_p(al_cdr(Bargs), al_wrap((I + 1)), Pnm, SameH, OkSlots)
        end
    end.

% local
% -spec xa_air_r1_lh_scan_insts(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r1_lh_scan_insts(Insts, I, N, Pnm, Hnm, OkSlots, Bmap) ->
    case (I >= N) of
        true -> al_cons(true, Bmap);
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            case ((Op =:= "l.val.bits") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_list_len(As) =:= 1) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, As)) =:= Pnm)) of
                true -> xa_air_r1_lh_scan_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    Pnm,
                    Hnm,
                    OkSlots,
                    al_put(Bmap, xa_air_v_dst_name(al_car(Ds)), true)
                );
                false -> case (not al_truthy(xa_air_r1_lh_ops_ok_p(As, Pnm, Hnm, OkSlots))) of
                    true -> al_cons(nil, Bmap);
                    false -> xa_air_r1_lh_scan_insts(Insts, al_wrap((I + 1)), N, Pnm, Hnm, OkSlots, Bmap)
                end
            end
    end.

% local
% -spec xa_air_r1_lh_check_p(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r1_lh_check_p(Blocks, B, Nb, Pnm, Hnm, OkSlots, Bmap) ->
    case (B >= Nb) of
        true -> al_cons(true, Bmap);
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            R = xa_air_r1_lh_scan_insts(Insts, 0, al_len(Insts), Pnm, Hnm, OkSlots, Bmap),
            case (not al_truthy(al_car(R))) of
                true -> R;
                false -> case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                    (not al_truthy(xa_air_r1_lh_ops_ok_p(xa_air_term_args(Tm), Pnm, Hnm, OkSlots)))) of
                    true -> al_cons(nil, al_cdr(R));
                    false -> xa_air_r1_lh_check_p(Blocks, al_wrap((B + 1)), Nb, Pnm, Hnm, OkSlots, al_cdr(R))
                end
            end
    end.

%% Profitability: true if any `b in bmap` feeds `(l.sar b 3)`, or an incoming arg cancels `shl 3` with cmp/sar/and uses only.
% local
xa_air_r1_lh_arg_cancellable_p(Arg, DefM) ->
    case (not (xa_air_v_op_tag(Arg) =:= var)) of
        true -> nil;
        false ->
            Ins = maps:get(xa_air_v_op_arg1(Arg), DefM, nil),
            case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false ->
                    Op = al_str(xa_air_inst_op(Ins)),
                    As = xa_air_inst_args(Ins),
                    case (Op =:= "h.const") of
                        true -> true;
                        false -> case ((Op =:= "l.fix.word") andalso
                            (xa_list_len(As) =:= 1) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= var)) of
                            true -> W = maps:get(xa_air_v_op_arg1(al_nth(0, As)), DefM, nil),
                            case (W =:= nil orelse W =:= []) of
                                true -> nil;
                                false ->
                                    Wop = al_str(xa_air_inst_op(W)),
                                    Was = xa_air_inst_args(W),
                                    case (Wop =:= "l.shl") of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            case (Wop =:= "l.and") of
                                                true ->
                                                    case (xa_list_len(Was) =:= 2) of
                                                        true ->
                                                            case (xa_air_v_op_tag(al_nth(0, Was)) =:= var) of
                                                                true ->
                                                                    begin
                                                                        Z = maps:get(xa_air_v_op_arg1(al_nth(0, Was)), DefM, nil),
                                                                        ((not (Z =:= nil orelse Z =:= [])) andalso
                                                                            ((al_str(xa_air_inst_op(Z)) =:= "l.shl") orelse (al_str(xa_air_inst_op(Z)) =:= "l.sar")))
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end
                                    end
                            end;
                            false -> nil
                        end
                    end
            end
    end.

% local
% -spec xa_air_r1_lh_edges_score(any(), integer(), any(), any(), integer(), integer()) -> any().
xa_air_r1_lh_edges_score(Edges, Pi, Pnm, DefM, Cancel, NonSelf) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> al_cons(Cancel, NonSelf);
        false ->
            Es = al_car(Edges),
            A = case (Pi < xa_list_len(Es)) of
                true -> al_nth(Pi, Es);
                false -> nil
            end,
            case (A =:= nil orelse A =:= []) of
                true -> al_cons(0, 99);
                false -> case ((xa_air_v_op_tag(A) =:= var) andalso (xa_air_v_op_arg1(A) =:= Pnm)) of
                    true -> xa_air_r1_lh_edges_score(al_cdr(Edges), Pi, Pnm, DefM, Cancel, NonSelf);
                    false -> xa_air_r1_lh_edges_score(
                        al_cdr(Edges),
                        Pi,
                        Pnm,
                        DefM,
                        case al_truthy(xa_air_r1_lh_arg_cancellable_p(A, DefM)) of
                            true -> al_wrap((Cancel + 1));
                            false -> Cancel
                        end,
                        al_wrap((NonSelf + 1))
                    )
                end
            end
    end.

%% Scan all uses of `bmap`: returns `(cons sc bc)` where `(l.add b (i 8*K))` counts as `sc` when small offset, not `bc`.
% local
% -spec xa_air_r1_lh_buse_insts(list(), integer(), integer(), any(), any(), integer(), integer()) -> any().
xa_air_r1_lh_buse_insts(Insts, I, N, Bmap, IsCold, Sc, Bc) ->
    case (I >= N) of
        true -> al_cons(Sc, Bc);
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Hit = xa_air_sbb_ops_uses_any_p(As, Bmap),
            case (not al_truthy(Hit)) of
                true -> xa_air_r1_lh_buse_insts(Insts, al_wrap((I + 1)), N, Bmap, IsCold, Sc, Bc);
                false -> case ((Op =:= "l.sar") andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                    true -> xa_air_r1_lh_buse_insts(Insts, al_wrap((I + 1)), N, Bmap, IsCold, al_wrap((Sc + 1)), Bc);
                    false -> case (al_truthy(xa_air_s3_cmp_op_p(Op)) orelse (Op =:= "l.and") orelse al_truthy(IsCold)) of
                        true -> xa_air_r1_lh_buse_insts(Insts, al_wrap((I + 1)), N, Bmap, IsCold, Sc, Bc);
                        false -> xa_air_r1_lh_buse_insts(Insts, al_wrap((I + 1)), N, Bmap, IsCold, Sc, al_wrap((Bc + 1)))
                    end
                end
            end
    end.

% local
% -spec xa_air_r1_lh_buse_blks(list(), integer(), integer(), any(), integer(), integer()) -> any().
xa_air_r1_lh_buse_blks(Blocks, B, Nb, Bmap, Sc, Bc) ->
    case (B >= Nb) of
        true -> al_cons(Sc, Bc);
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            IsC = xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "cold"),
            R = xa_air_r1_lh_buse_insts(Insts, 0, al_len(Insts), Bmap, IsC, Sc, Bc),
            Tm = xa_air_blk_term(Blk),
            Bc1 = case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                al_truthy(xa_air_sbb_ops_uses_any_p(xa_air_term_args(Tm), Bmap))) of
                true -> al_wrap((al_cdr(R) + 2));
                false -> al_cdr(R)
            end,
            xa_air_r1_lh_buse_blks(Blocks, al_wrap((B + 1)), Nb, Bmap, al_car(R), Bc1)
    end.

%% Emit `(l.sar (l.val.bits arg) 3)` (or `(l.sar w 3)` / `(i K)`) at end of predecessor block for edge arg `a`.
% local
xa_air_r1_lh_unbox_arg(A, Pnm, Rnm, DefM, Pfx, Vt, Taken, ExAcc) ->
    case ((xa_air_v_op_tag(A) =:= var) andalso (xa_air_v_op_arg1(A) =:= Pnm)) of
        true -> [[var, Rnm], ExAcc, Taken];
        false -> case ((xa_air_v_op_tag(A) =:= var) andalso (not al_null(maps:get(xa_air_v_op_arg1(A), DefM, nil)))) of
            true -> Ins = maps:get(xa_air_v_op_arg1(A), DefM, nil),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case ((Op =:= "h.const") andalso
                (xa_list_len(As) =:= 1) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(0, As))))) of
                true -> [['imm-i', xa_air_v_op_arg1(al_nth(0, As))], ExAcc, Taken];
                false -> case ((Op =:= "l.fix.word") andalso
                    (xa_list_len(As) =:= 1) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var)) of
                    true -> Tn = xa_air_opt_loop_fresh_blk(Pfx, "_u", 0, Vt, Taken),
                    I0 = xa_air_mk_inst([[Tn, "i64"]], "l.sar", [al_nth(0, As), ['imm-i', 3]], nil, nil, nil),
                    [[var, Tn], al_cons(I0, ExAcc), al_put(Taken, Tn, true)];
                    false -> T0 = xa_air_opt_loop_fresh_blk(Pfx, "_b", 0, Vt, Taken),
                    T1 = xa_air_opt_loop_fresh_blk(Pfx, "_u", 0, Vt, al_put(Taken, T0, true)),
                    I0_1 = xa_air_mk_inst([[T0, "i64"]], "l.val.bits", [A], nil, nil, nil),
                    I1 = xa_air_mk_inst([[T1, "i64"]], "l.sar", [[var, T0], ['imm-i', 3]], nil, nil, nil),
                    [[var, T1], [I1 | al_cons(I0_1, ExAcc)], al_put(al_put(Taken, T0, true), T1, true)]
                end
            end;
            false -> T0_1 = xa_air_opt_loop_fresh_blk(Pfx, "_b", 0, Vt, Taken),
            T1_1 = xa_air_opt_loop_fresh_blk(Pfx, "_u", 0, Vt, al_put(Taken, T0_1, true)),
            I0_2 = xa_air_mk_inst([[T0_1, "i64"]], "l.val.bits", [A], nil, nil, nil),
            I1_1 = xa_air_mk_inst([[T1_1, "i64"]], "l.sar", [[var, T0_1], ['imm-i', 3]], nil, nil, nil),
            [[var, T1_1], [I1_1 | al_cons(I0_2, ExAcc)], al_put(al_put(Taken, T0_1, true), T1_1, true)]
        end
    end.

% local
% -spec xa_air_r1_lh_rep_nth(any(), integer(), integer(), any(), any()) -> any().
xa_air_r1_lh_rep_nth(Xs, I, Ti, Nv, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_r1_lh_rep_nth(
                al_cdr(Xs),
                al_wrap((I + 1)),
                Ti,
                Nv,
                al_cons(case (I =:= Ti) of
                    true -> Nv;
                    false -> al_car(Xs)
                end, Acc)
            )
    end.

%% Rewrite every `blk-ref` to `hnm` for unboxed slot map `rmap` (`pi -> rnm`, `pmap`: `pnm -> rnm`).
% local
% -spec xa_air_r1_lh_unbox_bargs(any(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r1_lh_unbox_bargs(Bargs, I, Rmap, Pmap, DefM, Pfx, Vt, Taken, ExAcc, BAcc) ->
    case (Bargs =:= nil orelse Bargs =:= []) of
        true -> [lists:reverse(BAcc), ExAcc, Taken];
        false ->
            A = al_car(Bargs),
            case maps:is_key(I, Rmap) of
                true -> ARaw = case ((xa_air_v_op_tag(A) =:= var) andalso maps:is_key(xa_air_v_op_arg1(A), Pmap)) of
                    true -> [[var, maps:get(xa_air_v_op_arg1(A), Pmap, nil)], ExAcc, Taken];
                    false -> xa_air_r1_lh_unbox_arg(A, "", "", DefM, (Pfx ++ "_" ++ al_str(I)), Vt, Taken, ExAcc)
                end,
                xa_air_r1_lh_unbox_bargs(
                    al_cdr(Bargs),
                    al_wrap((I + 1)),
                    Rmap,
                    Pmap,
                    DefM,
                    Pfx,
                    Vt,
                    al_nth(2, ARaw),
                    al_nth(1, ARaw),
                    al_cons(al_nth(0, ARaw), BAcc)
                );
                false -> xa_air_r1_lh_unbox_bargs(
                    al_cdr(Bargs),
                    al_wrap((I + 1)),
                    Rmap,
                    Pmap,
                    DefM,
                    Pfx,
                    Vt,
                    Taken,
                    ExAcc,
                    al_cons(A, BAcc)
                )
            end
    end.

%% Rewrite `tas` for `hnm`, splitting conditional `br` arms that need unboxing `ex` into edge blocks off hot loop headers.
% local
% -spec xa_air_r1_lh_rw_tas_g(any(), any(), any(), any(), any(), any(), integer(), any(), any(), any(), any(), any(), integer(), any(), any(), any()) -> any().
xa_air_r1_lh_rw_tas_g(Tas, Hnm, Rmap, Pmap, DefM, Pfx, Ei, IsBr, Vt, Taken, Blkidx, Tb, Nid, ExAcc, TAcc, EbAcc) ->
    case (Tas =:= nil orelse Tas =:= []) of
        true -> [lists:reverse(TAcc), ExAcc, Taken, Tb, Nid, EbAcc];
        false ->
            A = al_car(Tas),
            case ((xa_air_v_op_tag(A) =:= 'blk-ref') andalso (xa_air_v_op_arg1(A) =:= Hnm)) of
                true ->
                    R = xa_air_r1_lh_unbox_bargs(
                        xa_air_v_op_arg2(A),
                        0,
                        Rmap,
                        Pmap,
                        DefM,
                        (Pfx ++ al_str(Ei)),
                        Vt,
                        Taken,
                        case al_truthy(IsBr) of
                            true -> nil;
                            false -> ExAcc
                        end,
                        nil
                    ),
                    Nb = ['blk-ref', Hnm, al_nth(0, R)],
                    Rex = al_nth(1, R),
                    case (al_truthy(IsBr) andalso (is_list(Rex) andalso Rex =/= [])) of
                        true ->
                            Enm = xa_air_opt_loop_fresh_blk((Pfx ++ "e"), "", Ei, Blkidx, Tb),
                            Eb = xa_air_mk_blk(
                                Nid,
                                Enm,
                                nil,
                                xa_air_list_to_vec(lists:reverse(Rex)),
                                xa_air_mk_term("jump", [Nb], nil, nil),
                                nil
                            ),
                            xa_air_r1_lh_rw_tas_g(
                                al_cdr(Tas),
                                Hnm,
                                Rmap,
                                Pmap,
                                DefM,
                                Pfx,
                                al_wrap((Ei + 1)),
                                IsBr,
                                Vt,
                                al_nth(2, R),
                                Blkidx,
                                al_put(Tb, Enm, true),
                                al_wrap((Nid + 1)),
                                ExAcc,
                                al_cons(['blk-ref', Enm, nil], TAcc),
                                al_cons(Eb, EbAcc)
                            );
                        false ->
                            xa_air_r1_lh_rw_tas_g(
                                al_cdr(Tas),
                                Hnm,
                                Rmap,
                                Pmap,
                                DefM,
                                Pfx,
                                al_wrap((Ei + 1)),
                                IsBr,
                                Vt,
                                al_nth(2, R),
                                Blkidx,
                                Tb,
                                Nid,
                                case al_truthy(IsBr) of
                                    true -> ExAcc;
                                    false -> Rex
                                end,
                                al_cons(Nb, TAcc),
                                EbAcc
                            )
                    end;
                false ->
                    xa_air_r1_lh_rw_tas_g(
                        al_cdr(Tas),
                        Hnm,
                        Rmap,
                        Pmap,
                        DefM,
                        Pfx,
                        al_wrap((Ei + 1)),
                        IsBr,
                        Vt,
                        Taken,
                        Blkidx,
                        Tb,
                        Nid,
                        ExAcc,
                        al_cons(A, TAcc),
                        EbAcc
                    )
            end
    end.

% local
% -spec xa_air_r1_lh_rw_insts_g(list(), integer(), integer(), any(), any()) -> any().
xa_air_r1_lh_rw_insts_g(Insts, I, N, Pmap, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Rnm = case ((Op =:= "l.val.bits") andalso
                (xa_list_len(As) =:= 1) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var)) of
                true -> maps:get(xa_air_v_op_arg1(al_nth(0, As)), Pmap, nil);
                false -> nil
            end,
            Nins = case (Rnm =:= nil orelse Rnm =:= []) of
                true -> Ins;
                false ->
                    xa_air_mk_inst(
                        xa_air_inst_dsts(Ins),
                        "l.shl",
                        [[var, Rnm], ['imm-i', 3]],
                        nil,
                        xa_air_inst_src(Ins),
                        nil
                    )
            end,
            xa_air_r1_lh_rw_insts_g(Insts, al_wrap((I + 1)), N, Pmap, al_cons(Nins, Acc))
    end.

% local
% -spec xa_air_r1_lh_rep_ps(any(), integer(), any(), any()) -> any().
xa_air_r1_lh_rep_ps(Ps, I, Rmap, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Rnm = maps:get(I, Rmap, nil),
            xa_air_r1_lh_rep_ps(
                al_cdr(Ps),
                al_wrap((I + 1)),
                Rmap,
                al_cons(case (Rnm =:= nil orelse Rnm =:= []) of
                    true -> al_car(Ps);
                    false -> [Rnm, "i64"]
                end, Acc)
            )
    end.

% local
% -spec xa_air_r1_lh_apply_g(list(), integer(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), integer(), any(), any()) -> any().
xa_air_r1_lh_apply_g(Blocks, B, Nb, Hid, Hnm, Rmap, Pmap, DefM, Vt, Taken, Blkidx, Tb, Nid, Acc, EbAcc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(xa_append_fast(lists:reverse(Acc), lists:reverse(EbAcc)));
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Tm0 = xa_air_blk_term(Blk),
            IsBr = ((not (Tm0 =:= nil orelse Tm0 =:= [])) andalso (al_str(xa_air_term_op(Tm0)) =:= "br")),
            Ps1 = case (B =:= Hid) of
                true -> xa_air_r1_lh_rep_ps(xa_air_blk_params(Blk), 0, Rmap, nil);
                false -> xa_air_blk_params(Blk)
            end,
            Il0 = xa_air_r1_lh_rw_insts_g(Insts, 0, al_len(Insts), Pmap, nil),
            Tr = case (Tm0 =:= nil orelse Tm0 =:= []) of
                true -> [nil, nil, Taken, Tb, Nid, EbAcc];
                false ->
                    xa_air_r1_lh_rw_tas_g(
                        xa_air_term_args(Tm0),
                        Hnm,
                        Rmap,
                        Pmap,
                        DefM,
                        ("_r1u_" ++ al_str(B) ++ "_"),
                        0,
                        IsBr,
                        Vt,
                        Taken,
                        Blkidx,
                        Tb,
                        Nid,
                        nil,
                        nil,
                        EbAcc
                    )
            end,
            Tm1 = case (Tm0 =:= nil orelse Tm0 =:= []) of
                true -> nil;
                false -> xa_air_mk_term(xa_air_term_op(Tm0), al_nth(0, Tr), xa_air_term_src(Tm0), xa_air_term_attrs(Tm0))
            end,
            Ex = lists:reverse(al_nth(1, Tr)),
            I1 = xa_air_list_to_vec(
                case (Ex =:= nil orelse Ex =:= []) of
                    true -> Il0;
                    false -> xa_append_fast(Il0, Ex)
                end
            ),
            Nblk = xa_air_mk_blk(B, xa_air_blk_name(Blk), Ps1, I1, Tm1, xa_air_blk_attrs(Blk)),
            xa_air_r1_lh_apply_g(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Hid,
                Hnm,
                Rmap,
                Pmap,
                DefM,
                Vt,
                al_nth(2, Tr),
                Blkidx,
                al_nth(3, Tr),
                al_nth(4, Tr),
                al_cons(Nblk, Acc),
                al_nth(5, Tr)
            )
    end.

%% Collect candidate `val (fix)` param slots of `H` that only use `l.val.bits` or pass into other `fix` slots of `H`.
% local
% -spec xa_air_r1_lh_fix_slots(any(), integer(), any(), any()) -> any().
xa_air_r1_lh_fix_slots(Ps, Pi, Vt, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            P = al_car(Ps),
            Pnm = xa_air_v_dst_name(P),
            Pty = al_str(xa_air_v_dst_type(P)),
            Pfs = xa_air_v_val_facts(Pnm, Vt),
            xa_air_r1_lh_fix_slots(
                al_cdr(Ps),
                al_wrap((Pi + 1)),
                Vt,
                case ((Pty =:= "val") andalso al_truthy(xa_air_opt_tags_has_p(Pfs, "fix"))) of
                    true -> al_put(M, Pi, Pnm);
                    false -> M
                end
            )
    end.

%% Filter `cand-m` (`pi -> pnm`) to the largest closed set where every `p in cand-m` only passes into slots in `cand-m`.
% local
% -spec xa_air_r1_lh_prune_one(list(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r1_lh_prune_one(Blocks, Nb, Hnm, Ks, CandM, Ncand, Chg) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(Ncand, Chg);
        false ->
            Pi = al_car(Ks),
            Pnm = maps:get(Pi, CandM, nil),
            Chk = xa_air_r1_lh_check_p(Blocks, 0, Nb, Pnm, Hnm, CandM, #{}),
            case (al_truthy(al_car(Chk)) andalso (al_len(al_cdr(Chk)) > 0)) of
                true -> xa_air_r1_lh_prune_one(Blocks, Nb, Hnm, al_cdr(Ks), CandM, al_put(Ncand, Pi, Pnm), Chg);
                false -> xa_air_r1_lh_prune_one(Blocks, Nb, Hnm, al_cdr(Ks), CandM, Ncand, true)
            end
    end.

%% Fail closed (return empty map) if closure does not reach fixpoint within fuel.
% local
% -spec xa_air_r1_lh_close(list(), integer(), any(), any(), integer()) -> any().
xa_air_r1_lh_close(Blocks, Nb, Hnm, CandM, Fuel) ->
    case (al_len(CandM) =:= 0) of
        true -> CandM;
        false -> case (Fuel =< 0) of
            true -> #{};
            false -> R = xa_air_r1_lh_prune_one(Blocks, Nb, Hnm, maps:keys(CandM), CandM, #{}, nil),
            case (not al_truthy(al_cdr(R))) of
                true -> al_car(R);
                false -> xa_air_r1_lh_close(Blocks, Nb, Hnm, al_car(R), al_wrap((Fuel - 1)))
            end
        end
    end.

%% Check whether candidate group `cand-m` is closed and profitable (requires `(car chk)` for every candidate).
% local
% -spec xa_air_r1_lh_group_prof(list(), integer(), any(), any(), any(), any(), any(), integer(), boolean()) -> any().
xa_air_r1_lh_group_prof(Blocks, Nb, Hnm, Ks, CandM, Edges, DefM, TotGain, OkAll) ->
    case ((Ks =:= nil orelse Ks =:= []) orelse (not al_truthy(OkAll))) of
        true -> case al_truthy(OkAll) of true -> (TotGain >= 1); false -> nil end;
        false ->
            Pi = al_car(Ks),
            Pnm = maps:get(Pi, CandM, nil),
            Chk = xa_air_r1_lh_check_p(Blocks, 0, Nb, Pnm, Hnm, CandM, #{}),
            Bu = xa_air_r1_lh_buse_blks(Blocks, 0, Nb, al_cdr(Chk), 0, 0),
            Sc = al_car(Bu),
            Bc = al_cdr(Bu),
            Es = xa_air_r1_lh_edges_score(Edges, Pi, Pnm, DefM, 0, 0),
            Gain = al_wrap((Sc + al_car(Es))),
            POk = case al_truthy(al_car(Chk)) of
                true ->
                    ((Sc >= 1) andalso ((Bc =< 1) orelse ((Bc =< 3) andalso (al_car(Es) >= 2))));
                false -> nil
            end,
            xa_air_r1_lh_group_prof(
                Blocks,
                Nb,
                Hnm,
                al_cdr(Ks),
                CandM,
                Edges,
                DefM,
                al_wrap((TotGain + Gain)),
                case al_truthy(OkAll) of true -> POk; false -> nil end
            )
    end.

% local
xa_air_r1_lh_build_rmaps(Ks, CandM, Vt, Taken, Rmap, Pmap) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(Rmap, Pmap);
        false ->
            Pi = al_car(Ks),
            Pnm = maps:get(Pi, CandM, nil),
            Rnm = xa_air_opt_loop_fresh_blk((Pnm ++ "_raw"), "", Pi, Vt, Taken),
            xa_air_r1_lh_build_rmaps(
                al_cdr(Ks),
                CandM,
                Vt,
                al_put(Taken, Rnm, true),
                al_put(Rmap, Pi, Rnm),
                al_put(Pmap, Pnm, Rnm)
            )
    end.

% local
% -spec xa_air_r1_lh_scan(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r1_lh_scan(Blocks, B, Nb, InM, DefM, Vt) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            Ps = xa_air_blk_params(Blk),
            Es = maps:get(B, InM, nil),
            case ((B =:= 0) orelse
                (Ps =:= nil orelse Ps =:= []) orelse
                (Es =:= nil orelse Es =:= []) orelse
                (Es =:= sw) orelse
                (not al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "loop-header")))) of
                true -> xa_air_r1_lh_scan(Blocks, al_wrap((B + 1)), Nb, InM, DefM, Vt);
                false ->
                    Hnm = xa_air_blk_name(Blk),
                    C0 = xa_air_r1_lh_fix_slots(Ps, 0, Vt, #{}),
                    Cm = xa_air_r1_lh_close(Blocks, Nb, Hnm, C0, al_wrap((al_len(C0) + 1))),
                    case ((al_len(Cm) > 0) andalso
                        al_truthy(xa_air_r1_lh_group_prof(Blocks, Nb, Hnm, maps:keys(Cm), Cm, Es, DefM, 0, true))) of
                        true ->
                            Rm = xa_air_r1_lh_build_rmaps(maps:keys(Cm), Cm, Vt, #{}, #{}, #{}),
                            [B, Hnm, al_car(Rm), al_cdr(Rm)];
                        false -> xa_air_r1_lh_scan(Blocks, al_wrap((B + 1)), Nb, InM, DefM, Vt)
                    end
            end
    end.

% local
% -spec xa_air_r1_lh_loop(any(), integer()) -> any().
xa_air_r1_lh_loop(Fn, Rounds) ->
    case (Rounds =< 0) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            Blkidx = xa_air_fn_blkidx(Fn),
            Vt = xa_air_fn_valtbl(Fn),
            InM = xa_air_r1_collect_in(Blocks, 0, Nb, Blkidx, #{}),
            DefM = xa_air_r1_defm_blks(Blocks, 0, Nb, #{}),
            Hit = xa_air_r1_lh_scan(Blocks, 1, Nb, InM, DefM, Vt),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> Fn;
                false ->
                    Nfn = xa_air_opt_rebuild_fn(
                        Fn,
                        xa_air_r1_lh_apply_g(
                            Blocks,
                            0,
                            Nb,
                            al_nth(0, Hit),
                            al_nth(1, Hit),
                            al_nth(2, Hit),
                            al_nth(3, Hit),
                            DefM,
                            Vt,
                            #{},
                            Blkidx,
                            #{},
                            Nb,
                            nil,
                            nil
                        )
                    ),
                    xa_air_r1_lh_loop(Nfn, al_wrap((Rounds - 1)))
            end
    end.

%% Public entry: Unbox profitable `loop-header` `(p val (fix))` param groups into raw `i64` (`l.val.bits p -> l.shl p_raw 3`).
xa_air_opt_r1_unbox_lh_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false -> xa_air_r1_lh_loop(Fn, 4)
    end.

%% === R1-E: LCA-dominator pure non-val-arg branch sinking (`xa-air-opt-r1-sink-br-fn`, sinks `l.shl/add/sub/and/fix.word` to use LCA) ===
% local
% -spec xa_air_r1_lca2(integer(), integer(), any(), integer()) -> integer().
xa_air_r1_lca2(A, B, Idom, Nb) ->
    case (A =:= B) of
        true -> A;
        false -> case al_truthy(xa_air_r1_dom_p(A, B, Idom, Nb)) of
            true -> A;
            false -> case al_truthy(xa_air_r1_dom_p(B, A, Idom, Nb)) of
                true -> B;
                false -> case (A =< 0) of
                    true -> 0;
                    false -> P = maps:get(A, Idom, nil),
                    case ((P =:= nil orelse P =:= []) orelse (P =:= A)) of
                        true -> 0;
                        false -> xa_air_r1_lca2(P, B, Idom, Nb)
                    end
                end
            end
        end
    end.

%% True when no block strictly below `top` up to and including `cur` carries `loop-header`.
% local
% -spec xa_air_r1_no_lh_path_p(integer(), integer(), any(), any(), integer()) -> any().
xa_air_r1_no_lh_path_p(Cur, Top, Idom, LhM, Fuel) ->
    case (Cur =:= Top) of
        true -> true;
        false -> case ((Fuel =< 0) orelse (Cur =< 0) orelse maps:is_key(Cur, LhM)) of
            true -> nil;
            false -> P = maps:get(Cur, Idom, nil),
            case ((P =:= nil orelse P =:= []) orelse (P =:= Cur)) of
                true -> nil;
                false -> xa_air_r1_no_lh_path_p(P, Top, Idom, LhM, al_wrap((Fuel - 1)))
            end
        end
    end.

% local
% -spec xa_air_r1_lca_mark(any(), integer(), any(), any(), integer()) -> any().
xa_air_r1_lca_mark(V, B, Lm, Idom, Nb) ->
    Cur = maps:get(V, Lm, nil),
    al_put(Lm, V, case (Cur =:= nil orelse Cur =:= []) of
    true -> B;
    false -> xa_air_r1_lca2(Cur, B, Idom, Nb)
end).

% local
% -spec xa_air_r1_lca_bargs(any(), integer(), any(), any(), integer()) -> any().
xa_air_r1_lca_bargs(As, B, Lm, Idom, Nb) ->
    case (As =:= nil orelse As =:= []) of
        true -> Lm;
        false ->
            A = al_car(As),
            xa_air_r1_lca_bargs(
                al_cdr(As),
                B,
                case (xa_air_v_op_tag(A) =:= var) of
                    true -> xa_air_r1_lca_mark(xa_air_v_op_arg1(A), B, Lm, Idom, Nb);
                    false -> Lm
                end,
                Idom,
                Nb
            )
    end.

% local
% -spec xa_air_r1_lca_ops(any(), integer(), any(), any(), integer()) -> any().
xa_air_r1_lca_ops(As, B, Lm, Idom, Nb) ->
    case (As =:= nil orelse As =:= []) of
        true -> Lm;
        false ->
            A = al_car(As),
            Tg = xa_air_v_op_tag(A),
            case (Tg =:= var) of
                true -> xa_air_r1_lca_ops(al_cdr(As), B, xa_air_r1_lca_mark(xa_air_v_op_arg1(A), B, Lm, Idom, Nb), Idom, Nb);
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_r1_lca_ops(
                        al_cdr(As),
                        B,
                        xa_air_r1_lca_bargs(xa_air_v_op_arg2(A), B, Lm, Idom, Nb),
                        Idom,
                        Nb
                    );
                    false -> case (Tg =:= 'sw-arm') of
                        true -> Br = xa_air_v_op_arg2(A),
                        xa_air_r1_lca_ops(
                            al_cdr(As),
                            B,
                            case (xa_air_v_op_tag(Br) =:= 'blk-ref') of
                                true -> xa_air_r1_lca_bargs(xa_air_v_op_arg2(Br), B, Lm, Idom, Nb);
                                false -> Lm
                            end,
                            Idom,
                            Nb
                        );
                        false -> xa_air_r1_lca_ops(al_cdr(As), B, Lm, Idom, Nb)
                    end
                end
            end
    end.

% local
% -spec xa_air_r1_lca_insts(list(), integer(), integer(), integer(), any(), any(), integer()) -> any().
xa_air_r1_lca_insts(Insts, I, N, B, Lm, Idom, Nb) ->
    case (I >= N) of
        true -> Lm;
        false ->
            xa_air_r1_lca_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                xa_air_r1_lca_ops(xa_air_inst_args(al_at(Insts, I)), B, Lm, Idom, Nb),
                Idom,
                Nb
            )
    end.

% local
% -spec xa_air_r1_lca_blks(list(), integer(), integer(), any(), any()) -> any().
xa_air_r1_lca_blks(Blocks, B, Nb, Lm, Idom) ->
    case (B >= Nb) of
        true -> Lm;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Lm1 = xa_air_r1_lca_insts(Insts, 0, al_len(Insts), B, Lm, Idom, Nb),
            Lm2 = case (Tm =:= nil orelse Tm =:= []) of
                true -> Lm1;
                false -> xa_air_r1_lca_ops(xa_air_term_args(Tm), B, Lm1, Idom, Nb)
            end,
            xa_air_r1_lca_blks(Blocks, al_wrap((B + 1)), Nb, Lm2, Idom)
    end.

% local
% -spec xa_air_r1_lh_set(list(), integer(), integer(), any()) -> any().
xa_air_r1_lh_set(Blocks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            IsLh = xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_at(Blocks, B)), "loop-header"),
            xa_air_r1_lh_set(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                case al_truthy(IsLh) of
                    true -> al_put(M, B, true);
                    false -> M
                end
            )
    end.

%% True when an inst in `tb` (`insts[i..n)`) reads `dset` and is itself a sink candidate with use LCA outside `tb`.
% local
% -spec xa_air_r1_sbr_user_moves_p(list(), integer(), integer(), integer(), any(), any(), any()) -> any().
xa_air_r1_sbr_user_moves_p(Insts, I, N, Tb, Dset, Lm, Vt) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            L = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> maps:get(xa_air_v_dst_name(al_car(Ds)), Lm, nil);
                false -> nil
            end,
            case ((not (L =:= nil orelse L =:= [])) andalso
                (not (L =:= Tb)) andalso
                al_truthy(xa_air_sbb_ops_uses_any_p(As, Dset)) andalso
                al_truthy(xa_air_r1_pure_sink_op_p(al_str(xa_air_inst_op(Ins)))) andalso
                al_truthy(xa_air_r1_no_val_args_p(As, Vt))) of
                true -> true;
                false -> xa_air_r1_sbr_user_moves_p(Insts, al_wrap((I + 1)), N, Tb, Dset, Lm, Vt)
            end
    end.

%% Also allow cloning `(l.shl x (i 3))` out of loop-header `B` when used solely in 2 strictly-dominated non-header blocks.
% local
% -spec xa_air_r1_sbr_scan(list(), list(), integer(), integer(), any(), any(), any(), any(), any(), any(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r1_sbr_scan(Blocks, Insts, I, B, Lm, Um, Idom, LhM, Vt, RawM, Nb, Taken, SinkM, CsubM, SunkFrom, Kept, Chg) ->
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
            Lca = case (Dn =:= nil orelse Dn =:= []) of
                true -> nil;
                false -> maps:get(Dn, Lm, nil)
            end,
            Can = case (not (Dn =:= nil orelse Dn =:= [])) of
                true ->
                    case (not maps:is_key(B, CsubM)) of
                        true ->
                            case al_truthy(xa_air_r1_pure_sink_op_p(Op)) of
                                true ->
                                    case al_truthy(xa_air_r1_no_val_args_p(xa_air_inst_args(Ins), Vt)) of
                                        true ->
                                            (not al_truthy(xa_air_r3sd_ops_in_p(xa_air_inst_args(Ins), RawM)));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            case (al_truthy(Can) andalso
                (not (Lca =:= nil orelse Lca =:= [])) andalso
                (not (Lca =:= B)) andalso
                (not maps:is_key(Lca, CsubM)) andalso
                al_truthy(xa_air_r1_dom_p(B, Lca, Idom, Nb)) andalso
                al_truthy(xa_air_r1_no_lh_path_p(Lca, B, Idom, LhM, Nb)) andalso
                (not al_truthy(xa_air_r1_blk_pinned_uses_p(Blocks, Lca, Dn)))) of
                true -> xa_air_r1_sbr_scan(
                    Blocks,
                    Insts,
                    al_wrap((I - 1)),
                    B,
                    Lm,
                    Um,
                    Idom,
                    LhM,
                    Vt,
                    RawM,
                    Nb,
                    Taken,
                    al_put(SinkM, Lca, al_cons(Ins, maps:get(Lca, SinkM, nil))),
                    CsubM,
                    SunkFrom,
                    Kept,
                    true
                );
                false -> case (al_truthy(Can) andalso
                    maps:is_key(B, LhM) andalso
                    (Op =:= "l.shl") andalso
                    al_truthy(begin
                        Us = maps:get(Dn, Um, nil),
                        case (is_list(Us) andalso Us =/= []) of
                            true ->
                                case (not (Us =:= many)) of
                                    true ->
                                        case al_pairp(al_cdr(Us)) of
                                            true ->
                                                case al_null(al_cdr(al_cdr(Us))) of
                                                    true ->
                                                        case (not (al_car(Us) =:= B)) of
                                                            true ->
                                                                case (not (al_car(al_cdr(Us)) =:= B)) of
                                                                    true ->
                                                                        case (not maps:is_key(al_car(Us), SunkFrom)) of
                                                                            true ->
                                                                                case (not maps:is_key(al_car(al_cdr(Us)), SunkFrom)) of
                                                                                    true ->
                                                                                        case (not maps:is_key(al_car(Us), SinkM)) of
                                                                                            true ->
                                                                                                case (not maps:is_key(al_car(al_cdr(Us)), SinkM)) of
                                                                                                    true ->
                                                                                                        case (not maps:is_key(al_car(Us), CsubM)) of
                                                                                                            true ->
                                                                                                                case (not maps:is_key(al_car(al_cdr(Us)), CsubM)) of
                                                                                                                    true ->
                                                                                                                        case al_truthy(xa_air_r1_dom_p(B, al_car(Us), Idom, Nb)) of
                                                                                                                            true ->
                                                                                                                                case al_truthy(xa_air_r1_dom_p(B, al_car(al_cdr(Us)), Idom, Nb)) of
                                                                                                                                    true ->
                                                                                                                                        case al_truthy(xa_air_r1_no_lh_path_p(al_car(Us), B, Idom, LhM, Nb)) of
                                                                                                                                            true ->
                                                                                                                                                case al_truthy(xa_air_r1_no_lh_path_p(al_car(al_cdr(Us)), B, Idom, LhM, Nb)) of
                                                                                                                                                    true ->
                                                                                                                                                        case (not al_truthy(xa_air_r1_blk_pinned_uses_p(Blocks, al_car(Us), Dn))) of
                                                                                                                                                            true ->
                                                                                                                                                                case (not al_truthy(xa_air_r1_blk_pinned_uses_p(Blocks, al_car(al_cdr(Us)), Dn))) of
                                                                                                                                                                    true ->
                                                                                                                                                                        begin
                                                                                                                                                                            Ti = xa_air_blk_insts(al_at(Blocks, al_car(al_cdr(Us)))),
                                                                                                                                                                            (not al_truthy(xa_air_r1_sbr_user_moves_p(Ti, 0, al_len(Ti), al_car(al_cdr(Us)), al_put(#{}, Dn, true), Lm, Vt)))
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
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end
                    end)) of
                    true -> Us_1 = maps:get(Dn, Um, nil),
                    T0 = al_car(Us_1),
                    T1 = al_car(al_cdr(Us_1)),
                    Dn2 = xa_air_opt_loop_fresh_blk(("_r1h_" ++ Dn ++ "_"), "", T1, Vt, Taken),
                    Ins2 = xa_air_mk_inst(
                        [[Dn2, xa_air_v_dst_type(al_car(Ds))]],
                        Op,
                        xa_air_inst_args(Ins),
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    ),
                    Sm1 = al_put(SinkM, T0, al_cons(Ins, maps:get(T0, SinkM, nil))),
                    Sm2 = al_put(Sm1, T1, al_cons(Ins2, maps:get(T1, Sm1, nil))),
                    Cs1 = al_put(CsubM, T1, al_put(case maps:is_key(T1, CsubM) of
    true -> maps:get(T1, CsubM, nil);
    false -> #{}
end, Dn, [var, Dn2])),
                    xa_air_r1_sbr_scan(
                        Blocks,
                        Insts,
                        al_wrap((I - 1)),
                        B,
                        Lm,
                        Um,
                        Idom,
                        LhM,
                        Vt,
                        RawM,
                        Nb,
                        al_put(Taken, Dn2, true),
                        Sm2,
                        Cs1,
                        SunkFrom,
                        Kept,
                        true
                    );
                    false -> xa_air_r1_sbr_scan(
                        Blocks,
                        Insts,
                        al_wrap((I - 1)),
                        B,
                        Lm,
                        Um,
                        Idom,
                        LhM,
                        Vt,
                        RawM,
                        Nb,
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
% -spec xa_air_r1_sbr_blks(list(), any(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r1_sbr_blks(Blocks, Rrpo, Nb, Lm, Um, Idom, LhM, Vt, RawM, Taken, SinkM, CsubM, SunkFrom, Edits, Chg) ->
    case (Rrpo =:= nil orelse Rrpo =:= []) of
        true -> [Edits, SinkM, CsubM, Chg];
        false ->
            B = al_car(Rrpo),
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            R = xa_air_r1_sbr_scan(
                Blocks,
                Insts,
                al_wrap((al_len(Insts) - 1)),
                B,
                Lm,
                Um,
                Idom,
                LhM,
                Vt,
                RawM,
                Nb,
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
            xa_air_r1_sbr_blks(
                Blocks,
                al_cdr(Rrpo),
                Nb,
                Lm,
                Um,
                Idom,
                LhM,
                Vt,
                RawM,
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
    end.

% local
xa_air_opt_r1_sink_br_once(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Blkidx = xa_air_fn_blkidx(Fn),
    Vt = xa_air_fn_valtbl(Fn),
    case (Nb < 3) of
        true -> Fn;
        false ->
            Pri = xa_air_opt_blks_pri(Blocks, Blkidx),
            Rpo = al_nth(1, Pri),
            Idom = al_nth(2, Pri),
            case (not (xa_list_len(Rpo) =:= Nb)) of
                true -> Fn;
                false ->
                    LhM = xa_air_r1_lh_set(Blocks, 0, Nb, #{}),
                    Lm = xa_air_r1_lca_blks(Blocks, 0, Nb, #{}, Idom),
                    Um = xa_air_r1_uses_blks(Blocks, 0, Nb, #{}),
                    RawM = xa_air_r3sd_raw_blks(Rpo, Blocks, Vt, #{}),
                    R = xa_air_r1_sbr_blks(
                        Blocks,
                        lists:reverse(Rpo),
                        Nb,
                        Lm,
                        Um,
                        Idom,
                        LhM,
                        Vt,
                        RawM,
                        #{},
                        #{},
                        #{},
                        #{},
                        #{},
                        nil
                    ),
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

%% === R1-F: Exact `l.ult`-guarded `(l.sar (l.add (l.shl x 3) (i 8*K)) 3) -> (l.add x (i K))` for `sw(x)<=61, 1<=K<=16, lim<2^56` ===
%% True when `v` is proven in `[0, 2^56)` (directly in `len-m` or saturating `l.select (l.uge ln rhs) (l.sub ln rhs) 0`).
% local
xa_air_r1_lim56_p(V, LenM, DefM) ->
    case maps:is_key(V, LenM) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                Ins = maps:get(V, DefM, nil),
                case ((Ins =:= nil orelse Ins =:= []) orelse (not (al_str(xa_air_inst_op(Ins)) =:= "l.select"))) of
                    true -> nil;
                    false ->
                        As = xa_air_inst_args(Ins),
                        case (xa_list_len(As) =:= 3) of
                            true ->
                                case (xa_air_v_op_tag(al_nth(0, As)) =:= var) of
                                    true ->
                                        case (xa_air_v_op_tag(al_nth(1, As)) =:= var) of
                                            true ->
                                                case (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i') of
                                                    true ->
                                                        case (xa_air_v_op_arg1(al_nth(2, As)) =:= 0) of
                                                            true ->
                                                                begin
                                                                    Ci = maps:get(xa_air_v_op_arg1(al_nth(0, As)), DefM, nil),
                                                                    Si = maps:get(xa_air_v_op_arg1(al_nth(1, As)), DefM, nil),
                                                                    case (not (Ci =:= nil orelse Ci =:= [])) of
                                                                        true ->
                                                                            case (al_str(xa_air_inst_op(Ci)) =:= "l.uge") of
                                                                                true ->
                                                                                    case (not (Si =:= nil orelse Si =:= [])) of
                                                                                        true ->
                                                                                            case (al_str(xa_air_inst_op(Si)) =:= "l.sub") of
                                                                                                true ->
                                                                                                    begin
                                                                                                        Cas = xa_air_inst_args(Ci),
                                                                                                        Sas = xa_air_inst_args(Si),
                                                                                                        ((xa_list_len(Cas) =:= 2) andalso
                                                                                                            (xa_list_len(Sas) =:= 2) andalso
                                                                                                            (xa_air_v_op_tag(al_nth(0, Sas)) =:= var) andalso
                                                                                                            maps:is_key(xa_air_v_op_arg1(al_nth(0, Sas)), LenM) andalso
                                                                                                            (al_nth(0, Cas) =:= al_nth(0, Sas)) andalso
                                                                                                            (al_nth(1, Cas) =:= al_nth(1, Sas)))
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end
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
                        end
                end
            end
    end.

%% True when `b` only uses `dn` safely (dominated by `safe-m` or only in `l.ult dn lim56` / wrap-len check + true-arm pass).
% local
% -spec xa_air_r1_ua_blk_ok_p(list(), integer(), list(), integer(), any(), any(), any(), any()) -> any().
xa_air_r1_ua_blk_ok_p(Blocks, Nb, Blk, B, Dn, SafeM, LenM, DefM) ->
    case maps:is_key(B, SafeM) of
        true -> true;
        false ->
            Insts = xa_air_blk_insts(Blk),
            N = al_len(Insts),
            Tm = xa_air_blk_term(Blk),
            OkI = xa_air_r1_ua_insts_ok_p(Blocks, Nb, B, Insts, 0, N, Tm, Dn, LenM, DefM),
            case (not al_truthy(OkI)) of
                true -> nil;
                false -> case ((Tm =:= nil orelse Tm =:= []) orelse
                    (not al_truthy(xa_air_sbb_ops_uses_any_p(xa_air_term_args(Tm), al_put(#{}, Dn, true))))) of
                    true -> true;
                    false -> Tas = xa_air_term_args(Tm),
                    case (al_str(xa_air_term_op(Tm)) =:= "br") of
                        true ->
                            case (xa_list_len(Tas) =:= 3) of
                                true ->
                                    case (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) of
                                        true ->
                                            case al_truthy(begin
                                                Ci = maps:get(xa_air_v_op_arg1(al_nth(0, Tas)), DefM, nil),
                                                case (not (Ci =:= nil orelse Ci =:= [])) of
                                                    true ->
                                                        case (al_str(xa_air_inst_op(Ci)) =:= "l.ult") of
                                                            true ->
                                                                case (xa_list_len(xa_air_inst_args(Ci)) =:= 2) of
                                                                    true ->
                                                                        case (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(Ci))) =:= var) of
                                                                            true ->
                                                                                case (xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(Ci))) =:= Dn) of
                                                                                    true ->
                                                                                        case (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Ci))) =:= var) of
                                                                                            true ->
                                                                                                xa_air_r1_lim56_p(xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Ci))), LenM, DefM);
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
                                                end
                                            end) of
                                                true ->
                                                    (not al_truthy(xa_air_sbb_ops_uses_any_p([al_nth(2, Tas)], al_put(#{}, Dn, true))));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
                end
            end
    end.

% local
% -spec xa_air_r1_ua_insts_ok_p(list(), integer(), integer(), list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r1_ua_insts_ok_p(Blocks, Nb, B, Insts, I, N, Tm, Dn, LenM, DefM) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            As = xa_air_inst_args(Ins),
            case (not al_truthy(xa_air_sbb_ops_uses_any_p(As, al_put(#{}, Dn, true)))) of
                true -> xa_air_r1_ua_insts_ok_p(Blocks, Nb, B, Insts, al_wrap((I + 1)), N, Tm, Dn, LenM, DefM);
                false ->
                    Op = al_str(xa_air_inst_op(Ins)),
                    Ds = xa_air_inst_dsts(Ins),
                    case ((Op =:= "l.ult") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, As)) =:= Dn) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                        al_truthy(xa_air_r1_lim56_p(xa_air_v_op_arg1(al_nth(1, As)), LenM, DefM))) of
                        true -> xa_air_r1_ua_insts_ok_p(Blocks, Nb, B, Insts, al_wrap((I + 1)), N, Tm, Dn, LenM, DefM);
                        false -> case ((I =:= 0) andalso
                            (N =:= 2) andalso
                            (not (Tm =:= nil orelse Tm =:= [])) andalso
                            (al_str(xa_air_term_op(Tm)) =:= "br") andalso
                            (Op =:= "l.add") andalso
                            (is_list(Ds) andalso Ds =/= []) andalso
                            al_null(al_cdr(Ds)) andalso
                            (xa_list_len(As) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                            (xa_air_v_op_arg1(al_nth(0, As)) =:= Dn) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                            maps:is_key(xa_air_v_op_arg1(al_nth(1, As)), LenM) andalso
                            al_truthy(begin
                                Ad = xa_air_v_dst_name(al_car(Ds)),
                                Ln = xa_air_v_op_arg1(al_nth(1, As)),
                                Nx = al_at(Insts, 1),
                                Nds = xa_air_inst_dsts(Nx),
                                Nas = xa_air_inst_args(Nx),
                                Tas = xa_air_term_args(Tm),
                                case (al_str(xa_air_inst_op(Nx)) =:= "l.ult") of
                                    true ->
                                        case (is_list(Nds) andalso Nds =/= []) of
                                            true ->
                                                case al_null(al_cdr(Nds)) of
                                                    true ->
                                                        case (xa_list_len(Nas) =:= 2) of
                                                            true ->
                                                                case (xa_air_v_op_tag(al_nth(0, Nas)) =:= var) of
                                                                    true ->
                                                                        case (xa_air_v_op_arg1(al_nth(0, Nas)) =:= Ad) of
                                                                            true ->
                                                                                case (xa_air_v_op_tag(al_nth(1, Nas)) =:= var) of
                                                                                    true ->
                                                                                        case (xa_air_v_op_arg1(al_nth(1, Nas)) =:= Ln) of
                                                                                            true ->
                                                                                                case (xa_list_len(Tas) =:= 3) of
                                                                                                    true ->
                                                                                                        case (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) of
                                                                                                            true ->
                                                                                                                case (xa_air_v_op_arg1(al_nth(0, Tas)) =:= xa_air_v_dst_name(al_car(Nds))) of
                                                                                                                    true ->
                                                                                                                        case (not al_truthy(xa_air_sbb_ops_uses_any_p([al_nth(2, Tas)], al_put(#{}, Ad, true)))) of
                                                                                                                            true ->
                                                                                                                                xa_air_sbb_no_escape_p(Blocks, 0, Nb, al_put(#{}, B, true), al_put(#{}, Ad, true));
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
                                                                end;
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end
                            end)) of
                            true -> xa_air_r1_ua_insts_ok_p(Blocks, Nb, B, Insts, al_wrap((I + 1)), N, Tm, Dn, LenM, DefM);
                            false -> nil
                        end
                    end
            end
    end.

%% Mark all blocks strictly dominated by a single-pred true-arm of `(br (l.ult dn lim56) T F)`.
% local
% -spec xa_air_r1_ua_safe_blks(list(), integer(), integer(), integer(), any(), any()) -> any().
xa_air_r1_ua_safe_blks(Blocks, B, Nb, Tb, Idom, Sm) ->
    case (B >= Nb) of
        true -> Sm;
        false ->
            xa_air_r1_ua_safe_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Tb,
                Idom,
                case al_truthy(xa_air_r1_dom_p(Tb, B, Idom, Nb)) of
                    true -> al_put(Sm, B, true);
                    false -> Sm
                end
            )
    end.

% local
% -spec xa_air_r1_ua_all_ok_p(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r1_ua_all_ok_p(Blocks, B, Nb, Dn, SafeM, LenM, DefM) ->
    case (B >= Nb) of
        true -> true;
        false -> case (not al_truthy(xa_air_r1_ua_blk_ok_p(Blocks, Nb, al_at(Blocks, B), B, Dn, SafeM, LenM, DefM))) of
            true -> nil;
            false -> xa_air_r1_ua_all_ok_p(Blocks, al_wrap((B + 1)), Nb, Dn, SafeM, LenM, DefM)
        end
    end.

%% Scan `b` for `dn = (l.sar (l.add (l.shl x 3) (i 8*K)) 3)` with `sw(x)<=61, 1<=K<=16` ending in `(br (l.ult dn lim56) T F)`.
% local
% -spec xa_air_r1_ua_rw_blk(list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r1_ua_rw_blk(Blocks, B, Nb, Blkidx, PredCnt, Idom, LenM, DefM, SwM) ->
    Blk = al_at(Blocks, B),
    Insts = xa_air_blk_insts(Blk),
    N = al_len(Insts),
    Tm = xa_air_blk_term(Blk),
    case ((N < 2) orelse
        (Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br"))) of
        true -> nil;
        false ->
            Last = al_at(Insts, al_wrap((N - 1))),
            Ld = xa_air_inst_dsts(Last),
            La = xa_air_inst_args(Last),
            Tas = xa_air_term_args(Tm),
            OkT = case (al_str(xa_air_inst_op(Last)) =:= "l.ult") of
                true ->
                    case (is_list(Ld) andalso Ld =/= []) of
                        true ->
                            case al_null(al_cdr(Ld)) of
                                true ->
                                    case (xa_list_len(La) =:= 2) of
                                        true ->
                                            case (xa_air_v_op_tag(al_nth(0, La)) =:= var) of
                                                true ->
                                                    case (xa_air_v_op_tag(al_nth(1, La)) =:= var) of
                                                        true ->
                                                            case al_truthy(xa_air_r1_lim56_p(xa_air_v_op_arg1(al_nth(1, La)), LenM, DefM)) of
                                                                true ->
                                                                    ((xa_list_len(Tas) =:= 3) andalso
                                                                        (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                                                                        (xa_air_v_op_arg1(al_nth(0, Tas)) =:= xa_air_v_dst_name(al_car(Ld))) andalso
                                                                        (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref'));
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
            case (not al_truthy(OkT)) of
                true -> nil;
                false ->
                    Dn = xa_air_v_op_arg1(al_nth(0, La)),
                    Si = maps:get(Dn, DefM, nil),
                    Sas = case ((not (Si =:= nil orelse Si =:= [])) andalso (al_str(xa_air_inst_op(Si)) =:= "l.sar")) of
                        true -> xa_air_inst_args(Si);
                        false -> nil
                    end,
                    Ai = case ((xa_list_len(Sas) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, Sas)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, Sas)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, Sas)) =:= 3)) of
                        true -> maps:get(xa_air_v_op_arg1(al_nth(0, Sas)), DefM, nil);
                        false -> nil
                    end,
                    Aas = case ((not (Ai =:= nil orelse Ai =:= [])) andalso (al_str(xa_air_inst_op(Ai)) =:= "l.add")) of
                        true -> xa_air_inst_args(Ai);
                        false -> nil
                    end,
                    K8 = case ((xa_list_len(Aas) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, Aas)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, Aas)) =:= 'imm-i') andalso
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, Aas))))) of
                        true -> xa_air_v_op_arg1(al_nth(1, Aas));
                        false -> -1
                    end,
                    X = case ((K8 >= 8) andalso (K8 =< 128) andalso ((K8 band 7) =:= 0)) of
                        true -> xa_air_r1_shl3_var(al_nth(0, Aas), DefM, SwM);
                        false -> nil
                    end,
                    case (X =:= nil orelse X =:= []) of
                        true -> nil;
                        false ->
                            Tid = maps:get(xa_air_v_op_arg1(al_nth(1, Tas)), Blkidx, nil),
                            Sm = case ((not (Tid =:= nil orelse Tid =:= [])) andalso (maps:get(Tid, PredCnt, nil) =:= 1)) of
                                true -> xa_air_r1_ua_safe_blks(Blocks, 0, Nb, Tid, Idom, #{});
                                false -> #{}
                            end,
                            case (not al_truthy(xa_air_r1_ua_all_ok_p(Blocks, 0, Nb, Dn, Sm, LenM, DefM))) of
                                true -> nil;
                                false ->
                                    Nins = xa_air_mk_inst(
                                        xa_air_inst_dsts(Si),
                                        "l.add",
                                        [[var, X], ['imm-i', (K8 bsr 3)]],
                                        xa_air_inst_facts(Si),
                                        xa_air_inst_src(Si),
                                        xa_air_inst_attrs(Si)
                                    ),
                                    Ni = xa_air_r1_ua_rep_insts(Insts, 0, N, Dn, Nins, nil, nil),
                                    case (not al_truthy(al_cdr(Ni))) of
                                        true -> nil;
                                        false ->
                                            xa_air_mk_blk(
                                                B,
                                                xa_air_blk_name(Blk),
                                                xa_air_blk_params(Blk),
                                                al_car(Ni),
                                                Tm,
                                                xa_air_blk_attrs(Blk)
                                            )
                                    end
                            end
                    end
            end
    end.

% local
% -spec xa_air_r1_ua_rep_insts(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_r1_ua_rep_insts(Insts, I, N, Dn, Nins, Acc, Hitp) ->
    case (I >= N) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), Hitp);
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            Hit = ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_air_v_dst_name(al_car(Ds)) =:= Dn)),
            xa_air_r1_ua_rep_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Dn,
                Nins,
                al_cons(case al_truthy(Hit) of
                    true -> Nins;
                    false -> Ins
                end, Acc),
                case Hitp of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Hit end
            )
    end.

% local
% -spec xa_air_r1_ua_scan(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r1_ua_scan(Blocks, B, Nb, Blkidx, PredCnt, Idom, LenM, DefM, SwM, Edits, Chg) ->
    case (B >= Nb) of
        true -> al_cons(Edits, Chg);
        false ->
            Nb1 = xa_air_r1_ua_rw_blk(Blocks, B, Nb, Blkidx, PredCnt, Idom, LenM, DefM, SwM),
            case (Nb1 =:= nil orelse Nb1 =:= []) of
                true -> xa_air_r1_ua_scan(Blocks, al_wrap((B + 1)), Nb, Blkidx, PredCnt, Idom, LenM, DefM, SwM, Edits, Chg);
                false ->
                    xa_air_r1_ua_scan(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Blkidx,
                        PredCnt,
                        Idom,
                        LenM,
                        DefM,
                        SwM,
                        al_put(Edits, B, Nb1),
                        true
                    )
            end
    end.

%% Public entry R1-F: Exact `l.ult`-guarded `(l.sar (l.add (l.shl x 3) (i 8*K)) 3) -> (l.add x (i K))`.
xa_air_opt_r1_ult_add_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            Blkidx = xa_air_fn_blkidx(Fn),
            Vt = xa_air_fn_valtbl(Fn),
            LenM = xa_air_bp_objlen_def_blk(Blocks, 0, Nb, Vt, #{}),
            case ((Nb < 2) orelse (al_len(LenM) =:= 0)) of
                true -> Fn;
                false ->
                    Pri = xa_air_opt_blks_pri(Blocks, Blkidx),
                    Idom = al_nth(2, Pri),
                    DefM = xa_air_r1_defm_blks(Blocks, 0, Nb, #{}),
                    InM = xa_air_r1_collect_in(Blocks, 0, Nb, Blkidx, #{}),
                    P1 = xa_air_r1_prop_blks(Blocks, 0, Nb, #{}, #{}, Vt),
                    Sw1 = xa_air_r1_prop_bparams(Blocks, 0, Nb, InM, al_car(P1)),
                    P2 = xa_air_r1_prop_blks(Blocks, 0, Nb, Sw1, al_cdr(P1), Vt),
                    Sw2 = xa_air_r1_prop_bparams(Blocks, 0, Nb, InM, al_car(P2)),
                    PredCnt = xa_air_opt_l_dp_pred_counts(Blocks, 0, Nb, Blkidx, #{}),
                    R = xa_air_r1_ua_scan(Blocks, 0, Nb, Blkidx, PredCnt, Idom, LenM, DefM, Sw2, #{}, nil),
                    case (not al_truthy(al_cdr(R))) of
                        true -> Fn;
                        false -> xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, xa_air_opt_h_merge_blks(Blocks, 0, Nb, al_car(R), nil)))
                    end
            end
    end.

%% Public entry R1-E: Sink pure non-val-arg instructions to lowest-common-dominator across non-loop branches (2 rounds).
xa_air_opt_r1_sink_br_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            F1 = xa_air_opt_r1_sink_br_once(Fn),
            case (F1 =:= Fn) of
                true -> Fn;
                false -> xa_air_opt_r1_sink_br_once(F1)
            end
    end.

%% === R1-G: Multi-use untagged-mirror rewrite (`xa-air-opt-r1-untag-use-fn`, rewrites dominated `l.and/xor v 8*M` to `s=sar v 3`) ===
% local
% -spec xa_air_r1_ut_ok_insts(list(), integer(), integer(), any(), any(), integer(), integer(), any(), integer()) -> any().
xa_air_r1_ut_ok_insts(Insts, I, N, V, S, B, Db, Idom, Nb) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            As = xa_air_inst_args(Ins),
            case (not al_truthy(xa_air_sbb_ops_uses_any_p(As, al_put(#{}, V, true)))) of
                true -> xa_air_r1_ut_ok_insts(Insts, al_wrap((I + 1)), N, V, S, B, Db, Idom, Nb);
                false ->
                    Ds = xa_air_inst_dsts(Ins),
                    Op = al_str(xa_air_inst_op(Ins)),
                    case ((is_list(Ds) andalso Ds =/= []) andalso
                        al_null(al_cdr(Ds)) andalso
                        (xa_air_v_dst_name(al_car(Ds)) =:= S)) of
                        true -> xa_air_r1_ut_ok_insts(Insts, al_wrap((I + 1)), N, V, S, B, Db, Idom, Nb);
                        false -> case ((Op =:= "l.sar") andalso
                            (is_list(Ds) andalso Ds =/= []) andalso
                            al_null(al_cdr(Ds)) andalso
                            (xa_list_len(As) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                            (xa_air_v_op_arg1(al_nth(0, As)) =:= V) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                            (xa_air_v_op_arg1(al_nth(1, As)) =:= 3) andalso
                            (not (B =:= Db)) andalso
                            al_truthy(xa_air_r1_dom_p(Db, B, Idom, Nb))) of
                            true -> xa_air_r1_ut_ok_insts(Insts, al_wrap((I + 1)), N, V, S, B, Db, Idom, Nb);
                            false -> case (((Op =:= "l.and") orelse (Op =:= "l.xor")) andalso
                                (is_list(Ds) andalso Ds =/= []) andalso
                                al_null(al_cdr(Ds)) andalso
                                (xa_list_len(As) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(0, As)) =:= V) andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                                ((xa_air_v_op_arg1(al_nth(1, As)) band 7) =:= 0) andalso
                                (not (B =:= Db)) andalso
                                al_truthy(xa_air_r1_dom_p(Db, B, Idom, Nb))) of
                                true -> xa_air_r1_ut_ok_insts(Insts, al_wrap((I + 1)), N, V, S, B, Db, Idom, Nb);
                                false -> nil
                            end
                        end
                    end
            end
    end.

% local
% -spec xa_air_r1_ut_all_ok_p(list(), integer(), integer(), any(), any(), integer(), any()) -> any().
xa_air_r1_ut_all_ok_p(Blocks, B, Nb, V, S, Db, Idom) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            case (((not (Tm =:= nil orelse Tm =:= [])) andalso
                    al_truthy(xa_air_sbb_ops_uses_any_p(xa_air_term_args(Tm), al_put(#{}, V, true)))) orelse
                (not al_truthy(xa_air_r1_ut_ok_insts(Insts, 0, al_len(Insts), V, S, B, Db, Idom, Nb)))) of
                true -> nil;
                false -> xa_air_r1_ut_all_ok_p(Blocks, al_wrap((B + 1)), Nb, V, S, Db, Idom)
            end
    end.

%% Find first multi-use `(v, s, db)` where `v` is `l.add`/`l.sub` with `m8(v)`, `sw(v) <= 62`, `s = (l.sar v 3)` in `db`.
% local
% -spec xa_air_r1_ut_find_insts(list(), integer(), integer(), integer(), any(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r1_ut_find_insts(Insts, I, N, B, Blocks, Nb, DefM, SwM, M8M, Ucnt, Idom) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            case (not ((al_str(xa_air_inst_op(Ins)) =:= "l.sar") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 3))) of
                true -> xa_air_r1_ut_find_insts(Insts, al_wrap((I + 1)), N, B, Blocks, Nb, DefM, SwM, M8M, Ucnt, Idom);
                false ->
                    V = xa_air_v_op_arg1(al_nth(0, As)),
                    S = xa_air_v_dst_name(al_car(Ds)),
                    Vi = maps:get(V, DefM, nil),
                    Vop = case (Vi =:= nil orelse Vi =:= []) of
                        true -> "";
                        false -> al_str(xa_air_inst_op(Vi))
                    end,
                    Sw = maps:get(V, SwM, nil),
                    case (((Vop =:= "l.add") orelse (Vop =:= "l.sub")) andalso
                        maps:is_key(V, M8M) andalso
                        (not (Sw =:= nil orelse Sw =:= [])) andalso
                        (Sw =< 62) andalso
                        (maps:get(V, Ucnt, nil) =:= 2) andalso
                        al_truthy(xa_air_r1_ut_all_ok_p(Blocks, 0, Nb, V, S, B, Idom))) of
                        true -> [V, S, B];
                        false -> xa_air_r1_ut_find_insts(Insts, al_wrap((I + 1)), N, B, Blocks, Nb, DefM, SwM, M8M, Ucnt, Idom)
                    end
            end
    end.

% local
% -spec xa_air_r1_ut_find_blks(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r1_ut_find_blks(Blocks, B, Nb, DefM, SwM, M8M, Ucnt, Idom) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            Hit = xa_air_r1_ut_find_insts(Insts, 0, al_len(Insts), B, Blocks, Nb, DefM, SwM, M8M, Ucnt, Idom),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> Hit;
                false -> xa_air_r1_ut_find_blks(Blocks, al_wrap((B + 1)), Nb, DefM, SwM, M8M, Ucnt, Idom)
            end
    end.

% local
% -spec xa_air_r1_ut_rw_insts(list(), integer(), integer(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r1_ut_rw_insts(Insts, I, N, B, Db, V, S, Vt, Taken, SubM, Acc) ->
    case (I >= N) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), Taken, SubM];
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            Op = al_str(xa_air_inst_op(Ins)),
            case ((not (B =:= Db)) andalso
                (Op =:= "l.sar") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, As)) =:= V) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= 3)) of
                true -> xa_air_r1_ut_rw_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    B,
                    Db,
                    V,
                    S,
                    Vt,
                    Taken,
                    al_put(SubM, xa_air_v_dst_name(al_car(Ds)), [var, S]),
                    Acc
                );
                false -> case ((not (B =:= Db)) andalso
                    ((Op =:= "l.and") orelse (Op =:= "l.xor")) andalso
                    (is_list(Ds) andalso Ds =/= []) andalso
                    al_null(al_cdr(Ds)) andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                    (xa_air_v_op_arg1(al_nth(0, As)) =:= V) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                    ((xa_air_v_op_arg1(al_nth(1, As)) band 7) =:= 0)) of
                    true -> Tn = xa_air_opt_loop_fresh_blk(("_r1ut_" ++ al_str(B) ++ "_"), "", I, Vt, Taken),
                    I0 = xa_air_mk_inst(
                        [[Tn, "i64"]],
                        Op,
                        [[var, S], ['imm-i', (xa_air_v_op_arg1(al_nth(1, As)) bsr 3)]],
                        nil,
                        nil,
                        nil
                    ),
                    I1 = xa_air_mk_inst(
                        Ds,
                        "l.shl",
                        [[var, Tn], ['imm-i', 3]],
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    ),
                    xa_air_r1_ut_rw_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        B,
                        Db,
                        V,
                        S,
                        Vt,
                        al_put(Taken, Tn, true),
                        SubM,
                        [I1 | al_cons(I0, Acc)]
                    );
                    false -> xa_air_r1_ut_rw_insts(Insts, al_wrap((I + 1)), N, B, Db, V, S, Vt, Taken, SubM, al_cons(Ins, Acc))
                end
            end
    end.

% local
% -spec xa_air_r1_ut_rw_blks(list(), integer(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r1_ut_rw_blks(Blocks, B, Nb, Db, V, S, Vt, Taken, SubM, Acc) ->
    case (B >= Nb) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), SubM);
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            R = xa_air_r1_ut_rw_insts(Insts, 0, al_len(Insts), B, Db, V, S, Vt, Taken, SubM, nil),
            Nblk = xa_air_mk_blk(
                B,
                xa_air_blk_name(Blk),
                xa_air_blk_params(Blk),
                al_nth(0, R),
                xa_air_blk_term(Blk),
                xa_air_blk_attrs(Blk)
            ),
            xa_air_r1_ut_rw_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Db,
                V,
                S,
                Vt,
                al_nth(1, R),
                al_nth(2, R),
                al_cons(Nblk, Acc)
            )
    end.

% local
% -spec xa_air_r1_ut_loop(any(), integer()) -> any().
xa_air_r1_ut_loop(Fn, Rounds) ->
    case (Rounds =< 0) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            Blkidx = xa_air_fn_blkidx(Fn),
            Vt = xa_air_fn_valtbl(Fn),
            case (Nb < 3) of
                true -> Fn;
                false ->
                    Pri = xa_air_opt_blks_pri(Blocks, Blkidx),
                    Idom = al_nth(2, Pri),
                    Sc = xa_air_r1_scan_blks(Blocks, 0, Nb, #{}, #{}, #{}, #{}),
                    InM = xa_air_r1_collect_in(Blocks, 0, Nb, Blkidx, #{}),
                    P1 = xa_air_r1_prop_blks(Blocks, 0, Nb, #{}, #{}, Vt),
                    Sw1 = xa_air_r1_prop_bparams(Blocks, 0, Nb, InM, al_car(P1)),
                    P2 = xa_air_r1_prop_blks(Blocks, 0, Nb, Sw1, al_cdr(P1), Vt),
                    Sw2 = xa_air_r1_prop_bparams(Blocks, 0, Nb, InM, al_car(P2)),
                    Ur = xa_air_r1_ucnt_blks(Blocks, 0, Nb, #{}, #{}),
                    Hit = xa_air_r1_ut_find_blks(Blocks, 0, Nb, al_nth(0, Sc), Sw2, al_cdr(P2), al_car(Ur), Idom),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> Fn;
                        false ->
                            R = xa_air_r1_ut_rw_blks(
                                Blocks,
                                0,
                                Nb,
                                al_nth(2, Hit),
                                al_nth(0, Hit),
                                al_nth(1, Hit),
                                Vt,
                                #{},
                                #{},
                                nil
                            ),
                            Blks1 = al_car(R),
                            Sm = al_cdr(R),
                            Blks2 = case (al_len(Sm) =:= 0) of
                                true -> Blks1;
                                false -> xa_air_opt_apply_subst_blks(Blks1, 0, Nb, Sm, nil)
                            end,
                            xa_air_r1_ut_loop(xa_air_opt_rebuild_fn(Fn, Blks2), al_wrap((Rounds - 1)))
                    end
            end
    end.

%% Public entry R1-G: Rewrite dominated `l.and`/`l.xor` uses of a multiple-of-8 `v` to use `s = (l.sar v 3)`.
xa_air_opt_r1_untag_use_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false -> xa_air_r1_ut_loop(Fn, 4)
    end.

%% === R1-H: Speculative 2-load window fusion (`xa-air-opt-r1-load2-win-fn`, fuses B1->B2->B3 checks into `x <u max(len-K, 0)`) ===
%% Match `(ld = l.loadx ty m p S D; ex = l.sext/l.zext i64 ld)` at indices `off, off+1` of `insts`.
% local
% -spec xa_air_r1_l2_match_ld2_at(list(), integer(), any()) -> any().
xa_air_r1_l2_match_ld2_at(Insts, Off, Pnm) ->
    case (al_len(Insts) < al_wrap((Off + 2))) of
        true -> nil;
        false ->
            I0 = al_at(Insts, Off),
            I1 = al_at(Insts, al_wrap((Off + 1))),
            D0 = xa_air_inst_dsts(I0),
            D1 = xa_air_inst_dsts(I1),
            A0 = xa_air_inst_args(I0),
            A1 = xa_air_inst_args(I1),
            Op1 = al_str(xa_air_inst_op(I1)),
            case ((al_str(xa_air_inst_op(I0)) =:= "l.loadx") andalso
                (is_list(D0) andalso D0 =/= []) andalso
                al_null(al_cdr(D0)) andalso
                (xa_list_len(A0) =:= 5) andalso
                (xa_air_v_op_tag(al_nth(1, A0)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, A0)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(2, A0)) =:= Pnm) andalso
                (xa_air_v_op_tag(al_nth(3, A0)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(3, A0)))) andalso
                (xa_air_v_op_tag(al_nth(4, A0)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(4, A0)))) andalso
                ((Op1 =:= "l.sext") orelse (Op1 =:= "l.zext")) andalso
                (is_list(D1) andalso D1 =/= []) andalso
                al_null(al_cdr(D1)) andalso
                (xa_list_len(A1) =:= 2) andalso
                (al_str(xa_air_v_dst_type(al_car(D1))) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(1, A1)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, A1)) =:= xa_air_v_dst_name(al_car(D0)))) of
                true ->
                    [
                        al_nth(0, A0),
                        xa_air_v_op_arg1(al_nth(1, A0)),
                        xa_air_v_op_arg1(al_nth(3, A0)),
                        xa_air_v_op_arg1(al_nth(4, A0)),
                        xa_air_v_dst_name(al_car(D0)),
                        xa_air_v_dst_type(al_car(D0)),
                        Op1,
                        al_nth(0, A1),
                        xa_air_v_dst_name(al_car(D1)),
                        Off
                    ];
                false -> nil
            end
    end.

% local
% -spec xa_air_r1_l2_match_ld2(list(), any()) -> any().
xa_air_r1_l2_match_ld2(Insts, Pnm) ->
    xa_air_r1_l2_match_ld2_at(Insts, 0, Pnm).

%% Match `loadx; ext` in `B3` at index `0` or after 1 pure non-`pnm` prefix inst (e.g., sunk `l.shl` at index 0).
% local
% -spec xa_air_r1_l2_match_b3(list(), any()) -> any().
xa_air_r1_l2_match_b3(Insts, Pnm) ->
    M0 = xa_air_r1_l2_match_ld2_at(Insts, 0, Pnm),
    case (not (M0 =:= nil orelse M0 =:= [])) of
        true -> M0;
        false -> case ((al_len(Insts) >= 3) andalso
            al_truthy(xa_air_r1_pure_sink_op_p(al_str(xa_air_inst_op(al_at(Insts, 0))))) andalso
            (not al_truthy(xa_air_sbb_ops_uses_any_p(xa_air_inst_args(al_at(Insts, 0)), al_put(#{}, Pnm, true))))) of
            true -> xa_air_r1_l2_match_ld2_at(Insts, 1, Pnm);
            false -> nil
        end
    end.

%% Match `B2`: 1 param `(p1 i64)`, 4 insts (`loadx; ext; x2=add x K; c2=ult x2 ln`), `br c2 (B3 x2) F2`.
% local
xa_air_r1_l2_match_b2(Blk, X, Ln) ->
    Ps = xa_air_blk_params(Blk),
    Insts = xa_air_blk_insts(Blk),
    Tm = xa_air_blk_term(Blk),
    case ((not (xa_list_len(Ps) =:= 1)) orelse
        (not (al_str(xa_air_v_dst_type(al_car(Ps))) =:= "i64")) orelse
        (not (al_len(Insts) =:= 4)) orelse
        (Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br"))) of
        true -> nil;
        false ->
            P1 = xa_air_v_dst_name(al_car(Ps)),
            Ml = xa_air_r1_l2_match_ld2(Insts, P1),
            I2 = al_at(Insts, 2),
            I3 = al_at(Insts, 3),
            D2 = xa_air_inst_dsts(I2),
            D3 = xa_air_inst_dsts(I3),
            A2 = xa_air_inst_args(I2),
            A3 = xa_air_inst_args(I3),
            Tas = xa_air_term_args(Tm),
            case ((not (Ml =:= nil orelse Ml =:= [])) andalso
                (al_str(xa_air_inst_op(I2)) =:= "l.add") andalso
                (is_list(D2) andalso D2 =/= []) andalso
                al_null(al_cdr(D2)) andalso
                (xa_list_len(A2) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A2)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, A2)) =:= X) andalso
                (xa_air_v_op_tag(al_nth(1, A2)) =:= 'imm-i') andalso
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(al_nth(1, A2)))) andalso
                (xa_air_v_op_arg1(al_nth(1, A2)) >= 1) andalso
                (xa_air_v_op_arg1(al_nth(1, A2)) =< 8) andalso
                (al_str(xa_air_inst_op(I3)) =:= "l.ult") andalso
                (is_list(D3) andalso D3 =/= []) andalso
                al_null(al_cdr(D3)) andalso
                (xa_list_len(A3) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A3)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, A3)) =:= xa_air_v_dst_name(al_car(D2))) andalso
                (xa_air_v_op_tag(al_nth(1, A3)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, A3)) =:= Ln) andalso
                (xa_list_len(Tas) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Tas)) =:= xa_air_v_dst_name(al_car(D3))) andalso
                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                (xa_list_len(xa_air_v_op_arg2(al_nth(1, Tas))) =:= 1) andalso
                (xa_air_v_op_tag(al_car(xa_air_v_op_arg2(al_nth(1, Tas)))) =:= var) andalso
                (xa_air_v_op_arg1(al_car(xa_air_v_op_arg2(al_nth(1, Tas)))) =:= xa_air_v_dst_name(al_car(D2))) andalso
                (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref')) of
                true ->
                    [
                        P1,
                        Ml,
                        xa_air_v_op_arg1(al_nth(1, A2)),
                        xa_air_v_dst_name(al_car(D2)),
                        xa_air_v_dst_name(al_car(D3)),
                        xa_air_v_op_arg1(al_nth(1, Tas)),
                        al_nth(2, Tas)
                    ];
                false -> nil
            end
    end.

%% Slice vector `v` from index `i` to `n`.
% local
% -spec xa_air_r1_vec_slice(list(), integer(), integer(), any()) -> any().
xa_air_r1_vec_slice(V, I, N, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> xa_air_r1_vec_slice(V, al_wrap((I + 1)), N, al_cons(al_at(V, I), Acc))
    end.

%% Map every SSA var (block params + inst dsts) to its defining block id.
% local
% -spec xa_air_r1_vdb_ps(any(), integer(), any()) -> any().
xa_air_r1_vdb_ps(Ps, B, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false -> xa_air_r1_vdb_ps(al_cdr(Ps), B, al_put(M, xa_air_v_dst_name(al_car(Ps)), B))
    end.

% local
% -spec xa_air_r1_vdb_insts(list(), integer(), integer(), integer(), any()) -> any().
xa_air_r1_vdb_insts(Insts, I, N, B, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ds = xa_air_inst_dsts(al_at(Insts, I)),
            xa_air_r1_vdb_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                    true -> al_put(M, xa_air_v_dst_name(al_car(Ds)), B);
                    false -> M
                end
            )
    end.

% local
% -spec xa_air_r1_vdb_blks(list(), integer(), integer(), any()) -> any().
xa_air_r1_vdb_blks(Blocks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Blk = al_at(Blocks, B),
            M1 = xa_air_r1_vdb_ps(xa_air_blk_params(Blk), B, M),
            Insts = xa_air_blk_insts(Blk),
            xa_air_r1_vdb_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_air_r1_vdb_insts(Insts, 0, al_len(Insts), B, M1)
            )
    end.

%% True when no predecessor in `ps` lies inside `dom-m` (rejects backedges from `b3`'s dominated subtree into `b2`/`b3`).
% local
xa_air_r1_l2_no_back_p(Ps, DomM) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case maps:is_key(al_car(Ps), DomM) of
            true -> nil;
            false -> xa_air_r1_l2_no_back_p(al_cdr(Ps), DomM)
        end
    end.

%% True when block `blk` is neither a loop header, exception handler, nor abnormal instruction-edge target.
% local
xa_air_r1_l2_plain_blk_p(Blk, InstTgts) ->
    ((not (Blk =:= nil orelse Blk =:= [])) andalso
        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "loop-header"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) andalso
        (not maps:is_key(al_str(xa_air_blk_name(Blk)), InstTgts))).

%% Find one `B1 -> B2 -> B3` 2-load window candidate (dominance, non-loop/non-reentered B2/B3, and B3-dominated ex1/ex2 uses).
% local
% -spec xa_air_r1_l2_find(list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_r1_l2_find(Blocks, B, Nb, Blkidx, Idom, PredsM, InstTgts, LenM, Vdb) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            N = al_len(Insts),
            Tm = xa_air_blk_term(Blk),
            case ((N < 1) orelse
                (Tm =:= nil orelse Tm =:= []) orelse
                (not (al_str(xa_air_term_op(Tm)) =:= "br")) orelse
                al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(Blk), "cold"))) of
                true -> xa_air_r1_l2_find(Blocks, al_wrap((B + 1)), Nb, Blkidx, Idom, PredsM, InstTgts, LenM, Vdb);
                false ->
                    Last = al_at(Insts, al_wrap((N - 1))),
                    Ld = xa_air_inst_dsts(Last),
                    La = xa_air_inst_args(Last),
                    Tas = xa_air_term_args(Tm),
                    Ok1 = ((al_str(xa_air_inst_op(Last)) =:= "l.ult") andalso
                        (is_list(Ld) andalso Ld =/= []) andalso
                        al_null(al_cdr(Ld)) andalso
                        (xa_list_len(La) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, La)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, La)) =:= var) andalso
                        maps:is_key(xa_air_v_op_arg1(al_nth(1, La)), LenM) andalso
                        (xa_list_len(Tas) =:= 3) andalso
                        (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, Tas)) =:= xa_air_v_dst_name(al_car(Ld))) andalso
                        (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                        (xa_list_len(xa_air_v_op_arg2(al_nth(1, Tas))) =:= 1) andalso
                        (xa_air_v_op_tag(al_car(xa_air_v_op_arg2(al_nth(1, Tas)))) =:= var) andalso
                        (xa_air_v_op_arg1(al_car(xa_air_v_op_arg2(al_nth(1, Tas)))) =:= xa_air_v_op_arg1(al_nth(0, La))) andalso
                        (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref')),
                    X = case al_truthy(Ok1) of
                        true -> xa_air_v_op_arg1(al_nth(0, La));
                        false -> nil
                    end,
                    Ln = case al_truthy(Ok1) of
                        true -> xa_air_v_op_arg1(al_nth(1, La));
                        false -> nil
                    end,
                    B2id = case al_truthy(Ok1) of
                        true -> maps:get(xa_air_v_op_arg1(al_nth(1, Tas)), Blkidx, nil);
                        false -> nil
                    end,
                    B2 = case ((not (B2id =:= nil orelse B2id =:= [])) andalso
                        (not (B2id =:= B)) andalso
                        al_truthy(xa_air_r1_dom_p(B, B2id, Idom, Nb))) of
                        true -> al_at(Blocks, B2id);
                        false -> nil
                    end,
                    M2 = case al_truthy(xa_air_r1_l2_plain_blk_p(B2, InstTgts)) of
                        true -> xa_air_r1_l2_match_b2(B2, X, Ln);
                        false -> nil
                    end,
                    B3id = case (M2 =:= nil orelse M2 =:= []) of
                        true -> nil;
                        false -> maps:get(al_nth(5, M2), Blkidx, nil)
                    end,
                    B3 = case ((not (B3id =:= nil orelse B3id =:= [])) andalso
                        (not (B3id =:= B)) andalso
                        (not (B3id =:= B2id)) andalso
                        al_truthy(xa_air_r1_dom_p(B2id, B3id, Idom, Nb))) of
                        true -> al_at(Blocks, B3id);
                        false -> nil
                    end,
                    B3ps = case al_truthy(xa_air_r1_l2_plain_blk_p(B3, InstTgts)) of
                        true -> xa_air_blk_params(B3);
                        false -> nil
                    end,
                    M3 = case ((xa_list_len(B3ps) =:= 1) andalso
                        (al_str(xa_air_v_dst_type(al_car(B3ps))) =:= "i64") andalso
                        (al_len(xa_air_blk_insts(B3)) >= 2)) of
                        true -> xa_air_r1_l2_match_b3(xa_air_blk_insts(B3), xa_air_v_dst_name(al_car(B3ps)));
                        false -> nil
                    end,
                    case (M3 =:= nil orelse M3 =:= []) of
                        true -> xa_air_r1_l2_find(Blocks, al_wrap((B + 1)), Nb, Blkidx, Idom, PredsM, InstTgts, LenM, Vdb);
                        false ->
                            Ml1 = al_nth(1, M2),
                            K = al_nth(2, M2),
                            S1 = al_nth(2, Ml1),
                            D1 = al_nth(3, Ml1),
                            D2 = al_wrap((D1 + al_wrap((S1 * K)))),
                            P2nm = xa_air_v_dst_name(al_car(B3ps)),
                            O3 = al_nth(9, M3),
                            F2id = maps:get(xa_air_v_op_arg1(al_nth(6, M2)), Blkidx, nil),
                            Ex1 = al_nth(8, Ml1),
                            Ex2 = al_nth(8, M3),
                            Mdb = maps:get(al_nth(1, Ml1), Vdb, nil),
                            B3dom = xa_air_r1_dom_set(Blocks, 0, Nb, B3id, Idom, #{}),
                            B3tail = xa_air_r1_vec_slice(xa_air_blk_insts(B3), al_wrap((O3 + 2)), al_len(xa_air_blk_insts(B3)), nil),
                            B2f2 = case (F2id =:= nil orelse F2id =:= []) of
                                true -> al_put(#{}, B2id, true);
                                false -> al_put(al_put(#{}, B2id, true), F2id, true)
                            end,
                            NoEsc = case (al_nth(1, Ml1) =:= al_nth(1, M3)) of
                                true ->
                                    case (S1 =:= al_nth(2, M3)) of
                                        true ->
                                            case (D1 =:= al_nth(3, M3)) of
                                                true ->
                                                    case (not (Mdb =:= nil orelse Mdb =:= [])) of
                                                        true ->
                                                            case al_truthy(xa_air_r1_dom_p(Mdb, B, Idom, Nb)) of
                                                                true ->
                                                                    case al_truthy(xa_air_r1_l2_no_back_p(maps:get(B2id, PredsM, nil), B3dom)) of
                                                                        true ->
                                                                            case al_truthy(xa_air_r1_l2_no_back_p(maps:get(B3id, PredsM, nil), B3dom)) of
                                                                                true ->
                                                                                    case ((S1 =:= 1) orelse (S1 =:= 2) orelse (S1 =:= 4) orelse (S1 =:= 8)) of
                                                                                        true ->
                                                                                            case (D1 >= 0) of
                                                                                                true ->
                                                                                                    case (D2 =< 255) of
                                                                                                        true ->
                                                                                                            case (not al_truthy(xa_air_sbb_bref_uses_any_p(
                                                                                                                xa_air_v_op_arg2(al_nth(2, Tas)),
                                                                                                                al_put(#{}, xa_air_v_dst_name(al_car(Ld)), true)
                                                                                                            ))) of
                                                                                                                true ->
                                                                                                                    case (not al_truthy(xa_air_sbb_bref_uses_any_p(xa_air_v_op_arg2(al_nth(6, M2)), al_put(#{}, Ex1, true)))) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(xa_air_sbb_no_escape_p(
                                                                                                                                Blocks,
                                                                                                                                0,
                                                                                                                                Nb,
                                                                                                                                al_put(#{}, B, true),
                                                                                                                                al_put(#{}, xa_air_v_dst_name(al_car(Ld)), true)
                                                                                                                            )) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xa_air_sbb_no_escape_p(
                                                                                                                                        Blocks,
                                                                                                                                        0,
                                                                                                                                        Nb,
                                                                                                                                        al_put(#{}, B2id, true),
                                                                                                                                        al_put(al_put(al_put(#{}, al_nth(0, M2), true), al_nth(4, Ml1), true), al_nth(4, M2), true)
                                                                                                                                    )) of
                                                                                                                                        true ->
                                                                                                                                            case al_truthy(xa_air_sbb_no_escape_p(Blocks, 0, Nb, B2f2, al_put(#{}, al_nth(3, M2), true))) of
                                                                                                                                                true ->
                                                                                                                                                    case al_truthy(xa_air_sbb_no_escape_p(
                                                                                                                                                        Blocks,
                                                                                                                                                        0,
                                                                                                                                                        Nb,
                                                                                                                                                        al_put(#{}, B3id, true),
                                                                                                                                                        al_put(al_put(#{}, P2nm, true), al_nth(4, M3), true)
                                                                                                                                                    )) of
                                                                                                                                                        true ->
                                                                                                                                                            case al_truthy(xa_air_sbb_no_escape_p(Blocks, 0, Nb, B3dom, al_put(al_put(#{}, Ex1, true), Ex2, true))) of
                                                                                                                                                                true ->
                                                                                                                                                                    ((not al_truthy(xa_air_sbb_insts_uses_any_p(
                                                                                                                                                                            B3tail,
                                                                                                                                                                            0,
                                                                                                                                                                            al_len(B3tail),
                                                                                                                                                                            al_put(al_put(#{}, P2nm, true), al_nth(4, M3), true)
                                                                                                                                                                        ))) andalso
                                                                                                                                                                        (al_null(xa_air_blk_term(B3)) orelse
                                                                                                                                                                            (not al_truthy(xa_air_sbb_ops_uses_any_p(
                                                                                                                                                                                xa_air_term_args(xa_air_blk_term(B3)),
                                                                                                                                                                                al_put(al_put(#{}, P2nm, true), al_nth(4, M3), true)
                                                                                                                                                                            )))));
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
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            case al_truthy(NoEsc) of
                                true -> [B, B2id, B3id, X, Ln, M2, M3, B3dom];
                                false -> xa_air_r1_l2_find(Blocks, al_wrap((B + 1)), Nb, Blkidx, Idom, PredsM, InstTgts, LenM, Vdb)
                            end
                    end
            end
    end.

%% Apply one 2-load window fusion `(b1 b2 b3 x ln m2 m3)`.
% local
% -spec xa_air_r1_l2_apply(any(), list(), integer(), any(), any(), any(), any()) -> any().
xa_air_r1_l2_apply(Fn, Blocks, Nb, Blkidx, Vt, LenM, Hit) ->
    B1id = al_nth(0, Hit),
    B2id = al_nth(1, Hit),
    B3id = al_nth(2, Hit),
    X = al_nth(3, Hit),
    Ln = al_nth(4, Hit),
    M2 = al_nth(5, Hit),
    M3 = al_nth(6, Hit),
    Ml1 = al_nth(1, M2),
    K = al_nth(2, M2),
    S1 = al_nth(2, Ml1),
    D1 = al_nth(3, Ml1),
    D2 = al_wrap((D1 + al_wrap((S1 * K)))),
    Mvar = al_nth(1, Ml1),
    Ex1 = al_nth(8, Ml1),
    Ex2 = al_nth(8, M3),
    B1 = al_at(Blocks, B1id),
    B3 = al_at(Blocks, B3id),
    I1 = xa_air_blk_insts(B1),
    N1 = al_len(I1),
    Tm1 = xa_air_blk_term(B1),
    Tas1 = xa_air_term_args(Tm1),
    I3 = xa_air_blk_insts(B3),
    N3 = al_len(I3),
    GeNm = xa_air_opt_loop_fresh_blk(("_r12g_" ++ Ln ++ "_"), "", K, Vt, #{}),
    DmNm = xa_air_opt_loop_fresh_blk(("_r12d_" ++ Ln ++ "_"), "", K, Vt, al_put(#{}, GeNm, true)),
    LmNm = xa_air_opt_loop_fresh_blk(
        ("_r12l_" ++ Ln ++ "_"),
        "",
        K,
        Vt,
        al_put(al_put(#{}, GeNm, true), DmNm, true)
    ),
    Tk0 = al_put(al_put(al_put(#{}, GeNm, true), DmNm, true), LmNm, true),
    CfNm = xa_air_opt_loop_fresh_blk(("_r12f_" ++ al_str(B1id) ++ "_"), "", K, Vt, Tk0),
    CsNm = xa_air_opt_loop_fresh_blk(("_r12s_" ++ al_str(B1id) ++ "_"), "", K, Vt, al_put(Tk0, CfNm, true)),
    Fld1 = xa_air_opt_loop_fresh_blk(
        ("_r12a_" ++ al_str(B1id) ++ "_"),
        "",
        K,
        Vt,
        al_put(al_put(Tk0, CfNm, true), CsNm, true)
    ),
    Fex1 = xa_air_opt_loop_fresh_blk(
        ("_r12b_" ++ al_str(B1id) ++ "_"),
        "",
        K,
        Vt,
        al_put(al_put(al_put(Tk0, CfNm, true), CsNm, true), Fld1, true)
    ),
    Fld2 = xa_air_opt_loop_fresh_blk(
        ("_r12c_" ++ al_str(B1id) ++ "_"),
        "",
        K,
        Vt,
        al_put(al_put(al_put(al_put(Tk0, CfNm, true), CsNm, true), Fld1, true), Fex1, true)
    ),
    Fex2 = xa_air_opt_loop_fresh_blk(
        ("_r12e_" ++ al_str(B1id) ++ "_"),
        "",
        K,
        Vt,
        al_put(al_put(al_put(al_put(al_put(Tk0, CfNm, true), CsNm, true), Fld1, true), Fex1, true), Fld2, true)
    ),
    P1j = xa_air_opt_loop_fresh_blk(
        ("_r12p1_" ++ al_str(B3id) ++ "_"),
        "",
        K,
        Vt,
        al_put(al_put(al_put(al_put(al_put(al_put(Tk0, CfNm, true), CsNm, true), Fld1, true), Fex1, true), Fld2, true), Fex2, true)
    ),
    P2j = xa_air_opt_loop_fresh_blk(
        ("_r12p2_" ++ al_str(B3id) ++ "_"),
        "",
        K,
        Vt,
        al_put(al_put(al_put(al_put(al_put(al_put(al_put(Tk0, CfNm, true), CsNm, true), Fld1, true), Fex1, true), Fld2, true), Fex2, true), P1j, true)
    ),
    BfNm = xa_air_opt_loop_fresh_blk(("r12_f_" ++ al_str(B1id) ++ "_"), "", K, Blkidx, #{}),
    BsNm = xa_air_opt_loop_fresh_blk(("r12_s_" ++ al_str(B1id) ++ "_"), "", K, Blkidx, al_put(#{}, BfNm, true)),
    BjNm = xa_air_opt_loop_fresh_blk(
        ("r12_j_" ++ al_str(B3id) ++ "_"),
        "",
        K,
        Blkidx,
        al_put(al_put(#{}, BfNm, true), BsNm, true)
    ),
    Hoist = [
        xa_air_mk_inst([[GeNm, "b1"]], "l.uge", [[var, Ln], ['imm-i', K]], nil, nil, nil),
        xa_air_mk_inst([[DmNm, "i64"]], "l.sub", [[var, Ln], ['imm-i', K]], nil, nil, nil),
        xa_air_mk_inst([[LmNm, "i64"]], "l.select", [[var, GeNm], [var, DmNm], ['imm-i', 0]], nil, nil, nil)
    ],
    Nlast = xa_air_mk_inst([[CfNm, "b1"]], "l.ult", [[var, X], [var, LmNm]], nil, nil, nil),
    HoistLocal = (Nb > 80),
    Nb1I0 = lists:reverse(al_cons(Nlast, case al_truthy(HoistLocal) of
    true -> xa_rev_prepend(Hoist, xa_air_opt_gvn_prefix(I1, 0, al_wrap((N1 - 1)), nil));
    false -> xa_air_opt_gvn_prefix(I1, 0, al_wrap((N1 - 1)), nil)
end)),
    Nb1 = xa_air_mk_blk(
        B1id,
        xa_air_blk_name(B1),
        xa_air_blk_params(B1),
        xa_air_list_to_vec(Nb1I0),
        xa_air_mk_term(
            "br",
            [[var, CfNm], ['blk-ref', BfNm, nil], ['blk-ref', BsNm, nil]],
            xa_air_term_src(Tm1),
            xa_air_term_attrs(Tm1)
        ),
        xa_air_blk_attrs(B1)
    ),
    O3 = al_nth(9, M3),
    Nb3 = xa_air_mk_blk(
        B3id,
        xa_air_blk_name(B3),
        xa_air_blk_params(B3),
        xa_air_list_to_vec([al_at(I3, O3), al_at(I3, al_wrap((O3 + 1)))]),
        xa_air_mk_term("jump", [['blk-ref', BjNm, [[var, Ex1], [var, Ex2]]]], nil, nil),
        ["cold"]
    ),
    Bf = xa_air_mk_blk(
        -1,
        BfNm,
        nil,
        xa_air_list_to_vec(
            [
                xa_air_mk_inst(
                    [[Fld1, al_nth(5, Ml1)]],
                    "l.loadx",
                    [al_nth(0, Ml1), [var, Mvar], [var, X], ['imm-i', S1], ['imm-i', D1]],
                    nil,
                    nil,
                    nil
                ),
                xa_air_mk_inst([[Fex1, "i64"]], al_nth(6, Ml1), [al_nth(7, Ml1), [var, Fld1]], nil, nil, nil),
                xa_air_mk_inst(
                    [[Fld2, al_nth(5, M3)]],
                    "l.loadx",
                    [al_nth(0, M3), [var, Mvar], [var, X], ['imm-i', S1], ['imm-i', D2]],
                    nil,
                    nil,
                    nil
                ),
                xa_air_mk_inst([[Fex2, "i64"]], al_nth(6, M3), [al_nth(7, M3), [var, Fld2]], nil, nil, nil)
            ]
        ),
        xa_air_mk_term("jump", [['blk-ref', BjNm, [[var, Fex1], [var, Fex2]]]], nil, nil),
        nil
    ),
    Bs = xa_air_mk_blk(
        -1,
        BsNm,
        nil,
        xa_air_list_to_vec([xa_air_mk_inst([[CsNm, "b1"]], "l.ult", [[var, X], [var, Ln]], nil, nil, nil)]),
        xa_air_mk_term(
            "br",
            [[var, CsNm], al_nth(1, Tas1), al_nth(2, Tas1)],
            xa_air_term_src(Tm1),
            xa_air_term_attrs(Tm1)
        ),
        ["cold"]
    ),
    Sm = al_put(al_put(#{}, Ex1, [var, P1j]), Ex2, [var, P2j]),
    BjI = begin
        Sl = xa_air_r1_vec_slice(I3, al_wrap((O3 + 2)), N3, nil),
        case (O3 =:= 0) of
            true -> Sl;
            false -> xa_air_r1_prepend_vec([al_at(I3, 0)], Sl, 0, al_len(Sl), nil)
        end
    end,
    Bj = xa_air_r1_l2_subst_blk(
        xa_air_mk_blk(
            -1,
            BjNm,
            [[P1j, "i64"], [P2j, "i64"]],
            BjI,
            xa_air_blk_term(B3),
            xa_air_blk_attrs(B3)
        ),
        Sm
    ),
    Db = case al_truthy(HoistLocal) of
        true -> -1;
        false -> maps:get(Ln, LenM, nil)
    end,
    Blks1 = xa_air_r1_l2_subst_all(
        Blocks,
        0,
        Nb,
        B1id,
        B2id,
        B3id,
        Nb1,
        Nb3,
        Db,
        Ln,
        Hoist,
        Sm,
        al_nth(7, Hit),
        nil
    ),
    Blks2 = xa_air_opt_l_append_blks(Blks1, 0, Nb, [Bf, Bs, Bj], nil),
    xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(Fn, Blks2)).

% local
xa_air_r1_l2_subst_blk(Blk, Sm) ->
    Insts = xa_air_blk_insts(Blk),
    Tm = xa_air_blk_term(Blk),
    Ni = xa_air_r1_l2_sub_insts(Insts, 0, al_len(Insts), Sm, nil),
    Nt = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false ->
            xa_air_mk_term(
                xa_air_term_op(Tm),
                xa_air_opt_subst_ops(xa_air_term_args(Tm), Sm, nil),
                xa_air_term_src(Tm),
                xa_air_term_attrs(Tm)
            )
    end,
    xa_air_mk_blk(
        xa_air_blk_id(Blk),
        xa_air_blk_name(Blk),
        xa_air_blk_params(Blk),
        Ni,
        Nt,
        xa_air_blk_attrs(Blk)
    ).

% local
% -spec xa_air_r1_l2_sub_insts(list(), integer(), integer(), any(), any()) -> any().
xa_air_r1_l2_sub_insts(Insts, I, N, Sm, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Insts, I),
            xa_air_r1_l2_sub_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Sm,
                al_cons(xa_air_mk_inst(
                    xa_air_inst_dsts(Ins),
                    xa_air_inst_op(Ins),
                    xa_air_opt_subst_ops(xa_air_inst_args(Ins), Sm, nil),
                    xa_air_inst_facts(Ins),
                    xa_air_inst_src(Ins),
                    xa_air_inst_attrs(Ins)
                ), Acc)
            )
    end.

% local
% -spec xa_air_r1_l2_subst_all(list(), integer(), integer(), integer(), integer(), integer(), any(), any(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_r1_l2_subst_all(Blocks, B, Nb, B1id, B2id, B3id, Nb1, Nb3, Db, Ln, Hoist, Sm, B3dom, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            B0 = case (B =:= B1id) of
                true -> Nb1;
                false -> case (B =:= B3id) of
                    true -> Nb3;
                    false -> case (B =:= B2id) of
                        true -> Bk = al_at(Blocks, B),
                        xa_air_mk_blk(
                            B,
                            xa_air_blk_name(Bk),
                            xa_air_blk_params(Bk),
                            xa_air_blk_insts(Bk),
                            xa_air_blk_term(Bk),
                            ["cold"]
                        );
                        false -> case maps:is_key(B, B3dom) of
                            true -> xa_air_r1_l2_subst_blk(al_at(Blocks, B), Sm);
                            false -> al_at(Blocks, B)
                        end
                    end
                end
            end,
            B1 = case (not (B =:= Db)) of
                true -> B0;
                false ->
                    xa_air_mk_blk(
                        xa_air_blk_id(B0),
                        xa_air_blk_name(B0),
                        xa_air_blk_params(B0),
                        xa_air_bp_apply_ins(xa_air_blk_insts(B0), [al_cons(Ln, Hoist)]),
                        xa_air_blk_term(B0),
                        xa_air_blk_attrs(B0)
                    )
            end,
            xa_air_r1_l2_subst_all(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                B1id,
                B2id,
                B3id,
                Nb1,
                Nb3,
                Db,
                Ln,
                Hoist,
                Sm,
                B3dom,
                al_cons(B1, Acc)
            )
    end.

%% Public entry R1-H: Speculative 2-load window fusion (up to 3 rounds).
% local
% -spec xa_air_r1_l2_loop(any(), integer()) -> any().
xa_air_r1_l2_loop(Fn, Rounds) ->
    case (Rounds =< 0) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            Blkidx = xa_air_fn_blkidx(Fn),
            Vt = xa_air_fn_valtbl(Fn),
            LenM = xa_air_bp_objlen_def_blk(Blocks, 0, Nb, Vt, #{}),
            case ((Nb < 4) orelse (al_len(LenM) =:= 0)) of
                true -> Fn;
                false ->
                    Pri = xa_air_opt_blks_pri(Blocks, Blkidx),
                    PredsM = al_nth(0, Pri),
                    Idom = al_nth(2, Pri),
                    InstTgts = xa_air_dbp_inst_tgts_blks(Blocks, 0, Nb, #{}),
                    Vdb = xa_air_r1_vdb_blks(Blocks, 0, Nb, #{}),
                    Hit = xa_air_r1_l2_find(Blocks, 0, Nb, Blkidx, Idom, PredsM, InstTgts, LenM, Vdb),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> Fn;
                        false -> xa_air_r1_l2_loop(xa_air_r1_l2_apply(Fn, Blocks, Nb, Blkidx, Vt, LenM, Hit), al_wrap((Rounds - 1)))
                    end
            end
    end.

xa_air_opt_r1_load2_win_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false -> xa_air_r1_l2_loop(Fn, 3)
    end.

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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

