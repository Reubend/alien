% [Alien pure view (erlang) | 172 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_gtyp_eff_sub_p/2, xa_gtyp_eff_definite_p/1, xa_gtyp_eff_claim_p/3, xa_gtyp_claim_push_pol/3, xa_gtyp_claim_push_g/6, xa_gtyp_eff_claim_pol_p/3, xa_gtyp_eff_cast_bad_p/2, xa_gtyp_claim_bot_p/2, xa_gtyp_bot_pos_loop/4, xa_gtyp_rigid_key_p/2, xa_gtyp_rigid_mark/2, xa_gtyp_flex_bot_key/2, xa_gtyp_eff_erase_args_bad_p/5, xa_gtyp_eff_erase_bad_p/2, xa_gtyp_absorb_unk_deep/2, xa_gtyp_absorb_deep_loop/3, xa_gtyp_claim_nom_name/1, xa_gtyp_nom_claim_p/2, xa_gtyp_nom_negclaim_p/2, xa_gtyp_nom_pol_claim_p/3, xa_gtyp_nom_tbl_claim_p/3, xa_gtyp_tp_marked_p/2, xa_gtyp_tp_nmarked_p/2, xa_gtyp_var_join/2, xa_gtyp_var_compose/2, xa_gtyp_tvar_init_list/2, xa_gtyp_tvar_decls/4, xa_gtyp_tvar_vmap_seed/3, xa_gtyp_tvar_vmap_read/3, xa_gtyp_tvar_push_pol/3, xa_gtyp_tvar_push_nom/4, xa_gtyp_tvar_all_inv/2, xa_gtyp_tvar_walk/5, xa_gtyp_tvar_pass/3, xa_gtyp_tvar_fix/2, xa_gtyp_tvar_noms/2, xa_gtyp_with_tvar_noms/2, xa_gtyp_with_claim_noms/2, xa_gtyp_claim_noms/2, xa_gtyp_claim_decls/3, xa_gtyp_claim_tmap/2, xa_gtyp_claim_fix/4, xa_gtyp_claim_pass/6, xa_gtyp_eff_tp_bound/5, xa_gtyp_tp_out_filter/4, xa_gtyp_inf_ret_tp_out_p/2, xa_gtyp_res_tp_out_p/3, xa_gtyp_raw_pol_push/3, xa_gtyp_raw_pol_flip/1, xa_gtyp_raw_tp_out_p/3, xa_gtyp_str_list_in_avl_p/2, xa_gtyp_eff_tp_recheck/7, xa_gtyp_eff_tp_chk_call/5, xa_gtyp_eff_tp_recheck_if/7, xa_gtyp_eff_tp_note_ref/5, xa_gtyp_eff_tp_drain/2, xa_gtyp_eff_tp_drain_loop/3, xa_gtyp_eff_refs_ge/4, xa_gtyp_has_uv_ge_deep_p/4, xa_gtyp_tmap_vals/3, xa_gtyp_eff_remap_refs/4, xa_gtyp_eff_remap_tmap/5, xa_gtyp_uv_rename/3, xa_gtyp_uv_ren_subst/5, xa_gtyp_push_one_to_all/3, xa_gtyp_push_all_to_one/3, xa_gtyp_vec_tp_p/1, xa_gtyp_vec_any_p/2, xa_gtyp_has_vec_tp_p/1, xa_gtyp_strip_vec_tp_ev/2, xa_gtyp_strip_vec_tp_cont/2, xa_gtyp_strip_vec_tp/1, xa_gtyp_strip_het_list/1, xa_gtyp_unify_loop/2, xa_gtyp_unify_loop_n/3, xa_gtyp_unify_eff_cov/4, xa_gtyp_unify_het_slots/5, xa_gtyp_unify_lit_slots/6, xa_gtyp_rigid_raw_p/2, xa_gtyp_bot_sink_bad_p/3, xa_gtyp_bot_sinks_bad_p/3, xa_gtyp_bot_sink_loop/4, xa_gtyp_unify_or_some/4, xa_gtyp_unify_or_some_plain/4, xa_gtyp_unify_or_all/4, xa_gtyp_unify_or_every/4, xa_gtyp_or_subset_p/2, xa_gtyp_or_set_eq_p/2, xa_gtyp_open_uv_p/1, xa_gtyp_init_dyn/3, xa_gtyp_with_fn/2, xa_gtyp_subst_strict_p/1, xa_gtyp_eff_opaque_atom_ok_p/1, xa_gtyp_eff_opaque_builtin_g_p/1, xa_gtyp_tparams_has_eff_p/1, xa_gtyp_eff_opaque_tmap/2, xa_gtyp_eff_opaque_nom_expand/6, xa_gtyp_eff_opaque_p/5, xa_gtyp_gradual_union_ok_p/3, xa_gtyp_inv_arg_ok_p/3, xa_gtyp_cov_arg_ok_p/3, xa_gtyp_eff_eq_p/2, xa_gtyp_inv_eq_loop/2, xa_gtyp_has_effparam_p/1, xa_gtyp_effvar_decls/3, xa_gtyp_ev_flip/1, xa_gtyp_ev_push/3, xa_gtyp_ev_push_nom/4, xa_gtyp_ev_scan/4, xa_gtyp_ev_flags/3, xa_gtyp_ev_pass/3, xa_gtyp_ev_fix/3, xa_gtyp_ev_seed/2, xa_gtyp_effvar_tbl/2, xa_gtyp_eff_cov_at_p/3, xa_gtyp_join_ev_args/6, xa_gtyp_inv_mode/1, xa_gtyp_inv_mode_at/4, xa_gtyp_inv_arg_mode_ok_p/4, xa_gtyp_inv_args_ok_p/6, xa_gtyp_push_g_args/7, xa_gtyp_needs_recheck_p/6, xa_gtyp_inv_recheck_push/6, xa_gtyp_any_open_uv_p/2, xa_gtyp_args_split_p/6, xa_gtyp_pid_split_p/3, xa_gtyp_unify_one/3, xa_gtyp_compat_one/3, xa_gtyp_lit_bot_p/1, xa_gtyp_lit_bot_loop/2, xa_gtyp_has_bot_p/2, xa_gtyp_has_bot_loop/4, xa_gtyp_bot_fill/3, xa_gtyp_bot_narrow/3, xa_gtyp_bot_fill_ev/6, xa_gtyp_bot_fill_cont/5, xa_gtyp_bot_fill_align/3, xa_gtyp_bot_fill_same_head/3, xa_gtyp_bot_fill_or_member/4, xa_gtyp_bot_fill_alits/2, xa_gtyp_bot_fill_hlits/2, xa_gtyp_bot_exp/3, xa_gtyp_bot_keep/3, xa_gtyp_bot_keep_slots/6, xa_gtyp_uv_chain_end/2, xa_gtyp_bot_rebind_p/4, xa_gtyp_bot_rebind_push/5, xa_gtyp_het_vec_slots_p/1, xa_gtyp_join_eff/2, xa_gtyp_join_nil_with/2, xa_gtyp_param_sub_p/3, xa_gtyp_meet_list_pair/3, xa_gtyp_list_pair_shapes_p/2, xa_gtyp_meet_pair_fit/3, xa_gtyp_meet_param_list/4, xa_gtyp_vn_wide/1, xa_gtyp_join_vn/3, xa_gtyp_join_vn_other_elem/1, xa_gtyp_join_vn_one/3, xa_gtyp_vn_unindex/1]).

%% Sub-effecting check: returns `t` when actual effect `eff1` is permitted by expected effect `eff2`
%% (an unconstrained `nil` actual effect cannot satisfy an explicit monomorphic effect bound).
xa_gtyp_eff_sub_p(Eff1, Eff2) ->
    case (Eff2 =:= nil orelse Eff2 =:= []) of
        true -> true;
        false -> case al_truthy(xa_gtyp_evars_has_euv_p(al_nth(2, Eff2))) of
            true -> true;
            false -> case (Eff1 =:= nil orelse Eff1 =:= []) of
                true -> nil;
                false -> case ((al_nth(1, Eff1) band al_nth(1, Eff2)) =:= al_nth(1, Eff1)) of
                    true ->
                        xa_gtyp_evars_subset_p(al_nth(2, Eff1), al_nth(2, Eff2));
                    false -> nil
                end
            end
        end
    end.

%% True when an effect record pins a DEFINITE effect (a capability set, `!pure` or a rigid effect variable) rather
%% than `!dyn`, which already admits every effect, or an instantiated call-site placeholder still to be bound.
xa_gtyp_eff_definite_p(Ef) ->
    ((is_list(Ef) andalso Ef =/= []) andalso
        (al_car(Ef) =:= "eff") andalso
        ((al_nth(1, Ef) band 256) =:= 0) andalso
        al_null(xa_gtyp_evars_has_euv_p(al_nth(2, Ef)))).

%% True when type `t0` (bound unification variables followed through `subst`) makes a definite effect claim in a
%% POSITIVE position: a nominal effect argument (`(Router !pure)`) or a function type's effect (`(fn (i64) i64 !e)`)
%% that is `xa-gtyp-eff-definite-p`, wherever the holder reads a value of the type (the type itself, a function's
%% effect and result, a container's elements) or receives one back through a callback (a parameter of a parameter).
%% A user nominal whose declared fields make such a claim (`xa-gtyp-nom-claim-p`) and a type parameter a generic
%% re-check marks (`xa-gtyp-tp-marked-p`, or `xa-gtyp-tp-nmarked-p` in the negative reading) claim too. A function's own parameters are negative: they only constrain
%% what the holder passes in. Effects are erased at runtime, so no value of unknown type may be cast to such a type:
%% a `(Router !pure)` forged from `any` would let an effect-tracked call through it run its real effect uncharged.
xa_gtyp_eff_claim_p(Stk, Subst, N) ->
    xa_gtyp_eff_claim_pol_p(xa_gtyp_claim_push_pol(Stk, true, nil), Subst, N).

%% Pushes each type of `xs` onto worklist `rem` as a `(type . positive-p)` item of polarity `pol`.
xa_gtyp_claim_push_pol(Xs, Pol, Rem) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> Rem;
        false -> xa_gtyp_claim_push_pol(al_cdr(Xs), Pol, al_cons(al_cons(al_car(Xs), Pol), Rem))
    end.

%% Pushes each type argument of a `("g"/"m" name args)` term onto `xa-gtyp-eff-claim-pol-p`'s worklist using
%% that parameter's computed variance (`'strict` pushes both polarities, `'contra` flips `pos`).
xa_gtyp_claim_push_g(Name, Args, Pos, Idx, Subst, Rem) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> Rem;
        false ->
            M = xa_gtyp_inv_mode_at(Name, xa_gtyp_inv_mode(Name), Idx, Subst),
            A = al_car(Args),
            Rem1 = case (M =:= strict) of
                true -> [al_cons(A, true) | al_cons([A], Rem)];
                false -> case (M =:= contra) of
                    true -> al_cons(al_cons(A, (not al_truthy(Pos))), Rem);
                    false -> al_cons(al_cons(A, Pos), Rem)
                end
            end,
            xa_gtyp_claim_push_g(Name, al_cdr(Args), Pos, (Idx + 1), Subst, Rem1)
    end.

%% Worker of `xa-gtyp-eff-claim-p` over `(type . positive-p)` items; a function type's parameters flip polarity,
%% parameterized containers/nominals apply each argument position's computed variance (`xa-gtyp-claim-push-g`), and a
%% user nominal claims through the table of its item's polarity (`xa-gtyp-nom-pol-claim-p`).
xa_gtyp_eff_claim_pol_p(Stk, Subst, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            It = al_car(Stk),
            T0 = xa_gtyp_deref(al_car(It), Subst),
            Pos = al_cdr(It),
            Rem = al_cdr(Stk),
            case (N > (4 * xa_gtyp_size_lim())) of
                true -> true;
                false -> case al_null((is_list(T0) andalso T0 =/= [])) of
                    true -> case (is_list(T0) andalso al_truthy(xa_gtyp_nom_pol_claim_p(T0, Pos, Subst))) of
                        true -> true;
                        false -> xa_gtyp_eff_claim_pol_p(Rem, Subst, (N + 1))
                    end;
                    false -> case (al_car(T0) =:= "eff") of
                        true -> case (al_truthy(Pos) andalso al_truthy(xa_gtyp_eff_definite_p(T0))) of
                            true -> true;
                            false -> xa_gtyp_eff_claim_pol_p(Rem, Subst, (N + 1))
                        end;
                        false -> case (al_car(T0) =:= "fn") of
                            true -> case (al_truthy(Pos) andalso al_truthy(xa_gtyp_eff_definite_p(xa_gtyp_fn_eff(T0)))) of
                                true -> true;
                                false ->
                                    xa_gtyp_eff_claim_pol_p(
                                        al_cons(al_cons(al_nth(2, T0), Pos), xa_gtyp_claim_push_pol(al_nth(1, T0), (not al_truthy(Pos)), Rem)),
                                        Subst,
                                        (N + 1)
                                    )
                            end;
                            false -> case ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m")) of
                                true -> case al_truthy(xa_gtyp_nom_pol_claim_p(T0, Pos, Subst)) of
                                    true -> true;
                                    false ->
                                        Lits = xa_nth_safe(3, T0),
                                        xa_gtyp_eff_claim_pol_p(
                                            xa_gtyp_claim_push_g(
                                                al_nth(1, T0),
                                                al_nth(2, T0),
                                                Pos,
                                                0,
                                                Subst,
                                                case (is_list(Lits) andalso Lits =/= []) of
                                                    true -> xa_gtyp_claim_push_pol(Lits, Pos, Rem);
                                                    false -> Rem
                                                end
                                            ),
                                            Subst,
                                            (N + 1)
                                        )
                                end;
                                false -> case (al_car(T0) =:= "tp") of
                                    true -> case al_truthy(case al_truthy(Pos) of
                                        true -> xa_gtyp_tp_marked_p(al_nth(1, T0), Subst);
                                        false -> xa_gtyp_tp_nmarked_p(al_nth(1, T0), Subst)
                                    end) of
                                        true -> true;
                                        false -> xa_gtyp_eff_claim_pol_p(Rem, Subst, (N + 1))
                                    end;
                                    false -> case (al_car(T0) =:= "h") of
                                        true -> Lits_1 = xa_nth_safe(2, T0),
                                        xa_gtyp_eff_claim_pol_p(
                                            xa_gtyp_claim_push_pol(
                                                xa_gtyp_het_obl(T0),
                                                Pos,
                                                case (is_list(Lits_1) andalso Lits_1 =/= []) of
                                                    true -> xa_gtyp_claim_push_pol(Lits_1, Pos, Rem);
                                                    false -> Rem
                                                end
                                            ),
                                            Subst,
                                            (N + 1)
                                        );
                                        false -> case ((al_car(T0) =:= "or") orelse (al_car(T0) =:= "values")) of
                                            true -> xa_gtyp_eff_claim_pol_p(xa_gtyp_claim_push_pol(al_nth(1, T0), Pos, Rem), Subst, (N + 1));
                                            false -> case (al_car(T0) =:= "?") of
                                                true -> xa_gtyp_eff_claim_pol_p(al_cons(al_cons(al_nth(1, T0), Pos), Rem), Subst, (N + 1));
                                                false -> case (al_car(T0) =:= "u") of
                                                    true -> xa_gtyp_eff_claim_pol_p(
                                                        [al_cons(al_nth(1, T0), Pos) | al_cons(al_cons(al_nth(2, T0), Pos), Rem)],
                                                        Subst,
                                                        (N + 1)
                                                    );
                                                    false -> case (al_car(T0) =:= "vn") of
                                                        true -> xa_gtyp_eff_claim_pol_p(al_cons(al_cons(al_nth(2, T0), Pos), Rem), Subst, (N + 1));
                                                        false -> xa_gtyp_eff_claim_pol_p(Rem, Subst, (N + 1))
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

%% True when an unknown actual (`any`, or the bare `fn` / container name standing for every instance) may NOT be
%% cast to expected type `t2` because `t2` makes a definite effect claim (`xa-gtyp-eff-claim-p`).
xa_gtyp_eff_cast_bad_p(T2, Subst) ->
    case (not (T2 =:= nil orelse T2 =:= [])) of
        true ->
            case (not (T2 =:= "__err__")) of
                true ->
                    case xa_gtyp_claim_bot_p([T2], Subst) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_gtrec_cast_bad_p(T2, Subst)
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when a type in `ts` makes a definite effect claim (`xa-gtyp-eff-claim-p`) or holds a bottom slot `"__err__"` in
%% a POSITIVE position (bound unification variables followed): a bottom slot claims its values never exist, which no
%% unknown or wider value satisfies, so every guard keeping a claiming type against `any` must keep bottom out too.
xa_gtyp_claim_bot_p(Ts, Subst) ->
    case xa_gtyp_eff_claim_p(Ts, Subst, 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_gtyp_bot_pos_loop(xa_gtyp_claim_push_pol(Ts, true, nil), Subst, 0, nil)
    end.

%% Worker of `xa-gtyp-claim-bot-p` over `(type . positive-p)` items (a function type's parameters flip polarity, the
%% top-level bottom of an item counts only below the root), true on a positive `"__err__"` below the root.
xa_gtyp_bot_pos_loop(Stk, Subst, N, Seen) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            It = al_car(Stk),
            Raw = al_car(It),
            Pos = al_cdr(It),
            Mk = case ((is_list(Raw) andalso Raw =/= []) andalso (al_car(Raw) =:= "uv") andalso al_pairp(al_cdr(Raw))) of
                true ->
                    (al_str(xa_gtyp_uv_key(al_nth(1, Raw))) ++ case al_truthy(Pos) of
    true -> "+";
    false -> "-"
end);
                false -> nil
            end,
            T0 = case ((not (Mk =:= nil orelse Mk =:= [])) andalso (not al_null(xa_sb_has_p(Mk, Seen)))) of
                true -> nil;
                false -> xa_gtyp_deref(Raw, Subst)
            end,
            Seen_1 = case (Mk =:= nil orelse Mk =:= []) of
                true -> Seen;
                false -> xa_avl_put(Mk, true, Seen)
            end,
            Rem = al_cdr(Stk),
            case (N > (4 * xa_gtyp_size_lim())) of
                true -> true;
                false -> case al_null((is_list(T0) andalso T0 =/= [])) of
                    true -> case (al_truthy(Pos) andalso (T0 =:= "__err__") andalso (N > 0)) of
                        true -> true;
                        false -> xa_gtyp_bot_pos_loop(Rem, Subst, (N + 1), Seen_1)
                    end;
                    false -> case (al_car(T0) =:= "fn") of
                        true -> xa_gtyp_bot_pos_loop(
                            al_cons(al_cons(al_nth(2, T0), Pos), xa_gtyp_claim_push_pol(al_nth(1, T0), (not al_truthy(Pos)), Rem)),
                            Subst,
                            (N + 1),
                            Seen_1
                        );
                        false -> case ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m")) of
                            true -> Lits = xa_nth_safe(3, T0),
                            xa_gtyp_bot_pos_loop(
                                xa_gtyp_claim_push_g(
                                    al_nth(1, T0),
                                    al_nth(2, T0),
                                    Pos,
                                    0,
                                    Subst,
                                    case (is_list(Lits) andalso Lits =/= []) of
                                        true -> xa_gtyp_claim_push_pol(Lits, Pos, Rem);
                                        false -> Rem
                                    end
                                ),
                                Subst,
                                (N + 1),
                                Seen_1
                            );
                            false -> case (al_car(T0) =:= "h") of
                                true -> Lits_1 = xa_nth_safe(2, T0),
                                xa_gtyp_bot_pos_loop(
                                    case (is_list(Lits_1) andalso Lits_1 =/= []) of
                                        true -> xa_gtyp_claim_push_pol(Lits_1, Pos, Rem);
                                        false -> Rem
                                    end,
                                    Subst,
                                    (N + 1),
                                    Seen_1
                                );
                                false -> case ((al_car(T0) =:= "or") orelse (al_car(T0) =:= "values")) of
                                    true -> xa_gtyp_bot_pos_loop(xa_gtyp_claim_push_pol(al_nth(1, T0), Pos, Rem), Subst, (N + 1), Seen_1);
                                    false -> case (al_car(T0) =:= "?") of
                                        true -> xa_gtyp_bot_pos_loop(al_cons(al_cons(al_nth(1, T0), Pos), Rem), Subst, (N + 1), Seen_1);
                                        false -> case (al_car(T0) =:= "u") of
                                            true -> xa_gtyp_bot_pos_loop(
                                                [al_cons(al_nth(1, T0), Pos) | al_cons(al_cons(al_nth(2, T0), Pos), Rem)],
                                                Subst,
                                                (N + 1),
                                                Seen_1
                                            );
                                            false -> case (al_car(T0) =:= "vn") of
                                                true -> xa_gtyp_bot_pos_loop(al_cons(al_cons(al_nth(2, T0), Pos), Rem), Subst, (N + 1), Seen_1);
                                                false -> xa_gtyp_bot_pos_loop(Rem, Subst, (N + 1), Seen_1)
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

%% True when unification variable key `key` is RIGID in `subst`: its binding was fixed by a receiver (it flowed into a
%% type holding bottom), so its bottom slots must stay empty and are never refilled.
xa_gtyp_rigid_key_p(Key, Subst) ->
    Rs = maps:get(" ?rigid", Subst, nil),
    ((not (Rs =:= nil orelse Rs =:= [])) andalso (not al_null(xa_sb_has_p(Key, Rs)))).

%% `subst` with unification variable key `key` marked rigid (`xa-gtyp-rigid-key-p`).
xa_gtyp_rigid_mark(Key, Subst) ->
    xa_avl_put(" ?rigid", xa_avl_put(Key, true, maps:get(" ?rigid", Subst, nil)), Subst).

%% The binding key of the chain end of the raw term `r` when `r` is a bound, non-rigid unification variable whose binding
%% holds bottom (`xa-gtyp-has-bot-p`), else nil: such a FLEXIBLE binding only ever took values in, so a further value
%% refills its bottom slots (`xa-gtyp-bot-fill`).
xa_gtyp_flex_bot_key(R, Subst) ->
    case ((is_list(R) andalso R =/= []) andalso
        (al_car(R) =:= "uv") andalso
        al_pairp(al_cdr(R)) andalso
        (not al_null(maps:get(xa_gtyp_uv_key(al_nth(1, R)), Subst, nil)))) of
        true ->
            Key = xa_gtyp_uv_key(al_nth(1, xa_gtyp_uv_chain_end(R, Subst))),
            case (al_null(xa_gtyp_rigid_key_p(Key, Subst)) andalso
                al_truthy(xa_gtyp_has_bot_p(maps:get(Key, Subst, nil), Subst))) of
                true -> Key;
                false -> nil
            end;
        false -> nil
    end.

%% True when an invariant or contravariant argument of `("g"/"m" name args)` claims in either polarity, so a branch join or bare `let` annotation must keep that contract.
xa_gtyp_eff_erase_args_bad_p(Name, Mode, Args, Idx, Subst) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> nil;
        false ->
            M = xa_gtyp_inv_mode_at(Name, Mode, Idx, Subst),
            case (((M =:= strict) orelse (M =:= contra)) andalso
                al_truthy(xa_gtyp_eff_claim_either_p(al_car(Args), Subst))) of
                true -> true;
                false -> xa_gtyp_eff_erase_args_bad_p(Name, Mode, al_cdr(Args), (Idx + 1), Subst)
            end
    end.

%% Wrapper testing whether collapsing `t1` (`("g"/"m" name args)` or `("vn" ...)`) to a bare type string discards an
%% invariant or contravariant definite effect claim, or a negative effect obligation its readers would see as `any`
%% (`xa-gtyp-erase-neg-p`, `(list pure-g)` as `list`, `(vec pure-g 1)` as `vec`).
xa_gtyp_eff_erase_bad_p(T1, Subst) ->
    case case al_truthy(xa_gtyp_vn_p(T1)) of
        true ->
            xa_gtyp_eff_claim_neg_p(al_nth(2, T1), Subst);
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(T1) andalso T1 =/= []) of
                true ->
                    case ((al_car(T1) =:= "g") orelse (al_car(T1) =:= "m")) of
                        true ->
                            case xa_gtyp_eff_erase_args_bad_p(
                                al_nth(1, T1),
                                xa_gtyp_inv_mode(al_nth(1, T1)),
                                al_nth(2, T1),
                                0,
                                Subst
                            ) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xa_gtyp_erase_neg_p(T1, Subst)
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Binds every unbound unification variable inside expected type `t2` to `any` when an unknown actual meets it,
%% as when `(g x)` passes an `any` to the open parameter of `(lambda (y) y)`, or `(pick x r)` of
%% `(def (pick A) ((xs (list A)) (d A)) -> A ...)` an `any` or bare-`list` `x`. A variable that absorbed an unknown
%% value is `any` from then on, exactly as one meeting a heterogeneous slot is: binding it later to `(Router !pure)`
%% (here through `d`) would let every value it types, the unknown one included, pass for a pure router. A variable
%% already bound is left alone, except that a flexible binding holding bottom (`xa-gtyp-flex-bot-key`) has its bottom
%% slots refilled with `any`: `(pick (None) x)` with an unknown `x` is an `(Opt any)`, never an `(Opt __err__)`.
xa_gtyp_absorb_unk_deep(T2, Subst) ->
    xa_gtyp_absorb_deep_loop([T2], Subst, 0).

%% Worker of `xa-gtyp-absorb-unk-deep` over a worklist of type terms (bounded by 4x `xa-gtyp-size-lim` nodes).
xa_gtyp_absorb_deep_loop(Stk, Subst, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Subst;
        false ->
            _C = xa_gtyp_size_chk_in(N, (4 * xa_gtyp_size_lim()), Subst),
            Fk = xa_gtyp_flex_bot_key(al_car(Stk), Subst),
            Subst_1 = case (Fk =:= nil orelse Fk =:= []) of
                true -> Subst;
                false ->
                    xa_avl_put(
                        Fk,
                        xa_gtyp_resolve_eval(xa_gtyp_bot_fill(nil, maps:get(Fk, Subst, nil), Subst), Subst, nil),
                        Subst
                    )
            end,
            T0 = xa_gtyp_deref(al_car(Stk), Subst_1),
            Rem = al_cdr(Stk),
            case al_null((is_list(T0) andalso T0 =/= [])) of
                true -> xa_gtyp_absorb_deep_loop(Rem, Subst_1, (N + 1));
                false -> case (al_car(T0) =:= "uv") of
                    true -> xa_gtyp_absorb_deep_loop(Rem, xa_avl_put(xa_gtyp_uv_key(al_nth(1, T0)), nil, Subst_1), (N + 1));
                    false -> case ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m")) of
                        true -> Lits = xa_nth_safe(3, T0),
                        xa_gtyp_absorb_deep_loop(
                            xa_rev_prepend(
                                al_nth(2, T0),
                                case (is_list(Lits) andalso Lits =/= []) of
                                    true -> xa_rev_prepend(Lits, Rem);
                                    false -> Rem
                                end
                            ),
                            Subst_1,
                            (N + 1)
                        );
                        false -> case (al_car(T0) =:= "fn") of
                            true -> xa_gtyp_absorb_deep_loop(
                                al_cons(al_nth(2, T0), xa_rev_prepend(al_nth(1, T0), Rem)),
                                Subst_1,
                                (N + 1)
                            );
                            false -> case (al_car(T0) =:= "h") of
                                true -> Lits_1 = xa_nth_safe(2, T0),
                                xa_gtyp_absorb_deep_loop(
                                    case (is_list(Lits_1) andalso Lits_1 =/= []) of
                                        true -> xa_rev_prepend(Lits_1, Rem);
                                        false -> Rem
                                    end,
                                    Subst_1,
                                    (N + 1)
                                );
                                false -> case ((al_car(T0) =:= "or") orelse (al_car(T0) =:= "values")) of
                                    true -> xa_gtyp_absorb_deep_loop(xa_rev_prepend(al_nth(1, T0), Rem), Subst_1, (N + 1));
                                    false -> case (al_car(T0) =:= "?") of
                                        true -> xa_gtyp_absorb_deep_loop(al_cons(al_nth(1, T0), Rem), Subst_1, (N + 1));
                                        false -> case (al_car(T0) =:= "u") of
                                            true -> xa_gtyp_absorb_deep_loop([al_nth(1, T0) | al_cons(al_nth(2, T0), Rem)], Subst_1, (N + 1));
                                            false -> case (al_car(T0) =:= "vn") of
                                                true -> xa_gtyp_absorb_deep_loop(
                                                    al_cons(al_nth(2, T0), Rem),
                                                    xa_vlu_tx_absorb_slot(al_nth(3, T0), Subst_1),
                                                    (N + 1)
                                                );
                                                false -> xa_gtyp_absorb_deep_loop(Rem, Subst_1, (N + 1))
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

%% Name of the user nominal a resolved term refers to: the `"struct:<name>"` string a struct or ADT evaluates to
%% (`"data:"` / `"adt:"` too), the nominal code `"nt:<name>:<rk>"` of a newtype, or the head of a `("g" name args)`
%% application; else nil.
xa_gtyp_claim_nom_name(T0) ->
    case is_list(T0) of
        true -> N = al_len(T0),
        case ((N > 7) andalso al_truthy(string_eq_at(T0, 0, "struct:"))) of
            true -> al_sub(T0, 7, N);
            false -> case ((N > 5) andalso al_truthy(string_eq_at(T0, 0, "data:"))) of
                true -> al_sub(T0, 5, N);
                false -> case ((N > 4) andalso al_truthy(string_eq_at(T0, 0, "adt:"))) of
                    true -> al_sub(T0, 4, N);
                    false -> case al_truthy(xa_nt_code_p(T0)) of
                        true -> xa_nt_code_name(T0);
                        false -> nil
                    end
                end
            end
        end;
        false -> case ((is_list(T0) andalso T0 =/= []) andalso
            ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m")) andalso
            is_list(al_nth(1, T0))) of
            true -> al_nth(1, T0);
            false -> nil
        end
    end.

%% True when the user nominal `t0` names is in the effect-claim table `xa-gtyp-init-dyn` seeds into `subst` under
%% `" ?eclaims"` (`xa-gtyp-claim-noms`): one of its declared fields, such as the `r` of
%% `(struct Holder2 (r (Router !pure)))`, makes a definite effect claim no type argument of it covers.
xa_gtyp_nom_claim_p(T0, Subst) ->
    xa_gtyp_nom_tbl_claim_p(T0, " ?eclaims", Subst).

%% True when the user nominal `t0` names is in the NEGATIVE effect-claim table (`" ?enclaims"`): a declared field owes
%% an obligation its holder must supply, as `(struct Box (f (fn ((fn (i64) i64 !pure)) i64)))` makes every caller of
%% `f` pass a pure callback, so a Box escaping into `any` would let an index read hand `f` an impure one.
xa_gtyp_nom_negclaim_p(T0, Subst) ->
    xa_gtyp_nom_tbl_claim_p(T0, " ?enclaims", Subst).

%% The nominal claim read in polarity `pos`: the positive table for a positive item, the negative table otherwise.
xa_gtyp_nom_pol_claim_p(T0, Pos, Subst) ->
    case al_truthy(Pos) of
        true -> xa_gtyp_nom_claim_p(T0, Subst);
        false -> xa_gtyp_nom_negclaim_p(T0, Subst)
    end.

%% True when the user nominal `t0` names is an entry of the claim table stored under `key` in `subst`.
xa_gtyp_nom_tbl_claim_p(T0, Key, Subst) ->
    Tbl = case (Subst =:= nil orelse Subst =:= []) of
        true -> nil;
        false -> maps:get(Key, Subst, nil)
    end,
    case (not (Tbl =:= nil orelse Tbl =:= [])) of
        true ->
            begin
                Nm = xa_gtyp_claim_nom_name(T0),
                ((not (Nm =:= nil orelse Nm =:= [])) andalso (not al_null(maps:get(Nm, Tbl, nil))))
            end;
        false -> nil
    end.

%% True when rigid type parameter `nm` (or the root of a derived opaque pair) is marked effect-carrying in `subst`
%% (`" ?efftp"`, seeded by `xa-gtyp-init-dyn` for the generic re-check `xa-gtyp-eff-tp-recheck` runs on claiming calls).
xa_gtyp_tp_marked_p(Nm, Subst) ->
    Ms = case (Subst =:= nil orelse Subst =:= []) of
        true -> nil;
        false -> maps:get(" ?efftp", Subst, nil)
    end,
    Root = xa_gtyp_tp_root_name(Nm),
    case (not (Ms =:= nil orelse Ms =:= [])) of
        true ->
            case (not (Root =:= "")) of true -> xa_sb_has_p(Root, Ms); false -> nil end;
        false -> nil
    end.

%% True when rigid type parameter `nm` (or the root of a derived opaque pair) is marked as owing a negative effect
%% obligation (`" ?effntp"`): the re-check of a generic a call instantiates with such a type, as `(launder pure-g)`.
xa_gtyp_tp_nmarked_p(Nm, Subst) ->
    Ms = case (Subst =:= nil orelse Subst =:= []) of
        true -> nil;
        false -> maps:get(" ?effntp", Subst, nil)
    end,
    Root = xa_gtyp_tp_root_name(Nm),
    case (not (Ms =:= nil orelse Ms =:= [])) of
        true ->
            case (not (Root =:= "")) of true -> xa_sb_has_p(Root, Ms); false -> nil end;
        false -> nil
    end.

%% Joins two field-use variances in the lattice `'none < ('cov, 'contra) < 'inv` (`'invt`, invariant for type parameters but effect-transparent, normalizes to `'inv` at the parameter).
xa_gtyp_var_join(V1, V2) ->
    case (V1 =:= none) of
        true -> V2;
        false -> case (V2 =:= none) of
            true -> V1;
            false -> case (V1 =:= V2) of
                true -> V1;
                false -> inv
            end
        end
    end.

%% Composes an enclosing polarity `outer` with a nested parameter variance `inner` (`contra * contra = cov`).
xa_gtyp_var_compose(Outer, Inner) ->
    case ((Outer =:= none) orelse (Inner =:= none)) of
        true -> none;
        false -> case ((Outer =:= inv) orelse (Inner =:= inv) orelse (Outer =:= invt) orelse (Inner =:= invt)) of
            true -> inv;
            false -> case (Outer =:= cov) of
                true -> Inner;
                false -> case (Inner =:= cov) of
                    true -> Outer;
                    false -> cov
                end
            end
        end
    end.

%% Builds a list of `n` `'none` entries as the initial variance vector for a generic struct or ADT.
xa_gtyp_tvar_init_list(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_gtyp_tvar_init_list((N - 1), al_cons(none, Acc))
    end.

%% Collects `(name tparams raw-fields)` records for every generic `" ?typmeta:<name>"` in `st0` and seeds
%% `tbl` with all-`'none` variance lists, returning `(decls . tbl)`.
xa_gtyp_tvar_decls(Keys, St0, Decls, Tbl) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> al_cons(Decls, Tbl);
        false ->
            K = al_car(Keys),
            case (is_list(K) andalso (al_len(K) > 10) andalso al_truthy(string_eq_at(K, 0, " ?typmeta:"))) of
                true ->
                    Tm = maps:get(K, St0, nil),
                    Ntp = al_nth(0, Tm),
                    case (is_number(Ntp) andalso (Ntp > 0)) of
                        true ->
                            Nm = al_sub(K, 10, al_len(K)),
                            Tps = al_nth(1, Tm),
                            Raws = case al_truthy(xa_nth_safe(3, Tm)) of
                                true -> xa_data_vars_raw_types(al_nth(2, Tm), nil);
                                false -> al_nth(2, Tm)
                            end,
                            xa_gtyp_tvar_decls(
                                al_cdr(Keys),
                                St0,
                                al_cons([Nm, Tps, Raws], Decls),
                                xa_avl_put(Nm, xa_gtyp_tvar_init_list(xa_list_len(Tps), nil), Tbl)
                            );
                        false -> xa_gtyp_tvar_decls(al_cdr(Keys), St0, Decls, Tbl)
                    end;
                false -> xa_gtyp_tvar_decls(al_cdr(Keys), St0, Decls, Tbl)
            end
    end.

%% Seeds a per-declaration parameter->variance AVL map from formal names `tps` and their current variances `vs`.
xa_gtyp_tvar_vmap_seed(Tps, Vs, Acc) ->
    case ((Tps =:= nil orelse Tps =:= []) orelse (Vs =:= nil orelse Vs =:= [])) of
        true -> Acc;
        false -> xa_gtyp_tvar_vmap_seed(al_cdr(Tps), al_cdr(Vs), xa_avl_put(al_car(Tps), al_car(Vs), Acc))
    end.

%% Reads back the ordered variance list for `tps` from `vmap`.
xa_gtyp_tvar_vmap_read(Tps, Vmap, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Hit = xa_avl_get(al_car(Tps), Vmap),
            xa_gtyp_tvar_vmap_read(
                al_cdr(Tps),
                Vmap,
                al_cons(case (Hit =:= nil orelse Hit =:= []) of
                    true -> inv;
                    false -> al_cdr(Hit)
                end, Acc)
            )
    end.

%% Pushes each raw type expression in `xs` onto worklist `rem` with polarity `pol` (skipping `'none`).
xa_gtyp_tvar_push_pol(Xs, Pol, Rem) ->
    case (al_null((is_list(Xs) andalso Xs =/= [])) orelse (Pol =:= none)) of
        true -> Rem;
        false -> xa_gtyp_tvar_push_pol(al_cdr(Xs), Pol, al_cons(al_cons(al_car(Xs), Pol), Rem))
    end.

%% Pushes arguments `args` of a user generic application using its current parameter variances `vs` composed
%% with `pol`, skipping positions whose composed variance is `'none`.
xa_gtyp_tvar_push_nom(Args, Vs, Pol, Rem) ->
    case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null((is_list(Vs) andalso Vs =/= []))) of
        true -> Rem;
        false ->
            P1 = xa_gtyp_var_compose(Pol, al_car(Vs)),
            xa_gtyp_tvar_push_nom(
                al_cdr(Args),
                al_cdr(Vs),
                Pol,
                case (P1 =:= none) of
                    true -> Rem;
                    false -> al_cons(al_cons(al_car(Args), P1), Rem)
                end
            )
    end.

%% Marks every parameter in `tps` as `'inv` (fail-closed fallback on worklist budget exhaustion).
xa_gtyp_tvar_all_inv(Tps, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> Acc;
        false -> xa_gtyp_tvar_all_inv(al_cdr(Tps), xa_avl_put(al_car(Tps), inv, Acc))
    end.

%% Explicit-stack walk over `(raw-type . polarity)` items updating `vmap` for one generic struct or ADT under
%% the current module variance table `tbl`. Builtin `pid` and mutable `!vec`/`!map` force `'inv`, `fn` params
%% flip polarity, immutable containers preserve polarity, and unknown nominals or budget overflow fail closed.
xa_gtyp_tvar_walk(Stk, Tps, Tbl, Vmap, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Vmap;
        false -> case (N > (4 * xa_gtyp_size_lim())) of
            true -> xa_gtyp_tvar_all_inv(Tps, nil);
            false -> It = al_car(Stk),
            X = al_car(It),
            Pol = al_cdr(It),
            Rem = al_cdr(Stk),
            case ((X =:= nil orelse X =:= []) orelse (Pol =:= none)) of
                true -> xa_gtyp_tvar_walk(Rem, Tps, Tbl, Vmap, (N + 1));
                false -> case is_atom(X) of
                    true -> Low = string:lowercase(al_str(X)),
                    Hit = xa_avl_get(Low, Vmap),
                    xa_gtyp_tvar_walk(
                        Rem,
                        Tps,
                        Tbl,
                        case (Hit =:= nil orelse Hit =:= []) of
                            true -> Vmap;
                            false ->
                                xa_avl_put(
                                    Low,
                                    xa_gtyp_var_join(
                                        al_cdr(Hit),
                                        case (Pol =:= invt) of
                                            true -> inv;
                                            false -> Pol
                                        end
                                    ),
                                    Vmap
                                )
                        end,
                        (N + 1)
                    );
                    false -> case al_null((is_list(X) andalso X =/= [])) of
                        true -> xa_gtyp_tvar_walk(Rem, Tps, Tbl, Vmap, (N + 1));
                        false -> case al_truthy(xa_eff_list_targ_p(X)) of
                            true -> xa_gtyp_tvar_walk(xa_gtyp_tvar_push_pol(X, Pol, Rem), Tps, Tbl, Vmap, (N + 1));
                            false -> case (al_truthy(xa_proper_list_p(X)) andalso is_atom(al_car(X))) of
                                true -> Hs = string:lowercase(al_str(al_car(X))),
                                Args = al_cdr(X),
                                case (Hs =:= "fn") of
                                    true -> Fps = xa_nth_safe(0, Args),
                                    Fret = xa_nth_safe(1, Args),
                                    Feff = xa_nth_safe(2, Args),
                                    R1 = case (Feff =:= nil orelse Feff =:= []) of
                                        true -> Rem;
                                        false ->
                                            al_cons(al_cons(Feff, case (Pol =:= invt) of
    true -> cov;
    false -> Pol
end), Rem)
                                    end,
                                    R2 = al_cons(al_cons(Fret, Pol), R1),
                                    R3 = case al_truthy(xa_proper_list_p(Fps)) of
                                        true -> xa_gtyp_tvar_push_pol(Fps, xa_gtyp_var_compose(Pol, contra), R2);
                                        false -> R2
                                    end,
                                    xa_gtyp_tvar_walk(R3, Tps, Tbl, Vmap, (N + 1));
                                    false -> case al_truthy(xa_str_in(Hs, "pid", "!vec", "!map")) of
                                        true -> xa_gtyp_tvar_walk(xa_gtyp_tvar_push_pol(Args, inv, Rem), Tps, Tbl, Vmap, (N + 1));
                                        false -> case al_truthy(xa_str_in(Hs, "pair", "tuple", "future")) of
                                            true -> xa_gtyp_tvar_walk(xa_gtyp_tvar_push_pol(Args, invt, Rem), Tps, Tbl, Vmap, (N + 1));
                                            false -> case (Hs =:= "map") of
                                                true -> xa_gtyp_tvar_walk(xa_gtyp_tvar_push_map(Args, Pol, Rem), Tps, Tbl, Vmap, (N + 1));
                                                false -> case al_truthy(xa_str_in(Hs, "vec", "list", "pvec", "?", "or", "values")) of
                                                    true -> xa_gtyp_tvar_walk(xa_gtyp_tvar_push_pol(Args, Pol, Rem), Tps, Tbl, Vmap, (N + 1));
                                                    false -> case al_truthy(xa_str_in(Hs, "record", "!record")) of
                                                        true -> xa_gtyp_tvar_walk(
                                                            xa_gtyp_tvar_push_pol(
                                                                xa_rec_raw_field_types(X),
                                                                case (Hs =:= "record") of
                                                                    true -> Pol;
                                                                    false -> inv
                                                                end,
                                                                Rem
                                                            ),
                                                            Tps,
                                                            Tbl,
                                                            Vmap,
                                                            (N + 1)
                                                        );
                                                        false -> case (Hs =:= "struct") of
                                                            true -> xa_gtyp_tvar_walk(Rem, Tps, Tbl, Vmap, (N + 1));
                                                            false -> Hit_1 = xa_avl_get(Hs, Tbl),
                                                            case ((not (Hit_1 =:= nil orelse Hit_1 =:= [])) andalso
                                                                (xa_list_len(al_cdr(Hit_1)) =:= xa_list_len(Args))) of
                                                                true -> xa_gtyp_tvar_walk(xa_gtyp_tvar_push_nom(Args, al_cdr(Hit_1), Pol, Rem), Tps, Tbl, Vmap, (N + 1));
                                                                false -> xa_gtyp_tvar_walk(xa_gtyp_tvar_push_pol(Args, inv, Rem), Tps, Tbl, Vmap, (N + 1))
                                                            end
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end;
                                false -> xa_gtyp_tvar_walk(
                                    [al_cons(al_car(X), inv) | al_cons(al_cons(al_cdr(X), inv), Rem)],
                                    Tps,
                                    Tbl,
                                    Vmap,
                                    (N + 1)
                                )
                            end
                        end
                    end
                end
            end
        end
    end.

%% One fixpoint pass over all generic struct/ADT declarations `decls`, returning `(changed-p . updated-tbl)`.
xa_gtyp_tvar_pass(Decls, Tbl, Changed) ->
    case (Decls =:= nil orelse Decls =:= []) of
        true -> al_cons(Changed, Tbl);
        false ->
            D = al_car(Decls),
            Nm = al_nth(0, D),
            Tps = al_nth(1, D),
            Raws = al_nth(2, D),
            Old = al_cdr(xa_avl_get(Nm, Tbl)),
            Vmap0 = xa_gtyp_tvar_vmap_seed(Tps, Old, nil),
            Vmap1 = xa_gtyp_tvar_walk(xa_gtyp_tvar_push_pol(Raws, cov, nil), Tps, Tbl, Vmap0, 0),
            Cur = xa_gtyp_tvar_vmap_read(Tps, Vmap1, nil),
            case (Cur =:= Old) of
                true -> xa_gtyp_tvar_pass(al_cdr(Decls), Tbl, Changed);
                false -> xa_gtyp_tvar_pass(al_cdr(Decls), xa_avl_put(Nm, Cur, Tbl), true)
            end
    end.

%% Iterates `xa-gtyp-tvar-pass` to a least fixpoint over the height-2 variance lattice (cycle-safe on recursive
%% and mutually recursive generic structs and ADTs).
xa_gtyp_tvar_fix(Decls, Tbl) ->
    R = xa_gtyp_tvar_pass(Decls, Tbl, nil),
    case al_truthy(al_car(R)) of
        true -> xa_gtyp_tvar_fix(Decls, al_cdr(R));
        false -> al_cdr(R)
    end.

%% Computes the field-use variance table (`name -> (v0 v1 ...)`) for all generic structs and ADTs in `st0`,
%% or `nil` when none exist.
xa_gtyp_tvar_noms(Keys, St0) ->
    Dt = xa_gtyp_tvar_decls(Keys, St0, nil, nil),
    case al_null(al_car(Dt)) of
        true -> nil;
        false -> xa_gtyp_tvar_fix(al_car(Dt), al_cdr(Dt))
    end.

%% Returns `st0` with its generic struct/ADT field-use variance table stored under `" ?tvar"` when non-empty.
xa_gtyp_with_tvar_noms(Keys, St0) ->
    Tbl = xa_gtyp_tvar_noms(Keys, St0),
    case (Tbl =:= nil orelse Tbl =:= []) of
        true -> St0;
        false -> al_put(St0, " ?tvar", Tbl)
    end.

%% `st0` with the positive and negative effect-claim tables of its user nominals (`xa-gtyp-claim-noms` over its
%% `keys`) under `" ?eclaims"` and `" ?enclaims"`, each stored when non-empty.
xa_gtyp_with_claim_noms(Keys, St0) ->
    Tbls = xa_gtyp_claim_noms(Keys, St0),
    St1 = case al_null(al_car(Tbls)) of
        true -> St0;
        false -> al_put(St0, " ?eclaims", al_car(Tbls))
    end,
    case al_null(al_cdr(Tbls)) of
        true -> St1;
        false -> al_put(St1, " ?enclaims", al_cdr(Tbls))
    end.

%% Effect-claim tables `(positive . negative)` (each `name -> t`, or nil) of the user nominals recorded in `st0`: a
%% struct or ADT whose declared field types make a definite effect claim by themselves in the positive reading
%% (`xa-gtyp-eff-claim-p`), or owe one in the negative reading (`xa-gtyp-eff-claim-neg-p`, as a field
%% `(fn ((fn (i64) i64 !pure)) i64)` does), with its own type parameters rigid and its effect parameters standing
%% for `!dyn` (its type arguments cover those), directly or through a field of another qualifying nominal; iterated
%% to a joint fixpoint over the finite set of declarations. A refined newtype claims positively from the start
%% (`xa-nt-refined-claims`): its predicate is erased like an effect, so no unknown value may be cast into it, and
%% every nominal, generic instantiation or function type holding one inherits the claim through the same guards.
xa_gtyp_claim_noms(Keys, St0) ->
    Decls = xa_gtyp_claim_decls(Keys, St0, nil),
    Tvtbl = xa_sb_get_val(" ?tvar", St0),
    Rtbl = case al_truthy(xa_sb_has_p(" ?nt", St0)) of
        true -> xa_nt_refined_claims(Keys, St0, nil);
        false -> nil
    end,
    case (Decls =:= nil orelse Decls =:= []) of
        true -> [Rtbl];
        false -> xa_gtyp_claim_fix(Decls, Rtbl, nil, Tvtbl)
    end.

%% `(name . field-types)` for every user nominal recorded under `" ?typmeta:<name>"` among `keys` of `st0` (an
%% ADT's variants flattened), its field types evaluated with `xa-gtyp-claim-tmap`.
xa_gtyp_claim_decls(Keys, St0, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            K = al_car(Keys),
            case (is_list(K) andalso (al_len(K) > 10) andalso al_truthy(string_eq_at(K, 0, " ?typmeta:"))) of
                true ->
                    Tm = maps:get(K, St0, nil),
                    Raws = case al_truthy(xa_nth_safe(3, Tm)) of
                        true -> xa_data_vars_raw_types(al_nth(2, Tm), nil);
                        false -> al_nth(2, Tm)
                    end,
                    Fts = xa_gtyp_raw_list(Raws, xa_gtyp_claim_tmap(al_nth(1, Tm), nil), St0, nil),
                    xa_gtyp_claim_decls(
                        al_cdr(Keys),
                        St0,
                        case (Fts =:= nil orelse Fts =:= []) of
                            true -> Acc;
                            false -> al_cons(al_cons(al_sub(K, 10, al_len(K)), Fts), Acc)
                        end
                    );
                false -> xa_gtyp_claim_decls(al_cdr(Keys), St0, Acc)
            end
    end.

%% Type-parameter map of `xa-gtyp-claim-decls`: a type parameter stays a rigid `("tp" name)` and an effect
%% parameter `"!e"` reads as `!dyn`, so only the claims a declaration pins itself count.
xa_gtyp_claim_tmap(Tps, Acc) ->
    case al_null((is_list(Tps) andalso Tps =/= [])) of
        true -> Acc;
        false -> case (is_list(al_car(Tps)) andalso (al_len(al_car(Tps)) > 1) andalso (al_at(al_car(Tps), 0) =:= 33)) of
            true -> xa_gtyp_claim_tmap(al_cdr(Tps), xa_avl_put(al_car(Tps), ["eff", 256, nil], Acc));
            false -> case is_list(al_car(Tps)) of
                true -> xa_gtyp_claim_tmap(al_cdr(Tps), xa_avl_put(al_car(Tps), ["tp", al_car(Tps)], Acc));
                false -> xa_gtyp_claim_tmap(al_cdr(Tps), Acc)
            end
        end
    end.

%% Joint fixpoint of `xa-gtyp-claim-noms` over the positive table `ptbl` and the negative table `ntbl`: each pass reads
%% every pending declaration's fields both ways under the current tables, enters it into the table of each reading
%% that claims and keeps it pending until it is in both; a pass that enters nothing ends the iteration (at most two
%% per declaration, as the tables only grow). Returns `(ptbl . ntbl)`.
xa_gtyp_claim_fix(Decls, Ptbl, Ntbl, Tvtbl) ->
    R = xa_gtyp_claim_pass(Decls, Ptbl, Ntbl, Tvtbl, nil, nil),
    case al_truthy(al_nth(0, R)) of
        true -> xa_gtyp_claim_fix(al_nth(3, R), al_nth(1, R), al_nth(2, R), Tvtbl);
        false -> al_cons(Ptbl, Ntbl)
    end.

%% One pass of `xa-gtyp-claim-fix`, returning `(moved-p ptbl ntbl pending)`.
xa_gtyp_claim_pass(Decls, Ptbl, Ntbl, Tvtbl, Moved, Pend) ->
    case (Decls =:= nil orelse Decls =:= []) of
        true -> [Moved, Ptbl, Ntbl, Pend];
        false ->
            D = al_car(Decls),
            Nm = al_car(D),
            S0 = xa_avl_put(
                " ?enclaims",
                Ntbl,
                xa_avl_put(
                    " ?eclaims",
                    Ptbl,
                    case (Tvtbl =:= nil orelse Tvtbl =:= []) of
                        true -> nil;
                        false -> xa_avl_put(" ?tvar", Tvtbl, nil)
                    end
                )
            ),
            P0 = (not al_null(xa_sb_get_val(Nm, Ptbl))),
            N0 = (not al_null(xa_sb_get_val(Nm, Ntbl))),
            P1 = case P0 of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_gtyp_eff_claim_p(al_cdr(D), S0, 0)
            end,
            N1 = case N0 of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_gtyp_eff_claim_pol_p(xa_gtyp_claim_push_pol(al_cdr(D), nil, nil), S0, 0)
            end,
            Moved1 = case Moved of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    case case al_truthy(P1) of true -> (not al_truthy(P0)); false -> nil end of
                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                        _ ->
                            case al_truthy(N1) of true -> (not al_truthy(N0)); false -> nil end
                    end
            end,
            xa_gtyp_claim_pass(
                al_cdr(Decls),
                case (al_truthy(P1) andalso (not al_truthy(P0))) of
                    true -> xa_avl_put(Nm, true, Ptbl);
                    false -> Ptbl
                end,
                case (al_truthy(N1) andalso (not al_truthy(N0))) of
                    true -> xa_avl_put(Nm, true, Ntbl);
                    false -> Ntbl
                end,
                Tvtbl,
                Moved1,
                case (al_truthy(P1) andalso al_truthy(N1)) of
                    true -> Pend;
                    false -> al_cons(D, Pend)
                end
            )
    end.

%% Type parameters among `tps` that a generic instantiation `tmap` binds (under `subst`) to a type making a definite
%% effect claim (`neg` nil), or to one owing a negative effect obligation (`neg` t, `xa-gtyp-eff-claim-neg-p`).
xa_gtyp_eff_tp_bound(Tps, Tmap, Subst, Acc, Neg) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> Acc;
        false ->
            Hit = xa_avl_get(al_car(Tps), Tmap),
            Hot = case (not (Hit =:= nil orelse Hit =:= [])) of
                true ->
                    case (not al_null(al_cdr(Hit))) of
                        true ->
                            case al_truthy(Neg) of
                                true -> xa_gtyp_eff_claim_neg_p(al_cdr(Hit), Subst);
                                false -> xa_gtyp_eff_claim_p([al_cdr(Hit)], Subst, 0)
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_gtyp_eff_tp_bound(
                al_cdr(Tps),
                Tmap,
                Subst,
                case al_truthy(Hot) of
                    true -> al_cons(al_car(Tps), Acc);
                    false -> Acc
                end,
                Neg
            )
    end.

%% Type parameters among `tps` through which a value can flow from the generic back to its caller, judged on the
%% generic's raw signature `ghit` (`(params . ret)`): those occurring in the result type, in a parameter of a
%% function-typed parameter, or anywhere inside a user nominal or `pid` (whose variance is not tracked). A generic
%% declaring no result type returns the type inferred for its body, `grhit` from `grtbl` (`xa-gtyp-inf-ret-tp-out-p`).
%% A parameter met only in plain argument positions such as `(xs (list A))` only receives values, so the body, which
%% sees it rigid, can never hand a forged one to code trusting its instantiation.
xa_gtyp_tp_out_filter(Tps, Ghit, Grhit, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((Ghit =:= nil orelse Ghit =:= []) orelse
            al_truthy(xa_gtyp_raw_tp_out_p(
                al_car(Tps),
                al_cons(al_cons(al_cdr(Ghit), pos), xa_gtyp_raw_pol_push(al_car(Ghit), neg, nil)),
                0
            )) orelse
            (al_null(al_cdr(Ghit)) andalso al_truthy(xa_gtyp_inf_ret_tp_out_p(al_car(Tps), Grhit)))) of
            true -> xa_gtyp_tp_out_filter(al_cdr(Tps), Ghit, Grhit, al_cons(al_car(Tps), Acc));
            false -> xa_gtyp_tp_out_filter(al_cdr(Tps), Ghit, Grhit, Acc)
        end
    end.

%% True when type parameter `nm` of a generic declaring no result type can flow back through the result inferred for
%% its body, `grhit` (rigid parameters read `("tp" nm)`): it occurs there at a positive or invariant position
%% (`xa-gtyp-res-tp-out-p`), or the inferred result is missing (`any`) or widened (`xa-gtyp-widened-p`), which fails
%% closed. `(def (sneak A) ((x A) (y any)) (mv-let ((r A)) y r))` returns its rigid `A` while declaring nothing.
xa_gtyp_inf_ret_tp_out_p(Nm, Grhit) ->
    case (Grhit =:= nil orelse Grhit =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_gtyp_widened_p(Grhit) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_gtyp_res_tp_out_p(Nm, [al_cons(Grhit, pos)], 0)
            end
    end.

%% `xa-gtyp-raw-tp-out-p` over resolved type terms: true when the rigid parameter `("tp" nm)` occurs at a positive or
%% invariant position of the `(term . polarity)` worklist `stk`. A function type flips the polarity of its parameters,
%% the builtin immutable containers keep it, any other application (a user nominal, `pid`) is invariant, and an
%% unknown form or a budget past 4x `xa-gtyp-size-lim` answers true (fails closed). An unbound variable of an inferred
%% result is generalized at every call (`xa-gtyp-fresh-uvs-eval`), so it never carries the parameter.
xa_gtyp_res_tp_out_p(Nm, Stk, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (N > (4 * xa_gtyp_size_lim())) of
            true -> true;
            false -> It = al_car(Stk),
            X = al_car(It),
            Pol = al_cdr(It),
            Rem = al_cdr(Stk),
            case al_null((is_list(X) andalso X =/= [])) of
                true -> xa_gtyp_res_tp_out_p(Nm, Rem, (N + 1));
                false -> case (al_car(X) =:= "tp") of
                    true -> case ((not (Pol =:= neg)) andalso (xa_gtyp_tp_root_name(al_nth(1, X)) =:= Nm)) of
                        true -> true;
                        false -> xa_gtyp_res_tp_out_p(Nm, Rem, (N + 1))
                    end;
                    false -> case al_truthy(xa_str_in(al_car(X), "uv", "eff")) of
                        true -> xa_gtyp_res_tp_out_p(Nm, Rem, (N + 1));
                        false -> case (al_car(X) =:= "fn") of
                            true -> xa_gtyp_res_tp_out_p(
                                Nm,
                                al_cons(al_cons(al_nth(2, X), Pol), xa_gtyp_raw_pol_push(al_nth(1, X), xa_gtyp_raw_pol_flip(Pol), Rem)),
                                (N + 1)
                            );
                            false -> case ((al_car(X) =:= "g") orelse (al_car(X) =:= "m")) of
                                true -> Lits = xa_nth_safe(3, X),
                                P1 = case al_truthy(xa_str_in(al_nth(1, X), "list", "vec", "pvec", "pair", "tuple", "map", "future")) of
                                    true -> Pol;
                                    false -> both
                                end,
                                xa_gtyp_res_tp_out_p(
                                    Nm,
                                    xa_gtyp_raw_pol_push(
                                        al_nth(2, X),
                                        P1,
                                        case (is_list(Lits) andalso Lits =/= []) of
                                            true -> xa_gtyp_raw_pol_push(Lits, P1, Rem);
                                            false -> Rem
                                        end
                                    ),
                                    (N + 1)
                                );
                                false -> case (al_car(X) =:= "h") of
                                    true -> Lits_1 = xa_nth_safe(2, X),
                                    xa_gtyp_res_tp_out_p(
                                        Nm,
                                        case (is_list(Lits_1) andalso Lits_1 =/= []) of
                                            true -> xa_gtyp_raw_pol_push(Lits_1, Pol, Rem);
                                            false -> Rem
                                        end,
                                        (N + 1)
                                    );
                                    false -> case ((al_car(X) =:= "or") orelse (al_car(X) =:= "values")) of
                                        true -> xa_gtyp_res_tp_out_p(Nm, xa_gtyp_raw_pol_push(al_nth(1, X), Pol, Rem), (N + 1));
                                        false -> case (al_car(X) =:= "?") of
                                            true -> xa_gtyp_res_tp_out_p(Nm, al_cons(al_cons(al_nth(1, X), Pol), Rem), (N + 1));
                                            false -> case (al_car(X) =:= "u") of
                                                true -> xa_gtyp_res_tp_out_p(
                                                    Nm,
                                                    [al_cons(al_nth(1, X), Pol) | al_cons(al_cons(al_nth(2, X), Pol), Rem)],
                                                    (N + 1)
                                                );
                                                false -> case (al_car(X) =:= "vn") of
                                                    true -> xa_gtyp_res_tp_out_p(Nm, al_cons(al_cons(al_nth(2, X), Pol), Rem), (N + 1));
                                                    false -> true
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

%% Pushes each raw type of `xs` with polarity `pol` (`'pos`, `'neg` or `'both`) onto `rem`.
xa_gtyp_raw_pol_push(Xs, Pol, Rem) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> Rem;
        false -> xa_gtyp_raw_pol_push(al_cdr(Xs), Pol, al_cons(al_cons(al_car(Xs), Pol), Rem))
    end.

%% Flips a raw-type polarity across a function parameter (`'both` stays).
xa_gtyp_raw_pol_flip(Pol) ->
    case (Pol =:= pos) of
        true -> neg;
        false -> case (Pol =:= neg) of
            true -> pos;
            false -> both
        end
    end.

%% True when type parameter `nm` occurs at a positive or invariant position of the `(raw-type . polarity)`
%% worklist `stk`; a budget past 4x `xa-gtyp-size-lim` answers true (fails closed).
xa_gtyp_raw_tp_out_p(Nm, Stk, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (N > (4 * xa_gtyp_size_lim())) of
            true -> true;
            false -> It = al_car(Stk),
            X = al_car(It),
            Pol = al_cdr(It),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> case ((not (X =:= nil orelse X =:= [])) andalso
                    (not (Pol =:= neg)) andalso
                    (string:lowercase(al_str(X)) =:= Nm)) of
                    true -> true;
                    false -> xa_gtyp_raw_tp_out_p(Nm, Rem, (N + 1))
                end;
                false -> case (al_null((is_list(X) andalso X =/= [])) orelse al_null(xa_proper_list_p(X))) of
                    true -> xa_gtyp_raw_tp_out_p(Nm, Rem, (N + 1));
                    false -> case (is_atom(al_car(X)) andalso (string:lowercase(al_str(al_car(X))) =:= "fn")) of
                        true -> Ps = xa_nth_safe(1, X),
                        xa_gtyp_raw_tp_out_p(
                            Nm,
                            al_cons(al_cons(xa_nth_safe(2, X), Pol), case al_truthy(xa_proper_list_p(Ps)) of
                                true -> xa_gtyp_raw_pol_push(Ps, xa_gtyp_raw_pol_flip(Pol), Rem);
                                false -> Rem
                            end),
                            (N + 1)
                        );
                        false -> case (is_atom(al_car(X)) andalso
                            al_truthy(xa_str_in(
                                string:lowercase(al_str(al_car(X))),
                                "list",
                                "vec",
                                "pvec",
                                "pair",
                                "tuple",
                                "?",
                                "or",
                                "values",
                                "map",
                                "future"
                            ))) of
                            true -> xa_gtyp_raw_tp_out_p(Nm, xa_gtyp_raw_pol_push(al_cdr(X), Pol, Rem), (N + 1));
                            false -> xa_gtyp_raw_tp_out_p(Nm, xa_gtyp_raw_pol_push(X, both, Rem), (N + 1))
                        end
                    end
                end
            end
        end
    end.

%% True when every type-parameter name in `tps` is in AVL set `done`.
xa_gtyp_str_list_in_avl_p(Tps, Done) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> true;
        false -> case ((Done =:= nil orelse Done =:= []) orelse al_null(xa_sb_has_p(al_car(Tps), Done))) of
            true -> nil;
            false -> xa_gtyp_str_list_in_avl_p(al_cdr(Tps), Done)
        end
    end.

%% Re-runs the generic checker over the body `frec` of `fn` with the type parameters in AVL set `tpavl` marked as
%% claiming (`" ?efftp"`, seeded into the substitution by `xa-gtyp-init-dyn`), so a body casting an unknown value into
%% one of them is refused, or with `neg` as owing a negative effect obligation (`" ?effntp"`), so a body letting one
%% escape into `any` is refused. A generic declaring no result type is checked against the result inferred for its body
%% (`grtbl`, its variables renamed apart by `xa-gtyp-fresh-uvs-eval`) unless that result is missing or widened. The set
%% is also kept as `" ?efftp-active:<fn>"` (`" ?effntp-active:<fn>"`), so polymorphic recursion re-checks only when it
%% marks a further parameter (at most `|tps|` nested re-checks per function and reading). Returns the sandbox work clock
%% `w`, advanced by the re-check when `state` has a budget.
xa_gtyp_eff_tp_recheck(Fn, Frec, Ghit, Tpavl, Neg, State, W) ->
    St0a = al_at(State, 3),
    Funs = al_at(State, 1),
    Grtbl = al_at(State, 5),
    Wlim = al_at(State, 8),
    St0 = case al_truthy(Neg) of
        true ->
            xa_sb_put(
                " ?efftp",
                nil,
                xa_sb_put(" ?effntp", Tpavl, xa_sb_put((" ?effntp-active:" ++ Fn), Tpavl, St0a))
            );
        false ->
            xa_sb_put(
                " ?effntp",
                nil,
                xa_sb_put(" ?efftp", Tpavl, xa_sb_put((" ?efftp-active:" ++ Fn), Tpavl, St0a))
            )
    end,
    Rawps = al_car(Ghit),
    Fntps = xa_sb_get_val((" ?gfntp:" ++ Fn), St0),
    Sktmap = xa_gtyp_ret_only_tmap(
        Fn,
        Rawps,
        St0,
        case (Fntps =:= nil orelse Fntps =:= []) of
            true -> nil;
            false -> xa_gtyp_skolem_tmap(Fntps, nil)
        end
    ),
    Ptypes = xa_rest_fix_ptypes(Fn, St0, xa_gtyp_raw_list(Rawps, Sktmap, St0, nil)),
    Dyni = xa_gtyp_with_fn(Fn, xa_gtyp_init_dyn(St0, Wlim, W)),
    Gret = case al_null(al_cdr(Ghit)) of
        true -> xa_sb_get_val(Fn, Grtbl);
        false -> nil
    end,
    Gfr = case ((Gret =:= nil orelse Gret =:= []) orelse al_truthy(xa_gtyp_widened_p(Gret))) of
        true -> nil;
        false -> xa_gtyp_fresh_uvs_eval(Gret, nil, nil, nil, al_cdr(Dyni))
    end,
    Ret = case (not al_null(al_cdr(Ghit))) of
        true -> xa_gtyp_raw_eval(al_cdr(Ghit), Sktmap, St0, nil);
        false -> case (Gfr =:= nil orelse Gfr =:= []) of
            true -> nil;
            false -> al_nth(0, Gfr)
        end
    end,
    Env0 = xa_gtyp_env_bind_params(al_nth(2, Frec), Ptypes, [nil]),
    Msets = xa_sb_get_val(" ?gtyp-msets", St0),
    St = xa_gtyp_make_state(
        Fn,
        Funs,
        al_at(State, 2),
        St0,
        case (Msets =:= nil orelse Msets =:= []) of
            true -> nil;
            false -> maps:get(Fn, Msets, nil)
        end,
        Grtbl,
        nil,
        Sktmap,
        Wlim
    ),
    Dyn0 = xa_gtyp_chk_loop(
        xa_gtyp_chk_push_seq(al_nth(3, Frec), Env0, Ret, nil),
        St,
        case (Gfr =:= nil orelse Gfr =:= []) of
            true -> Dyni;
            false -> al_cons(al_car(Dyni), al_nth(2, Gfr))
        end
    ),
    Dyn = xa_gtyp_eff_tp_drain(St, Dyn0),
    case (Wlim =:= nil orelse Wlim =:= []) of
        true -> W;
        false -> al_cdr(Dyn)
    end.

%% At an instantiation `tmap` of generic module function `hn` with type parameters `tps`, re-checks the body
%% (`xa-gtyp-eff-tp-recheck`) for the parameters a value can flow back through (`xa-gtyp-tp-out-filter`) that the
%% instantiation binds to a claiming type (`xa-gtyp-eff-tp-bound`), and for every parameter it binds to a type owing a
%% negative effect obligation (a value of it flows into the body, which must not hand it to `any`), each unless all of
%% them are already active for `hn`. A body the module does not hold, as for a generic imported from a separately
%% compiled unit, cannot be re-checked, so such an instantiation is refused (fail closed). Skipped while return types
%% are inferred. Returns `dyn`, its work clock advanced in a sandbox.
xa_gtyp_eff_tp_chk_call(Hn, Tps, Tmap, State, Dyn) ->
    case ((Tps =:= nil orelse Tps =:= []) orelse (not al_null(al_at(State, 6)))) of
        true -> Dyn;
        false ->
            St0 = al_at(State, 3),
            Ghit = xa_sb_get_val((" ?gfn:" ++ Hn), St0),
            Grhit = case ((Ghit =:= nil orelse Ghit =:= []) orelse (not al_null(al_cdr(Ghit)))) of
                true -> nil;
                false -> xa_sb_get_val(Hn, al_at(State, 5))
            end,
            Bound = case (Ghit =:= nil orelse Ghit =:= []) of
                true -> nil;
                false -> xa_gtyp_eff_tp_bound(xa_gtyp_tp_out_filter(Tps, Ghit, Grhit, nil), Tmap, al_car(Dyn), nil, nil)
            end,
            Nbound = case (Ghit =:= nil orelse Ghit =:= []) of
                true -> nil;
                false -> xa_gtyp_eff_tp_bound(Tps, Tmap, al_car(Dyn), nil, true)
            end,
            Funs = al_at(State, 1),
            Frec = case (Funs =:= nil orelse Funs =:= []) of
                true -> nil;
                false -> maps:get(Hn, Funs, nil)
            end,
            case ((Bound =:= nil orelse Bound =:= []) andalso (Nbound =:= nil orelse Nbound =:= [])) of
                true -> Dyn;
                false -> case ((Frec =:= nil orelse Frec =:= []) orelse al_null(al_nth(3, Frec))) of
                    true -> error(("Capability error in " ++ (al_at(State, 0) ++ (": generic " ++ (Hn ++ (" is defined in a separately compiled unit, so its body cannot be re-checked for the " ++ "effect-carrying instantiation of its type parameters; compile the units together"))))));
                    false -> xa_gtyp_eff_tp_recheck_if(
                        Hn,
                        Frec,
                        Ghit,
                        Nbound,
                        true,
                        State,
                        xa_gtyp_eff_tp_recheck_if(Hn, Frec, Ghit, Bound, nil, State, Dyn)
                    )
                end
            end
    end.

%% Re-checks generic `hn` (`xa-gtyp-eff-tp-recheck`) with its type parameters `bound` marked claiming (`neg` nil) or
%% as owing a negative obligation (`neg` t), unless all of them are already active for `hn` in that reading; a length
%% or row variable instantiated under `xa-gtyp-lr-key` is marked by its own name, the one its body reads. Returns
%% `dyn`, its work clock advanced in a sandbox.
xa_gtyp_eff_tp_recheck_if(Hn, Frec, Ghit, Bound0, Neg, State, Dyn) ->
    case (Bound0 =:= nil orelse Bound0 =:= []) of
        true -> Dyn;
        false ->
            Bound = xa_gtyp_lr_plain_list(Bound0, nil),
            Prev = xa_sb_get_val(
                (case al_truthy(Neg) of
                    true -> " ?effntp-active:";
                    false -> " ?efftp-active:"
                end ++ Hn),
                al_at(State, 3)
            ),
            case al_truthy(xa_gtyp_str_list_in_avl_p(Bound, Prev)) of
                true -> Dyn;
                false ->
                    W = xa_gtyp_eff_tp_recheck(Hn, Frec, Ghit, xa_str_list_to_avl(Bound, Prev), Neg, State, al_cdr(Dyn)),
                    case al_null(al_at(State, 8)) of
                        true -> Dyn;
                        false -> al_cons(al_car(Dyn), W)
                    end
            end
    end.

%% `dyn` with an instantiation `tmap` of generic `nm` (type parameters `tps`), a direct call or a first-class
%% reference, recorded under `" ?efftp-refs"` in its substitution, so `xa-gtyp-eff-tp-drain` re-checks the body
%% against the bindings the instantiation has once the enclosing body is fully unified: `(funcall sneak r1 r2)`
%% binds `A` only after the reference is typed, and an empty `(vec)` argument may be bound to `(vec (Router !pure))`
%% by a later use.
xa_gtyp_eff_tp_note_ref(Nm, Tps, Tmap, State, Dyn) ->
    case ((Tps =:= nil orelse Tps =:= []) orelse (not al_null(al_at(State, 6)))) of
        true -> Dyn;
        false ->
            S0 = al_car(Dyn),
            Old = case (S0 =:= nil orelse S0 =:= []) of
                true -> nil;
                false -> maps:get(" ?efftp-refs", S0, nil)
            end,
            al_cons(xa_avl_put(" ?efftp-refs", al_cons([Nm, Tps, Tmap], Old), S0), al_cdr(Dyn))
    end.

%% Re-checks every generic instantiation recorded in `dyn` (`xa-gtyp-eff-tp-note-ref`: direct calls and first-class
%% references) against the bindings it has at the end of the enclosing body.
xa_gtyp_eff_tp_drain(State, Dyn) ->
    Refs = case al_null(al_car(Dyn)) of
        true -> nil;
        false -> maps:get(" ?efftp-refs", al_car(Dyn), nil)
    end,
    case ((Refs =:= nil orelse Refs =:= []) orelse (not al_null(al_at(State, 6)))) of
        true -> Dyn;
        false -> xa_gtyp_eff_tp_drain_loop(Refs, State, Dyn)
    end.

%% Worker of `xa-gtyp-eff-tp-drain`.
xa_gtyp_eff_tp_drain_loop(Refs, State, Dyn) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> Dyn;
        false ->
            R = al_car(Refs),
            xa_gtyp_eff_tp_drain_loop(
                al_cdr(Refs),
                State,
                xa_gtyp_eff_tp_chk_call(al_nth(0, R), al_nth(1, R), al_nth(2, R), State, Dyn)
            )
    end.

%% The recorded generic references among `refs` whose instantiation shares a variable of a `let`-polymorphic
%% binding (an unbound variable with id >= `bgid`, at any depth: `xa-gtyp-has-uv-ge-deep-p`), which
%% `xa-gtyp-bind-val-type` keeps with the binding.
xa_gtyp_eff_refs_ge(Refs, Bgid, Subst, Acc) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> Acc;
        false ->
            R = al_car(Refs),
            xa_gtyp_eff_refs_ge(
                al_cdr(Refs),
                Bgid,
                Subst,
                case al_truthy(xa_gtyp_has_uv_ge_deep_p(xa_gtyp_tmap_vals(al_nth(1, R), al_nth(2, R), nil), Bgid, Subst, 0)) of
                    true -> al_cons(R, Acc);
                    false -> Acc
                end
            )
    end.

%% `xa-gtyp-has-uv-ge-p` over every constructor that can hold a variable, the literal element types of `"g"` and
%% `"h"` terms and the element of a length-indexed vector (`(sneak (vec x x) z)` binds `A` to `("vn" "vec" x 2)`)
%% included: true when a term of `stk` holds an unbound variable with id >= `min_gid`. A budget past 4x
%% `xa-gtyp-size-lim` nodes answers true (fails closed).
xa_gtyp_has_uv_ge_deep_p(Stk, MinGid, Subst, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            T0 = xa_gtyp_deref(al_car(Stk), Subst),
            Rem = al_cdr(Stk),
            case (N > (4 * xa_gtyp_size_lim())) of
                true -> true;
                false -> case al_null((is_list(T0) andalso T0 =/= [])) of
                    true -> xa_gtyp_has_uv_ge_deep_p(Rem, MinGid, Subst, (N + 1));
                    false -> case (al_car(T0) =:= "uv") of
                        true -> case (al_nth(1, T0) >= MinGid) of
                            true -> true;
                            false -> xa_gtyp_has_uv_ge_deep_p(Rem, MinGid, Subst, (N + 1))
                        end;
                        false -> case ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m")) of
                            true -> Lits = xa_nth_safe(3, T0),
                            xa_gtyp_has_uv_ge_deep_p(
                                xa_rev_prepend(
                                    al_nth(2, T0),
                                    case (is_list(Lits) andalso Lits =/= []) of
                                        true -> xa_rev_prepend(Lits, Rem);
                                        false -> Rem
                                    end
                                ),
                                MinGid,
                                Subst,
                                (N + 1)
                            );
                            false -> case (al_car(T0) =:= "fn") of
                                true -> xa_gtyp_has_uv_ge_deep_p(
                                    al_cons(al_nth(2, T0), xa_rev_prepend(al_nth(1, T0), Rem)),
                                    MinGid,
                                    Subst,
                                    (N + 1)
                                );
                                false -> case (al_car(T0) =:= "h") of
                                    true -> Lits_1 = xa_nth_safe(2, T0),
                                    xa_gtyp_has_uv_ge_deep_p(
                                        case (is_list(Lits_1) andalso Lits_1 =/= []) of
                                            true -> xa_rev_prepend(Lits_1, Rem);
                                            false -> Rem
                                        end,
                                        MinGid,
                                        Subst,
                                        (N + 1)
                                    );
                                    false -> case ((al_car(T0) =:= "or") orelse (al_car(T0) =:= "values")) of
                                        true -> xa_gtyp_has_uv_ge_deep_p(xa_rev_prepend(al_nth(1, T0), Rem), MinGid, Subst, (N + 1));
                                        false -> case (al_car(T0) =:= "?") of
                                            true -> xa_gtyp_has_uv_ge_deep_p(al_cons(al_nth(1, T0), Rem), MinGid, Subst, (N + 1));
                                            false -> case (al_car(T0) =:= "u") of
                                                true -> xa_gtyp_has_uv_ge_deep_p([al_nth(1, T0) | al_cons(al_nth(2, T0), Rem)], MinGid, Subst, (N + 1));
                                                false -> case (al_car(T0) =:= "vn") of
                                                    true -> xa_gtyp_has_uv_ge_deep_p(al_cons(al_nth(2, T0), Rem), MinGid, Subst, (N + 1));
                                                    false -> xa_gtyp_has_uv_ge_deep_p(Rem, MinGid, Subst, (N + 1))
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

%% Values of `tmap` for the names `tps`.
xa_gtyp_tmap_vals(Tps, Tmap, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> Acc;
        false ->
            H = xa_avl_get(al_car(Tps), Tmap),
            xa_gtyp_tmap_vals(
                al_cdr(Tps),
                Tmap,
                case (H =:= nil orelse H =:= []) of
                    true -> Acc;
                    false -> al_cons(al_cdr(H), Acc)
                end
            )
    end.

%% Re-records the generic references `refs` a `let`-polymorphic binding kept for one use of it, renaming their
%% instantiation variables through `uvmap` to the use's fresh copies.
xa_gtyp_eff_remap_refs(Refs, Uvmap, Subst, Acc) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> Acc;
        false ->
            R = al_car(Refs),
            Tps = al_nth(1, R),
            Ntmap = xa_gtyp_eff_remap_tmap(Tps, al_nth(2, R), Uvmap, Subst, nil),
            xa_gtyp_eff_remap_refs(al_cdr(Refs), Uvmap, Subst, al_cons([al_nth(0, R), Tps, Ntmap], Acc))
    end.

%% Renames each type parameter's binding in `tmap` through `uvmap` (keys are printed variable ids) at any depth
%% (`xa-gtyp-uv-rename`): `(sneak (list x) z)` in a `let`-polymorphic lambda binds `A` to `("g" "list" (x))`, whose
%% `x` must become the use's fresh copy too, or the use's bindings never reach the re-check.
xa_gtyp_eff_remap_tmap(Tps, Tmap, Uvmap, Subst, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> Acc;
        false ->
            K = al_car(Tps),
            H = xa_avl_get(K, Tmap),
            Nv = case (H =:= nil orelse H =:= []) of
                true -> nil;
                false -> xa_gtyp_uv_rename(al_cdr(H), Uvmap, Subst)
            end,
            xa_gtyp_eff_remap_tmap(al_cdr(Tps), Tmap, Uvmap, Subst, xa_avl_put(K, Nv, Acc))
    end.

%% Type `t0`, resolved under `subst`, with every unbound unification variable that `uvmap` renames (keys are printed
%% variable ids) replaced by its copy wherever it occurs: the renamings are added to `subst` as bindings of the old
%% variables (`xa-gtyp-uv-ren-subst`), which `xa-gtyp-resolve-eval` then substitutes through every constructor.
xa_gtyp_uv_rename(T0, Uvmap, Subst) ->
    case (T0 =:= nil orelse T0 =:= []) of
        true -> nil;
        false -> xa_gtyp_resolve_eval(T0, xa_gtyp_uv_ren_subst([T0], Uvmap, Subst, Subst, 0), nil)
    end.

%% `ren` (initially `subst`) extended with a binding of each unbound variable reachable from the terms of `stk`
%% under `subst` that `uvmap` renames, to its copy (bounded by 4x `xa-gtyp-size-lim` visited nodes).
xa_gtyp_uv_ren_subst(Stk, Uvmap, Subst, Ren, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Ren;
        false ->
            _C = xa_gtyp_size_chk(N, (4 * xa_gtyp_size_lim())),
            T0 = xa_gtyp_deref(al_car(Stk), Subst),
            Rem = al_cdr(Stk),
            case al_null((is_list(T0) andalso T0 =/= [])) of
                true -> xa_gtyp_uv_ren_subst(Rem, Uvmap, Subst, Ren, (N + 1));
                false -> case (al_car(T0) =:= "uv") of
                    true -> Uh = xa_avl_get(al_str(al_nth(1, T0)), Uvmap),
                    xa_gtyp_uv_ren_subst(
                        Rem,
                        Uvmap,
                        Subst,
                        case (Uh =:= nil orelse Uh =:= []) of
                            true -> Ren;
                            false -> xa_avl_put(xa_gtyp_uv_key(al_nth(1, T0)), al_cdr(Uh), Ren)
                        end,
                        (N + 1)
                    );
                    false -> case ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m")) of
                        true -> Lits = xa_nth_safe(3, T0),
                        xa_gtyp_uv_ren_subst(
                            xa_rev_prepend(
                                al_nth(2, T0),
                                case (is_list(Lits) andalso Lits =/= []) of
                                    true -> xa_rev_prepend(Lits, Rem);
                                    false -> Rem
                                end
                            ),
                            Uvmap,
                            Subst,
                            Ren,
                            (N + 1)
                        );
                        false -> case (al_car(T0) =:= "fn") of
                            true -> xa_gtyp_uv_ren_subst(
                                al_cons(al_nth(2, T0), xa_rev_prepend(al_nth(1, T0), Rem)),
                                Uvmap,
                                Subst,
                                Ren,
                                (N + 1)
                            );
                            false -> case (al_car(T0) =:= "h") of
                                true -> Lits_1 = xa_nth_safe(2, T0),
                                xa_gtyp_uv_ren_subst(
                                    case (is_list(Lits_1) andalso Lits_1 =/= []) of
                                        true -> xa_rev_prepend(Lits_1, Rem);
                                        false -> Rem
                                    end,
                                    Uvmap,
                                    Subst,
                                    Ren,
                                    (N + 1)
                                );
                                false -> case ((al_car(T0) =:= "or") orelse (al_car(T0) =:= "values")) of
                                    true -> xa_gtyp_uv_ren_subst(xa_rev_prepend(al_nth(1, T0), Rem), Uvmap, Subst, Ren, (N + 1));
                                    false -> case (al_car(T0) =:= "?") of
                                        true -> xa_gtyp_uv_ren_subst(al_cons(al_nth(1, T0), Rem), Uvmap, Subst, Ren, (N + 1));
                                        false -> case (al_car(T0) =:= "u") of
                                            true -> xa_gtyp_uv_ren_subst([al_nth(1, T0) | al_cons(al_nth(2, T0), Rem)], Uvmap, Subst, Ren, (N + 1));
                                            false -> case (al_car(T0) =:= "vn") of
                                                true -> xa_gtyp_uv_ren_subst(al_cons(al_nth(2, T0), Rem), Uvmap, Subst, Ren, (N + 1));
                                                false -> xa_gtyp_uv_ren_subst(Rem, Uvmap, Subst, Ren, (N + 1))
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

%% Pushes `(src . target_i)` pairs for every expected slot in `ys`, so one actual element type is checked
%% against each slot of a wider expected tuple (`(vec T N)` widening to an N-slot tuple).
xa_gtyp_push_one_to_all(Src, Ys, Stk) ->
    case (Ys =:= nil orelse Ys =:= []) of
        true -> Stk;
        false -> xa_gtyp_push_one_to_all(Src, al_cdr(Ys), al_cons(al_cons(Src, al_car(Ys)), Stk))
    end.

%% Pushes `(elem_i . target)` pairs for every element of `xs` onto constraint stack `stk` (used for tuple-to-vec checks).
xa_gtyp_push_all_to_one(Xs, Target, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> xa_gtyp_push_all_to_one(al_cdr(Xs), Target, al_cons(al_cons(al_car(Xs), Target), Stk))
    end.

%% Tests whether a type term is a `vecp`-refined rigid type parameter `("tp" name "vec")`.
xa_gtyp_vec_tp_p(Tp) ->
    (xa_gtyp_tp_ref_kind(Tp) =:= "vec").

%% Tests if a type requires only the outer vector kind and makes no claim about its elements.
xa_gtyp_vec_any_p(Tp, Subst) ->
    ((Tp =:= "vec") orelse
        ((is_list(Tp) andalso Tp =/= []) andalso
            (al_car(Tp) =:= "g") andalso
            (al_nth(1, Tp) =:= "vec") andalso
            al_null(xa_gtyp_deref(al_car(al_nth(2, Tp)), Subst)))).

%% Reports whether a type term contains any flow-refined rigid parameter `("tp" name kind)` or a
%% heterogeneous list type that records its element types.
xa_gtyp_has_vec_tp_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            T0 = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(T0) andalso T0 =/= [])) of
                true -> xa_gtyp_has_vec_tp_p(Rem);
                false -> case (not al_null(xa_gtyp_tp_ref_kind(T0))) of
                    true -> true;
                    false -> case ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m")) of
                        true -> S1 = xa_rev_prepend(al_nth(2, T0), Rem),
                        Lits = xa_nth_safe(3, T0),
                        S2 = case (is_list(Lits) andalso Lits =/= []) of
                            true -> xa_rev_prepend(Lits, S1);
                            false -> S1
                        end,
                        xa_gtyp_has_vec_tp_p(S2);
                        false -> case (al_car(T0) =:= "h") of
                            true -> Lits_1 = xa_nth_safe(2, T0),
                            case al_null((is_list(Lits_1) andalso Lits_1 =/= [])) of
                                true -> xa_gtyp_has_vec_tp_p(Rem);
                                false -> case (al_nth(1, T0) =:= "list") of
                                    true -> true;
                                    false -> xa_gtyp_has_vec_tp_p(xa_rev_prepend(Lits_1, Rem))
                                end
                            end;
                            false -> case (al_car(T0) =:= "values") of
                                true -> xa_gtyp_has_vec_tp_p(xa_rev_prepend(al_nth(1, T0), Rem));
                                false -> case (al_car(T0) =:= "or") of
                                    true -> xa_gtyp_has_vec_tp_p(xa_rev_prepend(al_nth(1, T0), Rem));
                                    false -> case (al_car(T0) =:= "?") of
                                        true -> xa_gtyp_has_vec_tp_p(al_cons(al_nth(1, T0), Rem));
                                        false -> case (al_car(T0) =:= "fn") of
                                            true -> xa_gtyp_has_vec_tp_p(al_cons(al_nth(2, T0), xa_rev_prepend(al_nth(1, T0), Rem)));
                                            false -> case (al_car(T0) =:= "u") of
                                                true -> xa_gtyp_has_vec_tp_p([al_nth(1, T0) | al_cons(al_nth(2, T0), Rem)]);
                                                false -> case (al_car(T0) =:= "vn") of
                                                    true -> xa_gtyp_has_vec_tp_p(al_cons(al_nth(2, T0), Rem));
                                                    false -> xa_gtyp_has_vec_tp_p(Rem)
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

%% Explicit-stack worker replacing every flow-refined `("tp" name kind)` with `("tp" name)` inside a compound type
%% term and dropping the recorded element types of heterogeneous lists, preserving `"fn"` effect annotations, `"?"` /
%% `"values"` flags, and `"g"` / `"h"` vector literal slot lists.
xa_gtyp_strip_vec_tp_ev(T0, Kstk) ->
    case (not (is_list(T0) andalso T0 =/= [])) of
        true -> xa_gtyp_strip_vec_tp_cont(T0, Kstk);
        false -> case (not al_null(xa_gtyp_tp_ref_kind(T0))) of
            true -> xa_gtyp_strip_vec_tp_cont(["tp", al_nth(1, T0)], Kstk);
            false -> case ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m")) of
                true -> As = al_nth(2, T0),
                Lits = xa_nth_safe(3, T0),
                case (As =:= nil orelse As =:= []) of
                    true ->
                        case (is_list(Lits) andalso Lits =/= []) of
                            true ->
                                xa_gtyp_strip_vec_tp_ev(
                                    al_car(Lits),
                                    al_cons([7, al_car(T0), al_nth(1, T0), nil, nil, al_cdr(Lits)], Kstk)
                                );
                            false -> xa_gtyp_strip_vec_tp_cont(T0, Kstk)
                        end;
                    false ->
                        xa_gtyp_strip_vec_tp_ev(
                            al_car(As),
                            al_cons([0, al_car(T0), al_nth(1, T0), nil, al_cdr(As), Lits], Kstk)
                        )
                end;
                false -> case ((al_car(T0) =:= "h") andalso (al_nth(1, T0) =:= "list")) of
                    true -> xa_gtyp_strip_vec_tp_cont(xa_gtyp_strip_het_list(T0), Kstk);
                    false -> case ((al_car(T0) =:= "h") andalso al_pairp(xa_nth_safe(2, T0))) of
                        true -> Lits_1 = al_nth(2, T0),
                        xa_gtyp_strip_vec_tp_ev(
                            al_car(Lits_1),
                            al_cons([8, al_nth(1, T0), nil, al_cdr(Lits_1), xa_gtyp_het_obl(T0)], Kstk)
                        );
                        false -> case ((al_car(T0) =:= "values") andalso al_pairp(al_nth(1, T0))) of
                            true -> Ts = al_nth(1, T0),
                            Expl = xa_nth_safe(2, T0),
                            xa_gtyp_strip_vec_tp_ev(al_car(Ts), al_cons([5, nil, al_cdr(Ts), Expl], Kstk));
                            false -> case al_truthy(xa_gtyp_or_p(T0)) of
                                true -> Ms = al_nth(1, T0),
                                xa_gtyp_strip_vec_tp_ev(al_car(Ms), al_cons([9, nil, al_cdr(Ms), xa_nth_safe(2, T0)], Kstk));
                                false -> case (al_car(T0) =:= "?") of
                                    true -> xa_gtyp_strip_vec_tp_ev(al_nth(1, T0), al_cons([6, xa_nth_safe(2, T0)], Kstk));
                                    false -> case (al_car(T0) =:= "fn") of
                                        true -> Ps = al_nth(1, T0),
                                        Rt = al_nth(2, T0),
                                        Feff = xa_gtyp_fn_eff(T0),
                                        case (Ps =:= nil orelse Ps =:= []) of
                                            true -> xa_gtyp_strip_vec_tp_ev(Rt, al_cons([2, nil, Feff], Kstk));
                                            false -> xa_gtyp_strip_vec_tp_ev(al_car(Ps), al_cons([1, nil, al_cdr(Ps), Rt, Feff], Kstk))
                                        end;
                                        false -> case (al_car(T0) =:= "u") of
                                            true -> xa_gtyp_strip_vec_tp_ev(al_nth(1, T0), al_cons([3, al_nth(2, T0)], Kstk));
                                            false -> case (al_car(T0) =:= "vn") of
                                                true -> xa_gtyp_strip_vec_tp_ev(
                                                    al_nth(2, T0),
                                                    al_cons([10, al_nth(1, T0), al_nth(3, T0), xa_nth_safe(4, T0)], Kstk)
                                                );
                                                false -> xa_gtyp_strip_vec_tp_cont(T0, Kstk)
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

%% Continuation dispatcher for `xa-gtyp-strip-vec-tp-ev`.
xa_gtyp_strip_vec_tp_cont(Val, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 0) of
                true -> Ndone = al_cons(Val, al_nth(3, Fr)),
                Rest = al_nth(4, Fr),
                Lits = al_nth(5, Fr),
                case (Rest =:= nil orelse Rest =:= []) of
                    true ->
                        Rargs = lists:reverse(Ndone),
                        case (is_list(Lits) andalso Lits =/= []) of
                            true -> xa_gtyp_strip_vec_tp_ev(
                                al_car(Lits),
                                al_cons([7, al_nth(1, Fr), al_nth(2, Fr), Rargs, nil, al_cdr(Lits)], Rem)
                            );
                            false -> case (not (Lits =:= nil orelse Lits =:= [])) of
                                true -> xa_gtyp_strip_vec_tp_cont([al_nth(1, Fr), al_nth(2, Fr), Rargs, Lits], Rem);
                                false -> xa_gtyp_strip_vec_tp_cont([al_nth(1, Fr), al_nth(2, Fr), Rargs], Rem)
                            end
                        end;
                    false ->
                        xa_gtyp_strip_vec_tp_ev(
                            al_car(Rest),
                            al_cons([0, al_nth(1, Fr), al_nth(2, Fr), Ndone, al_cdr(Rest), Lits], Rem)
                        )
                end;
                false -> case (Kind =:= 1) of
                    true -> Ndone_1 = al_cons(Val, al_nth(1, Fr)),
                    Rest_1 = al_nth(2, Fr),
                    case (Rest_1 =:= nil orelse Rest_1 =:= []) of
                        true -> xa_gtyp_strip_vec_tp_ev(al_nth(3, Fr), al_cons([2, lists:reverse(Ndone_1), al_nth(4, Fr)], Rem));
                        false ->
                            xa_gtyp_strip_vec_tp_ev(
                                al_car(Rest_1),
                                al_cons([1, Ndone_1, al_cdr(Rest_1), al_nth(3, Fr), al_nth(4, Fr)], Rem)
                            )
                    end;
                    false -> case (Kind =:= 2) of
                        true -> xa_gtyp_strip_vec_tp_cont(xa_gtyp_mk_fn(al_nth(1, Fr), Val, al_nth(2, Fr)), Rem);
                        false -> case (Kind =:= 3) of
                            true -> xa_gtyp_strip_vec_tp_ev(al_nth(1, Fr), al_cons([4, Val], Rem));
                            false -> case (Kind =:= 4) of
                                true -> xa_gtyp_strip_vec_tp_cont(["u", al_nth(1, Fr), Val], Rem);
                                false -> case (Kind =:= 5) of
                                    true -> Ndone_2 = al_cons(Val, al_nth(1, Fr)),
                                    Rest_2 = al_nth(2, Fr),
                                    Expl = al_nth(3, Fr),
                                    case (Rest_2 =:= nil orelse Rest_2 =:= []) of
                                        true ->
                                            xa_gtyp_strip_vec_tp_cont(
                                                case al_truthy(Expl) of
                                                    true -> ["values", lists:reverse(Ndone_2), true];
                                                    false -> ["values", lists:reverse(Ndone_2)]
                                                end,
                                                Rem
                                            );
                                        false -> xa_gtyp_strip_vec_tp_ev(al_car(Rest_2), al_cons([5, Ndone_2, al_cdr(Rest_2), Expl], Rem))
                                    end;
                                    false -> case (Kind =:= 6) of
                                        true -> xa_gtyp_strip_vec_tp_cont(xa_gtyp_mk_opt_k(Val, al_nth(1, Fr)), Rem);
                                        false -> case (Kind =:= 7) of
                                            true -> Ndone_3 = al_cons(Val, al_nth(4, Fr)),
                                            Rest_3 = al_nth(5, Fr),
                                            case (Rest_3 =:= nil orelse Rest_3 =:= []) of
                                                true ->
                                                    xa_gtyp_strip_vec_tp_cont(
                                                        [al_nth(1, Fr), al_nth(2, Fr), al_nth(3, Fr), lists:reverse(Ndone_3)],
                                                        Rem
                                                    );
                                                false ->
                                                    xa_gtyp_strip_vec_tp_ev(
                                                        al_car(Rest_3),
                                                        al_cons([7, al_nth(1, Fr), al_nth(2, Fr), al_nth(3, Fr), Ndone_3, al_cdr(Rest_3)], Rem)
                                                    )
                                            end;
                                            false -> case (Kind =:= 9) of
                                                true -> Ndone_4 = al_cons(Val, al_nth(1, Fr)),
                                                Rest_4 = al_nth(2, Fr),
                                                Inf = al_nth(3, Fr),
                                                case (Rest_4 =:= nil orelse Rest_4 =:= []) of
                                                    true -> xa_gtyp_strip_vec_tp_cont(xa_gtyp_mk_or_k(lists:reverse(Ndone_4), Inf), Rem);
                                                    false -> xa_gtyp_strip_vec_tp_ev(al_car(Rest_4), al_cons([9, Ndone_4, al_cdr(Rest_4), Inf], Rem))
                                                end;
                                                false -> case (Kind =:= 10) of
                                                    true -> xa_gtyp_strip_vec_tp_cont(xa_gtyp_mk_vn_k(al_nth(1, Fr), Val, al_nth(2, Fr), al_nth(3, Fr)), Rem);
                                                    false -> Ndone_5 = al_cons(Val, al_nth(2, Fr)),
                                                    Rest_5 = al_nth(3, Fr),
                                                    case (Rest_5 =:= nil orelse Rest_5 =:= []) of
                                                        true -> xa_gtyp_strip_vec_tp_cont(xa_gtyp_mk_h(al_nth(1, Fr), lists:reverse(Ndone_5), al_nth(4, Fr)), Rem);
                                                        false ->
                                                            xa_gtyp_strip_vec_tp_ev(
                                                                al_car(Rest_5),
                                                                al_cons([8, al_nth(1, Fr), Ndone_5, al_cdr(Rest_5), al_nth(4, Fr)], Rem)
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
    end.

%% Strips flow-sensitive predicate refinements from rigid `"tp"` parameters before storing into `subst` or containers,
%% together with the element types a heterogeneous list literal records: a type variable or container slot
%% may later hold other lists, which those element types would not cover. The obligations stay (slot 3).
xa_gtyp_strip_vec_tp(Tp) ->
    case (not (is_list(Tp) andalso Tp =/= [])) of
        true -> Tp;
        false -> case ((al_car(Tp) =:= "h") andalso (al_nth(1, Tp) =:= "list")) of
            true -> case al_null(al_cdr(al_cdr(Tp))) of
                true -> Tp;
                false -> xa_gtyp_strip_het_list(Tp)
            end;
            false -> case (not al_null(xa_gtyp_tp_ref_kind(Tp))) of
                true -> ["tp", al_nth(1, Tp)];
                false -> case al_truthy(xa_gtyp_has_vec_tp_p([Tp])) of
                    true -> xa_gtyp_strip_vec_tp_ev(Tp, nil);
                    false -> Tp
                end
            end
        end
    end.

%% Element-less form of a heterogeneous list type `h` for a type-variable or container slot: its recorded element
%% types go, but the obligations it owes stay as slot 3 (`xa-gtyp-het-own-obl`).
xa_gtyp_strip_het_list(H) ->
    xa_gtyp_mk_h("list", nil, xa_gtyp_het_own_obl(H, nil)).

%% Explicit-stack HM + gradual + subtyping unifier (`car` = actual, `cdr` = expected) supporting `any`, `"nil"`,
%% nullable `"?"`, `"values"`, `"tuple"`, `"future"`, `"fn"` sub-effecting, `"uv"`, `"tp"`, structs, and `"h"`.
xa_gtyp_unify_loop(Stk, Subst) ->
    xa_gtyp_unify_loop_n(Stk, Subst, 0).

%% Worker of `xa-gtyp-unify-loop` threading the processed-pair count `n` (bounded by 4x `xa-gtyp-size-lim`); a uv
%% unified with a heterogeneous slot `"__het__"` binds to `any`, so the marker never escapes as a type. Gradual
%% `any`, bare `fn` and bare container names stay compatible with everything except a definite effect claim. A bound
%% uv whose binding has a bottom slot is rebound once a pair puts a type against that slot (`xa-gtyp-bot-rebind-p`), and
%% a heterogeneous vector literal type's recorded slots take in only matching slots (`xa-gtyp-unify-het-slots`).
xa_gtyp_unify_loop_n(Stk, Subst, N0) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(true, Subst);
        false ->
            Pr = al_car(Stk),
            Rem = al_cdr(Stk),
            N = (N0 + 1),
            _C = xa_gtyp_size_chk_in(N, (4 * xa_gtyp_size_lim()), Subst),
            T1 = xa_gtyp_deref(al_car(Pr), Subst),
            T2 = xa_gtyp_deref(al_cdr(Pr), Subst),
            case (T1 =:= 'xa-gtyp-inv-recheck') of
                true -> case al_truthy(xa_gtyp_inv_args_claim_ok_p(al_nth(0, T2), al_nth(1, T2), al_nth(2, T2), al_nth(3, T2), Subst)) of
                    true -> xa_gtyp_unify_loop_n(Rem, Subst, N);
                    false -> al_cons(nil, Subst)
                end;
                false -> case (T1 =:= 'xa-gtyp-bot-rebind') of
                    true -> Key = xa_gtyp_uv_key(al_nth(1, T2)),
                    Nb = xa_gtyp_resolve_eval(xa_gtyp_bot_narrow(al_nth(2, T2), al_nth(3, T2), Subst), Subst, nil),
                    S1 = xa_avl_put(Key, Nb, Subst),
                    xa_gtyp_unify_loop_n(
                        Rem,
                        case al_truthy(xa_gtyp_has_bot_p(Nb, S1)) of
                            true -> xa_gtyp_rigid_mark(Key, S1);
                            false -> S1
                        end,
                        N
                    );
                    false -> case ((not (T1 =:= "__err__")) andalso
                        (not ((is_list(T1) andalso T1 =/= []) andalso (al_car(T1) =:= "uv"))) andalso
                        (not al_null(xa_gtyp_flex_bot_key(al_cdr(Pr), Subst))) andalso
                        al_null(xa_gtyp_occurs_p(al_nth(1, xa_gtyp_uv_chain_end(al_cdr(Pr), Subst)), [T1], Subst))) of
                        true -> Key_1 = xa_gtyp_flex_bot_key(al_cdr(Pr), Subst),
                        Nb_1 = xa_gtyp_resolve_eval(xa_gtyp_bot_fill(T1, T2, Subst), Subst, nil),
                        xa_gtyp_unify_loop_n(al_cons(al_cons(T1, Nb_1), Rem), xa_avl_put(Key_1, Nb_1, Subst), N);
                        false -> case (al_pairp(al_cdr(Pr)) andalso
                            (al_car(al_cdr(Pr)) =:= "uv") andalso
                            al_truthy(xa_gtyp_rigid_raw_p(al_cdr(Pr), Subst)) andalso
                            al_truthy(xa_gtyp_bot_sink_bad_p(T1, T2, Subst))) of
                            true -> al_cons(nil, Subst);
                            false -> case al_truthy(xa_gtyp_bot_rebind_p(al_car(Pr), T2, T1, Subst)) of
                                true -> xa_gtyp_unify_loop_n(
                                    al_cons(al_cons(T1, T2), xa_gtyp_bot_rebind_push(Pr, T1, T2, Subst, Rem)),
                                    Subst,
                                    N
                                );
                                false -> case (T1 =:= 'xa-gtyp-eff-cov') of
                                    true -> xa_gtyp_unify_eff_cov(T2, Rem, Subst, N);
                                    false -> case ((T1 =:= nil orelse T1 =:= []) andalso
                                        (not (T2 =:= nil orelse T2 =:= [])) andalso
                                        (not ((is_list(T2) andalso T2 =/= []) andalso (al_car(T2) =:= "eff"))) andalso
                                        al_truthy(xa_gtyp_eff_cast_bad_p(T2, xa_gtyp_absorb_unk_deep(al_cdr(Pr), Subst)))) of
                                        true -> al_cons(nil, Subst);
                                        false -> case ((T2 =:= nil orelse T2 =:= []) andalso
                                            (is_list(T1) andalso T1 =/= []) andalso
                                            (al_car(T1) =:= "eff") andalso
                                            al_null(xa_gtyp_evars_has_euv_p(al_nth(2, T1)))) of
                                            true -> al_cons(nil, Subst);
                                            false -> case ((T2 =:= nil orelse T2 =:= []) andalso al_truthy(xa_gtyp_eff_claim_neg_p(T1, Subst))) of
                                                true -> al_cons(nil, Subst);
                                                false -> case ((T1 =:= nil orelse T1 =:= []) andalso al_truthy(xa_gtrec_top_rec_p(T2, Subst))) of
                                                    true -> al_cons(nil, Subst);
                                                    false -> case ((T1 =:= nil orelse T1 =:= []) andalso
                                                        (is_list(T2) andalso T2 =/= []) andalso
                                                        (al_car(T2) =:= "uv") andalso
                                                        (al_truthy(xa_gtyp_ja_p(xa_gtyp_deref_raw(al_car(Pr), Subst))) orelse
                                                            al_truthy(xa_gtyp_ea_p(xa_gtyp_deref_raw(al_car(Pr), Subst))))) of
                                                        true -> xa_gtyp_unify_loop_n(
                                                            Rem,
                                                            xa_avl_put(xa_gtyp_uv_key(al_nth(1, T2)), xa_gtyp_deref_raw(al_car(Pr), Subst), Subst),
                                                            N
                                                        );
                                                        false -> case ((T1 =:= nil orelse T1 =:= []) andalso
                                                            (is_list(T2) andalso T2 =/= []) andalso
                                                            (not (al_car(T2) =:= "eff"))) of
                                                            true -> xa_gtyp_unify_loop_n(Rem, xa_gtyp_absorb_unk_deep(al_cdr(Pr), Subst), N);
                                                            false -> case ((T2 =:= "__err__") andalso (is_list(T1) andalso T1 =/= []) andalso (al_car(T1) =:= "uv")) of
                                                                true -> xa_gtyp_unify_loop_n(Rem, xa_avl_put(xa_gtyp_uv_key(al_nth(1, T1)), "__err__", Subst), N);
                                                                false -> case ((T1 =:= nil orelse T1 =:= []) orelse
                                                                    (T2 =:= nil orelse T2 =:= []) orelse
                                                                    (T1 =:= "__err__") orelse
                                                                    (T2 =:= "__err__")) of
                                                                    true -> xa_gtyp_unify_loop_n(Rem, Subst, N);
                                                                    false -> case ((is_list(T1) andalso T1 =/= []) andalso (al_car(T1) =:= "uv")) of
                                                                        true -> xa_gtyp_unify_uv_t1(T1, T2, Rem, Subst, N);
                                                                        false -> case ((is_list(T2) andalso T2 =/= []) andalso (al_car(T2) =:= "uv")) of
                                                                            true -> xa_gtyp_unify_uv_t2(T1, T2, Rem, Subst, N);
                                                                            false -> case (T1 =:= "nil") of
                                                                                true -> xa_gtyp_unify_nil_t1(T2, Rem, Subst, N);
                                                                                false -> case (T2 =:= "nil") of
                                                                                    true -> al_cons(nil, Subst);
                                                                                    false -> case ((is_list(T2) andalso T2 =/= []) andalso (al_car(T2) =:= "?")) of
                                                                                        true -> case ((is_list(T1) andalso T1 =/= []) andalso (al_car(T1) =:= "?")) of
                                                                                            true -> xa_gtyp_unify_loop_n(al_cons(al_cons(al_nth(1, T1), al_nth(1, T2)), Rem), Subst, N);
                                                                                            false -> xa_gtyp_unify_loop_n(al_cons(al_cons(T1, al_nth(1, T2)), Rem), Subst, N)
                                                                                        end;
                                                                                        false -> case ((is_list(T1) andalso T1 =/= []) andalso (al_car(T1) =:= "?")) of
                                                                                            true -> al_cons(nil, Subst);
                                                                                            false -> case al_truthy(xa_gtyp_or_p(T1)) of
                                                                                                true -> xa_gtyp_unify_or_t1(T1, T2, Rem, Subst, N);
                                                                                                false -> case al_truthy(xa_gtyp_or_p(T2)) of
                                                                                                    true -> xa_gtyp_unify_or_t2(T1, T2, Rem, Subst, N);
                                                                                                    false -> case ((is_list(T1) andalso T1 =/= []) andalso
                                                                                                        (al_car(T1) =:= "eff") andalso
                                                                                                        (is_list(T2) andalso T2 =/= []) andalso
                                                                                                        (al_car(T2) =:= "eff")) of
                                                                                                        true -> case (al_truthy(xa_gtyp_eff_sub_p(T1, T2)) andalso al_truthy(xa_gtyp_eff_sub_p(T2, T1))) of
                                                                                                            true -> xa_gtyp_unify_loop_n(Rem, Subst, N);
                                                                                                            false -> al_cons(nil, Subst)
                                                                                                        end;
                                                                                                        false -> case (((is_list(T1) andalso T1 =/= []) andalso (al_car(T1) =:= "eff")) orelse
                                                                                                            ((is_list(T2) andalso T2 =/= []) andalso (al_car(T2) =:= "eff"))) of
                                                                                                            true -> al_cons(nil, Subst);
                                                                                                            false -> case (al_truthy(xa_gtyp_vn_p(T1)) orelse al_truthy(xa_gtyp_vn_p(T2))) of
                                                                                                                true -> R = xa_gtyp_unify_vn(T1, T2, Rem, Subst, N),
                                                                                                                case al_truthy(al_car(R)) of
                                                                                                                    true -> R;
                                                                                                                    false -> al_cons(nil, Subst)
                                                                                                                end;
                                                                                                                false -> case ((is_list(T1) andalso T1 =/= []) andalso
                                                                                                                    (al_car(T1) =:= "values") andalso
                                                                                                                    (is_list(T2) andalso T2 =/= []) andalso
                                                                                                                    (al_car(T2) =:= "values")) of
                                                                                                                    true -> case (xa_list_len(al_nth(1, T1)) =:= xa_list_len(al_nth(1, T2))) of
                                                                                                                        true -> xa_gtyp_unify_loop_n(xa_gtyp_push_pairs(al_nth(1, T1), al_nth(1, T2), Rem), Subst, N);
                                                                                                                        false -> al_cons(nil, Subst)
                                                                                                                    end;
                                                                                                                    false -> case (((is_list(T1) andalso T1 =/= []) andalso (al_car(T1) =:= "values")) orelse
                                                                                                                        ((is_list(T2) andalso T2 =/= []) andalso (al_car(T2) =:= "values"))) of
                                                                                                                        true -> al_cons(nil, Subst);
                                                                                                                        false -> case (al_truthy(xa_gtrec_term_p(T1)) orelse al_truthy(xa_gtrec_term_p(T2))) of
                                                                                                                            true -> xa_gtrec_unify(T1, T2, Rem, Subst, N);
                                                                                                                            false -> case (is_list(T1) andalso is_list(T2)) of
                                                                                                                                true -> xa_gtyp_unify_strs(T1, T2, Rem, Subst, N);
                                                                                                                                false -> case ((is_list(T1) andalso T1 =/= []) andalso
                                                                                                                                    (al_car(T1) =:= "h") andalso
                                                                                                                                    (is_list(T2) andalso T2 =/= []) andalso
                                                                                                                                    (al_car(T2) =:= "h")) of
                                                                                                                                    true -> xa_gtyp_unify_h_h(T1, T2, Rem, Subst, N);
                                                                                                                                    false -> case ((is_list(T1) andalso T1 =/= []) andalso (al_car(T1) =:= "h") andalso is_list(T2)) of
                                                                                                                                        true -> case (al_truthy(xa_gtyp_het_compat_str_p(T1, T2)) andalso
                                                                                                                                            al_null(xa_gtyp_eff_claim_neg_p(T1, Subst))) of
                                                                                                                                            true -> xa_gtyp_unify_loop_n(Rem, Subst, N);
                                                                                                                                            false -> al_cons(nil, Subst)
                                                                                                                                        end;
                                                                                                                                        false -> case (is_list(T1) andalso (is_list(T2) andalso T2 =/= []) andalso (al_car(T2) =:= "h")) of
                                                                                                                                            true -> xa_gtyp_unify_str_h(T1, T2, Rem, Subst, N);
                                                                                                                                            false -> case ((is_list(T1) andalso T1 =/= []) andalso
                                                                                                                                                (al_car(T1) =:= "h") andalso
                                                                                                                                                (is_list(T2) andalso T2 =/= []) andalso
                                                                                                                                                (al_car(T2) =:= "g")) of
                                                                                                                                                true -> xa_gtyp_unify_h_g(T1, T2, Rem, Subst, N);
                                                                                                                                                false -> case ((is_list(T1) andalso T1 =/= []) andalso
                                                                                                                                                    (al_car(T1) =:= "g") andalso
                                                                                                                                                    (is_list(T2) andalso T2 =/= []) andalso
                                                                                                                                                    (al_car(T2) =:= "h")) of
                                                                                                                                                    true -> xa_gtyp_unify_g_h(T1, T2, Rem, Subst, N);
                                                                                                                                                    false -> case ((is_list(T1) andalso T1 =/= []) andalso
                                                                                                                                                        ((al_car(T1) =:= "g") orelse (al_car(T1) =:= "m")) andalso
                                                                                                                                                        is_list(T2)) of
                                                                                                                                                        true -> case (al_truthy(xa_gtyp_gradual_compat_p(T1, T2)) andalso al_null(xa_gtyp_erase_neg_p(T1, Subst))) of
                                                                                                                                                            true -> xa_gtyp_unify_loop_n(Rem, Subst, N);
                                                                                                                                                            false -> al_cons(nil, Subst)
                                                                                                                                                        end;
                                                                                                                                                        false -> case (is_list(T1) andalso
                                                                                                                                                            (is_list(T2) andalso T2 =/= []) andalso
                                                                                                                                                            ((al_car(T2) =:= "g") orelse (al_car(T2) =:= "m"))) of
                                                                                                                                                            true -> case (al_truthy(xa_gtyp_gradual_compat_p(T2, T1)) andalso al_null(xa_gtyp_eff_cast_bad_p(T2, Subst))) of
                                                                                                                                                                true -> xa_gtyp_unify_loop_n(Rem, xa_gtyp_absorb_unk_deep(T2, Subst), N);
                                                                                                                                                                false -> al_cons(nil, Subst)
                                                                                                                                                            end;
                                                                                                                                                            false -> case ((is_list(T1) andalso T1 =/= []) andalso (al_car(T1) =:= "u")) of
                                                                                                                                                                true -> xa_gtyp_unify_loop_n(
                                                                                                                                                                    [al_cons(al_nth(1, T1), T2) | al_cons(al_cons(al_nth(2, T1), T2), Rem)],
                                                                                                                                                                    Subst,
                                                                                                                                                                    N
                                                                                                                                                                );
                                                                                                                                                                false -> case ((is_list(T2) andalso T2 =/= []) andalso (al_car(T2) =:= "u")) of
                                                                                                                                                                    true -> xa_gtyp_unify_loop_n(
                                                                                                                                                                        [al_cons(T1, al_nth(1, T2)) | al_cons(al_cons(T1, al_nth(2, T2)), Rem)],
                                                                                                                                                                        Subst,
                                                                                                                                                                        N
                                                                                                                                                                    );
                                                                                                                                                                    false -> case (((is_list(T1) andalso T1 =/= []) andalso (al_car(T1) =:= "fn")) orelse
                                                                                                                                                                        ((is_list(T2) andalso T2 =/= []) andalso (al_car(T2) =:= "fn"))) of
                                                                                                                                                                        true -> xa_gtyp_unify_fn(T1, T2, Rem, Subst, N);
                                                                                                                                                                        false -> case ((is_list(T1) andalso T1 =/= []) andalso
                                                                                                                                                                            (is_list(T2) andalso T2 =/= []) andalso
                                                                                                                                                                            (al_car(T1) =:= "tp") andalso
                                                                                                                                                                            (al_car(T2) =:= "tp")) of
                                                                                                                                                                            true -> case (al_nth(1, T1) =:= al_nth(1, T2)) of
                                                                                                                                                                                true -> xa_gtyp_unify_loop_n(Rem, Subst, N);
                                                                                                                                                                                false -> al_cons(nil, Subst)
                                                                                                                                                                            end;
                                                                                                                                                                            false -> case ((is_list(T1) andalso T1 =/= []) andalso
                                                                                                                                                                                (is_list(T2) andalso T2 =/= []) andalso
                                                                                                                                                                                ((al_car(T1) =:= "g") orelse (al_car(T1) =:= "m")) andalso
                                                                                                                                                                                ((al_car(T2) =:= "g") orelse (al_car(T2) =:= "m"))) of
                                                                                                                                                                                true -> xa_gtyp_unify_gm_gm(T1, T2, Rem, Subst, N);
                                                                                                                                                                                false -> al_cons(nil, Subst)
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

%% `unify-loop-n` uv-left arm: binds a free unification variable to `t2`, intercepts `uv == uv`, `__het__` erasure, and
%% the occurs check that would create a cyclic substitution.
% local
xa_gtyp_unify_uv_t1(T1, T2, Rem, Subst, N) ->
    case ((is_list(T2) andalso T2 =/= []) andalso
        (al_car(T2) =:= "uv") andalso
        (al_nth(1, T1) =:= al_nth(1, T2))) of
        true -> xa_gtyp_unify_loop_n(Rem, Subst, N);
        false -> case (T2 =:= "__het__") of
            true -> xa_gtyp_unify_loop_n(Rem, xa_avl_put(xa_gtyp_uv_key(al_nth(1, T1)), nil, Subst), N);
            false -> case al_truthy(xa_gtyp_occurs_p(al_nth(1, T1), [T2], Subst)) of
                true -> al_cons(nil, Subst);
                false -> S1 = xa_avl_put(xa_gtyp_uv_key(al_nth(1, T1)), xa_gtyp_strip_vec_tp(T2), Subst),
                xa_gtyp_unify_loop_n(
                    Rem,
                    case al_truthy(xa_gtyp_has_bot_p(T2, Subst)) of
                        true -> xa_gtyp_rigid_mark(xa_gtyp_uv_key(al_nth(1, T1)), S1);
                        false -> S1
                    end,
                    N
                )
            end
        end
    end.

%% `unify-loop-n` uv-right arm: binds a free unification variable to `t1`, intercepting `__het__` and occurs.
% local
xa_gtyp_unify_uv_t2(T1, T2, Rem, Subst, N) ->
    case (T1 =:= "__het__") of
        true -> xa_gtyp_unify_loop_n(Rem, xa_avl_put(xa_gtyp_uv_key(al_nth(1, T2)), nil, Subst), N);
        false -> case al_truthy(xa_gtyp_occurs_p(al_nth(1, T2), [T1], Subst)) of
            true -> al_cons(nil, Subst);
            false -> xa_gtyp_unify_loop_n(
                Rem,
                xa_avl_put(
                    xa_gtyp_uv_key(al_nth(1, T2)),
                    xa_gtrec_bind_widen(xa_sym_widen_deep(xa_gtyp_strip_vec_tp(T1)), Subst),
                    Subst
                ),
                N
            )
        end
    end.

%% `unify-loop-n` `nil`-left arm: `nil` accepts `nil`/`bool`/`list`/`(? T)`/`list`-head generic/`(u ...)` union/`(or ...)` carrying nil; fails otherwise.
% local
xa_gtyp_unify_nil_t1(T2, Rem, Subst, N) ->
    case ((T2 =:= "nil") orelse (T2 =:= "bool") orelse (T2 =:= "list")) of
        true -> xa_gtyp_unify_loop_n(Rem, Subst, N);
        false -> case ((is_list(T2) andalso T2 =/= []) andalso (al_car(T2) =:= "?")) of
            true -> xa_gtyp_unify_loop_n(Rem, xa_vlu_tx_absorb_type(al_nth(1, T2), Subst), N);
            false -> case ((is_list(T2) andalso T2 =/= []) andalso
                ((al_car(T2) =:= "g") orelse (al_car(T2) =:= "h")) andalso
                (al_nth(1, T2) =:= "list")) of
                true -> xa_gtyp_unify_loop_n(Rem, Subst, N);
                false -> case ((is_list(T2) andalso T2 =/= []) andalso (al_car(T2) =:= "u")) of
                    true -> xa_gtyp_unify_loop_n(
                        [al_cons("nil", al_nth(1, T2)) | al_cons(al_cons("nil", al_nth(2, T2)), Rem)],
                        Subst,
                        N
                    );
                    false -> case al_truthy(xa_gtyp_or_p(T2)) of
                        true -> case al_truthy(xa_gtyp_or_nil_ok_p(al_nth(1, T2))) of
                            true -> xa_gtyp_unify_loop_n(Rem, Subst, N);
                            false -> al_cons(nil, Subst)
                        end;
                        false -> al_cons(nil, Subst)
                    end
                end
            end
        end
    end.

%% `unify-loop-n` `(or ...)`-left arm: unifies each `t1` member against `t2` (member-wise when `t2` is also `(or ...)`).
% local
xa_gtyp_unify_or_t1(T1, T2, Rem, Subst, N) ->
    case al_truthy(xa_gtyp_or_p(T2)) of
        true ->
            R = xa_gtyp_unify_or_all(al_nth(1, T1), al_nth(1, T2), Subst, N),
            case al_truthy(al_car(R)) of
                true -> xa_gtyp_unify_loop_n(Rem, al_cdr(R), N);
                false -> al_cons(nil, Subst)
            end;
        false ->
            R_1 = xa_gtyp_unify_or_every(al_nth(1, T1), T2, Subst, N),
            case al_truthy(al_car(R_1)) of
                true -> xa_gtyp_unify_loop_n(Rem, al_cdr(R_1), N);
                false -> al_cons(nil, Subst)
            end
    end.

%% `unify-loop-n` `(or ...)`-right arm: `t1` only needs to match one member of `t2`'s union.
% local
xa_gtyp_unify_or_t2(T1, T2, Rem, Subst, N) ->
    R = xa_gtyp_unify_or_some(T1, al_nth(1, T2), Subst, N),
    case al_truthy(al_car(R)) of
        true -> xa_gtyp_unify_loop_n(Rem, al_cdr(R), N);
        false -> al_cons(nil, Subst)
    end.

%% `unify-loop-n` bare-name/bare-name arm: identical, numeric-widenable, symbol-widenable, or the handful of accepted
%% vec/struct, list/pair relations unify; a bare `vec` never satisfies a struct's own field claims, and a struct owing
%% a negative effect obligation never passes for a bare `vec` (whose reads are `any`).
% local
xa_gtyp_unify_strs(T1, T2, Rem, Subst, N) ->
    case (T1 =:= T2) of
        true -> xa_gtyp_unify_loop_n(Rem, Subst, N);
        false -> case al_truthy(xa_gtyp_num_widen_ok_p(T1, T2)) of
            true -> xa_gtyp_unify_loop_n(Rem, Subst, N);
            false -> case ((T1 =:= "i64b") andalso
                al_null(xa_gtyp_subst_strict_p(Subst)) andalso
                al_null(xa_nt_code_p(T2)) andalso
                al_null(xa_gtyp_eff_cast_bad_p(T2, Subst))) of
                true -> xa_gtyp_unify_loop_n(Rem, Subst, N);
                false -> case al_truthy(xa_sym_widen_ok_p(T1, T2)) of
                    true -> xa_gtyp_unify_loop_n(Rem, Subst, N);
                    false -> case ((T1 =:= "vec") andalso
                        al_truthy(xa_typ_is_struct_p(T2)) andalso
                        al_truthy(xa_gtyp_nom_claim_p(T2, Subst))) of
                        true -> al_cons(nil, Subst);
                        false -> case ((T2 =:= "vec") andalso
                            al_truthy(xa_typ_is_struct_p(T1)) andalso
                            al_truthy(xa_gtyp_nom_negclaim_p(T1, Subst))) of
                            true -> al_cons(nil, Subst);
                            false -> case ((al_truthy(xa_typ_is_struct_p(T1)) andalso (T2 =:= "vec")) orelse
                                (al_truthy(xa_typ_is_struct_p(T2)) andalso (T1 =:= "vec")) orelse
                                ((T1 =:= "list") andalso (T2 =:= "pair")) orelse
                                ((T1 =:= "pair") andalso (T2 =:= "list"))) of
                                true -> xa_gtyp_unify_loop_n(Rem, Subst, N);
                                false -> al_cons(nil, Subst)
                            end
                        end
                    end
                end
            end
        end
    end.

%% `unify-loop-n` `h`/`h` arm: heterogeneous lists unify slot by slot or element by element; a mismatched head fails.
% local
xa_gtyp_unify_h_h(T1, T2, Rem, Subst, N) ->
    case al_null((al_nth(1, T1) =:= al_nth(1, T2))) of
        true -> al_cons(nil, Subst);
        false -> case al_truthy(xa_gtyp_het_vec_slots_p(T2)) of
            true -> xa_gtyp_unify_het_slots(xa_nth_safe(2, T1), T2, Rem, Subst, N);
            false -> case al_null(xa_gtyp_het_list_elems_p(T2)) of
                true -> xa_gtyp_unify_loop_n(Rem, Subst, N);
                false -> case al_truthy(xa_gtyp_het_list_elems_p(T1)) of
                    true -> R = xa_gtyp_unify_or_all(al_nth(2, T1), al_nth(2, T2), Subst, N),
                    case al_truthy(al_car(R)) of
                        true -> xa_gtyp_unify_loop_n(Rem, al_cdr(R), N);
                        false -> al_cons(nil, Subst)
                    end;
                    false -> al_cons(nil, Subst)
                end
            end
        end
    end.

%% `unify-loop-n` bare-name / `h` arm: accepts when compatible and fills slot-typed vectors.
% local
xa_gtyp_unify_str_h(T1, T2, Rem, Subst, N) ->
    case al_null(xa_gtyp_het_compat_str_p(T2, T1)) of
        true -> al_cons(nil, Subst);
        false -> case al_truthy(xa_gtyp_het_vec_slots_p(T2)) of
            true -> xa_gtyp_unify_het_slots(nil, T2, Rem, Subst, N);
            false -> xa_gtyp_unify_loop_n(Rem, Subst, N)
        end
    end.

%% `unify-loop-n` `h` / `g` arm: vec-literal into tuple pushes per-slot pairs, a monomorphic element covers an
%% `(or A B ...)` destination, and the compatible path checks each literal slot. A literal owing a negative effect
%% obligation never meets an `any` element slot (`(list any)`, `(pair any any)`, `(vec any)`), which would erase it.
% local
xa_gtyp_unify_h_g(T1, T2, Rem, Subst, N) ->
    case ((al_nth(1, T1) =:= "vec") andalso (al_nth(1, T2) =:= "tuple")) of
        true -> Lits = xa_nth_safe(2, T1),
        Es = al_nth(2, T2),
        case ((is_list(Lits) andalso Lits =/= []) andalso (xa_list_len(Lits) =:= xa_list_len(Es))) of
            true -> xa_gtyp_unify_loop_n(xa_gtyp_push_pairs(Lits, Es, Rem), Subst, N);
            false -> al_cons(nil, Subst)
        end;
        false -> case al_truthy(xa_gtyp_het_or_elem_p(T1, T2, Subst)) of
            true -> xa_gtyp_unify_loop_n(xa_gtyp_push_all_to_one(al_nth(2, T1), al_car(al_nth(2, T2)), Rem), Subst, N);
            false -> case al_truthy(xa_gtyp_het_compat_g_p(T1, T2, Subst)) of
                true -> case al_pairp(xa_nth_safe(3, T2)) of
                    true -> xa_gtyp_unify_lit_slots(xa_nth_safe(2, T1), al_nth(3, T2), T2, Rem, Subst, N);
                    false -> case al_truthy(xa_gtyp_eff_claim_neg_p(T1, Subst)) of
                        true -> al_cons(nil, Subst);
                        false -> xa_gtyp_unify_loop_n(Rem, Subst, N)
                    end
                end;
                false -> al_cons(nil, Subst)
            end
        end
    end.

%% `unify-loop-n` `g` / `h` arm: fills slot-typed vectors when the generic shape is compatible.
% local
xa_gtyp_unify_g_h(T1, T2, Rem, Subst, N) ->
    case al_null(xa_gtyp_het_compat_g_p(T2, T1, Subst)) of
        true -> al_cons(nil, Subst);
        false -> case al_truthy(xa_gtyp_het_vec_slots_p(T2)) of
            true -> xa_gtyp_unify_het_slots(xa_nth_safe(3, T1), T2, Rem, Subst, N);
            false -> xa_gtyp_unify_loop_n(Rem, Subst, N)
        end
    end.

%% `unify-loop-n` `fn`/`fn` arm (merging the three fn-related dispatch cases): handles bare `fn` on either side
%% (claim-neg check / absorb) and full `(fn ...)`/`(fn ...)` with contravariant param, covariant return, and `!e <= !e'`.
% local
xa_gtyp_unify_fn(T1, T2, Rem, Subst, N) ->
    case ((is_list(T1) andalso T1 =/= []) andalso (al_car(T1) =:= "fn") andalso (T2 =:= "fn")) of
        true -> case al_truthy(xa_gtyp_eff_claim_neg_p(T1, Subst)) of
            true -> al_cons(nil, Subst);
            false -> xa_gtyp_unify_loop_n(Rem, Subst, N)
        end;
        false -> case ((T1 =:= "fn") andalso (is_list(T2) andalso T2 =/= []) andalso (al_car(T2) =:= "fn")) of
            true -> case al_truthy(xa_gtyp_eff_cast_bad_p(T2, Subst)) of
                true -> al_cons(nil, Subst);
                false -> xa_gtyp_unify_loop_n(Rem, xa_gtyp_absorb_unk_deep(T2, Subst), N)
            end;
            false -> case ((is_list(T1) andalso T1 =/= []) andalso
                (al_car(T1) =:= "fn") andalso
                (is_list(T2) andalso T2 =/= []) andalso
                (al_car(T2) =:= "fn")) of
                true -> case ((xa_list_len(al_nth(1, T1)) =:= xa_list_len(al_nth(1, T2))) andalso
                    al_truthy(xa_gtyp_eff_sub_p(xa_gtyp_fn_eff(T1), xa_gtyp_fn_eff(T2))) andalso
                    al_null(xa_gtyp_bot_sinks_bad_p(al_nth(1, T2), al_nth(1, T1), Subst))) of
                    true ->
                        xa_gtyp_unify_loop_n(
                            al_cons(al_cons(al_nth(2, T1), al_nth(2, T2)), xa_gtyp_push_pairs(al_nth(1, T2), al_nth(1, T1), Rem)),
                            Subst,
                            N
                        );
                    false -> al_cons(nil, Subst)
                end;
                false -> al_cons(nil, Subst)
            end
        end
    end.

%% `unify-loop-n` `(g/m ...)` on both sides arm: identical nominal heads with per-arg invariance recheck, plus the
%% `vec`/`tuple`, `tuple`/`vec` 1-arg, and `list`/`pair` shape bridges.
% local
xa_gtyp_unify_gm_gm(T1, T2, Rem, Subst, N) ->
    case ((al_nth(1, T1) =:= al_nth(1, T2)) andalso
        (xa_list_len(al_nth(2, T1)) =:= xa_list_len(al_nth(2, T2)))) of
        true -> Mode = xa_gtyp_inv_mode(al_nth(1, T1)),
        case al_truthy(xa_gtyp_inv_args_claim_ok_p(al_nth(1, T1), Mode, al_nth(2, T1), al_nth(2, T2), Subst)) of
            true ->
                case al_pairp(xa_nth_safe(3, T2)) of
                    true ->
                        xa_gtyp_unify_lit_slots(
                            xa_nth_safe(3, T1),
                            al_nth(3, T2),
                            T2,
                            xa_gtyp_push_g_args(
                                al_nth(1, T1),
                                Mode,
                                al_nth(2, T1),
                                al_nth(2, T2),
                                Subst,
                                0,
                                xa_gtyp_inv_recheck_push(al_nth(1, T1), Mode, al_nth(2, T1), al_nth(2, T2), Subst, Rem)
                            ),
                            Subst,
                            N
                        );
                    false ->
                        xa_gtyp_unify_loop_n(
                            xa_gtyp_push_g_args(
                                al_nth(1, T1),
                                Mode,
                                al_nth(2, T1),
                                al_nth(2, T2),
                                Subst,
                                0,
                                xa_gtyp_inv_recheck_push(al_nth(1, T1), Mode, al_nth(2, T1), al_nth(2, T2), Subst, Rem)
                            ),
                            Subst,
                            N
                        )
                end;
            false -> al_cons(nil, Subst)
        end;
        false -> case ((al_nth(1, T1) =:= "vec") andalso (al_nth(1, T2) =:= "tuple")) of
            true -> Lits = xa_nth_safe(3, T1),
            Es = al_nth(2, T2),
            case ((is_list(Lits) andalso Lits =/= []) andalso (xa_list_len(Lits) =:= xa_list_len(Es))) of
                true -> xa_gtyp_unify_loop_n(xa_gtyp_push_pairs(Lits, Es, Rem), Subst, N);
                false -> al_cons(nil, Subst)
            end;
            false -> case ((al_nth(1, T1) =:= "tuple") andalso
                (al_nth(1, T2) =:= "vec") andalso
                (xa_list_len(al_nth(2, T2)) =:= 1)) of
                true -> xa_gtyp_unify_loop_n(xa_gtyp_push_all_to_one(al_nth(2, T1), al_car(al_nth(2, T2)), Rem), Subst, N);
                false -> case ((al_nth(1, T1) =:= "list") andalso
                    (xa_list_len(al_nth(2, T1)) =:= 1) andalso
                    (al_nth(1, T2) =:= "pair") andalso
                    (xa_list_len(al_nth(2, T2)) =:= 2)) of
                    true -> xa_gtyp_unify_loop_n(
                        [al_cons(al_nth(0, al_nth(2, T1)), al_nth(0, al_nth(2, T2))) | al_cons(al_cons(T1, al_nth(1, al_nth(2, T2))), Rem)],
                        Subst,
                        N
                    );
                    false -> case ((al_nth(1, T2) =:= "list") andalso
                        (xa_list_len(al_nth(2, T2)) =:= 1) andalso
                        (al_nth(1, T1) =:= "pair") andalso
                        (xa_list_len(al_nth(2, T1)) =:= 2)) of
                        true -> xa_gtyp_unify_loop_n(
                            [al_cons(al_nth(0, al_nth(2, T1)), al_nth(0, al_nth(2, T2))) | al_cons(al_cons(al_nth(1, al_nth(2, T1)), T2), Rem)],
                            Subst,
                            N
                        );
                        false -> al_cons(nil, Subst)
                    end
                end
            end
        end
    end.

%% Wave-T11 covariant-effect arm of `xa-gtyp-unify-loop-n`: a definite effect pair passes when the actual set is a
%% subset of the expected one, and anything else falls back to the invariant unify path.
xa_gtyp_unify_eff_cov(T2, Rem, Subst, N) ->
    Ea = xa_gtyp_deref(al_car(T2), Subst),
    Eb = xa_gtyp_deref(al_cdr(T2), Subst),
    case ((is_list(Ea) andalso Ea =/= []) andalso
        (al_car(Ea) =:= "eff") andalso
        (is_list(Eb) andalso Eb =/= []) andalso
        (al_car(Eb) =:= "eff")) of
        true ->
            case al_truthy(xa_gtyp_eff_sub_p(Ea, Eb)) of
                true -> xa_gtyp_unify_loop_n(Rem, Subst, N);
                false -> al_cons(nil, Subst)
            end;
        false -> xa_gtyp_unify_loop_n(al_cons(al_cons(Ea, Eb), Rem), Subst, N)
    end.

%% Unifies an actual vector whose literal slot types are `ls1` (nil when unknown) against the heterogeneous vector
%% literal type `t2`, whose recorded slots a tuple check reads as exact claims: equal-length slots pair up, other
%% recorded slots fail, and unknown slots pass only when no slot of `t2` makes a definite effect claim
%% (`xa-gtyp-eff-cast-bad-p`), binding `t2`'s open variables to `any` like any other unknown actual.
xa_gtyp_unify_het_slots(Ls1, T2, Rem, Subst, N) ->
    case ((is_list(Ls1) andalso Ls1 =/= []) andalso (xa_list_len(Ls1) =:= xa_list_len(al_nth(2, T2)))) of
        true -> xa_gtyp_unify_loop_n(xa_gtyp_push_pairs(Ls1, al_nth(2, T2), Rem), Subst, N);
        false -> case (is_list(Ls1) andalso Ls1 =/= []) of
            true -> al_cons(nil, Subst);
            false -> case al_truthy(xa_gtyp_eff_cast_bad_p(T2, Subst)) of
                true -> al_cons(nil, Subst);
                false -> xa_gtyp_unify_loop_n(Rem, xa_gtyp_absorb_unk_deep(T2, Subst), N)
            end
        end
    end.

%% Unifies the recorded literal slot types `ls1` of an actual vector (nil when unknown) against the recorded slots `ls2`
%% of an expected `("g" "vec" (E) ls2)` term `t2` (exact per-slot claims a tuple check reads): equal-length slots pair
%% up, other recorded slots fail, and unknown slots pass only when no slot makes a claim (`xa-gtyp-claim-bot-p`).
xa_gtyp_unify_lit_slots(Ls1, Ls2, T2, Rem, Subst, N) ->
    case ((is_list(Ls1) andalso Ls1 =/= []) andalso (xa_list_len(Ls1) =:= xa_list_len(Ls2))) of
        true -> xa_gtyp_unify_loop_n(xa_gtyp_push_pairs(Ls1, Ls2, Rem), Subst, N);
        false -> case (is_list(Ls1) andalso Ls1 =/= []) of
            true -> al_cons(nil, Subst);
            false -> case al_truthy(xa_gtyp_claim_bot_p(Ls2, Subst)) of
                true -> al_cons(nil, Subst);
                false -> xa_gtyp_unify_loop_n(Rem, xa_gtyp_absorb_unk_deep(T2, Subst), N)
            end
        end
    end.

%% True when the raw term `r` is a bound unification variable whose chain end is rigid (`xa-gtyp-rigid-key-p`).
xa_gtyp_rigid_raw_p(R, Subst) ->
    case (not al_null(maps:get(xa_gtyp_uv_key(al_nth(1, R)), Subst, nil))) of
        true ->
            xa_gtyp_rigid_key_p(xa_gtyp_uv_key(al_nth(1, xa_gtyp_uv_chain_end(R, Subst))), Subst);
        false -> nil
    end.

%% True when a value of type `a` flowing into a receiver of type `e` would put a value into one of `e`'s bottom slots:
%% a `"__err__"` receiver slot met by anything but bottom or an open variable (which binds to it), followed through
%% matching constructors, with a function's parameters flowing back the other way. Such a receiver is RIGID (a
%% function's parameter, a rigid binding): its body or users assumed the slot empty, so the value must be refused.
%% Never inside a bottom-flag probe (`" ?probe"`, `xa-gtyp-probe-body`), whose parameters are bottom by construction.
xa_gtyp_bot_sink_bad_p(A, E, Subst) ->
    case al_null(maps:get(" ?probe", Subst, nil)) of
        true ->
            xa_gtyp_bot_sink_loop([al_cons(A, E)], Subst, 0, nil);
        false -> nil
    end.

%% True when some argument type of `as` would put a value into a bottom slot of the matching receiver type in `es`.
xa_gtyp_bot_sinks_bad_p(As, Es, Subst) ->
    case (al_null((is_list(As) andalso As =/= [])) orelse al_null((is_list(Es) andalso Es =/= []))) of
        true -> nil;
        false -> case al_truthy(xa_gtyp_bot_sink_bad_p(al_car(As), al_car(Es), Subst)) of
            true -> true;
            false -> xa_gtyp_bot_sinks_bad_p(al_cdr(As), al_cdr(Es), Subst)
        end
    end.

%% Worker of `xa-gtyp-bot-sink-bad-p` over `(source . receiver)` pairs aligned structurally; mismatched shapes stop the
%% walk there (the unifier itself decides whether they fit).
xa_gtyp_bot_sink_loop(Stk, Subst, N, Seen) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Ra = al_car(al_car(Stk)),
            Re = al_cdr(al_car(Stk)),
            Mk = case (((is_list(Ra) andalso Ra =/= []) andalso (al_car(Ra) =:= "uv")) orelse
                ((is_list(Re) andalso Re =/= []) andalso (al_car(Re) =:= "uv"))) of
                true ->
                    (al_str(case (is_list(Ra) andalso Ra =/= []) of
    true -> al_nth(1, Ra);
    false -> Ra
end) ++ ("|" ++ al_str(case (is_list(Re) andalso Re =/= []) of
    true -> al_nth(1, Re);
    false -> Re
end)));
                false -> nil
            end,
            Dup = ((not (Mk =:= nil orelse Mk =:= [])) andalso (not al_null(xa_sb_has_p(Mk, Seen)))),
            Seen_1 = case (Mk =:= nil orelse Mk =:= []) of
                true -> Seen;
                false -> xa_avl_put(Mk, true, Seen)
            end,
            A = case al_truthy(Dup) of
                true -> nil;
                false -> xa_gtyp_deref(Ra, Subst)
            end,
            E = case al_truthy(Dup) of
                true -> "__ok__";
                false -> xa_gtyp_deref(Re, Subst)
            end,
            Rem = al_cdr(Stk),
            case (N > (4 * xa_gtyp_size_lim())) of
                true -> true;
                false -> case al_truthy(Dup) of
                    true -> xa_gtyp_bot_sink_loop(Rem, Subst, (N + 1), Seen_1);
                    false -> case (E =:= "__err__") of
                        true -> case ((A =:= "__err__") orelse ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= "uv"))) of
                            true -> xa_gtyp_bot_sink_loop(Rem, Subst, (N + 1), Seen_1);
                            false -> true
                        end;
                        false -> case ((is_list(E) andalso E =/= []) andalso
                            ((A =:= nil orelse A =:= []) orelse
                                (is_list(A) andalso (not (A =:= "nil")) andalso (not (A =:= "__err__")))) andalso
                            al_truthy(xa_gtyp_bot_pos_loop([al_cons(E, true)], Subst, 1, nil))) of
                            true -> true;
                            false -> case (al_null((is_list(A) andalso A =/= [])) orelse al_null((is_list(E) andalso E =/= []))) of
                                true -> xa_gtyp_bot_sink_loop(Rem, Subst, (N + 1), Seen_1);
                                false -> case (al_car(E) =:= "?") of
                                    true -> xa_gtyp_bot_sink_loop(
                                        al_cons(al_cons(case (al_car(A) =:= "?") of
                                            true -> al_nth(1, A);
                                            false -> A
                                        end, al_nth(1, E)), Rem),
                                        Subst,
                                        (N + 1),
                                        Seen_1
                                    );
                                    false -> case (((al_car(A) =:= "g") orelse (al_car(A) =:= "m")) andalso
                                        ((al_car(E) =:= "g") orelse (al_car(E) =:= "m")) andalso
                                        (al_nth(1, A) =:= al_nth(1, E)) andalso
                                        (xa_list_len(al_nth(2, A)) =:= xa_list_len(al_nth(2, E)))) of
                                        true -> La = xa_nth_safe(3, A),
                                        Le = xa_nth_safe(3, E),
                                        R1 = case ((is_list(La) andalso La =/= []) andalso
                                            (is_list(Le) andalso Le =/= []) andalso
                                            (xa_list_len(La) =:= xa_list_len(Le))) of
                                            true -> xa_gtyp_push_pairs(La, Le, Rem);
                                            false -> Rem
                                        end,
                                        xa_gtyp_bot_sink_loop(
                                            xa_gtyp_push_g_args(
                                                al_nth(1, A),
                                                xa_gtyp_inv_mode(al_nth(1, A)),
                                                al_nth(2, A),
                                                al_nth(2, E),
                                                Subst,
                                                0,
                                                R1
                                            ),
                                            Subst,
                                            (N + 1),
                                            Seen_1
                                        );
                                        false -> case ((al_car(A) =:= "fn") andalso
                                            (al_car(E) =:= "fn") andalso
                                            (xa_list_len(al_nth(1, A)) =:= xa_list_len(al_nth(1, E)))) of
                                            true -> xa_gtyp_bot_sink_loop(
                                                al_cons(al_cons(al_nth(2, A), al_nth(2, E)), xa_gtyp_push_pairs(al_nth(1, E), al_nth(1, A), Rem)),
                                                Subst,
                                                (N + 1),
                                                Seen_1
                                            );
                                            false -> case ((al_car(A) =:= "values") andalso
                                                (al_car(E) =:= "values") andalso
                                                (xa_list_len(al_nth(1, A)) =:= xa_list_len(al_nth(1, E)))) of
                                                true -> xa_gtyp_bot_sink_loop(xa_gtyp_push_pairs(al_nth(1, A), al_nth(1, E), Rem), Subst, (N + 1), Seen_1);
                                                false -> case (al_truthy(xa_gtyp_vn_p(A)) andalso al_truthy(xa_gtyp_vn_p(E))) of
                                                    true -> xa_gtyp_bot_sink_loop(al_cons(al_cons(al_nth(2, A), al_nth(2, E)), Rem), Subst, (N + 1), Seen_1);
                                                    false -> case ((al_car(A) =:= "h") andalso
                                                        (al_car(E) =:= "h") andalso
                                                        al_pairp(xa_nth_safe(2, A)) andalso
                                                        al_pairp(xa_nth_safe(2, E)) andalso
                                                        (xa_list_len(al_nth(2, A)) =:= xa_list_len(al_nth(2, E)))) of
                                                        true -> xa_gtyp_bot_sink_loop(xa_gtyp_push_pairs(al_nth(2, A), al_nth(2, E), Rem), Subst, (N + 1), Seen_1);
                                                        false -> xa_gtyp_bot_sink_loop(Rem, Subst, (N + 1), Seen_1)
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

%% Tries to unify actual type `t1` against each member of a closed union until one succeeds, returning
%% `(ok . subst)`; failed attempts never leak their bindings because `subst` is persistent, and the shared
%% step count `n` bounds the search.
xa_gtyp_unify_or_some(T1, Ms, Subst, N) ->
    case (al_truthy(Subst) andalso
        (not al_null(maps:get(" ?vltx", Subst, nil))) andalso
        al_truthy(xa_vlu_or_has_vn_p(Ms, Subst))) of
        true -> xa_vlu_or_some(T1, Ms, Subst, N);
        false -> xa_gtyp_unify_or_some_plain(T1, Ms, Subst, N)
    end.

%% Plain member-by-member union matching when no active length-indexed disjunction is present.
xa_gtyp_unify_or_some_plain(T1, Ms, Subst, N) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> al_cons(nil, Subst);
        false ->
            _C = xa_gtyp_size_chk_in(N, (4 * xa_gtyp_size_lim()), Subst),
            R = xa_gtyp_unify_loop_n([al_cons(T1, al_car(Ms))], Subst, N),
            case (al_truthy(al_car(R)) andalso al_truthy(xa_vlu_tx_trial_ok_p(al_cdr(R)))) of
                true -> R;
                false -> xa_gtyp_unify_or_some_plain(T1, al_cdr(Ms), Subst, (N + 1))
            end
    end.

%% Checks that every member of an actual closed union is accepted by some member of the expected union.
xa_gtyp_unify_or_all(Ss, Ms, Subst, N) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> al_cons(true, Subst);
        false ->
            R = xa_gtyp_unify_or_some(al_car(Ss), Ms, Subst, N),
            case al_truthy(al_car(R)) of
                true -> xa_gtyp_unify_or_all(al_cdr(Ss), Ms, al_cdr(R), (N + 1));
                false -> al_cons(nil, Subst)
            end
    end.

%% Upcasts a closed union to one non-union expected type: sound only when every member satisfies it.
xa_gtyp_unify_or_every(Ss, Tk, Subst, N) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> al_cons(true, Subst);
        false ->
            _C = xa_gtyp_size_chk_in(N, (4 * xa_gtyp_size_lim()), Subst),
            R = xa_gtyp_unify_loop_n([al_cons(al_car(Ss), Tk)], Subst, N),
            case al_truthy(al_car(R)) of
                true -> xa_gtyp_unify_or_every(al_cdr(Ss), Tk, al_cdr(R), (N + 1));
                false -> al_cons(nil, Subst)
            end
    end.

%% Tests whether every member of `as` also appears in `bs` (closed unions compare as member sets, so
%% source order never matters).
xa_gtyp_or_subset_p(As, Bs) ->
    case (As =:= nil orelse As =:= []) of
        true -> true;
        false -> case al_truthy(xa_gtyp_or_member_p(al_car(As), Bs)) of
            true -> xa_gtyp_or_subset_p(al_cdr(As), Bs);
            false -> nil
        end
    end.

%% Set equality of two closed-union member lists.
xa_gtyp_or_set_eq_p(As, Bs) ->
    case (xa_list_len(As) =:= xa_list_len(Bs)) of
        true ->
            xa_gtyp_or_subset_p(As, Bs);
        false -> nil
    end.

%% Tests for an unbound unification variable left by `xa-gtyp-deref`: inference may still bind it to any
%% type, a closed union included.
xa_gtyp_open_uv_p(D) ->
    ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "uv")).

%% Initial `(subst . next-uid)` state for one generic-checker run in module table `st0` (the uid starts at `w` under a
%% sandbox work budget `wlim`, else at 1). `subst` starts out holding `st0` itself under `" ?st0"`, so unifier guards
%% (`xa-gtyp-eff-opaque-p`) can resolve nominal struct/ADT field types without extra threading, plus the nominal
%% effect-claim tables (`" ?eclaims"`, `" ?enclaims"`) and the type parameters a generic re-check marks
%% (`" ?efftp"`, `" ?effntp"`), all read by `xa-gtyp-eff-claim-pol-p`. Unification variable ids are fixnums, so the string keys
%% never meet a binding.
xa_gtyp_init_dyn(St0, Wlim, W) ->
    Gid = case (Wlim =:= nil orelse Wlim =:= []) of
        true -> 1;
        false -> W
    end,
    case (St0 =:= nil orelse St0 =:= []) of
        true -> al_cons(nil, Gid);
        false ->
            Cl = xa_sb_get_val(" ?eclaims", St0),
            Ncl = xa_sb_get_val(" ?enclaims", St0),
            Tv = xa_sb_get_val(" ?tvar", St0),
            Pn = xa_sb_get_val(" ?pidnoms", St0),
            Fn = xa_sb_get_val(" ?fnnoms", St0),
            Mk = xa_sb_get_val(" ?efftp", St0),
            Nmk = xa_sb_get_val(" ?effntp", St0),
            Ec = xa_sb_get_val(" ?effcov", St0),
            S0 = xa_avl_put(" ?st0", St0, nil),
            S1 = case (Ncl =:= nil orelse Ncl =:= []) of
                true -> S0;
                false -> xa_avl_put(" ?enclaims", Ncl, S0)
            end,
            S2 = case (Cl =:= nil orelse Cl =:= []) of
                true -> S1;
                false -> xa_avl_put(" ?eclaims", Cl, S1)
            end,
            S3 = case (Tv =:= nil orelse Tv =:= []) of
                true -> S2;
                false -> xa_avl_put(" ?tvar", Tv, S2)
            end,
            S4 = case (Ec =:= nil orelse Ec =:= []) of
                true -> S3;
                false -> xa_avl_put(" ?effcov", Ec, S3)
            end,
            S5 = case (Pn =:= nil orelse Pn =:= []) of
                true -> S4;
                false -> xa_avl_put(" ?pidnoms", Pn, S4)
            end,
            S6 = case (Fn =:= nil orelse Fn =:= []) of
                true -> S5;
                false -> xa_avl_put(" ?fnnoms", Fn, S5)
            end,
            S7 = case (Nmk =:= nil orelse Nmk =:= []) of
                true -> S6;
                false -> xa_avl_put(" ?effntp", Nmk, S6)
            end,
            al_cons(case (Mk =:= nil orelse Mk =:= []) of
    true -> S7;
    false -> xa_avl_put(" ?efftp", Mk, S7)
end, Gid)
    end.

%% Records the enclosing function name `fn` in `dyn`'s substitution under `" ?fn"` so deep diagnostics name it.
xa_gtyp_with_fn(Fn, Dyn) ->
    case is_list(Fn) of
        true -> al_cons(xa_avl_put(" ?fn", Fn, al_car(Dyn)), al_cdr(Dyn));
        false -> Dyn
    end.

%% True when the substitution `subst` of a generic-checker run (`xa-gtyp-init-dyn`) belongs to a `--strict-types`
%% compile (`" ?strict_tc"` in the module table it holds under `" ?st0"`).
xa_gtyp_subst_strict_p(Subst) ->
    St0 = xa_sb_get_val(" ?st0", Subst),
    ((not (St0 =:= nil orelse St0 =:= [])) andalso (not al_null(xa_sb_get_val(" ?strict_tc", St0)))).

%% True when string atom `s` is a known scalar or bare container name carrying no hidden effect parameter or
%% function type (`"fn"` and `"__het__"` are excluded, and unknown atoms fail closed).
xa_gtyp_eff_opaque_atom_ok_p(S) ->
    case xa_sym_lit_p(S) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_str_in(
                S,
                "i64",
                "f64",
                "f32",
                "i32",
                "u8",
                "bool",
                "str",
                "sym",
                "nil",
                "slice",
                "strbuf",
                "ext-bytes",
                "mut-bytes",
                "pid"
            ) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_str_in(S, "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xa_str_in(S, "vec", "list", "pvec", "map", "pair", "tuple", "future", "__err__")
                    end
            end
    end.

%% Builtin generic container constructors whose type arguments alone determine effect opacity.
xa_gtyp_eff_opaque_builtin_g_p(Nm) ->
    xa_str_in(Nm, "vec", "list", "pvec", "map", "pair", "tuple", "pid", "future").

%% True when a nominal type's formal parameter list `tps` declares any effect parameter (leading `!`).
xa_gtyp_tparams_has_eff_p(Tps) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> nil;
        false -> case (is_list(al_car(Tps)) andalso (al_len(al_car(Tps)) > 0) andalso (al_at(al_car(Tps), 0) =:= 33)) of
            true -> true;
            false -> xa_gtyp_tparams_has_eff_p(al_cdr(Tps))
        end
    end.

%% Maps every non-effect formal type parameter in `tps` to the effect-free scalar `"i64"` so expanding a generic
%% nominal type's body checks only concrete types introduced by its declaration (its actual type arguments are
%% checked directly on the worklist).
xa_gtyp_eff_opaque_tmap(Tps, Acc) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> Acc;
        false -> xa_gtyp_eff_opaque_tmap(al_cdr(Tps), xa_avl_put(al_car(Tps), "i64", Acc))
    end.

%% Resolves nominal struct/ADT `nm` through `st0`'s `" ?typmeta:"` table for `xa-gtyp-eff-opaque-p`, skipping
%% already-visited names (`seen`) to terminate on recursive declarations, failing closed on missing metadata,
%% effect-parameterized headers, or unapplied generics, and returning `(opaque . (rem . seen))`.
xa_gtyp_eff_opaque_nom_expand(Nm, Targs, HasArgs, Rem, St0, Seen) ->
    case al_truthy(xa_sb_has_p(Nm, Seen)) of
        true -> [nil | al_cons(Rem, Seen)];
        false ->
            Tm = case (St0 =:= nil orelse St0 =:= []) of
                true -> nil;
                false -> xa_sb_get_val((" ?typmeta:" ++ Nm), St0)
            end,
            case (Tm =:= nil orelse Tm =:= []) of
                true -> [true];
                false -> case ((HasArgs =:= nil orelse HasArgs =:= []) andalso (al_nth(0, Tm) > 0)) of
                    true -> [true];
                    false -> case al_truthy(xa_gtyp_tparams_has_eff_p(al_nth(1, Tm))) of
                        true -> [true];
                        false -> case (al_truthy(HasArgs) andalso (xa_list_len(Targs) < al_nth(0, Tm))) of
                            true -> [true];
                            false -> Tmap = case al_truthy(HasArgs) of
                                true -> xa_gtyp_eff_opaque_tmap(al_nth(1, Tm), nil);
                                false -> nil
                            end,
                            Rawts = case al_truthy(al_nth(3, Tm)) of
                                true -> xa_data_vars_raw_types(al_nth(2, Tm), nil);
                                false -> al_nth(2, Tm)
                            end,
                            Ftys = xa_gtyp_raw_list(Rawts, Tmap, St0, nil),
                            Seen1 = xa_sb_put(Nm, true, Seen),
                            [nil | al_cons(xa_rev_prepend(Ftys, Rem), Seen1)]
                        end
                    end
                end
            end
    end.

%% Explicit-stack structural test whether a type term may carry an effect that runtime guards cannot see: a
%% function type (bare `"fn"` or `("fn" ...)`), an effect argument (`(Router !io)` and `(Router !pure)` share one
%% runtime layout), a type/unification variable, or a nominal `struct`/`data` type whose declared fields/payloads
%% transitively reach one (resolved via `st0` with cycle detection `seen`). Walks type-AST constructors explicitly
%% (never raw cons tails) and fails closed on unknown forms or budget exhaustion, so closed-union checking stays
%% member-order-independent and blocks monomorphic struct/ADT wrappers holding effect-parameterized values.
xa_gtyp_eff_opaque_p(Stk, Subst, St0, Seen, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            T0 = xa_gtyp_deref(al_car(Stk), Subst),
            Rem = al_cdr(Stk),
            case (N > (4 * xa_gtyp_size_lim())) of
                true -> true;
                false -> case (T0 =:= nil orelse T0 =:= []) of
                    true -> xa_gtyp_eff_opaque_p(Rem, Subst, St0, Seen, (N + 1));
                    false -> case is_list(T0) of
                        true -> case al_truthy(xa_gtyp_eff_opaque_atom_ok_p(T0)) of
                            true -> xa_gtyp_eff_opaque_p(Rem, Subst, St0, Seen, (N + 1));
                            false -> case al_truthy(xa_typ_is_struct_p(T0)) of
                                true -> Er = xa_gtyp_eff_opaque_nom_expand(al_sub(T0, 7, al_len(T0)), nil, nil, Rem, St0, Seen),
                                case al_truthy(al_car(Er)) of
                                    true -> true;
                                    false -> xa_gtyp_eff_opaque_p(al_car(al_cdr(Er)), Subst, St0, al_cdr(al_cdr(Er)), (N + 1))
                                end;
                                false -> true
                            end
                        end;
                        false -> case al_null((is_list(T0) andalso T0 =/= [])) of
                            true -> true;
                            false -> case al_truthy(xa_str_in(al_car(T0), "eff", "tp", "uv", "fn", "poly")) of
                                true -> true;
                                false -> case ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "m")) of
                                    true -> Nm = al_nth(1, T0),
                                    Targs = al_nth(2, T0),
                                    Lits = xa_nth_safe(3, T0),
                                    S1 = xa_rev_prepend(
                                        Targs,
                                        case (is_list(Lits) andalso Lits =/= []) of
                                            true -> xa_rev_prepend(Lits, Rem);
                                            false -> Rem
                                        end
                                    ),
                                    case al_truthy(xa_gtyp_eff_opaque_builtin_g_p(Nm)) of
                                        true -> xa_gtyp_eff_opaque_p(S1, Subst, St0, Seen, (N + 1));
                                        false ->
                                            Er_1 = xa_gtyp_eff_opaque_nom_expand(Nm, Targs, true, S1, St0, Seen),
                                            case al_truthy(al_car(Er_1)) of
                                                true -> true;
                                                false -> xa_gtyp_eff_opaque_p(al_car(al_cdr(Er_1)), Subst, St0, al_cdr(al_cdr(Er_1)), (N + 1))
                                            end
                                    end;
                                    false -> case (al_car(T0) =:= "h") of
                                        true -> Lits_1 = xa_nth_safe(2, T0),
                                        case (is_list(Lits_1) andalso Lits_1 =/= []) of
                                            true -> xa_gtyp_eff_opaque_p(xa_rev_prepend(Lits_1, Rem), Subst, St0, Seen, (N + 1));
                                            false -> true
                                        end;
                                        false -> case ((al_car(T0) =:= "or") orelse (al_car(T0) =:= "values")) of
                                            true -> xa_gtyp_eff_opaque_p(xa_rev_prepend(al_nth(1, T0), Rem), Subst, St0, Seen, (N + 1));
                                            false -> case (al_car(T0) =:= "?") of
                                                true -> xa_gtyp_eff_opaque_p(al_cons(al_nth(1, T0), Rem), Subst, St0, Seen, (N + 1));
                                                false -> case (al_car(T0) =:= "u") of
                                                    true -> xa_gtyp_eff_opaque_p([al_nth(1, T0) | al_cons(al_nth(2, T0), Rem)], Subst, St0, Seen, (N + 1));
                                                    false -> case (al_car(T0) =:= "vn") of
                                                        true -> xa_gtyp_eff_opaque_p(al_cons(al_nth(2, T0), Rem), Subst, St0, Seen, (N + 1));
                                                        false -> true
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

%% Gradual `any` (the unifier's `nil`) or an earlier `__err__` against a closed union in a container argument: `any`
%% is consistent with every type, a union included, exactly as `(pair sym i64)` meets `(pair sym any)`, unless the
%% union holds an effect-opaque member (`xa-gtyp-eff-opaque-p`), which keeps the closed-union guard.
xa_gtyp_gradual_union_ok_p(Da, Db, Subst) ->
    St0 = xa_sb_get_val(" ?st0", Subst),
    case (((Da =:= nil orelse Da =:= []) orelse (Da =:= "__err__")) andalso al_truthy(xa_gtyp_or_p(Db))) of
        true -> al_null(xa_gtyp_eff_opaque_p([Db], Subst, St0, nil, 0));
        false -> case (((Db =:= nil orelse Db =:= []) orelse (Db =:= "__err__")) andalso al_truthy(xa_gtyp_or_p(Da))) of
            true -> al_null(xa_gtyp_eff_opaque_p([Da], Subst, St0, nil, 0));
            false -> nil
        end
    end.

%% Invariance guard for a container's type argument: a closed union may only meet an identical union
%% there, because `(map (or i64 str) V)` and `(map i64 V)` must stay distinct types. An open type variable
%% is the exception: `(get m 1)` instantiates `(map K V)`, and binding `K` to the union itself keeps both
%% sides identical, so union-keyed containers reach every generic builtin and user generic. Gradual `any`
%% meets an effect-free union in either direction (`xa-gtyp-gradual-union-ok-p`).
xa_gtyp_inv_arg_ok_p(A, B, Subst) ->
    Da = xa_gtyp_deref(A, Subst),
    Db = xa_gtyp_deref(B, Subst),
    case (al_truthy(xa_gtyp_open_uv_p(Da)) orelse al_truthy(xa_gtyp_open_uv_p(Db))) of
        true -> true;
        false -> case al_truthy(xa_gtyp_gradual_union_ok_p(Da, Db, Subst)) of
            true -> true;
            false -> case al_truthy(xa_sym_union_widen_ok_p(Da, Db)) of
                true -> true;
                false -> case (al_truthy(xa_gtyp_or_p(Da)) andalso al_truthy(xa_gtyp_or_p(Db))) of
                    true -> xa_gtyp_or_set_eq_p(al_nth(1, Da), al_nth(1, Db));
                    false -> case al_truthy(xa_gtyp_or_p(Da)) of
                        true -> nil;
                        false -> case al_truthy(xa_gtyp_or_p(Db)) of
                            true -> nil;
                            false -> true
                        end
                    end
                end
            end
        end
    end.

%% Element-position guard for the covariant containers `(list T)`, `(vec T)`, `(pvec T)` and `(map K V)` values:
%% a narrower actual element may flow into a wider closed union or a nullable `(? T)` whose inner type accepts it,
%% an open type variable binds to an actual union element, and an effect-free union element also flows into gradual
%% `any` (`xa-gtyp-gradual-union-ok-p`), while narrowing into a smaller union or concrete non-union element stays rejected.
xa_gtyp_cov_arg_ok_p(A, B, Subst) ->
    Da = xa_gtyp_deref(A, Subst),
    Db = xa_gtyp_deref(B, Subst),
    case al_truthy(xa_gtyp_gradual_union_ok_p(Da, Db, Subst)) of
        true -> true;
        false -> case ((is_list(Db) andalso Db =/= []) andalso (al_car(Db) =:= "?")) of
            true -> xa_gtyp_cov_arg_ok_p(Da, al_nth(1, Db), Subst);
            false -> case al_truthy(xa_sym_union_widen_ok_p(Da, Db)) of
                true -> true;
                false -> case (al_truthy(xa_gtyp_or_p(Da)) andalso al_truthy(xa_gtyp_or_p(Db))) of
                    true -> xa_gtyp_or_subset_p(al_nth(1, Da), al_nth(1, Db));
                    false -> case (al_truthy(xa_gtyp_or_p(Da)) andalso al_null(xa_gtyp_open_uv_p(Db))) of
                        true -> nil;
                        false -> true
                    end
                end
            end
        end
    end.

%% Order-insensitive equality of two optional effect terms (`nil` or `("eff" mask evars)`), used by invariant
%% container comparison (`(pid ...)`) so `(!e1 !e2)` and `(!e2 !e1)` denote the same effect set.
xa_gtyp_eff_eq_p(E1, E2) ->
    case ((E1 =:= nil orelse E1 =:= []) andalso (E2 =:= nil orelse E2 =:= [])) of
        true -> true;
        false -> case ((E1 =:= nil orelse E1 =:= []) orelse (E2 =:= nil orelse E2 =:= [])) of
            true -> nil;
            false -> case al_truthy(xa_gtyp_eff_sub_p(E1, E2)) of true -> xa_gtyp_eff_sub_p(E2, E1); false -> nil end
        end
    end.

%% Explicit-stack structural equality for invariant container arguments: `(pid M)` admits exactly one `M`,
%% so every compound (`(? T)`, `(fn ...)` with its effects, `(tuple ...)`, `(vec ...)`, `(pair ...)`,
%% `(list ...)`, `(map ...)`, `(or ...)`, `(pid ...)`, `(future ...)`, structs and ADTs) is compared
%% recursively instead of unifying with a wider or nullable partner. Gradual `any`, `__err__` and unbound
%% `("uv" ...)` slots stay open so inference can still bind them; during `--strict-types` pid re-checking
%% (`" ?spid_rechk"`), an actual bare `pid` outside any nested `(pid M)` protocol also meets a rebound `(pid M)`.
xa_gtyp_inv_eq_loop(Stk, Subst) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            Pr = al_car(Stk),
            Rem = al_cdr(Stk),
            case (al_car(Pr) =:= 'xa-spid-restore') of
                true -> xa_gtyp_inv_eq_loop(Rem, xa_avl_put(" ?spid_rechk", al_cdr(Pr), Subst));
                false ->
                    A = xa_gtyp_deref(al_car(Pr), Subst),
                    B = xa_gtyp_deref(al_cdr(Pr), Subst),
                    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
                        true -> xa_gtyp_inv_eq_loop(Rem, Subst);
                        false -> case ((A =:= "__err__") orelse (B =:= "__err__")) of
                            true -> xa_gtyp_inv_eq_loop(Rem, Subst);
                            false -> case (((is_list(A) andalso A =/= []) andalso (al_car(A) =:= "uv")) orelse
                                ((is_list(B) andalso B =/= []) andalso (al_car(B) =:= "uv"))) of
                                true -> xa_gtyp_inv_eq_loop(Rem, Subst);
                                false -> case ((not al_null(maps:get(" ?spid_rechk", Subst, nil))) andalso
                                    (A =:= "pid") andalso
                                    (is_list(B) andalso B =/= []) andalso
                                    (al_car(B) =:= "g") andalso
                                    (al_nth(1, B) =:= "pid")) of
                                    true -> xa_gtyp_inv_eq_loop(Rem, Subst);
                                    false -> case (is_list(A) andalso is_list(B)) of
                                        true -> case (A =:= B) of
                                            true -> xa_gtyp_inv_eq_loop(Rem, Subst);
                                            false -> nil
                                        end;
                                        false -> case (al_null((is_list(A) andalso A =/= [])) orelse al_null((is_list(B) andalso B =/= []))) of
                                            true -> case (A =:= B) of
                                                true -> xa_gtyp_inv_eq_loop(Rem, Subst);
                                                false -> nil
                                            end;
                                            false -> case (al_truthy(xa_gtrec_term_p(A)) andalso al_truthy(xa_gtrec_term_p(B))) of
                                                true -> R = xa_gtrec_inv_eq_push(A, B, Subst, Rem),
                                                case (R =:= fail) of
                                                    true -> nil;
                                                    false -> xa_gtyp_inv_eq_loop(R, Subst)
                                                end;
                                                false -> case al_null((al_car(A) =:= al_car(B))) of
                                                    true -> nil;
                                                    false -> case al_truthy(xa_gtyp_or_p(A)) of
                                                        true -> case (al_truthy(xa_gtyp_or_p(B)) andalso al_truthy(xa_gtyp_or_set_eq_p(al_nth(1, A), al_nth(1, B)))) of
                                                            true -> xa_gtyp_inv_eq_loop(Rem, Subst);
                                                            false -> nil
                                                        end;
                                                        false -> case (al_car(A) =:= "?") of
                                                            true -> xa_gtyp_inv_eq_loop(al_cons(al_cons(al_nth(1, A), al_nth(1, B)), Rem), Subst);
                                                            false -> case (al_car(A) =:= "u") of
                                                                true -> xa_gtyp_inv_eq_loop(
                                                                    [al_cons(al_nth(1, A), al_nth(1, B)) | al_cons(al_cons(al_nth(2, A), al_nth(2, B)), Rem)],
                                                                    Subst
                                                                );
                                                                false -> case (al_car(A) =:= "tp") of
                                                                    true -> case (al_nth(1, A) =:= al_nth(1, B)) of
                                                                        true -> xa_gtyp_inv_eq_loop(Rem, Subst);
                                                                        false -> nil
                                                                    end;
                                                                    false -> case (al_car(A) =:= "eff") of
                                                                        true -> case al_truthy(xa_gtyp_eff_eq_p(A, B)) of
                                                                            true -> xa_gtyp_inv_eq_loop(Rem, Subst);
                                                                            false -> nil
                                                                        end;
                                                                        false -> case (al_car(A) =:= "fn") of
                                                                            true -> case ((xa_list_len(al_nth(1, A)) =:= xa_list_len(al_nth(1, B))) andalso
                                                                                al_truthy(xa_gtyp_eff_eq_p(xa_gtyp_fn_eff(A), xa_gtyp_fn_eff(B)))) of
                                                                                true ->
                                                                                    xa_gtyp_inv_eq_loop(
                                                                                        xa_gtyp_push_pairs(al_nth(1, A), al_nth(1, B), al_cons(al_cons(al_nth(2, A), al_nth(2, B)), Rem)),
                                                                                        Subst
                                                                                    );
                                                                                false -> nil
                                                                            end;
                                                                            false -> case (al_car(A) =:= "values") of
                                                                                true -> case (xa_list_len(al_nth(1, A)) =:= xa_list_len(al_nth(1, B))) of
                                                                                    true -> xa_gtyp_inv_eq_loop(xa_gtyp_push_pairs(al_nth(1, A), al_nth(1, B), Rem), Subst);
                                                                                    false -> nil
                                                                                end;
                                                                                false -> case (al_car(A) =:= "vn") of
                                                                                    true -> case ((al_nth(1, A) =:= al_nth(1, B)) andalso
                                                                                        (xa_vecn_deref_len(al_nth(3, A), Subst) =:= xa_vecn_deref_len(al_nth(3, B), Subst))) of
                                                                                        true -> xa_gtyp_inv_eq_loop(al_cons(al_cons(al_nth(2, A), al_nth(2, B)), Rem), Subst);
                                                                                        false -> nil
                                                                                    end;
                                                                                    false -> case ((al_car(A) =:= "g") orelse (al_car(A) =:= "m")) of
                                                                                        true -> case ((al_nth(1, A) =:= al_nth(1, B)) andalso
                                                                                            (xa_list_len(al_nth(2, A)) =:= xa_list_len(al_nth(2, B)))) of
                                                                                            true ->
                                                                                                case ((al_nth(1, A) =:= "pid") andalso (not al_null(maps:get(" ?spid_rechk", Subst, nil)))) of
                                                                                                    true ->
                                                                                                        xa_gtyp_inv_eq_loop(
                                                                                                            xa_gtyp_push_pairs(al_nth(2, A), al_nth(2, B), al_cons(al_cons('xa-spid-restore', true), Rem)),
                                                                                                            xa_avl_put(" ?spid_rechk", nil, Subst)
                                                                                                        );
                                                                                                    false -> xa_gtyp_inv_eq_loop(xa_gtyp_push_pairs(al_nth(2, A), al_nth(2, B), Rem), Subst)
                                                                                                end;
                                                                                            false -> nil
                                                                                        end;
                                                                                        false -> case ((al_car(A) =:= "h") andalso
                                                                                            (al_nth(1, A) =:= al_nth(1, B)) andalso
                                                                                            al_pairp(xa_nth_safe(2, A)) andalso
                                                                                            al_pairp(xa_nth_safe(2, B)) andalso
                                                                                            (xa_list_len(al_nth(2, A)) =:= xa_list_len(al_nth(2, B)))) of
                                                                                            true -> xa_gtyp_inv_eq_loop(xa_gtyp_push_pairs(al_nth(2, A), al_nth(2, B), Rem), Subst);
                                                                                            false -> case (A =:= B) of
                                                                                                true -> xa_gtyp_inv_eq_loop(Rem, Subst);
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
    end.

%% True when `tps` declares at least one effect parameter (a `"!e"` entry).
xa_gtyp_has_effparam_p(Tps) ->
    case al_null((is_list(Tps) andalso Tps =/= [])) of
        true -> nil;
        false -> case (is_list(al_car(Tps)) andalso (al_len(al_car(Tps)) > 1) andalso (al_at(al_car(Tps), 0) =:= 33)) of
            true -> true;
            false -> xa_gtyp_has_effparam_p(al_cdr(Tps))
        end
    end.

%% `(name tps raw-field-types)` for every user nominal in `st0` declaring an effect parameter, an ADT's
%% variant field types flattened, forming the input of the variance fixpoint.
xa_gtyp_effvar_decls(Keys, St0, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            K = al_car(Keys),
            case (is_list(K) andalso (al_len(K) > 10) andalso al_truthy(string_eq_at(K, 0, " ?typmeta:"))) of
                true ->
                    Tm = maps:get(K, St0, nil),
                    xa_gtyp_effvar_decls(
                        al_cdr(Keys),
                        St0,
                        case al_truthy(xa_gtyp_has_effparam_p(al_nth(1, Tm))) of
                            true ->
                                al_cons([
                            al_sub(K, 10, al_len(K)),
                            al_nth(1, Tm),
                            case al_truthy(xa_nth_safe(3, Tm)) of
                                true -> xa_data_vars_raw_types(al_nth(2, Tm), nil);
                                false -> al_nth(2, Tm)
                            end
                        ], Acc);
                            false -> Acc
                        end
                    );
                false -> xa_gtyp_effvar_decls(al_cdr(Keys), St0, Acc)
            end
    end.

%% Flips the polarity of a stored function's parameter position; an invariant position stays invariant.
xa_gtyp_ev_flip(Pol) ->
    case (Pol =:= pos) of
        true -> neg;
        false -> case (Pol =:= neg) of
            true -> pos;
            false -> inv
        end
    end.

%% Pushes every member of `xs` onto the variance walk stack at polarity `pol`.
xa_gtyp_ev_push(Xs, Pol, Rem) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> Rem;
        false -> xa_gtyp_ev_push(al_cdr(Xs), Pol, al_cons(al_cons(al_car(Xs), Pol), Rem))
    end.

%% Pushes a nominal application's type arguments at the polarity its own variance entry allows: a covariant
%% effect slot keeps `pol`, every other slot is invariant.
xa_gtyp_ev_push_nom(Args, Flags, Pol, Rem) ->
    case al_null((is_list(Args) andalso Args =/= [])) of
        true -> Rem;
        false ->
            xa_gtyp_ev_push_nom(
                al_cdr(Args),
                case (is_list(Flags) andalso Flags =/= []) of
                    true -> al_cdr(Flags);
                    false -> nil
                end,
                Pol,
                al_cons(al_cons(al_car(Args), case ((is_list(Flags) andalso Flags =/= []) andalso al_truthy(al_car(Flags))) of
                    true -> Pol;
                    false -> inv
                end), Rem)
            )
    end.

%% Explicit-stack walk of one declaration's raw field types collecting, into AVL set `bad`, every effect
%% parameter occurring at a non-covariant position.
xa_gtyp_ev_scan(Stk, Tbl, Bad, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Bad;
        false ->
            _C = xa_gtyp_size_chk(N, (4 * xa_gtyp_size_lim())),
            It = al_car(Stk),
            X = al_car(It),
            Pol = al_cdr(It),
            Rem = al_cdr(Stk),
            N1 = (N + 1),
            case is_atom(X) of
                true -> Sy = case (X =:= nil orelse X =:= []) of
                    true -> "";
                    false -> string:lowercase(al_str(X))
                end,
                xa_gtyp_ev_scan(
                    Rem,
                    Tbl,
                    case ((al_len(Sy) > 1) andalso (al_at(Sy, 0) =:= 33) andalso al_null((Pol =:= pos))) of
                        true -> xa_sb_put(Sy, true, Bad);
                        false -> Bad
                    end,
                    N1
                );
                false -> case (al_null((is_list(X) andalso X =/= [])) orelse al_null(xa_proper_list_p(X))) of
                    true -> xa_gtyp_ev_scan(Rem, Tbl, Bad, N1);
                    false -> case al_truthy(xa_eff_list_targ_p(X)) of
                        true -> xa_gtyp_ev_scan(xa_gtyp_ev_push(X, Pol, Rem), Tbl, Bad, N1);
                        false -> case al_null(is_atom(al_car(X))) of
                            true -> xa_gtyp_ev_scan(xa_gtyp_ev_push(X, inv, Rem), Tbl, Bad, N1);
                            false -> Hs = string:lowercase(al_str(al_car(X))),
                            Hit = xa_avl_get(string:lowercase(al_str(al_car(X))), Tbl),
                            case (Hs =:= "fn") of
                                true -> Ps = xa_nth_safe(1, X),
                                xa_gtyp_ev_scan(
                                    xa_gtyp_ev_push(
                                        al_cdr(al_cdr(X)),
                                        Pol,
                                        case al_truthy(xa_proper_list_p(Ps)) of
                                            true -> xa_gtyp_ev_push(Ps, xa_gtyp_ev_flip(Pol), Rem);
                                            false -> Rem
                                        end
                                    ),
                                    Tbl,
                                    Bad,
                                    N1
                                );
                                false -> case al_truthy(xa_str_in(Hs, "list", "vec", "pvec", "pair", "tuple", "?", "or", "values", "future")) of
                                    true -> xa_gtyp_ev_scan(xa_gtyp_ev_push(al_cdr(X), Pol, Rem), Tbl, Bad, N1);
                                    false -> case (Hs =:= "map") of
                                        true -> xa_gtyp_ev_scan(
                                            xa_gtyp_ev_push(al_cdr(al_cdr(X)), Pol, xa_gtyp_ev_push([xa_nth_safe(1, X)], inv, Rem)),
                                            Tbl,
                                            Bad,
                                            N1
                                        );
                                        false -> case (not (Hit =:= nil orelse Hit =:= [])) of
                                            true -> xa_gtyp_ev_scan(xa_gtyp_ev_push_nom(al_cdr(X), al_cdr(Hit), Pol, Rem), Tbl, Bad, N1);
                                            false -> xa_gtyp_ev_scan(xa_gtyp_ev_push(al_cdr(X), inv, Rem), Tbl, Bad, N1)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Variance flags for one declaration: an effect parameter is covariant (`t`) unless `bad` holds its name,
%% and every value type parameter stays invariant (`nil`).
xa_gtyp_ev_flags(Tps, Bad, Acc) ->
    case al_null((is_list(Tps) andalso Tps =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_gtyp_ev_flags(
                al_cdr(Tps),
                Bad,
                al_cons((is_list(al_car(Tps)) andalso
                    (al_len(al_car(Tps)) > 1) andalso
                    (al_at(al_car(Tps), 0) =:= 33) andalso
                    al_null(xa_sb_has_p(string:lowercase(al_car(Tps)), Bad))), Acc)
            )
    end.

%% One fixpoint pass rescanning every declaration under the current table; returns `(changed . tbl)`.
xa_gtyp_ev_pass(Decls, Tbl, Changed) ->
    case (Decls =:= nil orelse Decls =:= []) of
        true -> al_cons(Changed, Tbl);
        false ->
            D = al_car(Decls),
            Nm = al_nth(0, D),
            Nf = xa_gtyp_ev_flags(
                al_nth(1, D),
                xa_gtyp_ev_scan(xa_gtyp_ev_push(al_nth(2, D), pos, nil), Tbl, nil, 0),
                nil
            ),
            Old = xa_avl_get(Nm, Tbl),
            case (al_cdr(Old) =:= Nf) of
                true -> xa_gtyp_ev_pass(al_cdr(Decls), Tbl, Changed);
                false -> xa_gtyp_ev_pass(al_cdr(Decls), xa_avl_put(Nm, Nf, Tbl), true)
            end
    end.

%% Greatest fixpoint of the variance table: each changing pass demotes at least one covariant effect parameter, so `rounds`
%% (one per declared effect parameter, plus the confirming pass) suffices; an exhausted budget fails closed with an empty, all-invariant table.
xa_gtyp_ev_fix(Decls, Tbl, Rounds) ->
    case (Rounds =< 0) of
        true -> nil;
        false ->
            R = xa_gtyp_ev_pass(Decls, Tbl, nil),
            case al_truthy(al_car(R)) of
                true -> xa_gtyp_ev_fix(Decls, al_cdr(R), al_wrap((Rounds - 1)));
                false -> al_cdr(R)
            end
    end.

%% Seeds every declaration's effect parameters as covariant before the fixpoint demotes them.
xa_gtyp_ev_seed(Decls, Tbl) ->
    case (Decls =:= nil orelse Decls =:= []) of
        true -> Tbl;
        false ->
            xa_gtyp_ev_seed(
                al_cdr(Decls),
                xa_avl_put(al_nth(0, al_car(Decls)), xa_gtyp_ev_flags(al_nth(1, al_car(Decls)), nil, nil), Tbl)
            )
    end.

%% Effect-parameter variance table for every user nominal in `st0`, keyed by the lowercase declaration name
%% and holding one flag per declared type parameter (`t` marks a covariant effect parameter).
xa_gtyp_effvar_tbl(Keys, St0) ->
    case (St0 =:= nil orelse St0 =:= []) of
        true -> nil;
        false ->
            Decls = xa_gtyp_effvar_decls(Keys, St0, nil),
            case (Decls =:= nil orelse Decls =:= []) of
                true -> nil;
                false -> xa_gtyp_ev_fix(Decls, xa_gtyp_ev_seed(Decls, nil), (xa_gtyp_ev_nparams(Decls, 0) + 1))
            end
    end.

%% True when type-argument position `idx` of user nominal `nm` is an effect parameter proven covariant, so a
%% narrower effect set may flow into it and two branches may union there.
xa_gtyp_eff_cov_at_p(Nm, Idx, Subst) ->
    Tbl = xa_sb_get_val(" ?effcov", Subst),
    case (Tbl =:= nil orelse Tbl =:= []) of
        true -> nil;
        false ->
            Hit = xa_avl_get(Nm, Tbl),
            ((not (Hit =:= nil orelse Hit =:= [])) andalso (not al_null(xa_nth_safe(Idx, al_cdr(Hit)))))
    end.

%% Replaces each covariant effect argument of nominal `name` with the union of both branches' effects, so the
%% element-wise branch join widens `(Route !pure)` and `(Route !io)` to `(Route !io)`; every other position
%% keeps the value from `xs`.
xa_gtyp_join_ev_args(Name, Xs, Ys, Idx, Subst, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Ys =:= nil orelse Ys =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            Da = xa_gtyp_deref(al_car(Xs), Subst),
            Db = xa_gtyp_deref(al_car(Ys), Subst),
            xa_gtyp_join_ev_args(
                Name,
                al_cdr(Xs),
                al_cdr(Ys),
                (Idx + 1),
                Subst,
                al_cons(case (al_truthy(xa_gtyp_eff_cov_at_p(Name, Idx, Subst)) andalso
                    (is_list(Da) andalso Da =/= []) andalso
                    (al_car(Da) =:= "eff") andalso
                    (is_list(Db) andalso Db =/= []) andalso
                    (al_car(Db) =:= "eff")) of
                    true -> xa_gtyp_join_eff(Da, Db);
                    false -> al_car(Xs)
                end, Acc)
            )
    end.

%% Variance of a container's type arguments: `strict` structural equality for `(pid M)` message protocols,
%% `cov` for immutable `list`/`vec`/`pvec` elements, and the closed-union guard for every other container.
xa_gtyp_inv_mode(Name) ->
    case al_truthy(xa_gtrec_name_p(Name)) of
        true -> cov;
        false -> case (Name =:= "pid") of
            true -> strict;
            false -> case ((Name =:= "list") orelse (Name =:= "vec") orelse (Name =:= "pvec")) of
                true -> cov;
                false -> inv
            end
        end
    end.

%% Variance mode of one type-argument position: `pid` `'strict`, immutable `list`/`vec`/`pvec` and a `map` value
%% `'cov`, every other builtin `'inv` (read like `'strict` by `xa-gtyp-claim-any-args-bad-p`), a user generic its
%% `" ?tvar"` variance.
xa_gtyp_inv_mode_at(Name, Mode, Idx, Subst) ->
    case al_truthy(xa_gtrec_name_p(Name)) of
        true -> cov;
        false -> case (Name =:= "pid") of
            true -> strict;
            false -> case al_truthy(xa_str_in(Name, "list", "vec", "pvec")) of
                true -> cov;
                false -> case (Name =:= "map") of
                    true -> case (Idx =:= 1) of
                        true -> cov;
                        false -> inv
                    end;
                    false -> case al_truthy(xa_str_in(Name, "pair", "tuple", "future")) of
                        true -> inv;
                        false -> Tvtbl = case (Subst =:= nil orelse Subst =:= []) of
                            true -> nil;
                            false -> xa_sb_get_val(" ?tvar", Subst)
                        end,
                        case (Tvtbl =:= nil orelse Tvtbl =:= []) of
                            true -> Mode;
                            false ->
                                Vs = xa_sb_get_val(Name, Tvtbl),
                                case (Vs =:= nil orelse Vs =:= []) of
                                    true -> Mode;
                                    false ->
                                        V = xa_nth_safe(Idx, Vs),
                                        case (V =:= inv) of
                                            true -> strict;
                                            false -> case (V =:= contra) of
                                                true -> contra;
                                                false -> case (V =:= cov) of
                                                    true -> cov;
                                                    false -> case (V =:= none) of
                                                        true -> inv;
                                                        false -> strict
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

%% Applies the variance `mode` to one container or nominal type-argument position.
xa_gtyp_inv_arg_mode_ok_p(Mode, A, B, Subst) ->
    case (Mode =:= strict) of
        true -> xa_gtyp_inv_eq_loop([al_cons(A, B)], Subst);
        false -> case (Mode =:= contra) of
            true -> xa_gtyp_cov_arg_ok_p(B, A, Subst);
            false -> case (Mode =:= cov) of
                true -> xa_gtyp_cov_arg_ok_p(A, B, Subst);
                false -> xa_gtyp_inv_arg_ok_p(A, B, Subst)
            end
        end
    end.

%% Applies the container or nominal's per-position variance across two parallel type-argument lists.
xa_gtyp_inv_args_ok_p(Name, Mode, As, Bs, Subst, Idx) ->
    case ((As =:= nil orelse As =:= []) orelse (Bs =:= nil orelse Bs =:= [])) of
        true -> true;
        false -> case al_truthy(xa_gtyp_inv_arg_mode_ok_p(
            xa_gtyp_inv_mode_at(Name, Mode, Idx, Subst),
            al_car(As),
            al_car(Bs),
            case ((Name =:= "pid") andalso (not al_null(maps:get(" ?spid_rechk", Subst, nil)))) of
                true -> xa_avl_put(" ?spid_rechk", nil, Subst);
                false -> Subst
            end
        )) of
            true -> xa_gtyp_inv_args_ok_p(Name, Mode, al_cdr(As), al_cdr(Bs), Subst, (Idx + 1));
            false -> nil
        end
    end.

%% Tail-recursively pushes unification pairs for two matching `("g"/"m" name args)` applications honoring
%% per-position variance: `'cov`/`'inv` push `(a . b)`, `'contra` pushes `(b . a)`, and `'strict` pushes
%% both `(a . b)` and `(b . a)` so invariant positions also reject effect-claiming casts to `any`. Nominal
%% `("eff" ...)` arguments keep `(a . b)` because `xa-gtyp-unify-loop-n` already enforces exact effect equality
%% while allowing generated struct constructors (`(Sink any)` -> `(Sink !e)`) to typecheck.
xa_gtyp_push_g_args(Name, Mode, As, Bs, Subst, Idx, Rem) ->
    case ((As =:= nil orelse As =:= []) orelse (Bs =:= nil orelse Bs =:= [])) of
        true -> Rem;
        false ->
            M = xa_gtyp_inv_mode_at(Name, Mode, Idx, Subst),
            A = al_car(As),
            B = al_car(Bs),
            Ad = xa_gtyp_deref(A, Subst),
            Bd = xa_gtyp_deref(B, Subst),
            Effp = (((is_list(Ad) andalso Ad =/= []) andalso (al_car(Ad) =:= "eff")) orelse
                ((is_list(Bd) andalso Bd =/= []) andalso (al_car(Bd) =:= "eff"))),
            Rem1 = case al_truthy(Effp) of
                true -> case al_truthy(xa_gtyp_eff_cov_at_p(Name, Idx, Subst)) of
                    true -> al_cons(['xa-gtyp-eff-cov' | al_cons(A, B)], Rem);
                    false -> al_cons(al_cons(A, B), Rem)
                end;
                false -> case (M =:= strict) of
                    true -> [al_cons(A, B) | al_cons(al_cons(B, A), Rem)];
                    false -> case (M =:= contra) of
                        true -> al_cons(al_cons(B, A), Rem);
                        false -> al_cons(al_cons(A, B), Rem)
                    end
                end
            end,
            xa_gtyp_push_g_args(Name, Mode, al_cdr(As), al_cdr(Bs), Subst, (Idx + 1), Rem1)
    end.

%% True when any position of `name` requires a post-unification variance re-check (`'strict` always, because
%% `xa-gtyp-inv-eq-loop` skips nested open variables; `'inv`/`'contra` when either top-level argument is open).
xa_gtyp_needs_recheck_p(Name, Mode, As, Bs, Subst, Idx) ->
    case ((As =:= nil orelse As =:= []) orelse (Bs =:= nil orelse Bs =:= [])) of
        true -> nil;
        false ->
            M = xa_gtyp_inv_mode_at(Name, Mode, Idx, Subst),
            case (M =:= strict) of
                true -> true;
                false -> case (((M =:= inv) orelse (M =:= contra)) andalso
                    (al_truthy(xa_gtyp_open_uv_p(xa_gtyp_deref(al_car(As), Subst))) orelse
                        al_truthy(xa_gtyp_open_uv_p(xa_gtyp_deref(al_car(Bs), Subst))))) of
                    true -> true;
                    false -> xa_gtyp_needs_recheck_p(Name, Mode, al_cdr(As), al_cdr(Bs), Subst, (Idx + 1))
                end
            end
    end.

%% Queues a re-check of an invariant or contravariant container/nominal's arguments under the live substitution,
%% below the argument pairs so it runs after them.
xa_gtyp_inv_recheck_push(Name, Mode, As, Bs, Subst, Rem) ->
    case al_truthy(xa_gtyp_needs_recheck_p(Name, Mode, As, Bs, Subst, 0)) of
        true -> al_cons(['xa-gtyp-inv-recheck' | [Name, Mode, As, Bs]], Rem);
        false -> Rem
    end.

%% Tests whether any type in `ts` dereferences to an unbound unification variable.
xa_gtyp_any_open_uv_p(Ts, Subst) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> nil;
        false -> case al_truthy(xa_gtyp_open_uv_p(xa_gtyp_deref(al_car(Ts), Subst))) of
            true -> true;
            false -> xa_gtyp_any_open_uv_p(al_cdr(Ts), Subst)
        end
    end.

%% True when any invariant (`'strict`) or contravariant (`'contra`) argument position of two same-head generic
%% applications disagrees structurally (or pairs gradual `any` with an effect-claiming type), excluding nominal
%% `("eff" ...)` arguments so `xa-gtyp-join-eval` keeps raising the direct invariant-effect error on them.
xa_gtyp_args_split_p(Name, Mode, As, Bs, Subst, Idx) ->
    case ((As =:= nil orelse As =:= []) orelse (Bs =:= nil orelse Bs =:= [])) of
        true -> nil;
        false ->
            M = xa_gtyp_inv_mode_at(Name, Mode, Idx, Subst),
            A = xa_gtyp_deref(al_car(As), Subst),
            B = xa_gtyp_deref(al_car(Bs), Subst),
            Effp = ((is_list(A) andalso A =/= []) andalso
                (al_car(A) =:= "eff") andalso
                (is_list(B) andalso B =/= []) andalso
                (al_car(B) =:= "eff")),
            case (((M =:= strict) orelse (M =:= contra)) andalso
                (Effp =:= nil orelse Effp =:= []) andalso
                (al_null(xa_gtyp_inv_eq_loop([al_cons(A, B)], Subst)) orelse
                    al_truthy(xa_gtyp_any_claim_pair_bad_p([al_cons(A, B)], Subst, 0)))) of
                true -> true;
                false -> xa_gtyp_args_split_p(Name, Mode, al_cdr(As), al_cdr(Bs), Subst, (Idx + 1))
            end
    end.

%% True when a join meets two same-head `(pid M)` or invariant/contravariant user generic values whose
%% invariant/contravariant arguments differ. An element-wise join would widen a protocol or sink input, so
%% branch and container joins keep both as the closed union `(or d1 d2)` instead.
xa_gtyp_pid_split_p(D1, D2, Subst) ->
    case (is_list(D1) andalso D1 =/= []) of
        true ->
            case (is_list(D2) andalso D2 =/= []) of
                true ->
                    case (al_car(D1) =:= "g") of
                        true ->
                            case (al_car(D2) =:= "g") of
                                true ->
                                    case (al_nth(1, D1) =:= al_nth(1, D2)) of
                                        true ->
                                            case (xa_list_len(al_nth(2, D1)) =:= xa_list_len(al_nth(2, D2))) of
                                                true ->
                                                    xa_gtyp_args_split_p(
                                                        al_nth(1, D1),
                                                        xa_gtyp_inv_mode(al_nth(1, D1)),
                                                        al_nth(2, D1),
                                                        al_nth(2, D2),
                                                        Subst,
                                                        0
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
    end.

%% Unifies two generic type terms (`t1` actual against `t2` expected) against `(subst . next-uid)` and returns `(ok . updated-dyn)`;
%% an unknown actual fails only against a positively claiming expected type, an unknown expected type only against a negatively claiming actual, and an unknown actual binds the open expected variables to `any`.
xa_gtyp_unify_one(T1, T2, Dyn) ->
    P1 = case xa_gtyp_ja_p(T1) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_gtyp_ea_p(T1)
    end,
    A1 = case (T1 =:= nil orelse T1 =:= []) of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            P1
    end,
    A2 = case (T2 =:= nil orelse T2 =:= []) of
        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
        _ ->
            case xa_gtyp_ja_p(T2) of
                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                _ ->
                    xa_gtyp_ea_p(T2)
            end
    end,
    D2 = case al_truthy(P1) of
        true -> xa_gtyp_deref_raw(T2, al_car(Dyn));
        false -> nil
    end,
    case (al_truthy(P1) andalso al_truthy(xa_gtyp_open_uv_p(D2))) of
        true -> [true | al_cons(xa_avl_put(xa_gtyp_uv_key(al_nth(1, D2)), T1, al_car(Dyn)), al_cdr(Dyn))];
        false -> case (al_truthy(A1) andalso
            al_truthy(xa_gtyp_eff_cast_bad_p(T2, xa_gtyp_absorb_unk_deep(T2, al_car(Dyn))))) of
            true -> al_cons(nil, Dyn);
            false -> case al_truthy(A1) of
                true -> [true | al_cons(xa_gtyp_absorb_unk_deep(T2, al_car(Dyn)), al_cdr(Dyn))];
                false -> case al_truthy(xa_gtrec_map_boundary_p(T1, T2, al_car(Dyn))) of
                    true -> [true | al_cons(xa_gtyp_absorb_unk_deep(T2, al_car(Dyn)), al_cdr(Dyn))];
                    false -> case (al_truthy(A2) andalso al_truthy(xa_gtyp_eff_claim_neg_p(T1, al_car(Dyn)))) of
                        true -> al_cons(nil, Dyn);
                        false -> case (al_truthy(A2) orelse
                            (T1 =:= "__err__") orelse
                            (T2 =:= "__err__") orelse
                            (is_list(T1) andalso (T1 =:= T2))) of
                            true -> al_cons(true, Dyn);
                            false -> Res = xa_gtyp_unify_loop([al_cons(T1, T2)], al_car(Dyn)),
                            [al_car(Res) | al_cons(al_cdr(Res), al_cdr(Dyn))]
                        end
                    end
                end
            end
        end
    end.

%% Directionally checks that actual type `ta` satisfies expected type `tk`: scalar/safe-struct refined rigid parameters
%% upcast to `rk`, polymorphic container refinements (`pair`/`vec`/`map`/`pvec`/`future`) unify through an opaque
%% rigid-element structural view (preventing `any` erasure and concrete element forging), and `"fn"` matches only bare
%% `"fn"`, never unifying in reverse or letting a concrete value forge `a`. A container or callable refinement whose
%% instance owes a negative effect obligation (a generic re-check marks it) meets neither: a bare `fn`, a bare container
%% or one of `any` elements would drop the obligation.
xa_gtyp_compat_one(Ta, Tk, Dyn) ->
    Subst = al_car(Dyn),
    Da = xa_gtyp_deref(Ta, Subst),
    Dk = xa_gtyp_deref(Tk, Subst),
    Dk0 = case ((is_list(Dk) andalso Dk =/= []) andalso (al_car(Dk) =:= "?")) of
        true -> xa_gtyp_deref(al_nth(1, Dk), Subst);
        false -> Dk
    end,
    Rk = xa_gtyp_tp_ref_kind(Da),
    case ((not (Rk =:= nil orelse Rk =:= [])) andalso
        (not (Dk0 =:= nil orelse Dk0 =:= [])) andalso
        (not ((is_list(Dk) andalso Dk =/= []) andalso (al_car(Dk) =:= "uv"))) andalso
        (not ((is_list(Dk0) andalso Dk0 =/= []) andalso (al_car(Dk0) =:= "tp"))) andalso
        al_null(xa_gtyp_eff_cast_bad_p(Dk, Subst)) andalso
        al_null(xa_gtyp_type_has_typed_pid_p(Dk, Subst))) of
        true -> Ur = xa_gtyp_unify_one(Ta, Tk, Dyn),
        case al_truthy(al_car(Ur)) of
            true -> Ur;
            false -> case al_truthy(xa_gtyp_tp_scalar_ref_p(Rk)) of
                true -> xa_gtyp_unify_one(Rk, Dk, Dyn);
                false -> case al_truthy(xa_gtyp_eff_claim_neg_p(Da, Subst)) of
                    true -> al_cons(nil, Dyn);
                    false -> case (Rk =:= "fn") of
                        true -> case (Dk0 =:= "fn") of
                            true -> al_cons(true, Dyn);
                            false -> al_cons(nil, Dyn)
                        end;
                        false -> case al_truthy(xa_gtyp_tp_poly_ref_p(Rk)) of
                            true -> Vw = xa_gtyp_tp_poly_view(Da, Dk0, xa_gtyp_subst_strict_p(Subst)),
                            case (Vw =:= nil orelse Vw =:= []) of
                                true -> al_cons(nil, Dyn);
                                false -> xa_gtyp_unify_one(Vw, Dk, Dyn)
                            end;
                            false -> al_cons(nil, Dyn)
                        end
                    end
                end
            end
        end;
        false -> xa_gtyp_unify_one(Ta, Tk, Dyn)
    end.

%% Explicit-stack test whether the bottom type `"__err__"` occurs anywhere in the type term `t0` as written (bound
%% unification variables are not followed), visiting at most 4x `xa-gtyp-size-lim` cons cells (past that, `t`).
xa_gtyp_lit_bot_p(T0) ->
    xa_gtyp_lit_bot_loop([T0], 0).

%% Worker of `xa-gtyp-lit-bot-p` walking every cons cell of the pending terms `stk`.
xa_gtyp_lit_bot_loop(Stk, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (N > (4 * xa_gtyp_size_lim())) of
            true -> true;
            false -> case al_pairp(al_car(Stk)) of
                true -> xa_gtyp_lit_bot_loop([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], (N + 1));
                false -> case (al_car(Stk) =:= "__err__") of
                    true -> true;
                    false -> xa_gtyp_lit_bot_loop(al_cdr(Stk), (N + 1))
                end
            end
        end
    end.

%% Explicit-stack test whether the bottom type `"__err__"` occurs anywhere in the type term `t0`, also inside the
%% bindings `subst` gives its unification variables (bounded like `xa-gtyp-lit-bot-p`).
xa_gtyp_has_bot_p(T0, Subst) ->
    xa_gtyp_has_bot_loop([T0], Subst, 0, nil).

%% Worker of `xa-gtyp-has-bot-p`; a bound `("uv" id)` cell also queues the binding it dereferences to, once per variable
%% (`seen`), so a binding shared through an exponential DAG of variables is walked a single time.
xa_gtyp_has_bot_loop(Stk, Subst, N, Seen) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case (N > (4 * xa_gtyp_size_lim())) of
            true -> true;
            false -> case al_pairp(al_car(Stk)) of
                true -> X = al_car(Stk),
                S1 = [al_car(X) | al_cons(al_cdr(X), al_cdr(Stk))],
                Uvp = ((al_car(X) =:= "uv") andalso al_pairp(al_cdr(X))),
                Key = case al_truthy(Uvp) of
                    true -> xa_gtyp_uv_key(al_nth(1, X));
                    false -> nil
                end,
                case (al_truthy(Uvp) andalso (not al_null(xa_sb_has_p(Key, Seen)))) of
                    true -> xa_gtyp_has_bot_loop(al_cdr(Stk), Subst, (N + 1), Seen);
                    false -> case al_truthy(Uvp) of
                        true -> D = xa_gtyp_deref(X, Subst),
                        xa_gtyp_has_bot_loop(
                            case ((is_list(D) andalso D =/= []) andalso (al_car(D) =:= "uv")) of
                                true -> al_cdr(Stk);
                                false -> al_cons(D, al_cdr(Stk))
                            end,
                            Subst,
                            (N + 1),
                            xa_avl_put(Key, true, Seen)
                        );
                        false -> xa_gtyp_has_bot_loop(S1, Subst, (N + 1), Seen)
                    end
                end;
                false -> case (al_car(Stk) =:= "__err__") of
                    true -> true;
                    false -> xa_gtyp_has_bot_loop(al_cdr(Stk), Subst, (N + 1), Seen)
                end
            end
        end
    end.

%% Bottom-filling retention for a check that accepted actual `a` into the expected or accumulated type `e`. The unifier
%% lets a bottom slot (`"__err__"`: a phantom `None` payload, a provably empty list) accept any value, so a check that
%% keeps `e` keeps it with each bottom slot replaced by `a`'s matching slot; otherwise `car`, `Some-v` and friends
%% would read a concrete (say `!io`-carrying) value back as bottom, which every type accepts. Slots `a` does not line
%% up with become gradual `any`, and function parameters keep `e`'s (contravariant) types.
xa_gtyp_bot_fill(A, E, Subst) ->
    xa_gtyp_bot_fill_ev(A, E, Subst, nil, 0, nil).

%% Constraint form of `xa-gtyp-bot-fill` for a value of type `e` (a bound variable's binding) that flowed into `a`: each
%% bottom slot takes `a`'s matching slot, so later values for the variable must also fit it, while slots `a` leaves
%% unknown or unaligned stay bottom, as `a` constrains nothing there.
xa_gtyp_bot_narrow(A, E, Subst) ->
    xa_gtyp_bot_fill_ev(A, E, Subst, nil, 0, true).

%% Worker of `xa-gtyp-bot-fill` / `xa-gtyp-bot-narrow` (`cm`) over the continuation stack `kstk`, counting visited nodes
%% in `n`.
xa_gtyp_bot_fill_ev(A, E, Subst, Kstk, N, Cm) ->
    N1 = (N + 1),
    _C = xa_gtyp_size_chk(N1, (4 * xa_gtyp_size_lim())),
    De = xa_gtyp_deref(E, Subst),
    D0 = xa_gtyp_deref(A, Subst),
    Da = case (D0 =:= "__het__") of
        true -> nil;
        false -> D0
    end,
    case (De =:= "__err__") of
        true -> xa_gtyp_bot_fill_cont(
            case (al_truthy(Cm) andalso (Da =:= nil orelse Da =:= [])) of
                true -> "__err__";
                false -> Da
            end,
            Subst,
            Kstk,
            N1,
            Cm
        );
        false -> case ((not (is_list(De) andalso De =/= [])) orelse al_null(xa_gtyp_has_bot_p(De, Subst))) of
            true -> xa_gtyp_bot_fill_cont(De, Subst, Kstk, N1, Cm);
            false -> case ((al_car(De) =:= "g") orelse (al_car(De) =:= "m")) of
                true -> Args = al_nth(2, De),
                Dh = xa_gtyp_bot_fill_same_head(De, Da, Subst),
                As = xa_gtyp_bot_fill_align(De, Dh, Subst),
                case (not (is_list(Args) andalso Args =/= [])) of
                    true -> xa_gtyp_bot_fill_cont([al_car(De), al_nth(1, De), Args], Subst, Kstk, N1, Cm);
                    false -> case (al_truthy(Cm) andalso
                        (As =:= nil orelse As =:= []) andalso
                        (not (Da =:= nil orelse Da =:= []))) of
                        true -> xa_gtyp_bot_fill_cont(
                            case (is_list(Dh) andalso Dh =/= []) of
                                true -> Dh;
                                false -> Da
                            end,
                            Subst,
                            Kstk,
                            N1,
                            Cm
                        );
                        false -> xa_gtyp_bot_fill_ev(
                            al_car(As),
                            al_car(Args),
                            Subst,
                            al_cons([
                                0,
                                al_car(De),
                                al_nth(1, De),
                                nil,
                                al_cdr(As),
                                al_cdr(Args),
                                xa_nth_safe(3, De),
                                xa_gtyp_bot_fill_alits(De, Dh)
                            ], Kstk),
                            N1,
                            Cm
                        )
                    end
                end;
                false -> case (al_car(De) =:= "?") of
                    true -> xa_gtyp_bot_fill_ev(
                        case ((is_list(Da) andalso Da =/= []) andalso (al_car(Da) =:= "?")) of
                            true -> al_nth(1, Da);
                            false -> case (Da =:= "nil") of
                                true -> "__err__";
                                false -> Da
                            end
                        end,
                        al_nth(1, De),
                        Subst,
                        al_cons([1, xa_nth_safe(2, De)], Kstk),
                        N1,
                        Cm
                    );
                    false -> case (al_car(De) =:= "fn") of
                        true -> xa_gtyp_bot_fill_ev(
                            case ((is_list(Da) andalso Da =/= []) andalso
                                (al_car(Da) =:= "fn") andalso
                                (xa_list_len(al_nth(1, Da)) =:= xa_list_len(al_nth(1, De)))) of
                                true -> al_nth(2, Da);
                                false -> nil
                            end,
                            al_nth(2, De),
                            Subst,
                            al_cons([2, al_nth(1, De), xa_gtyp_fn_eff(De)], Kstk),
                            N1,
                            Cm
                        );
                        false -> case ((al_car(De) =:= "values") andalso al_pairp(al_nth(1, De))) of
                            true -> Ts = al_nth(1, De),
                            As_1 = case ((is_list(Da) andalso Da =/= []) andalso
                                (al_car(Da) =:= "values") andalso
                                (xa_list_len(al_nth(1, Da)) =:= xa_list_len(al_nth(1, De)))) of
                                true -> al_nth(1, Da);
                                false -> nil
                            end,
                            xa_gtyp_bot_fill_ev(
                                al_car(As_1),
                                al_car(Ts),
                                Subst,
                                al_cons([3, nil, al_cdr(As_1), al_cdr(Ts), xa_nth_safe(2, De)], Kstk),
                                N1,
                                Cm
                            );
                            false -> case al_truthy(xa_gtyp_vn_p(De)) of
                                true -> xa_gtyp_bot_fill_ev(
                                    case (al_truthy(xa_gtyp_vn_p(Da)) andalso (al_nth(1, Da) =:= al_nth(1, De))) of
                                        true -> al_nth(2, Da);
                                        false -> case ((is_list(Da) andalso Da =/= []) andalso
                                            (al_car(Da) =:= "g") andalso
                                            (al_nth(1, Da) =:= "vec") andalso
                                            (xa_list_len(al_nth(2, Da)) =:= 1)) of
                                            true -> al_car(al_nth(2, Da));
                                            false -> nil
                                        end
                                    end,
                                    al_nth(2, De),
                                    Subst,
                                    al_cons([4, al_nth(1, De), al_nth(3, De), xa_nth_safe(4, De)], Kstk),
                                    N1,
                                    Cm
                                );
                                false -> case ((al_car(De) =:= "h") andalso al_pairp(xa_nth_safe(2, De))) of
                                    true -> Ls = al_nth(2, De),
                                    As_2 = xa_gtyp_bot_fill_hlits(De, Da),
                                    case (is_list(As_2) andalso As_2 =/= []) of
                                        true -> xa_gtyp_bot_fill_ev(
                                            al_car(As_2),
                                            al_car(Ls),
                                            Subst,
                                            al_cons([5, al_nth(1, De), nil, al_cdr(As_2), al_cdr(Ls), xa_gtyp_het_obl(De)], Kstk),
                                            N1,
                                            Cm
                                        );
                                        false -> case (al_truthy(Cm) andalso (not (Da =:= nil orelse Da =:= []))) of
                                            true -> xa_gtyp_bot_fill_cont(Da, Subst, Kstk, N1, Cm);
                                            false -> xa_gtyp_bot_fill_cont(
                                                case al_truthy(Cm) of
                                                    true -> De;
                                                    false -> xa_gtyp_mk_h(al_nth(1, De), nil, xa_gtyp_het_own_obl(De, Subst))
                                                end,
                                                Subst,
                                                Kstk,
                                                N1,
                                                Cm
                                            )
                                        end
                                    end;
                                    false -> case (al_truthy(Cm) andalso (not (Da =:= nil orelse Da =:= []))) of
                                        true -> xa_gtyp_bot_fill_cont(Da, Subst, Kstk, N1, Cm);
                                        false -> xa_gtyp_bot_fill_cont(
                                            case al_truthy(Cm) of
                                                true -> De;
                                                false -> nil
                                            end,
                                            Subst,
                                            Kstk,
                                            N1,
                                            Cm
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

%% Continuation step of `xa-gtyp-bot-fill-ev` rebuilding `"g"`/`"m"` (arguments, then vector literal slots, which are
%% dropped when they hold bottom and `a` has no matching slots, unless `cm`), `"?"`, `"fn"`, `"values"`, `"vn"` and `"h"`
%% terms.
xa_gtyp_bot_fill_cont(Val, Subst, Kstk, N, Cm) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            Kind = al_car(Fr),
            case (Kind =:= 0) of
                true -> Ndone = al_cons(Val, al_nth(3, Fr)),
                As = al_nth(4, Fr),
                Es = al_nth(5, Fr),
                Lits = al_nth(6, Fr),
                Alits = al_nth(7, Fr),
                case (is_list(Es) andalso Es =/= []) of
                    true -> xa_gtyp_bot_fill_ev(
                        al_car(As),
                        al_car(Es),
                        Subst,
                        al_cons([0, al_nth(1, Fr), al_nth(2, Fr), Ndone, al_cdr(As), al_cdr(Es), Lits, Alits], Rem),
                        N,
                        Cm
                    );
                    false -> case (Lits =:= nil orelse Lits =:= []) of
                        true -> xa_gtyp_bot_fill_cont([al_nth(1, Fr), al_nth(2, Fr), lists:reverse(Ndone)], Subst, Rem, N, Cm);
                        false -> case ((not (is_list(Lits) andalso Lits =/= [])) orelse al_null(xa_gtyp_has_bot_p(Lits, Subst))) of
                            true -> xa_gtyp_bot_fill_cont([al_nth(1, Fr), al_nth(2, Fr), lists:reverse(Ndone), Lits], Subst, Rem, N, Cm);
                            false -> case (is_list(Alits) andalso Alits =/= []) of
                                true -> xa_gtyp_bot_fill_ev(
                                    al_car(Alits),
                                    al_car(Lits),
                                    Subst,
                                    al_cons([6, al_nth(1, Fr), al_nth(2, Fr), lists:reverse(Ndone), nil, al_cdr(Alits), al_cdr(Lits)], Rem),
                                    N,
                                    Cm
                                );
                                false -> case al_truthy(Cm) of
                                    true -> xa_gtyp_bot_fill_cont([al_nth(1, Fr), al_nth(2, Fr), lists:reverse(Ndone), Lits], Subst, Rem, N, Cm);
                                    false -> xa_gtyp_bot_fill_cont([al_nth(1, Fr), al_nth(2, Fr), lists:reverse(Ndone)], Subst, Rem, N, Cm)
                                end
                            end
                        end
                    end
                end;
                false -> case (Kind =:= 1) of
                    true -> xa_gtyp_bot_fill_cont(xa_gtyp_mk_opt_k(Val, al_nth(1, Fr)), Subst, Rem, N, Cm);
                    false -> case (Kind =:= 2) of
                        true -> xa_gtyp_bot_fill_cont(xa_gtyp_mk_fn(al_nth(1, Fr), Val, al_nth(2, Fr)), Subst, Rem, N, Cm);
                        false -> case (Kind =:= 3) of
                            true -> Ndone_1 = al_cons(Val, al_nth(1, Fr)),
                            As_1 = al_nth(2, Fr),
                            Es_1 = al_nth(3, Fr),
                            Expl = al_nth(4, Fr),
                            case (is_list(Es_1) andalso Es_1 =/= []) of
                                true ->
                                    xa_gtyp_bot_fill_ev(
                                        al_car(As_1),
                                        al_car(Es_1),
                                        Subst,
                                        al_cons([3, Ndone_1, al_cdr(As_1), al_cdr(Es_1), Expl], Rem),
                                        N,
                                        Cm
                                    );
                                false ->
                                    xa_gtyp_bot_fill_cont(
                                        case al_truthy(Expl) of
                                            true -> ["values", lists:reverse(Ndone_1), true];
                                            false -> ["values", lists:reverse(Ndone_1)]
                                        end,
                                        Subst,
                                        Rem,
                                        N,
                                        Cm
                                    )
                            end;
                            false -> case (Kind =:= 4) of
                                true -> xa_gtyp_bot_fill_cont(
                                    xa_gtyp_mk_vn_k(al_nth(1, Fr), Val, al_nth(2, Fr), al_nth(3, Fr)),
                                    Subst,
                                    Rem,
                                    N,
                                    Cm
                                );
                                false -> case (Kind =:= 5) of
                                    true -> Ndone_2 = al_cons(Val, al_nth(2, Fr)),
                                    As_2 = al_nth(3, Fr),
                                    Es_2 = al_nth(4, Fr),
                                    case (is_list(Es_2) andalso Es_2 =/= []) of
                                        true ->
                                            xa_gtyp_bot_fill_ev(
                                                al_car(As_2),
                                                al_car(Es_2),
                                                Subst,
                                                al_cons([5, al_nth(1, Fr), Ndone_2, al_cdr(As_2), al_cdr(Es_2), al_nth(5, Fr)], Rem),
                                                N,
                                                Cm
                                            );
                                        false ->
                                            xa_gtyp_bot_fill_cont(
                                                xa_gtyp_mk_h(al_nth(1, Fr), lists:reverse(Ndone_2), al_nth(5, Fr)),
                                                Subst,
                                                Rem,
                                                N,
                                                Cm
                                            )
                                    end;
                                    false -> Ndone_3 = al_cons(Val, al_nth(4, Fr)),
                                    As_3 = al_nth(5, Fr),
                                    Es_3 = al_nth(6, Fr),
                                    case (is_list(Es_3) andalso Es_3 =/= []) of
                                        true ->
                                            xa_gtyp_bot_fill_ev(
                                                al_car(As_3),
                                                al_car(Es_3),
                                                Subst,
                                                al_cons([6, al_nth(1, Fr), al_nth(2, Fr), al_nth(3, Fr), Ndone_3, al_cdr(As_3), al_cdr(Es_3)], Rem),
                                                N,
                                                Cm
                                            );
                                        false ->
                                            xa_gtyp_bot_fill_cont(
                                                [al_nth(1, Fr), al_nth(2, Fr), al_nth(3, Fr), lists:reverse(Ndone_3)],
                                                Subst,
                                                Rem,
                                                N,
                                                Cm
                                            )
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Slot types of actual `da` lined up with the type arguments of the `"g"`/`"m"` term `de` for `xa-gtyp-bot-fill`: the
%% same constructor's arguments, the head of a one-cell `(pair A nil)` for a list element, a list's element and the
%% list itself for a pair, or a vector literal's slots for a tuple; nil (every slot unknown) otherwise.
xa_gtyp_bot_fill_align(De, Da, Subst) ->
    Args = al_nth(2, De),
    Nm = al_nth(1, De),
    case (not (is_list(Da) andalso Da =/= [])) of
        true -> nil;
        false -> case (((al_car(Da) =:= "g") orelse (al_car(Da) =:= "m")) andalso
            (al_nth(1, Da) =:= Nm) andalso
            (xa_list_len(al_nth(2, Da)) =:= xa_list_len(Args))) of
            true -> al_nth(2, Da);
            false -> case ((Nm =:= "list") andalso
                (xa_list_len(Args) =:= 1) andalso
                (al_car(Da) =:= "g") andalso
                (al_nth(1, Da) =:= "pair") andalso
                (xa_list_len(al_nth(2, Da)) =:= 2) andalso
                (xa_gtyp_deref(al_nth(1, al_nth(2, Da)), Subst) =:= "nil")) of
                true -> [al_nth(0, al_nth(2, Da))];
                false -> case ((Nm =:= "pair") andalso
                    (xa_list_len(Args) =:= 2) andalso
                    (al_car(Da) =:= "g") andalso
                    (al_nth(1, Da) =:= "list") andalso
                    (xa_list_len(al_nth(2, Da)) =:= 1)) of
                    true -> [al_car(al_nth(2, Da)), Da];
                    false -> case ((Nm =:= "tuple") andalso
                        (al_car(Da) =:= "g") andalso
                        (al_nth(1, Da) =:= "vec") andalso
                        al_pairp(xa_nth_safe(3, Da)) andalso
                        (xa_list_len(al_nth(3, Da)) =:= xa_list_len(Args))) of
                        true -> al_nth(3, Da);
                        false -> case ((Nm =:= "tuple") andalso
                            (al_car(Da) =:= "h") andalso
                            (al_nth(1, Da) =:= "vec") andalso
                            al_pairp(xa_nth_safe(2, Da)) andalso
                            (xa_list_len(al_nth(2, Da)) =:= xa_list_len(Args))) of
                            true -> al_nth(2, Da);
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% The part of the other side `da` that lines up with the `"g"`/`"m"` term `de` in `xa-gtyp-bot-fill-ev`: the payload of a
%% nullable `(? T)`, the only closed-union member with `de`'s constructor and name (nil when none or several), or `da`.
xa_gtyp_bot_fill_same_head(De, Da, Subst) ->
    case ((is_list(Da) andalso Da =/= []) andalso (al_car(Da) =:= "?")) of
        true -> xa_gtyp_bot_fill_same_head(De, xa_gtyp_deref(al_nth(1, Da), Subst), Subst);
        false -> case al_truthy(xa_gtyp_or_p(Da)) of
            true -> xa_gtyp_bot_fill_or_member(De, al_nth(1, Da), Subst, nil);
            false -> Da
        end
    end.

%% The only member of the closed union `ms` sharing the constructor and name of the `"g"`/`"m"` term `de` (the one met so
%% far is `found`), else nil.
xa_gtyp_bot_fill_or_member(De, Ms, Subst, Found) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Found;
        false ->
            M = xa_gtyp_deref(al_car(Ms), Subst),
            case (not ((is_list(M) andalso M =/= []) andalso
                ((al_car(M) =:= "g") orelse (al_car(M) =:= "m")) andalso
                (al_nth(1, M) =:= al_nth(1, De)))) of
                true -> xa_gtyp_bot_fill_or_member(De, al_cdr(Ms), Subst, Found);
                false -> case (Found =:= nil orelse Found =:= []) of
                    true -> xa_gtyp_bot_fill_or_member(De, al_cdr(Ms), Subst, M);
                    false -> nil
                end
            end
    end.

%% Literal slot types of actual `da` lined up with the literal slot list of the `"g"`/`"m"` vector term `de`, else nil.
xa_gtyp_bot_fill_alits(De, Da) ->
    Ls = xa_nth_safe(3, De),
    case ((not (is_list(Ls) andalso Ls =/= [])) orelse (not (is_list(Da) andalso Da =/= []))) of
        true -> nil;
        false -> case (((al_car(Da) =:= "g") orelse (al_car(Da) =:= "m")) andalso
            al_pairp(xa_nth_safe(3, Da)) andalso
            (xa_list_len(al_nth(3, Da)) =:= xa_list_len(Ls))) of
            true -> al_nth(3, Da);
            false -> case ((al_car(Da) =:= "h") andalso
                (al_nth(1, Da) =:= al_nth(1, De)) andalso
                al_pairp(xa_nth_safe(2, Da)) andalso
                (xa_list_len(al_nth(2, Da)) =:= xa_list_len(Ls))) of
                true -> al_nth(2, Da);
                false -> nil
            end
        end
    end.

%% Slot types of actual `da` lined up with the recorded slots of the heterogeneous vector term `de`, else nil (a
%% heterogeneous list records a set of distinct element types, which has no slots to line up).
xa_gtyp_bot_fill_hlits(De, Da) ->
    Ls = al_nth(2, De),
    case ((not (al_nth(1, De) =:= "vec")) orelse (not (is_list(Da) andalso Da =/= []))) of
        true -> nil;
        false -> case ((al_car(Da) =:= "h") andalso
            (al_nth(1, Da) =:= "vec") andalso
            al_pairp(xa_nth_safe(2, Da)) andalso
            (xa_list_len(al_nth(2, Da)) =:= xa_list_len(Ls))) of
            true -> al_nth(2, Da);
            false -> case (((al_car(Da) =:= "g") orelse (al_car(Da) =:= "m")) andalso
                (al_nth(1, Da) =:= "vec") andalso
                al_pairp(xa_nth_safe(3, Da)) andalso
                (xa_list_len(al_nth(3, Da)) =:= xa_list_len(Ls))) of
                true -> al_nth(3, Da);
                false -> case ((al_car(Da) =:= "g") andalso
                    (al_nth(1, Da) =:= "tuple") andalso
                    (xa_list_len(al_nth(2, Da)) =:= xa_list_len(Ls))) of
                    true -> al_nth(2, Da);
                    false -> nil
                end
            end
        end
    end.

%% The expected type a container update checks its value `ta` against: the element, slot, key or value type `tk` with
%% its bottom slots filled from `ta` (`xa-gtyp-bot-keep`, `any` for an unknown value), since the update keeps that
%% filled type; `tk` itself when it holds no bottom.
xa_gtyp_bot_exp(Ta, Tk, Subst) ->
    case al_truthy(xa_gtyp_has_bot_p(Tk, Subst)) of
        true -> xa_gtyp_bot_keep(Ta, Tk, Subst);
        false -> Tk
    end.

%% The type a check keeps after accepting actual `ta` into the expected or accumulated type `tk`: `tk` resolved, with
%% its bottom slots filled from `ta` (`xa-gtyp-bot-fill`) when it has any.
xa_gtyp_bot_keep(Ta, Tk, Subst) ->
    Rk = xa_gtyp_resolve_eval(Tk, Subst, nil),
    case al_truthy(xa_gtyp_lit_bot_p(Rk)) of
        true -> xa_gtyp_resolve_eval(xa_gtyp_bot_fill(Ta, Rk, Subst), Subst, nil);
        false -> Rk
    end.

%% Tuple slot types after `vec-set`/`put` stores a value of type `tval` at slot `ridx` (at every slot when `ridx` is
%% nil, a non-constant index): each such slot keeps its type with bottom slots filled from `tval` (`xa-gtyp-bot-keep`).
xa_gtyp_bot_keep_slots(Ts, Tval, Ridx, I, Subst, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_gtyp_bot_keep_slots(
                al_cdr(Ts),
                Tval,
                Ridx,
                (I + 1),
                Subst,
                al_cons(case ((Ridx =:= nil orelse Ridx =:= []) orelse (I =:= Ridx)) of
                    true -> xa_gtyp_bot_keep(Tval, al_car(Ts), Subst);
                    false -> al_car(Ts)
                end, Acc)
            )
    end.

%% The last unification variable on the binding chain from the bound variable term `tp`: the one bound to a term that
%% is not itself a bound variable, whose binding every alias on the chain shares.
xa_gtyp_uv_chain_end(Tp, Subst) ->
    V = maps:get(xa_gtyp_uv_key(al_nth(1, Tp)), Subst, nil),
    case ((is_list(V) andalso V =/= []) andalso
        (al_car(V) =:= "uv") andalso
        al_pairp(al_cdr(V)) andalso
        (not al_null(maps:get(xa_gtyp_uv_key(al_nth(1, V)), Subst, nil)))) of
        true -> xa_gtyp_uv_chain_end(V, Subst);
        false -> Tp
    end.

%% True when the raw ACTUAL term `r` of a unifier pair is a bound, non-rigid unification variable whose binding `tb`
%% holds bottom (`xa-gtyp-has-bot-p`) and its values flow into a known receiver `to` (neither `any`, bottom,
%% `"__het__"` nor an open variable): the variable is then narrowed to the receiver's slot types once the pair unifies
%% (`xa-gtyp-bot-rebind-push`), so a later value cannot refill a slot a receiver already constrained.
xa_gtyp_bot_rebind_p(R, To, Tb, Subst) ->
    case (is_list(R) andalso R =/= []) of
        true ->
            case (al_car(R) =:= "uv") of
                true ->
                    case al_pairp(al_cdr(R)) of
                        true ->
                            case (not al_null(maps:get(xa_gtyp_uv_key(al_nth(1, R)), Subst, nil))) of
                                true ->
                                    case al_null(xa_gtyp_rigid_raw_p(R, Subst)) of
                                        true ->
                                            case (not (To =:= nil orelse To =:= [])) of
                                                true ->
                                                    case (not (To =:= "__err__")) of
                                                        true ->
                                                            case (not (To =:= "__het__")) of
                                                                true ->
                                                                    case (not ((is_list(To) andalso To =/= []) andalso (al_car(To) =:= "uv"))) of
                                                                        true ->
                                                                            case (not ((is_list(Tb) andalso Tb =/= []) andalso (al_car(Tb) =:= "uv"))) of
                                                                                true ->
                                                                                    xa_gtyp_has_bot_p(Tb, Subst);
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

%% Queues the `'xa-gtyp-bot-rebind` marker below a pair (it runs once the pair unified) narrowing the actual-side
%% variable of `(car pr)` to the receiver `t2` (`xa-gtyp-bot-narrow`), so `(app (None) pf (Some r))` of
%% `(def (app A) ((x A) (f (fn (A) i64)) (y A)) ...)` cannot hand an `!io` router to a `pf` typed for `!pure` ones.
xa_gtyp_bot_rebind_push(Pr, T1, T2, Subst, Rem) ->
    al_cons(['xa-gtyp-bot-rebind' | [bot, al_nth(1, xa_gtyp_uv_chain_end(al_car(Pr), Subst)), T2, T1, true]], Rem).

%% True when `h` is a heterogeneous vector literal type recording its per-slot types, which a tuple check reads as
%% exact slot claims (so an h-vec may only take in vectors whose slots satisfy them).
xa_gtyp_het_vec_slots_p(H) ->
    ((is_list(H) andalso H =/= []) andalso
        (al_car(H) =:= "h") andalso
        (al_nth(1, H) =:= "vec") andalso
        al_pairp(xa_nth_safe(2, H))).

%% Joins two optional function effect annotations (`nil` if either is unconstrained, else bitwise union of caps and union of evars).
xa_gtyp_join_eff(E1, E2) ->
    case ((E1 =:= nil orelse E1 =:= []) orelse (E2 =:= nil orelse E2 =:= [])) of
        true -> nil;
        false -> ["eff", (al_nth(1, E1) bor al_nth(1, E2)), xa_fncap_union_caps(al_nth(2, E1), al_nth(2, E2))]
    end.

%% Joins `"nil"` with a dereferenced type `t0`: preserves `nil`/`bool`/`list`/`(? T)`, widens 1-element
%% `("g" "pair" (A "nil"))` to `(list A)`, and produces `(? T)` under `--strict-types` or gradual `any` otherwise.
xa_gtyp_join_nil_with(T0, StrictP) ->
    case ((T0 =:= "nil") orelse (T0 =:= "bool") orelse (T0 =:= "list")) of
        true -> T0;
        false -> case ((is_list(T0) andalso T0 =/= []) andalso (al_car(T0) =:= "?")) of
            true -> T0;
            false -> case ((is_list(T0) andalso T0 =/= []) andalso
                ((al_car(T0) =:= "g") orelse (al_car(T0) =:= "h")) andalso
                (al_nth(1, T0) =:= "list")) of
                true -> T0;
                false -> case ((is_list(T0) andalso T0 =/= []) andalso
                    (al_car(T0) =:= "g") andalso
                    (al_nth(1, T0) =:= "pair") andalso
                    (al_nth(1, al_nth(2, T0)) =:= "nil")) of
                    true -> ["g", "list", [al_nth(0, al_nth(2, T0))]];
                    false -> case al_truthy(StrictP) of
                        true -> xa_gtyp_mk_opt(T0);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Reports whether parameter type `ta` is a definite subtype of `tb`, so a contravariant parameter meet can keep the
%% stricter side: a non-empty `(pair A (list A))` under `(list A)`, bare `pair` under `list`, and `T` under `(? T)`.
xa_gtyp_param_sub_p(Ta, Tb, Subst) ->
    Da = xa_gtyp_deref(Ta, Subst),
    Db = xa_gtyp_deref(Tb, Subst),
    case ((Da =:= nil orelse Da =:= []) orelse (Db =:= nil orelse Db =:= [])) of
        true -> nil;
        false -> case ((is_list(Db) andalso Db =/= []) andalso (al_car(Db) =:= "?")) of
            true -> (xa_gtyp_resolve_eval(Da, Subst, nil) =:= xa_gtyp_resolve_eval(al_nth(1, Db), Subst, nil));
            false -> case ((is_list(Da) andalso Da =/= []) andalso
                (al_car(Da) =:= "g") andalso
                (al_nth(1, Da) =:= "pair") andalso
                (xa_list_len(al_nth(2, Da)) =:= 2) andalso
                (is_list(Db) andalso Db =/= []) andalso
                (al_car(Db) =:= "g") andalso
                (al_nth(1, Db) =:= "list") andalso
                (xa_list_len(al_nth(2, Db)) =:= 1)) of
                true -> ((xa_gtyp_resolve_eval(al_nth(0, al_nth(2, Da)), Subst, nil) =:= xa_gtyp_resolve_eval(al_car(al_nth(2, Db)), Subst, nil)) andalso
                    (xa_gtyp_resolve_eval(al_nth(1, al_nth(2, Da)), Subst, nil) =:= xa_gtyp_resolve_eval(Db, Subst, nil)));
                false -> case ((Da =:= "pair") andalso (Db =:= "list")) of
                    true -> true;
                    false -> nil
                end
            end
        end
    end.

%% Contravariant meet of a `(list E)` parameter with a non-empty `(pair A B)` one, in either order, as `(type . dyn)`:
%% the pair side when it fits the list side (its head into `E` and its tail into `(list E)`, `xa-gtyp-unify-one`),
%% so every argument it admits suits both functions; nil for other shapes or when it does not fit, leaving the
%% general unification of `xa-gtyp-meet-param-list`. Keeping the pair side unchecked would let
%% `(if c f1 f2)` of `f1 ((xs (list (Router !pure))))` and `f2 ((p (pair (Router !io) (list (Router !io)))))` take an
%% `!io` router for `f1`, or a `(pair str (list str))` for a `(list i64)`.
xa_gtyp_meet_list_pair(Da, Db, Dyn) ->
    case al_truthy(xa_gtyp_list_pair_shapes_p(Da, Db)) of
        true -> xa_gtyp_meet_pair_fit(Db, Da, Dyn);
        false -> case al_truthy(xa_gtyp_list_pair_shapes_p(Db, Da)) of
            true -> xa_gtyp_meet_pair_fit(Da, Db, Dyn);
            false -> nil
        end
    end.

%% True when `dl` is a `("g" "list" (E))` term and `dp` a `("g" "pair" (A B))` term.
xa_gtyp_list_pair_shapes_p(Dl, Dp) ->
    ((is_list(Dl) andalso Dl =/= []) andalso
        (al_car(Dl) =:= "g") andalso
        (al_nth(1, Dl) =:= "list") andalso
        (xa_list_len(al_nth(2, Dl)) =:= 1) andalso
        (is_list(Dp) andalso Dp =/= []) andalso
        (al_car(Dp) =:= "g") andalso
        (al_nth(1, Dp) =:= "pair") andalso
        (xa_list_len(al_nth(2, Dp)) =:= 2)).

%% `(dp . dyn)`, `dp` resolved, when the pair parameter type `dp` unifies into the list parameter type `dl`, else nil.
xa_gtyp_meet_pair_fit(Dp, Dl, Dyn) ->
    Ur = xa_gtyp_unify_one(Dp, Dl, Dyn),
    case al_truthy(al_car(Ur)) of
        true -> al_cons(xa_gtyp_resolve_eval(Dp, al_car(al_cdr(Ur)), nil), al_cdr(Ur));
        false -> nil
    end.

%% Computes the contravariant parameter meet of two function parameter lists for branch joins, returning `(params . dyn)` or `nil` when incompatible.
xa_gtyp_meet_param_list(P1, P2, Dyn, Acc) ->
    case (P1 =:= nil orelse P1 =:= []) of
        true -> al_cons(lists:reverse(Acc), Dyn);
        false ->
            Subst = al_car(Dyn),
            Da = xa_gtyp_deref(al_car(P1), Subst),
            Db = xa_gtyp_deref(al_car(P2), Subst),
            Lp = xa_gtyp_meet_list_pair(Da, Db, Dyn),
            case (Da =:= Db) of
                true -> xa_gtyp_meet_param_list(al_cdr(P1), al_cdr(P2), Dyn, al_cons(Da, Acc));
                false -> case (Da =:= nil orelse Da =:= []) of
                    true -> xa_gtyp_meet_param_list(al_cdr(P1), al_cdr(P2), Dyn, al_cons(Db, Acc));
                    false -> case (Db =:= nil orelse Db =:= []) of
                        true -> xa_gtyp_meet_param_list(al_cdr(P1), al_cdr(P2), Dyn, al_cons(Da, Acc));
                        false -> case al_truthy(xa_gtyp_param_sub_p(Da, Db, Subst)) of
                            true -> xa_gtyp_meet_param_list(al_cdr(P1), al_cdr(P2), Dyn, al_cons(Da, Acc));
                            false -> case al_truthy(xa_gtyp_param_sub_p(Db, Da, Subst)) of
                                true -> xa_gtyp_meet_param_list(al_cdr(P1), al_cdr(P2), Dyn, al_cons(Db, Acc));
                                false -> case (is_list(Da) andalso
                                    (is_list(Db) andalso Db =/= []) andalso
                                    ((al_car(Db) =:= "g") orelse (al_car(Db) =:= "m")) andalso
                                    al_truthy(xa_gtyp_gradual_compat_p(Db, Da))) of
                                    true -> xa_gtyp_meet_param_list(al_cdr(P1), al_cdr(P2), Dyn, al_cons(Db, Acc));
                                    false -> case (is_list(Db) andalso
                                        (is_list(Da) andalso Da =/= []) andalso
                                        ((al_car(Da) =:= "g") orelse (al_car(Da) =:= "m")) andalso
                                        al_truthy(xa_gtyp_gradual_compat_p(Da, Db))) of
                                        true -> xa_gtyp_meet_param_list(al_cdr(P1), al_cdr(P2), Dyn, al_cons(Da, Acc));
                                        false -> case (not (Lp =:= nil orelse Lp =:= [])) of
                                            true -> xa_gtyp_meet_param_list(al_cdr(P1), al_cdr(P2), al_cdr(Lp), al_cons(al_car(Lp), Acc));
                                            false -> U1 = xa_gtyp_unify_one(Da, Db, Dyn),
                                            case al_truthy(al_car(U1)) of
                                                true ->
                                                    Dyn1 = al_cdr(U1),
                                                    xa_gtyp_meet_param_list(
                                                        al_cdr(P1),
                                                        al_cdr(P2),
                                                        Dyn1,
                                                        al_cons(xa_gtyp_resolve_eval(Da, al_car(Dyn1), nil), Acc)
                                                    );
                                                false ->
                                                    U2 = xa_gtyp_unify_one(Db, Da, Dyn),
                                                    case al_truthy(al_car(U2)) of
                                                        true ->
                                                            Dyn1_1 = al_cdr(U2),
                                                            xa_gtyp_meet_param_list(
                                                                al_cdr(P1),
                                                                al_cdr(P2),
                                                                Dyn1_1,
                                                                al_cons(xa_gtyp_resolve_eval(Db, al_car(Dyn1_1), nil), Acc)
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
    end.

%% Unindexed widening of a length-indexed vector term, used when a branch join cannot keep the length.
xa_gtyp_vn_wide(D) ->
    case (al_nth(1, D) =:= "vec") of
        true -> ["g", "vec", [al_nth(2, D)]];
        false -> al_nth(1, D)
    end.

%% Joins a length-indexed vector with another type. The join never invents an element type: equal kind,
%% element and length keep the index; a differing length keeps the element and drops the index; a differing
%% element drops to the bare vector kind (which claims nothing about elements) or to gradual `any`.
xa_gtyp_join_vn(D1, D2, Subst) ->
    case (al_truthy(xa_gtyp_vn_p(D1)) andalso al_truthy(xa_gtyp_vn_p(D2))) of
        true -> case al_null((al_nth(1, D1) =:= al_nth(1, D2))) of
            true -> nil;
            false -> case al_null((al_nth(2, D1) =:= al_nth(2, D2))) of
                true -> case (al_nth(1, D1) =:= "vec") of
                    true -> nil;
                    false -> al_nth(1, D1)
                end;
                false -> case ((not al_null(xa_vecn_deref_len(al_nth(3, D1), Subst))) andalso
                    (xa_vecn_deref_len(al_nth(3, D1), Subst) =:= xa_vecn_deref_len(al_nth(3, D2), Subst))) of
                    true -> xa_gtyp_mk_vn_k(
                        al_nth(1, D1),
                        al_nth(2, D1),
                        xa_vecn_deref_len(al_nth(3, D1), Subst),
                        case xa_nth_safe(4, D1) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xa_nth_safe(4, D2)
                        end
                    );
                    false -> xa_gtyp_vn_wide(D1)
                end
            end
        end;
        false -> case al_truthy(xa_gtyp_vn_p(D1)) of
            true -> xa_gtyp_join_vn_one(D1, D2, Subst);
            false -> xa_gtyp_join_vn_one(D2, D1, Subst)
        end
    end.

%% Element term of a non-indexed vector partner (`(vec T)`), or the marker `'none` when the partner claims
%% nothing about its elements, so a join can tell "unknown element" from "different element".
xa_gtyp_join_vn_other_elem(Dother) ->
    case ((is_list(Dother) andalso Dother =/= []) andalso
        (al_car(Dother) =:= "g") andalso
        (al_nth(1, Dother) =:= "vec") andalso
        (xa_list_len(al_nth(2, Dother)) =:= 1)) of
        true -> al_car(al_nth(2, Dother));
        false -> none
    end.

%% Joins a length-indexed vector `dv` with a non-indexed partner. A bare polymorphic `"vec"` claims nothing about its
%% elements, so joining it with `(vec T N)` always drops to bare `"vec"` (never inventing `T` for the unknown elements).
%% A bare packed kind (`i64-vec`, `f64-vec`, ...) already guarantees its element type, so its gradual join keeps `dv`'s
%% length as an INFERRED index (static index rejection stays off, runtime guard stays on). A `(vec T)` partner with the
%% same element keeps that element and drops only the length; anything else falls back to `"vec"` or `nil`.
xa_gtyp_join_vn_one(Dv, Dother, Subst) ->
    Oe = xa_gtyp_join_vn_other_elem(Dother),
    case ((Dother =:= al_nth(1, Dv)) andalso (Dother =:= "vec")) of
        true -> "vec";
        false -> case (Dother =:= al_nth(1, Dv)) of
            true -> xa_gtyp_mk_vn_k(al_nth(1, Dv), al_nth(2, Dv), al_nth(3, Dv), inf);
            false -> case ((al_nth(1, Dv) =:= "vec") andalso (not (Oe =:= none)) andalso (Oe =:= al_nth(2, Dv))) of
                true -> Dother;
                false -> case ((al_nth(1, Dv) =:= "vec") andalso
                    (is_list(Dother) andalso Dother =/= []) andalso
                    (al_car(Dother) =:= "g") andalso
                    (al_nth(1, Dother) =:= "vec")) of
                    true -> "vec";
                    false -> case ((al_nth(1, Dv) =:= "vec") andalso
                        (is_list(Dother) andalso Dother =/= []) andalso
                        (al_car(Dother) =:= "h") andalso
                        (al_nth(1, Dother) =:= "vec")) of
                        true -> "vec";
                        false -> nil
                    end
                end
            end
        end
    end.

%% Drops the length index from a vector term, leaving the unindexed shape the sequence builtins match on,
%% so a term whose length was merely INFERRED (`(i64-vec-from-list (list 1 2))`) is still accepted wherever
%% its unindexed kind is; non-indexed terms pass through untouched.
xa_gtyp_vn_unindex(T0) ->
    case al_truthy(xa_gtyp_vn_p(T0)) of
        true -> xa_gtyp_vn_wide(T0);
        false -> T0
    end.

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

