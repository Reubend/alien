% [Alien pure view (erlang) | 123 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_gtyp_eval_bi_poly/6, xa_gtyp_norm_list/2, xa_rest_fix_loop/4, xa_rest_fix_ptypes/3, xa_gtyp_fresh_uvs_cont/5, xa_gtyp_fresh_uvs_eval/5, xa_gtyp_inst_poly_cont/5, xa_gtyp_inst_poly_eval/5, xa_gtyp_has_uv_ge_p/3, xa_gtyp_curfn_untyped_p/1, xa_gtyp_widen_inf_opt_one/1, xa_gtyp_widen_inf_opt_list/2, xa_gtyp_widen_inf_opt/1, xa_gtyp_bind_val_type/6, xa_gtyp_env_lookup_inst/2, xa_gtyp_any_concrete_p/2, xa_gtyp_fn_has_concrete_p/2, xa_gtyp_fhit_untyped_p/1, xa_gtyp_all_zero_p/1, xa_gtyp_mk_nils/2, xa_gtyp_bi_ret_type/2, xa_gtyp_bi_arg_types/4, xa_gtyp_primary_type/2, xa_gtyp_primary_list_need_p/2, xa_gtyp_primary_list/3, xa_gtyp_primary_list_loop/3, xa_gtyp_fn_cap_eff/2, xa_gtyp_inst_eff_vars/3, xa_gtyp_evars_any_in_p/2, xa_gtyp_subst_eff_vars_loop/7, xa_gtyp_evars_minus/3, xa_gtyp_eff_subst_one/5, xa_gtyp_rw_eff_eval/5, xa_gtyp_rw_eff_cont/5, xa_gtyp_rw_eff_list/5, xa_gtyp_bind_eff_evars_k/5, xa_gtyp_chk_eff_invariant/4, xa_gtyp_bind_eff_inv_unk/3, xa_gtyp_bind_eff_evars/4, xa_gtyp_push_type_pairs/3, xa_gtyp_push_eff_pairs/4, xa_gtyp_push_eff_one_to_all/4, xa_gtyp_push_eff_all_to_one/4, xa_gtyp_eff_or_shape_p/2, xa_gtyp_push_eff_or/4, xa_gtyp_push_eff_or_ors/4, xa_gtyp_eff_vec_elems/1, xa_gtyp_eff_seq_tag_p/1, xa_gtyp_bind_eff_mark/4, xa_gtyp_tag_inv_list/3, xa_gtyp_tag_inv_g/7, xa_gtyp_push_eff_g_pairs/8, xa_gtyp_type_evars_split/4, xa_gtyp_bind_eff_unknown_pair/6, xa_gtyp_reconcile_eff_maps/3, xa_gtyp_ret_only_evars/2, xa_gtyp_ret_only_eff/4, xa_gtyp_bind_ro_loop/3, xa_gtyp_bind_ret_only/5, xa_gtyp_ret_only_tmap/4, xa_gtyp_ro_tmap_loop/3, xa_gtyp_eff_at_unknown_p/2, xa_gtyp_bind_eff_work/5, xa_gtyp_inst_eff_ptypes/3, xa_gtyp_unwrap_poly/1, xa_gtyp_lam_eff_ho_arg/8, xa_gtyp_rawt_has_evar_p/2, xa_gtyp_rawps_cover_efdecl_p/2, xa_gtyp_lam_eff_push_one_to_all/3, xa_gtyp_lam_eff_push_progn/3, xa_gtyp_lam_eff_ty_fold/5, xa_gtyp_lam_eff_poly_work/9, xa_gtyp_lam_eff_poly_args/10, xa_gtyp_lam_eff_par_vec/8, xa_gtyp_lam_eff_loop/6, xa_gtyp_lam_eff_body/4, xa_gtyp_validate_body_type/2, xa_gtyp_validate_binder_type/2, xa_gtyp_alloc_lam_params/6, xa_gtyp_bind_lam_expected/5, xa_gtyp_bind_mvlet_slots/5, xa_gtyp_bind_mvlet_any/5, xa_gtyp_bind_mvlet/5, xa_gtyp_raw_signature/2, xa_gtyp_fn_ref_type/3, xa_gtyp_chk_call_eff_allowed/3, xa_gtyp_scope_evars/1, xa_gtyp_call_fn_type/7, xa_gtyp_count_uv/4, xa_gtyp_clean_orphan_uvs/5, xa_gtyp_first_untyped_param/1, xa_gtyp_first_unconcrete_param/3, xa_gtyp_unwrap_opt/2, xa_gtyp_chk_strict_lam_args/4, xa_gtyp_refine_lambda_args/7, xa_gtyp_chk_worker_pure/4, xa_gtyp_chk_worker_eff/3, xa_gtyp_chk_workers_pure/4, xa_gtyp_apply_vec_elem/5, xa_gtyp_get_claim_val/2, xa_gtyp_chk_pure_ho_args/4, xa_gtyp_chk_pure_ho_idxs/5, xa_gtyp_chk_apply_claims/7, xa_gtyp_chk_claim_arg/5, xa_gtyp_chk_apply_rest_claims/7, xa_gtyp_chk_apply_rest_or/6, xa_gtyp_chk_apply_lit_claims/6, xa_gtyp_chk_apply_same_claims/5, xa_gtyp_chk_apply_each_claim/5, xa_gtyp_apply_neg_ets/4, xa_gtyp_chk_apply_sinks/5, xa_gtyp_chk_apply_hard_loop/5, xa_gtyp_apply_soft_loop/5]).

%% Polymorphic type inference and checking for built-in length, list, pair, and map primitives (`vec-len`, `len`,
%% `list`, `cons`, `car`/`cdr`/`cadr`/`cddr`, `nth`/`elt`, `reverse`, `append`, `make-map`/`map-*`); returns `nil` if unhandled.
xa_gtyp_eval_bi_poly(Hn, Argc, ArgsOrig, ArgVals, State, Dyn) ->
    case xa_gtyp_eval_bi_poly_vec(Hn, Argc, ArgVals, State, Dyn) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_gtyp_eval_bi_poly_actor(Hn, Argc, ArgVals, State, Dyn) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_gtyp_eval_bi_poly_cons(Hn, Argc, ArgsOrig, ArgVals, State, Dyn) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xa_gtyp_read_neg_chk(
                                Hn,
                                al_car(ArgVals),
                                State,
                                xa_gtyp_eval_bi_poly_cxr(Hn, Argc, ArgVals, State, Dyn)
                            ) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xa_gtyp_read_neg_chk(
                                        Hn,
                                        al_car(ArgVals),
                                        State,
                                        xa_gtyp_eval_bi_poly_caar(Hn, Argc, ArgVals, State, Dyn)
                                    ) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case xa_gtyp_read_neg_chk(
                                                Hn,
                                                case (Hn =:= "nth") of
                                                    true -> al_nth(1, ArgVals);
                                                    false -> al_car(ArgVals)
                                                end,
                                                State,
                                                xa_gtyp_eval_bi_poly_seq(Hn, Argc, ArgsOrig, ArgVals, State, Dyn)
                                            ) of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    xa_gtyp_eval_bi_poly_map(Hn, Argc, ArgsOrig, ArgVals, State, Dyn)
                                            end
                                    end
                            end
                    end
            end
    end.

%% `eval-bi-poly` answer `res` of a read (`car`/`cdr`/`cadr`/`cddr`, `nth`, `elt`) from the container type `tc`, refused
%% when it is `any` while `tc` owes a negative effect obligation (`xa-gtyp-vecref-neg-chk`), as a heterogeneous
%% `(list 1 pure-g)` does; nil when the bucket did not handle the call.
% local
xa_gtyp_read_neg_chk(Hn, Tc, State, Res) ->
    case (Res =:= nil orelse Res =:= []) of
        true -> nil;
        false -> xa_gtyp_vecref_neg_chk(Hn, Tc, nil, State, Res)
    end.

%% `eval-bi-poly` bucket for `vec-len`/`len`: bare-tagged arguments raise, every other shape resolves to `i64`.
% local
xa_gtyp_eval_bi_poly_vec(Hn, Argc, ArgVals, State, Dyn) ->
    case ((Hn =:= "vec-len") andalso (Argc =:= 1)) of
        true -> T0 = xa_gtyp_deref(al_car(ArgVals), al_car(Dyn)),
        case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "?")) of
            true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to vec-len expected non-nullable vec, got " ++ xa_gtyp_fmt_eval(T0, al_car(Dyn), nil)))));
            false -> case al_truthy(xa_gtyp_is_pvec_type_p(T0)) of
                true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to vec-len expected vec, got " ++ xa_gtyp_fmt_eval(T0, al_car(Dyn), nil)))));
                false -> case (al_truthy(xa_gtyp_no_len_p(T0)) orelse
                    (al_truthy(xa_gtyp_or_p(T0)) andalso al_truthy(xa_gtyp_or_non_vec_p(al_nth(1, T0))))) of
                    true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to vec-len expected vec, got " ++ xa_gtyp_fmt_eval(T0, al_car(Dyn), nil)))));
                    false -> case (al_truthy(xa_gtyp_vec_tp_p(T0)) orelse
                        (is_list(xa_gtyp_tp_ref_kind(T0)) andalso
                            al_truthy(xa_typ_is_struct_p(xa_gtyp_tp_ref_kind(T0)))) orelse
                        (T0 =:= "__err__") orelse
                        ((is_list(T0) andalso T0 =/= []) andalso
                            (al_car(T0) =:= "g") andalso
                            (not al_truthy(xa_str_in(al_nth(1, T0), "list", "pair", "map", "pvec", "future", "pid"))))) of
                        true -> al_cons("i64", Dyn);
                        false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "tp")) of
                            true -> Dyn1 = xa_gtyp_chk_arg_pairs(Hn, ArgVals, ["vec"], State, Dyn),
                            al_cons("i64", Dyn1);
                            false -> case (al_truthy(xa_gtyp_nonvec_known_p(T0)) andalso al_truthy(xa_gtyp_gen_ctx_p(State))) of
                                true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to vec-len expected vec, got " ++ xa_gtyp_fmt_eval(T0, al_car(Dyn), nil)))));
                                false -> al_cons("i64", Dyn)
                            end
                        end
                    end
                end
            end
        end;
        false -> case ((Hn =:= "len") andalso (Argc =:= 1)) of
            true -> T0_1 = xa_gtyp_deref(al_car(ArgVals), al_car(Dyn)),
            case (al_truthy(xa_gtyp_no_len_p(T0_1)) orelse
                (al_truthy(xa_gtyp_or_p(T0_1)) andalso al_truthy(xa_gtyp_or_non_len_p(al_nth(1, T0_1)))) orelse
                (al_truthy(xa_gtyp_nolen_known_p(T0_1)) andalso al_truthy(xa_gtyp_gen_ctx_p(State)))) of
                true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to len expected str, vec, map, slice, or list, got " ++ xa_gtyp_fmt_eval(T0_1, al_car(Dyn), nil)))));
                false -> al_cons("i64", Dyn)
            end;
            false -> nil
        end
    end.

%% `eval-bi-poly` bucket for concurrency ops (`force`, `send`, `monitor`): verifies `(future T)` / `(pid M)` shapes
%% and feeds unknown destinations through unification variables so later calls narrow them.
% local
xa_gtyp_eval_bi_poly_actor(Hn, Argc, ArgVals, State, Dyn) ->
    case ((Hn =:= "force") andalso (Argc =:= 1)) of
        true -> T0 = xa_gtyp_deref(al_car(ArgVals), al_car(Dyn)),
        case ((T0 =:= nil orelse T0 =:= []) orelse (T0 =:= "__err__") orelse (T0 =:= "future")) of
            true -> al_cons(nil, Dyn);
            false -> case (xa_gtyp_tp_ref_kind(T0) =:= "future") of
                true -> xa_gtyp_vecref_neg_chk(
                    Hn,
                    T0,
                    nil,
                    State,
                    al_cons(case al_truthy(al_at(State, 10)) of
                        true -> xa_gtyp_tp_elem(T0, "#v");
                        false -> nil
                    end, Dyn)
                );
                false -> case ((is_list(T0) andalso T0 =/= []) andalso
                    (al_car(T0) =:= "g") andalso
                    (al_nth(1, T0) =:= "future") andalso
                    (xa_list_len(al_nth(2, T0)) =:= 1)) of
                    true -> al_cons(xa_gtyp_resolve_eval(al_car(al_nth(2, T0)), al_car(Dyn), nil), Dyn);
                    false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "uv")) of
                        true -> Gid = al_cdr(Dyn),
                        Uv = ["uv", Gid],
                        Dyn1 = al_cons(al_car(Dyn), (Gid + 1)),
                        Dyn2 = xa_gtyp_chk_arg_pairs(Hn, ArgVals, [["g", "future", [Uv]]], State, Dyn1),
                        al_cons(xa_gtyp_resolve_eval(Uv, al_car(Dyn2), nil), Dyn2);
                        false -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to force expected future, got " ++ xa_gtyp_fmt_eval(T0, al_car(Dyn), nil)))))
                    end
                end
            end
        end;
        false -> case ((Hn =:= "send") andalso (Argc =:= 2)) of
            true -> T0_1 = xa_gtyp_deref(al_nth(0, ArgVals), al_car(Dyn)),
            case ((T0_1 =:= nil orelse T0_1 =:= []) orelse (T0_1 =:= "__err__") orelse (T0_1 =:= "pid")) of
                true -> al_cons(nil, Dyn);
                false -> case ((is_list(T0_1) andalso T0_1 =/= []) andalso (al_car(T0_1) =:= "uv")) of
                    true -> Gid_1 = al_cdr(Dyn),
                    Uv_1 = ["uv", Gid_1],
                    _Th1 = al_cons(al_car(Dyn), (Gid_1 + 1)),
                    _Th2 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(0, ArgVals)], [["g", "pid", [Uv_1]]], State, _Th1),
                    _Th3 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], [Uv_1], State, _Th2),
                    al_cons(nil, _Th3);
                    false -> case ((is_list(T0_1) andalso T0_1 =/= []) andalso
                        (al_car(T0_1) =:= "g") andalso
                        (al_nth(1, T0_1) =:= "pid") andalso
                        (xa_list_len(al_nth(2, T0_1)) =:= 1)) of
                        true -> al_cons(nil, xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], [al_car(al_nth(2, T0_1))], State, Dyn));
                        false -> case (al_truthy(xa_gtyp_or_p(T0_1)) andalso al_truthy(xa_gtyp_all_pid_p(al_nth(1, T0_1)))) of
                            true -> al_cons(nil, xa_gtyp_send_or_msg(al_nth(1, T0_1), al_nth(1, ArgVals), State, Dyn));
                            false -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to send expected pid, got " ++ xa_gtyp_fmt_eval(T0_1, al_car(Dyn), nil)))))
                        end
                    end
                end
            end;
            false -> case ((Hn =:= "monitor") andalso (Argc =:= 1)) of
                true -> T0_2 = xa_gtyp_deref(al_car(ArgVals), al_car(Dyn)),
                case ((T0_2 =:= nil orelse T0_2 =:= []) orelse (T0_2 =:= "__err__") orelse (T0_2 =:= "pid")) of
                    true -> al_cons(nil, Dyn);
                    false -> case ((is_list(T0_2) andalso T0_2 =/= []) andalso (al_car(T0_2) =:= "uv")) of
                        true -> al_cons(nil, Dyn);
                        false -> case ((is_list(T0_2) andalso T0_2 =/= []) andalso
                            (al_car(T0_2) =:= "g") andalso
                            (al_nth(1, T0_2) =:= "pid")) of
                            true -> al_cons(nil, Dyn);
                            false -> case (al_truthy(xa_gtyp_or_p(T0_2)) andalso al_truthy(xa_gtyp_all_pid_p(al_nth(1, T0_2)))) of
                                true -> al_cons(nil, Dyn);
                                false -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to monitor expected pid, got " ++ xa_gtyp_fmt_eval(T0_2, al_car(Dyn), nil)))))
                            end
                        end
                    end
                end;
                false -> nil
            end
        end
    end.

%% `eval-bi-poly` bucket for `list`/`cons`: builds a closed union for a `list`, specializes `cons` into `(list E)`
%% when the tail is a known list (filling bottom slots), otherwise forms `(pair A B)`.
% local
xa_gtyp_eval_bi_poly_cons(Hn, Argc, ArgsOrig, ArgVals, State, Dyn) ->
    case (Hn =:= "list") of
        true -> case (ArgVals =:= nil orelse ArgVals =:= []) of
            true -> al_cons("nil", Dyn);
            false ->
                Jr = xa_gtyp_join_list(ArgVals, Dyn, al_at(State, 10)),
                Jt = al_car(Jr),
                Dyn1 = al_cdr(Jr),
                case (Jt =:= "__het__") of
                    true -> Sub1 = al_car(Dyn1),
                    Hl = xa_gtyp_mk_het_list(ArgVals, Sub1),
                    case (al_truthy(al_at(State, 10)) andalso
                        al_null(xa_nth_safe(2, Hl)) andalso
                        al_truthy(xa_gtyp_any_fn_p(ArgVals, Sub1)) andalso
                        al_null(xa_gtyp_any_tp_p(ArgVals, Sub1))) of
                        true -> al_cons(["g", "list", [xa_gtyp_mk_or(xa_gtyp_resolve_list(ArgVals, Sub1, nil))]], Dyn1);
                        false -> al_cons(Hl, Dyn1)
                    end;
                    false -> case (Jt =:= "__err__") of
                        true -> Gid = al_cdr(Dyn1),
                        [["g", "list", [["uv", Gid]]] | al_cons(al_car(Dyn1), (Gid + 1))];
                        false -> case (Jt =:= nil orelse Jt =:= []) of
                            true -> al_cons("list", Dyn1);
                            false -> al_cons(["g", "list", [Jt]], Dyn1)
                        end
                    end
                end
        end;
        false -> case ((Hn =:= "cons") andalso (Argc =:= 2)) of
            true -> xa_gtyp_eval_bi_cons_arm(ArgsOrig, ArgVals, State, Dyn);
            false -> nil
        end
    end.

%% `cons` arm helper: keeps the `(list E)` shape when consing onto a known list (filling `E`'s bottoms from the head,
%% and strict-joining typed pids when compatible), and otherwise synthesizes `(pair A B)`.
% local
xa_gtyp_eval_bi_cons_arm(ArgsOrig, ArgVals, State, Dyn) ->
    Ta0 = xa_gtyp_deref_raw(al_nth(0, ArgVals), al_car(Dyn)),
    Ta = xa_gtyp_strip_vec_tp(Ta0),
    Tb = xa_gtyp_deref_raw(al_nth(1, ArgVals), al_car(Dyn)),
    case (al_truthy(xa_gtyp_lit_nil_p(al_nth(1, ArgsOrig))) orelse (Tb =:= "nil")) of
        true -> case ((Ta =:= nil orelse Ta =:= []) orelse (Ta =:= "__err__")) of
            true -> al_cons("pair", Dyn);
            false -> al_cons(["g", "pair", [Ta, "nil"]], Dyn)
        end;
        false -> case ((is_list(Tb) andalso Tb =/= []) andalso
            (al_car(Tb) =:= "g") andalso
            (al_nth(1, Tb) =:= "list") andalso
            (xa_list_len(al_nth(2, Tb)) =:= 1)) of
            true -> Eb = xa_gtyp_deref(al_car(al_nth(2, Tb)), al_car(Dyn)),
            Sp = al_at(State, 10),
            case al_truthy(xa_gtyp_ja_wash_p(Ta, al_car(al_nth(2, Tb)), al_car(Dyn))) of
                true -> al_cons(["g", "pair", [Ta, Tb]], Dyn);
                false -> case (al_truthy(Sp) andalso
                    (al_truthy(xa_gtyp_type_has_typed_pid_p(Ta, al_car(Dyn))) orelse
                        al_truthy(xa_gtyp_type_has_typed_pid_p(Eb, al_car(Dyn)))) andalso
                    al_truthy(al_car(xa_gtyp_compat_one(Ta0, xa_gtyp_bot_exp(Ta, al_car(al_nth(2, Tb)), al_car(Dyn)), Dyn)))) of
                    true -> Jr = xa_gtyp_join_list([Ta, Eb], Dyn, true),
                    case (al_null(al_car(Jr)) orelse (al_car(Jr) =:= "__het__")) of
                        true -> al_cons(["g", "pair", [Ta, Tb]], Dyn);
                        false -> al_cons(["g", "list", [al_car(Jr)]], al_cdr(Jr))
                    end;
                    false -> Ur = xa_gtyp_compat_one(Ta0, xa_gtyp_bot_exp(Ta, al_car(al_nth(2, Tb)), al_car(Dyn)), Dyn),
                    case al_truthy(al_car(Ur)) of
                        true ->
                            Dyn1 = al_cdr(Ur),
                            Rt = xa_gtyp_resolve_eval(Tb, al_car(Dyn1), nil),
                            al_cons(case al_truthy(xa_gtyp_lit_bot_p(Rt)) of
    true -> ["g", "list", [xa_gtyp_bot_keep(Ta, al_car(al_nth(2, Rt)), al_car(Dyn1))]];
    false -> Rt
end, Dyn1);
                        false -> al_cons(["g", "pair", [Ta, Tb]], Dyn)
                    end
                end
            end;
            false -> al_cons(["g", "pair", [Ta, Tb]], Dyn)
        end
    end.

%% `eval-bi-poly` bucket for `car`/`cdr`/`cadr`/`cddr`: shared pair/list projection semantics with `opt`-aware wrap
%% and gen-ctx strict-type errors for statically non-pair arguments.
% local
xa_gtyp_eval_bi_poly_cxr(Hn, Argc, ArgVals, State, Dyn) ->
    case ((Hn =:= "car") andalso (Argc =:= 1)) of
        true -> Subst = al_car(Dyn),
        T0 = xa_gtyp_deref(al_car(ArgVals), Subst),
        Uw = xa_gtyp_unwrap_opt_loop(T0, Subst, nil),
        Base = al_car(Uw),
        Optp = al_cdr(Uw),
        case ((Base =:= "nil") orelse (xa_gtyp_tp_ref_kind(Base) =:= "nil")) of
            true -> al_cons("nil", Dyn);
            false -> case (xa_gtyp_tp_ref_kind(Base) =:= "pair") of
                true -> al_cons(case al_truthy(al_at(State, 10)) of
    true -> xa_gtyp_opt_res(xa_gtyp_tp_elem(Base, "#0"), Optp, Subst);
    false -> nil
end, Dyn);
                false -> case ((is_list(Base) andalso Base =/= []) andalso
                    (al_car(Base) =:= "g") andalso
                    (al_nth(1, Base) =:= "pair") andalso
                    (xa_list_len(al_nth(2, Base)) =:= 2)) of
                    true -> al_cons(xa_gtyp_opt_res(al_nth(0, al_nth(2, Base)), Optp, Subst), Dyn);
                    false -> case ((is_list(Base) andalso Base =/= []) andalso
                        (al_car(Base) =:= "g") andalso
                        (al_nth(1, Base) =:= "list") andalso
                        (xa_list_len(al_nth(2, Base)) =:= 1)) of
                        true -> al_cons(xa_gtyp_opt_res(al_nth(0, al_nth(2, Base)), Optp, Subst), Dyn);
                        false -> case ((is_list(Base) andalso Base =/= []) andalso
                            (al_car(Base) =:= "h") andalso
                            (al_nth(1, Base) =:= "list")) of
                            true -> xa_gtyp_hlist_car_res(Base, Optp, State, Dyn);
                            false -> case (al_truthy(xa_gtyp_non_pair_p(Base)) andalso
                                ((not al_null(xa_sb_has_p(" ?has_gen", al_at(State, 3)))) orelse
                                    (not al_null(xa_sb_get_val(al_at(State, 0), al_at(State, 2)))) orelse
                                    (not al_null(xa_sb_get_val((" ?gfn:" ++ al_at(State, 0)), al_at(State, 3)))))) of
                                true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to car expected pair/list, got " ++ xa_gtyp_fmt_eval(T0, Subst, nil)))));
                                false -> al_cons(nil, Dyn)
                            end
                        end
                    end
                end
            end
        end;
        false -> case ((Hn =:= "cdr") andalso (Argc =:= 1)) of
            true -> Subst_1 = al_car(Dyn),
            T0_1 = xa_gtyp_deref(al_car(ArgVals), Subst_1),
            Uw_1 = xa_gtyp_unwrap_opt_loop(T0_1, Subst_1, nil),
            Base_1 = al_car(Uw_1),
            Optp_1 = al_cdr(Uw_1),
            case ((Base_1 =:= "nil") orelse (xa_gtyp_tp_ref_kind(Base_1) =:= "nil")) of
                true -> al_cons("nil", Dyn);
                false -> case (xa_gtyp_tp_ref_kind(Base_1) =:= "pair") of
                    true -> al_cons(case al_truthy(al_at(State, 10)) of
    true -> xa_gtyp_opt_res(xa_gtyp_tp_elem(Base_1, "#1"), Optp_1, Subst_1);
    false -> nil
end, Dyn);
                    false -> case ((is_list(Base_1) andalso Base_1 =/= []) andalso
                        (al_car(Base_1) =:= "g") andalso
                        (al_nth(1, Base_1) =:= "pair") andalso
                        (xa_list_len(al_nth(2, Base_1)) =:= 2)) of
                        true -> al_cons(xa_gtyp_opt_res(al_nth(1, al_nth(2, Base_1)), Optp_1, Subst_1), Dyn);
                        false -> case ((is_list(Base_1) andalso Base_1 =/= []) andalso
                            (al_car(Base_1) =:= "g") andalso
                            (al_nth(1, Base_1) =:= "list") andalso
                            (xa_list_len(al_nth(2, Base_1)) =:= 1)) of
                            true -> al_cons(xa_gtyp_opt_res(Base_1, Optp_1, Subst_1), Dyn);
                            false -> case al_truthy(xa_gtyp_hlist_cdr_keep_p(Base_1, State, Subst_1)) of
                                true -> al_cons(xa_gtyp_opt_res(Base_1, Optp_1, Subst_1), Dyn);
                                false -> case (al_truthy(xa_gtyp_non_pair_p(Base_1)) andalso
                                    ((not al_null(xa_sb_has_p(" ?has_gen", al_at(State, 3)))) orelse
                                        (not al_null(xa_sb_get_val(al_at(State, 0), al_at(State, 2)))) orelse
                                        (not al_null(xa_sb_get_val((" ?gfn:" ++ al_at(State, 0)), al_at(State, 3)))))) of
                                    true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to cdr expected pair/list, got " ++ xa_gtyp_fmt_eval(T0_1, Subst_1, nil)))));
                                    false -> al_cons(nil, Dyn)
                                end
                            end
                        end
                    end
                end
            end;
            false -> case ((Hn =:= "cadr") andalso (Argc =:= 1)) of
                true -> Subst_2 = al_car(Dyn),
                T0_2 = xa_gtyp_deref(al_car(ArgVals), Subst_2),
                Uw_2 = xa_gtyp_unwrap_opt_loop(T0_2, Subst_2, nil),
                Base_2 = al_car(Uw_2),
                Optp_2 = al_cdr(Uw_2),
                case ((Base_2 =:= "nil") orelse (xa_gtyp_tp_ref_kind(Base_2) =:= "nil")) of
                    true -> al_cons("nil", Dyn);
                    false -> case (xa_gtyp_tp_ref_kind(Base_2) =:= "pair") of
                        true -> al_cons(case al_truthy(al_at(State, 10)) of
    true -> xa_gtyp_opt_res(xa_gtyp_tp_elem(Base_2, "#1#0"), Optp_2, Subst_2);
    false -> nil
end, Dyn);
                        false -> case ((is_list(Base_2) andalso Base_2 =/= []) andalso
                            (al_car(Base_2) =:= "g") andalso
                            (al_nth(1, Base_2) =:= "list") andalso
                            (xa_list_len(al_nth(2, Base_2)) =:= 1)) of
                            true -> al_cons(xa_gtyp_opt_res(al_nth(0, al_nth(2, Base_2)), Optp_2, Subst_2), Dyn);
                            false -> case ((is_list(Base_2) andalso Base_2 =/= []) andalso
                                (al_car(Base_2) =:= "h") andalso
                                (al_nth(1, Base_2) =:= "list")) of
                                true -> xa_gtyp_hlist_car_res(Base_2, Optp_2, State, Dyn);
                                false -> case ((is_list(Base_2) andalso Base_2 =/= []) andalso
                                    (al_car(Base_2) =:= "g") andalso
                                    (al_nth(1, Base_2) =:= "pair") andalso
                                    (xa_list_len(al_nth(2, Base_2)) =:= 2)) of
                                    true -> Bw = xa_gtyp_unwrap_opt_loop(al_nth(1, al_nth(2, Base_2)), Subst_2, Optp_2),
                                    Tb = al_car(Bw),
                                    Opt2 = al_cdr(Bw),
                                    case ((Tb =:= "nil") orelse (xa_gtyp_tp_ref_kind(Tb) =:= "nil")) of
                                        true -> al_cons("nil", Dyn);
                                        false -> case (xa_gtyp_tp_ref_kind(Tb) =:= "pair") of
                                            true -> al_cons(case al_truthy(al_at(State, 10)) of
    true -> xa_gtyp_opt_res(xa_gtyp_tp_elem(Tb, "#0"), Opt2, Subst_2);
    false -> nil
end, Dyn);
                                            false -> case ((is_list(Tb) andalso Tb =/= []) andalso
                                                (al_car(Tb) =:= "g") andalso
                                                (al_nth(1, Tb) =:= "pair") andalso
                                                (xa_list_len(al_nth(2, Tb)) =:= 2)) of
                                                true -> al_cons(xa_gtyp_opt_res(al_nth(0, al_nth(2, Tb)), Opt2, Subst_2), Dyn);
                                                false -> case ((is_list(Tb) andalso Tb =/= []) andalso
                                                    (al_car(Tb) =:= "g") andalso
                                                    (al_nth(1, Tb) =:= "list") andalso
                                                    (xa_list_len(al_nth(2, Tb)) =:= 1)) of
                                                    true -> al_cons(xa_gtyp_opt_res(al_nth(0, al_nth(2, Tb)), Opt2, Subst_2), Dyn);
                                                    false -> case (al_truthy(xa_gtyp_non_pair_p(Tb)) andalso
                                                        ((not al_null(xa_sb_has_p(" ?has_gen", al_at(State, 3)))) orelse
                                                            (not al_null(xa_sb_get_val(al_at(State, 0), al_at(State, 2)))) orelse
                                                            (not al_null(xa_sb_get_val((" ?gfn:" ++ al_at(State, 0)), al_at(State, 3)))))) of
                                                        true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to cadr expected pair/list, got " ++ xa_gtyp_fmt_eval(T0_2, Subst_2, nil)))));
                                                        false -> al_cons(nil, Dyn)
                                                    end
                                                end
                                            end
                                        end
                                    end;
                                    false -> case (al_truthy(xa_gtyp_non_pair_p(Base_2)) andalso
                                        ((not al_null(xa_sb_has_p(" ?has_gen", al_at(State, 3)))) orelse
                                            (not al_null(xa_sb_get_val(al_at(State, 0), al_at(State, 2)))) orelse
                                            (not al_null(xa_sb_get_val((" ?gfn:" ++ al_at(State, 0)), al_at(State, 3)))))) of
                                        true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to cadr expected pair/list, got " ++ xa_gtyp_fmt_eval(T0_2, Subst_2, nil)))));
                                        false -> al_cons(nil, Dyn)
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> case ((Hn =:= "cddr") andalso (Argc =:= 1)) of
                    true -> Subst_3 = al_car(Dyn),
                    T0_3 = xa_gtyp_deref(al_car(ArgVals), Subst_3),
                    Uw_3 = xa_gtyp_unwrap_opt_loop(T0_3, Subst_3, nil),
                    Base_3 = al_car(Uw_3),
                    Optp_3 = al_cdr(Uw_3),
                    case ((Base_3 =:= "nil") orelse (xa_gtyp_tp_ref_kind(Base_3) =:= "nil")) of
                        true -> al_cons("nil", Dyn);
                        false -> case (xa_gtyp_tp_ref_kind(Base_3) =:= "pair") of
                            true -> al_cons(case al_truthy(al_at(State, 10)) of
    true -> xa_gtyp_opt_res(xa_gtyp_tp_elem(Base_3, "#1#1"), Optp_3, Subst_3);
    false -> nil
end, Dyn);
                            false -> case ((is_list(Base_3) andalso Base_3 =/= []) andalso
                                (al_car(Base_3) =:= "g") andalso
                                (al_nth(1, Base_3) =:= "list") andalso
                                (xa_list_len(al_nth(2, Base_3)) =:= 1)) of
                                true -> al_cons(xa_gtyp_opt_res(Base_3, Optp_3, Subst_3), Dyn);
                                false -> case al_truthy(xa_gtyp_hlist_cdr_keep_p(Base_3, State, Subst_3)) of
                                    true -> al_cons(xa_gtyp_opt_res(Base_3, Optp_3, Subst_3), Dyn);
                                    false -> case ((is_list(Base_3) andalso Base_3 =/= []) andalso
                                        (al_car(Base_3) =:= "g") andalso
                                        (al_nth(1, Base_3) =:= "pair") andalso
                                        (xa_list_len(al_nth(2, Base_3)) =:= 2)) of
                                        true -> Bw_1 = xa_gtyp_unwrap_opt_loop(al_nth(1, al_nth(2, Base_3)), Subst_3, Optp_3),
                                        Tb_1 = al_car(Bw_1),
                                        Opt2_1 = al_cdr(Bw_1),
                                        case ((Tb_1 =:= "nil") orelse (xa_gtyp_tp_ref_kind(Tb_1) =:= "nil")) of
                                            true -> al_cons("nil", Dyn);
                                            false -> case (xa_gtyp_tp_ref_kind(Tb_1) =:= "pair") of
                                                true -> al_cons(case al_truthy(al_at(State, 10)) of
    true -> xa_gtyp_opt_res(xa_gtyp_tp_elem(Tb_1, "#1"), Opt2_1, Subst_3);
    false -> nil
end, Dyn);
                                                false -> case ((is_list(Tb_1) andalso Tb_1 =/= []) andalso
                                                    (al_car(Tb_1) =:= "g") andalso
                                                    (al_nth(1, Tb_1) =:= "pair") andalso
                                                    (xa_list_len(al_nth(2, Tb_1)) =:= 2)) of
                                                    true -> al_cons(xa_gtyp_opt_res(al_nth(1, al_nth(2, Tb_1)), Opt2_1, Subst_3), Dyn);
                                                    false -> case ((is_list(Tb_1) andalso Tb_1 =/= []) andalso
                                                        (al_car(Tb_1) =:= "g") andalso
                                                        (al_nth(1, Tb_1) =:= "list") andalso
                                                        (xa_list_len(al_nth(2, Tb_1)) =:= 1)) of
                                                        true -> al_cons(xa_gtyp_opt_res(Tb_1, Opt2_1, Subst_3), Dyn);
                                                        false -> case (al_truthy(xa_gtyp_non_pair_p(Tb_1)) andalso
                                                            ((not al_null(xa_sb_has_p(" ?has_gen", al_at(State, 3)))) orelse
                                                                (not al_null(xa_sb_get_val(al_at(State, 0), al_at(State, 2)))) orelse
                                                                (not al_null(xa_sb_get_val((" ?gfn:" ++ al_at(State, 0)), al_at(State, 3)))))) of
                                                            true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to cddr expected pair/list, got " ++ xa_gtyp_fmt_eval(T0_3, Subst_3, nil)))));
                                                            false -> al_cons(nil, Dyn)
                                                        end
                                                    end
                                                end
                                            end
                                        end;
                                        false -> case (al_truthy(xa_gtyp_non_pair_p(Base_3)) andalso
                                            ((not al_null(xa_sb_has_p(" ?has_gen", al_at(State, 3)))) orelse
                                                (not al_null(xa_sb_get_val(al_at(State, 0), al_at(State, 2)))) orelse
                                                (not al_null(xa_sb_get_val((" ?gfn:" ++ al_at(State, 0)), al_at(State, 3)))))) of
                                            true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to cddr expected pair/list, got " ++ xa_gtyp_fmt_eval(T0_3, Subst_3, nil)))));
                                            false -> al_cons(nil, Dyn)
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

%% `eval-bi-poly` bucket for `caar`/`cdar` and rigid-tp `assoc`/`member`: preserves opaque derived element types
%% under `--strict-types` so narrowed rigid pair/list parameters never erase to `any`.
% local
xa_gtyp_eval_bi_poly_caar(Hn, Argc, ArgVals, State, Dyn) ->
    case (((Hn =:= "caar") orelse (Hn =:= "cdar")) andalso (Argc =:= 1)) of
        true -> Subst = al_car(Dyn),
        T0 = xa_gtyp_deref(al_car(ArgVals), Subst),
        Uw = xa_gtyp_unwrap_opt_loop(T0, Subst, nil),
        Base = al_car(Uw),
        Optp = al_cdr(Uw),
        IsCaar = (Hn =:= "caar"),
        case ((Base =:= "nil") orelse (xa_gtyp_tp_ref_kind(Base) =:= "nil")) of
            true -> al_cons("nil", Dyn);
            false -> case (xa_gtyp_tp_ref_kind(Base) =:= "pair") of
                true -> al_cons(case al_truthy(al_at(State, 10)) of
    true ->
        xa_gtyp_opt_res(
            xa_gtyp_tp_elem(
                Base,
                case al_truthy(IsCaar) of
                    true -> "#0#0";
                    false -> "#0#1"
                end
            ),
            Optp,
            Subst
        );
    false -> nil
end, Dyn);
                false -> case ((is_list(Base) andalso Base =/= []) andalso
                    (al_car(Base) =:= "g") andalso
                    (((al_nth(1, Base) =:= "list") andalso (xa_list_len(al_nth(2, Base)) =:= 1)) orelse
                        ((al_nth(1, Base) =:= "pair") andalso (xa_list_len(al_nth(2, Base)) =:= 2)))) of
                    true -> Aw = xa_gtyp_unwrap_opt_loop(al_nth(0, al_nth(2, Base)), Subst, Optp),
                    Ta = al_car(Aw),
                    Opt2 = al_cdr(Aw),
                    case ((Ta =:= "nil") orelse (xa_gtyp_tp_ref_kind(Ta) =:= "nil")) of
                        true -> al_cons("nil", Dyn);
                        false -> case (xa_gtyp_tp_ref_kind(Ta) =:= "pair") of
                            true -> al_cons(case al_truthy(al_at(State, 10)) of
    true ->
        xa_gtyp_opt_res(
            xa_gtyp_tp_elem(
                Ta,
                case al_truthy(IsCaar) of
                    true -> "#0";
                    false -> "#1"
                end
            ),
            Opt2,
            Subst
        );
    false -> nil
end, Dyn);
                            false -> case ((is_list(Ta) andalso Ta =/= []) andalso
                                (al_car(Ta) =:= "g") andalso
                                (al_nth(1, Ta) =:= "pair") andalso
                                (xa_list_len(al_nth(2, Ta)) =:= 2)) of
                                true -> al_cons(xa_gtyp_opt_res(
    al_nth(case al_truthy(IsCaar) of
        true -> 0;
        false -> 1
    end, al_nth(2, Ta)),
    Opt2,
    Subst
), Dyn);
                                false -> case ((is_list(Ta) andalso Ta =/= []) andalso
                                    (al_car(Ta) =:= "g") andalso
                                    (al_nth(1, Ta) =:= "list") andalso
                                    (xa_list_len(al_nth(2, Ta)) =:= 1)) of
                                    true -> al_cons(xa_gtyp_opt_res(
    case al_truthy(IsCaar) of
        true -> al_nth(0, al_nth(2, Ta));
        false -> Ta
    end,
    Opt2,
    Subst
), Dyn);
                                    false -> case (al_truthy(xa_gtyp_non_pair_p(Ta)) andalso
                                        ((not al_null(xa_sb_has_p(" ?has_gen", al_at(State, 3)))) orelse
                                            (not al_null(xa_sb_get_val(al_at(State, 0), al_at(State, 2)))) orelse
                                            (not al_null(xa_sb_get_val((" ?gfn:" ++ al_at(State, 0)), al_at(State, 3)))))) of
                                        true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Hn ++ (" expected nested pair/list, got " ++ xa_gtyp_fmt_eval(T0, Subst, nil)))))));
                                        false -> al_cons(nil, Dyn)
                                    end
                                end
                            end
                        end
                    end;
                    false -> case (al_truthy(xa_gtyp_non_pair_p(Base)) andalso
                        ((not al_null(xa_sb_has_p(" ?has_gen", al_at(State, 3)))) orelse
                            (not al_null(xa_sb_get_val(al_at(State, 0), al_at(State, 2)))) orelse
                            (not al_null(xa_sb_get_val((" ?gfn:" ++ al_at(State, 0)), al_at(State, 3)))))) of
                        true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Hn ++ (" expected pair/list, got " ++ xa_gtyp_fmt_eval(T0, Subst, nil)))))));
                        false -> al_cons(nil, Dyn)
                    end
                end
            end
        end;
        false -> case (((Hn =:= "assoc") orelse (Hn =:= "member")) andalso (Argc =:= 2)) of
            true -> xa_gtyp_eval_assoc_member(Hn, xa_gtyp_deref(al_nth(1, ArgVals), al_car(Dyn)), State, Dyn);
            false -> nil
        end
    end.

%% `eval-bi-poly` bucket for sequence ops (`nth`, `elt`, `reverse`, `append`): carries indexed element types, tuples
%% delegate to `vecref`, and reverse keeps the full list shape.
% local
xa_gtyp_eval_bi_poly_seq(Hn, Argc, ArgsOrig, ArgVals, State, Dyn) ->
    case ((Hn =:= "nth") andalso (Argc =:= 2)) of
        true -> T1 = xa_gtyp_deref(al_nth(1, ArgVals), al_car(Dyn)),
        case ((is_list(T1) andalso T1 =/= []) andalso
            (al_car(T1) =:= "g") andalso
            (al_nth(1, T1) =:= "list") andalso
            (xa_list_len(al_nth(2, T1)) =:= 1)) of
            true -> Dyn1 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(0, ArgVals)], ["i64"], State, Dyn),
            al_cons(xa_gtyp_resolve_eval(al_car(al_nth(2, T1)), al_car(Dyn1), nil), Dyn1);
            false -> case ((is_list(T1) andalso T1 =/= []) andalso
                (al_car(T1) =:= "g") andalso
                (al_nth(1, T1) =:= "pair") andalso
                (xa_list_len(al_nth(2, T1)) =:= 2)) of
                true -> Dyn1_1 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(0, ArgVals)], ["i64"], State, Dyn),
                xa_gtyp_pair_nth(al_car(ArgsOrig), T1, State, Dyn1_1);
                false -> case ((T1 =:= "nil") orelse (xa_gtyp_tp_ref_kind(T1) =:= "nil")) of
                    true -> Dyn1_2 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(0, ArgVals)], ["i64"], State, Dyn),
                    al_cons("nil", Dyn1_2);
                    false -> case ((is_list(T1) andalso T1 =/= []) andalso
                        (al_car(T1) =:= "h") andalso
                        (al_nth(1, T1) =:= "list")) of
                        true -> Dyn1_3 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(0, ArgVals)], ["i64"], State, Dyn),
                        xa_gtyp_hlist_elem(xa_nth_safe(2, T1), State, Dyn1_3);
                        false -> Gid = al_cdr(Dyn),
                        Uv = ["uv", Gid],
                        Dyn1_4 = al_cons(al_car(Dyn), (Gid + 1)),
                        Dyn2 = xa_gtyp_chk_arg_pairs(Hn, ArgVals, ["i64", ["g", "list", [Uv]]], State, Dyn1_4),
                        Rt = xa_gtyp_resolve_eval(Uv, al_car(Dyn2), nil),
                        al_cons(xa_gtyp_own_uv_or_nil(Rt, Gid), Dyn2)
                    end
                end
            end
        end;
        false -> case ((Hn =:= "elt") andalso (Argc =:= 2)) of
            true -> T0 = xa_gtyp_deref(al_nth(0, ArgVals), al_car(Dyn)),
            case ((is_list(T0) andalso T0 =/= []) andalso
                (al_car(T0) =:= "g") andalso
                (xa_list_len(al_nth(2, T0)) =:= 1) andalso
                ((al_nth(1, T0) =:= "list") orelse (al_nth(1, T0) =:= "vec"))) of
                true -> Dyn1_5 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], ["i64"], State, Dyn),
                al_cons(xa_gtyp_resolve_eval(al_car(al_nth(2, T0)), al_car(Dyn1_5), nil), Dyn1_5);
                false -> case ((is_list(T0) andalso T0 =/= []) andalso
                    (al_car(T0) =:= "g") andalso
                    (al_nth(1, T0) =:= "pair") andalso
                    (xa_list_len(al_nth(2, T0)) =:= 2)) of
                    true -> Dyn1_6 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], ["i64"], State, Dyn),
                    xa_gtyp_pair_nth(al_nth(1, ArgsOrig), T0, State, Dyn1_6);
                    false -> case ((is_list(T0) andalso T0 =/= []) andalso
                        (al_car(T0) =:= "h") andalso
                        ((al_nth(1, T0) =:= "list") orelse (al_nth(1, T0) =:= "vec"))) of
                        true -> Dyn1_7 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], ["i64"], State, Dyn),
                        Idx = al_nth(1, ArgsOrig),
                        Lits = xa_nth_safe(2, T0),
                        case ((al_nth(1, T0) =:= "vec") andalso
                            (is_list(Lits) andalso Lits =/= []) andalso
                            is_number(Idx) andalso
                            (not is_float(Idx))) of
                            true -> N = xa_list_len(Lits),
                            Ridx = case (Idx < 0) of
                                true -> (N + Idx);
                                false -> Idx
                            end,
                            case ((Ridx >= 0) andalso (Ridx < N)) of
                                true -> al_cons(xa_gtyp_resolve_eval(al_nth(Ridx, Lits), al_car(Dyn1_7), nil), Dyn1_7);
                                false -> xa_gtyp_vecref_het_dyn(Lits, State, Dyn1_7)
                            end;
                            false -> case (al_nth(1, T0) =:= "list") of
                                true -> xa_gtyp_hlist_elem(Lits, State, Dyn1_7);
                                false -> xa_gtyp_vecref_het_dyn(Lits, State, Dyn1_7)
                            end
                        end;
                        false -> case ((T0 =:= "str") orelse (xa_gtyp_tp_ref_kind(T0) =:= "str")) of
                            true -> Dyn1_8 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], ["i64"], State, Dyn),
                            al_cons("str", Dyn1_8);
                            false -> case (xa_gtyp_tp_ref_kind(T0) =:= "nil") of
                                true -> Dyn1_9 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], ["i64"], State, Dyn),
                                al_cons("nil", Dyn1_9);
                                false -> case al_truthy(xa_str_in(xa_gtyp_tp_ref_kind(T0), "vec", "pair")) of
                                    true -> Dyn1_10 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], ["i64"], State, Dyn),
                                    al_cons(case al_truthy(al_at(State, 10)) of
    true -> xa_gtyp_tp_elem(T0, "#e");
    false -> nil
end, Dyn1_10);
                                    false -> case (((is_list(T0) andalso T0 =/= []) andalso
                                            (al_car(T0) =:= "g") andalso
                                            (al_nth(1, T0) =:= "tuple")) orelse
                                        al_truthy(xa_gtyp_nom_struct_or_adt_p(T0))) of
                                        true -> xa_gtyp_eval_vecref("at", ArgsOrig, ArgVals, [nil], State, Dyn);
                                        false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "?")) of
                                            true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to elt expected non-nullable sequence, got " ++ xa_gtyp_fmt_eval(T0, al_car(Dyn), nil)))));
                                            false -> case (al_truthy(xa_gtyp_is_pvec_type_p(T0)) orelse
                                                (T0 =:= "map") orelse
                                                (al_truthy(xa_gtyp_scalar_str_p(T0)) andalso (not (T0 =:= "str")) andalso (not (T0 =:= "nil"))) orelse
                                                ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "fn")) orelse
                                                ((is_list(T0) andalso T0 =/= []) andalso
                                                    (al_car(T0) =:= "tp") andalso
                                                    (not al_truthy(xa_str_in(xa_gtyp_tp_ref_kind(T0), "vec", "str", "pair", "nil")))) orelse
                                                (al_truthy(xa_gtyp_or_p(T0)) andalso al_truthy(xa_gtyp_or_non_idx_p(al_nth(1, T0)))) orelse
                                                ((is_list(T0) andalso T0 =/= []) andalso
                                                    ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m")) andalso
                                                    ((al_nth(1, T0) =:= "map") orelse (al_nth(1, T0) =:= "future")))) of
                                                true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to elt expected sequence, got " ++ xa_gtyp_fmt_eval(T0, al_car(Dyn), nil)))));
                                                false -> Dyn1_11 = xa_gtyp_chk_arg_pairs(Hn, [al_nth(1, ArgVals)], ["i64"], State, Dyn),
                                                al_cons(nil, Dyn1_11)
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end;
            false -> case ((Hn =:= "reverse") andalso (Argc =:= 1)) of
                true -> T0_1 = xa_gtyp_deref(al_car(ArgVals), al_car(Dyn)),
                case ((T0_1 =:= "nil") orelse (xa_gtyp_tp_ref_kind(T0_1) =:= "nil")) of
                    true -> al_cons("nil", Dyn);
                    false -> case (xa_gtyp_tp_ref_kind(T0_1) =:= "pair") of
                        true -> al_cons(xa_gtyp_tp_derived(T0_1, "#rev", "pair"), Dyn);
                        false -> case ((is_list(T0_1) andalso T0_1 =/= []) andalso
                            (al_car(T0_1) =:= "g") andalso
                            (al_nth(1, T0_1) =:= "list") andalso
                            (xa_list_len(al_nth(2, T0_1)) =:= 1)) of
                            true -> al_cons(T0_1, Dyn);
                            false -> case ((is_list(T0_1) andalso T0_1 =/= []) andalso
                                (al_car(T0_1) =:= "g") andalso
                                (al_nth(1, T0_1) =:= "pair") andalso
                                (xa_list_len(al_nth(2, T0_1)) =:= 2)) of
                                true -> xa_gtyp_reverse_pair(T0_1, State, Dyn);
                                false -> case ((is_list(T0_1) andalso T0_1 =/= []) andalso
                                    (al_car(T0_1) =:= "h") andalso
                                    (al_nth(1, T0_1) =:= "list")) of
                                    true -> al_cons(T0_1, Dyn);
                                    false -> al_cons(nil, Dyn)
                                end
                            end
                        end
                    end
                end;
                false -> case (Hn =:= "append") of
                    true -> _Ok = xa_gtyp_chk_append_args(ArgVals, State, al_car(Dyn)),
                    xa_gtyp_eval_append(ArgVals, Dyn, al_at(State, 10));
                    false -> nil
                end
            end
        end
    end.

%% `eval-bi-poly` bucket for `map` ops (make-map/map, map-put, map-get/get, map-has/has, map-del/del, map-keys,
%% map-merge, map-from-pairs): generic unification with k/v uvars seeded on unknown destinations.
% local
xa_gtyp_eval_bi_poly_map(Hn, Argc, ArgsOrig, ArgVals, State, Dyn) ->
    case (((Hn =:= "make-map") orelse (Hn =:= "map")) andalso (Argc =:= 0)) of
        true -> Gid = al_cdr(Dyn),
        [["m", "map", [["uv", Gid], ["uv", (Gid + 1)]]] | al_cons(al_car(Dyn), (Gid + 2))];
        false -> case ((Hn =:= "map-put") andalso (Argc =:= 3)) of
            true -> Tm = xa_gtyp_deref(al_nth(0, ArgVals), al_car(Dyn)),
            case ((Tm =:= nil orelse Tm =:= []) orelse (Tm =:= "map")) of
                true -> xa_gtyp_upd_keep_neg(Hn, al_cdr(ArgVals), al_cons("map", Dyn), State);
                false -> case (xa_gtyp_tp_ref_kind(Tm) =:= "map") of
                    true -> xa_gtyp_upd_keep_neg(Hn, al_cdr(ArgVals), al_cons(xa_gtyp_tp_derived(Tm, "#p", "map"), Dyn), State);
                    false -> case ((is_list(Tm) andalso Tm =/= []) andalso
                        (al_car(Tm) =:= "m") andalso
                        (al_nth(1, Tm) =:= "map") andalso
                        (xa_list_len(al_nth(2, Tm)) =:= 2)) of
                        true -> xa_gtyp_put_inferred_map_chk(Hn, al_nth(2, Tm), al_nth(1, ArgVals), al_nth(2, ArgVals), State, Dyn);
                        false -> Gid_1 = al_cdr(Dyn),
                        Uk = ["uv", Gid_1],
                        Uv = ["uv", (Gid_1 + 1)],
                        Mexp = ["g", "map", [Uk, Uv]],
                        Dyn1 = al_cons(al_car(Dyn), (Gid_1 + 2)),
                        Dyn2 = xa_gtyp_chk_arg_pairs(Hn, ArgVals, [Mexp, Uk, Uv], State, Dyn1),
                        al_cons(xa_gtyp_resolve_eval(Mexp, al_car(Dyn2), nil), Dyn2)
                    end
                end
            end;
            false -> case (((Hn =:= "map-get") orelse (Hn =:= "get")) andalso (Argc =:= 2)) of
                true -> Tm_1 = xa_gtyp_deref(al_nth(0, ArgVals), al_car(Dyn)),
                case (xa_gtyp_tp_ref_kind(Tm_1) =:= "map") of
                    true -> xa_gtyp_vecref_neg_chk(
                        Hn,
                        Tm_1,
                        nil,
                        State,
                        al_cons(case al_truthy(al_at(State, 10)) of
                            true -> xa_gtyp_tp_elem(Tm_1, "#v");
                            false -> nil
                        end, Dyn)
                    );
                    false -> case ((is_list(Tm_1) andalso Tm_1 =/= []) andalso
                        (al_car(Tm_1) =:= "m") andalso
                        (al_nth(1, Tm_1) =:= "map") andalso
                        (xa_list_len(al_nth(2, Tm_1)) =:= 2)) of
                        true -> Mk0 = xa_gtyp_deref(al_nth(0, al_nth(2, Tm_1)), al_car(Dyn)),
                        Ek = case (Mk0 =:= "__het__") of
                            true -> nil;
                            false -> Mk0
                        end,
                        Dyn1_1 = xa_gtyp_chk_arg_pairs(Hn, al_cdr(ArgVals), [Ek], State, Dyn),
                        al_cons(xa_gtyp_get_claim_val(al_nth(1, al_nth(2, Tm_1)), al_car(Dyn1_1)), Dyn1_1);
                        false -> Gid_2 = al_cdr(Dyn),
                        Uk_1 = ["uv", Gid_2],
                        Uv_1 = ["uv", (Gid_2 + 1)],
                        Mexp_1 = ["g", "map", [Uk_1, Uv_1]],
                        Dyn1_2 = xa_gtyp_chk_arg_pairs(Hn, ArgVals, [Mexp_1, Uk_1], State, al_cons(al_car(Dyn), (Gid_2 + 2))),
                        al_cons(xa_gtyp_get_claim_val(Uv_1, al_car(Dyn1_2)), Dyn1_2)
                    end
                end;
                false -> case (((Hn =:= "map-has") orelse (Hn =:= "has")) andalso (Argc =:= 2)) of
                    true -> Tm_2 = xa_gtyp_deref(al_nth(0, ArgVals), al_car(Dyn)),
                    case (xa_gtyp_tp_ref_kind(Tm_2) =:= "map") of
                        true -> al_cons("bool", Dyn);
                        false -> case ((is_list(Tm_2) andalso Tm_2 =/= []) andalso
                            (al_car(Tm_2) =:= "m") andalso
                            (al_nth(1, Tm_2) =:= "map") andalso
                            (xa_list_len(al_nth(2, Tm_2)) =:= 2)) of
                            true -> Mk0_1 = xa_gtyp_deref(al_nth(0, al_nth(2, Tm_2)), al_car(Dyn)),
                            Ek_1 = case (Mk0_1 =:= "__het__") of
                                true -> nil;
                                false -> Mk0_1
                            end,
                            al_cons("bool", xa_gtyp_chk_arg_pairs(Hn, al_cdr(ArgVals), [Ek_1], State, Dyn));
                            false -> Gid_3 = al_cdr(Dyn),
                            Uk_2 = ["uv", Gid_3],
                            Uv_2 = ["uv", (Gid_3 + 1)],
                            Mexp_2 = ["g", "map", [Uk_2, Uv_2]],
                            _Th1 = al_cons(al_car(Dyn), (Gid_3 + 2)),
                            _Th2 = xa_gtyp_chk_arg_pairs(Hn, ArgVals, [Mexp_2, Uk_2], State, _Th1),
                            al_cons("bool", _Th2)
                        end
                    end;
                    false -> case (((Hn =:= "map-del") orelse (Hn =:= "del")) andalso (Argc =:= 2)) of
                        true -> Tm_3 = xa_gtyp_deref(al_nth(0, ArgVals), al_car(Dyn)),
                        case ((Tm_3 =:= nil orelse Tm_3 =:= []) orelse (Tm_3 =:= "map")) of
                            true -> al_cons("map", Dyn);
                            false -> case (xa_gtyp_tp_ref_kind(Tm_3) =:= "map") of
                                true -> al_cons(xa_gtyp_tp_derived(Tm_3, "#d", "map"), Dyn);
                                false -> case ((is_list(Tm_3) andalso Tm_3 =/= []) andalso
                                    (al_car(Tm_3) =:= "m") andalso
                                    (al_nth(1, Tm_3) =:= "map") andalso
                                    (xa_list_len(al_nth(2, Tm_3)) =:= 2)) of
                                    true -> Mk0_2 = xa_gtyp_deref(al_nth(0, al_nth(2, Tm_3)), al_car(Dyn)),
                                    Ek_2 = case (Mk0_2 =:= "__het__") of
                                        true -> nil;
                                        false -> Mk0_2
                                    end,
                                    Dyn1_3 = xa_gtyp_chk_arg_pairs(Hn, al_cdr(ArgVals), [Ek_2], State, Dyn),
                                    al_cons(xa_gtyp_resolve_eval(Tm_3, al_car(Dyn1_3), nil), Dyn1_3);
                                    false -> Gid_4 = al_cdr(Dyn),
                                    Uk_3 = ["uv", Gid_4],
                                    Uv_3 = ["uv", (Gid_4 + 1)],
                                    Mexp_3 = ["g", "map", [Uk_3, Uv_3]],
                                    Dyn1_4 = al_cons(al_car(Dyn), (Gid_4 + 2)),
                                    Dyn2_1 = xa_gtyp_chk_arg_pairs(Hn, ArgVals, [Mexp_3, Uk_3], State, Dyn1_4),
                                    al_cons(xa_gtyp_resolve_eval(Mexp_3, al_car(Dyn2_1), nil), Dyn2_1)
                                end
                            end
                        end;
                        false -> case ((Hn =:= "map-keys") andalso (Argc =:= 1)) of
                            true -> Gid_5 = al_cdr(Dyn),
                            Uk_4 = ["uv", Gid_5],
                            Uv_4 = ["uv", (Gid_5 + 1)],
                            Mexp_4 = ["g", "map", [Uk_4, Uv_4]],
                            Dyn1_5 = al_cons(al_car(Dyn), (Gid_5 + 2)),
                            Dyn2_2 = xa_gtyp_chk_arg_pairs(Hn, ArgVals, [Mexp_4], State, Dyn1_5),
                            Rk = xa_gtyp_resolve_eval(Uk_4, al_car(Dyn2_2), nil),
                            case (al_null(xa_gtyp_own_uv_or_nil(Rk, Gid_5)) orelse (Rk =:= "__het__")) of
                                true ->
                                    _N = xa_gtyp_vecref_neg_chk(
                                        Hn,
                                        xa_gtyp_deref(al_car(ArgVals), al_car(Dyn)),
                                        nil,
                                        State,
                                        al_cons(nil, Dyn2_2)
                                    ),
                                    al_cons("list", Dyn2_2);
                                false -> al_cons(["g", "list", [Rk]], Dyn2_2)
                            end;
                            false -> case ((Hn =:= "map-merge") andalso (Argc =:= 2)) of
                                true -> xa_gtyp_eval_bi_poly_map_merge(Hn, ArgVals, State, Dyn);
                                false -> case ((Hn =:= "map-from-pairs") andalso (Argc =:= 1)) of
                                    true -> T0 = xa_gtyp_deref(al_car(ArgVals), al_car(Dyn)),
                                    case ((is_list(T0) andalso T0 =/= []) andalso
                                        (al_car(T0) =:= "h") andalso
                                        (al_nth(1, T0) =:= "list") andalso
                                        al_truthy(al_at(State, 10)) andalso
                                        al_pairp(xa_nth_safe(2, T0))) of
                                        true -> Hr = xa_gtyp_map_from_pairs_hlist(xa_nth_safe(2, T0), State, Dyn),
                                        case (not (Hr =:= nil orelse Hr =:= [])) of
                                            true -> xa_gtyp_upd_keep_neg(Hn, ArgVals, Hr, State);
                                            false ->
                                                Gid_6 = al_cdr(Dyn),
                                                Pexp = ["g", "list", [["g", "pair", [["uv", Gid_6], ["uv", (Gid_6 + 1)]]]]],
                                                Dyn2_3 = xa_gtyp_chk_arg_pairs(Hn, ArgVals, [Pexp], State, al_cons(al_car(Dyn), (Gid_6 + 2))),
                                                xa_gtyp_upd_keep_neg(Hn, ArgVals, al_cons("map", Dyn2_3), State)
                                        end;
                                        false -> case ((T0 =:= nil orelse T0 =:= []) orelse
                                            (T0 =:= "__err__") orelse
                                            (T0 =:= "list") orelse
                                            ((is_list(T0) andalso T0 =/= []) andalso
                                                (al_car(T0) =:= "h") andalso
                                                (al_nth(1, T0) =:= "list"))) of
                                            true -> xa_gtyp_upd_keep_neg(Hn, ArgVals, al_cons("map", Dyn), State);
                                            false -> Gid_7 = al_cdr(Dyn),
                                            Uk_5 = ["uv", Gid_7],
                                            Uv_5 = ["uv", (Gid_7 + 1)],
                                            Pexp_1 = ["g", "list", [["g", "pair", [Uk_5, Uv_5]]]],
                                            Dyn1_6 = al_cons(al_car(Dyn), (Gid_7 + 2)),
                                            Dyn2_4 = xa_gtyp_chk_arg_pairs(Hn, ArgVals, [Pexp_1], State, Dyn1_6),
                                            Rk_1 = xa_gtyp_resolve_eval(Uk_5, al_car(Dyn2_4), nil),
                                            Rv = xa_gtyp_resolve_eval(Uv_5, al_car(Dyn2_4), nil),
                                            case (al_null(xa_gtyp_own_uv_or_nil(Rk_1, Gid_7)) orelse
                                                al_null(xa_gtyp_own_uv_or_nil(Rv, (Gid_7 + 1)))) of
                                                true -> xa_gtyp_upd_keep_neg(Hn, ArgVals, al_cons("map", Dyn2_4), State);
                                                false -> al_cons(["g", "map", [Rk_1, Rv]], Dyn2_4)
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
    end.

%% `map-merge` arm of `xa-gtyp-eval-bi-poly-map`: preserves refined rigid-map provenance and strict-mode typed-pid
%% protocols across merged maps.
% local
xa_gtyp_eval_bi_poly_map_merge(Hn, ArgVals, State, Dyn) ->
    T0 = xa_gtyp_deref(al_nth(0, ArgVals), al_car(Dyn)),
    T1 = xa_gtyp_deref(al_nth(1, ArgVals), al_car(Dyn)),
    case ((T0 =:= "__err__") orelse (T1 =:= "__err__")) of
        true -> al_cons("__err__", Dyn);
        false -> case ((xa_gtyp_tp_ref_kind(T0) =:= "map") orelse (xa_gtyp_tp_ref_kind(T1) =:= "map")) of
            true -> Gid = al_cdr(Dyn),
            M0 = ["g", "map", [["uv", Gid], ["uv", (Gid + 1)]]],
            M1 = ["g", "map", [["uv", (Gid + 2)], ["uv", (Gid + 3)]]],
            Dyn1 = xa_gtyp_chk_arg_pairs(Hn, ArgVals, [M0, M1], State, al_cons(al_car(Dyn), (Gid + 4))),
            Base = case (xa_gtyp_tp_ref_kind(T0) =:= "map") of
                true -> T0;
                false -> T1
            end,
            xa_gtyp_upd_keep_neg(Hn, [T0, T1], al_cons(xa_gtyp_tp_derived(Base, "#m", "map"), Dyn1), State);
            false -> case ((T0 =:= nil orelse T0 =:= []) orelse
                (T0 =:= "map") orelse
                (T1 =:= nil orelse T1 =:= []) orelse
                (T1 =:= "map")) of
                true -> Gid_1 = al_cdr(Dyn),
                M0_1 = ["g", "map", [["uv", Gid_1], ["uv", (Gid_1 + 1)]]],
                M1_1 = ["g", "map", [["uv", (Gid_1 + 2)], ["uv", (Gid_1 + 3)]]],
                xa_gtyp_upd_keep_neg(
                    Hn,
                    [T0, T1],
                    begin
                        _Th1 = al_cons(al_car(Dyn), (Gid_1 + 4)),
                        _Th2 = xa_gtyp_chk_arg_pairs(Hn, ArgVals, [M0_1, M1_1], State, _Th1),
                        al_cons("map", _Th2)
                    end,
                    State
                );
                false -> case ((is_list(T0) andalso T0 =/= []) andalso
                    (al_car(T0) =:= "m") andalso
                    (al_nth(1, T0) =:= "map") andalso
                    (is_list(T1) andalso T1 =/= []) andalso
                    (al_car(T1) =:= "m") andalso
                    (al_nth(1, T1) =:= "map")) of
                    true -> xa_gtyp_merge_inferred_maps(Hn, al_nth(2, T0), al_nth(2, T1), State, Dyn);
                    false -> Gid_2 = al_cdr(Dyn),
                    Uk = ["uv", Gid_2],
                    Uv = ["uv", (Gid_2 + 1)],
                    Mexp = ["g", "map", [Uk, Uv]],
                    Dyn1_1 = al_cons(al_car(Dyn), (Gid_2 + 2)),
                    Dyn2 = xa_gtyp_chk_arg_pairs(Hn, ArgVals, [Mexp, Mexp], State, Dyn1_1),
                    Rm = xa_gtyp_resolve_eval(Mexp, al_car(Dyn2), nil),
                    xa_gtyp_strict_pid_merge2(al_nth(0, ArgVals), al_nth(1, ArgVals), Rm, Dyn2, al_at(State, 10))
                end
            end
        end
    end.

%% Normalizes a list of gradual base types into generic-unifier base terms.
xa_gtyp_norm_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_gtyp_norm_list(al_cdr(Xs), al_cons(xa_gtyp_norm_base(al_car(Xs)), Acc))
    end.

%% Replaces the slot at index `k` with gradual `(list any)` when the rest parameter carries no annotation.
xa_rest_fix_loop(Ts, K, I, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((I =:= K) andalso al_null(al_car(Ts))) of
            true -> xa_rest_fix_loop(al_cdr(Ts), K, (I + 1), al_cons(["g", "list", [nil]], Acc));
            false -> xa_rest_fix_loop(al_cdr(Ts), K, (I + 1), al_cons(al_car(Ts), Acc))
        end
    end.

%% Types an unannotated `&rest xs` binder as gradual `(list any)` inside the function body, using the
%% rest index recorded at scan time (the compiled parameter list no longer carries the `&rest` marker).
xa_rest_fix_ptypes(Fname, St0, Ptypes) ->
    Rhit = case al_truthy(xa_rest_any_p(St0)) of
        true -> xa_sb_get((" ?rest:" ++ Fname), St0);
        false -> nil
    end,
    case (Rhit =:= nil orelse Rhit =:= []) of
        true -> Ptypes;
        false -> xa_rest_fix_loop(Ptypes, al_cdr(Rhit), 0, nil)
    end.

%% Continuation step of `xa-gtyp-fresh-uvs-eval` rebuilding instantiated `"g"`, `"m"`, `"h"`, `"values"`, `"?"`, `"fn"`, and `"u"` terms.
xa_gtyp_fresh_uvs_cont(Val, Tmap, Uvmap, Kstk, Gid) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> [Val, Uvmap, Gid];
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 0) of
                true -> Ndone = al_cons(Val, al_nth(3, Fr)),
                Todo = al_nth(4, Fr),
                case (Todo =:= nil orelse Todo =:= []) of
                    true -> xa_gtyp_fresh_uvs_cont([al_nth(1, Fr), al_nth(2, Fr), lists:reverse(Ndone)], Tmap, Uvmap, Rem, Gid);
                    false ->
                        xa_gtyp_fresh_uvs_eval(
                            al_car(Todo),
                            Tmap,
                            Uvmap,
                            al_cons([0, al_nth(1, Fr), al_nth(2, Fr), Ndone, al_cdr(Todo)], Rem),
                            Gid
                        )
                end;
                false -> case (Kind =:= 1) of
                    true -> Ndone_1 = al_cons(Val, al_nth(1, Fr)),
                    Todo_1 = al_nth(2, Fr),
                    case (Todo_1 =:= nil orelse Todo_1 =:= []) of
                        true ->
                            xa_gtyp_fresh_uvs_eval(
                                al_nth(3, Fr),
                                Tmap,
                                Uvmap,
                                al_cons([2, lists:reverse(Ndone_1), al_nth(4, Fr)], Rem),
                                Gid
                            );
                        false ->
                            xa_gtyp_fresh_uvs_eval(
                                al_car(Todo_1),
                                Tmap,
                                Uvmap,
                                al_cons([1, Ndone_1, al_cdr(Todo_1), al_nth(3, Fr), al_nth(4, Fr)], Rem),
                                Gid
                            )
                    end;
                    false -> case (Kind =:= 2) of
                        true -> xa_gtyp_fresh_uvs_cont(xa_gtyp_mk_fn(al_nth(1, Fr), Val, al_nth(2, Fr)), Tmap, Uvmap, Rem, Gid);
                        false -> case (Kind =:= 3) of
                            true -> xa_gtyp_fresh_uvs_eval(al_nth(1, Fr), Tmap, Uvmap, al_cons([4, Val], Rem), Gid);
                            false -> case (Kind =:= 4) of
                                true -> xa_gtyp_fresh_uvs_cont(["u", al_nth(1, Fr), Val], Tmap, Uvmap, Rem, Gid);
                                false -> case (Kind =:= 5) of
                                    true -> Ndone_2 = al_cons(Val, al_nth(1, Fr)),
                                    Todo_2 = al_nth(2, Fr),
                                    Expl = al_nth(3, Fr),
                                    case (Todo_2 =:= nil orelse Todo_2 =:= []) of
                                        true ->
                                            xa_gtyp_fresh_uvs_cont(
                                                case al_truthy(Expl) of
                                                    true -> ["values", lists:reverse(Ndone_2), true];
                                                    false -> ["values", lists:reverse(Ndone_2)]
                                                end,
                                                Tmap,
                                                Uvmap,
                                                Rem,
                                                Gid
                                            );
                                        false ->
                                            xa_gtyp_fresh_uvs_eval(
                                                al_car(Todo_2),
                                                Tmap,
                                                Uvmap,
                                                al_cons([5, Ndone_2, al_cdr(Todo_2), Expl], Rem),
                                                Gid
                                            )
                                    end;
                                    false -> case (Kind =:= 9) of
                                        true -> Ndone_3 = al_cons(Val, al_nth(1, Fr)),
                                        Todo_3 = al_nth(2, Fr),
                                        Inf = al_nth(3, Fr),
                                        case (Todo_3 =:= nil orelse Todo_3 =:= []) of
                                            true -> xa_gtyp_fresh_uvs_cont(xa_gtyp_mk_or_k(lists:reverse(Ndone_3), Inf), Tmap, Uvmap, Rem, Gid);
                                            false ->
                                                xa_gtyp_fresh_uvs_eval(
                                                    al_car(Todo_3),
                                                    Tmap,
                                                    Uvmap,
                                                    al_cons([9, Ndone_3, al_cdr(Todo_3), Inf], Rem),
                                                    Gid
                                                )
                                        end;
                                        false -> case (Kind =:= 10) of
                                            true -> xa_gtyp_fresh_uvs_cont(
                                                case al_null(al_nth(2, Fr)) of
                                                    true ->
                                                        case (al_nth(1, Fr) =:= "vec") of
                                                            true -> ["g", "vec", [Val]];
                                                            false -> al_nth(1, Fr)
                                                        end;
                                                    false -> xa_gtyp_mk_vn_k(al_nth(1, Fr), Val, al_nth(2, Fr), al_nth(3, Fr))
                                                end,
                                                Tmap,
                                                Uvmap,
                                                Rem,
                                                Gid
                                            );
                                            false -> case (Kind =:= 11) of
                                                true -> Ndone_4 = al_cons(Val, al_nth(1, Fr)),
                                                Todo_4 = al_nth(2, Fr),
                                                case (Todo_4 =:= nil orelse Todo_4 =:= []) of
                                                    true -> xa_gtyp_fresh_uvs_cont(xa_gtyp_mk_ja(lists:reverse(Ndone_4)), Tmap, Uvmap, Rem, Gid);
                                                    false ->
                                                        xa_gtyp_fresh_uvs_eval(
                                                            al_car(Todo_4),
                                                            Tmap,
                                                            Uvmap,
                                                            al_cons([11, Ndone_4, al_cdr(Todo_4)], Rem),
                                                            Gid
                                                        )
                                                end;
                                                false -> xa_gtyp_fresh_uvs_cont(xa_gtyp_mk_opt(Val), Tmap, Uvmap, Rem, Gid)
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

%% Refreshes skolem `"tp"` parameters and `"uv"` variables in an inferred generic/function/nullable/values/union type at each call site.
xa_gtyp_fresh_uvs_eval(Tp, Tmap, Uvmap, Kstk, Gid) ->
    case ((is_list(Tp) andalso Tp =/= []) andalso
        (al_car(Tp) =:= "tp") andalso
        (not (Tmap =:= nil orelse Tmap =:= []))) of
        true -> Th = case is_list(al_nth(1, Tp)) of
            true -> xa_gtyp_lr_get(al_nth(1, Tp), Tmap);
            false -> nil
        end,
        xa_gtyp_fresh_uvs_cont(
            case (Th =:= nil orelse Th =:= []) of
                true -> Tp;
                false -> al_cdr(Th)
            end,
            Tmap,
            Uvmap,
            Kstk,
            Gid
        );
        false -> case ((is_list(Tp) andalso Tp =/= []) andalso (al_car(Tp) =:= "uv")) of
            true -> Uk = al_str(al_nth(1, Tp)),
            Uh = xa_avl_get(Uk, Uvmap),
            case (not (Uh =:= nil orelse Uh =:= [])) of
                true -> xa_gtyp_fresh_uvs_cont(al_cdr(Uh), Tmap, Uvmap, Kstk, Gid);
                false ->
                    Nv = ["uv", Gid],
                    xa_gtyp_fresh_uvs_cont(Nv, Tmap, xa_avl_put(Uk, Nv, Uvmap), Kstk, (Gid + 1))
            end;
            false -> case ((is_list(Tp) andalso Tp =/= []) andalso
                ((al_car(Tp) =:= "g") orelse (al_car(Tp) =:= "m")) andalso
                al_pairp(al_nth(2, Tp))) of
                true -> Args = al_nth(2, Tp),
                xa_gtyp_fresh_uvs_eval(
                    al_car(Args),
                    Tmap,
                    Uvmap,
                    al_cons([0, al_car(Tp), al_nth(1, Tp), nil, al_cdr(Args)], Kstk),
                    Gid
                );
                false -> case ((is_list(Tp) andalso Tp =/= []) andalso
                    (al_car(Tp) =:= "values") andalso
                    al_pairp(al_nth(1, Tp))) of
                    true -> Ts = al_nth(1, Tp),
                    xa_gtyp_fresh_uvs_eval(
                        al_car(Ts),
                        Tmap,
                        Uvmap,
                        al_cons([5, nil, al_cdr(Ts), xa_nth_safe(2, Tp)], Kstk),
                        Gid
                    );
                    false -> case al_truthy(xa_gtyp_or_p(Tp)) of
                        true -> Ms = al_nth(1, Tp),
                        xa_gtyp_fresh_uvs_eval(
                            al_car(Ms),
                            Tmap,
                            Uvmap,
                            al_cons([9, nil, al_cdr(Ms), xa_nth_safe(2, Tp)], Kstk),
                            Gid
                        );
                        false -> case (al_truthy(xa_gtyp_ja_p(Tp)) andalso al_pairp(al_nth(1, Tp))) of
                            true -> Ms_1 = al_nth(1, Tp),
                            xa_gtyp_fresh_uvs_eval(al_car(Ms_1), Tmap, Uvmap, al_cons([11, nil, al_cdr(Ms_1)], Kstk), Gid);
                            false -> case ((is_list(Tp) andalso Tp =/= []) andalso (al_car(Tp) =:= "?")) of
                                true -> xa_gtyp_fresh_uvs_eval(al_nth(1, Tp), Tmap, Uvmap, al_cons([6], Kstk), Gid);
                                false -> case ((is_list(Tp) andalso Tp =/= []) andalso (al_car(Tp) =:= "fn")) of
                                    true -> Fps = al_nth(1, Tp),
                                    Fret = al_nth(2, Tp),
                                    Feff = xa_gtyp_fn_eff(Tp),
                                    case (Fps =:= nil orelse Fps =:= []) of
                                        true -> xa_gtyp_fresh_uvs_eval(Fret, Tmap, Uvmap, al_cons([2, nil, Feff], Kstk), Gid);
                                        false ->
                                            xa_gtyp_fresh_uvs_eval(
                                                al_car(Fps),
                                                Tmap,
                                                Uvmap,
                                                al_cons([1, nil, al_cdr(Fps), Fret, Feff], Kstk),
                                                Gid
                                            )
                                    end;
                                    false -> case ((is_list(Tp) andalso Tp =/= []) andalso (al_car(Tp) =:= "u")) of
                                        true -> xa_gtyp_fresh_uvs_eval(al_nth(1, Tp), Tmap, Uvmap, al_cons([3, al_nth(2, Tp)], Kstk), Gid);
                                        false -> case al_truthy(xa_gtyp_vn_p(Tp)) of
                                            true -> Lr = xa_vecn_fresh_len(al_nth(3, Tp), Tmap, Uvmap, Gid),
                                            xa_gtyp_fresh_uvs_eval(
                                                al_nth(2, Tp),
                                                Tmap,
                                                al_nth(1, Lr),
                                                al_cons([10, al_nth(1, Tp), al_nth(0, Lr), xa_nth_safe(4, Tp)], Kstk),
                                                al_nth(2, Lr)
                                            );
                                            false -> xa_gtyp_fresh_uvs_cont(Tp, Tmap, Uvmap, Kstk, Gid)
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

%% Continuation step of `xa-gtyp-inst-poly-eval` rebuilding instantiated let-polymorphic terms.
xa_gtyp_inst_poly_cont(Val, MinGid, Uvmap, Kstk, Gid) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> [Val, Uvmap, Gid];
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 0) of
                true -> Ndone = al_cons(Val, al_nth(3, Fr)),
                Todo = al_nth(4, Fr),
                case (Todo =:= nil orelse Todo =:= []) of
                    true ->
                        xa_gtyp_inst_poly_cont(
                            [al_nth(1, Fr), al_nth(2, Fr), lists:reverse(Ndone)],
                            MinGid,
                            Uvmap,
                            Rem,
                            Gid
                        );
                    false ->
                        xa_gtyp_inst_poly_eval(
                            al_car(Todo),
                            MinGid,
                            Uvmap,
                            al_cons([0, al_nth(1, Fr), al_nth(2, Fr), Ndone, al_cdr(Todo)], Rem),
                            Gid
                        )
                end;
                false -> case (Kind =:= 1) of
                    true -> Ndone_1 = al_cons(Val, al_nth(1, Fr)),
                    Todo_1 = al_nth(2, Fr),
                    case (Todo_1 =:= nil orelse Todo_1 =:= []) of
                        true ->
                            xa_gtyp_inst_poly_eval(
                                al_nth(3, Fr),
                                MinGid,
                                Uvmap,
                                al_cons([2, lists:reverse(Ndone_1), al_nth(4, Fr)], Rem),
                                Gid
                            );
                        false ->
                            xa_gtyp_inst_poly_eval(
                                al_car(Todo_1),
                                MinGid,
                                Uvmap,
                                al_cons([1, Ndone_1, al_cdr(Todo_1), al_nth(3, Fr), al_nth(4, Fr)], Rem),
                                Gid
                            )
                    end;
                    false -> case (Kind =:= 2) of
                        true -> xa_gtyp_inst_poly_cont(xa_gtyp_mk_fn(al_nth(1, Fr), Val, al_nth(2, Fr)), MinGid, Uvmap, Rem, Gid);
                        false -> case (Kind =:= 3) of
                            true -> xa_gtyp_inst_poly_eval(al_nth(1, Fr), MinGid, Uvmap, al_cons([4, Val], Rem), Gid);
                            false -> case (Kind =:= 4) of
                                true -> xa_gtyp_inst_poly_cont(["u", al_nth(1, Fr), Val], MinGid, Uvmap, Rem, Gid);
                                false -> case (Kind =:= 5) of
                                    true -> Ndone_2 = al_cons(Val, al_nth(1, Fr)),
                                    Todo_2 = al_nth(2, Fr),
                                    Expl = al_nth(3, Fr),
                                    case (Todo_2 =:= nil orelse Todo_2 =:= []) of
                                        true ->
                                            xa_gtyp_inst_poly_cont(
                                                case al_truthy(Expl) of
                                                    true -> ["values", lists:reverse(Ndone_2), true];
                                                    false -> ["values", lists:reverse(Ndone_2)]
                                                end,
                                                MinGid,
                                                Uvmap,
                                                Rem,
                                                Gid
                                            );
                                        false ->
                                            xa_gtyp_inst_poly_eval(
                                                al_car(Todo_2),
                                                MinGid,
                                                Uvmap,
                                                al_cons([5, Ndone_2, al_cdr(Todo_2), Expl], Rem),
                                                Gid
                                            )
                                    end;
                                    false -> case (Kind =:= 9) of
                                        true -> Ndone_3 = al_cons(Val, al_nth(1, Fr)),
                                        Todo_3 = al_nth(2, Fr),
                                        Inf = al_nth(3, Fr),
                                        case (Todo_3 =:= nil orelse Todo_3 =:= []) of
                                            true -> xa_gtyp_inst_poly_cont(xa_gtyp_mk_or_k(lists:reverse(Ndone_3), Inf), MinGid, Uvmap, Rem, Gid);
                                            false ->
                                                xa_gtyp_inst_poly_eval(
                                                    al_car(Todo_3),
                                                    MinGid,
                                                    Uvmap,
                                                    al_cons([9, Ndone_3, al_cdr(Todo_3), Inf], Rem),
                                                    Gid
                                                )
                                        end;
                                        false -> case (Kind =:= 10) of
                                            true -> xa_gtyp_inst_poly_cont(
                                                case al_null(al_nth(2, Fr)) of
                                                    true ->
                                                        case (al_nth(1, Fr) =:= "vec") of
                                                            true -> ["g", "vec", [Val]];
                                                            false -> al_nth(1, Fr)
                                                        end;
                                                    false -> xa_gtyp_mk_vn_k(al_nth(1, Fr), Val, al_nth(2, Fr), al_nth(3, Fr))
                                                end,
                                                MinGid,
                                                Uvmap,
                                                Rem,
                                                Gid
                                            );
                                            false -> case (Kind =:= 11) of
                                                true -> Ndone_4 = al_cons(Val, al_nth(1, Fr)),
                                                Todo_4 = al_nth(2, Fr),
                                                case (Todo_4 =:= nil orelse Todo_4 =:= []) of
                                                    true -> xa_gtyp_inst_poly_cont(xa_gtyp_mk_ja(lists:reverse(Ndone_4)), MinGid, Uvmap, Rem, Gid);
                                                    false ->
                                                        xa_gtyp_inst_poly_eval(
                                                            al_car(Todo_4),
                                                            MinGid,
                                                            Uvmap,
                                                            al_cons([11, Ndone_4, al_cdr(Todo_4)], Rem),
                                                            Gid
                                                        )
                                                end;
                                                false -> xa_gtyp_inst_poly_cont(xa_gtyp_mk_opt(Val), MinGid, Uvmap, Rem, Gid)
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

%% Instantiates only lambda-local unification variables (`uid >= min_gid`) of a let-bound polymorphic function type.
xa_gtyp_inst_poly_eval(Tp, MinGid, Uvmap, Kstk, Gid) ->
    case ((is_list(Tp) andalso Tp =/= []) andalso
        (al_car(Tp) =:= "uv") andalso
        (al_nth(1, Tp) >= MinGid)) of
        true -> Uk = al_str(al_nth(1, Tp)),
        Uh = xa_avl_get(Uk, Uvmap),
        case (not (Uh =:= nil orelse Uh =:= [])) of
            true -> xa_gtyp_inst_poly_cont(al_cdr(Uh), MinGid, Uvmap, Kstk, Gid);
            false ->
                Nv = ["uv", Gid],
                xa_gtyp_inst_poly_cont(Nv, MinGid, xa_avl_put(Uk, Nv, Uvmap), Kstk, (Gid + 1))
        end;
        false -> case ((is_list(Tp) andalso Tp =/= []) andalso
            ((al_car(Tp) =:= "g") orelse (al_car(Tp) =:= "m")) andalso
            al_pairp(al_nth(2, Tp))) of
            true -> Args = al_nth(2, Tp),
            xa_gtyp_inst_poly_eval(
                al_car(Args),
                MinGid,
                Uvmap,
                al_cons([0, al_car(Tp), al_nth(1, Tp), nil, al_cdr(Args)], Kstk),
                Gid
            );
            false -> case ((is_list(Tp) andalso Tp =/= []) andalso
                (al_car(Tp) =:= "values") andalso
                al_pairp(al_nth(1, Tp))) of
                true -> Ts = al_nth(1, Tp),
                xa_gtyp_inst_poly_eval(
                    al_car(Ts),
                    MinGid,
                    Uvmap,
                    al_cons([5, nil, al_cdr(Ts), xa_nth_safe(2, Tp)], Kstk),
                    Gid
                );
                false -> case al_truthy(xa_gtyp_or_p(Tp)) of
                    true -> Ms = al_nth(1, Tp),
                    xa_gtyp_inst_poly_eval(
                        al_car(Ms),
                        MinGid,
                        Uvmap,
                        al_cons([9, nil, al_cdr(Ms), xa_nth_safe(2, Tp)], Kstk),
                        Gid
                    );
                    false -> case (al_truthy(xa_gtyp_ja_p(Tp)) andalso al_pairp(al_nth(1, Tp))) of
                        true -> Ms_1 = al_nth(1, Tp),
                        xa_gtyp_inst_poly_eval(al_car(Ms_1), MinGid, Uvmap, al_cons([11, nil, al_cdr(Ms_1)], Kstk), Gid);
                        false -> case ((is_list(Tp) andalso Tp =/= []) andalso (al_car(Tp) =:= "?")) of
                            true -> xa_gtyp_inst_poly_eval(al_nth(1, Tp), MinGid, Uvmap, al_cons([6], Kstk), Gid);
                            false -> case ((is_list(Tp) andalso Tp =/= []) andalso (al_car(Tp) =:= "fn")) of
                                true -> Fps = al_nth(1, Tp),
                                Fret = al_nth(2, Tp),
                                Feff = xa_gtyp_fn_eff(Tp),
                                case (Fps =:= nil orelse Fps =:= []) of
                                    true -> xa_gtyp_inst_poly_eval(Fret, MinGid, Uvmap, al_cons([2, nil, Feff], Kstk), Gid);
                                    false ->
                                        xa_gtyp_inst_poly_eval(
                                            al_car(Fps),
                                            MinGid,
                                            Uvmap,
                                            al_cons([1, nil, al_cdr(Fps), Fret, Feff], Kstk),
                                            Gid
                                        )
                                end;
                                false -> case ((is_list(Tp) andalso Tp =/= []) andalso (al_car(Tp) =:= "u")) of
                                    true -> xa_gtyp_inst_poly_eval(al_nth(1, Tp), MinGid, Uvmap, al_cons([3, al_nth(2, Tp)], Kstk), Gid);
                                    false -> case al_truthy(xa_gtyp_vn_p(Tp)) of
                                        true -> Lr = xa_vlu_inst_poly_len(al_nth(3, Tp), MinGid, Uvmap, Gid),
                                        xa_gtyp_inst_poly_eval(
                                            al_nth(2, Tp),
                                            MinGid,
                                            al_nth(1, Lr),
                                            al_cons([10, al_nth(1, Tp), al_nth(0, Lr), xa_nth_safe(4, Tp)], Kstk),
                                            al_nth(2, Lr)
                                        );
                                        false -> xa_gtyp_inst_poly_cont(Tp, MinGid, Uvmap, Kstk, Gid)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Checks whether any type term in `stk` contains an unbound unification variable with `uid >= min_gid`.
xa_gtyp_has_uv_ge_p(Stk, MinGid, Subst) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            T0 = xa_gtyp_deref_raw(al_car(Stk), Subst),
            Rem = al_cdr(Stk),
            case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "uv")) of
                true -> case (al_nth(1, T0) >= MinGid) of
                    true -> true;
                    false -> xa_gtyp_has_uv_ge_p(Rem, MinGid, Subst)
                end;
                false -> case ((is_list(T0) andalso T0 =/= []) andalso ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m"))) of
                    true -> xa_gtyp_has_uv_ge_p(xa_rev_prepend(al_nth(2, T0), Rem), MinGid, Subst);
                    false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "values")) of
                        true -> xa_gtyp_has_uv_ge_p(xa_rev_prepend(al_nth(1, T0), Rem), MinGid, Subst);
                        false -> case al_truthy(xa_gtyp_or_p(T0)) of
                            true -> xa_gtyp_has_uv_ge_p(xa_rev_prepend(al_nth(1, T0), Rem), MinGid, Subst);
                            false -> case (al_truthy(xa_gtyp_ja_p(T0)) andalso al_pairp(al_nth(1, T0))) of
                                true -> xa_gtyp_has_uv_ge_p(xa_rev_prepend(al_nth(1, T0), Rem), MinGid, Subst);
                                false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "?")) of
                                    true -> xa_gtyp_has_uv_ge_p(al_cons(al_nth(1, T0), Rem), MinGid, Subst);
                                    false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "fn")) of
                                        true -> xa_gtyp_has_uv_ge_p(al_cons(al_nth(2, T0), xa_rev_prepend(al_nth(1, T0), Rem)), MinGid, Subst);
                                        false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "u")) of
                                            true -> xa_gtyp_has_uv_ge_p([al_nth(1, T0) | al_cons(al_nth(2, T0), Rem)], MinGid, Subst);
                                            false -> case al_truthy(xa_gtyp_vn_p(T0)) of
                                                true -> case al_truthy(xa_vlu_len_has_uv_ge_p(al_nth(3, T0), MinGid, Subst)) of
                                                    true -> true;
                                                    false -> xa_gtyp_has_uv_ge_p(al_cons(al_nth(2, T0), Rem), MinGid, Subst)
                                                end;
                                                false -> xa_gtyp_has_uv_ge_p(Rem, MinGid, Subst)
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

%% Tests whether the current function being checked has no declared parameter or return type annotations
%% and `--strict-types` is not active (gradual untyped legacy mode).
xa_gtyp_curfn_untyped_p(State) ->
    Fn = al_at(State, 0),
    case al_null(al_at(State, 10)) of
        true ->
            case (not (Fn =:= "<top>")) of
                true ->
                    xa_gtyp_rawsig_untyped_p(xa_gtyp_raw_signature(Fn, State));
                false -> nil
            end;
        false -> nil
    end.

%% Widens one inferred (non-explicit) `"nil"`, `("?" T 'inf)`, or single-arg container carrying it.
xa_gtyp_widen_inf_opt_one(T0) ->
    case (T0 =:= "nil") of
        true -> nil;
        false -> case ((is_list(T0) andalso T0 =/= []) andalso
            (al_car(T0) =:= "?") andalso
            (not al_null(xa_nth_safe(2, T0)))) of
            true -> nil;
            false -> case ((is_list(T0) andalso T0 =/= []) andalso
                (al_car(T0) =:= "g") andalso
                ((al_nth(1, T0) =:= "list") orelse (al_nth(1, T0) =:= "vec")) andalso
                al_pairp(al_nth(2, T0)) andalso
                al_truthy(begin
                    E0 = al_car(al_nth(2, T0)),
                    ((is_list(E0) andalso E0 =/= []) andalso
                        (al_car(E0) =:= "?") andalso
                        (not al_null(xa_nth_safe(2, E0))))
                end)) of
                true -> al_nth(1, T0);
                false -> T0
            end
        end
    end.

%% Maps `xa-gtyp-widen-inf-opt-one` across every slot of an inferred `("values" ts)` list.
xa_gtyp_widen_inf_opt_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_gtyp_widen_inf_opt_list(al_cdr(Xs), al_cons(xa_gtyp_widen_inf_opt_one(al_car(Xs)), Acc))
    end.

%% Widens inferred (non-explicit) `"nil"`, `("?" T 'inf)`, single-arg containers carrying it, and
%% unannotated `("values" ts)` slots for unannotated gradual defs.
xa_gtyp_widen_inf_opt(T0) ->
    case ((is_list(T0) andalso T0 =/= []) andalso
        (al_car(T0) =:= "values") andalso
        al_null(xa_nth_safe(2, T0))) of
        true -> ["values", xa_gtyp_widen_inf_opt_list(al_nth(1, T0), nil)];
        false -> xa_gtyp_widen_inf_opt_one(T0)
    end.

%% Generalizes an unmutated `let`/`let*`-bound `("fn" ...)` carrying local UVs (`uid >= bgid`) into `("poly" bgid fn)`,
%% widening inferred (not explicit) `("?" T 'inf)` bindings only in unannotated `let`s of completely untyped gradual defs.
xa_gtyp_bind_val_type(Vn, Val, Bgid, Mset, Subst, State) ->
    case ((Val =:= "__err__") orelse (not al_null(xa_sb_has_p(Vn, Mset)))) of
        true -> nil;
        false ->
            Rval = xa_gtyp_resolve_eval(Val, Subst, nil),
            case ((is_list(Rval) andalso Rval =/= []) andalso
                (al_car(Rval) =:= "fn") andalso
                al_truthy(xa_gtyp_has_uv_ge_p([Rval], Bgid, Subst))) of
                true -> Refs = case (Subst =:= nil orelse Subst =:= []) of
                    true -> nil;
                    false -> maps:get(" ?efftp-refs", Subst, nil)
                end,
                Prefs = case (Refs =:= nil orelse Refs =:= []) of
                    true -> nil;
                    false -> xa_gtyp_eff_refs_ge(Refs, Bgid, Subst, nil)
                end,
                case (Prefs =:= nil orelse Prefs =:= []) of
                    true -> ["poly", Bgid, Rval];
                    false -> ["poly", Bgid, Rval, Prefs]
                end;
                false -> case al_truthy(xa_gtyp_curfn_untyped_p(State)) of
                    true -> xa_gtyp_widen_inf_opt(Rval);
                    false -> Rval
                end
            end
    end.

%% Instantiates a `("poly" min_gid tp)` local binding on use, or returns a monomorphic binding unchanged.
xa_gtyp_env_lookup_inst(Tp, Dyn) ->
    case ((is_list(Tp) andalso Tp =/= []) andalso (al_car(Tp) =:= "poly")) of
        true ->
            Ir = xa_gtyp_inst_poly_eval(al_nth(2, Tp), al_nth(1, Tp), nil, nil, al_cdr(Dyn)),
            Prefs = xa_nth_safe(3, Tp),
            S0 = al_car(Dyn),
            S1 = case (Prefs =:= nil orelse Prefs =:= []) of
                true -> S0;
                false ->
                    xa_avl_put(
                        " ?efftp-refs",
                        xa_gtyp_eff_remap_refs(
                            Prefs,
                            al_nth(1, Ir),
                            S0,
                            case (S0 =:= nil orelse S0 =:= []) of
                                true -> nil;
                                false -> maps:get(" ?efftp-refs", S0, nil)
                            end
                        ),
                        S0
                    )
            end,
            [al_nth(0, Ir) | al_cons(S1, al_nth(2, Ir))];
        false -> al_cons(Tp, Dyn)
    end.

%% Reports whether any type in `xs` derefs to a concrete/rigid type (neither `nil` nor an unbound `"uv"`).
xa_gtyp_any_concrete_p(Xs, Subst) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            D = xa_gtyp_deref(al_car(Xs), Subst),
            case ((not (D =:= nil orelse D =:= [])) andalso
                (not ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "uv")))) of
                true -> true;
                false -> xa_gtyp_any_concrete_p(al_cdr(Xs), Subst)
            end
    end.

%% Reports whether a function type `("fn" fps fret)` carries at least one concrete/rigid parameter or return type.
xa_gtyp_fn_has_concrete_p(Ft, Subst) ->
    case (is_list(Ft) andalso Ft =/= []) of
        true ->
            case (al_car(Ft) =:= "fn") of
                true ->
                    xa_gtyp_any_concrete_p(al_cons(al_nth(2, Ft), al_nth(1, Ft)), Subst);
                false -> nil
            end;
        false -> nil
    end.

%% Checks whether an `ft2` gradual signature `(ptypes . rtype)` has all-0 (completely unannotated) types.
xa_gtyp_fhit_untyped_p(Fhit) ->
    case (Fhit =:= nil orelse Fhit =:= []) of
        true -> true;
        false -> case (al_cdr(Fhit) =:= 0) of true -> xa_gtyp_all_zero_p(al_car(Fhit)); false -> nil end
    end.

%% Predicate returning `t` when every element in a normalized parameter type list is `0` (`any`).
xa_gtyp_all_zero_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (al_car(Xs) =:= 0)) of
            true -> nil;
            false -> xa_gtyp_all_zero_p(al_cdr(Xs))
        end
    end.

%% Builds a list of `n` `nil` (`any`) parameter slots for unannotated fixed-arity user functions.
% -spec xa_gtyp_mk_nils(integer(), list(any())) -> list(any()).
xa_gtyp_mk_nils(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_gtyp_mk_nils((N - 1), al_cons(nil, Acc))
    end.

%% Generic return type of builtin `hn` at arity `argc`, preserving multi-value builtins like `ffi-f64-dot-norm-ptr`.
xa_gtyp_bi_ret_type(Hn, Argc) ->
    case ((Argc =:= 3) andalso (Hn =:= "ffi-f64-dot-norm-ptr")) of
        true -> ["values", ["f64", "f64"], true];
        false -> case ((Argc =:= 2) andalso (Hn =:= "mod")) of
            true -> "int";
            false -> xa_gtyp_norm_base(xa_typ_builtin_ret(Hn, Argc))
        end
    end.

%% Collects expected normalized parameter types for a fixed-arity builtin used as a first-class value.
xa_gtyp_bi_arg_types(Bi, Arity, Idx, Acc) ->
    case (Idx >= Arity) of
        true -> lists:reverse(Acc);
        false ->
            xa_gtyp_bi_arg_types(
                Bi,
                Arity,
                (Idx + 1),
                al_cons(xa_gtyp_norm_base(xa_typ_builtin_arg_type(Bi, Arity, Idx)), Acc)
            )
    end.

%% Extracts the primary (first) value type when a multi-value `("values" ts ...)` appears in a single-value position.
xa_gtyp_primary_type(Val, Subst) ->
    D = xa_gtyp_deref(Val, Subst),
    case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "values")) of
        true ->
            case al_pairp(al_nth(1, D)) of
                true -> al_car(al_nth(1, D));
                false -> "nil"
            end;
        false -> Val
    end.

%% Fast predicate testing whether any argument type in `xs` resolves to a multi-value `("values" ...)` tuple.
xa_gtyp_primary_list_need_p(Xs, Subst) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            X = al_car(Xs),
            case ((is_list(X) andalso X =/= []) andalso
                al_truthy(begin
                    D = xa_gtyp_deref(X, Subst),
                    ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "values"))
                end)) of
                true -> true;
                false -> xa_gtyp_primary_list_need_p(al_cdr(Xs), Subst)
            end
    end.

%% Applies `xa-gtyp-primary-type` to every element of a call-argument type list, reusing `xs` when none is `"values"`.
xa_gtyp_primary_list(Xs, Subst, Acc) ->
    case ((Acc =:= nil orelse Acc =:= []) andalso al_null(xa_gtyp_primary_list_need_p(Xs, Subst))) of
        true -> Xs;
        false -> xa_gtyp_primary_list_loop(Xs, Subst, Acc)
    end.

%% Rebuilding loop for `xa-gtyp-primary-list` when at least one element resolves to `"values"`.
xa_gtyp_primary_list_loop(Xs, Subst, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_gtyp_primary_list_loop(al_cdr(Xs), Subst, al_cons(xa_gtyp_primary_type(al_car(Xs), Subst), Acc))
    end.

%% Looks up a module or external `.xao2` function's computed capability effect `("eff" mask efdecl)` from ` ?xfglobs` (` ?xf`/` ?xc`) and ` ?fneffdecl:` in `st0`.
xa_gtyp_fn_cap_eff(Nm, St0) ->
    case (St0 =:= nil orelse St0 =:= []) of
        true -> nil;
        false ->
            Globs = xa_sb_get_val(" ?xfglobs", St0),
            Hit = case (Globs =:= nil orelse Globs =:= []) of
                true -> nil;
                false -> xa_sb_get((" ?xf " ++ string:lowercase(Nm)), Globs)
            end,
            Efdecl = case al_truthy(xa_sb_has_p(" ?has_fneffdecl", St0)) of
                true -> xa_sb_get_val((" ?fneffdecl:" ++ Nm), St0);
                false -> nil
            end,
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> ["eff", al_cdr(Hit), Efdecl];
                false -> Xhit = case (Globs =:= nil orelse Globs =:= []) of
                    true -> nil;
                    false -> xa_fncap_ext_lookup(Nm, Globs)
                end,
                case (not (Xhit =:= nil orelse Xhit =:= [])) of
                    true -> ["eff", al_cdr(Xhit), Efdecl];
                    false -> case (not (Efdecl =:= nil orelse Efdecl =:= [])) of
                        true -> ["eff", 0, Efdecl];
                        false -> nil
                    end
                end
            end
    end.

%% Replaces rigid effect variable names belonging to `fneff` with named `("euv" ev)` placeholders at a polymorphic call site.
xa_gtyp_inst_eff_vars(Evs, Fneff, Acc) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ev = al_car(Evs),
            xa_gtyp_inst_eff_vars(
                al_cdr(Evs),
                Fneff,
                al_cons(case (is_list(Ev) andalso al_truthy(xa_str_in_list_p(Ev, Fneff))) of
                    true -> ["euv", Ev];
                    false -> Ev
                end, Acc)
            )
    end.

%% Checks whether any rigid effect variable name in `evs` belongs to `fneff`.
xa_gtyp_evars_any_in_p(Evs, Fneff) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> nil;
        false -> case (is_list(al_car(Evs)) andalso al_truthy(xa_str_in_list_p(al_car(Evs), Fneff))) of
            true -> true;
            false -> xa_gtyp_evars_any_in_p(al_cdr(Evs), Fneff)
        end
    end.

%% Substitutes each rigid effect variable in `evs` using `emap`. A variable bound to an UNKNOWN effect stands for
%% `!dyn` (bit 256): always for `'ndyn` (an argument of unknown type met it where nothing but this checker
%% accounts for it, such as the nominal `!e` of `(Router !e)`) and, for a nominal effect argument of a TYPE
%% (`nomty`), for `'dyn` too, so an unknown effect never reads back as a definite one a later `(Router !pure)`
%% could claim. An unbound variable (no argument mentions it, or the argument was the `nil` literal) and any
%% other `'dyn` binding (whose callable the capability pass's typed-effect argument checks account for)
%% contribute nothing; when nothing else remains (`open`) the result is `nil`, the unconstrained effect.
xa_gtyp_subst_eff_vars_loop(Evs, Fneff, Emap, Mask, Outevs, Nomty, Open) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true ->
            case (al_truthy(Open) andalso (Mask =:= 0) andalso (Outevs =:= nil orelse Outevs =:= [])) of
                true -> nil;
                false -> ["eff", Mask, Outevs]
            end;
        false ->
            Ev = al_car(Evs),
            case (is_list(Ev) andalso al_truthy(xa_str_in_list_p(Ev, Fneff))) of
                true ->
                    Hit = xa_avl_get(Ev, Emap),
                    Hv = case (Hit =:= nil orelse Hit =:= []) of
                        true -> nil;
                        false -> al_cdr(Hit)
                    end,
                    case ((Hv =:= ndyn) orelse (al_truthy(Nomty) andalso (Hv =:= dyn))) of
                        true -> xa_gtyp_subst_eff_vars_loop(al_cdr(Evs), Fneff, Emap, (Mask bor 256), Outevs, Nomty, Open);
                        false -> case ((Hv =:= nil orelse Hv =:= []) orelse (Hv =:= dyn)) of
                            true -> xa_gtyp_subst_eff_vars_loop(al_cdr(Evs), Fneff, Emap, Mask, Outevs, Nomty, true);
                            false -> xa_gtyp_subst_eff_vars_loop(
                                al_cdr(Evs),
                                Fneff,
                                Emap,
                                (Mask bor al_nth(1, Hv)),
                                xa_fncap_union_caps(al_nth(2, Hv), Outevs),
                                Nomty,
                                Open
                            )
                        end
                    end;
                false ->
                    xa_gtyp_subst_eff_vars_loop(
                        al_cdr(Evs),
                        Fneff,
                        Emap,
                        Mask,
                        case (is_list(Ev) andalso al_truthy(xa_str_in_list_p(Ev, Outevs))) of
                            true -> Outevs;
                            false -> al_cons(Ev, Outevs)
                        end,
                        Nomty,
                        Open
                    )
            end
    end.

%% Drops the effect variables of `fneff` from `evs`, keeping every other entry in order.
xa_gtyp_evars_minus(Evs, Fneff, Acc) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (is_list(al_car(Evs)) andalso al_truthy(xa_str_in_list_p(al_car(Evs), Fneff))) of
            true -> xa_gtyp_evars_minus(al_cdr(Evs), Fneff, Acc);
            false -> xa_gtyp_evars_minus(al_cdr(Evs), Fneff, al_cons(al_car(Evs), Acc))
        end
    end.

%% Rewrites one `("eff" mask evars)` record under `mode`: `'inst` (call-site placeholders), `'erase` (a
%% first-class reference, which no call instantiates), `'subst` (a call's charge via `emap`) or `'substt` (an
%% instantiated TYPE via `emap`). `nomp` marks a nominal effect argument (`!e` of `(Router !e)`) rather than a
%% function type's effect slot: erasing one, or substituting a `'dyn` binding into one, yields `!dyn` instead of
%% the unconstrained `nil`, which would let the value pass for `(Router !pure)` and charge nothing.
xa_gtyp_eff_subst_one(Ef, Fneff, Emap, Mode, Nomp) ->
    case ((Ef =:= nil orelse Ef =:= []) orelse (Fneff =:= nil orelse Fneff =:= [])) of
        true -> Ef;
        false -> case (Mode =:= inst) of
            true -> ["eff", al_nth(1, Ef), xa_gtyp_inst_eff_vars(al_nth(2, Ef), Fneff, nil)];
            false -> case (Mode =:= erase) of
                true -> case al_null(xa_gtyp_evars_any_in_p(al_nth(2, Ef), Fneff)) of
                    true -> Ef;
                    false -> case al_truthy(Nomp) of
                        true -> ["eff", (al_nth(1, Ef) bor 256), xa_gtyp_evars_minus(al_nth(2, Ef), Fneff, nil)];
                        false -> nil
                    end
                end;
                false -> case al_truthy(xa_gtyp_evars_any_in_p(al_nth(2, Ef), Fneff)) of
                    true ->
                        xa_gtyp_subst_eff_vars_loop(
                            al_nth(2, Ef),
                            Fneff,
                            Emap,
                            al_nth(1, Ef),
                            nil,
                            case al_truthy(Nomp) of true -> (Mode =:= substt); false -> nil end,
                            nil
                        );
                    false -> Ef
                end
            end
        end
    end.

%% Explicit-stack type rewriter instantiating, substituting, or erasing `fneff` effect vars anywhere in `ty`.
xa_gtyp_rw_eff_eval(Ty, Fneff, Emap, Mode, Kstk) ->
    case ((Ty =:= nil orelse Ty =:= []) orelse
        (Fneff =:= nil orelse Fneff =:= []) orelse
        al_null((is_list(Ty) andalso Ty =/= []))) of
        true -> xa_gtyp_rw_eff_cont(Ty, Fneff, Emap, Mode, Kstk);
        false ->
            Tg = al_car(Ty),
            case (Tg =:= "fn") of
                true -> Ps = al_nth(1, Ty),
                Rt = al_nth(2, Ty),
                Ef = xa_gtyp_eff_subst_one(xa_gtyp_fn_eff(Ty), Fneff, Emap, Mode, nil),
                case (Ps =:= nil orelse Ps =:= []) of
                    true -> xa_gtyp_rw_eff_eval(Rt, Fneff, Emap, Mode, al_cons([1, nil, Ef], Kstk));
                    false -> xa_gtyp_rw_eff_eval(al_car(Ps), Fneff, Emap, Mode, al_cons([0, nil, al_cdr(Ps), Rt, Ef], Kstk))
                end;
                false -> case (Tg =:= "?") of
                    true -> xa_gtyp_rw_eff_eval(al_nth(1, Ty), Fneff, Emap, Mode, al_cons([2, xa_nth_safe(2, Ty)], Kstk));
                    false -> case (Tg =:= "values") of
                        true -> Ts = al_nth(1, Ty),
                        Fl = xa_nth_safe(2, Ty),
                        case (Ts =:= nil orelse Ts =:= []) of
                            true -> xa_gtyp_rw_eff_cont(Ty, Fneff, Emap, Mode, Kstk);
                            false -> xa_gtyp_rw_eff_eval(al_car(Ts), Fneff, Emap, Mode, al_cons([3, nil, al_cdr(Ts), Fl], Kstk))
                        end;
                        false -> case ((Tg =:= "g") orelse (Tg =:= "m")) of
                            true -> Args = al_nth(2, Ty),
                            Lits = xa_nth_safe(3, Ty),
                            case (Args =:= nil orelse Args =:= []) of
                                true -> xa_gtyp_rw_eff_cont(Ty, Fneff, Emap, Mode, Kstk);
                                false ->
                                    xa_gtyp_rw_eff_eval(
                                        al_car(Args),
                                        Fneff,
                                        Emap,
                                        Mode,
                                        al_cons([4, Tg, al_nth(1, Ty), nil, al_cdr(Args), Lits], Kstk)
                                    )
                            end;
                            false -> case (Tg =:= "or") of
                                true -> Ms = al_nth(1, Ty),
                                case al_null((is_list(Ms) andalso Ms =/= [])) of
                                    true -> xa_gtyp_rw_eff_cont(Ty, Fneff, Emap, Mode, Kstk);
                                    false ->
                                        xa_gtyp_rw_eff_eval(
                                            al_car(Ms),
                                            Fneff,
                                            Emap,
                                            Mode,
                                            al_cons([5, nil, al_cdr(Ms), xa_nth_safe(2, Ty)], Kstk)
                                        )
                                end;
                                false -> case (Tg =:= "u") of
                                    true -> xa_gtyp_rw_eff_eval(al_nth(1, Ty), Fneff, Emap, Mode, al_cons([6, al_nth(2, Ty)], Kstk));
                                    false -> case (Tg =:= "eff") of
                                        true -> xa_gtyp_rw_eff_cont(xa_gtyp_eff_subst_one(Ty, Fneff, Emap, Mode, true), Fneff, Emap, Mode, Kstk);
                                        false -> case (Tg =:= "vn") of
                                            true -> xa_gtyp_rw_eff_eval(
                                                al_nth(2, Ty),
                                                Fneff,
                                                Emap,
                                                Mode,
                                                al_cons([8, al_nth(1, Ty), al_nth(3, Ty), xa_nth_safe(4, Ty)], Kstk)
                                            );
                                            false -> xa_gtyp_rw_eff_cont(Ty, Fneff, Emap, Mode, Kstk)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Continuation step for `xa-gtyp-rw-eff-eval` rebuilding rewritten function, optional, values, unique, union, and container types.
xa_gtyp_rw_eff_cont(Val, Fneff, Emap, Mode, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            K = al_car(Fr),
            case (K =:= 0) of
                true -> Ndone = al_cons(Val, al_nth(1, Fr)),
                Todo = al_nth(2, Fr),
                case (Todo =:= nil orelse Todo =:= []) of
                    true ->
                        xa_gtyp_rw_eff_eval(
                            al_nth(3, Fr),
                            Fneff,
                            Emap,
                            Mode,
                            al_cons([1, lists:reverse(Ndone), al_nth(4, Fr)], Rem)
                        );
                    false ->
                        xa_gtyp_rw_eff_eval(
                            al_car(Todo),
                            Fneff,
                            Emap,
                            Mode,
                            al_cons([0, Ndone, al_cdr(Todo), al_nth(3, Fr), al_nth(4, Fr)], Rem)
                        )
                end;
                false -> case (K =:= 1) of
                    true -> xa_gtyp_rw_eff_cont(xa_gtyp_mk_fn(al_nth(1, Fr), Val, al_nth(2, Fr)), Fneff, Emap, Mode, Rem);
                    false -> case (K =:= 2) of
                        true -> Inf = al_nth(1, Fr),
                        xa_gtyp_rw_eff_cont(
                            case (Inf =:= nil orelse Inf =:= []) of
                                true -> ["?", Val];
                                false -> ["?", Val, Inf]
                            end,
                            Fneff,
                            Emap,
                            Mode,
                            Rem
                        );
                        false -> case (K =:= 3) of
                            true -> Ndone_1 = al_cons(Val, al_nth(1, Fr)),
                            Todo_1 = al_nth(2, Fr),
                            case (Todo_1 =:= nil orelse Todo_1 =:= []) of
                                true ->
                                    Fl = al_nth(3, Fr),
                                    xa_gtyp_rw_eff_cont(
                                        case (Fl =:= nil orelse Fl =:= []) of
                                            true -> ["values", lists:reverse(Ndone_1)];
                                            false -> ["values", lists:reverse(Ndone_1), Fl]
                                        end,
                                        Fneff,
                                        Emap,
                                        Mode,
                                        Rem
                                    );
                                false ->
                                    xa_gtyp_rw_eff_eval(
                                        al_car(Todo_1),
                                        Fneff,
                                        Emap,
                                        Mode,
                                        al_cons([3, Ndone_1, al_cdr(Todo_1), al_nth(3, Fr)], Rem)
                                    )
                            end;
                            false -> case (K =:= 5) of
                                true -> Ndone_2 = al_cons(Val, al_nth(1, Fr)),
                                Todo_2 = al_nth(2, Fr),
                                Inf_1 = al_nth(3, Fr),
                                case (Todo_2 =:= nil orelse Todo_2 =:= []) of
                                    true -> xa_gtyp_rw_eff_cont(xa_gtyp_mk_or_k(lists:reverse(Ndone_2), Inf_1), Fneff, Emap, Mode, Rem);
                                    false ->
                                        xa_gtyp_rw_eff_eval(
                                            al_car(Todo_2),
                                            Fneff,
                                            Emap,
                                            Mode,
                                            al_cons([5, Ndone_2, al_cdr(Todo_2), Inf_1], Rem)
                                        )
                                end;
                                false -> case (K =:= 6) of
                                    true -> xa_gtyp_rw_eff_eval(al_nth(1, Fr), Fneff, Emap, Mode, al_cons([7, Val], Rem));
                                    false -> case (K =:= 7) of
                                        true -> xa_gtyp_rw_eff_cont(["u", al_nth(1, Fr), Val], Fneff, Emap, Mode, Rem);
                                        false -> case (K =:= 8) of
                                            true -> xa_gtyp_rw_eff_cont(
                                                xa_gtyp_mk_vn_k(al_nth(1, Fr), Val, al_nth(2, Fr), al_nth(3, Fr)),
                                                Fneff,
                                                Emap,
                                                Mode,
                                                Rem
                                            );
                                            false -> Ndone_3 = al_cons(Val, al_nth(3, Fr)),
                                            Todo_3 = al_nth(4, Fr),
                                            case (Todo_3 =:= nil orelse Todo_3 =:= []) of
                                                true ->
                                                    Lits = al_nth(5, Fr),
                                                    xa_gtyp_rw_eff_cont(
                                                        case (Lits =:= nil orelse Lits =:= []) of
                                                            true -> [al_nth(1, Fr), al_nth(2, Fr), lists:reverse(Ndone_3)];
                                                            false -> [al_nth(1, Fr), al_nth(2, Fr), lists:reverse(Ndone_3), Lits]
                                                        end,
                                                        Fneff,
                                                        Emap,
                                                        Mode,
                                                        Rem
                                                    );
                                                false ->
                                                    xa_gtyp_rw_eff_eval(
                                                        al_car(Todo_3),
                                                        Fneff,
                                                        Emap,
                                                        Mode,
                                                        al_cons([4, al_nth(1, Fr), al_nth(2, Fr), Ndone_3, al_cdr(Todo_3), al_nth(5, Fr)], Rem)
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

%% Applies `xa-gtyp-rw-eff-eval` to every type in `pts`.
xa_gtyp_rw_eff_list(Pts, Fneff, Emap, Mode, Acc) ->
    case (Pts =:= nil orelse Pts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_gtyp_rw_eff_list(
                al_cdr(Pts),
                Fneff,
                Emap,
                Mode,
                al_cons(xa_gtyp_rw_eff_eval(al_car(Pts), Fneff, Emap, Mode, nil), Acc)
            )
    end.

%% Merges an actual effect `aef` (or `'dyn` when `nil`) into `emap` for each effect variable in `pevs` belonging to
%% `fneff`. A non-nil `invp` marks an INVARIANT occurrence (the effect argument of a nominal type such as `(Sink !e)`),
%% where a second, different actual effect is a type error rather than a bitwise union: `(Sink !pure)` and `(Sink !io)`
%% are unrelated types, so one `!e` can never stand for both.
xa_gtyp_bind_eff_evars_k(Pevs, Aef, Fneff, Emap, Invp) ->
    case (Pevs =:= nil orelse Pevs =:= []) of
        true -> Emap;
        false ->
            Ev = al_car(Pevs),
            case (is_list(Ev) andalso al_truthy(xa_str_in_list_p(Ev, Fneff))) of
                true ->
                    Hit = xa_avl_get(Ev, Emap),
                    _Ic = xa_gtyp_chk_eff_invariant(Ev, Hit, Aef, Invp),
                    Nval = case ((not (Hit =:= nil orelse Hit =:= [])) andalso (al_cdr(Hit) =:= ndyn)) of
                        true -> ndyn;
                        false -> case (Aef =:= nil orelse Aef =:= []) of
                            true -> dyn;
                            false -> case (Hit =:= nil orelse Hit =:= []) of
                                true -> Aef;
                                false -> case (al_cdr(Hit) =:= dyn) of
                                    true -> dyn;
                                    false -> [
                                        "eff",
                                        (al_nth(1, al_cdr(Hit)) bor al_nth(1, Aef)),
                                        xa_fncap_union_caps(al_nth(2, Aef), al_nth(2, al_cdr(Hit)))
                                    ]
                                end
                            end
                        end
                    end,
                    xa_gtyp_bind_eff_evars_k(al_cdr(Pevs), Aef, Fneff, xa_avl_put(Ev, Nval, Emap), Invp);
                false -> xa_gtyp_bind_eff_evars_k(al_cdr(Pevs), Aef, Fneff, Emap, Invp)
            end
    end.

%% Rejects a second, different effect bound to the same effect variable at an invariant occurrence, comparing
%% effect sets order-insensitively and rejecting a definite non-!dyn effect paired with an unknown/dynamic one.
xa_gtyp_chk_eff_invariant(Ev, Hit, Aef, Invp) ->
    case ((Invp =:= nil orelse Invp =:= []) orelse
        (Hit =:= nil orelse Hit =:= []) orelse
        (Aef =:= nil orelse Aef =:= [])) of
        true -> true;
        false -> case ((al_cdr(Hit) =:= dyn) orelse (al_cdr(Hit) =:= ndyn)) of
            true -> case al_truthy(xa_gtyp_eff_definite_p(Aef)) of
                true -> error(("Type error: effect argument !" ++ (Ev ++ (" of an invariant type is bound to both !dyn and " ++ xa_gtyp_fmt_eff(Aef)))));
                false -> true
            end;
            false -> case al_null(xa_gtyp_eff_eq_p(al_cdr(Hit), Aef)) of
                true -> error(("Type error: effect argument !" ++ (Ev ++ (" of an invariant type is bound to both " ++ (xa_gtyp_fmt_eff(al_cdr(Hit)) ++ (" and " ++ xa_gtyp_fmt_eff(Aef)))))));
                false -> true
            end
        end
    end.

%% Marks each effect variable of `fneff` in `evs` as `'ndyn` in invariant map `imap`, rejecting a conflict with an
%% already-pinned definite non-!dyn invariant effect.
xa_gtyp_bind_eff_inv_unk(Evs, Fneff, Imap) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> Imap;
        false ->
            Ev = al_car(Evs),
            case (is_list(Ev) andalso al_truthy(xa_str_in_list_p(Ev, Fneff))) of
                true ->
                    Hit = xa_avl_get(Ev, Imap),
                    case ((not (Hit =:= nil orelse Hit =:= [])) andalso
                        al_pairp(al_cdr(Hit)) andalso
                        al_truthy(xa_gtyp_eff_definite_p(al_cdr(Hit)))) of
                        true -> error(("Type error: effect argument !" ++ (Ev ++ (" of an invariant type is bound to both " ++ (xa_gtyp_fmt_eff(al_cdr(Hit)) ++ " and !dyn")))));
                        false -> xa_gtyp_bind_eff_inv_unk(al_cdr(Evs), Fneff, xa_avl_put(Ev, ndyn, Imap))
                    end;
                false -> xa_gtyp_bind_eff_inv_unk(al_cdr(Evs), Fneff, Imap)
            end
    end.

%% Covariant binding of effect variables, used where a wider effect still accepts a narrower actual one
%% (a callback parameter's own `(fn ... !e)` annotation).
xa_gtyp_bind_eff_evars(Pevs, Aef, Fneff, Emap) ->
    xa_gtyp_bind_eff_evars_k(Pevs, Aef, Fneff, Emap, nil).

%% Pushes parallel `(param-type . actual-type)` pairs onto a worklist `stk`.
xa_gtyp_push_type_pairs(Ps, As, Stk) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (As =:= nil orelse As =:= [])) of
        true -> Stk;
        false -> xa_gtyp_push_type_pairs(al_cdr(Ps), al_cdr(As), al_cons(al_cons(al_car(Ps), al_car(As)), Stk))
    end.

%% Pushes parallel `(list param-type actual-type invp)` items onto the effect-binding worklist `stk`.
xa_gtyp_push_eff_pairs(Ps, As, Invp, Stk) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (As =:= nil orelse As =:= [])) of
        true -> Stk;
        false -> xa_gtyp_push_eff_pairs(al_cdr(Ps), al_cdr(As), Invp, al_cons([al_car(Ps), al_car(As), Invp], Stk))
    end.

%% Pushes `(list pt at_i invp)` for every actual type in `ats` onto `stk`.
xa_gtyp_push_eff_one_to_all(Pt, Ats, Invp, Stk) ->
    case (Ats =:= nil orelse Ats =:= []) of
        true -> Stk;
        false -> xa_gtyp_push_eff_one_to_all(Pt, al_cdr(Ats), Invp, al_cons([Pt, al_car(Ats), Invp], Stk))
    end.

%% Pushes `(list pt_i at invp)` for every parameter type in `pts` onto `stk`.
xa_gtyp_push_eff_all_to_one(Pts, At, Invp, Stk) ->
    case (Pts =:= nil orelse Pts =:= []) of
        true -> Stk;
        false -> xa_gtyp_push_eff_all_to_one(al_cdr(Pts), At, Invp, al_cons([al_car(Pts), At, Invp], Stk))
    end.

%% Tests whether a union member has the same head shape as the actual argument type, so only the member
%% that can really be instantiated at this call site contributes effect bindings.
xa_gtyp_eff_or_shape_p(M, At) ->
    ((is_list(M) andalso M =/= []) andalso
        (is_list(At) andalso At =/= []) andalso
        (al_car(M) =:= al_car(At))).

%% Pushes the shape-matching members of a closed union onto the effect-binding worklist, carrying `invp`
%% so a union-wrapped callback (`(or (fn (i64) i64 !e) i64)`) still binds `!e` from the actual argument.
xa_gtyp_push_eff_or(Ms, At, Invp, Stk) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Stk;
        false -> case al_truthy(xa_gtyp_eff_or_shape_p(al_car(Ms), At)) of
            true -> xa_gtyp_push_eff_or(al_cdr(Ms), At, Invp, al_cons([al_car(Ms), At, Invp], Stk));
            false -> xa_gtyp_push_eff_or(al_cdr(Ms), At, Invp, Stk)
        end
    end.

%% Pushes the shape-matching cross product of a union parameter's members and a union ACTUAL's members, so
%% `(or (Router !e) i64)` still binds `!e` when the argument is itself the union `(or (Router !io) i64)`.
xa_gtyp_push_eff_or_ors(Ms, Ats, Invp, Stk) ->
    case (Ats =:= nil orelse Ats =:= []) of
        true -> Stk;
        false -> xa_gtyp_push_eff_or_ors(Ms, al_cdr(Ats), Invp, xa_gtyp_push_eff_or(Ms, al_car(Ats), Invp, Stk))
    end.

%% Element terms an actual vector-like type offers to one parameter element position: `(vec T)` and
%% `(vec T N)` offer their element, a heterogeneous or tuple term offers each slot, so a cross-tag
%% coercion (`(vec (fn ... !e))` from `(vec (fn ... !io) 2)`) never drops the effect binding.
xa_gtyp_eff_vec_elems(At) ->
    case al_null((is_list(At) andalso At =/= [])) of
        true -> nil;
        false -> case (al_car(At) =:= "vn") of
            true -> [al_nth(2, At)];
            false -> case ((al_car(At) =:= "g") andalso
                al_truthy(xa_str_in(al_nth(1, At), "vec", "tuple", "list", "pvec"))) of
                true -> al_nth(2, At);
                false -> case ((al_car(At) =:= "h") andalso al_truthy(xa_str_in(al_nth(1, At), "vec", "list"))) of
                    true -> al_nth(2, At);
                    false -> nil
                end
            end
        end
    end.

%% Tests whether a parameter type tag names a sequence container whose single element position accepts
%% every slot of a differently tagged actual sequence (`(list T)` from a `(pair A B)`, `(vec T)` from a tuple).
xa_gtyp_eff_seq_tag_p(Nm) ->
    xa_str_in(Nm, "vec", "list", "pvec", "tuple").

%% Marks every effect variable of `fneff` in `evs` as bound to an UNKNOWN effect `val` (`'dyn` or `'ndyn`, see
%% `xa-gtyp-subst-eff-vars-loop`); `'ndyn` absorbs every other binding and `'dyn` absorbs all but `'ndyn`.
xa_gtyp_bind_eff_mark(Evs, Fneff, Emap, Val) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> Emap;
        false ->
            Ev = al_car(Evs),
            case (is_list(Ev) andalso al_truthy(xa_str_in_list_p(Ev, Fneff))) of
                true ->
                    Hit = xa_avl_get(Ev, Emap),
                    xa_gtyp_bind_eff_mark(
                        al_cdr(Evs),
                        Fneff,
                        case ((not (Hit =:= nil orelse Hit =:= [])) andalso (al_cdr(Hit) =:= ndyn)) of
                            true -> Emap;
                            false -> xa_avl_put(Ev, Val, Emap)
                        end,
                        Val
                    );
                false -> xa_gtyp_bind_eff_mark(al_cdr(Evs), Fneff, Emap, Val)
            end
    end.

%% Tags every type in `pts` with invariant flag `invp`, prepending `(cons ty invp)` items onto `acc`.
xa_gtyp_tag_inv_list(Pts, Invp, Acc) ->
    case al_null((is_list(Pts) andalso Pts =/= [])) of
        true -> Acc;
        false -> xa_gtyp_tag_inv_list(al_cdr(Pts), Invp, al_cons(al_cons(al_car(Pts), Invp), Acc))
    end.

%% Tags each type argument of a `("g"/"m" name args)` term with per-position invariance (`'strict` and `'contra`
%% force `t`), prepending `(cons arg ninv)` items onto `acc`.
xa_gtyp_tag_inv_g(Name, Mode, Args, Invp, Idx, Subst, Acc) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> Acc;
        false ->
            M = xa_gtyp_inv_mode_at(Name, Mode, Idx, Subst),
            Ninv = case Invp of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((M =:= strict) orelse (M =:= contra))
            end,
            xa_gtyp_tag_inv_g(
                Name,
                Mode,
                al_cdr(Args),
                Invp,
                (Idx + 1),
                Subst,
                al_cons(al_cons(al_car(Args), Ninv), Acc)
            )
    end.

%% Pushes paired `("g"/"m" name args)` parameter and actual types onto `xa-gtyp-bind-eff-work`'s worklist using
%% each argument position's computed variance (`'strict` and `'contra` force `ninv = t`).
xa_gtyp_push_eff_g_pairs(Name, Mode, Pts, Ats, Invp, Idx, Subst, Acc) ->
    case (al_null((is_list(Pts) andalso Pts =/= [])) orelse al_null((is_list(Ats) andalso Ats =/= []))) of
        true -> Acc;
        false ->
            M = xa_gtyp_inv_mode_at(Name, Mode, Idx, Subst),
            Ninv = case ((Invp =:= nil orelse Invp =:= []) andalso al_truthy(xa_gtyp_eff_cov_at_p(Name, Idx, Subst))) of
                true -> cov;
                false -> case (al_truthy(Invp) orelse (M =:= strict) orelse (M =:= contra)) of
                    true -> true;
                    false -> nil
                end
            end,
            xa_gtyp_push_eff_g_pairs(
                Name,
                Mode,
                al_cdr(Pts),
                al_cdr(Ats),
                Invp,
                (Idx + 1),
                Subst,
                al_cons([al_car(Pts), al_car(Ats), Ninv], Acc)
            )
    end.

%% Splits the effect variables a worklist of `(type . invp)` items mentions into `(fnevs . nomevs)`:
%% covariant callback effect slots go to `fnevs`, while nominal effect arguments (`!e` of `(Router !e)`),
%% function parameter types, and anything nested inside an invariant (`'strict`) or contravariant (`'contra`)
%% container/nominal position go to `nomevs`.
xa_gtyp_type_evars_split(Stk, Fnevs, Nomevs, Subst) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(Fnevs, Nomevs);
        false ->
            It = al_car(Stk),
            T0 = al_car(It),
            Invp = al_cdr(It),
            Rem = al_cdr(Stk),
            case al_null((is_list(T0) andalso T0 =/= [])) of
                true -> xa_gtyp_type_evars_split(Rem, Fnevs, Nomevs, Subst);
                false -> case (al_car(T0) =:= "eff") of
                    true -> xa_gtyp_type_evars_split(Rem, Fnevs, xa_fncap_union_caps(al_nth(2, T0), Nomevs), Subst);
                    false -> case (al_car(T0) =:= "fn") of
                        true -> Ef = xa_gtyp_fn_eff(T0),
                        R1 = al_cons(al_cons(al_nth(2, T0), Invp), xa_gtyp_tag_inv_list(al_nth(1, T0), true, Rem)),
                        case al_truthy(Invp) of
                            true ->
                                xa_gtyp_type_evars_split(
                                    R1,
                                    Fnevs,
                                    case (is_list(Ef) andalso Ef =/= []) of
                                        true -> xa_fncap_union_caps(al_nth(2, Ef), Nomevs);
                                        false -> Nomevs
                                    end,
                                    Subst
                                );
                            false ->
                                xa_gtyp_type_evars_split(
                                    R1,
                                    case (is_list(Ef) andalso Ef =/= []) of
                                        true -> xa_fncap_union_caps(al_nth(2, Ef), Fnevs);
                                        false -> Fnevs
                                    end,
                                    Nomevs,
                                    Subst
                                )
                        end;
                        false -> case ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m")) of
                            true -> Lits = xa_nth_safe(3, T0),
                            Nm = al_nth(1, T0),
                            xa_gtyp_type_evars_split(
                                xa_gtyp_tag_inv_g(
                                    Nm,
                                    xa_gtyp_inv_mode(Nm),
                                    al_nth(2, T0),
                                    Invp,
                                    0,
                                    Subst,
                                    case (is_list(Lits) andalso Lits =/= []) of
                                        true -> xa_gtyp_tag_inv_list(Lits, Invp, Rem);
                                        false -> Rem
                                    end
                                ),
                                Fnevs,
                                Nomevs,
                                Subst
                            );
                            false -> case (al_car(T0) =:= "h") of
                                true -> Lits_1 = xa_nth_safe(2, T0),
                                xa_gtyp_type_evars_split(
                                    case (is_list(Lits_1) andalso Lits_1 =/= []) of
                                        true -> xa_gtyp_tag_inv_list(Lits_1, Invp, Rem);
                                        false -> Rem
                                    end,
                                    Fnevs,
                                    Nomevs,
                                    Subst
                                );
                                false -> case ((al_car(T0) =:= "or") orelse (al_car(T0) =:= "values")) of
                                    true -> xa_gtyp_type_evars_split(xa_gtyp_tag_inv_list(al_nth(1, T0), Invp, Rem), Fnevs, Nomevs, Subst);
                                    false -> case (al_car(T0) =:= "?") of
                                        true -> xa_gtyp_type_evars_split(al_cons(al_cons(al_nth(1, T0), Invp), Rem), Fnevs, Nomevs, Subst);
                                        false -> case (al_car(T0) =:= "u") of
                                            true -> xa_gtyp_type_evars_split(
                                                [al_cons(al_nth(1, T0), Invp) | al_cons(al_cons(al_nth(2, T0), Invp), Rem)],
                                                Fnevs,
                                                Nomevs,
                                                Subst
                                            );
                                            false -> case (al_car(T0) =:= "vn") of
                                                true -> xa_gtyp_type_evars_split(al_cons(al_cons(al_nth(2, T0), Invp), Rem), Fnevs, Nomevs, Subst);
                                                false -> xa_gtyp_type_evars_split(Rem, Fnevs, Nomevs, Subst)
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

%% Binds every effect variable of `fneff` mentioned in `pts` (under invariant flag `invp` and substitution `subst`)
%% to an unknown effect, updating `(emap . imap)`: covariant slots mark `'dyn` in `emap`, nominal/invariant/
%% contravariant slots mark `'ndyn` in `imap`.
xa_gtyp_bind_eff_unknown_pair(Pts, Invp, Fneff, Subst, Emap, Imap) ->
    Sp = xa_gtyp_type_evars_split(xa_gtyp_tag_inv_list(Pts, Invp, nil), nil, nil, Subst),
    al_cons(xa_gtyp_bind_eff_mark(al_car(Sp), Fneff, Emap, dyn), xa_gtyp_bind_eff_inv_unk(al_cdr(Sp), Fneff, Imap)).

%% Reconciles invariant (`imap`) and covariant (`emap`) effect bindings for every callee effect parameter:
%% each invariant binding pins the parameter's exact effect, and any covariant binding must be a sub-effect of it.
xa_gtyp_reconcile_eff_maps(Fneff, Emap, Imap) ->
    case (Fneff =:= nil orelse Fneff =:= []) of
        true -> Emap;
        false ->
            Ev = al_car(Fneff),
            Ihit = xa_avl_get(Ev, Imap),
            Chit = xa_avl_get(Ev, Emap),
            case (Ihit =:= nil orelse Ihit =:= []) of
                true -> xa_gtyp_reconcile_eff_maps(al_cdr(Fneff), Emap, Imap);
                false -> case ((al_cdr(Ihit) =:= ndyn) orelse (al_cdr(Ihit) =:= dyn)) of
                    true -> Nval = case ((al_cdr(Ihit) =:= ndyn) orelse
                        ((not (Chit =:= nil orelse Chit =:= [])) andalso (al_cdr(Chit) =:= ndyn))) of
                        true -> ndyn;
                        false -> dyn
                    end,
                    xa_gtyp_reconcile_eff_maps(al_cdr(Fneff), xa_avl_put(Ev, Nval, Emap), Imap);
                    false -> case (Chit =:= nil orelse Chit =:= []) of
                        true -> xa_gtyp_reconcile_eff_maps(al_cdr(Fneff), xa_avl_put(Ev, al_cdr(Ihit), Emap), Imap);
                        false -> case ((al_cdr(Chit) =:= dyn) orelse (al_cdr(Chit) =:= ndyn)) of
                            true -> case al_truthy(xa_gtyp_eff_definite_p(al_cdr(Ihit))) of
                                true -> error(("Type error: effect argument !" ++ (Ev ++ (" of an invariant type is bound to both " ++ (xa_gtyp_fmt_eff(al_cdr(Ihit)) ++ " and !dyn")))));
                                false -> xa_gtyp_reconcile_eff_maps(al_cdr(Fneff), xa_avl_put(Ev, al_cdr(Ihit), Emap), Imap)
                            end;
                            false -> case al_truthy(xa_gtyp_eff_sub_p(al_cdr(Chit), al_cdr(Ihit))) of
                                true -> xa_gtyp_reconcile_eff_maps(al_cdr(Fneff), xa_avl_put(Ev, al_cdr(Ihit), Emap), Imap);
                                false -> error(("Type error: effect argument !" ++ (Ev ++ (" of an invariant type is bound to both " ++ (xa_gtyp_fmt_eff(al_cdr(Ihit)) ++ (" and " ++ xa_gtyp_fmt_eff(al_cdr(Chit))))))))
                            end
                        end
                    end
                end
            end
    end.

%% Effect variables of `fneff` that no raw parameter type in `rawps` mentions: only the return type publishes
%% them, so no argument can bind them.
xa_gtyp_ret_only_evars(Rawps, Fneff) ->
    case (Fneff =:= nil orelse Fneff =:= []) of
        true -> nil;
        false -> xa_gtyp_evars_minus(Fneff, xa_fncap_rawt_evars(Rawps, nil), nil)
    end.

%% The `("eff" mask nil)` record of `fn`'s own inferred capabilities when it has return-only effect variables
%% and some capability, else nil. Every callable `fn`'s body builds into its result is charged to `fn`, so those
%% capabilities bound what a callback typed with such a variable can do; a function with none keeps the variable
%% polymorphic, as the phantom effect argument of a generated constructor (`make-Phantom`) needs.
xa_gtyp_ret_only_eff(Fn, Rawps, Fneff, St0) ->
    case al_null(xa_gtyp_ret_only_evars(Rawps, Fneff)) of
        true -> nil;
        false ->
            Ce = xa_gtyp_fn_cap_eff(Fn, St0),
            M = case (is_list(Ce) andalso Ce =/= []) of
                true -> al_nth(1, Ce);
                false -> 0
            end,
            case (is_number(M) andalso (not (M =:= 0))) of
                true -> ["eff", M, nil];
                false -> nil
            end
    end.

%% Binds each effect variable of `evs` the call left unbound in `emap` to `eff`.
xa_gtyp_bind_ro_loop(Evs, Eff, Emap) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> Emap;
        false -> case (not al_null(xa_avl_get(al_car(Evs), Emap))) of
            true -> xa_gtyp_bind_ro_loop(al_cdr(Evs), Eff, Emap);
            false -> xa_gtyp_bind_ro_loop(al_cdr(Evs), Eff, xa_avl_put(al_car(Evs), Eff, Emap))
        end
    end.

%% Binds the return-only effect variables of a call to `hn` to `hn`'s own capabilities (`xa-gtyp-ret-only-eff`),
%% so `(specs ls)` of `(def (specs !e) ((ls (list i64))) -> (list (ChildSpec sym sym !e)) (!io !actors !e) ...)`
%% reads back as `(list (ChildSpec sym sym (!io !actors)))`, never as a polymorphic result passing for `!pure`.
xa_gtyp_bind_ret_only(Hn, Rawps, Fneff, St0, Emap) ->
    Eff = xa_gtyp_ret_only_eff(Hn, Rawps, Fneff, St0),
    case (Eff =:= nil orelse Eff =:= []) of
        true -> Emap;
        false -> xa_gtyp_bind_ro_loop(xa_gtyp_ret_only_evars(Rawps, Fneff), Eff, Emap)
    end.

%% Extends the skolem type map of `fn`'s body check so each return-only effect variable reads as `fn`'s own
%% capabilities (`xa-gtyp-ret-only-eff`), exactly what every call site binds it to.
xa_gtyp_ret_only_tmap(Fn, Rawps, St0, Tmap) ->
    Fneff = case (St0 =:= nil orelse St0 =:= []) of
        true -> nil;
        false -> xa_sb_get_val((" ?gfneff:" ++ Fn), St0)
    end,
    Eff = xa_gtyp_ret_only_eff(Fn, Rawps, Fneff, St0),
    case (Eff =:= nil orelse Eff =:= []) of
        true -> Tmap;
        false -> xa_gtyp_ro_tmap_loop(xa_gtyp_ret_only_evars(Rawps, Fneff), Eff, Tmap)
    end.

%% Maps the effect token `!ev` of each `ev` in `evs` to `eff` in `tmap`.
xa_gtyp_ro_tmap_loop(Evs, Eff, Tmap) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> Tmap;
        false -> xa_gtyp_ro_tmap_loop(al_cdr(Evs), Eff, xa_avl_put(("!" ++ al_car(Evs)), Eff, Tmap))
    end.

%% True when actual type `at` says nothing about the effects the structured parameter type `pt` carries: gradual
%% `any`, an unbound unification variable, the heterogeneous-slot marker, a heterogeneous literal that records no
%% element types, or a bare container name standing for any instance of `pt`. A `(Router !e)` parameter met by
%% such an argument cannot bind `!e`; leaving it unbound would charge nothing for the callbacks inside.
xa_gtyp_eff_at_unknown_p(Pt, At) ->
    case (At =:= nil orelse At =:= []) of
        true -> true;
        false -> case (At =:= "__het__") of
            true -> true;
            false -> case is_list(At) of
                true -> case ((al_car(Pt) =:= "g") orelse (al_car(Pt) =:= "m")) of
                    true ->
                        xa_gtyp_gradual_compat_p(Pt, At);
                    false -> nil
                end;
                false -> case (al_car(At) =:= "uv") of
                    true -> true;
                    false -> case (al_car(At) =:= "h") of
                        true -> al_null(xa_gtyp_het_elems(At));
                        false -> nil
                    end
                end
            end
        end
    end.

%% Explicit-worklist matcher binding callee effect parameters `fneff` from instantiated param types and actual arg
%% types. Each worklist entry carries `(list pt at invp)` so nominal effect arguments and types nested inside a
%% strict invariant container (`(pid M)`) pin exact bindings in `imap`, while covariant callback occurrences collect
%% lower bounds in `emap` checked as sub-effects by `xa-gtyp-reconcile-eff-maps`.
xa_gtyp_bind_eff_work(Stk, Fneff, Subst, Emap, Imap) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> xa_gtyp_reconcile_eff_maps(Fneff, Emap, Imap);
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            Pt = al_nth(0, It),
            At = xa_gtyp_deref(al_nth(1, It), Subst),
            Invp = al_nth(2, It),
            case ((Pt =:= nil orelse Pt =:= []) orelse
                al_null((is_list(Pt) andalso Pt =/= [])) orelse
                (At =:= "nil") orelse
                (At =:= "__err__")) of
                true -> xa_gtyp_bind_eff_work(Rem, Fneff, Subst, Emap, Imap);
                false ->
                    Tg = al_car(Pt),
                    case (al_null(xa_str_in(Tg, "eff", "fn", "?", "or")) andalso
                        al_truthy(xa_gtyp_eff_at_unknown_p(Pt, At))) of
                        true -> Res = xa_gtyp_bind_eff_unknown_pair([Pt], Invp, Fneff, Subst, Emap, Imap),
                        xa_gtyp_bind_eff_work(Rem, Fneff, Subst, al_car(Res), al_cdr(Res));
                        false -> case ((is_list(At) andalso At =/= []) andalso (al_car(At) =:= "u")) of
                            true -> xa_gtyp_bind_eff_work(
                                [[Pt, al_nth(1, At), Invp] | al_cons([Pt, al_nth(2, At), Invp], Rem)],
                                Fneff,
                                Subst,
                                Emap,
                                Imap
                            );
                            false -> case ((not (Tg =:= "or")) andalso al_truthy(xa_gtyp_or_p(At))) of
                                true -> xa_gtyp_bind_eff_work(
                                    xa_gtyp_push_eff_one_to_all(Pt, al_nth(1, At), Invp, Rem),
                                    Fneff,
                                    Subst,
                                    Emap,
                                    Imap
                                );
                                false -> case ((not (Tg =:= "?")) andalso (is_list(At) andalso At =/= []) andalso (al_car(At) =:= "?")) of
                                    true -> xa_gtyp_bind_eff_work(al_cons([Pt, al_nth(1, At), Invp], Rem), Fneff, Subst, Emap, Imap);
                                    false -> case (Tg =:= "fn") of
                                        true -> Pef = xa_gtyp_fn_eff(Pt),
                                        Atfn = ((is_list(At) andalso At =/= []) andalso (al_car(At) =:= "fn")),
                                        Aef0 = case al_truthy(Atfn) of
                                            true -> xa_gtyp_fn_eff(At);
                                            false -> nil
                                        end,
                                        Aef = case ((is_list(Aef0) andalso Aef0 =/= []) andalso
                                            al_truthy(xa_gtyp_evars_has_euv_p(al_nth(2, Aef0)))) of
                                            true -> nil;
                                            false -> Aef0
                                        end,
                                        Hasp = case (not (Pef =:= nil orelse Pef =:= [])) of
                                            true ->
                                                xa_gtyp_evars_any_in_p(al_nth(2, Pef), Fneff);
                                            false -> nil
                                        end,
                                        Emap1 = case ((Invp =:= nil orelse Invp =:= []) andalso al_truthy(Hasp)) of
                                            true -> xa_gtyp_bind_eff_evars(al_nth(2, Pef), Aef, Fneff, Emap);
                                            false -> Emap
                                        end,
                                        Imap1 = case ((not (Invp =:= nil orelse Invp =:= [])) andalso al_truthy(Hasp)) of
                                            true ->
                                                case (not (Aef =:= nil orelse Aef =:= [])) of
                                                    true -> xa_gtyp_bind_eff_evars_k(al_nth(2, Pef), Aef, Fneff, Imap, true);
                                                    false -> xa_gtyp_bind_eff_inv_unk(al_nth(2, Pef), Fneff, Imap)
                                                end;
                                            false -> Imap
                                        end,
                                        case al_truthy(Atfn) of
                                            true ->
                                                xa_gtyp_bind_eff_work(
                                                    xa_gtyp_push_eff_pairs(
                                                        al_nth(1, Pt),
                                                        al_nth(1, At),
                                                        true,
                                                        al_cons([al_nth(2, Pt), al_nth(2, At), Invp], Rem)
                                                    ),
                                                    Fneff,
                                                    Subst,
                                                    Emap1,
                                                    Imap1
                                                );
                                            false ->
                                                R1 = xa_gtyp_bind_eff_unknown_pair([al_nth(2, Pt)], Invp, Fneff, Subst, Emap1, Imap1),
                                                R2 = xa_gtyp_bind_eff_unknown_pair(al_nth(1, Pt), true, Fneff, Subst, al_car(R1), al_cdr(R1)),
                                                xa_gtyp_bind_eff_work(Rem, Fneff, Subst, al_car(R2), al_cdr(R2))
                                        end;
                                        false -> case (Tg =:= "?") of
                                            true -> case ((is_list(At) andalso At =/= []) andalso (al_car(At) =:= "?")) of
                                                true -> xa_gtyp_bind_eff_work(al_cons([al_nth(1, Pt), al_nth(1, At), Invp], Rem), Fneff, Subst, Emap, Imap);
                                                false -> case (At =:= "nil") of
                                                    true -> xa_gtyp_bind_eff_work(Rem, Fneff, Subst, Emap, Imap);
                                                    false -> xa_gtyp_bind_eff_work(al_cons([al_nth(1, Pt), At, Invp], Rem), Fneff, Subst, Emap, Imap)
                                                end
                                            end;
                                            false -> case (((Tg =:= "g") orelse (Tg =:= "m")) andalso
                                                (is_list(At) andalso At =/= []) andalso
                                                ((al_car(At) =:= "g") orelse (al_car(At) =:= "m")) andalso
                                                (al_nth(1, Pt) =:= al_nth(1, At))) of
                                                true -> xa_gtyp_bind_eff_work(
                                                    xa_gtyp_push_eff_g_pairs(
                                                        al_nth(1, Pt),
                                                        xa_gtyp_inv_mode(al_nth(1, Pt)),
                                                        al_nth(2, Pt),
                                                        al_nth(2, At),
                                                        Invp,
                                                        0,
                                                        Subst,
                                                        Rem
                                                    ),
                                                    Fneff,
                                                    Subst,
                                                    Emap,
                                                    Imap
                                                );
                                                false -> case ((Tg =:= "g") andalso
                                                    (al_nth(1, Pt) =:= "pair") andalso
                                                    (xa_list_len(al_nth(2, Pt)) =:= 2) andalso
                                                    (is_list(At) andalso At =/= []) andalso
                                                    ((al_car(At) =:= "g") orelse (al_car(At) =:= "h")) andalso
                                                    (al_nth(1, At) =:= "list") andalso
                                                    al_pairp(al_nth(2, At))) of
                                                    true -> xa_gtyp_bind_eff_work(
                                                        [[al_nth(0, al_nth(2, Pt)), al_car(al_nth(2, At)), Invp] | al_cons([al_nth(1, al_nth(2, Pt)), At, Invp], Rem)],
                                                        Fneff,
                                                        Subst,
                                                        Emap,
                                                        Imap
                                                    );
                                                    false -> case ((Tg =:= "g") andalso
                                                        (al_nth(1, Pt) =:= "list") andalso
                                                        (xa_list_len(al_nth(2, Pt)) =:= 1) andalso
                                                        (is_list(At) andalso At =/= []) andalso
                                                        (al_car(At) =:= "g") andalso
                                                        (al_nth(1, At) =:= "pair") andalso
                                                        (xa_list_len(al_nth(2, At)) =:= 2)) of
                                                        true -> xa_gtyp_bind_eff_work(
                                                            [[al_car(al_nth(2, Pt)), al_nth(0, al_nth(2, At)), Invp] | al_cons([Pt, al_nth(1, al_nth(2, At)), Invp], Rem)],
                                                            Fneff,
                                                            Subst,
                                                            Emap,
                                                            Imap
                                                        );
                                                        false -> case ((Tg =:= "g") andalso
                                                            (al_nth(1, Pt) =:= "tuple") andalso
                                                            al_pairp(al_nth(2, Pt)) andalso
                                                            al_pairp(xa_gtyp_eff_vec_elems(At))) of
                                                            true -> Es = xa_gtyp_eff_vec_elems(At),
                                                            xa_gtyp_bind_eff_work(
                                                                case (xa_list_len(Es) =:= xa_list_len(al_nth(2, Pt))) of
                                                                    true -> xa_gtyp_push_eff_pairs(al_nth(2, Pt), Es, Invp, Rem);
                                                                    false -> xa_gtyp_push_eff_all_to_one(al_nth(2, Pt), al_car(Es), Invp, Rem)
                                                                end,
                                                                Fneff,
                                                                Subst,
                                                                Emap,
                                                                Imap
                                                            );
                                                            false -> case ((Tg =:= "g") andalso
                                                                al_truthy(xa_gtyp_eff_seq_tag_p(al_nth(1, Pt))) andalso
                                                                (xa_list_len(al_nth(2, Pt)) =:= 1) andalso
                                                                al_pairp(xa_gtyp_eff_vec_elems(At))) of
                                                                true -> xa_gtyp_bind_eff_work(
                                                                    xa_gtyp_push_eff_one_to_all(al_car(al_nth(2, Pt)), xa_gtyp_eff_vec_elems(At), Invp, Rem),
                                                                    Fneff,
                                                                    Subst,
                                                                    Emap,
                                                                    Imap
                                                                );
                                                                false -> case (Tg =:= "or") of
                                                                    true -> Ats = case ((is_list(At) andalso At =/= []) andalso (al_car(At) =:= "or")) of
                                                                        true -> al_nth(1, At);
                                                                        false -> [At]
                                                                    end,
                                                                    Sel = xa_gtyp_push_eff_or_ors(al_nth(1, Pt), Ats, Invp, nil),
                                                                    xa_gtyp_bind_eff_work(
                                                                        xa_rev_prepend(
                                                                            case (Sel =:= nil orelse Sel =:= []) of
                                                                                true -> xa_gtyp_push_eff_all_to_one(al_nth(1, Pt), At, Invp, nil);
                                                                                false -> Sel
                                                                            end,
                                                                            Rem
                                                                        ),
                                                                        Fneff,
                                                                        Subst,
                                                                        Emap,
                                                                        Imap
                                                                    );
                                                                    false -> case ((Tg =:= "values") andalso (is_list(At) andalso At =/= []) andalso (al_car(At) =:= "values")) of
                                                                        true -> xa_gtyp_bind_eff_work(
                                                                            xa_gtyp_push_eff_pairs(al_nth(1, Pt), al_nth(1, At), Invp, Rem),
                                                                            Fneff,
                                                                            Subst,
                                                                            Emap,
                                                                            Imap
                                                                        );
                                                                        false -> case (Tg =:= "vn") of
                                                                            true -> Es_1 = xa_gtyp_eff_vec_elems(At),
                                                                            xa_gtyp_bind_eff_work(
                                                                                case (Es_1 =:= nil orelse Es_1 =:= []) of
                                                                                    true -> Rem;
                                                                                    false -> xa_gtyp_push_eff_one_to_all(al_nth(2, Pt), Es_1, Invp, Rem)
                                                                                end,
                                                                                Fneff,
                                                                                Subst,
                                                                                Emap,
                                                                                Imap
                                                                            );
                                                                            false -> case ((Tg =:= "eff") andalso (Invp =:= cov)) of
                                                                                true -> Defp = ((is_list(At) andalso At =/= []) andalso
                                                                                    (al_car(At) =:= "eff") andalso
                                                                                    al_null(xa_gtyp_evars_has_euv_p(al_nth(2, At)))),
                                                                                Inp = xa_gtyp_evars_any_in_p(al_nth(2, Pt), Fneff),
                                                                                xa_gtyp_bind_eff_work(
                                                                                    Rem,
                                                                                    Fneff,
                                                                                    Subst,
                                                                                    case (al_truthy(Defp) andalso al_truthy(Inp)) of
                                                                                        true -> xa_gtyp_bind_eff_evars(al_nth(2, Pt), At, Fneff, Emap);
                                                                                        false -> Emap
                                                                                    end,
                                                                                    case ((At =:= nil orelse At =:= []) orelse (Inp =:= nil orelse Inp =:= [])) of
                                                                                        true -> Imap;
                                                                                        false -> case al_truthy(Defp) of
                                                                                            true -> Imap;
                                                                                            false -> xa_gtyp_bind_eff_inv_unk(al_nth(2, Pt), Fneff, Imap)
                                                                                        end
                                                                                    end
                                                                                );
                                                                                false -> case (Tg =:= "eff") of
                                                                                    true -> xa_gtyp_bind_eff_work(
                                                                                        Rem,
                                                                                        Fneff,
                                                                                        Subst,
                                                                                        Emap,
                                                                                        case ((At =:= nil orelse At =:= []) orelse al_null(xa_gtyp_evars_any_in_p(al_nth(2, Pt), Fneff))) of
                                                                                            true -> Imap;
                                                                                            false -> case ((is_list(At) andalso At =/= []) andalso
                                                                                                (al_car(At) =:= "eff") andalso
                                                                                                al_null(xa_gtyp_evars_has_euv_p(al_nth(2, At)))) of
                                                                                                true -> xa_gtyp_bind_eff_evars_k(al_nth(2, Pt), At, Fneff, Imap, true);
                                                                                                false -> xa_gtyp_bind_eff_inv_unk(al_nth(2, Pt), Fneff, Imap)
                                                                                            end
                                                                                        end
                                                                                    );
                                                                                    false -> Res_1 = xa_gtyp_bind_eff_unknown_pair([Pt], Invp, Fneff, Subst, Emap, Imap),
                                                                                    xa_gtyp_bind_eff_work(Rem, Fneff, Subst, al_car(Res_1), al_cdr(Res_1))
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

%% Instantiates rigid effect parameters `fneff` inside instantiated callee parameter types `iptypes` at a call site.
xa_gtyp_inst_eff_ptypes(Pts, Fneff, Acc) ->
    xa_gtyp_rw_eff_list(Pts, Fneff, nil, inst, Acc).

%% Unwraps an optional `("p" min_gid inner)` poly-scheme wrapper when inspecting local function types.
xa_gtyp_unwrap_poly(Vt) ->
    case ((is_list(Vt) andalso Vt =/= []) andalso (al_car(Vt) =:= "p")) of
        true -> al_nth(2, Vt);
        false -> Vt
    end.

%% Analyzes a callable argument executed by a higher-order form (`xa-try`, `spawn`, `pmap*`, `pfold`, `__xa_future`,
%% `__xa_par_run`, `funcall`/`apply`, or an effect-polymorphic callee) inside a lambda body, returning
%% `(list nstk nmask nevs)` or `nil` when the callee is dynamic/unknown (an `extern-c` name is never a builtin).
xa_gtyp_lam_eff_ho_arg(Targ, Shad, Env, State, Subst, Rem, Mask, Evs) ->
    case al_truthy(xa_fncap_is_inline_lam_p(Targ)) of
        true -> Lh = xa_parse_lambda_hdr(al_cdr(Targ)),
        Nshad = xa_sym_set_add_list(al_nth(1, Lh), Shad),
        [xa_push_exprs_with(Nshad, Rem, al_nth(4, Lh)), Mask, Evs];
        false -> case is_atom(Targ) of
            true -> Tn = al_str(Targ),
            case al_truthy(xa_sb_has_p(Tn, Shad)) of
                true -> nil;
                false -> case (not al_null(xa_avl_get(Tn, al_car(Env)))) of
                    true -> Vt = xa_gtyp_deref(xa_gtyp_unwrap_poly(al_cdr(xa_avl_get(Tn, al_car(Env)))), Subst),
                    case ((is_list(Vt) andalso Vt =/= []) andalso
                        (al_car(Vt) =:= "fn") andalso
                        (not al_null(xa_gtyp_fn_eff(Vt)))) of
                        true ->
                            Ve = xa_gtyp_fn_eff(Vt),
                            case al_truthy(xa_gtyp_evars_has_euv_p(al_nth(2, Ve))) of
                                true -> nil;
                                false -> [Rem, (Mask bor al_nth(1, Ve)), xa_fncap_union_caps(al_nth(2, Ve), Evs)]
                            end;
                        false -> nil
                    end;
                    false -> case al_truthy(xa_sb_has_p(Tn, al_at(State, 1))) of
                        true -> case ((not al_null(xa_sb_get_val((" ?fneffdecl:" ++ Tn), al_at(State, 3)))) orelse
                            (not al_null(xa_fncap_callee_eff_params(Tn, al_at(State, 3))))) of
                            true -> nil;
                            false ->
                                Fe = xa_gtyp_fn_cap_eff(Tn, al_at(State, 3)),
                                case (Fe =:= nil orelse Fe =:= []) of
                                    true -> nil;
                                    false -> [Rem, (Mask bor al_nth(1, Fe)), Evs]
                                end
                        end;
                        false -> case (al_null(xa_extern_c_p(Tn, al_at(State, 3))) andalso
                            (not al_null(xa_builtin_info(xa_bi_name(Tn))))) of
                            true -> Bn = xa_bi_name(Tn),
                            Thk = xa_fncap_ho_kind(Bn),
                            case (not (Thk =:= nil orelse Thk =:= [])) of
                                true -> nil;
                                false ->
                                    Rc = xa_op_required_cap(Bn),
                                    [
                                        Rem,
                                        case (Rc =:= nil orelse Rc =:= []) of
                                            true -> Mask;
                                            false -> (Mask bor xa_cap_one_mask(Rc))
                                        end,
                                        Evs
                                    ]
                            end;
                            false -> nil
                        end
                    end
                end
            end;
            false -> nil
        end
    end.

%% Explicit-stack predicate testing whether a raw type mentions an effect var in `efdecl`, either on a nested
%% `(fn ... eff)` annotation or as the effect ARGUMENT of an effect-parameterized nominal type (`(Router !e)`);
%% missing the second form made every lambda that captures such a value look dynamic-effect.
xa_gtyp_rawt_has_evar_p(Stk, Efdecl) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            T0 = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((is_list(T0) andalso T0 =/= []) andalso
                al_truthy(xa_proper_list_p(T0)) andalso
                is_atom(al_car(T0))) of
                true ->
                    Hs = string:lowercase(al_str(al_car(T0))),
                    As = al_cdr(T0),
                    case ((Hs =:= "fn") andalso
                        (xa_list_len(As) =:= 3) andalso
                        al_truthy(xa_proper_list_p(al_nth(0, As)))) of
                        true -> Pe = xa_parse_fn_type_eff(al_nth(2, As), nil, nil),
                        case ((not (Pe =:= nil orelse Pe =:= [])) andalso
                            al_truthy(xa_fncap_any_in_list_p(al_nth(2, Pe), Efdecl))) of
                            true -> true;
                            false -> xa_gtyp_rawt_has_evar_p(al_cons(al_nth(1, As), xa_rev_prepend(al_nth(0, As), Rem)), Efdecl)
                        end;
                        false -> case ((Hs =:= "fn") andalso
                            (xa_list_len(As) =:= 2) andalso
                            al_truthy(xa_proper_list_p(al_nth(0, As)))) of
                            true -> xa_gtyp_rawt_has_evar_p(al_cons(al_nth(1, As), xa_rev_prepend(al_nth(0, As), Rem)), Efdecl);
                            false -> case al_truthy(xa_eff_list_targ_p(T0)) of
                                true -> xa_gtyp_rawt_has_evar_p(xa_rev_prepend(T0, Rem), Efdecl);
                                false -> xa_gtyp_rawt_has_evar_p(xa_rev_prepend(As, Rem), Efdecl)
                            end
                        end
                    end;
                false ->
                    Ev = xa_eff_token_name(T0),
                    case (is_list(Ev) andalso al_truthy(xa_str_in_list_p(Ev, Efdecl))) of
                        true -> true;
                        false -> xa_gtyp_rawt_has_evar_p(Rem, Efdecl)
                    end
            end
    end.

%% Verifies that every declared effect variable in `efdecl` occurs somewhere inside callee raw parameter types `rawps`.
xa_gtyp_rawps_cover_efdecl_p(Efdecl, Rawps) ->
    case (Efdecl =:= nil orelse Efdecl =:= []) of
        true -> true;
        false -> case al_truthy(xa_gtyp_rawt_has_evar_p(Rawps, [al_car(Efdecl)])) of
            true -> xa_gtyp_rawps_cover_efdecl_p(al_cdr(Efdecl), Rawps);
            false -> nil
        end
    end.

%% Pushes `(rawp . elem)` pairs for every element of `xs` onto a poly-arg matching worklist `stk`.
xa_gtyp_lam_eff_push_one_to_all(Rawp, Xs, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> xa_gtyp_lam_eff_push_one_to_all(Rawp, al_cdr(Xs), al_cons(al_cons(Rawp, al_car(Xs)), Stk))
    end.

%% Pushes all non-tail expressions of a non-empty `progn` onto `rem`, returning `(last-expr . new-rem)`.
xa_gtyp_lam_eff_push_progn(Xs, Shad, Rem) ->
    case al_null(al_cdr(Xs)) of
        true -> al_cons(al_car(Xs), Rem);
        false -> xa_gtyp_lam_eff_push_progn(al_cdr(Xs), Shad, al_cons(al_cons(al_car(Xs), Shad), Rem))
    end.

%% Explicit-stack folder extracting `(mask . evs)` contributed to `efdecl` from `(raw-param-type . var-type)` pairs for
%% local variables passed to top-level or nested (`?`, `list`, `vec`, `pair`, `tuple`, etc.) effect-polymorphic params.
xa_gtyp_lam_eff_ty_fold(Stk, Efdecl, Subst, Mask, Evs) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(Mask, Evs);
        false ->
            Pr = al_car(Stk),
            Rem = al_cdr(Stk),
            Rawp = al_car(Pr),
            Vt = xa_gtyp_deref(xa_gtyp_unwrap_poly(al_cdr(Pr)), Subst),
            case (not al_truthy(xa_gtyp_rawt_has_evar_p([Rawp], Efdecl))) of
                true -> xa_gtyp_lam_eff_ty_fold(Rem, Efdecl, Subst, Mask, Evs);
                false -> case ((is_list(Vt) andalso Vt =/= []) andalso (al_car(Vt) =:= "u")) of
                    true -> xa_gtyp_lam_eff_ty_fold(
                        [al_cons(Rawp, al_nth(1, Vt)) | al_cons(al_cons(Rawp, al_nth(2, Vt)), Rem)],
                        Efdecl,
                        Subst,
                        Mask,
                        Evs
                    );
                    false -> case ((not al_null(xa_eff_token_name(Rawp))) orelse al_truthy(xa_eff_list_targ_p(Rawp))) of
                        true -> case ((is_list(Vt) andalso Vt =/= []) andalso
                            (al_car(Vt) =:= "eff") andalso
                            al_null(xa_gtyp_evars_has_euv_p(al_nth(2, Vt)))) of
                            true ->
                                xa_gtyp_lam_eff_ty_fold(
                                    Rem,
                                    Efdecl,
                                    Subst,
                                    (Mask bor al_nth(1, Vt)),
                                    xa_fncap_union_caps(al_nth(2, Vt), Evs)
                                );
                            false -> nil
                        end;
                        false -> case (not ((is_list(Rawp) andalso Rawp =/= []) andalso
                            al_truthy(xa_proper_list_p(Rawp)) andalso
                            is_atom(al_car(Rawp)))) of
                            true -> nil;
                            false -> Hs0 = string:lowercase(al_str(al_car(Rawp))),
                            Hs = case ((al_len(Hs0) > 1) andalso (al_at(Hs0, 0) =:= 33)) of
                                true -> al_sub(Hs0, 1, al_len(Hs0));
                                false -> Hs0
                            end,
                            As = al_cdr(Rawp),
                            case ((Hs =:= "fn") andalso
                                (xa_list_len(As) =:= 3) andalso
                                al_truthy(xa_proper_list_p(al_nth(0, As)))) of
                                true -> case (not ((is_list(Vt) andalso Vt =/= []) andalso (al_car(Vt) =:= "fn"))) of
                                    true -> nil;
                                    false ->
                                        Pe = xa_parse_fn_type_eff(al_nth(2, As), nil, nil),
                                        HasOut = case (not (Pe =:= nil orelse Pe =:= [])) of
                                            true ->
                                                xa_fncap_any_in_list_p(al_nth(2, Pe), Efdecl);
                                            false -> nil
                                        end,
                                        HasIn = xa_gtyp_rawt_has_evar_p(al_cons(al_nth(1, As), al_nth(0, As)), Efdecl),
                                        Ve = xa_gtyp_fn_eff(Vt),
                                        case (al_truthy(HasOut) andalso
                                            ((Ve =:= nil orelse Ve =:= []) orelse al_truthy(xa_gtyp_evars_has_euv_p(al_nth(2, Ve))))) of
                                            true -> nil;
                                            false ->
                                                M1 = case al_truthy(HasOut) of
                                                    true -> (Mask bor al_nth(1, Ve));
                                                    false -> Mask
                                                end,
                                                E1 = case al_truthy(HasOut) of
                                                    true -> xa_fncap_union_caps(al_nth(2, Ve), Evs);
                                                    false -> Evs
                                                end,
                                                case al_truthy(HasIn) of
                                                    true ->
                                                        case (not (xa_list_len(al_nth(0, As)) =:= xa_list_len(al_nth(1, Vt)))) of
                                                            true -> nil;
                                                            false ->
                                                                xa_gtyp_lam_eff_ty_fold(
                                                                    al_cons(al_cons(al_nth(1, As), al_nth(2, Vt)), xa_gtyp_push_type_pairs(al_nth(0, As), al_nth(1, Vt), Rem)),
                                                                    Efdecl,
                                                                    Subst,
                                                                    M1,
                                                                    E1
                                                                )
                                                        end;
                                                    false -> xa_gtyp_lam_eff_ty_fold(Rem, Efdecl, Subst, M1, E1)
                                                end
                                        end
                                end;
                                false -> case ((Hs =:= "fn") andalso
                                    (xa_list_len(As) =:= 2) andalso
                                    al_truthy(xa_proper_list_p(al_nth(0, As)))) of
                                    true -> case ((is_list(Vt) andalso Vt =/= []) andalso
                                        (al_car(Vt) =:= "fn") andalso
                                        (xa_list_len(al_nth(0, As)) =:= xa_list_len(al_nth(1, Vt)))) of
                                        true ->
                                            xa_gtyp_lam_eff_ty_fold(
                                                al_cons(al_cons(al_nth(1, As), al_nth(2, Vt)), xa_gtyp_push_type_pairs(al_nth(0, As), al_nth(1, Vt), Rem)),
                                                Efdecl,
                                                Subst,
                                                Mask,
                                                Evs
                                            );
                                        false -> nil
                                    end;
                                    false -> case ((Hs =:= "?") andalso (xa_list_len(As) =:= 1)) of
                                        true -> case (Vt =:= "nil") of
                                            true -> xa_gtyp_lam_eff_ty_fold(Rem, Efdecl, Subst, Mask, Evs);
                                            false -> case ((is_list(Vt) andalso Vt =/= []) andalso (al_car(Vt) =:= "?")) of
                                                true -> xa_gtyp_lam_eff_ty_fold(al_cons(al_cons(al_car(As), al_nth(1, Vt)), Rem), Efdecl, Subst, Mask, Evs);
                                                false -> xa_gtyp_lam_eff_ty_fold(al_cons(al_cons(al_car(As), Vt), Rem), Efdecl, Subst, Mask, Evs)
                                            end
                                        end;
                                        false -> case ((Hs =:= "list") andalso (xa_list_len(As) =:= 1) andalso (Vt =:= "nil")) of
                                            true -> xa_gtyp_lam_eff_ty_fold(Rem, Efdecl, Subst, Mask, Evs);
                                            false -> case ((Hs =:= "list") andalso
                                                (xa_list_len(As) =:= 1) andalso
                                                (is_list(Vt) andalso Vt =/= []) andalso
                                                (al_car(Vt) =:= "g") andalso
                                                (al_nth(1, Vt) =:= "pair") andalso
                                                (xa_list_len(al_nth(2, Vt)) =:= 2)) of
                                                true -> xa_gtyp_lam_eff_ty_fold(
                                                    [al_cons(al_car(As), al_nth(0, al_nth(2, Vt))) | al_cons(al_cons(Rawp, al_nth(1, al_nth(2, Vt))), Rem)],
                                                    Efdecl,
                                                    Subst,
                                                    Mask,
                                                    Evs
                                                );
                                                false -> case ((Hs =:= "vec") andalso
                                                    (xa_list_len(As) =:= 1) andalso
                                                    (is_list(Vt) andalso Vt =/= []) andalso
                                                    (al_car(Vt) =:= "g") andalso
                                                    (al_nth(1, Vt) =:= "tuple")) of
                                                    true -> xa_gtyp_lam_eff_ty_fold(
                                                        xa_gtyp_lam_eff_push_one_to_all(al_car(As), al_nth(2, Vt), Rem),
                                                        Efdecl,
                                                        Subst,
                                                        Mask,
                                                        Evs
                                                    );
                                                    false -> case ((Hs =:= "tuple") andalso
                                                        (is_list(Vt) andalso Vt =/= []) andalso
                                                        (al_car(Vt) =:= "g") andalso
                                                        (al_nth(1, Vt) =:= "vec") andalso
                                                        al_pairp(xa_nth_safe(3, Vt)) andalso
                                                        (xa_list_len(al_nth(3, Vt)) =:= xa_list_len(As))) of
                                                        true -> xa_gtyp_lam_eff_ty_fold(xa_gtyp_push_type_pairs(As, al_nth(3, Vt), Rem), Efdecl, Subst, Mask, Evs);
                                                        false -> case ((is_list(Vt) andalso Vt =/= []) andalso
                                                            (al_car(Vt) =:= "h") andalso
                                                            al_pairp(xa_nth_safe(2, Vt))) of
                                                            true -> case ((Hs =:= al_nth(1, Vt)) andalso (xa_list_len(As) =:= 1)) of
                                                                true -> xa_gtyp_lam_eff_ty_fold(
                                                                    xa_gtyp_lam_eff_push_one_to_all(al_car(As), al_nth(2, Vt), Rem),
                                                                    Efdecl,
                                                                    Subst,
                                                                    Mask,
                                                                    Evs
                                                                );
                                                                false -> case ((Hs =:= "tuple") andalso
                                                                    (al_nth(1, Vt) =:= "vec") andalso
                                                                    (xa_list_len(As) =:= xa_list_len(al_nth(2, Vt)))) of
                                                                    true -> xa_gtyp_lam_eff_ty_fold(xa_gtyp_push_type_pairs(As, al_nth(2, Vt), Rem), Efdecl, Subst, Mask, Evs);
                                                                    false -> nil
                                                                end
                                                            end;
                                                            false -> case ((is_list(Vt) andalso Vt =/= []) andalso
                                                                ((al_car(Vt) =:= "g") orelse (al_car(Vt) =:= "m")) andalso
                                                                (al_nth(1, Vt) =:= Hs) andalso
                                                                (xa_list_len(al_nth(2, Vt)) =:= xa_list_len(As))) of
                                                                true -> xa_gtyp_lam_eff_ty_fold(xa_gtyp_push_type_pairs(As, al_nth(2, Vt), Rem), Efdecl, Subst, Mask, Evs);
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
    end.

%% Explicit-stack worker matching call arguments against effect-polymorphic raw parameter types (including nested
%% `(? (fn ... !e))`, `(list (fn ... !e))`, `(vec ...)`, `(pair ...)`, `(tuple ...)`, and typed local vars).
xa_gtyp_lam_eff_poly_work(Stk, Efdecl, Shad, Env, State, Subst, Rem, Mask, Evs) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> [Rem, Mask, Evs];
        false ->
            Pr = al_car(Stk),
            Srem = al_cdr(Stk),
            Rawp = al_car(Pr),
            Arg = al_cdr(Pr),
            case (not al_truthy(xa_gtyp_rawt_has_evar_p([Rawp], Efdecl))) of
                true -> xa_gtyp_lam_eff_poly_work(
                    Srem,
                    Efdecl,
                    Shad,
                    Env,
                    State,
                    Subst,
                    al_cons(al_cons(Arg, Shad), Rem),
                    Mask,
                    Evs
                );
                false -> case ((is_list(Arg) andalso Arg =/= []) andalso
                    al_truthy(xa_proper_list_p(Arg)) andalso
                    is_atom(al_car(Arg)) andalso
                    (al_str(al_car(Arg)) =:= "if") andalso
                    (xa_list_len(al_cdr(Arg)) =:= 3)) of
                    true -> xa_gtyp_lam_eff_poly_work(
                        [al_cons(Rawp, al_nth(2, Arg)) | al_cons(al_cons(Rawp, al_nth(3, Arg)), Srem)],
                        Efdecl,
                        Shad,
                        Env,
                        State,
                        Subst,
                        al_cons(al_cons(al_nth(1, Arg), Shad), Rem),
                        Mask,
                        Evs
                    );
                    false -> case ((is_list(Arg) andalso Arg =/= []) andalso
                        al_truthy(xa_proper_list_p(Arg)) andalso
                        is_atom(al_car(Arg)) andalso
                        (al_str(al_car(Arg)) =:= "progn") andalso
                        al_pairp(al_cdr(Arg))) of
                        true -> Pgr = xa_gtyp_lam_eff_push_progn(al_cdr(Arg), Shad, Rem),
                        xa_gtyp_lam_eff_poly_work(
                            al_cons(al_cons(Rawp, al_car(Pgr)), Srem),
                            Efdecl,
                            Shad,
                            Env,
                            State,
                            Subst,
                            al_cdr(Pgr),
                            Mask,
                            Evs
                        );
                        false -> case (not ((is_list(Rawp) andalso Rawp =/= []) andalso
                            al_truthy(xa_proper_list_p(Rawp)) andalso
                            is_atom(al_car(Rawp)))) of
                            true -> nil;
                            false -> Hs0 = string:lowercase(al_str(al_car(Rawp))),
                            Hs = case ((al_len(Hs0) > 1) andalso (al_at(Hs0, 0) =:= 33)) of
                                true -> al_sub(Hs0, 1, al_len(Hs0));
                                false -> Hs0
                            end,
                            As = al_cdr(Rawp),
                            Lhit = case (is_atom(Arg) andalso
                                (not (Arg =:= nil orelse Arg =:= [])) andalso
                                al_null(xa_sb_has_p(al_str(Arg), Shad))) of
                                true -> xa_avl_get(al_str(Arg), al_car(Env));
                                false -> nil
                            end,
                            case ((Hs =:= "fn") andalso
                                (xa_list_len(As) =:= 3) andalso
                                al_truthy(xa_proper_list_p(al_nth(0, As)))) of
                                true -> case al_truthy(xa_gtyp_rawt_has_evar_p(al_cons(al_nth(1, As), al_nth(0, As)), Efdecl)) of
                                    true ->
                                        case (Lhit =:= nil orelse Lhit =:= []) of
                                            true -> nil;
                                            false ->
                                                Tr = xa_gtyp_lam_eff_ty_fold([al_cons(Rawp, al_cdr(Lhit))], Efdecl, Subst, Mask, Evs),
                                                case (Tr =:= nil orelse Tr =:= []) of
                                                    true -> nil;
                                                    false -> xa_gtyp_lam_eff_poly_work(Srem, Efdecl, Shad, Env, State, Subst, Rem, al_car(Tr), al_cdr(Tr))
                                                end
                                        end;
                                    false ->
                                        R = xa_gtyp_lam_eff_ho_arg(Arg, Shad, Env, State, Subst, Rem, Mask, Evs),
                                        case (R =:= nil orelse R =:= []) of
                                            true -> nil;
                                            false ->
                                                xa_gtyp_lam_eff_poly_work(
                                                    Srem,
                                                    Efdecl,
                                                    Shad,
                                                    Env,
                                                    State,
                                                    Subst,
                                                    al_nth(0, R),
                                                    al_nth(1, R),
                                                    al_nth(2, R)
                                                )
                                        end
                                end;
                                false -> case ((Hs =:= "?") andalso (xa_list_len(As) =:= 1)) of
                                    true -> case ((Arg =:= nil orelse Arg =:= []) orelse (Arg =:= [quote, nil])) of
                                        true -> xa_gtyp_lam_eff_poly_work(Srem, Efdecl, Shad, Env, State, Subst, Rem, Mask, Evs);
                                        false -> case (not (Lhit =:= nil orelse Lhit =:= [])) of
                                            true -> Tr_1 = xa_gtyp_lam_eff_ty_fold([al_cons(Rawp, al_cdr(Lhit))], Efdecl, Subst, Mask, Evs),
                                            case (Tr_1 =:= nil orelse Tr_1 =:= []) of
                                                true -> nil;
                                                false -> xa_gtyp_lam_eff_poly_work(Srem, Efdecl, Shad, Env, State, Subst, Rem, al_car(Tr_1), al_cdr(Tr_1))
                                            end;
                                            false -> xa_gtyp_lam_eff_poly_work(
                                                al_cons(al_cons(al_car(As), Arg), Srem),
                                                Efdecl,
                                                Shad,
                                                Env,
                                                State,
                                                Subst,
                                                Rem,
                                                Mask,
                                                Evs
                                            )
                                        end
                                    end;
                                    false -> case ((Hs =:= "list") andalso (xa_list_len(As) =:= 1)) of
                                        true -> case ((Arg =:= nil orelse Arg =:= []) orelse (Arg =:= [quote, nil])) of
                                            true -> xa_gtyp_lam_eff_poly_work(Srem, Efdecl, Shad, Env, State, Subst, Rem, Mask, Evs);
                                            false -> case (not (Lhit =:= nil orelse Lhit =:= [])) of
                                                true -> Tr_2 = xa_gtyp_lam_eff_ty_fold([al_cons(Rawp, al_cdr(Lhit))], Efdecl, Subst, Mask, Evs),
                                                case (Tr_2 =:= nil orelse Tr_2 =:= []) of
                                                    true -> nil;
                                                    false -> xa_gtyp_lam_eff_poly_work(Srem, Efdecl, Shad, Env, State, Subst, Rem, al_car(Tr_2), al_cdr(Tr_2))
                                                end;
                                                false -> case ((is_list(Arg) andalso Arg =/= []) andalso
                                                    al_truthy(xa_proper_list_p(Arg)) andalso
                                                    is_atom(al_car(Arg))) of
                                                    true -> Ahn = al_str(al_car(Arg)),
                                                    Abn = xa_bi_name(Ahn),
                                                    case (al_truthy(xa_sb_has_p(Ahn, Shad)) orelse
                                                        al_truthy(xa_sb_has_p(Ahn, al_at(State, 1))) orelse
                                                        (not al_null(xa_avl_get(Ahn, al_car(Env)))) orelse
                                                        al_truthy(xa_extern_c_p(Ahn, al_at(State, 3)))) of
                                                        true -> nil;
                                                        false -> case (Abn =:= "list") of
                                                            true -> xa_gtyp_lam_eff_poly_work(
                                                                xa_gtyp_lam_eff_push_one_to_all(al_car(As), al_cdr(Arg), Srem),
                                                                Efdecl,
                                                                Shad,
                                                                Env,
                                                                State,
                                                                Subst,
                                                                Rem,
                                                                Mask,
                                                                Evs
                                                            );
                                                            false -> case ((Abn =:= "cons") andalso (xa_list_len(al_cdr(Arg)) =:= 2)) of
                                                                true -> xa_gtyp_lam_eff_poly_work(
                                                                    [al_cons(al_car(As), al_nth(1, Arg)) | al_cons(al_cons(Rawp, al_nth(2, Arg)), Srem)],
                                                                    Efdecl,
                                                                    Shad,
                                                                    Env,
                                                                    State,
                                                                    Subst,
                                                                    Rem,
                                                                    Mask,
                                                                    Evs
                                                                );
                                                                false -> nil
                                                            end
                                                        end
                                                    end;
                                                    false -> nil
                                                end
                                            end
                                        end;
                                        false -> case ((Hs =:= "vec") andalso (xa_list_len(As) =:= 1)) of
                                            true -> case (not (Lhit =:= nil orelse Lhit =:= [])) of
                                                true -> Tr_3 = xa_gtyp_lam_eff_ty_fold([al_cons(Rawp, al_cdr(Lhit))], Efdecl, Subst, Mask, Evs),
                                                case (Tr_3 =:= nil orelse Tr_3 =:= []) of
                                                    true -> nil;
                                                    false -> xa_gtyp_lam_eff_poly_work(Srem, Efdecl, Shad, Env, State, Subst, Rem, al_car(Tr_3), al_cdr(Tr_3))
                                                end;
                                                false -> case ((is_list(Arg) andalso Arg =/= []) andalso
                                                    al_truthy(xa_proper_list_p(Arg)) andalso
                                                    is_atom(al_car(Arg))) of
                                                    true -> Ahn_1 = al_str(al_car(Arg)),
                                                    Abn_1 = xa_bi_name(Ahn_1),
                                                    case (al_null(xa_sb_has_p(Ahn_1, Shad)) andalso
                                                        al_null(xa_sb_has_p(Ahn_1, al_at(State, 1))) andalso
                                                        al_null(xa_avl_get(Ahn_1, al_car(Env))) andalso
                                                        al_null(xa_extern_c_p(Ahn_1, al_at(State, 3))) andalso
                                                        (Abn_1 =:= "vec")) of
                                                        true ->
                                                            xa_gtyp_lam_eff_poly_work(
                                                                xa_gtyp_lam_eff_push_one_to_all(al_car(As), al_cdr(Arg), Srem),
                                                                Efdecl,
                                                                Shad,
                                                                Env,
                                                                State,
                                                                Subst,
                                                                Rem,
                                                                Mask,
                                                                Evs
                                                            );
                                                        false -> nil
                                                    end;
                                                    false -> nil
                                                end
                                            end;
                                            false -> case ((Hs =:= "pair") andalso (xa_list_len(As) =:= 2)) of
                                                true -> case (not (Lhit =:= nil orelse Lhit =:= [])) of
                                                    true -> Tr_4 = xa_gtyp_lam_eff_ty_fold([al_cons(Rawp, al_cdr(Lhit))], Efdecl, Subst, Mask, Evs),
                                                    case (Tr_4 =:= nil orelse Tr_4 =:= []) of
                                                        true -> nil;
                                                        false -> xa_gtyp_lam_eff_poly_work(Srem, Efdecl, Shad, Env, State, Subst, Rem, al_car(Tr_4), al_cdr(Tr_4))
                                                    end;
                                                    false -> case ((is_list(Arg) andalso Arg =/= []) andalso
                                                        al_truthy(xa_proper_list_p(Arg)) andalso
                                                        is_atom(al_car(Arg)) andalso
                                                        (xa_list_len(al_cdr(Arg)) =:= 2)) of
                                                        true -> Ahn_2 = al_str(al_car(Arg)),
                                                        Abn_2 = xa_bi_name(Ahn_2),
                                                        case (al_null(xa_sb_has_p(Ahn_2, Shad)) andalso
                                                            al_null(xa_sb_has_p(Ahn_2, al_at(State, 1))) andalso
                                                            al_null(xa_avl_get(Ahn_2, al_car(Env))) andalso
                                                            al_null(xa_extern_c_p(Ahn_2, al_at(State, 3))) andalso
                                                            (Abn_2 =:= "cons")) of
                                                            true ->
                                                                xa_gtyp_lam_eff_poly_work(
                                                                    [al_cons(al_nth(0, As), al_nth(1, Arg)) | al_cons(al_cons(al_nth(1, As), al_nth(2, Arg)), Srem)],
                                                                    Efdecl,
                                                                    Shad,
                                                                    Env,
                                                                    State,
                                                                    Subst,
                                                                    Rem,
                                                                    Mask,
                                                                    Evs
                                                                );
                                                            false -> nil
                                                        end;
                                                        false -> nil
                                                    end
                                                end;
                                                false -> case (Hs =:= "tuple") of
                                                    true -> case (not (Lhit =:= nil orelse Lhit =:= [])) of
                                                        true -> Tr_5 = xa_gtyp_lam_eff_ty_fold([al_cons(Rawp, al_cdr(Lhit))], Efdecl, Subst, Mask, Evs),
                                                        case (Tr_5 =:= nil orelse Tr_5 =:= []) of
                                                            true -> nil;
                                                            false -> xa_gtyp_lam_eff_poly_work(Srem, Efdecl, Shad, Env, State, Subst, Rem, al_car(Tr_5), al_cdr(Tr_5))
                                                        end;
                                                        false -> case ((is_list(Arg) andalso Arg =/= []) andalso
                                                            al_truthy(xa_proper_list_p(Arg)) andalso
                                                            is_atom(al_car(Arg)) andalso
                                                            (xa_list_len(al_cdr(Arg)) =:= xa_list_len(As))) of
                                                            true -> Ahn_3 = al_str(al_car(Arg)),
                                                            Abn_3 = xa_bi_name(Ahn_3),
                                                            case (al_null(xa_sb_has_p(Ahn_3, Shad)) andalso
                                                                al_null(xa_sb_has_p(Ahn_3, al_at(State, 1))) andalso
                                                                al_null(xa_avl_get(Ahn_3, al_car(Env))) andalso
                                                                al_null(xa_extern_c_p(Ahn_3, al_at(State, 3))) andalso
                                                                (Abn_3 =:= "vec")) of
                                                                true ->
                                                                    xa_gtyp_lam_eff_poly_work(
                                                                        xa_gtyp_push_type_pairs(As, al_cdr(Arg), Srem),
                                                                        Efdecl,
                                                                        Shad,
                                                                        Env,
                                                                        State,
                                                                        Subst,
                                                                        Rem,
                                                                        Mask,
                                                                        Evs
                                                                    );
                                                                false -> nil
                                                            end;
                                                            false -> nil
                                                        end
                                                    end;
                                                    false -> case (Lhit =:= nil orelse Lhit =:= []) of
                                                        true -> nil;
                                                        false ->
                                                            Tr_6 = xa_gtyp_lam_eff_ty_fold([al_cons(Rawp, al_cdr(Lhit))], Efdecl, Subst, Mask, Evs),
                                                            case (Tr_6 =:= nil orelse Tr_6 =:= []) of
                                                                true -> nil;
                                                                false -> xa_gtyp_lam_eff_poly_work(Srem, Efdecl, Shad, Env, State, Subst, Rem, al_car(Tr_6), al_cdr(Tr_6))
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

%% Analyzes positional call arguments to an effect-polymorphic callee inside `xa-gtyp-lam-eff-loop`, folding top-level
%% and nested (`?`, `list`, `vec`, `pair`, `tuple`, etc.) effect-variable args into `(mask, evs)` or returning `nil`.
xa_gtyp_lam_eff_poly_args(Args, Rawps, Efdecl, Shad, Env, State, Subst, Rem, Mask, Evs) ->
    xa_gtyp_lam_eff_poly_work(
        xa_gtyp_push_type_pairs(Rawps, Args, nil),
        Efdecl,
        Shad,
        Env,
        State,
        Subst,
        Rem,
        Mask,
        Evs
    ).

%% Scans every thunk inside `(__xa_par_vec ...)` for `xa-gtyp-lam-eff-loop`, returning `nil` if any thunk is dynamic.
xa_gtyp_lam_eff_par_vec(Elems, Shad, Env, State, Subst, Rem, Mask, Evs) ->
    case (Elems =:= nil orelse Elems =:= []) of
        true -> [Rem, Mask, Evs];
        false ->
            R = xa_gtyp_lam_eff_ho_arg(al_car(Elems), Shad, Env, State, Subst, Rem, Mask, Evs),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false ->
                    xa_gtyp_lam_eff_par_vec(
                        al_cdr(Elems),
                        Shad,
                        Env,
                        State,
                        Subst,
                        al_nth(0, R),
                        al_nth(1, R),
                        al_nth(2, R)
                    )
            end
    end.

%% Explicit-stack fast scanner computing `("eff" mask evars)` of a lambda body under `env` and `state` (`nil` if dynamic/unknown).
xa_gtyp_lam_eff_loop(Stk, Env, State, Subst, Mask, Evs) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> ["eff", Mask, Evs];
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            Expr = al_car(It),
            Shad = al_cdr(It),
            case al_null((is_list(Expr) andalso Expr =/= [])) of
                true -> xa_gtyp_lam_eff_loop(Rem, Env, State, Subst, Mask, Evs);
                false ->
                    Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    case al_null(is_atom(Hd)) of
                        true -> nil;
                        false ->
                            Hn = al_str(Hd),
                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                true -> xa_gtyp_lam_eff_loop(Rem, Env, State, Subst, Mask, Evs);
                                false -> case (Hn =:= "let") of
                                    true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                        true -> xa_gtyp_lam_eff_loop(Rem, Env, State, Subst, Mask, Evs);
                                        false ->
                                            Bnds = al_car(Args),
                                            S1 = xa_fncap_push_let_rhss(Bnds, Shad, Rem),
                                            Nshad = xa_sym_set_add_list(xa_o2_let_bnd_names(Bnds, nil), Shad),
                                            xa_gtyp_lam_eff_loop(xa_push_exprs_with(Nshad, S1, al_cdr(Args)), Env, State, Subst, Mask, Evs)
                                    end;
                                    false -> case (Hn =:= "let*") of
                                        true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                            true -> xa_gtyp_lam_eff_loop(Rem, Env, State, Subst, Mask, Evs);
                                            false ->
                                                Lr = xa_fncap_push_letstar(al_car(Args), Shad, Rem),
                                                xa_gtyp_lam_eff_loop(
                                                    xa_push_exprs_with(al_car(Lr), al_cdr(Lr), al_cdr(Args)),
                                                    Env,
                                                    State,
                                                    Subst,
                                                    Mask,
                                                    Evs
                                                )
                                        end;
                                        false -> case ((Hn =:= "mv-let") orelse (Hn =:= "bind")) of
                                            true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                                al_null(al_pairp(al_cdr(Args))) orelse
                                                al_null(al_pairp(al_cdr(al_cdr(Args))))) of
                                                true -> xa_gtyp_lam_eff_loop(Rem, Env, State, Subst, Mask, Evs);
                                                false ->
                                                    Nshad_1 = xa_sym_set_add_list(xa_pure_param_names(al_car(Args), nil), Shad),
                                                    S1_1 = al_cons(al_cons(al_nth(1, Args), Shad), xa_push_exprs_with(Nshad_1, Rem, al_cdr(al_cdr(Args)))),
                                                    xa_gtyp_lam_eff_loop(S1_1, Env, State, Subst, Mask, Evs)
                                            end;
                                            false -> case (Hn =:= "lambda") of
                                                true -> xa_gtyp_lam_eff_loop(Rem, Env, State, Subst, Mask, Evs);
                                                false -> case (Hn =:= "cond") of
                                                    true -> xa_gtyp_lam_eff_loop(xa_fncap_push_cond(Args, Shad, Rem), Env, State, Subst, Mask, Evs);
                                                    false -> case (Hn =:= "case") of
                                                        true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                                            true -> xa_gtyp_lam_eff_loop(Rem, Env, State, Subst, Mask, Evs);
                                                            false ->
                                                                xa_gtyp_lam_eff_loop(
                                                                    al_cons(al_cons(al_car(Args), Shad), xa_fncap_push_case(al_cdr(Args), Shad, Rem)),
                                                                    Env,
                                                                    State,
                                                                    Subst,
                                                                    Mask,
                                                                    Evs
                                                                )
                                                        end;
                                                        false -> case ((Hn =:= "if") orelse
                                                            (Hn =:= "and") orelse
                                                            (Hn =:= "or") orelse
                                                            (Hn =:= "progn") orelse
                                                            (Hn =:= "values") orelse
                                                            (Hn =:= "with-arena") orelse
                                                            (Hn =:= "catch-return") orelse
                                                            (Hn =:= "return-val") orelse
                                                            (Hn =:= "__xa_while")) of
                                                            true -> xa_gtyp_lam_eff_loop(xa_push_exprs_with(Shad, Rem, Args), Env, State, Subst, Mask, Evs);
                                                            false -> case ((Hn =:= "__xa_uniq") orelse (Hn =:= "__xa_setq")) of
                                                                true -> xa_gtyp_lam_eff_loop(
                                                                    case al_pairp(al_cdr(Args)) of
                                                                        true -> al_cons(al_cons(al_nth(1, Args), Shad), Rem);
                                                                        false -> Rem
                                                                    end,
                                                                    Env,
                                                                    State,
                                                                    Subst,
                                                                    Mask,
                                                                    Evs
                                                                );
                                                                false -> case al_truthy(xa_sb_has_p(Hn, Shad)) of
                                                                    true -> nil;
                                                                    false -> case (not al_null(xa_avl_get(Hn, al_car(Env)))) of
                                                                        true -> Vt = xa_gtyp_deref(xa_gtyp_unwrap_poly(al_cdr(xa_avl_get(Hn, al_car(Env)))), Subst),
                                                                        case ((is_list(Vt) andalso Vt =/= []) andalso
                                                                            (al_car(Vt) =:= "fn") andalso
                                                                            (not al_null(xa_gtyp_fn_eff(Vt)))) of
                                                                            true ->
                                                                                Ve = xa_gtyp_fn_eff(Vt),
                                                                                case al_truthy(xa_gtyp_evars_has_euv_p(al_nth(2, Ve))) of
                                                                                    true -> nil;
                                                                                    false ->
                                                                                        xa_gtyp_lam_eff_loop(
                                                                                            xa_push_exprs_with(Shad, Rem, Args),
                                                                                            Env,
                                                                                            State,
                                                                                            Subst,
                                                                                            (Mask bor al_nth(1, Ve)),
                                                                                            xa_fncap_union_caps(al_nth(2, Ve), Evs)
                                                                                        )
                                                                                end;
                                                                            false -> nil
                                                                        end;
                                                                        false -> case al_truthy(xa_sb_has_p(Hn, al_at(State, 1))) of
                                                                            true -> St0 = al_at(State, 3),
                                                                            Fe = xa_gtyp_fn_cap_eff(Hn, St0),
                                                                            Efdecl = xa_sb_get_val((" ?fneffdecl:" ++ Hn), St0),
                                                                            case (Fe =:= nil orelse Fe =:= []) of
                                                                                true -> nil;
                                                                                false -> case (Efdecl =:= nil orelse Efdecl =:= []) of
                                                                                    true -> xa_gtyp_lam_eff_loop(
                                                                                        xa_push_exprs_with(Shad, Rem, Args),
                                                                                        Env,
                                                                                        State,
                                                                                        Subst,
                                                                                        (Mask bor al_nth(1, Fe)),
                                                                                        Evs
                                                                                    );
                                                                                    false -> Ghit = xa_gtyp_raw_signature(Hn, State),
                                                                                    Rawps = case (Ghit =:= nil orelse Ghit =:= []) of
                                                                                        true -> nil;
                                                                                        false -> al_car(Ghit)
                                                                                    end,
                                                                                    case ((Ghit =:= nil orelse Ghit =:= []) orelse
                                                                                        (not (xa_list_len(Args) =:= xa_list_len(Rawps))) orelse
                                                                                        (not al_truthy(xa_gtyp_rawps_cover_efdecl_p(Efdecl, Rawps)))) of
                                                                                        true -> nil;
                                                                                        false ->
                                                                                            Pr = xa_gtyp_lam_eff_poly_args(
                                                                                                Args,
                                                                                                Rawps,
                                                                                                Efdecl,
                                                                                                Shad,
                                                                                                Env,
                                                                                                State,
                                                                                                Subst,
                                                                                                Rem,
                                                                                                (Mask bor al_nth(1, Fe)),
                                                                                                Evs
                                                                                            ),
                                                                                            case (Pr =:= nil orelse Pr =:= []) of
                                                                                                true -> nil;
                                                                                                false -> xa_gtyp_lam_eff_loop(al_nth(0, Pr), Env, State, Subst, al_nth(1, Pr), al_nth(2, Pr))
                                                                                            end
                                                                                    end
                                                                                end
                                                                            end;
                                                                            false -> case al_truthy(xa_extern_c_p(Hn, al_at(State, 3))) of
                                                                                true -> xa_gtyp_lam_eff_loop(
                                                                                    xa_push_exprs_with(Shad, Rem, Args),
                                                                                    Env,
                                                                                    State,
                                                                                    Subst,
                                                                                    (Mask bor xa_cap_one_mask("ffi")),
                                                                                    Evs
                                                                                );
                                                                                false -> Bn = xa_bi_name(Hn),
                                                                                Rc = xa_op_call_required_cap(Bn, Args),
                                                                                Hk = xa_fncap_ho_kind(Bn),
                                                                                case (Hk =:= 3) of
                                                                                    true -> case al_null((is_list(Args) andalso Args =/= [])) of
                                                                                        true -> nil;
                                                                                        false ->
                                                                                            Sr0 = xa_push_exprs_with(Shad, Rem, al_cdr(Args)),
                                                                                            R0 = xa_gtyp_lam_eff_ho_arg(al_car(Args), Shad, Env, State, Subst, Sr0, Mask, Evs),
                                                                                            case (R0 =:= nil orelse R0 =:= []) of
                                                                                                true -> nil;
                                                                                                false -> xa_gtyp_lam_eff_loop(al_nth(0, R0), Env, State, Subst, al_nth(1, R0), al_nth(2, R0))
                                                                                            end
                                                                                    end;
                                                                                    false -> case (not (Hk =:= nil orelse Hk =:= [])) of
                                                                                        true -> Hrc = xa_fncap_ho_req(Hk),
                                                                                        M0 = case (Hrc =:= nil orelse Hrc =:= []) of
                                                                                            true -> Mask;
                                                                                            false -> (Mask bor xa_cap_one_mask(Hrc))
                                                                                        end,
                                                                                        case (Hk =:= 7) of
                                                                                            true -> case ((is_list(Args) andalso Args =/= []) andalso
                                                                                                al_null(al_cdr(Args)) andalso
                                                                                                al_pairp(al_car(Args)) andalso
                                                                                                is_atom(al_car(al_car(Args))) andalso
                                                                                                (al_str(al_car(al_car(Args))) =:= "__xa_par_vec")) of
                                                                                                true ->
                                                                                                    Pr_1 = xa_gtyp_lam_eff_par_vec(al_cdr(al_car(Args)), Shad, Env, State, Subst, Rem, M0, Evs),
                                                                                                    case (Pr_1 =:= nil orelse Pr_1 =:= []) of
                                                                                                        true -> nil;
                                                                                                        false -> xa_gtyp_lam_eff_loop(al_nth(0, Pr_1), Env, State, Subst, al_nth(1, Pr_1), al_nth(2, Pr_1))
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                            false -> case (Hk =:= 5) of
                                                                                                true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                                                                    true ->
                                                                                                        Sr0_1 = xa_push_exprs_with(Shad, Rem, al_cdr(al_cdr(Args))),
                                                                                                        R0_1 = xa_gtyp_lam_eff_ho_arg(al_car(Args), Shad, Env, State, Subst, Sr0_1, M0, Evs),
                                                                                                        case (R0_1 =:= nil orelse R0_1 =:= []) of
                                                                                                            true -> nil;
                                                                                                            false ->
                                                                                                                R1 = xa_gtyp_lam_eff_ho_arg(
                                                                                                                    al_nth(1, Args),
                                                                                                                    Shad,
                                                                                                                    Env,
                                                                                                                    State,
                                                                                                                    Subst,
                                                                                                                    al_nth(0, R0_1),
                                                                                                                    al_nth(1, R0_1),
                                                                                                                    al_nth(2, R0_1)
                                                                                                                ),
                                                                                                                case (R1 =:= nil orelse R1 =:= []) of
                                                                                                                    true -> nil;
                                                                                                                    false -> xa_gtyp_lam_eff_loop(al_nth(0, R1), Env, State, Subst, al_nth(1, R1), al_nth(2, R1))
                                                                                                                end
                                                                                                        end;
                                                                                                    false -> nil
                                                                                                end;
                                                                                                false -> case al_null((is_list(Args) andalso Args =/= [])) of
                                                                                                    true -> nil;
                                                                                                    false ->
                                                                                                        Sr0_2 = xa_push_exprs_with(Shad, Rem, al_cdr(Args)),
                                                                                                        R0_2 = xa_gtyp_lam_eff_ho_arg(al_car(Args), Shad, Env, State, Subst, Sr0_2, M0, Evs),
                                                                                                        case (R0_2 =:= nil orelse R0_2 =:= []) of
                                                                                                            true -> nil;
                                                                                                            false -> xa_gtyp_lam_eff_loop(al_nth(0, R0_2), Env, State, Subst, al_nth(1, R0_2), al_nth(2, R0_2))
                                                                                                        end
                                                                                                end
                                                                                            end
                                                                                        end;
                                                                                        false -> case (not (Rc =:= nil orelse Rc =:= [])) of
                                                                                            true -> xa_gtyp_lam_eff_loop(
                                                                                                xa_push_exprs_with(Shad, Rem, Args),
                                                                                                Env,
                                                                                                State,
                                                                                                Subst,
                                                                                                (Mask bor xa_cap_one_mask(Rc)),
                                                                                                Evs
                                                                                            );
                                                                                            false -> xa_gtyp_lam_eff_loop(xa_push_exprs_with(Shad, Rem, Args), Env, State, Subst, Mask, Evs)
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

%% Computes the static capability effect `("eff" mask evars)` of a lambda body (or `nil` if it performs dynamic calls).
xa_gtyp_lam_eff_body(Body, Env, State, Subst) ->
    xa_gtyp_lam_eff_loop(xa_push_exprs_with(nil, nil, Body), Env, State, Subst, 0, nil).

%% Validates an inline surface type annotation inside a `lambda`/`bind`/`mv-let` against `st0`, function type params, and effect vars.
xa_gtyp_validate_body_type(Rawt, State) ->
    Curfn = al_at(State, 0),
    St0 = al_at(State, 3),
    Fntps = xa_sb_get_val((" ?gfntp:" ++ Curfn), St0),
    Tpset = case (Fntps =:= nil orelse Fntps =:= []) of
        true -> nil;
        false -> xa_str_list_to_avl(Fntps, nil)
    end,
    Fneff = xa_sb_get_val((" ?gfneff:" ++ Curfn), St0),
    Effset = case (Fneff =:= nil orelse Fneff =:= []) of
        true -> nil;
        false -> xa_str_list_to_avl(Fneff, nil)
    end,
    _V1 = xa_norm_type_validate_loop([[Rawt]], St0, true, Tpset, true),
    xa_validate_fn_type_effs([Rawt], Effset).

%% `xa-gtyp-validate-body-type` for a `lambda` parameter or `bind`/`mv-let` binder, where `(values ...)` is never valid.
xa_gtyp_validate_binder_type(Rawt, State) ->
    _Vchk = xa_chk_not_values_type(Rawt),
    xa_gtyp_validate_body_type(Rawt, State).

%% Allocates parameter bindings for a `(lambda rawps ...)`: typed params use their declared types,
%% while untyped params allocate fresh UVs (or raise under `--strict-types` when `check-strict` is set).
xa_gtyp_alloc_lam_params(Rawps, Env, Gid, Acc, State, CheckStrict) ->
    case (Rawps =:= nil orelse Rawps =:= []) of
        true -> [Env, lists:reverse(Acc), Gid];
        false ->
            P = al_car(Rawps),
            St0 = al_at(State, 3),
            StrictP = case al_truthy(CheckStrict) of
                true ->
                    ((not (St0 =:= nil orelse St0 =:= [])) andalso (not al_null(xa_sb_get_val(" ?strict_tc", St0))));
                false -> nil
            end,
            case al_truthy(xa_rest_marker_p(P)) of
                true -> _Rok = xa_chk_rest_tail_type(al_cdr(Rawps)),
                Rp = case al_pairp(al_cdr(Rawps)) of
                    true -> al_car(al_cdr(Rawps));
                    false -> nil
                end,
                case (Rp =:= nil orelse Rp =:= []) of
                    true -> [Env, lists:reverse(Acc), Gid];
                    false -> case (is_list(Rp) andalso Rp =/= []) of
                        true -> xa_gtyp_alloc_lam_params(al_cdr(Rawps), Env, Gid, Acc, State, CheckStrict);
                        false -> Lt = ["g", "list", [nil]],
                        xa_gtyp_alloc_lam_params(
                            al_cdr(al_cdr(Rawps)),
                            xa_gtyp_env_put(al_str(Rp), Lt, Env),
                            Gid,
                            al_cons(Lt, Acc),
                            State,
                            CheckStrict
                        )
                    end
                end;
                false -> case (is_list(P) andalso P =/= []) of
                    true -> Nm = al_str(al_car(P)),
                    Rawt = al_nth(1, P),
                    _V = xa_gtyp_validate_binder_type(Rawt, State),
                    Pt = xa_gtyp_raw_eval(Rawt, al_at(State, 7), St0, nil),
                    xa_gtyp_alloc_lam_params(
                        al_cdr(Rawps),
                        xa_gtyp_env_put(Nm, Pt, Env),
                        Gid,
                        al_cons(Pt, Acc),
                        State,
                        CheckStrict
                    );
                    false -> Nm_1 = al_str(P),
                    case al_truthy(StrictP) of
                        true -> error(("Strict type error in " ++ (al_at(State, 0) ++ (": untyped lambda parameter " ++ Nm_1))));
                        false ->
                            Uv = ["uv", Gid],
                            xa_gtyp_alloc_lam_params(
                                al_cdr(Rawps),
                                xa_gtyp_env_put(Nm_1, Uv, Env),
                                (Gid + 1),
                                al_cons(Uv, Acc),
                                State,
                                CheckStrict
                            )
                    end
                end
            end
    end.

%% Binds `lambda` parameters against expected `(fn (fps...) ...)` parameter types, checking explicit annotations
%% contravariantly (`expected <: declared`) and enforcing `--strict-types` when expected param is `any`.
xa_gtyp_bind_lam_expected(Rawps, Fps, Env, State, Dyn) ->
    case ((Rawps =:= nil orelse Rawps =:= []) orelse (Fps =:= nil orelse Fps =:= [])) of
        true -> al_cons(Env, Dyn);
        false ->
            P = al_car(Rawps),
            Fp = al_car(Fps),
            St0 = al_at(State, 3),
            StrictP = ((not (St0 =:= nil orelse St0 =:= [])) andalso (not al_null(xa_sb_get_val(" ?strict_tc", St0)))),
            case al_truthy(xa_rest_marker_p(P)) of
                true -> xa_gtyp_bind_lam_expected(al_cdr(Rawps), Fps, Env, State, Dyn);
                false -> case (is_list(P) andalso P =/= []) of
                    true -> Nm = al_str(al_car(P)),
                    Rawt = al_nth(1, P),
                    _V = xa_gtyp_validate_binder_type(Rawt, State),
                    Pt = xa_gtyp_raw_eval(Rawt, al_at(State, 7), St0, nil),
                    Ur = xa_gtyp_unify_one(Fp, Pt, Dyn),
                    case al_truthy(al_car(Ur)) of
                        true ->
                            xa_gtyp_bind_lam_expected(
                                al_cdr(Rawps),
                                al_cdr(Fps),
                                xa_gtyp_env_put(Nm, Pt, Env),
                                State,
                                al_cdr(Ur)
                            );
                        false -> error(("Type error in " ++ (al_at(State, 0) ++ (": lambda parameter " ++ (Nm ++ (" declared " ++ (xa_gtyp_fmt_eval(Pt, al_car(Dyn), nil) ++ (" incompatible with expected " ++ xa_gtyp_fmt_eval(Fp, al_car(Dyn), nil)))))))))
                    end;
                    false -> Nm_1 = al_str(P),
                    Dfp = xa_gtyp_deref(Fp, al_car(Dyn)),
                    case (al_truthy(StrictP) andalso (Dfp =:= nil orelse Dfp =:= [])) of
                        true -> error(("Strict type error in " ++ (al_at(State, 0) ++ (": untyped lambda parameter " ++ Nm_1))));
                        false -> xa_gtyp_bind_lam_expected(al_cdr(Rawps), al_cdr(Fps), xa_gtyp_env_put(Nm_1, Fp, Env), State, Dyn)
                    end
                end
            end
    end.

%% Binds `mv-let`/`bind` variables slot-by-slot against `ts` (`nil` pads extra untyped slots), validating explicit
%% annotations and unifying each annotated slot against its produced type.
xa_gtyp_bind_mvlet_slots(Vars, Ts, Env, State, Dyn) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> al_cons(Env, Dyn);
        false ->
            V = al_car(Vars),
            Nm = al_str(xa_chk_binder_name(V)),
            St = case (is_list(Ts) andalso Ts =/= []) of
                true -> al_car(Ts);
                false -> "nil"
            end,
            Rts = case (is_list(Ts) andalso Ts =/= []) of
                true -> al_cdr(Ts);
                false -> nil
            end,
            St0 = al_at(State, 3),
            case (is_list(V) andalso V =/= []) of
                true ->
                    Rawt = al_nth(1, V),
                    _V = xa_gtyp_validate_binder_type(Rawt, State),
                    Declt = xa_gtyp_raw_eval(Rawt, al_at(State, 7), St0, nil),
                    case ((Declt =:= nil orelse Declt =:= []) orelse (St =:= "__err__")) of
                        true -> xa_gtyp_bind_mvlet_slots(al_cdr(Vars), Rts, xa_gtyp_env_put(Nm, Declt, Env), State, Dyn);
                        false ->
                            Dst = xa_gtyp_deref(St, al_car(Dyn)),
                            _Sa = case (al_truthy(al_at(State, 10)) andalso
                                (Dst =:= nil orelse Dst =:= []) andalso
                                al_null(xa_gtyp_ea_p(Declt))) of
                                true -> error(("Type error in " ++ (al_at(State, 0) ++ (": bind variable " ++ (Nm ++ (" expected " ++ (xa_gtyp_fmt_eval(Declt, al_car(Dyn), nil) ++ ", got any")))))));
                                false -> true
                            end,
                            _Pe = xa_gtyp_strict_pid_chk_erasure(("bind " ++ Nm), [St], [Declt], State, Dyn),
                            _Bc = xa_gtrec_chk_binder_cast(St, Declt, al_car(Dyn), "bind binder"),
                            _Nt = xa_nt_gchk_refined(St, Declt, State, Dyn),
                            Ur = xa_gtyp_unify_one(St, Declt, Dyn),
                            case al_truthy(al_car(Ur)) of
                                true ->
                                    Dyn1 = al_cdr(Ur),
                                    xa_gtyp_bind_mvlet_slots(
                                        al_cdr(Vars),
                                        Rts,
                                        xa_gtyp_env_put(Nm, xa_gtyp_resolve_eval(Declt, al_car(Dyn1), nil), Env),
                                        State,
                                        Dyn1
                                    );
                                false -> error(("Type error in " ++ (al_at(State, 0) ++ (": bind variable " ++ (Nm ++ (" expected " ++ (xa_gtyp_fmt_eval(Declt, al_car(Dyn), nil) ++ (", got " ++ xa_gtyp_fmt_eval(St, al_car(Dyn), nil)))))))))
                            end
                    end;
                false ->
                    xa_gtyp_bind_mvlet_slots(
                        al_cdr(Vars),
                        Rts,
                        xa_gtyp_env_put(
                            Nm,
                            case (St =:= "__err__") of
                                true -> nil;
                                false -> xa_gtyp_resolve_eval(St, al_car(Dyn), nil)
                            end,
                            Env
                        ),
                        State,
                        Dyn
                    )
            end
    end.

%% Binds `mv-let`/`bind` variables when the producer type `prod` is unknown (`any`/`"__err__"`/`"uv"`), validating
%% any explicit annotations and binding unannotated variables to `nil`. Effects are erased at runtime, so a binder
%% annotated with a definite effect claim (`(r (Router !pure))`) never accepts a producer of unknown type; under
%% `--strict-types`, no typed binder accepts an `any` producer.
xa_gtyp_bind_mvlet_any(Vars, Prod, Env, State, Dyn) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> al_cons(Env, Dyn);
        false ->
            V = al_car(Vars),
            Nm = al_str(xa_chk_binder_name(V)),
            St0 = al_at(State, 3),
            case (is_list(V) andalso V =/= []) of
                true ->
                    Rawt = al_nth(1, V),
                    _V = xa_gtyp_validate_binder_type(Rawt, State),
                    Declt = xa_gtyp_raw_eval(Rawt, al_at(State, 7), St0, nil),
                    _Rc = case (Prod =:= "__err__") of
                        true -> true;
                        false -> xa_gtrec_chk_binder_cast(nil, Declt, al_car(Dyn), "bind binder")
                    end,
                    _Nt = case (Prod =:= "__err__") of
                        true -> true;
                        false -> xa_nt_gchk_refined(nil, Declt, State, Dyn)
                    end,
                    _C = case ((not (Prod =:= "__err__")) andalso
                        (al_truthy(xa_gtyp_eff_cast_bad_p(Declt, al_car(Dyn))) orelse
                            (al_truthy(al_at(State, 10)) andalso
                                (not (Declt =:= nil orelse Declt =:= [])) andalso
                                al_null(xa_gtyp_ea_p(Declt))))) of
                        true -> error(("Type error in " ++ (al_at(State, 0) ++ (": bind/mv-let binder " ++ (Nm ++ (" expected " ++ (xa_gtyp_fmt_eval(Declt, al_car(Dyn), nil) ++ ", got any")))))));
                        false -> true
                    end,
                    xa_gtyp_bind_mvlet_any(al_cdr(Vars), Prod, xa_gtyp_env_put(Nm, Declt, Env), State, Dyn);
                false ->
                    xa_gtyp_bind_mvlet_any(
                        al_cdr(Vars),
                        Prod,
                        xa_gtyp_env_put(
                            Nm,
                            case (al_truthy(al_at(State, 10)) andalso
                                (Prod =:= nil orelse Prod =:= []) andalso
                                al_null(xa_gtyp_curfn_untyped_p(State))) of
                                true -> "__unk__";
                                false -> nil
                            end,
                            Env
                        ),
                        State,
                        Dyn
                    )
            end
    end.

%% Type-checks `mv-let`/`bind` binders against producer type `pt`, enforcing slot arity on typed `bind`, declared
%% `-> (values ...)`, and `--strict-types` while keeping legacy untyped nil-padding semantics intact.
xa_gtyp_bind_mvlet(Vars, Pt, Env, State, Dyn) ->
    Dpt = xa_gtyp_deref(Pt, al_car(Dyn)),
    Nvars = xa_list_len(Vars),
    HasAnn = xa_pure_typed_binder_p(Vars),
    St0 = al_at(State, 3),
    StrictP = ((not (St0 =:= nil orelse St0 =:= [])) andalso (not al_null(xa_sb_get_val(" ?strict_tc", St0)))),
    case ((is_list(Dpt) andalso Dpt =/= []) andalso (al_car(Dpt) =:= "values")) of
        true -> Ts = al_nth(1, Dpt),
        Nts = xa_list_len(Ts),
        Expl = (not al_null(xa_nth_safe(2, Dpt))),
        case ((not (Nvars =:= Nts)) andalso
            (al_truthy(HasAnn) orelse al_truthy(StrictP) orelse al_truthy(Expl))) of
            true -> error(("Type error in " ++ (al_at(State, 0) ++ (": bind/mv-let expected " ++ (al_str(Nvars) ++ (" values, got " ++ al_str(Nts)))))));
            false -> xa_gtyp_bind_mvlet_slots(Vars, Ts, Env, State, Dyn)
        end;
        false -> case ((Dpt =:= nil orelse Dpt =:= []) orelse
            (Dpt =:= "__err__") orelse
            ((is_list(Dpt) andalso Dpt =/= []) andalso (al_car(Dpt) =:= "uv"))) of
            true -> case ((Nvars =:= 1) andalso
                (is_list(Dpt) andalso Dpt =/= []) andalso
                (al_car(Dpt) =:= "uv") andalso
                al_pairp(al_car(Vars))) of
                true -> xa_gtyp_bind_mvlet_slots(Vars, [Dpt], Env, State, Dyn);
                false -> xa_gtyp_bind_mvlet_any(Vars, Dpt, Env, State, Dyn)
            end;
            false -> case (Nvars =:= 1) of
                true -> xa_gtyp_bind_mvlet_slots(Vars, [Dpt], Env, State, Dyn);
                false -> case (al_truthy(HasAnn) orelse al_truthy(StrictP)) of
                    true -> error(("Type error in " ++ (al_at(State, 0) ++ (": bind/mv-let expected " ++ (al_str(Nvars) ++ (" values, got single value " ++ xa_gtyp_fmt_eval(Dpt, al_car(Dyn), nil)))))));
                    false -> xa_gtyp_bind_mvlet_slots(Vars, [Dpt], Env, State, Dyn)
                end
            end
        end
    end.

%% Looks up a raw signature without constructing a prefixed string at each call or function reference.
xa_gtyp_raw_signature(Nm, State) ->
    xa_sb_get_val(Nm, al_at(State, 9)).

%% Infers a first-class function type `("fn" params ret [eff])` for a top-level function or builtin reference.
xa_gtyp_fn_ref_type(Nm, State, Dyn) ->
    Funs = al_at(State, 1),
    Ft2 = al_at(State, 2),
    St0 = al_at(State, 3),
    Grtbl = al_at(State, 5),
    Frec = xa_sb_get_val(Nm, Funs),
    Ghit = xa_gtyp_raw_signature(Nm, State),
    Fhit = xa_sb_get_val(Nm, Ft2),
    Grhit0 = xa_sb_get_val(Nm, Grtbl),
    Grw = xa_gtyp_widened_p(Grhit0),
    Grhit = case al_truthy(Grw) of
        true -> nil;
        false -> Grhit0
    end,
    Feff = xa_gtyp_fn_cap_eff(Nm, St0),
    case ((not (Ghit =:= nil orelse Ghit =:= [])) andalso
        (not al_truthy(xa_gtyp_rawsig_untyped_p(Ghit)))) of
        true -> Rawps = al_car(Ghit),
        Rawret = al_cdr(Ghit),
        Fntps = xa_sb_get_val((" ?gfntp:" ++ Nm), St0),
        Fneff = xa_sb_get_val((" ?gfneff:" ++ Nm), St0),
        Fr0 = xa_gtyp_fresh_from_list(Fntps, nil, al_cdr(Dyn)),
        Alltp = xa_sb_get_val(" ?all_tparams", St0),
        Fr = xa_gtyp_fresh_tmap_loop([Rawps, Rawret], Alltp, al_car(Fr0), al_cdr(Fr0), St0),
        Tmap1 = al_car(Fr),
        Gid1 = al_cdr(Fr),
        Subst1 = xa_vlu_note_tmap_names(
            Tmap1,
            al_car(xa_gtyp_eff_tp_note_ref(Nm, xa_gtyp_tmap_names(Tmap1), Tmap1, State, Dyn))
        ),
        Iptypes0 = xa_gtyp_raw_list(Rawps, Tmap1, St0, nil),
        Iptypes = case (Fneff =:= nil orelse Fneff =:= []) of
            true -> Iptypes0;
            false -> xa_gtyp_inst_eff_ptypes(Iptypes0, Fneff, nil)
        end,
        Feff1 = case (Fneff =:= nil orelse Fneff =:= []) of
            true -> Feff;
            false -> xa_gtyp_eff_subst_one(Feff, Fneff, nil, erase, nil)
        end,
        case (not (Rawret =:= nil orelse Rawret =:= [])) of
            true -> Iret0 = xa_gtyp_raw_eval(Rawret, Tmap1, St0, nil),
            Iret = case (Fneff =:= nil orelse Fneff =:= []) of
                true -> Iret0;
                false -> xa_gtyp_rw_eff_eval(Iret0, Fneff, nil, erase, nil)
            end,
            [xa_gtyp_mk_fn(Iptypes, Iret, Feff1) | al_cons(Subst1, Gid1)];
            false -> case (not (Grhit =:= nil orelse Grhit =:= [])) of
                true -> Ufr = xa_gtyp_fresh_uvs_eval(Grhit, Tmap1, nil, nil, Gid1),
                Iret_1 = case (Fneff =:= nil orelse Fneff =:= []) of
                    true -> al_nth(0, Ufr);
                    false -> xa_gtyp_rw_eff_eval(al_nth(0, Ufr), Fneff, nil, erase, nil)
                end,
                [xa_gtyp_mk_fn(Iptypes, Iret_1, Feff1) | al_cons(Subst1, al_nth(2, Ufr))];
                false -> case al_truthy(Grw) of
                    true -> [xa_gtyp_mk_fn(Iptypes, nil, Feff1) | al_cons(Subst1, Gid1)];
                    false -> Rbase = case (Fhit =:= nil orelse Fhit =:= []) of
                        true -> nil;
                        false -> xa_gtyp_norm_base(al_cdr(Fhit))
                    end,
                    Iret_2 = case al_truthy(xa_typ_stypes_generic_p(Rbase, St0)) of
                        true -> nil;
                        false -> Rbase
                    end,
                    [xa_gtyp_mk_fn(Iptypes, Iret_2, Feff1) | al_cons(Subst1, Gid1)]
                end
            end
        end;
        false -> case ((not (Fhit =:= nil orelse Fhit =:= [])) andalso (not al_truthy(xa_gtyp_fhit_untyped_p(Fhit)))) of
            true -> Ptypes = xa_gtyp_norm_list(al_car(Fhit), nil),
            case (not (Grhit =:= nil orelse Grhit =:= [])) of
                true -> Ufr_1 = xa_gtyp_fresh_uvs_eval(Grhit, nil, nil, nil, al_cdr(Dyn)),
                [xa_gtyp_mk_fn(Ptypes, al_nth(0, Ufr_1), Feff) | al_cons(al_car(Dyn), al_nth(2, Ufr_1))];
                false -> case al_truthy(Grw) of
                    true -> al_cons(xa_gtyp_mk_fn(Ptypes, nil, Feff), Dyn);
                    false -> Rbase_1 = xa_gtyp_norm_base(al_cdr(Fhit)),
                    Iret_3 = case al_truthy(xa_typ_stypes_generic_p(Rbase_1, St0)) of
                        true -> nil;
                        false -> Rbase_1
                    end,
                    al_cons(xa_gtyp_mk_fn(Ptypes, Iret_3, Feff), Dyn)
                end
            end;
            false -> case (not (Frec =:= nil orelse Frec =:= [])) of
                true -> case ((not (Grhit =:= nil orelse Grhit =:= [])) andalso (not (Grhit =:= "fn"))) of
                    true ->
                        Ptypes_1 = xa_gtyp_mk_nils(al_nth(1, Frec), nil),
                        Ufr_2 = xa_gtyp_fresh_uvs_eval(Grhit, nil, nil, nil, al_cdr(Dyn)),
                        [xa_gtyp_mk_fn(Ptypes_1, al_nth(0, Ufr_2), Feff) | al_cons(al_car(Dyn), al_nth(2, Ufr_2))];
                    false -> al_cons(xa_gtyp_mk_fn(xa_gtyp_mk_nils(al_nth(1, Frec), nil), nil, Feff), Dyn)
                end;
                false -> Bi = xa_bi_name(Nm),
                Binfo = xa_builtin_info(Bi),
                case (Binfo =:= nil orelse Binfo =:= []) of
                    true -> al_cons(nil, Dyn);
                    false -> case (al_truthy(al_at(State, 10)) andalso
                        al_null(al_at(State, 6)) andalso
                        ((Bi =:= "funcall") orelse (Bi =:= "apply") orelse (Bi =:= "spawn"))) of
                        true -> error(("Type error in " ++ (al_at(State, 0) ++ (": cannot use higher-order builtin " ++ (Bi ++ " as a first-class value under --strict-types")))));
                        false -> case (al_car(Binfo) < 0) of
                            true -> al_cons("fn", Dyn);
                            false -> Ar = al_car(Binfo),
                            Ps = xa_gtyp_bi_arg_types(Bi, Ar, 0, nil),
                            Rt = xa_gtyp_bi_ret_type(Bi, Ar),
                            Rc = xa_op_required_cap(Bi),
                            Beff = case (not al_null(xa_fncap_ho_kind(Bi))) of
                                true -> nil;
                                false ->
                                    [
                                        "eff",
                                        case (Rc =:= nil orelse Rc =:= []) of
                                            true -> 0;
                                            false -> xa_cap_one_mask(Rc)
                                        end,
                                        nil
                                    ]
                            end,
                            al_cons(xa_gtyp_mk_fn(Ps, Rt, Beff), Dyn)
                        end
                    end
                end
            end
        end
    end.

%% Verifies that calling a function value with declared effect `feff` is permitted by the enclosing function's declared caps and effect vars.
xa_gtyp_chk_call_eff_allowed(Callee, Feff, State) ->
    Curfn = al_at(State, 0),
    St0 = al_at(State, 3),
    case ((Feff =:= nil orelse Feff =:= []) orelse
        (St0 =:= nil orelse St0 =:= []) orelse
        (Curfn =:= "<top>") orelse
        al_truthy(al_at(State, 6))) of
        true -> true;
        false ->
            Globs = xa_sb_get_val(" ?xfglobs", St0),
            Dhit = case (Globs =:= nil orelse Globs =:= []) of
                true -> nil;
                false -> xa_sb_get((" ?xd " ++ string:lowercase(Curfn)), Globs)
            end,
            case (Dhit =:= nil orelse Dhit =:= []) of
                true -> true;
                false ->
                    Dmask = al_cdr(Dhit),
                    case (not ((Dmask band 256) =:= 0)) of
                        true -> true;
                        false ->
                            Efdecl = xa_sb_get_val((" ?fneffdecl:" ++ Curfn), St0),
                            Allowed = ["eff", Dmask, Efdecl],
                            case al_truthy(xa_gtyp_eff_sub_p(Feff, Allowed)) of
                                true -> true;
                                false -> error(("Capability error in " ++ (Curfn ++ (": calling " ++ (Callee ++ (" requires effect " ++ (xa_gtyp_fmt_eff(Feff) ++ (" not declared on " ++ Curfn))))))))
                            end
                    end
            end
    end.

%% Effect parameters of the function being checked. They are rigid inside its body, so a call through a callback
%% typed with one is charged that very variable instead of instantiating it from the call's own arguments (which
%% would let `(funcall (R2-h x) pure-router)` read `x`'s `!e` as `!pure`).
xa_gtyp_scope_evars(State) ->
    St0 = al_at(State, 3),
    case (St0 =:= nil orelse St0 =:= []) of
        true -> nil;
        false -> xa_sb_get_val((" ?gfneff:" ++ al_at(State, 0)), St0)
    end.

%% Checks a higher-order call (`funcall`, local fn variable, or direct expression call) against a callee type: exact
%% arity for every `("fn" ...)` term, argument types (fitting list/vector literals as direct calls do via
%% `xa-gtyp-lit-args`), effect bounds, and bidirectional checking of literal lambda arguments. An unknown or bare `fn`
%% callee checks nothing, so an argument owing a negative effect obligation is refused (`xa-gtyp-chk-any-args`), and a
%% `functionp`-refined type parameter whose instance owes one is not called at all (`xa-gtyp-tp-fn-neg-chk`).
xa_gtyp_call_fn_type(Callee, Ftype, ArgVals, ArgsOrig, Env, State, Dyn) ->
    Ft = xa_gtyp_deref(Ftype, al_car(Dyn)),
    case ((Ft =:= nil orelse Ft =:= []) orelse (Ft =:= "fn") orelse (Ft =:= "__err__")) of
        true -> case (al_truthy(al_at(State, 10)) andalso
            (not (Ft =:= "__err__")) andalso
            al_truthy(xa_gtyp_any_typed_pid_p(ArgVals, al_car(Dyn)))) of
            true -> error(("Type error in " ++ (al_at(State, 0) ++ (": cannot pass typed (pid ...) argument to untyped callable " ++ (Callee ++ " under --strict-types")))));
            false ->
                _Sl = xa_gtyp_chk_strict_lam_args(ArgsOrig, nil, State, Dyn),
                al_cons(nil, case (Ft =:= "__err__") of
    true -> Dyn;
    false -> xa_gtyp_chk_any_args(Callee, ArgVals, State, Dyn)
end)
        end;
        false -> case (xa_gtyp_tp_ref_kind(Ft) =:= "fn") of
            true -> case (al_truthy(al_at(State, 10)) andalso (is_list(ArgVals) andalso ArgVals =/= [])) of
                true -> error(("Type error in " ++ (al_at(State, 0) ++ (": cannot call functionp-refined type parameter " ++ (Callee ++ (" of type " ++ (xa_gtyp_fmt_eval(Ft, al_car(Dyn), nil) ++ " with arguments under --strict-types")))))));
                false ->
                    _Ng = xa_gtyp_tp_fn_neg_chk(Callee, Ft, State, al_car(Dyn)),
                    _Sl_1 = xa_gtyp_chk_strict_lam_args(ArgsOrig, nil, State, Dyn),
                    al_cons(case al_truthy(al_at(State, 10)) of
    true -> xa_gtyp_tp_elem(Ft, "#r");
    false -> nil
end, xa_gtyp_chk_any_args(Callee, ArgVals, State, Dyn))
            end;
            false -> case ((is_list(Ft) andalso Ft =/= []) andalso (al_car(Ft) =:= "fn")) of
                true -> Fps = al_nth(1, Ft),
                Fret = al_nth(2, Ft),
                Feff = xa_gtyp_fn_eff(Ft),
                Want = xa_list_len(Fps),
                Got = xa_list_len(ArgVals),
                case (not (Want =:= Got)) of
                    true ->
                        error(("Type error in " ++ (al_at(State, 0) ++ (": call to " ++ (Callee ++ (" expects " ++ (al_str(Want) ++ (case (Want =:= 1) of
    true -> " argument, got ";
    false -> " arguments, got "
end ++ al_str(Got)))))))));
                    false ->
                        Evs = xa_gtyp_evars_minus(
                            case (Feff =:= nil orelse Feff =:= []) of
                                true -> nil;
                                false -> al_nth(2, Feff)
                            end,
                            xa_gtyp_scope_evars(State),
                            nil
                        ),
                        HasEv = (is_list(Evs) andalso Evs =/= []),
                        Fps1 = case al_truthy(HasEv) of
                            true -> xa_gtyp_inst_eff_ptypes(Fps, Evs, nil);
                            false -> Fps
                        end,
                        La = xa_gtyp_lit_args(ArgsOrig, ArgVals, Fps1, Env, State, Dyn, nil),
                        Dyn1 = xa_gtyp_chk_arg_pairs(Callee, al_car(La), Fps1, State, al_cdr(La)),
                        _Bs = xa_gtyp_chk_bot_sinks(Callee, al_car(La), Fps1, State, Dyn1),
                        _Pe = xa_gtyp_strict_pid_chk_erasure(Callee, al_car(La), Fps1, State, Dyn1),
                        _Sl_2 = xa_gtyp_chk_strict_lam_args(ArgsOrig, Fps1, State, Dyn1),
                        Dyn2 = xa_gtyp_refine_lambda_args(Callee, ArgsOrig, ArgVals, Fps1, Env, State, Dyn1),
                        Emap = case al_truthy(HasEv) of
                            true -> xa_gtyp_bind_eff_work(xa_gtyp_push_eff_pairs(Fps, ArgVals, nil, nil), Evs, al_car(Dyn2), nil, nil);
                            false -> nil
                        end,
                        Feff2 = case (Emap =:= nil orelse Emap =:= []) of
                            true -> Feff;
                            false -> xa_gtyp_eff_subst_one(Feff, Evs, Emap, subst, nil)
                        end,
                        _Efok = xa_gtyp_chk_call_eff_allowed(Callee, Feff2, State),
                        Fret2 = case (Emap =:= nil orelse Emap =:= []) of
                            true -> Fret;
                            false -> xa_gtyp_rw_eff_eval(Fret, Evs, Emap, substt, nil)
                        end,
                        al_cons(xa_vlu_widen_call_ret(xa_gtyp_resolve_eval(Fret2, al_car(Dyn2), nil), al_cons(Fret2, Fps1)), Dyn2)
                end;
                false -> case ((is_list(Ft) andalso Ft =/= []) andalso (al_car(Ft) =:= "uv")) of
                    true -> _Sl_3 = xa_gtyp_chk_strict_lam_args(ArgsOrig, nil, State, Dyn),
                    Gid = al_cdr(Dyn),
                    Ruv = ["uv", Gid],
                    Dyn1_1 = al_cons(al_car(Dyn), (Gid + 1)),
                    Ur = xa_gtyp_unify_one(Ft, ["fn", ArgVals, Ruv], Dyn1_1),
                    case al_truthy(al_car(Ur)) of
                        true -> al_cons(xa_gtyp_resolve_eval(Ruv, al_car(al_cdr(Ur)), nil), al_cdr(Ur));
                        false -> al_cons(nil, Dyn1_1)
                    end;
                    false -> error(("Type error in " ++ (al_at(State, 0) ++ (": cannot call non-function " ++ (Callee ++ (" of type " ++ xa_gtyp_fmt_eval(Ft, al_car(Dyn), nil)))))))
                end
            end
        end
    end.

%% Counts occurrences of an unbound unification variable `uid` across a worklist of type terms.
xa_gtyp_count_uv(Uid, Stk, Subst, Cnt) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Cnt;
        false ->
            T0 = xa_gtyp_deref(al_car(Stk), Subst),
            Rem = al_cdr(Stk),
            case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "uv")) of
                true -> xa_gtyp_count_uv(
                    Uid,
                    Rem,
                    Subst,
                    case (al_nth(1, T0) =:= Uid) of
                        true -> (Cnt + 1);
                        false -> Cnt
                    end
                );
                false -> case ((is_list(T0) andalso T0 =/= []) andalso ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m"))) of
                    true -> S1 = xa_rev_prepend(al_nth(2, T0), Rem),
                    Lits = xa_nth_safe(3, T0),
                    S2 = case (is_list(Lits) andalso Lits =/= []) of
                        true -> xa_rev_prepend(Lits, S1);
                        false -> S1
                    end,
                    xa_gtyp_count_uv(Uid, S2, Subst, Cnt);
                    false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "h")) of
                        true -> Lits_1 = xa_nth_safe(2, T0),
                        xa_gtyp_count_uv(
                            Uid,
                            case (is_list(Lits_1) andalso Lits_1 =/= []) of
                                true -> xa_rev_prepend(Lits_1, Rem);
                                false -> Rem
                            end,
                            Subst,
                            Cnt
                        );
                        false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "values")) of
                            true -> xa_gtyp_count_uv(Uid, xa_rev_prepend(al_nth(1, T0), Rem), Subst, Cnt);
                            false -> case al_truthy(xa_gtyp_or_p(T0)) of
                                true -> xa_gtyp_count_uv(Uid, xa_rev_prepend(al_nth(1, T0), Rem), Subst, Cnt);
                                false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "?")) of
                                    true -> xa_gtyp_count_uv(Uid, al_cons(al_nth(1, T0), Rem), Subst, Cnt);
                                    false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "u")) of
                                        true -> xa_gtyp_count_uv(Uid, [al_nth(1, T0) | al_cons(al_nth(2, T0), Rem)], Subst, Cnt);
                                        false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "fn")) of
                                            true -> xa_gtyp_count_uv(Uid, al_cons(al_nth(2, T0), xa_rev_prepend(al_nth(1, T0), Rem)), Subst, Cnt);
                                            false -> case al_truthy(xa_gtyp_vn_p(T0)) of
                                                true -> xa_gtyp_count_uv(Uid, [al_nth(2, T0) | al_cons(al_nth(3, T0), Rem)], Subst, Cnt);
                                                false -> case al_truthy(xa_vlin_p(T0)) of
                                                    true -> xa_gtyp_count_uv(Uid, xa_vlu_push_vars(al_nth(2, T0), Rem), Subst, Cnt);
                                                    false -> xa_gtyp_count_uv(Uid, Rem, Subst, Cnt)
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

%% Widens unconstrained, disconnected lambda-parameter UVs (count == 1) to `nil` (`any`) for gradual interop.
xa_gtyp_clean_orphan_uvs(Puvs, Rparams, Allterms, Subst, Acc) ->
    case ((Puvs =:= nil orelse Puvs =:= []) orelse (Rparams =:= nil orelse Rparams =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            Ou = al_car(Puvs),
            Rp = al_car(Rparams),
            case ((is_list(Ou) andalso Ou =/= []) andalso
                (al_car(Ou) =:= "uv") andalso
                (is_list(Rp) andalso Rp =/= []) andalso
                (al_car(Rp) =:= "uv") andalso
                (al_nth(1, Ou) =:= al_nth(1, Rp)) andalso
                (xa_gtyp_count_uv(al_nth(1, Ou), Allterms, Subst, 0) =:= 1)) of
                true -> xa_gtyp_clean_orphan_uvs(al_cdr(Puvs), al_cdr(Rparams), Allterms, Subst, al_cons(nil, Acc));
                false -> xa_gtyp_clean_orphan_uvs(al_cdr(Puvs), al_cdr(Rparams), Allterms, Subst, al_cons(Rp, Acc))
            end
    end.

%% Checks whether a `(lambda ...)` expression has any unannotated parameter, returning the first such name or `nil`.
xa_gtyp_first_untyped_param(Rawps) ->
    case (Rawps =:= nil orelse Rawps =:= []) of
        true -> nil;
        false -> case al_truthy(xa_rest_marker_p(al_car(Rawps))) of
            true -> xa_gtyp_first_untyped_param(al_cdr(Rawps));
            false -> case is_atom(al_car(Rawps)) of
                true -> al_str(al_car(Rawps));
                false -> xa_gtyp_first_untyped_param(al_cdr(Rawps))
            end
        end
    end.

%% Finds the first unannotated parameter in `rawps` whose corresponding expected type in `fps` is `any` or an unbound UV.
xa_gtyp_first_unconcrete_param(Rawps, Fps, Subst) ->
    case (Rawps =:= nil orelse Rawps =:= []) of
        true -> nil;
        false -> case is_atom(al_car(Rawps)) of
            true -> Ft = case (is_list(Fps) andalso Fps =/= []) of
                true -> xa_gtyp_deref(al_car(Fps), Subst);
                false -> nil
            end,
            case ((Ft =:= nil orelse Ft =:= []) orelse
                ((is_list(Ft) andalso Ft =/= []) andalso (al_car(Ft) =:= "uv"))) of
                true -> al_str(al_car(Rawps));
                false ->
                    xa_gtyp_first_unconcrete_param(
                        al_cdr(Rawps),
                        case (is_list(Fps) andalso Fps =/= []) of
                            true -> al_cdr(Fps);
                            false -> nil
                        end,
                        Subst
                    )
            end;
            false -> xa_gtyp_first_unconcrete_param(
                al_cdr(Rawps),
                case (is_list(Fps) andalso Fps =/= []) of
                    true -> al_cdr(Fps);
                    false -> nil
                end,
                Subst
            )
        end
    end.

%% Dereferences `t0` and strips one or more enclosing `("?" ...)` optional wrappers for bidirectional checking.
xa_gtyp_unwrap_opt(T0, Subst) ->
    D = xa_gtyp_deref(T0, Subst),
    case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "?")) of
        true -> xa_gtyp_unwrap_opt(al_nth(1, D), Subst);
        false -> D
    end.

%% Enforces under `--strict-types` that any inline `(lambda ...)` call argument without concrete `(fn (E ...) R)`
%% expected parameter types cannot omit explicit parameter type annotations.
xa_gtyp_chk_strict_lam_args(ArgsOrig, Exps, State, Dyn) ->
    case (al_null(al_at(State, 10)) orelse (ArgsOrig =:= nil orelse ArgsOrig =:= [])) of
        true -> true;
        false ->
            Ao = al_car(ArgsOrig),
            Et = case (is_list(Exps) andalso Exps =/= []) of
                true -> xa_gtyp_unwrap_opt(al_car(Exps), al_car(Dyn));
                false -> nil
            end,
            Rexp = case (is_list(Exps) andalso Exps =/= []) of
                true -> al_cdr(Exps);
                false -> nil
            end,
            case ((is_list(Ao) andalso Ao =/= []) andalso
                is_atom(al_car(Ao)) andalso
                (al_str(al_car(Ao)) =:= "lambda") andalso
                al_pairp(al_cdr(Ao))) of
                true ->
                    Rawps = al_nth(1, Ao),
                    Bad = case ((is_list(Et) andalso Et =/= []) andalso
                        (al_car(Et) =:= "fn") andalso
                        (xa_list_len(Rawps) =:= xa_list_len(al_nth(1, Et)))) of
                        true -> xa_gtyp_first_unconcrete_param(Rawps, al_nth(1, Et), al_car(Dyn));
                        false -> xa_gtyp_first_untyped_param(Rawps)
                    end,
                    case (not (Bad =:= nil orelse Bad =:= [])) of
                        true -> error(("Strict type error in " ++ (al_at(State, 0) ++ (": untyped lambda parameter " ++ Bad))));
                        false -> xa_gtyp_chk_strict_lam_args(al_cdr(ArgsOrig), Rexp, State, Dyn)
                    end;
                false -> xa_gtyp_chk_strict_lam_args(al_cdr(ArgsOrig), Rexp, State, Dyn)
            end
    end.

%% Unconditionally re-checks literal `(lambda ...)` call arguments against resolved expected parameter and return types
%% (supporting optional typed lambda params and `-> RetType`); also re-checks branch expressions with tail lambdas.
xa_gtyp_refine_lambda_args(Hn, ArgsOrig, ArgVals, Exps, Env, State, Dyn) ->
    case ((ArgsOrig =:= nil orelse ArgsOrig =:= []) orelse
        (ArgVals =:= nil orelse ArgVals =:= []) orelse
        (Exps =:= nil orelse Exps =:= [])) of
        true -> Dyn;
        false ->
            Ao = al_car(ArgsOrig),
            Et = case (is_list(Ao) andalso Ao =/= []) of
                true -> xa_gtyp_unwrap_opt(al_car(Exps), al_car(Dyn));
                false -> nil
            end,
            case ((is_list(Et) andalso Et =/= []) andalso
                (al_car(Et) =:= "fn") andalso
                (is_list(Ao) andalso Ao =/= []) andalso
                is_atom(al_car(Ao)) andalso
                (al_str(al_car(Ao)) =:= "lambda") andalso
                al_pairp(al_cdr(Ao)) andalso
                al_pairp(al_cdr(al_cdr(Ao))) andalso
                (xa_list_len(al_nth(1, Ao)) =:= xa_list_len(al_nth(1, Et)))) of
                true -> Lh = xa_parse_lambda_hdr(al_cdr(Ao)),
                Rawps = al_nth(0, Lh),
                Hasret = al_nth(2, Lh),
                Rawret = al_nth(3, Lh),
                Lbody = al_nth(4, Lh),
                Fps = xa_gtyp_resolve_list(al_nth(1, Et), al_car(Dyn), nil),
                Fret = xa_gtyp_deref(al_nth(2, Et), al_car(Dyn)),
                Br = xa_gtyp_bind_lam_expected(Rawps, Fps, Env, State, Dyn),
                Nenv = al_car(Br),
                Dyn0 = al_cdr(Br),
                case al_truthy(Hasret) of
                    true -> _Rv = xa_gtyp_validate_body_type(Rawret, State),
                    Declret = xa_gtyp_raw_eval(Rawret, al_at(State, 7), al_at(State, 3), nil),
                    Dyn1 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(Lbody, Nenv, Declret, nil), State, Dyn0),
                    case (Fret =:= nil orelse Fret =:= []) of
                        true -> xa_gtyp_refine_lambda_args(Hn, al_cdr(ArgsOrig), al_cdr(ArgVals), al_cdr(Exps), Env, State, Dyn1);
                        false ->
                            Dyn1b = case (al_truthy(al_at(State, 10)) andalso
                                al_truthy(xa_gtyp_type_has_bare_pid_p(Fret, al_car(Dyn1))) andalso
                                al_truthy(xa_gtyp_type_has_typed_pid_p(Declret, al_car(Dyn1)))) of
                                true ->
                                    Rb = xa_gtyp_strict_pid_rebind_loop([al_cons(Declret, al_nth(2, Et))], Dyn1, 0, nil),
                                    case al_truthy(al_car(Rb)) of
                                        true -> al_cdr(Rb);
                                        false -> Dyn1
                                    end;
                                false -> Dyn1
                            end,
                            Fretb = xa_gtyp_deref(al_nth(2, Et), al_car(Dyn1b)),
                            Ur = xa_gtyp_compat_one(Declret, Fretb, Dyn1b),
                            case (al_truthy(al_car(Ur)) andalso
                                (al_null(al_at(State, 10)) orelse
                                    al_null(xa_gtyp_strict_pid_bare_erasure_loop([al_cons(Declret, Fretb)], al_cdr(Ur), 0)))) of
                                true ->
                                    xa_gtyp_refine_lambda_args(
                                        Hn,
                                        al_cdr(ArgsOrig),
                                        al_cdr(ArgVals),
                                        al_cdr(Exps),
                                        Env,
                                        State,
                                        al_cdr(Ur)
                                    );
                                false -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Hn ++ (" expected return " ++ (xa_gtyp_fmt_eval(Fretb, al_car(Dyn1b), nil) ++ (", got " ++ xa_gtyp_fmt_eval(Declret, al_car(Dyn1b), nil)))))))))
                            end
                    end;
                    false -> case ((not (Fret =:= nil orelse Fret =:= [])) andalso
                        (not ((is_list(Fret) andalso Fret =/= []) andalso (al_car(Fret) =:= "uv")))) of
                        true -> case (al_truthy(al_at(State, 10)) andalso al_truthy(xa_gtyp_type_has_bare_pid_p(Fret, al_car(Dyn0)))) of
                            true ->
                                Er = xa_gtyp_eval(xa_mac_mk_progn(Lbody), Nenv, nil, State, Dyn0),
                                Tr = al_car(Er),
                                Dyn1_1 = al_cdr(Er),
                                case ((not (Tr =:= nil orelse Tr =:= [])) andalso
                                    (not (Tr =:= "__err__")) andalso
                                    al_truthy(xa_gtyp_type_has_typed_pid_p(Tr, al_car(Dyn1_1)))) of
                                    true ->
                                        Rb_1 = xa_gtyp_strict_pid_rebind_loop([al_cons(Tr, al_nth(2, Et))], Dyn1_1, 0, nil),
                                        case al_truthy(al_car(Rb_1)) of
                                            true -> Dyn2 = al_cdr(Rb_1),
                                            Nfret = xa_gtyp_deref(al_nth(2, Et), al_car(Dyn2)),
                                            Dyn3 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(Lbody, Nenv, Nfret, nil), State, Dyn2),
                                            xa_gtyp_refine_lambda_args(Hn, al_cdr(ArgsOrig), al_cdr(ArgVals), al_cdr(Exps), Env, State, Dyn3);
                                            false -> case al_truthy(xa_gtyp_strict_pid_bare_erasure_loop([al_cons(Tr, Fret)], Dyn1_1, 0)) of
                                                true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Hn ++ (" expected return " ++ (xa_gtyp_fmt_eval(Fret, al_car(Dyn1_1), nil) ++ (", got " ++ xa_gtyp_fmt_eval(Tr, al_car(Dyn1_1), nil)))))))));
                                                false -> Dyn2_1 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(Lbody, Nenv, Fret, nil), State, Dyn1_1),
                                                xa_gtyp_refine_lambda_args(Hn, al_cdr(ArgsOrig), al_cdr(ArgVals), al_cdr(Exps), Env, State, Dyn2_1)
                                            end
                                        end;
                                    false ->
                                        Dyn2_2 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(Lbody, Nenv, Fret, nil), State, Dyn1_1),
                                        xa_gtyp_refine_lambda_args(Hn, al_cdr(ArgsOrig), al_cdr(ArgVals), al_cdr(Exps), Env, State, Dyn2_2)
                                end;
                            false ->
                                Dyn1_2 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(Lbody, Nenv, Fret, nil), State, Dyn0),
                                xa_gtyp_refine_lambda_args(Hn, al_cdr(ArgsOrig), al_cdr(ArgVals), al_cdr(Exps), Env, State, Dyn1_2)
                        end;
                        false -> Er_1 = xa_gtyp_eval(xa_mac_mk_progn(Lbody), Nenv, nil, State, Dyn0),
                        Tr_1 = al_car(Er_1),
                        Dyn1_3 = al_cdr(Er_1),
                        case ((Tr_1 =:= nil orelse Tr_1 =:= []) orelse
                            (Tr_1 =:= "__err__") orelse
                            (Fret =:= nil orelse Fret =:= [])) of
                            true ->
                                xa_gtyp_refine_lambda_args(
                                    Hn,
                                    al_cdr(ArgsOrig),
                                    al_cdr(ArgVals),
                                    al_cdr(Exps),
                                    Env,
                                    State,
                                    case ((Tr_1 =:= nil orelse Tr_1 =:= []) andalso (not (Fret =:= nil orelse Fret =:= []))) of
                                        true -> al_cons(xa_gtyp_absorb_unk_deep(Fret, al_car(Dyn1_3)), al_cdr(Dyn1_3));
                                        false -> Dyn1_3
                                    end
                                );
                            false ->
                                Ur_1 = xa_gtyp_compat_one(Tr_1, Fret, Dyn1_3),
                                case al_truthy(al_car(Ur_1)) of
                                    true ->
                                        xa_gtyp_refine_lambda_args(
                                            Hn,
                                            al_cdr(ArgsOrig),
                                            al_cdr(ArgVals),
                                            al_cdr(Exps),
                                            Env,
                                            State,
                                            al_cdr(Ur_1)
                                        );
                                    false -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Hn ++ (" expected return " ++ (xa_gtyp_fmt_eval(Fret, al_car(Dyn1_3), nil) ++ (", got " ++ xa_gtyp_fmt_eval(Tr_1, al_car(Dyn1_3), nil)))))))))
                                end
                        end
                    end
                end;
                false -> case ((is_list(Et) andalso Et =/= []) andalso
                    (al_car(Et) =:= "fn") andalso
                    (is_list(Ao) andalso Ao =/= []) andalso
                    al_truthy(xa_gtyp_tail_lambda_p([Ao])) andalso
                    al_truthy(xa_gtyp_fn_has_concrete_p(Et, al_car(Dyn)))) of
                    true -> Dyn1_4 = xa_gtyp_chk_loop([[Ao, Env, xa_gtyp_resolve_eval(Et, al_car(Dyn), nil)]], State, Dyn),
                    xa_gtyp_refine_lambda_args(Hn, al_cdr(ArgsOrig), al_cdr(ArgVals), al_cdr(Exps), Env, State, Dyn1_4);
                    false -> xa_gtyp_refine_lambda_args(Hn, al_cdr(ArgsOrig), al_cdr(ArgVals), al_cdr(Exps), Env, State, Dyn)
                end
            end
    end.

%% Rejects a parallel worker (a `pmap`/`pmap-vec`/`pfold` callable, a `par-let` thunk or a `future` body) whose type
%% `wt` carries a definite effect other than `!pure`. Workers run on other threads with no capability at all, so an
%% effect a worker body performs, such as the instantiated `!io` of `(dispatch r x)` on an `(Router !io)`, is an
%% error rather than a charge on the enclosing function. An unknown effect is left to the capability pass.
xa_gtyp_chk_worker_pure(Hn, Wt, State, Dyn) ->
    Ft = xa_gtyp_deref(Wt, al_car(Dyn)),
    case ((is_list(Ft) andalso Ft =/= []) andalso (al_car(Ft) =:= "fn")) of
        true -> xa_gtyp_chk_worker_eff(Hn, xa_gtyp_fn_eff(Ft), State);
        false -> case al_truthy(xa_gtyp_or_p(Ft)) of
            true -> xa_gtyp_chk_workers_pure(Hn, al_nth(1, Ft), State, Dyn);
            false -> true
        end
    end.

%% `xa-gtyp-chk-worker-pure` for a worker whose static effect `ef` is already known (`nil` when unknown).
xa_gtyp_chk_worker_eff(Hn, Ef, State) ->
    case ((is_list(Ef) andalso Ef =/= []) andalso
        (al_car(Ef) =:= "eff") andalso
        ((not (al_nth(1, Ef) =:= 0)) orelse (not al_null(al_nth(2, Ef))))) of
        true -> error(("Capability error in " ++ (al_at(State, 0) ++ (": parallel worker of " ++ (Hn ++ (" must be pure, got effect " ++ xa_gtyp_fmt_eff(Ef)))))));
        false -> true
    end.

%% Applies `xa-gtyp-chk-worker-pure` to every worker type in `wts`.
xa_gtyp_chk_workers_pure(Hn, Wts, State, Dyn) ->
    case (Wts =:= nil orelse Wts =:= []) of
        true -> true;
        false ->
            _W = xa_gtyp_chk_worker_pure(Hn, al_car(Wts), State, Dyn),
            xa_gtyp_chk_workers_pure(Hn, al_cdr(Wts), State, Dyn)
    end.

%% `(list T)` when `(apply vec lst)` spreads a list `lst` of element type `T` into the unshadowed `vec` builtin, else
%% nil. The vector holds exactly the list's elements, so it is typed `(vec T)` rather than `any`, which a binding
%% such as `((entries (vec (Route v w !e))) (apply vec routes))` could not accept for its definite effect claim.
xa_gtyp_apply_vec_elem(ArgsOrig, ArgVals, Env, State, Subst) ->
    case ((is_list(ArgsOrig) andalso ArgsOrig =/= []) andalso
        is_atom(al_car(ArgsOrig)) andalso
        (xa_bi_name(al_str(al_car(ArgsOrig))) =:= "vec") andalso
        al_truthy(xa_gtyp_builtin_head_p(al_str(al_car(ArgsOrig)), Env, State))) of
        true ->
            Lt = xa_gtyp_deref(al_nth(1, ArgVals), Subst),
            case ((is_list(Lt) andalso Lt =/= []) andalso
                (al_car(Lt) =:= "g") andalso
                (al_nth(1, Lt) =:= "list") andalso
                (xa_list_len(al_nth(2, Lt)) =:= 1)) of
                true -> [xa_gtyp_resolve_eval(al_car(al_nth(2, Lt)), Subst, nil)];
                false -> nil
            end;
        false -> nil
    end.

%% Result type of `(get m k)`: `any`, as for every map lookup, except that a value type `vt` making a definite effect
%% claim (`xa-gtyp-eff-claim-p`), owing one (`xa-gtyp-eff-claim-neg-p`), or under `--strict-types` carrying a typed
%% `(pid M)`, nominal newtype, function type, or rigid type parameter (`xa-gtyp-strict-keep-val-p`) is kept.
xa_gtyp_get_claim_val(Vt, Subst) ->
    R = xa_gtyp_resolve_eval(Vt, Subst, nil),
    case ((not (R =:= nil orelse R =:= [])) andalso
        (al_truthy(xa_gtyp_eff_claim_p([R], Subst, 0)) orelse
            al_truthy(xa_gtyp_eff_claim_neg_p(R, Subst)) orelse
            al_truthy(xa_gtyp_strict_keep_val_p(R, Subst)))) of
        true -> R;
        false -> nil
    end.

%% At a direct call of `hn`, a verified pure higher-order function (`" ?xsafe <hn>"` from the capability pass: its
%% dynamic calls of the parameters at those indices need no `!dyn`), refuses an argument there whose function type
%% trusts a parameter making a definite effect claim (`xa-gtyp-eff-claim-p`), such as `(r (Router !pure))` or an
%% unannotated lambda parameter inferred as one: `hn` calls it with values of unchecked type, so an `!io` router
%% could run inside that "pure" function uncharged.
xa_gtyp_chk_pure_ho_args(Hn, ArgVals, State, Dyn) ->
    St0 = al_at(State, 3),
    Globs = case (St0 =:= nil orelse St0 =:= []) of
        true -> nil;
        false -> xa_sb_get_val(" ?xfglobs", St0)
    end,
    Pidxs = case (Globs =:= nil orelse Globs =:= []) of
        true -> nil;
        false -> xa_sb_get_val((" ?xsafe " ++ string:lowercase(Hn)), Globs)
    end,
    case (Pidxs =:= nil orelse Pidxs =:= []) of
        true -> true;
        false -> xa_gtyp_chk_pure_ho_idxs(Hn, Pidxs, ArgVals, State, Dyn)
    end.

%% Worker of `xa-gtyp-chk-pure-ho-args` over the dynamically called parameter indices `pidxs`.
xa_gtyp_chk_pure_ho_idxs(Hn, Pidxs, ArgVals, State, Dyn) ->
    case (Pidxs =:= nil orelse Pidxs =:= []) of
        true -> true;
        false ->
            At = xa_gtyp_deref(xa_nth_safe(al_car(Pidxs), ArgVals), al_car(Dyn)),
            case ((is_list(At) andalso At =/= []) andalso
                (al_car(At) =:= "fn") andalso
                al_truthy(xa_gtyp_eff_claim_p(al_nth(1, At), al_car(Dyn), 0))) of
                true -> error(("Capability error in " ++ (Hn ++ (": dynamic closure call requires !dyn when module has escaping effectful closures (argument " ++ (al_str((al_car(Pidxs) + 1)) ++ (" passed in " ++ (al_at(State, 0) ++ (" has type " ++ (xa_gtyp_fmt_eval(At, al_car(Dyn), nil) ++ ", whose parameter types make effect claims the dynamic call cannot check)")))))))));
                false -> xa_gtyp_chk_pure_ho_idxs(Hn, al_cdr(Pidxs), ArgVals, State, Dyn)
            end
    end.

%% Checks the arguments `avs` (source forms `aos`) of `(apply f a1 ... an xs)`, or of `(spawn f xs)`, against `f`'s
%% parameter types `ps` as a direct call would (`xa-gtyp-chk-apply-each-claim`): builtin `hn` hands them over
%% unchecked (`apply` types its result from `ps` themselves), so a positional argument meets the parameter it fills, and
%% every element the spread list `xs` may hold meets each parameter it may fill (`xa-gtyp-chk-apply-rest-claims`).
%% Returns the updated `dyn`.
xa_gtyp_chk_apply_claims(Hn, Avs, Aos, Ps, Env, State, Dyn) ->
    case ((Avs =:= nil orelse Avs =:= []) orelse (Ps =:= nil orelse Ps =:= [])) of
        true -> Dyn;
        false -> case al_null(al_cdr(Avs)) of
            true -> xa_gtyp_chk_apply_rest_claims(
                Hn,
                xa_gtyp_deref(al_car(Avs), al_car(Dyn)),
                case (is_list(Aos) andalso Aos =/= []) of
                    true -> al_car(Aos);
                    false -> nil
                end,
                Ps,
                Env,
                State,
                Dyn
            );
            false -> xa_gtyp_chk_apply_claims(
                Hn,
                al_cdr(Avs),
                case (is_list(Aos) andalso Aos =/= []) of
                    true -> al_cdr(Aos);
                    false -> nil
                end,
                al_cdr(Ps),
                Env,
                State,
                xa_gtyp_chk_claim_arg(Hn, al_car(Avs), al_car(Ps), State, Dyn)
            )
        end
    end.

%% Checks one argument type `ta` (nil when unknown) that builtin `hn` passes to the parameter type `tk` it fills
%% (`xa-gtyp-chk-apply-each-claim`).
xa_gtyp_chk_claim_arg(Hn, Ta, Tk, State, Dyn) ->
    xa_gtyp_chk_apply_each_claim(Hn, [Ta], Tk, State, Dyn).

%% `xa-gtyp-chk-apply-claims` for the spread list of type `lt` and source form `lo` against the parameters `ps` it
%% fills: `nil` fills nothing, a literal `(list e1 ... en)` fills them in order (each element typed on its own), a
%% `(pair A B)` fills one with `A` and the rest from `B`, a `(list E)` fills each with `E`, a heterogeneous list of
%% recorded element types may put any of them anywhere, an element-less one owing obligations (slot 3) may put any of
%% them or an unknown value anywhere, a union or `(? L)` may be any of its lists, and any other list holds elements of
%% unknown type (a refined type parameter owing an obligation is refused there, `xa-gtyp-vecref-neg-chk`).
xa_gtyp_chk_apply_rest_claims(Hn, Lt, Lo, Ps, Env, State, Dyn) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Lt =:= "nil") orelse (xa_gtyp_tp_ref_kind(Lt) =:= "nil")) of
        true -> Dyn;
        false -> case al_truthy(xa_gtyp_or_p(Lt)) of
            true -> xa_gtyp_chk_apply_rest_or(Hn, al_nth(1, Lt), Ps, Env, State, Dyn);
            false -> case ((is_list(Lt) andalso Lt =/= []) andalso (al_car(Lt) =:= "?")) of
                true -> xa_gtyp_chk_apply_rest_claims(
                    Hn,
                    xa_gtyp_deref(al_nth(1, Lt), al_car(Dyn)),
                    nil,
                    Ps,
                    Env,
                    State,
                    Dyn
                );
                false -> case ((is_list(Lo) andalso Lo =/= []) andalso
                    is_atom(al_car(Lo)) andalso
                    (xa_bi_name(al_str(al_car(Lo))) =:= "list") andalso
                    al_truthy(xa_gtyp_builtin_head_p(al_str(al_car(Lo)), Env, State)) andalso
                    al_truthy(xa_proper_list_p(Lo))) of
                    true -> xa_gtyp_chk_apply_lit_claims(Hn, al_cdr(Lo), Ps, Env, State, Dyn);
                    false -> case ((is_list(Lt) andalso Lt =/= []) andalso (al_car(Lt) =:= "tp")) of
                        true -> _N = case al_truthy(al_at(State, 10)) of
                            true -> true;
                            false -> xa_gtyp_vecref_neg_chk(Hn, Lt, nil, State, al_cons(nil, Dyn))
                        end,
                        xa_gtyp_chk_apply_same_claims(
                            Hn,
                            [
                                case al_truthy(al_at(State, 10)) of
                                    true -> xa_gtyp_tp_elem(Lt, "#e");
                                    false -> nil
                                end
                            ],
                            Ps,
                            State,
                            Dyn
                        );
                        false -> case ((is_list(Lt) andalso Lt =/= []) andalso
                            (al_car(Lt) =:= "g") andalso
                            (al_nth(1, Lt) =:= "pair") andalso
                            (xa_list_len(al_nth(2, Lt)) =:= 2)) of
                            true -> Dyn1 = xa_gtyp_chk_claim_arg(Hn, al_nth(0, al_nth(2, Lt)), al_car(Ps), State, Dyn),
                            xa_gtyp_chk_apply_rest_claims(
                                Hn,
                                xa_gtyp_deref(al_nth(1, al_nth(2, Lt)), al_car(Dyn1)),
                                nil,
                                al_cdr(Ps),
                                Env,
                                State,
                                Dyn1
                            );
                            false -> case ((is_list(Lt) andalso Lt =/= []) andalso
                                (al_car(Lt) =:= "g") andalso
                                (al_nth(1, Lt) =:= "list") andalso
                                (xa_list_len(al_nth(2, Lt)) =:= 1)) of
                                true -> xa_gtyp_chk_apply_same_claims(Hn, [al_car(al_nth(2, Lt))], Ps, State, Dyn);
                                false -> case ((is_list(Lt) andalso Lt =/= []) andalso
                                    (al_car(Lt) =:= "h") andalso
                                    (al_nth(1, Lt) =:= "list") andalso
                                    al_pairp(xa_nth_safe(2, Lt))) of
                                    true -> xa_gtyp_chk_apply_same_claims(Hn, al_nth(2, Lt), Ps, State, Dyn);
                                    false -> case ((is_list(Lt) andalso Lt =/= []) andalso
                                        (al_car(Lt) =:= "h") andalso
                                        al_pairp(xa_gtyp_het_obl(Lt))) of
                                        true -> xa_gtyp_chk_apply_same_claims(Hn, al_cons(nil, xa_gtyp_het_obl(Lt)), Ps, State, Dyn);
                                        false -> xa_gtyp_chk_apply_same_claims(Hn, [nil], Ps, State, Dyn)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% `xa-gtyp-chk-apply-rest-claims` for each member type of a spread list union `ms`, any of which `hn` may spread.
xa_gtyp_chk_apply_rest_or(Hn, Ms, Ps, Env, State, Dyn) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Dyn;
        false ->
            xa_gtyp_chk_apply_rest_or(
                Hn,
                al_cdr(Ms),
                Ps,
                Env,
                State,
                xa_gtyp_chk_apply_rest_claims(Hn, xa_gtyp_deref(al_car(Ms), al_car(Dyn)), nil, Ps, Env, State, Dyn)
            )
    end.

%% Types each element form of a literal spread list in `env` and checks it against the parameter it fills.
xa_gtyp_chk_apply_lit_claims(Hn, Es, Ps, Env, State, Dyn) ->
    case ((Es =:= nil orelse Es =:= []) orelse (Ps =:= nil orelse Ps =:= [])) of
        true -> Dyn;
        false ->
            Er = xa_gtyp_eval(al_car(Es), Env, nil, State, Dyn),
            xa_gtyp_chk_apply_lit_claims(
                Hn,
                al_cdr(Es),
                al_cdr(Ps),
                Env,
                State,
                xa_gtyp_chk_claim_arg(Hn, al_car(Er), al_car(Ps), State, al_cdr(Er))
            )
    end.

%% Checks every possible spread-list element type in `ets` (nil when unknown) against every parameter in `ps`.
xa_gtyp_chk_apply_same_claims(Hn, Ets, Ps, State, Dyn) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Dyn;
        false ->
            xa_gtyp_chk_apply_same_claims(
                Hn,
                Ets,
                al_cdr(Ps),
                State,
                xa_gtyp_chk_apply_each_claim(Hn, Ets, al_car(Ps), State, Dyn)
            )
    end.

%% Checks the possible types `ets` (nil when unknown) of the value builtin `hn` passes to a parameter of type `tk`, as
%% a direct call checks its argument. A parameter making a definite effect claim (`xa-gtyp-eff-claim-p`), or under
%% `--strict-types` carrying a typed `(pid M)` protocol (`xa-gtyp-type-has-typed-pid-p`, including through generic
%% struct/ADT fields) or a `fn` type (`xa-gtyp-type-has-fn-p`), is unified with each of them and raises the direct
%% call's type error on a mismatch, and so is every one of them that owes a negative effect obligation
%% (`xa-gtyp-eff-claim-neg-p`). Any other value is unified with the parameter in turn (`xa-gtyp-apply-soft-loop`),
%% so its open variables, such as the `A` of `(def (id A) ((x A)) -> A x)`, are bound to the types they receive:
%% `(apply id (list r))` then types as `r` does, never as an open variable a later use could claim as `(Router !pure)`.
xa_gtyp_chk_apply_each_claim(Hn, Ets, Tk, State, Dyn) ->
    _Bs = xa_gtyp_chk_apply_sinks(Hn, Ets, Tk, State, Dyn),
    Sp = al_at(State, 10),
    case (al_truthy(xa_gtyp_eff_claim_p([Tk], al_car(Dyn), 0)) orelse
        al_truthy(xa_gtyp_type_has_nt_p(Tk, al_at(State, 3), al_car(Dyn))) orelse
        (al_truthy(Sp) andalso
            (al_truthy(xa_gtyp_type_has_typed_pid_p(Tk, al_car(Dyn))) orelse
                al_truthy(xa_gtyp_type_has_fn_p(Tk, al_car(Dyn)))))) of
        true -> xa_gtyp_chk_apply_hard_loop(Hn, Ets, Tk, State, Dyn);
        false ->
            Neg = xa_gtyp_apply_neg_ets(Ets, al_car(Dyn), true, nil),
            Dyn1 = case (Neg =:= nil orelse Neg =:= []) of
                true -> Dyn;
                false -> xa_gtyp_chk_apply_hard_loop(Hn, Neg, Tk, State, Dyn)
            end,
            Rest = case (Neg =:= nil orelse Neg =:= []) of
                true -> Ets;
                false -> xa_gtyp_apply_neg_ets(Ets, al_car(Dyn), nil, nil)
            end,
            xa_gtyp_apply_soft_loop(Rest, Tk, Dyn1, Dyn1, Sp)
    end.

%% The members of `ets` that owe a negative effect obligation (`want` t) or that owe none (`want` nil), in order.
xa_gtyp_apply_neg_ets(Ets, Subst, Want, Acc) ->
    case (Ets =:= nil orelse Ets =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_gtyp_apply_neg_ets(
                al_cdr(Ets),
                Subst,
                Want,
                case ((not al_truthy(xa_gtyp_eff_claim_neg_p(al_car(Ets), Subst))) =:= (not al_truthy(Want))) of
                    true -> al_cons(al_car(Ets), Acc);
                    false -> Acc
                end
            )
    end.

%% Rejects a value of `ets` that builtin `hn` would pass into a bottom slot of the parameter type `tk`
%% (`xa-gtyp-chk-bot-sinks`); returns nil when none does.
xa_gtyp_chk_apply_sinks(Hn, Ets, Tk, State, Dyn) ->
    case (Ets =:= nil orelse Ets =:= []) of
        true -> nil;
        false ->
            _Bs = xa_gtyp_chk_bot_sinks(Hn, [al_car(Ets)], [Tk], State, Dyn),
            xa_gtyp_chk_apply_sinks(Hn, al_cdr(Ets), Tk, State, Dyn)
    end.

%% Worker of `xa-gtyp-chk-apply-each-claim` for a claiming, newtype, strict typed-pid, or strict function parameter `tk`.
xa_gtyp_chk_apply_hard_loop(Hn, Ets, Tk, State, Dyn) ->
    case (Ets =:= nil orelse Ets =:= []) of
        true -> Dyn;
        false ->
            Ta = al_car(Ets),
            case ((Ta =:= nil orelse Ta =:= []) andalso
                al_truthy(al_at(State, 10)) andalso
                (al_truthy(xa_gtyp_type_has_typed_pid_p(Tk, al_car(Dyn))) orelse
                    al_truthy(xa_gtyp_type_has_fn_p(Tk, al_car(Dyn))) orelse
                    al_truthy(xa_gtyp_type_has_nt_p(Tk, al_at(State, 3), al_car(Dyn))))) of
                true -> error(("Type error in " ++ (al_at(State, 0) ++ (": argument to " ++ (Hn ++ (" expected " ++ (xa_gtyp_fmt_eval(Tk, al_car(Dyn), nil) ++ ", got any")))))));
                false ->
                    xa_gtyp_chk_apply_hard_loop(
                        Hn,
                        al_cdr(Ets),
                        Tk,
                        State,
                        xa_gtyp_chk_arg_pairs(Hn, [Ta], [Tk], State, Dyn)
                    )
            end
    end.

%% Worker of `xa-gtyp-chk-apply-each-claim` for a non-claiming parameter type `tk`: unifies it with each of `ets` in
%% turn. Under `--strict-types`, an unknown (`nil`) or mismatching argument drops bindings made since `dyn0` and binds
%% open variables of `tk` to fresh unforgeable opaque rigid types (`xa-gtyp-absorb-opaque-deep`) so `apply` never erases
%% a generic or heterogeneous argument's protocol to `any`; in gradual mode, open variables absorb gradual `any`.
xa_gtyp_apply_soft_loop(Ets, Tk, Dyn0, Dyn, StrictP) ->
    case (Ets =:= nil orelse Ets =:= []) of
        true -> Dyn;
        false -> case (al_truthy(StrictP) andalso al_null(al_car(Ets))) of
            true -> xa_gtyp_absorb_opaque_deep(Tk, al_cons(al_car(Dyn0), al_cdr(Dyn)));
            false -> Ur = xa_gtyp_compat_one(al_car(Ets), Tk, Dyn),
            case al_truthy(al_car(Ur)) of
                true -> xa_gtyp_apply_soft_loop(al_cdr(Ets), Tk, Dyn0, al_cdr(Ur), StrictP);
                false -> case al_truthy(StrictP) of
                    true -> xa_gtyp_absorb_opaque_deep(Tk, al_cons(al_car(Dyn0), al_cdr(Dyn)));
                    false -> al_cons(xa_gtyp_absorb_unk_deep(Tk, al_car(Dyn0)), al_cdr(Dyn))
                end
            end
        end
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_at(nil, _) -> nil;
al_at({al_vec, L}, I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L);
al_at(L, I) when is_list(L) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L).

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

