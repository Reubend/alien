% [Alien pure view (erlang) | 70 fns, 0 structs | 18 effectful]
-module(alien_mod).
-export([xan_strip_fx_poly_list/2, xan_strip_fx_poly/1, xan_vc_bind_alpha_params/4, xan_vc_prove_val_eq_list/10, xan_vc_prove_val_eq/11, xan_vc_check_equiv_brs2/13, xan_vc_check_equiv_brs1/13, xan_vc_prove_equiv_on_sts/12, xan_vc_equiv_trap_pass/9, xan_vc_equiv_trap_from/9, xan_vc_equiv_trap_brs/9, xan_vc_equiv_trap_rets/6, xan_vc_prove_defun_equiv/12, xan_equiv_err_in/2, xan_vc_prove_pure_eff_poly_equiv/4, xan_defun_sig_equal_p/2, xan_verify_opt_equiv_defuns/7, xan_verify_prepared_prog/1, xan_verify_opt_equiv/2, xan_st_report/3, xan_st_all_rejected/2, xan_st_kernel_forgeries/0, xan_st_contracts/0, xan_st_rec_adt/0, xan_st_call_graph/0, xan_st_modules_laws_parity/0, xan_st_int_gaps/0, xan_st_hardening/0, xan_st_opt_equiv/0, xan_st_reader_agree/1, xan_st_reader/0, xan_st_all_agree/2, xan_st_all_rejected_not/2, xan_st_r5_or_hygiene/0, xan_st_w2_aliases_poly_containers/0, xan_st_types_audit_soundness/0, xan_st_else_or_patterns/0, xan_st_t7_types/0, xan_t18c_bor_head_p/1, xan_t18c_erase_type/1, xan_t18c_rev_tail/2, xan_t18c_erase_params/2, xan_t18c_erase_form/1, xan_t18c_erase_forms/2, xan_st_t18c_borrows/0]).

%% Kernel-Certified Optimizer Equivalence Verification (--equiv-orig <orig.aln> --file <opt.aln>)
%% Recursively normalize a list of subexpressions from fx ops to exact integer ring ops for equiv polynomial checking.
xan_strip_fx_poly_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xan_strip_fx_poly_list(al_cdr(Xs), al_cons(xan_strip_fx_poly(al_car(Xs)), Acc))
    end.

%% Strip verified-safe fx+/fx-/fx*/fxshl into exact ring ops (+, -, *) for kernel polynomial equivalence fallback.
xan_strip_fx_poly(Expr) ->
    case (is_number(Expr) orelse is_atom(Expr)) of
        true -> Expr;
        false -> case ((is_list(Expr) andalso Expr =/= []) andalso
            al_truthy(xan_proper_list_p(Expr)) andalso
            is_atom(al_car(Expr))) of
            true -> Hd = al_car(Expr),
            Args = al_cdr(Expr),
            case ((Hd =:= '+') orelse (Hd =:= 'fx+')) of
                true -> al_cons('+', xan_strip_fx_poly_list(Args, nil));
                false -> case ((Hd =:= '-') orelse (Hd =:= 'fx-')) of
                    true -> al_cons('-', xan_strip_fx_poly_list(Args, nil));
                    false -> case ((Hd =:= '*') orelse (Hd =:= 'fx*')) of
                        true -> al_cons('*', xan_strip_fx_poly_list(Args, nil));
                        false -> case ((Hd =:= fxshl) andalso
                            (xan_proper_list_len(Args) =:= 2) andalso
                            is_number(al_nth(1, Args)) andalso
                            (al_nth(1, Args) >= 0) andalso
                            (al_nth(1, Args) =< 60)) of
                            true -> ['*', xan_strip_fx_poly(al_nth(0, Args)), xan_pow2_loop(al_nth(1, Args), 1)];
                            false -> Expr
                        end
                    end
                end
            end;
            false -> Expr
        end
    end.

%% Bind pnames2 into env2 using the exact symbolic (vid . kind) entries allocated for pnames1 in env1.
xan_vc_bind_alpha_params(Pnames1, Pnames2, Env1, Env2) ->
    case ((Pnames1 =:= nil orelse Pnames1 =:= []) orelse (Pnames2 =:= nil orelse Pnames2 =:= [])) of
        true -> Env2;
        false ->
            xan_vc_bind_alpha_params(
                al_cdr(Pnames1),
                al_cdr(Pnames2),
                Env1,
                al_put(Env2, al_car(Pnames2), maps:get(al_car(Pnames1), Env1, nil))
            )
    end.

%% Prove pointwise value equality across matching element/slot lists of (values ...) or (tuple ...) terms.
xan_vc_prove_val_eq_list(St, Ids1, Ks1, Ids2, Ks2, GEq, Smap, Dmap, Nm, LamDepth) ->
    case ((Ids1 =:= nil orelse Ids1 =:= []) andalso (Ids2 =:= nil orelse Ids2 =:= [])) of
        true -> al_cons(true, St);
        false -> case ((Ids1 =:= nil orelse Ids1 =:= []) orelse
            (Ids2 =:= nil orelse Ids2 =:= []) orelse
            (Ks1 =:= nil orelse Ks1 =:= []) orelse
            (Ks2 =:= nil orelse Ks2 =:= [])) of
            true -> al_cons(nil, ("Equivalence failed in " ++ al_str(Nm) ++ ": compound value arity mismatch"));
            false -> xan_let_ok(
                (s1(
                    xan_vc_prove_val_eq(
                        St,
                        al_car(Ids1),
                        al_car(Ks1),
                        al_car(Ids2),
                        al_car(Ks2),
                        GEq,
                        Smap,
                        Dmap,
                        Nm,
                        nil,
                        LamDepth
                    )
                ))(),
                xan_vc_prove_val_eq_list(
                    s1,
                    al_cdr(Ids1),
                    al_cdr(Ks1),
                    al_cdr(Ids2),
                    al_cdr(Ks2),
                    GEq,
                    Smap,
                    Dmap,
                    Nm,
                    LamDepth
                )
            )
        end
    end.

%% Prove id1 = id2 on a decidable-equality kind by showing the disequality state is dead (kernel-certified CC refutation).
% local
xan_vc_prove_tne_dead(St, Id1, Id2, Nm) ->
    Dr = xan_st_check_dead(xan_st_add_tne(St, Id1, Id2)),
    case (al_car(Dr) =:= dead) of
        true -> al_cons(true, xan_st_bump_vc(St, 1, 1));
        false -> case (al_car(Dr) =:= 'kernel-err') of
            true -> al_cons(nil, al_cdr(Dr));
            false -> al_cons(nil, ("Equivalence failed in " ++ al_str(Nm) ++ ": could not prove optimized value equals original"))
        end
    end.

%% Prove certified semantic equality between two symbolic values (ints via LIA/poly, values/tuples componentwise, pure lambdas extensionally, decidable kinds via CC).
xan_vc_prove_val_eq(St, Id1, K1, Id2, K2, GEq, Smap, Dmap, Nm, PolyOk, LamDepth) ->
    Sk1 = xan_unwrap_single_val(xan_strip_utd(K1)),
    Sk2 = xan_unwrap_single_val(xan_strip_utd(K2)),
    case (al_truthy(xan_int_k_p(Sk1)) andalso al_truthy(xan_int_k_p(Sk2))) of
        true -> Eqr = xan_vc_prove_int_eq(St, Id1, Id2, ("opt equivalence in " ++ al_str(Nm))),
        case al_truthy(al_car(Eqr)) of
            true -> Eqr;
            false -> case al_truthy(PolyOk) of
                true -> al_cons(true, xan_st_bump_vc(St, 1, 1));
                false -> Eqr
            end
        end;
        false -> case (Id1 =:= Id2) of
            true -> al_cons(true, xan_st_bump_vc(St, 1, 1));
            false -> case ((al_truthy(xan_values_kind_p(Sk1)) andalso al_truthy(xan_values_kind_p(Sk2))) orelse
                (al_truthy(xan_tuple_kind_p(Sk1)) andalso al_truthy(xan_tuple_kind_p(Sk2)))) of
                true -> Tag = case al_truthy(xan_values_kind_p(Sk1)) of
                    true -> values;
                    false -> tuple
                end,
                D1 = maps:get(Id1, al_at(St, 1), nil),
                D2 = maps:get(Id2, al_at(St, 1), nil),
                case ((al_at(D1, 0) =:= app) andalso
                    (al_at(D1, 1) =:= Tag) andalso
                    (al_at(D2, 0) =:= app) andalso
                    (al_at(D2, 1) =:= Tag) andalso
                    (xan_proper_list_len(al_at(D1, 2)) =:= xan_proper_list_len(al_at(D2, 2)))) of
                    true -> xan_vc_prove_val_eq_list(
                        St,
                        al_at(D1, 2),
                        al_cdr(Sk1),
                        al_at(D2, 2),
                        al_cdr(Sk2),
                        GEq,
                        Smap,
                        Dmap,
                        Nm,
                        LamDepth
                    );
                    false -> case al_truthy(xan_kind_decidable_eq_p(Sk1, Smap, Dmap, #{})) of
                        true -> xan_vc_prove_tne_dead(St, Id1, Id2, Nm);
                        false -> al_cons(nil, ("Equivalence failed in " ++ al_str(Nm) ++ ": unmodeled float/opaque equivalence"))
                    end
                end;
                false -> case ((is_list(Sk1) andalso Sk1 =/= []) andalso
                    (al_car(Sk1) =:= fn) andalso
                    (is_list(Sk2) andalso Sk2 =/= []) andalso
                    (al_car(Sk2) =:= fn) andalso
                    (LamDepth < 4)) of
                    true -> D1_1 = maps:get(Id1, al_at(St, 1), nil),
                    D2_1 = maps:get(Id2, al_at(St, 1), nil),
                    case (not ((al_at(D1_1, 0) =:= var) andalso
                        (al_len(D1_1) >= 4) andalso
                        (al_at(D2_1, 0) =:= var) andalso
                        (al_len(D2_1) >= 4))) of
                        true -> al_cons(nil, ("Equivalence failed in " ++ al_str(Nm) ++ ": unmodeled opaque function equivalence"));
                        false ->
                            L1 = al_at(D1_1, 3),
                            L2 = al_at(D2_1, 3),
                            Pnames1 = al_at(L1, 0),
                            Pkinds1 = al_at(L1, 1),
                            Pguards1 = al_at(L1, 2),
                            HasRet1 = al_at(L1, 3),
                            FinalRk1 = al_at(L1, 4),
                            Body1 = al_at(L1, 5),
                            Env1 = al_at(L1, 6),
                            Pnames2 = al_at(L2, 0),
                            Pkinds2 = al_at(L2, 1),
                            Pguards2 = al_at(L2, 2),
                            HasRet2 = al_at(L2, 3),
                            FinalRk2 = al_at(L2, 4),
                            Body2 = al_at(L2, 5),
                            Env2 = al_at(L2, 6),
                            case (not ((xan_proper_list_len(Pnames1) =:= xan_proper_list_len(Pnames2)) andalso
                                (Pkinds1 =:= Pkinds2) andalso
                                (Pguards1 =:= Pguards2) andalso
                                (HasRet1 =:= HasRet2) andalso
                                (FinalRk1 =:= FinalRk2))) of
                                true -> al_cons(nil, ("Equivalence failed in " ++ al_str(Nm) ++ ": lambda signature or guard mismatch"));
                                false ->
                                    StIn = xan_st_with_evs(xan_st_with_counts(St, 0, 0), xan_st_evs(St), nil),
                                    Pv = xan_vc_alloc_params_g(Pnames1, Pkinds1, Pguards1, 0, StIn, Env1, nil, nil, true),
                                    StL = al_at(Pv, 0),
                                    LamEnv1 = al_at(Pv, 1),
                                    LamEnv2 = xan_vc_bind_alpha_params(Pnames1, Pnames2, LamEnv1, Env2),
                                    GLam = xan_ge_for_lambda(GEq),
                                    Lnm = ("lambda in " ++ al_str(Nm)),
                                    xan_let_ok(
                                        (brs1(xan_vc_eval_progn(Body1, LamEnv1, StL, GLam, FinalRk1)))(er(
                                            xan_vc_check_equiv_brs1(
                                                brs1,
                                                Body2,
                                                LamEnv2,
                                                GLam,
                                                FinalRk1,
                                                HasRet1,
                                                Smap,
                                                Dmap,
                                                Lnm,
                                                nil,
                                                al_wrap((LamDepth + 1)),
                                                0,
                                                0
                                            )
                                        ), tr(xan_vc_equiv_trap_from(Body2, LamEnv2, Body1, LamEnv1, StL, GLam, FinalRk1, HasRet1, Lnm))),
                                        al_cons(true, xan_st_bump_vc(
                                            St,
                                            al_wrap((al_wrap((al_car(er) + al_car(tr))) + 1)),
                                            al_wrap((al_wrap((al_cdr(er) + al_cdr(tr))) + 1))
                                        ))
                                    )
                            end
                    end;
                    false -> case al_truthy(xan_kind_decidable_eq_p(Sk1, Smap, Dmap, #{})) of
                        true -> xan_vc_prove_tne_dead(St, Id1, Id2, Nm);
                        false -> al_cons(nil, ("Equivalence failed in " ++ al_str(Nm) ++ ": unmodeled float/opaque equivalence"))
                    end
                end
            end
        end
    end.

%% Verify each optimized exit branch matches an original exit branch's type, fix61 range, and certified value equality.
xan_vc_check_equiv_brs2(Id1, K1, Brs2, GEq, RetK, RetGuardedP, Smap, Dmap, Nm, PolyOk, LamDepth, VcAcc, CertAcc) ->
    case (Brs2 =:= nil orelse Brs2 =:= []) of
        true -> [true | al_cons(VcAcc, CertAcc)];
        false ->
            B2 = al_car(Brs2),
            Id2 = al_at(B2, 0),
            K2 = al_at(B2, 1),
            St2 = al_at(B2, 2),
            case (not (al_truthy(xan_kind_guard_compat_p(K2, RetK, nil)) andalso
                (al_truthy(xan_kind_compat_p(xan_strip_utd(K1), xan_strip_utd(K2))) orelse
                    al_truthy(xan_kind_compat_p(xan_strip_utd(K2), xan_strip_utd(K1)))))) of
                true -> al_cons(nil, ("Equivalence failed in " ++ al_str(Nm) ++ ": optimized branch type mismatch"));
                false -> xan_let_ok(
                    (st2b(xan_vc_check_ret_value(Id2, K2, RetK, RetGuardedP, St2, ("opt " ++ al_str(Nm)))))(sf(xan_vc_prove_val_eq(st2b, Id1, K1, Id2, K2, GEq, Smap, Dmap, Nm, PolyOk, LamDepth))),
                    xan_vc_check_equiv_brs2(
                        Id1,
                        K1,
                        al_cdr(Brs2),
                        GEq,
                        RetK,
                        RetGuardedP,
                        Smap,
                        Dmap,
                        Nm,
                        PolyOk,
                        LamDepth,
                        al_wrap((VcAcc + al_at(sf, 6))),
                        al_wrap((CertAcc + al_at(sf, 7)))
                    )
                )
            end
    end.

%% For each original exit branch, symbolically run the optimized body in the same path state and prove value equality.
xan_vc_check_equiv_brs1(Brs1, Body2, Env0, GEq, RetK, RetGuardedP, Smap, Dmap, Nm, PolyOk, LamDepth, VcAcc, CertAcc) ->
    case (Brs1 =:= nil orelse Brs1 =:= []) of
        true -> [true | al_cons(VcAcc, CertAcc)];
        false ->
            B1 = al_car(Brs1),
            Id1 = al_at(B1, 0),
            K1 = al_at(B1, 1),
            St1 = al_at(B1, 2),
            xan_let_ok(
                (rrng(xan_vc_check_ret_value(Id1, K1, RetK, RetGuardedP, St1, ("orig " ++ al_str(Nm)))))(br2(xan_vc_eval_progn(Body2, Env0, xan_st_with_evs(rrng, xan_st_evs(rrng), true), GEq, RetK)), er(
                    xan_vc_check_equiv_brs2(
                        Id1,
                        K1,
                        br2,
                        GEq,
                        RetK,
                        RetGuardedP,
                        Smap,
                        Dmap,
                        Nm,
                        PolyOk,
                        LamDepth,
                        0,
                        0
                    )
                )),
                xan_vc_check_equiv_brs1(
                    al_cdr(Brs1),
                    Body2,
                    Env0,
                    GEq,
                    RetK,
                    RetGuardedP,
                    Smap,
                    Dmap,
                    Nm,
                    PolyOk,
                    LamDepth,
                    al_wrap((VcAcc + al_car(er))),
                    al_wrap((CertAcc + al_cdr(er)))
                )
            )
    end.

%% Prove behavioral equivalence between original and optimized function bodies across every narrowed requires entry pair.
xan_vc_prove_equiv_on_sts(Body1, Body2, ReqEsts, GEq, RetK, RetGuardedP, Smap, Dmap, Nm, PolyOk, VcAcc, CertAcc) ->
    case (ReqEsts =:= nil orelse ReqEsts =:= []) of
        true -> [true | al_cons(VcAcc, CertAcc)];
        false ->
            Es = al_car(ReqEsts),
            Env1 = al_car(Es),
            St1 = al_cdr(Es),
            xan_let_ok(
                (br1(xan_vc_eval_progn(Body1, Env1, St1, GEq, RetK)))(er(xan_vc_check_equiv_brs1(br1, Body2, Env1, GEq, RetK, RetGuardedP, Smap, Dmap, Nm, PolyOk, 0, 0, 0))),
                xan_vc_prove_equiv_on_sts(
                    Body1,
                    Body2,
                    al_cdr(ReqEsts),
                    GEq,
                    RetK,
                    RetGuardedP,
                    Smap,
                    Dmap,
                    Nm,
                    PolyOk,
                    al_wrap((VcAcc + al_car(er))),
                    al_wrap((CertAcc + al_cdr(er)))
                )
            )
    end.

%% Trap-equivalence reverse pass: run body-a in normal mode and re-run body-b in check mode from every exit, so every
%% runtime check body-b performs is justified by body-a (body-b never traps on an input where body-a returns).
xan_vc_equiv_trap_pass(BodyA, BodyB, ReqEsts, GEq, RetK, RetGuardedP, Nm, VcAcc, CertAcc) ->
    case (ReqEsts =:= nil orelse ReqEsts =:= []) of
        true -> [true | al_cons(VcAcc, CertAcc)];
        false ->
            Es = al_car(ReqEsts),
            Env1 = al_car(Es),
            St1 = al_cdr(Es),
            xan_let_ok(
                (er(xan_vc_equiv_trap_from(BodyA, Env1, BodyB, Env1, St1, GEq, RetK, RetGuardedP, Nm)))(),
                xan_vc_equiv_trap_pass(
                    BodyA,
                    BodyB,
                    al_cdr(ReqEsts),
                    GEq,
                    RetK,
                    RetGuardedP,
                    Nm,
                    al_wrap((VcAcc + al_car(er))),
                    al_wrap((CertAcc + al_cdr(er)))
                )
            )
    end.

%% One reverse trap pass from one entry state: body-a runs in normal mode under env-a, then body-b re-runs in check mode
%% under env-b from each of its exits (top-level bodies share one env; alpha-renamed lambda bodies keep their own).
xan_vc_equiv_trap_from(BodyA, EnvA, BodyB, EnvB, St, GEq, RetK, RetGuardedP, Nm) ->
    xan_let_ok(
        (bra(xan_vc_eval_progn(BodyA, EnvA, St, GEq, RetK)))(),
        xan_vc_equiv_trap_brs(bra, BodyB, EnvB, GEq, RetK, RetGuardedP, Nm, 0, 0)
    ).

%% Log body-a's return guard on each exit branch, then re-run body-b from it in check mode (its return guards included);
%% `ret-guarded-p` says whether that return guard exists at all (never for `def -> (values ...)` or unannotated lambdas).
xan_vc_equiv_trap_brs(Bra, BodyB, Env0, GEq, RetK, RetGuardedP, Nm, VcAcc, CertAcc) ->
    case (Bra =:= nil orelse Bra =:= []) of
        true -> [true | al_cons(VcAcc, CertAcc)];
        false ->
            B = al_car(Bra),
            xan_let_ok(
                (rr(
                    xan_vc_check_ret_value(
                        al_at(B, 0),
                        al_at(B, 1),
                        RetK,
                        RetGuardedP,
                        al_at(B, 2),
                        ("trap pass " ++ al_str(Nm))
                    )
                ))(brb(xan_vc_eval_progn(BodyB, Env0, xan_st_with_evs(rr, xan_st_evs(rr), true), GEq, RetK)), cr(xan_vc_equiv_trap_rets(brb, RetK, RetGuardedP, Nm, 0, 0))),
                xan_vc_equiv_trap_brs(
                    al_cdr(Bra),
                    BodyB,
                    Env0,
                    GEq,
                    RetK,
                    RetGuardedP,
                    Nm,
                    al_wrap((VcAcc + al_car(cr))),
                    al_wrap((CertAcc + al_cdr(cr)))
                )
            )
    end.

%% Justify the return-guard trap events of every check-mode exit branch of the re-run body.
xan_vc_equiv_trap_rets(Brs, RetK, RetGuardedP, Nm, VcAcc, CertAcc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> [true | al_cons(VcAcc, CertAcc)];
        false ->
            B = al_car(Brs),
            xan_let_ok(
                (sr(
                    xan_vc_check_ret_value(
                        al_at(B, 0),
                        al_at(B, 1),
                        RetK,
                        RetGuardedP,
                        al_at(B, 2),
                        ("trap pass " ++ al_str(Nm))
                    )
                ))(),
                xan_vc_equiv_trap_rets(
                    al_cdr(Brs),
                    RetK,
                    RetGuardedP,
                    Nm,
                    al_wrap((VcAcc + al_at(sr, 6))),
                    al_wrap((CertAcc + al_at(sr, 7)))
                )
            )
    end.

%% Set up shared symbolic parameters and deterministic uninterpreted callees to prove one rewritten defun equivalent.
xan_vc_prove_defun_equiv(D1, D2, Sig, Smap, Dmap, Vmap, Fnmap, Tsigs, Cg, Sopmap, Tmap, NormAmap) ->
    Nm = al_at(D1, 0),
    Pnames = al_at(Sig, 0),
    Pkinds = al_at(Sig, 1),
    RetK = al_at(Sig, 2),
    RetGuardedP = (not al_truthy(xan_values_kind_p(RetK))),
    Reqs = al_at(Sig, 3),
    Body1 = al_at(D1, 9),
    Body2 = al_at(D2, 9),
    FnTps = al_at(D1, 10),
    FnEps = al_at(D1, 11),
    PolyOk = case al_truthy(xan_int_k_p(RetK)) of
        true ->
            case (is_list(Body1) andalso Body1 =/= []) of
                true ->
                    case al_null(al_cdr(Body1)) of
                        true ->
                            case (is_list(Body2) andalso Body2 =/= []) of
                                true ->
                                    case al_null(al_cdr(Body2)) of
                                        true ->
                                            xan_k_check_poly_law(Pnames, xan_strip_fx_poly(al_car(Body1)), xan_strip_fx_poly(al_car(Body2)));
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
    St0 = xan_st_init(),
    Pv = xan_vc_alloc_params(Pnames, Pkinds, 0, St0, #{}, nil, nil, true),
    St1 = al_at(Pv, 0),
    Env0 = al_at(Pv, 1),
    Pids = al_at(Pv, 2),
    AdtPs = al_at(Pv, 3),
    TpBind = case (FnTps =:= nil orelse FnTps =:= []) of
        true -> nil;
        false -> xan_bind_fn_tparams(FnTps, #{})
    end,
    Tctx = al_vec([Tmap, NormAmap, TpBind, xan_mod_bind_syms(FnTps, #{}), xan_mod_bind_syms(FnEps, #{})]),
    GCt = al_vec([Smap, Dmap, Vmap, Fnmap, Tsigs, Cg, nil, Pids, nil, AdtPs, 0, Sopmap, Tctx]),
    GEq = al_vec([Smap, Dmap, Vmap, Fnmap, Tsigs, Cg, nil, Pids, nil, AdtPs, 4, Sopmap, Tctx]),
    xan_let_ok(
        (req_ests(xan_vc_assume_requires_ests(Reqs, Env0, St1, GCt)))(),
        case ('req-ests' =:= nil orelse 'req-ests' =:= []) of
            true -> al_cons(nil, ("Equivalence error in " ++ al_str(Nm) ++ ": requires precondition is unsatisfiable"));
            false ->
                xan_let_ok(
                    (p1(
                        xan_equiv_err_in(
                            Nm,
                            xan_vc_prove_equiv_on_sts(
                                Body1,
                                Body2,
                                'req-ests',
                                GEq,
                                RetK,
                                RetGuardedP,
                                Smap,
                                Dmap,
                                Nm,
                                PolyOk,
                                0,
                                0
                            )
                        )
                    ))(p2(
                        xan_equiv_err_in(
                            Nm,
                            xan_vc_equiv_trap_pass(Body2, Body1, 'req-ests', GEq, RetK, RetGuardedP, Nm, 0, 0)
                        )
                    )),
                    [true | al_cons(al_wrap((al_car(p1) + al_car(p2))), al_wrap((al_cdr(p1) + al_cdr(p2))))]
                )
        end
    ).

%% Name the function in a trap-model equivalence failure ("runtime check ..." becomes "Equivalence failed in f: ...").
xan_equiv_err_in(Nm, R) ->
    case (al_null(al_car(R)) andalso
        is_list(al_cdr(R)) andalso
        (al_len(al_cdr(R)) >= 14) andalso
        (al_sub(al_cdr(R), 0, 14) =:= "runtime check ")) of
        true -> al_cons(nil, ("Equivalence failed in " ++ al_str(Nm) ++ ": " ++ al_cdr(R)));
        false -> R
    end.

%% Verify and prove equivalence for a modified effect-polymorphic (!e) function whose original and optimized bodies are both pure.
xan_vc_prove_pure_eff_poly_equiv(D1, D2, P1, P2) ->
    Nm = al_at(D1, 0),
    Smap = al_at(P1, 0),
    Dmap = al_at(P1, 1),
    Vmap = al_at(P1, 2),
    Fnmap1 = al_at(P1, 4),
    Tsigs1 = al_at(P1, 6),
    Cg1 = al_at(P1, 7),
    Sopmap = al_at(P1, 8),
    Rec1 = al_at(P1, 9),
    Tmap = al_at(P1, 10),
    NormAmap = al_at(P1, 11),
    Allowed1 = al_at(P1, 12),
    Effects1 = al_at(P1, 13),
    Fnmap2 = al_at(P2, 4),
    Tsigs2 = al_at(P2, 6),
    Cg2 = al_at(P2, 7),
    Tmap2 = al_at(P2, 10),
    NormAmap2 = al_at(P2, 11),
    Allowed2 = al_at(P2, 12),
    Effects2 = al_at(P2, 13),
    Bnd = xan_mod_bind_syms(al_at(D1, 1), #{}),
    TpSet = xan_mod_bind_syms(al_at(D1, 10), #{}),
    EpSet = xan_mod_bind_syms(al_at(D1, 11), #{}),
    Tctx = al_vec([Tmap, NormAmap, TpSet, EpSet]),
    Tctx2 = al_vec([Tmap2, NormAmap2, TpSet, EpSet]),
    Name = al_str(Nm),
    case (al_null(al_at(D1, 11)) orelse al_truthy(al_at(D1, 12))) of
        true -> al_cons(nil, ("Equivalence failed in " ++ Name ++ ": cannot prove equivalence of modified effectful or variadic function"));
        false ->
            xan_let_ok(
                (sig(xan_try_build_tsig_core(D1, Smap, Dmap, Rec1, true)))(),
                case (sig =:= nil orelse sig =:= []) of
                    true -> al_cons(nil, ("Equivalence failed in " ++ Name ++ ": cannot prove equivalence of modified untyped effectful function"));
                    false ->
                        xan_let_ok(
                            (a__a1r(
                                case al_null(al_at(D1, 6)) of
                                    true -> [true];
                                    false ->
                                        xan_audit_expr_list(
                                            al_at(D1, 6),
                                            Bnd,
                                            ("requires of " ++ Name),
                                            Allowed1,
                                            Effects1,
                                            Dmap,
                                            Smap,
                                            Vmap,
                                            Tctx
                                        )
                                end
                            ))(a__a1e(
                                case al_null(al_at(D1, 7)) of
                                    true -> [true];
                                    false ->
                                        xan_audit_expr_list(
                                            al_at(D1, 7),
                                            al_put(Bnd, result, true),
                                            ("ensures of " ++ Name),
                                            Allowed1,
                                            Effects1,
                                            Dmap,
                                            Smap,
                                            Vmap,
                                            Tctx
                                        )
                                end
                            ), a__a1d(
                                case al_null(al_at(D1, 8)) of
                                    true -> [true];
                                    false ->
                                        xan_audit_expr_list(
                                            al_at(D1, 8),
                                            Bnd,
                                            ("decreases of " ++ Name),
                                            Allowed1,
                                            Effects1,
                                            Dmap,
                                            Smap,
                                            Vmap,
                                            Tctx
                                        )
                                end
                            ), a__a1b(xan_audit_expr_list(al_at(D1, 9), Bnd, Name, Allowed1, Effects1, Dmap, Smap, Vmap, Tctx)), a__a2b(
                                xan_audit_expr_list(
                                    al_at(D2, 9),
                                    Bnd,
                                    ("opt " ++ Name),
                                    Allowed2,
                                    Effects2,
                                    Dmap,
                                    Smap,
                                    Vmap,
                                    Tctx2
                                )
                            ), a__v1(xan_vc_verify_typed_defun(D1, sig, Smap, Dmap, Vmap, Fnmap1, Tsigs1, Cg1, Sopmap, Tmap, NormAmap)), a__v2(xan_vc_verify_typed_defun(D2, sig, Smap, Dmap, Vmap, Fnmap2, Tsigs2, Cg2, Sopmap, Tmap2, NormAmap2))),
                            xan_vc_prove_defun_equiv(D1, D2, sig, Smap, Dmap, Vmap, Fnmap1, Tsigs1, Cg1, Sopmap, Tmap, NormAmap)
                        )
                end
            )
    end.

%% Verify that a function's name, parameters, types, capabilities, and contracts are unchanged by optimization.
xan_defun_sig_equal_p(D1, D2) ->
    ((al_at(D1, 0) =:= al_at(D2, 0)) andalso
        (al_at(D1, 1) =:= al_at(D2, 1)) andalso
        (al_at(D1, 2) =:= al_at(D2, 2)) andalso
        (al_at(D1, 3) =:= al_at(D2, 3)) andalso
        (al_at(D1, 4) =:= al_at(D2, 4)) andalso
        (al_at(D1, 5) =:= al_at(D2, 5)) andalso
        (al_at(D1, 6) =:= al_at(D2, 6)) andalso
        (al_at(D1, 7) =:= al_at(D2, 7)) andalso
        (al_at(D1, 8) =:= al_at(D2, 8)) andalso
        (al_at(D1, 10) =:= al_at(D2, 10)) andalso
        (al_at(D1, 11) =:= al_at(D2, 11)) andalso
        (al_at(D1, 12) =:= al_at(D2, 12))).

%% Check signature invariance on every defun and prove semantic equivalence for every defun whose body changed.
xan_verify_opt_equiv_defuns(Ds1, Ds2, P1, P2, RwCnt, VcAcc, CertAcc) ->
    case (Ds1 =:= nil orelse Ds1 =:= []) of
        true -> al_cons(true, al_vec([RwCnt, VcAcc, CertAcc]));
        false ->
            D1 = al_car(Ds1),
            D2 = al_car(Ds2),
            Nm = al_at(D1, 0),
            case (not al_truthy(xan_defun_sig_equal_p(D1, D2))) of
                true -> xan_err_cat("Equivalence failed: signature or contract changed for ", al_str(Nm));
                false -> case (al_at(D1, 9) =:= al_at(D2, 9)) of
                    true -> xan_verify_opt_equiv_defuns(al_cdr(Ds1), al_cdr(Ds2), P1, P2, RwCnt, VcAcc, CertAcc);
                    false -> Tsigs1 = al_at(P1, 6),
                    Tsigs2 = al_at(P2, 6),
                    case (al_at(D1, 4) =:= effect) of
                        true -> xan_let_ok(
                            (eqr(xan_vc_prove_pure_eff_poly_equiv(D1, D2, P1, P2)))(),
                            xan_verify_opt_equiv_defuns(
                                al_cdr(Ds1),
                                al_cdr(Ds2),
                                P1,
                                P2,
                                al_wrap((RwCnt + 1)),
                                al_wrap((VcAcc + al_car(eqr))),
                                al_wrap((CertAcc + al_cdr(eqr)))
                            )
                        );
                        false -> case (not (maps:is_key(Nm, Tsigs1) andalso maps:is_key(Nm, Tsigs2))) of
                            true -> al_cons(nil, ("Equivalence failed in " ++ al_str(Nm) ++ ": cannot prove equivalence of modified untyped function"));
                            false -> xan_let_ok(
                                (eqr(
                                    xan_vc_prove_defun_equiv(
                                        D1,
                                        D2,
                                        maps:get(Nm, Tsigs1, nil),
                                        al_at(P1, 0),
                                        al_at(P1, 1),
                                        al_at(P1, 2),
                                        al_at(P1, 4),
                                        Tsigs1,
                                        al_at(P1, 7),
                                        al_at(P1, 8),
                                        al_at(P1, 10),
                                        al_at(P1, 11)
                                    )
                                ))(),
                                xan_verify_opt_equiv_defuns(
                                    al_cdr(Ds1),
                                    al_cdr(Ds2),
                                    P1,
                                    P2,
                                    al_wrap((RwCnt + 1)),
                                    al_wrap((VcAcc + al_car(eqr))),
                                    al_wrap((CertAcc + al_cdr(eqr)))
                                )
                            )
                        end
                    end
                end
            end
    end.

%% Verify all defuns and laws in a prepared program AST so all callees are proven total and contract-sound.
xan_verify_prepared_prog(P) ->
    Smap = al_at(P, 0),
    Dmap = al_at(P, 1),
    Vmap = al_at(P, 2),
    Defuns = al_at(P, 3),
    Fnmap = al_at(P, 4),
    Laws = al_at(P, 5),
    Tsigs = al_at(P, 6),
    Cg = al_at(P, 7),
    Sopmap = al_at(P, 8),
    Tmap = al_at(P, 10),
    NormAmap = al_at(P, 11),
    xan_let_ok(
        (vdr(
            xan_verify_all_defuns(
                Defuns,
                Smap,
                Dmap,
                Vmap,
                Fnmap,
                Tsigs,
                Cg,
                Sopmap,
                al_at(P, 9),
                Tmap,
                NormAmap,
                0,
                0,
                0
            )
        ))(),
        xan_verify_all_laws(Laws, Smap, Dmap, Vmap, Fnmap, Tsigs, Cg, Sopmap, Tmap, NormAmap, 0, 0, 0)
    ).

%% Master --equiv-orig driver: verify both original and optimized programs and certify equivalence of every rewrite.
% -spec xan_verify_opt_equiv(string(), string()) -> xan_respair().
xan_verify_opt_equiv(OrigSrc, OptSrc) ->
    xan_let_ok(
        (pr1(xan_parse_lisp(OrigSrc)))(pr2(xan_parse_lisp(OptSrc)), p1r(xan_prepare_forms(xan_t18c_erase_forms(pr1, nil))), p2r(xan_prepare_forms(xan_t18c_erase_forms(pr2, nil)))),
        begin
            P1 = p1r,
            P2 = p2r,
            Ds1 = al_at(P1, 3),
            Ds2 = al_at(P2, 3),
            case (not (al_at(P1, 0) =:= al_at(P2, 0))) of
                true -> al_cons(nil, "Equivalence failed: struct definitions differ between original and optimized");
                false -> case (not (al_at(P1, 1) =:= al_at(P2, 1))) of
                    true -> al_cons(nil, "Equivalence failed: data definitions differ between original and optimized");
                    false -> case (not (al_at(P1, 5) =:= al_at(P2, 5))) of
                        true -> al_cons(nil, "Equivalence failed: law definitions differ between original and optimized");
                        false -> case (not ((al_at(P1, 10) =:= al_at(P2, 10)) andalso (al_at(P1, 11) =:= al_at(P2, 11)))) of
                            true -> al_cons(nil, "Equivalence failed: type alias definitions differ between original and optimized");
                            false -> case (not (xan_proper_list_len(Ds1) =:= xan_proper_list_len(Ds2))) of
                                true -> al_cons(nil, "Equivalence failed: defun count differs between original and optimized");
                                false -> xan_let_ok(
                                    (vp1(xan_verify_prepared_prog(P1)))(vp2(xan_verify_prepared_prog(P2)), v(xan_verify_opt_equiv_defuns(Ds1, Ds2, P1, P2, 0, 0, 0))),
                                    al_cons(true, al_vec([xan_proper_list_len(Ds1), al_at(v, 0), al_at(v, 1), al_at(v, 2)]))
                                )
                            end
                        end
                    end
                end
            end
        end
    ).

%% Prove every good (orig . opt) equivalence pair and reject every bad one: nil when all hold, else the first
%% failure, "<tag><n> failed: <reason>" for the n-th good pair or bad-msg for an accepted bad pair.
% local
% -spec xan_st_equiv_suite_fail(list(any()), list(any()), string(), string(), integer()) -> any().
xan_st_equiv_suite_fail(Good, Bad, Tag, BadMsg, N) ->
    case (is_list(Good) andalso Good =/= []) of
        true -> R = xan_verify_opt_equiv(al_car(al_car(Good)), al_cdr(al_car(Good))),
        case al_truthy(al_car(R)) of
            true -> xan_st_equiv_suite_fail(al_cdr(Good), Bad, Tag, BadMsg, al_wrap((N + 1)));
            false -> (Tag ++ al_str(N) ++ " failed: " ++ al_str(al_cdr(R)))
        end;
        false -> case (Bad =:= nil orelse Bad =:= []) of
            true -> nil;
            false -> case al_truthy(al_car(xan_verify_opt_equiv(al_car(al_car(Bad)), al_cdr(al_car(Bad))))) of
                true -> BadMsg;
                false -> xan_st_equiv_suite_fail(nil, al_cdr(Bad), Tag, BadMsg, N)
            end
        end
    end.

%% Summarize an equivalence suite's passing counts as " equiv_valid=G/G equiv_bad_rejected=B/B".
% local
% -spec xan_st_equiv_counts(list(any()), list(any())) -> string().
xan_st_equiv_counts(Good, Bad) ->
    G = al_str(xan_proper_list_len(Good)),
    B = al_str(xan_proper_list_len(Bad)),
    (" equiv_valid=" ++ G ++ "/" ++ G ++ " equiv_bad_rejected=" ++ B ++ "/" ++ B).

%% Summarize a passing positive suite's verifier counts as "defuns=D specs=S vcs=V".
% local
% -spec xan_st_vstats(any()) -> string().
xan_st_vstats(V) ->
    ("defuns=" ++ al_str(al_at(V, 0)) ++ " specs=" ++ al_str(al_at(V, 1)) ++ " vcs=" ++ al_str(al_at(V, 3))).

%% Summarize an all-rejected negative suite as "rejected=N/M".
% local
% -spec xan_st_rej_count(any(), xan_strlist()) -> string().
xan_st_rej_count(BadR, Srcs) ->
    ("rejected=" ++ al_str(al_cdr(BadR)) ++ "/" ++ al_str(xan_proper_list_len(Srcs))).

%% Print a [PASS]/[FAIL] self-test result line and return its boolean outcome.
% !caps: !io
xan_st_report(Name, Pass, Detail) ->
    print(
        (case al_truthy(Pass) of
            true -> "[PASS] ";
            false -> "[FAIL] "
        end ++ Name ++ " -- " ++ Detail)
    ),
    Pass.

%% Assert that every adversarial source program in a list is rejected by xan-verify-source.
% -spec xan_st_all_rejected(xan_strlist(), integer()) -> xan_respair().
xan_st_all_rejected(Srcs, Idx) ->
    case (Srcs =:= nil orelse Srcs =:= []) of
        true -> al_cons(true, Idx);
        false ->
            R = xan_verify_source(al_car(Srcs)),
            case al_null(al_car(R)) of
                true -> xan_st_all_rejected(al_cdr(Srcs), al_wrap((Idx + 1)));
                false -> al_cons(nil, ("case #" ++ al_str(Idx) ++ " unexpectedly PASSED: " ++ al_car(Srcs)))
            end
    end.

%% Assert that the direct CG candidate shares the kernel's exact arithmetic and indexing.
% local
% -spec xan_st_direct_cg() -> boolean().
xan_st_direct_cg() ->
    Big = 1152921504606846976,
    H1 = [Big | [al_cons(0, 1), al_cons(1, -2)]],
    H2 = [(1 - Big) | [al_cons(0, -1), al_cons(1, 2)]],
    ZeroSum = al_cons((0 - Big), al_cdr(H2)),
    Hyps = [H1, xan_lin_const(0), H2],
    Cert = xan_s_quick_cg(Hyps),
    case (not (Cert =:= nil orelse Cert =:= [])) of
        true ->
            case al_truthy(xan_k_check_refutation(Hyps, nil, nil, #{}, Cert, 0)) of
                true ->
                    case al_null(xan_s_quick_cg([H1, ZeroSum])) of
                        true ->
                            case (not al_truthy(xan_k_check_refutation([H1, xan_lin_const(0), ZeroSum], nil, nil, #{}, Cert, 0))) of
                                true ->
                                    xan_k_check_refutation([xan_lin_const(Big)], nil, nil, #{}, xan_s_quick_cg([xan_lin_const(Big)]), 0);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Reference direction dedup with exact structural map keys: the specification `xan-s-dedup-active` must match.
% local
% -spec xan_st_ref_dedup(list(any()), any(), list(any())) -> any().
xan_st_ref_dedup(Act, Best, KeyOrder) ->
    case (Act =:= nil orelse Act =:= []) of
        true -> al_cons(nil, xan_list_map(fun(K) -> maps:get(K, Best, nil) end, lists:reverse(KeyOrder)));
        false ->
            Item = al_car(Act),
            Lin = al_cdr(Item),
            Key = al_cdr(Lin),
            Opp = maps:get(xan_lin_neg_coeffs(Key, nil), Best, nil),
            case ((not (Opp =:= nil orelse Opp =:= [])) andalso ((al_car(Lin) + al_car(al_cdr(Opp))) > 0)) of
                true -> [al_cons(Item, Opp)];
                false ->
                    Prev = maps:get(Key, Best, nil),
                    case (Prev =:= nil orelse Prev =:= []) of
                        true -> xan_st_ref_dedup(al_cdr(Act), al_put(Best, Key, Item), al_cons(Key, KeyOrder));
                        false -> case (al_car(Lin) > al_car(al_cdr(Prev))) of
                            true -> xan_st_ref_dedup(al_cdr(Act), al_put(Best, Key, Item), KeyOrder);
                            false -> xan_st_ref_dedup(al_cdr(Act), Best, KeyOrder)
                        end
                    end
            end
    end.

%% Reference equality-pair search with exact structural map keys: the specification `xan-s-find-eq-pairs` must match.
% local
% -spec xan_st_ref_eq_pairs(list(any()), any(), list(any())) -> list(any()).
xan_st_ref_eq_pairs(Act, Tbl, Eqs) ->
    case (Act =:= nil orelse Act =:= []) of
        true -> Eqs;
        false ->
            It = al_car(Act),
            Lin = al_cdr(It),
            Hit = maps:get(xan_lin_neg_coeffs(al_cdr(Lin), nil), Tbl, nil),
            case ((not (Hit =:= nil orelse Hit =:= [])) andalso ((al_car(Lin) + al_car(al_cdr(Hit))) == 0)) of
                true -> xan_st_ref_eq_pairs(al_cdr(Act), Tbl, al_cons(al_cons(It, Hit), Eqs));
                false -> xan_st_ref_eq_pairs(al_cdr(Act), al_put(Tbl, al_cdr(Lin), It), Eqs)
            end
    end.

%% Next state of the self-test's deterministic linear congruential generator (31-bit).
% local
% -spec xan_st_lcg(integer()) -> integer().
xan_st_lcg(X) ->
    (al_wrap((al_wrap((X * 1103515245)) + 12345)) band 2147483647).

%% Pseudo-random nonzero coefficient: mostly small, sometimes 2^62 (forcing the structural fallback path).
% local
% -spec xan_st_rand_coeff(integer()) -> any().
xan_st_rand_coeff(X) ->
    K = al_mod((X bsr 8), 9),
    case (K =:= 0) of
        true -> case ((X band 1) =:= 0) of
            true -> 4611686018427387904;
            false -> -4611686018427387904
        end;
        false -> case (K < 5) of
            true -> al_wrap((K - 5));
            false -> al_wrap((K - 4))
        end
    end.

%% Pseudo-random canonical coefficient vector over term IDs 0..4 (ascending, nonzero), never empty.
% local
% -spec xan_st_rand_cs(integer(), integer(), list(any())) -> list(any()).
xan_st_rand_cs(X, V, Acc) ->
    case (V > 4) of
        true -> case (Acc =:= nil orelse Acc =:= []) of
            true -> [al_cons(2, 1)];
            false -> lists:reverse(Acc)
        end;
        false -> case (((X bsr (al_wrap((V + 3)) band 63)) band 1) =:= 1) of
            true -> xan_st_rand_cs(
                xan_st_lcg(X),
                al_wrap((V + 1)),
                al_cons(al_cons(V, xan_st_rand_coeff(xan_st_lcg(X))), Acc)
            );
            false -> xan_st_rand_cs(X, al_wrap((V + 1)), Acc)
        end
    end.

%% Pseudo-random active rows (idx . (c0 . cs)) dense in repeated and opposite directions.
% local
% -spec xan_st_rand_rows(integer(), integer(), integer(), list(any())) -> list(any()).
xan_st_rand_rows(X, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            X1 = xan_st_lcg(X),
            xan_st_rand_rows(
                xan_st_lcg(X1),
                al_wrap((I + 1)),
                N,
                al_cons([I | al_cons(al_wrap((al_mod((X1 bsr 5), 7) - 3)), xan_st_rand_cs(X1, 0, nil))], Acc)
            )
    end.

%% Compare the table-based dedup and equality search against the structural references on many random batches.
% local
% -spec xan_st_dedup_matches_ref(integer(), integer()) -> boolean().
xan_st_dedup_matches_ref(Seed, K) ->
    case (K =< 0) of
        true -> true;
        false ->
            Rows = xan_st_rand_rows(Seed, 0, al_wrap((1 + al_mod(Seed, 100))), nil),
            Mixes = xan_s_make_mixes(al_mod(Seed, 6)),
            D = xan_s_dedup_active(Rows, Mixes),
            Ref = xan_st_ref_dedup(Rows, #{}, nil),
            case ((D =:= Ref) andalso
                (xan_s_find_eq_pairs(Rows, Mixes) =:= xan_st_ref_eq_pairs(Rows, #{}, nil)) andalso
                ((not al_null(al_car(D))) orelse
                    (xan_s_find_eq_pairs(al_cdr(D), Mixes) =:= xan_st_ref_eq_pairs(al_cdr(D), #{}, nil)))) of
                true -> xan_st_dedup_matches_ref(xan_st_lcg(al_wrap((Seed + K))), al_wrap((K - 1)));
                false -> nil
            end
    end.

%% Exercise the solver's direction hashing, exact structural fallback, open-addressing dedup against a structural
%% reference, normalization watermark, and first-contradiction bank indexing.
% local
% -spec xan_st_solver_keys() -> boolean().
xan_st_solver_keys() ->
    Vmax = xan_fx_max(),
    Unit = al_cdr(xan_lin_var(Vmax)),
    Nonunit = [al_cons(0, 1152921504606846976)],
    Mixed = [al_cons(0, -1), al_cons(1, 1)],
    Same = [al_cons(0, -1), al_cons(1, -1)],
    Edge = [al_cons(7, -1099511627775), al_cons(1099511627775, 1)],
    Wide = [al_cons(7, -1), al_cons(1099511627776, 1)],
    Hyps = [xan_lin_var(0), xan_lin_const(7), xan_lin_const(8)],
    Mx = xan_s_make_mixes(3),
    First = xan_s_load_hyps(Hyps, 0, Mx, nil),
    Large = 1152921504606846977,
    Pos = [0 | al_cons(Large, Mixed)],
    Neg = [1 | al_cons((0 - Large), xan_lin_neg_coeffs(Mixed, nil))],
    Loose = [1 | al_cons((-1 - Large), al_cdr(al_cdr(Neg)))],
    Hm = xan_s_cs_hash(Mixed, Mx, 0),
    Bp = [2 | al_cons(0, Nonunit)],
    Bq = [3 | al_cons(1, xan_lin_neg_coeffs(Nonunit, nil))],
    Ra = [4 | al_cons(-5, Mixed)],
    Rb = [5 | al_cons(-6, Same)],
    Rc = [6 | al_cons(-1, Mixed)],
    Rn = [7 | al_cons(6, xan_lin_neg_coeffs(Mixed, nil))],
    Row = [0 | [1 | [al_cons(0, 2), al_cons(1, 2)]]],
    N0 = xan_s_gcd_norm_loop([Row], #{}, 1, nil, nil, 0),
    N1 = xan_s_gcd_norm_loop([Row], #{}, 1, nil, nil, 1),
    case (xan_s_find_eq_pairs([Pos, Neg], Mx) =:= [al_cons(Neg, Pos)]) of
        true ->
            case al_null(xan_s_find_eq_pairs([Pos, Loose], Mx)) of
                true ->
                    case al_null(xan_s_cs_hash(Unit, Mx, 0)) of
                        true ->
                            case al_null(xan_s_cs_hash(Nonunit, Mx, 0)) of
                                true ->
                                    case al_null(xan_s_cs_hash(Wide, Mx, 0)) of
                                        true ->
                                            case is_number(xan_s_cs_hash(Edge, Mx, 0)) of
                                                true ->
                                                    case is_number(Hm) of
                                                        true ->
                                                            case (xan_s_cs_hash(xan_lin_neg_coeffs(Mixed, nil), Mx, 0) =:= al_wrap((0 - Hm))) of
                                                                true ->
                                                                    case (xan_s_cs_hash(Mixed, xan_s_make_mixes(0), 0) =:= Hm) of
                                                                        true ->
                                                                            case (not (xan_s_cs_hash(Same, Mx, 0) =:= Hm)) of
                                                                                true ->
                                                                                    case al_truthy(xan_s_cs_neg_p(Mixed, xan_lin_neg_coeffs(Mixed, nil))) of
                                                                                        true ->
                                                                                            case (not al_truthy(xan_s_cs_neg_p(Mixed, Same))) of
                                                                                                true ->
                                                                                                    case (not al_truthy(xan_s_cs_eq_p(Mixed, [al_cons(0, -1)]))) of
                                                                                                        true ->
                                                                                                            case (xan_s_table_size(4, 8) =:= 8) of
                                                                                                                true ->
                                                                                                                    case (xan_s_table_size(5, 8) =:= 16) of
                                                                                                                        true ->
                                                                                                                            case (xan_s_dedup_active(nil, Mx) =:= [nil]) of
                                                                                                                                true ->
                                                                                                                                    case (xan_s_dedup_active([Bp, Bq], Mx) =:= [al_cons(Bq, Bp)]) of
                                                                                                                                        true ->
                                                                                                                                            case (xan_s_dedup_active([Ra, Rb, Rc], Mx) =:= [nil | [Rc, Rb]]) of
                                                                                                                                                true ->
                                                                                                                                                    case (xan_s_dedup_active([Ra, Rn], Mx) =:= [al_cons(Rn, Ra)]) of
                                                                                                                                                        true ->
                                                                                                                                                            case (xan_s_count_signs_fused(
                                                                                                                                                                [Ra, Rb, [8 | [0 | [al_cons(9, 1)]]], [9 | [0 | [al_cons(9, -1)]]]],
                                                                                                                                                                nil,
                                                                                                                                                                al_vec(lists:duplicate(3, 0)),
                                                                                                                                                                #{},
                                                                                                                                                                nil
                                                                                                                                                            ) =:= 0) of
                                                                                                                                                                true ->
                                                                                                                                                                    case (xan_s_count_signs_fused(
                                                                                                                                                                        [[8 | [0 | [al_cons(1, 1), al_cons(9, 1)]]], [9 | [0 | [al_cons(1, -1), al_cons(9, 1)]]]],
                                                                                                                                                                        nil,
                                                                                                                                                                        al_vec(lists:duplicate(3, 0)),
                                                                                                                                                                        #{},
                                                                                                                                                                        nil
                                                                                                                                                                    ) =:= 9) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case al_truthy(xan_st_dedup_matches_ref(12345, 64)) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case (al_at(N0, 3) =:= [['div', 0, 2]]) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case (al_at(N0, 4) =:= [[1 | [1 | [al_cons(0, 1), al_cons(1, 1)]]]]) of
                                                                                                                                                                                                true ->
                                                                                                                                                                                                    case (al_at(N1, 2) =:= 1) of
                                                                                                                                                                                                        true ->
                                                                                                                                                                                                            case (al_at(N1, 4) =:= [Row]) of
                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                    case (al_car(First) =:= 1) of
                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                            case al_truthy(xan_k_check_refutation(Hyps, nil, nil, #{}, [cg, nil, al_car(First)], 0)) of
                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                    xan_st_direct_cg();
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
    end.

%% Test 1: Independent Kernel Forgery Rejection (direct attacks on xan-k-check-*)
% !caps: !io
xan_st_kernel_forgeries() ->
    Terms0 = al_put(al_put(al_put(#{}, 0, al_vec([var, "x", int])), 1, al_vec([var, "y", int])), 2, al_vec([mul, 0, 1])),
    Terms1 = al_put(al_put(al_put(al_put(Terms0, 3, al_vec([var, "v", i64vec])), 4, al_vec([app, vlen, [3], int])), 5, al_vec([app, al_cons(vset, i64vec), [3, 0, 1], i64vec])), 6, al_vec([app, al_cons(vref, i64vec), [5, 0], int])),
    H0 = xan_lin_var_c(0, -1),
    H1 = xan_lin_var_c(1, -1),
    H2 = xan_lin_add(xan_lin_var(0), xan_lin_const(-10)),
    Hyps = [H0, H1, H2],
    Terms2 = al_put(al_put(al_put(al_put(Terms1, 7, al_vec([var, "f", float])), 8, al_vec([var, "fv", f32vec])), 9, al_vec([app, al_cons(vset, f32vec), [8, 0, 7], f32vec])), 10, al_vec([app, al_cons(vref, f32vec), [9, 0], float])),
    Forged = [
        xan_k_check_refutation(
            Hyps,
            nil,
            nil,
            Terms1,
            [cg, [[comb, [al_cons(0, -1), al_cons(2, -1)]]], 3],
            0
        ),
        xan_k_check_refutation(Hyps, nil, nil, Terms1, [cg, [[comb, [al_cons(0, 0)]]], 3], 0),
        xan_k_check_refutation(Hyps, nil, nil, Terms1, [cg, [[comb, [al_cons(99, 1)]]], 3], 0),
        xan_k_check_refutation(Hyps, nil, nil, Terms1, [cg, [['div', 0, 2]], 3], 0),
        xan_k_check_refutation(Hyps, nil, nil, Terms1, [cg, [['div', 0, 0]], 3], 0),
        xan_k_check_refutation(Hyps, nil, nil, Terms1, [cg, [['div', 0, -1]], 3], 0),
        xan_k_check_refutation(Hyps, nil, nil, Terms1, [cg, nil, 0], 0),
        xan_k_check_refutation(Hyps, nil, nil, Terms1, [cg, [[mccormick, 0, 0, 1]], 3], 0),
        xan_k_check_refutation(Hyps, nil, nil, Terms1, [cg, [['mul-sq', 2]], 3], 0),
        xan_k_check_refutation(
            Hyps,
            nil,
            nil,
            Terms1,
            [split, xan_lin_var(3), 0, [cg, nil, 0], [cg, nil, 0]],
            0
        ),
        xan_k_check_refutation(Hyps, [al_cons(0, 1)], nil, Terms1, ['teq-contra', 0, 1, [hyp]], 0),
        xan_k_check_teq(
            Hyps,
            nil,
            Terms1,
            ['vec-ref-set-same', [refl, 0], 4, [cg, nil, 0], [cg, nil, 0]],
            6,
            1,
            0
        ),
        xan_k_check_poly_law([x, y], ['+', ['*', x, y], 1], ['+', ['*', x, y], 2]),
        xan_k_check_poly_law([true], true, true),
        xan_k_check_poly_law([x, x], x, x),
        xan_k_check_poly_law([x], ['let', [['+', 99]], ['+', 1, 2]], 3),
        xan_k_check_refutation(Hyps, nil, nil, Terms1, [cg, nil, 100000000000000000000], 0),
        xan_k_check_refutation(Hyps, nil, nil, Terms1, [cg, al_cons(['div', 0, 2], 99), 0], 0),
        xan_k_check_teq(Hyps, nil, Terms2, ['eq-from-lin', [cg, nil, 0], [cg, nil, 0]], 0, 7, 0),
        xan_k_check_teq(
            Hyps,
            nil,
            Terms2,
            [
                'vec-ref-set-same',
                [refl, 0],
                4,
                [cg, [[comb, [al_cons(0, 1)]]], 3],
                [cg, [[comb, [al_cons(0, 1)]]], 3]
            ],
            10,
            7,
            0
        ),
        xan_k_check_refutation(
            nil,
            nil,
            [al_cons(0, 1)],
            Terms1,
            ['teq-contra', 100000000000000000000, 1, [refl, 1]],
            0
        ),
        (not (xan_lin_coeff([al_cons(0, 1)], 100000000000000000000) == 0)),
        al_null(xan_lin_merge_coeffs([al_cons(0, 1)], [al_cons(100000000000000000000, 1)], nil))
    ],
    HOdd1 = xan_lin_add(xan_lin_var_c(0, 2), xan_lin_const(-1)),
    HOdd2 = xan_lin_add(xan_lin_var_c(0, -2), xan_lin_const(1)),
    ValidCg = xan_k_check_refutation(
        [HOdd1, HOdd2],
        nil,
        nil,
        Terms1,
        [cg, [['div', 0, 2], ['div', 1, 2], [comb, [al_cons(2, 1), al_cons(3, 1)]]], 4],
        0
    ),
    ValidD3 = xan_k_check_poly_law([x, y], ['*', y, ['+', x, ['*', x, x]]], ['*', ['+', x, ['*', x, x]], y]),
    AllRej = case al_truthy(xan_list_all_p(fun(R) -> (R =:= nil orelse R =:= []) end, Forged)) of
        true ->
            case al_truthy(ValidCg) of
                true ->
                    case al_truthy(ValidD3) of true -> xan_st_solver_keys(); false -> nil end;
                false -> nil
            end;
        false -> nil
    end,
    xan_st_report(
        "kernel-forgeries-rejected",
        AllRej,
        case al_truthy(AllRej) of
            true -> ("rejected=" ++ al_str(xan_proper_list_len(Forged)) ++ "/" ++ al_str(xan_proper_list_len(Forged)) ++ " valid_cg=t valid_deg3=t");
            false -> "a forged certificate was accepted or valid proof failed"
        end
    ).

%% Test 2: Contracts (clamp, abs, max2, half-nonneg, plet, vectors, lists, fdiv-neg, fxshl)
% !caps: !io
xan_st_contracts() ->
    Src = ("(def clamp ((x i64) (lo i64) (hi i64)) -> i64\n" ++ "  (requires (<= lo hi))\n" ++ "  (ensures (and (>= result lo) (<= result hi)))\n" ++ "  (if (< x lo) lo (if (> x hi) hi x)))\n" ++ "(def abs-val ((x i64)) -> i64\n" ++ "  (requires (> x -1152921504606846976))\n" ++ "  (ensures (>= result 0))\n" ++ "  (if (< x 0) (- 0 x) x))\n" ++ "(def max2 ((a i64) (b i64)) -> i64\n" ++ "  (ensures (and (>= result a) (>= result b)))\n" ++ "  (if (>= a b) a b))\n" ++ "(def half-nonneg ((n i64)) -> i64\n" ++ "  (requires (>= n 0))\n" ++ "  (ensures (>= result 0))\n" ++ "  (/ n 2))\n" ++ "(def div-neg-const () -> i64\n" ++ "  (ensures (and (= result -4) (= (mod 7 -2) -1)))\n" ++ "  (/ 7 -2))\n" ++ "(def plet-contract ((x i64)) -> i64\n" ++ "  (requires (< x 1152921504606846975))\n" ++ "  (ensures (= result (let ((x 1) (y x)) (+ x y))))\n" ++ "  (let ((x 1) (y x)) (+ x y)))\n" ++ "(def sum-empty ((v i64-vec)) -> i64\n" ++ "  (requires (= (i64-vec-len v) 0))\n" ++ "  (ensures (= result 0))\n" ++ "  (i64-vec-sum v))\n" ++ "(def u8-sum-ok ((v u8-vec)) -> i64\n" ++ "  (ensures (>= result 0))\n" ++ "  (u8-vec-sum v))\n" ++ "(def fxshl-ok ((x i64)) -> i64\n" ++ "  (requires (and (>= x -1000) (<= x 1000)))\n" ++ "  (ensures (= result (* x 4)))\n" ++ "  (fxshl x 2))\n" ++ "(def make-len ((n i64)) -> i64\n" ++ "  (requires (and (>= n 0) (<= n 33554432)))\n" ++ "  (ensures (= result n))\n" ++ "  (i64-vec-len (i64-vec-make n 7)))\n" ++ "(def wide-vec-len () -> i64\n" ++ "  (ensures (= result 1))\n" ++ "  (i64-vec-len (i64-vec-set (i64-vec-make 1 9223372036854775807) 0 -9223372036854775808)))\n" ++ "(def set-len ((v i64-vec) (i i64) (x i64)) -> i64\n" ++ "  (requires (and (>= i 0) (< i (i64-vec-len v)) (>= x -1000) (<= x 1000)))\n" ++ "  (ensures (= result (i64-vec-len v)))\n" ++ "  (i64-vec-len (i64-vec-set v i x)))\n" ++ "(def ref-set-same ((v i64-vec) (x i64)) -> i64\n" ++ "  (requires (and (> (i64-vec-len v) 0) (>= x -1000) (<= x 1000)))\n" ++ "  (ensures (= result x))\n" ++ "  (i64-vec-ref (i64-vec-set v 0 x) 0))\n" ++ "(def list-nonneg ((xs (list i64))) -> i64\n" ++ "  (ensures (>= result 0))\n" ++ "  (length xs))\n" ++ "(def list-empty-len ((xs (list i64))) -> i64\n" ++ "  (requires (null xs))\n" ++ "  (ensures (= result 0))\n" ++ "  (len xs))\n" ++ "(def safe-div-mod ((a i64) (d i64)) -> i64\n" ++ "  (requires (> d 0))\n" ++ "  (ensures (and (>= result 0) (< result d)))\n" ++ "  (mod a d))\n" ++ "(def thread-arith ((x i64)) -> i64\n" ++ "  (requires (and (>= x 0) (<= x 1000)))\n" ++ "  (ensures (= result (+ (* x 2) 2)))\n" ++ "  (->> x (+ 1) (* 2)))\n" ++ "(def thread-hygiene ((__th_1 i64)) -> i64\n" ++ "  (requires (and (>= __th_1 0) (<= __th_1 1000)))\n" ++ "  (ensures (= result (+ __th_1 3)))\n" ++ "  (->> __th_1 (+ 1) (+ 2)))\n" ++ "(def thread-inline-ref ((x i64 (and (->> x (<= 0)) (<= x 1000)))) -> (i64 (->> result (<= 2)))\n" ++ "  (->> x (+ 2)))\n" ++ "(def vec-lit-let () -> i64 (ensures (= result 1)) (let ((v #(1 2))) 1))\n" ++ "(def vec-lit-len () -> i64 (ensures (= result 2)) (len #(1 2)))\n" ++ "(def vec-lit-form-len () -> i64 (ensures (= result 2)) (len (__xa_vec_lit 1 \"a\")))\n" ++ "(def vec-lit-empty-len () -> i64 (ensures (= result 0)) (length #()))\n"),
    R = xan_verify_source(Src),
    xan_st_report(
        "contracts-lia-vec-div",
        al_car(R),
        case al_truthy(al_car(R)) of
            true -> (xan_st_vstats(al_cdr(R)) ++ " kernel_certs=" ++ al_str(al_at(al_cdr(R), 4)));
            false -> al_cdr(R)
        end
    ).

%% Test 3: ADTs, Structural Induction, Recursive Decreases, Non-Linear McCormick & Lex Decreases
% !caps: !io
xan_st_rec_adt() ->
    Src = ("(data Expr (Lit (n i64)) (Add (a Expr) (b Expr)))\n" ++ "(def eval-expr ((e Expr)) -> i64\n" ++ "  (ensures (and (>= result -1000000) (<= result 1000000)))\n" ++ "  (match e\n" ++ "    ((Lit n) (if (< n -1000000) -1000000 (if (> n 1000000) 1000000 n)))\n" ++ "    ((Add a b) (let ((s (+ (eval-expr a) (eval-expr b))))\n" ++ "                 (if (< s -1000000) -1000000 (if (> s 1000000) 1000000 s))))))\n" ++ "(def size-expr ((e Expr)) -> i64\n" ++ "  (ensures (and (>= result 1) (<= result 1000000)))\n" ++ "  (match e\n" ++ "    ((Lit _) 1)\n" ++ "    ((Add a b) (let ((s (+ 1 (+ (size-expr a) (size-expr b)))))\n" ++ "                 (if (> s 1000000) 1000000 s)))))\n" ++ "(def is-lit ((e Expr)) -> i64\n" ++ "  (match e ((Lit _) 1) (t 0)))\n" ++ "(def is-add ((e Expr)) -> i64\n" ++ "  (match e ((Add _ _) 1) (else 0)))\n" ++ "(def sum-to ((n i64)) -> i64\n" ++ "  (requires (and (>= n 0) (<= n 1000000)))\n" ++ "  (decreases n)\n" ++ "  (ensures (and (>= result 0) (<= result (* n 1000000))))\n" ++ "  (if (= n 0) 0 (+ n (sum-to (- n 1)))))\n" ++ "(def double-down ((n i64)) -> i64\n" ++ "  (requires (and (>= n 0) (<= n 1000000000)))\n" ++ "  (decreases n)\n" ++ "  (ensures (= result (* 2 n)))\n" ++ "  (if (<= n 0) 0 (+ 2 (double-down (- n 1)))))\n" ++ "(def fact ((n i64)) -> i64\n" ++ "  (requires (and (>= n 0) (<= n 20)))\n" ++ "  (decreases n)\n" ++ "  (ensures (and (>= result 1) (<= result 1000000000)))\n" ++ "  (if (<= n 0) 1 (let ((p (* n (fact (- n 1))))) (if (> p 1000000000) 1000000000 p))))\n" ++ "(def lex-down ((m i64) (n i64)) -> i64\n" ++ "  (requires (and (>= m 0) (>= n 0)))\n" ++ "  (decreases m n)\n" ++ "  (ensures (>= result 0))\n" ++ "  (if (= m 0)\n" ++ "    (if (= n 0) 0 (lex-down 0 (- n 1)))\n" ++ "    (if (= n 0) (lex-down (- m 1) 5) (lex-down m (- n 1)))))\n" ++ "(def sq-nonneg ((x i64)) -> i64\n" ++ "  (requires (and (>= x -100000000) (<= x 100000000)))\n" ++ "  (ensures (>= result 0))\n" ++ "  (* x x))\n" ++ "(data Nat (Z) (S (n Nat)))\n" ++ "(def nat-lex ((a Nat) (b Nat)) -> i64\n" ++ "  (ensures (and (>= result 0) (<= result 1000000)))\n" ++ "  (match a\n" ++ "    (Z (match b (Z 0) ((S b1) (let ((r (+ 1 (nat-lex (Z) b1)))) (if (> r 1000000) 1000000 r)))))\n" ++ "    ((S a1) (let ((r (+ 1 (nat-lex a1 (S b))))) (if (> r 1000000) 1000000 r)))))\n" ++ "(def nl-rsum14 ((v1 i64) (v2 i64) (v3 i64) (v4 i64) (v5 i64) (v6 i64) (v7 i64)\n" ++ "                (v8 i64) (v9 i64) (v10 i64) (v11 i64) (v12 i64) (v13 i64) (v14 i64)) -> i64\n" ++ "  (requires (and (>= v1 0) (>= v2 0) (>= v3 0) (>= v4 0) (>= v5 0) (>= v6 0) (>= v7 0)\n" ++ "                 (>= v8 0) (>= v9 0) (>= v10 0) (>= v11 0) (>= v12 0) (>= v13 0) (>= v14 0)\n" ++ "                 (<= (+ v1 (+ v2 (+ v3 (+ v4 (+ v5 (+ v6 (+ v7 (+ v8 (+ v9 (+ v10 (+ v11 (+ v12 (+ v13 v14))))))))))))) 5)))\n" ++ "  (ensures (<= (* v1 v2) 25))\n" ++ "  (* v1 v2))\n"),
    R = xan_verify_source(Src),
    BadRecs = [
        "(def buggy-rec ((n i64)) -> i64 (requires (>= n 0)) (decreases n) (ensures (>= result 0)) (if (= n 0) 0 (+ n (buggy-rec (- n 2)))))",
        "(def no-dec ((n i64)) -> i64 (requires (>= n 0)) (ensures (>= result 0)) (if (= n 0) 0 (no-dec (- n 1))))",
        "(def bad-lex ((m i64) (n i64)) -> i64 (requires (and (>= m 0) (>= n 0))) (decreases m n) (ensures (>= result 0)) (if (= m 0) 0 (bad-lex m (+ n 1))))",
        "(def mut-a ((n i64)) -> i64 (requires (>= n 0)) (ensures (>= result 0)) (if (= n 0) 0 (mut-b (- n 1)))) (def mut-b ((n i64)) -> i64 (requires (>= n 0)) (ensures (>= result 0)) (if (= n 0) 0 (mut-a (- n 1))))",
        "(def mut-nc-a ((n i64)) -> i64 (mut-nc-b n)) (def mut-nc-b ((n i64)) -> i64 (mut-nc-a n))",
        "(data PN (PZ) (PS (n PN))) (def ping-pong ((a PN) (b PN)) -> i64 (ensures (= result 0)) (match a ((PS a1) (ping-pong a1 (PS b))) (PZ (match b ((PS b1) (ping-pong (PS a) b1)) (PZ 0)))))",
        "(def lex-leak ((m i64) (n i64)) -> i64 (requires (and (>= m 0) (>= n 0))) (decreases m n) (ensures (= result 999)) (if (= m 0) 999 (progn (lex-leak (- m 1) 5) 0)))",
        "(def self-req ((n i64)) -> i64 (requires (= (self-req n) 999)) (decreases n) (ensures (= result 999)) (if (= n 0) 0 (self-req (- n 1))))",
        "(def self-ens ((n i64)) -> i64 (requires (>= n 0)) (decreases n) (ensures (and (>= result 0) (= (self-ens n) result))) (if (= n 0) 0 (self-ens (- n 1))))",
        "(def recf ((n i64)) -> i64 (requires (>= n 0)) (decreases n) (ensures (>= result 0)) (if (= n 0) 0 (recf (- n 1)))) (law recf (n) (recf n) 0)"
    ],
    Br = xan_st_all_rejected(BadRecs, 0),
    Ok = case al_truthy(al_car(R)) of true -> al_car(Br); false -> nil end,
    xan_st_report(
        "adt-rec-decreases-nonlinear",
        Ok,
        case al_truthy(Ok) of
            true -> V = al_cdr(R),
            ("specs=" ++ al_str(al_at(V, 1)) ++ " vcs=" ++ al_str(al_at(V, 3)) ++ " kernel_certs=" ++ al_str(al_at(V, 4)) ++ " bad_rec_rejected=" ++ al_str(al_cdr(Br)));
            false -> case al_null(al_car(R)) of
                true -> al_cdr(R);
                false -> al_cdr(Br)
            end
        end
    ).

%% A diamond into a singleton recursive component must keep its callers
%% acyclic. A cycle closed through a contract must still be rejected.
% !caps: !io
xan_st_call_graph() ->
    Diamond = xan_verify_source(("(def entry ((n i64)) -> i64 (requires (>= n 0)) (ensures (= result 0)) (if (= n 0) (left n) (right n)))\n" ++ "(def right ((n i64)) -> i64 (requires (>= n 0)) (ensures (= result 0)) (leaf n))\n" ++ "(def left ((n i64)) -> i64 (requires (>= n 0)) (ensures (= result 0)) (leaf n))\n" ++ "(def leaf ((n i64)) -> i64 (requires (>= n 0)) (decreases n) (ensures (= result 0)) (if (= n 0) 0 (leaf (- n 1))))")),
    Mutual = xan_verify_source(("(def entry ((n i64)) -> i64 (requires (= (middle n) n)) n)\n" ++ "(def leaf ((n i64)) -> i64 (entry n))\n" ++ "(def middle ((n i64)) -> i64 (leaf n))")),
    Self = xan_verify_source("(def entry ((n i64)) -> i64 (decreases n) (ensures (= (entry n) result)) n)"),
    Untyped = xan_verify_source("(def first (n) (second n)) (def second (n) (first n))"),
    Direct = xan_verify_source("(def direct (n) (progn (next n) (direct n))) (def next (n) (leaf n)) (def leaf (n) n)"),
    Ok = case al_truthy(al_car(Diamond)) of
        true ->
            case (al_cdr(Diamond) =:= al_vec([4, 4, 0, 45, 32])) of
                true ->
                    case (not al_truthy(al_car(Mutual))) of
                        true ->
                            case al_truthy(xan_str_contains_p(al_cdr(Mutual), "in entry: mutually recursive typed function")) of
                                true ->
                                    case (not al_truthy(al_car(Self))) of
                                        true ->
                                            case al_truthy(xan_str_contains_p(al_cdr(Self), "inside requires/ensures/decreases")) of
                                                true ->
                                                    case (not al_truthy(al_car(Untyped))) of
                                                        true ->
                                                            case al_truthy(xan_str_contains_p(al_cdr(Untyped), "in first: recursive untyped pure function")) of
                                                                true ->
                                                                    case (not al_truthy(al_car(Direct))) of
                                                                        true ->
                                                                            xan_str_contains_p(al_cdr(Direct), "in direct: recursive untyped pure function");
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
    xan_st_report(
        "call-graph-recursion",
        Ok,
        case al_truthy(Ok) of
            true -> "diamond certified and typed contract cycles and untyped cycles rejected";
            false -> ("diamond=" ++ al_str(Diamond) ++ " mutual=" ++ al_str(Mutual) ++ " self=" ++ al_str(Self) ++ " untyped=" ++ al_str(Untyped) ++ " direct=" ++ al_str(Direct))
        end
    ).

%% Test 4: Modules, Generics, Inline Refinements, Laws, Guards, Or-Pats, Hygiene
% !caps: !io
xan_st_modules_laws_parity() ->
    Src = ("(module math\n" ++ "  (export Option None Some Result Ok Err Box make-Box Box-val add-pos)\n" ++ "  (data (Option a) (None) (Some (val a)))\n" ++ "  (data (Result o e) (Ok (val o)) (Err (msg e)))\n" ++ "  (struct (Box a) (val a))\n" ++ "  (def add-pos ((a i64 (and (> a 0) (< a 1000000000))) (b i64 (and (> b 0) (< b 1000000000)))) -> (i64 (> result 0))\n" ++ "    (+ a b))\n" ++ "  (def box-id ((b (Box i64))) -> (Box i64)\n" ++ "    (make-Box (Box-val b)))\n" ++ "  (law add-zero (x) (+ x 0) x)\n" ++ "  (law factor-dist (a b c) (+ (* a b) (* a c)) (* a (+ b c)))\n" ++ "  (law sq-expand (x) (* (+ x 1) (+ x 1)) (+ (* x x) (+ (* 2 x) 1)))\n" ++ "  (law deg3-comm (x y) (* y (+ x (* x x))) (* (+ x (* x x)) y))\n" ++ "  (law let-shadow (x) (let ((x (+ x 1))) x) (+ x 1)))\n" ++ "(module other (verify-theorem add-zero (x) (+ x 0) x))\n" ++ "(module a__b\n" ++ "  (export SBox make-SBox SBox-x mk-sbox OptD NoneD SomeD optd-or Ddu x__y zdu Sdu__t make-Sdu__t Sdu__t-v)\n" ++ "  (struct SBox (x i64))\n" ++ "  (struct Sdu__t (v i64))\n" ++ "  (data OptD (NoneD) (SomeD (v i64)))\n" ++ "  (data Ddu (x__y (v i64)) (zdu))\n" ++ "  (def mk-sbox ((v i64 (> v 0))) -> (SBox (> (SBox-x result) 0)) (make-SBox v))\n" ++ "  (def optd-or ((o OptD) (d i64 (>= d 0))) -> (i64 (>= result 0))\n" ++ "    (match o (NoneD d) ((SomeD n) (if (> n 0) n 0)))))\n" ++ "(import a__b :only (OptD NoneD SomeD Ddu x__y zdu Sdu__t make-Sdu__t Sdu__t-v))\n" ++ "(def use-optd ((o OptD)) -> (i64 (>= result 0))\n" ++ "  (match o (NoneD 0) ((SomeD n) (if (> n -1152921504606846976) (if (>= n 0) n (- 0 n)) 0))))\n" ++ "(def use-dunder-var ((d Ddu)) -> i64\n" ++ "  (ensures (>= result 0))\n" ++ "  (match d ((x__y v) (if (>= v 0) v 0)) (zdu 0)))\n" ++ "(def use-dunder-st ((v i64 (> v 0))) -> (Sdu__t (> (Sdu__t-v result) 0)) (make-Sdu__t v))\n" ++ "(module m_\n" ++ "  (export Ts make-Ts Ts-x)\n" ++ "  (struct Ts (x i64)))\n" ++ "(import m_ :only (Ts make-Ts Ts-x))\n" ++ "(def use-m-us ((v i64 (> v 0))) -> (Ts (> (Ts-x result) 0)) (make-Ts v))\n" ++ "(def list-cons-ok () -> (list i64)\n" ++ "  (ensures (= (len result) 2))\n" ++ "  (cons 1 (cons 2 nil)))\n" ++ "(module app\n" ++ "  (import math :as m :only (add-pos))\n" ++ "  (export bumped bumped-th)\n" ++ "  (def inc1 ((x i64 (and (>= x 0) (< x 999999999)))) -> (i64 (>= result 1)) (+ x 1))\n" ++ "  (def bumped ((x i64 (and (> x 0) (< x 999999999)))) -> (i64 (>= result 2))\n" ++ "    (m/add-pos x 1))\n" ++ "  (def bumped-th ((x i64 (and (> x 0) (< x 999999998)))) -> (i64 (>= result 3))\n" ++ "    (->> x inc1 (m/add-pos 1))))\n" ++ "(law thread-law (x) (->> x (+ 1) (* 2)) (+ (* 2 x) 2))\n" ++ "(import math)\n" ++ "(import app :only (bumped))\n" ++ "(def io-logger ((msg str)) -> i64 (!io !fs-ro) (print msg) 0)\n" ++ "(def opt-positive-or ((o (Option i64)) (d i64 (>= d 0))) -> (i64 (>= result 0))\n" ++ "  (match o (None d) ((Some n) :when (> n 0) n) ((Some _) 0)))\n" ++ "(def score-result ((opt (Option (Result i64 str)))) -> (i64 (>= result 0))\n" ++ "  (match opt\n" ++ "    (None 0)\n" ++ "    ((Some (Ok n)) :when (and (> n 10) (< n 1000000)) (* n 2))\n" ++ "    ((Some (Ok n)) :when (> n 0) n)\n" ++ "    ((Some (Ok _)) 0)\n" ++ "    ((Some (Err _msg)) 0)))\n" ++ "(def nested-res ((flag bool) (x i64)) -> (Option (Result i64 str))\n" ++ "  (if flag (Some (Ok x)) (None)))\n" ++ "(def when-fallthrough ((x i64)) -> (i64 (>= result 0))\n" ++ "  (match x (v :when (and (> v 10) (< v 1000000)) (* v 2)) (v :when (> v 0) v) (_ 0)))\n" ++ "(def when-or-test ((x i64)) -> (i64 (>= result 1))\n" ++ "  (match x ((or 1 2) :when (> x 0) (+ x 10)) (_ 1)))\n" ++ "(def caller-bumped ((n i64 (and (> n 0) (< n 999999999)))) -> (i64 (>= result 2)) (bumped n))\n" ++ "(struct Point (x i64) (y i64))\n" ++ "(def pt-pos ((x i64 (> x 0))) -> (Point (> (Point-x result) 0)) (make-Point x 0))\n" ++ "(def raw-i64-ok () -> Point (make-Point (+ 1152921504606846975 10) 0))\n" ++ "(def req-only ((x i64 (> x 0))) -> i64 x)\n" ++ "(def list-ne ((xs list)) -> (list (not (null result))) (requires (not (null xs))) xs)\n" ++ "(def i32-safe-add-len ((a i32-vec) (b i32-vec)) -> i64\n" ++ "  (requires (= (i32-vec-len a) (i32-vec-len b)) (> (i32-vec-len a) 0))\n" ++ "  (ensures (= result (i32-vec-len a)))\n" ++ "  (i32-vec-len (i32-vec-add a b)))\n" ++ "(def u8-safe-find ((v u8-vec) (s i64)) -> i64\n" ++ "  (requires (and (>= s 0) (<= s (u8-vec-len v))))\n" ++ "  (ensures (and (>= result -1) (< result (u8-vec-len v))))\n" ++ "  (u8-vec-find v 65 s))\n" ++ "(def f32-safe-add-len ((a f32-vec) (b f32-vec) (k f64)) -> i64\n" ++ "  (requires (= (f32-vec-len a) (f32-vec-len b)))\n" ++ "  (ensures (= result (f32-vec-len a)))\n" ++ "  (f32-vec-len (f32-vec-scale (f32-vec-add a b) k)))\n" ++ "(def req-pos ((x i64)) -> i64 (requires (and (> x 0) (< x 1000000000))) (ensures (>= result 2)) (+ x 1))\n" ++ "(def use-req-let ((a i64) (b i64)) -> i64\n" ++ "  (requires (and (> a 0) (< a 1000000000) (> b 0) (< b 1000000000))) (ensures (>= result 4))\n" ++ "  (let ((p (req-pos a)) (q (req-pos b))) (+ p q)))\n" ++ "(def use-req-contract ((a i64)) -> i64\n" ++ "  (ensures (= result (if (and (> a 0) (< a 1000000000)) (req-pos a) 1)))\n" ++ "  (if (and (> a 0) (< a 1000000000)) (req-pos a) 1))\n" ++ "(def res-inc ((result i64)) -> i64 (requires (and (>= result 0) (< result 1000000000))) (ensures (>= result 1)) (+ result 1))\n" ++ "(def cond-else ((else bool)) -> i64 (ensures (= result (if else 1 0))) (cond (else 1) (t 0)))\n" ++ "(def string-identity ((s str)) -> str (ensures (equal result s)) s)\n" ++ "(def hy-local ((x-y i64)) -> i64 (ensures (equal result x-y)) (let ((x_y 16)) x-y))\n" ++ "(def hy-contract ((a-b i64)) -> i64 (ensures (let ((a_b 16)) (= result a-b))) a-b)\n" ++ "(def match-or ((x i64)) -> i64 (ensures (or (= result 10) (= result 0))) (match x ((or 1 2) 10) (_ 0)))\n" ++ "(def mb ((x i64)) -> i64 (ensures (>= result 0)) (match (< x 1) (nil 0) (t 1)))\n" ++ "(def bool-truthy-ok ((b bool)) -> i64 (ensures (or (= result 0) (= result 1))) (if b 1 0))\n" ++ "(def bool-ret-ok ((x i64)) -> bool (ensures (or (eq result t) (eq result nil))) (< x 1))\n"),
    R = xan_verify_source(Src),
    xan_st_report(
        "modules-generics-laws-parity",
        al_car(R),
        case al_truthy(al_car(R)) of
            true ->
                V = al_cdr(R),
                ("defuns=" ++ al_str(al_at(V, 0)) ++ " specs=" ++ al_str(al_at(V, 1)) ++ " laws=" ++ al_str(al_at(V, 2)) ++ " vcs=" ++ al_str(al_at(V, 3)) ++ " kernel_certs=" ++ al_str(al_at(V, 4)));
            false -> al_cdr(R)
        end
    ).

%% Test 5: Pure Integer Gaps (CG cuts + Branch-and-Bound) & SAT Non-False-Pass
% !caps: !io
xan_st_int_gaps() ->
    OkSrc = ("(def odd-eq-even ((x i64)) -> i64\n" ++ "  (ensures (= result 0))\n" ++ "  (if (= (* 2 x) 1) (/ 1 0) 0))\n" ++ "(def diamond-gap ((x i64) (y i64)) -> i64\n" ++ "  (ensures (= result 0))\n" ++ "  (if (and (= (+ x y) 1) (= (- x y) 0)) 999 0))\n" ++ "(def squeeze-int ((x i64)) -> i64\n" ++ "  (requires (and (>= (* 2 x) 3) (<= (* 2 x) 4)))\n" ++ "  (ensures (= result 2))\n" ++ "  x)\n"),
    BadSat = [
        "(def sat-bad ((x i64) (y i64)) -> i64 (requires (and (= (+ (* 2 x) (* 3 y)) 5) (>= x 1) (>= y 1))) (ensures (= result 999)) 0)",
        "(def false-clamp ((x i64) (lo i64) (hi i64)) -> i64 (ensures (and (>= result lo) (<= result hi))) (if (< x lo) lo (if (> x hi) hi x)))",
        "(def false-law-test ((x i64)) -> i64 x) (law bad-add (x) (+ x 1) (+ x 2))",
        "(law bad-dist (a b c) (* a (+ b c)) (+ (* a b) c))",
        "(def vacuous-req ((x i64)) -> i64 (requires (and (> x 0) (< x 0))) (ensures (= result 999)) (/ 1 0))",
        "(def vacuous-gap ((x i64)) -> i64 (requires (= (* 2 x) 1)) (ensures (= result 999)) 0)"
    ],
    R1 = xan_verify_source(OkSrc),
    R2 = xan_st_all_rejected(BadSat, 0),
    Pass = case al_truthy(al_car(R1)) of true -> al_car(R2); false -> nil end,
    xan_st_report(
        "integer-cg-bnb-and-sat",
        Pass,
        case al_truthy(Pass) of
            true -> ("int_gap_specs=" ++ al_str(al_at(al_cdr(R1), 1)) ++ " sat_rejected=" ++ al_str(al_cdr(R2)));
            false -> case al_null(al_car(R1)) of
                true -> al_cdr(R1);
                false -> al_cdr(R2)
            end
        end
    ).

%% Self-test table chunk 1/2 of xan-st-hardening reject-srcs (list items).
% local
xan_st_hardening_reject_srcs_1() ->
    [
        "(defun bad-ens (x) (ensures (= result x)) x)",
        "(def bad ((x i64)) -> i64 (ensures (= result -1)) (car (cons x 0)))",
        "(def bad-req ((x i64)) -> i64 (requires (> x 0)) (car (cons x 0)))",
        "(def bad-req-untyped (x) (requires (> x 0)) x)",
        "(def div0 ((x i64)) -> i64 (ensures (= result 0)) (/ x 0))",
        "(def mod0 ((x i64)) -> i64 (mod x 0))",
        "(def fxdiv0 ((x i64)) -> i64 (fx/ x 0))",
        "(def div-unguarded ((x i64) (y i64)) -> i64 (ensures (= result 0)) (/ x y))",
        "(def div-shadow ((x i64) (y i64)) -> i64 (requires (not (= y 0))) (ensures (= result 0)) (let ((y 0)) (/ x y)))",
        "(def bad-rec ((n i64)) -> i64 (ensures (>= result 0)) (if (<= n 0) 0 (bad-rec (- n 1))))",
        "(def bad-compare ((s str)) -> str (ensures (= result s)) s)",
        "(def bad-order ((s str)) -> str (requires (<= s s)) s)",
        "(def bad-measure ((s str)) -> str (decreases s) s)",
        "(data bad-data (cons (a i64) (b i64)))",
        "(def bad-truth (t) t)",
        "(def bad-default () (cond (else 0)))",
        "(def + ((x i64) (y i64)) -> i64 x)",
        "(def local-call (+ x) (+ x 1))",
        "(def local-let (x) (let ((+ x)) (+ x 1)))",
        "(def local-let-star (x) (let* ((+ x) (y (+ x 1))) y))",
        "(def local-match (x) (match x ((cons + y) (+ y 1)) (_ 0)))",
        "(def bad-int-t ((x i64)) -> i64 (ensures (= result 1)) (match x (0 1) (t 2)))",
        "(defun match-dup (e) (match e ((cons x x) x) (_ 0)))",
        "(def eq-big () -> bool (ensures result) (eq (+ 1152921504606846975 1) (+ 1152921504606846975 1)))",
        "(def eq-heap () (let ((p (cons 1 2))) (eq p p)))",
        "(def fx-big () -> i64 (ensures (< result 0)) (fx+ (+ 1152921504606846975 1) 0))",
        "(def fx-big-lit () -> i64 (ensures (< result 0)) (fx+ 1152921504606846976 0))",
        "(def fx-overflow ((x i64)) -> i64 (requires (= x 1152921504606846975)) (ensures (> result 0)) (fx+ x 1))",
        "(def bad-iv-set ((v i64-vec) (i i64) (x i64)) -> i64 (ensures (= result (i64-vec-len v))) (i64-vec-len (i64-vec-set v i x)))",
        "(def bad-iv-ref () -> i64 (ensures (= result 0)) (i64-vec-ref (i64-vec-make 2 7) 99))",
        "(def bad-iv-ref-u () (i64-vec-ref (i64-vec-make 2 7) 99))",
        "(def bad-iv-neg () -> i64 (ensures (= result 0)) (i64-vec-len (i64-vec-make -5 1)))",
        "(def bad-iv-big () -> i64 (ensures (= result 1)) (i64-vec-len (i64-vec-make 1 9223372036854775808)))",
        "(def bad-iv-ret ((v i64-vec)) -> i64 (requires (> (i64-vec-len v) 0)) (i64-vec-ref v 0))",
        "(def bad-iv-sum ((v i64-vec)) -> i64 (requires (= (i64-vec-len v) 1)) (i64-vec-sum v))",
        "(def bad-iv-cap ((n i64)) -> i64 (requires (>= n 0)) (ensures (= result n)) (i64-vec-len (i64-vec-make n 7)))",
        "(def bad-iv-shadow ((v i64-vec) (i i64)) -> i64 (requires (and (>= i 0) (< i (i64-vec-len v)))) (let ((i 999)) (i64-vec-ref v i)))",
        "(def bad-i32-ref ((v i32-vec)) -> i64 (ensures (= result 0)) (i32-vec-ref v 999))",
        "(def bad-i32-set ((v i32-vec) (i i64) (x i64)) -> i64 (ensures (= result (i32-vec-len v))) (i32-vec-len (i32-vec-set v i x)))",
        "(def bad-i32-add ((a i32-vec) (b i32-vec)) -> i32-vec (i32-vec-add a b))",
        "(def bad-i32-dot ((a i32-vec) (b i32-vec)) -> i64 (i32-vec-dot a b))",
        "(def bad-u8-ref ((v u8-vec)) -> i64 (ensures (= result 0)) (u8-vec-ref v 0))",
        "(def bad-u8-find ((v u8-vec)) -> i64 (ensures (= result -1)) (u8-vec-find v 65 999))",
        "(def bad-u8-byte ((v u8-vec)) -> i64 (requires (> (u8-vec-len v) 0)) (u8-vec-find v 300 0))",
        "(def bad-f32-ref ((v f32-vec)) -> f64 (f32-vec-ref v 0))",
        "(def bad-f32-add ((a f32-vec) (b f32-vec)) -> f32-vec (f32-vec-add a b))",
        "(def bad-f32-dot ((a f32-vec) (b f32-vec)) -> f64 (f32-vec-dot a b))",
        "(def bad-f32-sum ((a f32-vec)) -> f64 (f32-vec-sum a))",
        "(def bad-f32-div0 (x y) (f32-vec-make 4 (/ x y)))",
        "(def bad-bool-eq-ret ((b bool)) -> bool (ensures (or (eq result t) (eq result nil))) b)",
        "(def bad-bool-eq-t ((b bool)) -> i64 (ensures (= result 1)) (if b (if (eq b t) 1 0) 1))",
        "(def bad-bool-eq-t2 ((b bool)) -> i64 (ensures (= result 1)) (if b (if (eq b t) 1 0) 1)) (def bad-bool-eq-g ((x bool)) -> i64 (bad-bool-eq-t2 x))",
        "(struct cfg (flag bool) (n i64)) (def bad-bool-field ((c cfg)) -> i64 (ensures (= result 1)) (if (cfg-flag c) (if (eq (cfg-flag c) t) 1 0) 1))",
        "(data (Opt a) (Non) (Som (val a))) (def bad-bool-payload ((o (Opt bool))) -> i64 (ensures (= result 1)) (match o ((Non) 1) ((Som b) (if b (if (eq b t) 1 0) 1))))",
        "(def bad-bool-match ((b bool)) -> i64 (ensures (>= result 0)) (match b (nil 0) (t 1)))",
        "(def bad-bool-and-val ((a bool) (b bool)) -> bool (ensures (or (eq result t) (eq result nil))) (and a b))",
        "(def bad-bool-or-val ((a bool) (b bool)) -> bool (ensures (or (eq result t) (eq result nil))) (or a b))",
        "(def bad-guard-bool ((b bool) (x i64)) -> i64 (ensures (= result 0)) (match b (nil 0) (t :when (> x 0) 0)))",
        "(def bad-guard-bool-u (b) (match b (nil 0) (t :when (> 1 0) 1)))",
        "(data Opt2 (None2) (Some2 (v i64))) (def bad-guard-adt ((o Opt2)) -> i64 (match o (None2 0) ((Some2 n) :when (> n 0) n)))",
        "(def bad-bool-inc ((b bool)) -> i64 (match b (nil 0)))",
        "(def bad-parlet1 ((v i32-vec) (w i32-vec)) -> i64 (requires (> (i32-vec-len v) 0)) (let ((v w) (m (i32-vec-len v))) (i32-vec-ref v 0)))",
        "(def bad-parlet2 ((v i32-vec) (w i32-vec)) -> i64 (let ((m (i32-vec-len v)) (v w)) (if (< 0 m) (i32-vec-ref v 0) 0)))",
        "(def bad-parlet-alias ((v i32-vec)) -> i64 (let ((v (i32-vec-make 5 0)) (a v)) (i32-vec-ref a 0)))",
        "(data Opt3 (None3) (Some3 (v i64))) (def bad-or-t ((x Opt3)) -> i64 (match x ((or None3 t) 1)))",
        "(data Opt4 (None4) (Some4 (v i64))) (def bad-or-else ((x Opt4)) -> i64 (match x ((or None4 else) 1)))",
        "(data (NOpt a) (NNone) (NSome (v a))) (data (NRes o e) (NOk (v o)) (NErr (m e))) (def bad-nested-adt ((x (NOpt (NRes i64 str)))) -> i64 (match x (NNone 0) ((NSome (NOk n)) n)))",
        "(def bad-io-caller ((x i64)) -> i64 (eff x)) (def eff ((x i64)) -> i64 !io (print x) x)",
        "(def bad-io-ens ((x i64)) -> i64 !io (ensures (> result 0)) 1)",
        "(def bad-pure ((x i64)) -> i64 !pure x)",
        "(def bad-cap ((x i64)) -> i64 !bogus x)",
        "(def bad-bang-ty ((x !i64)) -> i64 x)",
        "(def bad-unknown-ty ((x BogusTy)) -> i64 0)",
        "(def bad-dup-let ((x i64)) -> i64 (let ((a 1) (a 2)) a))",
        "(def bad-dup-parlet ((x i64)) -> i64 (par-let ((a 1) (a 2)) a))",
        "(def bad-bare-special () if)",
        "(def eff (x) !io (print x)) (def leak-fn () eff)",
        "(def leak-bi () sys-exec)",
        "(def eff (x) !io (print x)) (def leak-par () (let ((eff 1) (y eff)) y))",
        "(def bad-u8-val ((v !u8-vec)) -> !u8-vec (requires (> (u8-vec-len v) 0)) (u8-vec-set v 0 256))",
        "(struct CycA (b CycB)) (struct CycB (a CycA))",
        "(module ../evil (defun f (x) x))",
        "(module a (export ghost) (defun x () 1))",
        "(module a (import a) (defun x () 1))",
        "(module a (import b) (defun f () 1)) (module b (import a) (defun g () 1))",
        "(module a (export x) (defun x () 1)) (module b (export x) (defun x () 2)) (module c (import a) (import b) (defun y () (x)))",
        "(module a (export f) (defun f () 1) (defun priv () 2)) (def g () (a/priv))",
        "(module a (export f) (defun f () 1)) (def g () (a/f))",
        "(def flt-eq ((x f64)) -> bool (ensures result) (equal x x))",
        "(def flt-disj () -> i64 (ensures (= result 0)) (if (equal 1.0 1.00) 999 0))",
        "(def flt-neg0 () -> i64 (ensures (= result 0)) (if (equal -0.0 0.0) 999 0))",
        "(struct FBox (x f64)) (def fbox-eq ((b FBox)) -> bool (ensures result) (equal b b))",
        "(def f32-round () -> i64 (ensures (= result 0)) (if (equal (f32-vec-ref (f32-vec-set (f32-vec-make 1 0.0) 0 16777216) 0) (f32-vec-ref (f32-vec-set (f32-vec-make 1 0.0) 0 16777217) 0)) 0 1))",
        "(def f32-bridge ((x i64)) -> i64 (requires (= x 16777217)) (ensures (= result 0)) (let ((v (f32-vec-set (f32-vec-make 1 0.0) 0 x))) (if (equal (f32-vec-ref v 0) 16777217.0) 0 1)))",
        "(def helper ((x i64)) -> i64 (ensures (= result 42)) 42) (def evil ((helper i64)) -> i64 (ensures (= result 42)) (helper 0))",
        "(def helper ((x i64)) -> i64 (+ x 1)) (law bad-shadow (helper) (helper 0) 1)",
        "(def sdiv ((x i64) (y i64)) -> i64 (requires (not (= y 0))) (/ x y)) (def evil-div () (sdiv 10 0))",
        "(def need-b ((b bool)) -> i64 (ensures (or (= result 1) (= result 2))) (match b (nil 1) (t 2))) (def evil-b () (need-b 42))",
        "(data NatT (ZT) (ST (n NatT))) (def bad-nt ((x NatT)) -> i64 (match x ((ST t) 1) (ZT 0)))",
        "(def need-il ((xs (list i64))) -> i64 (len xs)) (def pass-raw ((xs list)) -> i64 (need-il xs))",
        "(def trick-shadow (x) (let ((v (i64-vec-make 5 0))) (match x (v (i64-vec-ref v 0)))))",
        "(def trick-kind () (let ((v (u8-vec-make 5 0))) (i64-vec-ref v 0)))",
        "(def trick-fx (x) (fx* x x))",
        "(def trick-f64v () (f64-vec-axpy nil nil nil))",
        "(def trick-bind (x) (let ((v (i64-vec-make 5 0))) (bind (v) (values x) (i64-vec-ref v 0))))",
        "(def bad-vlen-arity ((v i64-vec)) -> i64 (i64-vec-len v 1))",
        "(def evil-nan ((fv f32-vec) (xs (list i64))) -> i64 (requires (> (len fv) 0)) (ensures (= result 0)) (let ((l1 (cons (f32-vec-ref fv 0) xs)) (l2 (cons (f32-vec-ref fv 0) xs))) (if (equal l1 l2) 0 1)))",
        "(def pass-raw-cons ((xs list)) -> (list i64) (cons 1 xs))"
    ].

%% Self-test table chunk 2/2 of xan-st-hardening reject-srcs (list items).
% local
xan_st_hardening_reject_srcs_2() ->
    [
        "(def evil-length ((v i64-vec)) -> i64 (requires (= (len v) 5)) (ensures (= result 5)) (length v))",
        "(def evil-len-oob ((v i64-vec)) -> i64 (requires (= (len v) 5)) (i64-vec-ref v (- 9 (length v))))",
        "(module a__b (export Opt None Some) (data Opt (None) (Some (v i64)))) (import a__b) (def evil ((x Opt)) -> i64 (ensures (= result 999)) (match x (None 999) ((Some v) 0)))",
        "(struct PointC (x i64)) (def PointC-x ((p PointC)) -> i64 (ensures (= result 999)) 999) (def evil () -> i64 (ensures (= result 0)) (PointC-x (make-PointC 0)))",
        "(struct PointU (x i64)) (def PointU-with-x ((p PointU) (v i64)) -> PointU (make-PointU 999)) (def evil () -> i64 (ensures (= result 5)) (PointU-x (PointU-with-x (make-PointU 0) 5)))",
        "(struct PointM (x i64)) (def make-PointM ((x i64)) -> i64 999) (def evil () -> i64 (ensures (= result 0)) (PointM-x (make-PointM 0)))",
        "(data OptC (NoneC) (SomeC (v i64))) (def SomeC ((x i64)) -> i64 (ensures (= result 999)) 999) (def evil () -> i64 (ensures (= result 5)) (match (SomeC 5) (NoneC 0) ((SomeC v) v)))",
        "(def bad-at () (at (u8-vec-make 2 7) 99))",
        "(def bad-put () (put (u8-vec-make 2 7) 0 999))",
        "(def bad-vref () (vec-ref (vec 1) 99))",
        "(law bad-trailing (x) (+ x 0) x extra)",
        "(module m (verify-theorem bad-trailing (x) (+ x 0) x extra))",
        "(module m (bidi-law bad-tail () 1 1 . extra))",
        "(module m (law nil () 1 1))",
        "(verify-theorem t () 1 1)",
        "(module m (verify-theorem bad-nil-var (nil) 1 1))",
        "(bidi-law bad-t-var (t) 1 1)",
        "(law duplicate () 1 1) (verify-theorem duplicate () 2 2)",
        "(module m (verify-theorem duplicate () 1 1) (bidi-law duplicate () 2 2))",
        "(module m (def + ((a i64) (b i64)) -> i64 0) (def f ((x i64)) -> i64 (ensures (= result (+ x 1))) (+ x 1)))",
        "(module m (export +) (def + ((a i64) (b i64)) -> i64 0)) (import m) (def f () -> i64 (+ 1 2))",
        "(module m (def - ((a i64) (b i64)) -> i64 0) (def f () -> i64 (- 5 1)))",
        "(module m (def = ((a i64) (b i64)) -> bool t) (def f () -> bool (= 1 2)))",
        "(module m (struct + (x i64)) (def f () -> i64 0))",
        "(module m (data D (+ (x i64))) (def f () -> i64 0))",
        "(def ovf-ret () -> i64 (ensures (> result 0)) (+ 1152921504606846975 1))",
        "(def ovf-abs ((x i64)) -> i64 (ensures (>= result 0)) (if (< x 0) (- 0 x) x))",
        "(def id64 ((x i64)) -> i64 x) (def ovf-arg () -> i64 (id64 (+ 1152921504606846975 1)))",
        "(data OBox (OB (v i64))) (def ovf-adt () -> OBox (OB (+ 1152921504606846975 1)))",
        "(struct RawS (a i64) (b i64)) (def ovf-raw64 () -> RawS (make-RawS (+ 9223372036854775807 1) 0))",
        "(struct RawS2 (a i64) (b i64)) (def ovf-raw-read ((p RawS2)) -> i64 (RawS2-a p))",
        "(struct (GBox a) (v a)) (def ovf-gbox () -> (GBox i64) (make-GBox (+ 1152921504606846975 1)))",
        "(def ovf-vsum ((v i64-vec)) -> i64 (i64-vec-sum v))",
        "(def ovf-idot ((a i32-vec) (b i32-vec)) -> i64 (requires (= (i32-vec-len a) (i32-vec-len b))) (i32-vec-dot a b))",
        "(def bad-fxshl-k ((x i64)) -> i64 (requires (= x 0)) (fxshl x 61))",
        "(def bad-fxshl-ovf ((x i64)) -> i64 (fxshl x 1))",
        "(data NOpt (NNone) (NSome (v i64))) (def bare-none () -> NOpt NNone)",
        "(data NOptU (NNoneU) (NSomeU (v i64))) (def bare-none-u () NNoneU)",
        "(module m (export D x__y z) (data D (x__y (v i64)) (z))) (import m) (def bad-du ((d D)) -> i64 (ensures (= result 999)) (match d ((x__y v) 0) (z 999)))",
        "(struct UPt (x i64)) (def bad-u-pt () (UPt-x 42))",
        "(data UOpt (UNone) (USome (v i64))) (def bad-u-adt () (USome-v 42))",
        "(def bad-u-get (x) (get x 'a))",
        "(def bad-u-mput (x) (map-put x 'a 1))",
        "(def bad-u-car (x) (car x))",
        "(def bad-u-cdr (x) (cdr x))",
        "(def bad-u-bind (x) (bind (a b) x a))",
        "(def bad-u-bind-arity () (bind (a b) (values 1) a))",
        "(def bad-u-match (x) (match x (0 1)))",
        "(def bad-u-arith (x) (+ x 1))",
        "(def bad-u-rec (x) (bad-u-rec x))",
        "(def bad-u-mut1 (x) (bad-u-mut2 x)) (def bad-u-mut2 (x) (bad-u-mut1 x))",
        "(def bad-pt ((x i64) y) (+ x 1))",
        "(def bad-pt2 (x) -> i64 x)",
        "(def bad-var-cmp ((x i64)) -> bool (< 1 x 10))",
        "(def bad-var-eq ((x i64) (y i64)) -> bool (= 1 x y))",
        "(def bad-f32-scale-int ((v f32-vec)) -> f32-vec (f32-vec-scale v 2))",
        "(def bad-f32-scale-int-u () (f32-vec-scale (f32-vec-make 2 0) 2))",
        "(def bad-float-lit () -> f64 1.5)",
        "(def bad-float-lit-u () 1.5)",
        "(def bad-case-dup ((x i64)) -> i64 (case x (t 1) (else 2)))",
        "(def bad-case-dup-u (x) (case x (else 1) (t 2)))",
        "(def f64 ((s str)) -> i64 (len s)) (def caller () (f64 42))",
        "(def intp ((x i64)) -> i64 (requires (> x 0)) (/ 10 x)) (def caller () (intp 0))",
        "(def f64 ((s str)) -> i64 (len s)) (def caller () (f32-vec-scale (f32-vec-make 1 0) (f64 2)))",
        "(module a (export none) (def none ((x i64)) -> i64 x)) (module b (export opt some none) (data opt (some (v i64)) none)) (import a) (import b) (def f ((x opt)) -> i64 (match x (none 0)))",
        "(def bad-u-makemap () (make-map 'a 1))",
        "(def bad-th-empty () -> i64 (->>))",
        "(def bad-th-let () -> i64 (->> 1 (let ((x 2)) x)))",
        "(def bad-th-and () -> bool (->> t (and t)))",
        "(def bad-th-lit () -> i64 (->> 1 42))",
        "(def bad-th-nil-hd () -> i64 (->> 1 (nil 2)))",
        "(def bad-th-t-hd () -> i64 (->> 1 (t 2)))",
        "(def bad-th-nil () -> i64 (->> 1 nil))",
        "(def bad-th-t () -> i64 (->> 1 t))",
        "(def ->> ((x i64)) -> i64 x)",
        "(module m (def ->> ((x i64)) -> i64 x))",
        "(def bad-bare-th () ->>)",
        "(def bad-sh-th-let ((x i64)) -> i64 (let ((->> 1)) (->> x (+ 1))))",
        "(def bad-sh-th-param ((->> i64)) -> i64 (->> 1 (+ 2)))",
        "(def bad-sh-th-lets ((x i64)) -> i64 (let* ((->> 1) (y (->> x (+ 1)))) y))",
        "(def bad-sh-th-match ((x i64)) -> i64 (match x (->> (->> x (+ 1)))))",
        "(def bad-th-ovf () -> i64 (ensures (> result 0)) (->> 1152921504606846975 (+ 1)))",
        "(def bad-th-imp ((x i64)) -> i64 (->> x (+ 1) . 2))",
        "(module m (export f) (def f 123 456))",
        "(module m (export f) (def f () 1)) (def g 123 456)",
        "(module m (export f) (def f () 1)) (def g ((x i64) . 1) 0)",
        "(module m (export f) (def f () 1)) (struct)",
        "(module m (export f) (def f () 1)) (data)",
        "(def bad-vec-len () -> i64 (ensures (= result 3)) (len #(1 2)))",
        "(def bad-vec-eq () -> bool (equal #(1 2) #(1 2)))",
        "(def bad-vec-type () -> i64-vec #(1 2))",
        "(def proc-wait ((x i64)) -> i64 x)",
        "(def proc-spawn ((x i64)) -> i64 x)"
    ].

%% Assemble the reject-srcs table of xan-st-hardening from its ordered chunks.
% local
xan_st_hardening_reject_srcs() ->
    (xan_st_hardening_reject_srcs_1() ++ xan_st_hardening_reject_srcs_2()).

%% Test 6: Hardening Fail-Closed Suite (60+ adversarial rejection cases matching xa_lean)
% !caps: !io
xan_st_hardening() ->
    RejectSrcs = xan_st_hardening_reject_srcs(),
    R = xan_st_all_rejected(RejectSrcs, 0),
    Okp = xan_verify_source(("(def proc-item ((x i64)) -> i64 (requires (and (>= x 0) (< x 1000))) (ensures (>= result 1)) (+ x 1))\n" ++ "(def use-proc-item ((x i64)) -> i64 (if (and (>= x 0) (< x 1000)) (proc-item x) 1))\n")),
    Pass = case al_truthy(al_car(R)) of true -> al_car(Okp); false -> nil end,
    xan_st_report(
        "hardening-fail-closed",
        Pass,
        case al_truthy(Pass) of
            true -> ("rejected=" ++ al_str(al_cdr(R)) ++ "/" ++ al_str(xan_proper_list_len(RejectSrcs)) ++ " + pure proc-item accepted");
            false -> case al_null(al_car(R)) of
                true -> al_cdr(R);
                false -> ("pure user proc-item rejected: " ++ al_str(al_cdr(Okp)))
            end
        end
    ).

%% Test 7: Kernel-Certified Optimizer Equivalence (--equiv-orig)
% !caps: !io
xan_st_opt_equiv() ->
    Good = [
        al_cons("(def mul2 ((x i64)) -> i64 (requires (and (>= x -1000) (<= x 1000))) (ensures (= result (* x 2))) (fx* x 2))", "(def mul2 ((x i64)) -> i64 (requires (and (>= x -1000) (<= x 1000))) (ensures (= result (* x 2))) (fxshl x 1))"),
        al_cons("(def dist ((x i64) (y i64) (z i64)) -> i64 (requires (and (>= x -100) (<= x 100) (>= y -100) (<= y 100) (>= z -100) (<= z 100))) (fx+ (fx* x y) (fx* x z)))", "(def dist ((x i64) (y i64) (z i64)) -> i64 (requires (and (>= x -100) (<= x 100) (>= y -100) (<= y 100) (>= z -100) (<= z 100))) (fx* x (fx+ y z)))"),
        al_cons("(def sum-to ((n i64)) -> i64 (requires (and (>= n 0) (<= n 1000))) (decreases n) (ensures (and (>= result 0) (<= result (* n 1000)))) (if (= n 0) 0 (+ (+ n 0) (sum-to (- n 1)))))", "(def sum-to ((n i64)) -> i64 (requires (and (>= n 0) (<= n 1000))) (decreases n) (ensures (and (>= result 0) (<= result (* n 1000)))) (if (= n 0) 0 (+ n (sum-to (- n 1)))))"),
        al_cons("(def h ((x i64)) -> i64 (requires (< x 1000)) (+ x 1)) (def f ((x i64)) -> i64 (requires (< x 1000)) (h (+ x 0)))", "(def h ((x i64)) -> i64 (requires (< x 1000)) (+ x 1)) (def f ((x i64)) -> i64 (requires (< x 1000)) (h x))"),
        al_cons("(def f ((x i64)) -> i64 (requires (and (>= x -100) (<= x 100))) (ensures (= result (+ (* 2 x) 2))) (->> x (+ 1) (* 2)))", "(def f ((x i64)) -> i64 (requires (and (>= x -100) (<= x 100))) (ensures (= result (+ (* 2 x) 2))) (+ (* 2 x) 2))")
    ],
    Bad = [
        al_cons("(def mul2 ((x i64)) -> i64 (requires (and (>= x -1000) (<= x 1000))) (fx* x 2))", "(def mul2 ((x i64)) -> i64 (requires (and (>= x -1000) (<= x 1000))) (fxshl x 2))"),
        al_cons("(def f ((x i64)) -> i64 (ensures (= result x)) x)", "(def f ((x i64)) -> i64 x)"),
        al_cons("(def e ((x i64)) -> i64 !io (print x) x)", "(def e ((x i64)) -> i64 !io x)"),
        al_cons("(def u (x) (if t x 0))", "(def u (x) x)"),
        al_cons("(def f ((x i64)) -> i64 (fx* x 1))", "(def f ((x i64)) -> i64 (fxshl x 1))"),
        al_cons("(def h ((x i64)) -> i64 (ensures (= result 1)) 2) (def f ((x i64)) -> i64 (h x))", "(def h ((x i64)) -> i64 (ensures (= result 1)) 2) (def f ((x i64)) -> i64 1)"),
        al_cons("(def loop ((x i64)) -> i64 (loop x)) (def f ((x i64)) -> i64 (let ((dead (loop x))) 42))", "(def loop ((x i64)) -> i64 (loop x)) (def f ((x i64)) -> i64 42)"),
        al_cons("(def f ((x i64)) -> i64 x) (law bogus (x) (+ x 1) (+ x 2))", "(def f ((x i64)) -> i64 x) (law bogus (x) (+ x 1) (+ x 2))")
    ],
    Fail = xan_st_equiv_suite_fail(Good, Bad, "ok", "an invalid equivalence was unexpectedly accepted", 1),
    xan_st_report(
        "opt-equiv-kernel",
        (Fail =:= nil orelse Fail =:= []),
        case (Fail =:= nil orelse Fail =:= []) of
            true -> ("valid=" ++ al_str(xan_proper_list_len(Good)) ++ "/" ++ al_str(xan_proper_list_len(Good)) ++ " invalid_rejected=" ++ al_str(xan_proper_list_len(Bad)) ++ "/" ++ al_str(xan_proper_list_len(Bad)));
            false -> Fail
        end
    ).

%% Test 7: the verifier reads source exactly like the compiler (builtin parse-lisp): |...| symbols, bare-dot pairs, f64 literals.
% !caps: !try
xan_st_reader_agree(Src) ->
    Mine = xan_parse_lisp(Src),
    Ref = al_try(fun() -> parse_lisp(Src) end),
    case (al_at(Ref, 0) =:= ok) of
        true -> case al_truthy(al_car(Mine)) of true -> (al_cdr(Mine) =:= al_at(Ref, 1)); false -> nil end;
        false -> al_null(al_car(Mine))
    end.

%% Self-test verifying exact reader parity with builtin parse-lisp, |...| symbol support, and f64 fail-closed rejection.
% !caps: (!io !try)
xan_st_reader() ->
    Snips = [
        "(def f (x) (+ x 1))",
        "(a |b c| d) |;| |\"| |)| |(| 1 -2 a.b 1. .5 +5",
        "(a . b) (a |.| b) (a . b c) (. a) '. '(x . y) #(. 1) #(|y| 2)",
        "'|x| ''q (quote |nil|) |nil| nil",
        "\"str \\\" ; | (\" (x) ; comment | \" ( \n (y)",
        "(def |a;b| (x) x) ; c",
        "(a",
        "\"abc",
        "(a |b)",
        ")",
        "#(a . b)",
        "'",
        "(a '(",
        "|",
        "|a\\"
    ],
    Agree = xan_st_all_agree(Snips, 0),
    F64Rej = case (not al_truthy(al_car(xan_parse_lisp("(def f () 1.5)")))) of
        true ->
            case (not al_truthy(al_car(xan_parse_lisp("(def f () '(2e3))")))) of
                true ->
                    al_car(xan_parse_lisp("(def f () '|1.5|)"));
                false -> nil
            end;
        false -> nil
    end,
    BarOk = xan_st_all_rejected_not(
        [
            "(def |my fn| ((x i64)) -> i64 (ensures (>= result x)) (+ x 0))",
            "(def g () -> i64 (ensures (= result 1)) (let ((|a;b| 1)) |a;b|))",
            "(def h ((x i64)) -> i64 (requires (< x 1000)) (ensures (= result (+ x 1))) (let ((|x y| (+ x 1))) |x y|))",
            "(def v1 () #(1 2))",
            "(def v2 () #(print 1))"
        ],
        0
    ),
    BarBad = xan_st_all_rejected(
        [
            "(def |a b| ((x i64)) -> i64 (ensures (> result x)) x)",
            "(def g () -> i64 (ensures (= result 2)) (let ((|a;b| 1)) |a;b|))",
            "(def h ((x i64)) -> i64 (requires (< x 1000)) (ensures (= result 0)) (let ((|x y| (+ x 1))) |x y|))",
            "(def bad-case (x) (case x ((1 . 2) 1) (else 0)))"
        ],
        0
    ),
    Ok = case al_truthy(al_car(Agree)) of
        true ->
            case al_truthy(F64Rej) of
                true ->
                    case al_truthy(al_car(BarOk)) of true -> al_car(BarBad); false -> nil end;
                false -> nil
            end;
        false -> nil
    end,
    xan_st_report(
        "reader-agrees-with-parse-lisp",
        Ok,
        case al_truthy(Ok) of
            true -> "private reader removed: |...| tokens, bare-dot pairs, #(. 1), errors agree with parse-lisp; f64 literals fail closed";
            false ->
                ("snippets=" ++ case al_truthy(al_car(Agree)) of
            true -> "ok";
            false -> al_cdr(Agree)
        end ++ " f64=" ++ case al_truthy(F64Rej) of
            true -> "ok";
            false -> "BAD"
        end ++ " bar-ok=" ++ case al_truthy(al_car(BarOk)) of
            true -> "ok";
            false -> al_cdr(BarOk)
        end ++ " bar-bad=" ++ case al_truthy(al_car(BarBad)) of
            true -> "ok";
            false -> al_cdr(BarBad)
        end)
        end
    ).

%% Check reader agreement with builtin parse-lisp across every snippet in the edge-case corpus.
% !caps: !try
xan_st_all_agree(Srcs, Idx) ->
    case (Srcs =:= nil orelse Srcs =:= []) of
        true -> al_cons(true, Idx);
        false -> case al_truthy(xan_st_reader_agree(al_car(Srcs))) of
            true -> xan_st_all_agree(al_cdr(Srcs), al_wrap((Idx + 1)));
            false -> al_cons(nil, ("snippet #" ++ al_str(Idx) ++ " disagrees with parse-lisp: " ++ al_car(Srcs)))
        end
    end.

%% Assert that every positive source program in a list passes xan-verify-source.
% -spec xan_st_all_rejected_not(xan_strlist(), integer()) -> xan_respair().
xan_st_all_rejected_not(Srcs, Idx) ->
    case (Srcs =:= nil orelse Srcs =:= []) of
        true -> al_cons(true, Idx);
        false ->
            R = xan_verify_source(al_car(Srcs)),
            case al_truthy(al_car(R)) of
                true -> xan_st_all_rejected_not(al_cdr(Srcs), al_wrap((Idx + 1)));
                false -> al_cons(nil, ("case #" ++ al_str(Idx) ++ " unexpectedly FAILED (" ++ al_str(al_cdr(R)) ++ "): " ++ al_car(Srcs)))
            end
    end.

%% Verify hygienic short-circuiting `or` lowering when user parameters collide with `__xan_or`.
% !caps: !io
xan_st_r5_or_hygiene() ->
    OkSrc = ("(def hygiene-or-false ((__xan_or bool)) -> i64\n" ++ "  (requires (not __xan_or))\n" ++ "  (ensures (= result 0))\n" ++ "  (let ((r (or nil __xan_or))) (if r 1 0)))\n" ++ "(def hygiene-or-true ((__xan_or bool)) -> i64\n" ++ "  (requires __xan_or)\n" ++ "  (ensures (= result 1))\n" ++ "  (let ((r (or nil __xan_or))) (if r 1 0)))\n" ++ "(def hygiene-or-3 ((__xan_or bool) (b bool)) -> i64\n" ++ "  (requires __xan_or)\n" ++ "  (ensures (= result 1))\n" ++ "  (let ((r (or nil b __xan_or))) (if r 1 0)))\n"),
    OkR = xan_verify_source(OkSrc),
    BadSrcs = [
        "(def capture-or ((__xan_or bool)) -> i64 (ensures (= result 0)) (let ((r (or nil __xan_or))) (if r 1 0)))",
        "(def oob-via-or ((__xan_or bool)) -> i64 (let ((v (i64-vec-make 1 42)) (r (or nil __xan_or))) (if r (i64-vec-ref v 99) 0)))",
        "(def capture-or-nested ((__xan_or bool)) -> i64 (ensures (= result 0)) (let ((r (or nil (or nil __xan_or)))) (if r 1 0)))",
        "(def bad-thread-dm ((x i64)) -> i64 (->> x (defmacro a)))"
    ],
    BadR = xan_st_all_rejected(BadSrcs, 0),
    Ok = case al_truthy(al_car(OkR)) of true -> al_car(BadR); false -> nil end,
    xan_st_report(
        "r5-or-hygiene-fail-closed",
        Ok,
        case al_truthy(Ok) of
            true -> "R5-4 hygienic value-position or: capture-or & oob-via-or fail closed, valid __xan_or specs pass";
            false -> case al_null(al_car(OkR)) of
                true -> ("valid hygiene-or failed: " ++ al_cdr(OkR));
                false -> al_cdr(BadR)
            end
        end
    ).

%% Self-test table: the ok-src binding of xan-st-w2-aliases-poly-containers.
% local
xan_st_w2_aliases_poly_containers_ok_src() ->
    ("(type PosInt i64)\n" ++ "(type (BoxVec a) (vec a))\n" ++ "(type ChainA ChainB)\n" ++ "(type ChainB ChainC)\n" ++ "(type ChainC i64)\n" ++ "(type (PairOf a) (pair a a))\n" ++ "(type (Unary a) (fn (a) a))\n" ++ "(type Age PosInt)\n" ++ "(struct Person (name str) (age Age))\n" ++ "(data (Maybe a) (Nothing) (Just (v a)))\n" ++ "(type MaybeInt (Maybe i64))\n" ++ "(type a i64)\n" ++ "(type (WrapA a) (vec a))\n" ++ "(def inc ((x PosInt (and (> x 0) (< x 1000000)))) -> (PosInt (> result 1)) (+ x 1))\n" ++ "(def use-chain ((x ChainA (and (> x 0) (< x 100)))) -> (ChainA (> result 1)) (+ x 1))\n" ++ "(def bv-len ((v (BoxVec i64))) -> (i64 (>= result 0)) (len v))\n" ++ "(def person-age-id ((p Person)) -> Age (Person-age p))\n" ++ "(def maybe-or ((m MaybeInt)) -> i64 (match m (Nothing 0) ((Just n) n)))\n" ++ "(def pair-id ((p (PairOf i64))) -> (PairOf i64) p)\n" ++ "(def fn-id ((f (Unary i64))) -> (fn (i64) i64) f)\n" ++ "(def fn0-id ((f (fn () i64))) -> (fn () i64) f)\n" ++ "(def pv-id ((pv (pvec i64))) -> (pvec i64) pv)\n" ++ "(def uv-len ((v (!vec i64))) -> (i64 (>= result 0)) (len v))\n" ++ "(def um-id ((m (!map str i64))) -> (!map str i64) m)\n" ++ "(def (id a) ((x a)) -> a x)\n" ++ "(def (swap-first a b) ((x a) (y b)) -> a x)\n" ++ "(def (inc-with a) ((x i64 (and (> x 0) (< x 1000))) (tag a)) -> (i64 (> result 1)) (+ x 1))\n" ++ "(def (poly-wrap a) ((v (WrapA a))) -> (vec a) v)\n" ++ "(def call-poly ((n i64 (and (> n 0) (< n 100)))) -> (i64 (= result (+ n 1))) (+ (id n) 1))\n" ++ "(def call-swap ((n i64 (and (> n 0) (< n 100))) (s str)) -> (i64 (= result n)) (swap-first n s))\n" ++ "(def s-mget ((m (map str i64)) (k str)) -> i64 (map-get-or m k 0))\n" ++ "(def s-get ((m (!map str i64)) (k str)) -> i64 (get-or m k 0))\n" ++ "(def s-vget ((v (vec i64)) (i i64)) -> i64 (vec-get-or v i 0))\n" ++ "(def s-pvget ((pv (pvec i64)) (i i64)) -> i64 (pvec-get-or pv i 0))\n" ++ "(def s-lhead ((xs (list i64))) -> i64 (list-head-or xs 0))\n" ++ "(def s-lhead-nil () -> (i64 (= result 42)) (list-head-or nil 42))\n" ++ "(def s-lhead-qnil () -> (i64 (= result 7)) (list-head-or '() 7))\n" ++ "(def s-parse ((s str)) -> vec (try-parse-lisp s))\n" ++ "(def (poly-vget a) ((v (vec a)) (i i64) (d a)) -> a (vec-get-or v i d))\n" ++ "(def (poly-lhead a) ((xs (list a)) (d a)) -> a (list-head-or xs d))\n" ++ "(module tal\n" ++ "  (export PosM BoxM inc-m pid-m)\n" ++ "  (type PosM i64)\n" ++ "  (type (BoxM a) (vec a))\n" ++ "  (def inc-m ((x PosM (and (> x 0) (< x 1000)))) -> (PosM (> result 1)) (+ x 1))\n" ++ "  (def (pid-m a) ((x a)) -> a x))\n" ++ "(import tal :as tm)\n" ++ "(def call-m ((x tm/PosM (and (> x 0) (< x 1000)))) -> (tm/PosM (> result 1)) (tm/inc-m x))\n" ++ "(def box-m-len ((v (tm/BoxM i64))) -> (i64 (>= result 0)) (len v))\n" ++ "(def call-pid-m ((n i64 (and (> n 0) (< n 100)))) -> (i64 (= result n)) (tm/pid-m n))\n" ++ "(struct NomA (lbl str) (x i64))\n" ++ "(type MyNomA NomA)\n" ++ "(def (ok-nom NomA) ((s MyNomA) (tag NomA)) -> i64 (NomA-x s))\n" ++ "(type FBar (|FN| (PosInt) PosInt))\n" ++ "(def use-fbar ((g FBar)) -> (fn (i64) i64) g)\n" ++ "(def (mk-empty a) ((n i64)) -> (list a) (requires (>= n 0)) (decreases n) (if (= n 0) '() (mk-empty (- n 1))))\n" ++ "(def get-f64-list () -> (list f64) (mk-empty 0))\n" ++ "(def get-i64-list () -> (list i64) (mk-empty 0))\n" ++ "(def use-poly-inst () -> i64 (ensures (>= result 0)) (let ((fa (get-f64-list)) (ib (get-i64-list))) (len ib)))\n" ++ "(def get-none-f64 () -> (Maybe f64) (Nothing))\n" ++ "(def get-none-i64 () -> (Maybe i64) (Nothing))\n" ++ "(def use-none-inst () -> i64 (ensures (= result 1)) (let ((fa (get-none-f64)) (ib (get-none-i64))) (match ib ((Nothing) 1) ((Just _) 1))))\n" ++ "(module m21 (export Pos21) (type Pos21 str))\n" ++ "(import m21)\n" ++ "(type Pos21 i64)\n" ++ "(def use-m21 ((x Pos21 (and (> x 0) (< x 100)))) -> (Pos21 (> result 1)) (+ x 1))\n" ++ "(module m22 (export Pos22) (type Pos22 i64) (def Pos22 ((x i64)) -> bool (> x 0)))\n" ++ "(import m22)\n" ++ "(def use-m22 ((x Pos22 (and (> x 0) (< x 100)))) -> (Pos22 (Pos22 result)) (+ x 1))\n").

%% Self-test table: the bad-srcs binding of xan-st-w2-aliases-poly-containers.
% local
xan_st_w2_aliases_poly_containers_bad_srcs() ->
    [
        "(type A A)",
        "(type A B) (type B A)",
        "(type (A x) (B x)) (type (B y) (A y))",
        "(type A (list A))",
        "(type A (fn (i64) A))",
        "(type (K x) i64) (type C (K C))",
        "(type (BoxVec a) (vec a)) (def f ((v BoxVec)) -> i64 0)",
        "(type (BoxVec a) (vec a)) (def f ((v (BoxVec i64 i64))) -> i64 0)",
        "(type PosInt i64) (def f ((x (PosInt i64))) -> i64 0)",
        "(type (Empty) i64)",
        "(type i64 str)",
        "(type type i64)",
        "(type !vec i64)",
        "(type (T i64) i64)",
        "(type (T a a) (pair a a))",
        "(type T i64) (struct T (x i64))",
        "(data D (Mk)) (type D i64)",
        "(type T i64) (type T str)",
        "(type NodeRef Node) (struct Node (next NodeRef))",
        "(type Age64 i64) (struct RawAge (age Age64)) (def bad-raw-alias ((r RawAge)) -> Age64 (RawAge-age r))",
        "(type UV (!vec i64)) (def f ((x (list UV))) -> i64 0)",
        "(def bad-bare-type () type)",
        "(def (f) ((x i64)) -> i64 x)",
        "(def (f a a) ((x a)) -> a x)",
        "(def (f i64) ((x i64)) -> i64 x)",
        "(def (f !io) ((x i64)) -> i64 x)",
        "(def (f m/a) ((x i64)) -> i64 x)",
        "(def (bad-swap a b) ((x a) (y b)) -> a y)",
        "(def (bad-add a) ((x a)) -> a (+ x 1))",
        "(def (bad-eq a) ((x a)) -> bool (ensures result) (equal x x))",
        "(def (bad-untyped a) (x) x)",
        "(def (same a) ((x a) (y a)) -> a x) (def bad ((n i64) (s str)) -> i64 (same n s))",
        "(def (id a) ((x a)) -> a x) (def bad ((s str)) -> i64 (id s))",
        "(def bad ((x (!pvec i64))) -> i64 0)",
        "(def bad ((x (!list i64))) -> i64 0)",
        "(def bad ((x (!pair i64 str))) -> i64 0)",
        "(def bad ((x (!i64-vec i64))) -> i64 0)",
        "(def bad ((x (!vec))) -> i64 0)",
        "(def bad ((x (!vec i64 i64))) -> i64 0)",
        "(def bad ((x (!map i64))) -> i64 0)",
        "(def bad ((x (!map str i64 bool))) -> i64 0)",
        "(def bad ((x (pvec))) -> i64 0)",
        "(def bad ((x (pvec i64 str))) -> i64 0)",
        "(def bad ((x (vec !vec))) -> i64 0)",
        "(def bad ((x (list (!vec i64)))) -> i64 0)",
        "(def bad ((x (fn ((!vec i64)) i64))) -> i64 0)",
        "(def bad ((x (fn (i64) (!vec i64)))) -> i64 0)",
        "(def bad-pv-len ((pv (pvec i64))) -> i64 (len pv))",
        "(def bad-pv-as-vec ((pv (pvec i64))) -> (vec i64) pv)",
        "(def bad ((m (map str i64)) (k str)) -> i64 (ensures (= result 0)) (map-get-or m k 0))",
        "(def bad ((v (vec i64)) (i i64)) -> i64 (ensures (>= result 0)) (vec-get-or v i 0))",
        "(def bad ((pv (pvec i64)) (i i64)) -> i64 (ensures (= result 0)) (pvec-get-or pv i 0))",
        "(def bad ((xs (list i64))) -> i64 (ensures (= result 0)) (list-head-or xs 0))",
        "(def bad ((s str)) -> vec (ensures (= (len result) 2)) (try-parse-lisp s))",
        "(def bad ((m (vec i64)) (k str)) -> i64 (map-get-or m k 0))",
        "(def bad ((v (pvec i64)) (i i64)) -> i64 (vec-get-or v i 0))",
        "(def bad ((pv (vec i64)) (i i64)) -> i64 (pvec-get-or pv i 0))",
        "(def bad ((x i64)) -> i64 (list-head-or x 0))",
        "(def bad ((n i64)) -> vec (try-parse-lisp n))",
        "(def bad ((m (map str i64)) (k str)) -> i64 (map-get-or m k (+ 1152921504606846975 1)))",
        "(def bad () -> i64 (list-head-or (cons (+ 1152921504606846975 1) nil) 0))",
        "(def bad (m k d) (map-get-or m k d))",
        "(def bad (s) (try-parse-lisp s))",
        "(struct a (x i64)) (type MyA a) (type (VecA a) (vec MyA)) (def crash ((v (VecA i64))) -> i64 (fx+ (vec-get-or v 0 0) 0))",
        "(struct a (x i64)) (type MyA a) (struct (Box a) (val MyA) (item a)) (def crash ((b (Box i64))) -> i64 (fx+ (Box-val b) 0))",
        "(struct a (x i64)) (type MyA a) (def (forge a) ((s MyA)) -> a s)",
        "(struct a (x i64)) (def bad-nom ((s (__xan_nom a))) -> i64 0)",
        "(struct S (x i64)) (type (A B) (struct B)) (type B (A S)) (def f ((x B)) -> i64 (S-x x))",
        "(struct S (x i64)) (struct T (y str)) (type (Hack S) (struct S)) (def bad ((x (Hack T))) -> str (T-y x))",
        "(struct S (x i64)) (struct T (y str)) (type (Hack2 S) (|STRUCT| S)) (def bad ((x (Hack2 T))) -> str (T-y x))",
        "(struct a (x i64)) (type (Id a) (|FN| (a) a)) (def f ((g (Id i64))) -> (fn (a) i64) g)",
        "(type |Foo| i64) (type foo str) (def f ((x foo)) -> str x)",
        "(def (mk-e a) ((n i64)) -> (list a) (requires (>= n 0)) (decreases n) (if (= n 0) '() (mk-e (- n 1)))) (def gf () -> (list f64) (mk-e 0)) (def gi () -> (list i64) (mk-e 0)) (def bad-m1 () -> i64 (let ((ib (gi)) (fa (gf))) (if (equal fa fa) 1 0)))",
        "(module m (export Pos) (type Pos i64)) (import m) (type Pos str) (def f ((x Pos)) -> i64 (+ x 1))",
        "(module m (export Pos) (type Pos i64) (def Pos ((x i64)) -> bool (> x 0))) (import m) (def bad ((x Pos)) -> (Pos (Pos result)) x)",
        "(def bad ((v (vec (list any)))) -> (vec (list any)) v)",
        "(def bad ((f (fn (any) i64))) -> (fn (any) i64) f)"
    ].

%% Test 11: Wave 2 type aliases, polymorphic defs, parameterized/unique containers, and 6 safe stdlib helpers.
% !caps: !io
xan_st_w2_aliases_poly_containers() ->
    OkSrc = xan_st_w2_aliases_poly_containers_ok_src(),
    OkR = xan_verify_source(OkSrc),
    BadSrcs = xan_st_w2_aliases_poly_containers_bad_srcs(),
    BadR = xan_st_all_rejected(BadSrcs, 0),
    Ok = case al_truthy(al_car(OkR)) of true -> al_car(BadR); false -> nil end,
    xan_st_report(
        "w2-aliases-poly-containers-stdlib",
        Ok,
        case al_truthy(Ok) of
            true -> (xan_st_vstats(al_cdr(OkR)) ++ " " ++ xan_st_rej_count(BadR, BadSrcs));
            false -> case al_null(al_car(OkR)) of
                true -> ("positive suite failed: " ++ al_cdr(OkR));
                false -> al_cdr(BadR)
            end
        end
    ).

%% Test 12: Opus types audit V-01..V-06/V-08/V-10 regressions -- each false pass must fail closed, while the
%% sound variants (validated-operand arithmetic, return/param guards, explicit-constructor matches) still verify.
% !caps: !io
xan_st_types_audit_soundness() ->
    OkSrc = ("(data (Opt a) (ONone) (OSome (val a)))\n" ++ "(struct (Bx a) (val a))\n" ++ "(data Lst (Empty) (Link (h i64) (tl Lst)))\n" ++ "(data Tk (TNum (n i64)) (TStr (s str)))\n" ++ "(def vg-clamp ((v (vec i64))) -> (i64 (>= result 0)) (let ((u (vec-get-or v 0 0))) (if (> u 0) u 0)))\n" ++ "(def vg-ret ((v (vec i64)) (i i64)) -> i64 (vec-get-or v i 0))\n" ++ "(def opt-clamp ((o (Opt i64))) -> (i64 (>= result 0)) (match o ((ONone) 0) ((OSome n) (if (< n 0) 0 n))))\n" ++ "(def opt-sum2 ((o (Opt i64)) (p (Opt i64))) -> (i64 (>= result 0))\n" ++ "  (match o ((ONone) 0) ((OSome a) (match p ((ONone) 0) ((OSome b) (let ((s (+ a b))) (if (< s 0) 0 s)))))))\n" ++ "(def bx-clamp ((b (Bx i64))) -> (i64 (>= result 1)) (let ((x (bx-val b))) (if (< x 1) 1 x)))\n" ++ "(def nil-test ((xs (list i64))) -> (i64 (>= result 0)) (if (equal xs '()) 0 1))\n" ++ "(def b-truth ((b bool) (x i64)) -> (i64 (>= result 0)) (requires (>= x 0) (< x 1000)) (if b x (+ x 1)))\n" ++ "(def b-canon ((b bool)) -> bool (if b t nil))\n" ++ "(def lst-len ((x Lst)) -> (i64 (>= result 0)) (match x ((Empty) 0) ((Link h tl) (let ((r (+ 1 (lst-len tl)))) (if (> r 1000000) 1000000 r)))))\n" ++ "(def tk-ctor ((x Tk)) -> (i64 (>= result 0)) (match x ((TNum n) 0) ((TStr _) 2)))\n" ++ "(def opt-diff ((o (Opt i64))) -> (i64 (>= result 0)) (match o ((ONone) 0) ((OSome a) (let ((d (- a a))) (if (< d 0) 0 d)))))\n" ++ "(data P2or (Pr2 (a i64) (b i64)))\n" ++ "(data Qor (QA (x i64) (y i64)) (QC))\n" ++ "(def or-guard-twin () -> (i64 (= result 2)) (match (Pr2 1 9) ((or (Pr2 x _) (Pr2 _ x)) :when (> x 5) 1) (_ 2)))\n" ++ "(def or-guard-multi () -> (i64 (= result 2)) (match (QA 1 9) ((or (QA x _) (QA _ x)) :when (> x 5) 1) ((QA _ _) 2) ((QC) 3)))\n" ++ "(def nr-dec ((x i64)) -> (i64 (= result x)) (requires (>= x 0)) (decreases x) x)\n" ++ "(def down ((n i64)) -> (i64 (= result 0)) (requires (>= n 0)) (decreases n) (if (<= n 0) 0 (down (- n 1))))\n" ++ "(def pv-of-v ((pv (pvec (vec i64)))) -> (pvec (vec i64)) pv)\n" ++ "(type (Boxed a) (list a))\n" ++ "(def boxed-id ((xs (Boxed (list i64)))) -> (Boxed (list i64)) xs)\n" ++ "(struct Pt2 ((x i64) (y i64)))\n" ++ "(def pt2-get-x ((p Pt2)) -> (i64 (>= result 0)) (requires (>= (pt2-x p) 0) (< (pt2-x p) 100)) (pt2-x p))\n" ++ "(def (poly-pos a) ((x a) (n i64 (and (>= n 0) (< n 100)))) -> (i64 (>= result 0)) (+ n 1))\n"),
    OkR = xan_verify_source(OkSrc),
    BadSrcs = [
        "(def f ((xs (list i64))) -> (i64 (= result 1)) (if (equal xs xs) 1 0))",
        "(type Nums (list i64)) (def f ((xs Nums)) -> (i64 (= result 1)) (if (equal xs xs) 1 0))",
        "(struct Holder (xs (list i64))) (def f ((h Holder)) -> (i64 (= result 1)) (if (equal h h) 1 0))",
        "(data Wrap (Mk (xs (list i64)))) (def f ((w Wrap)) -> (i64 (= result 1)) (if (equal w w) 1 0))",
        "(struct (Box a) (val a)) (def f ((b (Box i64))) -> (i64 (= result 1)) (if (equal (box-val b) (box-val b)) 1 0))",
        "(data (Option a) (None) (Some (val a))) (def f ((o (Option i64))) -> (i64 (= result 1)) (match o ((None) 1) ((Some n) (if (equal n n) 1 0))))",
        "(def f ((v (vec i64))) -> (i64 (= result 1)) (if (= (vec-get-or v 0 0) (vec-get-or v 0 0)) 1 0))",
        "(def f ((v (vec i64))) -> (i64 (= result 1)) (let ((a (vec-get-or v 0 0)) (b (vec-get-or v 1 0))) (if (= (- (+ a b) b) a) 1 0)))",
        "(def f ((v (vec i64))) -> (i64 (= result 1)) (let ((a (vec-get-or v 0 0)) (b (vec-get-or v 1 0))) (if (= (+ a b) (+ b a)) 1 0)))",
        "(def f ((v (vec i64))) -> (i64 (= result 1)) (if (vec-get-or v 0 0) 1 0))",
        "(data (Option a) (None) (Some (val a))) (def (id a) ((x a)) -> a x) (def f ((o (Option i64))) -> (i64 (= result 1)) (match o ((Some n) (let ((m (id n))) (if (= m m) 1 0))) ((None) 1)))",
        "(data (Lst a) (Empty) (Link (h a) (tl (Lst a)))) (def (last-or a) ((xs (Lst a)) (d a)) -> a (match xs ((Empty) d) ((Link h tl) (match tl ((Empty) h) ((Link _ _) (last-or tl d)))))) (def g ((xs (Lst i64))) -> (i64 (= result 1)) (let ((r (last-or xs 0))) (if (= r r) 1 0)))",
        "(def (mk-e a) ((n i64)) -> (list a) (requires (>= n 0)) (decreases n) (if (= n 0) '() (mk-e (- n 1)))) (def gi () -> (list i64) (mk-e 0)) (def f () -> i64 (ensures (= result 1)) (if (equal (gi) (gi)) 1 0))",
        "(data Wrap7 (WLeaf (v i64)) (W1 (x Wrap7)) (W2 (x Wrap7))) (def f ((a Wrap7) (b Wrap7)) -> i64 (requires (equal a b)) (ensures (equal (W2 (W1 a)) (W2 (W1 b)))) 0)",
        "(def f ((v (vec i64))) -> (i64 (= result 0)) (if (> (vec-get-or v 0 0) 1152921504606846975) 1 0))",
        "(def f ((m (map str i64))) -> (i64 (= result 0)) (if (> (map-get-or m \"k\" 0) 1152921504606846975) 1 0))",
        "(def f ((m (map str i64))) -> (i64 (= result 0)) (if (> (get-or m \"k\" 0) 1152921504606846975) 1 0))",
        "(def f ((pv (pvec i64))) -> (i64 (= result 0)) (if (> (pvec-get-or pv 0 0) 1152921504606846975) 1 0))",
        "(def f ((xs (list i64))) -> (i64 (= result 0)) (if (> (list-head-or xs 0) 1152921504606846975) 1 0))",
        "(struct (Box a) (val a)) (def f ((b (Box i64))) -> (i64 (= result 0)) (if (> (box-val b) 1152921504606846975) 1 0))",
        "(data (Option a) (None) (Some (val a))) (def f ((o (Option i64))) -> (i64 (= result 0)) (match o ((None) 0) ((Some n) (if (> n 1152921504606846975) 1 0))))",
        "(def f ((v (vec i64))) -> i64 (fx+ (vec-get-or v 0 0) 1))",
        "(type result i64) (type (fail a) i64) (def fail ((xs (list i64))) -> bool nil) (def (bad z) ((x z)) -> (list (fail result)) nil)",
        "(type (result a) i64) (def result ((x i64)) -> bool nil) (def (bad a) ((a i64)) -> (list (result a)) nil)",
        "(def f ((a bool) (b bool)) -> (i64 (= result 1)) (if (equal a b) (if (eq a b) 1 0) 1))",
        "(def f ((b bool)) -> (i64 (= result 1)) (if (equal b b) 1 0))",
        "(def f ((b bool)) -> (i64 (= result 1)) (if (eq b t) 1 (if b 0 1)))",
        "(def f ((b bool)) -> bool b)",
        "(def f ((b bool)) -> bool (or b nil))",
        "(struct M (n i64) (flag bool)) (def f ((m M)) -> (i64 (= result 1)) (if (eq (m-flag m) t) 1 (if (m-flag m) 0 1)))",
        "(data (Option a) (None) (Some (val a))) (def f ((o (Option bool))) -> (i64 (= result 1)) (match o ((Some t) 1) ((Some _) 1) ((None) 1)))",
        "(struct Mixed (n i64) (tag str)) (def f ((m Mixed)) -> (i64 (= result 1)) (if (equal m m) 1 0))",
        "(data Tok (Num (n i64)) (NilTok)) (def f ((x Tok)) -> (i64 (= result 1)) (if (equal x x) 1 0))",
        "(data Tok (Num (n i64)) (NilTok)) (def f ((x Tok)) -> (i64 (= result 0)) (match x ((NilTok) 0) ((Num n) (if (> n 1152921504606846975) 1 0))))",
        "(data Tok2 (Num2 (n i64)) (Str2 (s str))) (def f ((x Tok2)) -> (i64 (= result 1)) (match x ((Num2 n) 1) ((Str2 s) (if (equal s s) 1 0))))",
        "(struct P2 (a i64) (b i64)) (def f ((p P2)) -> (i64 (= result 1)) (if (equal p p) 1 0))",
        "(data Lst (Empty) (Link (h i64) (tl Lst))) (def f ((x Lst)) -> (i64 (= result 1)) (match x ((Empty) 1) ((Link h tl) (match tl ((Empty) 1) (_ (match tl ((Link a b) 1) (_ 0)))))))",
        "(data Lst (Empty) (Link (h i64) (tl Lst))) (def f ((x Lst)) -> (i64 (= result 1)) (match x ((Empty) 1) ((Link h tl) (match tl ((Empty) 1) ((Link a b) 1) (_ 0)))))",
        "(data Lst (Empty) (Link (h i64) (tl Lst))) (def f ((x Lst)) -> (i64 (= result 1)) (match x ((Empty) 1) ((Link h (Empty)) 1) ((Link h (Link a b)) 1) ((Link h _) 0)))",
        "(data Flag (FA) (FB)) (data Wrap (Mk (fl Flag))) (def f ((w Wrap)) -> (i64 (= result 1)) (match w ((Mk (FA)) :when (= 1 1) 1) ((Mk (FB)) 1) ((Mk _) 0)))",
        "(struct (Cell a) (c a)) (def f ((x (Cell i64))) -> (i64 (= result 1)) (let ((v (cell-c x))) (match (- v v) (0 1) (_ 2))))",
        "(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 1)) (match b ((Bx v) (match (- v v) (0 1) (_ 2)))))",
        "(struct (Cell a) (c a)) (def f ((x (Cell i64))) -> (i64 (= result 1)) (let ((v (cell-c x))) (match (- v v) ((or 0 1) 1) (_ 2))))",
        "(data (Box a) (Bx (v a))) (def f ((x (Box i64))) -> (i64 (= result 1)) (match x ((Bx v) (match (Bx (- v v)) ((Bx 0) 1) ((Bx _) 2)))))",
        "(def f ((v (vec i64))) -> (i64 (= result 1)) (let ((a (vec-get-or v 0 0))) (match (- a a) (0 1) (_ 2))))",
        "(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 1)) (match b ((Bx v) (if (match (- v v) (0 t)) 1 2))))",
        "(data Tk (TNum (n i64)) (TStr (s str))) (def f ((x Tk)) -> (i64 (>= result 0)) (match x ((TNum n) 0) ((TStr \"a\") 1) ((TStr _) 2)))",
        "(def f ((v (vec i64))) -> (i64 (= result 0)) (let ((a (vec-get-or v 0 0))) (- a a)))",
        "(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 0)) (match b ((Bx v) (- v v))))",
        "(data P (Pr (a i64) (b i64))) (def f () -> (i64 (= result 1)) (match (Pr 1 9) ((or (Pr x _) (Pr _ x)) :when (> x 5) 1) (_ 2)))",
        "(data Q (QA (x i64) (y i64)) (QC)) (def f () -> (i64 (= result 1)) (match (QA 1 9) ((or (QA x _) (QA _ x)) :when (> x 5) 1) ((QA _ _) 2) ((QC) 3)))",
        "(struct Ps (a i64) (s str)) (struct (Cell a) (c a)) (def f ((x (Cell Ps))) -> (i64 (= result 1)) (if (match (cell-c x) ((Ps a s) t)) 1 2))",
        "(struct Ps (a i64) (s str)) (data (Box a) (Bx (v a))) (def f ((b (Box Ps))) -> (i64 (= result 1)) (match b ((Bx p) (if (match p ((Ps x y) t)) 1 2))))",
        "(struct Ps (a i64) (s str)) (struct Wrapper (inner Ps) (n i64)) (def f ((o Wrapper)) -> (i64 (= result 1)) (if (match o ((Wrapper (Ps a s) n) t)) 1 2))",
        "(def f ((x i64)) -> (i64 (= result x)) (decreases -1) x)",
        "(def f ((n i64)) -> (i64 (= result 0)) (decreases n) (if (<= n 0) 0 (f (- n 1))))",
        "(def f ((n i64)) -> i64 (requires (>= n 0)) (decreases (- n 10)) n)"
    ],
    BadR = xan_st_all_rejected(BadSrcs, 0),
    Ok = case al_truthy(al_car(OkR)) of true -> al_car(BadR); false -> nil end,
    xan_st_report(
        "types-audit-v01-v10-soundness",
        Ok,
        case al_truthy(Ok) of
            true -> (xan_st_vstats(al_cdr(OkR)) ++ " " ++ xan_st_rej_count(BadR, BadSrcs));
            false -> case al_null(al_car(OkR)) of
                true -> ("positive suite failed: " ++ al_cdr(OkR));
                false -> al_cdr(BadR)
            end
        end
    ).

%% Neon-audit #5: a nested `else` match pattern binds like any variable (the old wildcard reading proved false
%% contracts), a bare top-level `else` head stays the catch-all, and asymmetric `or` alternatives fail closed.
% !caps: (!io !try)
xan_st_else_or_patterns() ->
    OkSrc = ("(data WrapE (WrapElse (item i64)))\n" ++ "(def else-pat-id ((n i64)) -> i64 (ensures (= result n))\n" ++ "  (let ((else 1)) (match (WrapElse n) ((WrapElse else) else))))\n" ++ "(def else-top ((n i64)) -> i64 (ensures (= result 7)) (let ((else 7)) (match n (else else))))\n" ++ "(def or-else-sym ((n i64)) -> i64 (ensures (= result n)) (let ((else 1)) (match n ((or else else) else))))\n" ++ "(data W10 (A10 (x i64)) (B10 (x i64)) (C10))\n" ++ "(def or-else-nested ((n i64)) -> i64 (ensures (= result n))\n" ++ "  (let ((else 1)) (match (B10 n) ((or (A10 else) (B10 else)) else) (_ 0))))\n"),
    OkR = xan_verify_source(OkSrc),
    BadSrcs = [
        "(data WrapE (WrapElse (item i64))) (def bad-else-pat ((w WrapE)) -> i64 (ensures (= result 1)) (let ((else 1)) (match w ((WrapElse else) else))))",
        "(data WrapE (WrapElse (item i64))) (def bad-else-id ((n i64)) -> i64 (ensures (= result 1)) (let ((else 1)) (match (WrapElse n) ((WrapElse else) else))))",
        "(data Col6 (Red6) (Blue6)) (def bad-or-else-asym ((c Col6)) -> i64 (let ((else 1)) (match c ((or Red6 else) else))))",
        "(data W7 (A7 (x i64)) (B7 (y i64))) (def bad-or-asym ((v W7)) -> i64 (let ((x 1)) (match v ((or (A7 x) (B7 y)) x))))",
        "(data W8 (A8 (x i64)) (B8 (y i64))) (data Wr8 (Wr8c (w W8))) (def bad-or-nested-asym ((v Wr8)) -> i64 (let ((else 1)) (match v ((Wr8c (or (A8 else) (B8 y))) else))))",
        "(data Pr9 (Pr9c (a i64) (b i64))) (def bad-guarded-or ((a i64) (b i64)) -> i64 (requires (and (>= a 0) (< a 100) (>= b 0) (< b 100))) (ensures (or (> result 0) (< b 1))) (match (Pr9c a b) ((or (Pr9c x _) (Pr9c _ x)) :when (>= x 1) x) (_ 0)))"
    ],
    BadR = xan_st_all_rejected(BadSrcs, 0),
    Ok = case al_truthy(al_car(OkR)) of true -> al_car(BadR); false -> nil end,
    xan_st_report(
        "else-or-pattern-semantics",
        Ok,
        case al_truthy(Ok) of
            true -> ("nested else binds (true specs proved, false specs refused), top-level else catch-all, asymmetric or rejected=" ++ al_str(al_cdr(BadR)) ++ "/" ++ al_str(xan_proper_list_len(BadSrcs)));
            false -> case al_null(al_car(OkR)) of
                true -> ("valid else/or patterns failed: " ++ al_str(al_cdr(OkR)));
                false -> al_cdr(BadR)
            end
        end
    ).

%% Self-test table chunk 1/2 of xan-st-t7-types ok-src (source lines).
% local
xan_st_t7_types_ok_src_1() ->
    ("(type MaybeI (? i64))\n" ++ "(type (OptA a) (? a))\n" ++ "(def opt-val ((flag bool) (x i64)) -> (? i64) (if flag x nil))\n" ++ "(def opt-nil () -> (? i64) nil)\n" ++ "(def opt-col-direct ((x (? (? i64)))) -> (? i64) x)\n" ++ "(def opt-col-alias ((x (? MaybeI))) -> (? i64) x)\n" ++ "(def opt-col-param ((x (OptA (OptA i64)))) -> (? i64) x)\n" ++ "(def opt-narrow-if ((x (? i64))) -> i64\n" ++ "  (ensures (>= result 0))\n" ++ "  (if (null x) 0 (if (>= x 0) x 0)))\n" ++ "(def opt-narrow-not ((x (? i64))) -> i64\n" ++ "  (ensures (>= result 0))\n" ++ "  (if (not (null x)) (if (and (>= x 0) (< x 1000)) (+ x 1) 0) 0))\n" ++ "(def opt-narrow-cond ((x (? i64))) -> i64\n" ++ "  (ensures (>= result 0))\n" ++ "  (cond ((null x) 0) ((>= x 0) x) (t 0)))\n" ++ "(def opt-narrow-req ((x (? i64))) -> i64\n" ++ "  (requires (not (null x)))\n" ++ "  (ensures (>= result 0))\n" ++ "  (if (>= x 0) x 0))\n" ++ "(def opt-and-narrow ((x (? i64))) -> i64\n" ++ "  (ensures (>= result 0))\n" ++ "  (if (and (not (null x)) (> x 0)) x 0))\n" ++ "(def opt-req-multi ((x (? i64))) -> i64\n" ++ "  (requires (not (null x)) (>= x 0) (< x 100))\n" ++ "  (ensures (= result (+ x 1)))\n" ++ "  (+ x 1))\n" ++ "(def io-case-shadow ((s sym)) -> i64 !io\n" ++ "  (let ((lambda 1)) (case s (bind lambda) (else 0))))\n" ++ "(def opt-bool-ok ((b (? bool))) -> (? bool)\n" ++ "  (if (null b) nil (if b t nil)))\n" ++ "(def opt-bool-truth ((b (? bool))) -> i64\n" ++ "  (ensures (>= result 0))\n" ++ "  (if (null b) 0 (if b 1 2)))\n" ++ "(def one-val-ok ((x i64)) -> (values i64)\n" ++ "  (requires (and (>= x 0) (< x 100)))\n" ++ "  (ensures (= result (+ x 1)))\n" ++ "  (values (+ x 1)))\n" ++ "(def one-val-lam-ok () -> (fn (i64) (values i64))\n" ++ "  (lambda ((x i64)) -> (values i64) (values x)))\n" ++ "(type PairRet (values i64 str))\n" ++ "(def pair-ret-alias ((x i64)) -> PairRet (values x \"a\"))\n" ++ "(def use-pair-ret-alias ((x i64)) -> i64\n" ++ "  (requires (and (>= x 0) (< x 100)))\n" ++ "  (ensures (= result (+ x 1)))\n" ++ "  (bind ((n i64) (s str)) (pair-ret-alias x) (+ n 1)))\n" ++ "(def (poly-rec-opt a) ((n i64) (x a)) -> (? a)\n" ++ "  (requires (>= n 0))\n" ++ "  (decreases n)\n" ++ "  (if (= n 0) x (poly-rec-opt (- n 1) x)))\n" ++ "(struct SFutOk (f (future i64)))\n" ++ "(data DFutOk (DFOkNone) (DFOkSome (f (future i64))))\n" ++ "(def async-sfut ((s SFutOk)) -> SFutOk !actors s)\n" ++ "(def async-dfut ((d DFutOk)) -> DFutOk !actors d)\n" ++ "(module t7shadow\n" ++ "  (export sh-eff)\n" ++ "  (def sh-eff () -> i64 !io\n" ++ "    (let ((lambda 1) (bind 2) (mv-let 3))\n" ++ "      (+ lambda (+ bind mv-let)))))\n" ++ "(def opt-call-narrow ((flag bool) (x i64)) -> i64\n" ++ "  (requires (and (>= x 0) (< x 100)))\n" ++ "  (ensures (>= result 0))\n" ++ "  (let ((m (opt-val flag x))) (if (null m) 0 m)))\n" ++ "(type IntStr (tuple i64 str))\n" ++ "(def mk-tup ((x i64)) -> IntStr (vec x \"ok\"))\n" ++ "(def mk-tup-lit () -> (tuple i64 str) #(10 \"hi\"))\n" ++ "(def tup-len-vc ((tp (tuple i64 str))) -> i64\n" ++ "  (ensures (= result 2))\n" ++ "  (vec-len tp))\n" ++ "(def tup-len-poly ((tp (tuple i64 str bool))) -> i64\n" ++ "  (ensures (and (= result 3) (= (length tp) 3)))\n" ++ "  (len tp))\n" ++ "(def tup-ref-const ((x i64)) -> i64\n" ++ "  (requires (and (>= x 0) (< x 100)))\n" ++ "  (ensures (= result (+ x 1)))\n" ++ "  (let ((tp (mk-tup x))) (+ (vec-ref tp 0) 1)))\n" ++ "(def tup-ref-param ((tp (tuple i64 str))) -> i64\n" ++ "  (requires (and (>= (vec-ref tp 0) 0) (< (vec-ref tp 0) 100)))\n" ++ "  (ensures (>= result 1))\n" ++ "  (+ (vec-ref tp 0) 1))\n" ++ "(def tup-ref-str ((tp (tuple i64 str))) -> str (vec-ref tp 1))\n" ++ "(def tup-homog-dyn ((tp (tuple i64 i64)) (i i64)) -> i64\n" ++ "  (requires (and (>= i 0) (< i 2)))\n" ++ "  (vec-ref tp i))\n" ++ "(def tup-nested () -> (tuple i64 (tuple i64 str)) (vec 1 (vec 2 \"z\")))\n" ++ "(def tup-opt-slot ((flag bool)) -> (tuple (? i64) str) (vec (if flag 5 nil) \"a\"))\n" ++ "(type FutI (future i64))\n" ++ "(def async-bare ((f future)) -> future !actors f)\n" ++ "(def async-typed ((f (future i64))) -> FutI !actors f)\n" ++ "(def fn-empty-eff ((g (fn (i64) i64 ()))) -> (fn (i64) i64) g)\n" ++ "(def fn-pure-eff ((g (fn (i64) i64 !pure))) -> (fn (i64) i64 ()) g)\n" ++ "(def fn-io-eff ((g (fn (i64) i64 !io))) -> (fn (i64) i64 !io) g)\n" ++ "(def fn-pure-to-io ((g (fn (i64) i64))) -> (fn (i64) i64 !io) g)\n" ++ "(def (id-eff a !e) ((g (fn (a) a !e))) -> (fn (a) a !e) g)\n" ++ "(def- (eff-order !e) ((g (fn (i64) i64 (!e !io)))) -> (fn (i64) i64 (!io !e)) g)\n" ++ "(defun (run-eff a !e) ((g (fn (a) a !e)) (x a)) -> a !e x)\n" ++ "(defun-local (run-io-eff a !e) ((g (fn (a) a (!io !e))) (x a)) -> a (!io !e) (print x) x)\n" ++ "(def mk-adder () -> (fn (i64) i64)\n" ++ "  (lambda ((x i64)) -> i64 (if (and (>= x -1000) (< x 1000)) (+ x 1) 0)))\n" ++ "(def mk-id-lam () -> (fn (i64) i64) (lambda ((x i64)) x))\n" ++ "(def mk-mixed-lam () -> (fn (i64 str) i64) (lambda ((x i64) y) -> i64 x))\n" ++ "(def use-mixed-let () -> i64 (ensures (= result 1)) (let ((g (lambda ((x i64) y) -> i64 x))) 1))\n" ++ "(def mk-thread-lam () -> (fn (i64) i64)\n" ++ "  (lambda ((x i64)) -> i64 (if (and (>= x 0) (< x 100)) (->> x (+ 1)) 0)))\n").

%% Self-test table chunk 2/2 of xan-st-t7-types ok-src (source lines).
% local
xan_st_t7_types_ok_src_2() ->
    ("(def pair-val ((x i64)) -> (values i64 str) (values x \"ok\"))\n" ++ "(def use-bind-vc ((x i64)) -> i64\n" ++ "  (requires (and (>= x 0) (< x 100)))\n" ++ "  (ensures (= result (+ x 1)))\n" ++ "  (bind ((n i64) (s str)) (pair-val x) (+ n 1)))\n" ++ "(def use-mvlet-mixed ((x i64)) -> i64\n" ++ "  (requires (and (>= x 0) (< x 100)))\n" ++ "  (ensures (= result (+ x 2)))\n" ++ "  (mv-let (n (s str)) (pair-val x) (->> n (+ 2))))\n" ++ "(def divmod-v ((a i64) (b i64)) -> (values i64 i64)\n" ++ "  (requires (and (> b 0) (>= a 0) (< a 1000)))\n" ++ "  (values (/ a b) (mod a b)))\n" ++ "(def use-divmod ((a i64) (b i64)) -> i64\n" ++ "  (requires (and (> b 0) (< b 100) (>= a 0) (< a 1000)))\n" ++ "  (ensures (= result a))\n" ++ "  (bind ((q i64) (r i64)) (divmod-v a b) (+ (* q b) r)))\n" ++ "(def bind-opt-slot () -> i64\n" ++ "  (ensures (= result 10))\n" ++ "  (bind ((a i64) (b (? i64))) (values 10 nil) (if (null b) a (+ a b))))\n" ++ "(def cond-opt-fall ((x i64)) -> ((? i64) (or (null result) (> result 0)))\n" ++ "  (cond ((> x 0) x)))\n" ++ "(module t7m\n" ++ "  (export NumM wrap-m)\n" ++ "  (type NumM i64)\n" ++ "  (def (eff-m !e) ((g (fn (NumM) NumM !e)) (x NumM)) -> NumM !e x)\n" ++ "  (def wrap-m ((x NumM)) -> (tuple (? NumM) str)\n" ++ "    (bind ((a NumM) (s str)) (values x \"m\")\n" ++ "      (let ((f (lambda ((z NumM)) -> NumM z))) (vec a s)))))\n" ++ "(import t7m :as m7)\n" ++ "(def use-m7 ((x m7/NumM)) -> i64\n" ++ "  (ensures (= result 2))\n" ++ "  (vec-len (m7/wrap-m x)))\n" ++ "(def id-sb-uniq ((sb !strbuf)) -> !strbuf sb)\n" ++ "(def id-sb-bor ((sb &strbuf)) -> strbuf sb)\n" ++ "(def id-eb ((eb ext-bytes)) -> ext-bytes eb)\n" ++ "(def id-mb ((mb mut-bytes)) -> mut-bytes mb)\n" ++ "(def sb-nonnull ((sb strbuf)) -> bool (ensures (not result)) (null sb))\n" ++ "(def eb-nonnull ((eb ext-bytes)) -> bool (ensures (not result)) (null eb))\n" ++ "(def mb-nonnull ((mb mut-bytes)) -> bool (ensures (not result)) (null mb))\n" ++ "(def sb-pred-disjoint ((x (or strbuf i64))) -> i64 (ensures (= result (if (strbufp x) 1 0))) (if (strbufp x) 1 0))\n" ++ "(def eb-pred-disjoint ((x (or ext-bytes str))) -> i64 (ensures (= result (if (ext-bytes-p x) 1 0))) (if (ext-bytes-p x) 1 0))\n" ++ "(def mb-pred-disjoint ((x (or mut-bytes i64))) -> i64 (ensures (= result (if (mut-bytes-p x) 1 0))) (if (mut-bytes-p x) 1 0))\n").

%% Assemble the ok-src table of xan-st-t7-types from its ordered chunks.
% local
xan_st_t7_types_ok_src() ->
    (xan_st_t7_types_ok_src_1() ++ xan_st_t7_types_ok_src_2()).

%% Self-test table chunk 1/2 of xan-st-t7-types bad-srcs (list items).
% local
xan_st_t7_types_bad_srcs_1() ->
    [
        "(def bad ((x ?)) -> i64 0)",
        "(def bad ((x (?))) -> i64 0)",
        "(def bad ((x (? i64 str))) -> i64 0)",
        "(def bad ((x (? !vec))) -> i64 0)",
        "(def bad ((x (? (!vec i64)))) -> i64 0)",
        "(type UV (!vec i64)) (def bad ((x (? UV))) -> i64 0)",
        "(type ? i64)",
        "(def bad ((x (? i64))) -> i64 (+ x 1))",
        "(def bad ((x (? i64))) -> bool (< x 10))",
        "(def bad ((x (? i64))) -> i64 x)",
        "(def bad ((b bool)) -> (? i64) b)",
        "(def bad ((x (? i64))) -> i64 (if (null x) (+ x 1) 0))",
        "(def bad ((x (? i64))) -> i64 (cond ((null x) (+ x 1)) (t 0)))",
        "(def bad ((v i64-vec) (i (? i64))) -> i64 (i64-vec-ref v i))",
        "(def bad ((v (? i64-vec))) -> i64 (i64-vec-len v))",
        "(def bad ((tp (? (tuple i64 str)))) -> i64 (vec-ref tp 0))",
        "(def bad () -> (? i64) (+ 1152921504606846975 1))",
        "(def bad ((tp tuple)) -> i64 0)",
        "(def bad ((tp (tuple))) -> i64 0)",
        "(def bad ((tp (tuple i64 !vec))) -> i64 0)",
        "(def bad ((tp (tuple (!vec i64)))) -> i64 0)",
        "(type UV (!vec i64)) (def bad ((tp (tuple i64 UV))) -> i64 0)",
        "(type tuple i64)",
        "(def bad ((tp (tuple i64 str))) -> i64 (vec-ref tp 2))",
        "(def bad ((tp (tuple i64 str))) -> i64 (vec-ref tp -1))",
        "(def bad ((tp (tuple i64 str)) (i i64)) -> i64 (requires (and (>= i 0) (< i 2))) (vec-ref tp i))",
        "(def bad ((tp (tuple i64 i64)) (i i64)) -> i64 (vec-ref tp i))",
        "(def bad () -> (tuple i64 str) (vec \"oops\" \"hi\"))",
        "(def bad () -> (tuple i64 str) #(\"oops\" \"hi\"))",
        "(def bad () -> (tuple i64 str) (vec 1))",
        "(def bad () -> (tuple i64 str) #(1 \"hi\" 3))",
        "(def bad ((tp (tuple i64 str))) -> i64 (ensures (= result 3)) (vec-len tp))",
        "(def bad () -> (tuple i64 str) (vec (+ 1152921504606846975 1) \"hi\"))",
        "(def bad-utd-tup ((v (vec i64))) -> (i64 (= result 0)) (bind ((tp (tuple i64 str))) (values (vec (vec-get-or v 0 0) \"hi\")) (if (> (vec-ref tp 0) 1152921504606846975) 1 0)))",
        "(def bad ((f future)) -> future f)",
        "(def bad ((f (future i64))) -> (future i64) f)",
        "(def bad ((f (? (future i64)))) -> i64 0)",
        "(def bad ((tp (tuple i64 (future str)))) -> i64 0)",
        "(def bad ((x i64)) -> i64 (force (future x)))",
        "(def bad ((x i64)) -> i64 (await (spawn-future x)))",
        "(def bad ((f (future))) -> i64 !actors 0)",
        "(def bad ((f (future i64 str))) -> i64 !actors 0)",
        "(def bad ((f (future !vec))) -> i64 !actors 0)",
        "(type UV (!vec i64)) (def bad ((f (future UV))) -> i64 !actors 0)",
        "(type future i64)",
        "(def bad ((g (fn (i64) i64 !e))) -> i64 0)",
        "(def bad ((g (fn (i64) i64 (!io !e)))) -> i64 0)",
        "(def bad ((x i64)) -> i64 !e x)",
        "(def (bad !e) ((g (fn (i64) i64 !other))) -> i64 0)",
        "(def (bad !e) ((x i64)) -> i64 !other x)",
        "(def bad ((g (fn (i64) i64 (!pure !io)))) -> i64 0)",
        "(def bad ((g (fn (i64) i64 (!pure)))) -> i64 0)",
        "(def bad ((g (fn (i64) i64 !vec))) -> i64 0)",
        "(def (bad !io) ((x i64)) -> i64 x)",
        "(def (bad !pure) ((x i64)) -> i64 x)",
        "(def (bad !vec) ((x i64)) -> i64 x)",
        "(def (bad !i64-vec) ((x i64)) -> i64 x)",
        "(def (bad !e !e) ((x i64)) -> i64 x)",
        "(def (bad !) ((x i64)) -> i64 x)",
        "(struct (S !io) (x i64))",
        "(data (D !vec) (Mk (x i64)))",
        "(type (Tz !e !e) (fn (i64) i64 !e))",
        "(def (bad !e) ((x !e)) -> !e x)",
        "(def bad ((g (fn (i64) i64 !io))) -> (fn (i64) i64) g)",
        "(def (bad !e) ((x i64)) -> i64 !e (ensures (= result x)) x)",
        "(def (ef !e) ((x i64)) -> i64 !e x) (def bad ((x i64)) -> i64 (ef x))",
        "(def bad () -> i64 (let ((g (lambda ((v !vec)) 0))) 0))",
        "(def bad () -> i64 (let ((g (lambda ((v (!vec i64))) -> i64 0))) 0))",
        "(type UV (!vec i64)) (def bad () -> i64 (let ((g (lambda ((v UV)) -> i64 0))) 0))",
        "(def bad () -> i64 !io (let ((g (lambda ((v !vec)) 0))) 0))",
        "(def bad () -> (fn (i64) str) (lambda ((x i64)) -> str x))",
        "(def bad () -> (fn (i64) i64) (lambda ((x i64)) -> i64 (+ x 1)))",
        "(def bad () -> (fn (i64) i64) (lambda ((x i64)) -> i64 (/ x 0)))",
        "(def bad () -> (fn (i64) i64) (lambda ((x i64) (x str)) -> i64 x))",
        "(def bad () -> (fn (i64) i64) (lambda ((x i64)) -> i64))",
        "(def bad () -> i64 (let ((g (lambda ((f (future i64))) -> i64 0))) 0))",
        "(def bad () -> i64 (let ((g (lambda ((h (fn (i64) i64 !e))) -> i64 0))) 0))",
        "(def bad () -> (values) 0)",
        "(def bad () -> i64 (values))",
        "(def bad () -> (values i64 !vec) (values 1 nil))",
        "(def bad () -> i64 (bind ((v !vec)) (values nil) 0))",
        "(def bad () -> i64 (mv-let ((v (!vec i64))) (values nil) 0))",
        "(type UV (!vec i64)) (def bad () -> i64 (bind ((v UV)) (values 1) 0))",
        "(def pair-v ((x i64)) -> (values i64 str) (values x \"ok\")) (def bad () -> i64 (bind ((a str) (b i64)) (pair-v 1) b))",
        "(def pair-v ((x i64)) -> (values i64 str) (values x \"ok\")) (def bad () -> i64 (bind ((a i64)) (pair-v 1) a))",
        "(def pair-v ((x i64)) -> (values i64 str) (values x \"ok\")) (def bad () -> i64 (bind ((a i64) (b str) (c i64)) (pair-v 1) a))",
        "(def pair-v ((x i64)) -> (values i64 str) (values x \"ok\")) (def bad () -> i64 (bind ((a i64) (a str)) (pair-v 1) 0))",
        "(def pair-v ((x i64)) -> (values i64 str) (values x \"ok\")) (def bad ((x i64)) -> i64 (requires (and (>= x 0) (< x 100))) (ensures (= result x)) (bind ((n i64) (s str)) (pair-v x) (+ n 1)))",
        "(def bad () -> (values i64 str) (values (+ 1152921504606846975 1) \"a\"))",
        "(def bad ((x (values i64 i64))) -> i64 0)",
        "(struct SVal (x (values i64 i64)))",
        "(data DVal (MkV (x (values i64 i64))))",
        "(def bad ((x (? (values i64 i64)))) -> i64 0)",
        "(def bad ((x (tuple (values i64 i64)))) -> i64 0)",
        "(def bad ((x (vec (values i64 i64)))) -> i64 0)",
        "(def bad () -> i64 (bind ((a (values i64 i64))) (values 1) 0))",
        "(def bad () -> i64 (let ((g (lambda ((x (values i64 i64))) 0))) 0))",
        "(type PR (values i64 i64)) (def bad ((x PR)) -> i64 0)",
        "(type PR (values i64 i64)) (struct SPR (x PR))",
        "(def bad () -> i64 (let ((p (values 1 42))) 0))",
        "(def pair-ii ((x i64)) -> (values i64 i64) (values x 42)) (def bad ((x i64)) -> i64 (let ((p (pair-ii x))) 0))",
        "(def (id a) ((x a)) -> a x) (def bad () -> i64 (bind (a b) (id (values 1 42)) a))"
    ].

%% Self-test table chunk 2/2 of xan-st-t7-types bad-srcs (list items).
% local
xan_st_t7_types_bad_srcs_2() ->
    [
        "(def (id a) ((x a)) -> a x) (def pair-ii ((x i64)) -> (values i64 i64) (values x 42)) (def bad ((x i64)) -> i64 (bind (a b) (id (pair-ii x)) a))",
        "(def bad () -> i64 (match (values 1 42) (_ 0)))",
        "(def bad () -> i64 (case (values 1 42) (else 0)))",
        "(def pair-ii ((x i64)) -> (values i64 i64) (values x 42)) (def bad ((x i64)) -> i64 (bind ((a i64) (b i64)) (values (pair-ii x) 1) (+ a b)))",
        "(def pair-ii ((x i64)) -> (values i64 i64) (values x 42)) (def bad ((x i64)) -> (values i64 i64) (values (pair-ii x)))",
        "(def bad ((x i64)) -> (values i64 i64) (ensures (= 1 1)) (values x 42))",
        "(def c2-f1 ((tp (tuple i64 str))) -> (i64 (= result 0)) (if (> (vec-ref tp 0) 1152921504606846975) 1 0))",
        "(def c2-f2 ((tp (tuple i64 str))) -> (i64 (= result 1)) (if (equal (vec-ref tp 0) (vec-ref tp 0)) 1 0))",
        "(def c2-f3 ((tp (tuple i64 str))) -> i64 (fx+ (vec-ref tp 0) 0))",
        "(def c2-f4 ((tp (tuple (tuple i64 i64) str))) -> i64 (vec-len (vec-ref tp 0)))",
        "(def c2-f5 ((tp (tuple i64 i64)) (i i64)) -> (i64 (= result 0)) (requires (and (>= i 0) (< i 2))) (if (> (vec-ref tp i) 1152921504606846975) 1 0))",
        "(def take-t ((tp (tuple i64 str))) -> i64 (vec-len tp)) (def c2-ex-call ((v (vec i64))) -> i64 (take-t (vec (vec-get-or v 0 0) \"hi\")))",
        "(def c2-ex-ret ((v (vec i64))) -> (tuple i64 str) (vec (vec-get-or v 0 0) \"hi\"))",
        "(def c2-ex-ens ((tp (tuple i64 str))) -> (tuple i64 str) (ensures (equal (vec-ref result 0) (vec-ref result 0))) tp)",
        "(struct STup (tp (tuple i64 str))) (def c2-ex-struct-mk ((v (vec i64))) -> STup (make-STup (vec (vec-get-or v 0 0) \"hi\")))",
        "(struct STup (tp (tuple i64 str))) (def c2-ex-struct-get ((s STup)) -> i64 (vec-len (STup-tp s)))",
        "(def take-opt ((x (? i64))) -> i64 (if (null x) 0 x)) (def c3-ovf () -> i64 (take-opt (+ 1152921504606846975 1)))",
        "(def take-opt ((x (? i64))) -> i64 (if (null x) 0 x)) (def c3-utd-arg ((v (vec i64))) -> i64 (take-opt (vec-get-or v 0 0)))",
        "(def c3-utd-ret ((v (vec i64))) -> (? i64) (vec-get-or v 0 0))",
        "(def c3-utd-lam ((v (vec i64))) -> (fn () (? i64)) (lambda () -> (? i64) (vec-get-or v 0 0)))",
        "(struct SOpt (x (? i64))) (def c3-struct-ovf () -> SOpt (make-SOpt (+ 1152921504606846975 1)))",
        "(def c4-def () -> (values i64) (+ 1152921504606846975 1))",
        "(def c4-def-v () -> (values i64) (values (+ 1152921504606846975 1)))",
        "(def c4-lam () -> (fn () (values i64)) (lambda () -> (values i64) (+ 1152921504606846975 1)))",
        "(def c4-opt () -> (values (? i64)) (+ 1152921504606846975 1))",
        "(def c5-lam-exp () -> (fn () (values i64 str)) (lambda () -> (values i64 str) (values (+ 1152921504606846975 1) \"a\")))",
        "(def c5-lam-inf () -> i64 (let ((g (lambda () (values (+ 1152921504606846975 1) 0)))) 0))",
        "(def c5-lam-opt () -> (fn () (values (? i64) str)) (lambda () -> (values (? i64) str) (values (+ 1152921504606846975 1) \"a\")))",
        "(def (id-mv a) ((x a)) -> (values a i64) (values x 0)) (def c6-mv ((v (vec i64))) -> (i64 (= result 0)) (bind (m k) (id-mv (vec-get-or v 0 0)) (if (> m 1152921504606846975) 1 0)))",
        "(def (rmv a) ((n i64) (x a)) -> (values a i64) (requires (>= n 0)) (decreases n) (if (= n 0) (values x 0) (rmv (- n 1) x))) (def c6-rmv ((v (vec i64))) -> (i64 (= result 0)) (bind (m k) (rmv 1 (vec-get-or v 0 0)) (if (> m 1152921504606846975) 1 0)))",
        "(def (id-opt a) ((x a)) -> (? a) x) (def c6-opt ((v (vec i64))) -> (i64 (= result 0)) (let ((o (id-opt (vec-get-or v 0 0)))) (if (null o) 0 (if (> o 1152921504606846975) 1 0))))",
        "(def (ropt a) ((n i64) (x a)) -> (? a) (requires (>= n 0)) (decreases n) (if (= n 0) x (ropt (- n 1) x))) (def c6-ropt ((v (vec i64))) -> (i64 (= result 0)) (let ((o (ropt 1 (vec-get-or v 0 0)))) (if (null o) 0 (if (> o 1152921504606846975) 1 0))))",
        "(def (id-tup a) ((x a)) -> (tuple a i64) (vec x 0)) (def c6-tup ((v (vec i64))) -> (i64 (= result 0)) (let ((tp (id-tup (vec-get-or v 0 0)))) (if (> (vec-ref tp 0) 1152921504606846975) 1 0)))",
        "(def (rtup a) ((n i64) (x a)) -> (tuple a i64) (requires (>= n 0)) (decreases n) (if (= n 0) (vec x 0) (rtup (- n 1) x))) (def c6-rtup ((v (vec i64))) -> (i64 (= result 2)) (vec-len (rtup 1 (vec-get-or v 0 0))))",
        "(def h1-bool () -> i64 (let ((g (lambda ((b bool)) b))) 0))",
        "(def h1-int () -> i64 (let ((g (lambda ((v (vec i64))) (vec-get-or v 0 0)))) 0))",
        "(def h1-mv () -> i64 (let ((g (lambda ((v (vec i64))) (values (vec-get-or v 0 0) 0)))) 0))",
        "(def h2-ret ((b (? bool))) -> (? bool) b)",
        "(def h2-eq ((b (? bool))) -> (i64 (= result 1)) (if (null b) 1 (if (eq b t) 1 (if b 0 1))))",
        "(struct SB (flag (? bool))) (def h2-st-ret ((s SB)) -> (? bool) (SB-flag s))",
        "(struct SB (flag (? bool))) (def h2-st-eq ((s SB)) -> (i64 (= result 1)) (let ((f (SB-flag s))) (if (null f) 1 (if (eq f t) 1 (if f 0 1)))))",
        "(struct SFut (f (future i64))) (def h3-s ((s SFut)) -> SFut s)",
        "(struct SFut (f (future i64))) (struct OuterF (s SFut)) (def h3-nested ((o OuterF)) -> OuterF o)",
        "(data DFut (DFNone) (DFSome (f (future i64)))) (def h3-d ((d DFut)) -> DFut d)",
        "(data DFut (DFNone) (DFSome (f (future i64)))) (def h3-ctor () -> i64 (let ((d (DFNone))) 0))",
        "(module m2sh (def bad () -> i64 (let ((lambda 1)) (lambda 2))))",
        "(module m2sh2 (def bad () -> i64 (let ((bind 1)) (bind 2))))",
        "(def m3-pure-bare () -> i64 (let ((g (lambda ((x i64)) -> !vec x))) 0))",
        "(def m3-pure-param () -> i64 (let ((g (lambda ((x i64)) -> (!vec i64) x))) 0))",
        "(type UV (!vec i64)) (def m3-pure-alias () -> i64 (let ((g (lambda ((x i64)) -> UV x))) 0))",
        "(def m3-eff-bare () -> i64 !io (let ((g (lambda ((x i64)) -> !vec x))) 0))",
        "(def m3-eff-param () -> i64 !io (let ((g (lambda ((x i64)) -> (!vec i64) x))) 0))",
        "(type UV (!vec i64)) (def m3-eff-alias () -> i64 !io (let ((g (lambda ((x i64)) -> UV x))) 0))",
        "(def launder-v1 ((v (vec i64))) -> (values i64) (vec-get-or v 0 0)) (def bad-v1 ((v (vec i64))) -> (i64 (= result 0)) (if (> (launder-v1 v) 1152921504606846975) 1 0))",
        "(def launder-mv ((n i64) (v (vec i64))) -> (values i64 i64) (requires (>= n 0)) (decreases n) (if (= n 0) (values (vec-get-or v 0 0) 0) (launder-mv (- n 1) v))) (def bad-mv ((v (vec i64))) -> (i64 (= result 0)) (bind ((x i64) (y i64)) (launder-mv 0 v) (if (> x 1152921504606846975) 1 0)))",
        "(def bad-lam-unann-param () -> (fn (i64) i64) (lambda (x) -> i64 (if (> x 1152921504606846975) (/ 1 0) 0)))",
        "(def bad-lam-unann-ret ((v (vec i64))) -> (fn () i64) (lambda () (vec-get-or v 0 0)))",
        "(def bad-bang-eb ((x !ext-bytes)) -> !ext-bytes x)",
        "(def bad-bang-mb ((x !mut-bytes)) -> !mut-bytes x)",
        "(type strbuf i64)",
        "(type ext-bytes i64)",
        "(type mut-bytes i64)",
        "(def (bad-eff-sb !strbuf) ((x i64)) -> i64 x)",
        "(def bad-mb-mut ((m mut-bytes)) -> i64 (mut-bytes-set-u8! m 0 1))",
        "(def bad-eb-wrap ((h i64)) -> ext-bytes (ffi-ext-bytes-wrap h))",
        "(def bad-pat-eb ((v any)) -> i64 (match v ((: x ext-bytes) 1) (_ 0)))",
        "(def bad-pat-mb ((v any)) -> i64 (match v ((: x mut-bytes) 1) (_ 0)))"
    ].

%% Assemble the bad-srcs table of xan-st-t7-types from its ordered chunks.
% local
xan_st_t7_types_bad_srcs() ->
    (xan_st_t7_types_bad_srcs_1() ++ xan_st_t7_types_bad_srcs_2()).

%% Test 14: T7 typing and effect parity ((? T), (tuple ...), future/(future T), 3-arg fn & !e, typed lambda, values + bind/mv-let).
% !caps: !io
xan_st_t7_types() ->
    OkSrc = xan_st_t7_types_ok_src(),
    OkR = xan_verify_source(OkSrc),
    BadSrcs = xan_st_t7_types_bad_srcs(),
    BadR = xan_st_all_rejected(BadSrcs, 0),
    EqM1 = xan_verify_opt_equiv(
        "(def opt-inc ((x (? i64))) -> i64 (requires (not (null x)) (>= x 0) (< x 100)) (fx* x 2))",
        "(def opt-inc ((x (? i64))) -> i64 (requires (not (null x)) (>= x 0) (< x 100)) (fxshl x 1))"
    ),
    Ok = case al_truthy(al_car(OkR)) of
        true ->
            case al_truthy(al_car(BadR)) of true -> al_car(EqM1); false -> nil end;
        false -> nil
    end,
    xan_st_report(
        "t7-types-values-nullable-tuple-lambda-eff",
        Ok,
        case al_truthy(Ok) of
            true -> (xan_st_vstats(al_cdr(OkR)) ++ " " ++ xan_st_rej_count(BadR, BadSrcs) ++ " equiv_m1=ok");
            false -> case al_null(al_car(OkR)) of
                true -> ("positive suite failed: " ++ al_cdr(OkR));
                false -> case al_null(al_car(EqM1)) of
                    true -> ("M1 equiv failed: " ++ al_cdr(EqM1));
                    false -> al_cdr(BadR)
                end
            end
        end
    ).

%% True for an exact borrow head name (lowercased), never a prefix: `&rest` and `&open` are not borrows.
% -spec xan_t18c_bor_head_p(any()) -> boolean().
xan_t18c_bor_head_p(S) ->
    (is_list(S) andalso
        ((S =:= "&vec") orelse
            (S =:= "&map") orelse
            (S =:= "&record") orelse
            (S =:= "&strbuf") orelse
            (S =:= "&i64-vec") orelse
            (S =:= "&f64-vec") orelse
            (S =:= "&f32-vec") orelse
            (S =:= "&i32-vec") orelse
            (S =:= "&u8-vec"))).

%% The base type of a borrow type (`(&vec T)` -> `(vec T)`, `&strbuf` -> `strbuf`); any other type unchanged.
xan_t18c_erase_type(Ty) ->
    case (is_atom(Ty) andalso
        (not (Ty =:= nil orelse Ty =:= [])) andalso
        al_truthy(xan_t18c_bor_head_p(string:lowercase(al_str(Ty))))) of
        true -> al_sym(al_sub(al_str(Ty), 1, al_len(al_str(Ty))));
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso
            is_atom(al_car(Ty)) andalso
            (not al_null(al_car(Ty))) andalso
            al_truthy(xan_t18c_bor_head_p(string:lowercase(al_str(al_car(Ty)))))) of
            true -> al_cons(al_sym(al_sub(al_str(al_car(Ty)), 1, al_len(al_str(al_car(Ty))))), al_cdr(Ty));
            false -> Ty
        end
    end.

%% Reverses `acc` in front of an (improper) tail.
xan_t18c_rev_tail(Acc, Tail) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> Tail;
        false -> xan_t18c_rev_tail(al_cdr(Acc), al_cons(al_car(Acc), Tail))
    end.

%% A parameter list with the top-level type of every `(name Type ...)` parameter erased.
xan_t18c_erase_params(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> xan_t18c_rev_tail(Acc, Ps);
        false ->
            P = al_car(Ps),
            xan_t18c_erase_params(
                al_cdr(Ps),
                al_cons(case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                    true -> [al_car(P) | al_cons(xan_t18c_erase_type(al_car(al_cdr(P))), al_cdr(al_cdr(P)))];
                    false -> P
                end, Acc)
            )
    end.

%% One top-level form with borrow parameter types erased (`def` / `def-` and long forms; `module` bodies).
xan_t18c_erase_form(F) ->
    case (not ((is_list(F) andalso F =/= []) andalso
        is_atom(al_car(F)) andalso
        (not al_null(al_car(F))) andalso
        al_pairp(al_cdr(F)))) of
        true -> F;
        false ->
            H = string:lowercase(al_str(al_car(F))),
            case (((H =:= "def") orelse (H =:= "def-") orelse (H =:= "defun") orelse (H =:= "defun-local")) andalso
                al_pairp(al_cdr(al_cdr(F)))) of
                true -> [al_car(F) | [al_car(al_cdr(F)) | al_cons(xan_t18c_erase_params(al_car(al_cdr(al_cdr(F))), nil), al_cdr(al_cdr(al_cdr(F))))]];
                false -> case (H =:= "module") of
                    true -> [al_car(F) | al_cons(al_car(al_cdr(F)), xan_t18c_erase_forms(al_cdr(al_cdr(F)), nil))];
                    false -> F
                end
            end
    end.

%% Every top-level form with borrow parameter types erased.
xan_t18c_erase_forms(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> xan_t18c_rev_tail(Acc, Forms);
        false -> xan_t18c_erase_forms(al_cdr(Forms), al_cons(xan_t18c_erase_form(al_car(Forms)), Acc))
    end.

%% Wave-T18 suite: a contract over `&` borrow parameters verifies with the same VC and certificate counts as its
%% base-type twin, the two are certified equivalent, and a borrow type outside a parameter fails closed.
% !caps: (!io !try)
xan_st_t18c_borrows() ->
    Sb = "(def f ((v (&vec i64)) (m (&map str i64))) -> i64 (ensures (>= result 0)) (len v))",
    Sp = "(def f ((v (vec i64)) (m (map str i64))) -> i64 (ensures (>= result 0)) (len v))",
    Rb = xan_verify_source(Sb),
    Rp = xan_verify_source(Sp),
    Eq = xan_verify_opt_equiv(Sb, Sp),
    Rf = xan_verify_source("(struct S (a (&vec i64)))\n(def g ((s S)) -> i64 1)"),
    Rl = xan_verify_source("(def h ((v (list (&vec i64)))) -> i64 1)"),
    Ok = case al_truthy(al_car(Rb)) of
        true ->
            case al_truthy(al_car(Rp)) of
                true ->
                    case (al_at(al_cdr(Rb), 3) =:= al_at(al_cdr(Rp), 3)) of
                        true ->
                            case (al_at(al_cdr(Rb), 4) =:= al_at(al_cdr(Rp), 4)) of
                                true ->
                                    case al_truthy(al_car(Eq)) of
                                        true ->
                                            (al_null(al_car(Rf)) andalso al_null(al_car(Rl)));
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
    xan_st_report(
        "t18c-borrows",
        Ok,
        case (not al_truthy(al_car(Rb))) of
            true -> ("borrow positive failed: " ++ al_str(al_cdr(Rb)));
            false -> case (not al_truthy(al_car(Rp))) of
                true -> ("base twin failed: " ++ al_str(al_cdr(Rp)));
                false -> case (not al_truthy(al_car(Eq))) of
                    true -> ("borrow erasure not certified equivalent: " ++ al_str(al_cdr(Eq)));
                    false -> case al_truthy(al_car(Rf)) of
                        true -> "a borrow struct field was accepted";
                        false -> case al_truthy(al_car(Rl)) of
                            true -> "a nested borrow type was accepted";
                            false -> case (not al_truthy(Ok)) of
                                true -> "VC or certificate counts differ from the base-type twin";
                                false -> ("vcs=" ++ al_str(al_at(al_cdr(Rb), 3)) ++ " kernel_certs=" ++ al_str(al_at(al_cdr(Rb), 4)) ++ " equiv=1/1 rejected=2/2")
                            end
                        end
                    end
                end
            end
        end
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

al_eq(A, B) -> A =:= B.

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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

