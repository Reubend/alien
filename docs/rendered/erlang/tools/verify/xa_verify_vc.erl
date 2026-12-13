% [Alien pure view (erlang) | 204 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xan_st_init/0, xan_st_true_id/0, xan_st_false_id/0, xan_st_evs/1, xan_st_mode/1, xan_st_alloc_fresh/2, xan_st_alloc_cached/3, xan_st_add_le/2, xan_st_add_eq_int/2, xan_st_add_teq/3, xan_st_add_tne/3, xan_st_bump_vc/3, xan_st_with_evs/3, xan_st_int_const/2, xan_st_lit/3, xan_st_assume_range/4, xan_st_vlen/2, xan_st_sizeof/2, xan_ids_key/2, xan_st_app/5, xan_st_check_dead/1, xan_vc_prove_le/3, xan_vc_prove_nz/3, xan_vc_prove_int_eq/4, xan_vc_prove_range/5, xan_vc_refute_all_states/4, xan_vc_prune_states/2, xan_vc_prune_branches/2, xan_ev_kind_in_p/2, xan_ev_term_eq_p/3, xan_ev_terms_eq_p/3, xan_ev_logged_p/4, xan_st_add_ev_fact/3, xan_st_add_int_facts/3, xan_ev_id_in_p/2, xan_ev_int_seed/2, xan_ev_int_ok_ids/2, xan_ev_int_ok_rb_p/3, xan_ev_int_rb_seed/4, xan_ev_int_step/2, xan_ev_int_close/2, xan_ev_any_eq_p/3, xan_ev_int_known_p/2, xan_ev_int_rb_known_p/3, xan_ev_vacuous_p/3, xan_ev_fail/1, xan_ev_justify/3, xan_st_event/3, xan_st_ev_off/1, xan_st_ev_restore/2, xan_st_ev_restore_list/3, xan_st_ev_reset_ests/2, xan_ge_smap/1, xan_ge_dmap/1, xan_ge_vmap/1, xan_ge_fnmap/1, xan_ge_tsigs/1, xan_ge_cg/1, xan_ge_cur_fn/1, xan_ge_cur_pids/1, xan_ge_cur_decs/1, xan_ge_cur_adts/1, xan_ge_idepth/1, xan_ge_sopmap/1, xan_ge_tctx/1, xan_ge_tparams/1, xan_ge_with_scope/3, xan_ge_with_inline/3, xan_ge_for_lambda/1, xan_st_assume_vlen/3, xan_st_assume_tuple_len/3, xan_vc_resolve_local_kind/4, xan_bind_tparams/3, xan_unify_one/4, xan_unify_list/4, xan_extract_field_types/2, xan_resolve_tp_args/3, xan_lookup_struct_op/3, xan_lookup_struct_field_op/6, xan_vc_eval_args_typed/5, xan_vc_eval_args_typed_loop/5, xan_vc_eval_args_step_k/6, xan_vc_expected_adt_arg_ks/3, xan_vc_expected_struct_arg_ks/3, xan_vc_eval_args/4, xan_vc_eval_args_loop/4, xan_vc_rev_arg_brs/2, xan_vc_eval_args_step/5, xan_vc_append_arg_results/4, xan_vc_prove_pred/5, xan_vc_assume_pred_list/5, xan_vc_assume_preds/4, xan_vc_prove_preds_on_st/5, xan_vc_eval_cond/4, xan_vc_ests_states/2, xan_vc_cond_and_ests/4, xan_vc_cond_and/5, xan_vc_cond_or_ests/4, xan_vc_cond_or/5, xan_vc_cond_map_list/6, xan_vc_cond_over_env_sts/5, xan_vc_cond_from_bool_brs/3, xan_int_operands_ok_p/3, xan_exint_ish_p/1, xan_arith_result_kind/3, xan_vc_cond_cmp_brs/5, xan_kind_list_decidable_eq_p/4, xan_data_variants_decidable_eq_p/5, xan_kind_decidable_eq_p/4, xan_kind_runtime_equal_p/1, xan_vc_cond_equal_brs/4, xan_vc_cond_eq_brs/3, xan_all_nonnull_validated_p/1, xan_nonnull_validated_kind_p/1, xan_type_pred_op_p/1, xan_narrow_pred_op_p/1, xan_fixnump_true_kind/1, xan_fixnump_int_src_p/1, xan_pred_kind_match/2, xan_kind_atomic_members/1, xan_filter_pred_members/4, xan_narrow_kind_by_pred/3, xan_pred_disjoint_tag/1, xan_kind_disjoint_tag/1, xan_st_assert_val_tag_eq/3, xan_st_assert_val_tag_ne/3, xan_vc_split_type_pred_one/4, xan_t15_rec_kind_p/1, xan_vc_cond_fixnump/3, xan_vc_cond_type_pred/4, xan_vc_cond_list_pred/4, xan_vc_eval_let_binds/5, xan_vc_eval_one_bind/8, xan_vc_check_let_kinds/3, xan_vc_declared_bind_kind/2, xan_vc_bind_results/5, xan_vc_eval_progn/5, xan_vc_eval_progn_rest/6, xan_vc_eval_over_ests/5, xan_vc_known_const/2, xan_vc_known_const_loop/4, xan_pow2_loop/2, xan_vc_prove_int_args_range/6, xan_vc_guard_int_args/8, xan_vc_eval_arith_op/4, xan_vc_vec_cap_for/1, xan_vc_prove_vec_elem_range/4, xan_vc_vec_elem_kind/1, xan_all_kinds_equal_loop/2, xan_all_kinds_equal_p/1, xan_vc_vec_op_len_br/5, xan_vc_vec_op_ref_br/5, xan_vc_vec_op_typed_br/5, xan_vc_vec_op_arith_br/5, xan_vc_vec_op_br/5, xan_vc_eval_vec_op/3, xan_vc_eval_safe_stdlib/3, xan_vc_ctor_info_of/2, xan_vc_find_bound_ctor_loop/3, xan_vc_find_bound_ctor/2, xan_pat_wild_like_p/2, xan_pats_any_wild_like_p/2, xan_vc_match_pat/9, xan_vc_match_adt_ctor/8, xan_vc_tag_env/3, xan_vc_field_kinds/5, xan_vc_alloc_adt_fields/4, xan_vc_add_adt_sizeof_eq/4, xan_vc_sum_adt_sizes/4, xan_vc_match_subpats/7, xan_vc_match_subpat_one/8, xan_vc_match_or_alts/8, xan_vc_match_or_step/9, xan_vc_expand_adt_variants/7, xan_vc_expand_adt_sts/5, xan_pat_is_ctor_refut_p/3, xan_pats_any_ctor_refut_p/3, xan_prescan_nested_pat/4, xan_prescan_ctor_arg/5, xan_prescan_arg_or/5, xan_prescan_ctor_args/6, xan_prescan_top_pat/6, xan_prescan_top_or/6, xan_vc_prescan_match_utd/6, xan_vc_eval_match_clauses/9, xan_st_event_list/4, xan_ev_pat_shape/2, xan_ev_ctor_term_p/2, xan_ev_pat_flat_p/2, xan_ev_pats_flat_p/2, xan_ev_match_kind/3, xan_vc_retype_ctor_brs/4, xan_vc_eval_match_clauses_loop/9, xan_vc_match_arm_sts/10, xan_vc_eval_guard_ests/5, xan_vc_eval_measure_expr/4]).

%% Create the initial symbolic state with canonical boolean literal terms t (id 0), nil (id 1), and t != nil.
xan_st_init() ->
    T0 = al_put(al_put(#{}, 0, al_vec([app, al_cons('bool-lit', true), nil, bool])), 1, al_vec([app, ['bool-lit'], nil, bool])),
    C0 = al_put(al_put(#{}, "bool:t", 0), "bool:nil", 1),
    al_vec([2, T0, C0, nil, nil, [al_cons(0, 1)], 0, 0, nil, nil]).

%% Return the reserved symbolic term ID (0) representing boolean true.
xan_st_true_id() ->
    0.

%% Return the reserved symbolic term ID (1) representing boolean false/nil.
xan_st_false_id() ->
    1.

%% Return the path's trap-event log: (vec kind term-ids) entries for runtime checks that definitely executed.
xan_st_evs(St) ->
    al_vec_get_or(St, 8, nil).

%% Return the equivalence check-mode flag (non-nil: event sites must be justified by the log, never extend it).
xan_st_mode(St) ->
    al_vec_get_or(St, 9, nil).

%% Allocate a new uncached symbolic term ID with the given descriptor in the state.
xan_st_alloc_fresh(St, Desc) ->
    Id = al_at(St, 0),
    al_cons(Id, al_vec([
    al_wrap((Id + 1)),
    al_put(al_at(St, 1), Id, Desc),
    al_at(St, 2),
    al_at(St, 3),
    al_at(St, 4),
    al_at(St, 5),
    al_at(St, 6),
    al_at(St, 7),
    xan_st_evs(St),
    xan_st_mode(St)
])).

%% Hash-cons a deterministic symbolic term by string key so identical expressions share one term ID.
xan_st_alloc_cached(St, Key, Desc) ->
    Tc = al_at(St, 2),
    case maps:is_key(Key, Tc) of
        true -> al_cons(maps:get(Key, Tc, nil), St);
        false ->
            Id = al_at(St, 0),
            al_cons(Id, al_vec([
    al_wrap((Id + 1)),
    al_put(al_at(St, 1), Id, Desc),
    al_put(Tc, Key, Id),
    al_at(St, 3),
    al_at(St, 4),
    al_at(St, 5),
    al_at(St, 6),
    al_at(St, 7),
    xan_st_evs(St),
    xan_st_mode(St)
]))
    end.

%% Conjoin a canonical linear inequality hypothesis (lin <= 0) onto a symbolic path state.
xan_st_add_le(St, Lin) ->
    al_vec([
        al_at(St, 0),
        al_at(St, 1),
        al_at(St, 2),
        al_cons(Lin, al_at(St, 3)),
        al_at(St, 4),
        al_at(St, 5),
        al_at(St, 6),
        al_at(St, 7),
        xan_st_evs(St),
        xan_st_mode(St)
    ]).

%% Conjoin an exact integer equality (lin = 0) as both lin <= 0 and -lin <= 0.
xan_st_add_eq_int(St, Lin) ->
    xan_st_add_le(xan_st_add_le(St, Lin), xan_lin_neg(Lin)).

%% Record a term equality hypothesis (t1 = t2), also adding linear equalities when both terms are integers.
xan_st_add_teq(St, T1, T2) ->
    case (T1 =:= T2) of
        true -> St;
        false ->
            S1 = al_vec([
                al_at(St, 0),
                al_at(St, 1),
                al_at(St, 2),
                al_at(St, 3),
                al_cons(al_cons(T1, T2), al_at(St, 4)),
                al_at(St, 5),
                al_at(St, 6),
                al_at(St, 7),
                xan_st_evs(St),
                xan_st_mode(St)
            ]),
            Terms = al_at(S1, 1),
            case (al_truthy(xan_term_is_int_p(T1, Terms)) andalso al_truthy(xan_term_is_int_p(T2, Terms))) of
                true -> xan_st_add_eq_int(S1, xan_lin_diff(T1, T2));
                false -> S1
            end
    end.

%% Record a term disequality hypothesis (t1 != t2) onto a symbolic path state.
xan_st_add_tne(St, T1, T2) ->
    al_vec([
        al_at(St, 0),
        al_at(St, 1),
        al_at(St, 2),
        al_at(St, 3),
        al_at(St, 4),
        al_cons(al_cons(T1, T2), al_at(St, 5)),
        al_at(St, 6),
        al_at(St, 7),
        xan_st_evs(St),
        xan_st_mode(St)
    ]).

%% Increment the state's verified VC and kernel-checked certificate counters.
xan_st_bump_vc(St, NVc, NCert) ->
    al_vec([
        al_at(St, 0),
        al_at(St, 1),
        al_at(St, 2),
        al_at(St, 3),
        al_at(St, 4),
        al_at(St, 5),
        al_wrap((al_at(St, 6) + NVc)),
        al_wrap((al_at(St, 7) + NCert)),
        xan_st_evs(St),
        xan_st_mode(St)
    ]).

%% Return the state with a replaced trap-event log and check-mode flag (all path facts and counters kept).
xan_st_with_evs(St, Evs, Mode) ->
    al_vec([
        al_at(St, 0),
        al_at(St, 1),
        al_at(St, 2),
        al_at(St, 3),
        al_at(St, 4),
        al_at(St, 5),
        al_at(St, 6),
        al_at(St, 7),
        Evs,
        Mode
    ]).

%% Intern a cached symbolic term constrained to equal a specific exact BigInt constant.
xan_st_int_const(St, N) ->
    Key = ("int:" ++ al_str(N)),
    Tc = al_at(St, 2),
    case maps:is_key(Key, Tc) of
        true -> al_cons(maps:get(Key, Tc, nil), St);
        false ->
            Ar = xan_st_alloc_cached(St, Key, al_vec([var, ("__c_" ++ al_str(N)), int])),
            Id = al_car(Ar),
            S1 = al_cdr(Ar),
            S2 = xan_st_add_eq_int(S1, xan_lin_add(xan_lin_var(Id), xan_lin_const((0 - N)))),
            al_cons(Id, S2)
    end.

%% Intern a cached symbolic literal term (string, symbol, or empty list) with its semantic kind.
xan_st_lit(St, Val, Kind) ->
    Key = ("lit:" ++ al_str(Kind) ++ ":" ++ al_str(Val)),
    xan_st_alloc_cached(St, Key, al_vec([app, al_cons(lit, Val), nil, Kind])).

%% Conjoin lower and upper integer range hypotheses (lo <= vid <= hi) onto a symbolic state.
xan_st_assume_range(St, Vid, Lo, Hi) ->
    S1 = xan_st_add_le(St, xan_lin_add(xan_lin_var_c(Vid, -1), xan_lin_const(Lo))),
    S2 = xan_st_add_le(S1, xan_lin_add(xan_lin_var(Vid), xan_lin_const((0 - Hi)))),
    S2.

%% Intern the cached non-negative container length term vlen(vid) bounded by [0, xan-vlen-max].
xan_st_vlen(St, Vid) ->
    Key = ("vlen:" ++ al_str(Vid)),
    Tc = al_at(St, 2),
    case maps:is_key(Key, Tc) of
        true -> al_cons(maps:get(Key, Tc, nil), St);
        false ->
            Ar = xan_st_alloc_cached(St, Key, al_vec([app, vlen, [Vid], int])),
            Lid = al_car(Ar),
            S1 = xan_st_assume_range(al_cdr(Ar), Lid, 0, xan_vlen_max()),
            al_cons(Lid, S1)
    end.

%% Intern the cached positive ADT structural size term sizeof(tid) >= 1 for termination proofs.
xan_st_sizeof(St, Tid) ->
    Key = ("sizeof:" ++ al_str(Tid)),
    Tc = al_at(St, 2),
    case maps:is_key(Key, Tc) of
        true -> al_cons(maps:get(Key, Tc, nil), St);
        false ->
            Ar = xan_st_alloc_cached(St, Key, al_vec([app, sizeof, [Tid], int])),
            Sid = al_car(Ar),
            S1 = xan_st_add_le(al_cdr(Ar), xan_lin_add(xan_lin_var_c(Sid, -1), xan_lin_const(1))),
            al_cons(Sid, S1)
    end.

%% Format a list of argument term IDs into a comma-separated hash-cons key fragment.
xan_ids_key(Ids, Acc) ->
    case (Ids =:= nil orelse Ids =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xan_ids_key(al_cdr(Ids), al_cons(("," ++ al_str(al_car(Ids))), Acc))
    end.

%% Intern a cached uninterpreted/interpreted application term (app op arg-ids kind) in the state, keyed by kind.
xan_st_app(St, OpKey, Op, ArgIds, Kind0) ->
    Kind = xan_t12_term_kind_view(Kind0),
    Key = (OpKey ++ ":" ++ format_sexp(Kind) ++ "(" ++ xan_ids_key(ArgIds, nil) ++ ")"),
    xan_st_alloc_cached(St, Key, al_vec([app, Op, ArgIds, Kind])).

%% Check if a state is dead (contradictory under current path hypotheses)
%% Returns (cons 'dead st-bumped) | (cons 'alive st) | (cons 'kernel-err msg)
xan_st_check_dead(St) ->
    R = xan_prove_refutation(al_at(St, 3), al_at(St, 4), al_at(St, 5), al_at(St, 0), al_at(St, 1)),
    case (al_car(R) =:= ok) of
        true -> al_cons(dead, xan_st_bump_vc(St, 0, 1));
        false -> case (al_car(R) =:= 'kernel-err') of
            true -> R;
            false -> al_cons(alive, St)
        end
    end.

%% Discharge one VC by refuting the state's facts plus the negated-goal hypotheses `hyps`, counting one certified VC.
% local
xan_vc_prove_by_refuting(St, Hyps, Desc) ->
    R = xan_prove_refutation(Hyps, al_at(St, 4), al_at(St, 5), al_at(St, 0), al_at(St, 1)),
    case (al_car(R) =:= ok) of
        true -> al_cons(true, xan_st_bump_vc(St, 1, 1));
        false -> case (al_car(R) =:= 'kernel-err') of
            true -> al_cons(nil, al_cdr(R));
            false -> xan_err_cat("Verification failed: could not prove ", Desc)
        end
    end.

%% Prove a single linear inequality lin <= 0 on state st (by refuting -lin + 1 <= 0, i.e., lin >= 1)
xan_vc_prove_le(St, Lin, Desc) ->
    xan_vc_prove_by_refuting(
        St,
        al_cons(xan_lin_add(xan_lin_neg(Lin), xan_lin_const(1)), al_at(St, 3)),
        Desc
    ).

%% Prove integer non-zero (v != 0) by refuting v = 0
xan_vc_prove_nz(St, Vid, Desc) ->
    xan_vc_prove_by_refuting(
        St,
        [xan_lin_var(Vid) | al_cons(xan_lin_var_c(Vid, -1), al_at(St, 3))],
        Desc
    ).

%% Prove 0 <= idx < len for a vector/tuple access, labelling both VCs with the access description prefix.
% local
xan_vc_prove_index(St, Idx, LenId, What) ->
    xan_let_ok(
        (r1(xan_vc_prove_le(St, xan_lin_var_c(Idx, -1), (What ++ " index >= 0"))))(),
        xan_vc_prove_le(r1, xan_lin_lt(Idx, LenId), (What ++ " index < len"))
    ).

%% Prove integer equality v1 = v2
xan_vc_prove_int_eq(St, V1, V2, Desc) ->
    xan_let_ok(
        (r1(xan_vc_prove_le(St, xan_lin_diff(V1, V2), Desc)))(),
        xan_vc_prove_le(r1, xan_lin_diff(V2, V1), Desc)
    ).

%% Prove range lo <= vid <= hi
xan_vc_prove_range(St, Vid, Lo, Hi, Desc) ->
    xan_let_ok(
        (r1(
            xan_vc_prove_le(
                St,
                xan_lin_add(xan_lin_var_c(Vid, -1), xan_lin_const(Lo)),
                (Desc ++ " >= " ++ al_str(Lo))
            )
        ))(),
        xan_vc_prove_le(
            r1,
            xan_lin_add(xan_lin_var(Vid), xan_lin_const((0 - Hi))),
            (Desc ++ " <= " ++ al_str(Hi))
        )
    ).

%% Prove all states in a list are dead (used for proving any boolean condition!)
xan_vc_refute_all_states(Sts, Desc, VcAcc, CertAcc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> [true | al_cons(VcAcc, CertAcc)];
        false ->
            St = al_car(Sts),
            R = xan_prove_refutation(al_at(St, 3), al_at(St, 4), al_at(St, 5), al_at(St, 0), al_at(St, 1)),
            case (al_car(R) =:= ok) of
                true -> xan_vc_refute_all_states(al_cdr(Sts), Desc, al_wrap((VcAcc + 1)), al_wrap((CertAcc + 1)));
                false -> case (al_car(R) =:= 'kernel-err') of
                    true -> al_cons(nil, al_cdr(R));
                    false -> xan_err_cat("Verification failed: could not prove ", Desc)
                end
            end
    end.

%% Filter out provably dead states from a list (with branch limit!)
xan_vc_prune_states(Sts, Acc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Dr = xan_st_check_dead(al_car(Sts)),
            case (al_car(Dr) =:= 'kernel-err') of
                true -> al_cons(nil, al_cdr(Dr));
                false -> case (al_car(Dr) =:= dead) of
                    true -> xan_vc_prune_states(al_cdr(Sts), Acc);
                    false -> xan_vc_prune_states(al_cdr(Sts), al_cons(al_cdr(Dr), Acc))
                end
            end
    end.

%% Filter out provably dead (value, kind, state) evaluation branches using the kernel-gated refuter.
xan_vc_prune_branches(Brs, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Br = al_car(Brs),
            Dr = xan_st_check_dead(al_at(Br, 2)),
            case (al_car(Dr) =:= 'kernel-err') of
                true -> al_cons(nil, al_cdr(Dr));
                false -> case (al_car(Dr) =:= dead) of
                    true -> xan_vc_prune_branches(al_cdr(Brs), Acc);
                    false -> xan_vc_prune_branches(al_cdr(Brs), al_cons(al_vec([al_at(Br, 0), al_at(Br, 1), al_cdr(Dr)]), Acc))
                end
            end
    end.

%% Does kind k occur in the kind list ks (exact `equal`, kinds may carry pattern or type text)?
xan_ev_kind_in_p(K, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case (K =:= al_car(Ks)) of
            true -> true;
            false -> xan_ev_kind_in_p(K, al_cdr(Ks))
        end
    end.

%% Are terms a and b provably equal on this path (identical ids, or a kernel-certified refutation of a != b)?
xan_ev_term_eq_p(St, A, B) ->
    case (A =:= B) of
        true -> true;
        false -> case (not (xan_term_kind(A, al_at(St, 1)) =:= xan_term_kind(B, al_at(St, 1)))) of
            true -> nil;
            false -> (al_car(xan_st_check_dead(xan_st_add_tne(St, A, B))) =:= dead)
        end
    end.

%% Are two term-id lists of equal length pairwise provably equal on this path?
xan_ev_terms_eq_p(St, As, Bs) ->
    case ((As =:= nil orelse As =:= []) andalso (Bs =:= nil orelse Bs =:= [])) of
        true -> true;
        false -> case ((As =:= nil orelse As =:= []) orelse (Bs =:= nil orelse Bs =:= [])) of
            true -> nil;
            false -> case al_truthy(xan_ev_term_eq_p(St, al_car(As), al_car(Bs))) of
                true -> xan_ev_terms_eq_p(St, al_cdr(As), al_cdr(Bs));
                false -> nil
            end
        end
    end.

%% Does the event log hold an event whose kind is in ks and whose terms are provably equal to tids?
xan_ev_logged_p(St, Ks, Tids, Evs) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> nil;
        false -> case (al_truthy(xan_ev_kind_in_p(al_at(al_car(Evs), 0), Ks)) andalso
            al_truthy(xan_ev_terms_eq_p(St, al_at(al_car(Evs), 1), Tids))) of
            true -> true;
            false -> xan_ev_logged_p(St, Ks, Tids, al_cdr(Evs))
        end
    end.

%% Append a path fact (never a runtime check) to the trap-event log in every mode, e.g. a `deriv` (r a b) entry.
xan_st_add_ev_fact(St, Kind, Tids) ->
    xan_st_with_evs(St, al_cons(al_vec([Kind, Tids]), xan_st_evs(St)), xan_st_mode(St)).

%% Record an `int-ok` fact for every validated i64 constructor argument: a payload or generic field read back from the
%% freshly built value is bound unvalidated, yet is that same integer term. The fact only ever justifies such an exact
%% read-back (xan-ev-int-ok-rb-p), never a term that is merely provably equal to the argument.
xan_st_add_int_facts(St, Aids, Aks) ->
    case ((Aids =:= nil orelse Aids =:= []) orelse (Aks =:= nil orelse Aks =:= [])) of
        true -> St;
        false -> case al_truthy(xan_int_k_p(al_car(Aks))) of
            true -> xan_st_add_int_facts(xan_st_add_ev_fact(St, 'int-ok', [al_car(Aids)]), al_cdr(Aids), al_cdr(Aks));
            false -> xan_st_add_int_facts(St, al_cdr(Aids), al_cdr(Aks))
        end
    end.

%% Is term id x in the id list xs?
xan_ev_id_in_p(X, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (X =:= al_car(Xs)) of
            true -> true;
            false -> xan_ev_id_in_p(X, al_cdr(Xs))
        end
    end.

%% Seed the integer-known id set with the terms of logged int/fix61/raw64 checks (runtime checks that executed).
xan_ev_int_seed(Evs, Acc) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> Acc;
        false -> case al_truthy(xan_ev_kind_in_p(al_at(al_car(Evs), 0), [int, fix, raw])) of
            true -> xan_ev_int_seed(al_cdr(Evs), al_cons(al_car(al_at(al_car(Evs), 1)), Acc));
            false -> xan_ev_int_seed(al_cdr(Evs), Acc)
        end
    end.

%% Collect the argument term ids of the `int-ok` facts on this path (validated i64 constructor arguments).
xan_ev_int_ok_ids(Evs, Acc) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> Acc;
        false -> case (al_at(al_car(Evs), 0) =:= 'int-ok') of
            true -> xan_ev_int_ok_ids(al_cdr(Evs), al_cons(al_car(al_at(al_car(Evs), 1)), Acc));
            false -> xan_ev_int_ok_ids(al_cdr(Evs), Acc)
        end
    end.

%% Is term tid an exact read-back of a validated i64 constructor argument (an `int-ok` id in oks)? Either that argument's
%% own term (a match binder on a constructor term binds the payload term itself) or a struct accessor applied directly to
%% an `smake` term whose accessed argument is one. Structural only: a term that is merely provably equal to such an
%% argument (through a requires equality that never ran, say) is not a read-back, so an unrelated constructor call on a
%% validated x can never stand in for an integer check on an unvalidated element (rev-1 R34 HIGH-2).
xan_ev_int_ok_rb_p(St, Tid, Oks) ->
    case xan_ev_id_in_p(Tid, Oks) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                D = maps:get(Tid, al_at(St, 1), nil),
                case (not (D =:= nil orelse D =:= [])) of
                    true ->
                        case (al_at(D, 0) =:= app) of
                            true ->
                                case al_pairp(al_at(D, 1)) of
                                    true ->
                                        case (al_car(al_at(D, 1)) =:= sget) of
                                            true ->
                                                case al_pairp(al_at(D, 2)) of
                                                    true ->
                                                        begin
                                                            Sd = maps:get(al_car(al_at(D, 2)), al_at(St, 1), nil),
                                                            case (not (Sd =:= nil orelse Sd =:= [])) of
                                                                true ->
                                                                    case (al_at(Sd, 0) =:= app) of
                                                                        true ->
                                                                            case al_pairp(al_at(Sd, 1)) of
                                                                                true ->
                                                                                    case (al_car(al_at(Sd, 1)) =:= smake) of
                                                                                        true ->
                                                                                            case (al_cdr(al_at(Sd, 1)) =:= al_car(al_cdr(al_at(D, 1)))) of
                                                                                                true ->
                                                                                                    begin
                                                                                                        Aid = al_nth(al_cdr(al_cdr(al_at(D, 1))), al_at(Sd, 2)),
                                                                                                        case (not (Aid =:= nil orelse Aid =:= [])) of true -> xan_ev_id_in_p(Aid, Oks); false -> nil end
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
            end
    end.

%% Add every derivation operand that is an exact int-ok read-back to an integer-known id set.
xan_ev_int_rb_seed(St, Evs, Oks, Acc) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> Acc;
        false -> case (al_at(al_car(Evs), 0) =:= deriv) of
            true -> Ids = al_at(al_car(Evs), 1),
            A1 = case ((not al_truthy(xan_ev_id_in_p(al_nth(1, Ids), Acc))) andalso
                al_truthy(xan_ev_int_ok_rb_p(St, al_nth(1, Ids), Oks))) of
                true -> al_cons(al_nth(1, Ids), Acc);
                false -> Acc
            end,
            A2 = case ((not al_truthy(xan_ev_id_in_p(al_nth(2, Ids), A1))) andalso
                al_truthy(xan_ev_int_ok_rb_p(St, al_nth(2, Ids), Oks))) of
                true -> al_cons(al_nth(2, Ids), A1);
                false -> A1
            end,
            xan_ev_int_rb_seed(St, al_cdr(Evs), Oks, A2);
            false -> xan_ev_int_rb_seed(St, al_cdr(Evs), Oks, Acc)
        end
    end.

%% One closure step over `deriv` (r a b) facts: r known gives a and b; a and b known give r.
xan_ev_int_step(K, Evs) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> K;
        false ->
            E = al_car(Evs),
            case (not (al_at(E, 0) =:= deriv)) of
                true -> xan_ev_int_step(K, al_cdr(Evs));
                false ->
                    Ids = al_at(E, 1),
                    R = al_nth(0, Ids),
                    A = al_nth(1, Ids),
                    B = al_nth(2, Ids),
                    K1 = case al_truthy(xan_ev_id_in_p(R, K)) of
                        true -> Ka = case al_truthy(xan_ev_id_in_p(A, K)) of
                            true -> K;
                            false -> al_cons(A, K)
                        end,
                        case al_truthy(xan_ev_id_in_p(B, Ka)) of
                            true -> Ka;
                            false -> al_cons(B, Ka)
                        end;
                        false -> case (al_truthy(xan_ev_id_in_p(A, K)) andalso al_truthy(xan_ev_id_in_p(B, K))) of
                            true -> al_cons(R, K);
                            false -> K
                        end
                    end,
                    xan_ev_int_step(K1, al_cdr(Evs))
            end
    end.

%% Saturate the integer-known id set (each step only grows it; the ids are finite).
xan_ev_int_close(K, Evs) ->
    K2 = xan_ev_int_step(K, Evs),
    case (xan_proper_list_len(K2) =:= xan_proper_list_len(K)) of
        true -> K;
        false -> xan_ev_int_close(K2, Evs)
    end.

%% Does some id of k provably equal term tid on this path?
xan_ev_any_eq_p(St, Tid, K) ->
    case (K =:= nil orelse K =:= []) of
        true -> nil;
        false -> case al_truthy(xan_ev_term_eq_p(St, Tid, al_car(K))) of
            true -> true;
            false -> xan_ev_any_eq_p(St, Tid, al_cdr(K))
        end
    end.

%% Is "term tid is an exact integer" established on this path? Either by a logged int, fix61 or raw64 check (on tid or a
%% provably equal term), closed under derivations, or by an exact read-back of a validated constructor argument (the
%% read-back term itself, or a derivation closed over such read-backs and checks). int-ok facts never close through
%% provable equality: an argument x that some constructor received is not an integer check on any term equal to x.
xan_ev_int_known_p(St, Tid) ->
    Evs = xan_st_evs(St),
    Kc = xan_ev_int_close(xan_ev_int_seed(Evs, nil), Evs),
    case al_truthy(xan_ev_id_in_p(Tid, Kc)) of
        true -> true;
        false -> Oks = xan_ev_int_ok_ids(Evs, nil),
        case ((not (Oks =:= nil orelse Oks =:= [])) andalso al_truthy(xan_ev_int_ok_rb_p(St, Tid, Oks))) of
            true -> true;
            false -> case ((not (Oks =:= nil orelse Oks =:= [])) andalso
                al_truthy(xan_ev_id_in_p(Tid, xan_ev_int_close(xan_ev_int_rb_seed(St, Evs, Oks, Kc), Evs)))) of
                true -> true;
                false -> xan_ev_any_eq_p(St, Tid, Kc)
            end
        end
    end.

%% Is term tid integer-known from exact read-backs alone (an int-ok read-back, or a derivation closed over such
%% read-backs only), with no logged check and no provable equality involved?
xan_ev_int_rb_known_p(St, Tid, Oks) ->
    case xan_ev_int_ok_rb_p(St, Tid, Oks) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xan_ev_id_in_p(
                Tid,
                xan_ev_int_close(xan_ev_int_rb_seed(St, xan_st_evs(St), Oks, nil), xan_st_evs(St))
            )
    end.

%% Can this runtime check never trap? An integer check on an exact read-back of a validated constructor argument (or on a
%% derivation over such read-backs), a two-operand numeric check on two of them, or a fix61/raw64 check on one whose range
%% is provable. Such a vacuous check is no trap event, so normal mode never logs it: re-reading x out of a constructor of x
%% tests nothing, and must never stand in for a real check on another term that a requires equality equates with x
%% (rev-1 R34 HIGH-2). In check mode the same check is still justified through xan-ev-int-known-p.
xan_ev_vacuous_p(St, Kind, Tids) ->
    Oks = xan_ev_int_ok_ids(xan_st_evs(St), nil),
    case (Oks =:= nil orelse Oks =:= []) of
        true -> nil;
        false -> case (Kind =:= int) of
            true -> xan_ev_int_rb_known_p(St, al_car(Tids), Oks);
            false -> case ((Kind =:= num2) orelse (Kind =:= num2d) orelse (Kind =:= num2i)) of
                true -> case al_truthy(xan_ev_int_rb_known_p(St, al_car(Tids), Oks)) of
                    true ->
                        xan_ev_int_rb_known_p(St, al_car(al_cdr(Tids)), Oks);
                    false -> nil
                end;
                false -> case ((Kind =:= fix) orelse (Kind =:= raw)) of
                    true -> case al_truthy(xan_ev_int_rb_known_p(St, al_car(Tids), Oks)) of
                        true ->
                            al_car(case (Kind =:= fix) of
    true -> xan_vc_prove_range(St, al_car(Tids), xan_fx_min(), xan_fx_max(), "vacuous fix61 check");
    false -> xan_vc_prove_range(St, al_car(Tids), xan_i64_raw_min(), xan_i64_raw_max(), "vacuous raw64 check")
end);
                        false -> nil
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Error for a runtime check that the other body never performed (so one body may trap where the other returns); the
%% equivalence driver prefixes the function name.
xan_ev_fail(Kind) ->
    al_cons(nil, ("runtime check (" ++ format_sexp(Kind) ++ ") performed by one body is missing from the other, so one may trap where the other returns")).

%% Justify one check-mode event: an identical-kind logged event on provably equal terms, an integer check implied
%% by a logged integer/range check (two known-integer operands never trap: a divisor was proved nonzero on this path),
%% or a fix61/raw64 range provable from the path once integrality is known.
xan_ev_justify(St, Kind, Tids) ->
    case al_truthy(xan_ev_logged_p(
        St,
        case (Kind =:= raw) of
            true -> [raw, fix];
            false -> [Kind]
        end,
        Tids,
        xan_st_evs(St)
    )) of
        true -> al_cons(true, St);
        false -> case ((Kind =:= int) andalso al_truthy(xan_ev_int_known_p(St, al_car(Tids)))) of
            true -> al_cons(true, St);
            false -> case (((Kind =:= num2) orelse (Kind =:= num2d) orelse (Kind =:= num2i)) andalso
                al_truthy(xan_ev_int_known_p(St, al_car(Tids))) andalso
                al_truthy(xan_ev_int_known_p(St, al_car(al_cdr(Tids))))) of
                true -> al_cons(true, St);
                false -> case (((Kind =:= fix) orelse (Kind =:= raw)) andalso al_truthy(xan_ev_int_known_p(St, al_car(Tids)))) of
                    true -> R = case (Kind =:= fix) of
                        true -> xan_vc_prove_range(St, al_car(Tids), xan_fx_min(), xan_fx_max(), "equivalence fix61 check");
                        false ->
                            xan_vc_prove_range(
                                St,
                                al_car(Tids),
                                xan_i64_raw_min(),
                                xan_i64_raw_max(),
                                "equivalence raw64 check"
                            )
                    end,
                    case al_truthy(al_car(R)) of
                        true -> R;
                        false -> xan_ev_fail(Kind)
                    end;
                    false -> xan_ev_fail(Kind)
                end
            end
        end
    end.

%% Record (normal mode), justify (check mode) or ignore (mode 'off) one runtime-check event on a path state; a check that
%% can never trap (xan-ev-vacuous-p) is not recorded.
xan_st_event(St, Kind, Tids) ->
    M = xan_st_mode(St),
    case (M =:= nil orelse M =:= []) of
        true -> case al_truthy(xan_ev_vacuous_p(St, Kind, Tids)) of
            true -> al_cons(true, St);
            false -> al_cons(true, xan_st_with_evs(St, al_cons(al_vec([Kind, Tids]), xan_st_evs(St)), nil))
        end;
        false -> case (M =:= off) of
            true -> al_cons(true, St);
            false -> xan_ev_justify(St, Kind, Tids)
        end
    end.

%% Silence event logging/checking on a state (contract evaluation is never executed by compiled code).
xan_st_ev_off(St) ->
    xan_st_with_evs(St, xan_st_evs(St), off).

%% Restore the trap-event log and mode of `from` onto `st` after a silenced contract evaluation.
xan_st_ev_restore(St, From) ->
    xan_st_with_evs(St, xan_st_evs(From), xan_st_mode(From)).

%% Restore the trap-event log and mode of `from` onto every state in a list.
xan_st_ev_restore_list(Sts, From, Acc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> lists:reverse(Acc);
        false -> xan_st_ev_restore_list(al_cdr(Sts), From, al_cons(xan_st_ev_restore(al_car(Sts), From), Acc))
    end.

%% Reset each (env . state) pair to an empty trap-event log in normal mode (the entry state after a silenced requires).
xan_st_ev_reset_ests(Ests, Acc) ->
    case (Ests =:= nil orelse Ests =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xan_st_ev_reset_ests(
                al_cdr(Ests),
                al_cons(al_cons(al_car(al_car(Ests)), xan_st_with_evs(al_cdr(al_car(Ests)), nil, nil)), Acc)
            )
    end.

%% Global VC Environment accessors
%% genv = (vec smap dmap vmap fnmap tsigs cg cur-fn cur-p-ids cur-decs cur-adt-ps inline-depth sopmap tctx)
%% Return the struct declarations map from the global VC environment.
xan_ge_smap(G) ->
    al_at(G, 0).

%% Return the ADT data declarations map from the global VC environment.
xan_ge_dmap(G) ->
    al_at(G, 1).

%% Return the ADT variant-to-declaration map from the global VC environment.
xan_ge_vmap(G) ->
    al_at(G, 2).

%% Return the parsed defun declarations map from the global VC environment.
xan_ge_fnmap(G) ->
    al_at(G, 3).

%% Return the verified typed function signatures map from the global VC environment.
xan_ge_tsigs(G) ->
    al_at(G, 4).

%% Return the pure function call graph from the global VC environment.
xan_ge_cg(G) ->
    al_at(G, 5).

%% Return the currently verified function name (or nil in contract/equiv contexts to disable self-IH).
xan_ge_cur_fn(G) ->
    al_at(G, 6).

%% Return the symbolic parameter term IDs of the currently verified function.
xan_ge_cur_pids(G) ->
    al_at(G, 7).

%% Return the evaluated entry decreases-measure term IDs for the currently verified recursive function.
xan_ge_cur_decs(G) ->
    al_at(G, 8).

%% Return the (param-index . term-id) list of ADT parameters used for structural termination.
xan_ge_cur_adts(G) ->
    al_at(G, 9).

%% Return the current non-recursive callee inlining depth (capped at 4).
xan_ge_idepth(G) ->
    al_at(G, 10).

%% Return the struct operator lookup table (make-S, S-f, S-with-f) from the global VC environment.
xan_ge_sopmap(G) ->
    al_at(G, 11).

%% Return the type resolution context (vec tmap norm-amap tp-bind tp-set ep-set) from the global VC environment.
xan_ge_tctx(G) ->
    al_at(G, 12).

%% Return type parameter kinds for annotations in the current function's expressions.
xan_ge_tparams(G) ->
    Tc = al_vec_get_or(G, 12, nil),
    case (Tc =:= nil orelse Tc =:= []) of
        true -> nil;
        false -> al_at(Tc, 2)
    end.

%% Change lexical type scope when entering a callee while preserving the verification context.
xan_ge_with_scope(G, Depth, TpBind) ->
    Otctx = al_vec_get_or(G, 12, nil),
    Ntctx = case (Otctx =:= nil orelse Otctx =:= []) of
        true -> nil;
        false -> al_vec([al_at(Otctx, 0), al_at(Otctx, 1), TpBind, al_at(Otctx, 3), al_at(Otctx, 4)])
    end,
    al_vec([
        al_at(G, 0),
        al_at(G, 1),
        al_at(G, 2),
        al_at(G, 3),
        al_at(G, 4),
        al_at(G, 5),
        al_at(G, 6),
        al_at(G, 7),
        al_at(G, 8),
        al_at(G, 9),
        Depth,
        al_at(G, 11),
        Ntctx
    ]).

%% Clone the global VC environment for inlining a callee with updated depth and callee type context.
xan_ge_with_inline(G, D, NewTctx) ->
    al_vec([
        al_at(G, 0),
        al_at(G, 1),
        al_at(G, 2),
        al_at(G, 3),
        al_at(G, 4),
        al_at(G, 5),
        al_at(G, 6),
        al_at(G, 7),
        al_at(G, 8),
        al_at(G, 9),
        D,
        al_at(G, 11),
        NewTctx
    ]).

%% Clone the global VC environment for verifying a lambda body with self-recursion IH disabled.
xan_ge_for_lambda(G) ->
    al_vec([
        al_at(G, 0),
        al_at(G, 1),
        al_at(G, 2),
        al_at(G, 3),
        al_at(G, 4),
        al_at(G, 5),
        nil,
        al_at(G, 7),
        nil,
        al_at(G, 9),
        al_at(G, 10),
        al_at(G, 11),
        al_at(G, 12)
    ]).

%% Constrain vlen(vid) = n exactly (a literal or fixed-arity vector/tuple term).
xan_st_assume_vlen(St, Vid, N) ->
    Lr = xan_st_vlen(St, Vid),
    xan_st_add_eq_int(al_cdr(Lr), xan_lin_add(xan_lin_var(al_car(Lr)), xan_lin_const((0 - N)))).

%% Constrain vlen(vid) = N for a fixed-arity (tuple T1 ... TN) symbolic term.
xan_st_assume_tuple_len(St, Vid, Tk) ->
    xan_st_assume_vlen(St, Vid, xan_proper_list_len(al_cdr(Tk))).

%% Resolve a raw type expression inside a function body (bind/mv-let/lambda) into (expanded-type . kind).
xan_vc_resolve_local_kind(RawTy, Genv, AllowVal, Ctx) ->
    Tctx = xan_ge_tctx(Genv),
    Tmap = al_at(Tctx, 0),
    NormAmap = al_at(Tctx, 1),
    TpBind = al_at(Tctx, 2),
    TpSet = al_at(Tctx, 3),
    EpSet = al_at(Tctx, 4),
    xan_let_ok(
        (exp(
            case al_truthy(AllowVal) of
                true -> xan_resolve_ret_type_expr(RawTy, Tmap, NormAmap, TpSet, EpSet, Ctx);
                false -> xan_resolve_type_expr(RawTy, Tmap, NormAmap, TpSet, EpSet, Ctx)
            end
        ))(),
        case al_truthy(xan_type_mentions_future_p(exp, xan_ge_smap(Genv), xan_ge_dmap(Genv), #{})) of
            true -> al_cons(nil, ("Verification error in " ++ Ctx ++ ": future / (future T) is impure concurrency and fails closed"));
            false -> K = xan_type_kind(exp, xan_ge_smap(Genv), xan_ge_dmap(Genv), TpBind),
            case (K =:= nil orelse K =:= []) of
                true -> al_cons(nil, ("Unmodeled type in " ++ Ctx ++ ": " ++ al_str(exp)));
                false -> [true | al_cons(exp, K)]
            end
        end
    ).

%% Build type-param binding map from formal tparams and actual type-arg kinds
xan_bind_tparams(Tps, Ks, M) ->
    case ((Tps =:= nil orelse Tps =:= []) orelse (Ks =:= nil orelse Ks =:= [])) of
        true -> M;
        false -> xan_bind_tparams(al_cdr(Tps), al_cdr(Ks), al_put(M, al_car(Tps), al_car(Ks)))
    end.

%% Unify formal type expression against actual kind to infer polymorphic type parameters (an unvalidated actual
%% binds through its validated shape; trust is tracked on values, never inside type arguments).
xan_unify_one(Fty0, Ak0, TpSet, Bind) ->
    Ak = xan_strip_utd(Ak0),
    Fty = xan_t12_fty_base(Fty0),
    case (is_atom(Fty) andalso maps:is_key(Fty, TpSet)) of
        true -> case maps:is_key(Fty, Bind) of
            true ->
                Prev = maps:get(Fty, Bind, nil),
                case al_truthy(xan_kind_compat_p(Ak, Prev)) of
                    true -> al_cons(true, Bind);
                    false -> case (al_truthy(xan_t12_ref_k_p(Prev)) andalso
                        al_truthy(xan_kind_compat_p(Ak, xan_t12_ref_k_base(Prev)))) of
                        true -> al_cons(true, Bind);
                        false -> case ((Prev =:= 'empty-list') andalso al_truthy(xan_list_kind_p(Ak))) of
                            true -> al_cons(true, al_put(Bind, Fty, Ak));
                            false -> case ((Prev =:= null) andalso
                                (al_truthy(xan_list_kind_p(Ak)) orelse al_truthy(xan_opt_kind_p(Ak)) orelse (Ak =:= bool))) of
                                true -> al_cons(true, al_put(Bind, Fty, Ak));
                                false -> [nil]
                            end
                        end
                    end
                end;
            false -> al_cons(true, al_put(Bind, Fty, Ak))
        end;
        false -> case ((is_list(Fty) andalso Fty =/= []) andalso
            al_truthy(xan_proper_list_p(Fty)) andalso
            is_atom(al_car(Fty))) of
            true -> Hs = string:lowercase(al_str(al_car(Fty))),
            N = xan_proper_list_len(Fty),
            case ((Hs =:= "?") andalso (N =:= 2)) of
                true -> case al_truthy(xan_opt_kind_p(Ak)) of
                    true -> xan_unify_one(al_car(al_cdr(Fty)), al_cdr(Ak), TpSet, Bind);
                    false -> case (Ak =:= null) of
                        true -> al_cons(true, Bind);
                        false -> xan_unify_one(al_car(al_cdr(Fty)), Ak, TpSet, Bind)
                    end
                end;
                false -> case ((Hs =:= "tuple") andalso (N >= 2) andalso al_truthy(xan_tuple_kind_p(Ak))) of
                    true -> xan_unify_list(al_cdr(Fty), al_cdr(Ak), TpSet, Bind);
                    false -> case ((Hs =:= "values") andalso (N >= 2) andalso al_truthy(xan_values_kind_p(Ak))) of
                        true -> xan_unify_list(al_cdr(Fty), al_cdr(Ak), TpSet, Bind);
                        false -> case ((Hs =:= "list") andalso
                            (N =:= 2) andalso
                            (is_list(Ak) andalso Ak =/= []) andalso
                            (al_car(Ak) =:= list)) of
                            true -> xan_unify_one(al_car(al_cdr(Fty)), al_cdr(Ak), TpSet, Bind);
                            false -> case ((Hs =:= "pid") andalso
                                (N =:= 2) andalso
                                (is_list(Ak) andalso Ak =/= []) andalso
                                (al_car(Ak) =:= pid)) of
                                true -> xan_unify_one(al_car(al_cdr(Fty)), al_cdr(Ak), TpSet, Bind);
                                false -> case ((Hs =:= "or") andalso
                                    (N >= 3) andalso
                                    al_truthy(xan_union_kind_p(Ak)) andalso
                                    (xan_proper_list_len(al_cdr(Fty)) =:= xan_proper_list_len(al_cdr(Ak)))) of
                                    true -> xan_unify_list(al_cdr(Fty), al_cdr(Ak), TpSet, Bind);
                                    false -> case (((Hs =:= "vec") orelse (Hs =:= "!vec")) andalso
                                        (N =:= 2) andalso
                                        (is_list(Ak) andalso Ak =/= []) andalso
                                        (al_car(Ak) =:= vec)) of
                                        true -> xan_unify_one(al_car(al_cdr(Fty)), al_cdr(Ak), TpSet, Bind);
                                        false -> case ((Hs =:= "pvec") andalso
                                            (N =:= 2) andalso
                                            (is_list(Ak) andalso Ak =/= []) andalso
                                            (al_car(Ak) =:= pvec)) of
                                            true -> xan_unify_one(al_car(al_cdr(Fty)), al_cdr(Ak), TpSet, Bind);
                                            false -> case (((Hs =:= "map") orelse (Hs =:= "!map")) andalso
                                                (N =:= 3) andalso
                                                (is_list(Ak) andalso Ak =/= []) andalso
                                                (al_car(Ak) =:= map) andalso
                                                al_pairp(al_cdr(Ak))) of
                                                true -> xan_let_ok(
                                                    (b1(xan_unify_one(al_nth(1, Fty), al_car(al_cdr(Ak)), TpSet, Bind)))(),
                                                    xan_unify_one(al_nth(2, Fty), al_cdr(al_cdr(Ak)), TpSet, b1)
                                                );
                                                false -> case ((Hs =:= "pair") andalso
                                                    (N =:= 3) andalso
                                                    (is_list(Ak) andalso Ak =/= []) andalso
                                                    (al_car(Ak) =:= pair) andalso
                                                    al_pairp(al_cdr(Ak))) of
                                                    true -> xan_let_ok(
                                                        (b1(xan_unify_one(al_nth(1, Fty), al_car(al_cdr(Ak)), TpSet, Bind)))(),
                                                        xan_unify_one(al_nth(2, Fty), al_cdr(al_cdr(Ak)), TpSet, b1)
                                                    );
                                                    false -> case ((Hs =:= "fn") andalso
                                                        ((N =:= 3) orelse (N =:= 4)) andalso
                                                        al_truthy(xan_proper_list_p(al_nth(1, Fty))) andalso
                                                        (is_list(Ak) andalso Ak =/= []) andalso
                                                        ((al_car(Ak) =:= fn) orelse (al_car(Ak) =:= 'fn-eff'))) of
                                                        true -> AkBody = case (al_car(Ak) =:= 'fn-eff') of
                                                            true -> al_cdr(al_cdr(Ak));
                                                            false -> al_cdr(Ak)
                                                        end,
                                                        case (is_list(AkBody) andalso AkBody =/= []) of
                                                            true ->
                                                                xan_let_ok(
                                                                    (b1(xan_unify_list(al_nth(1, Fty), al_car(AkBody), TpSet, Bind)))(),
                                                                    xan_unify_one(al_nth(2, Fty), al_cdr(AkBody), TpSet, b1)
                                                                );
                                                            false -> al_cons(true, Bind)
                                                        end;
                                                        false -> case ((is_list(Ak) andalso Ak =/= []) andalso
                                                            ((al_car(Ak) =:= struct) orelse (al_car(Ak) =:= data)) andalso
                                                            (al_car(Fty) =:= al_car(al_cdr(Ak)))) of
                                                            true -> xan_unify_list(al_cdr(Fty), al_cdr(al_cdr(Ak)), TpSet, Bind);
                                                            false -> al_cons(true, Bind)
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
            false -> al_cons(true, Bind)
        end
    end.

%% Pointwise-unify formal field types against actual argument kinds to infer generic type parameters.
xan_unify_list(Ftys, Aks, TpSet, Bind) ->
    case ((Ftys =:= nil orelse Ftys =:= []) andalso (Aks =:= nil orelse Aks =:= [])) of
        true -> al_cons(true, Bind);
        false -> case ((Ftys =:= nil orelse Ftys =:= []) orelse (Aks =:= nil orelse Aks =:= [])) of
            true -> [nil];
            false -> xan_let_ok(
                (r(xan_unify_one(al_car(Ftys), al_car(Aks), TpSet, Bind)))(),
                xan_unify_list(al_cdr(Ftys), al_cdr(Aks), TpSet, r)
            )
        end
    end.

%% Extract the list of raw field type expressions from (field-name . field-type) specs.
xan_extract_field_types(Fspecs, Acc) ->
    case (Fspecs =:= nil orelse Fspecs =:= []) of
        true -> lists:reverse(Acc);
        false -> xan_extract_field_types(al_cdr(Fspecs), al_cons(al_cdr(al_car(Fspecs)), Acc))
    end.

%% Resolve every formal type parameter against a unification map, failing if any remains unconstrained.
xan_resolve_tp_args(Tps, Bind, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case maps:is_key(al_car(Tps), Bind) of
            true -> xan_resolve_tp_args(al_cdr(Tps), Bind, al_cons(maps:get(al_car(Tps), Bind, nil), Acc));
            false -> [nil]
        end
    end.

%% Lookup struct op kind: returns nil or (vec 'make sname) | (vec 'get sname fidx fty) | (vec 'with sname fidx fty)
xan_lookup_struct_op(Sym, Smap, Snames) ->
    case (Snames =:= nil orelse Snames =:= []) of
        true -> nil;
        false ->
            Sn = al_car(Snames),
            Sstr = string:lowercase(al_str(Sn)),
            Srec = maps:get(Sn, Smap, nil),
            Fields = al_at(Srec, 1),
            case (Sym =:= Sym(("make-" ++ Sstr))) of
                true -> al_vec([make, Sn, Srec]);
                false ->
                    Fr = xan_lookup_struct_field_op(Sym, Sstr, Sn, Srec, Fields, 0),
                    case (not (Fr =:= nil orelse Fr =:= [])) of
                        true -> Fr;
                        false -> xan_lookup_struct_op(Sym, Smap, al_cdr(Snames))
                    end
            end
    end.

%% Match a symbol against a struct's generated field accessor (S-f) or updater (S-with-f) names.
xan_lookup_struct_field_op(Sym, Sstr, Sn, Srec, Fields, Idx) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> nil;
        false ->
            F = al_car(Fields),
            Fstr = string:lowercase(al_str(al_car(F))),
            case (Sym =:= Sym((Sstr ++ "-" ++ Fstr))) of
                true -> al_vec([get, Sn, Srec, Idx, al_cdr(F)]);
                false -> case (Sym =:= Sym((Sstr ++ "-with-" ++ Fstr))) of
                    true -> al_vec([with, Sn, Srec, Idx, al_cdr(F)]);
                    false -> xan_lookup_struct_field_op(Sym, Sstr, Sn, Srec, al_cdr(Fields), al_wrap((Idx + 1)))
                end
            end
    end.

%% Evaluate a list of argument expressions sequentially across branches
%% Returns (cons t (list (vec arg-ids arg-kinds st))) | (cons nil err)
%% Evaluate argument expressions with optional per-argument expected kinds (bidirectional inference)
xan_vc_eval_args_typed(Args, ExpKs, Env, St, Genv) ->
    xan_vc_eval_args_typed_loop(Args, ExpKs, Env, [al_vec([nil, nil, St])], Genv).

%% Sequentially symbolically evaluate argument expressions across live branches with a 128-branch explosion cap.
% -spec xan_vc_eval_args_typed_loop(list(any()), list(any()), any(), any(), any()) -> any().
xan_vc_eval_args_typed_loop(Args, ExpKs, Env, AccBrs, Genv) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(true, xan_vc_rev_arg_brs(AccBrs, nil));
        false ->
            Ek = al_list_head_or(ExpKs, nil),
            NextEks = case (is_list(ExpKs) andalso ExpKs =/= []) of
                true -> al_cdr(ExpKs);
                false -> nil
            end,
            xan_let_ok(
                (r(xan_vc_eval_args_step_k(al_car(Args), Ek, Env, AccBrs, Genv, nil)))(),
                case (xan_proper_list_len(r) > 128) of
                    true -> al_cons(nil, "Verification failed: branch explosion limit (128) exceeded");
                    false -> xan_vc_eval_args_typed_loop(al_cdr(Args), NextEks, Env, r, Genv)
                end
            )
    end.

%% Evaluate one argument expression with its expected kind across all currently accumulated branches.
xan_vc_eval_args_step_k(Arg, Ek, Env, Brs, Genv, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            xan_let_ok(
                (er(xan_vc_eval(Arg, Env, al_at(B, 2), Genv, Ek)))(nacc(xan_vc_append_arg_results(er, al_at(B, 0), al_at(B, 1), Acc))),
                xan_vc_eval_args_step_k(Arg, Ek, Env, al_cdr(Brs), Genv, nacc)
            )
    end.

%% Derive bidirectional expected field kinds for an ADT constructor call from an outer expected data kind.
xan_vc_expected_adt_arg_ks(Cname, Genv, ExpK) ->
    Vrec = maps:get(Cname, xan_ge_vmap(Genv), nil),
    Dname = al_at(Vrec, 0),
    Fspecs = al_at(Vrec, 2),
    case ((is_list(ExpK) andalso ExpK =/= []) andalso
        (al_car(ExpK) =:= data) andalso
        (al_car(al_cdr(ExpK)) =:= Dname)) of
        true ->
            Drec = maps:get(Dname, xan_ge_dmap(Genv), nil),
            TpBind = xan_bind_tparams(al_at(Drec, 0), al_cdr(al_cdr(ExpK)), #{}),
            Fkr = xan_vc_field_kinds(Fspecs, xan_ge_smap(Genv), xan_ge_dmap(Genv), TpBind, nil),
            case al_truthy(al_car(Fkr)) of
                true -> al_cdr(Fkr);
                false -> nil
            end;
        false -> nil
    end.

%% Derive bidirectional expected field kinds for a make-S call from an outer expected struct kind.
xan_vc_expected_struct_arg_ks(Sinfo, Genv, ExpK) ->
    case (al_at(Sinfo, 0) =:= make) of
        true ->
            Sn = al_at(Sinfo, 1),
            Srec = al_at(Sinfo, 2),
            Fspecs = al_at(Srec, 1),
            case ((is_list(ExpK) andalso ExpK =/= []) andalso
                (al_car(ExpK) =:= struct) andalso
                (al_car(al_cdr(ExpK)) =:= Sn)) of
                true ->
                    TpBind = xan_bind_tparams(al_at(Srec, 0), al_cdr(al_cdr(ExpK)), #{}),
                    Fkr = xan_vc_field_kinds(Fspecs, xan_ge_smap(Genv), xan_ge_dmap(Genv), TpBind, nil),
                    case al_truthy(al_car(Fkr)) of
                        true -> al_cdr(Fkr);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Symbolically evaluate a call's argument list without bidirectional expected kinds.
xan_vc_eval_args(Args, Env, St, Genv) ->
    xan_vc_eval_args_typed(Args, nil, Env, St, Genv).

%% Untyped-expectation sequential argument evaluator enforcing the 128-branch cap.
xan_vc_eval_args_loop(Args, Env, AccBrs, Genv) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(true, xan_vc_rev_arg_brs(AccBrs, nil));
        false ->
            xan_let_ok(
                (r(xan_vc_eval_args_step(al_car(Args), Env, AccBrs, Genv, nil)))(),
                case (xan_proper_list_len(r) > 128) of
                    true -> al_cons(nil, "Verification failed: branch explosion limit (128) exceeded");
                    false -> xan_vc_eval_args_loop(al_cdr(Args), Env, r, Genv)
                end
            )
    end.

%% Reverse accumulated per-branch argument ID and kind lists back into left-to-right argument order.
xan_vc_rev_arg_brs(Brs, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Brs),
            xan_vc_rev_arg_brs(
                al_cdr(Brs),
                al_cons(al_vec([lists:reverse(al_at(B, 0)), lists:reverse(al_at(B, 1)), al_at(B, 2)]), Acc)
            )
    end.

%% Evaluate one argument expression without an expected kind across all current branches.
xan_vc_eval_args_step(Arg, Env, Brs, Genv, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            xan_let_ok(
                (er(xan_vc_eval(Arg, Env, al_at(B, 2), Genv, nil)))(nacc(xan_vc_append_arg_results(er, al_at(B, 0), al_at(B, 1), Acc))),
                xan_vc_eval_args_step(Arg, Env, al_cdr(Brs), Genv, nacc)
            )
    end.

%% Extend accumulated argument ID/kind prefixes with each branch, rejecting multi-value (values ...) args.
xan_vc_append_arg_results(ResBrs, PrevIds, PrevKs, Acc) ->
    case (ResBrs =:= nil orelse ResBrs =:= []) of
        true -> al_cons(true, Acc);
        false ->
            Rb = al_car(ResBrs),
            case al_truthy(xan_values_kind_p(al_at(Rb, 1))) of
                true -> al_cons(nil, "Multi-value (values ...) cannot be used in a single-value argument position");
                false ->
                    xan_vc_append_arg_results(
                        al_cdr(ResBrs),
                        PrevIds,
                        PrevKs,
                        al_cons(al_vec([al_cons(al_at(Rb, 0), PrevIds), al_cons(al_at(Rb, 1), PrevKs), al_at(Rb, 2)]), Acc)
                    )
            end
    end.

%% Prove predicate pred holds on state st -> (cons t st-bumped) | (cons nil err)
xan_vc_prove_pred(Pred, Env, St, Genv, Desc) ->
    xan_let_ok(
        (cr(xan_vc_eval_cond(Pred, Env, St, Genv)))(),
        begin
            Fsts = al_cdr(cr),
            xan_let_ok(
                (counts(xan_vc_refute_all_states(Fsts, Desc, 0, 0)))(),
                al_cons(true, xan_st_bump_vc(
                    St,
                    case (al_car(counts) =:= 0) of
                        true -> 1;
                        false -> al_car(counts)
                    end,
                    al_cdr(counts)
                ))
            )
        end
    ).

%% Assume predicate pred holds on a list of states -> (cons t true-states) | (cons nil err)
xan_vc_assume_pred_list(Pred, Env, Sts, Genv, Acc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> xan_vc_prune_states(lists:reverse(Acc), nil);
        false ->
            xan_let_ok(
                (cr(xan_vc_eval_cond(Pred, Env, al_car(Sts), Genv)))(),
                xan_vc_assume_pred_list(Pred, Env, al_cdr(Sts), Genv, xan_rev_append(al_car(cr), Acc))
            )
    end.

%% Progressively assume a sequence of contract precondition predicates, pruning dead states after each.
xan_vc_assume_preds(Preds, Env, Sts, Genv) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> al_cons(true, Sts);
        false ->
            xan_let_ok(
                (r(xan_vc_assume_pred_list(al_car(Preds), Env, Sts, Genv, nil)))(),
                xan_vc_assume_preds(al_cdr(Preds), Env, r, Genv)
            )
    end.

%% Prove every predicate in a contract clause list (requires or ensures) holds on a symbolic state.
xan_vc_prove_preds_on_st(Preds, Env, St, Genv, Ctx) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> al_cons(true, St);
        false ->
            xan_let_ok(
                (r(xan_vc_prove_pred(al_car(Preds), Env, St, Genv, Ctx)))(),
                xan_vc_prove_preds_on_st(al_cdr(Preds), Env, r, Genv, Ctx)
            )
    end.

%% Evaluate a condition expression into (cons t (cons true-states false-states)) | (cons nil err)
xan_vc_eval_cond(Expr, Env, St, Genv) ->
    case (Expr =:= true) of
        true -> [true | [[St]]];
        false -> case (Expr =:= nil orelse Expr =:= []) of
            true -> [true | [nil | [St]]];
            false -> case is_atom(Expr) of
                true -> case (not maps:is_key(Expr, Env)) of
                    true -> xan_err_cat("Unbound variable in condition: ", al_str(Expr));
                    false ->
                        Bk = maps:get(Expr, Env, nil),
                        Vid = al_car(Bk),
                        K = al_cdr(Bk),
                        case (K =:= null) of
                            true -> [true | [nil | [St]]];
                            false -> case (not al_truthy(xan_boolish_kind_p(K))) of
                                true -> xan_err_cat("Non-bool variable used as condition: ", al_str(Expr));
                                false -> xan_let_ok(
                                    (t_pr(xan_vc_prune_states([xan_st_add_tne(St, Vid, xan_st_false_id())], nil)))(f_pr(xan_vc_prune_states([xan_st_add_teq(St, Vid, xan_st_false_id())], nil))),
                                    [true | al_cons('t-pr', 'f-pr')]
                                )
                            end
                        end
                end;
                false -> case ((is_list(Expr) andalso Expr =/= []) andalso
                    al_truthy(xan_proper_list_p(Expr)) andalso
                    is_atom(al_car(Expr))) of
                    true -> Hd = al_car(Expr),
                    Args = al_cdr(Expr),
                    Alen = xan_proper_list_len(Args),
                    case maps:is_key(Hd, Env) of
                        true -> al_cons(nil, ("Hygiene violation: cannot call local variable '" ++ al_str(Hd) ++ "' in condition"));
                        false -> case (Hd =:= 'not') of
                            true -> case (not (Alen =:= 1)) of
                                true -> xan_err_cat("Arity error: 'not' expects 1 argument, got ", al_str(Alen));
                                false ->
                                    xan_let_ok(
                                        (r(xan_vc_eval_cond(al_car(Args), Env, St, Genv)))(),
                                        [true | al_cons(al_cdr(r), al_car(r))]
                                    )
                            end;
                            false -> case (Hd =:= 'and') of
                                true -> xan_vc_cond_and(Args, Env, [St], nil, Genv);
                                false -> case (Hd =:= 'or') of
                                    true -> xan_vc_cond_or(Args, Env, nil, [St], Genv);
                                    false -> case ((Hd =:= '<') orelse
                                        (Hd =:= '<=') orelse
                                        (Hd =:= '>') orelse
                                        (Hd =:= '>=') orelse
                                        (Hd =:= '=') orelse
                                        (Hd =:= 'fx<') orelse
                                        (Hd =:= 'fx<=') orelse
                                        (Hd =:= 'fx>') orelse
                                        (Hd =:= 'fx>=') orelse
                                        (Hd =:= 'fx=')) of
                                        true -> case (not (Alen =:= 2)) of
                                            true -> al_cons(nil, ("Arity error: '" ++ al_str(Hd) ++ "' expects 2 arguments, got " ++ al_str(Alen)));
                                            false ->
                                                IsFx = ((Hd =:= 'fx<') orelse
                                                    (Hd =:= 'fx<=') orelse
                                                    (Hd =:= 'fx>') orelse
                                                    (Hd =:= 'fx>=') orelse
                                                    (Hd =:= 'fx=')),
                                                xan_let_ok(
                                                    (ar(xan_vc_eval_args(Args, Env, St, Genv)))(),
                                                    xan_vc_cond_cmp_brs(Hd, IsFx, ar, nil, nil)
                                                )
                                        end;
                                        false -> case (Hd =:= equal) of
                                            true -> case (not (Alen =:= 2)) of
                                                true -> xan_err_cat("Arity error: 'equal' expects 2 arguments, got ", al_str(Alen));
                                                false -> xan_let_ok((ar(xan_vc_eval_args(Args, Env, St, Genv)))(), xan_vc_cond_equal_brs(ar, Genv, nil, nil))
                                            end;
                                            false -> case (Hd =:= eq) of
                                                true -> case (not (Alen =:= 2)) of
                                                    true -> xan_err_cat("Arity error: 'eq' expects 2 arguments, got ", al_str(Alen));
                                                    false -> xan_let_ok((ar(xan_vc_eval_args(Args, Env, St, Genv)))(), xan_vc_cond_eq_brs(ar, nil, nil))
                                                end;
                                                false -> case ((Hd =:= null) orelse (Hd =:= pairp)) of
                                                    true -> case (not (Alen =:= 1)) of
                                                        true -> al_cons(nil, ("Arity error: '" ++ al_str(Hd) ++ "' expects 1 argument, got " ++ al_str(Alen)));
                                                        false ->
                                                            xan_let_ok(
                                                                (ar(xan_vc_eval(al_car(Args), Env, St, Genv, nil)))(),
                                                                xan_vc_cond_list_pred(Hd, ar, nil, nil)
                                                            )
                                                    end;
                                                    false -> case (Hd =:= fixnump) of
                                                        true -> case (not (Alen =:= 1)) of
                                                            true -> al_cons(nil, ("Arity error: 'fixnump' expects 1 argument, got " ++ al_str(Alen)));
                                                            false -> xan_let_ok((ar(xan_vc_eval(al_car(Args), Env, St, Genv, nil)))(), xan_vc_cond_fixnump(ar, nil, nil))
                                                        end;
                                                        false -> case al_truthy(xan_type_pred_op_p(Hd)) of
                                                            true -> case (not (Alen =:= 1)) of
                                                                true -> al_cons(nil, ("Arity error: '" ++ al_str(Hd) ++ "' expects 1 argument, got " ++ al_str(Alen)));
                                                                false ->
                                                                    xan_let_ok(
                                                                        (ar(xan_vc_eval(al_car(Args), Env, St, Genv, nil)))(),
                                                                        xan_vc_cond_type_pred(Hd, ar, nil, nil)
                                                                    )
                                                            end;
                                                            false -> case ((Hd =:= 'let') orelse (Hd =:= 'par-let') orelse (Hd =:= 'let*')) of
                                                                true -> case (Alen < 2) of
                                                                    true -> al_cons(nil, ("Malformed " ++ al_str(Hd) ++ " in condition"));
                                                                    false ->
                                                                        xan_let_ok(
                                                                            (br(xan_vc_eval_let_binds(al_car(Args), Env, [al_cons(Env, St)], (Hd =:= 'let*'), Genv)))(),
                                                                            xan_vc_cond_over_env_sts(al_cdr(Args), br, Genv, nil, nil)
                                                                        )
                                                                end;
                                                                false -> xan_let_ok((er(xan_vc_eval(Expr, Env, St, Genv, bool)))(), xan_vc_cond_from_bool_brs(er, nil, nil))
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
                    false -> al_cons(nil, "Unsupported expression in boolean condition")
                end
            end
        end
    end.

%% Extract bare states from a list of (env . state) pairs.
xan_vc_ests_states(Ests, Acc) ->
    case (Ests =:= nil orelse Ests =:= []) of
        true -> lists:reverse(Acc);
        false -> xan_vc_ests_states(al_cdr(Ests), al_cons(al_cdr(al_car(Ests)), Acc))
    end.

%% Symbolically split states across short-circuiting (and ...), narrowing non-null vars across conjuncts.
xan_vc_cond_and_ests(Args, Tests, Fsts, Genv) ->
    case ((Args =:= nil orelse Args =:= []) orelse (Tests =:= nil orelse Tests =:= [])) of
        true -> [true | al_cons(xan_vc_ests_states(Tests, nil), Fsts)];
        false ->
            xan_let_ok(
                (r(xan_vc_cond_map_ests(al_car(Args), Tests, Genv, nil, nil)))(),
                xan_vc_cond_and_ests(
                    al_cdr(Args),
                    al_car(r),
                    xan_append_fast(Fsts, xan_vc_ests_states(al_cdr(r), nil)),
                    Genv
                )
            )
    end.

%% Symbolically split states across short-circuiting (and ...), collecting surviving true and false path sets.
xan_vc_cond_and(Args, Env, Tsts, Fsts, Genv) ->
    xan_vc_cond_and_ests(Args, xan_vc_tag_env(Env, Tsts, nil), Fsts, Genv).

%% Symbolically split states across short-circuiting (or ...), narrowing non-null vars across falsy disjuncts.
xan_vc_cond_or_ests(Args, Tsts, Fests, Genv) ->
    case ((Args =:= nil orelse Args =:= []) orelse (Fests =:= nil orelse Fests =:= [])) of
        true -> [true | al_cons(Tsts, xan_vc_ests_states(Fests, nil))];
        false ->
            xan_let_ok(
                (r(xan_vc_cond_map_ests(al_car(Args), Fests, Genv, nil, nil)))(),
                xan_vc_cond_or_ests(
                    al_cdr(Args),
                    xan_append_fast(Tsts, xan_vc_ests_states(al_car(r), nil)),
                    al_cdr(r),
                    Genv
                )
            )
    end.

%% Symbolically split states across short-circuiting (or ...), collecting surviving true and false path sets.
xan_vc_cond_or(Args, Env, Tsts, Fsts, Genv) ->
    xan_vc_cond_or_ests(Args, Tsts, xan_vc_tag_env(Env, Fsts, nil), Genv).

%% Evaluate a boolean predicate across a list of states and partition into true- and false-state lists.
xan_vc_cond_map_list(Pred, Env, Sts, Genv, Tacc, Facc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> [true | al_cons(lists:reverse(Tacc), lists:reverse(Facc))];
        false ->
            xan_let_ok(
                (r(xan_vc_eval_cond(Pred, Env, al_car(Sts), Genv)))(),
                xan_vc_cond_map_list(
                    Pred,
                    Env,
                    al_cdr(Sts),
                    Genv,
                    xan_rev_append(al_car(r), Tacc),
                    xan_rev_append(al_cdr(r), Facc)
                )
            )
    end.

%% Evaluate a let/let* body as a boolean condition across each bound (env . state) branch.
xan_vc_cond_over_env_sts(Body, Ests, Genv, Tacc, Facc) ->
    case (Ests =:= nil orelse Ests =:= []) of
        true -> [true | al_cons(lists:reverse(Tacc), lists:reverse(Facc))];
        false ->
            Es = al_car(Ests),
            Env1 = al_car(Es),
            St1 = al_cdr(Es),
            case al_null(al_cdr(Body)) of
                true ->
                    xan_let_ok(
                        (r(xan_vc_eval_cond(al_car(Body), Env1, St1, Genv)))(),
                        xan_vc_cond_over_env_sts(
                            Body,
                            al_cdr(Ests),
                            Genv,
                            xan_rev_append(al_car(r), Tacc),
                            xan_rev_append(al_cdr(r), Facc)
                        )
                    );
                false ->
                    xan_let_ok(
                        (er(xan_vc_eval_progn(Body, Env1, St1, Genv, bool)))(fr(xan_vc_cond_from_bool_brs(er, nil, nil))),
                        xan_vc_cond_over_env_sts(
                            Body,
                            al_cdr(Ests),
                            Genv,
                            xan_rev_append(al_car(fr), Tacc),
                            xan_rev_append(al_cdr(fr), Facc)
                        )
                    )
            end
    end.

%% Finish a condition split: prune the reversed true/false state accumulators and return (cons t (true . false)).
% local
xan_vc_prune_split(Tacc, Facc) ->
    xan_let_ok(
        (tp(xan_vc_prune_states(lists:reverse(Tacc), nil)))(fp(xan_vc_prune_states(lists:reverse(Facc), nil))),
        [true | al_cons(tp, fp)]
    ).

%% Prepend the two strict-inequality states a < b and b < a (the integer disequality a != b) onto acc.
% local
xan_st_int_ne_states(St, A, B, Acc) ->
    [xan_st_add_le(St, xan_lin_lt(B, A)) | al_cons(xan_st_add_le(St, xan_lin_lt(A, B)), Acc)].

%% Split bool-valued expression branches into truthy (val != nil) and falsy (val = nil) path states.
xan_vc_cond_from_bool_brs(Brs, Tacc, Facc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> xan_vc_prune_split(Tacc, Facc);
        false ->
            B = al_car(Brs),
            Vid = al_at(B, 0),
            K = al_at(B, 1),
            St = al_at(B, 2),
            case (not al_truthy(xan_boolish_kind_p(K))) of
                true -> xan_err_cat("Expected bool expression in condition, got ", al_str(K));
                false ->
                    xan_vc_cond_from_bool_brs(
                        al_cdr(Brs),
                        al_cons(xan_st_add_tne(St, Vid, xan_st_false_id()), Tacc),
                        al_cons(xan_st_add_teq(St, Vid, xan_st_false_id()), Facc)
                    )
            end
    end.

%% Admissible int operand kinds for a comparison (or a validated-result arithmetic op): both validated, or exactly
%% one unvalidated and non-fx (the runtime traps on any non-integer operand there, so exact integer semantics hold).
xan_int_operands_ok_p(Ka, Kb, IsFx) ->
    case al_truthy(IsFx) of
        true -> ((Ka =:= int) andalso (Kb =:= int));
        false ->
            case case al_truthy(xan_int_k_p(Ka)) of true -> xan_int_k_p(Kb); false -> nil end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case case al_truthy(xan_int_k_p(Ka)) of true -> xan_utd_int_p(Kb); false -> nil end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case al_truthy(xan_utd_int_p(Ka)) of true -> xan_int_k_p(Kb); false -> nil end
                    end
            end
    end.

%% True for the exact unbounded integer kind, validated or read back unvalidated. Arithmetic over one may never
%% report the fix61-bounded `i64` kind: a downstream `i64` boundary assumes a range from that kind, and nothing
%% ever proved one for an exact `int`.
xan_exint_ish_p(K) ->
    case (K =:= exint) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(xan_utd_p(K)) of true -> (al_cdr(K) =:= exint); false -> nil end
    end.

%% Result kind of a non-fx int arithmetic op, or nil when inadmissible: two unvalidated operands give an unvalidated
%% result (float + float does not trap), any validated operand gives a validated int (mixed operands trap). An
%% exact `int` operand carries its exactness into the result, so the result never crosses an `i64` boundary free.
xan_arith_result_kind(Ka, Kb, IsFx) ->
    Ex = case xan_exint_ish_p(Ka) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xan_exint_ish_p(Kb)
    end,
    case al_truthy(xan_int_operands_ok_p(Ka, Kb, IsFx)) of
        true -> case al_truthy(Ex) of
            true -> exint;
            false -> int
        end;
        false -> case ((not al_truthy(IsFx)) andalso
            al_truthy(xan_utd_int_p(Ka)) andalso
            al_truthy(xan_utd_int_p(Kb))) of
            true -> case al_truthy(Ex) of
                true -> al_cons(utd, exint);
                false -> al_cons(utd, int)
            end;
            false -> nil
        end
    end.

%% Split numeric comparison branches (<, <=, >, >=, =, fx*) into true/false linear constraints, proving fixnum bounds on fx*.
xan_vc_cond_cmp_brs(Op, IsFx, Brs, Tacc, Facc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> xan_vc_prune_split(Tacc, Facc);
        false ->
            B = al_car(Brs),
            A = al_nth(0, al_at(B, 0)),
            V2 = al_nth(1, al_at(B, 0)),
            Ka = al_nth(0, al_at(B, 1)),
            Kb = al_nth(1, al_at(B, 1)),
            St0 = al_at(B, 2),
            case (not al_truthy(xan_int_operands_ok_p(Ka, Kb, IsFx))) of
                true -> al_cons(nil, ("Numeric comparison '" ++ al_str(Op) ++ "' requires int operands, got " ++ al_str(Ka) ++ " and " ++ al_str(Kb)));
                false ->
                    xan_let_ok(
                        (sr(
                            case al_truthy(IsFx) of
                                true -> xan_let_ok(
                                    (r1(xan_vc_prove_range(St0, A, xan_fx_min(), xan_fx_max(), (al_str(Op) ++ " lhs fixnum"))))(),
                                    xan_vc_prove_range(r1, V2, xan_fx_min(), xan_fx_max(), (al_str(Op) ++ " rhs fixnum"))
                                );
                                false -> case al_truthy(xan_utd_p(Ka)) of
                                    true -> xan_st_event(St0, int, [A]);
                                    false -> case al_truthy(xan_utd_p(Kb)) of
                                        true -> xan_st_event(St0, int, [V2]);
                                        false -> al_cons(true, St0)
                                    end
                                end
                            end
                        ))(),
                        begin
                            St = sr,
                            IsLt = ((Op =:= '<') orelse (Op =:= 'fx<') orelse (Op =:= '<=') orelse (Op =:= 'fx<=')),
                            IsGt = ((Op =:= '>') orelse (Op =:= 'fx>') orelse (Op =:= '>=') orelse (Op =:= 'fx>=')),
                            Strict = ((Op =:= '<') orelse (Op =:= 'fx<') orelse (Op =:= '>') orelse (Op =:= 'fx>')),
                            X = case al_truthy(IsGt) of
                                true -> V2;
                                false -> A
                            end,
                            Y = case al_truthy(IsGt) of
                                true -> A;
                                false -> V2
                            end,
                            case (al_truthy(IsLt) orelse al_truthy(IsGt)) of
                                true ->
                                    xan_vc_cond_cmp_brs(
                                        Op,
                                        IsFx,
                                        al_cdr(Brs),
                                        al_cons(xan_st_add_le(
                                            St,
                                            case al_truthy(Strict) of
                                                true -> xan_lin_lt(X, Y);
                                                false -> xan_lin_diff(X, Y)
                                            end
                                        ), Tacc),
                                        al_cons(xan_st_add_le(
                                            St,
                                            case al_truthy(Strict) of
                                                true -> xan_lin_diff(Y, X);
                                                false -> xan_lin_lt(Y, X)
                                            end
                                        ), Facc)
                                    );
                                false ->
                                    xan_vc_cond_cmp_brs(
                                        Op,
                                        IsFx,
                                        al_cdr(Brs),
                                        al_cons(xan_st_add_teq(St, A, V2), Tacc),
                                        xan_st_int_ne_states(St, A, V2, Facc)
                                    )
                            end
                        end
                    )
            end
    end.

%% Coinductive check: does kind k have exact mathematical equality (no IEEE-754 floats or untyped containers)?
xan_kind_list_decidable_eq_p(Ks, Smap, Dmap, Seen) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case al_truthy(xan_kind_decidable_eq_p(al_car(Ks), Smap, Dmap, Seen)) of
            true -> xan_kind_list_decidable_eq_p(al_cdr(Ks), Smap, Dmap, Seen);
            false -> nil
        end
    end.

%% Coinductively check that every field of every variant of an ADT supports exact mathematical equality.
xan_data_variants_decidable_eq_p(Vs, TpBind, Smap, Dmap, Seen) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> true;
        false ->
            Fkr = xan_vc_field_kinds(al_cdr(al_car(Vs)), Smap, Dmap, TpBind, nil),
            case (al_truthy(al_car(Fkr)) andalso
                al_truthy(xan_kind_list_decidable_eq_p(al_cdr(Fkr), Smap, Dmap, Seen))) of
                true -> xan_data_variants_decidable_eq_p(al_cdr(Vs), TpBind, Smap, Dmap, Seen);
                false -> nil
            end
    end.

%% Coinductively decide whether a semantic kind has exact equality (forbidding IEEE-754 floats and untyped containers).
xan_kind_decidable_eq_p(K, Smap, Dmap, Seen) ->
    case (al_truthy(xan_int_k_p(K)) orelse
        (K =:= bool) orelse
        (K =:= null) orelse
        (K =:= str) orelse
        (K =:= sym) orelse
        (K =:= 'empty-list') orelse
        (K =:= i64vec) orelse
        (K =:= i32vec) orelse
        (K =:= u8vec)) of
        true -> true;
        false -> case al_truthy(xan_t12_symset_k_p(K)) of
            true -> true;
            false -> case ((K =:= float) orelse
                (K =:= num) orelse
                (K =:= f32vec) orelse
                (K =:= f64vec) orelse
                (K =:= vec) orelse
                (K =:= map) orelse
                (K =:= list)) of
                true -> nil;
                false -> case ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= list)) of
                    true -> xan_kind_decidable_eq_p(al_cdr(K), Smap, Dmap, Seen);
                    false -> case ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= opt)) of
                        true -> xan_kind_decidable_eq_p(al_cdr(K), Smap, Dmap, Seen);
                        false -> case ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= union)) of
                            true -> xan_kind_list_decidable_eq_p(al_cdr(K), Smap, Dmap, Seen);
                            false -> case ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= pair)) of
                                true -> case al_truthy(xan_kind_decidable_eq_p(al_car(al_cdr(K)), Smap, Dmap, Seen)) of
                                    true ->
                                        xan_kind_decidable_eq_p(al_cdr(al_cdr(K)), Smap, Dmap, Seen);
                                    false -> nil
                                end;
                                false -> case ((is_list(K) andalso K =/= []) andalso ((al_car(K) =:= tuple) orelse (al_car(K) =:= values))) of
                                    true -> xan_kind_list_decidable_eq_p(al_cdr(K), Smap, Dmap, Seen);
                                    false -> case ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= struct)) of
                                        true -> Key = al_str(K),
                                        case maps:is_key(Key, Seen) of
                                            true -> true;
                                            false -> case (not maps:is_key(al_car(al_cdr(K)), Smap)) of
                                                true -> nil;
                                                false -> Srec = maps:get(al_car(al_cdr(K)), Smap, nil),
                                                TpBind = xan_bind_tparams(al_at(Srec, 0), al_cdr(al_cdr(K)), #{}),
                                                Fkr = xan_vc_field_kinds(al_at(Srec, 1), Smap, Dmap, TpBind, nil),
                                                case al_truthy(al_car(Fkr)) of
                                                    true ->
                                                        xan_kind_list_decidable_eq_p(al_cdr(Fkr), Smap, Dmap, al_put(Seen, Key, true));
                                                    false -> nil
                                                end
                                            end
                                        end;
                                        false -> case ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= data)) of
                                            true -> Key_1 = al_str(K),
                                            case maps:is_key(Key_1, Seen) of
                                                true -> true;
                                                false -> case (not maps:is_key(al_car(al_cdr(K)), Dmap)) of
                                                    true -> nil;
                                                    false -> Drec = maps:get(al_car(al_cdr(K)), Dmap, nil),
                                                    TpBind_1 = xan_bind_tparams(al_at(Drec, 0), al_cdr(al_cdr(K)), #{}),
                                                    xan_data_variants_decidable_eq_p(al_at(Drec, 1), TpBind_1, Smap, Dmap, al_put(Seen, Key_1, true))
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
    end.

%% May runtime `equal` on validated values of kind k be modelled as term equality? Only for scalars: elements,
%% fields and payloads are never checked (NaN, floats, forged slots), so structural equal can be non-reflexive.
xan_kind_runtime_equal_p(K) ->
    case xan_int_k_p(K) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (K =:= bool) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (K =:= str) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (K =:= sym) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (K =:= 'empty-list') of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case xan_t12_symset_k_p(K) of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    ((K =:= i64vec) orelse (K =:= i32vec) orelse (K =:= u8vec))
                                            end
                                    end
                            end
                    end
            end
    end.

%% Split (equal a b) branches into equality and disequality states, failing closed on floats or mismatched types.
xan_vc_cond_equal_brs(Brs, Genv, Tacc, Facc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> xan_vc_prune_split(Tacc, Facc);
        false ->
            B = al_car(Brs),
            A = al_nth(0, al_at(B, 0)),
            V2 = al_nth(1, al_at(B, 0)),
            Ka = al_nth(0, al_at(B, 1)),
            Kb = al_nth(1, al_at(B, 1)),
            St = al_at(B, 2),
            case (al_truthy(xan_utd_p(Ka)) orelse al_truthy(xan_utd_p(Kb))) of
                true -> al_cons(nil, ("equal is unmodeled on an unvalidated value (container element, ADT payload, generic field or bool): " ++ al_str(Ka) ++ " / " ++ al_str(Kb)));
                false -> case (((Ka =:= bool) orelse (Ka =:= null)) andalso ((Kb =:= bool) orelse (Kb =:= null))) of
                    true -> xan_vc_cond_equal_brs(
                        al_cdr(Brs),
                        Genv,
                        al_cons(xan_st_add_teq(St, A, V2), Tacc),
                        al_cons(xan_st_add_tne(St, A, V2), Facc)
                    );
                    false -> case (not (al_truthy(xan_kind_compat_p(Ka, Kb)) orelse al_truthy(xan_kind_compat_p(Kb, Ka)))) of
                        true -> al_cons(nil, ("equal requires matching types, got " ++ al_str(Ka) ++ " and " ++ al_str(Kb)));
                        false -> case (not (((Ka =:= 'empty-list') andalso al_truthy(xan_list_kind_p(Kb))) orelse
                            ((Kb =:= 'empty-list') andalso al_truthy(xan_list_kind_p(Ka))) orelse
                            (al_truthy(xan_kind_runtime_equal_p(Ka)) andalso al_truthy(xan_kind_runtime_equal_p(Kb))))) of
                            true -> al_cons(nil, ("equal is unmodeled on float/container/struct/ADT type: " ++ al_str(Ka) ++ " / " ++ al_str(Kb)));
                            false -> case al_truthy(xan_int_k_p(Ka)) of
                                true -> xan_vc_cond_equal_brs(
                                    al_cdr(Brs),
                                    Genv,
                                    al_cons(xan_st_add_teq(St, A, V2), Tacc),
                                    xan_st_int_ne_states(St, A, V2, Facc)
                                );
                                false -> xan_vc_cond_equal_brs(
                                    al_cdr(Brs),
                                    Genv,
                                    al_cons(xan_st_add_teq(St, A, V2), Tacc),
                                    al_cons(xan_st_add_tne(St, A, V2), Facc)
                                )
                            end
                        end
                    end
                end
            end
    end.

%% Split (eq a b) branches safely on proven 61-bit fixnums, booleans, and symbols, rejecting heap/BigInt eq.
xan_vc_cond_eq_brs(Brs, Tacc, Facc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> xan_vc_prune_split(Tacc, Facc);
        false ->
            B = al_car(Brs),
            A = al_nth(0, al_at(B, 0)),
            V2 = al_nth(1, al_at(B, 0)),
            Ka = al_nth(0, al_at(B, 1)),
            Kb = al_nth(1, al_at(B, 1)),
            St0 = al_at(B, 2),
            case (al_truthy(xan_int_k_p(Ka)) andalso al_truthy(xan_int_k_p(Kb))) of
                true -> xan_let_ok(
                    (r1(xan_vc_prove_range(St0, A, xan_fx_min(), xan_fx_max(), "eq lhs fixnum")))(r2(xan_vc_prove_range(r1, V2, xan_fx_min(), xan_fx_max(), "eq rhs fixnum"))),
                    xan_vc_cond_eq_brs(
                        al_cdr(Brs),
                        al_cons(xan_st_add_teq(r2, A, V2), Tacc),
                        xan_st_int_ne_states(r2, A, V2, Facc)
                    )
                );
                false -> case ((((Ka =:= bool) orelse (Ka =:= null)) andalso ((Kb =:= bool) orelse (Kb =:= null))) orelse
                    ((xan_t12_sym_view(Ka) =:= sym) andalso (xan_t12_sym_view(Kb) =:= sym)) orelse
                    ((xan_t12_sym_view(xan_strip_utd(Ka)) =:= sym) andalso (xan_t12_sym_view(Kb) =:= sym)) orelse
                    ((xan_t12_sym_view(Ka) =:= sym) andalso (xan_t12_sym_view(xan_strip_utd(Kb)) =:= sym)) orelse
                    ((is_list(Ka) andalso Ka =/= []) andalso
                        (al_car(Ka) =:= tparam) andalso
                        ((Kb =:= bool) orelse (Kb =:= null) orelse (xan_t12_sym_view(Kb) =:= sym))) orelse
                    ((is_list(Kb) andalso Kb =/= []) andalso
                        (al_car(Kb) =:= tparam) andalso
                        ((Ka =:= bool) orelse (Ka =:= null) orelse (xan_t12_sym_view(Ka) =:= sym)))) of
                    true -> xan_vc_cond_eq_brs(
                        al_cdr(Brs),
                        al_cons(xan_st_add_teq(St0, A, V2), Tacc),
                        al_cons(xan_st_add_tne(St0, A, V2), Facc)
                    );
                    false -> al_cons(nil, ("eq is unmodeled/unsafe on heap or mismatched types: " ++ al_str(Ka) ++ ", " ++ al_str(Kb)))
                end
            end
    end.

%% Return true if every member kind in a list is a validated non-null kind.
xan_all_nonnull_validated_p(Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case al_truthy(xan_nonnull_validated_kind_p(al_car(Ks))) of
            true -> xan_all_nonnull_validated_p(al_cdr(Ks));
            false -> nil
        end
    end.

%% Return true if a validated kind can never hold runtime nil (so (null x) is always false).
xan_nonnull_validated_kind_p(K) ->
    case al_truthy(xan_t12_symset_k_p(K)) of
        true -> true;
        false -> case (al_truthy(xan_int_k_p(K)) orelse
            (K =:= num) orelse
            (K =:= float) orelse
            (K =:= str) orelse
            (K =:= sym) orelse
            (K =:= slice) orelse
            (K =:= strbuf) orelse
            (K =:= 'ext-bytes') orelse
            (K =:= 'mut-bytes') orelse
            (K =:= pid) orelse
            (K =:= i64vec) orelse
            (K =:= i32vec) orelse
            (K =:= u8vec) orelse
            (K =:= f32vec) orelse
            (K =:= f64vec) orelse
            (K =:= vec) orelse
            (K =:= pvec) orelse
            (K =:= map) orelse
            (K =:= pair) orelse
            (K =:= fn)) of
            true -> true;
            false -> case (is_list(K) andalso K =/= []) of
                true -> Tag = al_car(K),
                case (Tag =:= vec) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case (Tag =:= pvec) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case (Tag =:= map) of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        case (Tag =:= pair) of
                                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                            _ ->
                                                case (Tag =:= pid) of
                                                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                    _ ->
                                                        case (Tag =:= fn) of
                                                            AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                            _ ->
                                                                case (Tag =:= 'fn-eff') of
                                                                    AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                    _ ->
                                                                        case (Tag =:= tuple) of
                                                                            AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                            _ ->
                                                                                case (Tag =:= struct) of
                                                                                    AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                                    _ ->
                                                                                        case (Tag =:= data) of
                                                                                            AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                            _ ->
                                                                                                case (Tag =:= union) of true -> xan_all_nonnull_validated_p(al_cdr(K)); false -> nil end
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
    end.

%% Recognize the 1-argument runtime type-discriminating predicates modeled for union and optional narrowing.
xan_type_pred_op_p(Op) ->
    case Op of
        stringp -> true;
        numberp -> true;
        f64p -> true;
        symbolp -> true;
        pidp -> true;
        slicep -> true;
        strbufp -> true;
        'ext-bytes-p' -> true;
        'mut-bytes-p' -> true;
        mapp -> true;
        functionp -> true;
        vecp -> true;
        pvecp -> true;
        'i64-vecp' -> true;
        'i32-vecp' -> true;
        'u8-vecp' -> true;
        'f32-vecp' -> true;
        'f64-vecp' -> true;
        _ -> nil
    end.

%% Recognize any 1-argument narrowing predicate (null, pairp, fixnump, or a runtime type predicate).
xan_narrow_pred_op_p(Op) ->
    case (Op =:= null) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Op =:= pairp) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Op =:= fixnump) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xan_type_pred_op_p(Op)
                    end
            end
    end.

%% Kind a `fixnump` receiver takes in the TRUE branch, or `nil` when nothing is learned. `fixnump`
%% holds exactly for an exact integer inside the 61-bit tagged-fixnum range `[-2^60, 2^60 - 1]`, so
%% an `int` (`exint`), `num` or untyped receiver narrows to the bounded `i64` kind there. It is a
%% refinement, not a disjoint runtime tag, so no branch is ever pruned and the false branch and any
%% unvalidated (`utd`) operand keep the kind they already had.
xan_fixnump_true_kind(K) ->
    case al_truthy(xan_utd_p(K)) of
        true -> nil;
        false -> case (K =:= int) of
            true -> int;
            false -> case (K =:= exint) of
                true -> int;
                false -> case (K =:= num) of
                    true -> int;
                    false -> case (K =:= any) of
                        true -> int;
                        false -> nil
                    end
                end
            end
        end
    end.

%% True when a `fixnump` receiver's kind is an exact-integer kind, so the narrowed term may be
%% equated with the original one in LIA instead of standing free.
% -spec xan_fixnump_int_src_p(any()) -> boolean().
xan_fixnump_int_src_p(K) ->
    ((K =:= int) orelse (K =:= exint)).

%% Classify whether runtime predicate op holds on an atomic (non-opt, non-union) kind k: 'yes (always), 'no (never), or 'maybe.
xan_pred_kind_match(Op, K) ->
    case ((K =:= any) orelse ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= tparam))) of
        true -> 'maybe';
        false -> case (Op =:= null) of
            true -> case ((K =:= null) orelse (K =:= 'empty-list')) of
                true -> yes;
                false -> case ((K =:= bool) orelse al_truthy(xan_list_kind_p(K))) of
                    true -> 'maybe';
                    false -> no
                end
            end;
            false -> case (Op =:= pairp) of
                true -> case ((K =:= pair) orelse ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= pair))) of
                    true -> yes;
                    false -> case ((K =:= list) orelse ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= list))) of
                        true -> 'maybe';
                        false -> no
                    end
                end;
                false -> case (Op =:= stringp) of
                    true -> case (K =:= str) of
                        true -> yes;
                        false -> no
                    end;
                    false -> case (Op =:= numberp) of
                        true -> case al_truthy(xan_int_k_p(K)) of
                            true -> yes;
                            false -> case (K =:= num) of
                                true -> 'maybe';
                                false -> no
                            end
                        end;
                        false -> case (Op =:= f64p) of
                            true -> case (K =:= float) of
                                true -> yes;
                                false -> case (K =:= num) of
                                    true -> 'maybe';
                                    false -> no
                                end
                            end;
                            false -> case (Op =:= symbolp) of
                                true -> case (K =:= sym) of
                                    true -> yes;
                                    false -> case al_truthy(xan_t12_symset_k_p(K)) of
                                        true -> yes;
                                        false -> case (K =:= bool) of
                                            true -> 'maybe';
                                            false -> no
                                        end
                                    end
                                end;
                                false -> case (Op =:= pidp) of
                                    true -> case al_truthy(xan_pid_kind_p(K)) of
                                        true -> yes;
                                        false -> no
                                    end;
                                    false -> case (Op =:= slicep) of
                                        true -> case (K =:= slice) of
                                            true -> yes;
                                            false -> no
                                        end;
                                        false -> case (Op =:= strbufp) of
                                            true -> case (K =:= strbuf) of
                                                true -> yes;
                                                false -> no
                                            end;
                                            false -> case (Op =:= 'ext-bytes-p') of
                                                true -> case (K =:= 'ext-bytes') of
                                                    true -> yes;
                                                    false -> no
                                                end;
                                                false -> case (Op =:= 'mut-bytes-p') of
                                                    true -> case (K =:= 'mut-bytes') of
                                                        true -> yes;
                                                        false -> no
                                                    end;
                                                    false -> case (Op =:= mapp) of
                                                        true -> case ((K =:= map) orelse
                                                            ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= map)) orelse
                                                            al_truthy(xan_t15_rec_kind_p(K))) of
                                                            true -> yes;
                                                            false -> no
                                                        end;
                                                        false -> case (Op =:= functionp) of
                                                            true -> case ((K =:= fn) orelse
                                                                ((is_list(K) andalso K =/= []) andalso ((al_car(K) =:= fn) orelse (al_car(K) =:= 'fn-eff')))) of
                                                                true -> yes;
                                                                false -> no
                                                            end;
                                                            false -> case (Op =:= 'i64-vecp') of
                                                                true -> case (K =:= i64vec) of
                                                                    true -> yes;
                                                                    false -> no
                                                                end;
                                                                false -> case (Op =:= 'i32-vecp') of
                                                                    true -> case (K =:= i32vec) of
                                                                        true -> yes;
                                                                        false -> no
                                                                    end;
                                                                    false -> case (Op =:= 'u8-vecp') of
                                                                        true -> case (K =:= u8vec) of
                                                                            true -> yes;
                                                                            false -> no
                                                                        end;
                                                                        false -> case (Op =:= 'f32-vecp') of
                                                                            true -> case (K =:= f32vec) of
                                                                                true -> yes;
                                                                                false -> no
                                                                            end;
                                                                            false -> case (Op =:= 'f64-vecp') of
                                                                                true -> case (K =:= f64vec) of
                                                                                    true -> yes;
                                                                                    false -> no
                                                                                end;
                                                                                false -> case (Op =:= pvecp) of
                                                                                    true -> case ((K =:= pvec) orelse ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= pvec))) of
                                                                                        true -> yes;
                                                                                        false -> case (al_truthy(xan_vec_kind_p(K)) orelse al_truthy(xan_tuple_kind_p(K))) of
                                                                                            true -> 'maybe';
                                                                                            false -> no
                                                                                        end
                                                                                    end;
                                                                                    false -> case (Op =:= vecp) of
                                                                                        true -> case ((not al_truthy(xan_t15_rec_kind_p(K))) andalso
                                                                                            (al_truthy(xan_vec_kind_p(K)) orelse
                                                                                                al_truthy(xan_tuple_kind_p(K)) orelse
                                                                                                (K =:= pvec) orelse
                                                                                                ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= pvec)) orelse
                                                                                                ((is_list(K) andalso K =/= []) andalso ((al_car(K) =:= struct) orelse (al_car(K) =:= data))))) of
                                                                                            true -> yes;
                                                                                            false -> no
                                                                                        end;
                                                                                        false -> 'maybe'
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

%% Expand a validated kind (including opt and union) into its flat list of atomic member kinds (with 'null for opt).
xan_kind_atomic_members(K) ->
    case al_truthy(xan_opt_kind_p(K)) of
        true -> al_cons(null, xan_kind_atomic_members(al_cdr(K)));
        false -> case al_truthy(xan_union_kind_p(K)) of
            true -> al_cdr(K);
            false -> [K]
        end
    end.

%% Filter atomic member kinds according to predicate op and branch polarity (t keeps 'yes/'maybe; nil keeps 'no/'maybe).
xan_filter_pred_members(Op, Polarity, Ms, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            M = al_car(Ms),
            R = xan_pred_kind_match(Op, M),
            Keep = case al_truthy(Polarity) of
                true -> (not (R =:= no));
                false -> (not (R =:= yes))
            end,
            xan_filter_pred_members(
                Op,
                Polarity,
                al_cdr(Ms),
                case al_truthy(Keep) of
                    true -> al_cons(M, Acc);
                    false -> Acc
                end
            )
    end.

%% Compute the narrowed semantic kind for a stripped kind k under (op x) = polarity, or nil if that branch is empty.
xan_narrow_kind_by_pred(Op, Polarity, K) ->
    Kept = xan_filter_pred_members(Op, Polarity, xan_kind_atomic_members(K), nil),
    case (Kept =:= nil orelse Kept =:= []) of
        true -> nil;
        false -> xan_make_union_kind(Kept)
    end.

%% Return the unique disjoint runtime type-tag ID (1..19) for a pairwise-exclusive predicate, or nil for pvecp.
xan_pred_disjoint_tag(Op) ->
    case Op of
        numberp -> 1;
        stringp -> 2;
        symbolp -> 3;
        f64p -> 4;
        pidp -> 5;
        slicep -> 6;
        mapp -> 7;
        functionp -> 8;
        'i64-vecp' -> 9;
        'i32-vecp' -> 10;
        'u8-vecp' -> 11;
        'f32-vecp' -> 12;
        'f64-vecp' -> 13;
        null -> 14;
        pairp -> 15;
        vecp -> 16;
        strbufp -> 17;
        'ext-bytes-p' -> 18;
        'mut-bytes-p' -> 19;
        _ -> nil
    end.

%% Return the unique disjoint runtime type-tag ID (1..19) guaranteed for every value of validated kind k, or nil.
xan_kind_disjoint_tag(K) ->
    case al_truthy(xan_int_k_p(K)) of
        true -> 1;
        false -> case (K =:= str) of
            true -> 2;
            false -> case (K =:= sym) of
                true -> 3;
                false -> case al_truthy(xan_t12_symset_k_p(K)) of
                    true -> 3;
                    false -> case (K =:= float) of
                        true -> 4;
                        false -> case al_truthy(xan_pid_kind_p(K)) of
                            true -> 5;
                            false -> case (K =:= slice) of
                                true -> 6;
                                false -> case ((K =:= map) orelse
                                    ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= map)) orelse
                                    al_truthy(xan_t15_rec_kind_p(K))) of
                                    true -> 7;
                                    false -> case ((K =:= fn) orelse
                                        ((is_list(K) andalso K =/= []) andalso ((al_car(K) =:= fn) orelse (al_car(K) =:= 'fn-eff')))) of
                                        true -> 8;
                                        false -> case (K =:= i64vec) of
                                            true -> 9;
                                            false -> case (K =:= i32vec) of
                                                true -> 10;
                                                false -> case (K =:= u8vec) of
                                                    true -> 11;
                                                    false -> case (K =:= f32vec) of
                                                        true -> 12;
                                                        false -> case (K =:= f64vec) of
                                                            true -> 13;
                                                            false -> case ((K =:= null) orelse (K =:= 'empty-list')) of
                                                                true -> 14;
                                                                false -> case ((K =:= pair) orelse ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= pair))) of
                                                                    true -> 15;
                                                                    false -> case ((not al_truthy(xan_t15_rec_kind_p(K))) andalso
                                                                        (al_truthy(xan_vec_kind_p(K)) orelse
                                                                            al_truthy(xan_tuple_kind_p(K)) orelse
                                                                            (K =:= pvec) orelse
                                                                            ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= pvec)) orelse
                                                                            ((is_list(K) andalso K =/= []) andalso ((al_car(K) =:= struct) orelse (al_car(K) =:= data))))) of
                                                                        true -> 16;
                                                                        false -> case (K =:= strbuf) of
                                                                            true -> 17;
                                                                            false -> case (K =:= 'ext-bytes') of
                                                                                true -> 18;
                                                                                false -> case (K =:= 'mut-bytes') of
                                                                                    true -> 19;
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
    end.

%% Record val-tag(root-vid) = tag-num in both LIA and CC tables for kernel-certified predicate disjointness.
xan_st_assert_val_tag_eq(St, RootVid, TagNum) ->
    Tr = xan_st_app(St, "val-tag", 'val-tag', [RootVid], int),
    Tid = al_car(Tr),
    Cr = xan_st_int_const(al_cdr(Tr), TagNum),
    Cid = al_car(Cr),
    S1 = xan_st_add_teq(al_cdr(Cr), Tid, Cid),
    xan_st_add_eq_int(S1, xan_lin_add(xan_lin_var(Tid), xan_lin_const((0 - TagNum)))).

%% Record val-tag(root-vid) != tag-num in CC without introducing extra linear branch splits.
xan_st_assert_val_tag_ne(St, RootVid, TagNum) ->
    Tr = xan_st_app(St, "val-tag", 'val-tag', [RootVid], int),
    Tid = al_car(Tr),
    Cr = xan_st_int_const(al_cdr(Tr), TagNum),
    xan_st_add_tne(al_cdr(Cr), Tid, al_car(Cr)).

%% Build one true-state and false-state pair for a 1-arg predicate on (vid, k, st), respecting utd non-pruning.
xan_vc_split_type_pred_one(Op, Vid, K, St) ->
    RootVid = xan_vc_narrow_root_vid(Vid, al_at(St, 1)),
    Ar = xan_st_app(St, ("pred:" ++ al_str(Op)), al_cons(pred, Op), [RootVid], bool),
    Pid = al_car(Ar),
    S1 = al_cdr(Ar),
    Dtag = xan_pred_disjoint_tag(Op),
    TBase = begin
        StT = xan_st_add_tne(S1, Pid, xan_st_false_id()),
        case (Dtag =:= nil orelse Dtag =:= []) of
            true -> StT;
            false -> xan_st_assert_val_tag_eq(StT, RootVid, Dtag)
        end
    end,
    FBase = begin
        StF = xan_st_add_teq(S1, Pid, xan_st_false_id()),
        case (Dtag =:= nil orelse Dtag =:= []) of
            true -> StF;
            false -> xan_st_assert_val_tag_ne(StF, RootVid, Dtag)
        end
    end,
    case al_truthy(xan_utd_p(K)) of
        true -> [[TBase] | [FBase]];
        false ->
            PosK = xan_narrow_kind_by_pred(Op, true, K),
            NegK = xan_narrow_kind_by_pred(Op, nil, K),
            Ptag = case (PosK =:= nil orelse PosK =:= []) of
                true -> nil;
                false -> xan_kind_disjoint_tag(PosK)
            end,
            Ntag = case (NegK =:= nil orelse NegK =:= []) of
                true -> nil;
                false -> xan_kind_disjoint_tag(NegK)
            end,
            TSt = case ((PosK =:= nil orelse PosK =:= []) orelse (Ptag =:= nil orelse Ptag =:= [])) of
                true -> TBase;
                false -> xan_st_assert_val_tag_eq(TBase, RootVid, Ptag)
            end,
            FSt = case ((NegK =:= nil orelse NegK =:= []) orelse (Ntag =:= nil orelse Ntag =:= [])) of
                true -> FBase;
                false -> xan_st_assert_val_tag_eq(FBase, RootVid, Ntag)
            end,
            case (PosK =:= nil orelse PosK =:= []) of
                true -> [nil | [FSt]];
                false -> case (NegK =:= nil orelse NegK =:= []) of
                    true -> [[TSt]];
                    false -> [[TSt] | [FSt]]
                end
            end
    end.

%% True when semantic kind `k` is the Wave-T15 struct encoding of a structural record (a map at runtime).
% -spec xan_t15_rec_kind_p(any()) -> boolean().
xan_t15_rec_kind_p(K) ->
    case (is_list(K) andalso K =/= []) of
        true ->
            case (al_car(K) =:= struct) of
                true ->
                    case is_atom(al_car(al_cdr(K))) of
                        true ->
                            xan_str_contains_p(string:lowercase(al_str(al_car(al_cdr(K)))), xan_t15_rec_pfx());
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Split `(fixnump x)` into true/false states. For a validated exact-integer operand (`'int` / `'exint`),
%% `fixnump` is equivalent to `fx-min <= x <= fx-max`, so the true state asserts that range and the false
%% state splits into `x < fx-min` and `x > fx-max`. For other kinds (`num`, `any`, `utd`, non-ints), the
%% true state asserts `val-tag(root) = 1` (pruning provably non-integer kinds) and the false state keeps `pid = false`.
xan_vc_cond_fixnump(Brs, Tacc, Facc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> xan_vc_prune_split(Tacc, Facc);
        false ->
            B = al_car(Brs),
            Vid = al_at(B, 0),
            K = al_at(B, 1),
            St = al_at(B, 2),
            case al_truthy(xan_values_kind_p(xan_strip_utd(K))) of
                true -> al_cons(nil, "fixnump cannot take multi-value (values ...) operand");
                false ->
                    RootVid = xan_vc_narrow_root_vid(Vid, al_at(St, 1)),
                    Ar = xan_st_app(St, "pred:fixnump", al_cons(pred, fixnump), [RootVid], bool),
                    Pid = al_car(Ar),
                    S1 = al_cdr(Ar),
                    TBase = xan_st_assert_val_tag_eq(xan_st_add_tne(S1, Pid, xan_st_false_id()), RootVid, 1),
                    FBase = xan_st_add_teq(S1, Pid, xan_st_false_id()),
                    case al_truthy(xan_int_k_p(K)) of
                        true ->
                            TSt = xan_st_assume_range(TBase, Vid, xan_fx_min(), xan_fx_max()),
                            FLo = xan_st_add_le(FBase, xan_lin_add(xan_lin_var(Vid), xan_lin_const((1 - xan_fx_min())))),
                            FHi = xan_st_add_le(FBase, xan_lin_add(xan_lin_var_c(Vid, -1), xan_lin_const((xan_fx_max() + 1)))),
                            xan_vc_cond_fixnump(al_cdr(Brs), al_cons(TSt, Tacc), [FLo | al_cons(FHi, Facc)]);
                        false ->
                            Dtag = case al_truthy(xan_utd_p(K)) of
                                true -> nil;
                                false -> xan_kind_disjoint_tag(K)
                            end,
                            case ((not (Dtag =:= nil orelse Dtag =:= [])) andalso (not (Dtag =:= 1))) of
                                true -> xan_vc_cond_fixnump(al_cdr(Brs), Tacc, al_cons(FBase, Facc));
                                false -> xan_vc_cond_fixnump(al_cdr(Brs), al_cons(TBase, Tacc), al_cons(FBase, Facc))
                            end
                    end
            end
    end.

%% Split 1-arg type-predicate branches (stringp, numberp, symbolp, pidp, vecp, etc.) into true/false states;
%% unvalidated (utd) operands never prune branches as dead so unverified container elements cannot prove false VCs.
xan_vc_cond_type_pred(Op, Brs, Tacc, Facc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> xan_vc_prune_split(Tacc, Facc);
        false ->
            B = al_car(Brs),
            Vid = al_at(B, 0),
            K = al_at(B, 1),
            St = al_at(B, 2),
            case al_truthy(xan_values_kind_p(xan_strip_utd(K))) of
                true -> al_cons(nil, (al_str(Op) ++ " cannot take multi-value (values ...) operand"));
                false ->
                    Sp = xan_vc_split_type_pred_one(Op, Vid, K, St),
                    xan_vc_cond_type_pred(
                        Op,
                        al_cdr(Brs),
                        xan_rev_append(al_car(Sp), Tacc),
                        xan_rev_append(al_cdr(Sp), Facc)
                    )
            end
    end.

%% Split (null x) and (pairp x) branches using exact list-length, nullable (? T), union (or ...), or bool nil constraints.
xan_vc_cond_list_pred(Op, Brs, Tacc, Facc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> xan_vc_prune_split(Tacc, Facc);
        false ->
            B = al_car(Brs),
            Vid = al_at(B, 0),
            K = al_at(B, 1),
            St = al_at(B, 2),
            case ((Op =:= null) andalso (K =:= null)) of
                true -> xan_vc_cond_list_pred(Op, al_cdr(Brs), al_cons(St, Tacc), Facc);
                false -> case ((Op =:= pairp) andalso (K =:= null)) of
                    true -> xan_vc_cond_list_pred(Op, al_cdr(Brs), Tacc, al_cons(St, Facc));
                    false -> case ((Op =:= null) andalso al_truthy(xan_boolish_kind_p(K))) of
                        true -> xan_vc_cond_list_pred(
                            Op,
                            al_cdr(Brs),
                            al_cons(xan_st_add_teq(St, Vid, xan_st_false_id()), Tacc),
                            al_cons(xan_st_add_tne(St, Vid, xan_st_false_id()), Facc)
                        );
                        false -> case ((Op =:= null) andalso
                            (al_truthy(xan_opt_kind_p(K)) orelse
                                (al_truthy(xan_utd_p(K)) andalso al_truthy(xan_opt_kind_p(al_cdr(K)))))) of
                            true -> Bk = xan_strip_utd(K),
                            Nlr = xan_st_lit(St, nil, Bk),
                            Nid = al_car(Nlr),
                            S1 = al_cdr(Nlr),
                            xan_vc_cond_list_pred(
                                Op,
                                al_cdr(Brs),
                                al_cons(xan_st_add_teq(S1, Vid, Nid), Tacc),
                                al_cons(xan_st_add_tne(S1, Vid, Nid), Facc)
                            );
                            false -> case ((Op =:= null) andalso al_truthy(xan_nonnull_validated_kind_p(K))) of
                                true -> xan_vc_cond_list_pred(Op, al_cdr(Brs), Tacc, al_cons(St, Facc));
                                false -> case al_truthy(xan_list_kind_p(K)) of
                                    true -> Lr = xan_st_vlen(St, Vid),
                                    Lid = al_car(Lr),
                                    S1_1 = al_cdr(Lr),
                                    Eq0 = xan_st_add_eq_int(S1_1, xan_lin_var(Lid)),
                                    Ge1 = xan_st_add_le(S1_1, xan_lin_add(xan_lin_var_c(Lid, -1), xan_lin_const(1))),
                                    case (Op =:= null) of
                                        true -> xan_vc_cond_list_pred(Op, al_cdr(Brs), al_cons(Eq0, Tacc), al_cons(Ge1, Facc));
                                        false -> xan_vc_cond_list_pred(Op, al_cdr(Brs), al_cons(Ge1, Tacc), al_cons(Eq0, Facc))
                                    end;
                                    false -> case (al_truthy(xan_union_kind_p(xan_strip_utd(K))) orelse
                                        (al_pairp(xan_strip_utd(K)) andalso (al_car(xan_strip_utd(K)) =:= tparam)) orelse
                                        ((Op =:= pairp) andalso
                                            (al_truthy(xan_opt_kind_p(xan_strip_utd(K))) orelse
                                                al_truthy(xan_nonnull_validated_kind_p(xan_strip_utd(K)))))) of
                                        true -> Sp = xan_vc_split_type_pred_one(Op, Vid, K, St),
                                        xan_vc_cond_list_pred(
                                            Op,
                                            al_cdr(Brs),
                                            xan_rev_append(al_car(Sp), Tacc),
                                            xan_rev_append(al_cdr(Sp), Facc)
                                        );
                                        false -> al_cons(nil, (al_str(Op) ++ " requires list, union, or nullable operand in verified contract, got " ++ al_str(K)))
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Evaluate let / par-let / let* bindings -> (cons t (list (cons new-env st))) | (cons nil err)
xan_vc_eval_let_binds(Binds, OuterEnv, Ests, SeqP, Genv) ->
    case (Binds =:= nil orelse Binds =:= []) of
        true -> al_cons(true, Ests);
        false ->
            B = al_car(Binds),
            Lp = xan_let_lhs_parts(al_car(B)),
            Nm = al_car(Lp),
            Ty = al_cdr(Lp),
            Want = case al_truthy(Ty) of
                true -> xan_type_kind(Ty, xan_ge_smap(Genv), xan_ge_dmap(Genv), xan_ge_tparams(Genv));
                false -> nil
            end,
            Rhs = al_car(al_cdr(B)),
            xan_let_ok(
                (a__ty(
                    case (al_truthy(Ty) andalso
                        al_truthy(xan_type_mentions_future_p(Ty, xan_ge_smap(Genv), xan_ge_dmap(Genv), #{}))) of
                        true -> al_cons(nil, ("Verification error in let binding " ++ al_str(Nm) ++ ": future / (future T) is impure concurrency and fails closed"));
                        false -> case (al_truthy(Ty) andalso (Want =:= nil orelse Want =:= [])) of
                            true -> xan_err_cat("Unsupported typed let binding: ", al_str(Nm));
                            false -> [true]
                        end
                    end
                ))(r(xan_vc_eval_one_bind(Nm, Rhs, Want, OuterEnv, Ests, SeqP, Genv, nil))),
                case (xan_proper_list_len(r) > 128) of
                    true -> al_cons(nil, "Verification failed: branch explosion limit (128) exceeded in let");
                    false -> xan_vc_eval_let_binds(al_cdr(Binds), OuterEnv, r, SeqP, Genv)
                end
            )
    end.

%% Symbolically evaluate one let/let*/par-let binding RHS across active (env . state) pairs and bind its result.
xan_vc_eval_one_bind(Nm, Rhs, Want, OuterEnv, Ests, SeqP, Genv, Acc) ->
    case (Ests =:= nil orelse Ests =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Es = al_car(Ests),
            CurEnv = al_car(Es),
            St = al_cdr(Es),
            EvalEnv = case al_truthy(SeqP) of
                true -> CurEnv;
                false -> OuterEnv
            end,
            xan_let_ok(
                (er(
                    xan_vc_eval(
                        Rhs,
                        EvalEnv,
                        St,
                        Genv,
                        case (Want =:= any) of
                            true -> nil;
                            false -> Want
                        end
                    )
                ))(a__ty(xan_vc_check_let_kinds(Nm, Want, er)), nacc(xan_vc_bind_results(Nm, Want, CurEnv, er, Acc))),
                xan_vc_eval_one_bind(Nm, Rhs, Want, OuterEnv, al_cdr(Ests), SeqP, Genv, nacc)
            )
    end.

%% Check all RHS exit kinds without granting runtime validation that a let annotation does not perform.
xan_vc_check_let_kinds(Nm, Want, Brs) ->
    case ((Want =:= nil orelse Want =:= []) orelse (Want =:= any) orelse (Brs =:= nil orelse Brs =:= [])) of
        true -> [true];
        false ->
            Got = xan_strip_utd(al_at(al_car(Brs), 1)),
            case (al_truthy(xan_kind_compat_p(Got, Want)) orelse
                ((is_list(Got) andalso Got =/= []) andalso (al_car(Got) =:= Want))) of
                true -> xan_vc_check_let_kinds(Nm, Want, al_cdr(Brs));
                false -> al_cons(nil, ("Type mismatch in let binding " ++ al_str(Nm) ++ ": expected " ++ al_str(Want) ++ ", got " ++ al_str(Got)))
            end
    end.

%% Kind a binder carrying an explicit `int` or `num` annotation takes. Those two annotations are the binder's
%% whole type: `int` grants no fix61 range and `num` is not modelled numerically, so a narrower initializer
%% kind is widened back to the declaration instead of leaking a fixnum fact the declared type does not carry.
xan_vc_declared_bind_kind(Want, Rk) ->
    case (((Want =:= exint) orelse (Want =:= num)) andalso (not al_truthy(xan_values_kind_p(Rk)))) of
        true ->
            case al_truthy(xan_utd_p(Rk)) of
                true -> al_cons(utd, Want);
                false -> Want
            end;
        false -> Rk
    end.

%% Extend a lexical symbolic environment with a newly bound variable across all result branches, rejecting multi-value (values ...).
xan_vc_bind_results(Nm, Want, BaseEnv, Brs, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, Acc);
        false ->
            B = al_car(Brs),
            case al_truthy(xan_values_kind_p(al_at(B, 1))) of
                true -> al_cons(nil, ("Multi-value (values ...) cannot be bound in let/let*/par-let for '" ++ al_str(Nm) ++ "' (use bind/mv-let)"));
                false ->
                    xan_vc_bind_results(
                        Nm,
                        Want,
                        BaseEnv,
                        al_cdr(Brs),
                        al_cons(al_cons(al_put(BaseEnv, Nm, al_cons(al_at(B, 0), xan_vc_declared_bind_kind(Want, al_at(B, 1)))), al_at(B, 2)), Acc)
                    )
            end
    end.

%% Evaluate progn over a list of expressions (checking safety on all non-final exprs!)
xan_vc_eval_progn(Exprs, Env, St, Genv, ExpK) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> al_cons(nil, "Empty progn");
        false -> case al_null(al_cdr(Exprs)) of
            true -> xan_vc_eval(al_car(Exprs), Env, St, Genv, ExpK);
            false -> xan_let_ok(
                (er(xan_vc_eval(al_car(Exprs), Env, St, Genv, nil)))(),
                xan_vc_eval_progn_rest(al_cdr(Exprs), Env, er, Genv, ExpK, nil)
            )
        end
    end.

%% Continue evaluating remaining progn expressions across each branch produced by an earlier side expression.
xan_vc_eval_progn_rest(Exprs, Env, Brs, Genv, ExpK, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xan_let_ok(
                (er(xan_vc_eval_progn(Exprs, Env, al_at(al_car(Brs), 2), Genv, ExpK)))(),
                xan_vc_eval_progn_rest(Exprs, Env, al_cdr(Brs), Genv, ExpK, xan_rev_append(er, Acc))
            )
    end.

%% Symbolically evaluate a body expression sequence across every bound (env . state) pair.
xan_vc_eval_over_ests(Body, Ests, Genv, ExpK, Acc) ->
    case (Ests =:= nil orelse Ests =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            Es = al_car(Ests),
            xan_let_ok(
                (er(xan_vc_eval_progn(Body, al_car(Es), al_cdr(Es), Genv, ExpK)))(),
                xan_vc_eval_over_ests(Body, al_cdr(Ests), Genv, ExpK, xan_rev_append(er, Acc))
            )
    end.

%% Check constant value of an integer var-id from its term/hyps (for constant divisor/mul detection)
xan_vc_known_const(Vid, HypsLe) ->
    xan_vc_known_const_loop(Vid, HypsLe, nil, nil).

%% Scan unit bounds in linear hypotheses to detect when an integer variable is pinned to an exact constant.
xan_vc_known_const_loop(Vid, Hyps, Lo, Hi) ->
    case (Hyps =:= nil orelse Hyps =:= []) of
        true ->
            case ((not (Lo =:= nil orelse Lo =:= [])) andalso
                (not (Hi =:= nil orelse Hi =:= [])) andalso
                (Lo == Hi)) of
                true -> Lo;
                false -> nil
            end;
        false ->
            L = al_car(Hyps),
            Cs = al_cdr(L),
            case ((is_list(Cs) andalso Cs =/= []) andalso
                al_null(al_cdr(Cs)) andalso
                (al_car(al_car(Cs)) =:= Vid)) of
                true ->
                    S = al_cdr(al_car(Cs)),
                    K = al_car(L),
                    case (S == -1) of
                        true -> xan_vc_known_const_loop(
                            Vid,
                            al_cdr(Hyps),
                            case ((Lo =:= nil orelse Lo =:= []) orelse (K > Lo)) of
                                true -> K;
                                false -> Lo
                            end,
                            Hi
                        );
                        false -> case (S == 1) of
                            true -> U = (0 - K),
                            xan_vc_known_const_loop(
                                Vid,
                                al_cdr(Hyps),
                                Lo,
                                case ((Hi =:= nil orelse Hi =:= []) orelse (U < Hi)) of
                                    true -> U;
                                    false -> Hi
                                end
                            );
                            false -> xan_vc_known_const_loop(Vid, al_cdr(Hyps), Lo, Hi)
                        end
                    end;
                false -> xan_vc_known_const_loop(Vid, al_cdr(Hyps), Lo, Hi)
            end
    end.

%% Evaluate binary arithmetic op on arg branches
%% Compute exact BigInt 2^k for constant fxshl shift multiplication.
xan_pow2_loop(K, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false -> xan_pow2_loop(al_wrap((K - 1)), (Acc * 2))
    end.

%% Prove every integer-typed argument in a call or constructor fits within its required runtime domain [lo, hi].
xan_vc_prove_int_args_range(Aids, Ks, Lo, Hi, St, Desc) ->
    case (Aids =:= nil orelse Aids =:= []) of
        true -> al_cons(true, St);
        false ->
            Aid = al_car(Aids),
            K = al_car(Ks),
            case (K =:= int) of
                true ->
                    xan_let_ok(
                        (r(xan_vc_prove_range(St, Aid, Lo, Hi, Desc)))(),
                        xan_vc_prove_int_args_range(al_cdr(Aids), al_cdr(Ks), Lo, Hi, r, Desc)
                    );
                false -> xan_vc_prove_int_args_range(al_cdr(Aids), al_cdr(Ks), Lo, Hi, St, Desc)
            end
    end.

%% Discharge the i64 range of int and (? i64) boundary args: prove it for validated actuals; assume it for unvalidated
%% int args where the boundary has a runtime guard (gs flag); reject unvalidated values at (? i64) boundaries.
xan_vc_guard_int_args(Aids, Aks, Ks, Gs, Lo, Hi, St, Desc) ->
    case (Aids =:= nil orelse Aids =:= []) of
        true -> al_cons(true, St);
        false ->
            Aid = al_car(Aids),
            Ak = al_car(Aks),
            K = al_car(Ks),
            G = al_car(Gs),
            case al_truthy(xan_kind_opt_or_union_has_int_p(K)) of
                true -> case (Ak =:= int) of
                    true -> xan_let_ok(
                        (r(xan_vc_prove_range(St, Aid, Lo, Hi, Desc)))(),
                        xan_vc_guard_int_args(al_cdr(Aids), al_cdr(Aks), al_cdr(Ks), al_cdr(Gs), Lo, Hi, r, Desc)
                    );
                    false -> case al_truthy(xan_utd_p(Ak)) of
                        true -> al_cons(nil, ("Unvalidated value cannot cross " ++ al_str(K) ++ " boundary in " ++ Desc));
                        false -> xan_vc_guard_int_args(al_cdr(Aids), al_cdr(Aks), al_cdr(Ks), al_cdr(Gs), Lo, Hi, St, Desc)
                    end
                end;
                false -> case (not (K =:= int)) of
                    true -> xan_vc_guard_int_args(al_cdr(Aids), al_cdr(Aks), al_cdr(Ks), al_cdr(Gs), Lo, Hi, St, Desc);
                    false -> case al_truthy(xan_utd_int_p(Ak)) of
                        true -> xan_vc_guard_int_args(
                            al_cdr(Aids),
                            al_cdr(Aks),
                            al_cdr(Ks),
                            al_cdr(Gs),
                            Lo,
                            Hi,
                            case (al_truthy(G) andalso al_null(xan_st_mode(St))) of
                                true -> xan_st_assume_range(St, Aid, Lo, Hi);
                                false -> St
                            end,
                            Desc
                        );
                        false -> xan_let_ok(
                            (r(xan_vc_prove_range(St, Aid, Lo, Hi, Desc)))(),
                            xan_vc_guard_int_args(al_cdr(Aids), al_cdr(Aks), al_cdr(Ks), al_cdr(Gs), Lo, Hi, r, Desc)
                        )
                    end
                end
            end
    end.

%% Allocate a fresh int term named nm constrained equal to linear form x, returning (term-id . state).
% local
xan_st_fresh_int_eq(St, Nm, X) ->
    Ar = xan_st_alloc_fresh(St, al_vec([var, Nm, int])),
    Rid = al_car(Ar),
    al_cons(Rid, xan_st_add_eq_int(al_cdr(Ar), xan_lin_sub(xan_lin_var(Rid), X))).

%% Result term of an exact-integer arithmetic op on validated operands a, v2: Ok (term-id . state) after proving any
%% nonzero divisor, or an error for a non-constant fxshl count or an unsupported op. Fixnum range checks are the caller's.
% local
xan_vc_arith_int_term(Op, A, V2, St) ->
    case ((Op =:= '+') orelse (Op =:= 'fx+')) of
        true -> al_cons(true, xan_st_fresh_int_eq(St, "__add", xan_lin_add(xan_lin_var(A), xan_lin_var(V2))));
        false -> case ((Op =:= '-') orelse (Op =:= 'fx-')) of
            true -> al_cons(true, xan_st_fresh_int_eq(St, "__sub", xan_lin_diff(A, V2)));
            false -> case ((Op =:= '*') orelse (Op =:= 'fx*')) of
                true -> Ca = xan_vc_known_const(A, al_at(St, 3)),
                Cb = xan_vc_known_const(V2, al_at(St, 3)),
                al_cons(true, case (not (Ca =:= nil orelse Ca =:= [])) of
    true -> xan_st_fresh_int_eq(St, "__mulc", xan_lin_var_c(V2, Ca));
    false -> case (not (Cb =:= nil orelse Cb =:= [])) of
        true -> xan_st_fresh_int_eq(St, "__mulc", xan_lin_var_c(A, Cb));
        false -> xan_st_alloc_cached(St, ("mul:" ++ al_str(A) ++ ":" ++ al_str(V2)), al_vec([mul, A, V2]))
    end
end);
                false -> case ((Op =:= '/') orelse (Op =:= mod) orelse (Op =:= 'fx/') orelse (Op =:= fxmod)) of
                    true -> xan_let_ok(
                        (s1(xan_vc_prove_nz(St, V2, (al_str(Op) ++ " divisor != 0"))))(),
                        begin
                            Cd = xan_vc_known_const(V2, al_at(s1, 3)),
                            IsDiv = ((Op =:= '/') orelse (Op =:= 'fx/')),
                            al_cons(true, case ((not (Cd =:= nil orelse Cd =:= [])) andalso (not (Cd == 0))) of
                            true ->
                                Qr = xan_st_alloc_cached(s1, ("fdivc:" ++ al_str(A) ++ ":" ++ al_str(Cd)), al_vec(['fdiv-c', A, Cd])),
                                case al_truthy(IsDiv) of
                                    true -> Qr;
                                    false ->
                                        xan_st_alloc_cached(
                                            al_cdr(Qr),
                                            ("fmodc:" ++ al_str(A) ++ ":" ++ al_str(Cd)),
                                            al_vec(['fmod-c', A, Cd])
                                        )
                                end;
                            false ->
                                Qr_1 = xan_st_alloc_cached(s1, ("fdiv:" ++ al_str(A) ++ ":" ++ al_str(V2)), al_vec([fdiv, A, V2])),
                                Qid = al_car(Qr_1),
                                Rr = xan_st_alloc_cached(
                                    al_cdr(Qr_1),
                                    ("fmod:" ++ al_str(A) ++ ":" ++ al_str(V2)),
                                    al_vec([fmod, A, V2])
                                ),
                                Pr = xan_st_alloc_cached(
                                    al_cdr(Rr),
                                    ("mul:" ++ al_str(Qid) ++ ":" ++ al_str(V2)),
                                    al_vec([mul, Qid, V2])
                                ),
                                al_cons(case al_truthy(IsDiv) of
                            true -> Qid;
                            false -> al_car(Rr)
                        end, al_cdr(Pr))
                        end)
                        end
                    );
                    false -> case (Op =:= fxshl) of
                        true -> Ck = xan_vc_known_const(V2, al_at(St, 3)),
                        case ((Ck =:= nil orelse Ck =:= []) orelse (Ck < 0) orelse (Ck > 60)) of
                            true -> al_cons(nil, "fxshl requires provably constant shift count in 0..60");
                            false -> al_cons(true, xan_st_fresh_int_eq(St, "__fxshl", xan_lin_var_c(A, xan_pow2_loop(Ck, 1))))
                        end;
                        false -> al_cons(nil, ("Unsupported arithmetic op: " ++ al_str(Op)))
                    end
                end
            end
        end
    end.

%% Symbolically evaluate exact and fixnum arithmetic (+, -, *, /, mod, fx*, fxshl), generating overflow and div!=0 VCs.
xan_vc_eval_arith_op(Op, IsFx, Brs, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            Ids = al_at(B, 0),
            Ks = al_at(B, 1),
            St0 = al_at(B, 2),
            A = al_nth(0, Ids),
            V2 = al_nth(1, Ids),
            Ka = al_nth(0, Ks),
            Kb = al_nth(1, Ks),
            Rk = xan_arith_result_kind(Ka, Kb, IsFx),
            case (Rk =:= nil orelse Rk =:= []) of
                true -> al_cons(nil, ("Arithmetic op '" ++ al_str(Op) ++ "' requires int operands, got " ++ al_str(Ka) ++ " and " ++ al_str(Kb)));
                false ->
                    xan_let_ok(
                        (st(
                            case al_truthy(IsFx) of
                                true -> xan_let_ok(
                                    (r1(xan_vc_prove_range(St0, A, xan_fx_min(), xan_fx_max(), (al_str(Op) ++ " lhs fixnum"))))(),
                                    xan_vc_prove_range(r1, V2, xan_fx_min(), xan_fx_max(), (al_str(Op) ++ " rhs fixnum"))
                                );
                                false -> case al_truthy(xan_utd_p(Rk)) of
                                    true -> xan_st_event(
                                        St0,
                                        case (Op =:= mod) of
                                            true -> num2i;
                                            false -> case (Op =:= '/') of
                                                true -> num2d;
                                                false -> num2
                                            end
                                        end,
                                        [A, V2]
                                    );
                                    false -> case al_truthy(xan_utd_p(Ka)) of
                                        true -> xan_st_event(St0, int, [A]);
                                        false -> case al_truthy(xan_utd_p(Kb)) of
                                            true -> xan_st_event(St0, int, [V2]);
                                            false -> al_cons(true, St0)
                                        end
                                    end
                                end
                            end
                        ))(),
                        case al_truthy(xan_utd_p(Rk)) of
                            true -> xan_let_ok(
                                (s1(
                                    case ((Op =:= '/') orelse (Op =:= mod)) of
                                        true -> xan_vc_prove_nz(st, V2, (al_str(Op) ++ " divisor != 0"));
                                        false -> al_cons(true, st)
                                    end
                                ))(),
                                begin
                                    Ar = xan_st_alloc_cached(
                                        s1,
                                        ("utdarith:" ++ al_str(Op) ++ ":" ++ al_str(A) ++ ":" ++ al_str(V2)),
                                        al_vec([var, "__utd_arith", int])
                                    ),
                                    S2 = xan_st_add_ev_fact(al_cdr(Ar), deriv, [al_car(Ar), A, V2]),
                                    xan_vc_eval_arith_op(Op, IsFx, al_cdr(Brs), al_cons(al_vec([al_car(Ar), Rk, S2]), Acc))
                                end
                            );
                            false -> xan_let_ok(
                                (rp(xan_vc_arith_int_term(Op, A, V2, st)))(),
                                begin
                                    Rid = al_car(rp),
                                    S1 = al_cdr(rp),
                                    xan_let_ok(
                                        (sr1(
                                            case (al_truthy(IsFx) orelse (Op =:= fxshl)) of
                                                true -> xan_vc_prove_range(S1, Rid, xan_fx_min(), xan_fx_max(), (al_str(Op) ++ " result fixnum"));
                                                false -> al_cons(true, S1)
                                            end
                                        ))(),
                                        xan_vc_eval_arith_op(Op, IsFx, al_cdr(Brs), al_cons(al_vec([Rid, Rk, sr1]), Acc))
                                    )
                                end
                            )
                        end
                    )
            end
    end.

%% Evaluate typed vector operations with FULL runtime bounds, cap & domain safety VCs
%% Return the runtime maximum allocation length cap for a typed vector kind.
xan_vc_vec_cap_for(Vt) ->
    case Vt of
        i64vec -> xan_i64vec_cap();
        i32vec -> xan_i32vec_cap();
        u8vec -> xan_u8vec_cap();
        f32vec -> xan_f32vec_cap();
        f64vec -> xan_i64vec_cap();
        _ -> 0
    end.

%% Prove a vector element value fits within the domain of i64-vec, i32-vec, u8-vec, or f32-vec.
xan_vc_prove_vec_elem_range(St, Vt, ValId, ValK) ->
    case (Vt =:= i64vec) of
        true -> case (not (ValK =:= int)) of
            true -> al_cons(nil, "i64-vec element must be int");
            false -> xan_vc_prove_range(St, ValId, xan_i64_raw_min(), xan_i64_raw_max(), "i64-vec element i64")
        end;
        false -> case (Vt =:= i32vec) of
            true -> case (not (ValK =:= int)) of
                true -> al_cons(nil, "i32-vec element must be int");
                false -> xan_vc_prove_range(St, ValId, xan_i32_min(), xan_i32_max(), "i32-vec element i32")
            end;
            false -> case (Vt =:= u8vec) of
                true -> case (not (ValK =:= int)) of
                    true -> al_cons(nil, "u8-vec element must be int");
                    false -> xan_vc_prove_range(St, ValId, 0, 255, "u8-vec element u8")
                end;
                false -> case (Vt =:= f32vec) of
                    true -> case ((ValK =:= float) orelse (ValK =:= int)) of
                        true -> al_cons(true, St);
                        false -> al_cons(nil, "f32-vec element must be float or int")
                    end;
                    false -> al_cons(nil, "unknown vector type")
                end
            end
        end
    end.

%% Return the symbolic element kind ('float for f32-vec, 'int for integer vectors).
xan_vc_vec_elem_kind(Vt) ->
    case (Vt =:= f32vec) of
        true -> float;
        false -> int
    end.

%% Return true if every kind in a non-empty list is equal to the first element's kind.
xan_all_kinds_equal_loop(K0, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case (K0 =:= al_car(Ks)) of
            true -> xan_all_kinds_equal_loop(K0, al_cdr(Ks));
            false -> nil
        end
    end.

%% Return true if a non-empty tuple element-kind list is homogeneous.
xan_all_kinds_equal_p(Ks) ->
    case (is_list(Ks) andalso Ks =/= []) of
        true ->
            xan_all_kinds_equal_loop(al_car(Ks), al_cdr(Ks));
        false -> nil
    end.

%% Length branch (vec len-id 'int st) of a vector/str/list operand, first pinning a tuple operand's fixed length.
% local
xan_vc_len_br(St, Vid, K) ->
    Lr = xan_st_vlen(
        case al_truthy(xan_tuple_kind_p(K)) of
            true -> xan_st_assume_tuple_len(St, Vid, K);
            false -> St
        end,
        Vid
    ),
    al_vec([al_car(Lr), int, al_cdr(Lr)]).

%% Length-style vector ops (*-vec-len, vec-len, len, length): type-check the operand and return its length branch.
xan_vc_vec_op_len_br(Op, Ids, Ks, St, Nargs) ->
    case ((Op =:= 'i64-vec-len') orelse
        (Op =:= 'i32-vec-len') orelse
        (Op =:= 'u8-vec-len') orelse
        (Op =:= 'f32-vec-len')) of
        true -> Want = case Op of
            'i64-vec-len' -> i64vec;
            'i32-vec-len' -> i32vec;
            'u8-vec-len' -> u8vec;
            _ -> f32vec
        end,
        case (not ((Nargs =:= 1) andalso (al_nth(0, Ks) =:= Want))) of
            true -> al_cons(nil, (al_str(Op) ++ " requires 1 arg of type " ++ al_str(Want)));
            false -> al_cons(true, xan_vc_len_br(St, al_nth(0, Ids), Want))
        end;
        false -> case (Op =:= 'vec-len') of
            true -> case (not (Nargs =:= 1)) of
                true -> al_cons(nil, "vec-len requires 1 arg");
                false ->
                    K0 = al_nth(0, Ks),
                    V0 = al_nth(0, Ids),
                    case (al_truthy(xan_tuple_kind_p(K0)) orelse al_truthy(xan_vec_kind_p(K0))) of
                        true -> al_cons(true, xan_vc_len_br(St, V0, K0));
                        false -> xan_err_cat("vec-len unsupported on type ", al_str(K0))
                    end
            end;
            false -> case (Op =:= len) of
                true -> case (not (Nargs =:= 1)) of
                    true -> al_cons(nil, "len requires 1 arg");
                    false ->
                        K0_1 = al_nth(0, Ks),
                        V0_1 = al_nth(0, Ids),
                        case (al_truthy(xan_tuple_kind_p(K0_1)) orelse
                            (K0_1 =:= i64vec) orelse
                            (K0_1 =:= i32vec) orelse
                            (K0_1 =:= u8vec) orelse
                            (K0_1 =:= f32vec) orelse
                            (K0_1 =:= f64vec) orelse
                            (K0_1 =:= str) orelse
                            al_truthy(xan_vec_kind_p(K0_1)) orelse
                            al_truthy(xan_list_kind_p(K0_1))) of
                            true -> al_cons(true, xan_vc_len_br(St, V0_1, K0_1));
                            false -> xan_err_cat("len unsupported on type ", al_str(K0_1))
                        end
                end;
                false -> case (Op =:= length) of
                    true -> case (not (Nargs =:= 1)) of
                        true -> al_cons(nil, "length requires 1 arg");
                        false ->
                            K0_2 = al_nth(0, Ks),
                            V0_2 = al_nth(0, Ids),
                            case (al_truthy(xan_tuple_kind_p(K0_2)) orelse
                                (K0_2 =:= str) orelse
                                al_truthy(xan_vec_kind_p(K0_2)) orelse
                                al_truthy(xan_list_kind_p(K0_2))) of
                                true -> al_cons(true, xan_vc_len_br(St, V0_2, K0_2));
                                false -> al_cons(nil, ("length unsupported on typed vector/type " ++ al_str(K0_2) ++ " (use len)"))
                            end
                    end;
                    false -> xan_err_cat("Unsupported vector op: ", al_str(Op))
                end
            end
        end
    end.

%% vec-ref branch: constant-index or homogeneous tuple indexing and bounds-checked (vec T) indexing.
xan_vc_vec_op_ref_br(Op, Ids, Ks, St, Nargs) ->
    case (Op =:= 'vec-ref') of
        true -> case (not (Nargs =:= 2)) of
            true -> al_cons(nil, "vec-ref requires 2 args");
            false ->
                K0 = al_nth(0, Ks),
                K1 = al_nth(1, Ks),
                VId = al_nth(0, Ids),
                IId = al_nth(1, Ids),
                case (not (K1 =:= int)) of
                    true -> al_cons(nil, ("vec-ref requires int index, got " ++ al_str(K1)));
                    false -> case al_truthy(xan_tuple_kind_p(K0)) of
                        true -> ElemKs = al_cdr(K0),
                        Tn = xan_proper_list_len(ElemKs),
                        S1 = xan_st_assume_tuple_len(St, VId, K0),
                        Lr = xan_st_vlen(S1, VId),
                        Lid = al_car(Lr),
                        S1b = al_cdr(Lr),
                        C = xan_vc_known_const(IId, al_at(S1b, 3)),
                        case (not (C =:= nil orelse C =:= [])) of
                            true -> case ((C < 0) orelse (C >= Tn)) of
                                true -> al_cons(nil, ("vec-ref tuple index " ++ al_str(C) ++ " out of bounds for tuple of length " ++ al_str(Tn)));
                                false ->
                                    xan_let_ok(
                                        (r2(xan_vc_prove_index(S1b, IId, Lid, "vec-ref tuple")))(),
                                        begin
                                            Ek = al_nth(C, ElemKs),
                                            Vd = maps:get(VId, al_at(r2, 1), nil),
                                            case ((al_at(Vd, 0) =:= app) andalso
                                                (al_at(Vd, 1) =:= tuple) andalso
                                                (C < xan_proper_list_len(al_at(Vd, 2)))) of
                                                true -> al_cons(true, al_vec([al_nth(C, al_at(Vd, 2)), Ek, r2]));
                                                false ->
                                                    Ar = xan_st_app(r2, ("tup-ref:" ++ al_str(C)), al_cons('tup-ref', C), [VId], Ek),
                                                    al_cons(true, al_vec([al_car(Ar), xan_utd_kind(Ek), al_cdr(Ar)]))
                                            end
                                        end
                                    )
                            end;
                            false -> case (not al_truthy(xan_all_kinds_equal_p(ElemKs))) of
                                true -> al_cons(nil, "vec-ref on heterogeneous tuple requires a provably constant index");
                                false -> xan_let_ok(
                                    (r2(xan_vc_prove_index(S1b, IId, Lid, "vec-ref tuple")))(),
                                    begin
                                        Ek_1 = al_car(ElemKs),
                                        Ar_1 = xan_st_app(r2, "vref:tuple", al_cons(vref, tuple), [VId, IId], Ek_1),
                                        al_cons(true, al_vec([al_car(Ar_1), xan_utd_kind(Ek_1), al_cdr(Ar_1)]))
                                    end
                                )
                            end
                        end;
                        false -> case ((is_list(K0) andalso K0 =/= []) andalso (al_car(K0) =:= vec)) of
                            true -> Ek_2 = al_cdr(K0),
                            Lr_1 = xan_st_vlen(St, VId),
                            Lid_1 = al_car(Lr_1),
                            S1_1 = al_cdr(Lr_1),
                            xan_let_ok(
                                (r2(xan_vc_prove_index(S1_1, IId, Lid_1, "vec-ref")))(),
                                begin
                                    Ar_2 = xan_st_app(r2, "vref:vec", al_cons(vref, vec), [VId, IId], Ek_2),
                                    al_cons(true, al_vec([al_car(Ar_2), xan_utd_kind(Ek_2), al_cdr(Ar_2)]))
                                end
                            );
                            false -> al_cons(nil, ("vec-ref requires tuple or parameterized (vec T), got " ++ al_str(K0)))
                        end
                    end
                end
        end;
        false -> xan_err_cat("Unsupported vector op: ", al_str(Op))
    end.

%% Typed vector constructors and accessors (*-vec-make, *-vec-ref, *-vec-set) with cap, bounds and domain VCs.
xan_vc_vec_op_typed_br(Op, Ids, Ks, St, Nargs) ->
    case ((Op =:= 'i64-vec-make') orelse
        (Op =:= 'i32-vec-make') orelse
        (Op =:= 'u8-vec-make') orelse
        (Op =:= 'f32-vec-make')) of
        true -> case (not (Nargs =:= 2)) of
            true -> xan_err_cat(al_str(Op), " requires 2 args");
            false ->
                Vt = case Op of
                    'i64-vec-make' -> i64vec;
                    'i32-vec-make' -> i32vec;
                    'u8-vec-make' -> u8vec;
                    _ -> f32vec
                end,
                NId = al_nth(0, Ids),
                VId = al_nth(1, Ids),
                case (not (al_nth(0, Ks) =:= int)) of
                    true -> xan_err_cat(al_str(Op), " size must be int");
                    false ->
                        xan_let_ok(
                            (r1(xan_vc_prove_range(St, NId, 0, xan_vc_vec_cap_for(Vt), (al_str(Op) ++ " length cap"))))(r2(xan_vc_prove_vec_elem_range(r1, Vt, VId, al_nth(1, Ks)))),
                            begin
                                Ar = xan_st_app(r2, ("vmake:" ++ al_str(Vt)), al_cons(vmake, Vt), [NId, VId], Vt),
                                Vid = al_car(Ar),
                                Lr = xan_st_vlen(al_cdr(Ar), Vid),
                                S3 = xan_st_add_eq_int(al_cdr(Lr), xan_lin_sub(xan_lin_var(al_car(Lr)), xan_lin_var(NId))),
                                al_cons(true, al_vec([Vid, Vt, S3]))
                            end
                        )
                end
        end;
        false -> case ((Op =:= 'i64-vec-ref') orelse
            (Op =:= 'i32-vec-ref') orelse
            (Op =:= 'u8-vec-ref') orelse
            (Op =:= 'f32-vec-ref')) of
            true -> case (not (Nargs =:= 2)) of
                true -> xan_err_cat(al_str(Op), " requires 2 args");
                false ->
                    Vt_1 = case Op of
                        'i64-vec-ref' -> i64vec;
                        'i32-vec-ref' -> i32vec;
                        'u8-vec-ref' -> u8vec;
                        _ -> f32vec
                    end,
                    VId_1 = al_nth(0, Ids),
                    IId = al_nth(1, Ids),
                    case (not ((al_nth(0, Ks) =:= Vt_1) andalso (al_nth(1, Ks) =:= int))) of
                        true -> xan_err_cat(al_str(Op), " type mismatch");
                        false ->
                            Lr_1 = xan_st_vlen(St, VId_1),
                            Lid = al_car(Lr_1),
                            S1 = al_cdr(Lr_1),
                            xan_let_ok(
                                (r2(xan_vc_prove_index(S1, IId, Lid, al_str(Op))))(),
                                begin
                                    Ek = xan_vc_vec_elem_kind(Vt_1),
                                    Ar_1 = xan_st_app(r2, ("vref:" ++ al_str(Vt_1)), al_cons(vref, Vt_1), [VId_1, IId], Ek),
                                    Rid = al_car(Ar_1),
                                    S2 = al_cdr(Ar_1),
                                    S3_1 = case (Vt_1 =:= u8vec) of
                                        true -> xan_st_add_le(
                                            xan_st_add_le(S2, xan_lin_var_c(Rid, -1)),
                                            xan_lin_add(xan_lin_var(Rid), xan_lin_const(-255))
                                        );
                                        false -> case (Vt_1 =:= i32vec) of
                                            true -> xan_st_add_le(
                                                xan_st_add_le(S2, xan_lin_add(xan_lin_var_c(Rid, -1), xan_lin_const(xan_i32_min()))),
                                                xan_lin_add(xan_lin_var(Rid), xan_lin_const((0 - xan_i32_max())))
                                            );
                                            false -> case (Vt_1 =:= i64vec) of
                                                true -> xan_st_assume_range(S2, Rid, xan_i64_raw_min(), xan_i64_raw_max());
                                                false -> S2
                                            end
                                        end
                                    end,
                                    al_cons(true, al_vec([Rid, Ek, S3_1]))
                                end
                            )
                    end
            end;
            false -> case ((Op =:= 'i64-vec-set') orelse
                (Op =:= 'i32-vec-set') orelse
                (Op =:= 'u8-vec-set') orelse
                (Op =:= 'f32-vec-set')) of
                true -> case (not (Nargs =:= 3)) of
                    true -> xan_err_cat(al_str(Op), " requires 3 args");
                    false ->
                        Vt_2 = case Op of
                            'i64-vec-set' -> i64vec;
                            'i32-vec-set' -> i32vec;
                            'u8-vec-set' -> u8vec;
                            _ -> f32vec
                        end,
                        VId_2 = al_nth(0, Ids),
                        IId_1 = al_nth(1, Ids),
                        XId = al_nth(2, Ids),
                        case (not ((al_nth(0, Ks) =:= Vt_2) andalso (al_nth(1, Ks) =:= int))) of
                            true -> xan_err_cat(al_str(Op), " type mismatch");
                            false ->
                                Lr_2 = xan_st_vlen(St, VId_2),
                                Lid_1 = al_car(Lr_2),
                                S1_1 = al_cdr(Lr_2),
                                xan_let_ok(
                                    (r2(xan_vc_prove_index(S1_1, IId_1, Lid_1, al_str(Op))))(r3(xan_vc_prove_vec_elem_range(r2, Vt_2, XId, al_nth(2, Ks)))),
                                    begin
                                        Ar_2 = xan_st_app(r3, ("vset:" ++ al_str(Vt_2)), al_cons(vset, Vt_2), [VId_2, IId_1, XId], Vt_2),
                                        Nid = al_car(Ar_2),
                                        Nlr = xan_st_vlen(al_cdr(Ar_2), Nid),
                                        S4 = xan_st_add_eq_int(al_cdr(Nlr), xan_lin_sub(xan_lin_var(al_car(Nlr)), xan_lin_var(Lid_1))),
                                        al_cons(true, al_vec([Nid, Vt_2, S4]))
                                    end
                                )
                        end
                end;
                false -> xan_err_cat("Unsupported vector op: ", al_str(Op))
            end
        end
    end.

%% Typed vector arithmetic and scans (add/dot, f32 scale, u8 find, *-vec-sum) with length and range facts.
xan_vc_vec_op_arith_br(Op, Ids, Ks, St, Nargs) ->
    case ((Op =:= 'i32-vec-add') orelse (Op =:= 'f32-vec-add') orelse (Op =:= 'i32-vec-dot')) of
        true -> case (not (Nargs =:= 2)) of
            true -> xan_err_cat(al_str(Op), " requires 2 args");
            false ->
                Vt = case (Op =:= 'f32-vec-add') of
                    true -> f32vec;
                    false -> i32vec
                end,
                AId = al_nth(0, Ids),
                BId = al_nth(1, Ids),
                case (not ((al_nth(0, Ks) =:= Vt) andalso (al_nth(1, Ks) =:= Vt))) of
                    true -> xan_err_cat(al_str(Op), " type mismatch");
                    false ->
                        La = xan_st_vlen(St, AId),
                        Lb = xan_st_vlen(al_cdr(La), BId),
                        xan_let_ok(
                            (er(xan_vc_prove_int_eq(al_cdr(Lb), al_car(La), al_car(Lb), (al_str(Op) ++ " equal lengths"))))(),
                            case (Op =:= 'i32-vec-dot') of
                                true ->
                                    Ar = xan_st_app(er, "i32dot", i32dot, [AId, BId], int),
                                    al_cons(true, al_vec([al_car(Ar), int, al_cdr(Ar)]));
                                false ->
                                    Ar_1 = xan_st_app(er, ("vadd:" ++ al_str(Vt)), al_cons(vadd, Vt), [AId, BId], Vt),
                                    Nid = al_car(Ar_1),
                                    Nlr = xan_st_vlen(al_cdr(Ar_1), Nid),
                                    S3 = xan_st_add_eq_int(al_cdr(Nlr), xan_lin_sub(xan_lin_var(al_car(Nlr)), xan_lin_var(al_car(La)))),
                                    al_cons(true, al_vec([Nid, Vt, S3]))
                            end
                        )
                end
        end;
        false -> case (Op =:= 'f32-vec-scale') of
            true -> case (not (Nargs =:= 2)) of
                true -> al_cons(nil, "f32-vec-scale requires 2 args");
                false ->
                    AId_1 = al_nth(0, Ids),
                    KId = al_nth(1, Ids),
                    case (not ((al_nth(0, Ks) =:= f32vec) andalso (al_nth(1, Ks) =:= float))) of
                        true -> al_cons(nil, "f32-vec-scale type mismatch (expected f32-vec and f64)");
                        false ->
                            La_1 = xan_st_vlen(St, AId_1),
                            Ar_2 = xan_st_app(al_cdr(La_1), "f32scale", f32scale, [AId_1, KId], f32vec),
                            Nid_1 = al_car(Ar_2),
                            Nlr_1 = xan_st_vlen(al_cdr(Ar_2), Nid_1),
                            S3_1 = xan_st_add_eq_int(al_cdr(Nlr_1), xan_lin_sub(xan_lin_var(al_car(Nlr_1)), xan_lin_var(al_car(La_1)))),
                            al_cons(true, al_vec([Nid_1, f32vec, S3_1]))
                    end
            end;
            false -> case (Op =:= 'u8-vec-find') of
                true -> case (not (Nargs =:= 3)) of
                    true -> al_cons(nil, "u8-vec-find requires 3 args");
                    false ->
                        VId = al_nth(0, Ids),
                        BId_1 = al_nth(1, Ids),
                        SId = al_nth(2, Ids),
                        case (not ((al_nth(0, Ks) =:= u8vec) andalso (al_nth(1, Ks) =:= int) andalso (al_nth(2, Ks) =:= int))) of
                            true -> al_cons(nil, "u8-vec-find type mismatch");
                            false ->
                                Lr = xan_st_vlen(St, VId),
                                Lid = al_car(Lr),
                                S1 = al_cdr(Lr),
                                xan_let_ok(
                                    (r1(xan_vc_prove_range(S1, BId_1, 0, 255, "u8-vec-find byte")))(r2(xan_vc_prove_le(r1, xan_lin_var_c(SId, -1), "u8-vec-find start >= 0")), r3(xan_vc_prove_le(r2, xan_lin_diff(SId, Lid), "u8-vec-find start <= len"))),
                                    begin
                                        Ar_3 = xan_st_app(r3, "u8find", u8find, [VId, BId_1, SId], int),
                                        Rid = al_car(Ar_3),
                                        S4 = xan_st_add_le(al_cdr(Ar_3), xan_lin_add(xan_lin_var_c(Rid, -1), xan_lin_const(-1))),
                                        S5 = xan_st_add_le(S4, xan_lin_lt(Rid, Lid)),
                                        al_cons(true, al_vec([Rid, int, S5]))
                                    end
                                )
                        end
                end;
                false -> case ((Op =:= 'i64-vec-sum') orelse (Op =:= 'i32-vec-sum') orelse (Op =:= 'u8-vec-sum')) of
                    true -> Want = case Op of
                        'i64-vec-sum' -> i64vec;
                        'i32-vec-sum' -> i32vec;
                        _ -> u8vec
                    end,
                    case (not ((Nargs =:= 1) andalso (al_nth(0, Ks) =:= Want))) of
                        true -> al_cons(nil, (al_str(Op) ++ " requires 1 arg of type " ++ al_str(Want)));
                        false ->
                            Vid = al_nth(0, Ids),
                            Lr_1 = xan_st_vlen(St, Vid),
                            Lid_1 = al_car(Lr_1),
                            Ar_4 = xan_st_app(al_cdr(Lr_1), ("vsum:" ++ al_str(Want)), al_cons(vsum, Want), [Vid], int),
                            Rid_1 = al_car(Ar_4),
                            S0 = al_cdr(Ar_4),
                            S1_1 = case (Op =:= 'u8-vec-sum') of
                                true -> xan_st_add_le(
                                    xan_st_add_le(S0, xan_lin_var_c(Rid_1, -1)),
                                    xan_lin_sub(xan_lin_var(Rid_1), xan_lin_var_c(Lid_1, 255))
                                );
                                false -> case (Op =:= 'i32-vec-sum') of
                                    true -> xan_st_add_le(
                                        xan_st_add_le(S0, xan_lin_add(xan_lin_var_c(Lid_1, xan_i32_min()), xan_lin_var_c(Rid_1, -1))),
                                        xan_lin_sub(xan_lin_var(Rid_1), xan_lin_var_c(Lid_1, xan_i32_max()))
                                    );
                                    false -> xan_st_add_le(
                                        xan_st_add_le(S0, xan_lin_add(xan_lin_var_c(Lid_1, xan_i64_raw_min()), xan_lin_var_c(Rid_1, -1))),
                                        xan_lin_sub(xan_lin_var(Rid_1), xan_lin_var_c(Lid_1, xan_i64_raw_max()))
                                    )
                                end
                            end,
                            al_cons(true, al_vec([Rid_1, int, S1_1]))
                    end;
                    false -> xan_err_cat("Unsupported vector op: ", al_str(Op))
                end
            end
        end
    end.

%% Route one vector-op branch to its group evaluator, returning (cons t branch) or a (cons nil msg) rejection.
xan_vc_vec_op_br(Op, Ids, Ks, St, Nargs) ->
    case ((Op =:= 'i64-vec-len') orelse
        (Op =:= 'i32-vec-len') orelse
        (Op =:= 'u8-vec-len') orelse
        (Op =:= 'f32-vec-len') orelse
        (Op =:= 'vec-len') orelse
        (Op =:= len) orelse
        (Op =:= length)) of
        true -> xan_vc_vec_op_len_br(Op, Ids, Ks, St, Nargs);
        false -> case (Op =:= 'vec-ref') of
            true -> xan_vc_vec_op_ref_br(Op, Ids, Ks, St, Nargs);
            false -> case ((Op =:= 'i64-vec-make') orelse
                (Op =:= 'i32-vec-make') orelse
                (Op =:= 'u8-vec-make') orelse
                (Op =:= 'f32-vec-make') orelse
                (Op =:= 'i64-vec-ref') orelse
                (Op =:= 'i32-vec-ref') orelse
                (Op =:= 'u8-vec-ref') orelse
                (Op =:= 'f32-vec-ref') orelse
                (Op =:= 'i64-vec-set') orelse
                (Op =:= 'i32-vec-set') orelse
                (Op =:= 'u8-vec-set') orelse
                (Op =:= 'f32-vec-set')) of
                true -> xan_vc_vec_op_typed_br(Op, Ids, Ks, St, Nargs);
                false -> xan_vc_vec_op_arith_br(Op, Ids, Ks, St, Nargs)
            end
        end
    end.

%% Symbolically evaluate typed vector ops, tuple vec-len/vec-ref, and len/length, discharging bounds, cap, and domain VCs.
xan_vc_eval_vec_op(Op, Brs, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            Ids = al_at(B, 0),
            xan_let_ok(
                (br(xan_vc_vec_op_br(Op, Ids, al_at(B, 1), al_at(B, 2), xan_proper_list_len(Ids))))(),
                xan_vc_eval_vec_op(Op, al_cdr(Brs), al_cons(br, Acc))
            )
    end.

%% Shared result of the *-get-or / list-head-or lookups: prove an int default fix61 where the element kind ek may
%% hold an int, then return the lookup branch, whose value is unvalidated (stored values are never checked against T).
% local
xan_vc_get_or_br(Op, AppOp, Ids, DfltId, Dk, Ek, St) ->
    xan_let_ok(
        (s1(
            case ((Dk =:= int) andalso ((Ek =:= int) orelse al_truthy(xan_kind_opt_or_union_has_int_p(Ek)))) of
                true -> xan_vc_prove_range(St, DfltId, xan_fx_min(), xan_fx_max(), (al_str(Op) ++ " default fix61"));
                false -> al_cons(true, St)
            end
        ))(),
        begin
            Ar = xan_st_app(s1, al_str(AppOp), AppOp, Ids, Ek),
            al_cons(true, al_vec([al_car(Ar), xan_utd_kind(Ek), al_cdr(Ar)]))
        end
    ).

%% Symbolically evaluate safe stdlib helpers (map-get-or, get-or, vec-get-or, pvec-get-or, list-head-or, try-parse-lisp),
%% checking argument types and fix61 defaults; element results are opaque terms of unvalidated (utd) kind.
xan_vc_eval_safe_stdlib(Op, Brs, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            B = al_car(Brs),
            Ids = al_at(B, 0),
            Ks = al_at(B, 1),
            St = al_at(B, 2),
            Nargs = xan_proper_list_len(Ids),
            case ((Op =:= 'map-get-or') orelse (Op =:= 'get-or')) of
                true -> case (not (Nargs =:= 3)) of
                    true -> xan_err_cat(al_str(Op), " requires 3 args");
                    false ->
                        Mk = al_nth(0, Ks),
                        Kk = al_nth(1, Ks),
                        Dk = al_nth(2, Ks),
                        case (not ((is_list(Mk) andalso Mk =/= []) andalso (al_car(Mk) =:= map) andalso al_pairp(al_cdr(Mk)))) of
                            true -> xan_err_cat(al_str(Op), " requires parameterized (map K V) container");
                            false -> case (not (al_truthy(xan_kind_compat_p(Kk, al_car(al_cdr(Mk)))) andalso
                                al_truthy(xan_kind_compat_p(Dk, al_cdr(al_cdr(Mk)))))) of
                                true -> xan_err_cat(al_str(Op), " key/default type mismatch");
                                false -> xan_let_ok(
                                    (br(xan_vc_get_or_br(Op, 'map-get-or', Ids, al_nth(2, Ids), Dk, al_cdr(al_cdr(Mk)), St)))(),
                                    xan_vc_eval_safe_stdlib(Op, al_cdr(Brs), al_cons(br, Acc))
                                )
                            end
                        end
                end;
                false -> case ((Op =:= 'vec-get-or') orelse (Op =:= 'pvec-get-or')) of
                    true -> case (not (Nargs =:= 3)) of
                        true -> xan_err_cat(al_str(Op), " requires 3 args");
                        false ->
                            Tag = case (Op =:= 'vec-get-or') of
                                true -> vec;
                                false -> pvec
                            end,
                            Vk = al_nth(0, Ks),
                            Ik = al_nth(1, Ks),
                            Dk_1 = al_nth(2, Ks),
                            case (not ((is_list(Vk) andalso Vk =/= []) andalso (al_car(Vk) =:= Tag) andalso (Ik =:= int))) of
                                true -> al_cons(nil, (al_str(Op) ++ " requires parameterized (" ++ al_str(Tag) ++ " T) and i64 index"));
                                false -> case (not al_truthy(xan_kind_compat_p(Dk_1, al_cdr(Vk)))) of
                                    true -> xan_err_cat(al_str(Op), " default type mismatch");
                                    false -> xan_let_ok(
                                        (br(xan_vc_get_or_br(Op, Op, Ids, al_nth(2, Ids), Dk_1, al_cdr(Vk), St)))(),
                                        xan_vc_eval_safe_stdlib(Op, al_cdr(Brs), al_cons(br, Acc))
                                    )
                                end
                            end
                    end;
                    false -> case (Op =:= 'list-head-or') of
                        true -> case (not (Nargs =:= 2)) of
                            true -> al_cons(nil, "list-head-or requires 2 args");
                            false ->
                                Lk = al_nth(0, Ks),
                                Dk_2 = al_nth(1, Ks),
                                case (Lk =:= 'empty-list') of
                                    true -> xan_vc_eval_safe_stdlib(Op, al_cdr(Brs), al_cons(al_vec([al_nth(1, Ids), Dk_2, St]), Acc));
                                    false -> case ((is_list(Lk) andalso Lk =/= []) andalso (al_car(Lk) =:= list)) of
                                        true -> Ek = al_cdr(Lk),
                                        case (not al_truthy(xan_kind_compat_p(Dk_2, Ek))) of
                                            true -> al_cons(nil, "list-head-or default type mismatch");
                                            false ->
                                                xan_let_ok(
                                                    (br(xan_vc_get_or_br(Op, Op, Ids, al_nth(1, Ids), Dk_2, Ek, St)))(),
                                                    xan_vc_eval_safe_stdlib(Op, al_cdr(Brs), al_cons(br, Acc))
                                                )
                                        end;
                                        false -> al_cons(nil, "list-head-or requires parameterized (list T) container")
                                    end
                                end
                        end;
                        false -> case (Op =:= 'try-parse-lisp') of
                            true -> case (not ((Nargs =:= 1) andalso (al_nth(0, Ks) =:= str))) of
                                true -> al_cons(nil, "try-parse-lisp requires 1 str argument");
                                false ->
                                    Ar = xan_st_app(St, "try-parse-lisp", 'try-parse-lisp', Ids, vec),
                                    Rid = al_car(Ar),
                                    xan_vc_eval_safe_stdlib(Op, al_cdr(Brs), al_cons(al_vec([Rid, vec, al_cdr(Ar)]), Acc))
                            end;
                            false -> xan_err_cat("Unsupported safe stdlib op: ", al_str(Op))
                        end
                    end
                end
            end
    end.

%% Extract (ctor-name . field-ids) if a term ID directly denotes an ADT constructor application.
xan_vc_ctor_info_of(Tid, Terms) ->
    case (not maps:is_key(Tid, Terms)) of
        true -> nil;
        false ->
            D = maps:get(Tid, Terms, nil),
            case ((al_at(D, 0) =:= app) andalso al_pairp(al_at(D, 1)) andalso (al_car(al_at(D, 1)) =:= ctor)) of
                true -> al_cons(al_cdr(al_at(D, 1)), al_at(D, 2));
                false -> nil
            end
    end.

%% Search path term-equality hypotheses to find a known ADT constructor bound to a scrutinee term.
xan_vc_find_bound_ctor_loop(Sv, Teqs, Terms) ->
    case (Teqs =:= nil orelse Teqs =:= []) of
        true -> nil;
        false ->
            P = al_car(Teqs),
            Other = case (al_car(P) =:= Sv) of
                true -> al_cdr(P);
                false -> case (al_cdr(P) =:= Sv) of
                    true -> al_car(P);
                    false -> nil
                end
            end,
            case (Other =:= nil orelse Other =:= []) of
                true -> xan_vc_find_bound_ctor_loop(Sv, al_cdr(Teqs), Terms);
                false ->
                    Ci = xan_vc_ctor_info_of(Other, Terms),
                    case (not (Ci =:= nil orelse Ci =:= [])) of
                        true -> Ci;
                        false -> xan_vc_find_bound_ctor_loop(Sv, al_cdr(Teqs), Terms)
                    end
            end
    end.

%% Return the known ADT constructor and field IDs for a scrutinee term from its descriptor or path equalities.
xan_vc_find_bound_ctor(Sv, St) ->
    C0 = xan_vc_ctor_info_of(Sv, al_at(St, 1)),
    case (not (C0 =:= nil orelse C0 =:= [])) of
        true -> C0;
        false -> xan_vc_find_bound_ctor_loop(Sv, al_at(St, 4), al_at(St, 1))
    end.

%% Is a match pattern catch-all-like (_, else, t, a binding variable, or an (or ...) with such an alternative)?
xan_pat_wild_like_p(Pat, Vmap) ->
    case ((Pat =:= '_') orelse (Pat =:= 'else') orelse (Pat =:= true)) of
        true -> true;
        false -> case (Pat =:= '__xt18a_end') of
            true -> nil;
            false -> case (is_atom(Pat) andalso (not (Pat =:= nil orelse Pat =:= []))) of
                true -> (not (maps:is_key(Pat, Vmap) andalso al_null(al_at(maps:get(Pat, Vmap, nil), 2))));
                false -> case ((is_list(Pat) andalso Pat =/= []) andalso (al_car(Pat) =:= 'or')) of
                    true -> xan_pats_any_wild_like_p(al_cdr(Pat), Vmap);
                    false -> nil
                end
            end
        end
    end.

%% Does any pattern in a list look like a catch-all (see xan-pat-wild-like-p)?
xan_pats_any_wild_like_p(Ps, Vmap) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case al_truthy(xan_pat_wild_like_p(al_car(Ps), Vmap)) of
            true -> true;
            false -> xan_pats_any_wild_like_p(al_cdr(Ps), Vmap)
        end
    end.

%% Match an arm against scrutinee (sv, sk0) -> (cons t (vec matched-env-sts fallthrough-sts)) | (cons nil err); a utd
%% scrutinee matches on its stripped kind, binders stay utd, and catch-all or t/nil arms on it fail closed.
%% `trust-inv` tracks whether the scrutinee comes from a validated ADT value so variant field invariants may be assumed.
xan_vc_match_pat(Pat, Sv, Sk0, Env, St, Genv, FromOr, IsTop, TrustInv) ->
    U = xan_utd_p(Sk0),
    Sk = xan_strip_utd(Sk0),
    case al_truthy(xan_t18a_pat_p(Pat)) of
        true -> xan_t18a_vc_match_pat(Pat, Sv, Sk0, Env, St, Genv, TrustInv);
        false -> case (al_truthy(U) andalso
            al_truthy(IsTop) andalso
            (is_list(Sk) andalso Sk =/= []) andalso
            ((al_car(Sk) =:= data) orelse (al_car(Sk) =:= struct)) andalso
            al_truthy(xan_pat_wild_like_p(Pat, xan_ge_vmap(Genv)))) of
            true -> al_cons(nil, ("Catch-all match arm on an unvalidated ADT/struct value (payload, element or generic field) is unmodeled; match every constructor explicitly: " ++ al_str(Sk)));
            false -> case (al_truthy(U) andalso ((Pat =:= true) orelse (Pat =:= nil orelse Pat =:= []))) of
                true -> al_cons(nil, ("Pattern t/nil on an unvalidated value is unmodeled: " ++ al_str(Sk)));
                false -> case (al_truthy(U) andalso (is_number(Pat) orelse is_list(Pat))) of
                    true -> al_cons(nil, ("Literal pattern on an unvalidated value (payload, element or generic field) is unmodeled: " ++ al_str(Sk)));
                    false -> case (Pat =:= '_') of
                        true -> al_cons(true, al_vec([[al_cons(Env, St)], nil]));
                        false -> case al_truthy(xan_name_sym_p(Pat)) of
                            true -> Vmap = xan_ge_vmap(Genv),
                            case (maps:is_key(Pat, Vmap) andalso al_null(al_at(maps:get(Pat, Vmap, nil), 2))) of
                                true ->
                                    case (not ((is_list(Sk) andalso Sk =/= []) andalso
                                        (al_car(Sk) =:= data) andalso
                                        (al_car(al_cdr(Sk)) =:= al_at(maps:get(Pat, Vmap, nil), 0)))) of
                                        true -> al_cons(nil, ("ADT pattern '" ++ al_str(Pat) ++ "' does not match scrutinee type " ++ al_str(Sk)));
                                        false ->
                                            Bc = xan_vc_find_bound_ctor(Sv, St),
                                            case (not (Bc =:= nil orelse Bc =:= [])) of
                                                true ->
                                                    case (al_car(Bc) =:= Pat) of
                                                        true -> al_cons(true, al_vec([[al_cons(Env, St)], nil]));
                                                        false -> al_cons(true, al_vec([nil, [St]]))
                                                    end;
                                                false ->
                                                    Cr = xan_st_app(St, ("ctor:" ++ al_str(Pat)), al_cons(ctor, Pat), nil, Sk),
                                                    Cid = al_car(Cr),
                                                    S1 = al_cdr(Cr),
                                                    MSt = xan_st_add_teq(S1, Sv, Cid),
                                                    FSt = xan_st_add_tne(S1, Sv, Cid),
                                                    xan_let_ok(
                                                        (mp(xan_vc_prune_states([MSt], nil)))(fp(xan_vc_prune_states([FSt], nil))),
                                                        al_cons(true, al_vec([xan_vc_tag_env(Env, mp, nil), fp]))
                                                    )
                                            end
                                    end;
                                false -> al_cons(true, al_vec([[al_cons(al_put(Env, Pat, al_cons(Sv, Sk0)), St)], nil]))
                            end;
                            false -> case (Pat =:= true) of
                                true -> case (Sk =:= bool) of
                                    true -> xan_let_ok(
                                        (mp(xan_vc_prune_states([xan_st_add_teq(St, Sv, xan_st_true_id())], nil)))(fp(xan_vc_prune_states([xan_st_add_tne(St, Sv, xan_st_true_id())], nil))),
                                        al_cons(true, al_vec([xan_vc_tag_env(Env, mp, nil), fp]))
                                    );
                                    false -> case (al_truthy(IsTop) andalso
                                        (not al_truthy(FromOr)) andalso
                                        (is_list(Sk) andalso Sk =/= []) andalso
                                        (al_car(Sk) =:= data)) of
                                        true -> al_cons(true, al_vec([[al_cons(Env, St)], nil]));
                                        false -> xan_err_cat("Pattern 't' is not a valid wildcard for type ", al_str(Sk))
                                    end
                                end;
                                false -> case (Pat =:= nil orelse Pat =:= []) of
                                    true -> case (Sk =:= bool) of
                                        true -> xan_let_ok(
                                            (mp(xan_vc_prune_states([xan_st_add_teq(St, Sv, xan_st_false_id())], nil)))(fp(xan_vc_prune_states([xan_st_add_tne(St, Sv, xan_st_false_id())], nil))),
                                            al_cons(true, al_vec([xan_vc_tag_env(Env, mp, nil), fp]))
                                        );
                                        false -> case al_truthy(xan_list_kind_p(Sk)) of
                                            true -> Lr = xan_st_vlen(St, Sv),
                                            Lid = al_car(Lr),
                                            S1_1 = al_cdr(Lr),
                                            xan_let_ok(
                                                (mp(xan_vc_prune_states([xan_st_add_eq_int(S1_1, xan_lin_var(Lid))], nil)))(fp(
                                                    xan_vc_prune_states(
                                                        [xan_st_add_le(S1_1, xan_lin_add(xan_lin_var_c(Lid, -1), xan_lin_const(1)))],
                                                        nil
                                                    )
                                                )),
                                                al_cons(true, al_vec([xan_vc_tag_env(Env, mp, nil), fp]))
                                            );
                                            false -> xan_err_cat("Pattern 'nil' does not match type ", al_str(Sk))
                                        end
                                    end;
                                    false -> case is_number(Pat) of
                                        true -> case (not al_truthy(xan_int_k_p(Sk))) of
                                            true -> al_cons(nil, ("Integer pattern " ++ al_str(Pat) ++ " does not match type " ++ al_str(Sk)));
                                            false ->
                                                MSt_1 = xan_st_add_eq_int(St, xan_lin_add(xan_lin_var(Sv), xan_lin_const((0 - Pat)))),
                                                F1 = xan_st_add_le(St, xan_lin_add(xan_lin_var(Sv), xan_lin_const((1 + (0 - Pat))))),
                                                F2 = xan_st_add_le(St, xan_lin_add(xan_lin_var_c(Sv, -1), xan_lin_const((Pat + 1)))),
                                                xan_let_ok(
                                                    (mp(xan_vc_prune_states([MSt_1], nil)))(fp(xan_vc_prune_states([F1, F2], nil))),
                                                    al_cons(true, al_vec([xan_vc_tag_env(Env, mp, nil), fp]))
                                                )
                                        end;
                                        false -> case is_list(Pat) of
                                            true -> case (not (Sk =:= str)) of
                                                true -> xan_err_cat("String pattern does not match type ", al_str(Sk));
                                                false ->
                                                    Lr_1 = xan_st_lit(St, Pat, str),
                                                    Lid_1 = al_car(Lr_1),
                                                    S1_2 = al_cdr(Lr_1),
                                                    xan_let_ok(
                                                        (mp(xan_vc_prune_states([xan_st_add_teq(S1_2, Sv, Lid_1)], nil)))(fp(xan_vc_prune_states([xan_st_add_tne(S1_2, Sv, Lid_1)], nil))),
                                                        al_cons(true, al_vec([xan_vc_tag_env(Env, mp, nil), fp]))
                                                    )
                                            end;
                                            false -> case ((is_list(Pat) andalso Pat =/= []) andalso
                                                al_truthy(xan_proper_list_p(Pat)) andalso
                                                is_atom(al_car(Pat))) of
                                                true -> Hd = al_car(Pat),
                                                case (Hd =:= 'or') of
                                                    true -> xan_vc_match_or_alts(al_cdr(Pat), Sv, Sk0, Env, [St], Genv, TrustInv, nil);
                                                    false -> case maps:is_key(Hd, xan_ge_vmap(Genv)) of
                                                        true -> xan_vc_match_adt_ctor(Hd, al_cdr(Pat), Sv, Sk, Env, St, Genv, TrustInv);
                                                        false -> xan_err_cat("Unsupported match pattern: ", al_str(Hd))
                                                    end
                                                end;
                                                false -> al_cons(nil, "Unsupported match pattern")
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

%% Match an ADT constructor pattern `(hd pats...)` against scrutinee `(sv, sk)`, assuming declared and instantiated
%% field invariants on non-wildcard binders whenever `trust-inv` holds and `sv` was not passed unvalidated.
xan_vc_match_adt_ctor(Hd, Pats, Sv, Sk, Env, St, Genv, TrustInv) ->
    Vrec = maps:get(Hd, xan_ge_vmap(Genv), nil),
    Dname = al_at(Vrec, 0),
    Fspecs = al_at(Vrec, 2),
    case (not ((is_list(Sk) andalso Sk =/= []) andalso
        (al_car(Sk) =:= data) andalso
        (al_car(al_cdr(Sk)) =:= Dname))) of
        true -> al_cons(nil, ("ADT pattern '" ++ al_str(Hd) ++ "' does not match scrutinee type " ++ al_str(Sk)));
        false ->
            Drec = maps:get(Dname, xan_ge_dmap(Genv), nil),
            TpBind = xan_bind_tparams(al_at(Drec, 0), al_cdr(al_cdr(Sk)), #{}),
            FksR = xan_vc_field_kinds(Fspecs, xan_ge_smap(Genv), xan_ge_dmap(Genv), TpBind, nil),
            case al_null(al_car(FksR)) of
                true -> xan_err_cat("Could not resolve ADT field types for ", al_str(Hd));
                false ->
                    Fks = al_cdr(FksR),
                    Bc = xan_vc_find_bound_ctor(Sv, St),
                    EffTrust = case al_truthy(TrustInv) of
                        true ->
                            (not al_truthy(xan_t12_ev_utd_arg_p(Sv, St)));
                        false -> nil
                    end,
                    case (not (Bc =:= nil orelse Bc =:= [])) of
                        true ->
                            case (al_car(Bc) =:= Hd) of
                                true ->
                                    xan_let_ok(
                                        (msts(
                                            case al_truthy(EffTrust) of
                                                true -> xan_t12_match_field_invs(Pats, Fspecs, TpBind, al_cdr(Bc), Fks, [St], Genv);
                                                false -> [true | [St]]
                                            end
                                        ))(),
                                        xan_vc_match_subpats(Pats, al_cdr(Bc), Fks, xan_vc_tag_env(Env, msts, nil), nil, Genv, EffTrust)
                                    );
                                false -> al_cons(true, al_vec([nil, [St]]))
                            end;
                        false ->
                            Ar = xan_vc_alloc_adt_fields(Pats, Fks, St, nil),
                            Fids = al_car(Ar),
                            S1 = al_cdr(Ar),
                            Cr = xan_st_app(S1, ("ctor:" ++ al_str(Hd)), al_cons(ctor, Hd), Fids, Sk),
                            Cid = al_car(Cr),
                            S2 = al_cdr(Cr),
                            SrSv = xan_st_sizeof(S2, Sv),
                            S3 = xan_vc_add_adt_sizeof_eq(al_car(SrSv), Fids, Fks, al_cdr(SrSv)),
                            MSt = xan_st_add_teq(S3, Sv, Cid),
                            FSt = xan_st_add_tne(S2, Sv, Cid),
                            xan_let_ok(
                                (mp(xan_vc_prune_states([MSt], nil)))(fp(xan_vc_prune_states([FSt], nil)), msts(
                                    case al_truthy(EffTrust) of
                                        true -> xan_t12_match_field_invs(Pats, Fspecs, TpBind, Fids, Fks, mp, Genv);
                                        false -> al_cons(true, mp)
                                    end
                                )),
                                xan_vc_match_subpats(Pats, Fids, Fks, xan_vc_tag_env(Env, msts, nil), fp, Genv, EffTrust)
                            )
                    end
            end
    end.

%% Pair a symbolic environment with every state in a list.
xan_vc_tag_env(Env, Sts, Acc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> lists:reverse(Acc);
        false -> xan_vc_tag_env(Env, al_cdr(Sts), al_cons(al_cons(Env, al_car(Sts)), Acc))
    end.

%% Resolve formal struct/ADT field type specs into concrete semantic kinds under a type-parameter binding map.
xan_vc_field_kinds(Fspecs, Smap, Dmap, TpBind, Acc) ->
    case (Fspecs =:= nil orelse Fspecs =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            K = xan_type_kind(al_cdr(al_car(Fspecs)), Smap, Dmap, TpBind),
            case (K =:= nil orelse K =:= []) of
                true -> [nil];
                false -> xan_vc_field_kinds(al_cdr(Fspecs), Smap, Dmap, TpBind, al_cons(K, Acc))
            end
    end.

%% Allocate fresh symbolic variables for unpacked ADT constructor fields. No range is assumed: payloads are never
%% checked by `match` (a forged or generic payload may be a BigInt, float or any other value).
xan_vc_alloc_adt_fields(Pats, Fks, St, Acc) ->
    case (Fks =:= nil orelse Fks =:= []) of
        true -> al_cons(lists:reverse(Acc), St);
        false ->
            Fk = al_car(Fks),
            Ar = xan_st_alloc_fresh(St, al_vec([var, "__adt_f", xan_t12_term_kind_view(Fk)])),
            xan_vc_alloc_adt_fields(al_cdr(Pats), al_cdr(Fks), al_cdr(Ar), al_cons(al_car(Ar), Acc))
    end.

%% Constrain sizeof(ctor) = 1 + sum(sizeof(adt_field_i)) to enable structural termination proofs.
xan_vc_add_adt_sizeof_eq(SvSz, Fids, Fks, St) ->
    R = xan_vc_sum_adt_sizes(Fids, Fks, St, xan_lin_const(1)),
    xan_st_add_eq_int(al_cdr(R), xan_lin_sub(xan_lin_var(SvSz), al_car(R))).

%% Sum the structural sizeof terms of all ADT-typed fields of a constructor.
xan_vc_sum_adt_sizes(Fids, Fks, St, LinAcc) ->
    case (Fids =:= nil orelse Fids =:= []) of
        true -> al_cons(LinAcc, St);
        false ->
            K = al_car(Fks),
            case ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= data)) of
                true ->
                    Sr = xan_st_sizeof(St, al_car(Fids)),
                    xan_vc_sum_adt_sizes(
                        al_cdr(Fids),
                        al_cdr(Fks),
                        al_cdr(Sr),
                        xan_lin_add(LinAcc, xan_lin_var(al_car(Sr)))
                    );
                false -> xan_vc_sum_adt_sizes(al_cdr(Fids), al_cdr(Fks), St, LinAcc)
            end
    end.

%% Match constructor sub-patterns left-to-right against unpacked field IDs, collecting matched and fallthrough states.
xan_vc_match_subpats(Pats, Fids, Fks, Ests, Fsts, Genv, TrustInv) ->
    case ((Pats =:= nil orelse Pats =:= []) orelse (Ests =:= nil orelse Ests =:= [])) of
        true -> al_cons(true, al_vec([Ests, Fsts]));
        false ->
            xan_let_ok(
                (r(xan_vc_match_subpat_one(al_car(Pats), al_car(Fids), al_car(Fks), Ests, Genv, TrustInv, nil, Fsts)))(),
                xan_vc_match_subpats(
                    al_cdr(Pats),
                    al_cdr(Fids),
                    al_cdr(Fks),
                    al_at(r, 0),
                    al_at(r, 1),
                    Genv,
                    TrustInv
                )
            )
    end.

%% Match one constructor field pattern, expanding nested ADT fields into disjoint variants when refutable.
%% The field value is bound as unvalidated (utd): `match` never checks payload types.
xan_vc_match_subpat_one(Pat, Fid, Fk, Ests, Genv, TrustInv, Macc, Facc) ->
    case (Ests =:= nil orelse Ests =:= []) of
        true -> al_cons(true, al_vec([lists:reverse(Macc), Facc]));
        false ->
            Es = al_car(Ests),
            Env1 = al_car(Es),
            St1 = al_cdr(Es),
            ChildTrust = case al_truthy(TrustInv) of
                true ->
                    (not al_truthy(xan_t12_ev_utd_arg_p(Fid, St1)));
                false -> nil
            end,
            St1_1 = case al_truthy(ChildTrust) of
                true -> xan_st_add_ev_fact(St1, 'inv-ok', [Fid]);
                false -> St1
            end,
            NeedExp = ((is_list(Fk) andalso Fk =/= []) andalso
                (al_car(Fk) =:= data) andalso
                (not al_truthy(xan_pat_irrefutable_p(Pat, xan_ge_vmap(Genv))))),
            xan_let_ok(
                (er(
                    case al_truthy(NeedExp) of
                        true -> xan_vc_expand_adt_sts(Fid, Fk, [St1_1], Genv, nil);
                        false -> [true | [St1_1]]
                    end
                ))(sr(xan_vc_match_arm_sts(Pat, Fid, xan_utd_kind(Fk), Env1, er, Genv, nil, ChildTrust, nil, nil))),
                xan_vc_match_subpat_one(
                    Pat,
                    Fid,
                    Fk,
                    al_cdr(Ests),
                    Genv,
                    TrustInv,
                    xan_rev_append(al_at(sr, 0), Macc),
                    xan_rev_append(al_at(sr, 1), Facc)
                )
            )
    end.

%% Evaluate (or ...) pattern alternatives sequentially, threading unmatched states to subsequent alternatives.
xan_vc_match_or_alts(Alts, Sv, Sk, Env, RemSts, Genv, TrustInv, Macc) ->
    case ((Alts =:= nil orelse Alts =:= []) orelse (RemSts =:= nil orelse RemSts =:= [])) of
        true -> al_cons(true, al_vec([lists:reverse(Macc), RemSts]));
        false ->
            xan_let_ok(
                (r(xan_vc_match_or_step(al_car(Alts), Sv, Sk, Env, RemSts, Genv, TrustInv, nil, nil)))(),
                xan_vc_match_or_alts(
                    al_cdr(Alts),
                    Sv,
                    Sk,
                    Env,
                    al_at(r, 1),
                    Genv,
                    TrustInv,
                    xan_rev_append(al_at(r, 0), Macc)
                )
            )
    end.

%% Match one (or ...) alternative pattern across all remaining unmatched states.
xan_vc_match_or_step(Pat, Sv, Sk, Env, Sts, Genv, TrustInv, Macc, Facc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> al_cons(true, al_vec([lists:reverse(Macc), lists:reverse(Facc)]));
        false ->
            xan_let_ok(
                (r(xan_vc_match_pat(Pat, Sv, Sk, Env, al_car(Sts), Genv, true, nil, TrustInv)))(),
                xan_vc_match_or_step(
                    Pat,
                    Sv,
                    Sk,
                    Env,
                    al_cdr(Sts),
                    Genv,
                    TrustInv,
                    xan_rev_append(al_at(r, 0), Macc),
                    xan_rev_append(al_at(r, 1), Facc)
                )
            )
    end.

%% Expand a data-typed value sv into disjoint variant states so nested ADT matches close cleanly!
xan_vc_expand_adt_variants(Vlist, Sv, Sk, TpBind, St, Genv, Acc) ->
    case (Vlist =:= nil orelse Vlist =:= []) of
        true -> xan_vc_prune_states(lists:reverse(Acc), nil);
        false ->
            V = al_car(Vlist),
            Vn = al_car(V),
            Fspecs = al_cdr(V),
            Fkr = xan_vc_field_kinds(Fspecs, xan_ge_smap(Genv), xan_ge_dmap(Genv), TpBind, nil),
            case al_null(al_car(Fkr)) of
                true -> xan_err_cat("Could not resolve ADT variant field types for ", al_str(Vn));
                false ->
                    Fks = al_cdr(Fkr),
                    Ar = xan_vc_alloc_adt_fields(Fspecs, Fks, St, nil),
                    Fids = al_car(Ar),
                    S1 = al_cdr(Ar),
                    Cr = xan_st_app(S1, ("ctor:" ++ al_str(Vn)), al_cons(ctor, Vn), Fids, Sk),
                    Cid = al_car(Cr),
                    S2 = al_cdr(Cr),
                    SrSv = xan_st_sizeof(S2, Sv),
                    S3 = xan_vc_add_adt_sizeof_eq(al_car(SrSv), Fids, Fks, al_cdr(SrSv)),
                    S4 = xan_st_add_teq(S3, Sv, Cid),
                    xan_vc_expand_adt_variants(al_cdr(Vlist), Sv, Sk, TpBind, St, Genv, al_cons(S4, Acc))
            end
    end.

%% Expand every unexpanded ADT scrutinee state into disjoint variant cases before matching.
xan_vc_expand_adt_sts(Sv, Sk, Sts, Genv, Acc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            St = al_car(Sts),
            case ((is_list(Sk) andalso Sk =/= []) andalso
                (al_car(Sk) =:= data) andalso
                maps:is_key(al_car(al_cdr(Sk)), xan_ge_dmap(Genv)) andalso
                al_null(xan_vc_find_bound_ctor(Sv, St))) of
                true ->
                    Drec = maps:get(al_car(al_cdr(Sk)), xan_ge_dmap(Genv), nil),
                    TpBind = xan_bind_tparams(al_at(Drec, 0), al_cdr(al_cdr(Sk)), #{}),
                    xan_let_ok(
                        (er(xan_vc_expand_adt_variants(al_at(Drec, 1), Sv, Sk, TpBind, St, Genv, nil)))(),
                        xan_vc_expand_adt_sts(Sv, Sk, al_cdr(Sts), Genv, xan_rev_append(er, Acc))
                    );
                false -> xan_vc_expand_adt_sts(Sv, Sk, al_cdr(Sts), Genv, al_cons(St, Acc))
            end
    end.

%% Check if pattern `p` is a refutable ADT/struct constructor pattern (directly or inside `(or ...)`).
xan_pat_is_ctor_refut_p(P, Vmap, Smap) ->
    case (is_atom(P) andalso
        (not (P =:= nil orelse P =:= [])) andalso
        maps:is_key(P, Vmap) andalso
        al_null(al_at(maps:get(P, Vmap, nil), 2))) of
        true -> true;
        false -> case ((is_list(P) andalso P =/= []) andalso (al_car(P) =:= 'or')) of
            true -> xan_pats_any_ctor_refut_p(al_cdr(P), Vmap, Smap);
            false -> case ((is_list(P) andalso P =/= []) andalso
                is_atom(al_car(P)) andalso
                (maps:is_key(al_car(P), Vmap) orelse maps:is_key(al_car(P), Smap))) of
                true -> true;
                false -> nil
            end
        end
    end.

%% True iff any pattern in `ps` is a refutable ADT/struct constructor pattern.
xan_pats_any_ctor_refut_p(Ps, Vmap, Smap) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case al_truthy(xan_pat_is_ctor_refut_p(al_car(Ps), Vmap, Smap)) of
            true -> true;
            false -> xan_pats_any_ctor_refut_p(al_cdr(Ps), Vmap, Smap)
        end
    end.

%% Pre-scan nested constructor sub-patterns inside `pat`, threading `marks` left-to-right across `(or ...)` alternatives.
xan_prescan_nested_pat(Pat, Vmap, Smap, Marks) ->
    case ((is_list(Pat) andalso Pat =/= []) andalso
        is_atom(al_car(Pat)) andalso
        (maps:is_key(al_car(Pat), Vmap) orelse maps:is_key(al_car(Pat), Smap))) of
        true -> xan_prescan_ctor_args(al_str(al_car(Pat)), al_cdr(Pat), 0, Vmap, Smap, Marks);
        false -> al_cons(true, Marks)
    end.

%% Pre-scan one constructor argument at key `k = "ctor:idx"`, walking nested `(or ...)` alternatives sequentially.
xan_prescan_ctor_arg(K, A, Vmap, Smap, Marks) ->
    case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= 'or')) of
        true -> xan_prescan_arg_or(K, al_cdr(A), Vmap, Smap, Marks);
        false -> case (maps:is_key(K, Marks) andalso al_truthy(xan_pat_wild_like_p(A, Vmap))) of
            true -> al_cons(nil, "Nested catch-all sub-pattern on an unvalidated ADT/struct payload is unmodeled; match every constructor explicitly");
            false -> xan_let_ok(
                (m1(xan_prescan_nested_pat(A, Vmap, Smap, Marks)))(),
                al_cons(true, case al_truthy(xan_pat_is_ctor_refut_p(A, Vmap, Smap)) of
                    true -> al_put(m1, K, true);
                    false -> m1
                end)
            )
        end
    end.

%% Walk alternatives of a nested `(or ...)` inside a constructor argument, updating `marks` after each alternative.
xan_prescan_arg_or(K, Alts, Vmap, Smap, Marks) ->
    case (not (is_list(Alts) andalso Alts =/= [])) of
        true -> al_cons(true, Marks);
        false ->
            xan_let_ok(
                (m1(xan_prescan_ctor_arg(K, al_car(Alts), Vmap, Smap, Marks)))(),
                xan_prescan_arg_or(K, al_cdr(Alts), Vmap, Smap, m1)
            )
    end.

%% Walk constructor sub-patterns `args` from left to right, rejecting marked catch-alls and updating `marks`.
xan_prescan_ctor_args(Cname, Args, Idx, Vmap, Smap, Marks) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> al_cons(true, Marks);
        false ->
            K = (Cname ++ (":" ++ al_str(Idx))),
            xan_let_ok(
                (m1(xan_prescan_ctor_arg(K, al_car(Args), Vmap, Smap, Marks)))(),
                xan_prescan_ctor_args(Cname, al_cdr(Args), al_wrap((Idx + 1)), Vmap, Smap, m1)
            )
    end.

%% Pre-scan one top-level clause pattern, threading `marks` sequentially across top-level `(or ...)` alternatives.
xan_prescan_top_pat(Pat, Sk, UtdAdtP, Vmap, Smap, Marks) ->
    case ((is_list(Pat) andalso Pat =/= []) andalso (al_car(Pat) =:= 'or')) of
        true -> xan_prescan_top_or(al_cdr(Pat), Sk, UtdAdtP, Vmap, Smap, Marks);
        false -> case (al_truthy(UtdAdtP) andalso al_truthy(xan_pat_wild_like_p(Pat, Vmap))) of
            true -> al_cons(nil, ("Catch-all match arm on an unvalidated ADT/struct value (payload, element or generic field) is unmodeled; match every constructor explicitly: " ++ al_str(Sk)));
            false -> case ((al_len(Marks) > 0) andalso al_truthy(xan_pat_wild_like_p(Pat, Vmap))) of
                true -> al_cons(nil, "Catch-all match arm after a nested ADT/struct payload pattern is unmodeled (forged payload fallthrough); match every constructor explicitly");
                false -> xan_prescan_nested_pat(Pat, Vmap, Smap, Marks)
            end
        end
    end.

%% Walk top-level `(or ...)` alternatives sequentially so later catch-alls after refutable patterns fail closed.
xan_prescan_top_or(Alts, Sk, UtdAdtP, Vmap, Smap, Marks) ->
    case (not (is_list(Alts) andalso Alts =/= [])) of
        true -> al_cons(true, Marks);
        false ->
            xan_let_ok(
                (m1(xan_prescan_top_pat(al_car(Alts), Sk, UtdAdtP, Vmap, Smap, Marks)))(),
                xan_prescan_top_or(al_cdr(Alts), Sk, UtdAdtP, Vmap, Smap, m1)
            )
    end.

%% Pre-scan ALL clauses of a match before state-reduction short-circuiting so V-05 rejects:
%% (1) any catch-all arm on an unvalidated ADT/struct scrutinee (even trailing after exhaustive constructors), and
%% (2) any catch-all arm (outer, nested, or later inside an `(or ...)`) following a refutable nested ADT/struct pattern.
xan_vc_prescan_match_utd(Cls, Sk, UtdAdtP, Vmap, Smap, Marks) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> [true];
        false ->
            Sr = xan_split_match_clause(al_car(Cls)),
            case al_null(al_at(Sr, 0)) of
                true -> al_cons(nil, "Malformed match clause");
                false ->
                    xan_let_ok(
                        (marks2(xan_prescan_top_pat(al_at(Sr, 1), Sk, UtdAdtP, Vmap, Smap, Marks)))(),
                        xan_vc_prescan_match_utd(al_cdr(Cls), Sk, UtdAdtP, Vmap, Smap, marks2)
                    )
            end
    end.

%% Match arm dispatcher across all clauses (pre-scans all arms for V-05 soundness, then expands ADT scrutinee!)
xan_vc_eval_match_clauses(Cls, Sv, Sk, Env, Sts, CovAdts, Genv, ExpK, AccBrs) ->
    Bk = xan_strip_utd(Sk),
    UtdAdtP = case al_truthy(xan_utd_p(Sk)) of
        true ->
            ((is_list(Bk) andalso Bk =/= []) andalso ((al_car(Bk) =:= data) orelse (al_car(Bk) =:= struct)));
        false -> nil
    end,
    IsAdt = ((is_list(Bk) andalso Bk =/= []) andalso (al_car(Bk) =:= data)),
    xan_let_ok(
        (a__chk(xan_vc_prescan_match_utd(Cls, Bk, UtdAdtP, xan_ge_vmap(Genv), xan_ge_smap(Genv), #{})))(ests(
            case (al_truthy(IsAdt) andalso
                (not (al_truthy(xan_ev_ctor_term_p(Sv, al_car(Sts))) andalso
                    al_truthy(xan_ev_pats_flat_p(Cls, xan_ge_vmap(Genv)))))) of
                true -> xan_st_event_list(Sts, xan_ev_match_kind(Cls, xan_ge_vmap(Genv), al_car(Sts)), [Sv], nil);
                false -> al_cons(true, Sts)
            end
        )),
        xan_let_ok(
            (er(
                case al_truthy(IsAdt) of
                    true -> xan_vc_expand_adt_sts(Sv, Bk, ests, Genv, nil);
                    false -> al_cons(true, ests)
                end
            ))(),
            xan_vc_eval_match_clauses_loop(Cls, Sv, Sk, Env, er, CovAdts, Genv, ExpK, AccBrs)
        )
    ).

%% Record or justify one trap event on every state of a list.
xan_st_event_list(Sts, Kind, Tids, Acc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xan_let_ok(
                (s1(xan_st_event(al_car(Sts), Kind, Tids)))(),
                xan_st_event_list(al_cdr(Sts), Kind, Tids, al_cons(s1, Acc))
            )
    end.

%% Canonical arity-check shape of a match pattern: binders become `_` (they never trap), constructor heads and
%% literals stay, so matches differing only in binder names share one trap-event kind.
xan_ev_pat_shape(Pat, Vmap) ->
    case al_truthy(xan_name_sym_p(Pat)) of
        true -> case (maps:is_key(Pat, Vmap) andalso al_null(al_at(maps:get(Pat, Vmap, nil), 2))) of
            true -> Pat;
            false -> '_'
        end;
        false -> case ((is_list(Pat) andalso Pat =/= []) andalso
            al_truthy(xan_proper_list_p(Pat)) andalso
            (not (al_car(Pat) =:= quote))) of
            true -> al_cons(al_car(Pat), xan_list_map(fun(P) -> xan_ev_pat_shape(P, Vmap) end, al_cdr(Pat)));
            false -> Pat
        end
    end.

%% Is term sv an ADT constructor application built on this path (a freshly constructed, well-formed value)?
xan_ev_ctor_term_p(Sv, St) ->
    D = maps:get(Sv, al_at(St, 1), nil),
    ((not (D =:= nil orelse D =:= [])) andalso
        (al_at(D, 0) =:= app) andalso
        al_pairp(al_at(D, 1)) andalso
        (al_car(al_at(D, 1)) =:= ctor)).

%% Is a canonical pattern shape flat: a top-level constructor (or `_`) whose arguments are only `_` or literals, so
%% matching it checks just the scrutinee's own tag/arity and never inspects a payload?
xan_ev_pat_flat_p(Sh, Top) ->
    case (Sh =:= '_') of
        true -> true;
        false -> case ((Sh =:= nil orelse Sh =:= []) orelse (Sh =:= true) orelse is_number(Sh) orelse is_list(Sh)) of
            true -> true;
            false -> case is_atom(Sh) of
                true -> Top;
                false -> case (al_truthy(Top) andalso (is_list(Sh) andalso Sh =/= []) andalso (al_car(Sh) =:= 'or')) of
                    true -> xan_list_all_p(fun(X) -> xan_ev_pat_flat_p(X, true) end, al_cdr(Sh));
                    false -> case (al_truthy(Top) andalso
                        (is_list(Sh) andalso Sh =/= []) andalso
                        is_atom(al_car(Sh)) andalso
                        (not (al_car(Sh) =:= quote))) of
                        true -> xan_list_all_p(fun(X_1) -> xan_ev_pat_flat_p(X_1, nil) end, al_cdr(Sh));
                        false -> nil
                    end
                end
            end
        end
    end.

%% Are all clause patterns flat (see xan-ev-pat-flat-p)?
xan_ev_pats_flat_p(Cls, Vmap) ->
    xan_list_all_p(
        fun(Cl) -> xan_ev_pat_flat_p(xan_ev_pat_shape(al_at(xan_split_match_clause(Cl), 1), Vmap), true) end,
        Cls
    ).

%% Trap-event kind of an ADT match: the clause pattern shapes; a `:when` guard decides which later arm runs its checks,
%% so a guarded match gets a site-unique kind that no other evaluation can justify (fail closed).
xan_ev_match_kind(Cls, Vmap, St) ->
    case al_truthy(xan_list_any_p(fun(Cl) -> al_at(xan_split_match_clause(Cl), 2) end, Cls)) of
        true -> al_cons('match-guarded', al_at(St, 0));
        false -> al_cons(match, format_sexp(xan_list_map(fun(Cl_1) -> xan_ev_pat_shape(al_at(xan_split_match_clause(Cl_1), 1), Vmap) end, Cls)))
    end.

%% Retype a matched-ADT branch returning a known constructor `vn` from `(data D s1..sn)` to `exp-k = (data D t1..tn)`
%% when `vn`'s instantiated field kinds are identical under both parameter lists (e.g. `(Err e)` / `(None)` short-circuit).
xan_vc_retype_ctor_brs(Brs, ExpK, Genv, Acc) ->
    case (Brs =:= nil orelse Brs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Brs),
            Rid = al_at(B, 0),
            Rk = al_at(B, 1),
            St = al_at(B, 2),
            Bk = xan_strip_utd(Rk),
            Ek = xan_strip_utd(ExpK),
            B2 = case ((is_list(Bk) andalso Bk =/= []) andalso
                (al_car(Bk) =:= data) andalso
                (is_list(Ek) andalso Ek =/= []) andalso
                (al_car(Ek) =:= data) andalso
                (al_car(al_cdr(Bk)) =:= al_car(al_cdr(Ek))) andalso
                (not (Bk =:= Ek))) of
                true ->
                    Ci = xan_vc_find_bound_ctor(Rid, St),
                    case (Ci =:= nil orelse Ci =:= []) of
                        true -> B;
                        false ->
                            Vn = al_car(Ci),
                            Drec = maps:get(al_car(al_cdr(Bk)), xan_ge_dmap(Genv), nil),
                            Vrec = case (Drec =:= nil orelse Drec =:= []) of
                                true -> nil;
                                false -> assoc(Vn, al_at(Drec, 1))
                            end,
                            case (Vrec =:= nil orelse Vrec =:= []) of
                                true -> B;
                                false ->
                                    Fspecs = al_cdr(Vrec),
                                    TpB = xan_bind_tparams(al_at(Drec, 0), al_cdr(al_cdr(Bk)), #{}),
                                    TpE = xan_bind_tparams(al_at(Drec, 0), al_cdr(al_cdr(Ek)), #{}),
                                    Fkb = xan_vc_field_kinds(Fspecs, xan_ge_smap(Genv), xan_ge_dmap(Genv), TpB, nil),
                                    Fke = xan_vc_field_kinds(Fspecs, xan_ge_smap(Genv), xan_ge_dmap(Genv), TpE, nil),
                                    case (al_truthy(al_car(Fkb)) andalso
                                        al_truthy(al_car(Fke)) andalso
                                        (al_cdr(Fkb) =:= al_cdr(Fke)) andalso
                                        (xan_t12_field_refs(Fspecs, TpB, nil) =:= xan_t12_field_refs(Fspecs, TpE, nil))) of
                                        true ->
                                            al_vec([
                                                Rid,
                                                case al_truthy(xan_utd_p(Rk)) of
                                                    true -> xan_utd_kind(Ek);
                                                    false -> Ek
                                                end,
                                                St
                                            ]);
                                        false -> B
                                    end
                            end
                    end;
                false -> B
            end,
            xan_vc_retype_ctor_brs(al_cdr(Brs), ExpK, Genv, al_cons(B2, Acc))
    end.

%% Walk match clauses, evaluating :when guards and bodies on matched states and failing on reachable fallthrough.
xan_vc_eval_match_clauses_loop(Cls, Sv, Sk, Env, Sts, CovAdts, Genv, ExpK, AccBrs) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> al_cons(true, lists:reverse(AccBrs));
        false -> case (Cls =:= nil orelse Cls =:= []) of
            true -> al_cons(nil, "Match error: reachable non-exhaustive fallthrough in verified function");
            false -> Sr = xan_split_match_clause(al_car(Cls)),
            case al_null(al_at(Sr, 0)) of
                true -> al_cons(nil, "Malformed match clause");
                false ->
                    Pat = al_at(Sr, 1),
                    Hasg = al_at(Sr, 2),
                    Guard = al_at(Sr, 3),
                    Body = al_at(Sr, 4),
                    xan_let_ok(
                        (mr(xan_vc_match_arm_sts(Pat, Sv, Sk, Env, Sts, Genv, true, (not al_truthy(xan_utd_p(Sk))), nil, nil)))(),
                        begin
                            MEsts = al_at(mr, 0),
                            FSts = al_at(mr, 1),
                            xan_let_ok(
                                (gr(xan_t18a_guard_ests(Hasg, Guard, MEsts, Env, Genv)))(),
                                begin
                                    RunEsts = al_car(gr),
                                    GfailSts = al_cdr(gr),
                                    xan_let_ok(
                                        (br0(xan_vc_eval_over_ests(Body, RunEsts, Genv, ExpK, nil)))(),
                                        begin
                                            Br = case (ExpK =:= nil orelse ExpK =:= []) of
                                                true -> br0;
                                                false -> xan_vc_retype_ctor_brs(br0, ExpK, Genv, nil)
                                            end,
                                            NextSts = xan_append_fast(FSts, GfailSts),
                                            Cv = case al_truthy(Hasg) of
                                                true -> nil;
                                                false -> xan_pat_top_ctor_covered(Pat, xan_ge_vmap(Genv))
                                            end,
                                            Ncov = case (Cv =:= nil orelse Cv =:= []) of
                                                true -> CovAdts;
                                                false -> al_put(CovAdts, Cv, true)
                                            end,
                                            xan_vc_eval_match_clauses_loop(
                                                al_cdr(Cls),
                                                Sv,
                                                Sk,
                                                Env,
                                                NextSts,
                                                Ncov,
                                                Genv,
                                                ExpK,
                                                xan_rev_append(Br, AccBrs)
                                            )
                                        end
                                    )
                                end
                            )
                        end
                    )
            end
        end
    end.

%% Match a single clause's top-level pattern against every currently surviving fallthrough state.
xan_vc_match_arm_sts(Pat, Sv, Sk, Env, Sts, Genv, IsTop, TrustInv, Macc, Facc) ->
    case (Sts =:= nil orelse Sts =:= []) of
        true -> al_cons(true, al_vec([lists:reverse(Macc), lists:reverse(Facc)]));
        false ->
            xan_let_ok(
                (r(xan_vc_match_pat(Pat, Sv, Sk, Env, al_car(Sts), Genv, nil, IsTop, TrustInv)))(),
                xan_vc_match_arm_sts(
                    Pat,
                    Sv,
                    Sk,
                    Env,
                    al_cdr(Sts),
                    Genv,
                    IsTop,
                    TrustInv,
                    xan_rev_append(al_at(r, 0), Macc),
                    xan_rev_append(al_at(r, 1), Facc)
                )
            )
    end.

%% Split pattern-matched (env . state) pairs across a :when guard into guard-true and guard-false paths.
xan_vc_eval_guard_ests(Guard, Ests, Genv, Tacc, Facc) ->
    case (Ests =:= nil orelse Ests =:= []) of
        true -> [true | al_cons(lists:reverse(Tacc), lists:reverse(Facc))];
        false ->
            Es = al_car(Ests),
            Env1 = al_car(Es),
            St1 = al_cdr(Es),
            xan_let_ok(
                (r(xan_vc_eval_cond(Guard, Env1, St1, Genv)))(),
                xan_vc_eval_guard_ests(
                    Guard,
                    al_cdr(Ests),
                    Genv,
                    xan_rev_append(xan_vc_tag_env(Env1, al_car(r), nil), Tacc),
                    xan_rev_append(al_cdr(r), Facc)
                )
            )
    end.

%% Termination & Decreases Measure Verification on Self-Recursive Calls
xan_vc_eval_measure_expr(Mexpr, Env, St, Genv) ->
    xan_let_ok(
        (er(xan_vc_eval(Mexpr, Env, St, Genv, nil)))(),
        case (not (xan_proper_list_len(er) =:= 1)) of
            true -> al_cons(nil, "decreases measure must be deterministic (single branch)");
            false ->
                B = al_car(er),
                Id = al_at(B, 0),
                K = al_at(B, 1),
                S1 = al_at(B, 2),
                case al_truthy(xan_int_k_p(K)) of
                    true -> [true | al_cons(Id, S1)];
                    false -> case ((K =:= i64vec) orelse
                        (K =:= i32vec) orelse
                        (K =:= u8vec) orelse
                        (K =:= f32vec) orelse
                        al_truthy(xan_list_kind_p(K))) of
                        true -> Lr = xan_st_vlen(S1, Id),
                        [true | al_cons(al_car(Lr), al_cdr(Lr))];
                        false -> case ((is_list(K) andalso K =/= []) andalso (al_car(K) =:= data)) of
                            true -> Sr = xan_st_sizeof(S1, Id),
                            [true | al_cons(al_car(Sr), al_cdr(Sr))];
                            false -> al_cons(nil, ("Unsupported decreases measure type: " ++ al_str(K)))
                        end
                    end
                end
        end
    ).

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

al_vec_get_or({al_vec, L}, I, D) when is_integer(I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    case K >= 0 andalso K < Len of
        true -> lists:nth(K + 1, L);
        false -> D
    end;
al_vec_get_or(_, _, _) -> erlang:error(badarg).

al_list_head_or(nil, D) -> D;
al_list_head_or([], D) -> D;
al_list_head_or([H | _], _) -> H;
al_list_head_or(_, _) -> erlang:error(badarg).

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

