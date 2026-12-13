% [Alien pure view (erlang) | 140 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xan_vc_eval_measures/5, xan_vc_prove_all_nonneg/3, xan_vc_prove_entry_measures/5, xan_st_with_counts/3, xan_vc_prove_lex_dec/3, xan_vc_collect_adt_sizes/5, xan_vc_prove_adt_dec/3, xan_type_list_has_tparam_p/2, xan_type_has_tparam_p/2, xan_mark_poly_ret_list/4, xan_kind_list_has_tparam_p/1, xan_kind_has_tparam_p/1, xan_mark_poly_ret_kind/3, xan_vc_bind_call_env/6, xan_sig_param_guards/1, xan_sig_param_guarded_p/1, xan_sig_ret_bare_tparam_p/1, xan_ev_guard_kind/1, xan_vc_guard_ret_brs/4, xan_vc_check_arg_kinds/3, xan_vc_eval_vec_lit/2, xan_vc_eval_vec_lit_datum/3, xan_vc_eval_tuple_lit_elems/4, xan_vc_eval_vec_lit_typed/3, xan_vc_check_vec_homog_elems/4, xan_vc_infer_tuple_kinds/3, xan_vc_prove_tuple_slot_ranges/4, xan_any_utd_p/1, xan_vc_eval_vec_ctor_brs/4, xan_vc_eval_vec_ctor/5, xan_vc_narrow_root_vid/2, xan_vc_narrow_var_pred_in_ests/5, xan_vc_narrow_fixnum_in_ests/4, xan_vc_narrow_nonnull_and/2, xan_vc_narrow_nonnull_or_false/2, xan_vc_narrow_nonnull_ests/3, xan_vc_has_values_kind_p/1, xan_vc_check_single_value_brs/1, xan_vc_eval_values_brs/2, xan_vc_resolve_bind_specs/4, xan_vc_all_nonnull_p/1, xan_vc_project_val_slots/6, xan_vc_bind_one_slot_list/7, xan_vc_bind_from_arg_brs/6, xan_vc_bind_from_prod_brs/6, xan_vc_eval_bind/6, xan_vc_resolve_lambda_params/5, xan_vc_lambda_param_guards/2, xan_vc_check_ret_value_ex/7, xan_vc_check_ret_value/6, xan_vc_check_lambda_brs/6, xan_vc_eval_lambda/5, xan_vc_eval_or_split_brs/3, xan_vc_eval_or_on_ests/5, xan_vc_eval_or/5, xan_vc_eval_and_on_ests/5, xan_vc_eval_and/5, xan_vc_eval/5, xan_vc_eval_if/6, xan_vc_eval_app/8, xan_vc_eval_app_b/8, xan_vc_sts_to_brs/4, xan_vc_eval_on_sts/6, xan_vc_cond_map_ests/5, xan_vc_ests_to_false_brs/2, xan_vc_eval_cond_clauses/5, xan_case_validate_clauses/3, xan_case_key_tag/1, xan_case_add_keys/2, xan_vc_case_match_keys/4, xan_vc_case_match_key_list/5, xan_vc_case_one_key/6, xan_vc_eval_case_clauses/8, xan_vc_case_split_sts/6, xan_vc_eval_case_brs/6, xan_vc_eval_match_brs/6, xan_vc_eval_cons_brs/3, xan_field_type_guarded_p/2, xan_field_guards/3, xan_vc_eval_adt_ctor/5, xan_build_sopmap_fields/6, xan_put_sym_list/3, xan_build_sopmap/3, xan_struct_fields_all_int_p/3, xan_struct_is_raw_i64_p/3, xan_vc_eval_struct_op/5, xan_vc_eval_struct_with/14, xan_vc_build_updated_fields/10, xan_vc_inst_fn_sig/6, xan_vc_contract_guard_check/4, xan_vc_eval_fn_call/5, xan_vc_alloc_params_g/9, xan_vc_alloc_params/8, xan_vc_check_values_ret_ranges/6, xan_vc_check_ensures_on_brs/9, xan_vc_assume_preds_ests/3, xan_vc_assume_requires_ests/4, xan_vc_verify_typed_defun/11, xan_has_adt_kind_p/1, xan_vc_verify_defun_on_req_sts/10, xan_del_syms/2, xan_untyped_f64_lit_p/1, xan_untyped_elem_const_ok_p/2, xan_untyped_elem_list_ok_p/2, xan_untyped_is_fx_lit/1, xan_untyped_int_const_list_p/1, xan_untyped_int_const_expr_p/1, xan_untyped_fx_const_ok_p/2, xan_is_typed_vec_op_p/1, xan_untyped_const_vec_info/2, xan_untyped_match_has_catchall_p/2, xan_untyped_safety_list/8, xan_untyped_safety_binds/11, xan_untyped_safety_expr/8, xan_untyped_safety_ops/11, xan_untyped_safety_cond/8, xan_untyped_safety_case/8, xan_untyped_safety_match/8, xan_vc_verify_law/10, xan_repeat_kind/3, xan_has_any_nonnull_p/1, xan_bind_fn_tparams/2, xan_typed_param_kinds_in/5, xan_try_build_tsig_core/5, xan_try_build_tsig/4, xan_build_tsigs/5, xan_audit_all_defuns/8, xan_audit_all_laws/9, xan_verify_all_defuns/14, xan_verify_all_laws/13, xan_norm_struct_form/1, xan_norm_struct_forms/2, xan_mnorm_clauses/2, xan_mnorm_match_form/1, xan_mnorm_eval/2, xan_mnorm_cont/2]).

%% Evaluate all expressions in a (decreases ...) tuple into non-negative integer measure term IDs.
xan_vc_eval_measures(Decs, Env, St, Genv, Acc) ->
    case (Decs =:= nil orelse Decs =:= []) of
        true -> [true | al_cons(lists:reverse(Acc), St)];
        false ->
            xan_let_ok(
                (r(xan_vc_eval_measure_expr(al_car(Decs), Env, St, Genv)))(),
                xan_vc_eval_measures(al_cdr(Decs), Env, al_cdr(r), Genv, al_cons(al_car(r), Acc))
            )
    end.

%% Build lexicographic strict decrease negated states:
%% Must prove: all cur_j >= 0, all arg_j >= 0, AND (arg_0 < cur_0 \/ (arg_0 = cur_0 /\ arg_1 < cur_1) \/ ...)
xan_vc_prove_all_nonneg(Ids, St, Desc) ->
    case (Ids =:= nil orelse Ids =:= []) of
        true -> al_cons(true, St);
        false ->
            xan_let_ok(
                (r(xan_vc_prove_le(St, xan_lin_var_c(al_car(Ids), -1), (Desc ++ " >= 0"))))(),
                xan_vc_prove_all_nonneg(al_cdr(Ids), r, Desc)
            )
    end.

%% V-06: the compiled `decreases` check traps unless every int measure is >= 0 on entry, so prove that under the
%% requires for recursive and non-recursive functions alike (list/vector lengths and ADT sizes are never negative).
xan_vc_prove_entry_measures(Decs, Env, St, Genv, Nm) ->
    case (Decs =:= nil orelse Decs =:= []) of
        true -> al_cons(true, St);
        false ->
            xan_let_ok(
                (er(xan_vc_eval(al_car(Decs), Env, St, Genv, nil)))(),
                case (not (xan_proper_list_len(er) =:= 1)) of
                    true -> al_cons(nil, "decreases measure must be deterministic (single branch)");
                    false ->
                        B = al_car(er),
                        Id = al_at(B, 0),
                        K = al_at(B, 1),
                        S1 = al_at(B, 2),
                        case al_truthy(xan_int_k_p(K)) of
                            true ->
                                xan_let_ok(
                                    (s2(xan_vc_prove_le(S1, xan_lin_var_c(Id, -1), ("decreases measure >= 0 on entry to " ++ al_str(Nm)))))(),
                                    xan_vc_prove_entry_measures(al_cdr(Decs), Env, s2, Genv, Nm)
                                );
                            false -> xan_vc_prove_entry_measures(al_cdr(Decs), Env, S1, Genv, Nm)
                        end
                end
            )
    end.

%% Preserve updated VC and certificate counters from a sub-proof without leaking temporary path hypotheses.
xan_st_with_counts(St, NVc, NCert) ->
    al_vec([
        al_at(St, 0),
        al_at(St, 1),
        al_at(St, 2),
        al_at(St, 3),
        al_at(St, 4),
        al_at(St, 5),
        NVc,
        NCert,
        xan_st_evs(St),
        xan_st_mode(St)
    ]).

%% Lex decrease check: cur-ids and arg-ids (non-empty same length).
%% To prove (a0 < c0 \/ (a0 = c0 /\ rest)):
%% Refute (a0 > c0) AND refute (a0 = c0 /\ ~rest), NEVER leaking temporary a0 = c0 into returned state!
xan_vc_prove_lex_dec(CurIds, ArgIds, St) ->
    case (CurIds =:= nil orelse CurIds =:= []) of
        true -> al_cons(nil, "Verification failed: decreases measure did not strictly decrease");
        false ->
            C0 = al_car(CurIds),
            A0 = al_car(ArgIds),
            xan_let_ok(
                (st1(xan_vc_prove_le(St, xan_lin_diff(A0, C0), "decreases measure <= previous")))(),
                begin
                    StEq = xan_st_add_eq_int(st1, xan_lin_diff(A0, C0)),
                    case al_null(al_cdr(CurIds)) of
                        true ->
                            Dr = xan_st_check_dead(StEq),
                            case (al_car(Dr) =:= dead) of
                                true -> al_cons(true, xan_st_bump_vc(st1, 1, 1));
                                false -> case (al_car(Dr) =:= 'kernel-err') of
                                    true -> al_cons(nil, al_cdr(Dr));
                                    false -> al_cons(nil, "Verification failed: decreases measure not strictly smaller")
                                end
                            end;
                        false ->
                            xan_let_ok(
                                (r2(xan_vc_prove_lex_dec(al_cdr(CurIds), al_cdr(ArgIds), StEq)))(),
                                al_cons(true, xan_st_with_counts(st1, al_at(r2, 6), al_at(r2, 7)))
                            )
                    end
                end
            )
    end.

%% Collect entry and recursive-call sizeof term IDs for all ADT parameters in fixed parameter order.
xan_vc_collect_adt_sizes(AdtPs, ArgIds, St, CAcc, AAcc) ->
    case (AdtPs =:= nil orelse AdtPs =:= []) of
        true -> al_vec([lists:reverse(CAcc), lists:reverse(AAcc), St]);
        false ->
            P = al_car(AdtPs),
            Pidx = al_car(P),
            Pvid = al_cdr(P),
            Avid = al_nth(Pidx, ArgIds),
            Sr1 = xan_st_sizeof(St, Pvid),
            Sr2 = xan_st_sizeof(al_cdr(Sr1), Avid),
            xan_vc_collect_adt_sizes(
                al_cdr(AdtPs),
                ArgIds,
                al_cdr(Sr2),
                al_cons(al_car(Sr1), CAcc),
                al_cons(al_car(Sr2), AAcc)
            )
    end.

%% Structural ADT termination: FIXED global lexicographic order over (sizeof(adt_0), ..., sizeof(adt_{k-1})).
%% Every sizeof(t) >= 1 >= 0, so lex order over Nat^k is strictly well-founded across all call sites!
xan_vc_prove_adt_dec(AdtPs, ArgIds, St) ->
    case (AdtPs =:= nil orelse AdtPs =:= []) of
        true -> al_cons(nil, "Verification failed: recursive call requires (decreases ...) or ADT structural param");
        false ->
            Sv = xan_vc_collect_adt_sizes(AdtPs, ArgIds, St, nil, nil),
            Cids = al_at(Sv, 0),
            Aids = al_at(Sv, 1),
            St1 = al_at(Sv, 2),
            xan_vc_prove_lex_dec(Cids, Aids, St1)
    end.

%% Return true if any type expression in a list mentions a symbol from tps.
xan_type_list_has_tparam_p(Xs, Tps) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(xan_type_has_tparam_p(al_car(Xs), Tps)) of
            true -> true;
            false -> xan_type_list_has_tparam_p(al_cdr(Xs), Tps)
        end
    end.

%% Return true if a type expression mentions any function type parameter from tps (recursively).
xan_type_has_tparam_p(Ty, Tps) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> nil;
        false -> case is_atom(Ty) of
            true -> (not al_null(member(Ty, Tps)));
            false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                al_truthy(xan_proper_list_p(Ty)) andalso
                is_atom(al_car(Ty))) of
                true -> Hd = al_car(Ty),
                S = string:lowercase(al_str(al_car(Ty))),
                case ((Hd =:= '__xan_nom') orelse (S =:= "struct")) of
                    true -> nil;
                    false -> case ((S =:= "fn") andalso
                        ((xan_proper_list_len(Ty) =:= 3) orelse (xan_proper_list_len(Ty) =:= 4)) andalso
                        al_truthy(xan_proper_list_p(al_car(al_cdr(Ty))))) of
                        true -> case xan_type_list_has_tparam_p(al_car(al_cdr(Ty)), Tps) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xan_type_has_tparam_p(al_nth(2, Ty), Tps)
                        end;
                        false -> xan_type_list_has_tparam_p(al_cdr(Ty), Tps)
                    end
                end;
                false -> nil
            end
        end
    end.

%% Apply per-slot utd wrapping to a polymorphic (values ...) return kind for slots mentioning tps.
xan_mark_poly_ret_list(RawTys, InstKs, Tps, Acc) ->
    case ((RawTys =:= nil orelse RawTys =:= []) orelse (InstKs =:= nil orelse InstKs =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            xan_mark_poly_ret_list(
                al_cdr(RawTys),
                al_cdr(InstKs),
                Tps,
                al_cons(xan_mark_poly_ret_kind(al_car(RawTys), al_car(InstKs), Tps), Acc)
            )
    end.

%% Return true if any semantic kind in a list contains an abstract (tparam . sym) kind.
xan_kind_list_has_tparam_p(Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_truthy(xan_kind_has_tparam_p(al_car(Ks))) of
            true -> true;
            false -> xan_kind_list_has_tparam_p(al_cdr(Ks))
        end
    end.

%% Return true if a semantic kind contains an abstract (tparam . sym) kind.
xan_kind_has_tparam_p(K) ->
    case (not (is_list(K) andalso K =/= [])) of
        true -> nil;
        false -> case (al_car(K) =:= tparam) of
            true -> true;
            false -> case ((al_car(K) =:= utd) orelse
                (al_car(K) =:= list) orelse
                (al_car(K) =:= vec) orelse
                (al_car(K) =:= pvec) orelse
                (al_car(K) =:= opt) orelse
                (al_car(K) =:= pid)) of
                true -> xan_kind_has_tparam_p(al_cdr(K));
                false -> case ((al_car(K) =:= tuple) orelse (al_car(K) =:= values) orelse (al_car(K) =:= union)) of
                    true -> xan_kind_list_has_tparam_p(al_cdr(K));
                    false -> case ((al_car(K) =:= map) orelse (al_car(K) =:= pair)) of
                        true -> case xan_kind_has_tparam_p(al_car(al_cdr(K))) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xan_kind_has_tparam_p(al_cdr(al_cdr(K)))
                        end;
                        false -> case (al_car(K) =:= fn) of
                            true -> case xan_kind_list_has_tparam_p(al_car(al_cdr(K))) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xan_kind_has_tparam_p(al_cdr(al_cdr(K)))
                            end;
                            false -> case (al_car(K) =:= 'fn-eff') of
                                true -> case xan_kind_list_has_tparam_p(al_car(al_cdr(al_cdr(K)))) of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        xan_kind_has_tparam_p(al_cdr(al_cdr(al_cdr(K))))
                                end;
                                false -> case ((al_car(K) =:= struct) orelse (al_car(K) =:= data)) of
                                    true -> xan_kind_list_has_tparam_p(al_cdr(al_cdr(K)));
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Mark instantiated return kinds (and individual (values ...) slots) mentioning unguarded type parameters as utd (C6).
xan_mark_poly_ret_kind(RawRt, InstK, Tps) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> InstK;
        false -> case (al_truthy(xan_values_kind_p(InstK)) andalso
            (is_list(RawRt) andalso RawRt =/= []) andalso
            is_atom(al_car(RawRt)) andalso
            (string:lowercase(al_str(al_car(RawRt))) =:= "values")) of
            true -> al_cons(values, xan_mark_poly_ret_list(al_cdr(RawRt), al_cdr(InstK), Tps, nil));
            false -> case (al_truthy(xan_type_has_tparam_p(RawRt, Tps)) andalso
                (not al_truthy(xan_kind_has_tparam_p(InstK)))) of
                true -> xan_utd_kind(InstK);
                false -> InstK
            end
        end
    end.

%% Bind callee params to argument ids/kinds: a guarded scalar/non-bool/non-opt/non-tuple param (gs flag) binds an
%% unvalidated argument with the formal kind; polymorphic, bool, (? T), and tuple params keep their actual kind.
xan_vc_bind_call_env(Pnames, Aids, Aks, Pks, Gs, Env) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> Env;
        false ->
            Ak = al_car(Aks),
            Pk = al_car(Pks),
            Bk = case (al_truthy(xan_utd_p(Ak)) andalso
                al_truthy(al_car(Gs)) andalso
                (not (Pk =:= nil orelse Pk =:= [])) andalso
                (not al_truthy(xan_bool_or_opt_bool_p(Pk))) andalso
                (not al_truthy(xan_opt_kind_p(Pk))) andalso
                (not al_truthy(xan_union_kind_p(Pk))) andalso
                (not al_truthy(xan_tuple_kind_p(Pk)))) of
                true -> Pk;
                false -> Ak
            end,
            xan_vc_bind_call_env(
                al_cdr(Pnames),
                al_cdr(Aids),
                al_cdr(Aks),
                al_cdr(Pks),
                al_cdr(Gs),
                al_put(Env, al_car(Pnames), al_cons(al_car(Aids), Bk))
            )
    end.

%% Per-parameter validation flags of a signature (xan-vc-bind-call-env, xan-vc-guard-int-args): a parameter mentioning a
%% function type parameter is never trusted as its formal kind, since its guard checks only the outer shape.
xan_sig_param_guards(Sig) ->
    Tps = al_at(Sig, 8),
    Ptys = al_at(Sig, 9),
    case (Tps =:= nil orelse Tps =:= []) of
        true -> xan_repeat_kind(xan_proper_list_len(al_at(Sig, 0)), true, nil);
        false -> xan_list_map(fun(Pt) -> (not al_truthy(xan_type_has_tparam_p(Pt, Tps))) end, Ptys)
    end.

%% Per-parameter runtime-guard flags of a signature for xan-vc-contract-guard-check: the compiler emits an entry guard for
%% every parameter whose declared type has a checked code (xan-field-type-guarded-p mirrors xa-norm-type-in), so a
%% polymorphic `(list a)`, `(vec a)`, `(G a)`, `(tuple a i64)`, `(map k v)`, `(pair a b)` or `(fn (a) b)` parameter is
%% guarded too; only a bare type parameter, `any`, `bool` and their `(? T)` forms are not.
xan_sig_param_guarded_p(Sig) ->
    Tps = al_at(Sig, 8),
    Ptys = al_at(Sig, 9),
    case (Tps =:= nil orelse Tps =:= []) of
        true -> xan_repeat_kind(xan_proper_list_len(al_at(Sig, 0)), true, nil);
        false -> xan_list_map(fun(Pt) -> xan_field_type_guarded_p(Pt, Tps) end, Ptys)
    end.

%% Does a signature's return type mention any function type parameter (unguarded polymorphic return, C6)?
xan_sig_ret_bare_tparam_p(Sig) ->
    xan_type_has_tparam_p(al_at(Sig, 10), al_at(Sig, 8)).

%% Trap-event kind of a runtime return/field guard check: fix61 for i64, else the guarded kind's printed form.
xan_ev_guard_kind(K) ->
    case (K =:= int) of
        true -> fix;
        false -> case (K =:= exint) of
            true -> int;
            false -> al_cons(ret, format_sexp(K))
        end
    end.

%% Apply an inlined callee's runtime return guard to its result branches: an unvalidated result of a guarded concrete
%% non-values/non-bool/non-opt/non-tuple kind is validated by the return guard (a trap event); unguarded, values, bool,
%% (? T) and tuple results, and every result inside a contract (mode 'off, where no guard runs), stay utd.
xan_vc_guard_ret_brs(Brs, RetK, Guarded, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            K = al_at(B, 1),
            EffRet = xan_unwrap_single_val(RetK),
            case (al_truthy(Guarded) andalso
                (not al_truthy(xan_values_kind_p(RetK))) andalso
                al_truthy(xan_utd_p(K)) andalso
                (not (xan_st_mode(al_at(B, 2)) =:= off)) andalso
                (not al_truthy(xan_bool_or_opt_bool_p(EffRet))) andalso
                (not al_truthy(xan_opt_kind_p(EffRet))) andalso
                (not al_truthy(xan_union_kind_p(EffRet))) andalso
                (not al_truthy(xan_tuple_kind_p(EffRet))) andalso
                al_truthy(xan_kind_compat_p(al_cdr(K), EffRet))) of
                true ->
                    xan_let_ok(
                        (se(xan_st_event(al_at(B, 2), xan_ev_guard_kind(EffRet), [al_at(B, 0)])))(),
                        xan_vc_guard_ret_brs(
                            al_cdr(Brs),
                            RetK,
                            Guarded,
                            al_cons(al_vec([
                                al_at(B, 0),
                                EffRet,
                                case (EffRet =:= int) of
                                    true -> xan_st_assume_range(se, al_at(B, 0), xan_fx_min(), xan_fx_max());
                                    false -> se
                                end
                            ]), Acc)
                        )
                    );
                false -> xan_vc_guard_ret_brs(al_cdr(Brs), RetK, Guarded, al_cons(B, Acc))
            end
    end.

%% Verify call argument count and kind compatibility against a function or constructor signature; the callee's
%% or constructor's runtime guard re-validates an unvalidated (utd) argument's top-level shape.
xan_vc_check_arg_kinds(Aks, Pkinds, FnNm) ->
    case ((Aks =:= nil orelse Aks =:= []) andalso (Pkinds =:= nil orelse Pkinds =:= [])) of
        true -> [true];
        false -> case ((Aks =:= nil orelse Aks =:= []) orelse (Pkinds =:= nil orelse Pkinds =:= [])) of
            true -> xan_err_cat("Arity mismatch in call to ", al_str(FnNm));
            false -> case (not al_truthy(xan_kind_guard_compat_p(al_car(Aks), al_car(Pkinds), true))) of
                true -> al_cons(nil, ("Type mismatch in call to " ++ al_str(FnNm) ++ ": expected " ++ al_str(al_car(Pkinds)) ++ ", got " ++ al_str(al_car(Aks))));
                false -> xan_vc_check_arg_kinds(al_cdr(Aks), al_cdr(Pkinds), FnNm)
            end
        end
    end.

%% Constant vector literals #(...) / (__xa_vec_lit ...) have kind 'vec and exact length n.
%% Elements can be heterogeneous quoted datums, so do NOT assert element types.
xan_vc_eval_vec_lit(St, N) ->
    Ar = xan_st_alloc_fresh(St, al_vec([var, "__vec_lit", vec])),
    [true | [al_vec([al_car(Ar), vec, xan_st_assume_vlen(al_cdr(Ar), al_car(Ar), N)])]].

%% Evaluate one quoted datum inside a vector literal against an expected tuple slot kind.
xan_vc_eval_vec_lit_datum(El, Ek, St) ->
    case is_number(El) of
        true -> Cr = xan_st_int_const(St, El),
        Id = al_car(Cr),
        S1 = al_cdr(Cr),
        case (not al_truthy(xan_kind_compat_p(int, Ek))) of
            true -> al_cons(nil, ("Tuple literal element type mismatch: expected " ++ al_str(Ek) ++ ", got int"));
            false ->
                xan_let_ok(
                    (s2(
                        case ((Ek =:= int) orelse al_truthy(xan_kind_opt_or_union_has_int_p(Ek))) of
                            true -> xan_vc_prove_range(S1, Id, xan_fx_min(), xan_fx_max(), "tuple literal i64 element fix61");
                            false -> al_cons(true, S1)
                        end
                    ))(),
                    [true | al_cons(Id, s2)]
                )
        end;
        false -> case is_list(El) of
            true -> case (not al_truthy(xan_kind_compat_p(str, Ek))) of
                true -> al_cons(nil, ("Tuple literal element type mismatch: expected " ++ al_str(Ek) ++ ", got str"));
                false ->
                    Ar = xan_st_lit(St, El, str),
                    Lr = xan_st_vlen(al_cdr(Ar), al_car(Ar)),
                    S2 = xan_st_add_eq_int(al_cdr(Lr), xan_lin_add(xan_lin_var(al_car(Lr)), xan_lin_const((0 - al_len(El))))),
                    [true | al_cons(al_car(Ar), S2)]
            end;
            false -> case (El =:= true) of
                true -> case (not al_truthy(xan_kind_compat_p(bool, Ek))) of
                    true -> al_cons(nil, ("Tuple literal element type mismatch: expected " ++ al_str(Ek) ++ ", got bool"));
                    false -> [true | al_cons(xan_st_true_id(), St)]
                end;
                false -> case (El =:= nil orelse El =:= []) of
                    true -> case al_truthy(xan_list_kind_p(Ek)) of
                        true -> Ar_1 = xan_st_lit(St, nil, Ek),
                        Lr_1 = xan_st_vlen(al_cdr(Ar_1), al_car(Ar_1)),
                        S2_1 = xan_st_add_eq_int(al_cdr(Lr_1), xan_lin_var(al_car(Lr_1))),
                        [true | al_cons(al_car(Ar_1), S2_1)];
                        false -> case al_truthy(xan_opt_kind_p(Ek)) of
                            true -> Ar_2 = xan_st_lit(St, nil, Ek),
                            [true | al_cons(al_car(Ar_2), al_cdr(Ar_2))];
                            false -> case (Ek =:= bool) of
                                true -> [true | al_cons(xan_st_false_id(), St)];
                                false -> al_cons(nil, ("Tuple literal element type mismatch: expected " ++ al_str(Ek) ++ ", got nil"))
                            end
                        end
                    end;
                    false -> case is_atom(El) of
                        true -> case (not al_truthy(xan_kind_compat_p(sym, Ek))) of
                            true -> al_cons(nil, ("Tuple literal element type mismatch: expected " ++ al_str(Ek) ++ ", got sym"));
                            false ->
                                Ar_3 = xan_st_lit(St, El, sym),
                                [true | al_cons(al_car(Ar_3), al_cdr(Ar_3))]
                        end;
                        false -> case (is_tuple(El) andalso element(1, El) =:= al_vec) of
                            true -> xan_let_ok(
                                (brs(xan_vc_eval_vec_lit_typed(St, xan_vec_to_list(El), Ek)))(),
                                begin
                                    B = al_car(brs),
                                    case (not al_truthy(xan_kind_compat_p(al_at(B, 1), Ek))) of
                                        true -> al_cons(nil, ("Tuple literal nested vector mismatch: expected " ++ al_str(Ek) ++ ", got " ++ al_str(al_at(B, 1))));
                                        false -> [true | al_cons(al_at(B, 0), al_at(B, 2))]
                                    end
                                end
                            );
                            false -> al_cons(nil, "Unsupported datum in tuple vector literal")
                        end
                    end
                end
            end
        end
    end.

%% Check all quoted elements of a vector literal against expected tuple element kinds.
xan_vc_eval_tuple_lit_elems(Els, Eks, St, Acc) ->
    case ((Els =:= nil orelse Els =:= []) andalso (Eks =:= nil orelse Eks =:= [])) of
        true -> [true | al_cons(lists:reverse(Acc), St)];
        false -> case ((Els =:= nil orelse Els =:= []) orelse (Eks =:= nil orelse Eks =:= [])) of
            true -> al_cons(nil, "Tuple literal arity mismatch");
            false -> xan_let_ok(
                (r(xan_vc_eval_vec_lit_datum(al_car(Els), al_car(Eks), St)))(),
                xan_vc_eval_tuple_lit_elems(al_cdr(Els), al_cdr(Eks), al_cdr(r), al_cons(al_car(r), Acc))
            )
        end
    end.

%% Evaluate a vector literal against an optional expected tuple kind, verifying arity and per-slot types.
xan_vc_eval_vec_lit_typed(St, Els, ExpK) ->
    TupK = case al_truthy(xan_tuple_kind_p(ExpK)) of
        true -> ExpK;
        false -> case (al_truthy(xan_opt_kind_p(ExpK)) andalso al_truthy(xan_tuple_kind_p(al_cdr(ExpK)))) of
            true -> al_cdr(ExpK);
            false -> nil
        end
    end,
    case (TupK =:= nil orelse TupK =:= []) of
        true -> xan_vc_eval_vec_lit(St, xan_proper_list_len(Els));
        false ->
            Eks = al_cdr(TupK),
            M = xan_proper_list_len(Eks),
            N = xan_proper_list_len(Els),
            case (not (N =:= M)) of
                true -> al_cons(nil, ("Tuple literal arity mismatch: expected " ++ al_str(M) ++ ", got " ++ al_str(N)));
                false ->
                    xan_let_ok(
                        (er(xan_vc_eval_tuple_lit_elems(Els, Eks, St, nil)))(),
                        begin
                            Ids = al_car(er),
                            S1 = al_cdr(er),
                            Ar = xan_st_app(S1, "tuple", tuple, Ids, TupK),
                            Tid = al_car(Ar),
                            S2 = xan_st_assume_tuple_len(al_cdr(Ar), Tid, TupK),
                            [true | [al_vec([Tid, TupK, S2])]]
                        end
                    )
            end
    end.

%% Verify every element kind in a (vec ...) construction fits an expected homogeneous element kind and fix61 bounds.
xan_vc_check_vec_homog_elems(Aids, Aks, Ek, St) ->
    case (Aids =:= nil orelse Aids =:= []) of
        true -> al_cons(true, St);
        false ->
            Aid = al_car(Aids),
            Ak = al_car(Aks),
            case (not al_truthy(xan_kind_guard_compat_p(Ak, Ek, true))) of
                true -> al_cons(nil, ("vec element type mismatch: expected " ++ al_str(Ek) ++ ", got " ++ al_str(Ak)));
                false ->
                    xan_let_ok(
                        (s1(
                            case ((Ak =:= int) andalso ((Ek =:= int) orelse al_truthy(xan_kind_opt_or_union_has_int_p(Ek)))) of
                                true -> xan_vc_prove_range(St, Aid, xan_fx_min(), xan_fx_max(), "vec i64 element fix61");
                                false -> al_cons(true, St)
                            end
                        ))(),
                        xan_vc_check_vec_homog_elems(al_cdr(Aids), al_cdr(Aks), Ek, s1)
                    )
            end
    end.

%% Check whether any kind in a list is unvalidated (utd) or invalid for an inferred tuple slot.
xan_vc_infer_tuple_kinds(Aks, HasUtd, Acc) ->
    case (Aks =:= nil orelse Aks =:= []) of
        true -> [true | al_cons(lists:reverse(Acc), HasUtd)];
        false ->
            Ak = al_car(Aks),
            case (al_truthy(xan_kind_has_any_p(Ak)) orelse al_truthy(xan_values_kind_p(Ak))) of
                true -> al_cons(nil, "vec element has unmodeled/multi-value kind");
                false -> xan_vc_infer_tuple_kinds(
                    al_cdr(Aks),
                    case HasUtd of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> xan_utd_p(Ak) end,
                    al_cons(xan_strip_utd(Ak), Acc)
                )
            end
    end.

%% Prove fix61 bounds on every validated int slot of a constructed tuple.
xan_vc_prove_tuple_slot_ranges(Aids, Aks, Eks, St) ->
    case (Aids =:= nil orelse Aids =:= []) of
        true -> al_cons(true, St);
        false ->
            Aid = al_car(Aids),
            Ak = al_car(Aks),
            Ek = al_car(Eks),
            xan_let_ok(
                (s1(
                    case ((Ak =:= int) andalso ((Ek =:= int) orelse al_truthy(xan_kind_opt_or_union_has_int_p(Ek)))) of
                        true -> xan_vc_prove_range(St, Aid, xan_fx_min(), xan_fx_max(), "tuple i64 element fix61");
                        false -> al_cons(true, St)
                    end
                ))(),
                xan_vc_prove_tuple_slot_ranges(al_cdr(Aids), al_cdr(Aks), al_cdr(Eks), s1)
            )
    end.

%% Return true if any semantic kind in a list is unvalidated (utd).
xan_any_utd_p(Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_truthy(xan_utd_p(al_car(Ks))) of
            true -> true;
            false -> xan_any_utd_p(al_cdr(Ks))
        end
    end.

%% Build symbolic tuple or vector terms across all branches of a (vec e1 ... eN) call.
xan_vc_eval_vec_ctor_brs(Brs, Mode, TargetK, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            Aids = al_at(B, 0),
            Aks = al_at(B, 1),
            St = al_at(B, 2),
            N = xan_proper_list_len(Aids),
            case (Mode =:= tuple) of
                true -> Eks = al_cdr(TargetK),
                xan_let_ok(
                    (a__tc(xan_vc_check_arg_kinds(Aks, Eks, tuple)))(s1(xan_vc_prove_tuple_slot_ranges(Aids, Aks, Eks, St))),
                    begin
                        Ar = xan_st_app(xan_t12_add_utd_facts(s1, Aids, Aks), "tuple", tuple, Aids, TargetK),
                        Tid = al_car(Ar),
                        S2 = xan_st_assume_tuple_len(al_cdr(Ar), Tid, TargetK),
                        Rk = case al_truthy(xan_any_utd_p(Aks)) of
                            true -> xan_utd_kind(TargetK);
                            false -> TargetK
                        end,
                        xan_vc_eval_vec_ctor_brs(al_cdr(Brs), Mode, TargetK, al_cons(al_vec([Tid, Rk, S2]), Acc))
                    end
                );
                false -> case (Mode =:= 'pvec-typed') of
                    true -> Ek = al_cdr(TargetK),
                    xan_let_ok(
                        (s1(xan_vc_check_vec_homog_elems(Aids, Aks, Ek, St)))(),
                        begin
                            Ar_1 = xan_st_app(xan_t12_add_utd_facts(s1, Aids, Aks), "vec", vec, Aids, TargetK),
                            xan_vc_eval_vec_ctor_brs(
                                al_cdr(Brs),
                                Mode,
                                TargetK,
                                al_cons(al_vec([al_car(Ar_1), TargetK, xan_st_assume_vlen(al_cdr(Ar_1), al_car(Ar_1), N)]), Acc)
                            )
                        end
                    );
                    false -> case (Mode =:= 'raw-vec') of
                        true -> Ar_2 = xan_st_alloc_fresh(St, al_vec([var, "__vec", vec])),
                        xan_vc_eval_vec_ctor_brs(
                            al_cdr(Brs),
                            Mode,
                            TargetK,
                            al_cons(al_vec([al_car(Ar_2), vec, xan_st_assume_vlen(al_cdr(Ar_2), al_car(Ar_2), N)]), Acc)
                        );
                        false -> xan_let_ok(
                            (ir(xan_vc_infer_tuple_kinds(Aks, nil, nil)))(),
                            begin
                                Eks_1 = al_car(ir),
                                HasUtd = al_cdr(ir),
                                TupK = al_cons(tuple, Eks_1),
                                xan_let_ok(
                                    (s1(xan_vc_prove_tuple_slot_ranges(Aids, Aks, Eks_1, St)))(),
                                    begin
                                        Ar_3 = xan_st_app(xan_t12_add_utd_facts(s1, Aids, Aks), "tuple", tuple, Aids, TupK),
                                        Tid_1 = al_car(Ar_3),
                                        S2_1 = xan_st_assume_tuple_len(al_cdr(Ar_3), Tid_1, TupK),
                                        Rk_1 = case al_truthy(HasUtd) of
                                            true -> xan_utd_kind(TupK);
                                            false -> TupK
                                        end,
                                        xan_vc_eval_vec_ctor_brs(al_cdr(Brs), Mode, TargetK, al_cons(al_vec([Tid_1, Rk_1, S2_1]), Acc))
                                    end
                                )
                            end
                        )
                    end
                end
            end
    end.

%% Symbolically evaluate (vec e1 ... eN), validating tuple arity/slots when expected or inferring a tuple/vec kind.
xan_vc_eval_vec_ctor(Args, Env, St, Genv, ExpK) ->
    Alen = xan_proper_list_len(Args),
    InnerEk = case al_truthy(xan_opt_kind_p(ExpK)) of
        true -> al_cdr(ExpK);
        false -> ExpK
    end,
    case al_truthy(xan_tuple_kind_p(InnerEk)) of
        true -> M = xan_proper_list_len(al_cdr(InnerEk)),
        case (not (Alen =:= M)) of
            true -> al_cons(nil, ("Tuple arity mismatch: expected " ++ al_str(M) ++ " elements, got " ++ al_str(Alen)));
            false ->
                xan_let_ok(
                    (ar(xan_vc_eval_args_typed(Args, al_cdr(InnerEk), Env, St, Genv)))(),
                    xan_vc_eval_vec_ctor_brs(ar, tuple, InnerEk, nil)
                )
        end;
        false -> case ((is_list(InnerEk) andalso InnerEk =/= []) andalso (al_car(InnerEk) =:= vec)) of
            true -> case al_truthy(xan_t18_ref_container_kind_p(InnerEk)) of
                true -> xan_t18_eval_vec_ctor_ref(Args, Env, St, Genv, InnerEk);
                false ->
                    xan_let_ok(
                        (ar(xan_vc_eval_args_typed(Args, xan_repeat_kind(Alen, al_cdr(InnerEk), nil), Env, St, Genv)))(),
                        xan_vc_eval_vec_ctor_brs(ar, 'pvec-typed', InnerEk, nil)
                    )
            end;
            false -> case ((InnerEk =:= vec) orelse (Alen =:= 0)) of
                true -> xan_let_ok(
                    (ar(xan_vc_eval_args(Args, Env, St, Genv)))(),
                    xan_vc_eval_vec_ctor_brs(ar, 'raw-vec', vec, nil)
                );
                false -> xan_let_ok(
                    (ar(xan_vc_eval_args(Args, Env, St, Genv)))(),
                    xan_vc_eval_vec_ctor_brs(ar, infer, nil, nil)
                )
            end
        end
    end.

%% Peel any synthetic narrowing wrapper (opt-unwrap / union-narrow) to obtain the underlying symbolic root term ID.
xan_vc_narrow_root_vid(Vid, Terms) ->
    case (not maps:is_key(Vid, Terms)) of
        true -> Vid;
        false ->
            D = maps:get(Vid, Terms, nil),
            case ((al_at(D, 0) =:= app) andalso
                ((al_at(D, 1) =:= 'opt-unwrap') orelse
                    (al_pairp(al_at(D, 1)) andalso (al_car(al_at(D, 1)) =:= 'union-narrow'))) andalso
                al_pairp(al_at(D, 2))) of
                true -> al_car(al_at(D, 2));
                false -> Vid
            end
    end.

%% Narrow a union or nullable (? T) variable binding under predicate op with branch polarity across (env . state) pairs.
xan_vc_narrow_var_pred_in_ests(Sym, Op, Polarity, Ests, Acc) ->
    case (Ests =:= nil orelse Ests =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Es = al_car(Ests),
            Env1 = al_car(Es),
            St1 = al_cdr(Es),
            case (not maps:is_key(Sym, Env1)) of
                true -> xan_vc_narrow_var_pred_in_ests(Sym, Op, Polarity, al_cdr(Ests), al_cons(Es, Acc));
                false ->
                    Bk = maps:get(Sym, Env1, nil),
                    Vid = al_car(Bk),
                    K = al_cdr(Bk),
                    WasUtd = xan_utd_p(K),
                    BaseK = xan_strip_utd(K),
                    case (not (al_truthy(xan_opt_kind_p(BaseK)) orelse al_truthy(xan_union_kind_p(BaseK)))) of
                        true -> xan_vc_narrow_var_pred_in_ests(Sym, Op, Polarity, al_cdr(Ests), al_cons(Es, Acc));
                        false ->
                            NewK = xan_narrow_kind_by_pred(Op, Polarity, BaseK),
                            case ((NewK =:= nil orelse NewK =:= []) orelse (NewK =:= BaseK)) of
                                true -> xan_vc_narrow_var_pred_in_ests(Sym, Op, Polarity, al_cdr(Ests), al_cons(Es, Acc));
                                false ->
                                    EffUtd = case WasUtd of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            xan_bool_or_opt_bool_p(NewK)
                                    end,
                                    Nk = case al_truthy(EffUtd) of
                                        true -> xan_utd_kind(NewK);
                                        false -> NewK
                                    end,
                                    RootVid = xan_vc_narrow_root_vid(Vid, al_at(St1, 1)),
                                    UidPair = case (NewK =:= null) of
                                        true -> al_cons(Vid, St1);
                                        false -> xan_st_app(St1, ("union-narrow:" ++ al_str(NewK)), al_cons('union-narrow', NewK), [RootVid], NewK)
                                    end,
                                    Uid = al_car(UidPair),
                                    S2 = al_cdr(UidPair),
                                    S3 = case ((not al_truthy(EffUtd)) andalso (NewK =:= int)) of
                                        true -> xan_st_assume_range(S2, Uid, xan_fx_min(), xan_fx_max());
                                        false -> case ((not al_truthy(EffUtd)) andalso al_truthy(xan_tuple_kind_p(NewK))) of
                                            true -> xan_st_assume_tuple_len(S2, Uid, NewK);
                                            false -> case ((not al_truthy(EffUtd)) andalso
                                                al_truthy(xan_list_kind_p(NewK)) andalso
                                                (((Op =:= pairp) andalso al_truthy(Polarity)) orelse
                                                    ((Op =:= null) andalso (not al_truthy(Polarity))))) of
                                                true -> Lr = xan_st_vlen(S2, Uid),
                                                xan_st_add_le(al_cdr(Lr), xan_lin_add(xan_lin_var_c(al_car(Lr), -1), xan_lin_const(1)));
                                                false -> case ((not al_truthy(EffUtd)) andalso
                                                    al_truthy(xan_list_kind_p(NewK)) andalso
                                                    (Op =:= null) andalso
                                                    al_truthy(Polarity)) of
                                                    true -> Lr_1 = xan_st_vlen(S2, Uid),
                                                    xan_st_add_eq_int(al_cdr(Lr_1), xan_lin_var(al_car(Lr_1)));
                                                    false -> S2
                                                end
                                            end
                                        end
                                    end,
                                    xan_vc_narrow_var_pred_in_ests(
                                        Sym,
                                        Op,
                                        Polarity,
                                        al_cdr(Ests),
                                        al_cons(al_cons(al_put(Env1, Sym, al_cons(Uid, Nk)), S3), Acc)
                                    )
                            end
                    end
            end
    end.

%% Narrow one `(env . state)` pair under `(fixnump x)`. In the TRUE branch an `int`, `num` or
%% untyped receiver becomes the bounded `i64` kind, carrying the tagged-fixnum range and (when the
%% receiver was already an exact integer) an equality with the value it narrows. The FALSE branch is
%% returned untouched: `(not (fixnump x))` proves nothing about a value that need not be an integer.
xan_vc_narrow_fixnum_in_ests(Sym, Polarity, Ests, Acc) ->
    case (Ests =:= nil orelse Ests =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Es = al_car(Ests),
            Env1 = al_car(Es),
            St1 = al_cdr(Es),
            case ((not al_truthy(Polarity)) orelse (not maps:is_key(Sym, Env1))) of
                true -> xan_vc_narrow_fixnum_in_ests(Sym, Polarity, al_cdr(Ests), al_cons(Es, Acc));
                false ->
                    Bk = maps:get(Sym, Env1, nil),
                    Vid = al_car(Bk),
                    K = al_cdr(Bk),
                    NewK = xan_fixnump_true_kind(K),
                    case (NewK =:= nil orelse NewK =:= []) of
                        true -> xan_vc_narrow_fixnum_in_ests(Sym, Polarity, al_cdr(Ests), al_cons(Es, Acc));
                        false ->
                            RootVid = xan_vc_narrow_root_vid(Vid, al_at(St1, 1)),
                            Ur = xan_st_app(St1, "fixnum-narrow", al_cons('fixnum-narrow', NewK), [RootVid], NewK),
                            Uid = al_car(Ur),
                            S2 = xan_st_assume_range(al_cdr(Ur), Uid, xan_fx_min(), xan_fx_max()),
                            S3 = case al_truthy(xan_fixnump_int_src_p(K)) of
                                true -> xan_st_add_eq_int(S2, xan_lin_add(xan_lin_var(Uid), xan_lin_var_c(Vid, -1)));
                                false -> S2
                            end,
                            xan_vc_narrow_fixnum_in_ests(
                                Sym,
                                Polarity,
                                al_cdr(Ests),
                                al_cons(al_cons(al_put(Env1, Sym, al_cons(Uid, NewK)), S3), Acc)
                            )
                    end
            end
    end.

%% Fold flow-sensitive narrowing over conjuncts of (and c1 c2 ...).
xan_vc_narrow_nonnull_and(Cs, Ests) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Ests;
        false -> xan_vc_narrow_nonnull_and(al_cdr(Cs), xan_vc_narrow_nonnull_ests(al_car(Cs), true, Ests))
    end.

%% Fold flow-sensitive narrowing over falsy disjuncts of (or c1 c2 ...).
xan_vc_narrow_nonnull_or_false(Cs, Ests) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Ests;
        false -> xan_vc_narrow_nonnull_or_false(al_cdr(Cs), xan_vc_narrow_nonnull_ests(al_car(Cs), nil, Ests))
    end.

%% Narrow union (or ...) and nullable (? T) variables in (env . state) pairs under discriminating predicates and boolean connectives.
xan_vc_narrow_nonnull_ests(CondE, Polarity, Ests) ->
    case ((Ests =:= nil orelse Ests =:= []) orelse
        (not (is_list(CondE) andalso CondE =/= [])) orelse
        (not al_truthy(xan_proper_list_p(CondE))) orelse
        (not is_atom(al_car(CondE)))) of
        true -> Ests;
        false -> Hd = al_car(CondE),
        Args = al_cdr(CondE),
        N = xan_proper_list_len(Args),
        Env0 = al_car(al_car(Ests)),
        case ((Hd =:= 'not') andalso (N =:= 1) andalso (not maps:is_key('not', Env0))) of
            true -> xan_vc_narrow_nonnull_ests(al_car(Args), (not al_truthy(Polarity)), Ests);
            false -> case ((Hd =:= 'and') andalso al_truthy(Polarity) andalso (not maps:is_key('and', Env0))) of
                true -> xan_vc_narrow_nonnull_and(Args, Ests);
                false -> case ((Hd =:= 'or') andalso (not al_truthy(Polarity)) andalso (not maps:is_key('or', Env0))) of
                    true -> xan_vc_narrow_nonnull_or_false(Args, Ests);
                    false -> case (al_truthy(xan_narrow_pred_op_p(Hd)) andalso
                        (N =:= 1) andalso
                        is_atom(al_car(Args)) andalso
                        (not maps:is_key(Hd, Env0))) of
                        true -> case (Hd =:= fixnump) of
                            true -> xan_vc_narrow_fixnum_in_ests(al_car(Args), Polarity, Ests, nil);
                            false -> xan_vc_narrow_var_pred_in_ests(al_car(Args), Hd, Polarity, Ests, nil)
                        end;
                        false -> case (((Hd =:= eq) orelse (Hd =:= equal)) andalso (N =:= 2) andalso (not maps:is_key(Hd, Env0))) of
                            true -> xan_t12_narrow_sym_eq_ests(al_car(Args), al_car(al_cdr(Args)), Polarity, Ests, nil);
                            false -> Ests
                        end
                    end
                end
            end
        end
    end.

%% Return true if any kind in a list is a multi-value (values ...) kind (nested values are forbidden).
xan_vc_has_values_kind_p(Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_truthy(xan_values_kind_p(al_car(Ks))) of
            true -> true;
            false -> xan_vc_has_values_kind_p(al_cdr(Ks))
        end
    end.

%% Ensure every branch produced by a 1-arg (values e) wrapper is a single value (never forwarding multi-value (values ...)).
xan_vc_check_single_value_brs(Brs) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> [true];
        false -> case al_truthy(xan_values_kind_p(al_at(al_car(Brs), 1))) of
            true -> al_cons(nil, "Nested multi-value (values ...) cannot be wrapped inside 1-arg (values ...)");
            false -> xan_vc_check_single_value_brs(al_cdr(Brs))
        end
    end.

%% Pack evaluated multi-arg (values e1 ... eN) branches into symbolic (app 'values aids (values k1 ... kN)) terms.
xan_vc_eval_values_brs(Brs, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            Aids = al_at(B, 0),
            Aks = al_at(B, 1),
            St = al_at(B, 2),
            case al_truthy(xan_vc_has_values_kind_p(Aks)) of
                true -> al_cons(nil, "Nested (values ...) is not allowed inside (values ...)");
                false ->
                    Vk = al_cons(values, Aks),
                    Ar = xan_st_app(St, "values", values, Aids, Vk),
                    xan_vc_eval_values_brs(al_cdr(Brs), al_cons(al_vec([al_car(Ar), Vk, al_cdr(Ar)]), Acc))
            end
    end.

%% Resolve typed bind/mv-let binder specs into expected kinds (nil for bare binders), rejecting unique '!' and future.
xan_vc_resolve_bind_specs(Pspecs, Genv, Ctx, Acc) ->
    case (Pspecs =:= nil orelse Pspecs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Sp = al_car(Pspecs),
            case (not al_truthy(al_at(Sp, 1))) of
                true -> xan_vc_resolve_bind_specs(al_cdr(Pspecs), Genv, Ctx, al_cons(nil, Acc));
                false ->
                    xan_let_ok(
                        (rk(
                            xan_vc_resolve_local_kind(
                                al_at(Sp, 2),
                                Genv,
                                nil,
                                (Ctx ++ " binder '" ++ al_str(al_at(Sp, 0)) ++ "'")
                            )
                        ))(),
                        case al_truthy(xan_type_is_unique_p(al_car(rk))) of
                            true -> al_cons(nil, ("Unique '!' type is forbidden in " ++ Ctx ++ " binder '" ++ al_str(al_at(Sp, 0)) ++ "'"));
                            false -> xan_vc_resolve_bind_specs(al_cdr(Pspecs), Genv, Ctx, al_cons(al_cdr(rk), Acc))
                        end
                    )
            end
    end.

%% Return true if every entry in a binder-kind list carries an explicit resolved kind.
xan_vc_all_nonnull_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_null(al_car(Xs)) of
            true -> nil;
            false -> xan_vc_all_nonnull_p(al_cdr(Xs))
        end
    end.

%% Project opaque multi-value return slots into deterministic (val-slot i) symbolic terms, preserving utd/bool/opt-bool.
%% Inside a contract (mode 'off) the producing call never runs, so no slot inherits the callee's verified fix61/tuple
%% facts: each slot is an unvalidated term (an actual bind of the same call in a body hash-conses to that term and adds
%% its facts there).
xan_vc_project_val_slots(Vid, SlotKs, Idx, St, IdsAcc, KsAcc) ->
    case (SlotKs =:= nil orelse SlotKs =:= []) of
        true -> al_vec([lists:reverse(IdsAcc), lists:reverse(KsAcc), St]);
        false ->
            Sk = al_car(SlotKs),
            BaseSk = xan_strip_utd(Sk),
            InContract = (xan_st_mode(St) =:= off),
            Bk = case al_truthy(xan_utd_p(Sk)) of
                true -> Sk;
                false -> case al_truthy(InContract) of
                    true -> xan_utd_kind(BaseSk);
                    false -> case al_truthy(xan_bool_or_opt_bool_p(Sk)) of
                        true -> xan_utd_kind(Sk);
                        false -> Sk
                    end
                end
            end,
            Ar = xan_st_app(St, ("val-slot:" ++ al_str(Idx)), al_cons('val-slot', Idx), [Vid], BaseSk),
            Sid = al_car(Ar),
            S1 = al_cdr(Ar),
            S2 = case al_truthy(InContract) of
                true -> S1;
                false -> case (Bk =:= int) of
                    true -> xan_st_assume_range(S1, Sid, xan_fx_min(), xan_fx_max());
                    false -> case al_truthy(xan_tuple_kind_p(Bk)) of
                        true -> xan_st_assume_tuple_len(S1, Sid, Bk);
                        false -> S1
                    end
                end
            end,
            xan_vc_project_val_slots(
                Vid,
                al_cdr(SlotKs),
                al_wrap((Idx + 1)),
                S2,
                al_cons(Sid, IdsAcc),
                al_cons(Bk, KsAcc)
            )
    end.

%% Bind extracted multi-value slot terms into env while checking explicit binder type annotations and fix61 bounds.
xan_vc_bind_one_slot_list(Names, Bks, SlotIds, SlotKs, Env, St, Ctx) ->
    case ((Names =:= nil orelse Names =:= []) andalso (SlotIds =:= nil orelse SlotIds =:= [])) of
        true -> [true | al_cons(Env, St)];
        false -> case ((Names =:= nil orelse Names =:= []) orelse (SlotIds =:= nil orelse SlotIds =:= [])) of
            true -> al_cons(nil, ("Arity mismatch in " ++ Ctx));
            false -> Nm = al_car(Names),
            Bk = al_car(Bks),
            Sid = al_car(SlotIds),
            Sk = al_car(SlotKs),
            case (Bk =:= nil orelse Bk =:= []) of
                true -> xan_vc_bind_one_slot_list(
                    al_cdr(Names),
                    al_cdr(Bks),
                    al_cdr(SlotIds),
                    al_cdr(SlotKs),
                    al_put(Env, Nm, al_cons(Sid, Sk)),
                    St,
                    Ctx
                );
                false -> case (not al_truthy(xan_kind_guard_compat_p(Sk, Bk, true))) of
                    true -> al_cons(nil, ("Type mismatch in " ++ Ctx ++ " for binder '" ++ al_str(Nm) ++ "': expected " ++ al_str(Bk) ++ ", got " ++ al_str(Sk)));
                    false -> xan_let_ok(
                        (s1(
                            case ((Sk =:= int) andalso ((Bk =:= int) orelse al_truthy(xan_kind_opt_or_union_has_int_p(Bk)))) of
                                true -> xan_vc_prove_range(St, Sid, xan_fx_min(), xan_fx_max(), (Ctx ++ " i64 binder fix61"));
                                false -> al_cons(true, St)
                            end
                        ))(),
                        begin
                            BoundK = case ((Bk =:= exint) orelse (Bk =:= num)) of
                                true -> case al_truthy(xan_utd_p(Sk)) of
                                    true -> al_cons(utd, Bk);
                                    false -> Bk
                                end;
                                false -> case al_truthy(xan_utd_p(Sk)) of
                                    true -> Sk;
                                    false -> case (al_truthy(xan_opt_kind_p(Bk)) orelse al_truthy(xan_union_kind_p(Bk))) of
                                        true -> Bk;
                                        false -> case (Bk =:= bool) of
                                            true -> case (Sk =:= null) of
                                                true -> bool;
                                                false -> Sk
                                            end;
                                            false -> Sk
                                        end
                                    end
                                end
                            end,
                            xan_vc_bind_one_slot_list(
                                al_cdr(Names),
                                al_cdr(Bks),
                                al_cdr(SlotIds),
                                al_cdr(SlotKs),
                                al_put(Env, Nm, al_cons(Sid, BoundK)),
                                s1,
                                Ctx
                            )
                        end
                    )
                end
            end
        end
    end.

%% Convert direct (values ...) producer arg branches into bound (env . state) pairs for bind/mv-let.
xan_vc_bind_from_arg_brs(Names, Bks, Abrs, Env, Ctx, Acc) ->
    case (Abrs =:= nil orelse Abrs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Abrs),
            xan_let_ok(
                (es(xan_vc_bind_one_slot_list(Names, Bks, al_at(B, 0), al_at(B, 1), Env, al_at(B, 2), Ctx)))(),
                xan_vc_bind_from_arg_brs(Names, Bks, al_cdr(Abrs), Env, Ctx, al_cons(es, Acc))
            )
    end.

%% Convert general producer evaluation branches into bound (env . state) pairs for bind/mv-let.
xan_vc_bind_from_prod_brs(Names, Bks, Pbrs, Env, Ctx, Acc) ->
    case (Pbrs =:= nil orelse Pbrs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Pbrs),
            Pid = al_at(B, 0),
            Pk = al_at(B, 1),
            St = al_at(B, 2),
            Pd = maps:get(Pid, al_at(St, 1), nil),
            Pv = case ((al_at(Pd, 0) =:= app) andalso
                (al_at(Pd, 1) =:= values) andalso
                al_truthy(xan_values_kind_p(Pk))) of
                true -> al_vec([al_at(Pd, 2), al_cdr(Pk), St]);
                false -> case al_truthy(xan_values_kind_p(Pk)) of
                    true -> xan_vc_project_val_slots(Pid, al_cdr(Pk), 0, St, nil, nil);
                    false -> al_vec([[Pid], [Pk], St])
                end
            end,
            xan_let_ok(
                (es(xan_vc_bind_one_slot_list(Names, Bks, al_at(Pv, 0), al_at(Pv, 1), Env, al_at(Pv, 2), Ctx)))(),
                xan_vc_bind_from_prod_brs(Names, Bks, al_cdr(Pbrs), Env, Ctx, al_cons(es, Acc))
            )
    end.

%% Symbolically evaluate (bind specs prod body...) and (mv-let specs prod body...) with full (values ...) propagation.
xan_vc_eval_bind(Hd, Args, Env, St, Genv, ExpK) ->
    case (xan_proper_list_len(Args) < 3) of
        true -> xan_err_cat("Malformed ", al_str(Hd));
        false ->
            Ctx = al_str(Hd),
            RawSpecs = al_nth(0, Args),
            Prod = al_nth(1, Args),
            Body = al_cdr(al_cdr(Args)),
            xan_let_ok(
                (bv(xan_parse_bind_specs(RawSpecs, Ctx)))(bks(xan_vc_resolve_bind_specs(al_at(bv, 1), Genv, Ctx, nil))),
                begin
                    Names = al_at(bv, 0),
                    Nb = xan_proper_list_len(Names),
                    case ((is_list(Prod) andalso Prod =/= []) andalso
                        al_truthy(xan_proper_list_p(Prod)) andalso
                        (al_car(Prod) =:= values)) of
                        true ->
                            case (not (xan_proper_list_len(al_cdr(Prod)) =:= Nb)) of
                                true -> al_cons(nil, ("Arity mismatch in " ++ Ctx ++ ": expected " ++ al_str(Nb) ++ " value(s), got " ++ al_str(xan_proper_list_len(al_cdr(Prod)))));
                                false ->
                                    xan_let_ok(
                                        (abrs(xan_vc_eval_args_typed(al_cdr(Prod), bks, Env, St, Genv)))(ests(xan_vc_bind_from_arg_brs(Names, bks, abrs, Env, Ctx, nil))),
                                        xan_vc_eval_over_ests(Body, ests, Genv, ExpK, nil)
                                    )
                            end;
                        false ->
                            ProdEk = case al_truthy(xan_vc_all_nonnull_p(bks)) of
                                true ->
                                    case (Nb =:= 1) of
                                        true -> al_car(bks);
                                        false -> al_cons(values, bks)
                                    end;
                                false -> nil
                            end,
                            xan_let_ok(
                                (pbrs(xan_vc_eval(Prod, Env, St, Genv, ProdEk)))(ests(xan_vc_bind_from_prod_brs(Names, bks, pbrs, Env, Ctx, nil))),
                                xan_vc_eval_over_ests(Body, ests, Genv, ExpK, nil)
                            )
                    end
                end
            )
    end.

%% Resolve mixed bare/typed lambda parameter specs against optional expected fn parameter kinds, rejecting unique '!'.
%% Returns `(cons t (cons fn-pkinds env-pkinds))`: unannotated params emit zero AOT entry guard, so `env-pkinds` binds them as unvalidated (`utd`).
xan_vc_resolve_lambda_params(Pspecs, ExpPks, Genv, FnAcc, EnvAcc) ->
    case (Pspecs =:= nil orelse Pspecs =:= []) of
        true -> [true | al_cons(lists:reverse(FnAcc), lists:reverse(EnvAcc))];
        false ->
            Sp = al_car(Pspecs),
            Epk = case (is_list(ExpPks) andalso ExpPks =/= []) of
                true -> al_car(ExpPks);
                false -> nil
            end,
            NextEpks = case (is_list(ExpPks) andalso ExpPks =/= []) of
                true -> al_cdr(ExpPks);
                false -> nil
            end,
            case al_truthy(al_at(Sp, 1)) of
                true ->
                    xan_let_ok(
                        (rk(
                            xan_vc_resolve_local_kind(
                                al_at(Sp, 2),
                                Genv,
                                nil,
                                ("lambda parameter '" ++ al_str(al_at(Sp, 0)) ++ "'")
                            )
                        ))(),
                        case al_truthy(xan_type_is_unique_p(al_car(rk))) of
                            true -> al_cons(nil, ("Unique '!' type is forbidden in lambda parameter '" ++ al_str(al_at(Sp, 0)) ++ "'"));
                            false ->
                                xan_vc_resolve_lambda_params(
                                    al_cdr(Pspecs),
                                    NextEpks,
                                    Genv,
                                    al_cons(al_cdr(rk), FnAcc),
                                    al_cons(al_cdr(rk), EnvAcc)
                                )
                        end
                    );
                false ->
                    Fk = case (Epk =:= nil orelse Epk =:= []) of
                        true -> any;
                        false -> Epk
                    end,
                    Ek = case (Epk =:= nil orelse Epk =:= []) of
                        true -> any;
                        false -> xan_utd_kind(Epk)
                    end,
                    xan_vc_resolve_lambda_params(
                        al_cdr(Pspecs),
                        NextEpks,
                        Genv,
                        al_cons(Fk, FnAcc),
                        al_cons(Ek, EnvAcc)
                    )
            end
    end.

%% Return per-parameter runtime-guard booleans for lambda specs (t only for explicitly annotated ((x T)) params).
xan_vc_lambda_param_guards(Pspecs, Acc) ->
    case (Pspecs =:= nil orelse Pspecs =:= []) of
        true -> lists:reverse(Acc);
        false -> xan_vc_lambda_param_guards(al_cdr(Pspecs), al_cons((not al_null(al_at(al_car(Pspecs), 1))), Acc))
    end.

%% Validate one exit branch against an expected return kind (handling 1-arg/multi-arg values, (? i64), utd, and fix61).
%% `guarded-ret-p` is true only when AOT emits a runtime return guard (`def` non-`values` return or `lambda` with explicit
%% `-> RetType`); without it an unvalidated (utd) result is rejected instead of being promoted.
%% True when `body` is a synthesized erased bool-newtype identity helper `((__xan_nt_bool_id x))`.
% local
% -spec xan_vc_bool_nt_id_body_p(any()) -> boolean().
xan_vc_bool_nt_id_body_p(Body) ->
    ((is_list(Body) andalso Body =/= []) andalso
        al_null(al_cdr(Body)) andalso
        al_pairp(al_car(Body)) andalso
        (al_car(al_car(Body)) =:= '__xan_nt_bool_id')).

%% Check return-value compatibility, runtime return-guard trap events, and fix61 bounds against `ret-k`.
xan_vc_check_ret_value_ex(Rid, Rk, RetK, GuardedRetP, AllowBoolId, St, Nm) ->
    EffRet = xan_unwrap_single_val(RetK),
    EffRk = xan_unwrap_single_val(Rk),
    case ((GuardedRetP =:= nil orelse GuardedRetP =:= []) andalso
        (al_truthy(xan_utd_p(EffRk)) orelse
            (al_truthy(xan_values_kind_p(EffRk)) andalso al_truthy(xan_any_utd_p(al_cdr(EffRk)))))) of
        true -> al_cons(nil, ("Unvalidated value cannot be returned across unguarded return in " ++ Nm ++ ": " ++ al_str(Rk)));
        false -> case (not al_truthy(xan_kind_guard_compat_p(
            EffRk,
            EffRet,
            case al_truthy(AllowBoolId) of true -> xan_bool_or_opt_bool_p(EffRet); false -> nil end
        ))) of
            true -> al_cons(nil, ("Return type mismatch in " ++ Nm ++ ": expected " ++ al_str(RetK) ++ ", got " ++ al_str(Rk)));
            false -> case (al_truthy(xan_values_kind_p(EffRet)) andalso al_truthy(xan_values_kind_p(EffRk))) of
                true -> Rd = maps:get(Rid, al_at(St, 1), nil),
                case ((al_at(Rd, 0) =:= app) andalso (al_at(Rd, 1) =:= values)) of
                    true -> xan_vc_check_values_ret_ranges(al_at(Rd, 2), al_cdr(EffRk), al_cdr(EffRet), GuardedRetP, St, Nm);
                    false -> case ((GuardedRetP =:= nil orelse GuardedRetP =:= []) andalso
                        al_truthy(xan_any_utd_p(al_cdr(EffRk)))) of
                        true -> al_cons(nil, ("Unvalidated value cannot be returned in unguarded (values ...) in " ++ Nm));
                        false -> case al_truthy(GuardedRetP) of
                            true -> Pv = xan_vc_project_val_slots(Rid, al_cdr(EffRk), 0, St, nil, nil),
                            xan_vc_check_values_ret_ranges(
                                al_at(Pv, 0),
                                al_at(Pv, 1),
                                al_cdr(EffRet),
                                GuardedRetP,
                                al_at(Pv, 2),
                                Nm
                            );
                            false -> al_cons(true, St)
                        end
                    end
                end;
                false -> case al_truthy(xan_kind_opt_or_union_has_int_p(EffRet)) of
                    true -> case (EffRk =:= int) of
                        true -> xan_vc_prove_range(
                            St,
                            Rid,
                            xan_fx_min(),
                            xan_fx_max(),
                            ("return " ++ al_str(EffRet) ++ " fix61 in " ++ Nm)
                        );
                        false -> case al_truthy(xan_utd_p(EffRk)) of
                            true -> al_cons(nil, ("Unvalidated value cannot be returned as " ++ al_str(EffRet) ++ " in " ++ Nm));
                            false -> al_cons(true, St)
                        end
                    end;
                    false -> case ((GuardedRetP =:= nil orelse GuardedRetP =:= []) andalso
                        al_truthy(xan_utd_p(EffRk)) andalso
                        (not al_truthy(xan_bool_or_opt_bool_p(EffRet)))) of
                        true -> al_cons(nil, ("Unvalidated value cannot be returned without runtime return guard in " ++ Nm));
                        false -> case (not (EffRet =:= int)) of
                            true -> case (al_truthy(GuardedRetP) andalso
                                al_truthy(xan_utd_p(EffRk)) andalso
                                (not al_truthy(xan_bool_or_opt_bool_p(EffRet)))) of
                                true -> xan_st_event(St, xan_ev_guard_kind(EffRet), [Rid]);
                                false -> al_cons(true, St)
                            end;
                            false -> case al_truthy(xan_utd_p(EffRk)) of
                                true -> case al_truthy(GuardedRetP) of
                                    true ->
                                        xan_let_ok(
                                            (se(xan_st_event(St, fix, [Rid])))(),
                                            al_cons(true, xan_st_assume_range(se, Rid, xan_fx_min(), xan_fx_max()))
                                        );
                                    false -> al_cons(nil, ("Unvalidated value cannot be returned across unguarded i64 return in " ++ Nm))
                                end;
                                false -> xan_vc_prove_range(St, Rid, xan_fx_min(), xan_fx_max(), ("return i64 fix61 in " ++ Nm))
                            end
                        end
                    end
                end
            end
        end
    end.

%% Wrapper preserving the 6-argument `xan-vc-check-ret-value` signature with `allow-bool-id = nil`.
xan_vc_check_ret_value(Rid, Rk, RetK, GuardedRetP, St, Nm) ->
    xan_vc_check_ret_value_ex(Rid, Rk, RetK, GuardedRetP, nil, St, Nm).

%% Verify all exit branches of a lambda body against an explicit or inferred return kind, utd soundness, and fix61 bounds.
xan_vc_check_lambda_brs(Brs, RetK, HasRet, InfK, VcAcc, CertAcc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true ->
            case (InfK =:= nil orelse InfK =:= []) of
                true -> al_cons(nil, "Lambda body produced no reachable branches");
                false -> al_cons(true, al_vec([InfK, VcAcc, CertAcc]))
            end;
        false ->
            B = al_car(Brs),
            Rid = al_at(B, 0),
            Rk = al_at(B, 1),
            St = al_at(B, 2),
            case (not (RetK =:= nil orelse RetK =:= [])) of
                true ->
                    xan_let_ok(
                        (st_r(xan_vc_check_ret_value(Rid, Rk, RetK, HasRet, St, "lambda")))(),
                        xan_vc_check_lambda_brs(
                            al_cdr(Brs),
                            RetK,
                            HasRet,
                            RetK,
                            al_wrap((VcAcc + al_at('st-r', 6))),
                            al_wrap((CertAcc + al_at('st-r', 7)))
                        )
                    );
                false ->
                    EffRk = xan_unwrap_single_val(Rk),
                    case (al_truthy(xan_utd_p(EffRk)) orelse
                        (al_truthy(xan_values_kind_p(EffRk)) andalso al_truthy(xan_any_utd_p(al_cdr(EffRk))))) of
                        true -> al_cons(nil, ("Unvalidated value cannot be returned from unannotated lambda: " ++ al_str(Rk)));
                        false -> NextK = case (InfK =:= nil orelse InfK =:= []) of
                            true -> EffRk;
                            false -> case al_truthy(xan_kind_compat_p(EffRk, InfK)) of
                                true -> InfK;
                                false -> case al_truthy(xan_kind_compat_p(InfK, EffRk)) of
                                    true -> EffRk;
                                    false -> nil
                                end
                            end
                        end,
                        case ((NextK =:= nil orelse NextK =:= []) orelse al_truthy(xan_kind_has_any_p(NextK))) of
                            true -> al_cons(nil, ("Lambda branches have incompatible or unmodeled return types: " ++ al_str(InfK) ++ " vs " ++ al_str(Rk)));
                            false ->
                                xan_let_ok(
                                    (st_r(xan_vc_check_ret_value(Rid, EffRk, NextK, nil, St, "lambda")))(),
                                    xan_vc_check_lambda_brs(
                                        al_cdr(Brs),
                                        nil,
                                        nil,
                                        NextK,
                                        al_wrap((VcAcc + al_at('st-r', 6))),
                                        al_wrap((CertAcc + al_at('st-r', 7)))
                                    )
                                )
                        end
                    end
            end
    end.

%% Symbolically verify (lambda params [-> RetType] body...) and return a pure fn-typed term without leaking inner hyps.
xan_vc_eval_lambda(Expr, Env, St, Genv, ExpK) ->
    xan_let_ok(
        (lv(xan_split_lambda(Expr, "verified function")))(),
        case al_truthy(al_at(lv, 6)) of
            true -> al_cons(nil, "Verification error: variadic &rest lambda is not modeled in verified pure code (fails closed)");
            false ->
                Pnames = al_at(lv, 0),
                Pspecs = al_at(lv, 1),
                HasRet = al_at(lv, 3),
                RawRet = al_at(lv, 4),
                Body = al_at(lv, 5),
                Np = xan_proper_list_len(Pnames),
                Pguards = xan_vc_lambda_param_guards(Pspecs, nil),
                InnerEk = case al_truthy(xan_opt_kind_p(ExpK)) of
                    true -> al_cdr(ExpK);
                    false -> ExpK
                end,
                EkBody = case ((is_list(InnerEk) andalso InnerEk =/= []) andalso (al_car(InnerEk) =:= fn)) of
                    true -> al_cdr(InnerEk);
                    false -> case ((is_list(InnerEk) andalso InnerEk =/= []) andalso (al_car(InnerEk) =:= 'fn-eff')) of
                        true -> al_cdr(al_cdr(InnerEk));
                        false -> nil
                    end
                end,
                ExpPks = case ((is_list(EkBody) andalso EkBody =/= []) andalso (xan_proper_list_len(al_car(EkBody)) =:= Np)) of
                    true -> al_car(EkBody);
                    false -> nil
                end,
                ExpRk = case (is_list(EkBody) andalso EkBody =/= []) of
                    true -> al_cdr(EkBody);
                    false -> nil
                end,
                xan_let_ok(
                    (pk_pair(xan_vc_resolve_lambda_params(Pspecs, ExpPks, Genv, nil, nil)))(ret_k(
                        case al_truthy(HasRet) of
                            true ->
                                xan_let_ok(
                                    (rk(xan_vc_resolve_local_kind(RawRet, Genv, true, "lambda return type")))(),
                                    case al_truthy(xan_type_is_unique_p(al_car(rk))) of
                                        true -> al_cons(nil, ("Unique '!' type is forbidden in lambda return type: " ++ al_str(al_car(rk))));
                                        false -> al_cons(true, al_cdr(rk))
                                    end
                                );
                            false -> al_cons(true, ExpRk)
                        end
                    )),
                    begin
                        Pkinds = al_car('pk-pair'),
                        EnvPkinds = al_cdr('pk-pair'),
                        BaseVc = al_at(St, 6),
                        BaseCert = al_at(St, 7),
                        StIn = xan_st_with_evs(xan_st_with_counts(St, 0, 0), nil, nil),
                        Pv = xan_vc_alloc_params_g(Pnames, EnvPkinds, Pguards, 0, StIn, Env, nil, nil, true),
                        St1 = al_at(Pv, 0),
                        LamEnv = al_at(Pv, 1),
                        GLam = xan_ge_for_lambda(Genv),
                        xan_let_ok(
                            (brs(xan_vc_eval_progn(Body, LamEnv, St1, GLam, 'ret-k')))(chk(xan_vc_check_lambda_brs(brs, 'ret-k', HasRet, nil, 0, 0))),
                            begin
                                FinalRk = al_at(chk, 0),
                                FnK = [fn | al_cons(Pkinds, FinalRk)],
                                StCnt = xan_st_with_counts(St, al_wrap((BaseVc + al_at(chk, 1))), al_wrap((BaseCert + al_at(chk, 2)))),
                                LamDesc = al_vec([Pnames, Pkinds, Pguards, HasRet, FinalRk, Body, Env]),
                                Ar = xan_st_alloc_fresh(StCnt, al_vec([var, "__lambda", xan_t12_term_kind_view(FnK), LamDesc])),
                                [true | [al_vec([al_car(Ar), FnK, al_cdr(Ar)])]]
                            end
                        )
                    end
                )
        end
    ).

%% Partition symbolic `or` operand branches into truthy short-circuit results and falsy continuation states.
xan_vc_eval_or_split_brs(Brs, TbrAcc, FstAcc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> [true | al_cons(lists:reverse(TbrAcc), lists:reverse(FstAcc))];
        false ->
            B = al_car(Brs),
            Vid = al_at(B, 0),
            K = al_at(B, 1),
            S1 = al_at(B, 2),
            case (not al_truthy(xan_boolish_kind_p(K))) of
                true -> xan_err_cat("Expected bool operand in value-position 'or', got ", al_str(K));
                false ->
                    xan_let_ok(
                        (t_pr(xan_vc_prune_states([xan_st_add_tne(S1, Vid, xan_st_false_id())], nil)))(f_pr(xan_vc_prune_states([xan_st_add_teq(S1, Vid, xan_st_false_id())], nil))),
                        begin
                            Tbrs = xan_vc_sts_to_brs('t-pr', Vid, K, nil),
                            xan_vc_eval_or_split_brs(al_cdr(Brs), xan_rev_append(Tbrs, TbrAcc), xan_rev_append('f-pr', FstAcc))
                        end
                    )
            end
    end.

%% Evaluate remaining value-position `or` operands across every narrowed falsy (env . state) pair.
xan_vc_eval_or_on_ests(Args, Ests, Genv, ExpK, Acc) ->
    case (Ests =:= nil orelse Ests =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Es = al_car(Ests),
            xan_let_ok(
                (r(xan_vc_eval_or(Args, al_car(Es), al_cdr(Es), Genv, ExpK)))(),
                xan_vc_eval_or_on_ests(Args, al_cdr(Ests), Genv, ExpK, xan_rev_append(r, Acc))
            )
    end.

%% Symbolically evaluate short-circuiting value-position `(or ...)` without duplicating operand effects or capturing temps.
xan_vc_eval_or(Args, Env, St, Genv, ExpK) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> [true | [al_vec([xan_st_false_id(), bool, St])]];
        false -> case al_null(al_cdr(Args)) of
            true -> xan_vc_eval(al_car(Args), Env, St, Genv, ExpK);
            false -> xan_let_ok(
                (er(xan_vc_eval(al_car(Args), Env, St, Genv, nil)))(sp(xan_vc_eval_or_split_brs(er, nil, nil)), fbrs(
                    xan_vc_eval_or_on_ests(
                        al_cdr(Args),
                        xan_vc_narrow_nonnull_ests(al_car(Args), nil, xan_vc_tag_env(Env, al_cdr(sp), nil)),
                        Genv,
                        ExpK,
                        nil
                    )
                )),
                al_cons(true, xan_append_fast(al_car(sp), fbrs))
            )
        end
    end.

%% Evaluate remaining value-position `and` operands across every narrowed truthy (env . state) pair.
xan_vc_eval_and_on_ests(Args, Ests, Genv, ExpK, Acc) ->
    case (Ests =:= nil orelse Ests =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Es = al_car(Ests),
            xan_let_ok(
                (r(xan_vc_eval_and(Args, al_car(Es), al_cdr(Es), Genv, ExpK)))(),
                xan_vc_eval_and_on_ests(Args, al_cdr(Ests), Genv, ExpK, xan_rev_append(r, Acc))
            )
    end.

%% Symbolically evaluate short-circuiting value-position `(and ...)` returning the final operand or false on short-circuit.
xan_vc_eval_and(Args, Env, St, Genv, ExpK) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> [true | [al_vec([xan_st_true_id(), bool, St])]];
        false -> case al_null(al_cdr(Args)) of
            true -> xan_vc_eval(al_car(Args), Env, St, Genv, ExpK);
            false -> xan_let_ok(
                (cr(xan_vc_eval_cond(al_car(Args), Env, St, Genv)))(tbrs(
                    xan_vc_eval_and_on_ests(
                        al_cdr(Args),
                        xan_vc_narrow_nonnull_ests(al_car(Args), true, xan_vc_tag_env(Env, al_car(cr), nil)),
                        Genv,
                        ExpK,
                        nil
                    )
                ), fbrs(xan_vc_eval_on_sts(nil, Env, al_cdr(cr), Genv, ExpK, nil))),
                al_cons(true, xan_append_fast(tbrs, fbrs))
            )
        end
    end.

%% Main Symbolic Expression Evaluator -> (cons t (list (vec val-id kind st))) | (cons nil err)
xan_vc_eval(Expr, Env, St, Genv, ExpK) ->
    case is_number(Expr) of
        true -> Cr = xan_st_int_const(St, Expr),
        [true | [al_vec([al_car(Cr), int, al_cdr(Cr)])]];
        false -> case (Expr =:= true) of
            true -> [true | [al_vec([xan_st_true_id(), bool, St])]];
            false -> case (Expr =:= nil orelse Expr =:= []) of
                true -> case ((not (ExpK =:= nil orelse ExpK =:= [])) andalso al_truthy(xan_list_kind_p(ExpK))) of
                    true -> Ar = xan_st_lit(St, nil, ExpK),
                    Lr = xan_st_vlen(al_cdr(Ar), al_car(Ar)),
                    S2 = xan_st_add_eq_int(al_cdr(Lr), xan_lin_var(al_car(Lr))),
                    [true | [al_vec([al_car(Ar), ExpK, S2])]];
                    false -> case ((not (ExpK =:= nil orelse ExpK =:= [])) andalso al_truthy(xan_opt_kind_p(ExpK))) of
                        true -> Ar_1 = xan_st_lit(St, nil, ExpK),
                        [true | [al_vec([al_car(Ar_1), ExpK, al_cdr(Ar_1)])]];
                        false -> case (ExpK =:= bool) of
                            true -> [true | [al_vec([xan_st_false_id(), bool, St])]];
                            false -> [true | [al_vec([xan_st_false_id(), null, St])]]
                        end
                    end
                end;
                false -> case is_list(Expr) of
                    true -> Ar_2 = xan_st_lit(St, Expr, str),
                    Lr_1 = xan_st_vlen(al_cdr(Ar_2), al_car(Ar_2)),
                    S2_1 = xan_st_add_eq_int(
                        al_cdr(Lr_1),
                        xan_lin_add(xan_lin_var(al_car(Lr_1)), xan_lin_const((0 - al_len(Expr))))
                    ),
                    [true | [al_vec([al_car(Ar_2), str, S2_1])]];
                    false -> case (is_tuple(Expr) andalso element(1, Expr) =:= al_vec) of
                        true -> case ((is_list(ExpK) andalso ExpK =/= []) andalso
                            (al_car(ExpK) =:= vec) andalso
                            al_truthy(xan_t18_ref_container_kind_p(ExpK))) of
                            true -> xan_t18_eval_vec_lit_ref(St, xan_vec_to_list(Expr), ExpK, Genv);
                            false -> xan_vc_eval_vec_lit_typed(St, xan_vec_to_list(Expr), ExpK)
                        end;
                        false -> case is_atom(Expr) of
                            true -> case maps:is_key(Expr, Env) of
                                true -> Bk = maps:get(Expr, Env, nil),
                                [true | [al_vec([al_car(Bk), al_cdr(Bk), St])]];
                                false -> case (maps:is_key(Expr, xan_ge_vmap(Genv)) andalso
                                    al_null(al_at(maps:get(Expr, xan_ge_vmap(Genv), nil), 2))) of
                                    true -> al_cons(nil, ("Nullary ADT constructor '" ++ al_str(Expr) ++ "' must be called as (" ++ al_str(Expr) ++ ") in expression position"));
                                    false -> xan_err_cat("Unbound variable in verified function: ", al_str(Expr))
                                end
                            end;
                            false -> case ((is_list(Expr) andalso Expr =/= []) andalso
                                al_truthy(xan_proper_list_p(Expr)) andalso
                                is_atom(al_car(Expr))) of
                                true -> xan_vc_eval_app(
                                    al_car(Expr),
                                    al_cdr(Expr),
                                    xan_proper_list_len(al_cdr(Expr)),
                                    Expr,
                                    Env,
                                    St,
                                    Genv,
                                    ExpK
                                );
                                false -> al_cons(nil, "Unsupported expression in verified function")
                            end
                        end
                    end
                end
            end
        end
    end.

%% Symbolically evaluate a two-way `(if c then [else])`, narrowing each arm and inferring a shared kind when exp-k is nil.
xan_vc_eval_if(Args, Alen, Env, St, Genv, ExpK) ->
    CondE = al_nth(0, Args),
    TE = al_nth(1, Args),
    EE = case (Alen =:= 3) of
        true -> al_nth(2, Args);
        false -> nil
    end,
    xan_let_ok(
        (cr(xan_vc_eval_cond(CondE, Env, St, Genv)))(),
        begin
            TEsts = xan_vc_narrow_nonnull_ests(CondE, true, xan_vc_tag_env(Env, al_car(cr), nil)),
            FEsts = xan_vc_narrow_nonnull_ests(CondE, nil, xan_vc_tag_env(Env, al_cdr(cr), nil)),
            Tr0 = xan_vc_eval_over_ests([TE], TEsts, Genv, ExpK, nil),
            case al_truthy(al_car(Tr0)) of
                true -> Tk = case ((ExpK =:= nil orelse ExpK =:= []) andalso
                    al_pairp(al_cdr(Tr0)) andalso
                    (not (al_at(al_car(al_cdr(Tr0)), 1) =:= 'empty-list'))) of
                    true -> xan_strip_utd(al_at(al_car(al_cdr(Tr0)), 1));
                    false -> ExpK
                end,
                Er0 = xan_vc_eval_over_ests([EE], FEsts, Genv, Tk, nil),
                Er1 = case (al_null(al_car(Er0)) andalso
                    (ExpK =:= nil orelse ExpK =:= []) andalso
                    (not (Tk =:= nil orelse Tk =:= []))) of
                    true -> xan_vc_eval_over_ests([EE], FEsts, Genv, nil, nil);
                    false -> Er0
                end,
                case al_truthy(al_car(Er1)) of
                    true -> al_cons(true, xan_append_fast(al_cdr(Tr0), al_cdr(Er1)));
                    false -> Er1
                end;
                false -> case (not (ExpK =:= nil orelse ExpK =:= [])) of
                    true -> Tr0;
                    false -> xan_let_ok(
                        (er0(xan_vc_eval_over_ests([EE], FEsts, Genv, nil, nil)))(),
                        begin
                            Ek = case ((is_list(er0) andalso er0 =/= []) andalso (not (al_at(al_car(er0), 1) =:= 'empty-list'))) of
                                true -> xan_strip_utd(al_at(al_car(er0), 1));
                                false -> nil
                            end,
                            case (Ek =:= nil orelse Ek =:= []) of
                                true -> Tr0;
                                false ->
                                    xan_let_ok(
                                        (tr1(xan_vc_eval_over_ests([TE], TEsts, Genv, Ek, nil)))(),
                                        al_cons(true, xan_append_fast(tr1, er0))
                                    )
                            end
                        end
                    )
                end
            end
        end
    ).

%% Evaluate an application whose head is a symbol: literals, and/or, conditions, arithmetic and control flow.
xan_vc_eval_app(Hd, Args, Alen, Expr, Env, St, Genv, ExpK) ->
    case maps:is_key(Hd, Env) of
        true -> al_cons(nil, ("Hygiene violation: cannot call local variable '" ++ al_str(Hd) ++ "'"));
        false -> case (Hd =:= '__xan_float') of
            true -> al_cons(nil, "Unsupported float literal syntax in Alien");
            false -> case ((Hd =:= '__xan_nt_bool_id') andalso (Alen =:= 1)) of
                true -> xan_vc_eval(al_car(Args), Env, St, Genv, ExpK);
                false -> case (((Hd =:= 'vec-set') orelse (Hd =:= 'pvec-set') orelse (Hd =:= put)) andalso
                    (Alen >= 1) andalso
                    al_truthy(xan_t12_struct_valued_p(al_car(Args), Env, xan_ge_smap(Genv), xan_ge_dmap(Genv)))) of
                    true -> al_cons(nil, ("Raw positional write (" ++ al_str(Hd) ++ ") on a declared struct/ADT value is rejected: " ++ "it could install a field violating that type's declared invariant"));
                    false -> case ((Hd =:= quote) andalso (Alen =:= 1)) of
                        true -> Qv = al_car(Args),
                        case is_atom(Qv) of
                            true -> Ar = xan_st_lit(St, Qv, sym),
                            [true | [al_vec([al_car(Ar), xan_t12_sym_lit_kind(Qv), al_cdr(Ar)])]];
                            false -> case (Qv =:= nil orelse Qv =:= []) of
                                true -> Lk = case ((not (ExpK =:= nil orelse ExpK =:= [])) andalso al_truthy(xan_list_kind_p(ExpK))) of
                                    true -> ExpK;
                                    false -> 'empty-list'
                                end,
                                Ar_1 = xan_st_lit(St, nil, Lk),
                                Lr = xan_st_vlen(al_cdr(Ar_1), al_car(Ar_1)),
                                S2 = xan_st_add_eq_int(al_cdr(Lr), xan_lin_var(al_car(Lr))),
                                [true | [al_vec([al_car(Ar_1), Lk, S2])]];
                                false -> al_cons(nil, "Unsupported quoted literal in verified contract")
                            end
                        end;
                        false -> case (Hd =:= '__xa_vec_lit') of
                            true -> case ((is_list(ExpK) andalso ExpK =/= []) andalso
                                (al_car(ExpK) =:= vec) andalso
                                al_truthy(xan_t18_ref_container_kind_p(ExpK))) of
                                true -> xan_t18_eval_vec_lit_ref(St, Args, ExpK, Genv);
                                false -> xan_vc_eval_vec_lit_typed(St, Args, ExpK)
                            end;
                            false -> case (Hd =:= 'and') of
                                true -> xan_vc_eval_and(Args, Env, St, Genv, ExpK);
                                false -> case (Hd =:= 'or') of
                                    true -> xan_vc_eval_or(Args, Env, St, Genv, ExpK);
                                    false -> case ((Hd =:= '<') orelse
                                        (Hd =:= '<=') orelse
                                        (Hd =:= '>') orelse
                                        (Hd =:= '>=') orelse
                                        (Hd =:= '=') orelse
                                        (Hd =:= 'fx<') orelse
                                        (Hd =:= 'fx<=') orelse
                                        (Hd =:= 'fx>') orelse
                                        (Hd =:= 'fx>=') orelse
                                        (Hd =:= 'fx=') orelse
                                        (Hd =:= equal) orelse
                                        (Hd =:= eq) orelse
                                        (Hd =:= 'not') orelse
                                        (Hd =:= null) orelse
                                        (Hd =:= pairp) orelse
                                        (Hd =:= fixnump) orelse
                                        al_truthy(xan_type_pred_op_p(Hd))) of
                                        true -> xan_let_ok(
                                            (cr(xan_vc_eval_cond(Expr, Env, St, Genv)))(),
                                            begin
                                                Tbrs = xan_vc_sts_to_brs(al_car(cr), xan_st_true_id(), bool, nil),
                                                Fbrs = xan_vc_sts_to_brs(al_cdr(cr), xan_st_false_id(), bool, nil),
                                                al_cons(true, xan_append_fast(Tbrs, Fbrs))
                                            end
                                        );
                                        false -> case ((Hd =:= '-') andalso (Alen =:= 1)) of
                                            true -> xan_vc_eval(['-', 0, al_car(Args)], Env, St, Genv, ExpK);
                                            false -> case (((Hd =:= '+') orelse (Hd =:= '*') orelse (Hd =:= '-')) andalso (Alen >= 2)) of
                                                true -> case (Alen =:= 2) of
                                                    true -> xan_let_ok((ar(xan_vc_eval_args(Args, Env, St, Genv)))(), xan_vc_eval_arith_op(Hd, nil, ar, nil));
                                                    false ->
                                                        xan_vc_eval(
                                                            [Hd | al_cons([Hd, al_nth(0, Args), al_nth(1, Args)], al_cdr(al_cdr(Args)))],
                                                            Env,
                                                            St,
                                                            Genv,
                                                            ExpK
                                                        )
                                                end;
                                                false -> case (((Hd =:= '/') orelse (Hd =:= mod)) andalso (Alen =:= 2)) of
                                                    true -> xan_let_ok((ar(xan_vc_eval_args(Args, Env, St, Genv)))(), xan_vc_eval_arith_op(Hd, nil, ar, nil));
                                                    false -> case (((Hd =:= 'fx+') orelse
                                                            (Hd =:= 'fx-') orelse
                                                            (Hd =:= 'fx*') orelse
                                                            (Hd =:= 'fx/') orelse
                                                            (Hd =:= fxmod) orelse
                                                            (Hd =:= fxshl)) andalso
                                                        (Alen =:= 2)) of
                                                        true -> xan_let_ok((ar(xan_vc_eval_args(Args, Env, St, Genv)))(), xan_vc_eval_arith_op(Hd, true, ar, nil));
                                                        false -> case ((Hd =:= 'if') andalso ((Alen =:= 2) orelse (Alen =:= 3))) of
                                                            true -> xan_vc_eval_if(Args, Alen, Env, St, Genv, ExpK);
                                                            false -> case (Hd =:= 'cond') of
                                                                true -> xan_vc_eval_cond_clauses(Args, [al_cons(Env, St)], Genv, ExpK, nil);
                                                                false -> case ((Hd =:= 'case') andalso (Alen >= 2)) of
                                                                    true -> xan_let_ok(
                                                                        (ccr(xan_case_validate_clauses(al_cdr(Args), nil, nil)))(sr(xan_vc_eval(al_car(Args), Env, St, Genv, nil))),
                                                                        xan_vc_eval_case_brs(al_cdr(Args), sr, Env, Genv, ExpK, nil)
                                                                    );
                                                                    false -> case ((Hd =:= match) andalso (Alen >= 2)) of
                                                                        true -> xan_let_ok(
                                                                            (sr(xan_vc_eval(al_car(Args), Env, St, Genv, nil)))(),
                                                                            xan_vc_eval_match_brs(al_cdr(Args), sr, Env, Genv, ExpK, nil)
                                                                        );
                                                                        false -> xan_vc_eval_app_b(Hd, Args, Alen, Expr, Env, St, Genv, ExpK)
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

%% Map membership is an opaque boolean over already-validated map and key terms. It never reads a value slot.
% local
% -spec xan_vc_map_membership(any(), list(any())) -> xan_respair().
xan_vc_map_membership(Brs, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Br = al_car(Brs),
            Ids = al_at(Br, 0),
            Ks = al_at(Br, 1),
            Mk = al_car(Ks),
            Kk = al_car(al_cdr(Ks)),
            case ((is_list(Mk) andalso Mk =/= []) andalso
                (al_car(Mk) =:= map) andalso
                al_pairp(al_cdr(Mk)) andalso
                ((Kk =:= str) orelse (Kk =:= sym) orelse (Kk =:= int)) andalso
                (Kk =:= al_car(al_cdr(Mk)))) of
                true ->
                    Ar = xan_st_app(al_at(Br, 2), "map-has", 'map-has', Ids, bool),
                    xan_vc_map_membership(al_cdr(Brs), al_cons(al_vec([al_car(Ar), bool, al_cdr(Ar)]), Acc));
                false -> al_cons(nil, "map-has requires a typed map and a validated scalar key")
            end
    end.

%% Evaluate bindings, values, lambdas, constructors, vector/stdlib ops and user calls, rejecting unmodeled ops.
xan_vc_eval_app_b(Hd, Args, Alen, Expr, Env, St, Genv, ExpK) ->
    case ((Hd =:= 'let') orelse (Hd =:= 'par-let') orelse (Hd =:= 'let*')) of
        true -> case (Alen < 2) of
            true -> xan_err_cat("Malformed ", al_str(Hd));
            false ->
                xan_let_ok(
                    (br(xan_vc_eval_let_binds(al_car(Args), Env, [al_cons(Env, St)], (Hd =:= 'let*'), Genv)))(),
                    xan_vc_eval_over_ests(al_cdr(Args), br, Genv, ExpK, nil)
                )
        end;
        false -> case ((Hd =:= bind) orelse (Hd =:= 'mv-let')) of
            true -> xan_vc_eval_bind(Hd, Args, Env, St, Genv, ExpK);
            false -> case (Hd =:= values) of
                true -> case (Alen =:= 0) of
                    true -> al_cons(nil, "Malformed (values): requires at least 1 argument");
                    false -> case (Alen =:= 1) of
                        true -> Ek1 = case (al_truthy(xan_values_kind_p(ExpK)) andalso (xan_proper_list_len(al_cdr(ExpK)) =:= 1)) of
                            true -> al_car(al_cdr(ExpK));
                            false -> ExpK
                        end,
                        xan_let_ok(
                            (er(xan_vc_eval(al_car(Args), Env, St, Genv, Ek1)))(a__sv(xan_vc_check_single_value_brs(er))),
                            al_cons(true, er)
                        );
                        false -> SlotEks = case (al_truthy(xan_values_kind_p(ExpK)) andalso (xan_proper_list_len(al_cdr(ExpK)) =:= Alen)) of
                            true -> al_cdr(ExpK);
                            false -> nil
                        end,
                        xan_let_ok(
                            (ar(xan_vc_eval_args_typed(Args, SlotEks, Env, St, Genv)))(),
                            xan_vc_eval_values_brs(ar, nil)
                        )
                    end
                end;
                false -> case (Hd =:= lambda) of
                    true -> xan_vc_eval_lambda(Expr, Env, St, Genv, ExpK);
                    false -> case ((Hd =:= progn) orelse (Hd =:= 'with-arena')) of
                        true -> xan_vc_eval_progn(Args, Env, St, Genv, ExpK);
                        false -> case ((Hd =:= cons) andalso (Alen =:= 2)) of
                            true -> IsPair = ((is_list(ExpK) andalso ExpK =/= []) andalso (al_car(ExpK) =:= pair)),
                            HeadEk = case al_truthy(IsPair) of
                                true -> al_car(al_cdr(ExpK));
                                false -> case ((is_list(ExpK) andalso ExpK =/= []) andalso (al_car(ExpK) =:= list)) of
                                    true -> case al_truthy(xan_t12_ref_k_p(al_cdr(ExpK))) of
                                        true -> xan_t12_ref_k_base(al_cdr(ExpK));
                                        false -> al_cdr(ExpK)
                                    end;
                                    false -> nil
                                end
                            end,
                            TailEk = case al_truthy(IsPair) of
                                true -> al_cdr(al_cdr(ExpK));
                                false -> case ((not (ExpK =:= nil orelse ExpK =:= [])) andalso al_truthy(xan_list_kind_p(ExpK))) of
                                    true -> ExpK;
                                    false -> 'empty-list'
                                end
                            end,
                            xan_let_ok(
                                (ar(xan_vc_eval_args_typed(Args, [HeadEk, TailEk], Env, St, Genv)))(),
                                xan_t18_eval_cons_brs(ar, ExpK, Genv, nil)
                            );
                            false -> case (Hd =:= list) of
                                true -> case (Args =:= nil orelse Args =:= []) of
                                    true ->
                                        xan_vc_eval(
                                            nil,
                                            Env,
                                            St,
                                            Genv,
                                            case ((not (ExpK =:= nil orelse ExpK =:= [])) andalso al_truthy(xan_list_kind_p(ExpK))) of
                                                true -> ExpK;
                                                false -> 'empty-list'
                                            end
                                        );
                                    false -> xan_vc_eval([cons, al_car(Args), al_cons(list, al_cdr(Args))], Env, St, Genv, ExpK)
                                end;
                                false -> case (Hd =:= vec) of
                                    true -> xan_vc_eval_vec_ctor(Args, Env, St, Genv, ExpK);
                                    false -> case ((Hd =:= 'i64-vec-len') orelse
                                        (Hd =:= 'i32-vec-len') orelse
                                        (Hd =:= 'u8-vec-len') orelse
                                        (Hd =:= 'f32-vec-len') orelse
                                        (Hd =:= 'i64-vec-make') orelse
                                        (Hd =:= 'i32-vec-make') orelse
                                        (Hd =:= 'u8-vec-make') orelse
                                        (Hd =:= 'f32-vec-make') orelse
                                        (Hd =:= 'i64-vec-ref') orelse
                                        (Hd =:= 'i32-vec-ref') orelse
                                        (Hd =:= 'u8-vec-ref') orelse
                                        (Hd =:= 'f32-vec-ref') orelse
                                        (Hd =:= 'i64-vec-set') orelse
                                        (Hd =:= 'i32-vec-set') orelse
                                        (Hd =:= 'u8-vec-set') orelse
                                        (Hd =:= 'f32-vec-set') orelse
                                        (Hd =:= 'i32-vec-add') orelse
                                        (Hd =:= 'f32-vec-add') orelse
                                        (Hd =:= 'i32-vec-dot') orelse
                                        (Hd =:= 'f32-vec-scale') orelse
                                        (Hd =:= 'u8-vec-find') orelse
                                        (Hd =:= 'i64-vec-sum') orelse
                                        (Hd =:= 'i32-vec-sum') orelse
                                        (Hd =:= 'u8-vec-sum') orelse
                                        (Hd =:= 'vec-len') orelse
                                        (Hd =:= len) orelse
                                        (Hd =:= length)) of
                                        true -> xan_let_ok((ar(xan_vc_eval_args(Args, Env, St, Genv)))(), xan_vc_eval_vec_op(Hd, ar, nil));
                                        false -> case al_truthy(xan_t21c_vecx_op_p(Hd)) of
                                            true -> xan_t21c_eval_vecx(Hd, Args, Alen, Env, St, Genv, ExpK);
                                            false -> case ((Hd =:= 'vec-ref') orelse
                                                (Hd =:= at) orelse
                                                (Hd =:= 'vec-make') orelse
                                                (Hd =:= 'vec-set') orelse
                                                (Hd =:= car) orelse
                                                (Hd =:= cdr) orelse
                                                (Hd =:= nth) orelse
                                                (Hd =:= 'pvec-empty') orelse
                                                (Hd =:= 'pvec-len') orelse
                                                (Hd =:= 'pvec-ref') orelse
                                                (Hd =:= 'pvec-set') orelse
                                                (Hd =:= 'pvec-push') orelse
                                                (Hd =:= 'make-map') orelse
                                                (Hd =:= map) orelse
                                                (Hd =:= has) orelse
                                                (Hd =:= 'map-has') orelse
                                                (Hd =:= get) orelse
                                                (Hd =:= 'map-get') orelse
                                                (Hd =:= put) orelse
                                                (Hd =:= 'map-put') orelse
                                                (Hd =:= del) orelse
                                                (Hd =:= 'map-del')) of
                                                true -> xan_t18_eval_op(Hd, Args, Alen, Env, St, Genv, ExpK);
                                                false -> case (((Hd =:= has) orelse (Hd =:= 'map-has')) andalso (Alen =:= 2)) of
                                                    true -> xan_let_ok((ar(xan_vc_eval_args(Args, Env, St, Genv)))(), xan_vc_map_membership(ar, nil));
                                                    false -> case ((Hd =:= 'map-get-or') orelse
                                                        (Hd =:= 'get-or') orelse
                                                        (Hd =:= 'vec-get-or') orelse
                                                        (Hd =:= 'pvec-get-or')) of
                                                        true -> xan_let_ok(
                                                            (ar(xan_vc_eval_args_typed(Args, [nil, nil, ExpK], Env, St, Genv)))(),
                                                            xan_t18_eval_get_or_ref(Hd, ar, Genv, nil)
                                                        );
                                                        false -> case (Hd =:= 'list-head-or') of
                                                            true -> xan_let_ok(
                                                                (ar(xan_vc_eval_args_typed(Args, ['empty-list', ExpK], Env, St, Genv)))(),
                                                                xan_t18_eval_get_or_ref(Hd, ar, Genv, nil)
                                                            );
                                                            false -> case (Hd =:= 'try-parse-lisp') of
                                                                true -> xan_let_ok((ar(xan_vc_eval_args(Args, Env, St, Genv)))(), xan_vc_eval_safe_stdlib(Hd, ar, nil));
                                                                false -> case maps:is_key(Hd, xan_ge_vmap(Genv)) of
                                                                    true -> Eks = xan_vc_expected_adt_arg_ks(Hd, Genv, ExpK),
                                                                    xan_let_ok(
                                                                        (ar(xan_vc_eval_args_typed(Args, Eks, Env, St, Genv)))(),
                                                                        xan_vc_eval_adt_ctor(Hd, ar, Genv, ExpK, nil)
                                                                    );
                                                                    false -> case maps:is_key(Hd, xan_ge_sopmap(Genv)) of
                                                                        true -> Sinfo = maps:get(Hd, xan_ge_sopmap(Genv), nil),
                                                                        Eks_1 = xan_vc_expected_struct_arg_ks(Sinfo, Genv, ExpK),
                                                                        xan_let_ok(
                                                                            (ar(xan_vc_eval_args_typed(Args, Eks_1, Env, St, Genv)))(),
                                                                            xan_vc_eval_struct_op(Sinfo, ar, Genv, ExpK, nil)
                                                                        );
                                                                        false -> case maps:is_key(Hd, xan_ge_tsigs(Genv)) of
                                                                            true -> Sig = maps:get(Hd, xan_ge_tsigs(Genv), nil),
                                                                            Pkinds = case al_null(al_at(Sig, 8)) of
                                                                                true -> al_at(Sig, 1);
                                                                                false -> nil
                                                                            end,
                                                                            xan_let_ok(
                                                                                (ar(xan_vc_eval_args_typed(Args, Pkinds, Env, St, Genv)))(),
                                                                                xan_vc_eval_fn_call(Hd, ar, Genv, ExpK, nil)
                                                                            );
                                                                            false -> case ((Alen =:= 1) andalso
                                                                                (not al_null(xan_t21a_nom_pred_target(Hd, xan_ge_smap(Genv), xan_ge_dmap(Genv))))) of
                                                                                true -> xan_t21a_eval_nom_pred(
                                                                                    xan_t21a_nom_pred_target(Hd, xan_ge_smap(Genv), xan_ge_dmap(Genv)),
                                                                                    Hd,
                                                                                    Args,
                                                                                    Env,
                                                                                    St,
                                                                                    Genv
                                                                                );
                                                                                false -> al_cons(nil, ("Unsupported or unmodeled op in verified contract/body: (" ++ al_str(Hd) ++ " ...)"))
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

%% Wrap each path state in a list with a shared symbolic result term ID and kind.
xan_vc_sts_to_brs(Sts, Vid, K, Acc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> lists:reverse(Acc);
        false -> xan_vc_sts_to_brs(al_cdr(Sts), Vid, K, al_cons(al_vec([Vid, K, al_car(Sts)]), Acc))
    end.

%% Symbolically evaluate an expression on every state in a list while enforcing the 128-branch cap.
xan_vc_eval_on_sts(Expr, Env, Sts, Genv, ExpK, Acc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xan_let_ok(
                (r(xan_vc_eval(Expr, Env, al_car(Sts), Genv, ExpK)))(),
                begin
                    Nacc = xan_rev_append(r, Acc),
                    case (xan_proper_list_len(Nacc) > 128) of
                        true -> al_cons(nil, "Verification failed: branch limit (128) exceeded");
                        false -> xan_vc_eval_on_sts(Expr, Env, al_cdr(Sts), Genv, ExpK, Nacc)
                    end
                end
            )
    end.

%% Evaluate a cond test predicate across (env . state) pairs, returning narrowed true and false (env . state) lists.
xan_vc_cond_map_ests(Pred, Ests, Genv, Tacc, Facc) ->
    case (Ests =:= nil orelse Ests =:= []) of
        true -> [true | al_cons(lists:reverse(Tacc), lists:reverse(Facc))];
        false ->
            Es = al_car(Ests),
            Env1 = al_car(Es),
            St1 = al_cdr(Es),
            xan_let_ok(
                (r(xan_vc_eval_cond(Pred, Env1, St1, Genv)))(),
                xan_vc_cond_map_ests(
                    Pred,
                    al_cdr(Ests),
                    Genv,
                    xan_rev_append(xan_vc_narrow_nonnull_ests(Pred, true, xan_vc_tag_env(Env1, al_car(r), nil)), Tacc),
                    xan_rev_append(xan_vc_narrow_nonnull_ests(Pred, nil, xan_vc_tag_env(Env1, al_cdr(r), nil)), Facc)
                )
            )
    end.

%% Convert fallthrough (env . state) pairs of a cond expression into nil/false return branches.
xan_vc_ests_to_false_brs(Ests, Acc) ->
    case (Ests =:= nil orelse Ests =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xan_vc_ests_to_false_brs(
                al_cdr(Ests),
                al_cons(al_vec([xan_st_false_id(), bool, al_cdr(al_car(Ests))]), Acc)
            )
    end.

%% Symbolically evaluate cond clauses sequentially with nullable narrowing, returning false/nil on fallthrough.
xan_vc_eval_cond_clauses(Cls, Ests, Genv, ExpK, Acc) ->
    case (Ests =:= nil orelse Ests =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (Cls =:= nil orelse Cls =:= []) of
            true -> case ((not (ExpK =:= nil orelse ExpK =:= [])) andalso
                (al_truthy(xan_list_kind_p(ExpK)) orelse al_truthy(xan_opt_kind_p(ExpK)))) of
                true ->
                    xan_let_ok(
                        (fr(xan_vc_eval_over_ests([nil], Ests, Genv, ExpK, nil)))(),
                        al_cons(true, xan_rev_append(Acc, fr))
                    );
                false -> al_cons(true, xan_rev_append(Acc, xan_vc_ests_to_false_brs(Ests, nil)))
            end;
            false -> Cl = al_car(Cls),
            Test = al_car(Cl),
            Body = al_cdr(Cl),
            xan_let_ok(
                (cr(xan_vc_cond_map_ests(Test, Ests, Genv, nil, nil)))(),
                begin
                    Tests = al_car(cr),
                    Fests = al_cdr(cr),
                    xan_let_ok(
                        (tr(xan_vc_eval_over_ests(Body, Tests, Genv, ExpK, nil)))(),
                        xan_vc_eval_cond_clauses(al_cdr(Cls), Fests, Genv, ExpK, xan_rev_append(tr, Acc))
                    )
                end
            )
        end
    end.

%% Validate case clause structure and reject duplicate default (t/else) branches or improper datum lists.
xan_case_validate_clauses(Cls, SeenDef, SeenKeys) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> [true];
        false ->
            Cl = al_car(Cls),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso
                al_truthy(xan_proper_list_p(Cl)) andalso
                (xan_proper_list_len(Cl) >= 2))) of
                true -> al_cons(nil, "Malformed case clause");
                false ->
                    Keys = al_car(Cl),
                    case ((Keys =:= 'else') orelse (Keys =:= true)) of
                        true -> case al_truthy(SeenDef) of
                            true -> al_cons(nil, "Duplicate else clause in case");
                            false -> xan_case_validate_clauses(al_cdr(Cls), true, SeenKeys)
                        end;
                        false -> case ((is_list(Keys) andalso Keys =/= []) andalso (not al_truthy(xan_proper_list_p(Keys)))) of
                            true -> al_cons(nil, "Malformed case datum list");
                            false -> xan_let_ok(
                                (sk2(
                                    xan_case_add_keys(
                                        case (is_list(Keys) andalso Keys =/= []) of
                                            true -> Keys;
                                            false -> case (Keys =:= nil orelse Keys =:= []) of
                                                true -> nil;
                                                false -> [Keys]
                                            end
                                        end,
                                        SeenKeys
                                    )
                                ))(),
                                xan_case_validate_clauses(al_cdr(Cls), SeenDef, sk2)
                            )
                        end
                    end
            end
    end.

%% Type-prefixed tag of a case datum (compiler parity with xa-chk-case-key-tag: distinct types never collide).
xan_case_key_tag(K) ->
    case (K =:= nil orelse K =:= []) of
        true -> "o:nil";
        false -> case is_atom(K) of
            true -> ("y:" ++ string:lowercase(al_str(K)));
            false -> case is_number(K) of
                true -> ("n:" ++ al_str(K));
                false -> case is_list(K) of
                    true -> ("s:" ++ K);
                    false -> ("o:" ++ format_sexp(K))
                end
            end
        end
    end.

%% Add a clause's datums to the seen tags, failing like the compiler on any key repeated across or within arms.
xan_case_add_keys(Ks, Seen) ->
    case (not (is_list(Ks) andalso Ks =/= [])) of
        true -> al_cons(true, Seen);
        false ->
            Tag = xan_case_key_tag(al_car(Ks)),
            case al_truthy(member(Tag, Seen)) of
                true ->
                    al_cons(nil, ("Duplicate case key " ++ case al_null(al_car(Ks)) of
    true -> "nil";
    false -> al_str(al_car(Ks))
end));
                false -> xan_case_add_keys(al_cdr(Ks), al_cons(Tag, Seen))
            end
    end.

%% Split a state across a case clause's default marker, single datum, or datum list.
xan_vc_case_match_keys(Keys, Sv, Sk, St) ->
    case ((Keys =:= 'else') orelse (Keys =:= true)) of
        true -> [true | [[St]]];
        false -> case (Keys =:= nil orelse Keys =:= []) of
            true -> [true | [nil | [St]]];
            false -> case ((is_list(Keys) andalso Keys =/= []) andalso al_truthy(xan_proper_list_p(Keys))) of
                true -> xan_vc_case_match_key_list(Keys, Sv, Sk, [St], nil);
                false -> xan_vc_case_match_key_list([Keys], Sv, Sk, [St], nil)
            end
        end
    end.

%% Match a case clause's list of literal datums sequentially, accumulating matched and unmatched states.
xan_vc_case_match_key_list(Ks, Sv, Sk, RemSts, Macc) ->
    case ((Ks =:= nil orelse Ks =:= []) orelse (RemSts =:= nil orelse RemSts =:= [])) of
        true -> [true | al_cons(lists:reverse(Macc), RemSts)];
        false ->
            K = al_car(Ks),
            xan_let_ok(
                (r(xan_vc_case_one_key(K, Sv, Sk, RemSts, nil, nil)))(),
                xan_vc_case_match_key_list(al_cdr(Ks), Sv, Sk, al_cdr(r), xan_rev_append(al_car(r), Macc))
            )
    end.

%% Split states on equality/disequality against one integer, symbol, or string case datum.
xan_vc_case_one_key(K, Sv, Sk, Sts, Macc, Facc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true ->
            xan_let_ok(
                (mp(xan_vc_prune_states(lists:reverse(Macc), nil)))(fp(xan_vc_prune_states(lists:reverse(Facc), nil))),
                [true | al_cons(mp, fp)]
            );
        false ->
            St = al_car(Sts),
            case (is_number(K) andalso al_truthy(xan_int_k_p(Sk))) of
                true -> xan_vc_case_one_key(
                    K,
                    Sv,
                    Sk,
                    al_cdr(Sts),
                    al_cons(xan_st_add_eq_int(St, xan_lin_add(xan_lin_var(Sv), xan_lin_const((0 - K)))), Macc),
                    [xan_st_add_le(St, xan_lin_add(xan_lin_var_c(Sv, -1), xan_lin_const((K + 1)))) | al_cons(xan_st_add_le(St, xan_lin_add(xan_lin_var(Sv), xan_lin_const((1 + (0 - K))))), Facc)]
                );
                false -> case (is_atom(K) andalso (xan_t12_sym_view(xan_strip_utd(Sk)) =:= sym)) of
                    true -> Lr = xan_st_lit(St, K, sym),
                    xan_vc_case_one_key(
                        K,
                        Sv,
                        Sk,
                        al_cdr(Sts),
                        al_cons(xan_st_add_teq(al_cdr(Lr), Sv, al_car(Lr)), Macc),
                        al_cons(xan_st_add_tne(al_cdr(Lr), Sv, al_car(Lr)), Facc)
                    );
                    false -> case (is_list(K) andalso (Sk =:= str)) of
                        true -> Lr_1 = xan_st_lit(St, K, str),
                        xan_vc_case_one_key(
                            K,
                            Sv,
                            Sk,
                            al_cdr(Sts),
                            al_cons(xan_st_add_teq(al_cdr(Lr_1), Sv, al_car(Lr_1)), Macc),
                            al_cons(xan_st_add_tne(al_cdr(Lr_1), Sv, al_car(Lr_1)), Facc)
                        );
                        false -> al_cons(nil, "Unsupported case key type in verified function")
                    end
                end
            end
    end.

%% Symbolically evaluate case clauses across surviving scrutinee states, returning nil on fallthrough.
xan_vc_eval_case_clauses(Cls, Sv, Sk, Env, Sts, Genv, ExpK, Acc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (Cls =:= nil orelse Cls =:= []) of
            true -> case ((not (ExpK =:= nil orelse ExpK =:= [])) andalso al_truthy(xan_list_kind_p(ExpK))) of
                true ->
                    xan_let_ok(
                        (fr(xan_vc_eval_on_sts(nil, Env, Sts, Genv, ExpK, nil)))(),
                        al_cons(true, xan_rev_append(Acc, fr))
                    );
                false -> al_cons(true, xan_rev_append(Acc, xan_vc_sts_to_brs(Sts, xan_st_false_id(), bool, nil)))
            end;
            false -> Cl = al_car(Cls),
            Keys = al_car(Cl),
            Body = al_cdr(Cl),
            xan_let_ok(
                (mr(xan_vc_case_split_sts(Keys, Sv, Sk, Sts, nil, nil)))(br(xan_vc_eval_over_ests(Body, xan_vc_tag_env(Env, al_car(mr), nil), Genv, ExpK, nil))),
                xan_vc_eval_case_clauses(al_cdr(Cls), Sv, Sk, Env, al_cdr(mr), Genv, ExpK, xan_rev_append(br, Acc))
            )
        end
    end.

%% Partition a list of scrutinee states into those matching a case clause's keys and those falling through.
xan_vc_case_split_sts(Keys, Sv, Sk, Sts, Macc, Facc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> [true | al_cons(lists:reverse(Macc), lists:reverse(Facc))];
        false ->
            xan_let_ok(
                (r(xan_vc_case_match_keys(Keys, Sv, Sk, al_car(Sts))))(),
                xan_vc_case_split_sts(
                    Keys,
                    Sv,
                    Sk,
                    al_cdr(Sts),
                    xan_rev_append(al_car(r), Macc),
                    xan_rev_append(al_cdr(r), Facc)
                )
            )
    end.

%% Dispatch symbolic case evaluation across every branch returned by evaluating the scrutinee.
%% The Wave-T12 arm audit (closed-union membership and exhaustiveness) belongs to the scrutinee's DECLARED
%% type, so it runs only at inline depth 0, on the function's own specification. Inside an inlined callee the
%% scrutinee kind is narrowed by the call site (a literal `(idem 'get)` argument makes it the singleton
%% `'get`), under which every arm for another member would read as unreachable; each callee is audited on its
%% own spec pass instead, so nothing is lost by skipping it here.
xan_vc_eval_case_brs(Cls, Sbrs, Env, Genv, ExpK, Acc) ->
    case (Sbrs =:= nil orelse Sbrs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Sbrs),
            case al_truthy(xan_values_kind_p(al_at(B, 1))) of
                true -> al_cons(nil, "Multi-value (values ...) cannot be used as case scrutinee");
                false ->
                    xan_let_ok(
                        (a__ex(
                            case (xan_ge_idepth(Genv) =:= 0) of
                                true -> xan_t12_case_symset_check(Cls, al_at(B, 1));
                                false -> [true]
                            end
                        ))(r(xan_vc_eval_case_clauses(Cls, al_at(B, 0), al_at(B, 1), Env, [al_at(B, 2)], Genv, ExpK, nil))),
                        xan_vc_eval_case_brs(Cls, al_cdr(Sbrs), Env, Genv, ExpK, xan_rev_append(r, Acc))
                    )
            end
    end.

%% Dispatch symbolic match evaluation across every branch returned by evaluating the scrutinee.
xan_vc_eval_match_brs(Cls, Sbrs, Env, Genv, ExpK, Acc) ->
    case (Sbrs =:= nil orelse Sbrs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Sbrs),
            case al_truthy(xan_values_kind_p(al_at(B, 1))) of
                true -> al_cons(nil, "Multi-value (values ...) cannot be used as match scrutinee");
                false ->
                    xan_let_ok(
                        (r(xan_vc_eval_match_clauses(Cls, al_at(B, 0), al_at(B, 1), Env, [al_at(B, 2)], #{}, Genv, ExpK, nil)))(),
                        xan_vc_eval_match_brs(Cls, al_cdr(Sbrs), Env, Genv, ExpK, xan_rev_append(r, Acc))
                    )
            end
    end.

%% Symbolically evaluate (cons h t), supporting typed `(pair A B)` construction as well as proper lists with vlen(cons) = vlen(t) + 1.
xan_vc_eval_cons_brs(Brs, ExpK, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            Hid = al_nth(0, al_at(B, 0)),
            Tid = al_nth(1, al_at(B, 0)),
            Hk = al_nth(0, al_at(B, 1)),
            Tk = al_nth(1, al_at(B, 1)),
            St = al_at(B, 2),
            case ((is_list(ExpK) andalso ExpK =/= []) andalso (al_car(ExpK) =:= pair)) of
                true -> Ak = al_car(al_cdr(ExpK)),
                Bk = al_cdr(al_cdr(ExpK)),
                case (not al_truthy(xan_kind_compat_p(xan_strip_utd(Hk), Ak))) of
                    true -> al_cons(nil, ("cons pair car type mismatch: expected " ++ al_str(Ak) ++ ", got " ++ al_str(Hk)));
                    false -> case (not al_truthy(xan_kind_compat_p(xan_strip_utd(Tk), Bk))) of
                        true -> al_cons(nil, ("cons pair cdr type mismatch: expected " ++ al_str(Bk) ++ ", got " ++ al_str(Tk)));
                        false -> xan_let_ok(
                            (s0(
                                case ((Hk =:= int) andalso ((Ak =:= int) orelse al_truthy(xan_kind_opt_or_union_has_int_p(Ak)))) of
                                    true -> xan_vc_prove_range(St, Hid, xan_fx_min(), xan_fx_max(), "cons pair car i64 fix61");
                                    false -> al_cons(true, St)
                                end
                            ))(s1(
                                case ((Tk =:= int) andalso ((Bk =:= int) orelse al_truthy(xan_kind_opt_or_union_has_int_p(Bk)))) of
                                    true -> xan_vc_prove_range(s0, Tid, xan_fx_min(), xan_fx_max(), "cons pair cdr i64 fix61");
                                    false -> al_cons(true, s0)
                                end
                            )),
                            begin
                                Ar = xan_st_app(s1, "cons", cons, [Hid, Tid], ExpK),
                                xan_vc_eval_cons_brs(al_cdr(Brs), ExpK, al_cons(al_vec([al_car(Ar), ExpK, al_cdr(Ar)]), Acc))
                            end
                        )
                    end
                end;
                false -> case (not al_truthy(xan_list_kind_p(Tk))) of
                    true -> xan_err_cat("cons tail must be a list in verified function, got ", al_str(Tk));
                    false -> case ((is_list(Tk) andalso Tk =/= []) andalso
                        (al_car(Tk) =:= list) andalso
                        (not al_truthy(xan_kind_compat_p(xan_strip_utd(Hk), al_cdr(Tk))))) of
                        true -> al_cons(nil, ("cons element type mismatch: expected " ++ al_str(al_cdr(Tk)) ++ ", got " ++ al_str(Hk)));
                        false -> Lk = case (Tk =:= 'empty-list') of
                            true -> al_cons(list, xan_strip_utd(Hk));
                            false -> case (Tk =:= list) of
                                true -> list;
                                false -> Tk
                            end
                        end,
                        xan_let_ok(
                            (s0(
                                case ((is_list(Lk) andalso Lk =/= []) andalso
                                    (al_car(Lk) =:= list) andalso
                                    ((al_cdr(Lk) =:= int) orelse al_truthy(xan_kind_opt_or_union_has_int_p(al_cdr(Lk)))) andalso
                                    (Hk =:= int)) of
                                    true -> xan_vc_prove_range(St, Hid, xan_fx_min(), xan_fx_max(), "cons i64 element fix61");
                                    false -> al_cons(true, St)
                                end
                            ))(),
                            begin
                                Ar_1 = xan_st_app(s0, "cons", cons, [Hid, Tid], Lk),
                                Cid = al_car(Ar_1),
                                L1 = xan_st_vlen(al_cdr(Ar_1), Tid),
                                L2 = xan_st_vlen(al_cdr(L1), Cid),
                                S3 = xan_st_add_eq_int(
                                    al_cdr(L2),
                                    xan_lin_sub(xan_lin_var(al_car(L2)), xan_lin_add(xan_lin_var(al_car(L1)), xan_lin_const(1)))
                                ),
                                xan_vc_eval_cons_brs(al_cdr(Brs), ExpK, al_cons(al_vec([Cid, Lk, S3]), Acc))
                            end
                        )
                    end
                end
            end
    end.

%% Does the compiler emit a runtime check for a declared struct/ADT field type (on the generated accessor's return, the
%% constructor's parameter and the updater's new value)? Mirrors `xa-norm-type-in`: only a type parameter of the
%% declaration, `any`/`val`, `bool` and their `(? T)` forms erase to an unchecked code; every other field type is checked,
%% in generic declarations too (a concrete `i64`, `str`, `(list a)`, `(? i64)` or `(tuple ...)` field of `(G a)`).
xan_field_type_guarded_p(Ty0, Tps) ->
    Ty = xan_t12_fty_base(Ty0),
    case is_atom(Ty) of
        true -> S = string:lowercase(al_str(Ty)),
        (not ((not al_null(member(Ty, Tps))) orelse
    (S =:= "any") orelse
    (S =:= "val") orelse
    (S =:= "t") orelse
    (S =:= "nil") orelse
    (S =:= "bool") orelse
    (S =:= "boolean")));
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso
            al_truthy(xan_proper_list_p(Ty)) andalso
            is_atom(al_car(Ty)) andalso
            (xan_proper_list_len(Ty) =:= 2) andalso
            (string:lowercase(al_str(al_car(Ty))) =:= "?")) of
            true -> xan_field_type_guarded_p(al_car(al_cdr(Ty)), Tps);
            false -> true
        end
    end.

%% Per-field runtime-guard flags (`xan-field-type-guarded-p`) of a struct's or ADT variant's `(name . type)` field specs,
%% used for constructor/updater range assumptions, contract fail-closed checks and accessor trap events.
xan_field_guards(Fspecs, Tps, Acc) ->
    case (Fspecs =:= nil orelse Fspecs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xan_field_guards(
                al_cdr(Fspecs),
                Tps,
                al_cons(xan_field_type_guarded_p(al_cdr(al_car(Fspecs)), Tps), Acc)
            )
    end.

%% ADT constructor call (C a1 ... ak)
xan_vc_eval_adt_ctor(Cname, Brs, Genv, ExpK, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            Aids = al_at(B, 0),
            Aks = al_at(B, 1),
            St = al_at(B, 2),
            Vrec = maps:get(Cname, xan_ge_vmap(Genv), nil),
            Dname = al_at(Vrec, 0),
            Fspecs = al_at(Vrec, 2),
            Drec = maps:get(Dname, xan_ge_dmap(Genv), nil),
            Tps = al_at(Drec, 0),
            case al_truthy(xan_type_mentions_future_p(Dname, xan_ge_smap(Genv), xan_ge_dmap(Genv), #{})) of
                true -> al_cons(nil, ("Verification error: ADT '" ++ al_str(Dname) ++ "' contains future/(future T) and fails closed in pure verification"));
                false -> case (not (xan_proper_list_len(Aids) =:= xan_proper_list_len(Fspecs))) of
                    true -> xan_err_cat("Arity mismatch in ADT constructor ", al_str(Cname));
                    false -> TpSet = xan_mod_bind_syms(Tps, #{}),
                    InitBind = case ((is_list(ExpK) andalso ExpK =/= []) andalso
                        (al_car(ExpK) =:= data) andalso
                        (al_car(al_cdr(ExpK)) =:= Dname)) of
                        true -> xan_bind_tparams(Tps, al_cdr(al_cdr(ExpK)), #{});
                        false -> #{}
                    end,
                    Ftys = xan_extract_field_types(Fspecs, nil),
                    Ur = xan_unify_list(Ftys, Aks, TpSet, InitBind),
                    case al_null(al_car(Ur)) of
                        true -> xan_err_cat("Type mismatch in ADT constructor ", al_str(Cname));
                        false ->
                            Tr = xan_resolve_tp_args(Tps, al_cdr(Ur), nil),
                            case al_null(al_car(Tr)) of
                                true -> xan_err_cat("Cannot infer type parameters for ADT constructor ", al_str(Cname));
                                false ->
                                    Targs = al_cdr(Tr),
                                    TpBind = xan_bind_tparams(Tps, Targs, #{}),
                                    Fkr = xan_vc_field_kinds(Fspecs, xan_ge_smap(Genv), xan_ge_dmap(Genv), TpBind, nil),
                                    case (al_null(al_car(Fkr)) orelse al_null(al_car(xan_vc_check_arg_kinds(Aks, al_cdr(Fkr), Cname)))) of
                                        true -> xan_err_cat("Field type mismatch in ADT constructor ", al_str(Cname));
                                        false ->
                                            Rk = [data | al_cons(Dname, Targs)],
                                            Gs = xan_field_guards(Fspecs, Tps, nil),
                                            Ar = xan_st_app(St, ("ctor:" ++ al_str(Cname)), al_cons(ctor, Cname), Aids, Rk),
                                            Cid = al_car(Ar),
                                            xan_let_ok(
                                                (a__ul(
                                                    xan_t14_utd_inv_args(
                                                        Aks,
                                                        Aids,
                                                        St,
                                                        al_cdr(Fkr),
                                                        xan_ge_smap(Genv),
                                                        xan_ge_dmap(Genv),
                                                        ("constructor " ++ al_str(Cname))
                                                    )
                                                ))(cchk(
                                                    case (xan_st_mode(St) =:= off) of
                                                        true -> xan_vc_contract_guard_check(Aks, al_cdr(Fkr), Gs, Cname);
                                                        false -> [true]
                                                    end
                                                ), se(
                                                    case al_truthy(xan_any_utd_p(Aks)) of
                                                        true -> xan_st_event(al_cdr(Ar), ctor, [Cid]);
                                                        false -> al_cons(true, al_cdr(Ar))
                                                    end
                                                ), brng(
                                                    xan_vc_guard_int_args(
                                                        Aids,
                                                        Aks,
                                                        al_cdr(Fkr),
                                                        Gs,
                                                        xan_fx_min(),
                                                        xan_fx_max(),
                                                        xan_t12_add_utd_facts(xan_st_add_int_facts(se, Aids, Aks), Aids, Aks),
                                                        ("ADT " ++ al_str(Cname) ++ " i64 field fix61")
                                                    )
                                                ), finv(xan_t12_prove_field_invs_in(Fspecs, TpBind, Aids, Aks, brng, Genv, al_str(Cname)))),
                                                begin
                                                    Sr = xan_st_sizeof(finv, Cid),
                                                    S2 = xan_vc_add_adt_sizeof_eq(
                                                        al_car(Sr),
                                                        Aids,
                                                        xan_list_map(fun(K) -> xan_strip_utd(K) end, Aks),
                                                        al_cdr(Sr)
                                                    ),
                                                    xan_vc_eval_adt_ctor(Cname, al_cdr(Brs), Genv, ExpK, al_cons(al_vec([Cid, Rk, S2]), Acc))
                                                end
                                            )
                                    end
                            end
                    end
                end
            end
    end.

%% Struct ops: make-S, S-f, S-with-f
%% Populate the struct-op lookup map with accessor ('get) and updater ('with) descriptors for a struct's fields.
xan_build_sopmap_fields(Sn, Sstr, Srec, Fields, Idx, M) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> M;
        false ->
            F = al_car(Fields),
            Fstr = string:lowercase(al_str(al_car(F))),
            M1 = al_put(M, al_sym((Sstr ++ "-" ++ Fstr)), al_vec([get, Sn, Srec, Idx, al_cdr(F)])),
            M2 = al_put(M1, al_sym((Sstr ++ "-with-" ++ Fstr)), al_vec([with, Sn, Srec, Idx, al_cdr(F)])),
            xan_build_sopmap_fields(Sn, Sstr, Srec, al_cdr(Fields), al_wrap((Idx + 1)), M2)
    end.

%% Map every symbol alias in a list to a shared descriptor value.
xan_put_sym_list(Syms, Val, M) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> M;
        false -> xan_put_sym_list(al_cdr(Syms), Val, al_put(M, al_car(Syms), Val))
    end.

%% Build the complete struct-op lookup table mapping make-S, S-f, and S-with-f to their descriptors.
xan_build_sopmap(Snames, Smap, M) ->
    case (Snames =:= nil orelse Snames =:= []) of
        true -> M;
        false ->
            Sn = al_car(Snames),
            Sstr = string:lowercase(al_str(Sn)),
            Srec = maps:get(Sn, Smap, nil),
            _Th1 = M,
            _Th2 = xan_put_sym_list(xan_struct_make_syms(Sn), al_vec([make, Sn, Srec]), _Th1),
            _Th3 = xan_build_sopmap_fields(Sn, Sstr, Srec, al_at(Srec, 1), 0, _Th2),
            xan_build_sopmap(al_cdr(Snames), Smap, _Th3)
    end.

%% Return true if every field of a struct has integer kind 'int.
xan_struct_fields_all_int_p(Fspecs, Smap, Dmap) ->
    case (Fspecs =:= nil orelse Fspecs =:= []) of
        true -> true;
        false -> case (xan_type_kind(al_cdr(al_car(Fspecs)), Smap, Dmap, nil) =:= int) of
            true -> xan_struct_fields_all_int_p(al_cdr(Fspecs), Smap, Dmap);
            false -> nil
        end
    end.

%% Detect monomorphic 1..6-field all-i64 structs that the compiler stores as raw 64-bit integers instead of fix61.
xan_struct_is_raw_i64_p(Srec, Smap, Dmap) ->
    Tps = al_at(Srec, 0),
    Fspecs = al_at(Srec, 1),
    Nf = xan_proper_list_len(Fspecs),
    case (Tps =:= nil orelse Tps =:= []) of
        true ->
            case (Nf >= 1) of
                true ->
                    case (Nf =< 6) of true -> xan_struct_fields_all_int_p(Fspecs, Smap, Dmap); false -> nil end;
                false -> nil
            end;
        false -> nil
    end.

%% Symbolically evaluate make-S, S-f, and S-with-f (lowering updaters to make-S), checking field types and int bounds.
xan_vc_eval_struct_op(Sinfo, Brs, Genv, ExpK, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            Aids = al_at(B, 0),
            Aks = al_at(B, 1),
            St = al_at(B, 2),
            Kind = al_at(Sinfo, 0),
            Sn = al_at(Sinfo, 1),
            Srec = al_at(Sinfo, 2),
            Tps = al_at(Srec, 0),
            Fspecs = al_at(Srec, 1),
            IsRaw = case (not al_truthy(string_eq_at(string:lowercase(al_str(Sn)), 0, xan_t15_rec_pfx()))) of
                true ->
                    xan_struct_is_raw_i64_p(Srec, xan_ge_smap(Genv), xan_ge_dmap(Genv));
                false -> nil
            end,
            IntLo = case al_truthy(IsRaw) of
                true -> xan_i64_raw_min();
                false -> xan_fx_min()
            end,
            IntHi = case al_truthy(IsRaw) of
                true -> xan_i64_raw_max();
                false -> xan_fx_max()
            end,
            case al_truthy(xan_type_mentions_future_p(Sn, xan_ge_smap(Genv), xan_ge_dmap(Genv), #{})) of
                true -> al_cons(nil, ("Verification error: struct '" ++ al_str(Sn) ++ "' contains future/(future T) and fails closed in pure verification"));
                false -> case (Kind =:= make) of
                    true -> case (not (xan_proper_list_len(Aids) =:= xan_proper_list_len(Fspecs))) of
                        true -> xan_err_cat("Arity mismatch in make-", al_str(Sn));
                        false ->
                            TpSet = xan_mod_bind_syms(Tps, #{}),
                            InitBind = case ((is_list(ExpK) andalso ExpK =/= []) andalso
                                (al_car(ExpK) =:= struct) andalso
                                (al_car(al_cdr(ExpK)) =:= Sn)) of
                                true -> xan_bind_tparams(Tps, al_cdr(al_cdr(ExpK)), #{});
                                false -> #{}
                            end,
                            Ftys = xan_extract_field_types(Fspecs, nil),
                            Ur = xan_unify_list(Ftys, Aks, TpSet, InitBind),
                            case al_null(al_car(Ur)) of
                                true -> xan_err_cat("Type mismatch in make-", al_str(Sn));
                                false ->
                                    Tr = xan_resolve_tp_args(Tps, al_cdr(Ur), nil),
                                    case al_null(al_car(Tr)) of
                                        true -> xan_err_cat("Cannot infer type params for make-", al_str(Sn));
                                        false ->
                                            Targs = al_cdr(Tr),
                                            TpBind = xan_bind_tparams(Tps, Targs, #{}),
                                            Fkr = xan_vc_field_kinds(Fspecs, xan_ge_smap(Genv), xan_ge_dmap(Genv), TpBind, nil),
                                            case (al_null(al_car(Fkr)) orelse al_null(al_car(xan_vc_check_arg_kinds(Aks, al_cdr(Fkr), Sn)))) of
                                                true -> xan_err_cat("Field type mismatch in make-", al_str(Sn));
                                                false ->
                                                    Rk = [struct | al_cons(Sn, Targs)],
                                                    Gs = xan_field_guards(Fspecs, Tps, nil),
                                                    Ar = xan_st_app(St, ("smake:" ++ al_str(Sn)), al_cons(smake, Sn), Aids, Rk),
                                                    xan_let_ok(
                                                        (a__ul(
                                                            xan_t14_utd_inv_args(
                                                                Aks,
                                                                Aids,
                                                                St,
                                                                al_cdr(Fkr),
                                                                xan_ge_smap(Genv),
                                                                xan_ge_dmap(Genv),
                                                                ("make-" ++ al_str(Sn))
                                                            )
                                                        ))(cchk(
                                                            case (xan_st_mode(St) =:= off) of
                                                                true -> xan_vc_contract_guard_check(Aks, al_cdr(Fkr), Gs, ("make-" ++ al_str(Sn)));
                                                                false -> [true]
                                                            end
                                                        ), se(
                                                            case al_truthy(xan_any_utd_p(Aks)) of
                                                                true -> xan_st_event(al_cdr(Ar), make, [al_car(Ar)]);
                                                                false -> al_cons(true, al_cdr(Ar))
                                                            end
                                                        ), brng(
                                                            xan_vc_guard_int_args(
                                                                Aids,
                                                                Aks,
                                                                al_cdr(Fkr),
                                                                Gs,
                                                                IntLo,
                                                                IntHi,
                                                                xan_st_add_int_facts(se, Aids, Aks),
                                                                ("make-" ++ al_str(Sn) ++ case al_truthy(IsRaw) of
                                                                    true -> " i64 raw64";
                                                                    false -> " i64 fix61"
                                                                end)
                                                            )
                                                        ), finv(xan_t12_prove_field_invs(Fspecs, Aids, Aks, brng, Genv, ("make-" ++ al_str(Sn))))),
                                                        xan_vc_eval_struct_op(Sinfo, al_cdr(Brs), Genv, ExpK, al_cons(al_vec([al_car(Ar), Rk, finv]), Acc))
                                                    )
                                            end
                                    end
                            end
                    end;
                    false -> case (Kind =:= get) of
                        true -> case (not (xan_proper_list_len(Aids) =:= 1)) of
                            true -> xan_err_cat("Struct accessor expects 1 arg for ", al_str(Sn));
                            false ->
                                Sk = xan_strip_utd(al_nth(0, Aks)),
                                Sid = al_nth(0, Aids),
                                Fidx = al_at(Sinfo, 3),
                                Fty = al_at(Sinfo, 4),
                                case (not ((is_list(Sk) andalso Sk =/= []) andalso
                                    (al_car(Sk) =:= struct) andalso
                                    (al_car(al_cdr(Sk)) =:= Sn))) of
                                    true -> xan_err_cat("Struct accessor type mismatch for ", al_str(Sn));
                                    false ->
                                        TpBind_1 = xan_bind_tparams(Tps, al_cdr(al_cdr(Sk)), #{}),
                                        Fk = xan_type_kind(Fty, xan_ge_smap(Genv), xan_ge_dmap(Genv), TpBind_1),
                                        case (Fk =:= nil orelse Fk =:= []) of
                                            true -> al_cons(nil, "Could not resolve struct field type");
                                            false ->
                                                InContract = (xan_st_mode(St) =:= off),
                                                Checked = ((Tps =:= nil orelse Tps =:= []) andalso
                                                    (not al_truthy(xan_bool_or_opt_bool_p(Fk))) andalso
                                                    (not al_truthy(xan_opt_kind_p(Fk))) andalso
                                                    (not al_truthy(xan_union_kind_p(Fk))) andalso
                                                    (not al_truthy(xan_tuple_kind_p(Fk))) andalso
                                                    (not (al_truthy(xan_utd_p(al_nth(0, Aks))) andalso
                                                        al_truthy(xan_t12_kind_has_inv_p(Fk, xan_ge_smap(Genv), xan_ge_dmap(Genv)))))),
                                                FieldGuarded = xan_field_type_guarded_p(Fty, Tps),
                                                Rk_1 = case (al_truthy(Checked) andalso (not al_truthy(InContract))) of
                                                    true -> Fk;
                                                    false -> xan_utd_kind(Fk)
                                                end,
                                                Ar_1 = xan_st_app(
                                                    St,
                                                    ("sget:" ++ al_str(Sn) ++ ":" ++ al_str(Fidx)),
                                                    [sget | al_cons(Sn, Fidx)],
                                                    [Sid],
                                                    Fk
                                                ),
                                                Gid = al_car(Ar_1),
                                                S1 = al_cdr(Ar_1),
                                                MayTrap = case xan_utd_p(al_nth(0, Aks)) of
                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                    _ ->
                                                        case al_truthy(FieldGuarded) of true -> (not al_truthy(IsRaw)); false -> nil end
                                                end,
                                                xan_let_ok(
                                                    (s1e(
                                                        case al_truthy(MayTrap) of
                                                            true -> xan_st_event(S1, al_cons(acc, (al_str(Sn) ++ ":" ++ al_str(Fidx))), [Sid]);
                                                            false -> al_cons(true, S1)
                                                        end
                                                    ))(),
                                                    begin
                                                        S1b = case (al_truthy(Checked) andalso (Fk =:= int) andalso (not al_truthy(InContract))) of
                                                            true -> xan_st_assume_range(s1e, Gid, IntLo, IntHi);
                                                            false -> s1e
                                                        end,
                                                        Sd = maps:get(Sid, al_at(S1b, 1), nil),
                                                        S2 = case ((al_at(Sd, 0) =:= app) andalso
                                                            al_pairp(al_at(Sd, 1)) andalso
                                                            (al_car(al_at(Sd, 1)) =:= smake) andalso
                                                            (al_cdr(al_at(Sd, 1)) =:= Sn)) of
                                                            true -> xan_t18_link_opt_smake(S1b, Gid, al_nth(Fidx, al_at(Sd, 2)), Fk);
                                                            false -> S1b
                                                        end,
                                                        xan_let_ok(
                                                            (asts(
                                                                xan_t12_accessor_sts(
                                                                    case al_truthy(xan_utd_p(al_nth(0, Aks))) of
                                                                        true -> nil;
                                                                        false -> Fty
                                                                    end,
                                                                    Gid,
                                                                    Rk_1,
                                                                    S2,
                                                                    Genv
                                                                )
                                                            ))(),
                                                            xan_vc_eval_struct_op(
                                                                Sinfo,
                                                                al_cdr(Brs),
                                                                Genv,
                                                                ExpK,
                                                                xan_rev_append(xan_vc_sts_to_brs(asts, Gid, Rk_1, nil), Acc)
                                                            )
                                                        )
                                                    end
                                                )
                                        end
                                end
                        end;
                        false -> case (Kind =:= with) of
                            true -> xan_vc_eval_struct_with(
                                Sinfo,
                                Brs,
                                Genv,
                                ExpK,
                                Acc,
                                Aids,
                                Aks,
                                St,
                                Sn,
                                Tps,
                                Fspecs,
                                IsRaw,
                                IntLo,
                                IntHi
                            );
                            false -> al_cons(nil, "Unknown struct op")
                        end
                    end
                end
            end
    end.

%% Symbolically evaluates one `S-with-f` updater branch for `xan-vc-eval-struct-op`, lowering it to `make-S` over the
%% projected fields so every accessor keeps working.
xan_vc_eval_struct_with(Sinfo, Brs, Genv, ExpK, Acc, Aids, Aks, St, Sn, Tps, Fspecs, IsRaw, IntLo, IntHi) ->
    case (not (xan_proper_list_len(Aids) =:= 2)) of
        true -> xan_err_cat("Struct updater expects 2 args for ", al_str(Sn));
        false ->
            Sk = xan_strip_utd(al_nth(0, Aks)),
            Sid = al_nth(0, Aids),
            Vid = al_nth(1, Aids),
            Vk = al_nth(1, Aks),
            Fidx = al_at(Sinfo, 3),
            Fty = al_at(Sinfo, 4),
            case (not ((is_list(Sk) andalso Sk =/= []) andalso
                (al_car(Sk) =:= struct) andalso
                (al_car(al_cdr(Sk)) =:= Sn))) of
                true -> xan_err_cat("Struct updater type mismatch for ", al_str(Sn));
                false ->
                    TpBind = xan_bind_tparams(Tps, al_cdr(al_cdr(Sk)), #{}),
                    Fk = xan_type_kind(Fty, xan_ge_smap(Genv), xan_ge_dmap(Genv), TpBind),
                    Fg = xan_field_type_guarded_p(Fty, Tps),
                    case ((Fk =:= nil orelse Fk =:= []) orelse (not al_truthy(xan_kind_guard_compat_p(Vk, Fk, true)))) of
                        true -> xan_err_cat("Struct updater value type mismatch for ", al_str(Sn));
                        false ->
                            xan_let_ok(
                                (a__ul(
                                    xan_t14_utd_inv_args(
                                        [Vk],
                                        [Vid],
                                        St,
                                        [Fk],
                                        xan_ge_smap(Genv),
                                        xan_ge_dmap(Genv),
                                        (al_str(Sn) ++ "-with")
                                    )
                                ))(cchk(
                                    case (xan_st_mode(St) =:= off) of
                                        true ->
                                            xan_vc_contract_guard_check(
                                                [al_nth(0, Aks), Vk],
                                                [Sk, Fk],
                                                [true, Fg],
                                                (string:lowercase(al_str(Sn)) ++ "-with-" ++ al_str(al_car(al_nth(Fidx, Fspecs))))
                                            );
                                        false -> [true]
                                    end
                                ), se(
                                    case (al_truthy(xan_utd_p(al_nth(0, Aks))) orelse al_truthy(xan_utd_p(Vk))) of
                                        true -> xan_st_event(St, al_cons(with, (al_str(Sn) ++ ":" ++ al_str(Fidx))), [Sid, Vid]);
                                        false -> al_cons(true, St)
                                    end
                                ), brng(
                                    xan_vc_guard_int_args(
                                        [Vid],
                                        [Vk],
                                        [Fk],
                                        [Fg],
                                        IntLo,
                                        IntHi,
                                        se,
                                        (al_str(Sn) ++ "-with i64" ++ case al_truthy(IsRaw) of
                                            true -> " raw64";
                                            false -> " fix61"
                                        end)
                                    )
                                ), finv(
                                    xan_t12_prove_field_invs(
                                        [al_nth(Fidx, Fspecs)],
                                        [Vid],
                                        [Vk],
                                        brng,
                                        Genv,
                                        (string:lowercase(al_str(Sn)) ++ "-with-" ++ al_str(al_car(al_nth(Fidx, Fspecs))))
                                    )
                                ), fr(xan_vc_build_updated_fields(Sn, Fspecs, TpBind, Sid, Fidx, Vid, 0, finv, Genv, nil))),
                                begin
                                    Fids = al_car(fr),
                                    S1 = al_cdr(fr),
                                    Rk2 = case al_truthy(xan_utd_p(al_nth(0, Aks))) of
                                        true -> xan_utd_kind(Sk);
                                        false -> Sk
                                    end,
                                    Ar = xan_st_app(S1, ("smake:" ++ al_str(Sn)), al_cons(smake, Sn), Fids, Sk),
                                    xan_vc_eval_struct_op(
                                        Sinfo,
                                        al_cdr(Brs),
                                        Genv,
                                        ExpK,
                                        al_cons(al_vec([al_car(Ar), Rk2, al_cdr(Ar)]), Acc)
                                    )
                                end
                            )
                    end
            end
    end.

%% Build the field-ID vector for S-with-f(s, v) by projecting unchanged fields via sget and substituting v at fidx.
xan_vc_build_updated_fields(Sn, Fspecs, TpBind, Sid, Fidx, Vid, Cur, St, Genv, Acc) ->
    case (Fspecs =:= nil orelse Fspecs =:= []) of
        true -> [true | al_cons(lists:reverse(Acc), St)];
        false -> case (Cur =:= Fidx) of
            true -> xan_vc_build_updated_fields(
                Sn,
                al_cdr(Fspecs),
                TpBind,
                Sid,
                Fidx,
                Vid,
                al_wrap((Cur + 1)),
                St,
                Genv,
                al_cons(Vid, Acc)
            );
            false -> Fk = xan_type_kind(al_cdr(al_car(Fspecs)), xan_ge_smap(Genv), xan_ge_dmap(Genv), TpBind),
            case (Fk =:= nil orelse Fk =:= []) of
                true -> al_cons(nil, "Could not resolve struct field type");
                false ->
                    Ar = xan_st_app(St, ("sget:" ++ al_str(Sn) ++ ":" ++ al_str(Cur)), [sget | al_cons(Sn, Cur)], [Sid], Fk),
                    xan_vc_build_updated_fields(
                        Sn,
                        al_cdr(Fspecs),
                        TpBind,
                        Sid,
                        Fidx,
                        Vid,
                        al_wrap((Cur + 1)),
                        al_cdr(Ar),
                        Genv,
                        al_cons(al_car(Ar), Acc)
                    )
            end
        end
    end.

%% Instantiate a monomorphic or polymorphic function signature against call-site argument and expected return kinds.
xan_vc_inst_fn_sig(Sig, Aks, ExpK, Smap, Dmap, Fname) ->
    FnTps = al_at(Sig, 8),
    case (FnTps =:= nil orelse FnTps =:= []) of
        true -> al_cons(true, al_vec([al_at(Sig, 1), al_at(Sig, 2), nil]));
        false ->
            Ptypes = al_at(Sig, 9),
            RetTy = al_at(Sig, 10),
            TpSet = xan_mod_bind_syms(FnTps, #{}),
            Ur0 = xan_unify_list(Ptypes, Aks, TpSet, #{}),
            case al_null(al_car(Ur0)) of
                true -> xan_err_cat("Type mismatch in polymorphic call to ", al_str(Fname));
                false ->
                    Ur1 = case (not (ExpK =:= nil orelse ExpK =:= [])) of
                        true -> xan_unify_one(RetTy, ExpK, TpSet, al_cdr(Ur0));
                        false -> Ur0
                    end,
                    case al_null(al_car(Ur1)) of
                        true -> xan_err_cat("Return type mismatch in polymorphic call to ", al_str(Fname));
                        false ->
                            Tr = xan_resolve_tp_args(FnTps, xan_t12_bind_length_tps(Ptypes, RetTy, FnTps, al_cdr(Ur1)), nil),
                            case al_null(al_car(Tr)) of
                                true -> xan_err_cat("Cannot infer type parameters in call to ", al_str(Fname));
                                false -> case al_truthy(xan_t12_kinds_have_ref_p(al_cdr(Tr))) of
                                    true -> xan_err_cat("Cannot instantiate polymorphic function with refined type argument: ", al_str(Fname));
                                    false -> TpBind = xan_bind_tparams(FnTps, al_cdr(Tr), #{}),
                                    Pkr = xan_typed_param_kinds_in(Ptypes, Smap, Dmap, TpBind, nil),
                                    Rk = xan_type_kind(RetTy, Smap, Dmap, TpBind),
                                    case (al_null(al_car(Pkr)) orelse (Rk =:= nil orelse Rk =:= [])) of
                                        true -> xan_err_cat("Could not instantiate polymorphic signature of ", al_str(Fname));
                                        false -> al_cons(true, al_vec([al_cdr(Pkr), Rk, TpBind]))
                                    end
                                end
                            end
                    end
            end
    end.

%% Contracts never run, so a call inside a requires/ensures/decreases/law predicate must not lean on its parameter guards:
%% an unvalidated argument for a runtime-guarded (non-bool, non-any) parameter fails closed instead of being assumed.
xan_vc_contract_guard_check(Aks, Pkinds, Gs, Fname) ->
    case ((Aks =:= nil orelse Aks =:= []) orelse
        (Pkinds =:= nil orelse Pkinds =:= []) orelse
        (Gs =:= nil orelse Gs =:= [])) of
        true -> [true];
        false -> case (al_truthy(al_car(Gs)) andalso
            al_truthy(xan_utd_p(al_car(Aks))) andalso
            (not (al_car(Pkinds) =:= any)) andalso
            (not al_truthy(xan_bool_or_opt_bool_p(al_car(Pkinds))))) of
            true -> al_cons(nil, ("Contract calls " ++ al_str(Fname) ++ " with an unvalidated argument for a runtime-guarded parameter; " ++ "contracts never run that guard, so the call is unmodeled (validate the value first)"));
            false -> xan_vc_contract_guard_check(al_cdr(Aks), al_cdr(Pkinds), al_cdr(Gs), Fname)
        end
    end.

%% User Function Call Evaluator (Preconditions, Termination, IH / Non-Rec Inlining)
xan_vc_eval_fn_call(Fname, Brs, Genv, ExpK, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            Aids = al_at(B, 0),
            Aks = al_at(B, 1),
            St0 = al_at(B, 2),
            Sig = maps:get(Fname, xan_ge_tsigs(Genv), nil),
            Pnames = al_at(Sig, 0),
            FormalRetK = al_at(Sig, 2),
            Reqs = al_at(Sig, 3),
            Ens = al_at(Sig, 4),
            Decs = al_at(Sig, 5),
            IsRec = al_at(Sig, 6),
            xan_let_ok(
                (inst(xan_vc_inst_fn_sig(Sig, Aks, ExpK, xan_ge_smap(Genv), xan_ge_dmap(Genv), Fname)))(),
                begin
                    Pkinds = al_at(inst, 0),
                    RawRetK = al_at(inst, 1),
                    RetK = xan_unwrap_single_val(RawRetK),
                    InstTpBind = al_at(inst, 2),
                    GCall = case maps:is_key(Fname, xan_ge_fnmap(Genv)) of
                        true ->
                            Dc = maps:get(Fname, xan_ge_fnmap(Genv), nil),
                            Otctx = xan_ge_tctx(Genv),
                            Ntctx = al_vec([
                                al_at(Otctx, 0),
                                al_at(Otctx, 1),
                                InstTpBind,
                                xan_mod_bind_syms(al_at(Dc, 10), #{}),
                                xan_mod_bind_syms(al_at(Dc, 11), #{})
                            ]),
                            xan_ge_with_inline(Genv, xan_ge_idepth(Genv), Ntctx);
                        false -> xan_ge_with_scope(Genv, xan_ge_idepth(Genv), InstTpBind)
                    end,
                    Gs = xan_sig_param_guards(Sig),
                    RetGuarded = ((not al_truthy(xan_sig_ret_bare_tparam_p(Sig))) andalso
                        (not al_truthy(xan_values_kind_p(FormalRetK)))),
                    ResK = xan_unwrap_single_val(xan_mark_poly_ret_kind(al_at(Sig, 10), RawRetK, al_at(Sig, 8))),
                    InContract = (xan_st_mode(St0) =:= off),
                    BoolNtId = case maps:is_key(Fname, xan_ge_fnmap(Genv)) of
                        true ->
                            xan_vc_bool_nt_id_body_p(al_at(maps:get(Fname, xan_ge_fnmap(Genv), nil), 9));
                        false -> nil
                    end,
                    OutK = case ((al_truthy(InContract) andalso (not al_truthy(xan_values_kind_p(ResK)))) orelse
                        (al_truthy(BoolNtId) andalso (not al_truthy(xan_values_kind_p(ResK))))) of
                        true -> xan_utd_kind(ResK);
                        false -> ResK
                    end,
                    xan_let_ok(
                        (c_ar(xan_t18_check_container_args(Aids, Aks, Pkinds, St0, GCall, Fname, nil)))(),
                        begin
                            St0_1 = al_car('c-ar'),
                            Aks_1 = al_cdr('c-ar'),
                            xan_let_ok(
                                (tchk(xan_vc_check_arg_kinds(Aks_1, Pkinds, Fname)))(a__ul(
                                    xan_t14_utd_inv_args(
                                        Aks_1,
                                        Aids,
                                        St0_1,
                                        Pkinds,
                                        xan_ge_smap(Genv),
                                        xan_ge_dmap(Genv),
                                        ("call to " ++ al_str(Fname))
                                    )
                                ), cchk(
                                    case al_truthy(InContract) of
                                        true -> xan_vc_contract_guard_check(Aks_1, Pkinds, xan_sig_param_guarded_p(Sig), Fname);
                                        false -> [true]
                                    end
                                ), st_a0(
                                    xan_vc_guard_int_args(
                                        Aids,
                                        Aks_1,
                                        Pkinds,
                                        Gs,
                                        xan_fx_min(),
                                        xan_fx_max(),
                                        St0_1,
                                        ("call to " ++ al_str(Fname) ++ " i64 arg fix61")
                                    )
                                ), st_a(
                                    case (InstTpBind =:= nil orelse InstTpBind =:= []) of
                                        true -> al_cons(true, 'st-a0');
                                        false -> xan_t12_prove_symset_args(Aids, Aks_1, Pkinds, 'st-a0', GCall, Fname)
                                    end
                                )),
                                begin
                                    Cenv = xan_vc_bind_call_env(Pnames, Aids, Aks_1, Pkinds, Gs, #{}),
                                    xan_let_ok(
                                        (st1r(
                                            xan_vc_prove_preds_on_st(
                                                Reqs,
                                                Cenv,
                                                xan_st_ev_off('st-a'),
                                                GCall,
                                                ("requires of " ++ al_str(Fname))
                                            )
                                        ))(),
                                        begin
                                            St1 = xan_st_ev_restore(st1r, 'st-a'),
                                            case (Fname =:= xan_ge_cur_fn(Genv)) of
                                                true -> xan_let_ok(
                                                    (s3r(
                                                        case (not al_null(xan_ge_cur_decs(Genv))) of
                                                            true ->
                                                                xan_let_ok(
                                                                    (mr(xan_vc_eval_measures(Decs, Cenv, xan_st_ev_off(St1), GCall, nil)))(),
                                                                    begin
                                                                        ArgDecs = al_car(mr),
                                                                        S2 = al_cdr(mr),
                                                                        xan_let_ok(
                                                                            (nn1(xan_vc_prove_all_nonneg(xan_ge_cur_decs(Genv), S2, "decreases current")))(nn2(xan_vc_prove_all_nonneg(ArgDecs, nn1, "decreases recursive"))),
                                                                            xan_vc_prove_lex_dec(xan_ge_cur_decs(Genv), ArgDecs, nn2)
                                                                        )
                                                                    end
                                                                );
                                                            false -> xan_vc_prove_adt_dec(xan_ge_cur_adts(Genv), Aids, St1)
                                                        end
                                                    ))(),
                                                    begin
                                                        S3 = xan_st_ev_restore(s3r, St1),
                                                        Ar = xan_st_app(S3, ("fn:" ++ al_str(Fname)), al_cons(fn, Fname), Aids, RetK),
                                                        Rid = al_car(Ar),
                                                        xan_let_ok(
                                                            (s4e(xan_st_event(al_cdr(Ar), al_cons(call, al_str(Fname)), Aids)))(),
                                                            begin
                                                                S4 = case al_truthy(InContract) of
                                                                    true -> s4e;
                                                                    false -> case (xan_unwrap_single_val(FormalRetK) =:= int) of
                                                                        true -> xan_st_assume_range(s4e, Rid, xan_fx_min(), xan_fx_max());
                                                                        false -> case (al_truthy(RetGuarded) andalso al_truthy(xan_tuple_kind_p(ResK))) of
                                                                            true -> xan_st_assume_tuple_len(s4e, Rid, ResK);
                                                                            false -> s4e
                                                                        end
                                                                    end
                                                                end,
                                                                IhEnv = al_put(Cenv, result, al_cons(Rid, ResK)),
                                                                xan_let_ok(
                                                                    (ihr(
                                                                        xan_vc_assume_preds(
                                                                            case al_truthy(InContract) of
                                                                                true -> nil;
                                                                                false -> Ens
                                                                            end,
                                                                            IhEnv,
                                                                            [xan_st_ev_off(S4)],
                                                                            GCall
                                                                        )
                                                                    ))(),
                                                                    xan_vc_eval_fn_call(
                                                                        Fname,
                                                                        al_cdr(Brs),
                                                                        Genv,
                                                                        ExpK,
                                                                        xan_rev_append(xan_vc_sts_to_brs(xan_st_ev_restore_list(ihr, S4, nil), Rid, OutK, nil), Acc)
                                                                    )
                                                                )
                                                            end
                                                        )
                                                    end
                                                );
                                                false -> case ((not al_truthy(IsRec)) andalso
                                                    (xan_ge_idepth(Genv) < 4) andalso
                                                    maps:is_key(Fname, xan_ge_fnmap(Genv))) of
                                                    true -> D = maps:get(Fname, xan_ge_fnmap(Genv), nil),
                                                    GenvIn = xan_ge_with_inline(GCall, al_wrap((xan_ge_idepth(Genv) + 1)), xan_ge_tctx(GCall)),
                                                    xan_let_ok(
                                                        (ir(xan_vc_eval_progn(al_at(D, 9), Cenv, St1, GenvIn, RetK)))(gr(xan_vc_guard_ret_brs(ir, RetK, RetGuarded, nil))),
                                                        xan_vc_eval_fn_call(Fname, al_cdr(Brs), Genv, ExpK, xan_rev_append(gr, Acc))
                                                    );
                                                    false -> Ar_1 = xan_st_app(St1, ("fn:" ++ al_str(Fname)), al_cons(fn, Fname), Aids, RetK),
                                                    Rid_1 = al_car(Ar_1),
                                                    xan_let_ok(
                                                        (s2e(xan_st_event(al_cdr(Ar_1), al_cons(call, al_str(Fname)), Aids)))(),
                                                        begin
                                                            S2_1 = case al_truthy(InContract) of
                                                                true -> s2e;
                                                                false -> case (xan_unwrap_single_val(FormalRetK) =:= int) of
                                                                    true -> xan_st_assume_range(s2e, Rid_1, xan_fx_min(), xan_fx_max());
                                                                    false -> case (al_truthy(RetGuarded) andalso al_truthy(xan_tuple_kind_p(ResK))) of
                                                                        true -> xan_st_assume_tuple_len(s2e, Rid_1, ResK);
                                                                        false -> s2e
                                                                    end
                                                                end
                                                            end,
                                                            EEnv = al_put(Cenv, result, al_cons(Rid_1, ResK)),
                                                            xan_let_ok(
                                                                (er(
                                                                    xan_vc_assume_preds(
                                                                        case al_truthy(InContract) of
                                                                            true -> nil;
                                                                            false -> Ens
                                                                        end,
                                                                        EEnv,
                                                                        [xan_st_ev_off(S2_1)],
                                                                        GCall
                                                                    )
                                                                ))(),
                                                                xan_vc_eval_fn_call(
                                                                    Fname,
                                                                    al_cdr(Brs),
                                                                    Genv,
                                                                    ExpK,
                                                                    xan_rev_append(xan_vc_sts_to_brs(xan_st_ev_restore_list(er, S2_1, nil), Rid_1, OutK, nil), Acc)
                                                                )
                                                            )
                                                        end
                                                    )
                                                end
                                            end
                                        end
                                    )
                                end
                            )
                        end
                    )
                end
            )
    end.

%% Allocate fresh symbolic variables for a function's or lambda's parameters with per-param runtime-guard flags;
%% unguarded (bare lambda) and bool/(? bool) parameters are bound as unvalidated (utd) without fix61/tuple assumptions.
xan_vc_alloc_params_g(Pnames, Pkinds, Pguards, Idx, St, Env, Pids, AdtPs, BoundI64P) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> al_vec([St, Env, lists:reverse(Pids), lists:reverse(AdtPs)]);
        false ->
            Pn = al_car(Pnames),
            Pk = al_car(Pkinds),
            Pg = case (is_list(Pguards) andalso Pguards =/= []) of
                true -> al_car(Pguards);
                false -> true
            end,
            NextPgs = case (is_list(Pguards) andalso Pguards =/= []) of
                true -> al_cdr(Pguards);
                false -> nil
            end,
            Ar = xan_st_alloc_fresh(St, al_vec([var, al_str(Pn), xan_t12_term_kind_view(xan_strip_utd(Pk))])),
            Vid = al_car(Ar),
            S1 = case (al_truthy(Pg) andalso al_truthy(BoundI64P) andalso (Pk =:= int)) of
                true -> xan_st_assume_range(al_cdr(Ar), Vid, xan_fx_min(), xan_fx_max());
                false -> case (al_truthy(Pg) andalso al_truthy(xan_tuple_kind_p(Pk))) of
                    true -> xan_st_assume_tuple_len(al_cdr(Ar), Vid, Pk);
                    false -> al_cdr(Ar)
                end
            end,
            Bk = case (not al_truthy(Pg)) of
                true -> xan_utd_kind(Pk);
                false -> case (al_truthy(xan_bool_or_opt_bool_p(Pk)) orelse al_truthy(xan_kind_has_any_p(Pk))) of
                    true -> xan_utd_kind(Pk);
                    false -> Pk
                end
            end,
            Nadt = case (al_truthy(Pg) andalso (is_list(Pk) andalso Pk =/= []) andalso (al_car(Pk) =:= data)) of
                true -> al_cons(al_cons(Idx, Vid), AdtPs);
                false -> AdtPs
            end,
            xan_vc_alloc_params_g(
                al_cdr(Pnames),
                al_cdr(Pkinds),
                NextPgs,
                al_wrap((Idx + 1)),
                S1,
                al_put(Env, Pn, al_cons(Vid, Bk)),
                al_cons(Vid, Pids),
                Nadt,
                BoundI64P
            )
    end.

%% Allocate fresh symbolic variables for a function's parameters, assuming fix61 bounds on i64 and exact vlen on tuples;
%% `bool` and `(? bool)` parameters are never canonicalized at entry, so they are bound as unvalidated (V-04/H2).
xan_vc_alloc_params(Pnames, Pkinds, Idx, St, Env, Pids, AdtPs, BoundI64P) ->
    xan_vc_alloc_params_g(Pnames, Pkinds, nil, Idx, St, Env, Pids, AdtPs, BoundI64P).

%% Discharge return compatibility and fix61 bounds across all slots of a multi-value (values T1 ... TN) return.
%% Only guarded lambda `-> (values ...)` may promote `(utd . int)` via its runtime slot guard (a logged or justified 'fix
%% trap event; any other checked slot's guard on an unvalidated value is a trap event too); unguarded
%% `def -> (values ...)` rejects unvalidated slots.
xan_vc_check_values_ret_ranges(Aids, Aks, Rks, GuardedRetP, St, Nm) ->
    case ((Aids =:= nil orelse Aids =:= []) andalso (Rks =:= nil orelse Rks =:= [])) of
        true -> al_cons(true, St);
        false -> case ((Aids =:= nil orelse Aids =:= []) orelse (Rks =:= nil orelse Rks =:= [])) of
            true -> al_cons(nil, ("Return values arity mismatch in " ++ Nm));
            false -> Aid = al_car(Aids),
            Ak = al_car(Aks),
            Rk = al_car(Rks),
            case (not al_truthy(xan_kind_guard_compat_p(Ak, Rk, nil))) of
                true -> al_cons(nil, ("Return values slot type mismatch in " ++ Nm ++ ": expected " ++ al_str(Rk) ++ ", got " ++ al_str(Ak)));
                false -> case (al_truthy(xan_kind_opt_or_union_has_int_p(Rk)) andalso al_truthy(xan_utd_p(Ak))) of
                    true -> al_cons(nil, ("Unvalidated value cannot be returned as " ++ al_str(Rk) ++ " in " ++ Nm));
                    false -> case ((GuardedRetP =:= nil orelse GuardedRetP =:= []) andalso al_truthy(xan_utd_p(Ak))) of
                        true -> al_cons(nil, ("Unvalidated value cannot be returned in unguarded (values ...) slot in " ++ Nm));
                        false -> xan_let_ok(
                            (s1(
                                case (al_truthy(GuardedRetP) andalso (Rk =:= int) andalso al_truthy(xan_utd_p(Ak))) of
                                    true -> xan_let_ok(
                                        (se(xan_st_event(St, fix, [Aid])))(),
                                        al_cons(true, xan_st_assume_range(se, Aid, xan_fx_min(), xan_fx_max()))
                                    );
                                    false -> case (al_truthy(GuardedRetP) andalso
                                        al_truthy(xan_utd_p(Ak)) andalso
                                        (not (Rk =:= any)) andalso
                                        (not al_truthy(xan_bool_or_opt_bool_p(Rk)))) of
                                        true -> xan_st_event(St, xan_ev_guard_kind(Rk), [Aid]);
                                        false -> case ((Ak =:= int) andalso ((Rk =:= int) orelse al_truthy(xan_kind_opt_or_union_has_int_p(Rk)))) of
                                            true -> xan_vc_prove_range(St, Aid, xan_fx_min(), xan_fx_max(), ("return values i64 fix61 in " ++ Nm));
                                            false -> al_cons(true, St)
                                        end
                                    end
                                end
                            ))(),
                            xan_vc_check_values_ret_ranges(al_cdr(Aids), al_cdr(Aks), al_cdr(Rks), GuardedRetP, s1, Nm)
                        )
                    end
                end
            end
        end
    end.

%% Check return type, fix61 return bounds and ensures on every exit branch; rejects ensures on multi-value returns.
xan_vc_check_ensures_on_brs(Brs, RetK, Ens, BaseEnv, Genv, Nm, AllowBoolId, VcAcc, CertAcc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> [true | al_cons(VcAcc, CertAcc)];
        false ->
            B = al_car(Brs),
            Rid = al_at(B, 0),
            Rk = al_at(B, 1),
            St = al_at(B, 2),
            EffRet = xan_unwrap_single_val(RetK),
            GuardedRetP = (not al_truthy(xan_values_kind_p(RetK))),
            xan_let_ok(
                (c_rr(xan_t18_check_container_ret(Rid, Rk, RetK, St, Genv, al_str(Nm))))(st_r(
                    xan_vc_check_ret_value_ex(
                        Rid,
                        al_cdr('c-rr'),
                        RetK,
                        GuardedRetP,
                        AllowBoolId,
                        al_car('c-rr'),
                        al_str(Nm)
                    )
                )),
                case (Ens =:= nil orelse Ens =:= []) of
                    true -> xan_vc_check_ensures_on_brs(
                        al_cdr(Brs),
                        RetK,
                        Ens,
                        BaseEnv,
                        Genv,
                        Nm,
                        AllowBoolId,
                        al_wrap((VcAcc + al_at('st-r', 6))),
                        al_wrap((CertAcc + al_at('st-r', 7)))
                    );
                    false -> case al_truthy(xan_multi_values_kind_p(EffRet)) of
                        true -> al_cons(nil, ("Verification error in " ++ al_str(Nm) ++ ": ensures is not supported on multi-value (values ...) return"));
                        false -> ResEnvK = case (al_truthy(xan_opt_kind_p(EffRet)) andalso
                            ((Rk =:= null) orelse al_truthy(xan_nonnull_validated_kind_p(Rk)))) of
                            true -> Rk;
                            false -> case (al_truthy(xan_union_kind_p(EffRet)) andalso (not al_truthy(xan_utd_p(Rk)))) of
                                true -> Rk;
                                false -> EffRet
                            end
                        end,
                        Eenv = al_put(BaseEnv, result, al_cons(Rid, ResEnvK)),
                        xan_let_ok(
                            (sf(xan_vc_prove_preds_on_st(Ens, Eenv, xan_st_ev_off('st-r'), Genv, ("ensures in " ++ al_str(Nm)))))(),
                            xan_vc_check_ensures_on_brs(
                                al_cdr(Brs),
                                RetK,
                                Ens,
                                BaseEnv,
                                Genv,
                                Nm,
                                AllowBoolId,
                                al_wrap((VcAcc + al_at(sf, 6))),
                                al_wrap((CertAcc + al_at(sf, 7)))
                            )
                        )
                    end
                end
            )
    end.

%% Progressively assume requires predicates across (env . state) pairs while narrowing non-null (? T) vars.
xan_vc_assume_preds_ests(Preds, Ests, Genv) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> al_cons(true, Ests);
        false ->
            xan_let_ok(
                (r(xan_vc_cond_map_ests(al_car(Preds), Ests, Genv, nil, nil)))(),
                xan_vc_assume_preds_ests(al_cdr(Preds), al_car(r), Genv)
            )
    end.

%% Evaluate a function's own `requires` clauses as a contract (mode 'off: no guard is assumed and no trap event is
%% logged, since compiled code never runs them), then reset every resulting (env . state) pair to an empty trap-event log
%% in normal mode, so the body (or each --equiv-orig pass) starts from the facts alone and never from a requires event.
xan_vc_assume_requires_ests(Reqs, Env0, St, Genv) ->
    xan_let_ok(
        (ests(xan_vc_assume_preds_ests(Reqs, [al_cons(Env0, xan_st_ev_off(St))], Genv)))(),
        al_cons(true, xan_st_ev_reset_ests(ests, nil))
    ).

%% Verify a single typed defun -> (cons t (vec has-spec vc-cnt cert-cnt)) | (cons nil err)
xan_vc_verify_typed_defun(D, Sig, Smap, Dmap, Vmap, Fnmap, Tsigs, Cg, Sopmap, Tmap, NormAmap) ->
    Nm = al_at(D, 0),
    Pnames = al_at(Sig, 0),
    Pkinds = al_at(Sig, 1),
    RetK = al_at(Sig, 2),
    Reqs = al_at(Sig, 3),
    Ens = al_at(Sig, 4),
    Decs = al_at(Sig, 5),
    IsRec = al_at(Sig, 6),
    InMut = al_at(Sig, 7),
    FnTps = al_at(D, 10),
    FnEps = al_at(D, 11),
    Bnd = xan_mod_bind_syms(Pnames, #{}),
    Ebnd = al_put(Bnd, result, true),
    CCalls = xan_collect_calls_list(
        Reqs,
        Fnmap,
        Bnd,
        xan_collect_calls_list(Ens, Fnmap, Ebnd, xan_collect_calls_list(Decs, Fnmap, Bnd, nil))
    ),
    case (al_truthy(IsRec) andalso al_truthy(InMut)) of
        true -> al_cons(nil, ("Verification error in " ++ al_str(Nm) ++ ": mutually recursive typed function is not supported"));
        false -> case (al_truthy(IsRec) andalso
            (Decs =:= nil orelse Decs =:= []) andalso
            (not al_truthy(xan_has_adt_kind_p(Pkinds)))) of
            true -> al_cons(nil, ("Verification error in " ++ al_str(Nm) ++ ": recursive typed function requires (decreases ...) or ADT structural param"));
            false -> case al_truthy(member(Nm, CCalls)) of
                true -> al_cons(nil, ("Verification error in " ++ al_str(Nm) ++ ": function cannot call itself (or mutual cycle) inside requires/ensures/decreases"));
                false -> St0 = xan_st_init(),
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
                G0 = al_vec([Smap, Dmap, Vmap, Fnmap, Tsigs, Cg, Nm, Pids, nil, AdtPs, 0, Sopmap, Tctx]),
                xan_let_ok(
                    (req_ests(xan_vc_assume_requires_ests(Reqs, Env0, St1, GCt)))(),
                    case ('req-ests' =:= nil orelse 'req-ests' =:= []) of
                        true -> al_cons(nil, ("Verification error in " ++ al_str(Nm) ++ ": requires precondition is unsatisfiable (vacuous contract rejected)"));
                        false -> xan_vc_verify_defun_on_req_sts(D, Sig, 'req-ests', G0, GCt, Decs, Ens, RetK, 0, 0)
                    end
                )
            end
        end
    end.

%% Return true if any parameter kind in a list is an ADT ('data) eligible for structural recursion.
xan_has_adt_kind_p(Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ks)) andalso (al_car(al_car(Ks)) =:= data)) of
            true -> true;
            false -> xan_has_adt_kind_p(al_cdr(Ks))
        end
    end.

%% Evaluate entry decreases measures, symbolically run a defun body, and prove ensures over each requires branch.
xan_vc_verify_defun_on_req_sts(D, Sig, ReqEsts, G0, GCt, Decs, Ens, RetK, VcAcc, CertAcc) ->
    case (ReqEsts =:= nil orelse ReqEsts =:= []) of
        true ->
            al_cons(true, al_vec([
    ((not al_null(al_at(Sig, 3))) orelse
        (not (Ens =:= nil orelse Ens =:= [])) orelse
        (not (Decs =:= nil orelse Decs =:= []))),
    VcAcc,
    CertAcc
]));
        false ->
            Nm = al_at(D, 0),
            Es = al_car(ReqEsts),
            Env0 = al_car(Es),
            St = al_cdr(Es),
            xan_let_ok(
                (mr(
                    case (not (Decs =:= nil orelse Decs =:= [])) of
                        true -> xan_vc_eval_measures(Decs, Env0, xan_st_ev_off(St), GCt, nil);
                        false -> [true | al_cons(nil, St)]
                    end
                ))(st_m0(
                    case (Decs =:= nil orelse Decs =:= []) of
                        true -> al_cons(true, al_cdr(mr));
                        false -> xan_vc_prove_entry_measures(Decs, Env0, al_cdr(mr), GCt, Nm)
                    end
                ), st_m(al_cons(true, xan_st_ev_restore('st-m0', St)))),
                begin
                    CurDecs = al_car(mr),
                    G1 = al_vec([
                        al_at(G0, 0),
                        al_at(G0, 1),
                        al_at(G0, 2),
                        al_at(G0, 3),
                        al_at(G0, 4),
                        al_at(G0, 5),
                        al_at(G0, 6),
                        al_at(G0, 7),
                        CurDecs,
                        al_at(G0, 9),
                        0,
                        al_at(G0, 11),
                        al_at(G0, 12)
                    ]),
                    xan_let_ok(
                        (br(xan_vc_eval_progn(al_at(D, 9), Env0, 'st-m', G1, RetK)))(er(
                            xan_vc_check_ensures_on_brs(
                                br,
                                RetK,
                                Ens,
                                Env0,
                                GCt,
                                Nm,
                                xan_vc_bool_nt_id_body_p(al_at(D, 9)),
                                0,
                                0
                            )
                        )),
                        xan_vc_verify_defun_on_req_sts(
                            D,
                            Sig,
                            al_cdr(ReqEsts),
                            G0,
                            GCt,
                            Decs,
                            Ens,
                            RetK,
                            al_wrap((VcAcc + al_car(er))),
                            al_wrap((CertAcc + al_cdr(er)))
                        )
                    )
                end
            )
    end.

%% Safety check for untyped pure functions (strict fail-closed whitelist: rejects trapping ops,
%% unproved arithmetic/vec/fx ops, bare nullary ADTs, non-values bind, non-exhaustive match,
%% recursion, and calls to typed/contracted functions)
%% Remove shadowed variable names from the untyped safety checker's constant-vector environment.
xan_del_syms(Syms, Env) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Env;
        false -> xan_del_syms(al_cdr(Syms), maps:remove(al_car(Syms), Env))
    end.

%% Recognize a constant (f64 <number>) literal form in the untyped safety checker.
xan_untyped_f64_lit_p(E) ->
    case (is_list(E) andalso E =/= []) of
        true ->
            case al_truthy(xan_proper_list_p(E)) of
                true ->
                    ((al_car(E) =:= f64) andalso
                        (xan_proper_list_len(al_cdr(E)) =:= 1) andalso
                        is_number(al_car(al_cdr(E))));
                false -> nil
            end;
        false -> nil
    end.

%% Verify a compile-time constant vector element satisfies its typed-vector domain in untyped code.
xan_untyped_elem_const_ok_p(Vt, E) ->
    case (Vt =:= u8vec) of
        true -> (is_number(E) andalso (E >= 0) andalso (E =< 255));
        false -> case (Vt =:= i32vec) of
            true -> (is_number(E) andalso (E >= xan_i32_min()) andalso (E =< xan_i32_max()));
            false -> case (Vt =:= i64vec) of
                true -> (is_number(E) andalso (E >= xan_i64_raw_min()) andalso (E =< xan_i64_raw_max()));
                false -> case ((Vt =:= f32vec) orelse (Vt =:= f64vec)) of
                    true -> case is_number(E) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xan_untyped_f64_lit_p(E)
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Verify every constant element in a literal list fits its target typed-vector domain.
xan_untyped_elem_list_ok_p(Vt, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(xan_untyped_elem_const_ok_p(Vt, al_car(Xs))) of
            true -> xan_untyped_elem_list_ok_p(Vt, al_cdr(Xs));
            false -> nil
        end
    end.

%% Return true if a literal is an integer within signed 61-bit fixnum bounds.
xan_untyped_is_fx_lit(X) ->
    (is_number(X) andalso (X >= xan_fx_min()) andalso (X =< xan_fx_max())).

%% Check that every argument in a list is a provably safe integer-constant expression.
xan_untyped_int_const_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(xan_untyped_int_const_expr_p(al_car(Xs))) of
            true -> xan_untyped_int_const_list_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Check that an untyped arithmetic expression consists solely of integer constants with non-zero divisors.
xan_untyped_int_const_expr_p(E) ->
    case is_number(E) of
        true -> true;
        false -> case ((is_list(E) andalso E =/= []) andalso
            al_truthy(xan_proper_list_p(E)) andalso
            is_atom(al_car(E))) of
            true -> Hd = al_car(E),
            Args = al_cdr(E),
            Alen = xan_proper_list_len(al_cdr(E)),
            case (((Hd =:= '+') orelse (Hd =:= '*')) andalso (Alen >= 2)) of
                true -> xan_untyped_int_const_list_p(Args);
                false -> case ((Hd =:= '-') andalso ((Alen =:= 1) orelse (Alen =:= 2))) of
                    true -> xan_untyped_int_const_list_p(Args);
                    false -> case (((Hd =:= '/') orelse (Hd =:= mod)) andalso
                        (Alen =:= 2) andalso
                        is_number(al_nth(1, Args)) andalso
                        (not (al_nth(1, Args) == 0))) of
                        true -> xan_untyped_int_const_expr_p(al_nth(0, Args));
                        false -> nil
                    end
                end
            end;
            false -> nil
        end
    end.

%% Verify that a fixnum operation in untyped code operates on constant fixnums with no overflow or div-by-zero.
xan_untyped_fx_const_ok_p(Op, Args) ->
    case (not (xan_proper_list_len(Args) =:= 2)) of
        true -> nil;
        false ->
            A = al_nth(0, Args),
            B = al_nth(1, Args),
            case (not (al_truthy(xan_untyped_is_fx_lit(A)) andalso al_truthy(xan_untyped_is_fx_lit(B)))) of
                true -> nil;
                false -> case (Op =:= 'fx+') of
                    true -> xan_untyped_is_fx_lit((A + B));
                    false -> case (Op =:= 'fx-') of
                        true -> xan_untyped_is_fx_lit((A - B));
                        false -> case (Op =:= 'fx*') of
                            true -> xan_untyped_is_fx_lit((A * B));
                            false -> case (Op =:= 'fx/') of
                                true -> case (not (B == 0)) of true -> xan_untyped_is_fx_lit(al_div(A, B)); false -> nil end;
                                false -> case (Op =:= fxmod) of
                                    true -> case (not (B == 0)) of true -> xan_untyped_is_fx_lit(al_mod(A, B)); false -> nil end;
                                    false -> case ((Op =:= 'fx<') orelse
                                        (Op =:= 'fx<=') orelse
                                        (Op =:= 'fx>') orelse
                                        (Op =:= 'fx>=') orelse
                                        (Op =:= 'fx=') orelse
                                        (Op =:= fxand) orelse
                                        (Op =:= fxor) orelse
                                        (Op =:= fxxor)) of
                                        true -> true;
                                        false -> case (Op =:= fxshl) of
                                            true -> case (B >= 0) of
                                                true ->
                                                    case (B =< 60) of true -> xan_untyped_is_fx_lit((A * xan_pow2_loop(B, 1))); false -> nil end;
                                                false -> nil
                                            end;
                                            false -> case (Op =:= fxshr) of
                                                true -> ((B >= 0) andalso (B =< 60));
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

%% Recognize any i64-vec-*, i32-vec-*, u8-vec-*, f32-vec-*, or f64-vec-* operator name.
xan_is_typed_vec_op_p(Hd) ->
    S = string:lowercase(al_str(Hd)),
    case xan_str_starts_with_p(S, "i64-vec-") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xan_str_starts_with_p(S, "i32-vec-") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xan_str_starts_with_p(S, "u8-vec-") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xan_str_starts_with_p(S, "f32-vec-") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xan_str_starts_with_p(S, "f64-vec-")
                            end
                    end
            end
    end.

%% Returns (cons vec-kind len) or nil
% -spec xan_untyped_const_vec_info(any(), #{atom() => any()}) -> any().
xan_untyped_const_vec_info(Expr, Env) ->
    case is_atom(Expr) of
        true -> al_map_get_or(Env, Expr, nil);
        false -> case ((is_list(Expr) andalso Expr =/= []) andalso
            al_truthy(xan_proper_list_p(Expr)) andalso
            is_atom(al_car(Expr))) of
            true -> Hd = al_car(Expr),
            Args = al_cdr(Expr),
            case (((Hd =:= 'i64-vec-make') orelse
                    (Hd =:= 'i32-vec-make') orelse
                    (Hd =:= 'u8-vec-make') orelse
                    (Hd =:= 'f32-vec-make') orelse
                    (Hd =:= 'f64-vec-make')) andalso
                (xan_proper_list_len(Args) =:= 2)) of
                true -> Vt = case Hd of
                    'i64-vec-make' -> i64vec;
                    'i32-vec-make' -> i32vec;
                    'u8-vec-make' -> u8vec;
                    'f32-vec-make' -> f32vec;
                    _ -> f64vec
                end,
                N = al_nth(0, Args),
                V = al_nth(1, Args),
                case (is_number(N) andalso
                    (N >= 0) andalso
                    (N =< xan_vc_vec_cap_for(Vt)) andalso
                    al_truthy(xan_untyped_elem_const_ok_p(Vt, V))) of
                    true -> al_cons(Vt, N);
                    false -> nil
                end;
                false -> case (((Hd =:= 'i64-vec-set') orelse
                        (Hd =:= 'i32-vec-set') orelse
                        (Hd =:= 'u8-vec-set') orelse
                        (Hd =:= 'f32-vec-set') orelse
                        (Hd =:= 'f64-vec-set')) andalso
                    (xan_proper_list_len(Args) =:= 3)) of
                    true -> Want = case Hd of
                        'i64-vec-set' -> i64vec;
                        'i32-vec-set' -> i32vec;
                        'u8-vec-set' -> u8vec;
                        'f32-vec-set' -> f32vec;
                        _ -> f64vec
                    end,
                    Vi = xan_untyped_const_vec_info(al_car(Args), Env),
                    case ((not (Vi =:= nil orelse Vi =:= [])) andalso (al_car(Vi) =:= Want)) of
                        true -> Vi;
                        false -> nil
                    end;
                    false -> case (((Hd =:= 'i64-vec-from-list') orelse
                            (Hd =:= 'i32-vec-from-list') orelse
                            (Hd =:= 'u8-vec-from-list') orelse
                            (Hd =:= 'f32-vec-from-list') orelse
                            (Hd =:= 'f64-vec-from-list')) andalso
                        (xan_proper_list_len(Args) =:= 1)) of
                        true -> Vt_1 = case Hd of
                            'i64-vec-from-list' -> i64vec;
                            'i32-vec-from-list' -> i32vec;
                            'u8-vec-from-list' -> u8vec;
                            'f32-vec-from-list' -> f32vec;
                            _ -> f64vec
                        end,
                        A = al_car(Args),
                        Els = case ((is_list(A) andalso A =/= []) andalso
                            (al_car(A) =:= quote) andalso
                            al_truthy(xan_proper_list_p(al_car(al_cdr(A))))) of
                            true -> al_car(al_cdr(A));
                            false -> case ((is_list(A) andalso A =/= []) andalso
                                (al_car(A) =:= list) andalso
                                al_truthy(xan_proper_list_p(al_cdr(A)))) of
                                true -> al_cdr(A);
                                false -> bad
                            end
                        end,
                        case ((not (Els =:= bad)) andalso
                            (xan_proper_list_len(Els) =< xan_vc_vec_cap_for(Vt_1)) andalso
                            al_truthy(xan_untyped_elem_list_ok_p(Vt_1, Els))) of
                            true -> al_cons(Vt_1, xan_proper_list_len(Els));
                            false -> nil
                        end;
                        false -> case (((Hd =:= 'i32-vec-add') orelse (Hd =:= 'f32-vec-add') orelse (Hd =:= 'f64-vec-add')) andalso
                            (xan_proper_list_len(Args) =:= 2)) of
                            true -> Want_1 = case Hd of
                                'i32-vec-add' -> i32vec;
                                'f32-vec-add' -> f32vec;
                                _ -> f64vec
                            end,
                            V1 = xan_untyped_const_vec_info(al_nth(0, Args), Env),
                            V2 = xan_untyped_const_vec_info(al_nth(1, Args), Env),
                            case ((not (V1 =:= nil orelse V1 =:= [])) andalso
                                (not (V2 =:= nil orelse V2 =:= [])) andalso
                                (al_car(V1) =:= Want_1) andalso
                                (al_car(V2) =:= Want_1) andalso
                                (al_cdr(V1) == al_cdr(V2))) of
                                true -> V1;
                                false -> nil
                            end;
                            false -> case (((Hd =:= 'f32-vec-scale') orelse (Hd =:= 'f64-vec-scale')) andalso
                                (xan_proper_list_len(Args) =:= 2)) of
                                true -> Want_2 = case (Hd =:= 'f32-vec-scale') of
                                    true -> f32vec;
                                    false -> f64vec
                                end,
                                Vi_1 = xan_untyped_const_vec_info(al_nth(0, Args), Env),
                                K = al_nth(1, Args),
                                case ((not (Vi_1 =:= nil orelse Vi_1 =:= [])) andalso
                                    (al_car(Vi_1) =:= Want_2) andalso
                                    al_truthy(xan_untyped_f64_lit_p(K))) of
                                    true -> Vi_1;
                                    false -> nil
                                end;
                                false -> nil
                            end
                        end
                    end
                end
            end;
            false -> nil
        end
    end.

%% Require untyped match expressions to include at least one unguarded irrefutable catch-all clause.
xan_untyped_match_has_catchall_p(Cls, Vmap) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> nil;
        false ->
            Sr = xan_split_match_clause(al_car(Cls)),
            case (al_truthy(al_at(Sr, 0)) andalso
                (not al_truthy(al_at(Sr, 2))) andalso
                al_truthy(xan_pat_irrefutable_p(al_at(Sr, 1), Vmap))) of
                true -> true;
                false -> xan_untyped_match_has_catchall_p(al_cdr(Cls), Vmap)
            end
    end.

%% Run the fail-closed untyped safety whitelist across a sequence of expressions.
xan_untyped_safety_list(Xs, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [true];
        false ->
            xan_let_ok(
                (r(xan_untyped_safety_expr(al_car(Xs), Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx)))(),
                xan_untyped_safety_list(al_cdr(Xs), Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx)
            )
    end.

%% Audit untyped let/let*/par-let bindings while tracking statically known constant-vector lengths.
xan_untyped_safety_binds(Bs, Bvars, OutBvars, Env, OutEnv, SeqP, Tsigs, Vmap, Sopmap, Fnmap, Ctx) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> [true | al_cons(OutBvars, OutEnv)];
        false ->
            B = al_car(Bs),
            Lp = xan_let_lhs_parts(al_car(B)),
            Nm = al_car(Lp),
            Ty = al_cdr(Lp),
            Rhs = al_car(al_cdr(B)),
            CurBv = case al_truthy(SeqP) of
                true -> OutBvars;
                false -> Bvars
            end,
            CurEnv = case al_truthy(SeqP) of
                true -> OutEnv;
                false -> Env
            end,
            xan_let_ok(
                (r(xan_untyped_safety_expr(Rhs, CurBv, CurEnv, Tsigs, Vmap, Sopmap, Fnmap, Ctx)))(),
                begin
                    Vi = xan_untyped_const_vec_info(Rhs, CurEnv),
                    Want = case al_truthy(Ty) of
                        true -> xan_type_kind(Ty, nil, nil, nil);
                        false -> nil
                    end,
                    Got = case (not (Vi =:= nil orelse Vi =:= [])) of
                        true -> al_car(Vi);
                        false -> case is_list(Rhs) of
                            true -> str;
                            false -> case ((Rhs =:= nil orelse Rhs =:= []) orelse (Rhs =:= true)) of
                                true -> bool;
                                false -> case al_truthy(xan_untyped_int_const_expr_p(Rhs)) of
                                    true -> int;
                                    false -> nil
                                end
                            end
                        end
                    end,
                    Nbv = al_put(OutBvars, Nm, true),
                    Nenv = case (not (Vi =:= nil orelse Vi =:= [])) of
                        true -> al_put(OutEnv, Nm, Vi);
                        false -> maps:remove(Nm, OutEnv)
                    end,
                    case (al_truthy(Ty) andalso
                        (not ((Want =:= any) orelse
                            (al_truthy(Want) andalso al_truthy(Got) andalso al_truthy(xan_kind_compat_p(Got, Want)))))) of
                        true -> al_cons(nil, ("Cannot verify typed let binding " ++ al_str(Nm) ++ " in untyped " ++ Ctx));
                        false -> xan_untyped_safety_binds(al_cdr(Bs), Bvars, Nbv, Env, Nenv, SeqP, Tsigs, Vmap, Sopmap, Fnmap, Ctx)
                    end
                end
            )
    end.

%% Fail an untyped-function safety audit with a "Safety error in untyped <ctx>: <msg>" Result.
% local
xan_us_fail(Ctx, Msg) ->
    al_cons(nil, ("Safety error in untyped " ++ Ctx ++ ": " ++ Msg)).

%% Strict fail-closed safety checker for untyped pure functions, rejecting trapping ops, recursion, and typed-callee calls.
xan_untyped_safety_expr(Expr, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx) ->
    case (is_number(Expr) orelse
        is_list(Expr) orelse
        (Expr =:= nil orelse Expr =:= []) orelse
        (Expr =:= true) orelse
        (is_tuple(Expr) andalso element(1, Expr) =:= al_vec)) of
        true -> [true];
        false -> case is_atom(Expr) of
            true -> case maps:is_key(Expr, Bvars) of
                true -> [true];
                false -> case maps:is_key(Expr, Vmap) of
                    true -> xan_us_fail(
                        Ctx,
                        ("nullary/ADT constructor '" ++ al_str(Expr) ++ "' cannot be used bare in expression position")
                    );
                    false -> xan_us_fail(Ctx, ("unbound or unverified symbol '" ++ al_str(Expr) ++ "'"))
                end
            end;
            false -> case (not (is_list(Expr) andalso Expr =/= [])) of
                true -> xan_us_fail(Ctx, "unsupported literal value");
                false -> case (not al_truthy(xan_proper_list_p(Expr))) of
                    true -> xan_us_fail(Ctx, "improper list expression");
                    false -> Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    Alen = xan_proper_list_len(Args),
                    case ((Hd =:= quote) orelse (Hd =:= '__xa_vec_lit')) of
                        true -> [true];
                        false -> case (Hd =:= '__xan_float') of
                            true -> xan_us_fail(Ctx, "unsupported float literal syntax in Alien");
                            false -> case ((Hd =:= 'let') orelse (Hd =:= 'par-let') orelse (Hd =:= 'let*')) of
                                true -> xan_let_ok(
                                    (br(
                                        xan_untyped_safety_binds(
                                            al_car(Args),
                                            Bvars,
                                            Bvars,
                                            Env,
                                            Env,
                                            (Hd =:= 'let*'),
                                            Tsigs,
                                            Vmap,
                                            Sopmap,
                                            Fnmap,
                                            Ctx
                                        )
                                    ))(),
                                    xan_untyped_safety_list(al_cdr(Args), al_car(br), al_cdr(br), Tsigs, Vmap, Sopmap, Fnmap, Ctx)
                                );
                                false -> case ((Hd =:= bind) orelse (Hd =:= 'mv-let')) of
                                    true -> RawVars = al_car(Args),
                                    Prod = al_car(al_cdr(Args)),
                                    Body = al_cdr(al_cdr(Args)),
                                    xan_let_ok(
                                        (bv(xan_parse_bind_specs(RawVars, (al_str(Hd) ++ " in " ++ Ctx))))(),
                                        case al_truthy(al_at(bv, 2)) of
                                            true -> xan_us_fail(
                                                Ctx,
                                                ("typed " ++ al_str(Hd) ++ " binders require type annotations on enclosing function")
                                            );
                                            false -> case (not ((is_list(Prod) andalso Prod =/= []) andalso
                                                (al_car(Prod) =:= values) andalso
                                                al_truthy(xan_proper_list_p(Prod)) andalso
                                                (xan_proper_list_len(al_at(bv, 0)) =:= xan_proper_list_len(al_cdr(Prod))))) of
                                                true -> xan_us_fail(Ctx, (al_str(Hd) ++ " requires (values ...) producer with matching arity"));
                                                false -> xan_let_ok(
                                                    (pr(xan_untyped_safety_list(al_cdr(Prod), Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx)))(),
                                                    xan_untyped_safety_list(
                                                        Body,
                                                        xan_mod_bind_syms(al_at(bv, 0), Bvars),
                                                        xan_del_syms(al_at(bv, 0), Env),
                                                        Tsigs,
                                                        Vmap,
                                                        Sopmap,
                                                        Fnmap,
                                                        Ctx
                                                    )
                                                )
                                            end
                                        end
                                    );
                                    false -> case ((Hd =:= 'if') andalso ((Alen =:= 2) orelse (Alen =:= 3))) of
                                        true -> xan_untyped_safety_list(Args, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx);
                                        false -> case (((Hd =:= progn) orelse (Hd =:= 'with-arena')) andalso (Alen >= 1)) of
                                            true -> xan_untyped_safety_list(Args, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx);
                                            false -> case ((Hd =:= 'and') orelse (Hd =:= 'or')) of
                                                true -> xan_untyped_safety_list(Args, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx);
                                                false -> case ((Hd =:= 'not') andalso (Alen =:= 1)) of
                                                    true -> xan_untyped_safety_list(Args, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx);
                                                    false -> case (Hd =:= 'cond') of
                                                        true -> xan_untyped_safety_cond(Args, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx);
                                                        false -> case ((Hd =:= 'case') andalso (Alen >= 2)) of
                                                            true -> xan_let_ok(
                                                                (ccr(xan_case_validate_clauses(al_cdr(Args), nil, nil)))(sr(xan_untyped_safety_expr(al_car(Args), Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx))),
                                                                xan_untyped_safety_case(al_cdr(Args), Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx)
                                                            );
                                                            false -> case ((Hd =:= match) andalso (Alen >= 2)) of
                                                                true -> case (not al_truthy(xan_untyped_match_has_catchall_p(al_cdr(Args), Vmap))) of
                                                                    true -> xan_us_fail(Ctx, "match requires an unconditional wildcard/variable catch-all clause");
                                                                    false ->
                                                                        xan_let_ok(
                                                                            (sr(xan_untyped_safety_expr(al_car(Args), Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx)))(),
                                                                            xan_untyped_safety_match(al_cdr(Args), Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx)
                                                                        )
                                                                end;
                                                                false -> case maps:is_key(Hd, Tsigs) of
                                                                    true -> Sig = maps:get(Hd, Tsigs, nil),
                                                                    case (al_null(al_at(Sig, 0)) andalso
                                                                        al_null(al_at(Sig, 3)) andalso
                                                                        al_null(al_at(Sig, 8)) andalso
                                                                        (Alen =:= 0)) of
                                                                        true -> [true];
                                                                        false ->
                                                                            xan_us_fail(
                                                                                Ctx,
                                                                                ("cannot call typed/contracted function '" ++ al_str(Hd) ++ "' from untyped function (add type annotations to caller)")
                                                                            )
                                                                    end;
                                                                    false -> case (((Hd =:= null) orelse
                                                                            (Hd =:= pairp) orelse
                                                                            (Hd =:= numberp) orelse
                                                                            (Hd =:= fixnump) orelse
                                                                            (Hd =:= stringp) orelse
                                                                            (Hd =:= symbolp) orelse
                                                                            (Hd =:= vecp) orelse
                                                                            (Hd =:= pvecp) orelse
                                                                            (Hd =:= mapp) orelse
                                                                            (Hd =:= pidp) orelse
                                                                            (Hd =:= f64p) orelse
                                                                            (Hd =:= slicep) orelse
                                                                            (Hd =:= strbufp) orelse
                                                                            (Hd =:= 'ext-bytes-p') orelse
                                                                            (Hd =:= 'mut-bytes-p') orelse
                                                                            (Hd =:= functionp) orelse
                                                                            (Hd =:= 'i64-vecp') orelse
                                                                            (Hd =:= 'f64-vecp') orelse
                                                                            (Hd =:= 'f32-vecp') orelse
                                                                            (Hd =:= 'i32-vecp') orelse
                                                                            (Hd =:= 'u8-vecp') orelse
                                                                            (Hd =:= str)) andalso
                                                                        (Alen =:= 1)) of
                                                                        true -> xan_untyped_safety_list(Args, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx);
                                                                        false -> case (((Hd =:= equal) orelse (Hd =:= cons)) andalso (Alen =:= 2)) of
                                                                            true -> xan_untyped_safety_list(Args, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx);
                                                                            false -> case ((Hd =:= list) orelse (Hd =:= vec)) of
                                                                                true -> xan_untyped_safety_list(Args, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx);
                                                                                false -> case ((Hd =:= map) andalso (al_mod(Alen, 2) == 0)) of
                                                                                    true -> xan_untyped_safety_list(Args, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx);
                                                                                    false -> case (((Hd =:= 'make-map') orelse (Hd =:= 'pvec-empty')) andalso (Alen =:= 0)) of
                                                                                        true -> [true];
                                                                                        false -> case ((Hd =:= f64) andalso (Alen =:= 1) andalso is_number(al_car(Args))) of
                                                                                            true -> [true];
                                                                                            false -> case ((Hd =:= 'fx+') orelse
                                                                                                (Hd =:= 'fx-') orelse
                                                                                                (Hd =:= 'fx*') orelse
                                                                                                (Hd =:= 'fx/') orelse
                                                                                                (Hd =:= fxmod) orelse
                                                                                                (Hd =:= 'fx<') orelse
                                                                                                (Hd =:= 'fx<=') orelse
                                                                                                (Hd =:= 'fx>') orelse
                                                                                                (Hd =:= 'fx>=') orelse
                                                                                                (Hd =:= 'fx=') orelse
                                                                                                (Hd =:= fxand) orelse
                                                                                                (Hd =:= fxor) orelse
                                                                                                (Hd =:= fxxor) orelse
                                                                                                (Hd =:= fxshl) orelse
                                                                                                (Hd =:= fxshr)) of
                                                                                                true -> case al_truthy(xan_untyped_fx_const_ok_p(Hd, Args)) of
                                                                                                    true -> xan_untyped_safety_list(Args, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx);
                                                                                                    false -> xan_us_fail(Ctx, ("unprovable fixnum bounds/overflow in (" ++ al_str(Hd) ++ " ...)"))
                                                                                                end;
                                                                                                false -> case ((Hd =:= '+') orelse (Hd =:= '-') orelse (Hd =:= '*') orelse (Hd =:= '/') orelse (Hd =:= mod)) of
                                                                                                    true -> case al_truthy(xan_untyped_int_const_expr_p(Expr)) of
                                                                                                        true -> xan_untyped_safety_list(Args, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx);
                                                                                                        false -> xan_us_fail(Ctx, ("unprovable integer operands/divisor in (" ++ al_str(Hd) ++ " ...)"))
                                                                                                    end;
                                                                                                    false -> case ((Hd =:= '<') orelse (Hd =:= '<=') orelse (Hd =:= '>') orelse (Hd =:= '>=') orelse (Hd =:= '=')) of
                                                                                                        true -> case ((Alen =:= 2) andalso al_truthy(xan_untyped_int_const_list_p(Args))) of
                                                                                                            true -> xan_untyped_safety_list(Args, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx);
                                                                                                            false -> xan_us_fail(Ctx, ("unprovable integer comparison in (" ++ al_str(Hd) ++ " ...)"))
                                                                                                        end;
                                                                                                        false -> case ((Hd =:= eq) andalso (Alen =:= 2)) of
                                                                                                            true -> A = al_nth(0, Args),
                                                                                                            B = al_nth(1, Args),
                                                                                                            case (((is_list(A) andalso A =/= []) andalso (al_car(A) =:= quote) andalso is_atom(al_car(al_cdr(A)))) orelse
                                                                                                                ((is_list(B) andalso B =/= []) andalso (al_car(B) =:= quote) andalso is_atom(al_car(al_cdr(B)))) orelse
                                                                                                                (A =:= nil orelse A =:= []) orelse
                                                                                                                (B =:= nil orelse B =:= []) orelse
                                                                                                                (A =:= true) orelse
                                                                                                                (B =:= true) orelse
                                                                                                                al_truthy(xan_untyped_is_fx_lit(A)) orelse
                                                                                                                al_truthy(xan_untyped_is_fx_lit(B))) of
                                                                                                                true -> xan_untyped_safety_list(Args, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx);
                                                                                                                false -> xan_us_fail(Ctx, "eq on potentially heap/bigint values")
                                                                                                            end;
                                                                                                            false -> xan_untyped_safety_ops(Hd, Args, Alen, Expr, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx)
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

%% Untyped safety audit of typed vector ops (constant caps, kinds and bounds) and arity-checked untyped user calls,
%% failing closed on every other unverified or potentially trapping op.
xan_untyped_safety_ops(Hd, Args, Alen, Expr, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx) ->
    case ((Hd =:= 'i64-vec-make') orelse
        (Hd =:= 'i32-vec-make') orelse
        (Hd =:= 'u8-vec-make') orelse
        (Hd =:= 'f32-vec-make') orelse
        (Hd =:= 'f64-vec-make')) of
        true -> Vt = case Hd of
            'i64-vec-make' -> i64vec;
            'i32-vec-make' -> i32vec;
            'u8-vec-make' -> u8vec;
            'f32-vec-make' -> f32vec;
            _ -> f64vec
        end,
        case ((Alen =:= 2) andalso
            is_number(al_nth(0, Args)) andalso
            (al_nth(0, Args) >= 0) andalso
            (al_nth(0, Args) =< xan_vc_vec_cap_for(Vt)) andalso
            al_truthy(xan_untyped_elem_const_ok_p(Vt, al_nth(1, Args)))) of
            true -> xan_untyped_safety_list(Args, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx);
            false -> xan_us_fail(Ctx, ("unprovable cap/element domain in " ++ al_str(Hd)))
        end;
        false -> case ((Hd =:= 'i64-vec-from-list') orelse
            (Hd =:= 'i32-vec-from-list') orelse
            (Hd =:= 'u8-vec-from-list') orelse
            (Hd =:= 'f32-vec-from-list') orelse
            (Hd =:= 'f64-vec-from-list')) of
            true -> case (not al_null(xan_untyped_const_vec_info(Expr, Env))) of
                true -> xan_untyped_safety_list(Args, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx);
                false -> xan_us_fail(Ctx, ("unprovable literal list/domain in " ++ al_str(Hd)))
            end;
            false -> case ((Hd =:= 'i64-vec-len') orelse
                (Hd =:= 'i32-vec-len') orelse
                (Hd =:= 'u8-vec-len') orelse
                (Hd =:= 'f32-vec-len') orelse
                (Hd =:= 'f64-vec-len') orelse
                (Hd =:= 'i64-vec-sum') orelse
                (Hd =:= 'i32-vec-sum') orelse
                (Hd =:= 'u8-vec-sum') orelse
                (Hd =:= 'f32-vec-sum') orelse
                (Hd =:= 'f64-vec-sum')) of
                true -> Want = case Hd of
                    AlCase_1 when AlCase_1 =:= 'i64-vec-len'; AlCase_1 =:= 'i64-vec-sum' -> i64vec;
                    AlCase_2 when AlCase_2 =:= 'i32-vec-len'; AlCase_2 =:= 'i32-vec-sum' -> i32vec;
                    AlCase_3 when AlCase_3 =:= 'u8-vec-len'; AlCase_3 =:= 'u8-vec-sum' -> u8vec;
                    AlCase_4 when AlCase_4 =:= 'f32-vec-len'; AlCase_4 =:= 'f32-vec-sum' -> f32vec;
                    _ -> f64vec
                end,
                Vi = case (Alen =:= 1) of
                    true -> xan_untyped_const_vec_info(al_nth(0, Args), Env);
                    false -> nil
                end,
                case ((not (Vi =:= nil orelse Vi =:= [])) andalso (al_car(Vi) =:= Want)) of
                    true -> xan_untyped_safety_list(Args, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx);
                    false -> xan_us_fail(Ctx, ("unprovable vector type in " ++ al_str(Hd)))
                end;
                false -> case ((Hd =:= 'i64-vec-ref') orelse
                    (Hd =:= 'i32-vec-ref') orelse
                    (Hd =:= 'u8-vec-ref') orelse
                    (Hd =:= 'f32-vec-ref') orelse
                    (Hd =:= 'f64-vec-ref')) of
                    true -> Want_1 = case Hd of
                        'i64-vec-ref' -> i64vec;
                        'i32-vec-ref' -> i32vec;
                        'u8-vec-ref' -> u8vec;
                        'f32-vec-ref' -> f32vec;
                        _ -> f64vec
                    end,
                    Vi_1 = case (Alen =:= 2) of
                        true -> xan_untyped_const_vec_info(al_nth(0, Args), Env);
                        false -> nil
                    end,
                    Idx = case (Alen =:= 2) of
                        true -> al_nth(1, Args);
                        false -> nil
                    end,
                    case ((not (Vi_1 =:= nil orelse Vi_1 =:= [])) andalso
                        (al_car(Vi_1) =:= Want_1) andalso
                        is_number(Idx) andalso
                        (Idx >= 0) andalso
                        (Idx < al_cdr(Vi_1))) of
                        true -> xan_untyped_safety_list(Args, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx);
                        false -> xan_us_fail(Ctx, ("unprovable kind/bounds in " ++ al_str(Hd)))
                    end;
                    false -> case ((Hd =:= 'i64-vec-set') orelse
                        (Hd =:= 'i32-vec-set') orelse
                        (Hd =:= 'u8-vec-set') orelse
                        (Hd =:= 'f32-vec-set') orelse
                        (Hd =:= 'f64-vec-set')) of
                        true -> Want_2 = case Hd of
                            'i64-vec-set' -> i64vec;
                            'i32-vec-set' -> i32vec;
                            'u8-vec-set' -> u8vec;
                            'f32-vec-set' -> f32vec;
                            _ -> f64vec
                        end,
                        Vi_2 = case (Alen =:= 3) of
                            true -> xan_untyped_const_vec_info(al_nth(0, Args), Env);
                            false -> nil
                        end,
                        Idx_1 = case (Alen =:= 3) of
                            true -> al_nth(1, Args);
                            false -> nil
                        end,
                        Val = case (Alen =:= 3) of
                            true -> al_nth(2, Args);
                            false -> nil
                        end,
                        case ((not (Vi_2 =:= nil orelse Vi_2 =:= [])) andalso
                            (al_car(Vi_2) =:= Want_2) andalso
                            is_number(Idx_1) andalso
                            (Idx_1 >= 0) andalso
                            (Idx_1 < al_cdr(Vi_2)) andalso
                            al_truthy(xan_untyped_elem_const_ok_p(Want_2, Val))) of
                            true -> xan_untyped_safety_list(Args, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx);
                            false -> xan_us_fail(Ctx, ("unprovable kind/bounds/domain in " ++ al_str(Hd)))
                        end;
                        false -> case ((Hd =:= 'i32-vec-add') orelse
                            (Hd =:= 'f32-vec-add') orelse
                            (Hd =:= 'f64-vec-add') orelse
                            (Hd =:= 'i32-vec-dot') orelse
                            (Hd =:= 'f32-vec-dot') orelse
                            (Hd =:= 'f64-vec-dot')) of
                            true -> Want_3 = case Hd of
                                AlCase_5 when AlCase_5 =:= 'i32-vec-add'; AlCase_5 =:= 'i32-vec-dot' -> i32vec;
                                AlCase_6 when AlCase_6 =:= 'f32-vec-add'; AlCase_6 =:= 'f32-vec-dot' -> f32vec;
                                _ -> f64vec
                            end,
                            V1 = case (Alen =:= 2) of
                                true -> xan_untyped_const_vec_info(al_nth(0, Args), Env);
                                false -> nil
                            end,
                            V2 = case (Alen =:= 2) of
                                true -> xan_untyped_const_vec_info(al_nth(1, Args), Env);
                                false -> nil
                            end,
                            case ((not (V1 =:= nil orelse V1 =:= [])) andalso
                                (not (V2 =:= nil orelse V2 =:= [])) andalso
                                (al_car(V1) =:= Want_3) andalso
                                (al_car(V2) =:= Want_3) andalso
                                (al_cdr(V1) == al_cdr(V2))) of
                                true -> xan_untyped_safety_list(Args, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx);
                                false -> xan_us_fail(Ctx, ("unprovable kind/equal lengths in " ++ al_str(Hd)))
                            end;
                            false -> case ((Hd =:= 'f32-vec-scale') orelse (Hd =:= 'f64-vec-scale')) of
                                true -> Want_4 = case (Hd =:= 'f32-vec-scale') of
                                    true -> f32vec;
                                    false -> f64vec
                                end,
                                Vi_3 = case (Alen =:= 2) of
                                    true -> xan_untyped_const_vec_info(al_nth(0, Args), Env);
                                    false -> nil
                                end,
                                K = case (Alen =:= 2) of
                                    true -> al_nth(1, Args);
                                    false -> nil
                                end,
                                case ((not (Vi_3 =:= nil orelse Vi_3 =:= [])) andalso
                                    (al_car(Vi_3) =:= Want_4) andalso
                                    al_truthy(xan_untyped_f64_lit_p(K))) of
                                    true -> xan_untyped_safety_list(Args, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx);
                                    false -> xan_us_fail(Ctx, ("unprovable kind/float scalar in " ++ al_str(Hd)))
                                end;
                                false -> case (Hd =:= 'u8-vec-find') of
                                    true -> Vi_4 = case (Alen =:= 3) of
                                        true -> xan_untyped_const_vec_info(al_nth(0, Args), Env);
                                        false -> nil
                                    end,
                                    B = case (Alen =:= 3) of
                                        true -> al_nth(1, Args);
                                        false -> nil
                                    end,
                                    S = case (Alen =:= 3) of
                                        true -> al_nth(2, Args);
                                        false -> nil
                                    end,
                                    case ((not (Vi_4 =:= nil orelse Vi_4 =:= [])) andalso
                                        (al_car(Vi_4) =:= u8vec) andalso
                                        is_number(B) andalso
                                        (B >= 0) andalso
                                        (B =< 255) andalso
                                        is_number(S) andalso
                                        (S >= 0) andalso
                                        (S =< al_cdr(Vi_4))) of
                                        true -> xan_untyped_safety_list(Args, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx);
                                        false -> xan_us_fail(Ctx, "unprovable kind/bounds in u8-vec-find")
                                    end;
                                    false -> case al_truthy(xan_is_typed_vec_op_p(Hd)) of
                                        true -> xan_us_fail(Ctx, ("unverified typed vector op " ++ al_str(Hd)));
                                        false -> case (maps:is_key(Hd, Fnmap) andalso
                                            (not maps:is_key(Hd, Tsigs)) andalso
                                            (not maps:is_key(Hd, Sopmap)) andalso
                                            (not maps:is_key(Hd, Vmap))) of
                                            true -> Fd = maps:get(Hd, Fnmap, nil),
                                            WantN = xan_proper_list_len(al_at(Fd, 1)),
                                            case al_truthy(al_at(Fd, 12)) of
                                                true -> xan_us_fail(Ctx, ("cannot call variadic &rest function " ++ al_str(Hd)));
                                                false -> case (not (Alen =:= WantN)) of
                                                    true -> xan_us_fail(Ctx, ("arity mismatch calling " ++ al_str(Hd)));
                                                    false -> xan_untyped_safety_list(Args, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx)
                                                end
                                            end;
                                            false -> xan_us_fail(
                                                Ctx,
                                                ("unverified or potentially trapping op (" ++ al_str(Hd) ++ " ...) requires type annotations")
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
    end.

%% Audit all cond clauses under the untyped safety whitelist.
xan_untyped_safety_cond(Cls, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> [true];
        false ->
            xan_let_ok(
                (r(xan_untyped_safety_list(al_car(Cls), Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx)))(),
                xan_untyped_safety_cond(al_cdr(Cls), Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx)
            )
    end.

%% Audit all case branch bodies under the untyped safety whitelist.
xan_untyped_safety_case(Cls, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> [true];
        false ->
            xan_let_ok(
                (r(xan_untyped_safety_list(al_cdr(al_car(Cls)), Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx)))(),
                xan_untyped_safety_case(al_cdr(Cls), Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx)
            )
    end.

%% Audit match :when guards and bodies under the untyped safety whitelist while tracking shadowed pattern variables.
xan_untyped_safety_match(Cls, Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> [true];
        false ->
            Sr = xan_split_match_clause(al_car(Cls)),
            Pvars = xan_pat_var_list(al_at(Sr, 1), Vmap, nil),
            Bv1 = xan_mod_bind_syms(Pvars, Bvars),
            Env1 = xan_del_syms(Pvars, Env),
            xan_let_ok(
                (gr(
                    case al_truthy(al_at(Sr, 2)) of
                        true -> xan_untyped_safety_expr(al_at(Sr, 3), Bv1, Env1, Tsigs, Vmap, Sopmap, Fnmap, Ctx);
                        false -> [true]
                    end
                ))(br(xan_untyped_safety_list(al_at(Sr, 4), Bv1, Env1, Tsigs, Vmap, Sopmap, Fnmap, Ctx))),
                xan_untyped_safety_match(al_cdr(Cls), Bvars, Env, Tsigs, Vmap, Sopmap, Fnmap, Ctx)
            )
    end.

%% Verify a law / bidi-law / verify-theorem
xan_vc_verify_law(LawForm, Smap, Dmap, Vmap, Fnmap, Tsigs, Cg, Sopmap, Tmap, NormAmap) ->
    Lnm = al_nth(1, LawForm),
    Lvars = al_nth(2, LawForm),
    Lhs = al_nth(3, LawForm),
    Rhs = al_nth(4, LawForm),
    case al_truthy(xan_k_check_poly_law(Lvars, Lhs, Rhs)) of
        true -> [true | al_cons(1, 1)];
        false ->
            Pkinds = xan_repeat_kind(xan_proper_list_len(Lvars), int, nil),
            St0 = xan_st_init(),
            Pv = xan_vc_alloc_params(Lvars, Pkinds, 0, St0, #{}, nil, nil, nil),
            St1 = al_at(Pv, 0),
            Env0 = al_at(Pv, 1),
            Tctx = al_vec([Tmap, NormAmap, nil, #{}, #{}]),
            G0 = al_vec([Smap, Dmap, Vmap, Fnmap, Tsigs, Cg, nil, al_at(Pv, 2), nil, nil, 0, Sopmap, Tctx]),
            xan_let_ok(
                (sf(xan_vc_prove_pred([equal, Lhs, Rhs], Env0, xan_st_ev_off(St1), G0, ("law " ++ al_str(Lnm)))))(),
                [true | al_cons(al_at(sf, 6), al_at(sf, 7))]
            )
    end.

%% Build a list repeating a single semantic kind n times (for universally quantified law variables).
xan_repeat_kind(N, K, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xan_repeat_kind(al_wrap((N - 1)), K, al_cons(K, Acc))
    end.

%% Return true if any element in a parameter-type list carries an explicit type annotation.
xan_has_any_nonnull_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (not al_null(al_car(Xs))) of
            true -> true;
            false -> xan_has_any_nonnull_p(al_cdr(Xs))
        end
    end.

%% Bind a function's explicit type parameters to distinct opaque (tparam . sym) kinds for parametric verification.
xan_bind_fn_tparams(Tps, M) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> M;
        false -> xan_bind_fn_tparams(al_cdr(Tps), al_put(M, al_car(Tps), al_cons(tparam, al_car(Tps))))
    end.

%% Resolve every parameter type annotation in a typed signature under a type-parameter binding map.
xan_typed_param_kinds_in(Ptypes, Smap, Dmap, TpBind, Acc) ->
    case (Ptypes =:= nil orelse Ptypes =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            K = xan_type_kind(al_car(Ptypes), Smap, Dmap, TpBind),
            case (K =:= nil orelse K =:= []) of
                true -> [nil];
                false -> xan_typed_param_kinds_in(al_cdr(Ptypes), Smap, Dmap, TpBind, al_cons(K, Acc))
            end
    end.

%% Build typed signatures table for all fully-typed pure defuns (reject partially-typed signatures and pure future types!)
%% Build a typed signature vector for a defun; when allow-eff-p is true, also builds signatures for typed !e functions.
xan_try_build_tsig_core(D, Smap, Dmap, Recursion, AllowEffP) ->
    Nm = al_at(D, 0),
    Pnames = al_at(D, 1),
    Ptypes = al_at(D, 2),
    RetTy = al_at(D, 3),
    CapMode = al_at(D, 4),
    Reqs = al_at(D, 6),
    Ens = al_at(D, 7),
    Decs = al_at(D, 8),
    FnTps = al_at(D, 10),
    FnEps = al_at(D, 11),
    HasC = ((not (Reqs =:= nil orelse Reqs =:= [])) orelse
        (not (Ens =:= nil orelse Ens =:= [])) orelse
        (not (Decs =:= nil orelse Decs =:= []))),
    HasT = case (not (RetTy =:= nil orelse RetTy =:= [])) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xan_has_any_nonnull_p(Ptypes) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    ((not (FnTps =:= nil orelse FnTps =:= [])) orelse (not (FnEps =:= nil orelse FnEps =:= [])))
            end
    end,
    case (((not al_truthy(AllowEffP)) andalso (CapMode =:= effect)) orelse
        (not (al_truthy(HasC) orelse al_truthy(HasT)))) of
        true -> [true];
        false -> case al_truthy(al_at(D, 12)) of
            true -> al_cons(nil, ("Verification error in " ++ al_str(Nm) ++ ": variadic &rest function is not modeled in pure verification (fails closed)"));
            false -> case (((not (RetTy =:= nil orelse RetTy =:= [])) andalso
                    al_truthy(xan_type_mentions_future_p(RetTy, Smap, Dmap, #{}))) orelse
                al_truthy(xan_type_list_mentions_future_p(Ptypes, Smap, Dmap, #{}))) of
                true -> al_cons(nil, ("Verification error in " ++ al_str(Nm) ++ ": future / (future T) is impure concurrency and fails closed in pure verification"));
                false -> TpBind = case (FnTps =:= nil orelse FnTps =:= []) of
                    true -> nil;
                    false -> xan_bind_fn_tparams(FnTps, #{})
                end,
                RetK = case (RetTy =:= nil orelse RetTy =:= []) of
                    true -> nil;
                    false -> xan_type_kind(RetTy, Smap, Dmap, TpBind)
                end,
                Pkr = xan_typed_param_kinds_in(Ptypes, Smap, Dmap, TpBind, nil),
                case ((RetK =:= nil orelse RetK =:= []) orelse al_null(al_car(Pkr))) of
                    true -> al_cons(nil, ("Verification error in " ++ al_str(Nm) ++ ": cannot verify contract or partially-typed/unmodeled signature"));
                    false ->
                        Kind = maps:get(Nm, Recursion, nil),
                        al_cons(true, al_vec([
    Pnames,
    al_cdr(Pkr),
    RetK,
    Reqs,
    Ens,
    Decs,
    ((Kind =:= self) orelse (Kind =:= mutual)),
    (Kind =:= mutual),
    FnTps,
    Ptypes,
    RetTy
]))
                end
            end
        end
    end.

%% Build a typed signature vector for a pure defun, skipping effectful and untyped functions.
xan_try_build_tsig(D, Smap, Dmap, Recursion) ->
    xan_try_build_tsig_core(D, Smap, Dmap, Recursion, nil).

%% Build the verified typed-signature table for all fully-typed pure defuns, rejecting partially-typed signatures.
xan_build_tsigs(Defuns, Smap, Dmap, Recursion, Tsigs) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> al_cons(true, Tsigs);
        false ->
            D = al_car(Defuns),
            xan_let_ok(
                (r(xan_try_build_tsig(D, Smap, Dmap, Recursion)))(),
                begin
                    Tsigs1 = case (r =:= nil orelse r =:= []) of
                        true -> Tsigs;
                        false -> al_put(Tsigs, al_at(D, 0), r)
                    end,
                    xan_build_tsigs(al_cdr(Defuns), Smap, Dmap, Recursion, Tsigs1)
                end
            )
    end.

%% Audit all pure defuns for purity, caps, hygiene, typed bind/lambda, and match exhaustiveness (and validate typed bind/lambda in effectful bodies).
xan_audit_all_defuns(Defuns, Allowed, Effects, Dmap, Smap, Vmap, Tmap, NormAmap) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> [true];
        false ->
            D = al_car(Defuns),
            Nm = al_at(D, 0),
            CapMode = al_at(D, 4),
            Name = al_str(Nm),
            Tctx = al_vec([Tmap, NormAmap, xan_mod_bind_syms(al_at(D, 10), #{}), xan_mod_bind_syms(al_at(D, 11), #{})]),
            case (CapMode =:= effect) of
                true -> xan_let_ok(
                    (a__er(xan_audit_eff_expr_list(al_at(D, 9), xan_mod_bind_syms(al_at(D, 1), #{}), Tctx, Name)))(),
                    xan_audit_all_defuns(al_cdr(Defuns), Allowed, Effects, Dmap, Smap, Vmap, Tmap, NormAmap)
                );
                false -> case al_truthy(al_at(D, 12)) of
                    true -> al_cons(nil, ("Verification error in " ++ Name ++ ": variadic &rest function is not modeled in pure verification (fails closed)"));
                    false -> Bnd = xan_mod_bind_syms(al_at(D, 1), #{}),
                    Reqs = al_at(D, 6),
                    Ens = al_at(D, 7),
                    Decs = al_at(D, 8),
                    Empty = [true],
                    xan_let_ok(
                        (r1(
                            case (Reqs =:= nil orelse Reqs =:= []) of
                                true -> Empty;
                                false -> xan_audit_expr_list(Reqs, Bnd, ("requires of " ++ Name), Allowed, Effects, Dmap, Smap, Vmap, Tctx)
                            end
                        ))(r2(
                            case (Ens =:= nil orelse Ens =:= []) of
                                true -> Empty;
                                false ->
                                    xan_audit_expr_list(
                                        Ens,
                                        al_put(Bnd, result, true),
                                        ("ensures of " ++ Name),
                                        Allowed,
                                        Effects,
                                        Dmap,
                                        Smap,
                                        Vmap,
                                        Tctx
                                    )
                            end
                        ), r3(
                            case (Decs =:= nil orelse Decs =:= []) of
                                true -> Empty;
                                false -> xan_audit_expr_list(Decs, Bnd, ("decreases of " ++ Name), Allowed, Effects, Dmap, Smap, Vmap, Tctx)
                            end
                        ), r4(xan_audit_expr_list(al_at(D, 9), Bnd, Name, Allowed, Effects, Dmap, Smap, Vmap, Tctx))),
                        xan_audit_all_defuns(al_cdr(Defuns), Allowed, Effects, Dmap, Smap, Vmap, Tmap, NormAmap)
                    )
                end
            end
    end.

%% Audit all top-level law/bidi-law/verify-theorem forms for duplicate names, purity, and hygiene.
xan_audit_all_laws(Laws, Allowed, Effects, Dmap, Smap, Vmap, Seen, Tmap, NormAmap) ->
    case (Laws =:= nil orelse Laws =:= []) of
        true -> [true];
        false ->
            F = al_car(Laws),
            Name = al_nth(1, F),
            Lnm = al_str(Name),
            Bnd = xan_mod_bind_syms(al_nth(2, F), #{}),
            Tctx = al_vec([Tmap, NormAmap, #{}, #{}]),
            case maps:is_key(Name, Seen) of
                true -> al_cons(nil, ("Duplicate law name '" ++ Lnm ++ "'"));
                false ->
                    xan_let_ok(
                        (r1(xan_audit_expr(al_nth(3, F), Bnd, ("law " ++ Lnm), Allowed, Effects, Dmap, Smap, Vmap, Tctx)))(r2(xan_audit_expr(al_nth(4, F), Bnd, ("law " ++ Lnm), Allowed, Effects, Dmap, Smap, Vmap, Tctx))),
                        xan_audit_all_laws(
                            al_cdr(Laws),
                            Allowed,
                            Effects,
                            Dmap,
                            Smap,
                            Vmap,
                            al_put(Seen, Name, true),
                            Tmap,
                            NormAmap
                        )
                    )
            end
    end.

%% Verify every pure defun (full certifying VC verification for typed defuns; fail-closed whitelist for untyped).
xan_verify_all_defuns(Defuns, Smap, Dmap, Vmap, Fnmap, Tsigs, Cg, Sopmap, Recursion, Tmap, NormAmap, Specs, Vcs, Certs) ->
    case (Defuns =:= nil orelse Defuns =:= []) of
        true -> al_cons(true, al_vec([Specs, Vcs, Certs]));
        false ->
            D = al_car(Defuns),
            Nm = al_at(D, 0),
            CapMode = al_at(D, 4),
            case (CapMode =:= effect) of
                true -> xan_verify_all_defuns(
                    al_cdr(Defuns),
                    Smap,
                    Dmap,
                    Vmap,
                    Fnmap,
                    Tsigs,
                    Cg,
                    Sopmap,
                    Recursion,
                    Tmap,
                    NormAmap,
                    Specs,
                    Vcs,
                    Certs
                );
                false -> case maps:is_key(Nm, Tsigs) of
                    true -> xan_let_ok(
                        (res(
                            xan_vc_verify_typed_defun(
                                D,
                                maps:get(Nm, Tsigs, nil),
                                Smap,
                                Dmap,
                                Vmap,
                                Fnmap,
                                Tsigs,
                                Cg,
                                Sopmap,
                                Tmap,
                                NormAmap
                            )
                        ))(),
                        xan_verify_all_defuns(
                            al_cdr(Defuns),
                            Smap,
                            Dmap,
                            Vmap,
                            Fnmap,
                            Tsigs,
                            Cg,
                            Sopmap,
                            Recursion,
                            Tmap,
                            NormAmap,
                            case al_truthy(al_at(res, 0)) of
                                true -> al_wrap((Specs + 1));
                                false -> Specs
                            end,
                            al_wrap((Vcs + al_at(res, 1))),
                            al_wrap((Certs + al_at(res, 2)))
                        )
                    );
                    false -> Known = maps:get(Nm, Recursion, nil),
                    Outgoing = case (Known =:= nil orelse Known =:= []) of
                        true -> maps:get(Nm, Cg, nil);
                        false -> nil
                    end,
                    DirectSelf = member(Nm, Outgoing),
                    Next = case ((Outgoing =:= nil orelse Outgoing =:= []) orelse al_truthy(DirectSelf)) of
                        true -> Recursion;
                        false -> xan_cg_scan_root(Nm, Outgoing, Cg, Recursion)
                    end,
                    Kind = case (Known =:= nil orelse Known =:= []) of
                        true -> maps:get(Nm, Next, nil);
                        false -> Known
                    end,
                    case (al_truthy(DirectSelf) orelse (Kind =:= self) orelse (Kind =:= mutual)) of
                        true -> al_cons(nil, ("Verification error in " ++ al_str(Nm) ++ ": recursive untyped pure function is not supported (add type annotations and decreases/ADT measure)"));
                        false ->
                            Bvars = xan_mod_bind_syms(al_at(D, 1), #{}),
                            xan_let_ok(
                                (sr(xan_untyped_safety_list(al_at(D, 9), Bvars, #{}, Tsigs, Vmap, Sopmap, Fnmap, al_str(Nm))))(),
                                xan_verify_all_defuns(
                                    al_cdr(Defuns),
                                    Smap,
                                    Dmap,
                                    Vmap,
                                    Fnmap,
                                    Tsigs,
                                    Cg,
                                    Sopmap,
                                    Next,
                                    Tmap,
                                    NormAmap,
                                    Specs,
                                    Vcs,
                                    Certs
                                )
                            )
                    end
                end
            end
    end.

%% Verify every law, bidi-law, and verify-theorem via kernel polynomial equality or certifying LIA/CC VCs.
xan_verify_all_laws(Laws, Smap, Dmap, Vmap, Fnmap, Tsigs, Cg, Sopmap, Tmap, NormAmap, Lcnt, Vcs, Certs) ->
    case (Laws =:= nil orelse Laws =:= []) of
        true -> al_cons(true, al_vec([Lcnt, Vcs, Certs]));
        false ->
            xan_let_ok(
                (vr(xan_vc_verify_law(al_car(Laws), Smap, Dmap, Vmap, Fnmap, Tsigs, Cg, Sopmap, Tmap, NormAmap)))(),
                xan_verify_all_laws(
                    al_cdr(Laws),
                    Smap,
                    Dmap,
                    Vmap,
                    Fnmap,
                    Tsigs,
                    Cg,
                    Sopmap,
                    Tmap,
                    NormAmap,
                    al_wrap((Lcnt + 1)),
                    al_wrap((Vcs + al_car(vr))),
                    al_wrap((Certs + al_cdr(vr)))
                )
            )
    end.

%% Normalize one struct/defstruct form's parenthesized field list `(struct S ((f T) ...))` (as emitted by the
%% `newtype` macro) into the flat `(struct S (f T) ...)` shape, mirroring the compiler's field-list reader.
xan_norm_struct_form(F) ->
    case ((is_list(F) andalso F =/= []) andalso
        ((al_car(F) =:= struct) orelse (al_car(F) =:= defstruct)) andalso
        al_pairp(al_cdr(F)) andalso
        al_pairp(al_cdr(al_cdr(F))) andalso
        al_null(al_cdr(al_cdr(al_cdr(F))))) of
        true ->
            F0 = al_car(al_cdr(al_cdr(F))),
            case ((is_list(F0) andalso F0 =/= []) andalso
                al_truthy(xan_proper_list_p(F0)) andalso
                al_pairp(al_car(F0))) of
                true -> [al_car(F) | al_cons(al_car(al_cdr(F)), F0)];
                false -> F
            end;
        false -> F
    end.

%% Apply xan-norm-struct-form to every top-level form and to every form directly inside a module body.
xan_norm_struct_forms(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            xan_norm_struct_forms(
                al_cdr(Forms),
                al_cons(case ((is_list(F) andalso F =/= []) andalso
                    (al_car(F) =:= module) andalso
                    al_pairp(al_cdr(F)) andalso
                    al_truthy(xan_proper_list_p(F))) of
                    true -> [module | al_cons(al_car(al_cdr(F)), xan_norm_struct_forms(al_cdr(al_cdr(F)), nil))];
                    false -> xan_norm_struct_form(F)
                end, Acc)
            )
    end.

%% Compiler match semantics: a bare top-level `else` clause head is the non-binding catch-all, so it is rewritten to
%% `_` once up front and every later pattern pass treats any remaining `else` as an ordinary binder.
xan_mnorm_clauses(Cls, Racc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(true, lists:reverse(Racc));
        false -> case (not (is_list(Cls) andalso Cls =/= [])) of
            true -> al_cons(true, xan_rev_append(Racc, Cls));
            false -> case (al_pairp(al_car(Cls)) andalso
                is_atom(al_car(al_car(Cls))) andalso
                (not al_null(al_car(al_car(Cls)))) andalso
                (string:lowercase(al_str(al_car(al_car(Cls)))) =:= "else")) of
                true -> xan_mnorm_clauses(al_cdr(Cls), al_cons(al_cons('_', al_cdr(al_car(Cls))), Racc));
                false -> xan_mnorm_clauses(al_cdr(Cls), al_cons(al_car(Cls), Racc))
            end
        end
    end.

%% Normalizes the clause heads of one `match`/`recv-match` form.
xan_mnorm_match_form(E) ->
    case (al_car(E) =:= 'recv-match') of
        true -> xan_let_ok((ncls(xan_mnorm_clauses(al_cdr(E), nil)))(), [true | al_cons(al_car(E), ncls)]);
        false -> case al_pairp(al_cdr(E)) of
            true -> xan_let_ok(
                (ncls(xan_mnorm_clauses(al_cdr(al_cdr(E)), nil)))(),
                [true | [al_car(E) | al_cons(al_car(al_cdr(E)), ncls)]]
            );
            false -> al_cons(true, E)
        end
    end.

%% Explicit-stack rewriter applying `xan-mnorm-match-form` to every `match`/`recv-match` in an expression tree;
%% quoted data is left untouched. Returns `(t . expr)`.
xan_mnorm_eval(E, Kstk) ->
    case ((not (is_list(E) andalso E =/= [])) orelse
        (not al_truthy(xan_proper_list_p(E))) orelse
        (al_car(E) =:= quote) orelse
        (al_car(E) =:= '__xa_vec_lit') orelse
        (al_car(E) =:= '__xan_float') orelse
        (al_car(E) =:= quasiquote)) of
        true -> xan_mnorm_cont(al_cons(true, E), Kstk);
        false -> R = case ((al_car(E) =:= match) orelse (al_car(E) =:= 'recv-match')) of
            true -> xan_mnorm_match_form(E);
            false -> al_cons(true, E)
        end,
        case al_null(al_car(R)) of
            true -> R;
            false -> xan_mnorm_eval(al_car(al_cdr(R)), al_cons(al_vec([nil, al_cdr(al_cdr(R))]), Kstk))
        end
    end.

%% Continuation step of `xan-mnorm-eval` rebuilding normalized lists bottom-up.
xan_mnorm_cont(Res, Kstk) ->
    case al_null(al_car(Res)) of
        true -> Res;
        false -> case (Kstk =:= nil orelse Kstk =:= []) of
            true -> Res;
            false -> Fr = al_car(Kstk),
            Done = al_cons(al_cdr(Res), al_at(Fr, 0)),
            Todo = al_at(Fr, 1),
            case (Todo =:= nil orelse Todo =:= []) of
                true -> xan_mnorm_cont(al_cons(true, lists:reverse(Done)), al_cdr(Kstk));
                false -> xan_mnorm_eval(al_car(Todo), al_cons(al_vec([Done, al_cdr(Todo)]), al_cdr(Kstk)))
            end
        end
    end.

%% Most files have no match syntax; skip the rebuilding traversal unless a match head may be present.
% local
% -spec xan_mnorm_needed_p(any(), list(any())) -> boolean().
xan_mnorm_needed_p(E, Pending) ->
    case (is_list(E) andalso E =/= []) of
        true -> Hd = al_car(E),
        case (Hd =:= match) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case (Hd =:= 'recv-match') of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        xan_mnorm_needed_p(Hd, al_cons(al_cdr(E), Pending))
                end
        end;
        false -> case (Pending =:= nil orelse Pending =:= []) of
            true -> nil;
            false -> xan_mnorm_needed_p(al_car(Pending), al_cdr(Pending))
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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

