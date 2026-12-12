% [Alien pure view (erlang) | 60 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xan_t18_ref_container_app_p/3, xan_t18_expand_container_type/3, xan_t18_type_kind_container_elem/5, xan_t18_ref_container_elem_ref/1, xan_t18_ref_container_kind_p/1, xan_t18_container_widen_compat_p/2, xan_t18_prove_elem_ref/6, xan_t18_assume_elem_ref/4, xan_t18_prove_ref_implies/5, xan_t18_check_container_arg/6, xan_t18_check_container_args/7, xan_t18_check_container_ret/6, xan_t18_eval_cons_brs/4, xan_t18_eval_vec_ctor_ref/5, xan_t18_eval_vec_lit_ref/4, xan_t18_eval_vec_ref_br/5, xan_t18_eval_get_or_ref/4, xan_t18_eval_op/7, xan_t18_rec_follow_refine/3, xan_t18_rec_open_struct_fields/2, xan_t18_rec_open_lit_args/2, xan_t18_rec_ref_clauses/4, xan_t18_link_opt_smake/4, xan_t18_rec_coerce_open/4]).

%% True when `ty` is a top-level refined-element container: (list P), (pvec P), (vec P [N]), (!vec P [N]),
%% (map K P), or (!map K P) where P is a bare refined alias and K mentions no refined alias.
xan_t18_ref_container_app_p(Ty, NormAmap, TpSet) ->
    case (not ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xan_proper_list_p(Ty)) andalso
        is_atom(al_car(Ty)))) of
        true -> nil;
        false ->
            Bs = xan_unbang_type_str(al_car(Ty)),
            N = xan_proper_list_len(al_cdr(Ty)),
            case (((Bs =:= "list") orelse (Bs =:= "pvec")) andalso (N =:= 1)) of
                true -> (not al_null(xan_t12_type_refine_in(al_car(al_cdr(Ty)), NormAmap, TpSet)));
                false -> case ((Bs =:= "vec") andalso ((N =:= 1) orelse (N =:= 2))) of
                    true -> ((not al_null(xan_t12_type_refine_in(al_car(al_cdr(Ty)), NormAmap, TpSet))) andalso
                        ((N =:= 1) orelse
                            (not al_truthy(xan_t12_mentions_refine_loop([al_nth(2, Ty)], NormAmap, TpSet)))));
                    false -> case ((Bs =:= "map") andalso (N =:= 2)) of
                        true -> ((not al_truthy(xan_t12_mentions_refine_loop([al_car(al_cdr(Ty))], NormAmap, TpSet))) andalso
                            (not al_null(xan_t12_type_refine_in(al_nth(2, Ty), NormAmap, TpSet))));
                        false -> nil
                    end
                end
            end
    end.

%% Expand a validated top-level refined-element container type, keeping its refined element as `(__xan_ref ...)`.
xan_t18_expand_container_type(Ty, NormAmap, TpSet) ->
    Bs = xan_unbang_type_str(al_car(Ty)),
    N = xan_proper_list_len(al_cdr(Ty)),
    case ((Bs =:= "map") andalso (N =:= 2)) of
        true -> xan_let_ok(
            (ek(xan_expand_type(al_car(al_cdr(Ty)), NormAmap, TpSet)))(ev(xan_t12_expand_data_arg(al_nth(2, Ty), NormAmap, TpSet))),
            [true | [al_car(Ty), ek, ev]]
        );
        false -> case ((Bs =:= "vec") andalso (N =:= 2)) of
            true -> xan_let_ok(
                (ee(xan_t12_expand_data_arg(al_car(al_cdr(Ty)), NormAmap, TpSet)))(),
                [true | [al_car(Ty), ee, al_nth(2, Ty)]]
            );
            false -> xan_let_ok(
                (ee(xan_t12_expand_data_arg(al_car(al_cdr(Ty)), NormAmap, TpSet)))(),
                [true | [al_car(Ty), ee]]
            )
        end
    end.

%% Convert a container element type to its semantic kind, preserving `(ref ...)` only on top-level containers.
xan_t18_type_kind_container_elem(Elem, Smap, Dmap, TpBind, Intarg) ->
    Ref = case al_truthy(Intarg) of
        true -> nil;
        false -> xan_t12_fty_ref(Elem)
    end,
    case (Ref =:= nil orelse Ref =:= []) of
        true -> xan_type_kind_in(Elem, Smap, Dmap, TpBind, true);
        false ->
            Bk = xan_type_kind_in(al_car(al_cdr(Elem)), Smap, Dmap, TpBind, nil),
            case ((Bk =:= nil orelse Bk =:= []) orelse al_truthy(xan_kind_has_any_p(Bk))) of
                true -> nil;
                false -> xan_t12_ref_k_make(Bk, al_at(Ref, 0), al_at(Ref, 1))
            end
    end.

%% Return the `(ref base-k binder preds...)` element refinement of a non-utd refined-element container kind, or nil.
xan_t18_ref_container_elem_ref(K) ->
    case (not (is_list(K) andalso K =/= [])) of
        true -> nil;
        false -> case ((al_car(K) =:= list) orelse (al_car(K) =:= vec) orelse (al_car(K) =:= pvec)) of
            true -> case al_truthy(xan_t12_ref_k_p(al_cdr(K))) of
                true -> al_cdr(K);
                false -> nil
            end;
            false -> case ((al_car(K) =:= map) andalso al_pairp(al_cdr(K))) of
                true -> case al_truthy(xan_t12_ref_k_p(al_cdr(al_cdr(K)))) of
                    true -> al_cdr(al_cdr(K));
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% True when `k` is a non-utd container kind carrying a refined element predicate.
xan_t18_ref_container_kind_p(K) ->
    (not al_null(xan_t18_ref_container_elem_ref(K))).

%% Sound widening from refined containers to their unrefined base containers, plus empty-pvec and empty-map literals.
xan_t18_container_widen_compat_p(Actual, Expected) ->
    case ((Actual =:= 'empty-pvec') andalso
        ((Expected =:= pvec) orelse
            ((is_list(Expected) andalso Expected =/= []) andalso (al_car(Expected) =:= pvec)))) of
        true -> true;
        false -> case ((Actual =:= 'empty-map') andalso
            ((Expected =:= map) orelse
                ((is_list(Expected) andalso Expected =/= []) andalso (al_car(Expected) =:= map)))) of
            true -> true;
            false -> case (not ((is_list(Actual) andalso Actual =/= []) andalso
                (is_list(Expected) andalso Expected =/= []) andalso
                (al_car(Actual) =:= al_car(Expected)))) of
                true -> nil;
                false -> case ((al_car(Actual) =:= list) orelse (al_car(Actual) =:= vec) orelse (al_car(Actual) =:= pvec)) of
                    true -> case al_truthy(xan_t12_ref_k_p(al_cdr(Actual))) of
                        true ->
                            case (not al_truthy(xan_t12_ref_k_p(al_cdr(Expected)))) of
                                true ->
                                    xan_kind_compat_p(xan_t12_ref_k_base(al_cdr(Actual)), al_cdr(Expected));
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case ((al_car(Actual) =:= map) andalso al_pairp(al_cdr(Actual)) andalso al_pairp(al_cdr(Expected))) of
                        true -> case al_truthy(xan_t12_ref_k_p(al_cdr(al_cdr(Actual)))) of
                            true ->
                                case (not al_truthy(xan_t12_ref_k_p(al_cdr(al_cdr(Expected))))) of
                                    true ->
                                        case al_truthy(xan_kind_compat_p(al_car(al_cdr(Actual)), al_car(al_cdr(Expected)))) of
                                            true ->
                                                case al_truthy(xan_kind_compat_p(al_car(al_cdr(Expected)), al_car(al_cdr(Actual)))) of
                                                    true ->
                                                        xan_kind_compat_p(xan_t12_ref_k_base(al_cdr(al_cdr(Actual))), al_cdr(al_cdr(Expected)));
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
        end
    end.

%% True when a validated value kind `vk` can satisfy refinement base kind `base-k` (including exint -> int with fix61).
% local
xan_t18_elem_base_ok_p(Vk, BaseK) ->
    case (not al_truthy(xan_utd_p(Vk))) of
        true ->
            case xan_kind_compat_p(Vk, BaseK) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((BaseK =:= int) andalso (Vk =:= exint))
            end;
        false -> nil
    end.

%% Prove that validated term `(vid, vk)` satisfies element refinement `ref-k` (base kind, fix61 if i64, and predicates).
xan_t18_prove_elem_ref(RefK, Vid, Vk, St, Genv, Desc) ->
    BaseK = xan_t12_ref_k_base(RefK),
    Ref = xan_t12_ref_k_ref(RefK),
    case al_truthy(xan_utd_p(Vk)) of
        true -> al_cons(nil, ("Unvalidated value cannot satisfy element refinement in " ++ Desc ++ ": got " ++ al_str(Vk)));
        false -> case (not al_truthy(xan_t18_elem_base_ok_p(Vk, BaseK))) of
            true -> al_cons(nil, ("Element type mismatch in " ++ Desc ++ ": expected " ++ al_str(BaseK) ++ ", got " ++ al_str(Vk)));
            false -> xan_let_ok(
                (s1(
                    case (BaseK =:= int) of
                        true -> xan_vc_prove_range(St, Vid, xan_fx_min(), xan_fx_max(), (Desc ++ " i64 fix61"));
                        false -> al_cons(true, St)
                    end
                ))(s2(
                    xan_vc_prove_preds_on_st(
                        al_at(Ref, 1),
                        al_put(#{}, al_at(Ref, 0), al_cons(Vid, BaseK)),
                        xan_st_ev_off(s1),
                        Genv,
                        Desc
                    )
                )),
                al_cons(true, xan_st_ev_restore(s2, s1))
            )
        end
    end.

%% Assume element refinement `ref-k` on term `vid` (fix61 range if i64, plus all predicates); returns `(cons t sts)`.
xan_t18_assume_elem_ref(RefK, Vid, St, Genv) ->
    BaseK = xan_t12_ref_k_base(RefK),
    Ref = xan_t12_ref_k_ref(RefK),
    S1 = case (BaseK =:= int) of
        true -> xan_st_assume_range(St, Vid, xan_fx_min(), xan_fx_max());
        false -> St
    end,
    xan_let_ok(
        (sts(
            xan_vc_assume_preds(
                al_at(Ref, 1),
                al_put(#{}, al_at(Ref, 0), al_cons(Vid, BaseK)),
                [xan_st_ev_off(S1)],
                Genv
            )
        ))(),
        al_cons(true, xan_st_ev_restore_list(sts, S1, nil))
    ).

%% Prove `exp-ref` on term `eid` across every state in `sts`, returning total `(vc-delta . cert-delta)`.
% local
xan_t18_prove_ref_on_sts(ExpRef, Eid, Ek, Sts, Genv, Desc, VcAcc, CertAcc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> [true | al_cons(VcAcc, CertAcc)];
        false ->
            S = al_car(Sts),
            xan_let_ok(
                (s1(xan_t18_prove_elem_ref(ExpRef, Eid, Ek, S, Genv, Desc)))(),
                xan_t18_prove_ref_on_sts(
                    ExpRef,
                    Eid,
                    Ek,
                    al_cdr(Sts),
                    Genv,
                    Desc,
                    al_wrap((VcAcc + al_wrap((al_at(s1, 6) - al_at(S, 6))))),
                    al_wrap((CertAcc + al_wrap((al_at(s1, 7) - al_at(S, 7)))))
                )
            )
    end.

%% Universally prove `forall e. actual-ref(e) => exp-ref(e)` without polluting `st` with the quantified witness.
xan_t18_prove_ref_implies(ActualRef, ExpRef, St, Genv, Desc) ->
    case (ActualRef =:= ExpRef) of
        true -> al_cons(true, St);
        false ->
            Ab = xan_t12_ref_k_base(ActualRef),
            Eb = xan_t12_ref_k_base(ExpRef),
            case (not al_truthy(xan_t18_elem_base_ok_p(Ab, Eb))) of
                true -> al_cons(nil, ("Container element refinement base mismatch in " ++ Desc ++ ": expected " ++ al_str(Eb) ++ ", got " ++ al_str(Ab)));
                false ->
                    Ar = xan_st_alloc_fresh(St, al_vec([var, "__xan_elem", xan_t12_term_kind_view(Ab)])),
                    Eid = al_car(Ar),
                    xan_let_ok(
                        (sts(xan_t18_assume_elem_ref(ActualRef, Eid, al_cdr(Ar), Genv)))(dc(xan_t18_prove_ref_on_sts(ExpRef, Eid, Ab, sts, Genv, Desc, 0, 0))),
                        al_cons(true, xan_st_bump_vc(St, al_car(dc), al_cdr(dc)))
                    )
            end
    end.

%% Infer the validated kind of an element term ID inside a known finite container, failing on any `utd-arg` tag.
% local
xan_t18_known_elem_kind(Eid, FallbackK, St) ->
    case al_truthy(xan_t12_ev_utd_arg_p(Eid, St)) of
        true -> xan_utd_kind(FallbackK);
        false -> Tk = xan_term_kind(Eid, al_at(St, 1)),
        case (Tk =:= nil orelse Tk =:= []) of
            true -> FallbackK;
            false -> Tk
        end
    end.

%% Prove `ref-k` on every term ID in a finite element list from a known container construction.
% local
xan_t18_prove_known_elems(Eids, FallbackK, RefK, St, Genv, Desc) ->
    case (Eids =:= nil orelse Eids =:= []) of
        true -> al_cons(true, St);
        false ->
            Eid = al_car(Eids),
            Ek = xan_t18_known_elem_kind(Eid, FallbackK, St),
            xan_let_ok(
                (s1(xan_t18_prove_elem_ref(RefK, Eid, Ek, St, Genv, Desc)))(),
                xan_t18_prove_known_elems(al_cdr(Eids), FallbackK, RefK, s1, Genv, Desc)
            )
    end.

%% Walk a finite container term DAG in `st` and prove `ref-k` on every element; fails closed on opaque terms.
% local
xan_t18_walk_known_container(Vid, Ak, ExpK, RefK, St, Genv, Desc, Fuel) ->
    case ((Fuel =< 0) orelse (not maps:is_key(Vid, al_at(St, 1)))) of
        true -> al_cons(nil, ("Cannot discharge element refinement in " ++ Desc ++ ": container has unrefined type " ++ al_str(Ak)));
        false ->
            D = maps:get(Vid, al_at(St, 1), nil),
            Tag = al_at(D, 0),
            Op = case (Tag =:= app) of
                true -> al_at(D, 1);
                false -> nil
            end,
            Cargs = case (Tag =:= app) of
                true -> al_at(D, 2);
                false -> nil
            end,
            BaseK = xan_t12_ref_k_base(RefK),
            Nf = al_wrap((Fuel - 1)),
            case (not (Tag =:= app)) of
                true -> al_cons(nil, ("Cannot discharge element refinement in " ++ Desc ++ ": unknown container of unrefined type " ++ al_str(Ak)));
                false -> case ((al_car(ExpK) =:= list) andalso
                    (is_list(Op) andalso Op =/= []) andalso
                    (al_car(Op) =:= lit) andalso
                    (al_cdr(Op) =:= nil)) of
                    true -> al_cons(true, St);
                    false -> case ((al_car(ExpK) =:= list) andalso (Op =:= cons) andalso (xan_proper_list_len(Cargs) =:= 2)) of
                        true -> Hid = al_nth(0, Cargs),
                        Tid = al_nth(1, Cargs),
                        Hk = xan_t18_known_elem_kind(Hid, BaseK, St),
                        xan_let_ok(
                            (s1(xan_t18_prove_elem_ref(RefK, Hid, Hk, St, Genv, Desc)))(),
                            xan_t18_walk_known_container(Tid, Ak, ExpK, RefK, s1, Genv, Desc, Nf)
                        );
                        false -> case ((al_car(ExpK) =:= list) andalso (Op =:= cdr) andalso (xan_proper_list_len(Cargs) =:= 1)) of
                            true -> xan_t18_walk_known_container(al_car(Cargs), Ak, ExpK, RefK, St, Genv, Desc, Nf);
                            false -> case ((al_car(ExpK) =:= vec) andalso ((Op =:= vec) orelse (Op =:= tuple))) of
                                true -> xan_t18_prove_known_elems(Cargs, BaseK, RefK, St, Genv, Desc);
                                false -> case ((al_car(ExpK) =:= vec) andalso (Op =:= 'vec-make') andalso (xan_proper_list_len(Cargs) =:= 2)) of
                                    true -> xan_t18_prove_known_elems([al_nth(1, Cargs)], BaseK, RefK, St, Genv, Desc);
                                    false -> case ((al_car(ExpK) =:= vec) andalso (Op =:= 'vec-set') andalso (xan_proper_list_len(Cargs) =:= 3)) of
                                        true -> xan_let_ok(
                                            (s1(xan_t18_walk_known_container(al_nth(0, Cargs), Ak, ExpK, RefK, St, Genv, Desc, Nf)))(),
                                            xan_t18_prove_known_elems([al_nth(2, Cargs)], BaseK, RefK, s1, Genv, Desc)
                                        );
                                        false -> case ((al_car(ExpK) =:= pvec) andalso (Op =:= 'pvec-empty')) of
                                            true -> al_cons(true, St);
                                            false -> case ((al_car(ExpK) =:= pvec) andalso
                                                (Op =:= 'pvec-push') andalso
                                                (xan_proper_list_len(Cargs) =:= 2)) of
                                                true -> xan_let_ok(
                                                    (s1(xan_t18_walk_known_container(al_nth(0, Cargs), Ak, ExpK, RefK, St, Genv, Desc, Nf)))(),
                                                    xan_t18_prove_known_elems([al_nth(1, Cargs)], BaseK, RefK, s1, Genv, Desc)
                                                );
                                                false -> case ((al_car(ExpK) =:= pvec) andalso (Op =:= 'pvec-set') andalso (xan_proper_list_len(Cargs) =:= 3)) of
                                                    true -> xan_let_ok(
                                                        (s1(xan_t18_walk_known_container(al_nth(0, Cargs), Ak, ExpK, RefK, St, Genv, Desc, Nf)))(),
                                                        xan_t18_prove_known_elems([al_nth(2, Cargs)], BaseK, RefK, s1, Genv, Desc)
                                                    );
                                                    false -> case ((al_car(ExpK) =:= map) andalso (Op =:= 'map-empty')) of
                                                        true -> al_cons(true, St);
                                                        false -> case ((al_car(ExpK) =:= map) andalso (Op =:= 'map-put') andalso (xan_proper_list_len(Cargs) =:= 3)) of
                                                            true -> Kk = al_car(al_cdr(ExpK)),
                                                            AkK = xan_t18_known_elem_kind(al_nth(1, Cargs), al_car(al_cdr(ExpK)), St),
                                                            case (not al_truthy(xan_kind_compat_p(AkK, Kk))) of
                                                                true -> al_cons(nil, ("Map key type mismatch in " ++ Desc ++ ": expected " ++ al_str(Kk) ++ ", got " ++ al_str(AkK)));
                                                                false ->
                                                                    xan_let_ok(
                                                                        (s1(xan_t18_walk_known_container(al_nth(0, Cargs), Ak, ExpK, RefK, St, Genv, Desc, Nf)))(),
                                                                        xan_t18_prove_known_elems([al_nth(2, Cargs)], BaseK, RefK, s1, Genv, Desc)
                                                                    )
                                                            end;
                                                            false -> case ((al_car(ExpK) =:= map) andalso (Op =:= 'map-del') andalso (xan_proper_list_len(Cargs) =:= 2)) of
                                                                true -> xan_t18_walk_known_container(al_nth(0, Cargs), Ak, ExpK, RefK, St, Genv, Desc, Nf);
                                                                false -> al_cons(nil, ("Cannot discharge element refinement in " ++ Desc ++ ": container has unrefined type " ++ al_str(Ak)))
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

%% True when non-utd `ak` has the same outer container shape (and map key kind) as refined container `exp-k`.
% local
xan_t18_same_outer_container_p(Ak, ExpK) ->
    case (al_car(ExpK) =:= list) of
        true -> xan_list_kind_p(Ak);
        false -> case (al_car(ExpK) =:= vec) of
            true -> case xan_vec_kind_p(Ak) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xan_tuple_kind_p(Ak)
            end;
            false -> case (al_car(ExpK) =:= pvec) of
                true -> ((Ak =:= pvec) orelse
                    (Ak =:= 'empty-pvec') orelse
                    ((is_list(Ak) andalso Ak =/= []) andalso (al_car(Ak) =:= pvec)));
                false -> case (al_car(ExpK) =:= map) of
                    true -> case (Ak =:= 'empty-map') of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (is_list(Ak) andalso Ak =/= []) of
                                true ->
                                    case (al_car(Ak) =:= map) of
                                        true ->
                                            case al_pairp(al_cdr(Ak)) of
                                                true ->
                                                    case al_truthy(xan_kind_compat_p(al_car(al_cdr(Ak)), al_car(al_cdr(ExpK)))) of
                                                        true ->
                                                            xan_kind_compat_p(al_car(al_cdr(ExpK)), al_car(al_cdr(Ak)));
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
            end
        end
    end.

%% Discharge a refined-element container obligation at a call site or return; returns `(cons t (cons st1 kind))`.
xan_t18_check_container_arg(Aid, Ak, Pk, St, Genv, Desc) ->
    ExpRef = xan_t18_ref_container_elem_ref(Pk),
    case (ExpRef =:= nil orelse ExpRef =:= []) of
        true -> [true | al_cons(St, Ak)];
        false -> case al_truthy(xan_utd_p(Ak)) of
            true -> al_cons(nil, ("Unvalidated container cannot satisfy refined container " ++ al_str(Pk) ++ " in " ++ Desc));
            false -> case (Ak =:= Pk) of
                true -> [true | al_cons(St, Pk)];
                false -> case ((al_car(Pk) =:= list) andalso ((Ak =:= 'empty-list') orelse (Ak =:= null))) of
                    true -> [true | al_cons(St, Pk)];
                    false -> case ((al_car(Pk) =:= pvec) andalso (Ak =:= 'empty-pvec')) of
                        true -> [true | al_cons(St, Pk)];
                        false -> case ((al_car(Pk) =:= map) andalso (Ak =:= 'empty-map')) of
                            true -> [true | al_cons(St, Pk)];
                            false -> case (not al_truthy(xan_t18_same_outer_container_p(Ak, Pk))) of
                                true -> al_cons(nil, ("Type mismatch in " ++ Desc ++ ": expected " ++ al_str(Pk) ++ ", got " ++ al_str(Ak)));
                                false -> case al_truthy(xan_t18_ref_container_kind_p(Ak)) of
                                    true -> xan_let_ok(
                                        (s1(xan_t18_prove_ref_implies(xan_t18_ref_container_elem_ref(Ak), ExpRef, St, Genv, Desc)))(),
                                        [true | al_cons(s1, Pk)]
                                    );
                                    false -> xan_let_ok(
                                        (s1(xan_t18_walk_known_container(Aid, Ak, Pk, ExpRef, St, Genv, Desc, 64)))(),
                                        [true | al_cons(s1, Pk)]
                                    )
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Discharge refined-element container arguments across a call site, returning `(cons t (cons st1 upgraded-aks))`.
xan_t18_check_container_args(Aids, Aks, Pkinds, St, Genv, Fname, Acc) ->
    case ((Aids =:= nil orelse Aids =:= []) orelse
        (Aks =:= nil orelse Aks =:= []) orelse
        (Pkinds =:= nil orelse Pkinds =:= [])) of
        true -> [true | al_cons(St, xan_append_fast(lists:reverse(Acc), Aks))];
        false -> xan_let_ok(
            (r(
                xan_t18_check_container_arg(
                    al_car(Aids),
                    al_car(Aks),
                    al_car(Pkinds),
                    St,
                    Genv,
                    ("call to " ++ al_str(Fname))
                )
            ))(),
            xan_t18_check_container_args(
                al_cdr(Aids),
                al_cdr(Aks),
                al_cdr(Pkinds),
                al_car(r),
                Genv,
                Fname,
                al_cons(al_cdr(r), Acc)
            )
        )
    end.

%% Discharge a refined-element container return value before `xan-vc-check-ret-value`; returns `(cons t (cons st1 rk1))`.
xan_t18_check_container_ret(Rid, Rk, RetK, St, Genv, Nm) ->
    EffRet = xan_unwrap_single_val(RetK),
    EffRk = xan_unwrap_single_val(Rk),
    case (not al_truthy(xan_t18_ref_container_kind_p(EffRet))) of
        true -> [true | al_cons(St, Rk)];
        false -> xan_t18_check_container_arg(Rid, EffRk, EffRet, St, Genv, ("return of " ++ Nm))
    end.

%% Record an `utd-arg` fact when an unvalidated element is stored into a container so DAG walking never launders it.
% local
xan_t18_mark_utd_elem(St, Eid, Ek) ->
    case al_truthy(xan_utd_p(Ek)) of
        true -> xan_st_add_ev_fact(St, 'utd-arg', [Eid]);
        false -> St
    end.

%% Helper building a cons term with exact `vlen(cons) = vlen(tl) + 1`.
% local
xan_t18_mk_cons_br(Hid, Tid, Lk, St) ->
    Ar = xan_st_app(St, "cons", cons, [Hid, Tid], Lk),
    Cid = al_car(Ar),
    L1 = xan_st_vlen(al_cdr(Ar), Tid),
    L2 = xan_st_vlen(al_cdr(L1), Cid),
    S3 = xan_st_add_eq_int(
        al_cdr(L2),
        xan_lin_sub(xan_lin_var(al_car(L2)), xan_lin_add(xan_lin_var(al_car(L1)), xan_lin_const(1)))
    ),
    al_vec([Cid, Lk, S3]).

%% Evaluate `cons` branches when either `exp-k` or a tail has a refined list kind.
xan_t18_eval_cons_brs(Brs, ExpK, Genv, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            Hid = al_nth(0, al_at(B, 0)),
            Tid = al_nth(1, al_at(B, 0)),
            Hk = al_nth(0, al_at(B, 1)),
            Tk = al_nth(1, al_at(B, 1)),
            St = al_at(B, 2),
            ExpRef = case ((is_list(ExpK) andalso ExpK =/= []) andalso (al_car(ExpK) =:= list)) of
                true -> xan_t18_ref_container_elem_ref(ExpK);
                false -> nil
            end,
            TlRef = case ((is_list(Tk) andalso Tk =/= []) andalso (al_car(Tk) =:= list)) of
                true -> xan_t18_ref_container_elem_ref(Tk);
                false -> nil
            end,
            case (not (ExpRef =:= nil orelse ExpRef =:= [])) of
                true -> xan_let_ok(
                    (tr(xan_t18_check_container_arg(Tid, Tk, ExpK, St, Genv, "cons tail")))(s2(xan_t18_prove_elem_ref(ExpRef, Hid, Hk, al_car(tr), Genv, "cons element"))),
                    xan_t18_eval_cons_brs(al_cdr(Brs), ExpK, Genv, al_cons(xan_t18_mk_cons_br(Hid, Tid, ExpK, s2), Acc))
                );
                false -> case (not (TlRef =:= nil orelse TlRef =:= [])) of
                    true -> BaseK = xan_t12_ref_k_base(TlRef),
                    WidenExp = ((is_list(ExpK) andalso ExpK =/= []) andalso
                        (al_car(ExpK) =:= list) andalso
                        (ExpRef =:= nil orelse ExpRef =:= [])),
                    case al_truthy(WidenExp) of
                        true ->
                            case (not al_truthy(xan_kind_compat_p(xan_strip_utd(Hk), al_cdr(ExpK)))) of
                                true -> al_cons(nil, ("cons element type mismatch: expected " ++ al_str(al_cdr(ExpK)) ++ ", got " ++ al_str(Hk)));
                                false ->
                                    S0 = xan_t18_mark_utd_elem(St, Hid, Hk),
                                    xan_t18_eval_cons_brs(al_cdr(Brs), ExpK, Genv, al_cons(xan_t18_mk_cons_br(Hid, Tid, ExpK, S0), Acc))
                            end;
                        false ->
                            Pr = xan_t18_prove_elem_ref(TlRef, Hid, Hk, St, Genv, "cons element"),
                            case al_truthy(al_car(Pr)) of
                                true -> xan_t18_eval_cons_brs(
                                    al_cdr(Brs),
                                    ExpK,
                                    Genv,
                                    al_cons(xan_t18_mk_cons_br(Hid, Tid, Tk, al_cdr(Pr)), Acc)
                                );
                                false -> case (not al_truthy(xan_kind_compat_p(xan_strip_utd(Hk), BaseK))) of
                                    true -> al_cons(nil, ("cons element type mismatch: expected " ++ al_str(BaseK) ++ ", got " ++ al_str(Hk)));
                                    false -> S0_1 = xan_t18_mark_utd_elem(St, Hid, Hk),
                                    xan_t18_eval_cons_brs(
                                        al_cdr(Brs),
                                        ExpK,
                                        Genv,
                                        al_cons(xan_t18_mk_cons_br(Hid, Tid, al_cons(list, BaseK), S0_1), Acc)
                                    )
                                end
                            end
                    end;
                    false -> xan_let_ok(
                        (one(xan_vc_eval_cons_brs([B], ExpK, nil)))(),
                        begin
                            Ob = al_car(one),
                            xan_t18_eval_cons_brs(
                                al_cdr(Brs),
                                ExpK,
                                Genv,
                                al_cons(al_vec([al_at(Ob, 0), al_at(Ob, 1), xan_t18_mark_utd_elem(al_at(Ob, 2), Hid, Hk)]), Acc)
                            )
                        end
                    )
                end
            end
    end.

%% Prove `ref-k` on every element of a `(vec e1 ... eN)` call into expected refined `(vec . ref-k)`.
% local
xan_t18_prove_vec_elems(Aids, Aks, RefK, St, Genv) ->
    case (Aids =:= nil orelse Aids =:= []) of
        true -> al_cons(true, St);
        false ->
            xan_let_ok(
                (s1(xan_t18_prove_elem_ref(RefK, al_car(Aids), al_car(Aks), St, Genv, "vec element")))(),
                xan_t18_prove_vec_elems(al_cdr(Aids), al_cdr(Aks), RefK, s1, Genv)
            )
    end.

%% Build `(vec e1 ... eN)` branches when `target-k` is a refined `(vec . ref-k)`.
% local
xan_t18_eval_vec_ctor_ref_brs(Brs, TargetK, RefK, Genv, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            Aids = al_at(B, 0),
            Aks = al_at(B, 1),
            St = al_at(B, 2),
            N = xan_proper_list_len(Aids),
            xan_let_ok(
                (s1(xan_t18_prove_vec_elems(Aids, Aks, RefK, St, Genv)))(),
                begin
                    Ar = xan_st_app(s1, "vec", vec, Aids, TargetK),
                    xan_t18_eval_vec_ctor_ref_brs(
                        al_cdr(Brs),
                        TargetK,
                        RefK,
                        Genv,
                        al_cons(al_vec([al_car(Ar), TargetK, xan_st_assume_vlen(al_cdr(Ar), al_car(Ar), N)]), Acc)
                    )
                end
            )
    end.

%% Evaluate `(vec e1 ... eN)` against expected refined `(vec . ref-k)`.
xan_t18_eval_vec_ctor_ref(Args, Env, St, Genv, TargetK) ->
    RefK = al_cdr(TargetK),
    BaseK = xan_t12_ref_k_base(RefK),
    Alen = xan_proper_list_len(Args),
    xan_let_ok(
        (ar(xan_vc_eval_args_typed(Args, xan_repeat_kind(Alen, BaseK, nil), Env, St, Genv)))(),
        xan_t18_eval_vec_ctor_ref_brs(ar, TargetK, RefK, Genv, nil)
    ).

%% Evaluate quoted elements of `#(e1 ...)` against expected refined `(vec . ref-k)`.
% local
xan_t18_eval_vec_lit_ref_loop(Els, BaseK, RefK, St, Genv, Acc) ->
    case (Els =:= nil orelse Els =:= []) of
        true -> [true | al_cons(lists:reverse(Acc), St)];
        false ->
            xan_let_ok(
                (r(xan_vc_eval_vec_lit_datum(al_car(Els), BaseK, St)))(s2(xan_t18_prove_elem_ref(RefK, al_car(r), BaseK, al_cdr(r), Genv, "vector literal element"))),
                xan_t18_eval_vec_lit_ref_loop(al_cdr(Els), BaseK, RefK, s2, Genv, al_cons(al_car(r), Acc))
            )
    end.

%% Evaluate `#(e1 ...)` literal when expected kind is refined `(vec . ref-k)`.
xan_t18_eval_vec_lit_ref(St, Els, TargetK, Genv) ->
    RefK = al_cdr(TargetK),
    BaseK = xan_t12_ref_k_base(RefK),
    N = xan_proper_list_len(Els),
    xan_let_ok(
        (er(xan_t18_eval_vec_lit_ref_loop(Els, BaseK, RefK, St, Genv, nil)))(),
        begin
            Ar = xan_st_app(al_cdr(er), "vec", vec, al_car(er), TargetK),
            [true | [al_vec([al_car(Ar), TargetK, xan_st_assume_vlen(al_cdr(Ar), al_car(Ar), N)])]]
        end
    ).

%% Evaluate `(vec-make n init)` with cap `[0, 33554432]` and element refinement proof when expected.
% local
xan_t18_eval_vec_make_brs(Brs, ExpK, Genv, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            Nid = al_nth(0, al_at(B, 0)),
            Vid = al_nth(1, al_at(B, 0)),
            Nk = al_nth(0, al_at(B, 1)),
            Vk = al_nth(1, al_at(B, 1)),
            St = al_at(B, 2),
            ExpRef = case ((is_list(ExpK) andalso ExpK =/= []) andalso (al_car(ExpK) =:= vec)) of
                true -> xan_t18_ref_container_elem_ref(ExpK);
                false -> nil
            end,
            case (not (Nk =:= int)) of
                true -> al_cons(nil, ("vec-make size must be i64, got " ++ al_str(Nk)));
                false ->
                    xan_let_ok(
                        (s1(xan_vc_prove_range(St, Nid, 0, 33554432, "vec-make length cap")))(),
                        case (not (ExpRef =:= nil orelse ExpRef =:= [])) of
                            true ->
                                xan_let_ok(
                                    (s2(xan_t18_prove_elem_ref(ExpRef, Vid, Vk, s1, Genv, "vec-make element")))(),
                                    begin
                                        Ar = xan_st_app(s2, "vec-make", 'vec-make', [Nid, Vid], ExpK),
                                        Lr = xan_st_vlen(al_cdr(Ar), al_car(Ar)),
                                        S3 = xan_st_add_eq_int(al_cdr(Lr), xan_lin_sub(xan_lin_var(al_car(Lr)), xan_lin_var(Nid))),
                                        xan_t18_eval_vec_make_brs(al_cdr(Brs), ExpK, Genv, al_cons(al_vec([al_car(Ar), ExpK, S3]), Acc))
                                    end
                                );
                            false ->
                                Ek = case ((is_list(ExpK) andalso ExpK =/= []) andalso (al_car(ExpK) =:= vec)) of
                                    true -> al_cdr(ExpK);
                                    false -> xan_strip_utd(Vk)
                                end,
                                Rk = al_cons(vec, Ek),
                                S2 = xan_t18_mark_utd_elem(s1, Vid, Vk),
                                Ar_1 = xan_st_app(S2, "vec-make", 'vec-make', [Nid, Vid], Rk),
                                Lr_1 = xan_st_vlen(al_cdr(Ar_1), al_car(Ar_1)),
                                S3_1 = xan_st_add_eq_int(al_cdr(Lr_1), xan_lin_sub(xan_lin_var(al_car(Lr_1)), xan_lin_var(Nid))),
                                xan_t18_eval_vec_make_brs(al_cdr(Brs), ExpK, Genv, al_cons(al_vec([al_car(Ar_1), Rk, S3_1]), Acc))
                        end
                    )
            end
    end.

%% Evaluate `(vec-ref v i)` / `(at v i)` on refined `(vec . ref-k)`, yielding validated `base-k` with `ref-k` assumed.
xan_t18_eval_vec_ref_br(VId, IId, RefK, St, Genv) ->
    BaseK = xan_t12_ref_k_base(RefK),
    Lr = xan_st_vlen(St, VId),
    Lid = al_car(Lr),
    S1 = al_cdr(Lr),
    xan_let_ok(
        (r2(xan_vc_prove_le(S1, xan_lin_var_c(IId, -1), "vec-ref index >= 0")))(r3(xan_vc_prove_le(r2, xan_lin_lt(IId, Lid), "vec-ref index < len"))),
        begin
            Ar = xan_st_app(r3, "vref:vec", al_cons(vref, vec), [VId, IId], BaseK),
            xan_let_ok(
                (sts(xan_t18_assume_elem_ref(RefK, al_car(Ar), al_cdr(Ar), Genv)))(),
                al_cons(true, xan_vc_sts_to_brs(sts, al_car(Ar), BaseK, nil))
            )
        end
    ).

%% Evaluate `(vec-ref v i)` / `(at v i)` over argument branches, supporting refined `(vec . ref-k)` and plain vec/tuple.
% local
xan_t18_eval_vec_ref_brs(Op, Brs, Genv, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            Ids = al_at(B, 0),
            Ks = al_at(B, 1),
            St = al_at(B, 2),
            case (not (xan_proper_list_len(Ids) =:= 2)) of
                true -> al_cons(nil, (al_str(Op) ++ " requires 2 args"));
                false ->
                    K0 = al_nth(0, Ks),
                    K1 = al_nth(1, Ks),
                    RefK = case ((is_list(K0) andalso K0 =/= []) andalso (al_car(K0) =:= vec)) of
                        true -> xan_t18_ref_container_elem_ref(K0);
                        false -> nil
                    end,
                    case (not (RefK =:= nil orelse RefK =:= [])) of
                        true -> case (not (K1 =:= int)) of
                            true -> al_cons(nil, (al_str(Op) ++ " requires int index, got " ++ al_str(K1)));
                            false ->
                                xan_let_ok(
                                    (rbs(xan_t18_eval_vec_ref_br(al_nth(0, Ids), al_nth(1, Ids), RefK, St, Genv)))(),
                                    xan_t18_eval_vec_ref_brs(Op, al_cdr(Brs), Genv, xan_rev_append(rbs, Acc))
                                )
                        end;
                        false -> xan_let_ok(
                            (br(xan_vc_vec_op_ref_br('vec-ref', Ids, Ks, St, 2)))(),
                            xan_t18_eval_vec_ref_brs(Op, al_cdr(Brs), Genv, al_cons(br, Acc))
                        )
                    end
            end
    end.

%% Evaluate `(vec-set v i val)` / `(put v i val)` on a vector, proving index bounds and element refinement.
% local
xan_t18_eval_vec_set_one(VId, IId, XId, Vk, Ik, Xk, St, Genv, Op) ->
    case (not ((is_list(Vk) andalso Vk =/= []) andalso (al_car(Vk) =:= vec))) of
        true -> al_cons(nil, (al_str(Op) ++ " requires parameterized (vec T), got " ++ al_str(Vk)));
        false -> case (not (Ik =:= int)) of
            true -> al_cons(nil, (al_str(Op) ++ " requires i64 index, got " ++ al_str(Ik)));
            false -> Ek = al_cdr(Vk),
            RefK = xan_t18_ref_container_elem_ref(Vk),
            Lr = xan_st_vlen(St, VId),
            Lid = al_car(Lr),
            S1 = al_cdr(Lr),
            xan_let_ok(
                (r1(xan_vc_prove_le(S1, xan_lin_var_c(IId, -1), (al_str(Op) ++ " index >= 0"))))(r2(xan_vc_prove_le(r1, xan_lin_lt(IId, Lid), (al_str(Op) ++ " index < len")))),
                case (not (RefK =:= nil orelse RefK =:= [])) of
                    true -> xan_let_ok(
                        (r3(xan_t18_prove_elem_ref(RefK, XId, Xk, r2, Genv, (al_str(Op) ++ " element"))))(),
                        begin
                            Ar = xan_st_app(r3, "vec-set", 'vec-set', [VId, IId, XId], Vk),
                            Nid = al_car(Ar),
                            Nlr = xan_st_vlen(al_cdr(Ar), Nid),
                            S4 = xan_st_add_eq_int(al_cdr(Nlr), xan_lin_sub(xan_lin_var(al_car(Nlr)), xan_lin_var(Lid))),
                            Vr = xan_st_app(S4, "vref:vec", al_cons(vref, vec), [Nid, IId], xan_t12_ref_k_base(RefK)),
                            S5 = xan_st_add_teq(al_cdr(Vr), al_car(Vr), XId),
                            al_cons(true, al_vec([Nid, Vk, S5]))
                        end
                    );
                    false -> case (not al_truthy(xan_kind_guard_compat_p(Xk, Ek, true))) of
                        true -> al_cons(nil, (al_str(Op) ++ " element type mismatch: expected " ++ al_str(Ek) ++ ", got " ++ al_str(Xk)));
                        false -> xan_let_ok(
                            (r3(
                                case ((Xk =:= int) andalso ((Ek =:= int) orelse al_truthy(xan_kind_opt_or_union_has_int_p(Ek)))) of
                                    true -> xan_vc_prove_range(r2, XId, xan_fx_min(), xan_fx_max(), (al_str(Op) ++ " i64 fix61"));
                                    false -> al_cons(true, r2)
                                end
                            ))(),
                            begin
                                R3b = xan_t18_mark_utd_elem(r3, XId, Xk),
                                Ar_1 = xan_st_app(R3b, "vec-set", 'vec-set', [VId, IId, XId], Vk),
                                Nid_1 = al_car(Ar_1),
                                Nlr_1 = xan_st_vlen(al_cdr(Ar_1), Nid_1),
                                S4_1 = xan_st_add_eq_int(al_cdr(Nlr_1), xan_lin_sub(xan_lin_var(al_car(Nlr_1)), xan_lin_var(Lid))),
                                al_cons(true, al_vec([Nid_1, Vk, S4_1]))
                            end
                        )
                    end
                end
            )
        end
    end.

%% Evaluate `vec-set` across all argument branches.
% local
xan_t18_eval_vec_set_brs(Brs, Genv, Op, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            Ids = al_at(B, 0),
            Ks = al_at(B, 1),
            St = al_at(B, 2),
            case (not (xan_proper_list_len(Ids) =:= 3)) of
                true -> al_cons(nil, (al_str(Op) ++ " requires 3 args"));
                false ->
                    xan_let_ok(
                        (br(
                            xan_t18_eval_vec_set_one(
                                al_nth(0, Ids),
                                al_nth(1, Ids),
                                al_nth(2, Ids),
                                al_nth(0, Ks),
                                al_nth(1, Ks),
                                al_nth(2, Ks),
                                St,
                                Genv,
                                Op
                            )
                        ))(),
                        xan_t18_eval_vec_set_brs(al_cdr(Brs), Genv, Op, al_cons(br, Acc))
                    )
            end
    end.

%% Evaluate `car`, `cdr`, or `nth` on refined-element lists (failing closed on unrefined lists or unproven bounds).
% local
xan_t18_eval_list_op_brs(Op, Brs, Genv, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            Ids = al_at(B, 0),
            Ks = al_at(B, 1),
            St = al_at(B, 2),
            case ((Op =:= car) orelse (Op =:= cdr)) of
                true -> XsId = al_nth(0, Ids),
                Lk = al_nth(0, Ks),
                RefK = case ((is_list(Lk) andalso Lk =/= []) andalso (al_car(Lk) =:= list)) of
                    true -> xan_t18_ref_container_elem_ref(Lk);
                    false -> nil
                end,
                case (RefK =:= nil orelse RefK =:= []) of
                    true -> al_cons(nil, ("Unsupported or unmodeled op in verified contract/body: (" ++ al_str(Op) ++ " ...)"));
                    false ->
                        Lr = xan_st_vlen(St, XsId),
                        Lid = al_car(Lr),
                        S1 = al_cdr(Lr),
                        xan_let_ok(
                            (s2(
                                xan_vc_prove_le(
                                    S1,
                                    xan_lin_add(xan_lin_var_c(Lid, -1), xan_lin_const(1)),
                                    (al_str(Op) ++ " requires non-empty list")
                                )
                            ))(),
                            begin
                                D = case maps:is_key(XsId, al_at(s2, 1)) of
                                    true -> maps:get(XsId, al_at(s2, 1), nil);
                                    false -> nil
                                end,
                                case (Op =:= car) of
                                    true ->
                                        BaseK = xan_t12_ref_k_base(RefK),
                                        Hr = case ((not (D =:= nil orelse D =:= [])) andalso (al_at(D, 0) =:= app) andalso (al_at(D, 1) =:= cons)) of
                                            true -> al_cons(al_nth(0, al_at(D, 2)), s2);
                                            false -> xan_st_app(s2, "car", car, [XsId], BaseK)
                                        end,
                                        xan_let_ok(
                                            (sts(xan_t18_assume_elem_ref(RefK, al_car(Hr), al_cdr(Hr), Genv)))(),
                                            xan_t18_eval_list_op_brs(
                                                Op,
                                                al_cdr(Brs),
                                                Genv,
                                                xan_rev_append(xan_vc_sts_to_brs(sts, al_car(Hr), BaseK, nil), Acc)
                                            )
                                        );
                                    false ->
                                        Tr = case ((not (D =:= nil orelse D =:= [])) andalso (al_at(D, 0) =:= app) andalso (al_at(D, 1) =:= cons)) of
                                            true -> al_cons(al_nth(1, al_at(D, 2)), s2);
                                            false -> xan_st_app(s2, "cdr", cdr, [XsId], Lk)
                                        end,
                                        Tid = al_car(Tr),
                                        Nlr = xan_st_vlen(al_cdr(Tr), Tid),
                                        S3 = xan_st_add_eq_int(
                                            al_cdr(Nlr),
                                            xan_lin_sub(xan_lin_var(al_car(Nlr)), xan_lin_add(xan_lin_var(Lid), xan_lin_const(-1)))
                                        ),
                                        xan_t18_eval_list_op_brs(Op, al_cdr(Brs), Genv, al_cons(al_vec([Tid, Lk, S3]), Acc))
                                end
                            end
                        )
                end;
                false -> IId = al_nth(0, Ids),
                XsId_1 = al_nth(1, Ids),
                Ik = al_nth(0, Ks),
                Lk_1 = al_nth(1, Ks),
                RefK_1 = case ((is_list(Lk_1) andalso Lk_1 =/= []) andalso (al_car(Lk_1) =:= list)) of
                    true -> xan_t18_ref_container_elem_ref(Lk_1);
                    false -> nil
                end,
                case (RefK_1 =:= nil orelse RefK_1 =:= []) of
                    true -> al_cons(nil, "Unsupported or unmodeled op in verified contract/body: (nth ...)");
                    false -> case (not (Ik =:= int)) of
                        true -> al_cons(nil, ("nth requires i64 index, got " ++ al_str(Ik)));
                        false -> BaseK_1 = xan_t12_ref_k_base(RefK_1),
                        Lr_1 = xan_st_vlen(St, XsId_1),
                        Lid_1 = al_car(Lr_1),
                        S1_1 = al_cdr(Lr_1),
                        xan_let_ok(
                            (r1(xan_vc_prove_le(S1_1, xan_lin_var_c(IId, -1), "nth index >= 0")))(r2(xan_vc_prove_le(r1, xan_lin_lt(IId, Lid_1), "nth index < len"))),
                            begin
                                Ar = xan_st_app(r2, "nth", nth, [IId, XsId_1], BaseK_1),
                                xan_let_ok(
                                    (sts(xan_t18_assume_elem_ref(RefK_1, al_car(Ar), al_cdr(Ar), Genv)))(),
                                    xan_t18_eval_list_op_brs(
                                        Op,
                                        al_cdr(Brs),
                                        Genv,
                                        xan_rev_append(xan_vc_sts_to_brs(sts, al_car(Ar), BaseK_1, nil), Acc)
                                    )
                                )
                            end
                        )
                    end
                end
            end
    end.

%% Evaluate `pvec-len`, `pvec-ref`, `pvec-set`, `pvec-push` over argument branches.
% local
xan_t18_eval_pvec_op_brs(Op, Brs, ExpK, Genv, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            Ids = al_at(B, 0),
            Ks = al_at(B, 1),
            St = al_at(B, 2),
            case (Op =:= 'pvec-len') of
                true -> Pk = al_nth(0, Ks),
                case (not ((Pk =:= pvec) orelse
                    (Pk =:= 'empty-pvec') orelse
                    ((is_list(Pk) andalso Pk =/= []) andalso (al_car(Pk) =:= pvec)))) of
                    true -> al_cons(nil, ("pvec-len requires pvec, got " ++ al_str(Pk)));
                    false ->
                        Lr = xan_st_vlen(St, al_nth(0, Ids)),
                        xan_t18_eval_pvec_op_brs(
                            Op,
                            al_cdr(Brs),
                            ExpK,
                            Genv,
                            al_cons(al_vec([al_car(Lr), int, al_cdr(Lr)]), Acc)
                        )
                end;
                false -> case (Op =:= 'pvec-ref') of
                    true -> PvId = al_nth(0, Ids),
                    IId = al_nth(1, Ids),
                    Pk_1 = al_nth(0, Ks),
                    Ik = al_nth(1, Ks),
                    RefK = case ((is_list(Pk_1) andalso Pk_1 =/= []) andalso (al_car(Pk_1) =:= pvec)) of
                        true -> xan_t18_ref_container_elem_ref(Pk_1);
                        false -> nil
                    end,
                    case (not ((is_list(Pk_1) andalso Pk_1 =/= []) andalso (al_car(Pk_1) =:= pvec) andalso (Ik =:= int))) of
                        true -> al_cons(nil, ("pvec-ref requires (pvec T) and i64 index, got " ++ al_str(Pk_1) ++ " and " ++ al_str(Ik)));
                        false -> Lr_1 = xan_st_vlen(St, PvId),
                        Lid = al_car(Lr_1),
                        S1 = al_cdr(Lr_1),
                        xan_let_ok(
                            (r1(xan_vc_prove_le(S1, xan_lin_var_c(IId, -1), "pvec-ref index >= 0")))(r2(xan_vc_prove_le(r1, xan_lin_lt(IId, Lid), "pvec-ref index < len"))),
                            case (not (RefK =:= nil orelse RefK =:= [])) of
                                true ->
                                    BaseK = xan_t12_ref_k_base(RefK),
                                    Ar = xan_st_app(r2, "vref:pvec", al_cons(vref, pvec), [PvId, IId], BaseK),
                                    xan_let_ok(
                                        (sts(xan_t18_assume_elem_ref(RefK, al_car(Ar), al_cdr(Ar), Genv)))(),
                                        xan_t18_eval_pvec_op_brs(
                                            Op,
                                            al_cdr(Brs),
                                            ExpK,
                                            Genv,
                                            xan_rev_append(xan_vc_sts_to_brs(sts, al_car(Ar), BaseK, nil), Acc)
                                        )
                                    );
                                false ->
                                    Ar_1 = xan_st_app(r2, "vref:pvec", al_cons(vref, pvec), [PvId, IId], al_cdr(Pk_1)),
                                    xan_t18_eval_pvec_op_brs(
                                        Op,
                                        al_cdr(Brs),
                                        ExpK,
                                        Genv,
                                        al_cons(al_vec([al_car(Ar_1), xan_utd_kind(al_cdr(Pk_1)), al_cdr(Ar_1)]), Acc)
                                    )
                            end
                        )
                    end;
                    false -> case (Op =:= 'pvec-set') of
                        true -> PvId_1 = al_nth(0, Ids),
                        IId_1 = al_nth(1, Ids),
                        XId = al_nth(2, Ids),
                        Pk_2 = al_nth(0, Ks),
                        Ik_1 = al_nth(1, Ks),
                        Xk = al_nth(2, Ks),
                        RefK_1 = case ((is_list(Pk_2) andalso Pk_2 =/= []) andalso (al_car(Pk_2) =:= pvec)) of
                            true -> xan_t18_ref_container_elem_ref(Pk_2);
                            false -> nil
                        end,
                        case (not ((is_list(Pk_2) andalso Pk_2 =/= []) andalso (al_car(Pk_2) =:= pvec) andalso (Ik_1 =:= int))) of
                            true -> al_cons(nil, ("pvec-set requires (pvec T) and i64 index, got " ++ al_str(Pk_2)));
                            false ->
                                Lr_2 = xan_st_vlen(St, PvId_1),
                                Lid_1 = al_car(Lr_2),
                                S1_1 = al_cdr(Lr_2),
                                xan_let_ok(
                                    (r1(xan_vc_prove_le(S1_1, xan_lin_var_c(IId_1, -1), "pvec-set index >= 0")))(r2(xan_vc_prove_le(r1, xan_lin_lt(IId_1, Lid_1), "pvec-set index < len"))),
                                    case (not (RefK_1 =:= nil orelse RefK_1 =:= [])) of
                                        true -> xan_let_ok(
                                            (r3(xan_t18_prove_elem_ref(RefK_1, XId, Xk, r2, Genv, "pvec-set element")))(),
                                            begin
                                                Ar_2 = xan_st_app(r3, "pvec-set", 'pvec-set', [PvId_1, IId_1, XId], Pk_2),
                                                Nid = al_car(Ar_2),
                                                Nlr = xan_st_vlen(al_cdr(Ar_2), Nid),
                                                S4 = xan_st_add_eq_int(al_cdr(Nlr), xan_lin_sub(xan_lin_var(al_car(Nlr)), xan_lin_var(Lid_1))),
                                                Vr = xan_st_app(S4, "vref:pvec", al_cons(vref, pvec), [Nid, IId_1], xan_t12_ref_k_base(RefK_1)),
                                                S5 = xan_st_add_teq(al_cdr(Vr), al_car(Vr), XId),
                                                xan_t18_eval_pvec_op_brs(Op, al_cdr(Brs), ExpK, Genv, al_cons(al_vec([Nid, Pk_2, S5]), Acc))
                                            end
                                        );
                                        false -> case (not al_truthy(xan_kind_guard_compat_p(Xk, al_cdr(Pk_2), true))) of
                                            true -> al_cons(nil, ("pvec-set element type mismatch: expected " ++ al_str(al_cdr(Pk_2)) ++ ", got " ++ al_str(Xk)));
                                            false -> R3 = xan_t18_mark_utd_elem(r2, XId, Xk),
                                            Ar_3 = xan_st_app(R3, "pvec-set", 'pvec-set', [PvId_1, IId_1, XId], Pk_2),
                                            Nid_1 = al_car(Ar_3),
                                            Nlr_1 = xan_st_vlen(al_cdr(Ar_3), Nid_1),
                                            S4_1 = xan_st_add_eq_int(al_cdr(Nlr_1), xan_lin_sub(xan_lin_var(al_car(Nlr_1)), xan_lin_var(Lid_1))),
                                            xan_t18_eval_pvec_op_brs(Op, al_cdr(Brs), ExpK, Genv, al_cons(al_vec([Nid_1, Pk_2, S4_1]), Acc))
                                        end
                                    end
                                )
                        end;
                        false -> xan_let_ok(
                            (br(
                                xan_t18_eval_pvec_push_one(
                                    al_nth(0, Ids),
                                    al_nth(1, Ids),
                                    al_nth(0, Ks),
                                    al_nth(1, Ks),
                                    St,
                                    ExpK,
                                    Genv
                                )
                            ))(),
                            xan_t18_eval_pvec_op_brs(Op, al_cdr(Brs), ExpK, Genv, al_cons(br, Acc))
                        )
                    end
                end
            end
    end.

%% Evaluate one branch of `(pvec-push pv val)`, promoting `'empty-pvec` and proving element refinements.
% local
xan_t18_eval_pvec_push_one(PvId, XId, Pk0, Xk, St, ExpK, Genv) ->
    Pk = case ((Pk0 =:= 'empty-pvec') andalso
        (is_list(ExpK) andalso ExpK =/= []) andalso
        (al_car(ExpK) =:= pvec)) of
        true -> ExpK;
        false -> case (Pk0 =:= 'empty-pvec') of
            true -> al_cons(pvec, xan_t12_sym_view(xan_strip_utd(Xk)));
            false -> Pk0
        end
    end,
    RefK = case ((is_list(Pk) andalso Pk =/= []) andalso (al_car(Pk) =:= pvec)) of
        true -> xan_t18_ref_container_elem_ref(Pk);
        false -> nil
    end,
    case (not ((is_list(Pk) andalso Pk =/= []) andalso (al_car(Pk) =:= pvec))) of
        true -> al_cons(nil, ("pvec-push requires pvec, got " ++ al_str(Pk0)));
        false ->
            Lr = xan_st_vlen(St, PvId),
            Lid = al_car(Lr),
            S1 = al_cdr(Lr),
            case (not (RefK =:= nil orelse RefK =:= [])) of
                true -> xan_let_ok(
                    (s2(xan_t18_prove_elem_ref(RefK, XId, Xk, S1, Genv, "pvec-push element")))(),
                    begin
                        Ar = xan_st_app(s2, "pvec-push", 'pvec-push', [PvId, XId], Pk),
                        Nid = al_car(Ar),
                        Nlr = xan_st_vlen(al_cdr(Ar), Nid),
                        S3 = xan_st_add_eq_int(
                            al_cdr(Nlr),
                            xan_lin_sub(xan_lin_var(al_car(Nlr)), xan_lin_add(xan_lin_var(Lid), xan_lin_const(1)))
                        ),
                        Vr = xan_st_app(S3, "vref:pvec", al_cons(vref, pvec), [Nid, Lid], xan_t12_ref_k_base(RefK)),
                        S4 = xan_st_add_teq(al_cdr(Vr), al_car(Vr), XId),
                        al_cons(true, al_vec([Nid, Pk, S4]))
                    end
                );
                false -> case (not al_truthy(xan_kind_guard_compat_p(Xk, al_cdr(Pk), true))) of
                    true -> al_cons(nil, ("pvec-push element type mismatch: expected " ++ al_str(al_cdr(Pk)) ++ ", got " ++ al_str(Xk)));
                    false -> S2 = xan_t18_mark_utd_elem(S1, XId, Xk),
                    Ar_1 = xan_st_app(S2, "pvec-push", 'pvec-push', [PvId, XId], Pk),
                    Nid_1 = al_car(Ar_1),
                    Nlr_1 = xan_st_vlen(al_cdr(Ar_1), Nid_1),
                    S3_1 = xan_st_add_eq_int(
                        al_cdr(Nlr_1),
                        xan_lin_sub(xan_lin_var(al_car(Nlr_1)), xan_lin_add(xan_lin_var(Lid), xan_lin_const(1)))
                    ),
                    al_cons(true, al_vec([Nid_1, Pk, S3_1]))
                end
            end
    end.

%% Check map key compatibility and fix61 bounds when the declared map key type is `i64`.
% local
xan_t18_check_map_key(KId, Kk0, WantKk, St, Op) ->
    case (not al_truthy(xan_kind_compat_p(Kk0, WantKk))) of
        true -> al_cons(nil, (al_str(Op) ++ " key type mismatch: expected " ++ al_str(WantKk) ++ ", got " ++ al_str(Kk0)));
        false -> case (WantKk =:= int) of
            true -> xan_vc_prove_range(St, KId, xan_fx_min(), xan_fx_max(), (al_str(Op) ++ " key fix61"));
            false -> al_cons(true, St)
        end
    end.

%% Evaluate `(has m k)` / `(map-has m k)` over map branches.
% local
xan_t18_eval_map_has_brs(Op, Brs, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            MId = al_nth(0, al_at(B, 0)),
            KId = al_nth(1, al_at(B, 0)),
            Mk = al_nth(0, al_at(B, 1)),
            Kk = al_nth(1, al_at(B, 1)),
            St = al_at(B, 2),
            case (Mk =:= 'empty-map') of
                true -> xan_t18_eval_map_has_brs(Op, al_cdr(Brs), al_cons(al_vec([xan_st_false_id(), bool, St]), Acc));
                false -> case (not ((is_list(Mk) andalso Mk =/= []) andalso (al_car(Mk) =:= map) andalso al_pairp(al_cdr(Mk)))) of
                    true -> al_cons(nil, (al_str(Op) ++ " requires parameterized (map K V), got " ++ al_str(Mk)));
                    false -> xan_let_ok(
                        (s1(xan_t18_check_map_key(KId, Kk, al_car(al_cdr(Mk)), St, Op)))(),
                        begin
                            Ar = xan_st_app(s1, "map-has", 'map-has', [MId, KId], bool),
                            xan_t18_eval_map_has_brs(Op, al_cdr(Brs), al_cons(al_vec([al_car(Ar), bool, al_cdr(Ar)]), Acc))
                        end
                    )
                end
            end
    end.

%% Evaluate `(get m k)` / `(map-get m k)` on refined `(map K P)`: present yields validated P, absent yields nil.
% local
xan_t18_eval_map_get_brs(Op, Brs, Genv, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            MId = al_nth(0, al_at(B, 0)),
            KId = al_nth(1, al_at(B, 0)),
            Mk = al_nth(0, al_at(B, 1)),
            Kk = al_nth(1, al_at(B, 1)),
            St = al_at(B, 2),
            RefK = case ((is_list(Mk) andalso Mk =/= []) andalso (al_car(Mk) =:= map)) of
                true -> xan_t18_ref_container_elem_ref(Mk);
                false -> nil
            end,
            case (Mk =:= 'empty-map') of
                true -> xan_t18_eval_map_get_brs(Op, al_cdr(Brs), Genv, al_cons(al_vec([xan_st_false_id(), null, St]), Acc));
                false -> case (RefK =:= nil orelse RefK =:= []) of
                    true -> al_cons(nil, ("Unsupported or unmodeled op in verified contract/body: (" ++ al_str(Op) ++ " ...)"));
                    false -> xan_let_ok(
                        (s1(xan_t18_check_map_key(KId, Kk, al_car(al_cdr(Mk)), St, Op)))(),
                        begin
                            Hr = xan_st_app(s1, "map-has", 'map-has', [MId, KId], bool),
                            Hid = al_car(Hr),
                            S2 = al_cdr(Hr),
                            StP = xan_st_add_tne(xan_st_add_teq(S2, Hid, xan_st_true_id()), Hid, xan_st_false_id()),
                            StA = xan_st_add_teq(S2, Hid, xan_st_false_id()),
                            xan_let_ok(
                                (ps(xan_vc_prune_states([StP], nil)))(as(xan_vc_prune_states([StA], nil)), pbrs(xan_t18_map_present_brs(ps, MId, KId, RefK, Genv, nil))),
                                begin
                                    Abrs = xan_vc_sts_to_brs(as, xan_st_false_id(), null, nil),
                                    xan_t18_eval_map_get_brs(Op, al_cdr(Brs), Genv, xan_rev_append(xan_append_fast(pbrs, Abrs), Acc))
                                end
                            )
                        end
                    )
                end
            end
    end.

%% On surviving present states of a refined map lookup, intern `map-get(m, k)` and assume `ref-k`.
% local
xan_t18_map_present_brs(Sts, MId, KId, RefK, Genv, Acc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            BaseK = xan_t12_ref_k_base(RefK),
            Vr = xan_st_app(al_car(Sts), "map-get", 'map-get', [MId, KId], BaseK),
            xan_let_ok(
                (asts(xan_t18_assume_elem_ref(RefK, al_car(Vr), al_cdr(Vr), Genv)))(),
                xan_t18_map_present_brs(
                    al_cdr(Sts),
                    MId,
                    KId,
                    RefK,
                    Genv,
                    xan_rev_append(xan_vc_sts_to_brs(asts, al_car(Vr), BaseK, nil), Acc)
                )
            )
    end.

%% Evaluate `(put m k v)` / `(map-put m k v)` on a map or vector (`put` dispatches to `vec-set` on vectors).
% local
xan_t18_eval_put_brs(Op, Brs, ExpK, Genv, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            MId = al_nth(0, al_at(B, 0)),
            KId = al_nth(1, al_at(B, 0)),
            VId = al_nth(2, al_at(B, 0)),
            Mk0 = al_nth(0, al_at(B, 1)),
            Kk = al_nth(1, al_at(B, 1)),
            Vk = al_nth(2, al_at(B, 1)),
            St = al_at(B, 2),
            case ((Op =:= put) andalso (is_list(Mk0) andalso Mk0 =/= []) andalso (al_car(Mk0) =:= vec)) of
                true ->
                    xan_let_ok(
                        (br(xan_t18_eval_vec_set_one(MId, KId, VId, Mk0, Kk, Vk, St, Genv, Op)))(),
                        xan_t18_eval_put_brs(Op, al_cdr(Brs), ExpK, Genv, al_cons(br, Acc))
                    );
                false ->
                    Mk = case ((Mk0 =:= 'empty-map') andalso
                        (is_list(ExpK) andalso ExpK =/= []) andalso
                        (al_car(ExpK) =:= map)) of
                        true -> ExpK;
                        false -> case (Mk0 =:= 'empty-map') of
                            true -> [map | al_cons(xan_t12_sym_view(xan_strip_utd(Kk)), xan_t12_sym_view(xan_strip_utd(Vk)))];
                            false -> Mk0
                        end
                    end,
                    RefK = case ((is_list(Mk) andalso Mk =/= []) andalso (al_car(Mk) =:= map)) of
                        true -> xan_t18_ref_container_elem_ref(Mk);
                        false -> nil
                    end,
                    case (not ((is_list(Mk) andalso Mk =/= []) andalso (al_car(Mk) =:= map) andalso al_pairp(al_cdr(Mk)))) of
                        true -> al_cons(nil, (al_str(Op) ++ " requires parameterized (map K V) or (vec T), got " ++ al_str(Mk0)));
                        false ->
                            xan_let_ok(
                                (s1(xan_t18_check_map_key(KId, Kk, al_car(al_cdr(Mk)), St, Op)))(),
                                case (not (RefK =:= nil orelse RefK =:= [])) of
                                    true -> xan_let_ok(
                                        (s2(xan_t18_prove_elem_ref(RefK, VId, Vk, s1, Genv, (al_str(Op) ++ " map value"))))(),
                                        begin
                                            Ar = xan_st_app(s2, "map-put", 'map-put', [MId, KId, VId], Mk),
                                            Nid = al_car(Ar),
                                            Hr = xan_st_app(al_cdr(Ar), "map-has", 'map-has', [Nid, KId], bool),
                                            S3 = xan_st_add_tne(
                                                xan_st_add_teq(al_cdr(Hr), al_car(Hr), xan_st_true_id()),
                                                al_car(Hr),
                                                xan_st_false_id()
                                            ),
                                            Vr = xan_st_app(S3, "map-get", 'map-get', [Nid, KId], xan_t12_ref_k_base(RefK)),
                                            S4 = xan_st_add_teq(al_cdr(Vr), al_car(Vr), VId),
                                            xan_t18_eval_put_brs(Op, al_cdr(Brs), ExpK, Genv, al_cons(al_vec([Nid, Mk, S4]), Acc))
                                        end
                                    );
                                    false -> case (not al_truthy(xan_kind_guard_compat_p(Vk, al_cdr(al_cdr(Mk)), true))) of
                                        true -> al_cons(nil, (al_str(Op) ++ " map value type mismatch: expected " ++ al_str(al_cdr(al_cdr(Mk))) ++ ", got " ++ al_str(Vk)));
                                        false -> S2 = xan_t18_mark_utd_elem(s1, VId, Vk),
                                        Ar_1 = xan_st_app(S2, "map-put", 'map-put', [MId, KId, VId], Mk),
                                        xan_t18_eval_put_brs(
                                            Op,
                                            al_cdr(Brs),
                                            ExpK,
                                            Genv,
                                            al_cons(al_vec([al_car(Ar_1), Mk, al_cdr(Ar_1)]), Acc)
                                        )
                                    end
                                end
                            )
                    end
            end
    end.

%% Evaluate `(del m k)` / `(map-del m k)` on a refined map, preserving the universal element invariant.
% local
xan_t18_eval_del_brs(Op, Brs, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            MId = al_nth(0, al_at(B, 0)),
            KId = al_nth(1, al_at(B, 0)),
            Mk = al_nth(0, al_at(B, 1)),
            Kk = al_nth(1, al_at(B, 1)),
            St = al_at(B, 2),
            case (not ((is_list(Mk) andalso Mk =/= []) andalso
                (al_car(Mk) =:= map) andalso
                al_pairp(al_cdr(Mk)) andalso
                al_truthy(xan_t18_ref_container_kind_p(Mk)))) of
                true -> al_cons(nil, ("Unsupported or unmodeled op in verified contract/body: (" ++ al_str(Op) ++ " ...)"));
                false ->
                    xan_let_ok(
                        (s1(xan_t18_check_map_key(KId, Kk, al_car(al_cdr(Mk)), St, Op)))(),
                        begin
                            Ar = xan_st_app(s1, "map-del", 'map-del', [MId, KId], Mk),
                            Nid = al_car(Ar),
                            Hr = xan_st_app(al_cdr(Ar), "map-has", 'map-has', [Nid, KId], bool),
                            S2 = xan_st_add_teq(al_cdr(Hr), al_car(Hr), xan_st_false_id()),
                            xan_t18_eval_del_brs(Op, al_cdr(Brs), al_cons(al_vec([Nid, Mk, S2]), Acc))
                        end
                    )
            end
    end.

%% Desugar `(map k1 v1 ... kN vN)` into nested `(map-put ... (make-map) k1 v1)` so duplicate keys never contradict.
% local
xan_t18_desugar_map_lit(Args, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Acc;
        false -> xan_t18_desugar_map_lit(al_cdr(al_cdr(Args)), ['map-put', Acc, al_car(Args), al_car(al_cdr(Args))])
    end.

%% Exact 2-branch evaluator for `get-or`/`map-get-or`/`vec-get-or`/`pvec-get-or`/`list-head-or` on refined containers.
xan_t18_eval_get_or_ref(Op, Brs, Genv, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            Ids = al_at(B, 0),
            Ks = al_at(B, 1),
            St = al_at(B, 2),
            case ((Op =:= 'map-get-or') orelse (Op =:= 'get-or')) of
                true -> xan_let_ok(
                    (rbs(xan_t18_get_or_map_one(Op, Ids, Ks, St, Genv)))(),
                    xan_t18_eval_get_or_ref(Op, al_cdr(Brs), Genv, xan_rev_append(rbs, Acc))
                );
                false -> case ((Op =:= 'vec-get-or') orelse (Op =:= 'pvec-get-or')) of
                    true -> xan_let_ok(
                        (rbs(xan_t18_get_or_vec_one(Op, Ids, Ks, St, Genv)))(),
                        xan_t18_eval_get_or_ref(Op, al_cdr(Brs), Genv, xan_rev_append(rbs, Acc))
                    );
                    false -> xan_let_ok(
                        (rbs(xan_t18_get_or_list_one(Ids, Ks, St, Genv)))(),
                        xan_t18_eval_get_or_ref(Op, al_cdr(Brs), Genv, xan_rev_append(rbs, Acc))
                    )
                end
            end
    end.

%% Exact hit/miss branch split for `(get-or m k d)` on refined `(map K P)`.
% local
xan_t18_get_or_map_one(Op, Ids, Ks, St, Genv) ->
    case (not (xan_proper_list_len(Ids) =:= 3)) of
        true -> al_cons(nil, (al_str(Op) ++ " requires 3 args"));
        false ->
            MId = al_nth(0, Ids),
            KId = al_nth(1, Ids),
            DId = al_nth(2, Ids),
            Mk = al_nth(0, Ks),
            Kk = al_nth(1, Ks),
            Dk = al_nth(2, Ks),
            RefK = xan_t18_ref_container_elem_ref(Mk),
            case (RefK =:= nil orelse RefK =:= []) of
                true -> xan_vc_eval_safe_stdlib(Op, [al_vec([Ids, Ks, St])], nil);
                false -> case (not al_truthy(xan_kind_compat_p(xan_strip_utd(Dk), xan_t12_ref_k_base(RefK)))) of
                    true -> al_cons(nil, (al_str(Op) ++ " default type mismatch"));
                    false -> xan_let_ok(
                        (s1(xan_t18_check_map_key(KId, Kk, al_car(al_cdr(Mk)), St, Op)))(),
                        begin
                            Hr = xan_st_app(s1, "map-has", 'map-has', [MId, KId], bool),
                            Hid = al_car(Hr),
                            S2 = al_cdr(Hr),
                            StP = xan_st_add_tne(xan_st_add_teq(S2, Hid, xan_st_true_id()), Hid, xan_st_false_id()),
                            StA = xan_st_add_teq(S2, Hid, xan_st_false_id()),
                            xan_let_ok(
                                (ps(xan_vc_prune_states([StP], nil)))(as(xan_vc_prune_states([StA], nil)), pbrs(xan_t18_map_present_brs(ps, MId, KId, RefK, Genv, nil))),
                                al_cons(true, xan_append_fast(pbrs, xan_vc_sts_to_brs(as, DId, Dk, nil)))
                            )
                        end
                    )
                end
            end
    end.

%% Exact in-bounds, wrapped-negative, and out-of-bounds branch split for `vec-get-or` / `pvec-get-or` on refined
%% `(vec P)` / `(pvec P)`, matching runtime negative-index wrap (`idx = if i < 0 then i + len else i`).
% local
xan_t18_get_or_vec_one(Op, Ids, Ks, St, Genv) ->
    case (not (xan_proper_list_len(Ids) =:= 3)) of
        true -> al_cons(nil, (al_str(Op) ++ " requires 3 args"));
        false ->
            VId = al_nth(0, Ids),
            IId = al_nth(1, Ids),
            DId = al_nth(2, Ids),
            Vk = al_nth(0, Ks),
            Ik = al_nth(1, Ks),
            Dk = al_nth(2, Ks),
            Tag = case (Op =:= 'vec-get-or') of
                true -> vec;
                false -> pvec
            end,
            RefK = case ((is_list(Vk) andalso Vk =/= []) andalso (al_car(Vk) =:= Tag)) of
                true -> xan_t18_ref_container_elem_ref(Vk);
                false -> nil
            end,
            case (RefK =:= nil orelse RefK =:= []) of
                true -> xan_vc_eval_safe_stdlib(Op, [al_vec([Ids, Ks, St])], nil);
                false -> case (not (Ik =:= int)) of
                    true -> al_cons(nil, (al_str(Op) ++ " requires i64 index"));
                    false -> case (not al_truthy(xan_kind_compat_p(xan_strip_utd(Dk), xan_t12_ref_k_base(RefK)))) of
                        true -> al_cons(nil, (al_str(Op) ++ " default type mismatch"));
                        false -> Lr = xan_st_vlen(St, VId),
                        Lid = al_car(Lr),
                        S1 = al_cdr(Lr),
                        StIn = xan_st_add_le(xan_st_add_le(S1, xan_lin_var_c(IId, -1)), xan_lin_lt(IId, Lid)),
                        StWr = xan_st_add_le(
                            xan_st_add_le(S1, xan_lin_add(xan_lin_var(IId), xan_lin_const(1))),
                            xan_lin_add(xan_lin_var_c(IId, -1), xan_lin_var_c(Lid, -1))
                        ),
                        StLo = xan_st_add_le(S1, xan_lin_add(xan_lin_add(xan_lin_var(IId), xan_lin_var(Lid)), xan_lin_const(1))),
                        StHi = xan_st_add_le(S1, xan_lin_diff(Lid, IId)),
                        xan_let_ok(
                            (ins(xan_vc_prune_states([StIn], nil)))(wrs(xan_vc_prune_states([StWr], nil)), outs(xan_vc_prune_states([StLo, StHi], nil)), ibrs(xan_t18_vref_inbounds_brs(ins, VId, IId, Tag, RefK, Genv, nil)), wbrs(xan_t18_vref_wrapped_brs(wrs, VId, IId, Lid, Tag, RefK, Genv, nil))),
                            al_cons(true, xan_append_fast(ibrs, xan_append_fast(wbrs, xan_vc_sts_to_brs(outs, DId, Dk, nil))))
                        )
                    end
                end
            end
    end.

%% On surviving wrapped-negative states (`-len <= i < 0`), compute `w = i + len`, intern `vref(v, w)`, and assume `ref-k`.
% local
xan_t18_vref_wrapped_brs(Sts, VId, IId, Lid, Tag, RefK, Genv, Acc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            BaseK = xan_t12_ref_k_base(RefK),
            Arw = xan_st_alloc_fresh(al_car(Sts), al_vec([var, "__xan_widx", int])),
            Wid = al_car(Arw),
            S1 = xan_st_add_eq_int(
                al_cdr(Arw),
                xan_lin_sub(xan_lin_var(Wid), xan_lin_add(xan_lin_var(IId), xan_lin_var(Lid)))
            ),
            Wc = xan_vc_known_const(Wid, al_at(S1, 3)),
            Ir = case (Wc =:= nil orelse Wc =:= []) of
                true -> al_cons(Wid, S1);
                false -> xan_st_int_const(S1, Wc)
            end,
            Vr = xan_st_app(al_cdr(Ir), ("vref:" ++ al_str(Tag)), al_cons(vref, Tag), [VId, al_car(Ir)], BaseK),
            xan_let_ok(
                (asts(xan_t18_assume_elem_ref(RefK, al_car(Vr), al_cdr(Vr), Genv)))(),
                xan_t18_vref_wrapped_brs(
                    al_cdr(Sts),
                    VId,
                    IId,
                    Lid,
                    Tag,
                    RefK,
                    Genv,
                    xan_rev_append(xan_vc_sts_to_brs(asts, al_car(Vr), BaseK, nil), Acc)
                )
            )
    end.

%% On surviving in-bounds states of refined `vec-get-or` / `pvec-get-or`, intern `vref` and assume `ref-k`.
% local
xan_t18_vref_inbounds_brs(Sts, VId, IId, Tag, RefK, Genv, Acc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            BaseK = xan_t12_ref_k_base(RefK),
            Vr = xan_st_app(al_car(Sts), ("vref:" ++ al_str(Tag)), al_cons(vref, Tag), [VId, IId], BaseK),
            xan_let_ok(
                (asts(xan_t18_assume_elem_ref(RefK, al_car(Vr), al_cdr(Vr), Genv)))(),
                xan_t18_vref_inbounds_brs(
                    al_cdr(Sts),
                    VId,
                    IId,
                    Tag,
                    RefK,
                    Genv,
                    xan_rev_append(xan_vc_sts_to_brs(asts, al_car(Vr), BaseK, nil), Acc)
                )
            )
    end.

%% Exact non-empty/empty branch split for `(list-head-or xs d)` on refined `(list P)`.
% local
xan_t18_get_or_list_one(Ids, Ks, St, Genv) ->
    case (not (xan_proper_list_len(Ids) =:= 2)) of
        true -> al_cons(nil, "list-head-or requires 2 args");
        false ->
            XsId = al_nth(0, Ids),
            DId = al_nth(1, Ids),
            Lk = al_nth(0, Ks),
            Dk = al_nth(1, Ks),
            RefK = case ((is_list(Lk) andalso Lk =/= []) andalso (al_car(Lk) =:= list)) of
                true -> xan_t18_ref_container_elem_ref(Lk);
                false -> nil
            end,
            case (RefK =:= nil orelse RefK =:= []) of
                true -> xan_vc_eval_safe_stdlib('list-head-or', [al_vec([Ids, Ks, St])], nil);
                false -> case (not al_truthy(xan_kind_compat_p(xan_strip_utd(Dk), xan_t12_ref_k_base(RefK)))) of
                    true -> al_cons(nil, "list-head-or default type mismatch");
                    false -> Lr = xan_st_vlen(St, XsId),
                    Lid = al_car(Lr),
                    S1 = al_cdr(Lr),
                    StNe = xan_st_add_le(S1, xan_lin_add(xan_lin_var_c(Lid, -1), xan_lin_const(1))),
                    StEm = xan_st_add_eq_int(S1, xan_lin_var(Lid)),
                    xan_let_ok(
                        (nes(xan_vc_prune_states([StNe], nil)))(ems(xan_vc_prune_states([StEm], nil)), nbrs(xan_t18_car_nonempty_brs(nes, XsId, RefK, Genv, nil))),
                        al_cons(true, xan_append_fast(nbrs, xan_vc_sts_to_brs(ems, DId, Dk, nil)))
                    )
                end
            end
    end.

%% On surviving non-empty states of refined `list-head-or`, intern `car` and assume `ref-k`.
% local
xan_t18_car_nonempty_brs(Sts, XsId, RefK, Genv, Acc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            BaseK = xan_t12_ref_k_base(RefK),
            Cr = xan_st_app(al_car(Sts), "car", car, [XsId], BaseK),
            xan_let_ok(
                (asts(xan_t18_assume_elem_ref(RefK, al_car(Cr), al_cdr(Cr), Genv)))(),
                xan_t18_car_nonempty_brs(
                    al_cdr(Sts),
                    XsId,
                    RefK,
                    Genv,
                    xan_rev_append(xan_vc_sts_to_brs(asts, al_car(Cr), BaseK, nil), Acc)
                )
            )
    end.

%% Unified dispatch for Wave-T18 container operations invoked from `xan-vc-eval-app-b`.
xan_t18_eval_op(Hd, Args, Alen, Env, St, Genv, ExpK) ->
    case ((Hd =:= 'vec-ref') orelse (Hd =:= at)) of
        true -> xan_let_ok(
            (ar(xan_vc_eval_args(Args, Env, St, Genv)))(),
            xan_t18_eval_vec_ref_brs(Hd, ar, Genv, nil)
        );
        false -> case (Hd =:= 'vec-make') of
            true -> case (not (Alen =:= 2)) of
                true -> al_cons(nil, "vec-make requires 2 args");
                false ->
                    RefK = case ((is_list(ExpK) andalso ExpK =/= []) andalso (al_car(ExpK) =:= vec)) of
                        true -> xan_t18_ref_container_elem_ref(ExpK);
                        false -> nil
                    end,
                    Ek = case (RefK =:= nil orelse RefK =:= []) of
                        true -> nil;
                        false -> xan_t12_ref_k_base(RefK)
                    end,
                    xan_let_ok(
                        (ar(xan_vc_eval_args_typed(Args, [int, Ek], Env, St, Genv)))(),
                        xan_t18_eval_vec_make_brs(ar, ExpK, Genv, nil)
                    )
            end;
            false -> case (Hd =:= 'vec-set') of
                true -> xan_let_ok(
                    (ar(xan_vc_eval_args(Args, Env, St, Genv)))(),
                    xan_t18_eval_vec_set_brs(ar, Genv, Hd, nil)
                );
                false -> case ((Hd =:= car) orelse (Hd =:= cdr)) of
                    true -> case (not (Alen =:= 1)) of
                        true -> al_cons(nil, (al_str(Hd) ++ " requires 1 arg"));
                        false ->
                            xan_let_ok(
                                (ar(xan_vc_eval_args(Args, Env, St, Genv)))(),
                                xan_t18_eval_list_op_brs(Hd, ar, Genv, nil)
                            )
                    end;
                    false -> case (Hd =:= nth) of
                        true -> case (not (Alen =:= 2)) of
                            true -> al_cons(nil, "nth requires 2 args");
                            false ->
                                xan_let_ok(
                                    (ar(xan_vc_eval_args(Args, Env, St, Genv)))(),
                                    xan_t18_eval_list_op_brs(Hd, ar, Genv, nil)
                                )
                        end;
                        false -> case (Hd =:= 'pvec-empty') of
                            true -> case (not (Alen =:= 0)) of
                                true -> al_cons(nil, "pvec-empty takes 0 args");
                                false ->
                                    Pk = case ((is_list(ExpK) andalso ExpK =/= []) andalso (al_car(ExpK) =:= pvec)) of
                                        true -> ExpK;
                                        false -> 'empty-pvec'
                                    end,
                                    Ar = xan_st_app(St, "pvec-empty", 'pvec-empty', nil, Pk),
                                    [true | [al_vec([al_car(Ar), Pk, xan_st_assume_vlen(al_cdr(Ar), al_car(Ar), 0)])]]
                            end;
                            false -> case ((Hd =:= 'pvec-len') orelse
                                (Hd =:= 'pvec-ref') orelse
                                (Hd =:= 'pvec-set') orelse
                                (Hd =:= 'pvec-push')) of
                                true -> xan_let_ok(
                                    (ar(xan_vc_eval_args(Args, Env, St, Genv)))(),
                                    xan_t18_eval_pvec_op_brs(Hd, ar, ExpK, Genv, nil)
                                );
                                false -> case (Hd =:= 'make-map') of
                                    true -> case (not (Alen =:= 0)) of
                                        true -> al_cons(nil, "make-map takes 0 args");
                                        false ->
                                            Mk = case ((is_list(ExpK) andalso ExpK =/= []) andalso (al_car(ExpK) =:= map)) of
                                                true -> ExpK;
                                                false -> 'empty-map'
                                            end,
                                            Ar_1 = xan_st_app(St, "map-empty", 'map-empty', nil, Mk),
                                            [true | [al_vec([al_car(Ar_1), Mk, al_cdr(Ar_1)])]]
                                    end;
                                    false -> case (Hd =:= map) of
                                        true -> case (not (al_mod(Alen, 2) =:= 0)) of
                                            true -> al_cons(nil, "map requires an even number of key/value arguments");
                                            false -> xan_vc_eval(xan_t18_desugar_map_lit(Args, ['make-map']), Env, St, Genv, ExpK)
                                        end;
                                        false -> case ((Hd =:= has) orelse (Hd =:= 'map-has')) of
                                            true -> case (not (Alen =:= 2)) of
                                                true -> al_cons(nil, (al_str(Hd) ++ " requires 2 args"));
                                                false -> xan_let_ok((ar(xan_vc_eval_args(Args, Env, St, Genv)))(), xan_t18_eval_map_has_brs(Hd, ar, nil))
                                            end;
                                            false -> case ((Hd =:= get) orelse (Hd =:= 'map-get')) of
                                                true -> case (not (Alen =:= 2)) of
                                                    true -> al_cons(nil, (al_str(Hd) ++ " requires 2 args"));
                                                    false ->
                                                        xan_let_ok(
                                                            (ar(xan_vc_eval_args(Args, Env, St, Genv)))(),
                                                            xan_t18_eval_map_get_brs(Hd, ar, Genv, nil)
                                                        )
                                                end;
                                                false -> case ((Hd =:= put) orelse (Hd =:= 'map-put')) of
                                                    true -> case (not (Alen =:= 3)) of
                                                        true -> al_cons(nil, (al_str(Hd) ++ " requires 3 args"));
                                                        false ->
                                                            xan_let_ok(
                                                                (ar(xan_vc_eval_args(Args, Env, St, Genv)))(),
                                                                xan_t18_eval_put_brs(Hd, ar, ExpK, Genv, nil)
                                                            )
                                                    end;
                                                    false -> case ((Hd =:= del) orelse (Hd =:= 'map-del')) of
                                                        true -> case (not (Alen =:= 2)) of
                                                            true -> al_cons(nil, (al_str(Hd) ++ " requires 2 args"));
                                                            false -> xan_let_ok((ar(xan_vc_eval_args(Args, Env, St, Genv)))(), xan_t18_eval_del_brs(Hd, ar, nil))
                                                        end;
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
    end.

%% Follow a chain of plain type aliases to see whether a symbol resolves to a refinement shape `(Base b pred...)`.
% -spec xan_t18_rec_follow_refine(any(), any(), integer()) -> any().
xan_t18_rec_follow_refine(Ty, Aliases, Depth) ->
    case (Depth > 32) of
        true -> nil;
        false -> case (not (is_atom(Ty) andalso
            (not (Ty =:= nil orelse Ty =:= [])) andalso
            maps:is_key(string:lowercase(al_str(Ty)), Aliases))) of
            true -> nil;
            false -> Body = maps:get(string:lowercase(al_str(Ty)), Aliases, nil),
            case ((is_list(Body) andalso Body =/= []) andalso
                al_truthy(xan_proper_list_p(Body)) andalso
                (xan_proper_list_len(Body) >= 3) andalso
                is_atom(al_car(Body)) andalso
                al_truthy(xan_name_sym_p(al_car(al_cdr(Body)))) andalso
                (not al_truthy(xan_t15_kw_p(al_car(al_cdr(Body))))) andalso
                al_pairp(al_nth(2, Body))) of
                true -> [al_car(Body), al_car(al_cdr(Body)), al_cdr(al_cdr(Body))];
                false -> case (is_atom(Body) andalso (not (Body =:= nil orelse Body =:= []))) of
                    true -> xan_t18_rec_follow_refine(Body, Aliases, al_wrap((Depth + 1)));
                    false -> nil
                end
            end
        end
    end.

%% Append an opaque `__xan_rest` field to open-record structs so extra keys are preserved and empty `&open` is valid.
xan_t18_rec_open_struct_fields(Ri, Fs) ->
    case al_truthy(al_at(Ri, 1)) of
        true -> Fs;
        false -> xan_append_fast(Fs, [['__xan_rest', int]])
    end.

%% Append a trailing `0` argument for `__xan_rest` when constructing an open-record struct from a map literal.
xan_t18_rec_open_lit_args(Ri, Args) ->
    case al_truthy(al_at(Ri, 1)) of
        true -> Args;
        false -> xan_append_fast(Args, [0])
    end.

%% Field types that can never hold nil (copied predicate to keep xa_verify_t18 self-contained).
% local
% -spec xan_t18_rec_nonnil_p(any()) -> boolean().
xan_t18_rec_nonnil_p(Ty) ->
    (is_atom(Ty) andalso
        (not (Ty =:= nil orelse Ty =:= [])) andalso
        (not al_null(member(
            string:lowercase(al_str(Ty)),
            ["i64", "fixnum", "int", "integer", "num", "number", "f64", "str", "string", "sym", "symbol"]
        )))).

%% Emit contract clauses for refined record fields, narrowing non-nil optional keys via `(null __xan_v)` and linking
%% their presence flag on `requires` so both `get-or` and `has` discharge optional refined fields soundly.
xan_t18_rec_ref_clauses(Head, Ri, Subj, Acc) ->
    xan_t18_rec_ref_fields(al_at(Ri, 2), Head, Ri, Subj, Acc).

%% Per-field loop of `xan-t18-rec-ref-clauses`.
% local
xan_t18_rec_ref_fields(Fs, Head, Ri, Subj, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false ->
            F = al_car(Fs),
            Kacc = xan_t15_rec_op(al_at(Ri, 0), ("k" ++ al_str(al_at(F, 3)))),
            Hacc = xan_t15_rec_op(al_at(Ri, 0), ("h" ++ al_str(al_at(F, 3)))),
            NonnilOpt = case (not al_truthy(al_at(F, 1))) of true -> xan_t18_rec_nonnil_p(al_at(F, 2)); false -> nil end,
            Acc2 = xan_t18_rec_ref_preds(al_at(F, 5), Head, Kacc, Hacc, al_at(F, 1), NonnilOpt, Subj, Acc),
            xan_t18_rec_ref_fields(al_cdr(Fs), Head, Ri, Subj, Acc2)
    end.

%% Emit one contract clause per refinement predicate of a record field.
% local
% -spec xan_t18_rec_ref_preds(any(), any(), any(), any(), boolean(), boolean(), any(), any()) -> any().
xan_t18_rec_ref_preds(Ps, Head, Kacc, Hacc, Req, NonnilOpt, Subj, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            G = case al_truthy(Req) of
                true -> xan_t15_subst_sym(al_car(Ps), '__xan_fld', [Kacc, Subj]);
                false -> case al_truthy(NonnilOpt) of
                    true -> [
                        'let',
                        [['__xan_v', [Kacc, Subj]]],
                        ['or', [null, '__xan_v'], xan_t15_subst_sym(al_car(Ps), '__xan_fld', '__xan_v')]
                    ];
                    false -> ['or', ['not', [Hacc, Subj]], xan_t15_subst_sym(al_car(Ps), '__xan_fld', [Kacc, Subj])]
                end
            end,
            xan_t18_rec_ref_preds(al_cdr(Ps), Head, Kacc, Hacc, Req, NonnilOpt, Subj, al_cons([Head, G], Acc))
    end.

%% Look up a field record by key name in a field list.
% local
% -spec xan_t18_rec_find_field(any(), string()) -> any().
xan_t18_rec_find_field(Fs, K) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_at(al_car(Fs), 0) =:= K) of
            true -> al_car(Fs);
            false -> xan_t18_rec_find_field(al_cdr(Fs), K)
        end
    end.

%% Build projected constructor arguments from source record `__xan_src` into open destination `dst-ri`, or error string.
% local
xan_t18_rec_proj_args(Dfs, SrcRi, Acc) ->
    case (Dfs =:= nil orelse Dfs =:= []) of
        true ->
            RestArg = case al_truthy(al_at(SrcRi, 1)) of
                true -> 0;
                false -> [xan_t15_rec_op(al_at(SrcRi, 0), "__xan_rest"), '__xan_src']
            end,
            xan_append_fast(lists:reverse(Acc), [RestArg]);
        false ->
            Df = al_car(Dfs),
            K = al_at(Df, 0),
            Sf = xan_t18_rec_find_field(al_at(SrcRi, 2), K),
            case (Sf =:= nil orelse Sf =:= []) of
                true -> case al_truthy(al_at(Df, 1)) of
                    true -> ("Type error: record is missing required key " ++ K);
                    false -> case (not al_truthy(al_at(SrcRi, 1))) of
                        true -> ("Type error: open record may hold key " ++ K ++ " at another type");
                        false -> xan_t18_rec_proj_args(al_cdr(Dfs), SrcRi, [nil | al_cons(nil, Acc)])
                    end
                end;
                false -> case (al_truthy(al_at(Df, 1)) andalso (not al_truthy(al_at(Sf, 1)))) of
                    true -> ("Type error: optional record key " ++ K ++ " cannot satisfy required key " ++ K);
                    false -> case (not (al_at(Sf, 2) =:= al_at(Df, 2))) of
                        true -> ("Type error: record key " ++ K ++ " expects " ++ format_sexp(al_at(Df, 2)) ++ ", got " ++ format_sexp(al_at(Sf, 2)));
                        false -> Sk = [xan_t15_rec_op(al_at(SrcRi, 0), ("k" ++ al_str(al_at(Sf, 3)))), '__xan_src'],
                        Sh = case al_truthy(al_at(Sf, 1)) of
                            true -> true;
                            false -> [xan_t15_rec_op(al_at(SrcRi, 0), ("h" ++ al_str(al_at(Sf, 3)))), '__xan_src']
                        end,
                        xan_t18_rec_proj_args(
                            al_cdr(Dfs),
                            SrcRi,
                            case al_truthy(al_at(Df, 1)) of
                                true -> al_cons(Sk, Acc);
                                false -> [Sh | al_cons(Sk, Acc)]
                            end
                        )
                    end
                end
            end
    end.

%% Link a direct `smake` field read `gid` to its constructor argument `farg`, and when an optional field `(? T)`
%% holds a non-nil `T` value, link its `union-narrow` term to `farg` and mark `gid != nil`.
xan_t18_link_opt_smake(St, Gid, Farg, Fk) ->
    S1 = xan_st_add_teq(St, Gid, Farg),
    case (al_truthy(xan_opt_kind_p(Fk)) andalso (xan_term_kind(Farg, al_at(S1, 1)) =:= al_cdr(Fk))) of
        true ->
            Inner = al_cdr(Fk),
            Un = xan_st_app(S1, ("union-narrow:" ++ al_str(Inner)), al_cons('union-narrow', Inner), [Gid], Inner),
            S2 = xan_st_add_teq(al_cdr(Un), al_car(Un), Farg),
            case al_truthy(xan_nonnull_validated_kind_p(Inner)) of
                true ->
                    Nlr = xan_st_lit(S2, nil, Fk),
                    xan_st_add_tne(al_cdr(Nlr), Gid, al_car(Nlr));
                false -> S2
            end;
        false -> S1
    end.

%% Sound width-subtyping projection of a closed or wider open record into an open record shape `dst-k`.
%% Returns `(vec t projected-expr dst-k)` on success, `(vec nil msg nil)` on type error, or `nil` when `dst-k` is closed.
% -spec xan_t18_rec_coerce_open(any(), string(), string(), any()) -> any().
xan_t18_rec_coerce_open(Expr, SrcK, DstK, Rc) ->
    SrcRi = al_map_get_or(al_at(Rc, 1), SrcK, nil),
    DstRi = al_map_get_or(al_at(Rc, 1), DstK, nil),
    case ((SrcRi =:= nil orelse SrcRi =:= []) orelse
        (DstRi =:= nil orelse DstRi =:= []) orelse
        al_truthy(al_at(DstRi, 1))) of
        true -> nil;
        false ->
            Pargs = xan_t18_rec_proj_args(al_at(DstRi, 2), SrcRi, nil),
            case is_list(Pargs) of
                true -> al_vec([nil, Pargs, nil]);
                false ->
                    al_vec([
                        true,
                        ['let', [['__xan_src', Expr]], al_cons(al_sym(("make-" ++ string:lowercase(DstK))), Pargs)],
                        DstK
                    ])
            end
    end.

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

al_put(M, K, V) when is_map(M) -> maps:put(K, V, M);
al_put({al_vec, L}, I, V) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    {Prefix, [_ | Suffix]} = lists:split(K, L),
    {al_vec, Prefix ++ [V | Suffix]}.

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

